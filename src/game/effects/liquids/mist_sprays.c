#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/liquids/mist_sprays.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

void *blood_spray_create(void *, s32);

void actor_create_paired_mist_sprays(u8 *actor, s16 lifetime, s32 arg2, s32 arg3) {
    struct {
        u8 actorKey;
        u8 unk_1[3];
        void *owner;
        s8 joint;
        u8 unk_9[3];
        f32 startX;
        f32 startY;
        f32 startZ;
        f32 endX;
        f32 endY;
        f32 endZ;
        s8 cycleFlags;
        u8 unk_25;
        s16 onTime;
        s16 offTime;
        s16 timer;
        u8 unk_2C[2];
        s8 cycleCallback;
        s8 shapeCallback;
        s8 scaleCallback;
        u8 unk_31[3];
        f32 rate;
        s8 callbackSet;
        s8 updateCallback;
    } effect;

    if (actor != 0) {
        effect_send_actor_event_to_type(0x29, (Actor *)actor, 0x12);
        effect.actorKey = actor[0x3B];
        effect.joint = 0xD;
        effect.cycleFlags = 0;
        effect.cycleCallback = -1;
        effect.shapeCallback = 1;
        effect.scaleCallback = -1;
        effect.callbackSet = 2;
        effect.updateCallback = -1;
        effect.owner = actor;
        effect.startY = 0.0f;
        effect.endY = 0.0f;
        effect.startZ = 34.0f;
        effect.endZ = 34.0f;
        effect.startX = 2.0f;
        effect.endX = -15.0f;
        effect.rate = 0.47200003f;
        if (lifetime != 0) {
            effect.timer = lifetime;
            effect.cycleFlags = 2;
        } else {
            effect.timer = 0x12C;
        }
        effect.onTime = (random_u32() % 66U) + 0x23;
        effect.offTime = (random_u32() % 26U) + 0x19;
        blood_spray_create(&effect, 0);
        effect.joint = 0xC;
        effect.startZ = 34.0f;
        effect.endZ = 34.0f;
        effect.startX = -2.0f;
        effect.startY = 0.0f;
        effect.endY = 0.0f;
        effect.endX = 15.0f;
        effect.onTime = (random_u32() % 66U) + 0x23;
        effect.offTime = (random_u32() % 26U) + 0x19;
        blood_spray_create(&effect, 0);
    }
}
f32 random_fraction(void);
void *liquid_mist_create(u8, void *, f32 *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);

void blood_spray_emit_axis_mist(f32 *start, f32 *end, s32 startVelocity, s32 endVelocity, s32 age,
                    u8 *spray) {
    f32 velocity[3];
    s16 duration;
    s32 alpha;
    f32 gravityRoll;
    f32 scaleRoll;
    f32 sizeRoll;

    velocity[0] = (end[0] - start[0]) * 0.407f;
    velocity[1] = (end[1] - start[1]) * 0.407f;
    velocity[2] = (end[2] - start[2]) * 0.407f;
    duration = (random_u32() % 31U) + 0x2A;
    sizeRoll = random_fraction();
    scaleRoll = random_fraction();
    gravityRoll = random_fraction();
    alpha = (random_u32() % 101U) + 0x9B;
    liquid_mist_create(0, start, velocity, (sizeRoll * 70.0f) + 30.0f,
                   (scaleRoll * 0.020000001f) + 1.0400001f, 1.0f,
                   (gravityRoll * 0.194f) + -0.35000002f,
                   duration, alpha, duration,
                   0xFF / duration, 1, spray[0xC], spray[1]);
}
