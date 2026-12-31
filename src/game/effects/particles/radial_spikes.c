#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/particles/radial_spikes.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 */

typedef struct RadialSpike {
    u32 fixed[2][16];
    f32 rotationX, rotationY, rotationZ, speed;
    f32 translation;
    s16 elapsed, duration;
    u8 mode;
    u8 unk_99[7];
} RadialSpike;
typedef struct RadialSpikesEffect {
    u8 unk_0[0x10];
    u32 fixed[2][16];
    f32 x, y, z;
    f32 scaleYZ, scaleX;
    RadialSpike *children;
    s16 timer, duration;
} RadialSpikesEffect;

void *memory_alloc(s32, s32, s32, s32);

void radial_spikes_create(f32 x, f32 y, f32 z, s32 speed,
                   s32 duration, s32 durationMask, f32 scaleYZ, f32 scaleX) {
    RadialSpikesEffect *owner;
    s32 i;

    owner = effect_create(6, 0, 0xB0, 1, 0xFF, 1);
    if (owner != NULL) {
        owner->children = memory_alloc(0x780, 1, 2, 1);
        if (owner->children == NULL) {
            effect_destroy(owner);
            return;
        }
        owner->x = x;
        owner->y = y;
        owner->z = z;
        owner->timer = 0;
        owner->duration = duration;
        owner->scaleYZ = scaleYZ;
        owner->scaleX = scaleX;
        for (i = 0; i < 12; i++) {
            if (i < 4) {
                owner->children[i].rotationX = 7U - (random_u32() & 15U);
                owner->children[i].rotationY = 0.0f;
                owner->children[i].rotationZ = (random_u32() & 63U) + (i * 90 - 30);
                owner->children[i].mode = 0;
            } else if (i < 8) {
                owner->children[i].rotationX = 0.0f;
                owner->children[i].rotationY = (random_u32() & 63U) + (i * 90 - 570);
                owner->children[i].rotationZ = 7U - (random_u32() & 15U);
                owner->children[i].mode = 0;
            } else {
                owner->children[i].rotationX = (random_u32() & 63U) + (i * 90 - 30);
                owner->children[i].rotationY = 97U - (random_u32() & 15U);
                owner->children[i].rotationZ = 0.0f;
                owner->children[i].mode = 1;
            }
            if (speed >= 4) {
                owner->children[i].speed = random_u32() % (u32)(speed >> 2) + speed;
            } else {
                owner->children[i].speed = (f32)speed;
            }
            owner->children[i].translation = random_u32() & 15U;
            owner->children[i].elapsed = 0;
            owner->children[i].duration = duration - (random_u32() & durationMask);
        }
    }
}

void memory_free(s32);

void radial_spikes_update(RadialSpikesEffect *owner) {
    s32 i;

    if (owner->timer < 0) {
        memory_free((s32)owner->children);
        effect_destroy(owner);
        return;
    }
    owner->timer += gFrameTicks;
    if (owner->duration < owner->timer) {
        owner->timer = -10;
        return;
    }
    if (owner->timer >= 0) {
        for (i = 0; i < 12; i++) {
            if (owner->children[i].elapsed < owner->children[i].duration) {
                owner->children[i].elapsed += gFrameTicks;
                if (owner->children[i].duration < owner->children[i].elapsed) {
                    owner->children[i].elapsed = owner->children[i].duration;
                }
                owner->children[i].translation += owner->children[i].speed -
                    owner->children[i].speed / 3.0f * owner->children[i].elapsed / owner->children[i].duration;
            }
        }
    }
}
typedef struct RadialSpikeCommand { u32 opcode, value; } RadialSpikeCommand;

/* This unit's complete .data section, 0x8008D4F0-0x8008D57C plus end-of-object
 * padding to 0x8008D580. Evidence: docs/evidence/data-layout/game_unit_data.md
 */

Gfx gRadialSpikesSetupDL[] = {
    gsSPTexture(0, 0, 0, 0, G_OFF),
    gsDPPipeSync(),
    gsDPSetCombineLERP(PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0,
                       PRIMITIVE, 0, SHADE, 0, PRIMITIVE, 0, SHADE, 0),
    gsSPClearGeometryMode(G_CULL_BOTH | G_LIGHTING),
    gsDPSetOtherMode(G_AD_NOISE | G_CD_NOISE | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_ZB_XLU_SURF | G_RM_ZB_XLU_SURF2),
    gsSPEndDisplayList(),
};

Gfx gRadialSpikesEndDL[] = {
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};

Vtx gRadialSpikeVertices[] = {
    { { { -625, 0, 0 }, 0, { 0, 0 }, { 255, 255, 255, 16 } } },
    { { { 625, 31, 0 }, 0, { 0, 0 }, { 255, 255, 255, 255 } } },
    { { { 625, -31, 31 }, 0, { 0, 0 }, { 255, 255, 255, 255 } } },
    { { { 625, -31, -31 }, 0, { 0, 0 }, { 255, 255, 255, 255 } } },
};

void matrix_to_fixed(void *, s32);
void matrix_multiply(void *, void *, void *);
void matrix_translate(void *, f32, f32, f32);
void matrix_rotate(void *, f32, f32, f32);
void radial_spikes_rotation_yxz(f32 matrix[4][4], f32 x, f32 y, f32 z);
void guMtxF2L(f32 *, void *);

RadialSpikeCommand *radial_spikes_draw(RadialSpikeCommand *cursor, RadialSpikesEffect *owner, s32 view) {
    s32 index, offset;
    f32 matrix[4][4];
    f32 rotation[4][4];

    if (owner->timer >= 0) {
        matrix_translate(matrix, owner->x, owner->y, owner->z);
        guMtxF2L(&matrix[0][0], owner->fixed[gFrameBufferIndex]);
        for (index = 0, offset = 0; index != 12; index++, offset += 0xA0) {
            RadialSpike *child;
            // RULE-EXCEPTION: compiler-deleted, dead initialiser gives primColor its first appearance before duration so uopt colours it v1 at 0x15187C24 (move v1,s0) as the reference does; without it 55 (other initial values such as cursor also score 0)
            RadialSpikeCommand *primColor = NULL;
            // RULE-EXCEPTION: compiler-deleted, dead initialiser orders loadMatrix before duration so duration gets a1 at 0x15187C30 (lh a1,150(v0)); without it 40 (other initial values such as cursor also score 0)
            RadialSpikeCommand *loadMatrix = NULL;
            { RadialSpikeCommand *command = cursor++; command->opcode = 0xDA380003; command->value = (u32)owner->fixed[gFrameBufferIndex]; }
            matrix_translate(matrix,
                ((RadialSpike *)((u8 *)owner->children + offset))->translation, 0.0f, 0.0f);
            matrix[0][0] *= owner->scaleX;
            matrix[1][1] *= owner->scaleYZ;
            matrix[2][2] *= owner->scaleYZ;
            {
                child = (RadialSpike *)((u8 *)owner->children + offset);
                if (child->mode == 0) {
                    matrix_rotate(rotation, child->rotationX, child->rotationY, child->rotationZ);
                } else {
                    radial_spikes_rotation_yxz(rotation, child->rotationX, child->rotationY, child->rotationZ);
                }
            }
            matrix_multiply(matrix, rotation, matrix);
            matrix_to_fixed(matrix, (s32)owner->children[index].fixed[gFrameBufferIndex]);
            {
                s32 alpha;
                {
                    s32 duration;
                    child = (RadialSpike *)((u8 *)owner->children + offset);
                    duration = child->duration;
                    alpha = (duration - child->elapsed) * 255 / duration;
                }
                primColor = cursor++; primColor->opcode = _SHIFTL(0xFA, 24, 8) | _SHIFTL(1, 8, 8) | _SHIFTL(0, 0, 8); primColor->value = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8);
            }
            loadMatrix = cursor++; loadMatrix->opcode = 0xDA380001; loadMatrix->value = (u32)owner->children[index].fixed[gFrameBufferIndex];
            { RadialSpikeCommand *command = cursor++; command->opcode = 0x01004008; command->value = (u32)gRadialSpikeVertices; }
            { RadialSpikeCommand *command = cursor++; command->opcode = 0x05000204; command->value = 0; }
            { RadialSpikeCommand *command = cursor++; command->opcode = 0x05000206; command->value = 0; }
            { RadialSpikeCommand *command = cursor++; command->opcode = 0x05000406; command->value = 0; }
        }
    }
    return cursor;
}

f32 sinf(f32);
f32 cosf(f32);
void guMtxIdentF(void *);

void radial_spikes_rotation_yxz(f32 matrix[4][4], f32 x, f32 y, f32 z) {
    static f32 sRadialSpikeRadiansPerDegree = 0.017453292f;
    f32 sx, cx, sz, sy, cy, cz;

    x *= sRadialSpikeRadiansPerDegree;
    y *= sRadialSpikeRadiansPerDegree;
    z *= sRadialSpikeRadiansPerDegree;
    sx = sinf(x);
    cx = cosf(x);
    sy = sinf(y);
    cy = cosf(y);
    sz = sinf(z);
    cz = cosf(z);
    guMtxIdentF(matrix);
    matrix[1][2] = sx;
    matrix[0][0] = cy * cz - sx * sy * sz;
    matrix[0][1] = cy * sz + sx * sy * cz;
    matrix[0][2] = -sy * cx;
    matrix[1][0] = -cx * sz;
    matrix[1][1] = cx * cz;
    matrix[2][0] = sy * cz + sx * cy * sz;
    matrix[2][1] = sy * sz - sx * cy * cz;
    matrix[2][2] = cx * cy;
}
