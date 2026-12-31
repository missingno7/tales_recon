/* m68k_ops.h - the 68000 as the translated assembly (build/port-gen/asm_code.c) spells it. */
#ifndef M68K_OPS_H
#define M68K_OPS_H
#include "run.h"

#define m68k (run->cpu)
#define D(i) m68k.d[i]
#define A(i) m68k.a[i]

static inline void m68k_push32(uint32_t value) { A(7) -= 4; m68k_wr32(A(7), value); }

/* condition codes */
#define M68K_MASK(s) ((s) == 1 ? 0xFFu : (s) == 2 ? 0xFFFFu : 0xFFFFFFFFu)
#define M68K_MSB(s) ((s) == 1 ? 0x80u : (s) == 2 ? 0x8000u : 0x80000000u)

static inline uint32_t m68k_logic(uint32_t r, int s)
{
    r &= M68K_MASK(s);
    m68k.n = (r & M68K_MSB(s)) != 0; m68k.z = r == 0; m68k.v = m68k.c = 0;
    return r;
}
static inline uint32_t m68k_add(uint32_t d, uint32_t s, int size)
{
    uint32_t m = M68K_MASK(size), r;
    d &= m; s &= m; r = (d + s) & m;
    m68k.c = m68k.x = size == 4 ? r < d : (d + s) > m;
    m68k.v = ((~(d ^ s) & (d ^ r)) & M68K_MSB(size)) != 0;
    m68k.n = (r & M68K_MSB(size)) != 0; m68k.z = r == 0;
    return r;
}
static inline uint32_t m68k_sub(uint32_t d, uint32_t s, int size)
{
    uint32_t m = M68K_MASK(size), r;
    d &= m; s &= m; r = (d - s) & m;
    m68k.c = m68k.x = s > d;
    m68k.v = (((d ^ s) & (d ^ r)) & M68K_MSB(size)) != 0;
    m68k.n = (r & M68K_MSB(size)) != 0; m68k.z = r == 0;
    return r;
}
static inline void m68k_cmp(uint32_t d, uint32_t s, int size)
{
    int x = m68k.x;
    m68k_sub(d, s, size);
    m68k.x = x;
}
static inline uint32_t m68k_lsl(uint32_t v, uint32_t count, int size)
{
    uint32_t bits = (uint32_t)size * 8, m = M68K_MASK(size);
    v &= m;
    if (count) {
        m68k.c = m68k.x = count <= bits ? (v >> (bits - count)) & 1 : 0;
        v = count >= bits ? 0 : (v << count) & m;
    } else m68k.c = 0;
    m68k.v = 0; m68k.n = (v & M68K_MSB(size)) != 0; m68k.z = v == 0;
    return v;
}
static inline uint32_t m68k_lsr(uint32_t v, uint32_t count, int size)
{
    uint32_t bits = (uint32_t)size * 8;
    v &= M68K_MASK(size);
    if (count) {
        m68k.c = m68k.x = count <= bits ? (v >> (count - 1)) & 1 : 0;
        v = count >= bits ? 0 : v >> count;
    } else m68k.c = 0;
    m68k.v = 0; m68k.n = (v & M68K_MSB(size)) != 0; m68k.z = v == 0;
    return v;
}
static inline uint32_t m68k_roxl(uint32_t v, uint32_t count, int size)
{
    uint32_t m = M68K_MASK(size);
    v &= m;
    for (uint32_t i = 0; i < count; i++) {
        int out = (v & M68K_MSB(size)) != 0;
        v = ((v << 1) | (uint32_t)m68k.x) & m;
        m68k.x = out;
    }
    m68k.c = m68k.x; m68k.v = 0; m68k.n = (v & M68K_MSB(size)) != 0; m68k.z = v == 0;
    return v;
}
static inline uint32_t m68k_roxr(uint32_t v, uint32_t count, int size)
{
    uint32_t m = M68K_MASK(size);
    v &= m;
    for (uint32_t i = 0; i < count; i++) {
        int out = v & 1;
        v = (v >> 1) | (m68k.x ? M68K_MSB(size) : 0);
        m68k.x = out;
    }
    m68k.c = m68k.x; m68k.v = 0; m68k.n = (v & M68K_MSB(size)) != 0; m68k.z = v == 0;
    return v;
}
#endif
