#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_13AE20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_type4b_framebuffer_groups.md
 */

/* Type 0x4B; without the ground triangle it has 0x128 bytes. */
typedef struct Game13AE20RenderState {
    u8 unk_0[0x10];
    Mtx matrices[2];
    Vtx vtx[2][4];
    u8 *source;
    f32 x, y, z;
    u8 mode;
    u8 texture;
    u8 alpha, visible;
    u8 flags;
    u8 unk_125[3];
    s16 floorData[3][3];
} Game13AE20RenderState;

void *func_1510D970(s32 arg0, s32 arg1, s32 texture, s32 arg3, s32 flags) {
    u8 *result;
    s32 size;
    s32 i;

    size = 0x128;
    if (arg3 & 1) {
        size = 0x13A;
    }
    result = effect_create(0x4B, 0, size, 1, 0xFF, 1);
    if (result != 0) {
        for (i = 0; i < 2; i++) {
            ((Game13AE20RenderState *)result)->vtx[i][0].v.flag = 0;
            ((Game13AE20RenderState *)result)->vtx[i][0].v.tc[0] = 0x800;
            ((Game13AE20RenderState *)result)->vtx[i][0].v.tc[1] = 0;
            ((Game13AE20RenderState *)result)->vtx[i][1].v.flag = 0;
            ((Game13AE20RenderState *)result)->vtx[i][1].v.tc[0] = 0;
            ((Game13AE20RenderState *)result)->vtx[i][1].v.tc[1] = 0;
            ((Game13AE20RenderState *)result)->vtx[i][2].v.flag = 0;
            ((Game13AE20RenderState *)result)->vtx[i][2].v.tc[0] = 0;
            ((Game13AE20RenderState *)result)->vtx[i][2].v.tc[1] = 0x800;
            ((Game13AE20RenderState *)result)->vtx[i][3].v.flag = 0;
            ((Game13AE20RenderState *)result)->vtx[i][3].v.tc[0] = 0x800;
            ((Game13AE20RenderState *)result)->vtx[i][3].v.tc[1] = 0x800;
        }
        ((Game13AE20RenderState *)result)->mode = arg0;
        ((Game13AE20RenderState *)result)->source = (u8 *)arg1;
        ((Game13AE20RenderState *)result)->texture = texture;
        ((Game13AE20RenderState *)result)->flags = flags;
        if (arg3 & 1) {
            for (i = 0; i < 9; i++) {
                ((Game13AE20RenderState *)result)->floorData[0][i] = 0x7FFF;
            }
        }
    }
    return result;
}
typedef struct Game13AE20Actor {
    u8 unk_0[4];
    u8 kind;
    u8 unk_5[0xF];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x5A];
    u16 angle;
    u8 unk_7C[0xD0];
    f32 scale;
    u8 unk_150[0x10];
    u16 size;
    u8 unk_162[0x1E];
    f32 ground;
    u8 unk_184[4];
    s16 **floor;
    s16 floorData[1][3];
} Game13AE20Actor;

typedef struct Game13AE20Object {
    u8 unk_0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x16];
    f32 scale;
    u8 unk_30[0x1D];
    u8 size;
    u8 unk_4E[0x20];
    u8 state;
    u8 unk_6F[2];
    u8 group;
    u8 unk_72[0x22];
    Game13AE20RenderState *map;
} Game13AE20Object;

s32 collision_triangle_height(f32, f32, s32, void *, f32 *);
s32 func_1510E388(s16 **arg0, s16 (*arg1)[3], f32 *arg2, f32 *arg3);
void func_1510E7A4(s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1510DA84(Game13AE20RenderState *arg0) {
    s32 i;
    s32 alpha;
    f32 dist;
    // RULE-EXCEPTION: frame, the reference reserves homes at sp+0xD0/0xCC, sp+0xA8/0xA4 and sp+0x90/0x8C that no instruction touches; found/ok, mode/fade and below/opaque fill them; without these six the frame is 0xC8 not 0xE0 (score 329); other once-used temporaries in these homes also score 0
    s32 found;
    s32 ok;
    f32 sqA;
    f32 sqB;
    f32 v[2][3];
    s32 mode;
    f32 fade;
    f32 scale;
    f32 nz;
    f32 nx;
    f32 swap;
    s32 below;
    s32 opaque;
    f32 height;
    f32 x;
    f32 y;
    f32 z;
    f32 ground;
    f32 size;
    s16 **floor;
    s16 (*floorData)[3];
    u8 angle;
    f32 sine;
    f32 cosine;

    arg0->visible = 0;
    mode = arg0->mode;
    switch (mode) {
    case 0: {
        Game13AE20Actor *actor = (Game13AE20Actor *)arg0->source;

        x = actor->x;
        y = actor->y;
        z = actor->z;
        ground = actor->ground;
        if (actor->kind == 0x25) {
            y = ground;
        }
        floor = actor->floor;
        floorData = actor->floorData;
        size = (u32)actor->size * actor->scale;
        angle = (actor->angle >> 8) + 0x20;
        break;
    }
    case 1: {
        Game13AE20Object *object = (Game13AE20Object *)arg0->source;

        if (object->state == 1) {
            return;
        }
        floorData = object->map->floorData;
        found = collision_triangle_height(object->x, object->z, 0, floorData, &ground);
        if (found == 0) {
            func_1510E7A4(0, (s32)floorData, (s32)&ground, 0, 0, 0, object->x, object->y, object->z, object->y,
                          object->group + 1, 0, -10000.0f, object->y);
        }
        floor = NULL;
        x = object->x;
        y = object->y;
        z = object->z;
        size = (f32)(object->size * 4) * object->scale;
        angle = 0;
        break;
    }
    }
    arg0->x = x;
    arg0->y = z;
    arg0->z = ground;
    below = y < ground;
    if (below) {
        return;
    }
    ok = func_1510E388(floor, floorData, &nx, &nz);
    if (ok == 0) {
        return;
    }
    if (!size) {
        size = 1.0f;
    }
    height = y - ground;
    dist = 200.0f + height;
    if (!dist) {
        dist = 0.0001f;
    }
    if (dist > 800.0f) {
        dist = 800.0f;
    }
    scale = size / dist;
    if (arg0->flags & 1) {
        alpha = arg0->alpha;
        opaque = alpha == 0xFF;
        if (!opaque) {
            alpha += gFrameTicks * 5;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        }
    } else {
        fade = 32000.0f / dist;
        alpha = fade;
        if (alpha > 0xA0) {
            alpha = 0xA0;
        }
    }
    arg0->alpha = alpha;
    v[0][0] = 0.0f;
    v[0][2] = -100.0f;
    if (angle != 0) {
        swap = v[0][0];
        sine = math_sin_byte(angle);
        cosine = math_cos_byte(angle);
        v[0][0] = v[0][2] * sine + v[0][0] * cosine;
        v[0][2] = v[0][2] * cosine - swap * sine;
    }
    v[1][0] = -100.0f;
    v[1][2] = 0.0f;
    v[0][1] = nx * v[0][0] + v[0][2] * nz;
    if (angle != 0) {
        swap = v[1][0];
        v[1][0] = v[1][2] * sine + v[1][0] * cosine;
        v[1][2] = v[1][2] * cosine - swap * sine;
    }
    v[1][1] = nx * v[1][0] + v[1][2] * nz;
    sqA = v[0][0] * v[0][0] + v[0][1] * v[0][1] + v[0][2] * v[0][2];
    if (sqA > 100000000.0f) {
        sqA = 100000000.0f;
    }
    if (sqA < 10000.0f) {
        sqA = 10000.0f;
    }
    // RULE-EXCEPTION: reuse, sqA holds the clamped length after sqrtf; separate lenA/lenB locals reshuffle the float registers from 0x1510DDAC (score 5445)
    sqA = sqrtf(sqA);
    sqB = v[1][0] * v[1][0] + v[1][1] * v[1][1] + v[1][2] * v[1][2];
    if (sqB > 100000000.0f) {
        sqB = 100000000.0f;
    }
    if (sqB < 10000.0f) {
        sqB = 10000.0f;
    }
    // RULE-EXCEPTION: reuse, sqB holds the clamped length after sqrtf (see sqA; score 5445 with separate locals)
    sqB = sqrtf(sqB);
    for (i = 0; i < 3; i++) {
        v[0][i] = v[0][i] * 100.0f * scale / sqA;
        v[1][i] = v[1][i] * 100.0f * scale / sqB;
        arg0->vtx[gFrameBufferIndex][0].v.ob[i] = v[0][i];
        arg0->vtx[gFrameBufferIndex][1].v.ob[i] = v[1][i];
        arg0->vtx[gFrameBufferIndex][2].v.ob[i] = -v[0][i];
        arg0->vtx[gFrameBufferIndex][3].v.ob[i] = -v[1][i];
    }
    arg0->visible = 1;
}
typedef struct Game13AE20Command { u32 first, second; } Game13AE20Command;

typedef struct Game13AE20Source {
    u8 unk_0[0x8A];
    u8 unk_8A;
    u8 unk_8B[1];
} Game13AE20Source;

void matrix_translate_fixed(void *, f32, f32, f32);
s32 flat_asset_load(s32, s32 *, s32, s32);

Game13AE20Command *func_1510E120(Game13AE20Command *arg0, Game13AE20RenderState *arg1, s16 arg2) {
    s32 alpha;
    // RULE-EXCEPTION: uninitialised read, the reference reloads opacity from sp+0x20 at 0x1510E264 on the switch fall-through, which never stored it (the stores are at 0x1510E280 and 0x1510E2A8); initialising it scores 2220
    s32 opacity;
    s32 address;
    Game13AE20Source *source;
    // RULE-EXCEPTION: alias pointer, the reference loads D_800DD1B4 with lui $t4/lw at 0x1510E188/0x1510E1A0 and stores it through a separate lui $at/sw at 0x1510E1A4/0x1510E1B4; storing to D_800DD1B4 directly hoists one shared address register (score 1735); aliasing the load as well scores 10
    s32 *cache = &D_800DD1B4;

    if (arg1->visible != 0) {
        matrix_translate_fixed(&arg1->matrices[gFrameBufferIndex], arg1->x, arg1->z, arg1->y);
        { Game13AE20Command *command = arg0++; command->first = 0xDA380003; command->second = (u32)&arg1->matrices[gFrameBufferIndex]; }
        if (D_800DD1B4 != arg1->texture) {
            *cache = arg1->texture;
            address = flat_asset_load(D_80091770[arg1->texture], 0, 0x3E, 0);
            { Game13AE20Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
            { Game13AE20Command *command = arg0++; command->first = 0xFD900000; command->second = address; }
            { Game13AE20Command *command = arg0++; command->first = 0xF3000000; command->second = 0x077FF000; }
        }
        { Game13AE20Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
        { Game13AE20Command *command = arg0++; command->first = 0xD9FFF9FF; command->second = 0; }
        alpha = arg1->alpha;
        switch (arg1->mode) {
        case 0:
            opacity = actor_get_view_opacity((Actor *)arg1->source, arg2);
            break;
        case 1:
            source = (Game13AE20Source *)arg1->source;
            opacity = (source->unk_8A * source->unk_8B[arg2] + 0xFF) >> 8;
            break;
        }
        // RULE-EXCEPTION: reuse, alpha holds the combined alpha; a separate local loads D_800DD1C6 directly instead of through the a0 address at 0x1510E2B0 (score 475)
        alpha = (alpha * opacity + 0xFF) >> 8;
        if (alpha != D_800DD1C6) {
            D_800DD1C6 = alpha;
            { Game13AE20Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
            { Game13AE20Command *command = arg0++; command->first = 0xFA000100; command->second = alpha & 0xFF; }
        }
        { Game13AE20Command *command = arg0++; command->first = 0x01004008; command->second = (u32)arg1->vtx[gFrameBufferIndex]; }
        { Game13AE20Command *command = arg0++; command->first = 0x05000204; command->second = 0; }
        { Game13AE20Command *command = arg0++; command->first = 0x05000406; command->second = 0; }
        { Game13AE20Command *command = arg0++; command->first = 0xE7000000; command->second = 0; }
    }
    return arg0;
}
typedef struct { s16 x, y, z; } Game13AE20Point;

s32 func_1510E388(s16 **arg0, s16 (*arg1)[3], f32 *arg2, f32 *arg3) {
    f32 ux, uy, uz, vx, vy, vz;
    f32 swap, cross, product, slope;
    s32 iteration, status, origin, next, last;
    s16 *first, *second;

    iteration = 0;
    if (arg0 == NULL && arg1 == NULL) {
        *arg3 = 0.0f;
        *arg2 = 0.0f;
        return 0;
    }
    do {
        status = 1;
        if (iteration >= 3) {
            origin = iteration - 3;
        } else {
            origin = iteration;
        }
        if (origin != 2) {
            next = origin + 1;
        } else {
            next = 0;
        }
        if (next != 2) {
            last = next + 1;
        } else {
            last = 0;
        }
        if (arg1 != NULL) {
            second = arg1[next]; first = arg1[origin];
            ux = second[0] - first[0];
            uy = second[1] - first[1];
            uz = second[2] - first[2];
            vx = arg1[last][0] - first[0];
            vy = arg1[last][1] - first[1];
            vz = arg1[last][2] - first[2];
        } else {
            second = arg0[next]; first = arg0[origin];
            ux = second[0] - first[0];
            uy = second[1] - first[1];
            uz = second[2] - first[2];
            vx = arg0[last][0] - first[0];
            vy = arg0[last][1] - first[1];
            vz = arg0[last][2] - first[2];
        }
        if (iteration >= 3) {
            swap = ux;
            ux = vx;
            vx = swap;
            swap = uy;
            uy = vy;
            vy = swap;
            swap = uz;
            uz = vz;
            vz = swap;
        }
        cross = vx * uz;
        product = ux * vz;
        if (cross == product) {
            status = 0;
        }
        if (vx == 0.0f) {
            status = 0;
        }
        iteration++;
        if (iteration == 6) {
            status = 2;
        }
    } while (status == 0);
    if (status == 2) {
        *arg2 = 0.0f;
        *arg3 = 0.0f;
        return 0;
    }
    slope = ((vx * uy) - (ux * vy)) / (cross - product);
    *arg3 = slope;
    *arg2 = (vy - (slope * vz)) / vx;
    return 1;
}

Game13AE20Command *func_1510E634(Game13AE20Command *arg0, s32 arg1, s32 arg2) {
    { Game13AE20Command *command = arg0++; command->first = 0xDA380003; command->second = (u32)&gMatrixIdentity; }
    return arg0;
}

/*
 * This unit's .data section, one display list at 0x800890C0-0x80089120
 * (partial: the start is the nearest boundary). Native code does not
 * reference it; the record at 0x8008C3E0, which carries this unit's callbacks,
 * points at it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_800890C0[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPClearGeometryMode(G_CULL_FRONT | G_FOG | G_LIGHTING | G_LOD),
    gsSPSetGeometryMode(G_CULL_BACK),
    gsDPPipeSync(),
    gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0,
                       0, 0, 0, PRIMITIVE, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetPrimColor(0, 0, 0, 0, 0, 0),
    gsDPSetEnvColor(0, 0, 0, 0),
    gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0),
    gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_8b, 8, 0, G_TX_RENDERTILE, 0, 0, 0, 0, 0, 0, 0),
    gsDPSetTileSize(G_TX_RENDERTILE, 0, 0, 63 << G_TEXTURE_IMAGE_FRAC, 63 << G_TEXTURE_IMAGE_FRAC),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_AA_ZB_XLU_DECAL | G_RM_AA_ZB_XLU_DECAL2),
    gsSPEndDisplayList(),
};
