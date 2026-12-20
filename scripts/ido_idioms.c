#include "types.h"

extern s32 produce(s32);
extern s32 consume(s32, s32);
extern void pair(s32 *, s32);

/* Address escape makes slot placement measurable. */
s32 split(s32 x) {
    s32 a, b, c, d;
    s32 result;
    a = produce(x);
    b = produce(a);
    c = produce(b);
    d = produce(c);
    pair(&result, d);
    return result;
}

s32 reuse(s32 x) {
    s32 a;
    s32 result;
    a = produce(x);
    a = produce(a);
    a = produce(a);
    a = produce(a);
    pair(&result, a);
    return result;
}

/* Same value flow with no named memory requirement. */
s32 split_reg(s32 x) {
    s32 a, b, c, d;
    a = produce(x);
    b = produce(a);
    c = produce(b);
    d = produce(c);
    return d;
}

s32 reuse_reg(s32 x) {
    s32 a;
    a = produce(x);
    a = produce(a);
    a = produce(a);
    a = produce(a);
    return a;
}

s32 nested(s32 x) {
    return consume(produce(produce(produce(x))), 7);
}
s32 staged(s32 x) {
    x = produce(x);
    x = produce(x);
    x = produce(x);
    return consume(x, 7);
}

/* Preserve both original and advanced pointers across a call. */
s32 base_first(s32 *p) {
    s32 *base = p;
    s32 *next = p + 1;
    s32 a = produce(*base);
    return consume(a + *base, *next);
}
s32 next_first(s32 *p) {
    s32 *next = p + 1;
    s32 *base = p;
    s32 a = produce(*base);
    return consume(a + *base, *next);
}

s32 branch(s32 x) {
    if (x) return consume(x, 0);
    return produce(0);
}
s32 branch_local(s32 x) {
    s32 value = 0;
    if (x) return consume(x, value);
    return produce(value);
}

s32 nested_out(s32 x) {
    s32 result;
    pair(&result, produce(produce(produce(x))));
    return result;
}
s32 staged_out(s32 x) {
    s32 result;
    x = produce(x);
    x = produce(x);
    x = produce(x);
    pair(&result, x);
    return result;
}

/* Keep four independent values live across the producer and output calls. */
s32 pressure_split(s32 x, s32 y, s32 z, s32 w) {
    s32 result, a, b, c;
    a = produce(x);
    b = produce(a);
    c = produce(b);
    pair(&result, c);
    return result + x + y + z + w;
}
s32 pressure_reuse(s32 x, s32 y, s32 z, s32 w) {
    s32 result, a;
    a = produce(x);
    a = produce(a);
    a = produce(a);
    pair(&result, a);
    return result + x + y + z + w;
}

/* A join before the escaped output. */
s32 join_split(s32 x) {
    s32 a, b, result;
    a = produce(x);
    if (a < 0) b = produce(a);
    else b = consume(a, x);
    pair(&result, b);
    return result;
}
s32 join_reuse(s32 x) {
    s32 result, original = x;
    x = produce(x);
    if (x < 0) x = produce(x);
    else x = consume(x, original);
    pair(&result, x);
    return result;
}

/* Same sequence of even-indexed loads through a byte or word cursor. */
s32 word_step(s32 *p, s32 count) {
    s32 total = 0;
    while (count-- > 0) {
        total += produce(*p);
        p += 2;
    }
    return total;
}
s32 byte_step(s32 *base, s32 count) {
    u8 *p = (u8 *)base;
    s32 total = 0;
    while (count-- > 0) {
        total += produce(*(s32 *)p);
        p += 8;
    }
    return total;
}
