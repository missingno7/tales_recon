/* run.c - a run: its thread, its clock, its waits and its input (include/duck_run.h).

   The game is a program that waits in the middle of its functions, so it keeps a thread of its own.
   The thread and its caller hand the work to each other: duck_run_advance lets the thread go and
   sleeps until it comes back, which it does at a wait when the time is used up (park). So the
   threads of all runs never execute together, and `run` names the one that does. */
#include "run.h"

#include <stdarg.h>
#include <stdlib.h>
#include <string.h>

struct duck_run *run;
char *game_data, *game_tables;                      /* run->data and run->tables, for the generated code */

FILE *platform_log_file;

void platform_log(const char *format, ...)
{
    va_list args;
    if (!platform_log_file) return;
    va_start(args, format);
    vfprintf(platform_log_file, format, args);
    fputc('\n', platform_log_file);
    fflush(platform_log_file);
    va_end(args);
}

void run_bind(struct duck_run *next)
{
    run = next;
    game_data = (char *)next->data;
    game_tables = (char *)next->tables;
}

/* ---- the thread ---- */
static void hand_over(void)                         /* the mutex is held */
{
    run->working = 0;
    pthread_cond_broadcast(&run->changed);
}

/* Give the work back until more time comes. */
static void park(bool at_input)
{
    struct duck_run *self = run;
    pthread_mutex_lock(&self->mutex);
    self->at_input = at_input;
    hand_over();
    while (!self->working) pthread_cond_wait(&self->changed, &self->mutex);
    pthread_mutex_unlock(&self->mutex);
    run_bind(self);
    if (self->ending) run_end();
}

void run_end(void) { longjmp(run->end, 1); }

void platform_exit(int code)
{
    platform_log("game exit %d", code);
    run_end();
}

/* A verification failure (an access outside guest memory ...): logged always; a strict run ends. */
void platform_fault(const char *what)
{
    platform_log("FAULT at frame %u, input step %u: %s", run->frame, run->input, what);
    if (!run->error[0]) snprintf(run->error, sizeof run->error, "%s", what);
    if (proof_strict()) run_end();
}

extern int16_t _main(int32_t alen, char *aptr);

static void *run_thread(void *context)
{
    struct duck_run *self = context;
    pthread_mutex_lock(&self->mutex);
    while (!self->working) pthread_cond_wait(&self->changed, &self->mutex);
    pthread_mutex_unlock(&self->mutex);
    run_bind(self);
    if (!setjmp(self->end) && !self->ending) _main(0, "");
    pthread_mutex_lock(&self->mutex);
    self->done = 1;
    hand_over();
    pthread_mutex_unlock(&self->mutex);
    return NULL;
}

/* ---- what comes out ---- */
void run_event(const struct duck_event *event)
{
    if (run->event_count == run->event_room) {
        size_t room = run->event_room * 2 + 64;
        struct duck_event *events = realloc(run->events, room * sizeof *events);
        if (!events) return;
        run->events = events;
        run->event_room = room;
    }
    run->events[run->event_count] = *event;
    run->events[run->event_count].frame = run->frame;
    run->events[run->event_count++].input = run->input;
}

/* play_sound(number): the sound commands of the game (m68k_entry). */
void platform_sound(uint16_t number)
{
    proof_sound(number);
    run_event(&(struct duck_event){ .kind = DUCK_CUE, .value.sound = number });
}

/* The picture as the beam shows it, taken right after the VBlank servers, with the palette as
   colour cycling left it. Between two of these moments the game draws, so no other moment is safe. */
static void take_picture(void)
{
    const uint8_t *planes[5] = { 0 };
    int depth;
    if (!shown_planes(&depth, planes)) return;
    platform_palette(run->view, run->palette);
    for (int at = 0; at < DUCK_WIDTH * DUCK_HEIGHT; at += 8) {
        uint8_t *out = run->indices + at;
        memset(out, 0, 8);
        for (int plane = 0; plane < depth; plane++) {
            uint8_t bits = planes[plane] ? planes[plane][at / 8] : 0;
            for (int x = 0; x < 8; x++) out[x] |= (uint8_t)((bits >> (7 - x) & 1) << plane);
        }
    }
}

/* ---- the clock: one step per PAL frame (313 lines of 227 colour clocks). A step does, in
   order, what the Amiga did around a frame: Paula plays one frame of sound (its block interrupts
   run the audio driver), then the VBlank servers run (game_frame_tick, colour cycling, the
   driver's channel update). ---- */
void run_frame(void)
{
    if (run->frame == run->until) park(false);
    paula_frame();
    if (!run->forbidden)
        for (int i = 0; i < 4; i++) {
            const struct Interrupt *server = run->servers[5][i];
            if (!server || !server->is_Code) continue;
            proof_tick();
            run->cpu.d[1] = proof_rest();
            m68k_interrupt((uint32_t)(uintptr_t)server->is_Code, (uint32_t)(uintptr_t)server->is_Data, 0);
        }
    if (run->config.picture) take_picture();
    run->frame++;
}

/* The frames the A500 drew in since its last wait (work_time.c). */
static void work(void)
{
    int frames = platform_work_frames();
    if (proof_paced()) return;
    if (frames) proof_time("work", frames);
    for (; frames > 0; frames--) run_frame();
}

/* DOS Delay. */
int16_t Delay(int32_t given)
{
    int frames = given < 1 ? 1 : (int)given;
    work();
    proof_time("wait", frames);
    for (; frames > 0 && !proof_behind(); frames--) run_frame();
    run->waited = 1;
    return 0;
}

/* WaitBOVP: the end of a loop pass, at the first frame boundary after the pass's drawing. */
void platform_wait_pass(void)
{
    work();
    proof_time("pass", 1);
    if (!proof_behind()) run_frame();
    run->waited = 1;
}

/* One pass of a busy-wait on interrupt state (port_gen spin_waits): a frame passes, but the
   game did not wait for time itself. */
void platform_spin_frame(void) { work(); run_frame(); }

/* The game starts a sound, frees its samples and loads the next scene without a wait. The original's
   disk is slower than the sound; here the sound gets its time, a second at most. */
void platform_finish_sound(void)
{
    enum { LONGEST = 50 };
    for (int i = 0; i < LONGEST && CELL(uint32_t, audio_channel_0_stream) && !proof_behind(); i++) run_frame();
}

/* ---- input ---- */
void run_apply(struct duck_action action)
{
    if (action.kind != DUCK_KEY) {
        unsigned bit = 1u << action.kind;
        run->held = action.pressed ? run->held | bit : run->held & ~bit;
        return;
    }
    /* A key to the game's input handler (input.device, IND_ADDHANDLER): one InputEvent of class
       IECLASS_RAWKEY. The game reads ie_Code's low byte at offset 7, the 68000's byte order. */
    if (!run->input_handler) return;
    const struct Interrupt *handler = run->input_handler;
    memset(run->key_event, 0, sizeof run->key_event);
    run->key_event[4] = 1;
    run->key_event[7] = (uint8_t)(action.key | (action.pressed ? 0 : 128));
    m68k_interrupt((uint32_t)(uintptr_t)handler->is_Code, (uint32_t)(uintptr_t)handler->is_Data,
                   (uint32_t)(uintptr_t)run->key_event);
}

static void apply_queue(void)
{
    unsigned touched = 0;
    int taken = 0;
    while (taken < run->queued) {
        struct duck_action action = run->queue[taken];
        if (action.kind != DUCK_KEY) {
            if (touched & 1u << action.kind) break;     /* for the next read */
            touched |= 1u << action.kind;
        }
        run_apply(action);
        run_event(&(struct duck_event){ .kind = DUCK_ACTION, .value.action = action });
        taken++;
    }
    run->queued -= taken;
    memmove(run->queue, run->queue + taken, (size_t)run->queued * sizeof run->queue[0]);
}

/* Input steps (poll frames in docs/sdl3-port.md): the steps of the game's input reading. A poll
   starts a new one when the game has waited for time (Delay, WaitBOVP) since the current one began,
   or when it polled in the frame just before (a loop polling every frame while it waits for a sound).
   Work that spans frames on the 68000 - drawing, decompressing, loading - does not start one on either
   machine, so inputs and state dumps timed in input steps mean the same step of the game on the
   original and here (tools/game_boot.py counts them the same way). */
static void read_input(void)
{
    int fresh;
    if (run->input && run->input_frame == run->frame) return;
    fresh = run->waited || run->input_frame + 1 == run->frame || run->input == 0;
    if (fresh) proof_poll(run->input + 1);
    run->input_frame = run->frame;
    if (!fresh) return;                             /* the same step continues */
    run->waited = 0;
    run->input++;
    if (run->config.stop_at_input) park(true);
    apply_queue();
}

/* Every call of the game's input poll passes here first (port_gen: POLL_PASS, one `site` per
   call in the source). When a site polls again and no frame has passed since its last poll,
   the code around it is a loop whose pass did not wait for time: it busy-waits for input
   (confirm_quit_game until Y or N, pause_game until P, ov07's wait for the fire button's release,
   the investment menu and trade screen while idle). On the A500 frames pass while such a loop
   spins and the input handler delivers keys between them; here such a pass waits one frame. */
void platform_input_pass(int site)
{
    proof_callers(__builtin_frame_address(0));
    if (run->poll_sites[site] == run->frame + 1) run_frame();
    run->poll_sites[site] = run->frame + 1;
}

/* The three hardware registers the recovered C reads by address (port_gen hardware_reads), by what
   they mean to it, and the word at address 6, which it reads through a pointer nobody set. */
uint16_t amiga_read16(uint32_t address)
{
    enum { FIRE_BUTTON = 0xBFE0FE, JOYSTICK = 0xDFF00C, BEAM = 0xDFF004 };
    unsigned held = run->held;
    int up = held >> DUCK_UP & 1, down = held >> DUCK_DOWN & 1, left = held >> DUCK_LEFT & 1, right = held >> DUCK_RIGHT & 1;
    switch (address) {
    case FIRE_BUTTON:                               /* bit 7, 0 when pressed; the poll reads it first */
        read_input();
        return run->held >> DUCK_FIRE & 1 ? 0xFF7F : 0xFFFF;
    case JOYSTICK:                                  /* two counters whose bits the stick sets by pairs */
        return (uint16_t)((up ^ left) << 8 | left << 9 | (down ^ right) | right << 1);
    case BEAM: {                                    /* seed_random adds game_frame_tick to it */
        /* Bit 15 is set in every frame of a picture without interlace, bit 0 below line 255. */
        uint16_t beam = (uint16_t)(0x8000 | (run->config.chance & 1)), seed;
        if (proof_seed(&seed)) beam = (uint16_t)(seed - CELL(uint32_t, game_frame_tick));
        run_event(&(struct duck_event){ .kind = DUCK_SEED, .value.seed = (uint16_t)(beam + CELL(uint32_t, game_frame_tick)) });
        return beam;
    }
    default:
        return (uint16_t)m68k_rd16(address);
    }
}

/* ---- the interface ---- */
struct duck_run *duck_run_create(const struct duck_config *config)
{
    struct duck_run *made = calloc(1, sizeof *made), *before = run;
    pthread_attr_t attributes;
    if (!made) return NULL;
    made->config = *config;
    made->config.disks = NULL; made->config.font = NULL;
    if (config->font) memcpy(made->font, config->font, sizeof made->font);
    run_bind(made);
    data_hunk_init(made->data);
    m68k_memory(made->data, DATA_BYTES, 0);
    m68k_memory(made->key_event, sizeof made->key_event, 0);
    m68k_memory(made->libraries, sizeof made->libraries, 0);
    m68k_big_endian(made->stack, sizeof made->stack);
    asm_tables_init();
    arena_init();
    paula_init();
    guard_init();
    for (size_t i = 0; i < config->disk_count; i++) adf_mount(NULL, config->disks[i]);
    dos_init();
    pthread_mutex_init(&made->mutex, NULL);
    pthread_cond_init(&made->changed, NULL);
    pthread_attr_init(&attributes);
    pthread_attr_setstacksize(&attributes, 4u << 20);
    made->started = made->volume_count >= 2 && !pthread_create(&made->thread, &attributes, run_thread, made);
    pthread_attr_destroy(&attributes);
    if (before) run_bind(before);
    if (!made->started) { duck_run_destroy(made); return NULL; }
    return made;
}

static void let_work(struct duck_run *self)
{
    pthread_mutex_lock(&self->mutex);
    if (!self->done) {
        self->working = 1;
        pthread_cond_broadcast(&self->changed);
        while (self->working) pthread_cond_wait(&self->changed, &self->mutex);
    }
    pthread_mutex_unlock(&self->mutex);
}

void duck_run_advance(struct duck_run *self, uint32_t frames, const struct duck_action *actions, size_t count,
                      struct duck_frame *out)
{
    for (size_t i = 0; i < count && self->queued < QUEUED_ACTIONS; i++) self->queue[self->queued++] = actions[i];
    self->event_count = self->sample_count = 0;
    self->until = self->frame + frames;
    let_work(self);
    *out = (struct duck_frame){
        .status = proof_failed(self) ? DUCK_FAILED : self->done ? DUCK_FINISHED : DUCK_WAITING,
        .at_input = self->at_input, .frame = self->frame, .input = self->input,
        .indices = self->config.picture ? self->indices : NULL, .palette = self->palette,
        .events = self->events, .event_count = self->event_count,
        .samples = self->samples, .sample_count = self->sample_count,
        .error = self->error[0] ? self->error : NULL,
    };
}

void duck_run_destroy(struct duck_run *self)
{
    if (!self) return;
    if (self->started) {
        self->ending = 1;
        let_work(self);
        pthread_join(self->thread, NULL);
    }
    pthread_cond_destroy(&self->changed);
    pthread_mutex_destroy(&self->mutex);
    run_bind(self);
    adf_release();
    proof_release();
    run = NULL;
    free(self->events);
    free(self->samples);
    free(self);
}
