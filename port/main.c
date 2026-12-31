/* main.c - the SDL3 side of the port: window, presentation, input, the game's clock (one
   tick per PAL frame), record/replay, the game thread and the OS state the emulation keeps
   (interrupt servers, Forbid).

   ducktales [--data DIR] [--log] [--wav FILE] [--headless] [--strict] [--ticks N]
             [--record FILE] [--replay FILE] [--dump DIR:FROM:EVERY] [--shot FILE.bmp:TICK ...]
             [--pictures N] [--font FILE] [--timing FILE] [--control]
   Exit status 3: a verification fault (platform_fault) happened; --strict stops at the first.
   DIR holds the two original disk images (any *.adf; mounted under their volume names,
   DT1 and DT2). docs/sdl3-port.md describes the design. */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "amiga.h"
#include "os.h"
#include "m68k.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#endif
#include <setjmp.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define WIDTH 320
#define HEIGHT 200
#define FRAME_NS 20031800u                          /* a PAL frame: 71051 / 3546895 Hz */

static FILE *log_file;
static volatile int forbidden, quitting, game_done;
static const struct View *current_view;
static void *servers[8][4];                         /* AddIntServer chains, per number */
static void *vectors[16];                           /* SetIntVector */
static void *input_handler;
static uint16_t joy1dat;                            /* what the game reads, per tick */
static int fire_down;
static jmp_buf game_exit;
static struct { char path[512]; uint32_t tick; } shots[32];
static int shot_count, headless, strict, failed;
static uint32_t tick, end_tick;                     /* frames since start; 0: no end */
/* Poll frames: the steps of the game's input reading. A poll starts a new one when the game
   has waited for time (Delay, WaitBOVP) since the current one began, or when it polled in the
   frame just before (a loop polling every frame while it waits for a sound). Work that spans
   frames on the 68000 - drawing, decompressing, loading - takes the port no frames, and on
   neither machine does it start a poll frame, so inputs, dumps and the end of a replay timed
   in poll frames mean the same game step on the original and on the port (docs/sdl3-port.md;
   tools/game_boot.py counts them the same way). */
static uint32_t poll_frames, polled_tick = UINT32_MAX;
static int waited;                                  /* a Delay or WaitBOVP since the last poll frame */
static uint32_t replay_end;                         /* poll frame at which a replay ends */
static Uint64 start_ns;

/* Live input, written by the main thread and taken by the game thread once per tick. */
static SDL_Mutex *input_lock;
static uint16_t live_joy;
static int live_fire;
static uint8_t key_queue[64];
static int key_head, key_tail;

/* Record/replay: every external input the game receives, in order (docs/sdl3-port.md). */
static FILE *record_file;
static struct input { uint32_t tick; char kind; uint16_t value; } *replay;   /* kind j f k b l */
static size_t replay_count, replay_next;
static uint16_t *seeds;
static size_t seed_count, seed_next;
static int replaying, controlled;
static uint32_t control_chain[12];                  /* --control: the code that polls, callers outwards */

static FILE *timing_file;                           /* --timing FILE: "TICK POLL what value" for polls, waits, sounds */

/* State dumps: the DATA/BSS hunk (host order, original offsets) at the first poll of every
   EVERY-th poll frame from FROM. */
static char dump_dir[512];
static uint32_t dump_from, dump_every;
extern char amiga_data_hunk[];
extern const uint32_t amiga_data_hunk_size;
static int own_font;                                /* --font: the glyphs were given */
static uint32_t pictures_every;                     /* --pictures N: the shown planes into dump_dir */

uint8_t platform_font8x8[256][8];

void platform_log(const char *format, ...)
{
    va_list args;
    va_start(args, format);
    if (log_file) { vfprintf(log_file, format, args); fputc('\n', log_file); fflush(log_file); }
    va_end(args);
}

void platform_unimplemented(const char *name)
{
    static const char *seen[256];
    for (int i = 0; i < 256; i++) {
        if (seen[i] == name) return;
        if (!seen[i]) { seen[i] = name; platform_log("not implemented yet: %s", name); return; }
    }
}

const struct View *platform_view(void) { return current_view; }
void platform_set_view(const struct View *view) { current_view = view; }
void platform_forbid(int on) { forbidden = on; }

void platform_add_server(int number, void *interrupt)
{
    for (int i = 0; i < 4; i++) if (!servers[number & 7][i]) { servers[number & 7][i] = interrupt; break; }
    platform_log("AddIntServer %d", number);
}
void platform_remove_server(int number, void *interrupt)
{
    for (int i = 0; i < 4; i++) if (servers[number & 7][i] == interrupt) servers[number & 7][i] = NULL;
}
void *platform_set_vector(int number, void *interrupt)
{
    void *previous = vectors[number & 15];
    vectors[number & 15] = interrupt;
    return previous;
}
void *platform_vector(int number) { return vectors[number & 15]; }
void platform_input_handler(void *interrupt) { input_handler = interrupt; }

/* Call an interrupt's code: translated 68000 code (a code key, m68k.h) with a1 = is_Data,
   or a C function of the port. Returns d0. */
static uint32_t call_interrupt(const struct Interrupt *is, uint32_t a0)
{
    uint32_t code = (uint32_t)(uintptr_t)is->is_Code;
    if (m68k_is_code(code)) return m68k_interrupt(code, (uint32_t)(uintptr_t)is->is_Data, a0);
    return (uint32_t)((int32_t (*)(void))is->is_Code)();
}

/* Keys to the game's input handler (input.device, IND_ADDHANDLER): one InputEvent per key,
   class IECLASS_RAWKEY, the Amiga raw key code (bit 7 set on release) in ie_Code. The game
   reads ie_Code's low byte at offset 7 - the 68000's byte order - so the event is laid out
   in that view: next pointer, class, subclass, then the code's high and low byte. */
static uint8_t amiga_key(SDL_Scancode s)
{
    static const struct { SDL_Scancode s; uint8_t code; } map[] = {
        { SDL_SCANCODE_GRAVE, 0x00 }, { SDL_SCANCODE_MINUS, 0x0B }, { SDL_SCANCODE_EQUALS, 0x0C },
        { SDL_SCANCODE_BACKSLASH, 0x0D }, { SDL_SCANCODE_LEFTBRACKET, 0x1A }, { SDL_SCANCODE_RIGHTBRACKET, 0x1B },
        { SDL_SCANCODE_SEMICOLON, 0x29 }, { SDL_SCANCODE_APOSTROPHE, 0x2A }, { SDL_SCANCODE_COMMA, 0x38 },
        { SDL_SCANCODE_PERIOD, 0x39 }, { SDL_SCANCODE_SLASH, 0x3A }, { SDL_SCANCODE_SPACE, 0x40 },
        { SDL_SCANCODE_BACKSPACE, 0x41 }, { SDL_SCANCODE_TAB, 0x42 }, { SDL_SCANCODE_KP_ENTER, 0x43 },
        { SDL_SCANCODE_RETURN, 0x44 }, { SDL_SCANCODE_ESCAPE, 0x45 }, { SDL_SCANCODE_DELETE, 0x46 },
        { SDL_SCANCODE_UP, 0x4C }, { SDL_SCANCODE_DOWN, 0x4D }, { SDL_SCANCODE_RIGHT, 0x4E }, { SDL_SCANCODE_LEFT, 0x4F },
        { SDL_SCANCODE_LSHIFT, 0x60 }, { SDL_SCANCODE_RSHIFT, 0x61 }, { SDL_SCANCODE_CAPSLOCK, 0x62 },
        { SDL_SCANCODE_LCTRL, 0x63 }, { SDL_SCANCODE_LALT, 0x64 }, { SDL_SCANCODE_RALT, 0x65 },
        { SDL_SCANCODE_KP_0, 0x0F }, { SDL_SCANCODE_KP_1, 0x1D }, { SDL_SCANCODE_KP_2, 0x1E }, { SDL_SCANCODE_KP_3, 0x1F },
        { SDL_SCANCODE_KP_4, 0x2D }, { SDL_SCANCODE_KP_5, 0x2E }, { SDL_SCANCODE_KP_6, 0x2F },
        { SDL_SCANCODE_KP_7, 0x3D }, { SDL_SCANCODE_KP_8, 0x3E }, { SDL_SCANCODE_KP_9, 0x3F },
        { SDL_SCANCODE_KP_PERIOD, 0x3C }, { SDL_SCANCODE_KP_MINUS, 0x4A },
    };
    static const char rows[4][13] = { "1234567890", "qwertyuiop", "asdfghjkl", "zxcvbnm" };
    static const uint8_t row_start[4] = { 0x01, 0x10, 0x20, 0x31 };
    SDL_Keycode key = SDL_GetKeyFromScancode(s, SDL_KMOD_NONE, false);
    for (size_t i = 0; i < sizeof map / sizeof map[0]; i++) if (map[i].s == s) return map[i].code;
    if (s >= SDL_SCANCODE_F1 && s <= SDL_SCANCODE_F10) return (uint8_t)(0x50 + (s - SDL_SCANCODE_F1));
    for (int r = 0; r < 4; r++) {
        const char *at = strchr(rows[r], (int)key);
        if (key && key < 128 && at) return (uint8_t)(row_start[r] + (at - rows[r]));
    }
    return 0xFF;
}

/* Raw key code to the game's input handler: one InputEvent of class IECLASS_RAWKEY. */
static void deliver_key(uint8_t code)
{
    static uint8_t event[22];                          /* struct InputEvent, guest memory */
    static int registered;
    if (!input_handler) return;
    if (!registered) { registered = 1; m68k_memory(event, sizeof event, 0); }
    memset(event, 0, sizeof event);
    event[4] = 1;                                      /* ie_Class = IECLASS_RAWKEY */
    event[7] = code;                                   /* ie_Code, low byte (bit 7: release) */
    call_interrupt((const struct Interrupt *)input_handler, (uint32_t)(uintptr_t)event);
}

uint16_t platform_joystick(void) { return joy1dat; }
int platform_fire(void) { return fire_down; }

/* VPOSR, read only by seed_random (resident_F_4676), which stores VPOSR + game_frame_tick as
   the RNG state: bit 15 LOF (set: PAL non-interlaced frames are long frames), bit 0 V8 (the
   beam is on line 256-312), the OCS Agnus ID bits 0. The seed is therefore 0x8000 +
   game_frame_tick, plus one bit of beam position; the original's recorded seeds fit this
   (docs/sdl3-port.md). It is the one input that depends on the machine's timing, so the log
   holds the seed itself: replay returns the seed minus the game clock, record writes the sum.
   Live: V8 from where a PAL frame would be on the host clock. */
#define GAME_FRAME_TICK (*(uint32_t *)(amiga_data_hunk + 0xB1EC))   /* G_h01_B1EC */

uint16_t platform_vposr(void)
{
    uint16_t vposr = (uint16_t)(0x8000 | (SDL_GetTicksNS() % FRAME_NS * 313u / FRAME_NS >= 256));
    if (replaying) {
        if (seed_next < seed_count) vposr = (uint16_t)(seeds[seed_next++] - GAME_FRAME_TICK);
        else {
            seed_next = seed_count + 1;
            platform_log("replay: no seed left at poll frame %u", poll_frames);
        }
    }
    if (controlled && (!replaying || seed_next > seed_count)) vposr = 0x8000;   /* no host clock in a controlled run */
    if (record_file) fprintf(record_file, "%u seed %04x\n", poll_frames, (uint16_t)(vposr + GAME_FRAME_TICK));
    return vposr;
}

/* A verification failure (an access outside guest memory ...): logged always; with --strict
   the run ends and the program exits with status 3, so a replay test cannot pass over it. */
void platform_fault(const char *what)
{
    platform_log("FAULT at tick %u, poll frame %u: %s", tick, poll_frames, what);
    failed = 1;
    if (strict) longjmp(game_exit, 1);
}

/* Game events worth comparing with the original - the sound commands the game issues - go
   into the record log as "POLL sound HEX" lines; replay ignores them. */
void platform_event(const char *what, uint32_t value)
{
    if (timing_file) fprintf(timing_file, "%u %u %s %04x\n", tick, poll_frames, what, value);
    if (record_file) fprintf(record_file, "%u %s %04x\n", poll_frames, what, value);
}

void platform_exit(int code)
{
    platform_log("game exit %d", code);
    longjmp(game_exit, 1);
}

static void apply_input(char kind, uint16_t value)
{
    if (kind == 'j' && value == joy1dat) return;
    if (kind == 'f' && (int)value == fire_down) return;
    if (record_file)
        fprintf(record_file, "%u %s %04x\n", poll_frames,
                kind == 'j' ? "joy" : kind == 'f' ? "fire" : kind == 'l' ? "late" : kind == 'b' ? "busy" : "key", value);
    if (kind == 'j') joy1dat = value;
    else if (kind == 'f') fire_down = value;
    else deliver_key((uint8_t)value);
}

/* The inputs of this poll frame: the replay log, or what the main thread collected. */
static void sample_inputs(void)
{
    uint8_t keys[64];
    int count = 0;
    uint16_t joy;
    int fire;
    if (replaying) {
        while (replay_next < replay_count && replay[replay_next].tick <= poll_frames &&
               !((replay[replay_next].kind == 'l' || replay[replay_next].kind == 'b') && replay[replay_next].tick == poll_frames)) {
            apply_input(replay[replay_next].kind, replay[replay_next].value);
            replay_next++;
        }
        return;
    }
    SDL_LockMutex(input_lock);
    joy = live_joy; fire = live_fire;
    while (key_tail != key_head) { keys[count++] = key_queue[key_tail]; key_tail = (key_tail + 1) & 63; }
    SDL_UnlockMutex(input_lock);
    apply_input('j', joy);
    apply_input('f', (uint16_t)fire);
    for (int i = 0; i < count; i++) apply_input('k', keys[i]);
}

/* Replayed keys that came after their poll frame began: into the ring, to be read next. */
static void keys_within(char kind)
{
    while (replay_next < replay_count && replay[replay_next].kind == kind && replay[replay_next].tick <= poll_frames)
        apply_input(kind, replay[replay_next++].value);
}

static void render(uint32_t *pixels);

static void save_shot(const char *path)
{
    static uint32_t pixels[WIDTH * HEIGHT];
    SDL_Surface *picture;
    render(pixels);
    picture = SDL_CreateSurfaceFrom(WIDTH, HEIGHT, SDL_PIXELFORMAT_ARGB8888, pixels, WIDTH * 4);
    SDL_SaveBMP(picture, path);
    SDL_DestroySurface(picture);
}

static void dump_state(void)
{
    static int layout_written;
    if (!layout_written) {
        /* Where the guest memory lies, so pointers in the dumps can be compared through what
           they point at (an offset in the DATA hunk) instead of their host addresses. */
        char path[600];
        uint32_t arena_size;
        const void *arena = amiga_arena(&arena_size);
        FILE *layout;
        snprintf(path, sizeof path, "%s/state-layout.json", dump_dir);
        if ((layout = fopen(path, "w"))) {
            uint32_t start, size;
            fprintf(layout, "{\"data_base\": %u, \"data_size\": %u, \"arena_base\": %u, \"arena_size\": %u, \"regions\": [",
                    (uint32_t)(uintptr_t)amiga_data_hunk, amiga_data_hunk_size,
                    (uint32_t)(uintptr_t)arena, arena_size);
            for (int i = 0; m68k_region_info(i, &start, &size); i++)
                fprintf(layout, "%s[%u, %u]", i ? ", " : "", start, size);
            fputs("]", layout);
#ifdef _WIN32
            {   /* the program itself: where the game's literals and code addresses lie */
                const uint8_t *image = (const uint8_t *)GetModuleHandleA(NULL);
                const IMAGE_NT_HEADERS *pe = (const IMAGE_NT_HEADERS *)(image + ((const IMAGE_DOS_HEADER *)image)->e_lfanew);
                fprintf(layout, ", \"image\": [%u, %u]", (uint32_t)(uintptr_t)image, (uint32_t)pe->OptionalHeader.SizeOfImage);
            }
#endif
            fputs("}\n", layout);
            fclose(layout);
        }
        layout_written = 1;
    }
    {
        char path[600];
        FILE *data, *index;
        snprintf(path, sizeof path, "%s/state.bin", dump_dir);
        data = fopen(path, "ab");
        snprintf(path, sizeof path, "%s/state-index.jsonl", dump_dir);
        index = fopen(path, "ab");
        if (data && index) {
            long offset;
            fseek(data, 0, SEEK_END);
            offset = ftell(data);
            fwrite(amiga_data_hunk, 1, amiga_data_hunk_size, data);
            fprintf(index, "{\"poll\": %u, \"frame\": %u, \"offset\": %ld, \"size\": %u}\n",
                    poll_frames, tick, offset, amiga_data_hunk_size);
        }
        if (data) fclose(data);
        if (index) fclose(index);
    }
}

/* The picture on screen as tools/game_boot.py --pictures takes it from the original: the 32
   colour words the game last set (big-endian here) and the five planes of the bitmap
   switch_display_buffer showed last. */
static void dump_picture(void)
{
    enum { BITMAPS = 0x2EC0, BITMAP_SIZE = 0x28, INDEX = 0x5390, PALETTE = 0x5392, PLANE_BYTES = 320 / 8 * 200 };
    const char *shown = amiga_data_hunk + BITMAPS + ((amiga_data_hunk[INDEX] ^ 1) & 1) * BITMAP_SIZE;
    const uint16_t *colours = *(const uint16_t **)(amiga_data_hunk + PALETTE);
    char path[600];
    FILE *data, *index;
    snprintf(path, sizeof path, "%s/pictures.bin", dump_dir);
    data = fopen(path, "ab");
    snprintf(path, sizeof path, "%s/pictures-index.jsonl", dump_dir);
    index = fopen(path, "ab");
    if (data && index) {
        fseek(data, 0, SEEK_END);
        fprintf(index, "{\"poll\": %u, \"offset\": %ld}\n", poll_frames, ftell(data));
        for (int i = 0; i < 32; i++) { fputc(colours[i] >> 8, data); fputc(colours[i] & 255, data); }
        for (int plane = 0; plane < 5; plane++)
            fwrite(*(const uint8_t **)(shown + 8 + 4 * plane), 1, PLANE_BYTES, data);
    }
    if (data) fclose(data);
    if (index) fclose(index);
}

/* --control: a program at the other end of stdin/stdout plays (tools/route_pilot.py). At every
   poll frame, after the replayed prefix if there is one, it gets "poll N tick T" and the return
   addresses of the code that polls, then sends lines: "data" (its size, then the DATA/BSS hunk) and
   "peek ADDRESS SIZE" are answered with the bytes, "shot FILE" saves the picture, "joy HEX",
   "fire 0|1" and "key HEX" are this poll frame's inputs, "go" runs on, "quit" ends the run.
   The inputs go into the --record log like any other, so the run replays without its pilot. */
static void take_orders(void)
{
    char line[600], text[512];
    unsigned a, b;
    printf("poll %u tick %u", poll_frames, tick);
    for (int i = 0; i < 12 && control_chain[i]; i++) printf(" %x", control_chain[i]);
    putchar('\n');
    for (fflush(stdout); fgets(line, sizeof line, stdin); fflush(stdout)) {
        if (!strncmp(line, "go", 2)) return;
        if (!strncmp(line, "quit", 4)) break;
        if (!strncmp(line, "data", 4)) {
            printf("data %u\n", amiga_data_hunk_size);
            fwrite(amiga_data_hunk, 1, amiga_data_hunk_size, stdout);
        }
        else if (sscanf(line, "peek %x %u", &a, &b) == 2) {
            uint32_t start, size, i = 0;
            while (m68k_region_info((int)i, &start, &size) && !(a >= start && a - start + b <= size)) i++;
            if (m68k_region_info((int)i, &start, &size)) fwrite((const void *)(uintptr_t)a, 1, b, stdout);
            else while (b--) putchar(0);
        }
        else if (sscanf(line, "shot %511[^\r\n]", text) == 1) save_shot(text);
        else if (sscanf(line, "joy %x", &a) == 1) apply_input('j', (uint16_t)a);
        else if (sscanf(line, "fire %x", &a) == 1) apply_input('f', (uint16_t)a);
        else if (sscanf(line, "key %x", &a) == 1) apply_input('k', (uint16_t)a);
    }
    longjmp(game_exit, 1);
}

/* The return addresses of the game code that polls: its functions keep frame pointers (-O0). */
static void note_callers(const uint32_t *frame)
{
#ifdef _WIN32
    const uint32_t *top = ((NT_TIB *)NtCurrentTeb())->StackBase;
    int n = 0;
    while (n < 11 && frame + 1 < top && frame[1]) {
        control_chain[n++] = frame[1];
        if ((const uint32_t *)(uintptr_t)frame[0] <= frame) break;
        frame = (const uint32_t *)(uintptr_t)frame[0];
    }
    control_chain[n] = 0;
#endif
}

/* Called by the game's input poll before it reads the
   joystick: the first poll of a frame starts a poll frame, which takes that frame's inputs and
   is a checkpoint - the state as the game is about to read its input. */
static void frame(void);

void platform_poll(void)
{
    int fresh;
    if (polled_tick == tick) return;
    fresh = waited || polled_tick + 1 == tick || poll_frames == 0;
    polled_tick = tick;
    if (!fresh) return;                             /* the same poll frame continues */
    waited = 0;
    if (replay_end && poll_frames >= replay_end && !controlled) longjmp(game_exit, 1);
    poll_frames++;
    if (timing_file) {
        fprintf(timing_file, "%u %u poll", tick, poll_frames);
        for (int i = 0; i < WORK_KINDS; i++) fprintf(timing_file, " %u", work_done[i]);
        fputc('\n', timing_file);
    }
    if (controlled && poll_frames > replay_end) take_orders();
    else sample_inputs();
    if (dump_every && poll_frames >= dump_from && (poll_frames - dump_from) % dump_every == 0) dump_state();
    if (pictures_every && poll_frames % pictures_every == 0) dump_picture();
    if (replaying) keys_within('b');                /* taken by a later poll of the same poll frame */
}

/* Every call of the game's input poll passes here first (port_gen: POLL_PASS, one `site` per
   call in the source). When a site polls again and no frame has passed since its last poll,
   the code around it is a loop whose pass did not wait for time (Delay, WaitBOVP):
   it busy-waits for input (confirm_quit_game until Y or N, pause_game until P, ov07's wait
   for the fire button's release, the investment menu and trade screen while idle). On the
   A500 frames pass while such a loop spins and the input handler delivers keys between them;
   here time passes only when the game waits, so that pass waits one frame. A pass that
   waited (Delay, WaitBOVP) is unaffected. */
void platform_input_pass(uint32_t *site)
{
    if (controlled) note_callers(__builtin_frame_address(0));
    if (*site == tick + 1) frame();
    *site = tick + 1;
}

/* Screenshots and the end of the run, at tick boundaries. */
static void checkpoint(void)
{
    for (int i = 0; i < shot_count; i++)
        if (shots[i].tick == tick) save_shot(shots[i].path);
    if (end_tick && tick >= end_tick) quitting = 1;
}

/* ---- the game's clock: one tick per PAL frame (313 lines of 227 colour clocks), run on
   the game thread whenever the game waits for time (Delay, WaitBOVP). A tick runs, in
   order, what the Amiga did around a frame: Paula plays one frame of sound (its block
   interrupts run the audio driver), the VBlank servers run (game_frame_tick, colour
   cycling, the driver's channel update), and the inputs of the new frame are taken. One
   thread does all of it, so a run is a function of its recorded inputs. ---- */
/* The picture of a frame, as the beam shows it: taken on the game's clock right after the
   VBlank servers (the palette as colour cycling left it), while the game waits. The window
   shows only these; drawing it from the live bitmap at any moment showed half-drawn states -
   sprites erased before their redraw, a new palette over the old picture. */
static SDL_Mutex *picture_lock;
static uint32_t picture[WIDTH * HEIGHT];

static void take_picture(void)
{
    static uint32_t pixels[WIDTH * HEIGHT];
    render(pixels);
    SDL_LockMutex(picture_lock);
    memcpy(picture, pixels, sizeof picture);
    SDL_UnlockMutex(picture_lock);
}

static void frame(void)
{
    if (quitting) longjmp(game_exit, 1);
    if (replaying) keys_within('l');                /* taken while the game waits, before it empties the ring */
    paula_frame();
    if (!forbidden)
        for (int i = 0; i < 4; i++) {
            struct Interrupt *server = servers[5][i];
            if (server && server->is_Code) call_interrupt(server, 0);
        }
    if (!headless) take_picture();
    tick++;
    checkpoint();
    if (!headless) {
        Uint64 due = start_ns + (Uint64)tick * FRAME_NS, now = SDL_GetTicksNS();
        if (due > now) SDL_DelayPrecise(due - now);
    }
}

/* The frames the A500 drew in since its last wait (work_time.c). */
static void work(void)
{
    int frames = platform_work_frames();
    if (timing_file && frames) fprintf(timing_file, "%u %u work %x\n", tick, poll_frames, frames);
    while (frames--) frame();
}

/* Delay(ticks) and WaitBOVP: wait for ticks (at least one) frames. */
void platform_wait_ticks(int ticks)
{
    work();
    if (timing_file) fprintf(timing_file, "%u %u wait %x\n", tick, poll_frames, ticks);
    for (int n = ticks > 0 ? ticks : 1; n > 0; n--) frame();
    waited = 1;
}

/* WaitBOVP: the end of a loop pass, at the first frame boundary after the pass's drawing. */
void platform_wait_pass(void)
{
    work();
    if (timing_file) fprintf(timing_file, "%u %u pass 1\n", tick, poll_frames);
    frame();
    waited = 1;
}

/* One pass of a busy-wait on interrupt state (port_gen spin_waits): a frame passes, but the
   game did not wait for time itself. */
void platform_spin_frame(void) { work(); frame(); }

/* ---- the game thread ---- */
extern int16_t _main(int32_t alen, char *aptr);

static int SDLCALL game_thread(void *user)
{
    (void)user;
    start_ns = SDL_GetTicksNS();
    if (!setjmp(game_exit))
        _main(0, "");
    game_done = 1;
    return 0;
}

/* A replay log, timed in poll frames: "POLL joy|fire|key HEX" (JOY1DAT, fire 0/1, raw key
   with bit 7 on release; taken at the first poll of that poll frame), "POLL busy HEX" (a raw
   key a later poll of the same poll frame took), "POLL late HEX" (one that came while the game
   waited behind that poll), "POLL seed HEX" (RNG
   seeds, taken in order), "POLL end"; '#' starts a comment line. --record writes the same. */
static int load_replay(const char *path)
{
    FILE *f = fopen(path, "r");
    char line[128], word[16];
    size_t capacity = 0, seed_capacity = 0;
    if (!f) return -1;
    while (fgets(line, sizeof line, f)) {
        unsigned at, value;
        if (line[0] == '#') continue;
        if (sscanf(line, "%u %15s %x", &at, word, &value) == 3) {
            if (!strcmp(word, "seed")) {
                if (seed_count == seed_capacity) seeds = realloc(seeds, (seed_capacity = seed_capacity * 2 + 16) * sizeof *seeds);
                seeds[seed_count++] = (uint16_t)value;
                continue;
            }
            if (replay_count == capacity) replay = realloc(replay, (capacity = capacity * 2 + 64) * sizeof *replay);
            if (strcmp(word, "joy") && strcmp(word, "fire") && strcmp(word, "key") &&
                strcmp(word, "busy") && strcmp(word, "late")) continue;   /* events */
            replay[replay_count++] = (struct input){ at, word[0], (uint16_t)value };
        } else if (sscanf(line, "%u %15s", &at, word) == 2 && !strcmp(word, "end"))
            replay_end = at;
    }
    fclose(f);
    replaying = 1;
    return 0;
}

/* ---- presentation: the bitplanes and colours the loaded View's copper list points at ---- */
int platform_palette(const struct View *view, uint16_t colours[32]);
int platform_planes(const struct View *view, const uint8_t *planes[5]);

static void render(uint32_t *pixels)
{
    const struct View *view = current_view;
    const struct BitMap *bm;
    const uint8_t *planes[5] = { 0 };
    uint16_t colours[32];
    uint32_t rgb[32];
    int depth;
    if (!view || !view->ViewPort || !view->ViewPort->RasInfo || !(bm = view->ViewPort->RasInfo->BitMap)) {
        memset(pixels, 0, WIDTH * HEIGHT * 4);
        return;
    }
    /* The game double-buffers by swapping the View's copper list (switch_display_buffer):
       the list, not the ViewPort's RasInfo, says which bitplanes are on screen. The geometry
       is the same for both buffers. */
    depth = platform_planes(view, planes);
    platform_palette(view, colours);
    for (int i = 0; i < 32; i++) {
        uint16_t c = colours[i];
        rgb[i] = 0xff000000u | (uint32_t)((c >> 8) & 15) * 0x110000u | (uint32_t)((c >> 4) & 15) * 0x1100u | (uint32_t)(c & 15) * 0x11u;
    }
    for (int y = 0; y < HEIGHT && y < bm->Rows; y++)
        for (int x = 0; x < WIDTH && x < bm->BytesPerRow * 8; x++) {
            int value = 0;
            for (int p = 0; p < depth; p++)
                if (planes[p] && (planes[p][y * bm->BytesPerRow + (x >> 3)] & (0x80 >> (x & 7))))
                    value |= 1 << p;
            pixels[y * WIDTH + x] = rgb[value];
        }
}

/* The 8x8 glyphs: SDL's built-in debug font, rendered once and read back. */
static void build_font(SDL_Renderer *renderer)
{
    SDL_Texture *target = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_RGBA32, SDL_TEXTUREACCESS_TARGET, 8 * 96, 8);
    SDL_Surface *surface;
    SDL_SetRenderTarget(renderer, target);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    for (int c = 32; c < 128; c++) {
        char text[2] = { (char)c, 0 };
        SDL_RenderDebugText(renderer, (float)((c - 32) * 8), 0, text);
    }
    surface = SDL_RenderReadPixels(renderer, NULL);
    if (surface) {
        SDL_Surface *rgba = SDL_ConvertSurface(surface, SDL_PIXELFORMAT_RGBA32);
        for (int c = 32; c < 128; c++)
            for (int y = 0; y < 8; y++) {
                uint8_t bits = 0;
                for (int x = 0; x < 8; x++) {
                    const uint8_t *px = (const uint8_t *)rgba->pixels + y * rgba->pitch + ((c - 32) * 8 + x) * 4;
                    if (px[0] > 127) bits |= (uint8_t)(0x80 >> x);
                }
                platform_font8x8[c][y] = bits;
            }
        SDL_DestroySurface(rgba);
        SDL_DestroySurface(surface);
    }
    SDL_SetRenderTarget(renderer, NULL);
    SDL_DestroyTexture(target);
}

/* Keys to the joystick on port 2: arrows move, Space/Ctrl/Enter fire. JOY1DAT encodes
   right in bit 1, left in bit 9, down as bit 0 ^ bit 1, up as bit 8 ^ bit 9. */
static int key_up, key_down, key_left, key_right;
static void update_joystick(void)
{
    uint16_t v = 0;
    if (key_right) v |= 0x0002;
    if (key_left) v |= 0x0200;
    if (key_down ^ key_right) v |= 0x0001;
    if (key_up ^ key_left) v |= 0x0100;
    live_joy = v;
}

static int mount_disks(const char *dir)
{
    int mounted = 0;
    int count = 0;
    char **names = SDL_GlobDirectory(dir, "*.adf", SDL_GLOB_CASEINSENSITIVE, &count);
    for (int i = 0; names && i < count; i++) {
        char path[1024];
        snprintf(path, sizeof path, "%s/%s", dir, names[i]);
        if (adf_mount(NULL, path) == 0) mounted++;
    }
    SDL_free(names);
    return mounted;
}

/* A key event from SDL, taken by the game thread at its next poll. The arrow keys and the fire
   keys are the joystick, as a player's joystick is on the Amiga: they do not also reach the
   game as Amiga keys (it reads both, so a press would arrive twice). Every other key does. */
static void live_key(const SDL_KeyboardEvent *key, int down)
{
    uint8_t code = amiga_key(key->scancode);
    int joystick = 1;
    SDL_LockMutex(input_lock);
    switch (key->key) {
    case SDLK_UP: key_up = down; break;
    case SDLK_DOWN: key_down = down; break;
    case SDLK_LEFT: key_left = down; break;
    case SDLK_RIGHT: key_right = down; break;
    case SDLK_SPACE: case SDLK_LCTRL: case SDLK_RETURN: live_fire = down; break;
    default: joystick = 0; break;
    }
    update_joystick();
    if (!joystick && !key->repeat && code != 0xFF && ((key_head + 1) & 63) != key_tail) {
        key_queue[key_head] = (uint8_t)(code | (down ? 0 : 0x80));
        key_head = (key_head + 1) & 63;
    }
    SDL_UnlockMutex(input_lock);
}

#ifdef _WIN32
/* A crash of the port: logged with where it happened, and the record log closed with a
   "crash" line, so the session that led to it can be replayed. */
static LONG WINAPI crashed(EXCEPTION_POINTERS *info)
{
    platform_log("CRASH: exception %08lX at %p (tick %u, poll frame %u)",
                 (unsigned long)info->ExceptionRecord->ExceptionCode, info->ExceptionRecord->ExceptionAddress,
                 tick, poll_frames);
    if (record_file) { fprintf(record_file, "%u crash\n", poll_frames); fclose(record_file); record_file = NULL; }
    paula_stop();
    return EXCEPTION_EXECUTE_HANDLER;
}
#endif

int main(int argc, char **argv)
{
    const char *data = ".", *wav_path = NULL;
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    SDL_Texture *screen = NULL;
    SDL_Thread *game;
    static uint32_t pixels[WIDTH * HEIGHT];
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--data") && i + 1 < argc) data = argv[++i];
        else if (!strcmp(argv[i], "--log")) log_file = stderr;
        else if (!strcmp(argv[i], "--wav") && i + 1 < argc) wav_path = argv[++i];
        else if (!strcmp(argv[i], "--headless")) headless = 1;
        else if (!strcmp(argv[i], "--control")) controlled = headless = 1;
        else if (!strcmp(argv[i], "--strict")) strict = 1;
        else if (!strcmp(argv[i], "--ticks") && i + 1 < argc) end_tick = (uint32_t)strtoul(argv[++i], NULL, 10);
        else if (!strcmp(argv[i], "--record") && i + 1 < argc) {
            record_file = fopen(argv[++i], "w");
            if (record_file) {
                setvbuf(record_file, NULL, _IONBF, 0);   /* every line on disk at once: a crash keeps it */
                fputs("# ducktales replay log (poll frames): POLL joy|fire|key|seed HEX, POLL end\n", record_file);
            }
        } else if (!strcmp(argv[i], "--replay") && i + 1 < argc) {
            if (load_replay(argv[++i])) { fprintf(stderr, "cannot read %s\n", argv[i]); return 1; }
        } else if (!strcmp(argv[i], "--dump") && i + 1 < argc) {
            /* --dump DIR:FROM:EVERY appends state.bin and state-index.jsonl in DIR (poll frames) */
            char *spec = argv[++i], *every = strrchr(spec, ':'), *from;
            if (every) { *every++ = 0; from = strrchr(spec, ':'); }
            if (!every || !from) { fprintf(stderr, "--dump DIR:FROM:EVERY\n"); return 1; }
            *from++ = 0;
            snprintf(dump_dir, sizeof dump_dir, "%s", spec);
            dump_from = (uint32_t)strtoul(from, NULL, 10);
            dump_every = (uint32_t)strtoul(every, NULL, 10);
        } else if (!strcmp(argv[i], "--timing") && i + 1 < argc) {
            timing_file = fopen(argv[++i], "w");
        } else if (!strcmp(argv[i], "--pictures") && i + 1 < argc) {
            pictures_every = (uint32_t)strtoul(argv[++i], NULL, 10);     /* with --dump: into its DIR */
        } else if (!strcmp(argv[i], "--font") && i + 1 < argc) {
            /* 256 8x8 glyphs, one byte a row: the reference machine's topaz (tools/topaz_font.py) */
            FILE *file = fopen(argv[++i], "rb");
            if (!file || fread(platform_font8x8, 1, sizeof platform_font8x8, file) != sizeof platform_font8x8) {
                fprintf(stderr, "cannot read %s\n", argv[i]); return 1;
            }
            fclose(file);
            own_font = 1;
        } else if (!strcmp(argv[i], "--shot") && i + 1 < argc && shot_count < 32) {
            /* --shot FILE.bmp:TICK saves the exact 320x200 picture at that tick */
            const char *colon = strrchr(argv[++i], ':');
            if (colon) {
                snprintf(shots[shot_count].path, sizeof shots[0].path, "%.*s", (int)(colon - argv[i]), argv[i]);
                shots[shot_count++].tick = (uint32_t)strtoul(colon + 1, NULL, 10);
            }
        }
    }
    if (!log_file) log_file = fopen("ducktales.log", "w");
#ifdef _WIN32
    if (controlled) { _setmode(_fileno(stdin), _O_BINARY); _setmode(_fileno(stdout), _O_BINARY); }
    SetUnhandledExceptionFilter(crashed);
#endif
    if (!SDL_Init(headless ? 0 : SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO)) { platform_log("SDL_Init: %s", SDL_GetError()); return 1; }
    m68k_memory(amiga_data_hunk, amiga_data_hunk_size, 0);
    asm_tables_init();
    if (wav_path) paula_record(wav_path);
    paula_start(!headless);
    if (mount_disks(data) < 2) {
        if (headless) fprintf(stderr, "no disk images in %s\n", data);
        else SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "DuckTales",
            "Put the two DuckTales disk images (*.adf) next to the program, or use --data DIR.", NULL);
        return 1;
    }
    dos_init();
    if (!own_font) {
        /* the glyphs come from a software renderer: identical with and without a window */
        SDL_Surface *canvas = SDL_CreateSurface(8 * 96, 8, SDL_PIXELFORMAT_RGBA32);
        SDL_Renderer *software = SDL_CreateSoftwareRenderer(canvas);
        build_font(software);
        SDL_DestroyRenderer(software);
        SDL_DestroySurface(canvas);
    }
    input_lock = SDL_CreateMutex();
    picture_lock = SDL_CreateMutex();
    if (!headless) {
        window = SDL_CreateWindow("DuckTales: The Quest for Gold", WIDTH * 3, HEIGHT * 3 * 6 / 5, SDL_WINDOW_RESIZABLE);
        renderer = SDL_CreateRenderer(window, NULL);
        SDL_SetRenderLogicalPresentation(renderer, WIDTH, HEIGHT * 6 / 5, SDL_LOGICAL_PRESENTATION_LETTERBOX);
        screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
        SDL_SetTextureScaleMode(screen, SDL_SCALEMODE_NEAREST);
    }
    game = SDL_CreateThread(game_thread, "game", NULL);

    while (!headless && !game_done) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) quitting = 1;
            if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP)
                live_key(&event.key, event.type == SDL_EVENT_KEY_DOWN);
        }
        SDL_LockMutex(picture_lock);
        memcpy(pixels, picture, sizeof pixels);
        SDL_UnlockMutex(picture_lock);
        SDL_UpdateTexture(screen, NULL, pixels, WIDTH * 4);
        SDL_RenderClear(renderer);
        {
            SDL_FRect dst = { 0, 0, WIDTH, HEIGHT * 6 / 5 };
            SDL_RenderTexture(renderer, screen, NULL, &dst);
        }
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
    SDL_WaitThread(game, NULL);
    if (record_file) { fprintf(record_file, "%u end\n", poll_frames); fclose(record_file); }
    if (timing_file) fclose(timing_file);
    paula_stop();
    SDL_Quit();
    return failed ? 3 : 0;
}
