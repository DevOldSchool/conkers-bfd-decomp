#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_135D00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_sorted_record_object_groups.md
 */

/* What follows the vertices of the lamp: it swings about two axes. */
typedef struct {
    f32 angleX, angleZ;     // degrees
    f32 phaseX, phaseZ;     // radians
    f32 height;             // y of the fixed end
    s32 track;              // index into gCutsceneTrackStates[0] whose y is the height, 999 for none
    u8 unk_18;
    u8 pad19[3];
    s32 timer;              // in 1/60 s: the track is let go when it runs out
    u8 lit;
    u8 pad21[3];
} Game135D00Parameters;

typedef struct {
    Game135D00Parameters parameters;
    MeshEffectParams descriptor;
} Game135D00SpawnWork;

typedef struct {
    MeshEffect *owner;
    LightSettings settings;
} Game135D00LightWork;

void *mesh_effect_create(MeshEffectParams *, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

void swinging_lamp_create(PointLight *arg0) {
    MeshEffect *saved;
    Game135D00SpawnWork first;
    Game135D00LightWork light;

    first.parameters.height = 226.0f;
    first.parameters.track = 999;
    first.parameters.unk_18 = 0xFF;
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
            lamp = light_effect_create_with_light(&light.settings, arg0, 4, 0xFF, 1);
            if (lamp != 0) {
                memcpy(lamp + 1, &light.owner, 4);
            }
        }
    }
    {
        MeshEffect *object;
        Game135D00SpawnWork second;

        second.parameters.height = 226.0f;
        second.parameters.track = 999;
        second.parameters.unk_18 = 0xFF;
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
void func_15108B80(MeshEffect *);
void func_15108BC0(MeshEffect *);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_15108AB4(MeshEffect *arg0) {
    Game135D00Parameters *temp_s0;

    temp_s0 = (Game135D00Parameters *)((u8 *)arg0 + arg0->verticesSize + sizeof(MeshEffect));
    temp_s0->phaseX = temp_s0->phaseX + (0.0857f * gFrameTimeStep);
    temp_s0->phaseZ += 0.0783f * gFrameTimeStep;
    temp_s0->phaseX = math_wrap_two_pi(temp_s0->phaseX);
    temp_s0->phaseZ = math_wrap_two_pi(temp_s0->phaseZ);
    temp_s0->angleX = sinf(temp_s0->phaseX) * 7.1050005f;
    temp_s0->angleZ = sinf(temp_s0->phaseZ) * 7.1050005f;
    func_15108B80(arg0);
    func_15108BC0(arg0);
    return 1;
}

void func_15108B80(MeshEffect *arg0) {
    Game135D00Parameters *temp_v0;

    temp_v0 = (Game135D00Parameters *)((u8 *)arg0 + arg0->verticesSize + sizeof(MeshEffect));
    if (temp_v0->track != 0x3E7) {
        temp_v0->timer -= gFrameTicks;
        if (temp_v0->timer < 0) {
            temp_v0->track = 0x3E7;
        }
    }
}

void func_15108BC0(MeshEffect *arg0) {
    s32 track;
    Game135D00Parameters *temp_v0;

    temp_v0 = (Game135D00Parameters *)((u8 *)arg0 + arg0->verticesSize + sizeof(MeshEffect));
    track = temp_v0->track;
    if (track == 0x3E7) {
        temp_v0->height = 226.0f;
    } else if (gCutsceneState[0] == 1) {
        GameTrackState *entry = &gCutsceneTrackStates[0][track];

        temp_v0->height = entry->y;
    } else {
        temp_v0->height = 226.0f;
    }
}
/* Call context: sinf: unique active project prototype */

s32 func_15108C38(MeshEffect *arg0) {
    Game135D00Parameters *temp_s0;

    temp_s0 = (Game135D00Parameters *)((u8 *)arg0 + arg0->verticesSize + sizeof(MeshEffect));
    temp_s0->phaseX = temp_s0->phaseX + (0.0857f * gFrameTimeStep);
    temp_s0->phaseZ = temp_s0->phaseZ + (0.0783f * gFrameTimeStep);
    temp_s0->phaseX = math_wrap_two_pi(temp_s0->phaseX);
    temp_s0->phaseZ = math_wrap_two_pi(temp_s0->phaseZ);
    temp_s0->angleX = sinf(temp_s0->phaseX) * 7.1050005f;
    temp_s0->angleZ = sinf(temp_s0->phaseZ) * 7.1050005f;
    func_15108B80(arg0);
    func_15108BC0(arg0);
    if (temp_s0->lit != 0) {
        arg0->params.renderCallback = 4;
    } else {
        arg0->params.renderCallback = 2;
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

s32 func_15108D24(MeshEffect *arg0, s32 arg1) {
    f32 matrix[16];
    Game135D00Parameters *source;

    source = (Game135D00Parameters *)((s32)arg0 + arg0->verticesSize + sizeof(MeshEffect));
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
    matrix_to_fixed(matrix, (s32)arg0->matrices[gFrameBufferIndex]);
    return 1;
}

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

s32 swinging_lamp_update_light(LightEffect *arg0) {
    MeshEffect *base;
    Game135D00Parameters *state;
    f32 scale;
    Vec3f point;
    f32 matrix[16];

    base = *(MeshEffect **)(arg0 + 1);
    state = (Game135D00Parameters *)((u8 *)base + base->verticesSize + sizeof(MeshEffect));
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
        arg0->light->position[0] = (s32)output.x;
        arg0->light->position[1] = (s32)output.y;
        arg0->light->position[2] = (s32)output.z;
    }
    if (state->lit != 0) {
        arg0->light->disabled = 0;
    } else {
        arg0->light->disabled = 1;
    }
    return 1;
}
typedef struct Game135D00DispatchDescriptor {
    s32 field0;
    s32 field4;
} Game135D00DispatchDescriptor;

typedef struct Game135D00DispatchMessage {
    s32 track;
    s32 time;
    u8 unk_08;
} Game135D00DispatchMessage;

/* This unit's complete .data section, two dispatch descriptors at
 * 0x80088C50-0x80088C60.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game135D00DispatchDescriptor D_80088C50 = { 0x38, 0x54 };
Game135D00DispatchDescriptor D_80088C58 = { 0x38, 0x54 };
void effect_send_event(Game135D00DispatchDescriptor *, s32, Game135D00DispatchMessage *, u8);

void func_15108FFC(s32 track, s32 time, u8 arg2) {
    Game135D00DispatchMessage message;
    Game135D00DispatchDescriptor descriptor;

    descriptor = D_80088C50;
    message.track = track;
    message.time = time;
    message.unk_08 = arg2;
    effect_send_event(&descriptor, 2, &message, 0x1D);
}
void func_15109064(MeshEffect *arg0, void *arg1, u8 arg2) {
    Game135D00Parameters *temp_v0;

    temp_v0 = (Game135D00Parameters *)((u8 *)arg0 + arg0->verticesSize + sizeof(MeshEffect));
    switch (arg2) {
    case 29: {
        Game135D00DispatchMessage *message = arg1;

        temp_v0->track = message->track;
        temp_v0->unk_18 = message->unk_08;
        temp_v0->timer = message->time;
    }
        break;
    case 30:
        if (temp_v0->lit != 0) {
            temp_v0->lit = 0;
        } else {
            temp_v0->lit = 1;
        }
        break;
    }
}

void func_151090DC(void) {
    Game135D00DispatchDescriptor sp18;

    sp18 = D_80088C58;
    effect_send_event(&sp18, 2, 0, 0x1E);
}
typedef struct Game109120Vertex {
    s16 x, y, z, flag;
    s16 s, t;
    u8 color[4];
} Game109120Vertex;

Vec3f *camera_get_position(s32);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf)
#pragma intrinsic(fabsf)

s32 func_15109120(MeshEffect *arg0, s16 arg1) {
    f32 matrix[16];
    f32 horizontalX, horizontalZ;
    f32 cameraX;
    s32 index;
    Game135D00Parameters *state;
    Vec3f *camera;
    Game109120Vertex *vertex;
    f32 x;
    f32 y;
    f32 z;
    Vec3f output;

    state = (Game135D00Parameters *)((u8 *)arg0 + arg0->verticesSize + sizeof(MeshEffect));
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
    matrix_to_fixed(matrix, (s32)arg0->matrices[gFrameBufferIndex]);
    camera = camera_get_position(arg1);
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

        vertex = (Game109120Vertex *)arg0->vertices[gFrameBufferIndex][arg1] + index;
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
