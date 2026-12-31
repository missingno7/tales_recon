/* duck_proof.h - what the checks ask of a run beyond playing it (tools/route_check.py, main.c).
   Everything here is called between two advances. */
#ifndef DUCK_PROOF_H
#define DUCK_PROOF_H
#include "include/duck_run.h"

#include <stdio.h>

struct duck_proof {
    const uint16_t *seeds;          /* taken in order instead of the run's own */
    size_t seed_count;
    const char *pace;               /* a log of the original's writes to Paula (tools/game_boot.py --paula): every poll
                                       and sound waits for the original's frame, and drawing takes no time. "poll N CLOCKS"
                                       also says how far that frame was, for the sound's state */
    const char *hardware;           /* where the original's interrupts met by chance (tools/paula_check.py), as lines
                                       "late TICK CLOCKS": the VBlank server of that frame came so much later;
                                       "lost TICK CHANNEL": the interrupt of the channel's first word, started in that
                                       frame, was cleared together with the ones before it;
                                       "kept TICK CHANNEL": the channel, switched on in that frame, went on with its old
                                       block;
                                       "start TICK CLOCKS": the channels switched on in that frame began so many clocks
                                       after its server;
                                       "sound NUMBER": that sound command, counted from 0, met the next VBlank;
                                       "half NUMBER STEP": it met it half way, with the new score set
                                       (0) and with the old volume steps cleared too (1);
                                       "rest TICK VALUE": the upper half of the 68000's d1 at that frame's server */
    FILE *paula;                    /* the same log of this run */
    FILE *timing;                   /* "FRAME INPUT what value" for polls, waits and sounds */
    bool strict;                    /* a fault ends the run */
    bool callers;                   /* keep the return addresses of the code that polls */
};

/* Before the first advance. 0 when the pace cannot be read. */
int duck_run_prove(struct duck_run *run, const struct duck_proof *proof);

/* An action that takes effect at once: at an input step, before the game reads it, or at a wait. */
void duck_run_act(struct duck_run *run, struct duck_action action);

/* The DATA and BSS of the game at its original offsets, in host byte order. */
const void *duck_run_state(const struct duck_run *run, size_t *size);
/* Where the state's pointers can lead: JSON for tools/game_compare.py. */
void duck_run_layout(const struct duck_run *run, FILE *out);
/* `size` bytes at an address found in the state; 0 when it is not the run's memory. */
int duck_run_peek(const struct duck_run *run, uint32_t address, void *bytes, uint32_t size);
/* The colours and the five bitplanes on screen, as tools/game_boot.py --pictures takes them. */
void duck_run_planes(const struct duck_run *run, FILE *out);
/* The code that polls, callers outwards, ended by 0. */
const uint32_t *duck_run_callers(const struct duck_run *run);
size_t duck_run_seeds_missing(const struct duck_run *run);

extern FILE *platform_log_file;     /* the log of all runs, or NULL */
#endif
