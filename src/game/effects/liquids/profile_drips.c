#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/profile_drips.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_secondary_stream_families.md
 */

typedef struct ProfileDripParams {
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
    u8 unk_2E[2];
} ProfileDripParams;

typedef struct ProfileDripActor {
    u8 unk_0[0x3B];
    u8 uniqueId;
} ProfileDripActor;

s32 actor_get_fragment_effect_profile_index(void *);
void *memcpy(void *, const void *, u32);

void *actor_create_profile_drip(ProfileDripActor *actor, u8 eventKey, s32 group) {
    BloodDripEffect *result;
    ProfileDripParams packet;
    s8 kind[1];
    s32 profile;

    if (actor == 0) {
        return 0;
    }
    profile = actor_get_fragment_effect_profile_index(actor);
    if (profile == 0x63) {
        return 0;
    }
    if (gFragmentProfiles[profile].variant == 2) {
        return 0;
    }
    effect_send_actor_event_to_type(0x28, (Actor *)actor, 0x16);
    packet.matrix0 = 0;
    packet.matrix1 = 0;
    packet.actorKey = actor->uniqueId;
    packet.offsetX = 0.0f;
    packet.offsetY = -27.0f;
    packet.offsetZ = 16.0f;
    packet.radius = 15.0f;
    packet.rate = 0.448f;
    packet.joint = 2;
    packet.flags = 6;
    packet.actor = actor;
    packet.timer = (random_u32() % 21U) + 0x28;
    packet.emitter = 8;
    packet.updateCallback = -1;
    packet.callbackSet = 7;
    if (gFragmentProfiles[profile].variant == 1) {
        kind[0] = 1;
    } else {
        kind[0] = 0;
    }
    result = blood_drip_create(&packet, 1, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, kind, 1);
    }
    return result;
}
void profile_drip_create_drop(f32 *, f32, f32, f32, s32, s32);

void blood_drip_emit_profile_drop(f32 x, f32 y, f32 z, f32 deltaX, f32 deltaY, f32 deltaZ, BloodDripEffect *drip) {
    f32 position[3];

    position[0] = x;
    position[1] = y;
    position[2] = z;
    profile_drip_create_drop(position, deltaX, deltaY, deltaZ, *(u8 *)(drip + 1), drip->eventKey);
}
f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8,
                   f32, f32, u8, s32, u8, u8, s32, s32);
void profile_drip_create_drop(f32 *position, f32 deltaX, f32 deltaY, f32 deltaZ, s32 kind,
                   s32 eventKey) {
    f32 factor = 0.20500001f;
    f32 velocity[3];

    velocity[0] = -deltaX * factor;
    velocity[1] = -deltaY * factor;
    velocity[2] = -deltaZ * factor;
    liquid_drop_create(position, velocity, (u8)kind,
                   (random_fraction() * 0.497f) + -1.0f,
                   (random_u32() % 31U) + 0x14,
                   (random_u32() % 101U) + 0x9B,
                   (random_fraction() * 152.0f) + 109.0f,
                   random_u32() & 1, 1.7f, 1.7f,
                   0, 0, 1, 0, (u8)eventKey, 1);
}
