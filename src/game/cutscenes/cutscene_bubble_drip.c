#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_bubble_drip.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

typedef struct {
    s32 matrix0;
    s32 matrix1;
    u8 actorKey;
    u8 unk_9[3];
    void *actor;
    s8 joint;
    u8 unk_11[3];
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 radius;
    f32 rate;
    s16 timer;
    s8 flags;
    s8 emitter;
    s8 updateCallback;
    s8 callbackSet;
} BubbleDripParams;


void cutscene_create_bubble_drip(Actor *actor, s16 duration, s32 arg2, s32 arg3) {
    BubbleDripParams packet;
    s32 timerFlag;

    packet.matrix0 = 0;
    packet.matrix1 = 0;
    packet.actorKey = actor->unique_id;
    packet.radius = 25.0f;
    packet.rate = 0.26497f;
    packet.actor = actor;
    packet.joint = 1;
    packet.offsetX = 0.0f;
    packet.offsetY = 0.0f;
    packet.offsetZ = 0.0f;
    if (duration == -1) {
        packet.timer = 0x12C;
    } else {
        packet.timer = duration;
    }
    if (duration == -1) {
        timerFlag = 0;
    } else {
        timerFlag = 4;
    }
    packet.flags = timerFlag | 0xA;
    packet.emitter = 7;
    packet.updateCallback = -1;
    packet.callbackSet = 6;
    blood_drip_create(&packet, 0, 0xFF, 0);
}
f32 random_fraction(void);
void *memcpy(void *, const void *, u32);

typedef struct DripBubbleMotion {
    f32 size;
    u8 phase0, phase1, step0, step1;
    f32 amount0, amount1, speed, damping;
    u8 phase2, phase3, step2, step3;
    f32 amount2, amount3, limit;
} DripBubbleMotion;

void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);

void blood_drip_emit_rising_bubble(f32 x, f32 y, f32 z, f32 deltaX,
                  f32 deltaY, f32 deltaZ) {
    SpriteEffectParams burst;
    SpriteEffect *spawned;
    DripBubbleMotion motion;
    burst.position.z = z;
    motion.limit = 1000.0f;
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
    burst.resizeTime = 0;
    burst.resizeRate = 0.0f;
    burst.flags = 0x3207;
    burst.primMode = 5;
    burst.envMode = 5;
    burst.updateCallback = 4;
    burst.expiredCallback = -1;
    burst.position.x = x;
    burst.position.y = y;
    burst.offset.x = 0.0f;
    burst.offset.y = 0.0f;
    burst.offset.z = 0.0f;
    burst.fadeTime = 30;
    burst.fadeRate = 8;
    motion.phase0 = 0;
    motion.phase1 = 0;
    motion.phase2 = 0;
    motion.phase3 = 0;
    burst.velocity.x = -deltaX * 0.2f;
    burst.velocity.y = 0.0f;
    burst.velocity.z = -deltaZ * 0.2f;
    if (random_u32() & 1) burst.flags |= 0x40;
    if (random_u32() & 1) burst.flags |= 0x80;
    burst.timer = random_u32() % 51U + 106;
    burst.alpha = random_u32() % 101U + 100;
    motion.size = burst.halfWidth = burst.halfHeight = random_fraction() * 62.0f + 41.0f;
    motion.step0 = random_u32() % 5U + 4;
    motion.step1 = random_u32() % 5U + 4;
    motion.amount0 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.amount1 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.step2 = random_u32() % 5U + 4;
    motion.step3 = random_u32() % 5U + 4;
    motion.amount2 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    motion.amount3 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    burst.gravity = (random_fraction() * 60.0f + 21.0f) * 0.001f;
    spawned = sprite_effect_create_default(&burst, 2, 0x28);
    if (spawned != NULL) memcpy(spawned + 1, &motion, 0x28);
}
