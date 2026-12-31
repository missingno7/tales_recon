/* m68k.h - what the translated 68000 assembly runs on (tools/asm_port.py, docs/sdl3-port.md).

   The reconstructed assembly (audio driver, Paula interrupt handlers, VBlank server and
   colour callbacks) is translated instruction by instruction into C on this register file.
   The registers belong to the run (run.h); m68k_ops.h holds what the translated code uses.
   Addresses are host addresses (the port is a 32-bit build). Memory is the game's own:
   the DATA hunk and the heap hold host-order values written by the C code, so they are
   read and written in host order; the TYPED_CODE_DATA tables keep the 68000's big-endian
   bytes and are registered as big-endian regions; 0xDFF000-0xDFF1FF is the custom chip
   set (Paula). A code address is M68K_CODE_BASE + its original CODE offset: the DATA
   hunk's code pointers (`recon_h00_544C + 200`) and the Interrupt structures hold such
   keys, and m68k_run() dispatches them to the translated code. */
#ifndef M68K_H
#define M68K_H
#include <stdint.h>
#include <string.h>

#define M68K_CODE_BASE 0x70000000u

struct m68k_state {
    uint32_t d[8], a[8];
    int x, n, z, v, c;
};

/* memory */
uint32_t m68k_rd8(uint32_t address);
uint32_t m68k_rd16(uint32_t address);
uint32_t m68k_rd32(uint32_t address);
void m68k_wr8(uint32_t address, uint32_t value);
void m68k_wr16(uint32_t address, uint32_t value);
void m68k_wr32(uint32_t address, uint32_t value);
void m68k_memory(void *start, uint32_t size, int big_endian);   /* register guest memory */
void m68k_big_endian(void *start, uint32_t size);   /* register a big-endian region */
static inline void m68k_put_be32(void *at, uint32_t value)
{
    uint8_t *p = (uint8_t *)at;
    p[0] = (uint8_t)(value >> 24); p[1] = (uint8_t)(value >> 16); p[2] = (uint8_t)(value >> 8); p[3] = (uint8_t)value;
}
/* control: run the translated code at a code address until its rts */
void m68k_run(uint32_t pc);                          /* generated (asm_code.c) */
void m68k_bad_entry(uint32_t pc);
static inline int m68k_is_code(uint32_t address) { return address >= M68K_CODE_BASE && address < M68K_CODE_BASE + 0x10000u; }

/* entry from the port: C calls (arguments pushed as Aztec C pushes them: 'w' 16-bit,
   'l' 32-bit, right to left) and interrupts (a1 = is_Data, a5 = is_Code). Both return d0
   and leave the caller's registers as they were. All entries of a run come one after the other,
   as the Amiga ran them on one CPU. */
uint32_t m68k_entry(uint32_t pc, const char *widths, const uint32_t *args);
uint32_t m68k_interrupt(uint32_t code, uint32_t data, uint32_t a0);
void m68k_extend(int x);                             /* the X flag the next call from C finds */
void asm_tables_init(void);                          /* generated (asm_tables.c) */

/* the custom chips (paula.c) */
uint32_t custom_read16(uint32_t offset);
void custom_write16(uint32_t offset, uint32_t value);
#endif
