#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_rings.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct JointRingVertex {
    s16 x, y, z, flag;
    u8 attributes[8];
} JointRingVertex;

typedef struct JointRingMotion {
    Vec3f delta;
    f32 baseSize, growthRate, widthScale, heightScale;
    f32 widthRate, heightRate, velocityFactor;
    u8 alphaStep;
} JointRingMotion;

typedef struct JointRingGeometry {
    u8 unk_0[0x2C];
    f32 width, height, x, y, z, directionX;
    u8 unk_44[4];
    f32 directionZ;
    u8 unk_4C[0x10];
    u8 alpha;
    u8 unk_5D[0x63];
    JointRingVertex templateVertices[4];
    JointRingVertex *buffers[4];
    JointRingMotion motion;
} JointRingGeometry;

void matrix_transform_offset(const f32 *, f32 *, s32);
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void cutscene_create_joint_ring(Actor *actor, s32 preset, u8 eventKey, s32 group) {
    s32 transform;
    Vec3f first;
    Vec3f second;
    Vec3f delta;
    BeamEffectParams packet;
    JointRingGeometry *result;
    f32 squared;
    f32 inverse;

    if (actor != NULL && actor->jointMatrices != NULL) {
        transform = (s32)&actor->jointMatrices[gJointRingJoints[preset]];
        matrix_transform_offset(gJointRingOrigins[preset], &first.x, transform);
        matrix_transform_offset(gJointRingTargets[preset], &second.x, transform);
        delta.x = gJointRingDeltaScales[preset] * (second.x - first.x);
        delta.y = gJointRingDeltaScales[preset] * (second.y - first.y);
        delta.z = gJointRingDeltaScales[preset] * (second.z - first.z);
        squared = delta.x * delta.x + delta.z * delta.z;
        if (!(fabsf(squared) < 0.0001f)) {
            packet.texture = 0x17;
            packet.frameSpeed = 0x243A;
            packet.frame = 0;
            packet.flags = 0x401;
            packet.timer = gJointRingLifetimes[preset];
            packet.alpha = 0xFF;
            packet.intensity = 0xFF;
            // RULE-EXCEPTION: layout, the three stores must share a line (47 when split; as in cutscene_create_track_ring).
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
            result = beam_effect_create(&packet, 9, 0, 0, 7, 0, 0x2C, eventKey, group);
            if (result != NULL) {
                result->motion.delta = delta;
                result->motion.baseSize = gJointRingInitialSizes[preset];
                result->motion.growthRate = gJointRingGrowthRates[preset];
                result->motion.widthRate = gJointRingWidthRates[preset];
                result->motion.heightRate = gJointRingHeightRates[preset];
                result->motion.widthScale = 1.0f;
                result->motion.heightScale = 1.0f;
                result->motion.velocityFactor = gJointRingVelocityFactors[preset];
                result->motion.alphaStep = gJointRingAlphaSteps[preset];
            }
        }
    }
}

s32 cutscene_joint_ring_update(JointRingGeometry *ring) {
    JointRingMotion *motion = &ring->motion;
    s16 remaining = ring->alpha;

    motion->delta.x *= motion->velocityFactor;
    motion->delta.y *= motion->velocityFactor;
    motion->delta.z *= motion->velocityFactor;
    ring->x += motion->delta.x * gFrameTimeStep;
    ring->y += motion->delta.y * gFrameTimeStep;
    ring->z += motion->delta.z * gFrameTimeStep;
    motion->widthScale += motion->widthRate * gFrameTimeStep;
    if (motion->widthScale > 1.2f) {
        motion->widthScale = 1.2f;
        motion->widthRate = -motion->widthRate;
    } else if (motion->widthScale < 0.8f) {
        motion->widthScale = 0.8f;
        motion->widthRate = -motion->widthRate;
    }
    motion->heightScale += motion->heightRate * gFrameTimeStep;
    if (motion->heightScale > 1.2f) {
        motion->heightScale = 1.2f;
        motion->heightRate = -motion->heightRate;
    } else if (motion->heightScale < 0.8f) {
        motion->heightScale = 0.8f;
        motion->heightRate = -motion->heightRate;
    }
    motion->baseSize += motion->growthRate * gFrameTimeStep;
    ring->width = motion->baseSize * motion->widthScale;
    ring->height = motion->baseSize * motion->heightScale;
    remaining -= motion->alphaStep;
    if (remaining < 0) {
        ring->alpha = 0;
        return 0;
    }
    ring->alpha = remaining;
    return 1;
}

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

void *cutscene_joint_ring_vertices(JointRingGeometry *ring, s16 bufferIndex) {
    void *vertices;
    JointRingVertex *result;
    f32 offsetX;
    f32 offsetZ;
    u8 created;

    double_buffer_get(ring->buffers, bufferIndex, 0x40,
                 &vertices, &created);
    result = vertices;
    if (vertices != 0) {
        if (created != 0) {
            memcpy(ring->buffers[bufferIndex], ring->templateVertices, 0x40U);
            memcpy(ring->buffers[bufferIndex] + 4, ring->templateVertices, 0x40U);
        }
    } else {
        return 0;
    }
    {
        offsetX = ring->width * ring->directionX;
        offsetZ = -ring->width * ring->directionZ;
        ((JointRingVertex *)vertices)[0].x = (s32)(ring->x + offsetX);
        ((JointRingVertex *)vertices)[0].y = (s32)(ring->y + ring->height);
        ((JointRingVertex *)vertices)[0].z = (s32)(ring->z + offsetZ);
        ((JointRingVertex *)vertices)[0].flag = 0;
        ((JointRingVertex *)vertices)[1].x = (s32)(ring->x + offsetX);
        ((JointRingVertex *)vertices)[1].y = (s32)(ring->y - ring->height);
        ((JointRingVertex *)vertices)[1].z = (s32)(ring->z + offsetZ);
        ((JointRingVertex *)vertices)[1].flag = 0;
        ((JointRingVertex *)vertices)[2].x = (s32)(ring->x - offsetX);
        ((JointRingVertex *)vertices)[2].y = (s32)(ring->y - ring->height);
        ((JointRingVertex *)vertices)[2].z = (s32)(ring->z - offsetZ);
        ((JointRingVertex *)vertices)[2].flag = 0;
        ((JointRingVertex *)vertices)[3].x = (s32)(ring->x - offsetX);
        ((JointRingVertex *)vertices)[3].y = (s32)(ring->y + ring->height);
        ((JointRingVertex *)vertices)[3].z = (s32)(ring->z - offsetZ);
        ((JointRingVertex *)vertices)[3].flag = 0;
        return result;
    }
}
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);

void cutscene_create_track_ring(s32 position, s32 yaw, s32 halfWidth, s32 alpha, s32 halfHeight,
                   s16 timer, u8 eventKey, s32 group) {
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
                               eventKey, group);
        if (result != 0) {
            ((TrackRingValues *)(result + 1))->position = (Vec3f *)position;
            ((TrackRingValues *)(result + 1))->yaw = (f32 *)yaw;
            ((TrackRingValues *)(result + 1))->halfWidth = (f32 *)halfWidth;
            ((TrackRingValues *)(result + 1))->halfHeight = (f32 *)halfHeight;
            ((TrackRingValues *)(result + 1))->alpha = (f32 *)alpha;
        }
    }
}

/*
 * This unit's complete .data section, 0x80088910-0x80088950.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 gJointRingOrigins[][3] = { { 0.0f, -33.0f, 40.0f } };
f32 gJointRingTargets[][3] = { { 0.0f, -74.0f, 98.0f } };
s32 gJointRingJoints[] = { 15 };
f32 gJointRingDeltaScales[] = { 0.108f };
s16 gJointRingLifetimes[] = { 100 };
f32 gJointRingInitialSizes[] = { 8.11f };
f32 gJointRingGrowthRates[] = { 0.7f };
f32 gJointRingVelocityFactors[] = { 0.948f };
u8 gJointRingAlphaSteps[] = { 4 };
f32 gJointRingWidthRates[] = { 0.007f };
f32 gJointRingHeightRates[] = { 0.012f };
