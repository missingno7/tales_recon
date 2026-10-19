/* Port version of src/recovered/ov11/ov11_F_41F6.c (jg_start_animation_sequence).
   The original reads the animation descriptor's first countdown through state->address
   even when no case set it. On the Amiga a NULL address reads low memory (the ExecBase
   pointer at 4); on the host it faults. That read goes through amiga_read16, which
   returns the reference machine's low memory (port/m68k.c). Everything else is the
   recovered unit, translated. */
#include "aztec.h"
/* The staged unit's link names. */
#define F_h00_57D2 recon_h00_57D2
#define F_h00_86A8 Delay
#pragma pack(push, 2)
struct State {
    int16_t value0;
    int16_t value2;
    int16_t unused4;
    int16_t value6;
    int16_t value8;
    int16_t code;
    int16_t unusedc;
    int16_t unusede;
    char *address;
    int16_t value14;
};

struct Target {
    char padding[6];
    int16_t value6;
};

extern char G_h01_9F0C[1];
extern char G_h01_9C2C[1];
extern char G_h01_9CBC[1];
extern char G_h01_9CFC[1];
extern char G_h01_9CEC[1];
extern char G_h01_9EBC[1];
extern char G_h01_9EAC[1];
extern char G_h01_9D9C[1];
extern char G_h01_9E5C[1];
extern char G_h01_9D6C[1];
extern char G_h01_9D3C[1];
extern char G_h01_9D4C[1];
extern char G_h01_9D2C[1];
extern int16_t F_h00_57D2();
extern int16_t F_h00_86A8();

int16_t F_h11_41F6(mode, state, kind, value0, value2)
int16_t mode;
struct State *state;
int16_t kind;
int16_t value0;
int16_t value2;
{
    state->value6 = 0;
    state->value14 = kind;
    state->value0 = value0;
    state->value2 = value2;

    switch (mode) {
    case 33:
        state->address = G_h01_9F0C;
        state->code = 4;
        F_h00_57D2(89);
        break;
    case 24:
        switch (kind) {
        case 1:
            state->code = 1;
            state->address = G_h01_9C2C;
            break;
        case 3:
            state->code = 6;
            state->address = G_h01_9C2C;
            break;
        }
        break;
    case 11:
        switch (kind) {
        case 14:
            state->code = 0;
            state->address = G_h01_9CEC;
            break;
        case 18:
            state->code = 0;
            state->address = G_h01_9CFC;
            break;
        case 19:
            state->code = 3;
            state->address = G_h01_9CBC;
            break;
        }
        break;
    case 8:
        switch (kind) {
        case 20:
            state->code = 1;
            state->address = G_h01_9EAC;
            break;
        case 45:
            state->code = 5;
            state->address = G_h01_9EBC;
            break;
        }
        break;
    case 2:
        switch (kind) {
        case 12:
            state->code = 2;
            state->address = G_h01_9D4C;
            break;
        case 11:
            state->code = 2;
            state->address = G_h01_9D2C;
            break;
        case 15:
            state->code = 3;
            state->address = G_h01_9D6C;
            break;
        case 13:
            state->code = 0;
            state->address = G_h01_9D3C;
            break;
        case 18:
            state->code = 12;
            state->address = G_h01_9D9C;
            F_h00_57D2(0);
            F_h00_86A8((int32_t)5);
            F_h00_57D2(97);
            break;
        case 17:
            state->code = 5;
            state->address = G_h01_9E5C;
            break;
        case 16:
            state->code = 0;
            state->address = G_h01_9E5C;
            break;
        }
        break;
    }
    /* Mode 2 has no case for kind 14, which jg_initialize_actor_states passes: a fresh
       record keeps address 0 and the 68000 reads the word at address 6. */
    if ((uintptr_t)state->address < 0x10000)
        state->value8 = (int16_t)amiga_read16((uint32_t)(uintptr_t)state->address + 6);
    else
        state->value8 = ((struct Target *)state->address)->value6;
}
#pragma pack(pop)
