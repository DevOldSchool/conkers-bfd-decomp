/* SPDX-License-Identifier: MIT */
/*
 * ecvt() for the diagnostic copy of IDO's uopt.
 *
 * The statically recompiled uopt shipped by ido-static-recomp leaves
 * wrapper_ecvt as an assert stub, so the first real number that uopt's
 * register-allocation listing (-Wo,-zdbug:5) prints aborts the compiler.
 * scripts/diagnostic_uopt.py compiles this file to position-independent
 * machine code and splices it into a private copy of uopt under build/, with a
 * branch from the stub. The copy is used only by `./conker probe --regalloc`;
 * it never compiles project objects.
 *
 * Constraints, all checked by the builder: one self-contained function, no
 * relocations (no calls, no data sections), entry at the start of .text.
 *
 * The recompiled program addresses its 32-bit big-endian memory through
 * `mem`: words are stored in host byte order at mem[address] and bytes at
 * mem[address ^ 3].
 */

typedef unsigned char u8;
typedef unsigned int u32;
typedef unsigned long long u64;

/* The caller (the Pascal runtime's real-number writer) passes the addresses of
 * two locals on the emulated stack, which ido-static-recomp places directly
 * below 0x10000000. ecvt returns a static buffer in the original libc; here
 * the digits go to unused stack memory well below those locals. Any other
 * address is refused by trapping, which the cc driver reports. */
#define STACK_FLOOR 0x0FC00000u
#define STACK_CEILING 0x10000000u
#define SCRATCH_BELOW 0x1000u
#define MAX_DIGITS 17
#define EXACT_POWERS 22 /* 10^22 is the largest power of ten a double holds exactly */

typedef u32 __attribute__((may_alias, aligned(1))) word;

u32 uopt_ecvt(u8 *mem, double value, int ndigits, u32 decpt_address, u32 sign_address)
{
    union { double value; u64 bits; } raw;
    u32 buffer = (decpt_address & ~3u) - SCRATCH_BELOW;
    u64 digits = 0;
    u64 limit = 1;
    int exponent = -1;
    int index;

    if (decpt_address < STACK_FLOOR || decpt_address >= STACK_CEILING
        || sign_address < STACK_FLOOR || sign_address >= STACK_CEILING) {
        __builtin_trap();
    }
    raw.value = value;
    *(word *)(mem + sign_address) = (u32)(raw.bits >> 63);
    raw.bits &= ~(1ULL << 63);
    value = raw.value;

    if (((raw.bits >> 52) & 0x7FF) == 0x7FF) {
        /* The caller recognises the first letter of "Infinity"; NaN prints as text too. */
        int nan = (raw.bits & 0xFFFFFFFFFFFFFULL) != 0;
        mem[(buffer + 0) ^ 3] = nan ? 'N' : 'I';
        mem[(buffer + 1) ^ 3] = nan ? 'a' : 'n';
        mem[(buffer + 2) ^ 3] = nan ? 'N' : 'f';
        mem[(buffer + 3) ^ 3] = 0;
        *(word *)(mem + decpt_address) = 0;
        return buffer;
    }
    if (ndigits < 1) {
        ndigits = 1;
    }
    if (ndigits > MAX_DIGITS) {
        ndigits = MAX_DIGITS;
    }
    for (index = 0; index < ndigits; index++) {
        limit *= 10;
    }
    if (value != 0.0) {
        double power = 1.0;
        double scale = 1.0;
        int shift;

        /* 10^exponent <= value < 10^(exponent + 1). */
        exponent = 0;
        while (value >= power * 10.0) {
            power *= 10.0;
            exponent++;
        }
        while (value < power) {
            power /= 10.0;
            exponent--;
        }
        /* Scale to ndigits significant digits with one rounding where possible. */
        shift = ndigits - 1 - exponent;
        for (; shift > EXACT_POWERS; shift--) {
            value *= 10.0;
        }
        for (; shift < -EXACT_POWERS; shift++) {
            value /= 10.0;
        }
        for (index = shift < 0 ? -shift : shift; index > 0; index--) {
            scale *= 10.0;
        }
        value = shift < 0 ? value / scale : value * scale;
        digits = (u64)(value + 0.5);
        if (digits >= limit) {
            digits /= 10;
            exponent++;
        }
        while (digits != 0 && digits < limit / 10) {
            digits *= 10;
            exponent--;
        }
    }
    mem[(buffer + (u32)ndigits) ^ 3] = 0;
    for (index = ndigits - 1; index >= 0; index--) {
        mem[(buffer + (u32)index) ^ 3] = (u8)('0' + digits % 10);
        digits /= 10;
    }
    *(word *)(mem + decpt_address) = (u32)(exponent + 1);
    return buffer;
}
