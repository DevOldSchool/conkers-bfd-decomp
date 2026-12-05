#include "types.h"

/*
 * Reviewed source unit: src/game/game_C98F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

/* Call context: func_1501D348: unique active project prototype */
/* Call context: func_15022190: unique active declaration in the allowed source */
/* Call context: func_150221E8: unique active declaration in the allowed source */
void func_1501D348(s32, s32, s32, s32, s32);
void func_15022190(s16, s16, s16, f32);
void func_150221E8(s16, s16, s16, f32);
void func_1509C8FC(s32, s32);
extern s32 D_800BE9F0;
extern s8 D_800C35C2;
extern s8 D_800C35C3;
extern s8 D_800C3C99;
extern s8 D_800C3C9C;
extern s32 D_800D3840;
extern u8 D_800C35EA;

s32 func_1509C440(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 1:
        if (D_800C35EA == 0) {
            s32 value;

            value = D_800BE9F0;
            if (D_800D3840 == 6) {
                func_15022190(arg2[2], arg2[3], arg2[4], arg2[5] * (1.0f / 65536.0f));
            } else if (D_800D3840 == 3) {
                if ((arg2[2] & 0xF000) == 0x2000) {
                    func_1509C8FC(arg2[2], 0);
                } else {
                    value = arg2[2];
                }
            }
            func_1501D348(value, arg0, 0, 0, 0);
            return 1;
        }
        return 0;
    case 4:
        if (D_800C35EA == 0) {
            s32 saved;

            if (D_800D3840 == 6) {
                func_15022190(arg2[2], arg2[3], arg2[4], arg2[5] * (1.0f / 65536.0f));
            }
            saved = D_800BE9F0;
            D_800BE9F0 = 0x25;
            func_1501D348(D_800BE9F0, arg0, 0, 0, 0);
            D_800BE9F0 = saved;
            return 1;
        }
        return 0;
    case 3:
        if (D_800C35EA == 0) {
            s32 value;
            s32 flags;
            s32 extra;

            // RULE-EXCEPTION: once-used copies, the reference reads arg2[2] and arg2[3] before the func_15022190 call and keeps them across it (0x1509C5E8 lw $t7,0x8($s0); 0x1509C5F4 sw $t7,0x30($sp); 0x1509C5F8 lw $v1,0xC($s0); 0x1509C664 lw $a3,0x30($sp)); passing arg2[2] and arg2[3] directly scores 1120
            flags = arg2[2];
            extra = arg2[3];
            value = D_800BE9F0;
            if (D_800D3840 == 8) {
                func_15022190(arg2[4], arg2[5], arg2[6], arg2[7] * (1.0f / 65536.0f));
            } else if (D_800D3840 == 5) {
                value = arg2[4];
            }
            func_1501D348(value, arg0, 0, flags, extra);
            return 1;
        }
        return 0;
    case 2: {
        s32 value;

        // RULE-EXCEPTION: once-used copy, D_800BE9F0 loads into $v1 at 0x1509C694 before the D_800C35C2 store; a direct read scores 415
        value = D_800BE9F0;
        D_800C35C2 = arg0 + 1;
        D_800C35C3 = value;
        D_800C3C99 = 1;
        if (D_800D3840 == 6) {
            func_150221E8(arg2[2], arg2[3], arg2[4], arg2[5] * (1.0f / 65536.0f));
        } else if (D_800D3840 == 3) {
            s32 id;

            id = arg2[2];
            if ((id & 0xF000) == 0x2000) {
                func_1509C8FC(id, 1);
            } else {
                D_800C35C3 = id;
            }
        }
        break;
    }
    case 5:
        D_800C35C2 = arg0 + 1;
        D_800C35C3 = 0x25;
        if (D_800D3840 == 6) {
            func_150221E8(arg2[2], arg2[3], arg2[4], arg2[5] * (1.0f / 65536.0f));
        }
        break;
    case 6:
        D_800C3C9C = 1;
        break;
    }
    // RULE-EXCEPTION: fall-off, cases 2/5/6/default reach 0x1509C7B4 with $v0 unset; a final return 0 adds move $v0,$zero and scores 1435
}
extern u8 D_800C35C4;
extern u8 D_800C35E8;
extern u8 D_800C35EA;
extern u8 D_800C3C98;

extern u8 D_800C3672;

s32 func_1509C7C8(s32 arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 1:
        if (D_800C35C4 != 0) {
            return 0;
        }
        if (D_800C35EA == 0) {
            return 1;
        }
        if (arg0 == D_800C3C98) {
            return 0;
        }
        return 1;
    case 2:
        if ((D_800C35EA == 1) && (arg0 == D_800C3C98)) {
            return 1;
        }
        return 0;
    case 3:
        if ((D_800C35EA == 1) && (arg0 == D_800C35E8)) {
            return 1;
        }
        return 0;
    case 4:
        return D_800C35EA != 1;
    case 5:
        return D_800C3672;
    case 6:
        if ((D_800C35EA == 1) && (arg0 == D_800C35E8)) {
            return 1;
        }
        return 0;
    }
}
/* Call context: func_15022190: unique active project prototype */
/* Call context: func_150221E8: unique active project prototype */
void func_15022190(s16, s16, s16, f32);
void func_150221E8(s16, s16, s16, f32);
s32 *func_1505EEF4(s32);
extern void *D_800DBFF0;

void func_1509C8FC(s32 arg0, s32 arg1) {
    f32 var_fv0;
    void *temp_v0;

    temp_v0 = func_1505EEF4(arg0 & 0xFFF);
    if (temp_v0 != 0) {
        if (*(s32 *)((u8 *)D_800DBFF0 + 0x2C) & 0x100) {
            var_fv0 = *(f32 *)((u8 *)D_800DBFF0 + 0x760);
        } else {
            var_fv0 = *(f32 *)((u8 *)D_800DBFF0 + 0x37C);
        }
        if (arg1 != 0) {
            func_150221E8((s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x14), (s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x18), (s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x1C), var_fv0 + 180.0f);
            return;
        }
        func_15022190((s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x14), (s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x18), (s16) (s32) *(f32 *)((u8 *)temp_v0 + 0x1C), var_fv0 + 180.0f);
    }
}
