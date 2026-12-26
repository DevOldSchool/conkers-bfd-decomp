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
    struct127 *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game1BFDD0Packet;

void func_15192920(void *owner) {
    TimedEffect *result;
    Game1BFDD0Packet packet;

    if (owner == 0) {
        return;
    }
    packet.owner = owner;
    packet.type = ((struct127 *)owner)->unique_id;
    packet.value = 0.0f;
    result = timer_callback_object_create_without_draw_callback(0x23, -1, 0x14, 1, 0x10, 0xC, 0xFF, 1);
    if (result != 0) {
        memcpy(result + 1, &packet, 0xC);
    }
}
typedef struct Game1BFDD0Emitter {
    s32 flags;
    s32 field04;
    s16 effect;
    s16 lifetime;
    s32 field0C;
    s32 field10;
    u8 red, green, blue, alpha;
    u8 field18, field19, field1A, field1B;
    u8 field1C, kind;
    s16 field1E, field20, field22;
    f32 field24, field28, field2C;
    f32 x, y, z;
    u8 pad3C[0xC];
    f32 velocityX, velocityY, velocityZ;
    f32 field54;
    s32 soundFlags;
    u8 pad5C[4];
    u8 field60, field61, field62;
    s8 field63;
} Game1BFDD0Emitter;

void *func_15130374(void *, u8, s32, u8, s32);
f32 func_150ADA68(void);

void func_151929A4(TimedEffect *arg0) {
    SpriteEffect *result;
    u8 side;
    f32 scale;
    f32 speed;
    Game1BFDD0Emitter emitter;
    Game1BFDD0Packet *packet;
    f32 extra;
    Vec3f *velocity;

    packet = (Game1BFDD0Packet *)(arg0 + 1);
    packet->value += (312.0f + func_150ADA68() * 599.0f) * 0.001f * gFrameTimeStep;
    if ((packet->value > 1.0f) && (func_1515C0F8((void *)packet->owner, (u8 **)&velocity) != 0)) {
        emitter.kind = 0x29;
        emitter.effect = 0xE03;
        emitter.flags = 0x200005;
        emitter.field18 = 0xB0;
        emitter.field19 = 0xA0;
        emitter.field1A = 0x2A;
        emitter.red = 0x40;
        emitter.green = 0xB;
        emitter.blue = 0x6A;
        emitter.field04 = 0;
        emitter.field0C = 0;
        emitter.field10 = 0;
        emitter.alpha = 0xFF;
        emitter.field1C = 0xFF;
        emitter.field60 = 3;
        emitter.field61 = 3;
        emitter.soundFlags = 0xE05;
        emitter.field62 = 0xA;
        emitter.field63 = -1;
        emitter.field1E = 0x14;
        emitter.field20 = 0xC;
        emitter.field22 = 0x23;
        emitter.field54 = 0.0f;
        emitter.field24 = 1.04f;
        extra = 0.95000005f;
        scale = -1.516f;
        do {
            side = func_150ADA20() & 1;
            emitter.lifetime = func_150ADA20() % 31U + 0x14;
            emitter.field1B = func_150ADA20() % 156U + 0x64;
            speed = func_150ADA68() * 150.0f + 100.0f;
            emitter.field28 = speed;
            emitter.field2C = speed;
            if (side != 0) {
                speed = 20.0f;
            } else {
                speed = -20.0f;
            }
            math_polar_to_xy((s16)(packet->owner->facingAngle >> 8), speed, &emitter.x, &emitter.z);
            emitter.x += packet->owner->x_position;
            emitter.z += packet->owner->z_position;
            emitter.y = packet->owner->groundY + 20.0f;
            emitter.soundFlags &= ~0xC0;
            if (func_150ADA20() & 1) {
                emitter.soundFlags |= 0x40;
            }
            if (func_150ADA20() & 1) {
                emitter.soundFlags |= 0x80;
            }
            emitter.velocityX = velocity->x * scale;
            emitter.velocityY = velocity->y * scale;
            emitter.velocityZ = velocity->z * scale;
            result = func_15130374(&emitter, 1, 4, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extra, 4);
            }
            packet->value -= 1.0f;
        } while (packet->value > 1.0f);
    }
}


s32 func_15192D48(struct127 *owner, s16 initialTimer, u8 arg2, s32 group) {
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
