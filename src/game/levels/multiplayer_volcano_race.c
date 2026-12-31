#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/multiplayer_volcano_race.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

void level_wmp_volcano_race_update(s32 arg0) {
    if (arg0 == 0) {
        gVolcanoRaceTexturePhase += gFrameTicks << 6;
    }
}
s32 flat_asset_load(s32, s32 *, s32, s32);

/* This unit's .data section, 0x80088900-0x80088908 plus end-of-object padding
 * to 0x80088910 (partial: the zero block at 0x800888F0 stays outside).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 *gVolcanoRaceTextureTables[2] = { gArenaRaceTextureFrames0, gArenaRaceTextureFrames1 };

typedef struct { s32 *entries[2]; } PointerPair;
Gfx *level_wmp_volcano_race_draw(Gfx *gdl) {
    s32 texture;
    s32 workspace[3];
    s32 i;
    s32 base;
    s32 sequence;
    PointerPair table;

    sequence = 0;
    table = *(PointerPair *)gVolcanoRaceTextureTables;
    base = gVolcanoRaceTexturePhase >> 8;
    for (i = 0; i < 6; i++) {
        if (i >= 4) {
            sequence = 1;
        }
        texture = flat_asset_load(table.entries[sequence][(base + i * 13) % 5], workspace, 3, 0);
        gSPSegment(gdl++, i + 2, texture);
    }
    return gdl;
}
void sound_play_at_actor_channel2(s32, void *, s32, s32, s32);
Actor *thrown_object_create(f32, f32, f32, f32, s32, s32, f32, f32, s32, s32, s32);
s32 race_entry_find_by_actor(s32);
void race_entry_copy_progress(s32, s32);

void race_use_item(Actor *racer, s32 action) {
    s32 newEntry;
    s32 sourceEntry;
    s32 variant;
    Actor *created;

    /* Keep field reads inline: named pointer/value locals change IDO stack layout. */
    variant = 0;
    if (racer->extension != 0 && racer->extension->ammoCount <= 0) {
        return;
    }
    switch (action) {
    case 0x30:
    case 0x31:
        if (racer->extension != 0) {
            racer->extension->matchItemCharge = 0x78;
            racer->extension->ammoCount -= 1;
            sound_play_at_actor_channel2(0x628, racer, 0x7FFF, 0x1F4, 0x3E8);
        }
        return;
    case 0x33:
        variant = 1;
    case 0x32:
        break;
    default:
        return;
    }
    created = thrown_object_create(racer->yaw, 310.0f, 0.0f, 0.0f,
                             ((variant * 0x1E) + 0x1E), 0xD, 0.0f, 1.0f, 0, 1, variant == 0);
    if (created != 0) {
        created->owner = gDebugActorIndex + 1;
    }
    if (created != 0 && ((variant * 0x1E) + 0x1E) != 0x1E) {
        created->pathStep = -1;
        sourceEntry = race_entry_find_by_actor((s32)racer);
        if (sourceEntry != -1) {
            newEntry = race_entry_allocate_extra((u8 *)created);
            if (newEntry != -1) {
                race_entry_copy_progress(sourceEntry, newEntry);
            }
        }
    }
    if (racer->extension != 0) {
        racer->extension->ammoCount -= 1;
    }
}
typedef struct Game104AE0State {
    u8 unk_0[0x4E];
    u8 unk_4E;
    u8 unk_4F;
    u8 unk_50[0x28];
    u8 unk_78;
    u8 unk_79[0xA1];
    u8 unk_11A;
} Game104AE0State;
ActorAttachment *actor_first_attachment(Actor *);
void actor_pitch_by_travel_direction(void *, u16, f32, f32);
void actor_launch_owner(void *, f32, f32, s32, s32);
s32 actor_check_death(void *);
void actor_keep_height_between(void *, f32, f32, f32, f32, f32, f32);
void actor_update_physics(void *);
void actor_approach_speed(f32, void *, f32, f32, u8);
void actor_event_play_animation(s32, f32, f32);
s32 actor_catch_owner(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 actor_test_attack(Actor *, s32);
void sound_set_actor_channel2_volume(void *, s32);
void sound_stop_actor_channel2(s32);
void sound_start_at_actor(s32, s32, s32, s32, s32, void *);
s32 sound_actor_channel2_is_playing(void *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void actor_update_transport(Actor *actor) {
    f32 turn;
    u8 target;
    u8 type;
    f32 speed;
    Actor *other;
    s32 variant;
    u16 old;
    f32 minSpeed;
    f32 lift;
    s32 j;
    u16 heading;
    s16 *dst;
    f32 savedSpeed;
    s32 i;
    s16 *src;
    ActorAttachment *info;
    s32 volume;

    target = actor->owner;
    speed = actor->xz_velocity;
    type = actor->id;
    variant = -1;
    if (type == 0x48) {
        info = actor_first_attachment(actor);
        if (info != NULL) {
            variant = info->id;
        }
    }
    actor->floatWeight = 0x19;
    if (actor->collisionRadius != 0) {
        actor->objectOffsetY = actor->collisionRadius;
    }
    if (actor->carriedActor != 0 && gActors[target].extension->transport != 0) {
        other = &gActors[target];
        heading = other->facingAngle;
        actor->collisionRadius = 0;
        actor->groundY = other->groundY;
        actor->groundMaterial = other->groundMaterial;
        dst = actor->groundVertices[0];
        src = other->groundVertices[0];
        for (j = 0; j < 9; j++) {
            dst[j] = src[j];
        }
        actor->gravity = 6.0f;
        turn = other->unk_54 * 0.45f;
        actor->stickSpeed = other->roll;
        if (type == 0x7F) {
            other->immune = 0x14;
            other->groundMaterial &= ~0x1F;
            other->groundMaterial |= 4;
            actor->y_position = other->y_position;
            actor->x_position += (other->x_position - actor->x_position) * 0.5f;
            actor->z_position += (other->z_position - actor->z_position) * 0.5f;
            other->disable_jump = 0xA;
            if (((Game104AE0State *)other->extension)->unk_4F == 2) {
                minSpeed = other->stickSpeed * 1.35f;
                if (speed < minSpeed) {
                    speed = minSpeed;
                }
                other->speedPercent = 0x46;
            }
        } else {
            actor->y_velocity = 0.0f;
        }
        old = actor->scriptTimer;
        actor->scriptTimer += (s16)(heading - old) / 3;
        actor->facingAngle = old;
        actor->moveAngle = old;
        actor->xz_velocity = other->xz_velocity;
        if (actor->attackMoveIndexPlusOne != 0) {
            actor_test_attack(actor, gDebugActorIndex);
        }
    } else {
        actor->scriptTimer = actor->facingAngle;
        if (actor->carriedActor != 0) {
            if (gActors[target].stunned != 0) {
                actor->target_speed = 15.0f;
                actor->y_velocity = 80.0f;
            }
            actor->carriedActor = 0;
        }
        target = gDebugActorIndex;
        actor->parentIndexPlusOne = 0;
        actor->collisionRadius = actor->objectOffsetY;
        actor_approach_speed(0.0f, actor, 0.0f, 0.5f, 1);
        savedSpeed = actor->xz_velocity;
        actor->stunned = 0x1E;
        actor_update_physics(actor);
        actor->xz_velocity = savedSpeed;
        turn = (actor->roll - actor->stickSpeed) * 0.8f;
        if (actor->scriptKey == 4) {
            if (type == 0x48) {
                gActors[0].zoneSetId = 1;
            }
            if (actor_catch_owner(actor, 50.0f, 0x17, 4, 0, 5, 0, 0, 0, 0) != 0) {
                return;
            }
        } else {
            for (i = 0; i != 2; i++) {
                if (gActors[i].interaction_state == 1 && gActors[i].extension->currentAction == 0 && gActors[i].extension->actionStage == 0 &&
                    ((1 << i) & gActorTouchMask) && gActors[i].y_velocity < 0.0f) {
                    actor->owner = i;
                    lift = 39.0f;
                    if (type == 0x48) {
                        gActors[i].stunned = 0;
                        lift = 0.0f;
                    }
                    actor_launch_owner(actor, lift, 3.0f, 4, -1);
                }
            }
        }
    }
    actor->immune = 0xFF;
    actor->heightAboveGround = actor->y_position - actor->groundY;
    if (type == 0x48) {
        if (variant == 0x7A) {
            f32 base = actor->groundY + 180.0f;

            actor->noShoveFlags |= 0x10000;
            actor_keep_height_between(actor, base + 10.0f, 1.2f, base, -1.1f, 4.0f, -4.0f);
            if (actor->carriedActor != 0) {
                gActors[actor->owner].rootOffsetY = 0x1E;
            }
            actor->roll = -actor->y_velocity;
            actor->yaw = actor->facingAngle * 0.005493164f;
        }
    } else {
        actor_event_play_animation(0, 2.0f, 4.0f);
        if (actor->heightAboveGround > 75.0f) {
            if (actor->unk102 < 0x1E) {
                actor->unk102++;
            }
        } else if (actor->unk102 < 0xA) {
            actor->unk102 = 0;
        }
        if (actor->unk102 >= 0xB) {
            other = &gActors[target];
            if (other->heightAboveGround == 0.0f || actor->in_water != 0 ||
                (actor->owner != 0 && ((Game104AE0State *)other->extension)->unk_4F == 2)) {
                if (actor->carriedActor != 0) {
                    gActors[actor->owner].rootOffsetY = 0;
                    gActors[actor->owner].extension->transport = 0;
                    gActors[actor->owner].in_water = 0;
                    gActors[actor->owner].gravity = 4.0f;
                }
                sound_stop_actor_channel2((s32)actor);
                sound_start_at_actor(0, 0x51, 0x6D60, 0, 0, actor);
                actor->health = 0;
            }
        }
        if (actor->y_scale < 1.0f) {
            actor->y_scale += 0.05f;
        }
        if (actor->heightAboveGround == 0.0f) {
            actor->target_speed = 0.0f;
            actor->unk_BC *= 0.5f;
        }
        if (actor->target_speed == 0.0f) {
            actor->roll = actor->stickSpeed + turn;
        } else {
            actor->roll += actor->target_speed;
            if (actor->roll < 0.0f) {
                actor->roll += 360.0f;
            } else if (actor->roll > 360.0f) {
                actor->roll -= 360.0f;
            }
        }
        if (actor->carriedActor != 0) {
            actor->modelOffsetY = (s16)(fabsf(actor->roll * 0.7f) + 44.0f);
            gActors[actor->owner].rootOffsetY = (s16)(actor->modelOffsetY + 44) * actor->y_scale;
        } else {
            actor->modelOffsetY = 44.0f;
        }
        if (0.2f < speed && actor->heightAboveGround < 10.0f && actor->health != 0 && gCutsceneState[0] != 1) {
            volume = 1000.0f * speed;
            if (volume > 0x4650) {
                volume = 0x4650;
            }
            if (sound_actor_channel2_is_playing(actor) == 0) {
                sound_play_at_actor_channel2(0x678, actor, volume, 0x3E8, 0x7D0);
            } else {
                sound_set_actor_channel2_volume(actor, volume);
            }
        } else {
            sound_stop_actor_channel2((s32)actor);
        }
        actor_pitch_by_travel_direction(actor, actor->moveAngle, speed, 0.55f);
    }
    actor_check_death(actor);
}
