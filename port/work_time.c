/* work_time.c - the frames the A500 spends on drawing.

   Most loops of the game have no clock of their own: a pass draws, swaps the bitmaps
   (switch_display_buffer -> WaitBOVP) and polls, so the game runs as fast as the 68000 and the
   blitter draw. The port draws in no time, so it counts what a pass asked for and charges the
   time the reference A500 took for it. platform_work_frames gives the whole frames; the game's
   next wait then starts where the machine's would have.

   The costs are one least-squares fit over the 12,301 passes without a delay or a file read on
   eight routes, in every scene (tools/route_timing.py --fit: the original's frame of every poll
   against the port's counts). They leave a spread of 0.4 frames, about what rounding to whole
   frames costs. The rate of a plain blit was held at 5.7 colour clocks a word, the best of four
   tried. Four routes that took no part in the fit come out 3 to 6 per cent fast
   (docs/sdl3-port.md, "Work time"). Loading is not charged: the drive of an emulator says
   nothing about the player's machine. */
#include "run.h"

void platform_work(int kind, uint32_t amount) { run->work_done[kind] += amount; }

static const double frames_each[WORK_KINDS] = {
    [WORK_BLITS] = 0.0377,          /* a BltBitMap call */
    [WORK_BLIT_WORDS] = 8.0e-5,     /* 16 pixels of one plane */
    [WORK_SPRITES] = 0.327,         /* a draw_masked_sprite call, with its two allocations */
    [WORK_SPRITE_WORDS] = 2.46e-4,  /* four blitter channels, five bitplanes on screen */
    [WORK_MASK_WORDS] = 8.18e-5,    /* build_sprite_mask, over all frames of the sprite */
    [WORK_CHARACTERS] = 0.0208,
    [WORK_CLEARS] = 1.54,           /* a SetRast of the whole picture */
    [WORK_LINES] = 0.0227,          /* a line or a pixel */
};

/* Whole frames of work since the last call. The rest is lost, as on the machine: every wait
   ends at a frame's end, and the next work starts there. */
int platform_work_frames(void)
{
    double frames = 0;
    for (int i = 0; i < WORK_KINDS; i++) {
        frames += frames_each[i] * (run->work_done[i] - run->work_charged[i]);
        run->work_charged[i] = run->work_done[i];
    }
    return (int)frames;
}
