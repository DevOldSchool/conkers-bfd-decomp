#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/ui/aim_marker.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_secondary_stream_families.md
 */

void aim_marker_destroy_children(TimedEffect *arg0);

void aim_marker_request_removal(Actor *actor) {
    EffectOwner owner;

    owner.actor = actor;
    owner.actorKey = actor->unique_id;
    timed_effect_send_event(&owner, 0x3E);
}

typedef struct AimMarkerState {
    EffectOwner owner;
    SpriteEffect *children[2];
    ShotPath contact;
    u8 active;
    u8 unk_75[3];
} AimMarkerState;

void *memcpy(void *, const void *, u32);

typedef struct AimMarkerObject {
    TimedEffect effect;
    AimMarkerState state;
} AimMarkerObject;

void *aim_marker_create(Actor *owner) {
    AimMarkerState spawn;
    AimMarkerObject *result;
    u8 i;

    spawn.owner.actor = owner;
    spawn.owner.actorKey = owner->unique_id;
    for (i = 0; i < 2; i++) {
        spawn.children[i] = 0;
    }
    spawn.active = 0;
    result = timer_callback_object_create(300, -1, 0x43, -1, 0, 0x37, 0x78, 255, 1);
    if (result != 0) {
        AimMarkerState *target = &result->state;

        memcpy(target, &spawn, sizeof(spawn));
        // RULE-EXCEPTION: block, descriptor is scoped after the spawn copy so addiu $s0,$sp,0x3C stays at 0x150F6E90; declared in the if body scores 600
        {
            SpriteEffectParams descriptor;

            descriptor.modes = 0x4417;
            descriptor.geometrySet = 0x200004;
            descriptor.geometryClear = 0;
            descriptor.timer = 300;
            descriptor.frame = 0;
            descriptor.frameSpeed = 0;
            descriptor.red = 255;
            descriptor.green = 255;
            descriptor.blue = 255;
            descriptor.colorAlpha = 255;
            descriptor.intensity = 255;
            descriptor.halfHeight = 1511.0f;
            descriptor.halfWidth = 1511.0f;
            descriptor.position = gVectorZero;
            descriptor.offset = gVectorZero;
            descriptor.velocity = gVectorZero;
            descriptor.fadeTime = 1;
            descriptor.fadeRate = 255;
            descriptor.resizeTime = 1;
            descriptor.flags = 0x64C000;
            descriptor.primMode = 8;
            descriptor.envMode = 6;
            descriptor.updateCallback = -1;
            descriptor.expiredCallback = -1;
            descriptor.drawCallback = 3;
            descriptor.callbackSet = 0;
            descriptor.visibility = 0;
            descriptor.viewMask = 255;
            descriptor.minSize = 10;
            descriptor.texture = 100;
            descriptor.red2 = 0;
            descriptor.green2 = 0;
            descriptor.blue2 = 255;
            descriptor.alpha = 255;
            descriptor.gravity = 0.0f;
            descriptor.resizeRate = 1.0f;
            descriptor.maxSize = 20.0f;
            target->children[0] = sprite_effect_create_with_ground(&descriptor, 1, 0, 0,
                result->effect.eventKey, result->effect.link.group);
            descriptor.red2 = 255;
            descriptor.green2 = 0;
            descriptor.blue2 = 0;
            descriptor.alpha = 255;
            target->children[1] = sprite_effect_create_with_ground(&descriptor, 1, 0, 0,
                result->effect.eventKey, result->effect.link.group);
        }
    }
    return result;
}

void actor_get_aim_vectors(Actor *, void *, void *, void *, f32);
void shot_cast_ray(Actor *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void aim_marker_update(struct TimedEffectClock *marker) {
    AimMarkerState *state;
    Actor *owner;
    struct {
        Vec3f copied;
        Vec3f position;
    } work;

    owner = ((AimMarkerObject *)marker)->state.owner.actor;
    state = &((AimMarkerObject *)marker)->state;
    if (owner->interaction_state == 0 || owner->unique_id != state->owner.actorKey) {
        ((AimMarkerObject *)marker)->effect.timer = -1;
        return;
    }
    if (gCutsceneState[0] == 1) {
        if (state->children[0] != 0 && state->children[1] != 0) {
            state->children[0]->drawCallback = 3;
            state->children[1]->drawCallback = 3;
        }
    } else {
        work.position.x = owner->x_position;
        work.position.y = owner->y_position + 46.0f;
        work.position.z = owner->z_position;
        actor_get_aim_vectors(owner, gAimMarkerRayDirection, NULL, NULL, 0.0f);
        gAimMarkerRayDirection[0] *= 0.001f;
        gAimMarkerRayDirection[1] *= 0.001f;
        gAimMarkerRayDirection[2] *= 0.001f;
        shot_cast_ray(owner, work.position.x, work.position.y, work.position.z,
            gAimMarkerRayDirection[0], gAimMarkerRayDirection[1], gAimMarkerRayDirection[2], &state->contact,
            5000.0f, 0, 0, 1, -1, 0, 0);
        state->active |= 1;
        if (state->children[0] != 0 && state->children[1] != 0) {
            if (state->contact.type == 0) {
                state->children[1]->drawCallback = 3;
                state->children[0]->drawCallback = state->children[1]->drawCallback;
                return;
            }
            work.copied = state->contact.hit;
            state->children[1]->position = work.copied;
            state->children[0]->position = work.copied;
            if (state->contact.type == 1) {
                state->children[0]->drawCallback = -1;
                state->children[1]->drawCallback = 3;
                return;
            }
            if (actor_get_view_opacity(state->contact.actor, 0) < 255) {
                state->children[0]->drawCallback = -1;
                state->children[1]->drawCallback = 3;
                return;
            }
            actor_request_tint(state->contact.actor, 255, 0, 0, 127, 0, 16);
            state->children[0]->drawCallback = 3;
            state->children[1]->drawCallback = -1;
        }
    }
}
void effect_forward_owner_event(s32, u8, s32, s32, s32);

void aim_marker_event(TimedEffect *marker, EffectEvent *event, u8 code) {
    EffectOwner *owner;

    owner = (EffectOwner *)(marker + 1);
    if (code == 0x3E) {
        if (event->subject.address == (s32)owner->actor) {
            goto hit;
        }
        if (event->unk_04.key == owner->actorKey) {
        hit:
            effect_destroy(marker);
        }
    } else {
        effect_forward_owner_event((s32) event, code, (s32) &owner->actor, (s32) &owner->actorKey, (s32) marker);
    }
}
/* Call context: actor_detach_effect: unique active project prototype */

void aim_marker_destroy_children(TimedEffect *marker) {
    s32 index;
    SpriteEffect *child;
    AimMarkerState *state;

    state = (AimMarkerState *)(marker + 1);
    index = 0;
    do {
        child = state->children[index];
        if (child != 0) {
            effect_destroy(child);
        }
        index++;
        index &= 0xFF;
    } while (index < 2);
    actor_detach_effect(marker, state->owner.actor);
}
void aim_marker_free_later(void *marker) {
    aim_marker_destroy_children(marker);
    timed_effect_free_later(marker);
}
void aim_marker_free(void *marker) {
    aim_marker_destroy_children(marker);
    timed_effect_free(marker);
}
