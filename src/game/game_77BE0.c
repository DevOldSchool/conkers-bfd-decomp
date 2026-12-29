#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_77BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

/* Per-ground-material table of func_1504BA38, three values for each of 20 materials: root offset, speed factor in tenths and speed in percent. Then the strafe angle of each direction-button combination, 0xFFFF for none, read by game_79F10, and six sound ids that game_80B80 picks from.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s8 D_80099140[60] = {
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
const u16 D_8009919C[6] = { 689, 693, 694, 695, 701, 702 };

typedef struct Game77BE0AttachmentActor {
    u8 pad0[0x14];
    f32 position[3];
    u8 pad20[0x70];
    s16 height;
    u16 attachment;
} Game77BE0AttachmentActor;

typedef struct Game77BE0Inner {
    u8 unk_0[0x1C];
    f32 unk_1C;
    u8 unk_20;
    u8 unk_21;
    s8 unk_22;
    u8 unk_23[0x33];
    u8 unk_56;
    u8 unk_57;
    u8 unk_58[0x10];
    s16 unk_68;
    u8 unk_6A[0x2B];
    u8 unk_95;
    u8 unk_96[0x8A];
    u8 unk_120;
    u8 unk_121[0x74];
    s8 unk_195;
    u8 unk_196[2];
    u8 unk_198;
} Game77BE0Inner;

void bzero(void *, s32);
s32 func_1504C8BC(void *);
void func_1504AF10(Game77BE0AttachmentActor *, s32, s32);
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
    OSContPad sp5C;
    f32 limit;

    D_800BE9EC = 0;
    gActorUpdateCount++;
    gActorUpdateSteps += gFrameSteps;
    gDebugActorIndex = 0;
    D_800CC2BC = 0;
    spawns_update(gLevel, 0, 0);
    D_800CC2B8 ^= 1;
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
        D_800D35DC = i + 1;
        D_800CC2BA = 0;
        result = 0;
        if (gMultiplayer != 0) {
            result = func_1504C8BC(p);
            if (result == 0) {
                continue;
            }
        }
        limit = 2.0f;
        if (i < gPlayerCountWithBots) {
            ((Game77BE0Inner *)p->extension)->unk_195 -= gFrameTicks;
            if (((Game77BE0Inner *)p->extension)->unk_195 < 0) {
                ((Game77BE0Inner *)p->extension)->unk_195 = 0;
            }
            p->extension->slamLanded = 0;
            if (i < 4) {
                gActorPad = gPlayerControllers[i];
            } else {
                bzero(&sp5C, sizeof(OSContPad));
                gActorPad = &sp5C;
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
            D_80086004[gSceneHeader->actorPreUpdateCallback](p);
        }
        if (!(p->taskAttributes & 0x200)) {
            if (gActorStateCallbacks[p->interaction_state] != NULL) {
                gActorStateCallbacks[p->interaction_state](p);
            }
        }
        if (p->interaction_state != 0) {
            actor_update_expression(p);
            func_1504AF10((Game77BE0AttachmentActor *)p, 0, 0);
            if (i < gPlayerCountWithBots && gRespawnAfterDeath == 0) {
                player_set_stat(p->playerIndex, 5, p->health);
            }
        }
        p->hasUpdated = 1;
        if (result == 2) {
            gFrameTicks = (u16)D_800CC2BA;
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
            D_8008600C[gSceneHeader->actorPostUpdateCallback](p);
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
                ((Game77BE0Inner *)p->extension)->unk_56 = 5;
            } else if (((Game77BE0Inner *)p->extension)->unk_56 != 0) {
                ((Game77BE0Inner *)p->extension)->unk_56--;
            }
        }
    }
    actors_scroll_textures();
    action_dialogue_update();
    gActorCurrent = gActors;
    gDebugActorIndex = 0;
    D_800D35DC = 0;
}
void bzero(void *, s32);
void func_150ED578(void *);

void actors_update_late(void) {
    s32 i;
    u8 *p;
    OSContPad sp48;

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
                    bzero(&sp48, sizeof(OSContPad));
                    gActorPad = &sp48;
                }
            }
            switch (p[4]) {
            case 0x28:
            case 0x77:
                func_150ED578(p);
                break;
            }
        }
    }
}
s32 func_1504AEF4(s32 arg0, s32 arg1) {
    if (arg0 == 0) {
        return 0;
    }
    return 0;
}

void func_1504AF10(Game77BE0AttachmentActor *arg0, s32 arg1, s32 arg2) {
    s32 selected;
    s32 index;
    s32 type;

    if (arg0->attachment && ((arg1 != 0) || ((arg0->attachment >> 15) == 0))) {
        selected = arg0->attachment & 0x7FFF;
        type = (arg0->attachment >> 12) & 7;
        if (type == 0) {
            type = func_1504AEF4(selected, (s32)&index);
            if (type != 0) {
                arg0->attachment = (type << 12) | index;
            }
        }
        index = arg0->attachment & 0xFFF;
        if (type == 3) {
            if (arg2 != 0) {
                gPlacedObjects[index].transformSource = 0;
                arg0->attachment = 0;
                return;
            }
            gPlacedObjects[index].transformSource =
                ((Actor *)arg0 - gActors) + 0x64;
            if (arg1 != 0) {
                gPlacedObjects[index].transformSource = 0;
                return;
            }
            gPlacedObjects[index].flags &= 0xFF9F;
            gPlacedObjects[index].flags |= 0x20;
            gPlacedObjects[index].x = (s32)arg0->position[0];
            gPlacedObjects[index].y = (s32)(arg0->position[1] + arg0->height);
            gPlacedObjects[index].z = (s32)arg0->position[2];
        }
    }
}
void func_15052408(void *);
void actor_update_water_current(s32);
void actor_play_sound(s32, void *);
void player_die(void *, s32);
f32 actor_slope_angles(void *, f32, f32, f32 *, f32);
void collision_get_slope_direction(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)


f32 func_1504B0FC(Actor *arg0, f32 arg1) {
    s8 boost;
    // RULE-EXCEPTION: uninitialised read, target is stored only in the in_water == 1 branch (0x1504B2B4-0x1504B2D4 swc1 0x70($sp)) but 0x1504B80C lwc1 $ft5,0x70($sp) reads it on the other path too; target = 0.0f scores 6147
    f32 target;
    f32 depth;
    f32 result;
    s8 stick;
    f32 step;
    f32 excess;
    f32 normalX;
    f32 normalZ;
    f32 length;
    f32 x;
    f32 pitch;

    result = 0.0f;
    ((Game77BE0Inner *)arg0->extension)->unk_68 = 0;
    arg0->unk_110 = 0;
    if (arg0->stunned == 0 && arg0->health != 0 && arg0->extension->aimState == 0) {
        stick = gActorPad->stick_x;
        boost = gActorPad->stick_y;
    } else {
        stick = 0;
        boost = 0;
    }
    if (((Game77BE0Inner *)arg0->extension)->unk_22 > 100) {
        boost = 80;
    }
    depth = (arg0->y_position - ((arg0->waterY - 60.0f) - 170.0f)) * 2.0f;
    if ((((Game77BE0Inner *)arg0->extension)->unk_20 & 1) || ((Game77BE0Inner *)arg0->extension)->unk_21 != 0) {
        arg0->unkB2 = 0;
        if (depth < 400.0f) {
            step = 8.0f * gActorTimeStep;
            if (boost > 10) {
                boost = 10;
            }
            if (depth + step > 400.0f) {
                step = 400.0f - depth;
            }
            arg0->y_position += step;
        }
    }
    // RULE-EXCEPTION: constant spelling, 1U keeps the constant in $v1 across the in_water tests (0x1504B22C li $v1,1); plain 1 scores 2735
    if (arg0->in_water == 1U) {
        arg0->fallStartY = arg0->y_position;
        if (arg0->waterY == -10000.0f) {
            func_15052408(arg0);
            return 0.0f;
        }
        if (boost != 0 || ((arg0->waterY - 60.0f) - 175.0f) < arg0->y_position) {
            target = boost * 2.25f;
        } else {
            target = arg0->pitch;
        }
        if (((Game77BE0Inner *)arg0->extension)->unk_21 != 0) {
            target = 0.0f;
        }
        actor_update_water_current((s32)arg0);
        if ((arg0->stunned != 0 && (arg0->health != 0 || arg0->y_velocity >= 60.0f)) ||
            arg0->animationId.uh == 0x262) {
            return 0.0f;
        }
        if (depth > 0.0f && arg0->animationId.uh != 0x22) {
            if (depth > 300.0f) {
                depth = 300.0f;
            }
            arg0->y_position += depth * arg1 * 0.002997f;
        }
    } else if ((arg0->gravity < 0.0f && arg0->y_velocity > 0.0f) ||
               (arg0->gravity > 0.0f && arg0->y_velocity < 0.0f)) {
        arg0->gravity = 0.0f;
        arg0->y_velocity = 0.0f;
    }
    if (arg0->in_water != 1U || arg0->heightAboveGround >= 10.0f ||
        arg0->y_position < (arg0->waterY - 60.0f) + 20.0f) {
        if (arg0->in_water == 1U) {
            if ((((arg0->waterY - 50.0f) < arg0->boxFrontY) || (((Game77BE0Inner *)arg0->extension)->unk_20 & 1)) &&
                arg0->health != 0) {
                if (arg0->unkB2 > 30) {
                    if (arg0->unkB2 > 1500) {
                        actor_play_sound(0x1A7, arg0);
                    } else if (arg0->unkB2 > 720) {
                        actor_play_sound(0x168, arg0);
                    }
                }
                arg0->unkB2 = 0;
            } else {
                arg0->unkB2 += gFrameTicks;
                if (arg0->unkB2 > 1560 || (arg0->health == 0 && arg0->extension->deathStage == 0)) {
                    arg0->unkB2 -= 60;
                    if (arg0->health >= 2) {
                        if (arg0->health == 4) {
                            actor_play_sound(0x499, arg0);
                        }
                        arg0->health--;
                    } else {
                        arg0->health = 0;
                        if (arg0->stunned != 0) {
                            arg0->gravity = 0.0f;
                            player_die(arg0, 4);
                        } else {
                            player_die(arg0, 3);
                        }
                    }
                } else if (arg0->unkB2 > 1440 && arg0->unkB2 < 1500) {
                    arg0->unkB2 += 120;
                    if (arg0->health < 4) {
                        actor_play_sound(0x499, arg0);
                    }
                }
            }
            if ((arg0->y_velocity != 0.0f || arg0->gravity != 0.0f) && arg0->gravity < 0.0f &&
                arg0->y_velocity > 0.0f) {
                arg0->gravity = 0.0f;
                arg0->y_velocity = 0.0f;
            }
            if (((arg0->waterY - 60.0f) - 175.0f) < arg0->y_position && arg0->animationId.uh != 0x28) {
                if (((Game77BE0Inner *)arg0->extension)->unk_1C < 2.5f) {
                    ((Game77BE0Inner *)arg0->extension)->unk_1C += 0.05f;
                }
            } else {
                ((Game77BE0Inner *)arg0->extension)->unk_1C = 0.0f;
            }
            arg0->y_position += ((Game77BE0Inner *)arg0->extension)->unk_1C * gActorTimeStep;
            excess = arg0->y_position - ((arg0->waterY - 60.0f) + 14.0f);
            if (excess > 0.0f) {
                excess *= 0.65f;
                arg0->y_position -= excess;
                ((Game77BE0Inner *)arg0->extension)->unk_1C = 0.0f;
            }
            if (((arg0->waterY - 60.0f) - 75.0f) < arg0->y_position) {
                target -= 30.0f;
            }
        }
        if (arg0->animationId.uh == 0x22 && target < -20.0f) {
            target = -20.0f;
        }
        if (arg0->heightAboveGround < 40.0f) {
            collision_get_slope_direction(arg0->groundTriangle, arg0->groundVertices, &normalX, &normalZ, &length,
                                          &x, &pitch);
            // RULE-EXCEPTION: dead store, the reference stores the result to x's home (0x1504B7F0 swc1 $fv0,0x4C($sp))
            x = actor_slope_angles(arg0, x, pitch, &pitch, 180.0f);
            if (pitch < arg0->pitch) {
                arg0->pitch += (pitch - arg0->pitch) * 0.2f;
            }
        }
        arg0->unk_BC = target - arg0->pitch;
        if (fabsf(arg0->unk_BC) < 2.7f * gActorTimeStep) {
            arg0->pitch = target;
        } else {
            if (arg0->unk_BC > 2.7f) {
                arg0->unk_BC = 2.7f;
            }
            if (arg0->unk_BC < -2.7f) {
                arg0->unk_BC = -2.7f;
            }
            arg0->pitch += arg0->unk_BC * gActorTimeStep;
        }
        if (arg0->pitch < -90.0f) {
            arg0->pitch = -90.0f;
        }
        if (arg0->pitch > 90.0f) {
            arg0->pitch = 90.0f;
        }
        if (((Game77BE0Inner *)arg0->extension)->unk_21 == 0) {
            if ((stick + 8) / 18 != 0) {
                arg0->moveAngle -= ((stick + 8) / 18 * gActorTimeStepPercent << 8) / 100;
                arg0->unk7E = 23;
            }
            result = arg0->target_speed;
        }
        // RULE-EXCEPTION: value-neutral (s8) cast, it gives this 1 its own register (0x1504B910 li $t8,1; 0x1504B974 sb $t8,0x80($s0)) and leaves $v1 to the 1U of the in_water tests; without it those tests load 1 into $at (38 instruction diff lines)
        *(s8 *)&arg0->counter2 = 1;
    } else {
        func_15052408(arg0);
        if (arg0->xz_velocity > 16.0f) {
            arg0->xz_velocity = 16.0f;
        }
        result = arg0->xz_velocity;
    }
    if (((Game77BE0Inner *)arg0->extension)->unk_95 != 0) {
        arg0->y_position = arg0->old_y_position;
        if ((arg0->waterY != -10000.0f && arg0->y_position < arg0->waterY - 60.0f) == 0) {
            arg0->in_water = 0;
        }
    }
    return result;
}

void func_1504BA38(Actor *arg0) {
    u8 i;
    s8 *entry;

    if (arg0->heightAboveGround > 10.0f) {
        arg0->targetRootOffsetY = 0;
        return;
    }
    i = arg0->groundMaterial & 0x1F;
    entry = &D_80099140[i * 3];
    if (entry[2] != 0 && arg0->speedPercent == 0) {
        arg0->speedPercent = entry[2];
    }
    if (entry[1] == 0) {
        arg0->targetRootOffsetY = entry[0];
        return;
    }
    arg0->targetRootOffsetY = (entry[0] - arg0->xz_velocity) * (entry[1] * 0.1f);
}
void actor_event_drop_carried(void);
void actor_event_set_carried_script(void);

void func_1504BAF0(Actor *arg0) {
    s16 temp_v0;
    u8 temp_v0_2;
    Actor *temp_v1;

    temp_v0 = (s16)(arg0->carriedActor - 0x64);
    if (temp_v0 >= 0) {
        temp_v1 = &gActors[temp_v0];
        if ((temp_v1->carrierActor >= 0x64) &&
            ((temp_v0_2 = temp_v1->id, temp_v0_2 == 0xA8) || (temp_v0_2 == 0xA9))) {
            gActorEventParameter = 3;
            actor_event_set_carried_script();
        }
    }
    actor_event_drop_carried();
}
extern void func_1504BAF0(Actor *arg0);
extern void actor_play_animation(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

void func_1504BB88(Actor *arg0) {
    s32 var_v0;

    var_v0 = arg0->taskAttributes;
    if (var_v0 & 0x10) {
        arg0->counter5 = 0xFF;
        arg0->disable_run = 0xFF;
        if (arg0->interaction_state == 1) {
            actor_play_animation((u8 *)arg0, 0xD6, 1.15f, 3.0f, 0.0f, 0.0f, 0);
        }
        var_v0 = (arg0->taskAttributes &= ~0x10);
    }
    if (var_v0 & 2) {
        if (arg0->carriedActor != 0) {
            func_1504BAF0(arg0);
            var_v0 = arg0->taskAttributes;
        }
        arg0->taskAttributes = var_v0 & ~2;
    }
}
typedef struct {
    u8 pad0[8];
    s16 unk_8;
    u8 unk_A;
    u8 unk_B;
    u8 unk_C[2];
    u16 unk_E;
    s16 unk_10;
    u8 unk_12[2];
    u16 unk_14;
    u8 unk_16;
    u8 unk_17[0x25];
    u8 unk_3C;
    u8 unk_3D[7];
    s8 field44;
    u8 pad45[5];
    s8 field4A;
    s8 field4B;
    u8 pad4C[6];
    u8 field52;
    u8 pad53;
    s8 field54;
    s8 field55;
    u8 pad56[0x34];
    s16 field_8A;
    u16 field_8C;
    s8 field_8E;
    s8 field_8F;
    u8 pad90[0x10E];
    u16 field19E;
    u16 field1A0;
} Game77BE0TimerState;

typedef struct Game77BE0State {
    u8 pad0[0x54];
    f32 unk_54;
    u8 unk_58[0x2C];
    u16 unk_84;
    u8 unk_86[3];
    u8 field89;
    u8 field8A;
    u8 pad8B[0x1F];
    u8 unk_AA;
    u8 unk_AB[3];
    u8 fieldAE;
    u8 padAF[0x58];
    u8 field107;
    u8 pad108[0x1D];
    u8 field125;
    u8 pad126[0xAA];
    s8 field1D0;
    u8 pad1D1[0x57];
    u8 field228;
    u8 pad229[0x4D];
    u8 unk_276;
    u8 unk_277[0xB];
    s16 unk_282;
    u8 unk_284[0x98];
    Game77BE0TimerState *field_31C;
} Game77BE0State;

void func_1504BC38(Game77BE0State *arg0) {

    if (arg0->field89 != 0 && arg0->field89 < 250) {
        if (gFrameSteps >= arg0->field89) arg0->field89 = 0;
        else arg0->field89 = arg0->field89 - gFrameSteps;
    }
    if (arg0->field228 != 0) {
        s32 timer = arg0->field228;
        if (gFrameSteps >= arg0->field228) arg0->field228 = 0;
        else arg0->field228 = timer - gFrameSteps;
    }
    if (arg0->fieldAE != 0) arg0->fieldAE = arg0->fieldAE - 1;
    if (arg0->field8A != 255) {
        if (gFrameSteps >= arg0->field8A) arg0->field8A = 0;
        else arg0->field8A = arg0->field8A - gFrameSteps;
    }
    if (arg0->field125 != 255) {
        if (gFrameSteps >= arg0->field125) arg0->field125 = 0;
        else arg0->field125 = arg0->field125 - gFrameSteps;
    }
    if (arg0->field_31C->field4A > 0) arg0->field_31C->field4A = arg0->field_31C->field4A - gFrameSteps;
    if (arg0->field_31C->field4B > 0) arg0->field_31C->field4B = arg0->field_31C->field4B - gFrameSteps;
    if (arg0->field_31C->field44 > 0) arg0->field_31C->field44 = arg0->field_31C->field44 - gFrameSteps;
    if (arg0->field107 != 0) arg0->field107 = arg0->field107 - 1;
    if (arg0->field1D0 > 0) arg0->field1D0 = arg0->field1D0 - gFrameSteps;
    if (arg0->field_31C->field54 > 0) arg0->field_31C->field54 = arg0->field_31C->field54 - gFrameSteps;
    if (arg0->field_31C->field55 != 0) arg0->field_31C->field55 = arg0->field_31C->field55 - 1;
    arg0->field_31C->field52 >>= 1;
    if (arg0->field_31C->field19E != 0) {
        if (gFrameTicks < arg0->field_31C->field19E) arg0->field_31C->field19E = arg0->field_31C->field19E - gFrameTicks;
        else arg0->field_31C->field19E = 0;
    }
    if (arg0->field_31C->field1A0 != 0) {
        if (gFrameTicks < arg0->field_31C->field1A0) {
            arg0->field_31C->field1A0 = arg0->field_31C->field1A0 - gFrameTicks;
            return;
        }
        arg0->field_31C->field1A0 = 0;
    }
}

f32 math_sin(f32);

void player_update_drunk_movement(Actor *actor, u16 *heading, f32 *speed, s8 *tilt) {
    // RULE-EXCEPTION: constant-only local; see the compiler-deleted test on it below
    s32 swayHeading = FALSE;
    f32 sway;
    f32 phase;

    phase = ((Game77BE0TimerState *)actor->extension)->unk_B * 0.024543693f;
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
    ((Game77BE0TimerState *)actor->extension)->unk_B += 2;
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
            ((Game77BE0TimerState *)actor->extension)->unk_14 = random_u32() % 25000U - 0x30D4;
        }
        gActorAimYawTarget = ((Game77BE0TimerState *)actor->extension)->unk_14;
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
    if (extension->unk6B != 0) {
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
            actor->unk100 &= 0xF3;
            D_800CC2BC |= 0x80;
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
            if (pressed == 0 || D_800CC2B1 != 0 || extension->currentAction != 0 ||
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
                    actor->unk100 |= 0x10;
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
    } else if (actor->animationId.uh == 0x21 && D_800CC2B1 == 0 && actor->stickSpeed == 0.0f &&
               (gActorPad->button & 0x2000)) {
        actor_play_animation((u8 *)actor, 0x16, 1.5f, 6.0f, 0.0f, 0.0f, 0);
    }
}

void func_1504C854(Game77BE0State *arg0) {
    s8 temp_v1;
    s8 temp_v1_2;
    Game77BE0TimerState *temp_v0;
    Game77BE0TimerState *temp_v0_2;

    gActorButtonsPressed = arg0->field_31C->field_8C;
    temp_v0 = arg0->field_31C;
    temp_v1 = temp_v0->field_8E;
    if (temp_v1 > 0) {
        temp_v0->field_8E = temp_v1 - gFrameSteps;
    } else {
        temp_v0->field_8A = 0;
    }
    temp_v0_2 = arg0->field_31C;
    temp_v1_2 = temp_v0_2->field_8F;
    if (temp_v1_2 > 0) {
        temp_v0_2->field_8F = temp_v1_2 - gFrameSteps;
        return;
    }
    temp_v0_2->field_8C = 0;
}

s32 func_1504C8BC(void *arg0) {
    ActorExtension *extension;

    extension = ((Actor *)arg0)->extension;
    if (extension == 0) {
        return 1;
    }
    if (((Actor *)arg0)->jointMatrices != NULL || gLevel == LEVEL_WMP_VOLCANO_RACE || ((Actor *)arg0)->interaction_state == 0x25) {
        extension->pad1A8 = 0;
        return 1;
    }
    if ((((Actor *)arg0)->playerIndex & 1) == D_800CC2B8) {
        if (extension->pad1A8 != 0) {
            D_800CC2BA = (s16)gFrameTicks;
            gFrameTicks += (u32)((Actor *)arg0)->extension->pad1A8;
            gFrameTimeStep = (f32)gFrameTicks * 0.5f;
            if (gFrameTimeStep != 0.0f) {
                gFrameTimeStepInverse = 1.0f / gFrameTimeStep;
            } else {
                gFrameTimeStepInverse = 0.0f;
            }
            ((Actor *)arg0)->extension->pad1A8 = 0;
            return 2;
        }
        return 1;
    }
    extension->pad1A8 += (u32)gFrameTicks;
    return 0;
}
void func_1504C9E4(Actor *arg0, s8 aimPitch, u8 arg2) {
    s32 diff;
    s32 old;
    s32 step;

    diff = ((arg0->aimPitch - aimPitch) & 0xFF);
    if (diff != 0) {
        step = 3;
        if (arg2 == 0x10) {
            step = 6;
        }
        old = diff;
        if (diff >= 0x80) {
            arg0->aimPitch += step;
        } else {
            arg0->aimPitch -= step;
        }
        diff = (arg0->aimPitch - aimPitch) & 0xFF;
        if ((old ^ diff) & 0x80) {
            arg0->aimPitch = aimPitch;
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
typedef void (*Game77BE0StateCallback)(Actor *);
struct SplitBodyMotion;

void player_update(Actor *);
void func_15052458(s32);
void func_15052464(u8 *);
void func_150528C8(Actor *);
void func_15052EF0(Actor *);
void func_150536E8(Actor *);
void func_1505371C(Actor *);
void func_15053894(u8 *);
void thrown_object_update(Actor *);
void func_150548D8(s32);
void func_150548E4(Actor *);
void func_15054A0C(Actor *);
void func_15054A94(Actor *);
void func_1505528C(Actor *);
void func_15055B64(Actor *);
void func_15055BF8(Actor *);
void func_15055D48(Actor *);
void func_150B10F0(Actor *);
void func_150B12FC(Actor *);
void func_150B1484(u8 *);
void func_150B17DC(u8 *);
void func_150B19E0(Actor *);
void func_150BDB70(Actor *);
void func_150C3230(Actor *);
void func_150C3574(u8 *);
void func_150C3994(u8 *);
void func_150CE740(Actor *);
void actor_update_split_half(struct SplitBodyMotion *);
void level_w1_raptor_nest_actor_pre_update(s32);
void level_w1_raptor_nest_actor_post_update(s32);
void func_150D7928(Actor *);
void func_150E0BE0(Actor *);
void func_150ED748(Actor *);
void func_150EEC84(Actor *);
void func_150EEDA8(Actor *);
void func_150F34F4(Actor *);

s32 D_80086000 = 0;
void (*D_80086004[2])(void *) = { NULL, (void (*)(void *))level_w1_raptor_nest_actor_pre_update };
void (*D_8008600C[2])(void *) = { NULL, (void (*)(void *))level_w1_raptor_nest_actor_post_update };
Game77BE0StateCallback gActorStateCallbacks[43] = {
    NULL, player_update, func_15052590, (Game77BE0StateCallback)func_15053894,
    thrown_object_update, (Game77BE0StateCallback)func_150548D8, (Game77BE0StateCallback)func_15052458, func_150B12FC,
    func_1505371C, (Game77BE0StateCallback)func_150B1484, func_150B19E0, (Game77BE0StateCallback)func_150B17DC,
    func_150528C8, func_150536E8, NULL, func_15052EF0,
    func_150B10F0, func_15052590, func_150548E4, (Game77BE0StateCallback)func_150C3994,
    (Game77BE0StateCallback)func_150C3994, func_150F34F4, NULL, NULL,
    (Game77BE0StateCallback)func_150C3574, (Game77BE0StateCallback)func_15052464, func_150E0BE0, func_15054A0C,
    func_15054A94, NULL, func_150ED748, func_150CE740,
    func_150D7928, func_1505528C, NULL, func_150EEDA8,
    func_150BDB70, func_150EEC84, func_150C3230, func_15055B64,
    (Game77BE0StateCallback)actor_update_split_half, func_15055D48, func_15055BF8,
};
