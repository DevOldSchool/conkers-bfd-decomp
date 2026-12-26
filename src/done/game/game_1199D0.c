#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1199D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void func_151432BC(void *, f32 *, f32 *, f32 *, f32 *);
void *memcpy(void *, const void *, u32);
f32 func_150ADA68(void);

typedef struct Game1199D0Point {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Game1199D0Point;
typedef struct Game1199D0Spawner {
    void *shape;
    f32 rate;
    s16 *owner;
    f32 accumulator;
} Game1199D0Spawner;

void func_150EC520(TimedEffect *arg0) {
    Game1199D0Spawner *state;
    Game1199D0Point point;
    f32 upper;

    if (func_151464B8(((Game1199D0Spawner *)(arg0 + 1))->owner) == 0) {
        state = (Game1199D0Spawner *)(arg0 + 1);
        state->accumulator += (9.04e-08f + func_150ADA68() * 9.87e-08f) * state->rate * gFrameTimeStep;
        if (state->accumulator > 1.0f) {
            point.w = 0.0f;
            do {
                TimedEffect *spawned;
                func_151432BC(state->shape, &point.x, &point.z, &upper, &point.y);
                spawned = timer_callback_object_create(func_150ADA20() % 131U + 0x50, -1, 0x5A, -1, 1, 0, 0x10, arg0->unk_0C, arg0->link.group);
                if (spawned != NULL) {
                    memcpy(spawned + 1, &point, 0x10);
                }
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        }
    }
}
typedef struct GameEC6B0Packet {
    u32 geometrySet, geometryClear;
    s16 modes, timer;
    u32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Vec3i position;
    f32 offsetX, offsetY, offsetZ, velocityX, velocityY, velocityZ, gravity;
    u32 flags;
    u8 pad5C[4];
    s8 field60, field61, updateCallback, expiredCallback, drawCallback, callbackSet;
    u8 pad66[0xA];
} GameEC6B0Packet;
typedef struct GameEC6B0Extension {
    u8 field0, field1, field2, field3;
    f32 x, y, z;
} GameEC6B0Extension;
typedef struct GameEC6B0State {
    Vec3i position;
    f32 counter;
} GameEC6B0State;

void func_150EC6B0(TimedEffect *arg0) {
    GameEC6B0State *state;
    GameEC6B0Packet packet;

    state = (GameEC6B0State *)(arg0 + 1);
    state->counter += (1352.0f + func_150ADA68() * 1698.0f) * 0.0001f * gFrameTimeStep;
    if (state->counter > 1.0f) {
        GameEC6B0Extension extension;
        extension.z = 0.97047f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x46;
        packet.fadeRate = 3;
        packet.flags = 0x80DE07;
        packet.field60 = 8;
        packet.field61 = 6;
        extension.field0 = 0;
        extension.field1 = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.updateCallback = 0x16;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.field22 = 0x46;
        packet.red = 0x47;
        packet.green = 0xC2;
        packet.blue = 0;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0xC0;
        packet.green2 = 0x49;
        packet.blue2 = 0;
        packet.intensity = 0xFF;
        packet.field24 = 1.021029f;
        packet.position = state->position;
        packet.offsetX = 0.0f;
        packet.offsetY = 0.0f;
        packet.offsetZ = 0.0f;
        packet.velocityX = 0.0f;
        packet.velocityY = 0.0f;
        packet.velocityZ = 0.0f;
        do {
            SpriteEffect *result;
            extension.field2 = func_150ADA20() % 5U + 4;
            extension.field3 = func_150ADA20() % 5U + 4;
            extension.x = func_150ADA68() * 11.0f;
            extension.y = func_150ADA68() * 11.0f;
            packet.gravity = func_150ADA68() * 0.172f + 0.098000005f;
            packet.flags &= ~0xC0;
            packet.flags |= (func_150ADA20() & 1 ? 0x40 : 0) | (func_150ADA20() & 1 ? 0x80 : 0);
            packet.alpha = func_150ADA20() % 101U + 0x64;
            packet.timer = func_150ADA20() % 51U + 0x50;
            packet.halfWidth = packet.halfHeight = func_150ADA68() * 80.0f + 92.0f;
            result = func_15130280(&packet, 0, NULL, 0x10, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extension, 0x10);
            }
            state->counter -= 1.0f;
        } while (state->counter > 1.0f);
    }
}
void *memcpy(void *, const void *, u32);

typedef struct Game1199D0SpawnParams {
    void *actor;
    u8 field_4;
    s8 field_5;
    s8 field_6;
    s8 field_7;
    u8 field_8;
    u8 field_9;
    u8 padA[2];
} Game1199D0SpawnParams;

void func_150ECA68(struct127 *actor, u8 arg1, u8 arg2, u8 arg3,
                   u8 arg4, u8 arg5, s16 arg6, u8 arg7, s32 group) {
    Game1199D0SpawnParams params;
    TimedEffect *result;

    params.actor = actor;
    params.field_4 = actor->unique_id;
    params.field_5 = arg1;
    params.field_6 = arg2;
    params.field_7 = arg3;
    params.field_8 = arg4;
    params.field_9 = arg5;
    result = (TimedEffect *)timer_callback_object_create((arg6 == -1) ? 0x12C : arg6, -1, 0x5D, -1,
                           (arg6 == -1) ? 0 : 1, 0x45, 0xC, arg7, group);
    if (result != 0) {
        memcpy(result + 1, &params, 0xC);
    }
}
void func_150ECB4C(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}

typedef struct Game1199D0Params {
    struct127 *actor;
    u8 field_4;
    u8 field_5;
    u8 field_6;
    u8 field_7;
    u8 field_8;
    u8 field_9;
} Game1199D0Params;

typedef struct Game1199D0State {
    u8 pad0[0xE];
    s16 field_E;
    u8 pad10[0x18];
    Game1199D0Params params;
} Game1199D0State;

void func_150ECB8C(Game1199D0State *arg0) {
    Game1199D0Params *params = &arg0->params;
    struct127 *actor = arg0->params.actor;

    if ((actor->interaction_state == 0) || (actor->unique_id != params->field_4)) {
        arg0->field_E = -1;
        return;
    }
    func_1502EA98(actor, params->field_5, params->field_6, params->field_7,
                  params->field_8, 0, params->field_9);
}
void func_150ECA68(struct127 *, u8, u8, u8, u8, u8, s16, u8, s32);

void func_150ECC00(void *actor, u8 arg1, s32 group) {
    func_151C9AC0(actor, arg1, group);
    func_150ECA68(actor, 0, 0xFF, 0, 0xFF, 4, -1, arg1, group);
}
typedef struct Game1199D0Camera {
    u8 pad00[0x84];
    s32 flags;
    u8 pad88[0xAC];
    s32 field134;
    u8 pad138[0x58];
    f32 field190;
    u8 pad194[0x620];
    f32 delta;
} Game1199D0Camera;

/* Call context: math_spring_to_target: unique active project prototype */
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
s32 func_1509BE40(s32, s32, s32, ...);
s32 func_1509BFB0(s32, s32, s32, ...);
/* This unit's complete .data section, 0x80088AD0-0x80088AF4 plus end-of-object
 * padding to 0x80088B00.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 D_80088AD0 = 255.0f;
f32 D_80088AD4 = 255.0f;
f32 D_80088AD8 = 255.0f;
f32 D_80088ADC = 255.0f;
f32 D_80088AE0 = 255.0f;
f32 D_80088AE4 = 255.0f;
f32 D_80088AE8 = 0.0f;
f32 D_80088AEC = 0.0f;
f32 D_80088AF0 = 0.0f;

void level_w2_warboss_camera_update(Game1199D0Camera *arg0) {
    s32 value;
    s32 width;
    s32 height;

    if (func_1509BE40(1, 0x403B, 6, 0x2000) != 0) {
        s32 mode;

        func_1509BFB0(0, 0x4031, 1);
        func_1509BFB0(0, 0x4032, 1);
        func_1509BFB0(0, 0x4033, 1);
        arg0->flags = (s32) (arg0->flags | 0x80021200);
        if (func_1509BE40(1, 0x4038, 6, 0x2000) != 0) {
            D_80088ADC = 128.0f;
            D_80088AE0 = 255.0f;
            D_80088AE4 = 255.0f;
        } else if (func_1509BE40(1, 0x4039, 6, 0x2000) != 0) {
            D_80088ADC = 255.0f;
            D_80088AE0 = 128.0f;
            D_80088AE4 = 255.0f;
        } else if (func_1509BE40(1, 0x403A, 6, 0x2000) != 0) {
            D_80088ADC = 255.0f;
            D_80088AE0 = 255.0f;
            D_80088AE4 = 128.0f;
        } else {
            D_80088ADC = 255.0f;
            D_80088AE0 = 255.0f;
            D_80088AE4 = 255.0f;
        }
        mode = func_1509BE40(0, 0x2007, 0xB7) | 0x2000;
        if (func_1509BE40(1, 0x4010, 6, 0x2000) == 0) {
            arg0->field134 = 0;
            arg0->field190 = 0.0f;
            return;
        }
        if (mode == 0) {
            return;
        }
        arg0->field134 = 1;
        value = func_1509BE40(1, mode, 0x9C, 0x2000);
        func_1509BFB0(1, 0x9000, 0x17, value);
        width = func_1509BE40(1, mode, 0x9A, 0x2000);
        height = width >> 1;
        if (width < 900) {
            width = 900;
        } else if (width > 1190) {
            width = 1190;
        }
        if (height < 180) {
            height = 180;
        } else if (height > 231) {
            height = 231;
        }
        func_1509BFB0(2, 0x9000, 8, width, height);
        arg0->field190 = 220.0f;
    } else {
        D_80088ADC = 255.0f;
        D_80088AE0 = 255.0f;
        D_80088AE4 = 255.0f;
        func_1509BFB0(0, 0x4031, 0);
        func_1509BFB0(0, 0x4032, 0);
        func_1509BFB0(0, 0x4033, 0);
        arg0->flags &= 0x7FFDEDFF;
        arg0->flags |= 8;
    }
    math_spring_to_target(&D_80088AD0, D_80088ADC, &D_80088AE8, 4.0f, 6.0f, arg0->delta);
    math_spring_to_target(&D_80088AD4, D_80088AE0, &D_80088AEC, 4.0f, 6.0f, arg0->delta);
    math_spring_to_target(&D_80088AD8, D_80088AE4, &D_80088AF0, 4.0f, 6.0f, arg0->delta);
    func_1509BFB0(1, 0x30F3, 0x12, (u32) D_80088AD0 & 0xFF);
    func_1509BFB0(1, 0x30F4, 0x12, (u32) D_80088AD4 & 0xFF);
    func_1509BFB0(1, 0x30F5, 0x12, (u32) D_80088AD8 & 0xFF);
}
