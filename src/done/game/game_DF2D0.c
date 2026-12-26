#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DF2D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

s32 func_1509BE40(s32, s32, s32, ...);

void level_w1_windmill_exploded_camera_update(struct108 *arg0) {
    struct127 *state;

    if (func_1509BE40(1, 0x4054, 6, 0x9000) != 0) {
        arg0->availableModes |= 0x10000;
    } else {
        arg0->availableModes &= 0xFFFEFFFF;
    }
    if (func_1509BE40(1, 0x405C, 6, 0x9000) == 0 &&
        func_1509BE40(1, 0x405B, 6, 0x2000) != 0 &&
        arg0->movementMode != 0x40) {
        state = arg0->actor;
        state->ceilingY = state->groundY + 10.0f;
    }
}
typedef struct GameDF2D0Packet {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    f32 field_C;
} GameDF2D0Packet;

void *memcpy(void *, const void *, u32);

void func_150B1EE0(ScatterEffect *arg0, GameDF2D0Packet *arg1, s32 arg2, s32 arg3) {
    GameDF2D0Packet packet;
    s16 temp_a0;
    TimedEffect *temp_v0;

    *(Vec3f *)&packet = *(Vec3f *)arg1;
    packet.field_C = 0.0f;
    temp_a0 = (func_150ADA20() % 133U) + 0x45;
    temp_v0 = timer_callback_object_create(temp_a0, -1, 0x49, -1, 1, 0, 0x10,
        arg0->timed.unk_0C, arg0->timed.link.group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0x10);
    }
}

typedef struct GameDF2D0Descriptor {
    s32 geometrySet, geometryClear;
    s16 modes, timer;
    s32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Vec3i position;
    f32 offsetX, offsetY, offsetZ, velocityX, velocityY, velocityZ, gravity;
    u32 flags;
    s32 visibility;
    s8 field60, field61, updateCallback, expiredCallback, drawCallback, callbackSet;
    u8 pad66[10];
} GameDF2D0Descriptor;

typedef struct GameDF2D0Extension {
    s8 field0, field1, field2, field3;
    f32 field4, field8, fieldC;
} GameDF2D0Extension;

f32 func_150ADA68(void);

void func_150B1F90(TimedEffect *arg0) {
    GameDF2D0Packet *state;
    GameDF2D0Descriptor packet;

    state = (GameDF2D0Packet *)(arg0 + 1);
    state->field_C += (0.0786f + func_150ADA68() * 0.0346f) * gFrameTimeStep;
    if (state->field_C > 1.0f) {
        GameDF2D0Extension extension;
        extension.fieldC = 0.979401f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x50;
        packet.fadeRate = 3;
        packet.flags = 0x90DE07;
        packet.field60 = 8;
        packet.field61 = 6;
        packet.updateCallback = 0x16;
        extension.field0 = 0;
        extension.field1 = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.field22 = 0x50;
        packet.red = 0x67;
        packet.green = 0x6C;
        packet.blue = 0x6C;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x16;
        packet.green2 = 0xB;
        packet.blue2 = 0;
        packet.intensity = 0xFF;
        packet.field24 = 1.016479f;
        packet.position = *(Vec3i *)state;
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
            extension.field4 = func_150ADA68() * 27.0f;
            extension.field8 = func_150ADA68() * 27.0f;
            packet.gravity = func_150ADA68() * 0.209f + 0.135f;
            packet.flags &= ~0xC0;
            packet.flags |= (func_150ADA20() & 1 ? 0x40 : 0) | (func_150ADA20() & 1 ? 0x80 : 0);
            packet.alpha = func_150ADA20() % 101U + 0x64;
            packet.timer = func_150ADA20() % 78U + 0x7E;
            packet.halfWidth = packet.halfHeight = func_150ADA68() * 503 + 405;
            result = func_15130280(&packet, 1, NULL, 0x10, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extension, 0x10);
            }
            state->field_C -= 1.0f;
        } while (state->field_C > 1.0f);
    }
}

void level_w1_barn_arena_camera_update(struct108 *arg0) {
    s32 sp24;
    s32 sp20;
    s32 first;
    struct108 *state;

    state = arg0;
    first = func_1509BE40(0, 0x2007, 0xB7);
    sp24 = func_1509BE40(0, first | 0x2000, 0xBC);
    sp20 = func_1509BE40(0, 0x2000, 0xBB);
    if (func_1509BE40(0, 0x5000 | TASK_TERMINATOR_HAYSTACK_2, 0x1A) != 0) {
        if (func_1509BE40(0, 0x5000 | TASK_SNOBBY_CATFISH, 0x1A) != 0) {
            state->availableModes |= 0x4000;
        }
        state->availableModes |= 0x400000;
        state->targetVerticalOffset = 0.0f;
    } else if (func_1509BE40(1, 0x4030, 6, 0x2000) != 0) {
        state->targetVerticalOffset = 235.0f;
    } else {
        state->targetHeight = 114.0f;
        state->defaultHeight = 114.0f;
        state->targetDistance = 384.0f;
        state->targetVerticalOffset = 60.0f;
    }
    if ((sp24 != 0) && (sp20 != -1)) {
        state->specialFlags |= 0x100;
    } else {
        state->specialFlags &= ~0x100;
    }
}
