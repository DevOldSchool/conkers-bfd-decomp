/* Standalone IDO controls. US o32 uses 32-bit long and 8-bit unsigned char. */

extern long produce(long);
extern long consume(long, long);
extern void pair(long *, long);

/* Address escape makes slot placement measurable. */
long split(long x) {
    long a, b, c, d;
    long result;
    a = produce(x);
    b = produce(a);
    c = produce(b);
    d = produce(c);
    pair(&result, d);
    return result;
}

long reuse(long x) {
    long a;
    long result;
    a = produce(x);
    a = produce(a);
    a = produce(a);
    a = produce(a);
    pair(&result, a);
    return result;
}

/* Same value flow with no named memory requirement. */
long split_reg(long x) {
    long a, b, c, d;
    a = produce(x);
    b = produce(a);
    c = produce(b);
    d = produce(c);
    return d;
}

long reuse_reg(long x) {
    long a;
    a = produce(x);
    a = produce(a);
    a = produce(a);
    a = produce(a);
    return a;
}

long nested(long x) {
    return consume(produce(produce(produce(x))), 7);
}
long staged(long x) {
    x = produce(x);
    x = produce(x);
    x = produce(x);
    return consume(x, 7);
}

/* Preserve both original and advanced pointers across a call. */
long base_first(long *p) {
    long *base = p;
    long *next = p + 1;
    long a = produce(*base);
    return consume(a + *base, *next);
}
long next_first(long *p) {
    long *next = p + 1;
    long *base = p;
    long a = produce(*base);
    return consume(a + *base, *next);
}

long branch(long x) {
    if (x) return consume(x, 0);
    return produce(0);
}
long branch_local(long x) {
    long value = 0;
    if (x) return consume(x, value);
    return produce(value);
}

long nested_out(long x) {
    long result;
    pair(&result, produce(produce(produce(x))));
    return result;
}
long staged_out(long x) {
    long result;
    x = produce(x);
    x = produce(x);
    x = produce(x);
    pair(&result, x);
    return result;
}

/* Keep four independent values live across the producer and output calls. */
long pressure_split(long x, long y, long z, long w) {
    long result, a, b, c;
    a = produce(x);
    b = produce(a);
    c = produce(b);
    pair(&result, c);
    return result + x + y + z + w;
}
long pressure_reuse(long x, long y, long z, long w) {
    long result, a;
    a = produce(x);
    a = produce(a);
    a = produce(a);
    pair(&result, a);
    return result + x + y + z + w;
}

/* A join before the escaped output. */
long join_split(long x) {
    long a, b, result;
    a = produce(x);
    if (a < 0) b = produce(a);
    else b = consume(a, x);
    pair(&result, b);
    return result;
}
long join_reuse(long x) {
    long result, original = x;
    x = produce(x);
    if (x < 0) x = produce(x);
    else x = consume(x, original);
    pair(&result, x);
    return result;
}

/* Same sequence of even-indexed loads through a byte or word cursor. */
long word_step(long *p, long count) {
    long total = 0;
    while (count-- > 0) {
        total += produce(*p);
        p += 2;
    }
    return total;
}
long byte_step(long *base, long count) {
    unsigned char *p = (unsigned char *)base;
    long total = 0;
    while (count-- > 0) {
        total += produce(*(long *)p);
        p += 8;
    }
    return total;
}
