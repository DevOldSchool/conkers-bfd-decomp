#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/swinging_lamp.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_sorted_record_object_groups.md
 */

/* What follows the vertices of the lamp: it swings about two axes. */
typedef struct {
    f32 angleX, angleZ;     // degrees
    f32 phaseX, phaseZ;     // radians
    f32 height;             // y of the fixed end
    s32 track;              // index into gCutsceneTrackStates[0] whose y is the height, 999 for none
    u8 sceneIndex;
    u8 unk_19[3];
    s32 timer;              // in 1/60 s: the track is let go when it runs out
    u8 lit;
    u8 unk_21[3];
} SwingingLampState;

typedef struct {
    SwingingLampState parameters;
    MeshEffectParams descriptor;
} SwingingLampSpawn;

typedef struct {
    MeshEffect *owner;
    LightSettings settings;
} SwingingLampLight;

void *mesh_effect_create(MeshEffectParams *, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

void swinging_lamp_create(PointLight *pointLight) {
    MeshEffect *saved;
    SwingingLampSpawn first;
    SwingingLampLight light;

    first.parameters.height = 226.0f;
    first.parameters.track = 999;
    first.parameters.sceneIndex = 0xFF;
    first.parameters.timer = -1;
    first.parameters.lit = 1;
    first.descriptor.renderCallback = 1;
    first.descriptor.timer = 300;
    first.descriptor.unk_30 = 9;
    first.parameters.angleX = 0.0f;
    first.parameters.angleZ = 0.0f;
    first.parameters.phaseX = 0.0f;
    first.parameters.phaseZ = 0.0f;
    first.descriptor.flags = 0;
    first.descriptor.updateCallback = 0;
    first.descriptor.unk_34 = 427;
    first.descriptor.unk_08 = 1;
    first.descriptor.unk_0C = 0x220205;
    first.descriptor.unk_10 = 0x40600;
    first.descriptor.unk_24 = 0;
    first.descriptor.unk_25 = 0;
    first.descriptor.unk_14 = 1;
    first.descriptor.unk_18 = 0x36;
    first.descriptor.unk_1C = 0x80;
    first.descriptor.unk_20 = 0x20;
    first.descriptor.kind = 1;
    saved = mesh_effect_create(&first.descriptor, 1, 0x24, 0xFF, 1);
    if (saved != 0) {
        memcpy((u8 *)(saved + 1) + saved->verticesSize,
                      &first.parameters, 0x24);
        {
            LightEffect *lamp;

            light.owner = saved;
            light.settings.flags = 2;
            light.settings.updateCallback = 8;
            light.settings.timer = 300;
            light.settings.callbackSet = 0x13;
            lamp = light_effect_create_with_light(&light.settings, pointLight, 4, 0xFF, 1);
            if (lamp != 0) {
                memcpy(lamp + 1, &light.owner, 4);
            }
        }
    }
    {
        MeshEffect *object;
        SwingingLampSpawn second;

        second.parameters.height = 226.0f;
        second.parameters.track = 999;
        second.parameters.sceneIndex = 0xFF;
        second.parameters.timer = -1;
        second.parameters.lit = 1;
        second.descriptor.updateCallback = 1;
        second.descriptor.renderCallback = 4;
        second.descriptor.timer = 300;
        second.descriptor.unk_30 = 9;
        second.parameters.angleX = 0.0f;
        second.parameters.angleZ = 0.0f;
        second.parameters.phaseX = 0.0f;
        second.parameters.phaseZ = 0.0f;
        second.descriptor.flags = 0;
        second.descriptor.unk_34 = 428;
        second.descriptor.unk_08 = 1;
        second.descriptor.unk_0C = 0x220205;
        second.descriptor.unk_10 = 0x40600;
        second.descriptor.unk_24 = 0;
        second.descriptor.unk_25 = 0;
        second.descriptor.unk_14 = 1;
        second.descriptor.unk_18 = 0x36;
        second.descriptor.unk_1C = 0x80;
        second.descriptor.unk_20 = 0x20;
        second.descriptor.kind = 1;
        object = mesh_effect_create(&second.descriptor, 1, 0x24, 0xFF, 1);
        if (object != 0) {
            memcpy((u8 *)(object + 1) + object->verticesSize,
                          &second.parameters, 0x24);
        }
    }
}

/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
void swinging_lamp_tick_track(MeshEffect *);
void swinging_lamp_update_height(MeshEffect *);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 swinging_lamp_update_mesh(MeshEffect *mesh) {
    SwingingLampState *state;

    state = (SwingingLampState *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    state->phaseX = state->phaseX + (0.0857f * gFrameTimeStep);
    state->phaseZ += 0.0783f * gFrameTimeStep;
    state->phaseX = math_wrap_two_pi(state->phaseX);
    state->phaseZ = math_wrap_two_pi(state->phaseZ);
    state->angleX = sinf(state->phaseX) * 7.1050005f;
    state->angleZ = sinf(state->phaseZ) * 7.1050005f;
    swinging_lamp_tick_track(mesh);
    swinging_lamp_update_height(mesh);
    return 1;
}

void swinging_lamp_tick_track(MeshEffect *mesh) {
    SwingingLampState *state;

    state = (SwingingLampState *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    if (state->track != 0x3E7) {
        state->timer -= gFrameTicks;
        if (state->timer < 0) {
            state->track = 0x3E7;
        }
    }
}

void swinging_lamp_update_height(MeshEffect *mesh) {
    s32 track;
    SwingingLampState *state;

    state = (SwingingLampState *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    track = state->track;
    if (track == 0x3E7) {
        state->height = 226.0f;
    } else if (gCutsceneState[0] == 1) {
        GameTrackState *entry = &gCutsceneTrackStates[0][track];

        state->height = entry->y;
    } else {
        state->height = 226.0f;
    }
}
/* Call context: sinf: unique active project prototype */

s32 swinging_lamp_update_lit_mesh(MeshEffect *mesh) {
    SwingingLampState *state;

    state = (SwingingLampState *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    state->phaseX = state->phaseX + (0.0857f * gFrameTimeStep);
    state->phaseZ = state->phaseZ + (0.0783f * gFrameTimeStep);
    state->phaseX = math_wrap_two_pi(state->phaseX);
    state->phaseZ = math_wrap_two_pi(state->phaseZ);
    state->angleX = sinf(state->phaseX) * 7.1050005f;
    state->angleZ = sinf(state->phaseZ) * 7.1050005f;
    swinging_lamp_tick_track(mesh);
    swinging_lamp_update_height(mesh);
    if (state->lit != 0) {
        mesh->params.renderCallback = 4;
    } else {
        mesh->params.renderCallback = 2;
    }
    return 1;
}
typedef struct Game135D00MatrixWork {
    f32 values[12];
    s32 pad_30;
    f32 saved;
    s32 pad_38;
    s32 pad_3C;
} Game135D00MatrixWork;

void matrix_rotate(f32 *, f32, f32, f32);
void matrix_to_fixed(void *, s32);

s32 swinging_lamp_build_matrix(MeshEffect *mesh, s32 viewport) {
    f32 matrix[16];
    SwingingLampState *source;

    source = (SwingingLampState *)((s32)mesh + mesh->verticesSize + sizeof(MeshEffect));
    matrix_rotate(matrix, source->angleX, 0.0f,
                  source->angleZ);
    matrix[13] = source->height;
    matrix[0] *= 0.157f;
    matrix[1] *= 0.157f;
    matrix[2] *= 0.157f;
    matrix[4] *= 0.157f;
    matrix[5] *= 0.157f;
    matrix[6] *= 0.157f;
    matrix[8] *= 0.157f;
    matrix[9] *= 0.157f;
    matrix[10] *= 0.157f;
    matrix_to_fixed(matrix, (s32)mesh->matrices[gFrameBufferIndex]);
    return 1;
}

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

s32 swinging_lamp_update_light(LightEffect *light) {
    MeshEffect *base;
    SwingingLampState *state;
    f32 scale;
    Vec3f point;
    f32 matrix[16];

    base = *(MeshEffect **)(light + 1);
    state = (SwingingLampState *)((u8 *)base + base->verticesSize + sizeof(MeshEffect));
    matrix_rotate(matrix, state->angleX, 0.0f, state->angleZ);
    matrix[13] = state->height;
    scale = 0.157f;
    matrix[0] *= scale;
    matrix[1] *= scale;
    matrix[2] *= scale;
    matrix[4] *= scale;
    matrix[5] *= scale;
    matrix[6] *= scale;
    matrix[8] *= scale;
    matrix[9] *= scale;
    matrix[10] *= scale;
    matrix_transform_point(matrix, 0.0f, -1108.0f, 0.0f, &point.x, &point.y, &point.z);
    {
        f32 difference = point.y - state->height;
        f32 height = state->height;
        s32 hit;
        Vec3f output;

        hit = collision_cast_ray(0.0f, height, 0.0f, point.x, difference, point.z, NULL, NULL,
                            &output.x, &output.y, &output.z, NULL, NULL, NULL, 0.0f);
        if (hit == 0) {
            output = point;
        }
        light->light->position[0] = (s32)output.x;
        light->light->position[1] = (s32)output.y;
        light->light->position[2] = (s32)output.z;
    }
    if (state->lit != 0) {
        light->light->disabled = 0;
    } else {
        light->light->disabled = 1;
    }
    return 1;
}
typedef struct SwingingLampEventTypes {
    s32 mesh;
    s32 alternateMesh;
} SwingingLampEventTypes;

typedef struct SwingingLampTrackMessage {
    s32 track;
    s32 time;
    u8 sceneIndex;
} SwingingLampTrackMessage;

/* This unit's complete .data section, two dispatch descriptors at
 * 0x80088C50-0x80088C60.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
SwingingLampEventTypes gSwingingLampTrackEventTypes = { 0x38, 0x54 };
SwingingLampEventTypes gSwingingLampToggleEventTypes = { 0x38, 0x54 };
void effect_send_event(SwingingLampEventTypes *, s32, SwingingLampTrackMessage *, u8);

void swinging_lamp_send_track(s32 track, s32 time, u8 sceneIndex) {
    SwingingLampTrackMessage message;
    SwingingLampEventTypes descriptor;

    descriptor = gSwingingLampTrackEventTypes;
    message.track = track;
    message.time = time;
    message.sceneIndex = sceneIndex;
    effect_send_event(&descriptor, 2, &message, 0x1D);
}
void swinging_lamp_mesh_event(MeshEffect *mesh, void *data, u8 kind) {
    SwingingLampState *state;

    state = (SwingingLampState *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    switch (kind) {
    case 29: {
        SwingingLampTrackMessage *message = data;

        state->track = message->track;
        state->sceneIndex = message->sceneIndex;
        state->timer = message->time;
    }
        break;
    case 30:
        if (state->lit != 0) {
            state->lit = 0;
        } else {
            state->lit = 1;
        }
        break;
    }
}

void swinging_lamp_send_toggle(void) {
    SwingingLampEventTypes types;

    types = gSwingingLampToggleEventTypes;
    effect_send_event(&types, 2, 0, 0x1E);
}
typedef struct SwingingLampVertex {
    s16 x, y, z, flag;
    s16 s, t;
    u8 color[4];
} SwingingLampVertex;

Vec3f *camera_get_position(s32);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf)
#pragma intrinsic(fabsf)

s32 swinging_lamp_project_texture(MeshEffect *mesh, s16 viewport) {
    f32 matrix[16];
    f32 horizontalX, horizontalZ;
    f32 cameraX;
    s32 index;
    SwingingLampState *state;
    Vec3f *camera;
    SwingingLampVertex *vertex;
    f32 x;
    f32 y;
    f32 z;
    Vec3f output;

    state = (SwingingLampState *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    matrix_rotate(matrix, state->angleX, 0.0f, state->angleZ);
    matrix[13] = state->height;
    matrix[0] *= 0.157f;
    matrix[1] *= 0.157f;
    matrix[2] *= 0.157f;
    matrix[4] *= 0.157f;
    matrix[5] *= 0.157f;
    matrix[6] *= 0.157f;
    matrix[8] *= 0.157f;
    matrix[9] *= 0.157f;
    matrix[10] *= 0.157f;
    matrix_to_fixed(matrix, (s32)mesh->matrices[gFrameBufferIndex]);
    camera = camera_get_position(viewport);
    cameraX = camera->x;
    if (0.0001f < fabsf(cameraX) || 0.0001f < fabsf(camera->y)) {
        f32 cameraZ = camera->z;
        f32 inverse = 1.0f / sqrtf(cameraX * cameraX + cameraZ * cameraZ);

        horizontalX = cameraZ * inverse;
        horizontalZ = -cameraX * inverse;
    } else {
        horizontalX = 1.0f;
        horizontalZ = 0.0f;
    }
    for (index = 0; index != 16; index++) {
        f32 textureS, textureT;

        vertex = (SwingingLampVertex *)mesh->vertices[gFrameBufferIndex][viewport] + index;
        x = vertex->x;
        y = vertex->y;
        z = vertex->z;
        matrix_transform_point(matrix, x, y, z, &output.x, &output.y, &output.z);
        textureT = output.y * 0.358f + 81.0f;
        textureS = (output.x * horizontalX + output.z * horizontalZ) * 0.21300001f + 26.0f;
        vertex->s = textureS * 32.0f;
        vertex->t = textureT * 32.0f;
    }
    return 1;
}
