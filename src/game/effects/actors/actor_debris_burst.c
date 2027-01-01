#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_debris_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_narrow_effect_record_cores.md
 */

void *memcpy(void *, const void *, u32);

typedef struct ActorDebrisEmitter {
    void *actor;
    u8 actorKey;
    u8 unk_5[3];
    f32 accumulator;
} ActorDebrisEmitter;

void actor_debris_burst_create(Actor *actor, u8 eventKey, s32 group) {
    ActorDebrisEmitter packet;
    TimedEffect *effect;

    packet.actor = actor;
    packet.actorKey = actor->unique_id;
    packet.accumulator = 0.0f;
    effect = timer_callback_object_create((s16) ((random_u32() % 9U) + 0xF), -1, 0x52, -1, 1, 0x3F, 0xC,
                                          (s32) eventKey, group);
    if (effect != 0) {
        memcpy(effect + 1, &packet, 0xC);
    }
}
f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *display_list_debris_create(void *, f32 *, f32, f32 *, f32 *, f32, f32, u8, s16, u8, s32, u8, s32);

void actor_debris_burst_update(TimedEffect *effect) {
    ActorDebrisEmitter *packet;
    u32 randomYaw;
    s32 heading;
    f32 position[3];
    f32 radius;
    f32 unusedOutput;
    f32 spin[3];
    f32 size;
    f32 spawnPosition[3];
    f32 angles[3];
    f32 velocity[3];
    Actor *owner;
    f32 randomSize;
    f32 speed;

    packet = (ActorDebrisEmitter *)(effect + 1);
    owner = packet->actor;
    if (owner->interaction_state == 0 || owner->unique_id != packet->actorKey) {
        effect->timer = -1;
        return;
    }
    if (owner->jointMatrices != NULL) {
        packet->accumulator += (0.3143f + random_fraction() * 0.58100003f) * gFrameTimeStep;
        if (packet->accumulator > 1.0f) {
            size = (owner->xz_scale + owner->y_scale) * 0.5f;
            heading = (owner->moveAngle >> 8) - 0x40;
            actor_get_collision_cylinder(owner, position, &radius, &unusedOutput);
            spin[1] = 0.0f;
            do {
                randomYaw = random_u32();
                math_spherical_to_vector((s16)((randomYaw % 127U) + heading - 0x3F),
                              (s16)(random_u32() % 31U - 0x32), radius, spawnPosition);
                spawnPosition[1] *= owner->collisionHeightOverRadius;
                spawnPosition[0] += position[0];
                spawnPosition[1] += position[1];
                spawnPosition[2] += position[2];
                angles[0] = random_fraction() * 360.0f;
                angles[1] = random_fraction() * 360.0f;
                angles[2] = random_fraction() * 360.0f;
                speed = random_fraction() * 0.094000004f + 0.051000003f;
                velocity[0] = (spawnPosition[0] - position[0]) * speed;
                velocity[1] = (spawnPosition[1] - position[1]) * speed;
                velocity[2] = (spawnPosition[2] - position[2]) * speed;
                spin[0] = random_fraction() * 18.645f + -9.3225f;
                spin[2] = random_fraction() * 18.645f + -9.3225f;
                randomSize = random_fraction();
                display_list_debris_create(spawnPosition, angles,
                              (randomSize * 0.080000006f + 0.1f) * size,
                              velocity, spin, random_fraction() * 0.324f + -0.563f,
                              0.944854f, 7, random_u32() % 41U + 0x3C,
                              0, 0, effect->eventKey, effect->link.group);
                packet->accumulator -= 1.0f;
            } while (packet->accumulator > 1.0f);
        }
    }
}

void actor_debris_burst_event(s32 effect, s32 event, u8 code) {
    effect_forward_owner_event(event, code, effect + 0x28, effect + 0x2C, effect);
}
