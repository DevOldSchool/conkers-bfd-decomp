#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/haunted_house_and_target_rings.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

/* Two joint-space points of the effect of target_rings_update: where it starts,
 * and a second point that gives its direction. target_ring_beam_update
 * also reads the first.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gTargetRingOrigin = { 0.0f, 24.0f, 11.0f };
const Vec3f gTargetRingDirectionPoint = { 0.0f, 71.0f, 9.0f };

void sound_play_at_actor_overlap(u16, void *, s32, s16, u16);
void actor_remove(u8 *, s32);
void player_die(void *, s32);
void *actor_find_by_id(u8);
void actor_burst_into_parts(Actor *, u8, u8, u8, u8, u8, u8, s32);
void actor_hide_body(u8 *);

void level_w3_haunted_house_update(s32 arg0) {
    PlacedObject *resource;
    s32 i;
    s32 index;
    Actor *actor;

    // RULE-EXCEPTION: two spellings of the player target pointer, the reference loads gFirstActorExtension twice (0x150F2A84 lw $t6 and 0x150F2A94 lw $t7); one spelling shares the load and scores 3065
    if (gActors[0].extension != NULL) {
        if (gFirstActorExtension->deathStage == 0) {
            for (i = 0; i < 2; i++) {
                resource = placed_object_find_by_id(0xFA - i);
                index = resource - gPlacedObjects;
                if (gPlacedObjectContactMasks[index] & 1) {
                    if (gFirstActorCarriedActor != 0) {
                        actor_remove((u8 *)&gActors[gFirstActorCarriedActor - 100], 0);
                    }
                    gFirstActorHealth = 0;
                    actor_burst_into_parts(gActors, 0, 0, 1, 1, 0, 0xFF, 1);
                    sound_play_at_actor_overlap(0x627, gActors, 0x6D60, 0x1F4, 0x3E8);
                    actor_hide_body((u8 *)gActors);
                    player_die(gActors, 6);
                    break;
                }
            }
            actor = actor_find_by_id(0xE);
            // RULE-EXCEPTION: reuse, i holds the scroll after the loop; the reference keeps both in $s0 (0x150F2AA4 or $s0,$zero,$zero; 0x150F2C0C lw $s0,0x2E4($v0)) with five saved registers; a separate scroll local scores 1393 (extra $s5), holding it in resource 1393, in index 1853
            if (actor != NULL) {
                i = actor->unk2E4.w;
            } else {
                i = 0;
            }
            texture_scroll_set_speed(gHauntedHouseScrollHandles[0], i, 0);
            texture_scroll_set_speed(gHauntedHouseScrollHandles[1], 0, -i);
            texture_scroll_set_speed(gHauntedHouseScrollHandles[2], i, 0);
            texture_scroll_set_speed(gHauntedHouseScrollHandles[3], -i, 0);
        }
    }
}
void *memcpy(void *, const void *, u32);
typedef struct TargetRingEmitterInit {
    void *owner;
    u8 actorKey;
    s8 previousTargetIndex;
    u8 unk_6[2];
    f32 pending;
    s8 count;
    u8 unk_D[3];
} TargetRingEmitterInit;

void actor_start_effect_target_rings(Actor *owner) {
    TargetRingEmitterInit packet;
    TimedEffect *timer;

    packet.owner = owner;
    packet.actorKey = owner->unique_id;
    packet.previousTargetIndex = 0;
    packet.count = 0;
    packet.pending = 0.0f;
    timer = timer_callback_object_create(0x12C, -1, 0x5C, -1, 0, 0x44, 0x10, 0xFF, 1);
    if (timer != 0) {
        memcpy(timer + 1, &packet, 0x10);
    }
}
typedef struct TargetRingState {
    Actor *owner;
    u8 actorKey;
    f32 age;
    f32 duration;
    f32 scale;
    f32 alpha;
    f32 fadeCoefficient;
    Vec3f widthAxis;
    Vec3f heightAxis;
} TargetRingState;

typedef struct TargetRingEmitter {
    Actor *target;
    u8 actorKey;
    u8 previousTargetIndex;
    u8 unk_6[2];
    f32 pending;
    s8 count;
} TargetRingEmitter;

typedef struct TargetRingTimer {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D;
    s16 timer;
    u8 unk_10[0x28 - 0x10];
    TargetRingEmitter emitter;
} TargetRingTimer;

void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void matrix_transform_offsets(const f32 **, f32 **, s32, s32);
s32 vector_get_perpendiculars(void *, void *, void *);
f32 random_fraction(void);

void target_rings_update(TargetRingTimer *timer) {
    TargetRingEmitter *emitter;
    Actor *target;
    BeamEffectParams spawn;
    TargetRingState packet;
    BeamEffect *result;

    emitter = &timer->emitter;
    if (gCutsceneState[0] == 1) {
        return;
    }
    target = emitter->target;
    if (target->interaction_state == 0 || target->unique_id != emitter->actorKey) {
        timer->timer = -1;
        return;
    }
    if (emitter->previousTargetIndex != target->scriptTarget) {
        if (target->scriptTarget != 0) {
            emitter->count = 3;
            emitter->pending = 0.0f;
        }
    }
    emitter->previousTargetIndex = target->scriptTarget;
    if (target->scriptTarget) {
        actor_request_tint(&gActors[target->scriptTarget], 0xFF, 0, 0, 0x50, 0, 0xF);
    }
    if (target->jointMatrices != 0 && emitter->count > 0) {
        emitter->pending += 0.148f * gFrameTimeStep;
        if (emitter->pending > 1.0f) {
            do {
                packet.owner = target;
                packet.actorKey = target->unique_id;
                packet.age = 0.0f;
                packet.duration = random_fraction() * 6.0f + 13.0f;
                packet.scale = 58.14f;
                packet.alpha = random_fraction() * 40.0f + 60.0f;
                packet.fadeCoefficient = packet.alpha / (packet.duration * packet.duration);
                {
                    const f32 *srcs[2];
                    f32 *dsts[2];
                    Vec3f dir;

                    srcs[0] = &gTargetRingOrigin.x;
                    srcs[1] = &gTargetRingDirectionPoint.x;
                    dsts[0] = &spawn.position.x;
                    dsts[1] = &dir.x;
                    matrix_transform_offsets(srcs, dsts, (s32)&target->jointMatrices[15], 2);
                    dir.x -= spawn.position.x;
                    dir.y -= spawn.position.y;
                    dir.z -= spawn.position.z;
                    if (vector_get_perpendiculars(&dir, &packet.widthAxis, &packet.heightAxis) == 0) {
                        return;
                    }
                    spawn.alpha = packet.alpha;
                    spawn.texture = 0x79;
                    spawn.callbackSet = 0xC;
                    spawn.modes = 0x4405;
                    spawn.timer = 0x12C;
                    spawn.frame = 0;
                    spawn.frameSpeed = 0;
                    spawn.red = 0xD5;
                    spawn.green = 0xDB;
                    spawn.blue = 0xFF;
                    spawn.colorAlpha = 0xFF;
                    spawn.height = 0.0f;
                    spawn.width = 0.0f;
                    spawn.unk_28 = gVectorZero;
                    spawn.unk_34.x = 1.0f;
                    spawn.unk_34.y = 1.0f;
                    spawn.unk_34.z = 1.0f;
                    spawn.flags = 0x4EC0000;
                    spawn.intensity = 0xFF;
                    spawn.unk_46 = 0;
                    spawn.unk_47 = 6;
                    spawn.visibility = 0;
                    spawn.viewMask = 0xFF;
                    spawn.groundMaterial = 0;
                    spawn.fadeTime = 1;
                    spawn.fadeRate = 0xFF;
                    result = beam_effect_create_with_colors(&spawn, (s32)&gBeamDefaultColors, 0x26, 0, 0, 0x25, 0, 0, 0, 0x34,
                        timer->eventKey, timer->group);
                    if (result != NULL) {
                        memcpy(result + 1, &packet, 0x34);
                    }
                }
                emitter->pending -= 1.0f;
                emitter->count--;
            } while (emitter->pending > 1.0f && emitter->count > 0);
        }
    }
}
void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void target_rings_event(s32 timer, s32 event, u8 eventId) {
    effect_follow_owner_event(event, eventId, timer + 0x28, timer + 0x2C, timer);
}
void target_ring_beam_event(s32 beam, s32 event, u8 eventId) {
    effect_follow_owner_event(event, (s32) eventId, beam + 0x110, beam + 0x114, beam);
}
void matrix_transform_offset(const f32 *, f32 *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 target_ring_beam_update(BeamEffect *beam) {
    Actor *actor;
    TargetRingState *state;
    f32 scale;

    actor = ((TargetRingState *)(beam + 1))->owner;
    state = (TargetRingState *)(beam + 1);
    if (actor->interaction_state == 0 || actor->unique_id != state->actorKey ||
        actor->jointMatrices == 0) {
        return 0;
    }
    matrix_transform_offset(&gTargetRingOrigin.x, &beam->position.x, (s32)&actor->jointMatrices[15]);
    scale = state->scale * sqrtf(state->age);
    beam->height = scale;
    beam->width = scale;
    beam->alpha = (s8)(u32)(state->alpha -
        ((state->fadeCoefficient * state->age) * state->age));
    state->age += gFrameTimeStep;
    if (state->duration < state->age) {
        return 0;
    }
    return 1;
}
s32 beam_effect_build_axis_vertices(s32, s32, s32, s16);

void target_ring_beam_vertices(s32 beam, s16 view) {
    beam_effect_build_axis_vertices(beam, beam + 0x12C, beam + 0x138, view);
}
