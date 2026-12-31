#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_texture_deformation.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

typedef struct {
    u8 *initialPhases;
    f32 *values;
    f32 *rates;
    f32 *scales;
    f32 targetDisplacement;
    f32 amplitude;
    f32 dampingThreshold;
    u8 phase;
    u8 phaseStep;
    u8 active;
    s32 commandIndices;
    s32 frameState;
} TextureDeformation;

typedef struct DeformedTextureObject {
    u8 unk_0[0x16];
    u16 vertexCount;
    u8 unk_18[8];
    Vtx_t *lists[2];
    Vtx_t *vertices;
    u8 unk_2C[0x10];
    s32 radiusAndScale;
    u8 unk_40[0x33];
    u8 state;
    u8 unk_74[0xC];
    TextureDeformation *output;
    s32 lanePhases;
} DeformedTextureObject;

void placed_object_restart_deformation(DeformedTextureObject *placedObject) {
    s32 offset;
    s32 index;
    TextureDeformation *output;

    output = placedObject->output;
    output->active = 1;
    output->targetDisplacement = 0.0f;
    output->phase = 0;
    output->phaseStep = 7;
    output->amplitude = 260.0f;
    output->dampingThreshold = 100.0f;
    index = 0;
    offset = 0;
    if ((s32)placedObject->vertexCount > 0) {
        do {
            index += 1;
            *(f32 *)((u8 *)output->values + offset) = 0.0f;
            offset += sizeof(f32);
        } while (index < (s32)placedObject->vertexCount);
    }
}
void *memory_alloc(s32, s32, s32, s32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placed_object_build_transform(void *, void *);
void placed_object_animate_texture(void *, void *, void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void placed_object_animate_deformed_texture(DeformedTextureObject *placedObject) {
    s32 i;
    s32 j;
    f32 matrix[16];
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 inv;
    f32 factor;
    f32 offsetX;
    f32 offsetZ;
    s32 old;
    u8 shift[4];
    u8 *initialPhases;
    f32 *values;
    f32 *rates;
    f32 *scales;
    Vtx_t *vertices;
    TextureDeformation *output;
    s32 offsetY;
    f32 radius;
    f32 dist;
    u8 angle;
    s32 lane;
    Vtx_t *list;
    f32 dx;
    f32 dz;

    vertices = placedObject->vertices;
    scale = placedObject->radiusAndScale & 0xFF;
    if (placedObject->output == NULL) {
        placedObject->output = memory_alloc(0x28, 1, 0, 0);
        output = placedObject->output;
        output->initialPhases = initialPhases = memory_alloc(placedObject->vertexCount, 1, 0, 0);
        output->values = memory_alloc(placedObject->vertexCount * 4, 1, 0, 0);
        values = output->values;
        output->rates = rates = memory_alloc(placedObject->vertexCount * 4, 1, 0, 0);
        output->scales = scales = memory_alloc(placedObject->vertexCount * 4, 1, 0, 0);
        radius = (placedObject->radiusAndScale >> 16) & 0xFFFF;
        if (radius == 0.0f) {
            inv = 1.0f;
        } else {
            inv = 1.0f / radius;
        }
        for (i = 0; i < placedObject->vertexCount; i++) {
            initialPhases[i] = random_u32() % 255;
            dx = vertices[i].ob[0];
            dz = vertices[i].ob[2];
            dx *= dx;
            dz *= dz;
            dist = sqrtf(dx + dz);
            scales[i] = (radius - dist) * inv;
            rates[i] = (radius - dist * 1.2f) * inv;
            if (rates[i] < 0.0f) {
                rates[i] = 0.0f;
            }
        }
        for (i = 0; i < placedObject->vertexCount; i++) {
            initialPhases[i] = random_u32();
            for (j = 0; j < placedObject->vertexCount; j++) {
                if (vertices[i].ob[0] == vertices[j].ob[0] && vertices[i].ob[1] == vertices[j].ob[1] && vertices[i].ob[2] == vertices[j].ob[2]) {
                    initialPhases[j] = initialPhases[i];
                }
            }
        }
        output->targetDisplacement = 0.0f;
        output->active = 0;
        for (i = 0; i < placedObject->vertexCount; i++) {
            values[i] = 0.0f;
        }
        output->commandIndices = 0;
        output->frameState = 0;
    }
    initialPhases = placedObject->output->initialPhases;
    values = placedObject->output->values;
    rates = placedObject->output->rates;
    output = placedObject->output;
    scales = placedObject->output->scales;
    if ((placedObject->state & 3) == 3) {
        placed_object_restart_deformation(placedObject);
        placedObject->state &= ~3;
    }
    if (output->active != 0) {
        old = output->phase;
        output->phase += output->phaseStep * gFrameTicks;
        if (output->amplitude < output->dampingThreshold) {
            factor = 0.5f;
        } else {
            factor = 0.8f;
        }
        if (output->phase < old || (output->phase >= 0x81 && old < 0x81)) {
            output->amplitude *= factor;
        }
        output->targetDisplacement = math_sin_byte(output->phase);
        output->targetDisplacement = output->amplitude * output->targetDisplacement;
        if (output->amplitude <= 3.0f) {
            output->targetDisplacement = 0.0f;
            output->active = 0;
        }
        for (i = 0; i < placedObject->vertexCount; i++) {
            f32 delta = output->targetDisplacement - values[i];

            values[i] += delta * rates[i];
        }
    }
    placed_object_build_transform(matrix, placedObject);
    list = placedObject->lists[gFrameBufferIndex];
    shift[0] = placedObject->lanePhases & 0xFF;
    shift[1] = (placedObject->lanePhases >> 8) & 0xFF;
    shift[2] = (placedObject->lanePhases >> 16) & 0xFF;
    shift[3] = (placedObject->lanePhases >> 24) & 0xFF;
    offsetY = 0;
    for (i = 0; i < placedObject->vertexCount; i++, list++, vertices++) {
        if (!(list->flag & 0x4000)) {
            lane = initialPhases[i] & 3;
            angle = initialPhases[i] + shift[lane];
            if (initialPhases[i] & 0x80) {
                angle = -angle;
            }
            offsetX = math_sin_byte(angle) * scale;
            offsetZ = math_cos_byte(angle) * scale;
            if (output->active != 0) {
                offsetY = values[i] * scales[i];
            }
            matrix_transform_point(matrix, vertices->ob[0] + offsetX, vertices->ob[1] + offsetY, vertices->ob[2] + offsetZ, &x, &y, &z);
        } else {
            matrix_transform_point(matrix, vertices->ob[0], vertices->ob[1], vertices->ob[2], &x, &y, &z);
        }
        list->ob[0] = x;
        list->ob[1] = y;
        list->ob[2] = z;
    }
    shift[0] += 1;
    shift[1] += 2;
    shift[2] += 3;
    shift[3] += 4;
    placedObject->lanePhases = shift[0] | (shift[1] << 8) | (shift[2] << 16) | (shift[3] << 24);
    placed_object_animate_texture(placedObject, &output->commandIndices, &output->frameState);
}
