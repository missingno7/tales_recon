/* paula.c - the custom chip registers the translated driver writes (DMACON, INTENA, INTREQ,
   ADKCON, AUD0-3) and Paula's four DMA sound channels, mixed into the run's sound.

   Paula, as far as the game uses it: a channel whose DMA is switched on copies its
   location and length registers (LC, LEN in words) and requests its audio interrupt
   (INTREQ bit 7 + n); the handler then writes LC/LEN for the next block. When a block's
   last word has played, the channel reloads from LC/LEN and requests the interrupt again.
   Each byte is a signed 8-bit sample, played for PER ticks of the 3546895 Hz PAL clock at
   VOL/64; channels 0 and 3 are the left output, 1 and 2 the right. */
#include "run.h"

#include <stdlib.h>

#define PAL_CLOCK 3546895                          /* colour clocks a second */
#define FRAME_CLOCKS 71051                         /* a frame: 313 lines of 227 */
#define RATE DUCK_SAMPLE_RATE
/* From the VBlank interrupt to the first word of a channel the update has just switched on: the driver's
   run through the four channels and Paula's own start. Measured: 600 to 2400, by how much the driver had
   to do (docs/sdl3-port.md, Paula). */
#define START_CLOCKS 1200

#define P (run->paula)

/* As the OS leaves them: DMA master (DMAEN) and interrupt master (INTEN) on. */
void paula_init(void) { P.dmacon = 0x0200; P.intena = 0x4000; }

static void dispatch(void)
{
    if (P.in_interrupt) return;                     /* level 4 is masked while a handler runs */
    for (int pass = 0; pass < 8; pass++) {
        int ran = 0;
        for (int n = 0; n < 4; n++) {
            uint16_t bit = (uint16_t)(0x80 << n);
            struct Interrupt *handler;
            if (!(P.intena & 0x4000) || !(P.intena & bit) || !(P.intreq & bit)) continue;
            handler = run->vectors[7 + n];
            if (!handler || !handler->is_Code) { P.intreq &= (uint16_t)~bit; continue; }
            P.in_interrupt = 1;
            m68k_interrupt((uint32_t)(uintptr_t)handler->is_Code, (uint32_t)(uintptr_t)handler->is_Data, 0xDFF000u);
            P.in_interrupt = 0;
            ran = 1;
        }
        if (!ran) return;
    }
}

static void start_block(struct channel *c, int n)
{
    c->ptr = (const int8_t *)(uintptr_t)c->lc;
    c->remaining = (c->len ? c->len : 0x10000u) * 2u;
    P.intreq |= (uint16_t)(0x80 << n);
}

static void update_dma(void)
{
    for (int n = 0; n < 4; n++) {
        struct channel *c = &P.channels[n];
        int on = (P.dmacon & 0x200) && (P.dmacon & (1 << n));
        /* DMA on: the channel latches LC/LEN and raises its start interrupt when it fetches
           the first word, a little later - the mixer's first step (remaining 0). Raising it here,
           inside the DMACON write, lost it: the driver clears INTREQ before it enables the
           interrupt (resident_frameless_5868), so the countdown missed one block
           (build/workers/audio-countdown/report.md, Hardware Reference Manual ch. 5). */
        if (on && !c->playing && proof_kept(n)) c->playing = 1;     /* it had not come to rest: the old block goes on */
        else if (on && !c->playing) { c->playing = c->starting = 1; c->clocks = proof_start(START_CLOCKS); c->remaining = 0; }
        else if (!on && c->playing) { c->playing = 0; c->sample = 0; }
    }
}

static uint16_t set_clear(uint16_t reg, uint32_t value)
{
    return value & 0x8000 ? (uint16_t)(reg | (value & 0x7FFF)) : (uint16_t)(reg & ~value);
}

uint32_t custom_read16(uint32_t offset)
{
    switch (offset) {
    case 0x002: return P.dmacon;
    case 0x010: return P.adkcon;
    case 0x01C: return P.intena;
    case 0x01E: return P.intreq;
    default: platform_log("custom read %03X", offset); return 0;
    }
}

void custom_write16(uint32_t offset, uint32_t value)
{
    proof_paula(offset, value, P.in_interrupt);
    if (offset >= 0x0A0 && offset < 0x0E0) {
        struct channel *c = &P.channels[(offset - 0x0A0) >> 4];
        switch (offset & 0xF) {
        case 0x0: c->lc = (c->lc & 0xFFFF) | value << 16; break;
        case 0x2: c->lc = (c->lc & 0xFFFF0000u) | (value & 0xFFFF); break;
        case 0x4: c->len = (uint16_t)value; break;
        case 0x6: c->per = (uint16_t)value; break;
        case 0x8: c->vol = (uint16_t)(value & 0x7F); break;
        default: break;                           /* AUDxDAT: the game does not write it */
        }
        return;
    }
    switch (offset) {
    case 0x096: P.dmacon = set_clear(P.dmacon, value); update_dma(); break;
    case 0x09A: P.intena = set_clear(P.intena, value); break;
    case 0x09C: P.intreq = set_clear(P.intreq, value); break;
    case 0x09E: P.adkcon = set_clear(P.adkcon, value); break;
    default: platform_log("custom write %03X = %04X", offset, value); return;
    }
    dispatch();
}

/* ---- mixing ---- */
/* A channel puts out a byte every PER clocks (0 counts as 65536; the DMA cannot follow below 124). */
static void play(int32_t clocks)
{
    for (int n = 0; n < 4; n++) {
        struct channel *c = &P.channels[n];
        if (!c->playing) continue;                  /* it stands still where it was (proof_kept) */
        c->clocks -= clocks;
        while (c->playing && c->clocks <= 0) {
            if (c->remaining == 0) {
                start_block(c, n);
                if (c->starting && proof_lost(n)) P.intreq &= (uint16_t)~(0x80 << n);
                c->starting = 0;
                dispatch();
            }
            if (!c->playing) break;
            c->sample = c->ptr ? *c->ptr++ : 0;
            c->remaining--;
            c->clocks += c->per == 0 ? 65536 : c->per < 124 ? 124 : c->per;
        }
    }
}

static void mix(float out[2])
{
    out[0] = out[1] = 0;
    for (int n = 0; n < 4; n++) {
        struct channel *c = &P.channels[n];
        if (c->playing) out[n == 1 || n == 2] += c->sample * (float)(c->vol > 64 ? 64 : c->vol) / (2 * 128.0f * 64.0f);
    }
}

static void put_sample(void)
{
    if (run->sample_count == run->sample_room) {
        size_t room = run->sample_room * 2 + 1024;
        float *samples = realloc(run->samples, 2 * room * sizeof *samples);
        if (!samples) return;
        run->samples = samples;
        run->sample_room = room;
    }
    mix(run->samples + 2 * run->sample_count++);
}

static void play_clocks(int32_t left)
{
    while (left > 0) {
        int32_t next = (int32_t)((PAL_CLOCK - P.owed + RATE - 1) / RATE);   /* clocks to the next output sample */
        int32_t step = next < left ? next : left;
        play(step);
        P.owed += (uint32_t)step * RATE;
        left -= step;
        if (P.owed < PAL_CLOCK) continue;
        P.owed -= PAL_CLOCK;
        if (run->config.sound) put_sample();
    }
}

/* The sound up to `clocks` after the last VBlank: the game stops there to be looked at. */
void paula_reach(int32_t clocks)
{
    if (clocks <= P.ahead) return;
    play_clocks(clocks - P.ahead);
    P.ahead = clocks;
}

/* One PAL frame of sound, up to the next VBlank: the channels play and their block interrupts run. */
void paula_frame(void)
{
    const int32_t late = proof_late();
    play_clocks(FRAME_CLOCKS - P.ahead + late);
    P.ahead = late;
}
