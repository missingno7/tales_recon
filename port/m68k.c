/* m68k.c - memory, entry and interrupt glue for the translated 68000 assembly (m68k.h). */
#include <string.h>

#include "m68k_ops.h"

/* ---- memory: the regions the guest owns - the DATA hunk and the exec arena in host
   order, the tables and the 68000 stack big-endian - and the custom chips. An access
   anywhere else (a stream read through bytes that are not a pointer) reads 0 and is
   logged: the Amiga reads bus noise there and carries on, the host would fault. ---- */
void m68k_memory(void *start, uint32_t size, int big_endian)
{
    enum { ROOM = sizeof run->regions / sizeof run->regions[0] };
    if (run->region_count < ROOM)
        run->regions[run->region_count++] = (struct region){ (uint32_t)(uintptr_t)start, (uint32_t)(uintptr_t)start + size, big_endian };
}

void m68k_big_endian(void *start, uint32_t size) { m68k_memory(start, size, 1); }

/* 1: big-endian, 0: host order, -1: not guest memory. Big-endian regions lie inside the
   DATA hunk, so they are found first. */
static int region(uint32_t address, uint32_t size)
{
    int found = -1;
    for (int i = 0; i < run->region_count; i++)
        if (address >= run->regions[i].start && address + size <= run->regions[i].end) {
            if (run->regions[i].big) return 1;
            found = 0;
        }
    return found;
}

/* The first bytes of the 68000's address space as the reference A500 holds them while the game
   runs (measured: the WinUAE chip RAM dump, KS1.3 with 512K chip + 512K slow RAM): zero, then
   at 4 the ExecBase pointer. The game reads here through a NULL pointer (jg_start_animation_
   sequence, port/override/ov11_F_41F6.c); the host would fault. */
static const uint8_t low_memory[8] = { 0x00, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x02, 0x76 };

static int low(uint32_t address, uint32_t size) { return address + size <= sizeof low_memory; }

static uint32_t low_read(uint32_t address, uint32_t size)
{
    uint32_t value = 0;
    while (size--) value = value << 8 | low_memory[address++];
    return value;
}

static uint32_t outside(uint32_t address, const char *access)
{
    platform_log("m68k: %s outside guest memory at %08X: reads 0, writes are dropped", access, address);
    platform_fault("guest memory access outside the game's memory");   /* ends a --strict run */
    return 0;
}

static int custom(uint32_t address) { return address >= 0xDFF000u && address < 0xDFF200u; }

uint32_t m68k_rd8(uint32_t address)
{
    if (low(address, 1)) return low_read(address, 1);
    if (custom(address)) {
        uint32_t word = custom_read16((address & ~1u) - 0xDFF000u);
        return address & 1 ? word & 0xFF : word >> 8;
    }
    if (region(address, 1) < 0) return outside(address, "read");
    return *(const uint8_t *)(uintptr_t)address;
}

uint32_t m68k_rd16(uint32_t address)
{
    const uint8_t *p = (const uint8_t *)(uintptr_t)address;
    uint16_t value;
    int kind;
    if (low(address, 2)) return low_read(address, 2);
    if (custom(address)) return custom_read16(address - 0xDFF000u);
    if ((kind = region(address, 2)) < 0) return outside(address, "read");
    if (kind) return (uint32_t)p[0] << 8 | p[1];
    memcpy(&value, p, 2);
    return value;
}

uint32_t m68k_rd32(uint32_t address)
{
    const uint8_t *p = (const uint8_t *)(uintptr_t)address;
    uint32_t value;
    int kind;
    if (low(address, 4)) return low_read(address, 4);
    if (custom(address)) return custom_read16(address - 0xDFF000u) << 16 | custom_read16(address + 2 - 0xDFF000u);
    if ((kind = region(address, 4)) < 0) return outside(address, "read");
    if (kind) return (uint32_t)p[0] << 24 | (uint32_t)p[1] << 16 | (uint32_t)p[2] << 8 | p[3];
    memcpy(&value, p, 4);
    return value;
}

void m68k_wr8(uint32_t address, uint32_t value)
{
    if (custom(address)) { platform_log("byte write to custom %X", address); return; }
    if (region(address, 1) < 0) { outside(address, "write"); return; }
    *(uint8_t *)(uintptr_t)address = (uint8_t)value;
}

void m68k_wr16(uint32_t address, uint32_t value)
{
    uint8_t *p = (uint8_t *)(uintptr_t)address;
    uint16_t v = (uint16_t)value;
    int kind;
    if (custom(address)) { custom_write16(address - 0xDFF000u, v); return; }
    if ((kind = region(address, 2)) < 0) { outside(address, "write"); return; }
    if (kind) { p[0] = (uint8_t)(v >> 8); p[1] = (uint8_t)v; return; }
    memcpy(p, &v, 2);
}

void m68k_wr32(uint32_t address, uint32_t value)
{
    uint8_t *p = (uint8_t *)(uintptr_t)address;
    int kind;
    if (custom(address)) {
        custom_write16(address - 0xDFF000u, value >> 16);
        custom_write16(address + 2 - 0xDFF000u, value & 0xFFFF);
        return;
    }
    if ((kind = region(address, 4)) < 0) { outside(address, "write"); return; }
    if (kind) { m68k_put_be32(p, value); return; }
    memcpy(p, &value, 4);
}

void m68k_bad_entry(uint32_t pc)
{
    platform_log("m68k: no translated code at %08X", pc);
}

/* ---- entries: a 68000 stack of our own; everything runs one after the other on the run's thread ---- */
static void enter(struct m68k_state *saved)
{
    *saved = m68k;
    if (run->depth++ == 0) A(7) = (uint32_t)(uintptr_t)(run->stack + sizeof run->stack - 16);
    A(4) = (uint32_t)(uintptr_t)run->data + 0x7FFE;     /* Aztec small data: A4 */
}

static uint32_t leave(const struct m68k_state *saved)
{
    uint32_t result = D(0);
    m68k = *saved;
    run->depth--;
    return result;
}

/* The X flag between two calls from C: compiled code only changes it by arithmetic. */
void m68k_extend(int x) { run->extend = x; }

uint32_t m68k_entry(uint32_t pc, const char *widths, const uint32_t *args)
{
    struct m68k_state saved;
    uint32_t pushed = 0;
    if (pc == 0x57D2u)                                     /* play_sound: a sound command */
        platform_sound((uint16_t)args[0]);
    enter(&saved);
    for (int i = (int)strlen(widths) - 1; i >= 0; i--)
        if (widths[i] == 'w') { A(7) -= 2; m68k_wr16(A(7), args[i]); pushed += 2; }
        else { A(7) -= 4; m68k_wr32(A(7), args[i]); pushed += 4; }
    m68k_push32(0);
    m68k.x = run->extend;
    m68k_run(pc);
    run->extend = m68k.x;
    A(7) += pushed;
    return leave(&saved);
}

uint32_t m68k_interrupt(uint32_t code, uint32_t data, uint32_t a0)
{
    struct m68k_state saved;
    enter(&saved);
    A(0) = a0; A(1) = data; A(5) = code;
    m68k_push32(0);
    m68k_run(code);
    return leave(&saved);
}
