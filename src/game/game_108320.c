#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_108320.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game108320Vertex {
    s16 x, y, z, flag;
    u8 attributes[8];
} Game108320Vertex;

typedef struct Game108320BeamMotion {
    Vec3f delta;
    f32 field11C, field120, field124, field128;
    f32 field12C, field130, field134;
    u8 field138;
} Game108320BeamMotion;

typedef struct Game108320Geometry {
    u8 pad0[0x2C];
    f32 width, height, x, y, z, directionX;
    u8 pad44[4];
    f32 directionZ;
    u8 pad4C[0x10];
    u8 field5C;
    u8 pad5D[0x63];
    Game108320Vertex templateVertices[4];
    Game108320Vertex *buffers[4];
    Game108320BeamMotion motion;
} Game108320Geometry;

void matrix_transform_offset(const f32 *, f32 *, s32);
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void func_150DAE70(Actor *arg0, s32 arg1, u8 arg2, s32 group) {
    s32 transform;
    Vec3f first;
    Vec3f second;
    Vec3f delta;
    BeamEffectParams packet;
    Game108320Geometry *result;
    f32 squared;
    f32 inverse;

    if (arg0 != NULL && arg0->jointMatrices != NULL) {
        transform = (s32)&arg0->jointMatrices[D_80088928[arg1]];
        matrix_transform_offset(D_80088910[arg1], &first.x, transform);
        matrix_transform_offset(D_8008891C[arg1], &second.x, transform);
        delta.x = D_8008892C[arg1] * (second.x - first.x);
        delta.y = D_8008892C[arg1] * (second.y - first.y);
        delta.z = D_8008892C[arg1] * (second.z - first.z);
        squared = delta.x * delta.x + delta.z * delta.z;
        if (!(fabsf(squared) < 0.0001f)) {
            packet.texture = 0x17;
            packet.frameSpeed = 0x243A;
            packet.frame = 0;
            packet.flags = 0x401;
            packet.timer = D_80088930[arg1];
            packet.alpha = 0xFF;
            packet.intensity = 0xFF;
            // RULE-EXCEPTION: layout, the three stores must share a line (47 when split; as in func_150DB518).
            packet.blue = 0xC8, packet.green = 0xC8, packet.red = 0xC8;
            packet.colorAlpha = 0xC8;
            packet.modes = 0x401;
            packet.position = first;
            packet.unk_34.x = 1.0f;
            packet.unk_34.y = 1.0f;
            packet.unk_34.z = 1.0f;
            inverse = 1.0f / sqrtf(squared);
            packet.unk_28.x = delta.z * inverse;
            packet.unk_28.y = 0.0f;
            packet.unk_28.z = delta.x * inverse;
            result = beam_effect_create(&packet, 9, 0, 0, 7, 0, 0x2C, arg2, group);
            if (result != NULL) {
                result->motion.delta = delta;
                result->motion.field11C = D_80088934[arg1];
                result->motion.field120 = D_80088938[arg1];
                result->motion.field12C = D_80088944[arg1];
                result->motion.field130 = D_80088948[arg1];
                result->motion.field124 = 1.0f;
                result->motion.field128 = 1.0f;
                result->motion.field134 = D_8008893C[arg1];
                result->motion.field138 = D_80088940[arg1];
            }
        }
    }
}

s32 func_150DB114(Game108320Geometry *arg0) {
    Game108320BeamMotion *motion = &arg0->motion;
    s16 remaining = arg0->field5C;

    motion->delta.x *= motion->field134;
    motion->delta.y *= motion->field134;
    motion->delta.z *= motion->field134;
    arg0->x += motion->delta.x * gFrameTimeStep;
    arg0->y += motion->delta.y * gFrameTimeStep;
    arg0->z += motion->delta.z * gFrameTimeStep;
    motion->field124 += motion->field12C * gFrameTimeStep;
    if (motion->field124 > 1.2f) {
        motion->field124 = 1.2f;
        motion->field12C = -motion->field12C;
    } else if (motion->field124 < 0.8f) {
        motion->field124 = 0.8f;
        motion->field12C = -motion->field12C;
    }
    motion->field128 += motion->field130 * gFrameTimeStep;
    if (motion->field128 > 1.2f) {
        motion->field128 = 1.2f;
        motion->field130 = -motion->field130;
    } else if (motion->field128 < 0.8f) {
        motion->field128 = 0.8f;
        motion->field130 = -motion->field130;
    }
    motion->field11C += motion->field120 * gFrameTimeStep;
    arg0->width = motion->field11C * motion->field124;
    arg0->height = motion->field11C * motion->field128;
    remaining -= motion->field138;
    if (remaining < 0) {
        arg0->field5C = 0;
        return 0;
    }
    arg0->field5C = remaining;
    return 1;
}

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

void *func_150DB2D8(Game108320Geometry *arg0, s16 arg1) {
    void *vertices;
    Game108320Vertex *result;
    f32 offsetX;
    f32 offsetZ;
    u8 created;

    double_buffer_get(arg0->buffers, arg1, 0x40,
                 &vertices, &created);
    result = vertices;
    if (vertices != 0) {
        if (created != 0) {
            memcpy(arg0->buffers[arg1], arg0->templateVertices, 0x40U);
            memcpy(arg0->buffers[arg1] + 4, arg0->templateVertices, 0x40U);
        }
    } else {
        return 0;
    }
    {
        offsetX = arg0->width * arg0->directionX;
        offsetZ = -arg0->width * arg0->directionZ;
        ((Game108320Vertex *)vertices)[0].x = (s32)(arg0->x + offsetX);
        ((Game108320Vertex *)vertices)[0].y = (s32)(arg0->y + arg0->height);
        ((Game108320Vertex *)vertices)[0].z = (s32)(arg0->z + offsetZ);
        ((Game108320Vertex *)vertices)[0].flag = 0;
        ((Game108320Vertex *)vertices)[1].x = (s32)(arg0->x + offsetX);
        ((Game108320Vertex *)vertices)[1].y = (s32)(arg0->y - arg0->height);
        ((Game108320Vertex *)vertices)[1].z = (s32)(arg0->z + offsetZ);
        ((Game108320Vertex *)vertices)[1].flag = 0;
        ((Game108320Vertex *)vertices)[2].x = (s32)(arg0->x - offsetX);
        ((Game108320Vertex *)vertices)[2].y = (s32)(arg0->y - arg0->height);
        ((Game108320Vertex *)vertices)[2].z = (s32)(arg0->z - offsetZ);
        ((Game108320Vertex *)vertices)[2].flag = 0;
        ((Game108320Vertex *)vertices)[3].x = (s32)(arg0->x - offsetX);
        ((Game108320Vertex *)vertices)[3].y = (s32)(arg0->y + arg0->height);
        ((Game108320Vertex *)vertices)[3].z = (s32)(arg0->z - offsetZ);
        ((Game108320Vertex *)vertices)[3].flag = 0;
        return result;
    }
}
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);

void func_150DB518(s32 position, s32 yaw, s32 halfWidth, s32 alpha, s32 halfHeight,
                   s16 timer, u8 arg6, s32 group) {
    BeamEffectParams config;
    BeamEffect *result;

    if ((position != 0) && (yaw != 0) && (halfWidth != 0) && (alpha != 0) &&
        (halfHeight != 0) && (timer != 0)) {
        config.texture = 0x17;
        config.frameSpeed = 0x243A;
        config.flags = 0x401;
        config.alpha = 0xFF;
        config.frame = 0;
        config.timer = timer;
        config.intensity = 0xFF;
        /* Keep this grouping to preserve IDO's t6/t7/t8/t9 constant materialisation order. */
        config.blue = 0xC8, config.green = 0xC8, config.red = 0xC8;
        config.colorAlpha = 0xC8;
        config.modes = 0x401;
        result = beam_effect_create(&config, 0, 0xA, 0, 8, 0, 0x14,
                               arg6, group);
        if (result != 0) {
            ((Game108320Payload *)(result + 1))->position = (Vec3f *)position;
            ((Game108320Payload *)(result + 1))->yaw = (f32 *)yaw;
            ((Game108320Payload *)(result + 1))->halfWidth = (f32 *)halfWidth;
            ((Game108320Payload *)(result + 1))->halfHeight = (f32 *)halfHeight;
            ((Game108320Payload *)(result + 1))->alpha = (f32 *)alpha;
        }
    }
}

/*
 * This unit's complete .data section, 0x80088910-0x80088950.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 D_80088910[][3] = { { 0.0f, -33.0f, 40.0f } };
f32 D_8008891C[][3] = { { 0.0f, -74.0f, 98.0f } };
s32 D_80088928[] = { 15 };
f32 D_8008892C[] = { 0.108f };
s16 D_80088930[] = { 100 };
f32 D_80088934[] = { 8.11f };
f32 D_80088938[] = { 0.7f };
f32 D_8008893C[] = { 0.948f };
u8 D_80088940[] = { 4 };
f32 D_80088944[] = { 0.007f };
f32 D_80088948[] = { 0.012f };
