#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/particles/display_list_debris.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

typedef struct {
    u8 flags;
    u8 enabled;
    u8 updateCallback;
    u8 matrixCallback;
    s16 timer;
    u8 listIndex;
    u8 unk_7;
    s32 state;
    u32 geometrySet;
    u32 geometryClear;
    s32 presetIndex;
    s32 combineWord;
    s32 modeBits1;
    s32 modeBits2;
    u8 primColorMode;
    u8 envColorMode;
    u8 unk_26[2];
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 red2;
    u8 green2;
    u8 blue2;
    u8 alpha2;
    s32 owner;
    u8 generation;
    u8 attachmentMode;
    u8 unk_36[2];
    Vec3f position;
} DebrisDisplayListParams;

typedef struct {
    Vec3f angles;
    f32 scale;
    Vec3f velocity;
    Vec3f angularVelocity;
    f32 gravity;
    f32 damping;
} DebrisMotion;

typedef struct {
    s16 fadeTime;
    u8 unk_2[2];
    s32 fadeRate;
} DebrisFade;

void *display_list_effect_create_with_lights(void *, s32, s32, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

void *display_list_debris_create(Vec3f *position, Vec3f *angles,
                       f32 scale, Vec3f *velocity, Vec3f *angularVelocity,
                       f32 gravity, f32 damping, u8 flags, s16 life, u8 alternate,
                       s32 extraBytes, u8 eventKey, s32 group) {
    u8 *result;
    DebrisDisplayListParams descriptor;
    DebrisMotion payload;
    DebrisFade header;

    payload.angles = *angles;
    payload.velocity = *velocity;
    payload.angularVelocity = *angularVelocity;
    payload.scale = scale;
    payload.gravity = gravity;
    payload.damping = damping;
    descriptor.flags = (u8)flags;
    descriptor.updateCallback = 1;
    descriptor.matrixCallback = 1;
    descriptor.timer = (s16)life;
    if ((u8)alternate != 0) {
        descriptor.listIndex = gDebrisAltListIndices[random_u32() & 1];
    } else {
        descriptor.listIndex = gDebrisListIndices[random_u32() & 1];
    }
    descriptor.geometrySet = 0x220205;
    descriptor.geometryClear = 0x40600;
    descriptor.envColorMode = 7;
    descriptor.presetIndex = 1;
    descriptor.combineWord = 0x4A;
    descriptor.modeBits1 = 0x80;
    descriptor.modeBits2 = 0x20;
    descriptor.state = 0;
    descriptor.primColorMode = 0;
    descriptor.enabled = 1;
    descriptor.red = 0xFF;
    descriptor.green = 0xFF;
    descriptor.blue = 0xFF;
    descriptor.alpha = 0xFF;
    descriptor.red2 = 0xFF;
    descriptor.green2 = 0xFF;
    descriptor.blue2 = 0xFF;
    descriptor.alpha2 = 0xFF;
    descriptor.owner = 0;
    descriptor.generation = 0;
    descriptor.attachmentMode = 2;
    descriptor.position = *position;
    header.fadeTime = 0xC;
    header.fadeRate = 0x15;
    result = display_list_effect_create_with_lights(&descriptor, 3, 0xFF, 1, extraBytes + 0x38,
                          (u8)eventKey, group);
    if (result == 0) {
        return 0;
    }
    memcpy(result + 0xF8, &header, 8);
    memcpy(result + 0x100, &payload, 0x30);
    return result;
}
typedef struct DisplayListDebris {
    u8 unk_0[0x48];
    Vec3f position;
    u8 unk_54[0xAC];
    DebrisMotion payload;
} DisplayListDebris;

s32 display_list_effect_fade_alpha(void *);

s32 display_list_debris_update(DisplayListDebris *effect) {
    DebrisMotion *payload = &effect->payload;

    display_list_effect_fade_alpha(effect);
    {
        Vec3f previous;
        s32 count;

        previous = payload->velocity;
        payload->velocity.y += payload->gravity * gFrameTimeStep;
        for (count = gFrameTicks; count != 0; count--) {
            payload->velocity.x *= payload->damping;
            payload->velocity.y *= payload->damping;
            payload->velocity.z *= payload->damping;
        }
        {
            f32 changeX;
            f32 changeY;
            f32 changeZ;

            changeX = (payload->velocity.x - previous.x) * gFrameTimeStepInverse;
            changeY = (payload->velocity.y - previous.y) * gFrameTimeStepInverse;
            changeZ = (payload->velocity.z - previous.z) * gFrameTimeStepInverse;
            effect->position.x += (previous.x + 0.5f * changeX * gFrameTimeStep) * gFrameTimeStep;
            effect->position.y += (previous.y + 0.5f * changeY * gFrameTimeStep) * gFrameTimeStep;
            effect->position.z += (previous.z + 0.5f * changeZ * gFrameTimeStep) * gFrameTimeStep;
        }
    }
    payload->angles.x += payload->angularVelocity.x * gFrameTimeStep;
    payload->angles.y += payload->angularVelocity.y * gFrameTimeStep;
    payload->angles.z += payload->angularVelocity.z * gFrameTimeStep;
    return 1;
}
void matrix_to_fixed(void *, s32);
void matrix_rotate(f32 *, f32, f32, f32);

s32 display_list_debris_build_matrix(s32 dest, DisplayListDebris *effect) {
    f32 *rotation;
    f32 matrix[4][4];

    rotation = &effect->payload.angles.x;
    matrix_rotate((f32 *)matrix, rotation[0], rotation[1], rotation[2]);
    matrix[3][0] = effect->position.x;
    matrix[3][1] = effect->position.y;
    matrix[3][2] = effect->position.z;
    matrix[0][0] *= rotation[3];
    matrix[0][1] *= rotation[3];
    matrix[0][2] *= rotation[3];
    matrix[1][0] *= rotation[3];
    matrix[1][1] *= rotation[3];
    matrix[1][2] *= rotation[3];
    matrix[2][0] *= rotation[3];
    matrix[2][1] *= rotation[3];
    matrix[2][2] *= rotation[3];
    matrix_to_fixed(matrix, dest);
    return 1;
}

/*
 * This unit's complete .data section, 0x8008D5B0-0x8008D5C0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gDebrisListIndices[] = { 0, 1 };
s32 gDebrisAltListIndices[] = { 2, 3 };
