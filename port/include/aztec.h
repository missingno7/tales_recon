/* aztec.h - the Aztec C 3.6 data model made explicit for the generated game code.
   Included first by every unit tools/port_gen.py writes (docs/sdl3-port.md). */
#ifndef AZTEC_H
#define AZTEC_H
#include <stdint.h>
#include <stddef.h>

/* Aztec's float and double: a Motorola fast floating point number, its 32 bits as the 68000
   holds them (port/ffp.c). tools/aztec_int.py writes float arithmetic out as these calls. */
typedef uint32_t ffp_t;
ffp_t ffp_add(ffp_t a, ffp_t b);
ffp_t ffp_sub(ffp_t a, ffp_t b);
ffp_t ffp_mul(ffp_t a, ffp_t b);
ffp_t ffp_div(ffp_t a, ffp_t b);
ffp_t ffp_neg(ffp_t x);
int ffp_cmp(ffp_t a, ffp_t b);                      /* below, at or above 0 */
ffp_t ffp_from_int(int32_t value);
int32_t ffp_to_int(ffp_t x);                        /* towards 0 */

/* A narrower view of a scalar - `((char *)&i)[1]`, the low byte of a 16-bit i on the 68000 -
   names the same value bits on a little-endian host when its index is counted from the
   other end. Structures, arrays and views as wide as the object are left as they are.
   port_gen.py rewrites every `((T *)&x)[k]` of the game code to BE_VIEW(T, x, k). */
/* the memory of the run that executes (port/run.c): DATA and BSS, and the sound driver's tables */
extern char *game_data, *game_tables;
/* the run's clock: busy-waits on interrupt state wait one frame per pass */
void platform_spin_frame(void);
void platform_finish_sound(void);                   /* the samples of the scene are about to go */
/* every call of the input poll: a loop pass that polls without waiting waits one frame */
void platform_input_pass(int site);
#define POLL_PASS(site, call) ({ platform_input_pass(site); call; })
void m68k_extend(int x);                             /* the 68000's X flag at the next assembly call */
/* custom chip and CIA registers the game reads (port/run.c) */
uint16_t amiga_read16(uint32_t address);

#define BE_SCALAR(x) _Generic((x), int16_t: 1, uint16_t: 1, int32_t: 1, uint32_t: 1, default: 0)
#define be_view(size, x, k) ((char *)&(x) + (int)(size) * \
    (BE_SCALAR(x) && (size) < sizeof(x) ? (int)(sizeof(x) / (size)) - 1 - (k) : (k)))
#define BE_VIEW(T, x, k) (*(T *)be_view(sizeof(T), x, k))   /* tools/aztec_int.py writes be_view */
#endif
