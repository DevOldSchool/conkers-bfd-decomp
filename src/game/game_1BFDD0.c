#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BFDD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

void *memcpy(void *, const void *, u32);
typedef struct Game1BFDD0Packet {
    Actor *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game1BFDD0Packet;

void actor_feet_dust_create(void *owner) {
    TimedEffect *result;
    Game1BFDD0Packet packet;

    if (owner == 0) {
        return;
    }
    packet.owner = owner;
    packet.type = ((Actor *)owner)->unique_id;
    packet.value = 0.0f;
    result = timer_callback_object_create_without_draw_callback(0x23, -1, 0x14, 1, 0x10, 0xC, 0xFF, 1);
    if (result != 0) {
        memcpy(result + 1, &packet, 0xC);
    }
}
typedef struct Game1BFDD0Emitter {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha;
    u8 intensity, texture;
    s16 fadeTime, fadeRate, unk_22;
    f32 unk_24, halfWidth, halfHeight;
    f32 x, y, z;
    u8 pad3C[0xC];
    f32 velocityX, velocityY, velocityZ;
    f32 gravity;
    s32 flags;
    u8 pad5C[4];
    u8 unk_60, unk_61, updateCallback;
    s8 expiredCallback;
} Game1BFDD0Emitter;

void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
f32 random_fraction(void);

void actor_feet_dust_update(TimedEffect *arg0) {
    SpriteEffect *result;
    u8 side;
    f32 scale;
    f32 speed;
    Game1BFDD0Emitter emitter;
    Game1BFDD0Packet *packet;
    f32 extra;
    Vec3f *velocity;

    packet = (Game1BFDD0Packet *)(arg0 + 1);
    packet->value += (312.0f + random_fraction() * 599.0f) * 0.001f * gFrameTimeStep;
    if ((packet->value > 1.0f) && (actor_get_reverse_velocity((void *)packet->owner, (u8 **)&velocity) != 0)) {
        emitter.texture = 0x29;
        emitter.modes = 0xE03;
        emitter.geometrySet = 0x200005;
        emitter.red2 = 0xB0;
        emitter.green2 = 0xA0;
        emitter.blue2 = 0x2A;
        emitter.red = 0x40;
        emitter.green = 0xB;
        emitter.blue = 0x6A;
        emitter.geometryClear = 0;
        emitter.frame = 0;
        emitter.frameSpeed = 0;
        emitter.colorAlpha = 0xFF;
        emitter.intensity = 0xFF;
        emitter.unk_60 = 3;
        emitter.unk_61 = 3;
        emitter.flags = 0xE05;
        emitter.updateCallback = 0xA;
        emitter.expiredCallback = -1;
        emitter.fadeTime = 0x14;
        emitter.fadeRate = 0xC;
        emitter.unk_22 = 0x23;
        emitter.gravity = 0.0f;
        emitter.unk_24 = 1.04f;
        extra = 0.95000005f;
        scale = -1.516f;
        do {
            side = random_u32() & 1;
            emitter.timer = random_u32() % 31U + 0x14;
            emitter.alpha = random_u32() % 156U + 0x64;
            speed = random_fraction() * 150.0f + 100.0f;
            emitter.halfWidth = speed;
            emitter.halfHeight = speed;
            if (side != 0) {
                speed = 20.0f;
            } else {
                speed = -20.0f;
            }
            math_polar_to_xy((s16)(packet->owner->facingAngle >> 8), speed, &emitter.x, &emitter.z);
            emitter.x += packet->owner->x_position;
            emitter.z += packet->owner->z_position;
            emitter.y = packet->owner->groundY + 20.0f;
            emitter.flags &= ~0xC0;
            if (random_u32() & 1) {
                emitter.flags |= 0x40;
            }
            if (random_u32() & 1) {
                emitter.flags |= 0x80;
            }
            emitter.velocityX = velocity->x * scale;
            emitter.velocityY = velocity->y * scale;
            emitter.velocityZ = velocity->z * scale;
            result = sprite_effect_create((SpriteEffectParams *)&emitter, 1, 4, arg0->eventKey, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extra, 4);
            }
            packet->value -= 1.0f;
        } while (packet->value > 1.0f);
    }
}


s32 actor_side_dust_create(Actor *owner, s16 initialTimer, u8 arg2, s32 group) {
    TimedEffect *result;
    Game1BFDD0Packet packet;

    if (owner == 0) {
        return 0;
    }
    packet.owner = owner;
    packet.type = owner->unique_id;
    packet.value = 0.0f;
    result = timer_callback_object_create_without_draw_callback(initialTimer, -1, 0x18, 1, 0x16, 0xC, (s32)arg2, group);
    if (result != 0) {
        memcpy(result + 1, &packet, 0xC);
    }
    return (s32)result;
}
