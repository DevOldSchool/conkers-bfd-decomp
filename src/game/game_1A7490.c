#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1A7490.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_quad_actor_effect_groups.md
 */

typedef struct Game1A7490Motion {
    u8 kind;
    u8 pad1[0xF];
    u8 matrices[2][0x40];
    s16 pos90;
    s16 pos92;
    s16 pos94;
    s16 pos96;
    s16 pos98;
    s16 pos9A;
    s8 inc9C;
    s8 inc9D;
    s8 inc9E;
    u8 field9F;
    s16 speedA0;
    s16 speedA2;
    s16 speedA4;
    u16 timerA6;
    f32 fieldA8;
    u16 stateAC;
    u16 divisorAE;
    s16 posB0;
    u8 phaseB2;
    u8 fadeB3;
} Game1A7490Motion;


void func_15179FE0(u8 arg0, s16 arg1, s16 arg2, s16 arg3, s8 arg4,
                   u16 arg5, u16 arg6, u8 arg7, u8 arg8, u8 arg9, s32 arg10) {
    Game1A7490Motion *effect;
    u8 range;

    effect = effect_create(arg10, 0, 0xB8, 1, 0xFF, 1);
    if (effect != 0) {
        effect->pos90 = arg1;
        effect->pos92 = arg2;
        effect->pos94 = arg3;
        effect->speedA2 = arg4;
        range = arg7;
        effect->speedA0 = (random_u32() % range) - (range >> 1);
        effect->speedA4 = (random_u32() % range) - (range >> 1);
        if (arg6 == 5) {
            effect->pos90 += effect->speedA0 * 4;
            effect->pos92 -= effect->speedA2 * 4;
            effect->pos94 += effect->speedA4 * 4;
        }
        effect->pos96 = 0;
        effect->pos98 = 0;
        effect->pos9A = 0;
        range = arg8;
        effect->inc9C = (random_u32() % range) - (range >> 1);
        effect->inc9D = (random_u32() % range) - (range >> 1);
        effect->inc9E = (random_u32() % range) - (range >> 1);
        effect->fieldA8 = (s32)((random_u32() & 0x7F) + 0x8C) * 0.01f;
        effect->timerA6 = arg5;
        effect->field9F = arg0;
        effect->stateAC = arg6;
        effect->divisorAE = arg9;
        effect->phaseB2 = 0;
        effect->fadeB3 = 0xFF;
    }
}


void func_1517A1EC(Game1A7490Motion *arg0) {
    s32 timer;

    arg0->pos90 += arg0->speedA0;
    arg0->pos92 -= arg0->speedA2;
    arg0->pos94 += arg0->speedA4;
    arg0->pos96 += arg0->inc9C;
    arg0->pos98 += arg0->inc9D;
    arg0->pos9A += arg0->inc9E;
    if (arg0->stateAC == 5) {
        arg0->speedA2++;
    }
    if (arg0->timerA6 < arg0->stateAC) {
        u32 random;

        random = random_u32() % arg0->divisorAE;
        arg0->speedA0 += -((arg0->speedA0 < 0) ? -1 : 1) * random;
        random = random_u32() % arg0->divisorAE;
        arg0->speedA4 += -((arg0->speedA4 < 0) ? -1 : 1) * random;
    }
    timer = arg0->timerA6;
    timer -= gFrameTicks;
    if (timer < 0) {
        s32 alpha = arg0->fadeB3;

        alpha -= gFrameTicks << 2;
        timer = 0;
        if (alpha < 0) {
            alpha = 0;
        }
        arg0->fadeB3 = alpha;
    }
    arg0->timerA6 = timer;
    if (arg0->fadeB3 != 0) {
        u8 phase = arg0->phaseB2;

        if (!phase || ((phase >> 4) != (phase & 0xF))) {
            return;
        }
    }
    effect_destroy(arg0);
}
s32 func_1517A394(s32 arg0) {
    return arg0;
}
s32 func_1510AEE0(f32 *, f32, f32, f32, f32, f32, f32, f32, f32 *, f32 *);
s32 func_1517A9A8(s32, s32);
void matrix_scale_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void *render_set_other_mode(void *, s32, s32, u8 *);

void *func_1517A3A0(u32 *gdl, void *arg1, s16 view) {
    Game1A7490Motion *effect;
    s32 mode;

    effect = arg1;
    if (effect->kind != 0xC && effect->kind != 0x59 &&
        func_1510AEE0((f32 *)(gViewMatricesFloat + (view << 6)),
                      effect->pos90, effect->pos92, effect->pos94,
                      gNearPlane, gFarPlane, gViewScaleX, gViewScaleY, 0, 0) != 0) {
        if (effect->kind == 8 && (effect->phaseB2 & (1 << view))) {
            effect->phaseB2 |= 0x10 << view;
        }
        return gdl;
    }
    if (effect->kind != 9) {
        effect->phaseB2 |= 1 << view;
    }
    gdl = (u32 *)func_1517A9A8((s32)gdl, effect->field9F);
    matrix_scale_rotate_translate_fixed((s32)(effect->matrices[gFrameBufferIndex]),
                  effect->pos96, effect->pos98, effect->pos9A,
                  effect->fieldA8, effect->fieldA8, effect->fieldA8,
                  effect->pos90, effect->pos92, effect->pos94);
    { u32 *g = gdl; gdl += 2; g[0] = 0xDA380003; g[1] = (u32)(effect->matrices[gFrameBufferIndex]); }
    if (D_800DD450 != effect->fadeB3) {
        { u32 *g = gdl; gdl += 2; g[0] = 0xE7000000; g[1] = 0; }
        { u32 *g = gdl; gdl += 2; g[0] = 0xFA000000; g[1] = ((0 & 0xFF) << 24) | ((0 & 0xFF) << 16) | ((0 & 0xFF) << 8) | ((effect->fadeB3 & 0xFF) << 0); }
        D_800DD450 = effect->fadeB3;
    }
    {
        u8 flag;

        flag = 0;
        if (effect->kind == 8 || effect->kind == 9) {
            mode = 0x5049D8;
        } else {
            mode = 0x504240;
        }
        gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, mode, &flag);
    }
    { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = (u32)D_8008CDF0; }
    return gdl;
}
void collision_query_ground_default(s32, s32, s32, s32, s32, s32,
                   f32, f32, f32, f32, u16, s32);

void func_1517A644(f32 arg0, u8 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s32 divisor;
    Game1A7490Motion *effect;
    f32 height;
    s32 random;
    s32 half;

    divisor = (s32)arg0;
    if (divisor != 0) {
        effect = effect_create(9, 0, 0xB8, 1, 0xFF, 1);
        if (effect != 0) {
            collision_query_ground_default(0, 0, (s32)&height, 0, 0, 0,
                          (f32)arg2, (f32)arg3, (f32)arg4, (f32)arg3, 0, 0);
            effect->pos92 = effect->posB0 = (s32)(height + 3.0f);
            effect->pos90 = arg2;
            effect->pos94 = arg4;
            effect->pos96 = 0x5A;
            effect->pos98 = random_u32() % 360U;
            effect->pos9A = 0;
            effect->speedA0 = 0;
            effect->speedA4 = 0;
            effect->field9F = arg1;
            random = (random_u32() % 80U) + 100;
            effect->fieldA8 = (f32)random * 0.01f;
            effect->speedA2 = (s32)(arg0 * 0.4f);
            random = random_u32() % (u32)divisor;
            half = (s32)(arg0 * 0.5f);
            effect->inc9C = random - half;
            effect->inc9D = (random_u32() % (u32)divisor) - half;
            effect->inc9E = (random_u32() % (u32)divisor) - half;
            effect->timerA6 = 0;
            effect->fadeB3 = 0xFF;
        }
    }
}

void func_1517A84C(Game1A7490Motion *arg0) {
    s16 temp_v0_2;
    s32 height_delta;
    s16 temp_v1;
    s32 remaining_time;

    remaining_time = arg0->timerA6;
    if (remaining_time == 0) {
        arg0->pos90 += arg0->speedA0;
        temp_v0_2 = arg0->speedA2;
        arg0->pos92 += temp_v0_2;
        arg0->pos94 += arg0->speedA4;
        if (temp_v0_2 > 0) {
            arg0->speedA2 = temp_v0_2 - 1;
            if (arg0->speedA2 <= 0) {
                arg0->speedA2 = -3;
            }
        }
        temp_v1 = arg0->posB0;
        height_delta = arg0->pos92 - temp_v1;
        if (height_delta <= 0) {
            arg0->pos96 = 0x5A;
            arg0->pos9A = 0;
            arg0->timerA6 = 0x3C;
            arg0->pos92 = temp_v1;
            return;
        }
        arg0->pos96 += arg0->inc9C;
        arg0->pos98 += arg0->inc9D;
        arg0->pos9A += arg0->inc9E;
        return;
    }
    remaining_time = (u32)remaining_time - (u32)gFrameTicks;
    if (remaining_time > 0) {
        arg0->timerA6 = remaining_time;
        arg0->fadeB3 = (s32)((u32)remaining_time << 8) / 60;
        return;
    }
    effect_destroy(arg0);
}

s32 func_1517A958(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    D_800DD450 = -1;
    if ((arg1 == 0xC) || (arg1 == 0x59)) {
        arg0 = func_1517A394(arg0);
    }
    return arg0;
}
typedef struct {
    u8 pad0[0x10];
    void *output;
} Game1A7490Owner;

s32 texture_source_load();

s32 func_1517A9A8(s32 arg0, s32 arg1) {
    Game1A7490Owner owner;

    if (gRenderLastTexture != arg1) {
        arg0 = texture_source_load(arg0, &D_80090614, arg1 << 8, &owner, 0, 0, 0, 2, 3);
        gRenderLastTexture = arg1;
    }
    return arg0;
}
void func_1517A644(f32, u8, s16, s16, s16);

void func_1517AA20(f32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 position;
    s32 offsetX;
    s32 offsetZ;
    s32 i;
    s32 divisor;

    if (!(arg0 < 12.0f)) {
        divisor = (s32)(arg0 * 8.0f);
        arg0 *= 0.5f;
        for (i = 0; i < arg4; i++) {
            offsetX = random_u32() & 0x3F;
            offsetZ = random_u32() & 0x3F;
            offsetX -= 0x20;
            offsetZ -= 0x20;
            position = (f32)((u32)(random_u32() % (u32)divisor) >> 4) + arg0;
            func_1517A644(position, random_u32() & 1, arg1 + offsetX, arg2,
                          arg3 + offsetZ);
        }
    }
}
void *view_load_matrices(s32 arg0, s32 arg1);

void func_1517AB7C(s32 arg0, s32 arg1, s16 arg2) {
    view_load_matrices(arg0, arg2);
}

/*
 * This unit's complete .data section, 0x8008CD90-0x8008CEA8 plus end-of-object padding to 0x8008CEB0:
 * the six vertices and display list func_1517A3A0 draws, and the start display lists of its
 * entries in game_1944C0's table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Vtx D_8008CD90[] = {
    { { { 7, 4, 0 }, 0, { 9234, 8351 }, { 254, 254, 254, 255 } } },
    { { { -7, 4, 0 }, 0, { 8200, 8334 }, { 254, 254, 254, 255 } } },
    { { { 0, 1, 3 }, 0, { 8720, 8107 }, { 254, 254, 254, 255 } } },
    { { { 7, 14, 0 }, 0, { 9202, 9040 }, { 254, 254, 254, 255 } } },
    { { { -7, 14, 0 }, 0, { 8213, 9024 }, { 254, 254, 254, 255 } } },
    { { { 0, 21, 4 }, 0, { 8698, 9694 }, { 254, 254, 254, 255 } } },
};

Gfx D_8008CDF0[] = {
    gsSPVertex(D_8008CD90, 6, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(4, 1, 3, 0),
    gsSP1Triangle(5, 4, 3, 0),
    gsSPEndDisplayList(),
};

extern Gfx D_8008CE60[];

Gfx D_8008CE20[] = {
    gsDPPipeSync(),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsSPDisplayList(D_8008CE60),
    gsSPEndDisplayList(),
};

Gfx D_8008CE40[] = {
    gsDPPipeSync(),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsSPDisplayList(D_8008CE60),
    gsSPEndDisplayList(),
};

Gfx D_8008CE60[] = {
    gsDPSetCycleType(G_CYC_1CYCLE),
    gsDPSetCombineLERP(TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0,
                       TEXEL0, 0, SHADE, 0, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetTextureLOD(G_TL_TILE),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_LOD),
    gsDPSetTextureDetail(G_TD_CLAMP),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTile(G_IM_FMT_RGBA, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, G_TX_NOMIRROR | G_TX_WRAP,
                G_TX_NOMASK, G_TX_NOLOD, G_TX_NOMIRROR | G_TX_WRAP, G_TX_NOMASK, G_TX_NOLOD),
    gsSPEndDisplayList(),
};
