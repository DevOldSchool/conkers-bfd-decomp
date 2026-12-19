#include "types.h"

/*
 * Reviewed source unit: src/game/game_6EA90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_glyph_emitter_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150417AC
 * - func_150428D4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

/*
 * This unit's .data from 0x80085930: the 95 characters func_15042C40 maps to glyph
 * indices, then pointers to the glyph bitmap and glyph metric buffers (95 x 224 and
 * 95 x 4 bytes in .bss), with end-of-object padding to 0x800859A0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern u8 D_800C68B0[][224];
extern u8 D_800CBBD0[];

u8 D_80085930[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ&\\^:,$\"=!.>#{([<-%+?})];/~'\304\344\326\366\334\374\337\300\340\302\342\307\347\311\351\310\353\312\352\313\352\316\356\317\357\324\364\333\364\331\372@";
/* The typedef keeps IDO's symbol size at one pointer; `u8 (*x[])[224]` is recorded as 224 bytes. */
typedef u8 Game6EA90GlyphBitmap[224];
Game6EA90GlyphBitmap *D_80085990[] = { D_800C68B0 };
u8 *D_80085994[] = { D_800CBBD0 };

void func_150415E0(s32 arg0, s32 *arg1, s32 *arg2, f32 *arg3, s32 *arg4, f32 *arg5) {
    if ((arg0 >= 0xA8) && (arg0 < 0x100)) {
        *arg5 = 1.0f;
        switch (arg0) {
            case 0xA8:
            case 0xA9:
                *arg1 = 0x20;
                *arg2 = 0x12;
                *arg3 = 3.1f;
                *arg4 = 1;
                break;
            case 0xAA:
            case 0xAB:
            case 0xAC:
            case 0xAD:
                *arg1 = 0x20;
                *arg2 = 0x1B;
                *arg3 = 2.0f;
                *arg4 = 1;
                *arg5 = 0.603f;
                break;
            case 0xAE:
                *arg1 = 0x10;
                *arg2 = 0x11;
                *arg3 = -1.6f;
                *arg4 = 1;
                break;
            case 0xAF:
            case 0xB0:
                *arg1 = 0x2E;
                *arg2 = 0x10;
                *arg3 = 2.0f;
                *arg4 = 1;
                break;
            case 0xB6:
            case 0xB7:
            case 0xB8:
            case 0xB9:
                *arg1 = 0x10;
                *arg2 = 0xC;
                *arg3 = 2.0f;
                *arg4 = 0;
                break;
            case 0xBA:
                *arg4 = 0;
                *arg3 = 0.2f;
                *arg1 = 0x37;
                *arg2 = 0xC;
                break;
            case 0xB1:
                *arg1 = 0x26;
                *arg2 = 0x18;
                *arg3 = 2.0f;
                *arg4 = 1;
                *arg5 = 0.726f;
                break;
            default:
                *arg1 = 0xC;
                *arg2 = 0x10;
                *arg3 = 2.0f;
                *arg4 = 0;
                break;
        }
    } else {
        *arg3 = 0.0f;
        *arg1 = 0;
        *arg2 = 0;
    }
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_6EA90/func_150417AC.s")
s32 func_15042C40(u8);
extern f32 D_800380A0;
extern f32 D_800380A4;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150428D4 CURRENT (4150) */
void func_150428D4(u8 *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    s32 sp68;
    s32 sp64;
    s32 sp60;
    f32 sp5C;
    s32 sp58;
    f32 sp54;
    s32 temp_a0;
    s32 temp_s3;
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v1;
    s32 temp_v1_2;
    s32 var_s0;
    s32 var_s5;
    s32 var_t0;
    u8 *temp_v0_4;
    u8 *var_s2;
    u8 var_a0;
    u8 var_v0;
    u8 *temp_v0_5;

    if (arg0 != NULL) {
        *arg1 = 0;
        *arg2 = 0;
        *arg3 = 0;
        var_s5 = 0;
        var_s0 = 0;
        if (*arg0 == 0) {
            *arg2 += 0xC;
        }
        var_s2 = arg0;
        if (*arg0 != 0) {
            var_a0 = *var_s2;
            var_v0 = var_a0;
            do {
                if (var_v0 == 0xBC) {
                    var_s2 += 2;
                } else {
                    temp_v0 = func_15042C40(var_a0);
                    temp_v1 = temp_v0 & 0xFF;
                    temp_s3 = temp_v0 & 0xFF;
                    var_t0 = 0;
                    if (temp_v1 == 0x60) {
                        *arg1 += 4;
                        if (var_s0 < 0xC) {
                            var_s0 = 0xC;
                        }
                    } else if ((temp_v1 < 0xA1) || (temp_v1 >= 0xA8)) {
                        if ((temp_v1 >= 0xA8) && (temp_v1 < 0x100)) {
                            sp68 = 0;
                            func_150415E0(temp_s3, &sp64, &sp60, &sp5C, &sp58, &sp54);
                            var_t0 = sp68;
                            *arg1 = (s32) ((f32) *arg1 + ((f32) sp64 * sp54));
                            temp_v0_2 = (s32) ((f32) (s32) ((f32) sp60 * sp54) - sp5C) + 1;
                            if (var_s0 < temp_v0_2) {
                                var_s0 = temp_v0_2;
                            }
                            if ((f32) *arg3 < sp5C) {
                                *arg3 = (s32) sp5C;
                            }
                        } else if (temp_v1 < 0xA1) {
                            if (*var_s2 == 0xA) {
                                temp_v0_3 = *arg1;
                                if (var_s5 < temp_v0_3) {
                                    var_s5 = temp_v0_3;
                                }
                                *arg1 = 0;
                                if (var_s0 < 0xC) {
                                    var_s0 = 0xC;
                                }
                                *arg2 += var_s0;
                                var_s0 = 0;
                            } else {
                                var_t0 = 1;
                            }
                        }
                    }
                    var_s2 += 1;
                    if (var_t0 != 0) {
                        temp_v1_2 = temp_s3 * 4;
                        temp_v0_4 = D_80085994[0] + temp_v1_2;
                        *arg1 = (*arg1 + temp_v0_4[0] + temp_v0_4[2]) - 1;
                        temp_v0_5 = D_80085994[0] + temp_v1_2;
                        temp_a0 = temp_v0_5[3] + temp_v0_5[1];
                        if (temp_a0 >= var_s0) {
                            var_s0 = temp_a0;
                        }
                    }
                }
                var_a0 = *var_s2;
                var_v0 = var_a0;
            } while (var_a0 != 0);
        }
        if (*arg1 < var_s5) {
            *arg1 = var_s5;
        }
        *arg2 += var_s0;
        *arg1 = (s32) ((f32) *arg1 * D_800380A0);
        *arg2 = (s32) ((f32) *arg2 * D_800380A4);
        *arg3 = (s32) ((f32) *arg3 * D_800380A0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150428D4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_6EA90/func_150428D4.s")

s32 func_15042C40(u8 arg0) {
    u8 c;
    s32 i;

    c = ((arg0 >= 0x61) && (arg0 < 0x7B)) ? arg0 - 0x20 : arg0;
    if (arg0 == 0x20) {
        return 0x60;
    }
    for (i = 0; i < 0x5F; i++) {
        if (c == D_80085930[i]) {
            return i;
        }
    }
    return arg0;
}
