#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_19F150.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_animated_emission_controllers.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15171D4C
 * - func_151725FC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game19F150Object {
    u8 pad0[0x10];
    s16 unk_10[3];
    s16 field_16;
    u8 pad18[0x0E];
    s16 field_26;
    u8 pad28[0x0E];
    s16 field_36;
    u8 pad38[0x0E];
    s16 field_46;
    u8 pad48[8];
    s16 field_50;
    s16 field_52;
    s16 field_54;
    u16 field_56;
    u8 field_58;
    u8 field_59;
} Game19F150Object;

Game19F150Object *func_15171CA0(s16 arg0, u16 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6, s32 arg7) {
    Game19F150Object *var_v1;

    var_v1 = func_15167A68(arg5 == 0 ? 0xF : 0x43, arg7, 0x60, 1, arg6, 1);
    if (var_v1 == 0) {
        return 0;
    }
    var_v1->field_50 = arg0;
    var_v1->field_52 = 0;
    var_v1->field_54 = arg4;
    var_v1->field_56 = arg1;
    var_v1->field_58 = arg2;
    var_v1->field_59 = arg3;
    var_v1->field_16 = 0;
    var_v1->field_26 = 0;
    var_v1->field_36 = 0;
    var_v1->field_46 = 0;
    return var_v1;
}
typedef struct Game171D4CGeometry {
    u8 pad00[0x10];
    s16 values[0x1E];
} Game171D4CGeometry;

Game19F150Object *func_15171CA0(s16, u16, u8, s32, s32, s32, u8, s32);
s32 func_15172B20(s32, f32, f32, f32, f32, s32, s32, u8);
extern u8 *D_8008CA4C[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15171D4C CURRENT (3005) */
void func_15171D4C(f32 arg0, f32 arg1, f32 arg2, s16 arg3,
                    u16 arg4, u8 arg5, f32 arg6, s32 arg7,
                    s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                    u8 arg12, s32 arg13) {
    Game19F150Object *object;
    Game19F150Object *saved;
    Game171D4CGeometry *geometry;
    f32 radius;
    s16 y;
    s16 left;
    s16 right;
    s16 bottom;
    s16 top;
    s16 uv;
    u8 *descriptor;

    object = func_15171CA0(arg3, arg4, arg5, arg9, arg10, arg11,
                            arg12, arg13);
    if (object != 0) {
        if (!(arg9 & 2)) {
            saved = object;
            if (func_15172B20((s32)((u8 *)object + 0x10), arg0, arg1,
                              arg2, arg6, arg7, arg8,
                              *(u16 *)(D_8008CA4C[object->field_58] + 6)) == 0) {
                func_1516972C(saved);
            }
        } else {
            geometry = (Game171D4CGeometry *)object;
            radius = (f32)arg8;
            y = (s16)(s32)arg1;
            geometry->values[(0x42 - 0x10) / 2] = y;
            geometry->values[(0x32 - 0x10) / 2] = y;
            geometry->values[(0x22 - 0x10) / 2] = y;
            geometry->values[(0x12 - 0x10) / 2] = y;
            left = (s16)(s32)(arg0 - radius);
            geometry->values[(0x40 - 0x10) / 2] = left;
            geometry->values[(0x10 - 0x10) / 2] = left;
            right = (s16)(s32)(radius + arg0);
            bottom = (s16)(s32)(arg2 - radius);
            top = (s16)(s32)(radius + arg2);
            geometry->values[(0x48 - 0x10) / 2] = 0x2000;
            geometry->values[(0x30 - 0x10) / 2] = right;
            geometry->values[(0x20 - 0x10) / 2] = right;
            geometry->values[(0x18 - 0x10) / 2] =
                geometry->values[(0x48 - 0x10) / 2];
            geometry->values[(0x24 - 0x10) / 2] = bottom;
            geometry->values[(0x14 - 0x10) / 2] = bottom;
            geometry->values[(0x44 - 0x10) / 2] = top;
            geometry->values[(0x34 - 0x10) / 2] = top;
            descriptor = D_8008CA4C[arg5];
            geometry->values[(0x2A - 0x10) / 2] = 0x2000;
            uv = (*(u16 *)(descriptor + 6) + 0x100) << 5;
            geometry->values[(0x38 - 0x10) / 2] = uv;
            geometry->values[(0x28 - 0x10) / 2] = uv;
            geometry->values[(0x1A - 0x10) / 2] =
                geometry->values[(0x2A - 0x10) / 2];
            descriptor = D_8008CA4C[arg5];
            uv = (*(u16 *)(descriptor + 8) + 0x100) << 5;
            geometry->values[(0x4A - 0x10) / 2] = uv;
            geometry->values[(0x3A - 0x10) / 2] = uv;
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15171D4C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_19F150/func_15171D4C.s")
Game19F150Object *func_15171CA0(s16, u16, u8, s32, s32, s32, u8, s32);
s32 func_151725FC(s32, s32, f32, f32, f32, f32, s32, s32);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_1510E82C(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32);
extern u8 *D_8008CA4C[];
extern f32 D_800A7154;
extern f32 D_800A7158;

void func_15171F04(f32 arg0, f32 arg1, f32 arg2, s32 arg3,
                   s16 arg4, u16 arg5, u8 arg6, s32 arg7, s32 arg8,
                   s32 arg9, s32 arg10, u8 arg11, s32 arg12) {
    Game19F150Object *object;

    object = func_15171CA0(arg4, arg5, arg6, arg8, arg9, arg10,
                           (u8)arg11, arg12);
    if (object != 0) {
        if (func_151725FC((s32)((u8 *)object + 0x10), arg3, arg0, arg1,
                          arg2, 0.0f, arg7,
                          *(u16 *)((u8 *)D_8008CA4C[object->field_58] + 6)) == 0) {
            func_1516972C(object);
        }
    }
}
extern s32 D_800BE9E4;

void func_15171FC0(Game19F150Object *arg0) {
    s16 temp_v0;
    s32 temp_v0_2;

    temp_v0 = arg0->field_50;
    if (temp_v0 < -1) {
        arg0->field_50 = temp_v0 + 1;
        if (arg0->field_50 == -1) {
            func_1516972C(arg0);
        }
    } else {
        if (temp_v0 == 0) {
            arg0->field_50 = -3;
            return;
        }
        if (temp_v0 != -1) {
            if (!((u8) arg0->field_59 & 4)) {
                if (D_800BE9E4 < temp_v0) {
                    arg0->field_50 = temp_v0 - D_800BE9E4;
                } else {
                    arg0->field_50 = 0;
                }
            }
            arg0->field_52 += arg0->field_54;
            temp_v0_2 = D_8008CA4C[arg0->field_58][4];
            if (((s16) arg0->field_52 / 256) >= (s32) temp_v0_2) {
                if ((u8) arg0->field_59 & 4) {
                    arg0->field_50 = -3;
                    return;
                }
                arg0->field_52 = (temp_v0_2 << 8) - 0x100;
            }
        }
    }
}
typedef struct Game1720C4Owner {
    u8 unk_0[0x10];
    void *unk_10;
} Game1720C4Owner;

s32 func_15094F70(s32, void *, s32, void *, s32, s32, s32, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u32 D_800DD1B4;
extern s32 D_800DD1B8;
extern s16 D_800DD1BC;
extern s16 D_800DD1C0;
extern s16 D_800DD1C2;
extern s16 D_800DD1C4;
extern s16 D_800DD1C6;
extern s32 D_800D2C9C;

Gfx *func_151720C4(Gfx *gdl, Game19F150Object *arg1, s32 arg2) {
    s32 red;
    s32 green;
    s32 blue;
    s32 alpha;
    s32 wantCycle;
    s32 cycle;
    s32 combine;
    s32 wantCombine;
    u32 word;
    Game1720C4Owner owner;
    u32 data;
    s32 frame;
    s32 changed;
    u8 *descriptor;
    s32 modeH;
    s32 modeL;

    changed = 1;
    if (arg1->field_50 >= 2) {
        descriptor = D_8008CA4C[arg1->field_58];
        frame = arg1->field_52 >> 8;
        word = *(u32 *)descriptor;
        data = word;
        if (word >= 0x10000000U) {
            data = ((u32 *)word)[frame];
            frame = 0;
        }
        if (data != D_800DD1B4 || frame != D_800DD1B8) {
            gdl = (Gfx *)func_15094F70((s32)gdl, descriptor, arg1->field_52, &owner, 0, 0, 0, 2, 3);
            D_800DD1B4 = data;
            D_800DD1B8 = frame;
        }
        cycle = D_800DD1BC & 0xF;
        combine = D_800DD1BC & 0xF0;
        if (!(arg1->field_59 & 1)) {
            wantCycle = 1;
        } else {
            wantCycle = 2;
        }
        if (descriptor[0xA] == 5) {
            wantCycle += 2;
        }
        if (cycle != wantCycle) {
            cycle = wantCycle;
            if (changed) {
                gDPPipeSync(gdl++);
            }
            changed = 0;
            switch (wantCycle) {
            case 1:
                modeH = G_CYC_1CYCLE;
                modeL = 0x504DD8;
                break;
            case 2:
                modeH = G_CYC_1CYCLE;
                modeL = 0x504B50;
                break;
            case 3:
                modeH = G_CYC_2CYCLE;
                modeL = 0x0C184DD8;
                break;
            case 4:
                modeH = G_CYC_2CYCLE;
                modeL = 0x0C184B50;
                break;
            }
            gDPSetAlphaCompare(gdl++, G_AC_NONE);
            gSPClearGeometryMode(gdl++, G_FOG | G_LOD);
        }
        // RULE-EXCEPTION: uninitialised read, when cycle == wantCycle the reference loads modeH and modeL from homes it never stored on that path (0x151721E8 beq $t0,$v1 to 0x151722BC lw $t5,0x84($sp); 0x151722DC lw $a2,0x80($sp)); initialising both to 0 scores 3738
        // RULE-EXCEPTION: cast, changed is a word (0x151720E4 sw $t6,0x8C($sp); 0x151721EC lw $t3,0x8C($sp)) passed as the callee's u8 * (0x151721D8 addiu $a3,$sp,0x8C); a u8 changed scores 1005
        gdl = func_15142FBC(gdl, modeH | G_TP_PERSP | D_800D2C9C | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_DISABLE, modeL, (u8 *)&changed);
        if (!(arg1->field_59 & 8)) {
            if (descriptor[0xA] == 0) {
                if (arg1->field_56 != 0) {
                    wantCombine = 0x10;
                } else {
                    wantCombine = 0x20;
                }
            } else if (descriptor[0xA] == 5) {
                if (arg1->field_56 != 0) {
                    wantCombine = 0x60;
                } else {
                    wantCombine = 0x50;
                }
            } else {
                wantCombine = 0x30;
            }
        } else {
            wantCombine = 0x40;
        }
        if (combine != wantCombine) {
            combine = wantCombine;
            if (changed) {
                gDPPipeSync(gdl++);
            }
            switch (wantCombine) {
            case 0x10:
                gDPSetCombine(gdl++, 0x30B261, 0xFF67FFFF);
                break;
            case 0x20:
                gDPSetCombine(gdl++, 0xFFB3FF, 0xFF64FE7F);
                break;
            case 0x30:
                gDPSetCombine(gdl++, 0xFF97FF, 0xFF2DFEFF);
                break;
            case 0x40:
                gDPSetCombine(gdl++, 0xFFFFFF, 0xFFFCF279);
                break;
            case 0x50:
                gDPSetCombine(gdl++, 0xFFB5FF, 0xFFFCFE38);
                break;
            case 0x60:
                gDPSetCombine(gdl++, 0x30B5FF, 0xFFFFFE38);
                break;
            }
        }
        D_800DD1BC = cycle | combine;
        red = (arg1->field_56 >> 8) & 0xF8;
        green = (arg1->field_56 >> 3) & 0xF8;
        blue = (arg1->field_56 << 2) & 0xF8;
        if (arg1->field_50 >= 0x1A) {
            alpha = 0xFF;
        } else {
            alpha = arg1->field_50 * 10;
        }
        if (red != D_800DD1C0 || green != D_800DD1C2 || blue != D_800DD1C4 || alpha != D_800DD1C6) {
            D_800DD1C0 = red;
            D_800DD1C2 = green;
            D_800DD1C4 = blue;
            D_800DD1C6 = alpha;
            if (changed) {
                gDPPipeSync(gdl++);
            }
            gDPSetPrimColor(gdl++, 1, 0, red, green, blue, alpha);
        }
        gSPVertex(gdl++, arg1->unk_10, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_19F150/func_151725FC.s")
s32 func_15172B20(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, u8 arg7) {
    f32 scale;
    f32 sp50;
    f32 cosv;
    s32 sp48;
    f32 sp44;
    s32 sp40;
    f32 angle;

    angle = (arg4 - 90.0f) * D_800A7154;
    sp50 = func_15047C00(angle);
    cosv = func_15047D60(angle);
    scale = (f32)arg5;
    arg1 += scale * cosv;
    arg3 += scale * sp50;
    func_1510E82C((s32)&sp40, 0, (s32)&sp44, 0, (s32)&sp48, 0,
                  arg1, arg2, arg3, arg2, 0, 0);
    if (sp40 == 0) {
        return 0;
    }
    if (sp44 == D_800A7158) {
        return 0;
    }
    return func_151725FC(arg0, sp40, arg1, sp44, arg3, arg4, arg6, arg7);
}
