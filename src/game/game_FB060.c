#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FB060.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

void func_1514C678(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, s32, u8);
s32 func_15046C80(f32 *, u16, f32, f32 *);
void func_1504715C(f32 *, void *);

void func_150CDBB0(Actor *arg0, u8 arg1, s32 arg2) {
    f32 position[3];

    if (arg0 == 0) {
        return;
    }
    {
        Game71820Hit hit;

        func_1504715C(&hit.height, arg0);
        position[0] = arg0->x_position;
        position[1] = arg0->y_position + 1000.0f;
        position[2] = arg0->z_position;
        if (func_15046C80(position, 0, arg0->y_position - 3000.0f, &hit.height) == 0) {
            return;
        }
        position[1] = hit.height;
    }
    func_1514C678(position[0], position[1], position[2], 251.0f, 0, 0xFF,
                   (func_150ADA20() & 0xF) + 0x23, 0x17, 0, 0.0f, 0, arg1);
    func_1514C678(position[0], position[1], position[2], 290.0f, 0, 0xFF,
                   (func_150ADA20() % 21U) + 0x1E, 0x18, 0, 0.0f, 0, arg1);
}
void *memcpy(void *, const void *, u32);
void *func_15130374(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 func_150ADA68(void);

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
    packet.timer = (func_150ADA20() % 41U) + 0x32;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (func_150ADA20() % 101U) + 0x64;
    packet.intensity = 0xFF;
    packet.unk_60 = 3;
    packet.unk_61 = 3;
    size = (func_150ADA68() * 401.0f) + 404.0f;
    packet.halfWidth = size;
    packet.halfHeight = size;
    packet.position.x = arg2;
    packet.position.y = arg3;
    packet.position.z = arg4;
    sp24 = func_150ADA20();
    fraction = func_150ADA68();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16) ((sp24 % 20U) - 0x13), ((fraction * 150.0f) + 150.0f) * 0.1f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (func_150ADA20() & 1) {
        packet.flags |= 0x40;
    }
    if (func_150ADA20() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 0xA;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x1E;
    packet.fadeRate = 8;
    packet.unk_22 = 0x46;
    packet.unk_24 = 1.0196f;
    sp2C = 0.95091f;
    temp_v0 = func_15130374(&packet, 1U, 4, ((u8 *)&arg14)[3], 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &sp2C, 4U);
    }
    return 1;
}
void *func_15132A4C(ModelEffectParams *, s32, s32, s32, u8, s32);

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
    random = func_150ADA20();
    magnitude = func_150ADA68();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16)((random % 41U) - 0x3D),
                 ((magnitude * 101.0f) + 150.0f) * 0.1f,
                 &packet.velocity.x);
    packet.rotationSpeed.x = ((func_150ADA68() * 260.0f) + -130.0f) * 0.1f;
    packet.rotationSpeed.z = ((func_150ADA68() * 260.0f) + -130.0f) * 0.1f;
    packet.timer = (func_150ADA20() % 21U) + 0x32;
    packet.gravity = ((func_150ADA68() * 311.0f) + -1217.0f) * 0.001f;
    size = (func_150ADA68() * 302.0f) + 52.0f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.unk_08 = packet.unk_0C = size * 0.001f;
    packet.alpha = (func_150ADA20() % 76U) + 0xB4;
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
    func_15132A4C(&packet, 3, 0xFF, 0, ((u8 *)&arg14)[3], 0);
    return 1;
}
