#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/reins.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Offsets of the paired links; the last two are also the ends of a single line.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gReinSlot1RootOffset = { 77.0f, 20.0f, 67.0f };
const Vec3f gReinSlot0RootOffset = { -77.0f, 20.0f, 67.0f };
const Vec3f gReinSlot1HeldOffset = { -6.0f, 0.0f, 0.0f };
const Vec3f gReinSlot0HeldOffset = { 6.0f, 0.0f, 0.0f };
const Vec3f gReinSlot2StartOffset = { -12.0f, 0.0f, 0.0f };
const Vec3f gReinSlot2EndOffset = { 12.0f, 0.0f, 0.0f };
const Vec3f gReinSlot1LooseOffset = { 27.0f, 42.0f, 0.0f };
const Vec3f gReinSlot0LooseOffset = { -27.0f, 42.0f, 0.0f };

void reins_destroy_ropes();

void bzero(void *, s32);
void *memcpy(void *, const void *, u32);
s32 actor_find_by_id(u8, void *);

void reins_create(Actor *actor) {
    s32 id;
    ReinsController packet;
    u8 *object;

    if (actor != 0) {
        packet.actor = actor;
        packet.actorKey = actor->unique_id;
        id = actor_find_by_id(1, actor);
        packet.rider = (Actor *)id;
        packet.riderKey = 1;
        packet.state = 0;
        bzero(packet.effects, 0xC);
        packet.line = 0;
        object = timer_callback_object_create_without_draw_callback(0x12C, -1, 0x16, 0, 0x12, 0x20, 0xFF, 1);
        if (object != 0) {
            memcpy(object + 0x28, &packet, 0x20);
        }
    }
}
s32 reins_get_state();
void reins_create_held_ropes();
void reins_create_loose_ropes();

void reins_update(void *owner) {
    ReinsController *controller;
    Actor *rider;
    Actor *actor;
    u8 previous_state;
    s16 state;

    actor = ((ReinsController *)((TimedEffect *)owner + 1))->actor;
    rider = ((ReinsController *)((TimedEffect *)owner + 1))->rider;
    controller = (ReinsController *)((TimedEffect *)owner + 1);
    if ((actor->interaction_state == 0) || (actor->id == 0xFF) ||
        (actor->unique_id != controller->actorKey) || (rider->interaction_state == 0) ||
        (rider->id == 0xFF) || (rider->unique_id != controller->riderKey)) {
        ((TimedEffect *)owner)->timer = -1;
        return;
    }
    previous_state = controller->state;
    controller->state = reins_get_state(owner);
    if (controller->state != previous_state) {
        reins_destroy_ropes(owner);
        state = controller->state;
        if (state == 1) {
            reins_create_held_ropes(owner);
            state = controller->state;
        }
        if ((state == 2) || (state == 0)) {
            reins_create_loose_ropes(owner);
        }
    }
}
void reins_destroy() {
    reins_destroy_ropes();
}
void reins_destroy_ropes(TimedEffect *controller) {
    u8 i = 0;
    ReinsController *slots = (ReinsController *)(controller + 1);
    void *effect;

    do {
        effect = slots->effects[i];
        if (effect != 0) {
            effect_destroy(effect);
        }
        i++;
    } while (i < 3);

    effect = slots->line;
    if (effect != 0) {
        effect_destroy(effect);
    }
}

void reins_free_later(void *effect) {
    reins_destroy(effect);
    timed_effect_free_later(effect);
}
void reins_free(void *effect) {
    reins_destroy(effect);
    timed_effect_free(effect);
}
s32 reins_get_state(TimedEffect *controller) {
    Actor *owner;
    Actor *rider;

    owner = ((ReinsController *)(controller + 1))->actor;
    rider = ((ReinsController *)(controller + 1))->rider;
    if ((rider->parentIndexPlusOne == ((owner - gActors) + 1)) && (rider->parentJoint == 1)) {
        return 1;
    }
    return 2;
}

typedef struct ReinLineRequest {
    ReinAnchor anchor;
    Vec3f end;
    f32 width;
    TimedEffect *owner;
} ReinLineRequest;

typedef struct HoltenRopeRequest {
    u8 flags;
    u8 unk_1;
    s16 timer;
    Vec3f start;
    Vec3f end;
    s8 primaryCallback;
    s8 secondaryCallback;
    s8 renderCallback;
    u8 unk_1F;
    f32 width;
    s8 updateCallback;
    u8 unk_25[3];
    f32 radius;
    f32 gain;
    f32 stiffness;
    u8 lifecycleCallback;
    u8 unk_35[3];
} HoltenRopeRequest;

void reins_create_held_ropes(void *owner) {
    Actor *rider;
    Actor *mount;
    ReinsController *slots;
    HoltenRopeRequest request;
    ReinRopeLink pair;

    rider = ((ReinsController *)((TimedEffect *)owner + 1))->rider;
    mount = ((ReinsController *)((TimedEffect *)owner + 1))->actor;
    pair.owner = owner;
    pair.slot = 2;
    pair.first.actor = rider;
    pair.first.actorKey = rider->unique_id;
    pair.first.joint = 5;
    pair.first.offset = gReinSlot2StartOffset;
    pair.second.actor = rider;
    pair.second.actorKey = rider->unique_id;
    pair.second.joint = 10;
    pair.second.offset = gReinSlot2EndOffset;
    request.lifecycleCallback = 0;
    request.flags = 0;
    request.timer = 1000;
    request.start.x = rider->x_position;
    request.start.y = rider->y_position;
    request.start.z = rider->z_position;
    request.end.x = rider->x_position;
    request.end.y = rider->y_position;
    request.end.z = rider->z_position;
    request.primaryCallback = 1;
    request.secondaryCallback = 1;
    request.renderCallback = 0;
    request.updateCallback = 3;
    request.width = 5.0f;
    request.radius = 80.0f;
    request.gain = -0.02f;
    request.stiffness = 0.70000005f;
    slots = (ReinsController *)((TimedEffect *)owner + 1);
    slots->effects[2] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[2] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[2])->link, &pair, 0x30U);
    }
    pair.slot = 1;
    pair.first.actor = mount;
    pair.first.actorKey = mount->unique_id;
    pair.first.joint = 5;
    pair.first.offset = gReinSlot1RootOffset;
    pair.second.actor = rider;
    pair.second.actorKey = rider->unique_id;
    pair.second.joint = 5;
    pair.second.offset = gReinSlot1HeldOffset;
    request.start.x = mount->x_position;
    request.start.y = mount->y_position;
    request.start.z = mount->z_position;
    request.end.x = rider->x_position;
    request.end.y = rider->y_position;
    request.end.z = rider->z_position;
    request.renderCallback = 0;
    request.radius = 170.0f;
    slots->effects[1] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[1] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[1])->link, &pair, 0x30U);
    }
    pair.slot = 0;
    pair.first.actor = mount;
    pair.first.actorKey = mount->unique_id;
    pair.first.joint = 5;
    pair.first.offset = gReinSlot0RootOffset;
    pair.second.actor = rider;
    pair.second.actorKey = rider->unique_id;
    pair.second.joint = 10;
    pair.second.offset = gReinSlot0HeldOffset;
    request.start.x = mount->x_position;
    request.start.y = mount->y_position;
    request.start.z = mount->z_position;
    request.end.x = rider->x_position;
    request.end.y = rider->y_position;
    request.end.z = rider->z_position;
    request.renderCallback = 0;
    slots->effects[0] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[0] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[0])->link, &pair, 0x30U);
    }
}

void reins_create_loose_ropes(void *owner) {
    Actor *actor;
    ReinsController *slots;
    HoltenRopeRequest request;
    ReinRopeLink pair;
    ReinLineRequest line;

    actor = ((ReinsController *)((TimedEffect *)owner + 1))->actor;
    pair.owner = owner;
    pair.slot = 1;
    pair.first.actor = actor;
    pair.first.actorKey = actor->unique_id;
    pair.first.joint = 5;
    pair.first.offset = gReinSlot1RootOffset;
    pair.second.actor = actor;
    pair.second.actorKey = actor->unique_id;
    pair.second.joint = 2;
    pair.second.offset = gReinSlot1LooseOffset;
    request.lifecycleCallback = 0;
    request.flags = 0;
    request.timer = 100;
    request.start.x = actor->x_position;
    request.start.y = actor->y_position;
    request.start.z = actor->z_position;
    request.end.x = actor->x_position;
    request.end.y = actor->y_position;
    request.end.z = actor->z_position;
    request.primaryCallback = 1;
    request.secondaryCallback = 1;
    request.renderCallback = 1;
    request.updateCallback = 3;
    request.width = 5.0f;
    request.radius = 180.0f;
    request.gain = -0.01185f;
    request.stiffness = 0.71300006f;
    slots = (ReinsController *)((TimedEffect *)owner + 1);
    slots->effects[1] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[1] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[1])->link, &pair, 0x30U);
    }
    pair.slot = 0;
    pair.first.offset = gReinSlot0RootOffset;
    pair.second.offset = gReinSlot0LooseOffset;
    request.renderCallback = 1;
    slots->effects[0] = holten_rope_create(&request, 0.0015f, 0x30, 0xFF, 0);
    if (slots->effects[0] != NULL) {
        memcpy(&((HoltenRopeEffect *)slots->effects[0])->link, &pair, 0x30U);
    }
    line.anchor.actor = actor;
    line.anchor.actorKey = actor->unique_id;
    line.anchor.joint = 2;
    line.anchor.offset = gReinSlot1LooseOffset;
    line.end = gReinSlot0LooseOffset;
    line.width = 5.0f;
    line.owner = owner;
    slots->line = timer_callback_object_create(0x12C, -1, -1, 0, 0, 0x13, 0x28, 0xFF, 1);
    if (slots->line != NULL) {
        memcpy((TimedEffect *)slots->line + 1, &line, 0x28U);
    }
}
