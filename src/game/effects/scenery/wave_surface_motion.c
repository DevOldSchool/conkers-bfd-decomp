#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/wave_surface_motion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 */

s32 wave_surface_actor_push(Actor *, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void wave_surface_update(void) {
    s32 bank;
    s32 sample;
    s32 actorIndex;
    s32 contribution;
    s32 lastActor;
    s32 moving;
    s32 pass;
    s32 left;
    s32 right;
    s32 contributions[39];
    f32 force;
    f32 damping;

    for (bank = 0; bank < (u8)gWaveSurfaceBankCount; bank++) {
        lastActor = 0;
        moving = 0;
        force = gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].force;
        damping = gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].damping;
        for (sample = 1; sample < 39; sample++) {
            contributions[sample] = 0;
            for (actorIndex = 0; actorIndex < 4; actorIndex++) {
                if (gActors[actorIndex].interaction_state != 0) {
                    contribution = wave_surface_actor_push(&gActors[actorIndex], sample, bank);
                    if (gActors[actorIndex].animationId.uh == 75) {
                        contribution *= 2;
                    }
                    contributions[sample] += contribution;
                    if (contribution != 0) {
                        lastActor = actorIndex + 1;
                    }
                }
            }
        }
        for (pass = 0; pass < 3; pass++) {
            for (sample = 1; sample < 39; sample++) {
                left = (s32)(gWaveSurfaceSamples[bank][sample - 1].height -
                             gWaveSurfaceSamples[bank][sample].height);
                right = (s32)(gWaveSurfaceSamples[bank][sample + 1].height -
                              gWaveSurfaceSamples[bank][sample].height);
                gWaveSurfaceSamples[bank][sample].acceleration = (f32)(left + right) + force;
                gWaveSurfaceSamples[bank][sample].acceleration += (f32)contributions[sample];
                gWaveSurfaceSamples[bank][sample].velocity += gWaveSurfaceSamples[bank][sample].acceleration;
                gWaveSurfaceSamples[bank][sample].velocity *= damping;
                if (fabsf(gWaveSurfaceSamples[bank][sample].velocity) < 1.0f) {
                    gWaveSurfaceSamples[bank][sample].velocity = 0.0f;
                }
            }
            for (sample = 1; sample < 39; sample++) {
                gWaveSurfaceSamples[bank][sample].height += gWaveSurfaceSamples[bank][sample].velocity;
                if (lastActor != 0 && gWaveSurfaceSamples[bank][sample].velocity < -30.0f) {
                    moving = 1;
                }
            }
            if (lastActor == 0) {
                gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].timer = 0;
            }
            if (moving != 0 && gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].timer == 0) {
                gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].timer = (random_u32() & 0x3F) + 180;
                if (gWaveSurfacePresetIndices[bank] == 2 || gWaveSurfacePresetIndices[bank] == 3) {
                    sound_play((random_u32() & 8) + 0x507, 0x5DC0U, 0, 0, 0,
                                  gActors[lastActor - 1].x_position, gActors[lastActor - 1].y_position, gActors[lastActor - 1].z_position, 300, 800);
                } else {
                    sound_play(15, 0x5DC0U, 0, 0, 0,
                                  gActors[lastActor - 1].x_position, gActors[lastActor - 1].y_position, gActors[lastActor - 1].z_position, 300, 800);
                }
            } else if (moving == 0) {
                if (gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].timer != 0) {
                    if (gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].timer != 0) {
                        gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].timer -= gFrameTicks;
                    }
                }
            }
        }
    }
}
void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 wave_surface_sample_position(s32, s32);

void wave_surface_update_vertices(PlacedObject *water) {
    s32 bank, i, sample, next;
    f32 weighted[2];
    f32 position, fraction;
    f32 matrix[16];
    f32 x, y, z;
    s32 height;
    Vtx *vertices;

    bank = water->settings.w;
    vertices = water->vertices[gFrameBufferIndex];
    matrix_rotate(matrix, 0.0f, -gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].yaw, 0.0f);
    for (i = 0; i < gPlacedObjects[gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].placement].vertexCount; i++) {
        position = wave_surface_sample_position(water->sourceVertices[i].v.ob[2], bank);
        sample = position;
        next = sample + 1;
        if (next >= 40) {
            next = 39;
        }
        fraction = position - sample;
        weighted[0] = gWaveSurfaceSamples[bank][sample].height * (1.0f - fraction);
        weighted[1] = gWaveSurfaceSamples[bank][next].height * fraction;
        height = weighted[0] + weighted[1];
        height >>= 4;
        matrix_transform_point(matrix, water->sourceVertices[i].v.ob[0], water->sourceVertices[i].v.ob[1] + height,
                      water->sourceVertices[i].v.ob[2], &x, &y, &z);
        vertices[i].v.ob[0] = water->x + x;
        vertices[i].v.ob[1] = water->y + y;
        vertices[i].v.ob[2] = water->z + z;
    }
}

f32 wave_surface_sample_position(s32 localZ, s32 bank) {
    f32 position;

    position = gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].scale * (f32)(localZ * 0x28);
    if (position < 0.0f) {
        position = 0.0f;
    } else if (position > 39.0f) {
        position = 39.0f;
    }
    return position;
}
void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

s32 wave_surface_actor_push(Actor *actor, s32 sampleIndex, s32 bank) {
    f32 deltaX;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0xa8 that no instruction touches; without this local the frame is 0xa8 not 0xb0 (score 163)
    f32 position;
    f32 deltaZ;
    f32 localX;
    f32 localY;
    f32 localZ;
    f32 originX;
    f32 originY;
    f32 originZ;
    f32 matrix[4][4];
    s32 index;
    s32 sample;
    s32 contribution;

    if (actor->heightAboveGround > 3.0f) {
        return 0;
    }
    index = gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].placement;
    originX = gPlacedObjects[index].x;
    originY = gPlacedObjects[index].y;
    originZ = gPlacedObjects[index].z;
    if (actor->y_position < gWaveSurfaceSamples[bank][sampleIndex].height * 0.0625f + originY - 300.0f ||
        gWaveSurfaceSamples[bank][sampleIndex].height * 0.0625f + originY + 300.0f < actor->y_position) {
        return 0;
    }
    deltaX = actor->x_position - originX;
    deltaZ = actor->z_position - originZ;
    matrix_rotate(matrix, 0.0f, gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].yaw, 0.0f);
    matrix_transform_point(matrix, deltaX, 0.0f, deltaZ, &localX, &localY, &localZ);
    if (localZ > 0.0f || localZ < gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].minZ || localX < 0.0f ||
        gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].maxX < localX) {
        return 0;
    }
    position = wave_surface_sample_position(localZ, bank);
    sample = position;
    contribution = gWaveSurfacePresets[gWaveSurfacePresetIndices[bank]].push;
    if (sampleIndex == sample) {
        return contribution;
    }
    if (sample == sampleIndex - 1 || sample == sampleIndex + 1) {
        return contribution * 4 / 7;
    }
    return 0;
}

/*
 * This unit's complete .data section, 0x8008D050-0x8008D0B0: four presets.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 * wave_surface_banks reads the presets and keeps its extern.
 */
WaveSurfacePreset gWaveSurfacePresets[] = {
    { -5.0f, 0.92f, -0.0014880953f, -672, 209, 29, 0, 3136, -50, 0 },
    { -5.0f, 0.92f, -0.0014880953f, -672, 209, 118, 1, 3136, -50, 0 },
    { -23.7f, 0.97f, -0.0004222973f, -2368, 375, 270, 0, 0, -64, 0 },
    { -23.7f, 0.97f, -0.0004222973f, -2368, 375, 270, 1, 0, -64, 0 },
};
