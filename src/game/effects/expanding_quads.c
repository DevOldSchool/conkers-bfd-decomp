#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/expanding_quads.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_display_transition_groups.md
 */

f32 sinf(f32);
f32 cosf(f32);
void ground_sprites_set_touch_point(s32, s32, s32);

typedef struct ExpandingQuadVertex {
    s16 position[3];
    u16 flag;
    s16 texcoord[2];
    u8 color[4];
} ExpandingQuadVertex;

typedef struct ExpandingQuadBuffer {
    ExpandingQuadVertex vertices[4];
} ExpandingQuadBuffer;

typedef struct ExpandingQuadEffect {
    u8 unk_0[0x10];
    ExpandingQuadBuffer quads[2];    // by gFrameBufferIndex
    s8 directionX;                // direction in the plane, 127 for 1
    s8 directionZ;
    u8 timeLeft;                // time left, fades out below 3/4 of lifetime
    u8 lifetime;
    u8 unk_94;
    u8 orientation;                // 0: flat, 1: upright, 2: turned by two angles
    s16 growthRate;
    s16 x, y, z;
    s16 halfSize;
    u8 pitch;
    u8 yaw;
    u8 unk_A2[6];
} ExpandingQuadEffect;              // size 0xA8

/* Not read. The bytes run without a gap into this unit's literal at 0x800A6C94,
 * which is not a 16-byte address, so at least the last four are in its object;
 * for the first sixteen that is strong, not proven. One array is only a reading;
 * the last byte is no variable of its own, as the compiler puts a const scalar
 * in .data.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */
const u8 D_800A6C80[17] = {
    255, 255, 255, 255, 255, 255, 101, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

void expanding_quad_create(s32 headingDegrees, s32 x, s32 y, s32 z, s32 growthRate,
                   s32 lifetime, s32 arg6, u8 key, s32 group) {
    s32 i;
    ExpandingQuadEffect *effect;

    effect = effect_create(4, group, 0xA8, 1, key, 1);
    if (effect == 0) {
        return;
    }
    if (headingDegrees == -1) {
        for (i = 0; i < 2; i++) {
            effect->quads[i].vertices[0].position[1] = y;
            effect->quads[i].vertices[1].position[1] = y;
            effect->quads[i].vertices[2].position[1] = y;
            effect->quads[i].vertices[3].position[1] = y;
            effect->quads[i].vertices[0].flag = 0;
            effect->quads[i].vertices[1].flag = 0;
            effect->quads[i].vertices[2].flag = 0;
            effect->quads[i].vertices[3].flag = 0;
        }
        effect->orientation = 0;
    } else {
        effect->directionZ = (s32)(sinf(headingDegrees * 0.017453292f) * 127.0f);
        effect->directionX = (s32)(-cosf(headingDegrees * 0.017453292f) * 127.0f);
        effect->orientation = 1;
    }
    for (i = 0; i < 2; i++) {
        effect->quads[i].vertices[0].texcoord[0] = 0x2000;
        effect->quads[i].vertices[0].texcoord[1] = 0x2000;
        effect->quads[i].vertices[1].texcoord[0] = 0x2800;
        effect->quads[i].vertices[1].texcoord[1] = 0x2000;
        effect->quads[i].vertices[2].texcoord[0] = 0x2800;
        effect->quads[i].vertices[2].texcoord[1] = 0x2800;
        effect->quads[i].vertices[3].texcoord[0] = 0x2000;
        effect->quads[i].vertices[3].texcoord[1] = 0x2800;
    }
    effect->y = y;
    effect->halfSize = 1;
    effect->timeLeft = lifetime;
    effect->lifetime = lifetime;
    effect->x = x;
    effect->z = z;
    effect->growthRate = growthRate;
    effect->unk_94 = arg6;
    ground_sprites_set_touch_point(x, y, z);
}
void ground_sprites_set_touch_point(s32, s32, s32);

void expanding_quad_create_rotated(s32 pitch, s32 yaw, s32 x, s32 y, s32 z,
                   s32 growthRate, s32 lifetime, s32 arg7, u8 key, s32 group) {
    s32 i;
    ExpandingQuadEffect *effect;

    effect = effect_create(4, group, 0xA8, 1, key, 1);
    if (effect != 0) {
        effect->orientation = 2;
        for (i = 0; i < 2; i++) {
            effect->quads[i].vertices[0].texcoord[0] = 0x2000;
            effect->quads[i].vertices[0].texcoord[1] = 0x2000;
            effect->quads[i].vertices[1].texcoord[0] = 0x2800;
            effect->quads[i].vertices[1].texcoord[1] = 0x2000;
            effect->quads[i].vertices[2].texcoord[0] = 0x2800;
            effect->quads[i].vertices[2].texcoord[1] = 0x2800;
            effect->quads[i].vertices[3].texcoord[0] = 0x2000;
            effect->quads[i].vertices[3].texcoord[1] = 0x2800;
        }
        effect->halfSize = 1;
        effect->timeLeft = lifetime;
        effect->lifetime = lifetime;
        effect->x = x;
        effect->y = y;
        effect->z = z;
        effect->growthRate = growthRate;
        effect->unk_94 = arg7;
        effect->pitch = pitch;
        effect->yaw = yaw;
        ground_sprites_set_touch_point(x, y, z);
    }
}

void expanding_quad_update(ExpandingQuadEffect *effect) {
    s32 timeLeft;

    effect->halfSize = effect->halfSize + (effect->growthRate * gFrameTicks);
    timeLeft = effect->timeLeft;
    timeLeft -= gFrameTicks;
    if (timeLeft <= 0) {
        effect_destroy(effect);
        return;
    }
    effect->timeLeft = timeLeft;
}
Gfx *expanding_quad_draw(Gfx *gdl, ExpandingQuadEffect *effect, s32 view) {
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 size;
    s32 alpha;
    s32 limit;
    s32 half;
    s32 dx;
    s32 dz;
    s32 mode;

    if (effect->timeLeft != 0) {
        x = effect->x;
        y = effect->y;
        z = effect->z;
        size = effect->halfSize;
        half = effect->lifetime >> 1;
        limit = effect->lifetime * 3 / 4;
        if (effect->timeLeft < half) {
            effect->growthRate = effect->growthRate * 14 / 15;
            if (effect->growthRate <= 0) {
                effect->growthRate = 1;
            }
        }
        if (effect->timeLeft < limit) {
            alpha = effect->timeLeft * 255 / limit;
        } else {
            alpha = 255;
        }
        mode = effect->orientation;
        if (mode == 0) {
            effect->quads[gFrameBufferIndex].vertices[0].position[0] = x - size;
            effect->quads[gFrameBufferIndex].vertices[0].position[2] = z - size;
            effect->quads[gFrameBufferIndex].vertices[1].position[0] = x + size;
            effect->quads[gFrameBufferIndex].vertices[1].position[2] = z - size;
            effect->quads[gFrameBufferIndex].vertices[2].position[0] = x + size;
            effect->quads[gFrameBufferIndex].vertices[2].position[2] = z + size;
            effect->quads[gFrameBufferIndex].vertices[3].position[0] = x - size;
            effect->quads[gFrameBufferIndex].vertices[3].position[2] = z + size;
        } else if (mode == 1) {
            dx = effect->directionX * size / 127;
            dz = effect->directionZ * size / 127;
            effect->quads[gFrameBufferIndex].vertices[0].position[0] = x - dx;
            effect->quads[gFrameBufferIndex].vertices[0].position[1] = y + size;
            effect->quads[gFrameBufferIndex].vertices[0].position[2] = z - dz;
            effect->quads[gFrameBufferIndex].vertices[1].position[0] = x + dx;
            effect->quads[gFrameBufferIndex].vertices[1].position[1] = y + size;
            effect->quads[gFrameBufferIndex].vertices[1].position[2] = z + dz;
            effect->quads[gFrameBufferIndex].vertices[2].position[0] = x + dx;
            effect->quads[gFrameBufferIndex].vertices[2].position[1] = y - size;
            effect->quads[gFrameBufferIndex].vertices[2].position[2] = z + dz;
            effect->quads[gFrameBufferIndex].vertices[3].position[0] = x - dx;
            effect->quads[gFrameBufferIndex].vertices[3].position[1] = y - size;
            effect->quads[gFrameBufferIndex].vertices[3].position[2] = z - dz;
        } else {
            f32 points[4][3];
            f32 sinA;
            f32 cosA;
            f32 sinB;
            f32 cosB;
            f32 py;
            f32 pz;
            f32 px;

            points[0][0] = -size;
            points[0][1] = size;
            points[0][2] = 0.0f;
            points[1][0] = size;
            points[1][1] = size;
            points[1][2] = 0.0f;
            points[2][0] = size;
            points[2][1] = -size;
            points[2][2] = 0.0f;
            points[3][0] = -size;
            points[3][1] = -size;
            points[3][2] = 0.0f;
            sinA = math_sin_byte(effect->pitch);
            sinB = math_sin_byte(effect->yaw);
            cosA = math_cos_byte(effect->pitch);
            cosB = math_cos_byte(effect->yaw);
            for (i = 0; i < 4; i++) {
                py = points[i][1];
                pz = points[i][2];
                points[i][1] = cosA * py - sinA * pz;
                pz = cosA * pz + sinA * py;
                px = points[i][0];
                points[i][0] = cosB * px - sinB * pz;
                points[i][2] = cosB * pz + sinB * px;
                effect->quads[gFrameBufferIndex].vertices[i].position[0] = points[i][0] + x;
                effect->quads[gFrameBufferIndex].vertices[i].position[1] = points[i][1] + y;
                effect->quads[gFrameBufferIndex].vertices[i].position[2] = points[i][2] + z;
            }
        }
        gDPPipeSync(gdl++);
        gDPSetPrimColor(gdl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha);
        gSPVertex(gdl++, &effect->quads[gFrameBufferIndex], 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}
void *render_set_other_mode(void *, s32, s32, u8 *);
s32 texture_source_load();

void expanding_quad_draw_setup(void *gdl, s32 effectType, s32 group, s32 view) {
    u8 changed;
    s16 offset;

    offset = gExpandingQuadTexturePhase;
    gEffectSetupTextureSource = &gExpandingQuadTexture;
    gExpandingQuadTexturePhase = offset + 0x80;
    changed = 1;
    gEffectSetupTextureFrame = offset;
    if (gExpandingQuadTexturePhase >= 0x500) {
        gExpandingQuadTexturePhase = 0;
    }
    gEffectSetupTextureWrapMode = 1;
    render_set_other_mode((void *)texture_source_load(gdl, gEffectSetupTextureSource, gEffectSetupTextureFrame,
                          gEffectSetupTextureOwner, 0, 0, 0, gEffectSetupTextureWrapMode, 3),
                  gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                  gRenderModes[3][0] | gRenderModes[3][1], &changed);
}

/*
 * This unit's complete .data section, 0x8008B3A0-0x8008B3D8 plus end-of-object padding to 0x8008B3E0:
 * the start display list of expanding_quad_draw, referenced by this unit's entry in effect_dispatch_and_lifetime's table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gExpandingQuadSetupDL[] = {
    gsSPClearGeometryMode(G_CULL_BOTH),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0,
                       TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};
