/* proof.c - the checks of a run (duck_proof.h): recorded seeds, the original's pace, logs, state. */
#include "run.h"
#include "duck_proof.h"

#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

struct proof {
    struct duck_proof given;
    uint16_t *seeds;
    size_t seed_next;
    struct { uint16_t tick; int sound; uint32_t value; int32_t clocks; } *pace;     /* the original's polls and sounds */
    size_t pace_count, pace_next;
    struct chance { char kind; uint32_t at, value; } *chances;     /* kind: first letter, o for lost, t for start */
    size_t chance_count;
    uint32_t sounds;                                /* commands so far */
    uint32_t callers[12];
    int failed;
};

#define TICK ((uint16_t)CELL(uint32_t, game_frame_tick))

static int read_pace(struct proof *proof, const char *path)
{
    FILE *file = fopen(path, "r");
    char line[64];
    unsigned value;
    uint16_t at = 0;
    while (file && fgets(line, sizeof line, file)) {
        int clocks = 0;
        int poll = sscanf(line, "poll %u %d", &value, &clocks) >= 1, sound = !poll && sscanf(line, "sound %x", &value) == 1;
        if (poll || sound) {
            if (proof->pace_count % 4096 == 0) {
                void *more = realloc(proof->pace, (proof->pace_count + 4096) * sizeof *proof->pace);
                if (!more) break;
                proof->pace = more;
            }
            proof->pace[proof->pace_count].tick = at;
            proof->pace[proof->pace_count].sound = sound;
            proof->pace[proof->pace_count].clocks = clocks;
            proof->pace[proof->pace_count++].value = value;
        } else if (sscanf(line, "tick %u", &value) == 1) at = (uint16_t)value;
    }
    if (file) fclose(file);
    return proof->pace_count != 0;
}

static int read_chances(struct proof *proof, const char *path)
{
    FILE *file = fopen(path, "r");
    char line[64], word[8];
    if (!file) return 0;
    while (fgets(line, sizeof line, file)) {
        unsigned at, value = 0;
        if (sscanf(line, "%7[a-z] %u %u", word, &at, &value) < 2) continue;
        if (proof->chance_count % 64 == 0) {
            void *more = realloc(proof->chances, (proof->chance_count + 64) * sizeof *proof->chances);
            if (!more) break;
            proof->chances = more;
        }
        proof->chances[proof->chance_count++] = (struct chance){ (word[0] == 'l' && word[1] == 'o') || (word[0] == 's' && word[1] == 't') ? word[1] : word[0], at, value };
    }
    fclose(file);
    return 1;
}

static const struct chance *chance(char kind, uint32_t at)
{
    const struct proof *proof = run->proof;
    for (size_t i = 0; proof && i < proof->chance_count; i++)
        if (proof->chances[i].kind == kind && proof->chances[i].at == at) return &proof->chances[i];
    return NULL;
}

/* The clocks the VBlank server of the next frame comes late. */
int32_t proof_late(void)
{
    const struct chance *late = chance('l', CELL(uint32_t, game_frame_tick) + 1);
    return late ? (int32_t)late->value : 0;
}

int32_t proof_start(int32_t usual)
{
    const struct chance *start = chance('t', CELL(uint32_t, game_frame_tick));
    return start ? (int32_t)start->value : usual;
}

uint32_t proof_rest(void)
{
    const struct chance *rest = chance('r', CELL(uint32_t, game_frame_tick) + 1);
    return rest ? rest->value << 16 : 0;
}

void proof_half_command(int step)
{
    const struct chance *half = run->proof ? chance('h', run->proof->sounds - 1) : NULL;
    if (half && half->value == (uint32_t)step) run_frame();
}

static int chance_of_channel(char kind, int channel)
{
    const struct proof *proof = run->proof;
    for (size_t i = 0; proof && i < proof->chance_count; i++)
        if (proof->chances[i].kind == kind && proof->chances[i].at == CELL(uint32_t, game_frame_tick) && proof->chances[i].value == (uint32_t)channel)
            return 1;
    return 0;
}

int proof_lost(int channel) { return chance_of_channel('o', channel); }
int proof_kept(int channel) { return chance_of_channel('k', channel); }

int duck_run_prove(struct duck_run *self, const struct duck_proof *given)
{
    struct proof *proof = calloc(1, sizeof *proof);
    if (!proof) return 0;
    self->proof = proof;
    proof->given = *given;
    if (given->seed_count) {
        proof->seeds = malloc(given->seed_count * sizeof *proof->seeds);
        if (!proof->seeds) return 0;
        memcpy(proof->seeds, given->seeds, given->seed_count * sizeof *proof->seeds);
    }
    return (!given->pace || read_pace(proof, given->pace)) && (!given->hardware || read_chances(proof, given->hardware));
}

void proof_release(void)
{
    if (!run->proof) return;
    free(run->proof->seeds);
    free(run->proof->pace);
    free(run->proof->chances);
    free(run->proof);
}

/* ---- the original's pace ---- */
int proof_paced(void) { return run->proof && run->proof->pace_next < run->proof->pace_count; }

static int ahead(void)                              /* frames until the original's next poll or sound */
{
    return (int16_t)(run->proof->pace[run->proof->pace_next].tick - TICK);
}

/* A wait never runs past the original's next poll or sound: Delay counts the running frame and
   WaitBOVP returns at once below the picture, so on the original either can end in its own frame. */
int proof_behind(void) { return proof_paced() && ahead() <= 0; }

static void keep_pace(int sound, uint32_t value)
{
    struct proof *proof = run->proof;
    if (!proof_paced()) return;
    if (proof->pace[proof->pace_next].sound != sound || proof->pace[proof->pace_next].value != value) {
        platform_fault("the original did something else here");
        return;
    }
    while (ahead() > 0) run_frame();
    if (ahead() < 0) platform_fault("later than the original");
    paula_reach(proof->pace[proof->pace_next].clocks);
    proof->pace_next++;
}

/* ---- what the run tells ---- */
void proof_time(const char *what, int value)
{
    if (run->proof && run->proof->given.timing)
        fprintf(run->proof->given.timing, "%u %u %s %x\n", run->frame, run->input, what, value);
}

void proof_poll(uint32_t input)
{
    if (!run->proof) return;
    keep_pace(0, input);
    if (run->proof->given.paula) fprintf(run->proof->given.paula, "poll %u\n", input);
    if (run->proof->given.timing) {
        fprintf(run->proof->given.timing, "%u %u poll", run->frame, input);
        for (int i = 0; i < WORK_KINDS; i++) fprintf(run->proof->given.timing, " %u", run->work_done[i]);
        fputc('\n', run->proof->given.timing);
    }
}

void proof_sound(uint16_t number)
{
    if (!run->proof) return;
    keep_pace(1, number);
    if (run->proof->given.paula) fprintf(run->proof->given.paula, "sound %04x\n", number);
    if (chance('s', run->proof->sounds++)) run_frame();
    if (run->proof->given.timing) fprintf(run->proof->given.timing, "%u %u sound %04x\n", run->frame, run->input, number);
}

void proof_tick(void)
{
    if (run->proof && run->proof->given.paula) fprintf(run->proof->given.paula, "tick %u\n", (uint16_t)(TICK + 1));
}

void proof_paula(uint32_t offset, uint32_t value, int block)
{
    enum { DMACON = 0x096, ADKCON = 0x09E, AUDIO = 0x0A0, AUDIO_END = 0x0E0 };
    if (run->proof && run->proof->given.paula && (offset == DMACON || offset == ADKCON || (offset >= AUDIO && offset < AUDIO_END)))
        fprintf(run->proof->given.paula, "%03X %04X%s\n", offset, value & 0xFFFF, block ? " block" : "");
}

int proof_seed(uint16_t *seed)
{
    struct proof *proof = run->proof;
    if (!proof || !proof->given.seed_count) return 0;
    if (proof->seed_next++ >= proof->given.seed_count) {
        platform_log("no recorded seed left at input step %u", run->input);
        return 0;
    }
    *seed = proof->seeds[proof->seed_next - 1];
    return 1;
}

size_t duck_run_seeds_missing(const struct duck_run *self)
{
    const struct proof *proof = self->proof;
    return proof && proof->seed_next > proof->given.seed_count ? proof->seed_next - proof->given.seed_count : 0;
}

int proof_strict(void)
{
    if (run->proof) run->proof->failed = 1;
    return run->proof && run->proof->given.strict;
}

int proof_failed(const struct duck_run *self) { return self->proof && self->proof->failed; }

/* The return addresses of the game code that polls: its functions keep frame pointers (-O0). */
void proof_callers(const void *from)
{
#ifdef _WIN32
    const uint32_t *top = ((NT_TIB *)NtCurrentTeb())->StackBase, *frame = from;
    int n = 0;
    if (!run->proof || !run->proof->given.callers) return;
    while (n < 11 && frame + 1 < top && frame[1]) {
        run->proof->callers[n++] = frame[1];
        if ((const uint32_t *)(uintptr_t)frame[0] <= frame) break;
        frame = (const uint32_t *)(uintptr_t)frame[0];
    }
    run->proof->callers[n] = 0;
#else
    (void)from;
#endif
}

const uint32_t *duck_run_callers(const struct duck_run *self) { return self->proof->callers; }

/* ---- the state ---- */
void duck_run_act(struct duck_run *self, struct duck_action action)
{
    run_bind(self);
    run_apply(action);
}

const void *duck_run_state(const struct duck_run *self, size_t *size) { *size = DATA_BYTES; return self->data; }

int duck_run_peek(const struct duck_run *self, uint32_t address, void *bytes, uint32_t size)
{
    for (int i = 0; i < self->region_count; i++)
        if (address >= self->regions[i].start && address - self->regions[i].start + size <= self->regions[i].end - self->regions[i].start) {
            memcpy(bytes, (const void *)(uintptr_t)address, size);
            return 1;
        }
    return 0;
}

void duck_run_layout(const struct duck_run *self, FILE *out)
{
    fprintf(out, "{\"data_base\": %u, \"data_size\": %u, \"arena_base\": %u, \"arena_size\": %u, \"regions\": [",
            (uint32_t)(uintptr_t)self->data, DATA_BYTES, (uint32_t)(uintptr_t)self->arena, ARENA_BYTES);
    for (int i = 0; i < self->region_count; i++)
        fprintf(out, "%s[%u, %u]", i ? ", " : "", self->regions[i].start, self->regions[i].end - self->regions[i].start);
    fputs("]", out);
#ifdef _WIN32
    {   /* the program itself: where the game's literals and code addresses lie */
        const uint8_t *image = (const uint8_t *)GetModuleHandleA(NULL);
        const IMAGE_NT_HEADERS *pe = (const IMAGE_NT_HEADERS *)(image + ((const IMAGE_DOS_HEADER *)image)->e_lfanew);
        fprintf(out, ", \"image\": [%u, %u]", (uint32_t)(uintptr_t)image, (uint32_t)pe->OptionalHeader.SizeOfImage);
    }
#endif
    fputs("}\n", out);
}

void duck_run_planes(const struct duck_run *self, FILE *out)
{
    /* InitAV's two bitmaps, the one switch_display_buffer showed last, and the palette it set */
    enum { BITMAPS = CELL_screen_bitmap_1, BITMAP_BYTES = 40, PLANE_BYTES = DUCK_WIDTH / 8 * DUCK_HEIGHT };
    const uint8_t *shown = self->data + BITMAPS + ((self->data[CELL_screen_bitmap_index] ^ 1) & 1) * BITMAP_BYTES;
    const uint16_t *colours = *(const uint16_t *const *)(self->data + CELL_screen_palette_words);
    for (int i = 0; i < DUCK_COLOURS; i++) { fputc(colours[i] >> 8, out); fputc(colours[i] & 255, out); }
    for (int plane = 0; plane < 5; plane++)
        fwrite(*(const uint8_t *const *)(shown + 8 + 4 * plane), 1, PLANE_BYTES, out);
}
