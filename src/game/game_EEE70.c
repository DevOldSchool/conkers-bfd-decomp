#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_EEE70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

s32 rock_get_ground_effect_point(void *out, Actor *actor, u8 eventParam) {
    s32 index;

    switch (eventParam) {
    case 1:
        index = 0x18;
        break;
    case 2:
        index = 0x15;
        break;
    }
    matrix_get_position(actor->jointMatrices, index, out);
    return 1;
}
s32 rock_select_ground_effect(s32 effectKind, s32 actor) {
    return 7;
}
typedef struct RockGroundModelParams {
    f32 unk_00, unk_04, unk_08, unk_0C;
    Vec3f rotation;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    Vec3f rotationSpeed;
    f32 gravity;
    s32 flags;
    s16 timer, modelIndex;
    u8 callbackSet;
    u8 unk_59[3];
    s32 visibility;
    u8 alpha, updateCallback, updateCallback2, groundCallback, unk_64;
    u8 wallCallback, expiredCallback, unk_67, matrixCallback;
    u8 drawCallback;
    u8 unk_6A;
    u8 unk_6B;
    Actor *actor;
    u8 actorKey;
    u8 unk_71;
    s16 fadeTime, fadeRate;
    u8 unk_76[2];
} RockGroundModelParams;

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void arc_run_stepped_callback(f32, f32, f32, f32, u8, s8, s16, u8, s32, f32, s32, u8);
f32 random_fraction(void);

void rock_ground_effect(Actor *owner, s32 eventParam, s32 arcAngle) {
    Vec3f position;
    f32 average;
    f32 radius;
    RockGroundModelParams packet;
    f32 speed;
    f32 cosine;
    f32 sine;
    f32 size;
    s32 count;
    s32 direction;
    ModelEffect *result;
    u8 angle;

    if (owner->jointMatrices != NULL) {
        average = (owner->xz_scale + owner->y_scale) * 0.5f;
        rock_get_ground_effect_point(&position, owner, eventParam);
        arcAngle = ((s32)owner->moveAngle >> 8) + 0x40;
        arcAngle &= 0xFF;
        radius = average * 70.0f;
        arc_run_stepped_callback(position.x, owner->groundY, position.z,
                      radius, arcAngle, eventParam == 1 ? 0x10 : -0x10, 8, 0, 0, radius * 4.04f, 0, 0xFF);
        expanding_quad_create(-1, (s32)position.x,
                      (s32)((f32)(s32)owner->groundY + 2.0f),
                      (s32)position.z, 8, 0x15, 0, 0xFF, 0);
        packet.modelIndex = 5;
        packet.flags = 0x29E9;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback = 1;
        packet.updateCallback2 = 0;
        packet.groundCallback = 0;
        packet.unk_64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.unk_67 = 0;
        packet.matrixCallback = 0;
        packet.unk_6A = 1;
        packet.actor = owner;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.unk_04 = 0.4f;
        packet.rotationSpeed.z = 0.0f;
        packet.gravity = -0.9f;
        packet.actorKey = owner->unique_id;
        packet.fadeTime = 0x10;
        packet.fadeRate = 0xF;
        count = (random_u32() & 7) + 5;
        direction = count - 1;
        if (count != 0) {
            do {
                angle = random_u32() & 0xFF;
                speed = (random_fraction() * 0.9f + 0.1f) * 9.0f * average;
                cosine = effect_cos_byte(angle - 0x40);
                sine = effect_cos_byte(angle);
                packet.timer = (random_u32() & 0xF) + 0x1E;
                packet.position.x = radius * cosine + position.x;
                packet.position.y = owner->groundY + 2.0f;
                packet.position.z = radius * sine + position.z;
                packet.velocity.x = speed * cosine;
                packet.velocity.y = 2.0f * speed;
                packet.velocity.z = speed * sine;
                size = (random_fraction() * 0.9f + 0.1f) * average * 1.5f;
                packet.unk_08 = size;
                packet.unk_0C = size;
                packet.unk_00 = size;
                packet.rotation.x = random_fraction() * 360.0f;
                packet.rotation.y = random_fraction() * 360.0f;
                packet.rotation.z = random_fraction() * 360.0f;
                packet.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
                packet.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
                result = model_effect_create((ModelEffectParams *)&packet, 3, 0xFF, 4, 0xFF, 0);
                if (result != NULL) {
                    *(f32 *)(result + 1) = owner->groundY;
                }
            } while (direction--);
        }
    }
}

void color_palette_random(u8, u8 *, u8 *, u8 *);
void func_1518CA80();

typedef struct GameEEE70EffectPacket {
    f32 position[3];
    u8 pad0C[0xA];
    s16 values[9];
    u8 colors[10];
} GameEEE70EffectPacket;

s32 func_150C1E34(s32 arg0, s32 arg1, f32 arg2, f32 arg3,
                   f32 arg4, f32 arg5, f32 arg6, f32 arg7,
                   f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12) {
    GameEEE70EffectPacket packet;

    packet.position[0] = arg2;
    packet.position[1] = arg3;
    packet.position[2] = arg4;
    packet.values[4] = (arg2 - arg5) * 10.0f;
    packet.values[5] = (arg4 - arg7) * 10.0f;
    packet.values[1] = arg12;
    packet.values[0] = packet.values[1];
    packet.values[2] = arg12 * 0.1757;
    packet.values[3] = packet.values[2];
    packet.values[6] = 0x96;
    packet.values[7] = 0x14;
    packet.values[8] = 0x258;
    color_palette_random(0, &packet.colors[0], &packet.colors[1], &packet.colors[2]);
    color_palette_random(0, &packet.colors[3], &packet.colors[4], &packet.colors[5]);
    packet.colors[6] = 0xFF;
    packet.colors[7] = 0xFF;
    packet.colors[8] = (random_u32() & 0xF) + 0xC;
    packet.colors[9] = 1;
    func_1518CA80(&packet, 1);
    return 1;
}
