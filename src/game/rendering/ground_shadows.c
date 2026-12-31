#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/rendering/ground_shadows.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_type4b_framebuffer_groups.md
 */

/* Type 0x4B; without the ground triangle it has 0x128 bytes. */
typedef struct GroundShadowState {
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
} GroundShadowState;

void *ground_shadow_create(s32 mode, s32 source, s32 texture, s32 arg3, s32 flags) {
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
            ((GroundShadowState *)result)->vtx[i][0].v.flag = 0;
            ((GroundShadowState *)result)->vtx[i][0].v.tc[0] = 0x800;
            ((GroundShadowState *)result)->vtx[i][0].v.tc[1] = 0;
            ((GroundShadowState *)result)->vtx[i][1].v.flag = 0;
            ((GroundShadowState *)result)->vtx[i][1].v.tc[0] = 0;
            ((GroundShadowState *)result)->vtx[i][1].v.tc[1] = 0;
            ((GroundShadowState *)result)->vtx[i][2].v.flag = 0;
            ((GroundShadowState *)result)->vtx[i][2].v.tc[0] = 0;
            ((GroundShadowState *)result)->vtx[i][2].v.tc[1] = 0x800;
            ((GroundShadowState *)result)->vtx[i][3].v.flag = 0;
            ((GroundShadowState *)result)->vtx[i][3].v.tc[0] = 0x800;
            ((GroundShadowState *)result)->vtx[i][3].v.tc[1] = 0x800;
        }
        ((GroundShadowState *)result)->mode = mode;
        ((GroundShadowState *)result)->source = (u8 *)source;
        ((GroundShadowState *)result)->texture = texture;
        ((GroundShadowState *)result)->flags = flags;
        if (arg3 & 1) {
            for (i = 0; i < 9; i++) {
                ((GroundShadowState *)result)->floorData[0][i] = 0x7FFF;
            }
        }
    }
    return result;
}
typedef struct GroundShadowActor {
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
} GroundShadowActor;

typedef struct GroundShadowObject {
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
    GroundShadowState *map;
} GroundShadowObject;

s32 collision_triangle_height(f32, f32, s32, void *, f32 *);
s32 collision_triangle_slopes(s16 **arg0, s16 (*arg1)[3], f32 *arg2, f32 *arg3);
void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void ground_shadow_update(GroundShadowState *shadow) {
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

    shadow->visible = 0;
    mode = shadow->mode;
    switch (mode) {
    case 0: {
        GroundShadowActor *actor = (GroundShadowActor *)shadow->source;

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
        GroundShadowObject *object = (GroundShadowObject *)shadow->source;

        if (object->state == 1) {
            return;
        }
        floorData = object->map->floorData;
        found = collision_triangle_height(object->x, object->z, 0, floorData, &ground);
        if (found == 0) {
            collision_query_ground_in_range(0, (s32)floorData, &ground, 0, 0, 0, object->x, object->y, object->z,
                                            object->y,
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
    shadow->x = x;
    shadow->y = z;
    shadow->z = ground;
    below = y < ground;
    if (below) {
        return;
    }
    ok = collision_triangle_slopes(floor, floorData, &nx, &nz);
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
    if (shadow->flags & 1) {
        alpha = shadow->alpha;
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
    shadow->alpha = alpha;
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
        shadow->vtx[gFrameBufferIndex][0].v.ob[i] = v[0][i];
        shadow->vtx[gFrameBufferIndex][1].v.ob[i] = v[1][i];
        shadow->vtx[gFrameBufferIndex][2].v.ob[i] = -v[0][i];
        shadow->vtx[gFrameBufferIndex][3].v.ob[i] = -v[1][i];
    }
    shadow->visible = 1;
}
typedef struct GroundShadowCommand { u32 first, second; } GroundShadowCommand;

typedef struct GroundShadowSource {
    u8 unk_0[0x8A];
    u8 unk_8A;
    u8 unk_8B[1];
} GroundShadowSource;

void matrix_translate_fixed(void *, f32, f32, f32);
s32 flat_asset_load(s32, s32 *, s32, s32);

GroundShadowCommand *ground_shadow_draw(GroundShadowCommand *dl, GroundShadowState *shadow, s16 view) {
    s32 alpha;
    // RULE-EXCEPTION: uninitialised read, the reference reloads opacity from sp+0x20 at 0x1510E264 on the switch fall-through, which never stored it (the stores are at 0x1510E280 and 0x1510E2A8); initialising it scores 2220
    s32 opacity;
    s32 address;
    GroundShadowSource *source;
    // RULE-EXCEPTION: alias pointer, the reference loads gEffectLastImage with lui $t4/lw at 0x1510E188/0x1510E1A0 and stores it through a separate lui $at/sw at 0x1510E1A4/0x1510E1B4; storing to gEffectLastImage directly hoists one shared address register (score 1735); aliasing the load as well scores 10
    s32 *cache = &gEffectLastImage;

    if (shadow->visible != 0) {
        matrix_translate_fixed(&shadow->matrices[gFrameBufferIndex], shadow->x, shadow->z, shadow->y);
        { GroundShadowCommand *command = dl++; command->first =
            0xDA380003; command->second = (u32)&shadow->matrices[gFrameBufferIndex]; }
        if (gEffectLastImage != shadow->texture) {
            *cache = shadow->texture;
            address = flat_asset_load(gGroundShadowTextureIds[shadow->texture], 0, 0x3E, 0);
            { GroundShadowCommand *command = dl++; command->first = 0xE7000000; command->second = 0; }
            { GroundShadowCommand *command = dl++; command->first = 0xFD900000; command->second = address; }
            { GroundShadowCommand *command = dl++; command->first = 0xF3000000; command->second = 0x077FF000; }
        }
        { GroundShadowCommand *command = dl++; command->first = 0xE7000000; command->second = 0; }
        { GroundShadowCommand *command = dl++; command->first = 0xD9FFF9FF; command->second = 0; }
        alpha = shadow->alpha;
        switch (shadow->mode) {
        case 0:
            opacity = actor_get_view_opacity((Actor *)shadow->source, view);
            break;
        case 1:
            source = (GroundShadowSource *)shadow->source;
            opacity = (source->unk_8A * source->unk_8B[view] + 0xFF) >> 8;
            break;
        }
        // RULE-EXCEPTION: reuse, alpha holds the combined alpha; a separate local loads gRenderPrimAlpha directly instead of through the a0 address at 0x1510E2B0 (score 475)
        alpha = (alpha * opacity + 0xFF) >> 8;
        if (alpha != gRenderPrimAlpha) {
            gRenderPrimAlpha = alpha;
            { GroundShadowCommand *command = dl++; command->first = 0xE7000000; command->second = 0; }
            { GroundShadowCommand *command = dl++; command->first = 0xFA000100; command->second = alpha & 0xFF; }
        }
        { GroundShadowCommand *command = dl++; command->first =
            0x01004008; command->second = (u32)shadow->vtx[gFrameBufferIndex]; }
        { GroundShadowCommand *command = dl++; command->first = 0x05000204; command->second = 0; }
        { GroundShadowCommand *command = dl++; command->first = 0x05000406; command->second = 0; }
        { GroundShadowCommand *command = dl++; command->first = 0xE7000000; command->second = 0; }
    }
    return dl;
}
typedef struct { s16 x, y, z; } Game13AE20Point;

s32 collision_triangle_slopes(s16 **vertices, s16 (*coordinates)[3], f32 *slopeX, f32 *slopeZ) {
    f32 ux, uy, uz, vx, vy, vz;
    f32 swap, cross, product, slope;
    s32 iteration, status, origin, next, last;
    s16 *first, *second;

    iteration = 0;
    if (vertices == NULL && coordinates == NULL) {
        *slopeZ = 0.0f;
        *slopeX = 0.0f;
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
        if (coordinates != NULL) {
            second = coordinates[next]; first = coordinates[origin];
            ux = second[0] - first[0];
            uy = second[1] - first[1];
            uz = second[2] - first[2];
            vx = coordinates[last][0] - first[0];
            vy = coordinates[last][1] - first[1];
            vz = coordinates[last][2] - first[2];
        } else {
            second = vertices[next]; first = vertices[origin];
            ux = second[0] - first[0];
            uy = second[1] - first[1];
            uz = second[2] - first[2];
            vx = vertices[last][0] - first[0];
            vy = vertices[last][1] - first[1];
            vz = vertices[last][2] - first[2];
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
        *slopeX = 0.0f;
        *slopeZ = 0.0f;
        return 0;
    }
    slope = ((vx * uy) - (ux * vy)) / (cross - product);
    *slopeZ = slope;
    *slopeX = (vy - (slope * vz)) / vx;
    return 1;
}

GroundShadowCommand *ground_shadow_restore_matrix(GroundShadowCommand *dl, s32 effectType, s32 view) {
    { GroundShadowCommand *command = dl++; command->first = 0xDA380003; command->second = (u32)&gMatrixIdentity; }
    return dl;
}

/*
 * This unit's .data section, one display list at 0x800890C0-0x80089120
 * (partial: the start is the nearest boundary). Native code does not
 * reference it; the record at 0x8008C3E0, which carries this unit's callbacks,
 * points at it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gGroundShadowSetupDisplayList[] = {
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
