#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FB060.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
s32 collision_find_ground(f32 *, u16, f32, f32 *);
void collision_get_actor_ground(f32 *, void *);

void func_150CDBB0(Actor *arg0, u8 arg1, s32 arg2) {
    f32 position[3];

    if (arg0 == 0) {
        return;
    }
    {
        Game71820Hit hit;

        collision_get_actor_ground(&hit.height, arg0);
        position[0] = arg0->x_position;
        position[1] = arg0->y_position + 1000.0f;
        position[2] = arg0->z_position;
        if (collision_find_ground(position, 0, arg0->y_position - 3000.0f, &hit.height) == 0) {
            return;
        }
        position[1] = hit.height;
    }
    arc_run_point_callback(position[0], position[1], position[2], 251.0f, 0, 0xFF,
                   (random_u32() & 0xF) + 0x23, 0x17, 0, 0.0f, 0, arg1);
    arc_run_point_callback(position[0], position[1], position[2], 290.0f, 0, 0xFF,
                   (random_u32() % 21U) + 0x1E, 0x18, 0, 0.0f, 0, arg1);
}
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

s32 func_150CDCF4(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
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
    packet.timer = (random_u32() % 41U) + 0x32;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 101U) + 0x64;
    packet.intensity = 0xFF;
    packet.unk_60 = 3;
    packet.unk_61 = 3;
    size = (random_fraction() * 401.0f) + 404.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position.x = arg2;
    packet.position.y = arg3;
    packet.position.z = arg4;
    sp24 = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16) ((sp24 % 20U) - 0x13), ((fraction * 150.0f) + 150.0f) * 0.1f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 0xA;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x1E;
    packet.fadeRate = 8;
    packet.unk_22 = 0x46;
    packet.unk_24 = 1.0196f;
    sp2C = 0.95091f;
    temp_v0 = sprite_effect_create(&packet, 1U, 4, ((u8 *)&arg14)[3], 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &sp2C, 4U);
    }
    return 1;
}
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

s32 func_150CDF10(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    f32 size;
    ModelEffectParams packet;
    f32 magnitude;
    u32 random;

    packet.position.x = arg2;
    packet.position.y = arg3;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.flags = 0x29E8;
    packet.rotation.x = 0.0f;
    packet.rotation.y = 0.0f;
    packet.rotation.z = 0.0f;
    packet.rotationSpeed.y = 0.0f;
    packet.unk_00 = 1.0f;
    packet.modelIndex = 0x20;
    packet.position.z = arg4;
    packet.unk_04 = 0.2f;
    random = random_u32();
    magnitude = random_fraction();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16)((random % 41U) - 0x3D),
                 ((magnitude * 101.0f) + 150.0f) * 0.1f,
                 &packet.velocity.x);
    packet.rotationSpeed.x = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.rotationSpeed.z = ((random_fraction() * 260.0f) + -130.0f) * 0.1f;
    packet.timer = (random_u32() % 21U) + 0x32;
    packet.gravity = ((random_fraction() * 311.0f) + -1217.0f) * 0.001f;
    size = (random_fraction() * 302.0f) + 52.0f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.unk_08 = packet.unk_0C = size * 0.001f;
    packet.alpha = (random_u32() % 76U) + 0xB4;
    packet.updateCallback = 8;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.unk_64 = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.unk_67 = 0;
    packet.matrixCallback = 0;
    packet.unk_6A = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    model_effect_create(&packet, 3, 0xFF, 0, ((u8 *)&arg14)[3], 0);
    return 1;
}
