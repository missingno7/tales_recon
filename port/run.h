/* run.h - everything a run owns (include/duck_run.h is its public side).

   `run` is the run whose code executes now. Only one thread of all runs executes at a time (run.c),
   so the generated game, the emulated Amiga under it and the proof tools find their run there.
   Pointers in the game's memory only lead into the same run or to constants of the program. */
#ifndef RUN_H
#define RUN_H

#include "amiga.h"
#include "os.h"
#include "m68k.h"
#include "include/duck_run.h"

#include <pthread.h>
#include <setjmp.h>
#include <stdio.h>

#include "cells.h"                                  /* generated: DATA_BYTES, HOST_BYTES, TABLE_BYTES, CELL_... */

enum { ARENA_BYTES = 4 << 20, POLL_SITES = 128, QUEUED_ACTIONS = 64 };

struct dos_file { const uint8_t *data; uint32_t size, pos; int used; };

struct volume {
    char name[32];
    uint8_t *image;
    struct cached { char *path; uint8_t *data; uint32_t size; } *files;
    int file_count;
};

struct channel {
    uint32_t lc;                                    /* latched by the CPU */
    uint16_t len, per, vol;
    int playing, starting;                          /* DMA running; its first word is still to come */
    const int8_t *ptr;
    uint32_t remaining;                             /* bytes of the current block */
    int32_t clocks;                                 /* until the next byte */
    int8_t sample;
};

struct duck_run {
    /* ---- the game's memory ---- */
    uint8_t data[DATA_BYTES + HOST_BYTES] __attribute__((aligned(8)));   /* DATA and BSS at the original offsets */
    uint8_t tables[TABLE_BYTES] __attribute__((aligned(4)));  /* the driver's tables, big-endian */
    uint8_t stack[16384] __attribute__((aligned(4)));         /* of the translated assembly */
    uint8_t arena[ARENA_BYTES] __attribute__((aligned(8)));   /* what AllocMem gives out */
    struct MemHeader arena_header;
    uint8_t own_task[256];
    struct Library libraries[8];
    const char *library_names[8];
    struct dos_memory dos __attribute__((aligned(8)));
    uint8_t key_event[22];                          /* struct InputEvent */
    struct region { uint32_t start, end; int big; } regions[32];
    int region_count;

    /* ---- the emulated Amiga ---- */
    struct m68k_state cpu;
    int depth, extend;                              /* nested entries; X between two calls from C */
    struct dos_file files[32];
    struct volume volumes[4];
    int volume_count;
    const struct View *view;
    void *servers[8][4];                            /* AddIntServer chains, per number */
    void *vectors[16];                              /* SetIntVector */
    void *input_handler;
    int forbidden;
    struct {
        uint16_t dmacon, intena, intreq, adkcon;
        struct channel channels[4];
        int in_interrupt;
        uint32_t owed;                              /* of the next output sample, in clocks * rate */
        int32_t ahead;                              /* clocks already played of the next frame */
    } paula;
    uint32_t work_done[WORK_KINDS], work_charged[WORK_KINDS];

    /* ---- time and input ---- */
    uint32_t frame, until;                          /* frames passed; the thread works up to `until` */
    uint32_t input, input_frame;                    /* poll frames counted; the frame of the last poll */
    int waited;                                     /* the game waited for time since the last poll frame */
    uint32_t poll_sites[POLL_SITES];                /* per call of the poll: the frame of its last poll, + 1 */
    unsigned held;                                  /* bits of enum duck_action_kind */
    struct duck_action queue[QUEUED_ACTIONS];
    int queued;

    /* ---- what comes out ---- */
    struct duck_config config;
    uint8_t font[256][8];
    uint8_t indices[DUCK_WIDTH * DUCK_HEIGHT];
    uint16_t palette[DUCK_COLOURS];
    struct duck_event *events;
    size_t event_count, event_room;
    float *samples;
    size_t sample_count, sample_room;

    /* ---- the thread ---- */
    pthread_t thread;
    pthread_mutex_t mutex;
    pthread_cond_t changed;
    int started, working, done, ending;
    bool at_input;                                  /* stopped before a read of the input, not at a wait */
    jmp_buf end;
    char error[160];

    /* ---- proof.c ---- */
    struct proof *proof;                            /* NULL in a run nobody checks */
    uint8_t unknown[DATA_BYTES];                    /* guard.c: initial bytes nobody has recovered */
};

extern struct duck_run *run;
void run_bind(struct duck_run *next);                    /* also sets game_data and game_tables (aztec.h) */

#define CELL(type, name) (*(type *)(run->data + CELL_##name))

/* run.c */
void run_frame(void);                               /* one frame passes */
void run_event(const struct duck_event *event);     /* frame and input are filled in */
_Noreturn void run_end(void);                       /* leaves the game */
void run_apply(struct duck_action action);          /* to the game at once */

/* the modules that own a part of the state */
void data_hunk_init(void *data);                    /* generated: the initial DATA */
void arena_init(void);
void paula_init(void);
void paula_reach(int32_t clocks);
void adf_release(void);
const uint8_t *shown_planes(int *depth, const uint8_t *planes[5]);

/* guard.c */
void guard_init(void);

/* proof.c: what a checked run is given and logs; all of it does nothing in a run without proof */
void proof_poll(uint32_t input);
void proof_sound(uint16_t number);
void proof_paula(uint32_t offset, uint32_t value, int block);
void proof_tick(void);
int32_t proof_late(void);                           /* clocks the next VBlank server comes late */
int proof_lost(int channel);                        /* the channel's first interrupt gets lost */
int proof_kept(int channel);                        /* the channel goes on where it was switched off */
void proof_half_command(int step);                  /* play_sound has got half way */
int32_t proof_start(int32_t usual);                 /* clocks to a channel's first word */
uint32_t proof_rest(void);                          /* what the interrupted program had in the 68000's d1 */
int proof_seed(uint16_t *seed);                     /* 1: the recorded seed */
int proof_paced(void);                              /* the original's time replaces the time of the drawing */
int proof_behind(void);                             /* a wait may not run on */
void proof_time(const char *what, int value);
void proof_callers(const void *frame);
int proof_strict(void);
int proof_failed(const struct duck_run *run);
void proof_release(void);

#endif
