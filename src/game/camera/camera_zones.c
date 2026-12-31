#include "types.h"
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_zones.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct Game15BD90State {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA[6];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} Game15BD90State;

typedef struct Game15BD90Command {
    u32 type;
    s16 unk4;
    s16 unk6;
    u32 unk8;
    u8 unkC[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 unk16[6];
    u32 unk1C;
    u32 unk20;
    u8 unk24[0x10];
    s16 unk34;
    s16 unk36;
} Game15BD90Command;

typedef struct Game15BD90Actor {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x54];
    s32 flags;
    u8 pad88[0xAC];
    s32 angleOffsetPreset;
    u8 pad138[0x58];
    f32 targetVerticalOffset;
    u8 unk194[0x20];
    s16 distancePreset;
    u8 unk1B6[0xE];
    s16 unk1C4;
    u8 unk1C6[0x1A];
    s16 allowedPresets;
    u8 unk1E2[0xE];
    s16 unk1F0;
    u8 unk1F2[0x4A];
    u8 snapUpdates;
    u8 viewIndex;
    u8 unk23E[0x34];
    s16 cameraPointIndex;
    s16 fixedTransitionStatus;
    u8 unk276[2];
    f32 fixedMaxDistance;
    Vec3f unk27C;
    Vec3f fixedPosition;
    u8 unk294[0x10];
    Vec3f focus;
    u8 unk2B0[0x48];
    Vec3f position;
    u8 unk304[0x44];
    f32 targetHeight;
    f32 defaultHeight;
    u8 unk350[0x1C];
    u16 *controller;
    f32 distance;
    f32 targetDistance;
    u8 unk378[4];
    f32 yaw;
    u8 unk380[4];
    f32 controlYaw;
    u8 unk388[0x14];
    f32 yawRadians;
    u8 unk3A0[0x30];
    Actor *target;
    ActorExtension *unk3D4;
    u8 unk3D8[0x204];
    f32 panButtonYaw;
    u8 unk5E0[0x10];
    s32 unk5F0;
    u8 unk5F4[0x20];
    Vec3f *activeFacedPoint;
    Vec3f facedPoint;
    u8 unk624[4];
    s32 unk628;
    f32 unk62C;
    u8 unk630[0x40];
    f32 focusFollowFraction;
    u8 unk674[0x54];
    s32 zoneCommandApplied;
    Game15BD90State state;
    Game15BD90Command command;
    s32 heldZone;
    s32 lastMagnitudesZone;
    s16 unk73C;
    u8 unk73E[0x76];
    f32 timeStep;
    u8 unk7B8[0x138];
    f32 railTargetX;
    f32 pathVelocityX;
    f32 railTargetY;
    f32 pathVelocityY;
    f32 railTargetZ;
    f32 pathVelocityZ;
    f32 pathFollowRate;
    f32 pathFollowResponse;
    f32 targetPathFollowRate;
    f32 targetPathFollowResponse;
    f32 pathFollowRateVelocity;
    f32 pathFollowResponseVelocity;
    u16 pathFlags;
    u8 unk922[2];
    f32 pathDistance;
    f32 railMagnitudeY;
    u8 pathActive;
    u8 unk92D[0x1B];
    s8 keepOutActive;
} Game15BD90Actor;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 cosf(f32);
f32 sinf(f32);
void vector_add(void *, void *, void *);
void vector_scale(void *, f32, void *);
void vector_get_direction(void *, void *, void *);
void math_spring_to_target(f32 *, f32, f32 *, f32, f32, f32);
Actor *actor_find_by_spawn_index(s32);
s32 spawn_find_index_by_id(u8);
s32 path_nodes_find_nearest(f32, f32, f32, s8, s8);
f32 math_cos(f32);
f32 math_sin(f32);
f32 vector_dot(void *, void *);
void camera_update_look_at_height(void *, f32 *);
void camera_enter_aim(void *, s32);
void camera_update_angles(void *);
void camera_update_angle_offsets(void *, f32 *, f32 *);
void camera_init_line(u8 *);
void camera_update_height(void *);
void camera_apply_zone_flags(Game15BD90Actor *arg0, s32 arg1);

void camera_apply_zone(Game15BD90Actor *actor) {
    Game15BD90Command *command;
    Game15BD90State *state;
    s32 id;

    if (actor->mode & 0x100) {
        return;
    }
    if (actor->unk73C != 0) {
        return;
    }
    camera_restore_mode(actor, CAMERA_SLOT_SFLY);
    command = &actor->command;
    state = &actor->state;
    if (actor->mode & 0x40000) {
        return;
    }
    if (state->unk2 != command->unk4) {
        actor->pathActive = 0;
        state->unk2 = command->unk4;
        state->unk6 = 0;
        camera_restore_mode(actor, CAMERA_SLOT_FIXED);
        camera_restore_mode(actor, CAMERA_SLOT_SFLY);
        camera_restore_mode(actor, CAMERA_SLOT_ZONES);
        camera_restore_mode(actor, CAMERA_SLOT_ZONE_FLAGS);
    }
    if (command->type != 4 && actor->unk3D4->deathStage != 0 && actor->pathActive == 0) {
        state->unk6 = 1;
    }
    if (state->unk6 != 0) {
        camera_restore_mode(actor, CAMERA_SLOT_FIXED);
    }
    if (actor->state.unk0 != 0 && state->unk6 == 0 && state->unk8 == 0) {
        state->unk4 = command->type;
        if (command->type != 10) {
            camera_apply_zone_flags(actor, command->unk8);
        }
        if (command->type == 4) {
            actor->cameraPointIndex = -1;
            actor->zoneCommandApplied = 1;
            actor->unk1C4 = actor->distancePreset;
            actor->unk1F0 = actor->allowedPresets;
            return;
        }
        if (command->type == 7) {
            s32 i;
            f32 bestDist;
            Vec3f offset;
            Vec3f edge;
            Vec3f projection;
            Vec3f pos;
            Vec3f other;
            // RULE-EXCEPTION: uninitialised read of best, asm stores 0x7C($sp) only at 0x1512EC08 (sw $at, 0x0($t2)) inside the if; read at 0x1512EEE8 (lwc1 $ft3, 0x7C($sp))
            Vec3f best;
            Vec3f point;
            f32 dist;
            PathNode *node;
            s32 index;

            index = path_nodes_find_nearest(actor->position.x, actor->position.y, actor->position.z, 7, 0);
            node = &gPathNodes[index];
            bestDist = 1e14f;
            if (actor->mode & 0x100) {
                return;
            }
            pos.x = node->pos[0];
            pos.y = node->pos[1];
            pos.z = node->pos[2];
            vector_subtract(&pos, &actor->position, &offset);
            for (i = 0; i < 5; i++) {
                u8 next = node->links[i];

                if (next != 0xFF) {
                    other.x = gPathNodes[next].pos[0];
                    other.y = gPathNodes[next].pos[1];
                    other.z = gPathNodes[next].pos[2];
                    vector_get_direction(&pos, &other, &edge);
                    vector_scale(&edge, vector_dot(&edge, &offset), &projection);
                    vector_add(&pos, &projection, &point);
                    dist = (actor->position.x - point.x) * (actor->position.x - point.x) +
                           (actor->position.y - point.y) * (actor->position.y - point.y) +
                           (actor->position.z - point.z) * (actor->position.z - point.z);
                    if (dist < bestDist) {
                        bestDist = dist;
                        best = point;
                    }
                }
            }
            if (camera_save_mode(actor, actor->mode, 0, actor->angleOffsetPreset, CAMERA_SLOT_FIXED) != 0) {
                actor->zoneCommandApplied = 1;
                actor->flags &= 0x7FFFFFF9;
                actor->pathFlags = command->unk8;
                actor->pathDistance = command->unk1C;
                actor->railMagnitudeY = command->unk20;
                if (actor->pathFlags & 1) {
                    actor->flags |= 4;
                }
                if (actor->pathFlags & 2) {
                    actor->flags |= 2;
                }
                if (actor->pathFlags & 7) {
                    actor->flags |= 0x20000;
                }
                actor->pathActive = 1;
            }
            if (actor->pathFlags & 0x20) {
                actor->flags |= 8;
            } else {
                actor->flags &= ~8;
            }
            actor->targetPathFollowRate = 1.5f;
            actor->targetPathFollowResponse = 2.5f;
            if ((actor->pathFlags & 2) && (*actor->controller & 7)) {
                actor->flags |= 8;
                actor->targetPathFollowRate *= 0.25f;
                actor->targetPathFollowResponse *= 0.25f;
            } else if (actor->pathFlags & 0x40) {
                if (actor->target->xz_velocity > 30.0f) {
                    actor->targetPathFollowRate *= 7.0f;
                    actor->targetPathFollowResponse *= 7.0f;
                } else {
                    actor->targetPathFollowRate *= 4.0f;
                    actor->targetPathFollowResponse *= 4.0f;
                }
                actor->flags |= 0x20000;
            }
            if (actor->snapUpdates) {
                actor->pathFollowRateVelocity = 0.0f;
                actor->pathFollowRate = actor->targetPathFollowRate;
                actor->pathFollowResponseVelocity = 0.0f;
                actor->pathFollowResponse = actor->targetPathFollowResponse;
            } else {
                math_spring_to_target(&actor->pathFollowRate, actor->targetPathFollowRate, &actor->pathFollowRateVelocity, 1.5f, 2.0f, actor->timeStep);
                math_spring_to_target(&actor->pathFollowResponse, actor->targetPathFollowResponse, &actor->pathFollowResponseVelocity, 1.5f, 2.0f, actor->timeStep);
            }
            if (!(actor->pathFlags & 0x10)) {
                if (actor->snapUpdates) {
                    actor->pathVelocityX = 0.0f;
                    actor->pathVelocityZ = 0.0f;
                    actor->position.x = best.x;
                    actor->position.z = best.z;
                } else {
                    math_spring_to_target(&actor->position.x, best.x, &actor->pathVelocityX, actor->pathFollowRate, actor->pathFollowResponse, actor->timeStep);
                    math_spring_to_target(&actor->position.z, best.z, &actor->pathVelocityZ, actor->pathFollowRate, actor->pathFollowResponse, actor->timeStep);
                }
            }
            if (!(actor->pathFlags & 8)) {
                if (actor->snapUpdates) {
                    actor->position.y = best.y;
                    actor->pathVelocityY = 0.0f;
                } else {
                    math_spring_to_target(&actor->position.y, best.y, &actor->pathVelocityY, actor->pathFollowRate, actor->pathFollowResponse, actor->timeStep);
                }
            }
            camera_update_angles(actor);
            actor->pathDistance = command->unk1C;
            actor->railMagnitudeY = command->unk20;
            actor->targetDistance = actor->pathDistance;
            actor->targetHeight = actor->railMagnitudeY;
            if (actor->pathFlags & 4) {
                actor->heldZone = command->unk4 | 0x4000;
                actor->lastMagnitudesZone = 1;
            }
            return;
        }
        if (command->type == 5) {
            if (camera_save_mode(actor, 0x40, 0, 0, CAMERA_SLOT_FIXED) != 0) {
                actor->flags &= ~0xE;
                actor->flags |= 0x200;
                actor->unk27C = actor->position;
            }
            if (command->unk8 == 5 || command->unk8 == 0x11) {
                if (actor->cameraPointIndex != command->unk1C) {
                    actor->cameraPointIndex = command->unk1C;
                    gCameraFixedPoint = gCameraPoints;
                    gCameraFixedPoint = &gCameraFixedPoint[actor->cameraPointIndex];
                    actor->fixedMaxDistance = command->unk20;
                    actor->fixedPosition.x = gCameraFixedPoint->x;
                    actor->fixedPosition.y = gCameraFixedPoint->y;
                    actor->fixedPosition.z = gCameraFixedPoint->z;
                    actor->unk5F0 |= 4;
                    actor->position.x = actor->fixedPosition.x;
                    actor->position.y = actor->fixedPosition.y;
                    actor->position.z = actor->fixedPosition.z;
                    actor->unk27C.x = actor->fixedPosition.x;
                    actor->unk27C.y = actor->fixedPosition.y;
                    actor->unk27C.z = actor->fixedPosition.z;
                    camera_place_on_actor((Camera *)actor, actor->target);
                    actor->snapUpdates = 1;
                }
            } else {
                actor->cameraPointIndex = command->unk1C;
                gCameraFixedPoint = gCameraPoints;
                gCameraFixedPoint = &gCameraFixedPoint[actor->cameraPointIndex];
                actor->fixedPosition.x = gCameraFixedPoint->x;
                actor->fixedPosition.y = gCameraFixedPoint->y;
                actor->fixedPosition.z = gCameraFixedPoint->z;
                actor->fixedMaxDistance = command->unk20;
            }
            actor->fixedTransitionStatus = command->unk8;
            actor->zoneCommandApplied = 1;
            return;
        }
        if (command->type == 0xB) {
            state->unk24 = command->unk1C;
            state->unk28 = command->unk20;
            state->unk2C = command->unk8;
            return;
        }
        if (command->type == 0xA || command->type == 0xE) {
            Actor *target;
            f32 dist;

            id = spawn_find_index_by_id(command->unk1C);
            target = actor_find_by_spawn_index(id);
            if (target == NULL) {
                return;
            }
            if (camera_save_mode(actor, 0x400, 0, actor->angleOffsetPreset, CAMERA_SLOT_ZONES) != 0) {
                if (command->type == 0xE) {
                    camera_enter_aim(actor, target - gActors);
                }
                actor->flags &= ~8;
                actor->unk628 = 0;
                actor->activeFacedPoint = &actor->facedPoint;
                actor->zoneCommandApplied = 1;
                actor->unk62C = 0.0f;
                actor->panButtonYaw = 0.0f;
                dist = sqrtf((actor->position.x - target->x_position) * (actor->position.x - target->x_position) +
                             (actor->position.z - target->z_position) * (actor->position.z - target->z_position));
                actor->facedPoint.x = -sinf(actor->yaw * 0.017453292f) * dist + actor->focus.x;
                actor->facedPoint.y = actor->focus.y;
                actor->facedPoint.z = -cosf(actor->yaw * 0.017453292f) * dist + actor->focus.z;
                actor->controlYaw = actor->yaw;
            }
            if (command->type == 0xE) {
                actor->facedPoint.x = gActors[actor->viewIndex].x_position;
                actor->facedPoint.y = gActors[actor->viewIndex].y_position;
                actor->facedPoint.z = gActors[actor->viewIndex].z_position;
            } else if (actor->snapUpdates) {
                actor->facedPoint.x = target->x_position;
                actor->facedPoint.y = target->y_position;
                actor->facedPoint.z = target->z_position;
            } else {
                actor->facedPoint.x += (target->x_position - actor->facedPoint.x) * 0.04f;
                actor->facedPoint.y += (target->y_position - actor->facedPoint.y) * 0.04f;
                actor->facedPoint.z += (target->z_position - actor->facedPoint.z) * 0.04f;
            }
            if (command->unk8 != 0) {
                actor->targetDistance = command->unk20;
            }
            if (command->unk8 != 0) {
                f32 height;

                height = (f32)command->unk8 - (actor->focus.y - actor->facedPoint.y);
                actor->defaultHeight = height;
                command->unk34 = command->unk8;
            }
            return;
        }
        if (command->type == 0xF) {
            if (camera_save_mode(actor, 0x800000, 0, actor->angleOffsetPreset, CAMERA_SLOT_ZONES) != 0) {
                actor->angleOffsetPreset = 0;
                actor->flags |= 0x200;
                actor->flags &= ~8;
                camera_init_line((u8 *)actor);
            }
            return;
        }
        if (command->type == 3) {
            if (camera_save_mode(actor, 0x400, 0, actor->angleOffsetPreset, CAMERA_SLOT_ZONES) != 0) {
                actor->unk628 = 0;
                actor->flags |= 8;
                actor->activeFacedPoint = &actor->facedPoint;

                actor->unk62C = 0.0f;
                actor->panButtonYaw = 0.0f;
                actor->targetDistance = command->unk1C;
                actor->defaultHeight = command->unk20;
                command->unk34 = command->unk20;
                actor->zoneCommandApplied = 1;
            }
            actor->facedPoint.x = command->unk10;
            actor->facedPoint.y = command->unk12;
            actor->facedPoint.z = command->unk14;
            actor->targetDistance = command->unk1C;
            return;
        }
        if (command->type == 2) {
            f32 step;

            if (camera_save_mode(actor, 0x2000, 0, actor->angleOffsetPreset, CAMERA_SLOT_ZONES) != 0) {
                actor->targetDistance = command->unk1C;
                actor->defaultHeight = command->unk20;
                command->unk34 = command->unk20;
            }
            actor->zoneCommandApplied = 1;
            camera_update_height(actor);
            actor->distance = sqrtf((actor->position.x - actor->focus.x) * (actor->position.x - actor->focus.x) +
                                 (actor->position.z - actor->focus.z) * (actor->position.z - actor->focus.z));
            if (actor->distance < actor->targetDistance) {
                step = actor->targetDistance - actor->distance;
                actor->position.x += step * state->unk14 * math_sin(actor->yawRadians);
                actor->position.z += step * state->unk14 * math_cos(actor->yawRadians);
                state->unk14 += 0.005f;
                state->unk14 = (state->unk14 > 0.04f) ? 0.04f : state->unk14;
            }
            camera_update_angle_offsets(actor, NULL, NULL);
            return;
        }
        if (command->type == 1 || command->type == 0) {
            f32 dist;
            f32 step;

            dist = sqrtf((actor->position.x - command->unk10) * (actor->position.x - command->unk10) +
                         (actor->position.z - command->unk14) * (actor->position.z - command->unk14));
            if (actor->zoneCommandApplied == 0 || command->type == 0) {
                if (camera_save_mode(actor, actor->mode, 0, actor->angleOffsetPreset, CAMERA_SLOT_ZONES) != 0) {
                    actor->zoneCommandApplied = 1;
                    actor->targetDistance = command->unk1C;
                    actor->defaultHeight = command->unk20;
                    command->unk34 = command->unk20;
                    actor->flags &= ~4;
                    if (command->type == 0) {
                        actor->heldZone = command->unk4 | 0x4000;
                        actor->lastMagnitudesZone = 1;
                    }
                }
            }
            actor->targetDistance = command->unk1C;
            actor->defaultHeight = actor->targetHeight = command->unk20;
            command->unk34 = command->unk20;
            if (dist < actor->targetDistance && command->type == 1) {
                step = actor->targetDistance - dist;
                actor->position.x += step * state->unk14 * math_sin(actor->yawRadians);
                actor->position.z += step * state->unk14 * math_cos(actor->yawRadians);
                state->unk14 += 0.0025f;
                state->unk14 = (state->unk14 > 0.04f) ? 0.04f : state->unk14;
            }
            if (command->type == 1) {
                state->unk18 += (command->unk10 - state->unk18) * 0.04f;
                state->unk20 += (command->unk14 - state->unk20) * 0.04f;
                actor->focus.x += (state->unk18 - actor->focus.x) * 0.5f;
                actor->focus.z += (state->unk20 - actor->focus.z) * 0.5f;
            }
            if (command->type != 0) {
                camera_update_height(actor);
                camera_update_look_at_height(actor, NULL);
                state->unk10 = 0.0f;
            }
            return;
        }
        if (command->type == 0xD) {
            camera_save_mode(actor, actor->mode, 0, actor->angleOffsetPreset, CAMERA_SLOT_ZONES);
            return;
        }
    }
    state->unk24 = 0.0f;
    state->unk28 = 0.0f;
    state->unk2C = 0.0f;
    if (actor->state.unk0 == 0) {
        state->unk6 = 0;
    }
    if (actor->zoneCommandApplied == 1 && state->unk4 == 1) {
        state->unk18 = actor->focus.x + (state->unk18 - actor->focus.x) * 0.5f;
        state->unk20 = actor->focus.z + (state->unk20 - actor->focus.z) * 0.5f;
        state->unk14 = 0.0f;
    }
    if (actor->mode == 0x40) {
        actor->cameraPointIndex = -1;
        camera_restore_mode(actor, CAMERA_SLOT_FIXED);
    }
    if (actor->zoneCommandApplied == 1) {
        if (state->unk4 == 0) {
            state->unk18 = actor->focus.x;
            state->unk20 = actor->focus.z;
        }
        if (state->unk4 == 0xE) {
            actor->focusFollowFraction = 0.01f;
            camera_enter_aim(actor, actor->viewIndex);
        }
    }
    if (actor->snapUpdates) {
        state->unk18 = actor->focus.x;
        state->unk20 = actor->focus.z;
        state->unk10 = 1.0f;
    } else {
        state->unk18 += (actor->focus.x - state->unk18) * state->unk10;
        state->unk20 += (actor->focus.z - state->unk20) * state->unk10;
    }
    actor->focus.x = state->unk18;
    actor->focus.z = state->unk20;
    state->unk10 += 0.015f;
    state->unk10 = (state->unk10 > 1.0f) ? 1.0f : state->unk10;
    if (state->unk10 != 1.0f && state->unk4 == 1) {
        state->unk8 = 1;
    } else {
        state->unk8 = 0;
    }
    if (actor->zoneCommandApplied == 1) {
        actor->cameraPointIndex = -1;
        actor->activeFacedPoint = NULL;
        actor->zoneCommandApplied = 0;
        command->unk34 = 0;
        command->type = 0xD;
        actor->railTargetX = 0.0f;
        actor->pathVelocityX = 0.0f;
        actor->railTargetY = 0.0f;
        actor->pathVelocityY = 0.0f;
        actor->railTargetZ = 0.0f;
        actor->pathVelocityZ = 0.0f;
        actor->targetPathFollowRate = 0.0f;
        actor->pathFollowRate = 0.0f;
        actor->pathFollowRateVelocity = 0.0f;
        actor->targetPathFollowResponse = 0.0f;
        actor->pathFollowResponse = 0.0f;
        actor->pathFollowResponseVelocity = 0.0f;
        actor->pathFlags = 0;
        actor->pathActive = 0;
        actor->keepOutActive = 0;
        actor->controlYaw = actor->yaw;
        actor->pathDistance = 0;
        actor->railMagnitudeY = 0;
        camera_restore_mode(actor, CAMERA_SLOT_AIM);
        camera_restore_mode(actor, CAMERA_SLOT_FIXED);
        camera_restore_mode(actor, CAMERA_SLOT_SFLY);
        camera_restore_mode(actor, CAMERA_SLOT_ZONES);
        camera_restore_mode(actor, CAMERA_SLOT_ZONE_FLAGS);
    }
}

void camera_apply_zone_flags(Game15BD90Actor *camera, s32 action) {
    switch (action) {
    case 1:
        camera_save_mode(camera, camera->mode, 0, 0, CAMERA_SLOT_ZONE_FLAGS);
        break;
    case 2:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags &= ~8;
        break;
    case 3:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x10000000;
        break;
    case 8:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x80;
        break;
    case 9:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags &= ~8;
        camera->flags |= 0x80;
        break;
    case 11:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x4000;
        break;
    case 12:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x8000;
        break;
    case 13:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x20000;
        break;
    case 16:
        camera_save_mode(camera, 8, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        break;
    case 14:
        camera_save_mode(camera, 2, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        break;
    case 18:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x100000;
        break;
    case 19:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x400000;
        break;
    case 21:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->targetVerticalOffset = 0.0f;
        break;
    case 22:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x800;
        camera->targetVerticalOffset = -30.0f;
        break;
    case 25:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x40;
        break;
    case 23:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x01000000;
        break;
    case 24:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x80000000;
        break;
    case 26:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x10;
        break;
    case 27:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x20;
        break;
    case 28:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x10;
        camera->flags &= ~8;
        break;
    case 29:
        camera_save_mode(camera, camera->mode, 0, camera->angleOffsetPreset, CAMERA_SLOT_ZONE_FLAGS);
        camera->flags |= 0x01000010;
        camera->flags &= ~8;
        break;
    case 30:
        camera_place_on_actor((Camera *)camera, camera->target);
        break;
    }
}
