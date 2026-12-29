#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_11FF10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

/* Two joint-space points of the effect of target_rings_update: where it starts, and a second point that gives its direction. func_150F3214 also reads the first.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A1950 = { 0.0f, 24.0f, 11.0f };
const Vec3f D_800A195C = { 0.0f, 71.0f, 9.0f };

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

    // RULE-EXCEPTION: two spellings of the player target pointer, the reference loads D_800CC5EC twice (0x150F2A84 lw $t6 and 0x150F2A94 lw $t7); one spelling shares the load and scores 3065
    if (gActors[0].extension != NULL) {
        if (D_800CC5EC->deathStage == 0) {
            for (i = 0; i < 2; i++) {
                resource = placed_object_find_by_id(0xFA - i);
                index = resource - gPlacedObjects;
                if (gPlacedObjectContactMasks[index] & 1) {
                    if (D_800CC40C != 0) {
                        actor_remove((u8 *)&gActors[D_800CC40C - 100], 0);
                    }
                    D_800CC49A = 0;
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
typedef struct Game11FF10F2C8CPacket {
    void *owner;
    u8 type;
    s8 field5;
    u8 pad6[2];
    f32 value;
    s8 fieldC;
    u8 padD[3];
} Game11FF10F2C8CPacket;

void actor_start_effect_target_rings(Actor *owner) {
    Game11FF10F2C8CPacket packet;
    TimedEffect *temp_v0;

    packet.owner = owner;
    packet.type = owner->unique_id;
    packet.field5 = 0;
    packet.fieldC = 0;
    packet.value = 0.0f;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x5C, -1, 0, 0x44, 0x10, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0x10);
    }
}
typedef struct Game11FF10Packet {
    Actor *owner;
    u8 type;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 alpha;
    f32 field18;
    Vec3f field1C;
    Vec3f field28;
} Game11FF10Packet;

typedef struct Game11FF10Emitter {
    Actor *target;
    u8 type;
    u8 field5;
    u8 pad6[2];
    f32 timer;
    s8 count;
} Game11FF10Emitter;

typedef struct Game11FF10Owner {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD;
    s16 fieldE;
    u8 pad10[0x28 - 0x10];
    Game11FF10Emitter emitter;
} Game11FF10Owner;

void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
s32 vector_get_perpendiculars(void *, void *, void *);
f32 random_fraction(void);

void target_rings_update(Game11FF10Owner *arg0) {
    Game11FF10Emitter *emitter;
    Actor *target;
    BeamEffectParams spawn;
    Game11FF10Packet packet;
    BeamEffect *result;

    emitter = &arg0->emitter;
    if (gCutsceneState[0] == 1) {
        return;
    }
    target = emitter->target;
    if (target->interaction_state == 0 || target->unique_id != emitter->type) {
        arg0->fieldE = -1;
        return;
    }
    if (emitter->field5 != target->unk222) {
        if (target->unk222 != 0) {
            emitter->count = 3;
            emitter->timer = 0.0f;
        }
    }
    emitter->field5 = target->unk222;
    if (target->unk222) {
        actor_request_tint(&gActors[target->unk222], 0xFF, 0, 0, 0x50, 0, 0xF);
    }
    if (target->jointMatrices != 0 && emitter->count > 0) {
        emitter->timer += 0.148f * gFrameTimeStep;
        if (emitter->timer > 1.0f) {
            do {
                packet.owner = target;
                packet.type = target->unique_id;
                packet.field8 = 0.0f;
                packet.fieldC = random_fraction() * 6.0f + 13.0f;
                packet.field10 = 58.14f;
                packet.alpha = random_fraction() * 40.0f + 60.0f;
                packet.field18 = packet.alpha / (packet.fieldC * packet.fieldC);
                {
                    f32 *srcs[2];
                    f32 *dsts[2];
                    Vec3f dir;

                    srcs[0] = &D_800A1950.x;
                    srcs[1] = &D_800A195C.x;
                    dsts[0] = &spawn.position.x;
                    dsts[1] = &dir.x;
                    matrix_transform_offsets(srcs, dsts, (s32)&target->jointMatrices[15], 2);
                    dir.x -= spawn.position.x;
                    dir.y -= spawn.position.y;
                    dir.z -= spawn.position.z;
                    if (vector_get_perpendiculars(&dir, &packet.field1C, &packet.field28) == 0) {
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
                    spawn.unk_50 = 0;
                    spawn.fadeTime = 1;
                    spawn.fadeRate = 0xFF;
                    result = beam_effect_create_with_colors(&spawn, (s32)&gBeamDefaultColors, 0x26, 0, 0, 0x25, 0, 0, 0, 0x34,
                        arg0->fieldC, arg0->group);
                    if (result != NULL) {
                        memcpy(result + 1, &packet, 0x34);
                    }
                }
                emitter->timer -= 1.0f;
                emitter->count--;
            } while (emitter->timer > 1.0f && emitter->count > 0);
        }
    }
}
void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void target_rings_event(s32 arg0, s32 arg1, u8 arg2) {
    effect_follow_owner_event(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
void func_150F31D4(s32 arg0, s32 arg1, u8 arg2) {
    effect_follow_owner_event(arg1, (s32) arg2, arg0 + 0x110, arg0 + 0x114, arg0);
}
void matrix_transform_offset(const f32 *, f32 *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 func_150F3214(BeamEffect *owner) {
    Actor *link;
    Game11FF10Packet *slot;
    f32 scale;

    link = ((Game11FF10Packet *)(owner + 1))->owner;
    slot = (Game11FF10Packet *)(owner + 1);
    if (link->interaction_state == 0 || link->unique_id != slot->type ||
        link->jointMatrices == 0) {
        return 0;
    }
    matrix_transform_offset(&D_800A1950.x, &owner->position.x, (s32)&link->jointMatrices[15]);
    scale = slot->field10 * sqrtf(slot->field8);
    owner->height = scale;
    owner->width = scale;
    owner->alpha = (s8)(u32)(slot->alpha -
        ((slot->field18 * slot->field8) * slot->field8));
    slot->field8 += gFrameTimeStep;
    if (slot->fieldC < slot->field8) {
        return 0;
    }
    return 1;
}
s32 beam_effect_build_axis_vertices(s32, s32, s32, s16);

void func_150F337C(s32 arg0, s16 arg1) {
    beam_effect_build_axis_vertices(arg0, arg0 + 0x12C, arg0 + 0x138, arg1);
}
