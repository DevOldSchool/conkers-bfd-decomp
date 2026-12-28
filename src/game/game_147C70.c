#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_147C70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

typedef struct {
    u8 *bytes;
    f32 *values;
    f32 *rates;
    f32 *scales;
    f32 field_10;
    f32 field_14;
    f32 field_18;
    u8 field_1C;
    u8 field_1D;
    u8 field_1E;
    s32 field_20;
    s32 field_24;
} Game147C70Output;

typedef struct Game147C70State {
    u8 pad0[0x16];
    u16 value_count;
    u8 pad18[8];
    Vtx_t *lists[2];
    Vtx_t *vertices;
    u8 pad2C[0x10];
    s32 packed3C;
    u8 pad40[0x33];
    u8 flags73;
    u8 pad74[0xC];
    Game147C70Output *output;
    s32 packed84;
} Game147C70State;

void func_1511A7C0(Game147C70State *arg0) {
    s32 offset;
    s32 index;
    Game147C70Output *output;

    output = arg0->output;
    output->field_1E = 1;
    output->field_10 = 0.0f;
    output->field_1C = 0;
    output->field_1D = 7;
    output->field_14 = 260.0f;
    output->field_18 = 100.0f;
    index = 0;
    offset = 0;
    if ((s32)arg0->value_count > 0) {
        do {
            index += 1;
            *(f32 *)((u8 *)output->values + offset) = 0.0f;
            offset += sizeof(f32);
        } while (index < (s32)arg0->value_count);
    }
}
void *memory_alloc(s32, s32, s32, s32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void placed_object_build_transform(void *, void *);
void placed_object_animate_texture(void *, void *, void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void placed_object_animate_deformed_texture(Game147C70State *placedObject) {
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
    u8 *bytes;
    f32 *values;
    f32 *rates;
    f32 *scales;
    Vtx_t *vertices;
    Game147C70Output *output;
    s32 offsetY;
    f32 radius;
    f32 dist;
    u8 angle;
    s32 lane;
    Vtx_t *list;
    f32 dx;
    f32 dz;

    vertices = placedObject->vertices;
    scale = placedObject->packed3C & 0xFF;
    if (placedObject->output == NULL) {
        placedObject->output = memory_alloc(0x28, 1, 0, 0);
        output = placedObject->output;
        output->bytes = bytes = memory_alloc(placedObject->value_count, 1, 0, 0);
        output->values = memory_alloc(placedObject->value_count * 4, 1, 0, 0);
        values = output->values;
        output->rates = rates = memory_alloc(placedObject->value_count * 4, 1, 0, 0);
        output->scales = scales = memory_alloc(placedObject->value_count * 4, 1, 0, 0);
        radius = (placedObject->packed3C >> 16) & 0xFFFF;
        if (radius == 0.0f) {
            inv = 1.0f;
        } else {
            inv = 1.0f / radius;
        }
        for (i = 0; i < placedObject->value_count; i++) {
            bytes[i] = random_u32() % 255;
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
        for (i = 0; i < placedObject->value_count; i++) {
            bytes[i] = random_u32();
            for (j = 0; j < placedObject->value_count; j++) {
                if (vertices[i].ob[0] == vertices[j].ob[0] && vertices[i].ob[1] == vertices[j].ob[1] && vertices[i].ob[2] == vertices[j].ob[2]) {
                    bytes[j] = bytes[i];
                }
            }
        }
        output->field_10 = 0.0f;
        output->field_1E = 0;
        for (i = 0; i < placedObject->value_count; i++) {
            values[i] = 0.0f;
        }
        output->field_20 = 0;
        output->field_24 = 0;
    }
    bytes = placedObject->output->bytes;
    values = placedObject->output->values;
    rates = placedObject->output->rates;
    output = placedObject->output;
    scales = placedObject->output->scales;
    if ((placedObject->flags73 & 3) == 3) {
        func_1511A7C0(placedObject);
        placedObject->flags73 &= ~3;
    }
    if (output->field_1E != 0) {
        old = output->field_1C;
        output->field_1C += output->field_1D * gFrameTicks;
        if (output->field_14 < output->field_18) {
            factor = 0.5f;
        } else {
            factor = 0.8f;
        }
        if (output->field_1C < old || (output->field_1C >= 0x81 && old < 0x81)) {
            output->field_14 *= factor;
        }
        output->field_10 = math_sin_byte(output->field_1C);
        output->field_10 = output->field_14 * output->field_10;
        if (output->field_14 <= 3.0f) {
            output->field_10 = 0.0f;
            output->field_1E = 0;
        }
        for (i = 0; i < placedObject->value_count; i++) {
            f32 delta = output->field_10 - values[i];

            values[i] += delta * rates[i];
        }
    }
    placed_object_build_transform(matrix, placedObject);
    list = placedObject->lists[gFrameBufferIndex];
    shift[0] = placedObject->packed84 & 0xFF;
    shift[1] = (placedObject->packed84 >> 8) & 0xFF;
    shift[2] = (placedObject->packed84 >> 16) & 0xFF;
    shift[3] = (placedObject->packed84 >> 24) & 0xFF;
    offsetY = 0;
    for (i = 0; i < placedObject->value_count; i++, list++, vertices++) {
        if (!(list->flag & 0x4000)) {
            lane = bytes[i] & 3;
            angle = bytes[i] + shift[lane];
            if (bytes[i] & 0x80) {
                angle = -angle;
            }
            offsetX = math_sin_byte(angle) * scale;
            offsetZ = math_cos_byte(angle) * scale;
            if (output->field_1E != 0) {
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
    placedObject->packed84 = shift[0] | (shift[1] << 8) | (shift[2] << 16) | (shift[3] << 24);
    placed_object_animate_texture(placedObject, &output->field_20, &output->field_24);
}
