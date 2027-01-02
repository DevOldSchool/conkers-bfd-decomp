#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/scenery/tumbling_strips.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_quad_actor_effect_groups.md
 */

typedef struct TumblingStripEffect {
    u8 kind;
    u8 unk_1[0xF];
    u8 matrices[2][0x40];
    s16 x;
    s16 y;
    s16 z;
    s16 rotationX;
    s16 rotationY;
    s16 rotationZ;
    s8 spinX;
    s8 spinY;
    s8 spinZ;
    u8 textureFrame;
    s16 speedX;
    s16 speedY;
    s16 speedZ;
    u16 timer;
    f32 scale;
    u16 slowThreshold;
    u16 dragRange;
    s16 landingY;
    u8 viewMasks;
    u8 alpha;
} TumblingStripEffect;


void tumbling_strip_create(u8 textureFrame, s16 x, s16 y, s16 z, s8 fallSpeed,
                   u16 lifetime, u16 slowThreshold, u8 speedRange, u8 spinRange, u8 dragRange, s32 kind) {
    TumblingStripEffect *effect;
    u8 range;

    effect = effect_create(kind, 0, 0xB8, 1, 0xFF, 1);
    if (effect != 0) {
        effect->x = x;
        effect->y = y;
        effect->z = z;
        effect->speedY = fallSpeed;
        range = speedRange;
        effect->speedX = (random_u32() % range) - (range >> 1);
        effect->speedZ = (random_u32() % range) - (range >> 1);
        if (slowThreshold == 5) {
            effect->x += effect->speedX * 4;
            effect->y -= effect->speedY * 4;
            effect->z += effect->speedZ * 4;
        }
        effect->rotationX = 0;
        effect->rotationY = 0;
        effect->rotationZ = 0;
        range = spinRange;
        effect->spinX = (random_u32() % range) - (range >> 1);
        effect->spinY = (random_u32() % range) - (range >> 1);
        effect->spinZ = (random_u32() % range) - (range >> 1);
        effect->scale = (s32)((random_u32() & 0x7F) + 0x8C) * 0.01f;
        effect->timer = lifetime;
        effect->textureFrame = textureFrame;
        effect->slowThreshold = slowThreshold;
        effect->dragRange = dragRange;
        effect->viewMasks = 0;
        effect->alpha = 0xFF;
    }
}


void tumbling_strip_update(TumblingStripEffect *effect) {
    s32 timer;

    effect->x += effect->speedX;
    effect->y -= effect->speedY;
    effect->z += effect->speedZ;
    effect->rotationX += effect->spinX;
    effect->rotationY += effect->spinY;
    effect->rotationZ += effect->spinZ;
    if (effect->slowThreshold == 5) {
        effect->speedY++;
    }
    if (effect->timer < effect->slowThreshold) {
        u32 random;

        random = random_u32() % effect->dragRange;
        effect->speedX += -((effect->speedX < 0) ? -1 : 1) * random;
        random = random_u32() % effect->dragRange;
        effect->speedZ += -((effect->speedZ < 0) ? -1 : 1) * random;
    }
    timer = effect->timer;
    timer -= gFrameTicks;
    if (timer < 0) {
        s32 alpha = effect->alpha;

        alpha -= gFrameTicks << 2;
        timer = 0;
        if (alpha < 0) {
            alpha = 0;
        }
        effect->alpha = alpha;
    }
    effect->timer = timer;
    if (effect->alpha != 0) {
        u8 viewMasks = effect->viewMasks;

        if (!viewMasks || ((viewMasks >> 4) != (viewMasks & 0xF))) {
            return;
        }
    }
    effect_destroy(effect);
}
s32 tumbling_strip_pass_display_list(s32 gdl) {
    return gdl;
}
s32 view_point_outside_frustum(f32 *, f32, f32, f32, f32, f32, f32, f32, f32 *, f32 *);
s32 tumbling_strip_load_frame(s32, s32);
void matrix_scale_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void *render_set_other_mode(void *, s32, s32, u8 *);

void *tumbling_strip_draw(u32 *gdl, void *data, s16 view) {
    TumblingStripEffect *effect;
    s32 mode;

    effect = data;
    if (effect->kind != 0xC && effect->kind != 0x59 &&
        view_point_outside_frustum((f32 *)(gViewMatricesFloat + (view << 6)),
                      effect->x, effect->y, effect->z,
                      gNearPlane, gFarPlane, gViewScaleX, gViewScaleY, 0, 0) != 0) {
        if (effect->kind == 8 && (effect->viewMasks & (1 << view))) {
            effect->viewMasks |= 0x10 << view;
        }
        return gdl;
    }
    if (effect->kind != 9) {
        effect->viewMasks |= 1 << view;
    }
    gdl = (u32 *)tumbling_strip_load_frame((s32)gdl, effect->textureFrame);
    matrix_scale_rotate_translate_fixed((s32)(effect->matrices[gFrameBufferIndex]),
                  effect->rotationX, effect->rotationY, effect->rotationZ,
                  effect->scale, effect->scale, effect->scale,
                  effect->x, effect->y, effect->z);
    { u32 *g = gdl; gdl += 2; g[0] = 0xDA380003; g[1] = (u32)(effect->matrices[gFrameBufferIndex]); }
    if (gTumblingStripLastAlpha != effect->alpha) {
        { u32 *g = gdl; gdl += 2; g[0] = 0xE7000000; g[1] = 0; }
        { u32 *g = gdl; gdl += 2; g[0] = 0xFA000000; g[1] = ((0 & 0xFF) << 24) | ((0 & 0xFF) << 16) | ((0 & 0xFF) << 8) | ((effect->alpha & 0xFF) << 0); }
        gTumblingStripLastAlpha = effect->alpha;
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
    { u32 *g = gdl; gdl += 2; g[0] = 0xDE000000; g[1] = (u32)gTumblingStripDL; }
    return gdl;
}
void collision_query_ground_default(s32, s32, s32, s32, s32, s32,
                   f32, f32, f32, f32, u16, s32);

void tumbling_strip_create_at_ground(f32 speed, u8 textureFrame, s16 x, s16 y, s16 z) {
    s32 divisor;
    TumblingStripEffect *effect;
    f32 height;
    s32 random;
    s32 half;

    divisor = (s32)speed;
    if (divisor != 0) {
        effect = effect_create(9, 0, 0xB8, 1, 0xFF, 1);
        if (effect != 0) {
            collision_query_ground_default(0, 0, (s32)&height, 0, 0, 0,
                          (f32)x, (f32)y, (f32)z, (f32)y, 0, 0);
            effect->y = effect->landingY = (s32)(height + 3.0f);
            effect->x = x;
            effect->z = z;
            effect->rotationX = 0x5A;
            effect->rotationY = random_u32() % 360U;
            effect->rotationZ = 0;
            effect->speedX = 0;
            effect->speedZ = 0;
            effect->textureFrame = textureFrame;
            random = (random_u32() % 80U) + 100;
            effect->scale = (f32)random * 0.01f;
            effect->speedY = (s32)(speed * 0.4f);
            random = random_u32() % (u32)divisor;
            half = (s32)(speed * 0.5f);
            effect->spinX = random - half;
            effect->spinY = (random_u32() % (u32)divisor) - half;
            effect->spinZ = (random_u32() % (u32)divisor) - half;
            effect->timer = 0;
            effect->alpha = 0xFF;
        }
    }
}

void tumbling_strip_update_landing(TumblingStripEffect *effect) {
    s16 speedY;
    s32 heightAboveGround;
    s16 landingY;
    s32 timeLeft;

    timeLeft = effect->timer;
    if (timeLeft == 0) {
        effect->x += effect->speedX;
        speedY = effect->speedY;
        effect->y += speedY;
        effect->z += effect->speedZ;
        if (speedY > 0) {
            effect->speedY = speedY - 1;
            if (effect->speedY <= 0) {
                effect->speedY = -3;
            }
        }
        landingY = effect->landingY;
        heightAboveGround = effect->y - landingY;
        if (heightAboveGround <= 0) {
            effect->rotationX = 0x5A;
            effect->rotationZ = 0;
            effect->timer = 0x3C;
            effect->y = landingY;
            return;
        }
        effect->rotationX += effect->spinX;
        effect->rotationY += effect->spinY;
        effect->rotationZ += effect->spinZ;
        return;
    }
    timeLeft = (u32)timeLeft - (u32)gFrameTicks;
    if (timeLeft > 0) {
        effect->timer = timeLeft;
        effect->alpha = (s32)((u32)timeLeft << 8) / 60;
        return;
    }
    effect_destroy(effect);
}

s32 tumbling_strip_draw_setup(s32 gdl, s32 kind, s32 arg2, s32 arg3) {
    gTumblingStripLastAlpha = -1;
    if ((kind == 0xC) || (kind == 0x59)) {
        gdl = tumbling_strip_pass_display_list(gdl);
    }
    return gdl;
}
typedef struct {
    u8 unk_0[0x10];
    void *output;
} TumblingStripTextureOwner;

s32 texture_source_load();

s32 tumbling_strip_load_frame(s32 gdl, s32 textureFrame) {
    TumblingStripTextureOwner owner;

    if (gRenderLastTexture != textureFrame) {
        gdl = texture_source_load(gdl, &gTumblingStripTexture, textureFrame << 8, &owner, 0, 0, 0, 2, 3);
        gRenderLastTexture = textureFrame;
    }
    return gdl;
}
void tumbling_strip_create_at_ground(f32, u8, s16, s16, s16);

void tumbling_strip_scatter_at_ground(f32 speed, s32 x, s32 y, s32 z, s32 count) {
    f32 position;
    s32 offsetX;
    s32 offsetZ;
    s32 i;
    s32 divisor;

    if (!(speed < 12.0f)) {
        divisor = (s32)(speed * 8.0f);
        speed *= 0.5f;
        for (i = 0; i < count; i++) {
            offsetX = random_u32() & 0x3F;
            offsetZ = random_u32() & 0x3F;
            offsetX -= 0x20;
            offsetZ -= 0x20;
            position = (f32)((u32)(random_u32() % (u32)divisor) >> 4) + speed;
            tumbling_strip_create_at_ground(position, random_u32() & 1, x + offsetX, y,
                          z + offsetZ);
        }
    }
}
void *view_load_matrices(s32 arg0, s32 arg1);

void tumbling_strip_restore_view(s32 gdl, s32 effectType, s16 view) {
    view_load_matrices(gdl, view);
}

/*
 * This unit's complete .data section, 0x8008CD90-0x8008CEA8 plus end-of-object padding to 0x8008CEB0:
 * the six vertices and display list tumbling_strip_draw draws, and the start display lists of its
 * entries in effect_dispatch_and_lifetime's table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Vtx gTumblingStripVertices[] = {
    { { { 7, 4, 0 }, 0, { 9234, 8351 }, { 254, 254, 254, 255 } } },
    { { { -7, 4, 0 }, 0, { 8200, 8334 }, { 254, 254, 254, 255 } } },
    { { { 0, 1, 3 }, 0, { 8720, 8107 }, { 254, 254, 254, 255 } } },
    { { { 7, 14, 0 }, 0, { 9202, 9040 }, { 254, 254, 254, 255 } } },
    { { { -7, 14, 0 }, 0, { 8213, 9024 }, { 254, 254, 254, 255 } } },
    { { { 0, 21, 4 }, 0, { 8698, 9694 }, { 254, 254, 254, 255 } } },
};

Gfx gTumblingStripDL[] = {
    gsSPVertex(gTumblingStripVertices, 6, 0),
    gsSP1Triangle(0, 1, 2, 0),
    gsSP1Triangle(0, 3, 1, 0),
    gsSP1Triangle(4, 1, 3, 0),
    gsSP1Triangle(5, 4, 3, 0),
    gsSPEndDisplayList(),
};

extern Gfx gTumblingStripMaterialDL[];

Gfx gTumblingStripDepthSetupDL[] = {
    gsDPPipeSync(),
    gsDPSetRenderMode(G_RM_AA_ZB_XLU_SURF, G_RM_AA_ZB_XLU_SURF2),
    gsSPDisplayList(gTumblingStripMaterialDL),
    gsSPEndDisplayList(),
};

Gfx gTumblingStripOverlaySetupDL[] = {
    gsDPPipeSync(),
    gsDPSetRenderMode(G_RM_XLU_SURF, G_RM_XLU_SURF2),
    gsSPDisplayList(gTumblingStripMaterialDL),
    gsSPEndDisplayList(),
};

Gfx gTumblingStripMaterialDL[] = {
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
