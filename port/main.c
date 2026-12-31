/* main.c - the SDL3 program around a run: window, keys, sound, and the tools that check a run
   (include/duck_run.h, duck_proof.h).

   ducktales [--data DIR] [--log] [--wav FILE] [--headless] [--strict] [--ticks N]
             [--record FILE] [--replay FILE] [--dump DIR:FROM:EVERY] [--shot FILE.bmp:TICK ...]
             [--pictures N] [--font FILE] [--timing FILE] [--control] [--paula FILE] [--pace FILE]
             [--hardware FILE]
   Exit status 3: a verification fault (platform_fault) happened; --strict stops at the first.
   DIR holds the two original disk images (any *.adf; mounted under their volume names,
   DT1 and DT2). docs/sdl3-port.md describes the design. */
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

#include "duck_run.h"
#include "duck_proof.h"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <fcntl.h>
#include <io.h>
#endif
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { NO_KEY = 255 };

/* ---- a played run: its inputs in a log, its state in dumps ---- */
/* A replay log is timed in input steps (poll frames): "POLL joy|fire|key HEX" (the joystick word, fire
   0 or 1, a raw key with bit 7 on release; there when that step reads its input), "POLL busy HEX" (a raw
   key a later poll of the same step took), "POLL late HEX" (one that came while the game
   waited behind that step), "POLL seed HEX" (taken in order), "POLL end"; '#' starts a comment
   line. "POLL sound HEX" is what the game played, for comparison. --record writes the same. */
struct input { uint32_t step; char kind; uint16_t value; };             /* kind j f k b l */
struct replay {
    struct input *inputs;
    size_t count, next, seed_count;
    uint16_t *seeds;
    uint32_t end;                                   /* 0: no replay */
};

struct session {
    struct duck_run *run;
    struct duck_frame now;
    struct replay replay;
    uint16_t joystick, fire;                        /* as the logs count them */
    FILE *record;
    char dump_dir[520];
    uint32_t dump_from, dump_every, pictures_every;
    int layout_written;
    int controlled, finished, failed;
};

static void add_input(struct replay *replay, struct input input)
{
    if (replay->count % 1024 == 0) replay->inputs = realloc(replay->inputs, (replay->count + 1024) * sizeof *replay->inputs);
    replay->inputs[replay->count++] = input;
}

static int load_replay(struct replay *replay, const char *path)
{
    FILE *f = fopen(path, "r");
    char line[128], word[16];
    if (!f) return 0;
    while (fgets(line, sizeof line, f)) {
        unsigned at, value;
        if (line[0] == '#') continue;
        if (sscanf(line, "%u %15s %x", &at, word, &value) == 3) {
            if (!strcmp(word, "seed")) {
                if (replay->seed_count % 64 == 0) replay->seeds = realloc(replay->seeds, (replay->seed_count + 64) * sizeof *replay->seeds);
                replay->seeds[replay->seed_count++] = (uint16_t)value;
            } else if (!strcmp(word, "joy") || !strcmp(word, "fire") || !strcmp(word, "key") || !strcmp(word, "busy") || !strcmp(word, "late"))
                add_input(replay, (struct input){ at, word[0], (uint16_t)value });
        } else if (sscanf(line, "%u %15s", &at, word) == 2 && !strcmp(word, "end"))
            replay->end = at;
    }
    fclose(f);
    return replay->end != 0;
}

/* One input of a log to the game, at once. A joystick word holds four directions: two bits are
   left and right, the other two are those xor up and down. */
static void give(struct session *s, struct input input)
{
    static const char *const names[] = { ['j'] = "joy", ['f'] = "fire", ['k'] = "key", ['b'] = "busy", ['l'] = "late" };
    uint16_t v = input.value;
    if ((input.kind == 'j' && v == s->joystick) || (input.kind == 'f' && v == s->fire)) return;
    if (s->record) fprintf(s->record, "%u %s %04x\n", s->now.input, names[(int)input.kind], v);
    if (input.kind == 'j') {
        int right = v >> 1 & 1, left = v >> 9 & 1, down = (v & 1) ^ right, up = (v >> 8 & 1) ^ left;
        duck_run_act(s->run, (struct duck_action){ DUCK_RIGHT, right, 0 });
        duck_run_act(s->run, (struct duck_action){ DUCK_LEFT, left, 0 });
        duck_run_act(s->run, (struct duck_action){ DUCK_DOWN, down, 0 });
        duck_run_act(s->run, (struct duck_action){ DUCK_UP, up, 0 });
        s->joystick = v;
    } else if (input.kind == 'f') {
        duck_run_act(s->run, (struct duck_action){ DUCK_FIRE, v != 0, 0 });
        s->fire = v;
    } else
        duck_run_act(s->run, (struct duck_action){ DUCK_KEY, !(v & 128), v & 127 });
}

static const struct input *due(const struct replay *replay, uint32_t step)
{
    return replay->next < replay->count && replay->inputs[replay->next].step <= step ? &replay->inputs[replay->next] : NULL;
}

static void give_kind(struct session *s, char kind)
{
    const struct input *next;
    while ((next = due(&s->replay, s->now.input)) && next->kind == kind) { s->replay.next++; give(s, *next); }
}

static void picture_row(const struct duck_frame *frame, int y, uint32_t *pixels)
{
    for (int x = 0; x < DUCK_WIDTH; x++) {
        uint32_t c = frame->palette[frame->indices[y * DUCK_WIDTH + x]];
        pixels[x] = 0xff000000u | ((c >> 8) & 15) * 0x110000u | ((c >> 4) & 15) * 0x1100u | (c & 15) * 0x11u;
    }
}

static void save_shot(const struct duck_frame *frame, const char *path)
{
    static uint32_t pixels[DUCK_WIDTH * DUCK_HEIGHT];
    SDL_Surface *picture;
    for (int y = 0; y < DUCK_HEIGHT; y++) picture_row(frame, y, pixels + y * DUCK_WIDTH);
    picture = SDL_CreateSurfaceFrom(DUCK_WIDTH, DUCK_HEIGHT, SDL_PIXELFORMAT_ARGB8888, pixels, DUCK_WIDTH * 4);
    SDL_SaveBMP(picture, path);
    SDL_DestroySurface(picture);
}

static FILE *dump_file(const struct session *s, const char *name)
{
    char path[600];
    snprintf(path, sizeof path, "%s/%s", s->dump_dir, name);
    return fopen(path, "ab");
}

/* The game's state at an input step, for tools/game_compare.py. */
static void dump_state(struct session *s)
{
    size_t size;
    const void *state = duck_run_state(s->run, &size);
    FILE *data = dump_file(s, "state.bin"), *index = dump_file(s, "state-index.jsonl");
    if (!s->layout_written) {
        FILE *layout = dump_file(s, "state-layout.json");
        if (layout) { duck_run_layout(s->run, layout); fclose(layout); }
        s->layout_written = 1;
    }
    if (data && index) {
        fseek(data, 0, SEEK_END);
        fprintf(index, "{\"poll\": %u, \"frame\": %u, \"offset\": %ld, \"size\": %u}\n", s->now.input, s->now.frame, ftell(data), (unsigned)size);
        fwrite(state, 1, size, data);
    }
    if (data) fclose(data);
    if (index) fclose(index);
}

static void dump_picture(struct session *s)
{
    FILE *data = dump_file(s, "pictures.bin"), *index = dump_file(s, "pictures-index.jsonl");
    if (data && index) {
        fseek(data, 0, SEEK_END);
        fprintf(index, "{\"poll\": %u, \"offset\": %ld}\n", s->now.input, ftell(data));
        duck_run_planes(s->run, data);
    }
    if (data) fclose(data);
    if (index) fclose(index);
}

/* --control: a program at the other end of stdin/stdout plays (tools/route_pilot.py). At every
   input step, after the replayed prefix if there is one, it gets "poll N tick T" and the return
   addresses of the code that polls, then sends lines: "data" (its size, then the DATA/BSS hunk) and
   "peek ADDRESS SIZE" are answered with the bytes, "shot FILE" saves the picture, "joy HEX",
   "fire 0|1" and "key HEX" are this step's inputs, "go" runs on, "quit" ends the run.
   The inputs go into the --record log like any other, so the run replays without its pilot. */
static void take_orders(struct session *s)
{
    char line[600], text[512];
    unsigned a, b;
    printf("poll %u tick %u", s->now.input, s->now.frame);
    for (const uint32_t *caller = duck_run_callers(s->run); *caller; caller++) printf(" %x", *caller);
    putchar('\n');
    for (fflush(stdout); fgets(line, sizeof line, stdin); fflush(stdout)) {
        if (!strncmp(line, "go", 2)) return;
        if (!strncmp(line, "quit", 4)) break;
        if (!strncmp(line, "data", 4)) {
            size_t size;
            const void *state = duck_run_state(s->run, &size);
            printf("data %u\n", (unsigned)size);
            fwrite(state, 1, size, stdout);
        }
        else if (sscanf(line, "peek %x %u", &a, &b) == 2) {
            char *bytes = calloc(1, b);
            duck_run_peek(s->run, a, bytes, b);
            fwrite(bytes, 1, b, stdout);
            free(bytes);
        }
        else if (sscanf(line, "shot %511[^\r\n]", text) == 1) save_shot(&s->now, text);
        else if (sscanf(line, "joy %x", &a) == 1) give(s, (struct input){ 0, 'j', (uint16_t)a });
        else if (sscanf(line, "fire %x", &a) == 1) give(s, (struct input){ 0, 'f', (uint16_t)a });
        else if (sscanf(line, "key %x", &a) == 1) give(s, (struct input){ 0, 'k', (uint16_t)a });
    }
    s->finished = 1;
}

/* An input step of a replayed or controlled run, before the game reads it. */
static void at_input(struct session *s)
{
    uint32_t step = s->now.input;
    const struct input *next;
    if (s->replay.end && step > s->replay.end && !s->controlled) { s->finished = 1; return; }
    if (s->controlled && step > s->replay.end) take_orders(s);
    else if (s->replay.end)
        while ((next = due(&s->replay, step)) && !((next->kind == 'l' || next->kind == 'b') && next->step == step)) {
            s->replay.next++;
            give(s, *next);
        }
    if (s->dump_every && step >= s->dump_from && (step - s->dump_from) % s->dump_every == 0) dump_state(s);
    if (s->pictures_every && step % s->pictures_every == 0) dump_picture(s);
    give_kind(s, 'b');                              /* taken by a later poll of the same step */
}

/* What the run tells goes into the --record log. */
static void note_events(struct session *s)
{
    for (size_t i = 0; s->record && i < s->now.event_count; i++) {
        const struct duck_event *event = &s->now.events[i];
        const struct duck_action *action = &event->value.action;
        if (event->kind == DUCK_CUE) fprintf(s->record, "%u sound %04x\n", event->input, event->value.sound);
        if (event->kind == DUCK_SEED) fprintf(s->record, "%u seed %04x\n", event->input, event->value.seed);
        if (event->kind != DUCK_ACTION) continue;
        if (action->kind == DUCK_KEY) fprintf(s->record, "%u key %04x\n", event->input, action->key | (action->pressed ? 0 : 128));
        else if (action->kind == DUCK_FIRE) fprintf(s->record, "%u fire %04x\n", event->input, action->pressed);
        else {
            static const uint16_t bits[] = { [DUCK_UP] = 0x100, [DUCK_DOWN] = 0x001, [DUCK_LEFT] = 0x300, [DUCK_RIGHT] = 0x003 };
            s->joystick ^= bits[action->kind];
            fprintf(s->record, "%u joy %04x\n", event->input, s->joystick);
        }
    }
}

/* Let `frames` frames pass, or less at the end of the run. */
static void pass(struct session *s, uint32_t frames, const struct duck_action *actions, size_t count)
{
    uint32_t until = s->now.frame + frames;
    while (!s->finished) {
        uint32_t step = until - s->now.frame;
        const struct input *next = due(&s->replay, s->now.input);
        if (!s->now.at_input) give_kind(s, 'l');  /* while the game waits, before it empties the ring */
        else if (next && next->kind == 'l') step = 0;           /* come back at the first wait behind this step */
        duck_run_advance(s->run, step, actions, count, &s->now);
        count = 0;
        note_events(s);
        if (s->now.status != DUCK_WAITING) s->finished = 1;
        else if (s->now.at_input) at_input(s);
        else if (s->now.frame == until) return;
    }
}

/* ---- the player's side ---- */
/* The position of a key on the Amiga's keyboard, as the game's table counts them. */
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
    return NO_KEY;
}


static uint8_t live_actions(struct duck_action *actions, const SDL_KeyboardEvent *key)
{
    /* The arrow keys and the fire keys are the joystick, as a player's joystick is on the Amiga: they
       do not also reach the game as keys (it reads both, so a press would arrive twice). */
    uint8_t code = amiga_key(key->scancode);
    if (key->repeat) return 0;
    actions->pressed = key->down;
    actions->key = 0;
    switch (key->key) {
    case SDLK_UP: actions->kind = DUCK_UP; return 1;
    case SDLK_DOWN: actions->kind = DUCK_DOWN; return 1;
    case SDLK_LEFT: actions->kind = DUCK_LEFT; return 1;
    case SDLK_RIGHT: actions->kind = DUCK_RIGHT; return 1;
    case SDLK_SPACE: case SDLK_LCTRL: case SDLK_RETURN: actions->kind = DUCK_FIRE; return 1;
    default:
        actions->kind = DUCK_KEY;
        actions->key = code;
        return code != NO_KEY;
    }
}

/* The 8x8 glyphs: SDL's built-in debug font, rendered once and read back. */
static void draw_font(SDL_Renderer *renderer, uint8_t glyphs[256][8])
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
                glyphs[c][y] = bits;
            }
        SDL_DestroySurface(rgba);
        SDL_DestroySurface(surface);
    }
    SDL_SetRenderTarget(renderer, NULL);
    SDL_DestroyTexture(target);
}


/* --wav FILE: the sound is also written to a 48 kHz stereo float WAV file. */
static SDL_IOStream *wav;
static Uint32 wav_bytes;

static void wav_header(void)
{
    Uint8 h[44] = { 'R','I','F','F', 0,0,0,0, 'W','A','V','E', 'f','m','t',' ', 16,0,0,0, 3,0, 2,0,
                    0,0,0,0, 0,0,0,0, 8,0, 32,0, 'd','a','t','a', 0,0,0,0 };
    Uint32 riff = 36 + wav_bytes, rate = DUCK_SAMPLE_RATE, bps = rate * 8;
    memcpy(h + 4, &riff, 4); memcpy(h + 24, &rate, 4); memcpy(h + 28, &bps, 4); memcpy(h + 40, &wav_bytes, 4);
    SDL_SeekIO(wav, 0, SDL_IO_SEEK_SET);
    SDL_WriteIO(wav, h, sizeof h);
    SDL_SeekIO(wav, 0, SDL_IO_SEEK_END);
}

static void put_wav(const struct duck_frame *frame)
{
    if (!wav) return;
    SDL_WriteIO(wav, frame->samples, frame->sample_count * 8);
    wav_bytes += (Uint32)frame->sample_count * 8;
}

/* The game in a window, a frame every 20.03 ms. */
static void play(struct session *s)
{
    SDL_AudioSpec spec = { SDL_AUDIO_F32, 2, DUCK_SAMPLE_RATE };
    SDL_Window *window = SDL_CreateWindow("DuckTales: The Quest for Gold", DUCK_WIDTH * 3, DUCK_HEIGHT * 3 * 6 / 5, SDL_WINDOW_RESIZABLE);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, NULL);
    SDL_Texture *screen = SDL_CreateTexture(renderer, SDL_PIXELFORMAT_ARGB8888, SDL_TEXTUREACCESS_STREAMING, DUCK_WIDTH, DUCK_HEIGHT);
    SDL_AudioStream *audio = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);
    const Uint64 start = SDL_GetTicksNS();
    const SDL_FRect whole = { 0, 0, DUCK_WIDTH, DUCK_HEIGHT * 6 / 5 };
    bool quit = false;
    SDL_SetRenderLogicalPresentation(renderer, DUCK_WIDTH, DUCK_HEIGHT * 6 / 5, SDL_LOGICAL_PRESENTATION_LETTERBOX);
    SDL_SetTextureScaleMode(screen, SDL_SCALEMODE_NEAREST);
    if (audio) SDL_ResumeAudioStreamDevice(audio);
    else SDL_Log("audio: %s", SDL_GetError());
    while (!quit && !s->finished) {
        struct duck_action actions[32];
        size_t count = 0;
        SDL_Event event;
        void *pixels;
        int pitch;
        Uint64 due, now;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) quit = true;
            if ((event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) && count < SDL_arraysize(actions))
                count += live_actions(&actions[count], &event.key);
        }
        pass(s, 1, s->replay.end ? NULL : actions, s->replay.end ? 0 : count);
        if (audio) SDL_PutAudioStreamData(audio, s->now.samples, (int)s->now.sample_count * 8);
        put_wav(&s->now);
        if (SDL_LockTexture(screen, NULL, &pixels, &pitch)) {
            for (int y = 0; y < DUCK_HEIGHT; y++) picture_row(&s->now, y, (uint32_t *)((char *)pixels + y * pitch));
            SDL_UnlockTexture(screen);
        }
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer, screen, NULL, &whole);
        SDL_RenderPresent(renderer);
        due = start + (Uint64)(s->now.frame * DUCK_FRAME_SECONDS * 1e9);
        now = SDL_GetTicksNS();
        if (due > now) SDL_DelayPrecise(due - now);
    }
    if (audio) SDL_DestroyAudioStream(audio);
    SDL_DestroyTexture(screen);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
}

static struct session session;

#ifdef _WIN32
/* A crash of the port: logged with where it happened, and the record log closed with a
   "crash" line, so the session that led to it can be replayed. */
static LONG WINAPI crashed(EXCEPTION_POINTERS *info)
{
    struct session *s = &session;
    if (platform_log_file)
        fprintf(platform_log_file, "CRASH: exception %08lX at %p (tick %u, poll frame %u)\n",
                (unsigned long)info->ExceptionRecord->ExceptionCode, info->ExceptionRecord->ExceptionAddress, s->now.frame, s->now.input);
    if (s->record) { fprintf(s->record, "%u crash\n", s->now.input); fclose(s->record); s->record = NULL; }
    if (wav) wav_header();
    return EXCEPTION_EXECUTE_HANDLER;
}
#endif

static int open_record(struct session *s, const char *path)
{
    s->record = fopen(path, "w");
    if (!s->record) return 0;
    setvbuf(s->record, NULL, _IONBF, 0);            /* every line on disk at once: a crash keeps it */
    fputs("# ducktales replay log (poll frames): POLL joy|fire|key|seed HEX, POLL end\n", s->record);
    return 1;
}

static int open_dump(struct session *s, char *spec)     /* DIR:FROM:EVERY, input steps */
{
    char *every = strrchr(spec, ':'), *from;
    if (every) *every++ = 0;
    from = every ? strrchr(spec, ':') : NULL;
    if (!from) return 0;
    *from++ = 0;
    snprintf(s->dump_dir, sizeof s->dump_dir, "%s", spec);
    s->dump_from = (uint32_t)strtoul(from, NULL, 10);
    s->dump_every = (uint32_t)strtoul(every, NULL, 10);
    return 1;
}

int main(int argc, char **argv)
{
    struct session *s = &session;
    struct duck_proof proof = { 0 };
    struct duck_config config = { 0 };
    static uint8_t glyphs[256][8];
    struct { char path[512]; uint32_t tick; } shots[32];
    int shot_count = 0, headless = 0, own_font = 0, log = 0, disks = 0;
    uint32_t end_tick = 0;
    const char *data = ".", *wrong = NULL;
    char **images, *paths[8];
    for (int i = 1; i < argc && !wrong; i++) {
        const char *option = argv[i];
        char *value = i + 1 < argc ? argv[i + 1] : NULL;
        if (!strcmp(option, "--log")) log = 1;
        else if (!strcmp(option, "--headless")) headless = 1;
        else if (!strcmp(option, "--control")) s->controlled = headless = 1;
        else if (!strcmp(option, "--strict")) proof.strict = true;
        else if (!value) wrong = option;
        else {
            i++;
            if (!strcmp(option, "--data")) data = value;
            else if (!strcmp(option, "--wav")) wrong = (wav = SDL_IOFromFile(value, "wb")) ? NULL : value;
            else if (!strcmp(option, "--ticks")) end_tick = (uint32_t)strtoul(value, NULL, 10);
            else if (!strcmp(option, "--record")) wrong = open_record(s, value) ? NULL : value;
            else if (!strcmp(option, "--replay")) wrong = load_replay(&s->replay, value) ? NULL : value;
            else if (!strcmp(option, "--dump")) wrong = open_dump(s, value) ? NULL : "--dump DIR:FROM:EVERY";
            else if (!strcmp(option, "--pictures")) s->pictures_every = (uint32_t)strtoul(value, NULL, 10);
            else if (!strcmp(option, "--timing")) wrong = (proof.timing = fopen(value, "w")) ? NULL : value;
            else if (!strcmp(option, "--paula")) wrong = (proof.paula = fopen(value, "wb")) ? NULL : value;
            else if (!strcmp(option, "--pace")) proof.pace = value;
            else if (!strcmp(option, "--hardware")) proof.hardware = value;
            else if (!strcmp(option, "--font")) {
                /* 256 8x8 glyphs, one byte a row: the reference machine's topaz (tools/topaz_font.py) */
                FILE *file = fopen(value, "rb");
                own_font = file && fread(glyphs, 1, sizeof glyphs, file) == sizeof glyphs;
                if (file) fclose(file);
                if (!own_font) wrong = value;
            }
            else if (!strcmp(option, "--shot") && shot_count < 32 && strrchr(value, ':')) {
                /* --shot FILE.bmp:TICK saves the exact 320x200 picture at that tick, in rising order */
                const char *colon = strrchr(value, ':');
                snprintf(shots[shot_count].path, sizeof shots[0].path, "%.*s", (int)(colon - value), value);
                shots[shot_count++].tick = (uint32_t)strtoul(colon + 1, NULL, 10);
            }
            else wrong = option;
        }
    }
    if (wrong) { fprintf(stderr, "cannot use %s\n", wrong); return 1; }
    platform_log_file = log ? stderr : fopen("ducktales.log", "w");
#ifdef _WIN32
    if (s->controlled) { _setmode(_fileno(stdin), _O_BINARY); _setmode(_fileno(stdout), _O_BINARY); }
    SetUnhandledExceptionFilter(crashed);
#endif
    if (!SDL_Init(headless ? 0 : SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_AUDIO)) { fprintf(stderr, "SDL_Init: %s\n", SDL_GetError()); return 1; }
    if (!own_font) {
        /* the glyphs come from a software renderer: identical with and without a window */
        SDL_Surface *canvas = SDL_CreateSurface(8 * 96, 8, SDL_PIXELFORMAT_RGBA32);
        SDL_Renderer *software = SDL_CreateSoftwareRenderer(canvas);
        draw_font(software, glyphs);
        SDL_DestroyRenderer(software);
        SDL_DestroySurface(canvas);
    }
    images = SDL_GlobDirectory(data, "*.adf", SDL_GLOB_CASEINSENSITIVE, &disks);
    if (disks > 8) disks = 8;
    for (int i = 0; i < disks; i++) SDL_asprintf(&paths[i], "%s/%s", data, images[i]);
    SDL_free(images);

    config.disks = (const char *const *)paths;
    config.disk_count = (size_t)disks;
    config.font = glyphs;
    config.chance = (uint16_t)(s->controlled ? 0 : SDL_GetTicksNS() >> 10);
    config.picture = !headless || shot_count || s->controlled;
    config.sound = !headless || wav;
    if (wav) wav_header();
    config.stop_at_input = s->replay.end || s->controlled || s->dump_every;
    s->run = duck_run_create(&config);
    if (!s->run) {
        if (headless) fprintf(stderr, "no disk images in %s\n", data);
        else SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_ERROR, "DuckTales",
            "Put the two DuckTales disk images (*.adf) next to the program, or use --data DIR.", NULL);
        return 1;
    }
    proof.seeds = s->replay.seeds;
    proof.seed_count = s->replay.seed_count;
    proof.callers = s->controlled;
    if ((proof.strict || proof.seed_count || proof.callers || proof.paula || proof.timing || proof.pace)
            && !duck_run_prove(s->run, &proof)) {
        fprintf(stderr, "cannot read %s\n", proof.hardware ? proof.hardware : proof.pace); return 1;
    }
    if (!headless)
        play(s);
    else
        for (int shot = 0; !s->finished && !(end_tick && s->now.frame >= end_tick); put_wav(&s->now)) {
            uint32_t frames = wav ? 1 : end_tick ? end_tick - s->now.frame : 1u << 20;
            while (shot < shot_count && shots[shot].tick <= s->now.frame) shot++;
            if (shot < shot_count && shots[shot].tick - s->now.frame < frames) frames = shots[shot].tick - s->now.frame;
            pass(s, frames, NULL, 0);
            if (shot < shot_count && shots[shot].tick == s->now.frame) save_shot(&s->now, shots[shot].path);
        }
    if (s->now.status == DUCK_FAILED) s->failed = 1;
    if (s->record) { fprintf(s->record, "%u end\n", s->replay.end && s->now.input > s->replay.end ? s->replay.end : s->now.input); fclose(s->record); }
    duck_run_destroy(s->run);
    if (wav) { wav_header(); SDL_CloseIO(wav); }
    SDL_Quit();
    return s->failed ? 3 : 0;
}
