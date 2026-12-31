#include "types.h"

/*
 * Reviewed source unit: src/game/math/fixed_inverse_trig.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

/*
 * This unit's .data from 0x80085EC0 to 0x80085FD0: the three interpolation tables of
 * math_acos_magnitude, one per input range (0-0x7800 in steps of 0x200, 0x7800-0x7FE0 in steps
 * of 0x20, 0x7FE0-0x8000 in steps of 8), each including both end points.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u16 gMathAcosCoarse[61] = {
    0x8000, 0x7EBA, 0x7D74, 0x7C2D, 0x7AE7, 0x79A0, 0x7859, 0x7711,
    0x75C9, 0x7480, 0x7337, 0x71EC, 0x70A1, 0x6F55, 0x6E07, 0x6CB8,
    0x6B68, 0x6A17, 0x68C4, 0x6770, 0x661A, 0x64C1, 0x6367, 0x620B,
    0x60AD, 0x5F4C, 0x5DE9, 0x5C83, 0x5B1A, 0x59AE, 0x583E, 0x56CB,
    0x5555, 0x53DB, 0x525C, 0x50D9, 0x4F51, 0x4DC5, 0x4C32, 0x4A9A,
    0x48FC, 0x4757, 0x45AB, 0x43F7, 0x423A, 0x4075, 0x3EA5, 0x3CCB,
    0x3AE5, 0x38F1, 0x36EF, 0x34DC, 0x32B7, 0x307D, 0x2E2B, 0x2BBD,
    0x292E, 0x2678, 0x2391, 0x206C, 0x1CF6,
};
u16 gMathAcosFine[64] = {
    0x1CF6, 0x1CBB, 0x1C80, 0x1C45, 0x1C08, 0x1BCC, 0x1B8F, 0x1B51,
    0x1B13, 0x1AD4, 0x1A95, 0x1A55, 0x1A14, 0x19D3, 0x1992, 0x194F,
    0x190C, 0x18C9, 0x1884, 0x183F, 0x17F9, 0x17B3, 0x176B, 0x1723,
    0x16DA, 0x1690, 0x1645, 0x15F9, 0x15AC, 0x155E, 0x150F, 0x14BE,
    0x146D, 0x141A, 0x13C6, 0x1370, 0x1319, 0x12C1, 0x1267, 0x120B,
    0x11AD, 0x114E, 0x10EC, 0x1088, 0x1022, 0x0FB9, 0x0F4D, 0x0EDE,
    0x0E6C, 0x0DF7, 0x0D7D, 0x0D00, 0x0C7D, 0x0BF4, 0x0B66, 0x0AD0,
    0x0A31, 0x0989, 0x08D3, 0x080E, 0x0734, 0x063D, 0x0518, 0x039A,
};
u16 gMathAcosEnd[5] = { 0x039A, 0x031E, 0x028C, 0x01CD, 0x0000 };

s32 math_acos_magnitude(s32 magnitude) {
    s32 indexShift;
    s32 fractionMask;
    u16 *table;
    s32 shiftOrAngle;
    u16 *samples;
    u16 nextAngle;

    fractionMask = 7;
    if (magnitude >= 0x7FE0) {
        indexShift = 3;
        table = gMathAcosEnd;
        magnitude -= 0x7FE0;
    } else {
        fractionMask = 0x1FF;
        if (magnitude >= 0x7800) {
            fractionMask = 0x1F;
            indexShift = 5;
            table = gMathAcosFine;
            magnitude -= 0x7800;
        } else {
            shiftOrAngle = 9;
            indexShift = shiftOrAngle;
            table = gMathAcosCoarse;
        }
    }
    samples = (u16 *)((u8 *)table + ((magnitude >> indexShift) * 2));
    shiftOrAngle = samples[0];
    nextAngle = samples[1];
    return shiftOrAngle - (((s32)(shiftOrAngle - nextAngle) * (magnitude & fractionMask)) >> indexShift);
}
u32 math_acos_fixed(s16 cosine) {
    register s32 result;

    result = cosine >= 0 ? cosine : -cosine;
    result = math_acos_magnitude(result);
    if (cosine < 0) {
        result = 0xFFFF - result;
    }
    return result & 0xFFFF;
}
s32 math_asin_fixed(s16 sine) {
    register s32 result;

    result = sine >= 0 ? sine : -sine;
    result = math_acos_magnitude(result);
    result = sine >= 0 ? 0x7FFF - result : result - 0x8000;
    return (s16)result;
}
