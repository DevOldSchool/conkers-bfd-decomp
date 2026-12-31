#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/liquids/actor_impact_drip.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */


typedef struct ImpactDripParams {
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
} ImpactDripParams;

void *actor_create_impact_drip(Actor *actor, f32 rate, s16 duration, u8 eventKey, s32 group) {
    void *result;
    ImpactDripParams packet;
    s16 timer;

    if (actor == 0) {
        return 0;
    }
    effect_send_actor_event_to_type(0x28, actor, 0x11);
    packet.matrix0 = 0;
    packet.matrix1 = 0;
    packet.actorKey = actor->unique_id;
    timer = duration;
    packet.joint = 1;
    packet.flags = 2;
    packet.actor = actor;
    packet.offsetX = 0.0f;
    packet.offsetY = 0.0f;
    packet.offsetZ = 0.0f;
    packet.radius = 15.400001f;
    packet.rate = rate;
    if (timer != 0) {
        packet.timer = timer;
        packet.flags = 6;
    } else {
        packet.timer = 0x12C;
    }
    packet.emitter = 6;
    packet.updateCallback = -1;
    packet.callbackSet = 5;
    result = blood_drip_create(&packet, 0, eventKey, group);
    return result;
}
