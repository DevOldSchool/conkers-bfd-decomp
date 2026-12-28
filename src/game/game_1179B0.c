#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1179B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

typedef struct {
    s32 field0;
    s32 field4;
    u8 field8;
    u8 pad9[3];
    void *fieldC;
    s8 field10;
    u8 pad11[3];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    s16 field28;
    s8 field2A;
    s8 field2B;
    s8 field2C;
    s8 field2D;
} Game1179B0Packet;


void func_150EA500(Actor *arg0, s16 arg1, s32 arg2, s32 arg3) {
    Game1179B0Packet packet;
    s32 mode;

    packet.field0 = 0;
    packet.field4 = 0;
    packet.field8 = arg0->unique_id;
    packet.field20 = 25.0f;
    packet.field24 = 0.26497f;
    packet.fieldC = arg0;
    packet.field10 = 1;
    packet.field14 = 0.0f;
    packet.field18 = 0.0f;
    packet.field1C = 0.0f;
    if (arg1 == -1) {
        packet.field28 = 0x12C;
    } else {
        packet.field28 = arg1;
    }
    if (arg1 == -1) {
        mode = 0;
    } else {
        mode = 4;
    }
    packet.field2A = mode | 0xA;
    packet.field2B = 7;
    packet.field2C = -1;
    packet.field2D = 6;
    blood_drip_create(&packet, 0, 0xFF, 0);
}
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);

typedef struct Game1179B0BurstMotion {
    f32 size;
    u8 mode0, mode1, count0, count1;
    f32 amount0, amount1, speed, damping;
    u8 mode2, mode3, count2, count3;
    f32 amount2, amount3, sourceScale;
} Game1179B0BurstMotion;

void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);

void func_150EA5CC(f32 arg0, f32 arg1, f32 arg2, f32 arg3,
                  f32 arg4, f32 arg5) {
    SpriteEffectParams burst;
    SpriteEffect *spawned;
    Game1179B0BurstMotion motion;
    burst.position.z = arg2;
    motion.sourceScale = 1000.0f;
    motion.speed = 4.0f;
    motion.damping = 0.25f;
    burst.texture = 0x2F;
    burst.modes = 0xC01;
    burst.geometrySet = 0x200005;
    burst.geometryClear = 0;
    burst.blue2 = 0;
    burst.green2 = 0;
    burst.red2 = 0;
    burst.colorAlpha = 0;
    burst.blue = 0;
    burst.green = 0;
    burst.red = 0;
    burst.frameSpeed = 0;
    burst.frame = 0;
    burst.intensity = 0xFF;
    burst.unk_22 = 0;
    burst.unk_24 = 0.0f;
    burst.flags = 0x3207;
    burst.unk_60 = 5;
    burst.unk_61 = 5;
    burst.updateCallback = 4;
    burst.expiredCallback = -1;
    burst.position.x = arg0;
    burst.position.y = arg1;
    burst.offset.x = 0.0f;
    burst.offset.y = 0.0f;
    burst.offset.z = 0.0f;
    burst.fadeTime = 30;
    burst.fadeRate = 8;
    motion.mode0 = 0;
    motion.mode1 = 0;
    motion.mode2 = 0;
    motion.mode3 = 0;
    burst.velocity.x = -arg3 * 0.2f;
    burst.velocity.y = 0.0f;
    burst.velocity.z = -arg5 * 0.2f;
    if (random_u32() & 1) burst.flags |= 0x40;
    if (random_u32() & 1) burst.flags |= 0x80;
    burst.timer = random_u32() % 51U + 106;
    burst.alpha = random_u32() % 101U + 100;
    motion.size = burst.halfWidth = burst.halfHeight = random_fraction() * 62.0f + 41.0f;
    motion.count0 = random_u32() % 5U + 4;
    motion.count1 = random_u32() % 5U + 4;
    motion.amount0 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.amount1 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.count2 = random_u32() % 5U + 4;
    motion.count3 = random_u32() % 5U + 4;
    motion.amount2 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    motion.amount3 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    burst.gravity = (random_fraction() * 60.0f + 21.0f) * 0.001f;
    spawned = sprite_effect_create_default(&burst, 2, 0x28);
    if (spawned != NULL) memcpy(spawned + 1, &motion, 0x28);
}
