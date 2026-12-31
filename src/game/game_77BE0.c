#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_77BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

/* player_set_ground_root_offset reads three values per material for 20 materials.
 * These are root offset, speed factor in tenths and speed in percent. The strafe angles
 * follow, one per direction-button combination with 0xFFFF for none, read by game_79F10.
 * The last six sound ids are for game_80B80.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s8 gGroundRootOffsets[60] = {
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    0, 0, 0,
    45, -5, 50,
    0, 0, 0,
    0, 0, 0,
    -6, 0, 90,
    -6, 0, 90,
    44, -6, 40,
    0, 0, 0,
    -100, 0, 0,
    44, -4, 80,
    0, 0, 0,
    0, 0, 0,
    44, -4, 80,
    -100, 0, 30,
};
const u16 gStrafeAngles[16] = {
    0x0000, 0xC000, 0x4000, 0xFFFF, 0x8000, 0xA000, 0x6000, 0x8000,
    0x0000, 0xE000, 0x2000, 0x0000, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
};
const u16 gExplosionSoundChoices[6] = { 689, 693, 694, 695, 701, 702 };

typedef struct PlacedObjectLinkActor {
    u8 unk_0[0x14];
    f32 position[3];
    u8 unk_20[0x70];
    s16 objectOffsetY;
    u16 objectLink;
} PlacedObjectLinkActor;

typedef struct ActorUpdateExtension {
    u8 unk_0[0x1C];
    f32 waterRiseSpeed;
    u8 swimFlags;
    u8 unk_21;
    s8 unk_22;
    u8 unk_23[0x33];
    u8 unk_56;
    u8 unk_57;
    u8 unk_58[0x10];
    s16 unk_68;
    u8 unk_6A[0x2B];
    u8 climbZone;
    u8 unk_96[0x8A];
    u8 unk_120;
    u8 unk_121[0x74];
    s8 unk_195;
    u8 unk_196[2];
    u8 unk_198;
} ActorUpdateExtension;

void bzero(void *, s32);
s32 actor_prepare_update_ticks(void *);
void actor_update_placed_object_link(PlacedObjectLinkActor *, s32, s32);
void actor_remove(u8 *, s32);
void actors_scroll_textures(void);
void player_lose_life(s32);
void actor_update_expression(Actor *);
void action_dialogue_update(void);
void spawns_update(s32, s32, s32);
void player_set_stat(s16, s16, s32);
void zone_check_actor(void *);
void zone_check_actor_warps(void *);

void actors_update(void) {
    s32 i;
    Actor *p;
    s32 result;
    OSContPad neutralPad;
    f32 limit;

    gActorScriptCheatMode = 0;
    gActorUpdateCount++;
    gActorUpdateSteps += gFrameSteps;
    gDebugActorIndex = 0;
    gPlayerUpdateFlags = 0;
    spawns_update(gLevel, 0, 0);
    gActorUpdateParity ^= 1;
    for (i = 0; i < 25; i++) {
        p = &gActors[i];
        if (p->interaction_state == 0) {
            continue;
        }
        p->platformIndexPlusOne = 0;
        p->moved = 0;
        p->movementControl &= 0xFFEE5FFF;
        gDebugActorIndex = i;
        if (p->y_position <= p->removeBelowY) {
            if (p->playerIndex == 0xFF) {
                actor_remove((u8 *)p, 0);
                continue;
            }
            if (gMultiplayer == 0) {
                player_lose_life(i);
                continue;
            }
        }
        if (p->visibleFlags == 0) {
            continue;
        }
        gActorCurrent = p;
        p->unk12 += 1;
        gCollisionExcludedActorPlusOne = i + 1;
        gSavedActorFrameTicks = 0;
        result = 0;
        if (gMultiplayer != 0) {
            result = actor_prepare_update_ticks(p);
            if (result == 0) {
                continue;
            }
        }
        limit = 2.0f;
        if (i < gPlayerCountWithBots) {
            ((ActorUpdateExtension *)p->extension)->unk_195 -= gFrameTicks;
            if (((ActorUpdateExtension *)p->extension)->unk_195 < 0) {
                ((ActorUpdateExtension *)p->extension)->unk_195 = 0;
            }
            p->extension->slamLanded = 0;
            if (i < 4) {
                gActorPad = gPlayerControllers[i];
            } else {
                bzero(&neutralPad, sizeof(OSContPad));
                gActorPad = &neutralPad;
            }
        }
        if (p->camera != NULL) {
            if (p->camera->controlYaw == 999.0f) {
                gActorCameraYaw = p->camera->yaw * 182.04445f;
            } else {
                gActorCameraYaw = p->camera->controlYaw * 182.04445f;
            }
        } else {
            gActorCameraYaw = 0;
        }
        if (p->playerIndex != 0xFF) {
            zone_check_actor(p);
        } else if (p->noShoveFlags & 0x400000) {
            zone_check_actor_warps(p);
        }
        p->old_x_position = p->x_position;
        p->old_y_position = p->y_position;
        p->old_z_position = p->z_position;
        gSlideClass = (p->groundMaterial >> 28) & 7;
        {
            f32 speed = gFrameTimeStep;

            if (gMultiplayer != 0 && (gMatchFlags & 0x100)) {
                limit = 5.0f;
            }
            if (limit < speed) {
                speed = limit;
            }
            gActorTimeStep = p->timeScale * speed;
            gActorTimeStepPercent = gActorTimeStep * 100.0f;
        }
        if (gSlideClass >= 6) {
            gSlideClass = 0;
        }
        if (gSceneHeader->actorPreUpdateCallback != 0) {
            gActorPreUpdateCallbacks[gSceneHeader->actorPreUpdateCallback](p);
        }
        if (!(p->taskAttributes & 0x200)) {
            if (gActorStateCallbacks[p->interaction_state] != NULL) {
                gActorStateCallbacks[p->interaction_state](p);
            }
        }
        if (p->interaction_state != 0) {
            actor_update_expression(p);
            actor_update_placed_object_link((PlacedObjectLinkActor *)p, 0, 0);
            if (i < gPlayerCountWithBots && gRespawnAfterDeath == 0) {
                player_set_stat(p->playerIndex, 5, p->health);
            }
        }
        p->hasUpdated = 1;
        if (result == 2) {
            gFrameTicks = (u16)gSavedActorFrameTicks;
            gFrameTimeStep = gFrameTicks * 0.5f;
            if (gFrameTimeStep != 0.0f) {
                gFrameTimeStepInverse = 1.0f / gFrameTimeStep;
            } else {
                gFrameTimeStepInverse = 0.0f;
            }
        }
        if (p->old_x_position != p->x_position || p->old_y_position != p->y_position ||
            p->old_z_position != p->z_position) {
            p->moved = 1;
        }
        if (gSceneHeader->actorPostUpdateCallback != 0) {
            gActorPostUpdateCallbacks[gSceneHeader->actorPostUpdateCallback](p);
        }
    }
    {
        s32 j;

        for (j = 0; j < gPlayerCountWithBots; j++) {
            p = &gActors[j];
            if (p->interaction_state == 0) {
                continue;
            }
            if (p->extension == NULL) {
                continue;
            }
            if (p->unk137 != 0) {
                if (gActorLedgeContacts[j] != 0) {
                    gPlacedObjects[gActorLedgeContacts[j] - 1].flags |= 0x84;
                    gPlacedObjectContactMasks[gActorLedgeContacts[j] - 1] |= 1 << j;
                }
                ((ActorUpdateExtension *)p->extension)->unk_56 = 5;
            } else if (((ActorUpdateExtension *)p->extension)->unk_56 != 0) {
                ((ActorUpdateExtension *)p->extension)->unk_56--;
            }
        }
    }
    actors_scroll_textures();
    action_dialogue_update();
    gActorCurrent = gActors;
    gDebugActorIndex = 0;
    gCollisionExcludedActorPlusOne = 0;
}
void bzero(void *, s32);
void tank_hide_in_first_person(void *);

void actors_update_late(void) {
    s32 i;
    u8 *p;
    OSContPad neutralPad;

    if (gCutsceneState[0] != 1) {
        for (i = 0; i < 25; i++) {
            p = (u8 *)&gActors[i];
            if (*(s32 *)p == 0) {
                continue;
            }
            gDebugActorIndex = i;
            gActorCurrent = (Actor *)p;
            if (i < gPlayerCountWithBots) {
                if (i < 4) {
                    gActorPad = gPlayerControllers[i];
                } else {
                    bzero(&neutralPad, sizeof(OSContPad));
                    gActorPad = &neutralPad;
                }
            }
            switch (p[4]) {
            case 0x28:
            case 0x77:
                tank_hide_in_first_person(p);
                break;
            }
        }
    }
}
s32 actor_resolve_object_link_stub(s32 link, s32 indexAddress) {
    if (link == 0) {
        return 0;
    }
    return 0;
}

void actor_update_placed_object_link(PlacedObjectLinkActor *actor, s32 removing, s32 detach) {
    s32 selected;
    s32 index;
    s32 type;

    if (actor->objectLink && ((removing != 0) || ((actor->objectLink >> 15) == 0))) {
        selected = actor->objectLink & 0x7FFF;
        type = (actor->objectLink >> 12) & 7;
        if (type == 0) {
            type = actor_resolve_object_link_stub(selected, (s32)&index);
            if (type != 0) {
                actor->objectLink = (type << 12) | index;
            }
        }
        index = actor->objectLink & 0xFFF;
        if (type == 3) {
            if (detach != 0) {
                gPlacedObjects[index].transformSource = 0;
                actor->objectLink = 0;
                return;
            }
            gPlacedObjects[index].transformSource =
                ((Actor *)actor - gActors) + 0x64;
            if (removing != 0) {
                gPlacedObjects[index].transformSource = 0;
                return;
            }
            gPlacedObjects[index].flags &= 0xFF9F;
            gPlacedObjects[index].flags |= 0x20;
            gPlacedObjects[index].x = (s32)actor->position[0];
            gPlacedObjects[index].y = (s32)(actor->position[1] + actor->objectOffsetY);
            gPlacedObjects[index].z = (s32)actor->position[2];
        }
    }
}
void player_leave_water(void *);
void actor_update_water_current(s32);
void actor_play_sound(s32, void *);
void player_die(void *, s32);
f32 actor_slope_angles(void *, f32, f32, f32 *, f32);
void collision_get_slope_direction(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)


f32 player_update_swimming(Actor *actor, f32 waterDelta) {
    s8 stickY;
    // RULE-EXCEPTION: uninitialised read, only in_water == 1 stores targetPitch (0x1504B2B4-0x1504B2D4 swc1
    // 0x70($sp)). The other path also reads it (0x1504B80C lwc1 $ft5,0x70($sp)).
    // Setting targetPitch to 0.0f scores 6147.
    f32 targetPitch;
    f32 depth;
    f32 swimSpeed;
    s8 stickX;
    f32 step;
    f32 excess;
    f32 normalX;
    f32 normalZ;
    f32 length;
    f32 x;
    f32 pitch;

    swimSpeed = 0.0f;
    ((ActorUpdateExtension *)actor->extension)->unk_68 = 0;
    actor->unk_110 = 0;
    if (actor->stunned == 0 && actor->health != 0 && actor->extension->aimState == 0) {
        stickX = gActorPad->stick_x;
        stickY = gActorPad->stick_y;
    } else {
        stickX = 0;
        stickY = 0;
    }
    if (((ActorUpdateExtension *)actor->extension)->unk_22 > 100) {
        stickY = 80;
    }
    depth = (actor->y_position - ((actor->waterY - 60.0f) - 170.0f)) * 2.0f;
    if ((((ActorUpdateExtension *)actor->extension)->swimFlags & 1) ||
        ((ActorUpdateExtension *)actor->extension)->unk_21 != 0) {
        actor->airUsedTicks = 0;
        if (depth < 400.0f) {
            step = 8.0f * gActorTimeStep;
            if (stickY > 10) {
                stickY = 10;
            }
            if (depth + step > 400.0f) {
                step = 400.0f - depth;
            }
            actor->y_position += step;
        }
    }
    // RULE-EXCEPTION: constant spelling, 1U keeps the constant in $v1 across the in_water tests (0x1504B22C li $v1,1); plain 1 scores 2735
    if (actor->in_water == 1U) {
        actor->fallStartY = actor->y_position;
        if (actor->waterY == -10000.0f) {
            player_leave_water(actor);
            return 0.0f;
        }
        if (stickY != 0 || ((actor->waterY - 60.0f) - 175.0f) < actor->y_position) {
            targetPitch = stickY * 2.25f;
        } else {
            targetPitch = actor->pitch;
        }
        if (((ActorUpdateExtension *)actor->extension)->unk_21 != 0) {
            targetPitch = 0.0f;
        }
        actor_update_water_current((s32)actor);
        if ((actor->stunned != 0 && (actor->health != 0 || actor->y_velocity >= 60.0f)) ||
            actor->animationId.uh == 0x262) {
            return 0.0f;
        }
        if (depth > 0.0f && actor->animationId.uh != 0x22) {
            if (depth > 300.0f) {
                depth = 300.0f;
            }
            actor->y_position += depth * waterDelta * 0.002997f;
        }
    } else if ((actor->gravity < 0.0f && actor->y_velocity > 0.0f) ||
               (actor->gravity > 0.0f && actor->y_velocity < 0.0f)) {
        actor->gravity = 0.0f;
        actor->y_velocity = 0.0f;
    }
    if (actor->in_water != 1U || actor->heightAboveGround >= 10.0f ||
        actor->y_position < (actor->waterY - 60.0f) + 20.0f) {
        if (actor->in_water == 1U) {
            if ((((actor->waterY - 50.0f) < actor->boxFrontY) ||
                 (((ActorUpdateExtension *)actor->extension)->swimFlags & 1)) &&
                actor->health != 0) {
                if (actor->airUsedTicks > 30) {
                    if (actor->airUsedTicks > 1500) {
                        actor_play_sound(0x1A7, actor);
                    } else if (actor->airUsedTicks > 720) {
                        actor_play_sound(0x168, actor);
                    }
                }
                actor->airUsedTicks = 0;
            } else {
                actor->airUsedTicks += gFrameTicks;
                if (actor->airUsedTicks > 1560 || (actor->health == 0 && actor->extension->deathStage == 0)) {
                    actor->airUsedTicks -= 60;
                    if (actor->health >= 2) {
                        if (actor->health == 4) {
                            actor_play_sound(0x499, actor);
                        }
                        actor->health--;
                    } else {
                        actor->health = 0;
                        if (actor->stunned != 0) {
                            actor->gravity = 0.0f;
                            player_die(actor, 4);
                        } else {
                            player_die(actor, 3);
                        }
                    }
                } else if (actor->airUsedTicks > 1440 && actor->airUsedTicks < 1500) {
                    actor->airUsedTicks += 120;
                    if (actor->health < 4) {
                        actor_play_sound(0x499, actor);
                    }
                }
            }
            if ((actor->y_velocity != 0.0f || actor->gravity != 0.0f) && actor->gravity < 0.0f &&
                actor->y_velocity > 0.0f) {
                actor->gravity = 0.0f;
                actor->y_velocity = 0.0f;
            }
            if (((actor->waterY - 60.0f) - 175.0f) < actor->y_position && actor->animationId.uh != 0x28) {
                if (((ActorUpdateExtension *)actor->extension)->waterRiseSpeed < 2.5f) {
                    ((ActorUpdateExtension *)actor->extension)->waterRiseSpeed += 0.05f;
                }
            } else {
                ((ActorUpdateExtension *)actor->extension)->waterRiseSpeed = 0.0f;
            }
            actor->y_position += ((ActorUpdateExtension *)actor->extension)->waterRiseSpeed * gActorTimeStep;
            excess = actor->y_position - ((actor->waterY - 60.0f) + 14.0f);
            if (excess > 0.0f) {
                excess *= 0.65f;
                actor->y_position -= excess;
                ((ActorUpdateExtension *)actor->extension)->waterRiseSpeed = 0.0f;
            }
            if (((actor->waterY - 60.0f) - 75.0f) < actor->y_position) {
                targetPitch -= 30.0f;
            }
        }
        if (actor->animationId.uh == 0x22 && targetPitch < -20.0f) {
            targetPitch = -20.0f;
        }
        if (actor->heightAboveGround < 40.0f) {
            collision_get_slope_direction(actor->groundTriangle, actor->groundVertices, &normalX, &normalZ, &length,
                                          &x, &pitch);
            // RULE-EXCEPTION: dead store, the reference writes x's home (0x1504B7F0 swc1 $fv0,0x4C($sp))
            x = actor_slope_angles(actor, x, pitch, &pitch, 180.0f);
            if (pitch < actor->pitch) {
                actor->pitch += (pitch - actor->pitch) * 0.2f;
            }
        }
        actor->unk_BC = targetPitch - actor->pitch;
        if (fabsf(actor->unk_BC) < 2.7f * gActorTimeStep) {
            actor->pitch = targetPitch;
        } else {
            if (actor->unk_BC > 2.7f) {
                actor->unk_BC = 2.7f;
            }
            if (actor->unk_BC < -2.7f) {
                actor->unk_BC = -2.7f;
            }
            actor->pitch += actor->unk_BC * gActorTimeStep;
        }
        if (actor->pitch < -90.0f) {
            actor->pitch = -90.0f;
        }
        if (actor->pitch > 90.0f) {
            actor->pitch = 90.0f;
        }
        if (((ActorUpdateExtension *)actor->extension)->unk_21 == 0) {
            if ((stickX + 8) / 18 != 0) {
                actor->moveAngle -= ((stickX + 8) / 18 * gActorTimeStepPercent << 8) / 100;
                actor->unk7E = 23;
            }
            swimSpeed = actor->target_speed;
        }
        // RULE-EXCEPTION: value-neutral (s8) cast, it gives this 1 its own register (0x1504B910 li $t8,1; 0x1504B974 sb $t8,0x80($s0)) and leaves $v1 to the 1U of the in_water tests; without it those tests load 1 into $at (38 instruction diff lines)
        *(s8 *)&actor->counter2 = 1;
    } else {
        player_leave_water(actor);
        if (actor->xz_velocity > 16.0f) {
            actor->xz_velocity = 16.0f;
        }
        swimSpeed = actor->xz_velocity;
    }
    if (((ActorUpdateExtension *)actor->extension)->climbZone != 0) {
        actor->y_position = actor->old_y_position;
        if ((actor->waterY != -10000.0f && actor->y_position < actor->waterY - 60.0f) == 0) {
            actor->in_water = 0;
        }
    }
    return swimSpeed;
}

void player_set_ground_root_offset(Actor *actor) {
    u8 material;
    s8 *entry;

    if (actor->heightAboveGround > 10.0f) {
        actor->targetRootOffsetY = 0;
        return;
    }
    material = actor->groundMaterial & 0x1F;
    entry = &gGroundRootOffsets[material * 3];
    if (entry[2] != 0 && actor->speedPercent == 0) {
        actor->speedPercent = entry[2];
    }
    if (entry[1] == 0) {
        actor->targetRootOffsetY = entry[0];
        return;
    }
    actor->targetRootOffsetY = (entry[0] - actor->xz_velocity) * (entry[1] * 0.1f);
}
void actor_event_drop_carried(void);
void actor_event_set_carried_script(void);

void actor_drop_carried_with_flag_script(Actor *carrier) {
    s16 carriedIndex;
    u8 model;
    Actor *carried;

    carriedIndex = (s16)(carrier->carriedActor - 0x64);
    if (carriedIndex >= 0) {
        carried = &gActors[carriedIndex];
        if ((carried->carrierActor >= 0x64) &&
            ((model = carried->id, model == 0xA8) || (model == 0xA9))) {
            gActorEventParameter = 3;
            actor_event_set_carried_script();
        }
    }
    actor_event_drop_carried();
}
extern void actor_drop_carried_with_flag_script(Actor *arg0);
extern void actor_play_animation(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

void actor_consume_task_requests(Actor *actor) {
    s32 requests;

    requests = actor->taskAttributes;
    if (requests & 0x10) {
        actor->counter5 = 0xFF;
        actor->disable_run = 0xFF;
        if (actor->interaction_state == 1) {
            actor_play_animation((u8 *)actor, 0xD6, 1.15f, 3.0f, 0.0f, 0.0f, 0);
        }
        requests = (actor->taskAttributes &= ~0x10);
    }
    if (requests & 2) {
        if (actor->carriedActor != 0) {
            actor_drop_carried_with_flag_script(actor);
            requests = actor->taskAttributes;
        }
        actor->taskAttributes = requests & ~2;
    }
}
typedef struct {
    u8 unk_0[8];
    s16 unk_8;
    u8 unk_A;
    u8 drunkSwayPhase;
    u8 unk_C[2];
    u16 unk_E;
    s16 unk_10;
    u8 unk_12[2];
    u16 drunkAimYaw;
    u8 unk_16;
    u8 unk_17[0x25];
    u8 unk_3C;
    u8 unk_3D[7];
    s8 cameraJolt;
    u8 unk_45[5];
    s8 chased;
    s8 chasing;
    u8 unk_4C[6];
    u8 strafeUpdates;
    u8 unk_53;
    s8 noCollisionTicks;
    s8 jumpGraceUpdates;
    u8 unk_56[0x34];
    s16 heldButtons;
    u16 pressedButtons;
    s8 heldButtonsTicks;
    s8 pressedButtonsTicks;
    u8 unk_90[0x10E];
    u16 attackDelay;
    u16 unk_1A0;
} PlayerTimerExtension;

typedef struct PlayerTimerActor {
    u8 unk_0[0x54];
    f32 unk_54;
    u8 unk_58[0x2C];
    u16 unk_84;
    u8 unk_86[3];
    u8 disable_run;
    u8 disable_jump;
    u8 unk_8B[0x1F];
    u8 unk_AA;
    u8 unk_AB[3];
    u8 coastUpdates;
    u8 unk_AF[0x58];
    u8 hasHit;
    u8 unk_108[0x1D];
    u8 immune;
    u8 unk_126[0xAA];
    s8 wantedBlendTime;
    u8 unk_1D1[0x57];
    u8 inputBlockTime;
    u8 unk_229[0x4D];
    u8 unk_276;
    u8 unk_277[0xB];
    s16 unk_282;
    u8 unk_284[0x98];
    PlayerTimerExtension *extension;
} PlayerTimerActor;

void player_update_timers(PlayerTimerActor *actor) {

    if (actor->disable_run != 0 && actor->disable_run < 250) {
        if (gFrameSteps >= actor->disable_run) actor->disable_run = 0;
        else actor->disable_run = actor->disable_run - gFrameSteps;
    }
    if (actor->inputBlockTime != 0) {
        s32 timer = actor->inputBlockTime;
        if (gFrameSteps >= actor->inputBlockTime) actor->inputBlockTime = 0;
        else actor->inputBlockTime = timer - gFrameSteps;
    }
    if (actor->coastUpdates != 0) actor->coastUpdates = actor->coastUpdates - 1;
    if (actor->disable_jump != 255) {
        if (gFrameSteps >= actor->disable_jump) actor->disable_jump = 0;
        else actor->disable_jump = actor->disable_jump - gFrameSteps;
    }
    if (actor->immune != 255) {
        if (gFrameSteps >= actor->immune) actor->immune = 0;
        else actor->immune = actor->immune - gFrameSteps;
    }
    if (actor->extension->chased > 0) actor->extension->chased = actor->extension->chased - gFrameSteps;
    if (actor->extension->chasing > 0) actor->extension->chasing = actor->extension->chasing - gFrameSteps;
    if (actor->extension->cameraJolt > 0)
        actor->extension->cameraJolt = actor->extension->cameraJolt - gFrameSteps;
    if (actor->hasHit != 0) actor->hasHit = actor->hasHit - 1;
    if (actor->wantedBlendTime > 0) actor->wantedBlendTime = actor->wantedBlendTime - gFrameSteps;
    if (actor->extension->noCollisionTicks > 0)
        actor->extension->noCollisionTicks = actor->extension->noCollisionTicks - gFrameSteps;
    if (actor->extension->jumpGraceUpdates != 0)
        actor->extension->jumpGraceUpdates = actor->extension->jumpGraceUpdates - 1;
    actor->extension->strafeUpdates >>= 1;
    if (actor->extension->attackDelay != 0) {
        if (gFrameTicks < actor->extension->attackDelay)
            actor->extension->attackDelay = actor->extension->attackDelay - gFrameTicks;
        else actor->extension->attackDelay = 0;
    }
    if (actor->extension->unk_1A0 != 0) {
        if (gFrameTicks < actor->extension->unk_1A0) {
            actor->extension->unk_1A0 = actor->extension->unk_1A0 - gFrameTicks;
            return;
        }
        actor->extension->unk_1A0 = 0;
    }
}

f32 math_sin(f32);

void player_update_drunk_movement(Actor *actor, u16 *heading, f32 *speed, s8 *tilt) {
    // RULE-EXCEPTION: constant-only local; see the compiler-deleted test on it below
    s32 swayHeading = FALSE;
    f32 sway;
    f32 phase;

    phase = ((PlayerTimerExtension *)actor->extension)->drunkSwayPhase * 0.024543693f;
    gActorAimYawDivisor = 16.0f;
    if (actor->extension->hangover != 0) {
        if (actor->extension->hangover == 0) {
            actor_set_default_expression_zero(actor);
            actor->extension->drunkenness = 0;
        }
    }
    if (actor->extension->drunkWalk == 0) {
        actor->extension->drunkWalk = 0xA6;
    }
    actor->extension->turn = 5;
    if (*speed > 4.0f && actor->animationId.uh == 0xAA) {
        actor->extension->turn = 1;
        actor->extension->drunkAngle = *heading;
    }
    sway = math_sin(phase);
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test or heading
    // write here, so the flag, the block's wording and its position are a guess; without it heading is saved at entry and the
    // sw $a1, 0x2C($sp) at 0x1504BE98 and in the delay slot at 0x1504BF2C go. The second is never reloaded, so heading was
    // still live after this call, whose result the ROM discards. `./conker rules` flags this form (a switched-off
    // block behind a constant flag) only through this note.
    if (swayHeading) {
        *heading += sway;
    }
    ((PlayerTimerExtension *)actor->extension)->drunkSwayPhase += 2;
    if (actor->extension->hangover != 0) {
        actor->speedPercent = 0x19;
    } else if (actor->animationId.uh == 0xA7) {
        actor->speedPercent = 0x32;
    } else {
        actor->speedPercent = 0x20;
    }
    actor->unk_54 *= 0.5f;
    if (actor->animationId.uh == 0x2C || actor->animationId.uh == 0xE0) {
        *tilt = gActorPad->stick_y >> 1;
    } else {
        if (!(random_u32() & 0x3F)) {
            ((PlayerTimerExtension *)actor->extension)->drunkAimYaw = random_u32() % 25000U - 0x30D4;
        }
        gActorAimYawTarget = ((PlayerTimerExtension *)actor->extension)->drunkAimYaw;
        if (actor->extension->hangover != 0) {
            gActorAimYawTarget /= 3;
        }
    }
    if (gCutsceneState[0] == 0 && actor->extension->hangover == 0) {
        actor->unk282 = 0x1E;
        actor->tileMotion = 0;
    }
}

void player_play_idle(void);

s32 player_try_play_idle(void) {
    ActorExtension *extension;

    extension = gActorCurrent->extension;
    if (extension->idleMode != 1) {
        extension->idlePlaybackDelay = 0;
        player_play_idle();
    }
    return 0x3E7;
}

s32 player_tunnel_walk_animation(void) {
    if ((gLevel == LEVEL_W2_LIFTTUNNEL) || (gLevel == LEVEL_W2_FLAMETUNNEL)) {
        return 0x18B;
    }
    return 0x1B;
}
void player_play_parent_animation(void *);
s32 player_play_special_movement_animation(u8 *, f32, f32, s32, f32);

void player_update_movement_animation(Actor *actor, s32 requestedAnimation, f32 inputSpeed) {
    f32 blend;
    f32 start;
    f32 blendedSpeed;
    s32 pressed;
    f32 speed;
    s32 anim;
    ActorExtension *extension;

    f32 yawStep;

    if ((s16)gActorAimYawTarget == 0 && (extension = actor->extension, extension->aimYawOffset >= -29) &&
         extension->aimYawOffset < 30) {
        extension->aimYawOffset = 0;
    } else {
        extension = actor->extension;
        yawStep = (s16)gActorAimYawTarget - extension->aimYawOffset;
        yawStep = (gActorTimeStep / gActorAimYawDivisor) * yawStep;
        extension->aimYawOffset += (s16)(s32)yawStep;
    }
    extension = actor->extension;
    if (extension->liftMode != 0) {
        return;
    }
    anim = 999;
    if (actor->parentIndexPlusOne != 0 && actor->stunned == 0) {
        player_play_parent_animation(actor);
        return;
    }
    if (actor->counter3 == 0 && actor->stunned == 0 && actor->in_water == 0) {
        if (actor->counter5 == 0 && extension->actionStage != 3) {
            actor->counter2 = 1;
            actor->movementAnimationFlags &= 0xF3;
            gPlayerUpdateFlags |= 0x80;
            speed = 1.0f;
            start = 0.0f;
            blend = 4.0f;
            blendedSpeed = actor->xz_velocity * 0.4f + inputSpeed * 0.6f;
            extension = actor->extension;
            if (extension->bitten > 0 || extension->transport != 0 || actor->carriedActor >= 100 ||
                 requestedAnimation != 0 ||
                (extension->walkAttributes & 3) || extension->currentAction != 0 || extension->injured != 0 ||
                extension->drunkenness > 0 || extension->environmentSuit != 0) {
                if (player_play_special_movement_animation((u8 *)actor, blendedSpeed, blendedSpeed,
                     requestedAnimation, inputSpeed) != 0) {
                    return;
                }
                extension = actor->extension;
            }
            pressed = gActorPad->button & 0x2000;
            if (pressed == 0 || gPlayerBlockZMovement != 0 || extension->currentAction != 0 ||
                 (extension->transport & 0xF) == 1) {
                if (actor->xz_velocity > 4.0f) {
                    extension->dwalk = 0;
                    extension = actor->extension;
                }
                pressed = extension->transport;
                if ((extension->transport == 1 || pressed == 0x81) && blendedSpeed > 1.0f) {
                    inputSpeed = 10.0f;
                    anim = 0x302;
                    speed = actor->xz_velocity / 7.0f + 0.2f;
                    if (actor->xz_velocity > 23.0f) {
                        anim = 0x303;
                        speed = actor->xz_velocity / 23.0f + 0.3f;
                    }
                } else if (extension->chased > 0 && blendedSpeed >= 5.0f) {
                    anim = 0x2B;
                    speed = blendedSpeed / 12.0f;
                } else if (extension->chasing > 0 && blendedSpeed >= 5.0f) {
                    anim = 0xDF;
                    speed = blendedSpeed / 12.0f;
                } else if (actor->waterY != -10000.0f && actor->y_position < actor->waterY &&
                           actor->xz_velocity >= 1.0f && extension->transport == 0) {
                    speed = blendedSpeed / 18.0f + 0.2f;
                    anim = 0x8B;
                    actor->speedPercent = 0x4B;
                } else if (blendedSpeed > 14.0f) {
                    anim = (gLevel != LEVEL_W2_OUTSIDE_MOLEHOLE) ? 2 : 0x1B2;
                    speed = blendedSpeed / 23.0f + 0.8f;
                } else if (blendedSpeed > 6.0f || (inputSpeed < 1.0f && actor->xz_velocity > 1.0f)) {
                    anim = 1;
                    speed = blendedSpeed * 0.125f + 0.3f;
                } else if (blendedSpeed > 1.0f) {
                    blend = 15.0f;
                    anim = (actor->id == 0x80) ? 1 : 0;
                    speed = blendedSpeed * 0.125f + 0.1f;
                } else {
                    anim = player_try_play_idle();
                }
                if (actor->heightAboveGround > 60.0f && actor->extension->transport == 0) {
                    speed = 0.5f;
                    anim = 0x38;
                    actor->movementAnimationFlags |= 0x10;
                }
                if (actor->xz_velocity > 18.0f && actor->extension->actionStage != 1 &&
                     actor->extension->actionStage != 3 && inputSpeed == 0.0f &&
                    actor->heightAboveGround == 0.0f && gSlideClass == 0) {
                    speed = 0.5f;
                    anim = 0x21;
                    blend = 3.0f;
                    actor->disable_run = 8;
                    actor->counter5 = 0x11;
                }
            } else if (pressed != 0) {
                if (actor->xz_velocity < 3.0f) {
                    extension->dwalk = 1;
                }
                if (actor->stickSpeed > 2.6f && (extension = actor->extension)->dwalk != 0) {
                    extension->duckTilt = 1;
                    actor->speedPercent = 0x28;
                    blend = 5.0f;
                    speed = actor->stickSpeed / 15.0f + 0.5f;
                    anim = player_tunnel_walk_animation();
                } else {
                    blend = 6.0f;
                    speed = 1.5f;
                    anim = 0x16;
                }
            }
        }
        if (anim != 999) {
            actor_play_animation((u8 *)actor, anim & 0xFFFF, speed, blend, start, 0.0f, 0);
        }
    } else if (actor->animationId.uh == 0x21 && gPlayerBlockZMovement == 0 && actor->stickSpeed == 0.0f &&
               (gActorPad->button & 0x2000)) {
        actor_play_animation((u8 *)actor, 0x16, 1.5f, 6.0f, 0.0f, 0.0f, 0);
    }
}

void player_update_stored_buttons(PlayerTimerActor *actor) {
    s8 heldTicks;
    s8 pressedTicks;
    PlayerTimerExtension *held;
    PlayerTimerExtension *pressed;

    gActorButtonsPressed = actor->extension->pressedButtons;
    held = actor->extension;
    heldTicks = held->heldButtonsTicks;
    if (heldTicks > 0) {
        held->heldButtonsTicks = heldTicks - gFrameSteps;
    } else {
        held->heldButtons = 0;
    }
    pressed = actor->extension;
    pressedTicks = pressed->pressedButtonsTicks;
    if (pressedTicks > 0) {
        pressed->pressedButtonsTicks = pressedTicks - gFrameSteps;
        return;
    }
    pressed->pressedButtons = 0;
}

s32 actor_prepare_update_ticks(void *actor) {
    ActorExtension *extension;

    extension = ((Actor *)actor)->extension;
    if (extension == 0) {
        return 1;
    }
    if (((Actor *)actor)->jointMatrices != NULL || gLevel == LEVEL_WMP_VOLCANO_RACE ||
        ((Actor *)actor)->interaction_state == 0x25) {
        extension->deferredTicks = 0;
        return 1;
    }
    if ((((Actor *)actor)->playerIndex & 1) == gActorUpdateParity) {
        if (extension->deferredTicks != 0) {
            gSavedActorFrameTicks = (s16)gFrameTicks;
            gFrameTicks += (u32)((Actor *)actor)->extension->deferredTicks;
            gFrameTimeStep = (f32)gFrameTicks * 0.5f;
            if (gFrameTimeStep != 0.0f) {
                gFrameTimeStepInverse = 1.0f / gFrameTimeStep;
            } else {
                gFrameTimeStepInverse = 0.0f;
            }
            ((Actor *)actor)->extension->deferredTicks = 0;
            return 2;
        }
        return 1;
    }
    extension->deferredTicks += (u32)gFrameTicks;
    return 0;
}
void actor_approach_aim_pitch(Actor *actor, s8 aimPitch, u8 action) {
    s32 diff;
    s32 old;
    s32 step;

    diff = ((actor->aimPitch - aimPitch) & 0xFF);
    if (diff != 0) {
        step = 3;
        if (action == 0x10) {
            step = 6;
        }
        old = diff;
        if (diff >= 0x80) {
            actor->aimPitch += step;
        } else {
            actor->aimPitch -= step;
        }
        diff = (actor->aimPitch - aimPitch) & 0xFF;
        if ((old ^ diff) & 0x80) {
            actor->aimPitch = aimPitch;
        }
    }
}

/*
 * This unit's .data section, 0x80086000-0x800860C0 (maintainer ruling 2026-12-12, one end fixed: only its
 * start is fixed by a reference; the end is game_83300's first read at 0x800860C0). actors_update calls the level's
 * callbacks before and after each actor's update, and between them the callback of the actor's interaction
 * state; game_43760 clears the first word, and game_49D30 calls entries 4 and 27 of the state table.
 * The state table has 43 entries: actor_die of game_808E0 stores state 0x2A, so entry 42 is used, and the
 * table ends exactly at game_83300's data. States 0x2C to 0x2E, which game_71820 and game_A9820 test, would
 * index past it, so they cannot reach this dispatch.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
typedef void (*ActorStateCallback)(Actor *);
struct SplitBodyMotion;

void player_update(Actor *);
void actor_state_6_noop(s32);
void actor_remove_if_dead(u8 *);
void actor_update_flight(Actor *);
void actor_refresh_immunity_and_pose(Actor *);
void actor_update_death_effect_yaw(Actor *);
void actor_update_fade_yaw(Actor *);
void actor_update_removal_counter(u8 *);
void thrown_object_update(Actor *);
void actor_state_5_noop(s32);
void platform_start_parent_script(Actor *);
void actor_remove_at_animation_end(Actor *);
void actor_update_anvil_or_crossbow(Actor *);
void projectile_update_motion_and_hits(Actor *);
void actor_update_corpse(Actor *);
void actor_update_sinking_death(Actor *);
void player_update_shrinking_death(Actor *);
void actor_update_water_pull(Actor *);
void actor_update_banked_path(Actor *);
void actor_update_scripted_flight(u8 *);
void actor_update_swinging_carrier(u8 *);
void actor_update_dripping_pickup(Actor *);
void actor_update_aim_mount(Actor *);
void actor_update_timed_attachment(Actor *);
void actor_update_rolling(u8 *);
void actor_update_spinning_projectile(u8 *);
void actor_update_rideable(Actor *);
void actor_update_split_half(struct SplitBodyMotion *);
void level_w1_raptor_nest_actor_pre_update(s32);
void level_w1_raptor_nest_actor_post_update(s32);
void actor_update_transport(Actor *);
void actor_update_pushed_movement(Actor *);
void tank_update(Actor *);
void actor_update_immune_aim_view(Actor *);
void actor_update_immune_scripted_movement(Actor *);
void actor_update_flying_carrier(Actor *);

s32 gActorResetWord = 0;
void (*gActorPreUpdateCallbacks[2])(void *) = { NULL, (void (*)(void *))level_w1_raptor_nest_actor_pre_update };
void (*gActorPostUpdateCallbacks[2])(void *) = { NULL, (void (*)(void *))level_w1_raptor_nest_actor_post_update };
ActorStateCallback gActorStateCallbacks[43] = {
    NULL, player_update, actor_update_scripted_movement, (ActorStateCallback)actor_update_removal_counter,
    thrown_object_update, (ActorStateCallback)actor_state_5_noop, (ActorStateCallback)actor_state_6_noop,
                           actor_update_banked_path,
    actor_update_fade_yaw, (ActorStateCallback)actor_update_scripted_flight, actor_update_dripping_pickup,
                            (ActorStateCallback)actor_update_swinging_carrier,
    actor_update_flight, actor_update_death_effect_yaw, NULL, actor_refresh_immunity_and_pose,
    actor_update_water_pull, actor_update_scripted_movement, platform_start_parent_script,
        (ActorStateCallback)actor_update_spinning_projectile,
    (ActorStateCallback)actor_update_spinning_projectile, actor_update_flying_carrier, NULL, NULL,
    (ActorStateCallback)actor_update_rolling, (ActorStateCallback)actor_remove_if_dead, actor_update_pushed_movement,
     actor_remove_at_animation_end,
    actor_update_anvil_or_crossbow, NULL, tank_update, actor_update_rideable,
    actor_update_transport, projectile_update_motion_and_hits, NULL, actor_update_immune_scripted_movement,
    actor_update_aim_mount, actor_update_immune_aim_view, actor_update_timed_attachment, actor_update_corpse,
    (ActorStateCallback)actor_update_split_half, player_update_shrinking_death, actor_update_sinking_death,
};
