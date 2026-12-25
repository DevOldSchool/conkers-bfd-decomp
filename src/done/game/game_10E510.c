#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_10E510.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_timed_actor_emitter.md
 */

/* Two placed objects that give off smoke or steam: the object id of each (func_150E1060) and two points in the object's own space (func_150E114C), the second of which gives the direction the particles move in.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_800A0FE0[2] = { 247, 246 };
const f32 D_800A0FE4[2][3] = { { -26.08121f, 28.21353f, 482.1082f }, { 22.96786f, 28.15965f, 437.60574f } };
const f32 D_800A0FFC[2][3] = { { -25.56817f, 28.21346f, 536.2602f }, { 22.96786f, 80.0f, 480.60574f } };

typedef struct Game10E510Object1060 {
    u8 pad0[0x10];
    s16 field_10;
    u8 pad12[2];
    s16 field_14;
} Game10E510Object1060;

typedef struct Game10E510Payload1060 {
    u8 index;
    u8 pad1[3];
    Game10E510Object1060 *object;
    s32 value;
    f32 zero;
} Game10E510Payload1060;

void *func_10022EC0(void *, const void *, u32);
void func_1510F800(s32);
s32 func_1510FD20(s32, s32);

s32 func_150E1060(u8 arg0, u8 arg1, s32 arg2) {
    TimedEffect *result;
    Game10E510Payload1060 payload;

    if (arg0 < 0) {
        return 0;
    }
    if (arg0 >= 2) {
        return 0;
    }
    payload.index = arg0;
    payload.object = func_151149AC(D_800A0FE0[arg0]);
    if (payload.object == 0) {
        return 0;
    }
    func_1510F800(0);
    payload.value = func_1510FD20(payload.object->field_10, payload.object->field_14);
    payload.zero = 0.0f;
    result = func_15149130(0x12C, -1, 0x1F, -1, 0, 0x1F, 0x10, arg1, arg2);
    if (result != 0) {
        func_10022EC0(result + 1, &payload, 0x10U);
    }
    return (s32)result;
}
typedef struct Game10E510Descriptor {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 lifetime;
    s32 frame;
    s32 frameSpeed;
    u8 color14[4];
    u8 color18[4];
    u8 intensity;
    s8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    f32 position[3];
    f32 offset[3];
    f32 velocity[3];
    f32 gravity;
    u32 flags;
    s32 visibility;
    s8 field60;
    s8 field61;
    s8 updateCallback;
    s8 expiredCallback;
    s8 drawCallback;
    s8 callbackSet;
    u8 pad66[0xA];
} Game10E510Descriptor;

f32 func_150ADA68(void);
void func_15145CD0(Game10E510Object1060 *, f32 **, f32 **, s32);
void *func_15130374(void *, u8, s32, u8, s32);

void func_150E114C(TimedEffect *arg0) {
    Game10E510Payload1060 *payload;
    s32 i;
    s16 mask;
    Game10E510Descriptor descriptor;
    f32 extra;
    f32 offset[3];

    payload = (Game10E510Payload1060 *)(arg0 + 1);
    payload->zero += (204.0f + func_150ADA68() * 159.0f) * 0.001f * D_800BE9A4;
    if (payload->zero > 1.0f) {
        i = 0;
        mask = 0;
        for (; i <= D_80082FA0; i++) {
            mask |= 1 << i;
        }
        if (!(((s16 *)payload->value)[1] & mask)) {
            do {
                payload->zero -= 1.0f;
            } while (payload->zero > 1.0f);
            return;
        }
        {
            f32 *sources[2];
            f32 *targets[2];

            descriptor.texture = 0x29;
            descriptor.modes = 0x4403;
            descriptor.geometrySet = 0x200005;
            descriptor.fadeTime = 0x21;
            descriptor.fadeRate = 7;
            descriptor.flags = 0x1CE05;
            descriptor.field60 = 6;
            descriptor.field61 = 8;
            descriptor.updateCallback = 0x10;
            descriptor.expiredCallback = -1;
            descriptor.geometryClear = 0;
            descriptor.frame = 0;
            descriptor.frameSpeed = 0;
            descriptor.gravity = 0.0f;
            descriptor.drawCallback = -1;
            descriptor.callbackSet = 0;
            descriptor.field22 = 0x27;
            descriptor.color14[0] = 0xDD;
            descriptor.color14[1] = 0xD3;
            descriptor.color14[2] = 0xCD;
            descriptor.color14[3] = 0xFF;
            descriptor.color18[0] = 0x57;
            descriptor.color18[1] = 0x55;
            descriptor.color18[2] = 0x5A;
            descriptor.intensity = 0xFF;
            extra = 0.962339f;
            descriptor.field24 = 1.011462f;
            sources[0] = D_800A0FE4[payload->index];
            sources[1] = D_800A0FFC[payload->index];
            targets[0] = descriptor.position;
            targets[1] = offset;
            func_15145CD0(payload->object, sources, targets, 2);
            offset[0] -= descriptor.position[0];
            offset[1] -= descriptor.position[1];
            offset[2] -= descriptor.position[2];
        }
        do {
            SpriteEffect *object;
            s32 second;
            f32 size;
            f32 speed;

            descriptor.flags &= ~0xC0;
            second = (func_150ADA20() & 1) ? 0x80 : 0;
            descriptor.flags |= ((func_150ADA20() & 1) ? 0x40 : 0) | second;
            descriptor.offset[0] = 0.0f;
            descriptor.offset[1] = 0.0f;
            descriptor.offset[2] = 0.0f;
            descriptor.color18[3] = 0xFF;
            descriptor.lifetime = (func_150ADA20() % 17U) + 0x32;
            size = func_150ADA68() * 165.0f + 357.0f;
            descriptor.halfWidth = size;
            descriptor.halfHeight = size;
            speed = (func_150ADA68() * 195.0f + 356.0f) * 0.001f;
            descriptor.velocity[0] = offset[0] * speed;
            descriptor.velocity[1] = offset[1] * speed;
            descriptor.velocity[2] = offset[2] * speed;
            object = func_15130374(&descriptor, 1, 4, arg0->unk_0C, arg0->link.group);
            if (object != NULL) {
                func_10022EC0(object + 1, &extra, 4);
            }
            payload->zero -= 1.0f;
        } while (payload->zero > 1.0f);
    }
}
