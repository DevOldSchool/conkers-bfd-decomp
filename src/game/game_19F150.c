#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_19F150.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_animated_emission_controllers.md
 */

/* Texture coordinates of the four corners of a decal quad, one table per texture size (64, 32 and 16 texels). func_151725FC picks one, rotates it and writes it to the vertices.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s16 D_800A6FD0[4][2] = { { 2048, 0 }, { 0, 0 }, { 0, 2048 }, { 2048, 2048 } };
const s16 D_800A6FE0[4][2] = { { 1024, 0 }, { 0, 0 }, { 0, 1024 }, { 1024, 1024 } };
const s16 D_800A6FF0[4][2] = { { 512, 0 }, { 0, 0 }, { 0, 512 }, { 512, 512 } };

typedef struct Game19F150Object {
    u8 pad0[0x10];
    Vtx unk_10[4];
    s16 field_50;
    s16 field_52;
    s16 field_54;
    u16 field_56;
    u8 field_58;
    u8 field_59;
} Game19F150Object;

Game19F150Object *func_15171CA0(s16 arg0, u16 arg1, u8 arg2, s32 arg3, s32 arg4, s32 arg5, u8 arg6, s32 group) {
    Game19F150Object *var_v1;

    var_v1 = effect_create(arg5 == 0 ? 0xF : 0x43, group, 0x60, 1, arg6, 1);
    if (var_v1 == 0) {
        return 0;
    }
    var_v1->field_50 = arg0;
    var_v1->field_52 = 0;
    var_v1->field_54 = arg4;
    var_v1->field_56 = arg1;
    var_v1->field_58 = arg2;
    var_v1->field_59 = arg3;
    var_v1->unk_10[0].v.flag = 0;
    var_v1->unk_10[1].v.flag = 0;
    var_v1->unk_10[2].v.flag = 0;
    var_v1->unk_10[3].v.flag = 0;
    return var_v1;
}
Game19F150Object *func_15171CA0(s16, u16, u8, s32, s32, s32, u8, s32);
s32 func_15172B20(s32, f32, f32, f32, f32, s32, s32, u8);

void func_15171D4C(f32 positionX, f32 arg1, f32 positionZ, s16 arg3,
                    u16 arg4, u8 arg5, f32 yaw, s32 arg7,
                    s32 arg8, s32 arg9, s32 arg10, s32 arg11,
                    u8 arg12, s32 group) {
    Game19F150Object *object;

    object = func_15171CA0(arg3, arg4, arg5, arg9, arg10, arg11, arg12, group);
    if (object != 0) {
        if (!(arg9 & 2)) {
            if (func_15172B20((s32)object->unk_10, positionX, arg1, positionZ, yaw, arg7, arg8,
                              gEffectTextureSources[object->field_58]->width) == 0) {
                effect_destroy(object);
            }
        } else {
            object->unk_10[0].v.ob[0] = object->unk_10[3].v.ob[0] = positionX - (f32)arg8;
            object->unk_10[1].v.ob[0] = object->unk_10[2].v.ob[0] = (f32)arg8 + positionX;
            object->unk_10[0].v.ob[1] = object->unk_10[1].v.ob[1] = object->unk_10[2].v.ob[1] = object->unk_10[3].v.ob[1] = arg1;
            object->unk_10[0].v.ob[2] = object->unk_10[1].v.ob[2] = positionZ - (f32)arg8;
            object->unk_10[2].v.ob[2] = object->unk_10[3].v.ob[2] = (f32)arg8 + positionZ;
            object->unk_10[0].v.tc[0] = object->unk_10[3].v.tc[0] = 0x2000;
            object->unk_10[1].v.tc[0] = object->unk_10[2].v.tc[0] = (gEffectTextureSources[arg5]->width + 0x100) << 5;
            object->unk_10[0].v.tc[1] = object->unk_10[1].v.tc[1] = 0x2000;
            object->unk_10[2].v.tc[1] = object->unk_10[3].v.tc[1] = (gEffectTextureSources[arg5]->height + 0x100) << 5;
        }
    }
}
Game19F150Object *func_15171CA0(s16, u16, u8, s32, s32, s32, u8, s32);
s32 func_151725FC(Vtx_t *, s32, f32, f32, f32, f32, s32, u8);
f32 cosf(f32);
f32 sinf(f32);
void collision_query_ground_default(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32);

void func_15171F04(f32 positionX, f32 positionY, f32 positionZ, s32 surface,
                   s16 arg4, u16 arg5, u8 arg6, s32 arg7, s32 arg8,
                   s32 arg9, s32 arg10, u8 arg11, s32 group) {
    Game19F150Object *object;

    object = func_15171CA0(arg4, arg5, arg6, arg8, arg9, arg10,
                           (u8)arg11, group);
    if (object != 0) {
        if (func_151725FC(&object->unk_10[0].v, surface, positionX, positionY,
                          positionZ, 0.0f, arg7,
                          gEffectTextureSources[object->field_58]->width) == 0) {
            effect_destroy(object);
        }
    }
}

void func_15171FC0(Game19F150Object *arg0) {
    s16 temp_v0;
    s32 frames;

    temp_v0 = arg0->field_50;
    if (temp_v0 < -1) {
        arg0->field_50 = temp_v0 + 1;
        if (arg0->field_50 == -1) {
            effect_destroy(arg0);
        }
    } else {
        if (temp_v0 == 0) {
            arg0->field_50 = -3;
            return;
        }
        if (temp_v0 != -1) {
            if (!(arg0->field_59 & 4)) {
                if (gFrameTicks < temp_v0) {
                    arg0->field_50 = temp_v0 - gFrameTicks;
                } else {
                    arg0->field_50 = 0;
                }
            }
            arg0->field_52 += arg0->field_54;
            frames = gEffectTextureSources[arg0->field_58]->frames;
            if (((s16) arg0->field_52 / 256) >= (s32) frames) {
                if (arg0->field_59 & 4) {
                    arg0->field_50 = -3;
                    return;
                }
                arg0->field_52 = (frames << 8) - 0x100;
            }
        }
    }
}
typedef struct Game1720C4Owner {
    u8 unk_0[0x10];
    void *unk_10;
} Game1720C4Owner;

s32 texture_source_load(s32, TextureSource *, s32, void *, s32, s32, s32, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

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
    TextureSource *descriptor;
    s32 modeH;
    s32 modeL;

    changed = 1;
    if (arg1->field_50 >= 2) {
        descriptor = gEffectTextureSources[arg1->field_58];
        frame = arg1->field_52 >> 8;
        word = descriptor->image.id;
        data = word;
        if (word >= 0x10000000U) {
            data = ((u32 *)word)[frame];
            frame = 0;
        }
        if (data != gEffectLastImage || frame != gEffectLastFrame) {
            gdl = (Gfx *)texture_source_load((s32)gdl, descriptor, arg1->field_52, &owner, 0, 0, 0, 2, 3);
            gEffectLastImage = data;
            gEffectLastFrame = frame;
        }
        cycle = gEffectBlendMode & 0xF;
        combine = gEffectBlendMode & 0xF0;
        if (!(arg1->field_59 & 1)) {
            wantCycle = 1;
        } else {
            wantCycle = 2;
        }
        if (descriptor->format == 5) {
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
        gdl = render_set_other_mode(gdl, modeH | G_TP_PERSP | gTextureLutMode | G_TF_BILERP | G_TC_FILT | G_CD_NOISE | G_AD_DISABLE, modeL, (u8 *)&changed);
        if (!(arg1->field_59 & 8)) {
            if (descriptor->format == 0) {
                if (arg1->field_56 != 0) {
                    wantCombine = 0x10;
                } else {
                    wantCombine = 0x20;
                }
            } else if (descriptor->format == 5) {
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
        gEffectBlendMode = cycle | combine;
        red = (arg1->field_56 >> 8) & 0xF8;
        green = (arg1->field_56 >> 3) & 0xF8;
        blue = (arg1->field_56 << 2) & 0xF8;
        if (arg1->field_50 >= 0x1A) {
            alpha = 0xFF;
        } else {
            alpha = arg1->field_50 * 10;
        }
        if (red != gRenderPrimRed || green != gRenderPrimGreen || blue != gRenderPrimBlue ||
             alpha != gRenderPrimAlpha) {
            gRenderPrimRed = red;
            gRenderPrimGreen = green;
            gRenderPrimBlue = blue;
            gRenderPrimAlpha = alpha;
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
s32 collision_triangle_slopes(s16 **, s16 (*)[3], f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_151725FC(Vtx_t *vtx, s32 surface, f32 posX, f32 posY, f32 posZ, f32 yaw, s32 size, u8 format) {
    // RULE-EXCEPTION: frame, found, yawDelta and maxLenSq have homes that no instruction touches; without any one of them the frame is 0xA0, not 0xA8
    s32 found;
    f32 yawDelta;
    f32 maxLenSq;
    const s16 (*uvTable)[2];
    f32 lenA;
    f32 lenB;
    f32 minSq;
    f32 axes[2][3];
    f32 denom;
    f32 yawAngle;
    f32 slopeZ;
    f32 slopeX;
    f32 centerU;
    f32 centerV;
    f32 rotCos;
    f32 rotSin;
    s32 negHalf;
    f32 lenSqB;
    s32 half;
    s32 i;

    half = size / 16;
    if (half == 0) {
        half = 1;
    }
    found = collision_triangle_slopes((s16 **)surface, NULL, &slopeX, &slopeZ);
    if (found == 0) {
        return 0;
    }
    axes[0][0] = 0.0f;
    negHalf = -half;
    axes[0][2] = negHalf;
    axes[0][1] = slopeX * axes[0][0] + slopeZ * axes[0][2];
    denom = (slopeZ + slopeZ) * (-axes[0][1] - axes[0][1]) + ((-axes[0][2] - axes[0][2]) + (-axes[0][2] - axes[0][2]));
    if (denom == 0.0f) {
        denom = 0.001f;
    }
    axes[1][0] = negHalf;
    axes[1][1] = ((slopeX * axes[1][0] + slopeX * axes[1][0]) * (-axes[0][2] - axes[0][2])) / denom;
    if (slopeZ == 0.0f) {
        axes[1][2] = 0.0f;
    } else {
        axes[1][2] = (axes[1][1] - slopeX * axes[1][0]) / slopeZ;
    }
    lenA = axes[0][0] * axes[0][0] + axes[0][1] * axes[0][1] + axes[0][2] * axes[0][2];
    maxLenSq = 100000000.0f;
    if (maxLenSq < lenA) {
        lenA = maxLenSq;
    }
    minSq = half * half;
    if (lenA < minSq) {
        lenA = minSq;
    }
    lenA = sqrtf(lenA);
    lenSqB = axes[1][0] * axes[1][0] + axes[1][1] * axes[1][1] + axes[1][2] * axes[1][2];
    if (lenSqB > 100000000.0f) {
        lenSqB = 100000000.0f;
    }
    if (lenSqB < minSq) {
        lenSqB = minSq;
    }
    lenB = sqrtf(lenSqB);
    for (i = 0; i < 3; i++) {
        axes[0][i] = (axes[0][i] * size) / lenA;
        axes[1][i] = (axes[1][i] * size) / lenB;
        vtx[0].ob[i] = axes[0][i];
        vtx[1].ob[i] = axes[1][i];
        vtx[2].ob[i] = -axes[0][i];
        vtx[3].ob[i] = -axes[1][i];
    }
    yawDelta = yaw - 225.0f;
    yawAngle = yawDelta * 0.017453292f;
    rotCos = cosf(yawAngle);
    rotSin = sinf(yawAngle);
    if (format == 0x10) {
        centerV = centerU = 256.0f;
        uvTable = D_800A6FF0;
    } else if (format == 0x20) {
        centerV = centerU = 512.0f;
        uvTable = D_800A6FE0;
    } else {
        centerV = centerU = 1024.0f;
        uvTable = D_800A6FD0;
    }
    for (i = 0; i < 4; i++) {
        vtx[i].tc[0] = ((uvTable[i][0] - centerU) * rotCos - (uvTable[i][1] - centerV) * rotSin) + centerU + 8192.0f;
        vtx[i].tc[1] = ((uvTable[i][0] - centerU) * rotSin + (uvTable[i][1] - centerV) * rotCos) + centerV + 8192.0f;
    }
    for (i = 0; i < 4; i++) {
        vtx[i].ob[0] = vtx[i].ob[0] + posX;
        vtx[i].ob[1] = vtx[i].ob[1] + posY;
        vtx[i].ob[2] = vtx[i].ob[2] + posZ;
    }
    return 1;
}
s32 func_15172B20(s32 vtx, f32 positionX, f32 arg2, f32 positionZ, f32 yaw,
                   s32 arg5, s32 arg6, u8 format) {
    f32 scale;
    f32 sp50;
    f32 cosv;
    s32 sp48;
    f32 sp44;
    s32 sp40;

    sp50 = cosf((yaw - 90.0f) * 0.017453292f);
    cosv = sinf((yaw - 90.0f) * 0.017453292f);
    scale = (f32)arg5;
    positionX += scale * cosv;
    positionZ += scale * sp50;
    collision_query_ground_default((s32)&sp40, 0, (s32)&sp44, 0, (s32)&sp48, 0,
                  positionX, arg2, positionZ, arg2, 0, 0);
    if (sp40 == 0) {
        return 0;
    }
    if (sp44 == -10000.0f) {
        return 0;
    }
    return func_151725FC((Vtx_t *)vtx, sp40, positionX, sp44, positionZ, yaw, arg6, format);
}

/*
 * This unit's complete .data section, 0x8008CC30-0x8008CC70: the start and end display lists of
 * its entries in game_1944C0's table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

Gfx D_8008CC30[] = {
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_LOD),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

Gfx D_8008CC58[] = {
    gsSPSetGeometryMode(G_CULL_BACK),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};
