/* Port version of src/recovered/ov11/ov11_F_4610.c (jg_advance_scheduled_sprite_motion).
   The original loads holder->target before it looks at `remaining`, and uses it only when
   `remaining` is positive. A record that was never started holds no valid holder: past the
   right end of the jungle the level loop indexes jg_entity_row_dispatch_records beyond its
   13 rows and arrives here with a record outside the platform table. The 68000 reads whatever
   lies at that address and goes on; the host faults. The load moves to where its value is
   used, through the guest memory check. Everything else is the recovered unit, translated. */
#include "aztec.h"
uint32_t m68k_rd32(uint32_t address);
#pragma pack(push, 2)
struct Target {
    int16_t x;
    int16_t y;
    char pad[48];
    char state;
};

struct Holder {
    struct Target *target;
    char state;                             /* low byte of the frame word (port_gen WORD_BYTE_PAIRS) */
    char pad0;
    char pad1[6];
    int16_t x;
    int16_t y;
};

struct Motion {
    int16_t x;
    int16_t y;
    char pad[8];
    int16_t remaining;
    int16_t active;
    struct Holder *holder;
};
#pragma pack(pop)

extern int16_t G_h01_8A3E;
extern int16_t F_h00_34E0();

int16_t F_h11_4610(motion)
struct Motion *motion;
{
    struct Holder *holder;
    struct Target *target;

    holder = motion->holder;
    if (motion->remaining > 0) {
        target = (struct Target *)(uintptr_t)m68k_rd32((uint32_t)(uintptr_t)holder);
        if (target) {                       /* 0: no such holder, already reported as a fault */
            target->x = motion->x + holder->x - G_h01_8A3E;
            target->y = motion->y + holder->y;
            target->state = holder->state;
            F_h00_34E0(target);
        }
        motion->remaining--;
        if (motion->remaining == 0)
            motion->active = 0;
    }
}
