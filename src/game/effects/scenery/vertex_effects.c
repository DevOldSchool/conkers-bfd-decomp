#include "types.h"
#include <PR/gbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/vertex_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_compact_display_resource_pairs.md
 */

typedef struct {
    f32 rotation[3];
    u8 unk_0C[4];
    s16 x;
    s16 y;
    s16 z;
    u16 vertexCount;
    u8 unk_18[8];
    Vtx *vertices[2];
    Vtx *baseVertices;
    f32 scale[3];
    u8 unk_38[0x37];
    u8 viewMask;
} VertexEffectObject;

void vertex_wave_heights_per_vertex(Vtx *, s32, f32 *, u8 *, f32 *, Vtx *);
void vertex_wave_heights(Vtx *, s32, f32 *, u8 *, Vtx *);
void vertex_wave_colours(Vtx *, s32, f32 *, u8 *, u8 *, Vtx *);
void vertex_wave_colours_per_vertex(Vtx *, s32, f32 *, u8 *, u8 *, f32 *, Vtx *);
void vertex_wave_normals_per_vertex(Vtx *, s32, f32 *, u8 *, u8 *, f32 *, Vtx *);
void matrix_transform_point(f32 (*)[4], f32, f32, f32, f32 *, f32 *, f32 *);
void placed_object_build_transform(f32 (*)[4], VertexEffectObject *);
void *memory_alloc(s32, s32, s32, s32);
f32 cosf(f32);
f32 sinf(f32);
f32 math_atan2(f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

/* Register a vertex effect on an object and precompute its per-vertex weights. */
void vertex_effect_create(u8 flags, u8 objectId, s16 x, s16 y, s16 z, f32 angle, u16 radius, f32 strength,
                          s8 phaseSpeed,
                   s8 phaseStep, u8 redBase, u8 redRange, u8 greenBase, u8 greenRange, u8 blueBase, u8 blueRange) {
    VertexEffect *effect;
    VertexEffectObject *object;
    s32 i;
    s32 shared;
    f32 scale;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 delta[3];
    VertexEffect *other;
    s32 distance;
    s32 weight;
    f32 length;
    f32 sine;
    f32 cosine;
    f32 rad;
    u8 value;

    effect = memory_alloc(sizeof(VertexEffect), 1, 0, 0);
    if (effect != NULL) {
        gVertexEffects[gVertexEffectCount++] = effect;
        object = placed_object_find_by_id(objectId);
        effect->objectId = objectId;
        effect->flags = flags;
        shared = 0;
        for (i = 0; i < gVertexEffectCount - 1; i++) {
            other = gVertexEffects[i];
            if (other->objectId == objectId) {
                shared = 1;
                break;
            }
        }
        effect->shared = shared;
        delta[0] = x - object->x;
        delta[1] = y - object->y;
        delta[2] = z - object->z;
        effect->x = delta[0];
        effect->y = delta[1];
        effect->z = delta[2];
        effect->radius = radius;
        effect->amplitude = strength;
        effect->phase = 0;
        effect->phaseSpeed = phaseSpeed;
        effect->phaseStep = phaseStep;
        if (radius != 0) {
            scale = 0.01f;
            length = radius * scale;
            effect->inverseRadiusSq = 1.0f / (length * length);
        } else {
            effect->inverseRadiusSq = 0.0f;
            scale = 0.01f;
        }
        if ((flags & 3) == 1) {
            effect->colorWave[0] = redBase;
            effect->colorWave[1] = redRange;
            effect->colorWave[2] = greenBase;
            effect->colorWave[3] = greenRange;
            effect->colorWave[4] = blueBase;
            effect->colorWave[5] = blueRange;
        }
        effect->vertexPhases = memory_alloc(object->vertexCount, 1, 0, 0);
        if ((flags & 3) == 2) {
            effect->vertexDirections = memory_alloc(object->vertexCount, 1, 0, 0);
        }
        if ((flags & 4) == 4) {
            effect->vertexAmplitudes = memory_alloc(object->vertexCount * 4, 1, 0, 0);
        }
        if ((flags & 0x10) == 0x10) {
            rad = -angle * 0.017453292f;
            cosine = sinf(rad);
            sine = cosf(rad);
            value = angle * 0.7111111f;
        }
        for (i = 0; i < object->vertexCount; i++) {
            if ((flags & 0x10) == 0) {
                dx = object->baseVertices[i].v.ob[0] - delta[0];
                dy = object->baseVertices[i].v.ob[1] - delta[1];
                dz = object->baseVertices[i].v.ob[2] - delta[2];
                dx *= dx;
                dy *= dy;
                dz *= dz;
                length = dx + dy + dz;
                if (length != 0.0f) {
                    length = sqrtf(length);
                }
                distance = length * scale;
                weight = distance;
            } else if ((flags & 0x10) == 0x10) {
                dx = object->baseVertices[i].v.ob[0] - delta[0];
                dz = object->baseVertices[i].v.ob[2] - delta[2];
                dz = -dx * cosine + dz * sine;
                distance = dz * scale;
                weight = distance;
                if (distance < 0) {
                    distance = -distance;
                }
            }
            effect->vertexPhases[i] = phaseStep * weight;
            if ((flags & 4) == 4) {
                distance = distance - radius * scale;
                if (distance >= 0) {
                    effect->vertexAmplitudes[i] = 0;
                } else {
                    effect->vertexAmplitudes[i] = effect->inverseRadiusSq * strength * (distance * distance);
                }
            }
            if ((flags & 3) == 2) {
                if ((flags & 0x10) == 0x10) {
                    effect->vertexDirections[i] = value;
                    continue;
                }
                length = math_atan2(dx, dz);
                effect->vertexDirections[i] = length * 40.743664f;
            }
        }
    }
}

/* Apply each active vertex effect, then refresh unshared object vertices from their transforms. */
void vertex_effects_update(void) {
    s32 i;
    s32 j;
    VertexEffect *effect;
    VertexEffectObject *object;
    f32 transform[4][4];
    f32 x;
    f32 y;
    f32 z;
    Vtx *source;

    for (i = 0; i < gVertexEffectCount; i++) {
        effect = gVertexEffects[i];
        object = placed_object_find_by_id(effect->objectId);
        if (!(object->viewMask & 0xF)) {
            continue;
        }
        if (effect->shared == 0) {
            source = object->baseVertices;
        } else {
            source = object->vertices[gFrameBufferIndex];
        }
        if ((effect->flags & 3) == 1) {
            if ((effect->flags & 4) == 4) {
                vertex_wave_colours_per_vertex(object->vertices[gFrameBufferIndex], object->vertexCount,
                                               &effect->inverseRadiusSq, effect->colorWave, effect->vertexPhases,
                                               effect->vertexAmplitudes, source);
            } else {
                vertex_wave_colours(object->vertices[gFrameBufferIndex], object->vertexCount,
                                    &effect->inverseRadiusSq, effect->colorWave, effect->vertexPhases, source);
            }
        } else if ((effect->flags & 3) == 0) {
            if ((effect->flags & 4) == 4) {
                vertex_wave_heights_per_vertex(object->vertices[gFrameBufferIndex], object->vertexCount,
                                               &effect->inverseRadiusSq, effect->vertexPhases,
                                               effect->vertexAmplitudes, source);
            } else {
                vertex_wave_heights(object->vertices[gFrameBufferIndex], object->vertexCount,
                                    &effect->inverseRadiusSq, effect->vertexPhases, source);
            }
        } else if ((effect->flags & 3) == 2) {
            if ((effect->flags & 4) == 4) {
                vertex_wave_normals_per_vertex(object->vertices[gFrameBufferIndex], object->vertexCount,
                                               &effect->inverseRadiusSq, effect->vertexDirections,
                                               effect->vertexPhases, effect->vertexAmplitudes, source);
            }
        }
    }
    for (i = 0; i < gVertexEffectCount; i++) {
        effect = gVertexEffects[i];
        object = placed_object_find_by_id(effect->objectId);
        if (object->viewMask & 0xF) {

            if (effect->shared == 0) {
                object = placed_object_find_by_id(effect->objectId);
                if (object->rotation[0] == 0.0f && object->rotation[1] == 0.0f && object->rotation[2] == 0.0f &&
                    object->scale[0] == 1.0f && object->scale[1] == 1.0f && object->scale[2] == 1.0f) {
                    for (j = 0; j < object->vertexCount; j++) {
                        object->vertices[gFrameBufferIndex][j].v.ob[0] = object->baseVertices[j].v.ob[0] + object->x;
                        object->vertices[gFrameBufferIndex][j].v.ob[1] = object->vertices[gFrameBufferIndex][j].v.ob[1] + object->y;
                        object->vertices[gFrameBufferIndex][j].v.ob[2] = object->baseVertices[j].v.ob[2] + object->z;
                    }
                } else {
                    placed_object_build_transform(transform, object);
                    for (j = 0; j < object->vertexCount; j++) {
                        matrix_transform_point(transform, object->baseVertices[j].v.ob[0],
                                      object->vertices[gFrameBufferIndex][j].v.ob[1], object->baseVertices[j].v.ob[2],
                                      &x, &y, &z);
                        object->vertices[gFrameBufferIndex][j].v.ob[0] = x;
                        object->vertices[gFrameBufferIndex][j].v.ob[1] = y;
                        object->vertices[gFrameBufferIndex][j].v.ob[2] = z;
                    }
                }
            }
        }
    }
}
