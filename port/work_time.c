/* work_time.c - the frames a loop pass cost on the A500, where that cost paces the game.

   Some loops have no timer: each pass computes, draws, swaps the display buffer
   (switch_display_buffer -> WaitBOVP) and polls the joystick, so their speed is the time the
   68000 and the blitter spend on a pass. The port spends none of it, and WaitBOVP returns
   after one frame. For these loops the port charges the measured A500 time instead: WaitBOVP
   returns at the frame where the pass would have ended (platform_wait_pass in main.c).

   Each loop is entered through its scene function, which the linker wraps (--wrap, in
   CMakeLists.txt) so that the pace is set for the scene's duration. The numbers are frames
   per pass of the reference A500 (WinUAE, 68000, OCS, KS1.3), measured by
   tools/game_boot.py over a replay (docs/sdl3-port.md, "Work time"). */
#include "amiga.h"

/* plane_scene (ov05): the flight loop, 4.6-5.2 frames per pass over 1,500 passes of a
   flight to the Congo, mean 4.9 (its takeoff and landing animations: 4.4-5.0). */
extern int16_t __real_plane_scene(int16_t a, char b);
int16_t __wrap_plane_scene(int16_t a, char b)
{
    int16_t result;
    platform_pace(4.9);
    result = __real_plane_scene(a, b);
    platform_pace(0);
    return result;
}

/* jg_run (ov11): the jungle, 4.56 frames per pass over 729 buffer swaps of the same replay
   (mostly 4 or 5). */
extern int16_t __real_jg_run(int16_t arg);
int16_t __wrap_jg_run(int16_t arg)
{
    int16_t result;
    platform_pace(4.56);
    result = __real_jg_run(arg);
    platform_pace(0);
    return result;
}
