#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_F8590.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void matrix_transform_offset(const f32 *, f32 *, s32);
s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

/* The point of joint 47 and the point of joint 40 that func_150CB0E0 hands to matrix_transform_offset. */
const f32 D_800A05E0[3] = { 7.0f, 0.0f, 0.0f };
const f32 D_800A05EC[3] = { -7.0f, 0.0f, 0.0f };

s32 func_150CB0E0(f32 *arg0, Actor *arg1, s32 arg2, u8 arg3) {
    f32 position[3];
    const f32 *var_a0;
    s32 var_a2;

    if ((arg3 != 1) && (arg3 != 2)) {
        return 0;
    }
    if (arg3 == 1) {
        var_a0 = D_800A05EC;
    } else {
        var_a0 = D_800A05E0;
    }
    if (arg3 == 1) {
        var_a2 = (s32)&arg1->jointMatrices[40];
    } else {
        var_a2 = (s32)&arg1->jointMatrices[47];
    }
    matrix_transform_offset(var_a0, arg0, var_a2);
    if (arg2 == 0) {
        return 1;
    }
    position[0] = arg0[0];
    position[1] = arg0[1] + 100.0f;
    position[2] = arg0[2];
    collision_get_actor_ground((void *)arg2, arg1);
    return collision_find_ground(position, 0, arg0[1] - 500.0f, (void *)arg2);
}
s32 func_150CB1E0(s32 arg0, s32 arg1) {
    return 0xB;
}
typedef struct GameF8590SprayTail {
    s16 duration;
    f32 scale;
    u8 pad8[4];
} GameF8590SprayTail;

typedef struct GameF8590SprayEffect {
    BeamEffect beam;
    u8 unk_110[0x18];
    GameF8590SprayTail tail;
} GameF8590SprayEffect;

void camera_shake(Camera *, s32, s32);
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);
s32 func_1518ABD0(void *, void *, u8);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, u8 *, u8);

void func_150CB1F4(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    u8 buffer[0x20];
    f32 ground;
    f32 red;
    f32 green;
    f32 blue;
    u8 r;
    u8 g;
    u8 b;
    GameF8590SprayTail tail;
    BeamEffectParams packet;
    GameF8590SprayEffect *result;
    s16 colors[4][5];
    s16 count;
    s16 sparks;
    u8 sparkColor[4];

    if (arg0->jointMatrices == NULL) {
        return;
    }
    if (func_150CB0E0(position, arg0, (s32)&ground, (u8)arg1) == 0) {
        return;
    }
    camera_shake(&gCameras[D_800BE9E8], 7, 1);
    explosion_rumble_create(position, 1502.0f, 3000.0f, 0.00033333333f, 0xC, 0xF, 0xFF, 0);
    {
        void dust_get_color_at_z(f32, f32 *, f32 *, f32 *);

        dust_get_color_at_z(position[2], &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
    }
    colors[0][0] = r;
    colors[0][1] = g;
    colors[0][2] = b;
    colors[0][3] = 0xFF;
    colors[0][4] = 0;
    colors[1][0] = r;
    colors[1][1] = g;
    colors[1][2] = b;
    colors[1][3] = 0xFF;
    colors[1][4] = 0;
    colors[2][0] = r;
    colors[2][1] = g;
    colors[2][2] = b;
    colors[2][3] = 0xFF;
    colors[2][4] = 0;
    colors[3][0] = r;
    colors[3][1] = g;
    colors[3][2] = b;
    colors[3][3] = 0xFF;
    colors[3][4] = 0;
    if (arg1 == 1) {
        packet.texture = 0x4C;
    } else {
        packet.texture = 0x4B;
    }
    packet.modes = 0x2603;
    packet.timer = 2;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.width = packet.height = ((random_fraction() * 50.0f) + 325.0f) * 0.001f;
    packet.flags = 0x401C0000;
    packet.unk_34.x = 1.0f;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.position.x = position[0];
    packet.unk_28.x = 0.0f;
    packet.unk_28.y = 0.0f;
    packet.unk_28.z = 0.0f;
    packet.position.y = ground + 10.0f;
    packet.position.z = position[2];
    packet.alpha = (random_u32() % 51U) + 0xA0;
    packet.intensity = 0xFF;
    tail.duration = (random_u32() & 3) + 7;
    tail.scale = ((random_fraction() * 30.0f) + 30.0f) * packet.width * 0.001f;
    packet.unk_46 = 0;
    packet.unk_47 = 6;
    // RULE-EXCEPTION: R17, unused arg2 reused as the offset; a new local grows the frame from 0x130 (addiu sp,sp,-0x130 at 0x150CB1F4) to 0x138
    arg2 = (arg1 == 1) ? -8 : 8;
    result = beam_effect_create_on_ground(
        &packet, (s32)colors, 0, 0x17, 0, 0,
        (arg0->facingAngle >> 8) - arg2, 500.0f, 500.0f, 0,
        (s32)buffer, 1, 8, 0xFF, 0);
    if (result != NULL) {
        memcpy(&result->tail, &tail, 8);
        if (func_1518ABD0(D_800D98E0, result, 2) == 0) {
            effect_destroy(result);
        }
    }
    count = (random_u32() & 0xF) + 0xA;
    arc_run_point_callback(position[0], position[1], position[2], (random_fraction() * 59.0f) + 80.0f,
                  0, 0xFF, count, 0xE, 0, 0.0f, NULL, 0xFF);
    sparks = (random_u32() & 0xF) + 5;
    sparkColor[0] = r;
    sparkColor[1] = g;
    sparkColor[2] = b;
    arc_run_point_callback(position[0], position[1], position[2], (random_fraction() * 59.0f) + 70.0f,
                  0, 0xFF, sparks, 0xF, 0, 0.0f, sparkColor, 0xFF);
}
s32 func_150CB7CC(QuadEffect *arg0) {
    s16 timer;
    s32 temp_v1;

    timer = arg0->timer;
    if (timer < 0x20) {
        temp_v1 = timer * 8;
        if (temp_v1 < (s32)arg0->alpha) {
            arg0->alpha = (u8) temp_v1;
        }
    }
    return 1;
}
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

typedef struct GameF8590EffectPacket {
    ModelEffectParams params;
    u8 unk_7C[4];
} GameF8590EffectPacket;

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 func_150CB800(s32 arg0, s32 arg1, f32 positionX, f32 positionY, f32 positionZ,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    GameF8590EffectPacket packet;
    f32 fraction;
    u32 random;

    packet.params.position.x = positionX;
    packet.params.position.y = positionY;
    packet.params.position.z = positionZ;
    packet.params.scale.z = packet.params.scale.y = packet.params.scale.x = 1.0f;
    packet.params.flags = 0x29E8;
    packet.params.rotation.z = packet.params.rotation.y = packet.params.rotation.x = 0.0f;
    packet.params.rotationSpeed.y = 0.0f;
    packet.params.unk_00 = 1.0f;
    packet.params.modelIndex = 0x20;
    packet.params.unk_04 = 0.2f;
    random = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16)((random % 36U) - 0x37),
                 ((fraction * 200.0f) + 200.0f) * 0.1f, &packet.params.velocity.x);
    packet.params.rotationSpeed.x = ((random_fraction() * 300.0f) + -149.0f) * 0.1f;
    packet.params.rotationSpeed.z = ((random_fraction() * 300.0f) + -149.0f) * 0.1f;
    packet.params.timer = (random_u32() % 33U) + 0x20;
    packet.params.gravity = ((random_fraction() * 603.0f) + -2402.0f) * 0.001f;
    packet.params.unk_08 = packet.params.unk_0C = ((random_fraction() * 300.0f) + 101.0f) * 0.001f;
    packet.params.callbackSet = 0;
    packet.params.visibility = 0;
    packet.params.alpha = (random_u32() % 101U) + 0x9B;
    packet.params.updateCallback = 2;
    packet.params.updateCallback2 = 0;
    packet.params.groundCallback = 0;
    packet.params.unk_64 = 0;
    packet.params.wallCallback = 0;
    packet.params.expiredCallback = 0;
    packet.params.unk_67 = 0;
    packet.params.matrixCallback = 0;
    packet.params.unk_6A = 2;
    packet.params.actor = 0;
    packet.params.actorKey = 0;
    packet.params.fadeTime = 0x20;
    packet.params.fadeRate = 7;
    model_effect_create(&packet.params, 3, 0xFF, 0, ((u8 *)&arg14)[3], 0);
    return 1;
}

s32 func_150CBA30(GameF8590SprayEffect *arg0) {
    f32 temp_fv0;
    s16 timer;
    s32 temp_v1;

    arg0->tail.duration = (s16) (arg0->tail.duration - gFrameTicks);
    if (arg0->tail.duration > 0) {
        temp_fv0 = arg0->tail.scale * gFrameTimeStep;
        arg0->beam.width = arg0->beam.width + temp_fv0;
        arg0->beam.height = arg0->beam.height + temp_fv0;
    }
    if (arg0->beam.flags & 1) {
        timer = arg0->beam.timer;
        if (timer < 0x20) {
            temp_v1 = timer * 8;
            if (temp_v1 < (s32) arg0->beam.alpha) {
                arg0->beam.alpha = (u8) temp_v1;
            }
        }
    }
    return 1;
}
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

s32 func_150CBABC(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    SpriteEffect *temp_v0;
    SpriteEffectParams packet;
    f32 size;
    f32 sp2C;
    f32 fraction;
    u32 sp24;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() % 41U) + 0x28;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 157U) + 0x64;
    packet.intensity = 0xFF;
    packet.unk_60 = 3;
    packet.unk_61 = 3;
    size = (random_fraction() * 401.0f) + 300.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position.x = arg2;
    packet.position.y = arg3;
    packet.position.z = arg4;
    sp24 = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16) ((sp24 % 26U) - 0x19), ((fraction * 500.0f) + 1000.0f) * 0.01f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 7;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x19;
    packet.fadeRate = 0xA;
    packet.unk_22 = 0x3C;
    packet.unk_24 = 1.02f;
    sp2C = 0.9620001f;
    temp_v0 = sprite_effect_create(&packet, 1U, 4, ((u8 *)&arg14)[3], 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &sp2C, 4U);
    }
    return 1;
}
s32 func_150CBCE0(SpriteEffect *arg0, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)(arg0 + 1);
    remaining = gFrameTicks;
    while (remaining != 0) {
        arg0->velocity.x *= *factor;
        arg0->velocity.z *= *factor;
        remaining--;
    }
    return 1;
}
s32 func_150CBE88(ModelEffect *arg0) {
    f32 *rate = &gFrameTimeStep;

    arg0->position.x += arg0->velocity.x * *rate;
    arg0->position.y += (arg0->velocity.y * *rate) + (arg0->gravity * *rate * *rate * 0.5f);
    arg0->position.z += arg0->velocity.z * *rate;
    arg0->velocity.y += arg0->gravity * *rate;
    arg0->rotation.x += arg0->rotationSpeed.x * *rate;
    arg0->rotation.y += arg0->rotationSpeed.y * *rate;
    arg0->rotation.z += arg0->rotationSpeed.z * *rate;
    return 1;
}
void func_150CBF5C(BeamEffect *arg0) {
    arg0->flags |= 1;
    arg0->timer = 0x20;
}
