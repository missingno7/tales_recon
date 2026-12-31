/* ffp.c - the arithmetic of mathffp.library (Kickstart 1.3), on which Aztec C's float runs.

   A number is a 24-bit mantissa with its top bit set, then a byte of sign (bit 7) and exponent
   (bias 64); zero is all zero bits. IEEE single precision has as many mantissa bits but another
   rounding, so the plane's speed and position drift apart in the last bits and cross a whole
   pixel at another frame. Each operation here gives the library's own bits, including the
   guard bits it drops: tools/ffp_check.py runs the ROM's code beside it. Overflow gives the
   largest number, underflow zero, as there. */
#include "aztec.h"

#define MANTISSA(x) ((x) & 0xFFFFFF00u)
#define EXPONENT(x) ((int)((x) & 0x7F))
#define SIGN(x) ((x) & 0x80u)

static ffp_t packed(uint32_t mantissa, int exponent, uint32_t sign)
{
    if (exponent > 0x7F) return 0xFFFFFF7Fu | sign;
    if (exponent < 0 || !(sign | (uint32_t)exponent)) return 0;   /* only an all-zero byte is zero */
    return MANTISSA(mantissa) | sign | (uint32_t)exponent;
}

ffp_t ffp_neg(ffp_t x) { return x & 0xFF ? x ^ 0x80u : x; }

int ffp_cmp(ffp_t a, ffp_t b)
{
    int high = (int8_t)a, low = (int8_t)b;              /* sign and exponent as one signed byte */
    int order = high != low ? (high > low) - (high < low) : (a > b) - (a < b);
    return high < 0 && low < 0 ? -order : order;
}

ffp_t ffp_add(ffp_t a, ffp_t b)
{
    uint32_t large, small, sum;
    int shift, exponent;
    if (!(b & 0xFF)) return a;
    if (!(a & 0xFF)) return b;
    if (EXPONENT(a) < EXPONENT(b)) { ffp_t swap = a; a = b; b = swap; }
    shift = EXPONENT(a) - EXPONENT(b);
    exponent = EXPONENT(a);
    if (shift >= 24) return a;
    large = MANTISSA(a);
    small = MANTISSA(b) >> shift;
    if (SIGN(a) == SIGN(b)) {
        sum = (large | 0x80u) + small;                  /* 0x80 rounds */
        if (sum < small) {
            sum = sum >> 1 | 0x80000000u;
            exponent++;
        }
        return packed(sum, exponent, SIGN(a));
    }
    if (!shift) {
        if (large == small) return 0;
        if (large < small) return ffp_add(b, a);
        sum = large - small;
    } else {
        sum = (large | 0x80u) - small;
        if (sum & 0x80000000u) return packed(sum, exponent, SIGN(a));
        sum = MANTISSA(sum);
    }
    while (!(sum & 0x80000000u)) { sum <<= 1; exponent--; }
    return packed(sum, exponent, SIGN(a));
}

ffp_t ffp_sub(ffp_t a, ffp_t b) { return ffp_add(a, ffp_neg(b)); }

ffp_t ffp_mul(ffp_t a, ffp_t b)
{
    uint32_t product;
    int exponent = EXPONENT(a) + EXPONENT(b) - 64;
    if (!(a & 0xFF) || !(b & 0xFF)) return 0;
    if (exponent > 0x7F) return 0xFFFFFF7Fu | SIGN(a ^ b);        /* before the product is normalized */
    product = (uint32_t)((uint64_t)MANTISSA(a) * MANTISSA(b) >> 32);
    if (product & 0x80000000u) product += 0x80u;
    else {
        exponent--;
        product += 0x40u;
        if (product & 0x80000000u) exponent++;          /* rounding carried into the top bit */
        else product <<= 1;
    }
    return packed(product, exponent, SIGN(a ^ b));
}

/* The library divides in two 16-bit steps. The first quotient digit is corrected by the
   divisor's low half, the second is not. Dividing by zero traps there; no caller does. */
ffp_t ffp_div(ffp_t a, ffp_t b)
{
    uint32_t rest = MANTISSA(a), high = b >> 16, low = b & 0xFF00u, first, second, taken;
    int borrow;
    int exponent = EXPONENT(a) - EXPONENT(b) + 64;
    if (!(a & 0xFF)) return 0;
    if (!(b & 0xFF)) return 0xFFFFFF7Fu | SIGN(a);
    if (exponent < 0) return 0;
    if (exponent > 0x7F) return 0xFFFFFF7Fu | SIGN(a ^ b);
    if (rest >> 16 >= high) {
        if (++exponent > 0x7F) return 0xFFFFFF7Fu | SIGN(b);  /* the dividend's sign is gone by then */
        rest >>= 1;
    }
    first = rest / high;
    rest = (rest - first * high) << 16;
    taken = low * first;
    borrow = rest < taken;
    rest -= taken;
    while (borrow) {                                    /* the digit was too large */
        first--;
        rest += MANTISSA(b);
        borrow = rest >= MANTISSA(b);
    }
    second = (rest & 0xFFFF0000u) / high;
    if (second > 0xFFFFu) second = 0;                   /* DIVU overflows and leaves the cleared word */
    if (!(first & 0x8000u)) { first = first << 1 | second >> 15; second = second << 1 & 0xFFFFu; exponent--; }
    return packed((first << 16 | second) + 0x80u, exponent, SIGN(a ^ b));
}

ffp_t ffp_from_int(int32_t value)
{
    uint32_t mantissa = value < 0 ? 0u - (uint32_t)value : (uint32_t)value, sign = value < 0 ? 0x80u : 0;
    int exponent = 64 + 32;
    if (!value) return 0;
    while (!(mantissa & 0x80000000u)) { mantissa <<= 1; exponent--; }
    if (mantissa & 0x80u) {
        mantissa += 0x100u;
        if (mantissa < 0x100u) { mantissa = mantissa >> 1 | 0x80000000u; exponent++; }
    }
    return packed(mantissa, exponent, sign);
}

int32_t ffp_to_int(ffp_t x)
{
    int exponent = EXPONENT(x);
    uint32_t value;
    if (exponent <= 64) return 0;
    if (exponent > 64 + 31) {
        if (SIGN(x) && exponent == 64 + 32 && MANTISSA(x) == 0x80000000u) return INT32_MIN;
        return SIGN(x) ? INT32_MIN : INT32_MAX;
    }
    value = MANTISSA(x) >> (64 + 32 - exponent);
    return SIGN(x) ? -(int32_t)value : (int32_t)value;
}
