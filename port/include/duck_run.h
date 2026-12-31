/* duck_run.h - one run of DuckTales: The Quest for Gold, from the title to the credits.

   A run owns everything that changes while the game is played. It has its own thread, which only
   works while duck_run_advance is waiting for it, so runs that are advanced from one thread never
   overlap and need no locks. Time comes in as frames, input as actions; the picture, the sound
   commands and the sound come out.
   The game has no saved state on disk. */
#ifndef DUCK_RUN_H
#define DUCK_RUN_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct duck_run;

enum { DUCK_WIDTH = 320, DUCK_HEIGHT = 200, DUCK_COLOURS = 32, DUCK_SAMPLE_RATE = 48000 };
#define DUCK_FRAME_SECONDS (71051.0 / 3546895.0)     /* a PAL frame */

enum duck_action_kind { DUCK_UP, DUCK_DOWN, DUCK_LEFT, DUCK_RIGHT, DUCK_FIRE, DUCK_KEY };

struct duck_action {
    enum duck_action_kind kind;
    bool pressed;
    uint8_t key;                    /* DUCK_KEY: the keyboard position, 0 to 127, as the game's own table counts them */
};

enum duck_status { DUCK_WAITING, DUCK_FINISHED, DUCK_FAILED };

enum duck_event_kind { DUCK_CUE, DUCK_SEED, DUCK_ACTION };

struct duck_event {
    enum duck_event_kind kind;
    uint32_t frame, input;          /* when: frames and input steps since the start */
    union {
        uint16_t sound;             /* the number play_sound was called with; 0 silences */
        uint16_t seed;              /* the random numbers start again from here */
        struct duck_action action;  /* one of the caller's actions has reached the game */
    } value;
};

struct duck_config {
    const char *const *disks;       /* the two disk images */
    size_t disk_count;
    const uint8_t (*font)[8];       /* 256 glyphs of 8 by 8, a byte a row */
    uint16_t chance;                /* mixed into every seed; the rest of a seed is the time it takes to get there */
    bool picture, sound;            /* publish them */
    bool stop_at_input;
};

struct duck_frame {
    enum duck_status status;
    bool at_input;                  /* the game is about to read its input (stop_at_input); else at a wait */
    uint32_t frame, input;          /* passed since the start */
    const uint8_t *indices;         /* DUCK_WIDTH by DUCK_HEIGHT, NULL without picture */
    const uint16_t *palette;        /* DUCK_COLOURS of 0x0RGB */
    const struct duck_event *events; /* since the last advance, in order */
    size_t event_count;
    const float *samples;           /* stereo pairs of the frames that passed */
    size_t sample_count;            /* pairs */
    const char *error;              /* DUCK_FAILED: why */
};

/* NULL when the disks cannot be read or memory is short. */
struct duck_run *duck_run_create(const struct duck_config *config);

/* Let `frames` more frames pass. The actions reach the game when it next reads its input; an
   action that takes back one of them waits for the read after that, so no press is lost. The run comes
   back when the time is used up, when the game ends, and at every input step with stop_at_input;
   it then keeps what is left of the time out: ask again with the time that is still wanted.
   What `out` points to lives until the next call for the same run. */
void duck_run_advance(struct duck_run *run, uint32_t frames, const struct duck_action *actions, size_t count,
                      struct duck_frame *out);

/* At any wait. */
void duck_run_destroy(struct duck_run *run);

#ifdef __cplusplus
}
#endif
#endif
