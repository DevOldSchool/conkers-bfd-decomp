#include "types.h"
#include <PR/os_cont.h>
#include "game_path.h"
#include "game_functions.h"
#define F3DEX_GBI_2
#include <PR/gbi.h>
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_83300.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

/* Three tables of this unit's own functions.
 * gModel92AnimationDurations: the run time of animations 20 to 23 of character 0x92, which animation_start reads by
 * the animation id less 20. The index has no check; four entries reach the next table.
 * gSound61EAnimations: the animation list, ended by 0, that player_choose_animation hands to the sound callback
 * sound_callback_follow_actor_animation_runtime.
 * gModel5BBlinkTextures: the eye texture of each blink step (0 to 2) of character 0x5B, which actors_scroll_textures
 * reads.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 gModel92AnimationDurations[4] = { 533, 270, 264, 585 };
const u16 gSound61EAnimations[2] = { 0xE9, 0 };
const s32 gModel5BBlinkTextures[3] = { 18, 11, 19 };

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void actor_keep_in_zone_set(Actor *actor, s32 zone) {
    ZonePillar *pillars;
    s32 i;
    s32 count;
    s32 outside;
    s32 found;
    f32 bestX;
    f32 bestZ;
    f32 best;
    f32 radius;
    f32 dx;
    f32 dz;
    f32 distSq;
    f32 scale;

    outside = TRUE;
    found = FALSE;
    if (actor->id == 0x3A) {
        if (actor->x_position > 1200.0f) {
            actor->x_position = 1200.0f;
        }
        if (actor->x_position < -1200.0f) {
            actor->x_position = -1200.0f;
        }
        if (actor->z_position > 1200.0f) {
            actor->z_position = 1200.0f;
        }
        if (actor->z_position < -1200.0f) {
            actor->z_position = -1200.0f;
        }
    }
    if (zone == 0 || gZoneSets == NULL || actor->carrierActor >= 100) {
        return;
    }
    best = 1000000000.0f;
    i = 0;
    while (zone != gZoneSets[i].id) {
        if (gZoneSets[i].pillars == NULL) {
            return;
        }
        i++;
    }
    pillars = gZoneSets[i].pillars;
    count = gZoneSets[i].count;
    for (i = 0; i < count; i++) {
        if (outside || (pillars[i].radius & 0x8000)) {
            if (pillars[i].y <= actor->y_position && actor->y_position <= pillars[i].y + pillars[i].height) {
                radius = pillars[i].radius & 0x7FFF;
                dx = actor->x_position - pillars[i].x;
                dz = actor->z_position - pillars[i].z;
                distSq = dx * dx + dz * dz + 0.1f;
                if (pillars[i].radius & 0x8000) {
                    if (distSq < radius * radius) {
                        scale = 1.0f / sqrtf(distSq);
                        actor->x_position = pillars[i].x + dx * scale * radius;
                        actor->z_position = pillars[i].z + dz * scale * radius;
                        actor->movementControl |= 0x2000;
                    }
                } else {
                    found = TRUE;
                    if (distSq < radius * radius) {
                        outside = FALSE;
                    } else if (sqrtf(distSq) - radius < best) {
                        scale = 1.0f / sqrtf(distSq);
                        best = sqrtf(distSq) - radius;
                        bestX = pillars[i].x + dx * scale * radius;
                        bestZ = pillars[i].z + dz * scale * radius;
                    }
                }
            }
        }
    }
    if (outside && found) {
        // RULE-EXCEPTION: uninitialised read, bestX/bestZ are stored only when a pillar is closer than best (0x150560F4 swc1 $ft0,0x40($sp), 0x150560FC swc1 $ft3,0x3C($sp)) but 0x15056114 lwc1 $ft0,0x40($sp) and 0x15056120 lwc1 $ft2,0x3C($sp) also run when found is set without one; initialising them to 0.0f scores 600
        actor->x_position = bestX;
        actor->z_position = bestZ;
        actor->movementControl |= 0x2000;
    }
}

void bullshark_keep_in_range(Actor *arg0) {
    GameSpatialPoint *point;
    f32 cx;
    f32 cy;
    f32 cz;
    f32 maxDist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;

    if (arg0->unk2E8 != 0) {
        point = gSpawnPaths[arg0->spawnIndex];
        cx = point[1].x;
        cz = point[1].z;
        cy = point[1].y;
        maxDist = arg0->unk2E8;
        maxDist *= 8.0f;
        dx = arg0->x_position - cx;
        dz = arg0->z_position - cz;
        dy = arg0->y_position - cy;
        dist = sqrtf(dx * dx + dz * dz + dy * dy + 0.1f);
        dx *= 1.0f / dist;
        dz *= 1.0f / dist;
        dy *= 1.0f / dist;
        if (maxDist < dist) {
            arg0->x_position = dx * maxDist + cx;
            arg0->z_position = dz * maxDist + cz;
            arg0->y_position = dy * maxDist + cy;
        }
    }
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void actor_follow_water_height(void *actor) {
    f32 *values = actor;
    f32 waterY;
    f32 delta;
    f32 scale;

    waterY = values[0x118 / 4];
    delta = waterY - values[0x11C / 4];
    values[0x11C / 4] = waterY;
    scale = 2.0f * (values[0x18 / 4] - ((waterY - 60.0f) - 170.0f));
    if (scale < 0.0f) {
        return;
    }
    if (fabsf(delta) > 30.0f) {
        return;
    }
    if (scale > 300.0f) {
        scale = 300.0f;
    }
    values[0x18 / 4] += scale * delta * 0.002997f;
}

// A joint matrix as fixed-point Mtx (matrix_array_to_fixed converts them in place): the integer half of the y translation.
typedef struct Game83300RiderMtx562FC {
    u8 unk_0[0x1A];
    s16 transY;
    u8 unk_1C[0x24];
} Game83300RiderMtx562FC;

typedef struct Game83300RiderAnim562FC {
    u16 id;
    u8 rate;
    u8 unk_3;
} Game83300RiderAnim562FC;

typedef struct Game83300RiderRecord562FC {
    u8 unk_0[0xA];
    Game83300RiderAnim562FC variants[3];
    u8 unk_16[2];
} Game83300RiderRecord562FC;


struct Game83300State585F0;
u8 actor_turn_towards(struct Game83300State585F0 *, u8, u16);
u32 actor_find_action_by_kind(s32, Actor *);
void actor_copy_animation_time(u32, u32);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
void actor_play_animation(Actor *, u16, f32, f32, f32, f32, s32);

void actor_update_carried(Actor *self) {
    Game83300RiderRecord562FC **bank;
    Game83300RiderRecord562FC *records;
    Game83300RiderMtx562FC *mtx;
    u32 animIndex;
    f32 offset;
    f32 dx;
    f32 dz;
    f32 dy;
    f32 targetY;
    u8 index;
    f32 lerp;
    s32 variant;
    s32 linked;
    s32 animId;
    f32 rate;
    f32 targetX;
    f32 targetZ;

    index = self->carrierActor - 100;
    linked = 0;
    rate = 5.0f;
    self->immune = 30;
    variant = 0;
    animId = 13;
    self->groundY = gActors[index].groundY;
    self->fallStartY = self->y_position;
    self->gravity = 4.5f;
    self->y_velocity = 0.0f;
    if (self->scriptTimer < 30) {
        self->scriptTimer += gFrameSteps;
    }
    if (self->id == 0x57) {
        self->parentJoint = 9;
        if (self->scriptTimer < 10) {
            return;
        }
        linked = 1;
        if (gActors[index].animationId.uh == 0x114) {
            animId = 0x24;
        }
        if (gActors[index].animationId.uh == 0x116) {
            variant = 1;
        }
        if (gActors[index].animationId.uh == 0x117) {
            variant = 2;
        }
        actor_copy_animation_time(index, gDebugActorIndex);
    } else if (self->id == 0x8C) {
        self->parentJoint = 4;
        if (self->scriptTimer < 10) {
            return;
        }
        linked = 1;
        if (gActors[index].animationId.uh == 0x1A6) {
            variant = 1;
        }
        if (gActors[index].animationId.uh == 0x1A7) {
            variant = 2;
        }
        actor_copy_animation_time(index, gDebugActorIndex);
    } else if (self->id == 0xA8 || self->id == 0xA9) {
        self->parentJoint = 9;
        linked = 1;
        if (gActors[index].animationId.uh == 0x1B0) {
            variant = 1;
        }
        if (gActors[index].animationId.uh == 0x1B1) {
            variant = 2;
        }
    } else if (self->id == 0x5E) {
        self->parentJoint = 9;
        rate = 16.0f;
        linked = 1;
        if (gActors[index].animationId.uh == 0x286) {
            variant = 2;
        }
        if (gActors[index].animationId.uh == 0x27E) {
            variant = 1;
        }
    }
    animIndex = actor_find_action_by_kind(animId, self);
    bank = (Game83300RiderRecord562FC **)gModelAnimationRoutes[self->id];
    records = bank[-2];
    if (gActors[index].interaction_state == 1 && gActors[index].in_water != 0) {
        self->parentJoint = 4;
        if (records[animIndex].variants[1].id != 0) {
            variant = 1;
        }
        linked = 1;
    }
    if (self->scriptTimer < 20) {
        lerp = (f32)self->scriptTimer / 50.0f;
        if (gLevelStartKind != 0) {
            lerp = 1.0f;
        }
    } else {
        lerp = 0.8f;
    }
    dx = (f32)self->actionFramesLeft;
    actor_turn_towards((struct Game83300State585F0 *)self, 16, gActors[index].facingAngle + (self->yawFromCarrier << 8));
    if (gActors[index].jointMatrices != NULL) {
        // RULE-EXCEPTION: reread, the reference tests the field in $v1 (0x1505666C lw $v1,0x1D4($t0), 0x15056678 beql $v1) and steps a copy in $a0 (0x150566A8 addiu $a0,$v1,0x240); copying first and testing mtx keeps one register (score 15)
        mtx = (struct Game83300RiderMtx562FC *)gActors[index].jointMatrices;
        offset = self->actionPhaseTime / 100;
        if (gActors[index].interaction_state != 0x15) {
            // RULE-EXCEPTION: in-place update, 0x150566A8 addiu $a0,$v1,0x240 is computed before the scriptTimer test; mtx = (struct Game83300RiderMtx562FC *)gActors[index].jointMatrices + 9 scores 485, &mtx[9] also scores 0
            mtx += 9;
            if (self->scriptTimer >= 7) {
                self->y_position = mtx->transY;
                if (self->scriptTimer < 14) {
                    offset = (f32)self->scriptTimer / 14.0f * offset;
                }
                self->y_position += offset;
            }
            if (self->id == 0xE) {
                self->roll = 0.0f;
            } else if (self->id == 0x13) {
                dx = 204.0f;
                self->roll = 0.0f;
            }
        }
    }
    if (gActors[index].interaction_state == 0x15) {
        animIndex = actor_find_action_by_kind(0x39, self);
        self->facingAngle = gActors[index].facingAngle;
        self->y_position = gActors[index].y_position - 10.0f;
        if (self->heightAboveGround > 100.0f && self->scriptTimer >= 21) {
            variant = 1;
        } else {
            rate = 0.0f;
        }
        dx = 0.0f;
        self->roll += (gActors[index].roll - self->roll) * 0.12f;
        self->xz_velocity = 0.0f;
    }
    math_heading_offset(gActors[index].facingAngle, dx, 0.0f, &dx, &dz, &dy);
    targetX = gActors[index].x_position + dx;
    // RULE-EXCEPTION: compiler-deleted statement, targetY is never read; its two loads end the block after scale is divided so scale takes $f16 behind targetX/targetZ (0x150568B4 cvt.s.w $ft4,$ft3, 0x150568D4 div.s $ft4,$ft4,$ft2); without it scale takes $f0 (score 80); placing it first or last also scores 0
    targetY = gActors[index].y_position + dy;
    targetZ = gActors[index].z_position + dz;
    self->x_position += (targetX - self->x_position) * lerp;
    self->z_position += (targetZ - self->z_position) * lerp;
    {
        f32 scale = records[animIndex].variants[variant].rate;

        // RULE-EXCEPTION: in-place update, the reference divides in the register of scale (0x150568D4 div.s $ft4,$ft4,$ft2); passing scale / 100.0f scores 30
        scale /= 100.0f;
        actor_play_animation(self, records[animIndex].variants[variant].id, scale, rate, 0.0f, 0.0f, 0);
    }
    if (linked) {
        self->parentIndexPlusOne = index + 1;
        self->unk101 |= 4;
    } else {
        self->parentIndexPlusOne = 0;
    }
}

s32 actor_path_area_contains(Actor *arg0, s32 arg1) {
    f32 radius;
    f32 dx;
    f32 dz;
    GameSpatialPoint *entry;
    Actor *actor;

    entry = gSpawnPaths[arg0->spawnIndex];
    if (entry->unk_6 == 0) {
        return 1;
    }
    radius = entry->unk_6 * 8;
    radius = radius * radius;
    actor = &gActors[arg1];
    dx = entry->x - actor->x_position;
    dz = entry->z - actor->z_position;
    if (dx * dx + dz * dz < radius) {
        return 1;
    }
    return 0;
}

void actor_start_turn_animation(Actor *arg0, u8 arg1, u8 arg2) {
    u8 index;
    u16 current;
    const u8 *entry;

    index = 0;
    if (gTurnAnimationSets[arg2][7] < arg1) {
        index = 5;
    } else if (gTurnAnimationSets[arg2][2] < arg1) {
        index = 2;
    }
    current = arg0->moveAngle;
    if ((arg0->targetAngle - current) & 0x8000) {
        index += 3;
    } else {
        index += 4;
    }
    entry = &gTurnAnimationSets[arg2][index];
    if (*entry != 0xFF) {
        arg0->scriptCommand -= 1;
        arg0->scriptTimer = 0x4E20;
        arg0->moveMode = 0xD;
        arg0->stickSpeed = 0.0f;
        arg0->wantedAnimation = *entry;
        arg0->movementControl &= ~0xE;
        arg0->movementControl |= 4;
        arg0->targetAngle = current;
        arg0->facingAngle = current;
        arg0->specialCounter = 0;
    }
}

struct Game83300State585F0;
s32 actor_find_script_command(s32, s32);
s32 cutscene_controls_actor(void *);
void actor_script_run(void *);
void actor_update_wanted_animation(Actor *, f32);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
u16 math_heading(f32, f32, s32);
s32 actor_turn_move_angle(Actor *, u16);
u8 actor_turn_towards(struct Game83300State585F0 *, u8, u16);
void actor_approach_aim_pitch(Actor *, s8, u8);
void math_approach_xz(f32, f32, f32, f32 *, f32 *);
void actor_approach_speed(f32, void *, f32, f32, u8);
void matrix_look_at_view(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
s32 matrix_depth_in_bounds(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);

void actor_run_script_movement(Actor *arg0) {
    f32 targetX;
    f32 targetZ;
    f32 targetY;
    u8 mode;
    u8 dir;
    f32 rangeSq;
    f32 dist;
    u8 targetIndex;
    u16 timer;
    f32 rate;
    f32 rate2;
    u8 turnResult;
    u16 heading;
    f32 speed;
    u16 turnSpeed;
    u8 accel;
    f32 distance;
    GameSpatialPoint *route;
    f32 arriveDist;
    u8 canAct;
    ModelDescriptor *info;
    f32 dx;
    f32 dz;
    s32 range;
    f32 followX;
    f32 followZ;
    f32 followY;
    Actor *target;
    s32 tolerance;
    s32 allowed;
    s32 useAlt;
    s32 i;
    s32 best;
    f32 bestDist;
    f32 odx;
    f32 odz;
    f32 d;
    s32 cone;
    f32 height;
    u8 found;
    f32 ddx;
    f32 ddz;
    f32 lookDist;
    f32 distSq;

    canAct = 1;
    if (arg0->pendingStunScriptKey) {
        arg0->scriptCommand = (ActorScriptCommand *)actor_find_script_command(4, arg0->pendingStunScriptKey);
        arg0->scriptTimer = 0;
        arg0->pendingStunScriptKey = 0;
    }
    if (gCutsceneActorsOnly != 0 && cutscene_controls_actor(arg0) != 0) {
        return;
    }
    if ((arg0->movementControl & 0x1000) && arg0->heightAboveGround < 0.2f) {
        arg0->scriptTimer = 0;
    }
    actor_script_run(arg0);
    mode = arg0->moveMode;
    if (mode == 0xE || mode == 0xF || mode == 0x10) {
        mode = 1;
    }
    if (mode == 0x11) {
        mode = 0;
    }
    if (arg0->stunned != 0) {
        return;
    }
    turnSpeed = ((arg0->moveTurnStep << 8) + arg0->moveTurnStepLow) * gActorTimeStepPercent / 100;
    accel = arg0->faceTurnStep;
    if (gSpawnPathLengths[arg0->spawnIndex] == 0) {
        arg0->xz_velocity = 0.0f;
        actor_update_wanted_animation(arg0, 0.0f);
        return;
    }
    info = gModelDescriptors[arg0->id];
    if (arg0->sightRange == 0xFF) {
        rangeSq = 1000000000.0f;
    } else {
        rangeSq = arg0->sightRange * 8;
        rangeSq = rangeSq * rangeSq;
    }
    route = gSpawnPaths[arg0->spawnIndex];
    if (route->unk_6 != 0) {
        targetX = route->x - arg0->x_position;
        targetZ = route->z - arg0->z_position;
    }
    if ((arg0->taskAttributes & 4) && !(arg0->taskAttributes & 1) && (mode == 1 || mode == 3)) {
        arg0->scriptTimer = 0;
    }
    if ((arg0->taskAttributes & 1) && (mode == 0 || mode == 5)) {
        if (actor_path_area_contains(arg0, arg0->unk_25B) != 0) {
            arg0->scriptCommand = (ActorScriptCommand *)actor_find_script_command(1, arg0->sightScriptKey);
            arg0->scriptTimer = 0;
            arg0->unkA8 = arg0->unk_25B | 0x80;
            arg0->scriptTarget = arg0->unk_25B;
        }
    }
    if (arg0->unk_25A != 0) {
        arg0->stickSpeed = arg0->unk_25A;
    }
    if (mode == 1 || mode == 0xC || mode == 2 || mode == 3 || mode == 9 || mode == 0xA ||
        (mode == 6 && !(arg0->moveFlags & 1))) {
        targetIndex = arg0->scriptTarget;
        target = &gActors[targetIndex];
        targetX = target->x_position;
        targetZ = target->z_position;
        targetY = target->y_position;
        if (arg0->moveMode == 0x10) {
            followZ = actor_distance(target, arg0);
            followX = target->xz_velocity * (followZ / arg0->interceptSpeed);
            math_heading_offset(target->moveAngle, followX, 0.0f, &followX, &followZ, &followY);
            targetX += followX;
            targetZ += followZ;
        }
        dx = targetX - arg0->x_position;
        dz = targetZ - arg0->z_position;
        dist = sqrtf(dx * dx + dz * dz);
        if (mode == 1 && arg0->stickSpeed > 1.0f && sqrtf(rangeSq) < dist * 0.8f) {
            arg0->scriptTimer = 0;
        }
        if (arg0->id != 0x16) {
            if (mode == 1 && arg0->nearScriptKey != 0 && (dist < 370.0f || arg0->id == 0x21) &&
                targetIndex < 4 && (arg0->xz_velocity > 15.0f || arg0->id == 0x53)) {
                if (target->extension != NULL) {
                    target->extension->chased = 0xA;
                }
            }
            if (mode == 2 && dist < 470.0f && targetIndex < 4 &&
                ((arg0->moveAngle - target->moveAngle - 0x4000) & 0x8000)) {
                if (target->extension != NULL) {
                    target->extension->chasing = 6;
                }
            }
        }
        if (mode != 9) {
            if (mode != 0xA && mode != 0xC) {
                canAct = 0;
            }
            if ((arg0->moveFlags & 0x80) &&
                fabsf((arg0->y_position - arg0->heightAboveGround) - (target->y_position - target->heightAboveGround)) > 30.0f) {
                arg0->scriptTimer = 0;
            }
            if (arg0->moveMode != 0xF) {
                if (actor_path_area_contains(arg0, arg0->scriptTarget) == 0) {
                    arg0->scriptTimer = 0;
                }
            }
            if (arg0->sightDelay != 0) {
                lookDist = 0.0f;
            } else if (arg0->nearRange == 0) {
                lookDist = arg0->defaultNearRange * 8;
            } else {
                range = arg0->nearRange;
                if (range == 0xFF) {
                    lookDist = 3000000.0f;
                } else {
                    lookDist = range * 8;
                }
            }
            if ((mode == 1 || mode == 6 || mode == 0xA) && arg0->nearScriptKey != 0 && dist < lookDist) {
                allowed = 1;
                if (arg0->id == 8 && lookDist < fabsf(arg0->y_position - target->y_position)) {
                    allowed = 0;
                }
                if (arg0->nearBlockedHeight != 0) {
                    lookDist = arg0->nearBlockedHeight * 8.0f;
                    if (gDebugActorIndex != 0 && fabsf(arg0->y_position - gFirstActorY) < lookDist) {
                        allowed = 0;
                    }
                }
                if (allowed != 0) {
                    heading = math_heading(dx, -dz, 0);
                    if (arg0->nearAngle != 0) {
                        tolerance = arg0->nearAngle;
                        if (((((arg0->moveAngle - heading) >> 8) + tolerance / 2) & 0xFF) < tolerance) {
                            arg0->scriptCommand =
                                (ActorScriptCommand *)actor_find_script_command(2, arg0->nearScriptKey);
                            arg0->scriptTimer = 0;
                        }
                    }
                }
            }
        }
    }
    if (canAct != 0) {
        timer = arg0->sightDelay;
        if (arg0->wideSightScriptKey != 0) {
            useAlt = 0;
        } else {
            useAlt = 1;
        }
        if (timer != 0) {
            if (gFrameSteps >= timer) {
                arg0->sightDelay = 0;
            } else {
                arg0->sightDelay = timer - gFrameSteps;
            }
        }
        if (arg0->foundScriptKey != 0) {
            best = 0;
            bestDist = arg0->soughtRange * 8;
            for (i = 0; i < 25; i++) {
                if (gActors[i].interaction_state != 0 && arg0->soughtId == gActors[i].id && gActors[i].visibleFlags != 0) {
                    odx = gActors[i].x_position - arg0->x_position;
                    odz = arg0->z_position - gActors[i].z_position;
                    d = sqrtf(odx * odx + odz * odz);
                    if (d < bestDist) {
                        cone = info->cone * 3;
                        cone /= 2;
                        dir = math_heading(odx, odz, 0) >> 8;
                        if ((((arg0->facingAngle >> 8) - dir + cone / 2) & 0xFF) < cone) {
                            best = i + 1;
                            bestDist = d;
                        }
                    }
                }
            }
            if (best != 0) {
                arg0->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, arg0->foundScriptKey);
                arg0->scriptTimer = 0;
                arg0->scriptTarget = best - 1;
                arg0->unkA8 = best + 0x7F;
                arg0->sightDelay = 5;
                if (arg0->foundActorScriptKey != 0) {
                    gActorCurrent = gActors + best - 1;
                    (gActors + best - 1)->scriptCommand =
                        (ActorScriptCommand *)actor_find_script_command(0, arg0->foundActorScriptKey);
                    (gActors + best - 1)->scriptTimer = 0;
                    (gActors + best - 1)->scriptTarget = gDebugActorIndex;
                    gActorCurrent = arg0;
                }
            }
        }
        if (arg0->sightDelay == 0 && mode != 4 && mode != 7 &&
            ((useAlt == 0 && arg0->wideSightScriptKey != 0) ||
             (useAlt == 1 && arg0->sightScriptKey != 0 && !(arg0->taskAttributes & 4)))) {
            if (info->minSpeed <= arg0->xz_velocity) {
                if (actor_path_area_contains(arg0, 0) != 0) {
                    found = 0;
                    ddx = gFirstActorX - arg0->boxFrontX;
                    ddz = arg0->boxFrontZ - gFirstActorZ;
                    if (arg0->id == 0x9E && arg0->unk2E4.w == 0) {
                        rangeSq = 129600.0f;
                    }
                    distSq = ddx * ddx + ddz * ddz;
                    if (distSq < rangeSq && distSq < 100000000.0f) {
                        if (actor_path_area_contains(arg0, 0) != 0) {
                            if (arg0->sightHeight == 0xFF) {
                                height = sqrtf(rangeSq);
                            } else {
                                height = arg0->sightHeight * 8.0f;
                            }
                            if (gDebugActorIndex != 0 &&
                                (!arg0->sightHeight || fabsf(arg0->y_position - gFirstActorY) < height)) {
                                if (arg0->id == 0x9E) {
                                    f32 matrix[16];
                                    f32 aimX;
                                    f32 aimZ;
                                    f32 aimY;

                                    math_heading_offset(arg0->facingAngle, 9000.0f, arg0->pitch, &aimX, &aimZ, &aimY);
                                    aimX += arg0->x_position;
                                    aimZ += arg0->z_position;
                                    aimY += arg0->y_position;
                                    matrix_look_at_view(matrix, arg0->x_position, arg0->y_position,
                                        arg0->z_position, aimX, aimY, aimZ,
                                                  0.0f, 1.0f, 0.0f);
                                    if (matrix_depth_in_bounds(matrix, gFirstActorX, gFirstActorY, gFirstActorZ,
                                         80.0f, 80.0f,
                                                      0.0f, 4000.0f, 320.0f, 320.0f) != 0) {
                                        found = 1;
                                    }
                                } else {
                                    s32 cone2;

                                    cone2 = info->cone;
                                    if (useAlt == 0) {
                                        cone2 *= 3;
                                    }
                                    dir = math_heading(ddx, ddz, 0) >> 8;
                                    if (((((arg0->facingAngle >> 8) + arg0->lookYaw) - dir + cone2 / 2) & 0xFF) < cone2) {
                                        found = 1;
                                    }
                                }
                            }
                        }
                    }
                    if (found) {
                        if (useAlt == 0) {
                            arg0->scriptCommand =
                                (ActorScriptCommand *)actor_find_script_command(3, arg0->wideSightScriptKey);
                        } else {
                            arg0->scriptCommand =
                                (ActorScriptCommand *)actor_find_script_command(1, arg0->sightScriptKey);
                        }
                        arg0->scriptTimer = 0;
                        arg0->scriptTarget = found - 1;
                        arg0->unkA8 = found + 0x7F;
                    }
                }
            }
        }
        if (mode != 9) {
            if (mode == 6 || mode == 0xC) {
                targetX = gActors[arg0->scriptTarget].x_position;
                targetZ = gActors[arg0->scriptTarget].z_position;
                targetY = gActors[arg0->scriptTarget].y_position;
            } else {
                targetX = gSpawnPaths[arg0->spawnIndex][arg0->pathPointIndex + 1].x;
                targetZ = gSpawnPaths[arg0->spawnIndex][arg0->pathPointIndex + 1].z;
                targetY = gSpawnPaths[arg0->spawnIndex][arg0->pathPointIndex + 1].y;
            }
            if (mode == 5 || mode == 6) {
                f32 offX;
                f32 offZ;
                f32 offY;

                if (mode == 6 && (arg0->moveFlags & 1)) {
                    arg0->unk86 = gActors[arg0->scriptTarget].facingAngle >> 8;
                }
                arg0->unk86 += arg0->orbitStep;
                offX = arg0->orbitRadius * 16.0f;
                math_heading_offset(arg0->unk86 << 8, offX, 0.0f, &offX, &offZ, &offY);
                targetX += offX;
                targetZ += offZ;
            }
        }
    }
    speed = arg0->stickSpeed;
    if (mode != 7 && mode != 8) {
        targetX -= arg0->x_position;
        targetZ = arg0->z_position - targetZ;
        targetY = arg0->y_position - targetY;
        if (mode == 6 && (arg0->moveFlags & 1) && fabsf(targetX) + fabsf(targetZ) < 100.0f) {
            speed = 0.0f;
            targetX = gActors[arg0->scriptTarget].x_position - arg0->x_position;
            targetZ = arg0->z_position - gActors[arg0->scriptTarget].z_position;
            arg0->targetAngle = math_heading(targetX, targetZ, 0);
        } else if (arg0->stickSpeed >= 0.5f && !(arg0->movementControl & 0x40)) {
            arg0->targetAngle = math_heading(targetX, targetZ, 0);
        }
    }
    rate = arg0->acceleration / 10.0f;
    distance = targetX * targetX + targetZ * targetZ;
    if (arg0->moveFlags & 8) {
        distance += targetY * targetY;
    }
    distance = sqrtf(distance);
    if (mode != 4 && mode != 7 && mode != 8) {
        u16 angle;
        u16 oldAngle;
        f32 pitch;
        f32 blend;

        oldAngle = arg0->moveAngle;
        if (mode == 2) {
            arg0->targetAngle ^= 0x8000;
            if (!(arg0->movementControl & 0x4000)) {
                arg0->targetAngle += ((arg0->scriptTimer / 100 & 0x20) - 0x10) << 8;
            }
        }
        if (arg0->moveMode == 0x11) {
            arg0->targetAngle += ((arg0->scriptTimer / 100 & 0x10) - 8) << 9;
        }
        if ((arg0->movementControl & 0x200) && arg0->unk1F4 < 3.0f) {
            turnSpeed = 0;
            accel = 0;
        }
        arriveDist = arg0->arrivalDistance * 8;
        turnResult = actor_turn_move_angle(arg0, turnSpeed);
        if (mode != 0xD) {
            if (arg0->turnAnimationSet != 0 && (mode != 0 || arriveDist < distance)) {
                if (gTurnAnimationSets[(u8)(arg0->turnAnimationSet - 1)][0] < turnResult) {
                    arg0->moveAngle = oldAngle;
                    actor_start_turn_animation(arg0, turnResult, arg0->turnAnimationSet - 1);
                }
            }
        }
        if (mode == 0xD) {
            turnSpeed = 0;
            accel = 0;
        }
        if (info->maxTurn < turnResult && mode != 2) {
            speed = 0.0f;
            if (arg0->sharpTurnScriptKey && arg0->xz_velocity > 15.0f) {
                arg0->scriptCommand = (ActorScriptCommand *)actor_find_script_command(6, arg0->sharpTurnScriptKey);
                arg0->scriptTimer = 0;
                arg0->scriptTarget = 0;
            }
        }
        if ((mode == 0 || mode == 0xA) && distance < arriveDist) {
            u8 count;

            count = gSpawnPathLengths[arg0->spawnIndex] - 1;
            if (arg0->pathPointLimit != 0) {
                count = arg0->pathPointLimit;
            }
            if (arg0->moveFlags & 4) {
                arg0->x_position = gSpawnPaths[arg0->spawnIndex][arg0->pathPointIndex + 1].x;
                arg0->z_position = gSpawnPaths[arg0->spawnIndex][arg0->pathPointIndex + 1].z;
                arg0->motionFlags |= 8;
                if (arg0->moveFlags & 8) {
                    arg0->y_position = gSpawnPaths[arg0->spawnIndex][arg0->pathPointIndex + 1].y;
                }
            }
            if (!(arg0->movementControl & 0x10)) {
                arg0->scriptTimer = 0;
            }
            arg0->pathPointIndex += arg0->pathStep;
            arg0->pathPointIndex += count;
            arg0->pathPointIndex %= count;
            if (arg0->pathPointIndex < arg0->firstPathPoint) {
                arg0->pathPointIndex = arg0->firstPathPoint;
            }
        }
        angle = arg0->targetAngle;
        if (arg0->movementControl & 0x20000) {
            angle = math_heading(gActors[arg0->scriptTarget].x_position - arg0->x_position,
                                 arg0->z_position - gActors[arg0->scriptTarget].z_position, 0);
        }
        turnResult = actor_turn_towards((struct Game83300State585F0 *)arg0, accel, angle);
        rate2 = arg0->deceleration / 10.0f;
        if (arg0->hopVelocity != 0 && arg0->heightAboveGround == 0.0f &&
             !(arg0->hopVelocity & 3 & gActorUpdateCount)) {
            arg0->animationId.uh = 0xFF;
            arg0->y_velocity = arg0->hopVelocity;
        }
        if (arg0->movementControl & 1) {
            speed = 0.0f;
        }
        if ((arg0->moveFlags & 0x10) && arg0->heightAboveGround == 0.0f) {
            speed = 0.0f;
            rate = 1.0f;
        }
        if (arg0->interaction_state == 1) {
            arg0->stickSpeed = speed;
            return;
        }
        if (arg0->movementControl & 0x80000) {
            pitch = targetY + 70.0f;
            if (gLevel == LEVEL_W2_MACHINEGUNNEST) {
                pitch -= 45.0f * arg0->y_scale;
            }
            actor_approach_aim_pitch(arg0, (s16)math_heading(sqrtf(targetX * targetX + targetZ * targetZ), pitch,
                                     0) / 200, 0);
        } else if (arg0->aimPitch != 0) {
            actor_approach_aim_pitch(arg0, 0, 0);
        }
        if (arg0->noShoveFlags & 0x40000) {
            f32 velX;
            f32 velZ;
            f32 velY;

            speed = arg0->stickSpeed;
            math_heading_offset(arg0->targetAngle, speed, 0.0f, &velX, &velZ, &velY);
            if (speed < 1.0f || ((oldAngle - arg0->targetAngle + 0x4000) & 0x8000)) {
                blend = rate2;
            } else {
                blend = rate;
            }
            math_approach_xz(velX, velZ, blend, &arg0->unk_174, &arg0->unk_178);
            arg0->moveAngle = math_heading(arg0->unk_174, -arg0->unk_178, 0);
            arg0->xz_velocity = 2.0f * sqrtf(arg0->unk_174 * arg0->unk_174 + arg0->unk_178 * arg0->unk_178);
        } else {
            actor_approach_speed(speed, arg0, rate, rate2, turnResult);
        }
    } else {
        actor_turn_towards((struct Game83300State585F0 *)arg0, arg0->faceTurnStep, arg0->targetAngle);
        arg0->moveAngle = arg0->targetAngle;
        arg0->xz_velocity = speed;
    }
    actor_update_wanted_animation(arg0, rate);
    if ((arg0->moveFlags & 8) && !(arg0->motionFlags & 8)) {
        f32 angleDeg;
        f32 maxTurn;

        angleDeg = (u32)math_heading(sqrtf(targetX * targetX + targetZ * targetZ), targetY, 0) * 0.005493164f;
        if (angleDeg > 180.0f) {
            angleDeg -= 360.0f;
        }
        angleDeg = (angleDeg - arg0->pitch) * 0.25f;
        maxTurn = turnSpeed * 0.005493164f;
        if (maxTurn < angleDeg) {
            angleDeg = maxTurn;
        }
        if (angleDeg < -maxTurn) {
            angleDeg = -maxTurn;
        }
        arg0->pitch += angleDeg;
    }
}

// arg1 is u16: the definition stores a1 and reloads it with lhu a3,78(sp) at 0x1505E65C; some caller units declare s32 (see game_79F10)
void actor_play_animation(Actor *, u16, f32, f32, f32, f32, s32);

void actor_update_wanted_animation(Actor *arg0, f32 arg1) {
    AnimationPlayback *inner;
    f32 speed;
    f32 fade;
    f32 rate;
    f32 scaled_speed;
    s32 flags;

    flags = arg0->animationRateControl;
    rate = (f32)(((flags & 0x1F) << 8) + arg0->animationRateControlLow) * 0.000390625f;
    if (!(flags & 0x80)) {
        speed = arg0->xz_velocity;
        if ((speed <= 1.0f) || ((arg0->moveFlags & 0x10) && (arg0->heightAboveGround == 0.0f))) {
            rate = arg1;
        } else {
            scaled_speed = speed;
            scaled_speed *= 0.5f / arg0->xz_scale;
            rate *= 10.0f;
            rate = scaled_speed / rate + 0.1f;
            if (!(flags & 0x20)) {
                rate += 0.4f;
            }
        }
    }
    if (arg0->moveMode == 0xD) {
        rate = (f32)(arg0->turnAnimationRate & 0x7F) * 0.1f;
    }
    if (flags == 0xFF) {
        rate = 0.0f;
    }
    actor_play_animation(arg0, arg0->wantedAnimation, rate,
                 (f32)arg0->wantedBlendTime, 0.0f, 0.0f, 0);
    if (arg0->animationRateControl == 0xFF) {
        fade = (f32)gMusicBeatLevels[gMusicBeatPlayer][0];
        if (fade >= 0.0f) {
            inner = arg0->animation;
            inner->animationTime = (inner->duration * (32768.0f - fade)) / 32768.0f;
        }
    }
}
typedef struct Game83300Child585F0 {
    u8 pad0[0x7D];
    u8 field7D;
} Game83300Child585F0;

typedef struct Game83300State585F0 {
    s32 kind;
    u8 pad4[0x14];
    f32 height18;
    u8 pad1C[4];
    f32 yVelocity, gravity, heightAboveGround;
    u8 pad2C[0x10];
    f32 xzVelocity;
    u8 pad40[0x36];
    u16 angle76, angle78, angle7A;
    u8 pad7C[4];
    u8 field80, field81, pad82, field83;
    u8 pad84[0x24];
    u8 unk_A8;
    u8 unk_A9[4];
    u8 modeAD;
    u8 unk_AE;
    u8 padAF[9];
    f32 pitch;
    u8 padBC[0x38];
    s32 flagsF4, flagsF8;
    u8 padFC[8];
    u8 count104;
    u8 pad105[4];
    u8 hitReactionParam, pad10A, hitActionFlags;
    s16 actionPhaseTime;
    u8 pad10E[0xA];
    f32 ground118;
    u8 pad11C[0xAE];
    u8 health, pad1CB;
    f32 height1CC;
    u8 pad1D0[0x18];
    u8 faceTurnStepLow, pad1E9;
    u16 maxTurnStepChange, lastTurnStep;
    u8 pad1EE[0x2E];
    s16 cooldown21C;
    u8 pad21E[0x1A];
    u8 stunEndScriptKey, pad239, pendingStunScriptKey;
    u8 pad23B[0xE1];
    Game83300Child585F0 *child31C;
} Game83300State585F0;

void actor_approach_speed(f32, void *, f32, f32, u8);
u8 actor_turn_towards(Game83300State585F0 *, u8, u16);
void actor_start_action_phase(s32, void *);
void animation_end_play_d1(void);

void actor_update_stunned(u8 *actorPtr, f32 arg1) {
    Game83300State585F0 *actor;
    Game83300Child585F0 *child;
    f32 value;
    s32 mode;
    s32 count;
    s32 flags;
    s32 copiedAngle;
    u16 angle;
    s32 stunEndKey;

    actor = (void *)actorPtr;
    arg1 = (f32)(u32)actor->hitReactionParam * 0.1f;
    actor_approach_speed(0.0f, actor, 1.0f, arg1, 0);
    if (actor->height1CC < 100000.0f) {
        actor->height1CC = actor->height18;
    }
    mode = actor->modeAD;
    if (mode != 0 && mode < 10) {
        value = actor->yVelocity;
        actor->gravity = 0.0f;
        if (value < 60.0f) {
            actor->yVelocity = value * 0.9f;
        }
        if ((actor->ground118 - 60.0f) + 40.0f < actor->height18) {
            actor->field81 = 0;
            actor->field83 = 0;
            actor->modeAD = 0;
            actor->pitch = 0.0f;
            actor->gravity = 4.0f;
        }
    }
    if (gMultiplayer == 0 || actor->kind != 1) {
        actor->cooldown21C = 0;
    }
    count = actor->count104;
    if (count != 255) {
        if (count != 254 && (actor->health != 0 || actor->kind != 1)) {
            actor->count104 = count - 1;
        }
        actor->actionPhaseTime -= gActorTimeStepPercent;
        if (actor->heightAboveGround < 0.2f && (actor->flagsF4 & 0x100)) {
            actor->actionPhaseTime = 0;
        }
        if (actor->actionPhaseTime <= 0) {
            child = actor->child31C;
            if (child != 0) {
                child->field7D = 0;
            }
            actor->actionPhaseTime = 0;
            actor_start_action_phase(gDebugActorIndex, actor);
        }
        if (actor->count104 == 0) {
            copiedAngle = actor->angle7A;
            actor->xzVelocity = 0.0f;
            actor->field81 = 0;
            actor->angle78 = copiedAngle;
            actor->angle76 = copiedAngle;
            if (actor->modeAD != 0) {
                actor->yVelocity = 0.0f;
                if (actor->kind == 1) {
                    animation_end_play_d1();
                }
            } else if (actor->kind == 1) {
                actor->gravity = 4.0f;
                actor->flagsF8 &= 0xFFFF7FFF;
            }
            stunEndKey = actor->stunEndScriptKey;
            if (stunEndKey != 0) {
                actor->pendingStunScriptKey = stunEndKey;
            }
        } else {
            flags = actor->hitActionFlags;
            if (!(flags & 2)) {
                angle = actor->angle76;
                if (flags & 4) {
                    angle ^= 0x8000;
                }
                actor->field80 = 10;
                actor_turn_towards(actor, 12, angle);
            }
        }
    }
}

void cutscene_move_actor(void *, s32, s32);
s32 collision_triangle_height(f32, f32, s32, void *, f32 *);
f32 collision_get_placed_object_height(f32, f32, f32);
void collision_query_ground_with_fallback_mode(void *, s16 (*)[3], f32 *, f32 *, s32 *, s16 *, f32, f32, f32, f32,
                                               u16, Actor *, f32, f32, s32);
s32 actor_collide_with_triangles(f32, f32, f32, void *, s32, s32);
void actor_create_wall_mark_and_spray(void *, f32, f32, u8, s32);
s32 actor_find_target_in_front(Actor *, u16 *, u8, u8, u8);
void actor_event_play_channel2_to_1800(void);

void actor_update_ground(Actor *actor, f32 arg1) {
    f32 height;
    s32 value;
    s32 index;
    s32 slot;

    actor->waterY = -10000.0f;
    cutscene_move_actor(actor, 0, -1);
    if (actor->noShoveFlags & 0x8000) {
        if (actor->drawType == 7) {
            actor->heightAboveGround = 0.0f;
        } else {
            actor->heightAboveGround = 1.0f;
        }
        return;
    }
    if (actor->noShoveFlags & 0x200000) {
        actor->groundY = actor->unk224;
        return;
    }
    value = actor->noShoveFlags & 2;
    index = actor->carriedActor;
    slot = index - 100;
    if (index >= 100 && slot == 0) {
        value = gActors[slot].noShoveFlags;
        value &= 2;
    }
    if (value == 0 || collision_triangle_height(actor->x_position, actor->z_position, (s32)actor->groundTriangle,
        actor->groundVertices, &height) == 0) {
        collision_query_ground_with_fallback_mode(&actor->groundTriangle, actor->groundVertices, &height,
                      (actor->noShoveFlags & 8) ? &actor->waterY : NULL, (s32 *)&actor->groundMaterial,
                      (s16 *)&actor->groundLayer, actor->x_position, actor->y_position, actor->z_position, arg1, 0, actor,
                      -10000.0f, actor->y_position, actor->noShoveFlags & 0x4000000);
    } else if (actor->noShoveFlags & 8) {
        actor->waterY = collision_get_placed_object_height(actor->x_position, actor->y_position, actor->z_position);
    }
    {
        s32 flags = actor->noShoveFlags;

        if (actor->carriedActor != 0 && actor->id != 0x9A) {
            flags = gActors[actor->carriedActor - 100].noShoveFlags;
        }
        if ((flags & 4) && actor->carrierActor == 0 &&
            (actor->playerIndex != 0xFF || actor->x_position != actor->old_x_position || height != actor->old_y_position || actor->heightAboveGround != 0.0f ||
             actor->z_position != actor->old_z_position)) {
            f32 oldX = actor->x_position;
            f32 oldZ = actor->z_position;

            if (actor->id == 0x1B || actor->id == 0x7E) {
                gCollisionExtraPushTest = 1;
            }
            actor_collide_with_triangles(actor->old_x_position, actor->old_y_position, actor->old_z_position, actor, 1, 0);
            if (actor->id == 0x1B || actor->id == 0x7E) {
                gCollisionExtraPushTest = 0;
            }
            if (oldX != actor->x_position || oldZ != actor->z_position) {
                actor->movementControl |= 0x10000;
                if (actor->wallScriptKey != 0) {
                    if (actor->id == 0xC) {
                        actor_create_wall_mark_and_spray(actor, oldX, oldZ, 0xFF, 0);
                    }
                    actor->scriptKey = actor->wallScriptKey;
                    actor->wallScriptKey = 0;
                    actor->scriptCommand = 0;
                    actor->facingAngle = actor->moveAngle;
                    actor->targetAngle = actor->moveAngle;
                }
                if (actor->noShoveFlags & 0x1000) {
                    u16 turn;
                    u16 angle;

                    turn = math_heading(actor->x_position - oldX, oldZ - actor->z_position, 0);
                    actor->moveAngle = turn - actor->moveAngle + turn + 0x8000;
                    if (actor->interaction_state == 0x21) {
                        actor->xz_velocity *= 0.9f;
                    } else if (actor->interaction_state == 0x26) {
                        actor->xz_velocity *= 0.3f;
                    } else if (actor->interaction_state != 4 || actor->unk103 == 0) {
                        actor->xz_velocity *= 0.3f;
                    } else {
                        actor->xz_velocity *= 0.9f;
                        actor->facingAngle = actor->moveAngle;
                        if (actor_find_target_in_front(actor, &angle, 0, actor->owner - 1, 20) != 0xFF) {
                            actor->moveAngle = angle;
                        }
                    }
                    if (actor->impactSound != 0 && actor->xz_velocity > 5.0f) {
                        gActorEventParameter = actor->impactSound;
                        actor_event_play_channel2_to_1800();
                    }
                    if (actor->interaction_state == 4) {
                        actor->unk102 = 0;
                        actor->gravity = 3.0f;
                    }
                }
                if (!(actor->noShoveFlags & 2) ||
                    collision_triangle_height(actor->x_position, actor->z_position, (s32)actor->groundTriangle,
                                              actor->groundVertices, &height) == 0) {
                    collision_query_ground_with_fallback_mode(&actor->groundTriangle, actor->groundVertices,
                                                    &height, &actor->waterY,
                                  (s32 *)&actor->groundMaterial, (s16 *)&actor->groundLayer, actor->x_position, actor->y_position, actor->z_position, arg1, 0,
                                  actor, -10000.0f, actor->y_position, actor->noShoveFlags & 0x4000000);
                }
            }
        }
    }
    if (actor->dropScriptKey && actor->stunned == 0 && height < actor->groundY - actor->dropHeight * 8) {
        actor->y_velocity = 0.0f;
        actor->gravity = 0.0f;
        actor->xz_velocity = 0.0f;
        actor->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, actor->dropScriptKey);
        actor->scriptTimer = 0;
        actor->dropScriptKey = 0;
    } else {
        actor->groundY = height;
    }
}
void actor_keep_height_between(Actor *actor, f32 upperY, f32 gravityAbove, f32 lowerY, f32 gravityBelow,
                               f32 maxRiseSpeed, f32 minVelocityY) {
    f32 heightOrLimit;
    f32 velocityY;

    heightOrLimit = actor->y_position;
    if (upperY < heightOrLimit) {
        actor->gravity = gravityAbove;
    } else if (heightOrLimit < lowerY) {
        actor->gravity = gravityBelow;
    }
    heightOrLimit = maxRiseSpeed;
    velocityY = actor->y_velocity;
    if (heightOrLimit < velocityY) {
        actor->y_velocity = heightOrLimit;
        return;
    }
    heightOrLimit = minVelocityY;
    if (velocityY < heightOrLimit) {
        actor->y_velocity = heightOrLimit;
    }
}
void actor_update_floating(Actor *arg0, f32 arg1, f32 scale) {
    f32 phase;
    f32 height;
    f32 floor;
    f32 offset;
    f32 velocity;
    f32 limit;
    f32 minimum;

    // RULE-EXCEPTION: parameter reuse, the caller's third float (a2) is overwritten unread; raw has no a2 home store, an unused third parameter adds sw a2,24(sp) at +0x14 (score 460)
    scale = arg1;
    phase = 0.5f - arg1;
    if (arg1 >= 0.5f) {
        arg1 -= 0.5f;
    }
    height = arg0->y_position;
    floor = arg0->waterY + 9.0f;
    if (height < floor || arg0->in_water >= 100) {
        if (arg0->in_water == 0) {
            arg0->y_position = floor;
            arg0->in_water = 100;
            arg0->gravity = phase * -6.0f;
            arg0->y_velocity *= scale;
        } else {
            if (floor + 100.0f < height) {
                arg0->in_water = 0;
            }
            if (phase < 0.0f) {
                arg0->gravity = phase * -6.0f;
            } else {
                height = arg0->y_position;
                offset = height - ((floor + 10.0f) - 120.0f * arg1);
                if (fabsf(offset) < 2.0f && fabsf(arg0->y_velocity) < 2.0f) {
                    arg0->y_position = height - offset * 0.6f;
                    arg0->y_velocity = 0.0f;
                    arg0->gravity = 1.0f;
                } else {
                    velocity = arg0->y_velocity;
                    if (offset > 0.0f) {
                        if (velocity > 0.0f) {
                            arg0->gravity = phase * 6.0f;
                            arg0->y_velocity = velocity * 0.5f;
                        }
                    } else {
                        limit = phase * 80.0f;
                        if (limit < velocity) {
                            arg0->y_velocity = limit;
                        }
                        arg0->gravity = phase * -6.0f;
                    }
                }
            }
        }
        minimum = -100.0f * arg1;
        // RULE-EXCEPTION: reuse, velocity reloads y_velocity for the clamp so both paths share $f0 (lwc1 $fv0,0x20($a0) at 0x150590E0/0x1505910C); comparing the field directly scores 425
        velocity = arg0->y_velocity;
        if (velocity < minimum) {
            arg0->y_velocity = minimum;
        }
    }
}
void actor_apply_ground_slope(u8 *);
void actor_keep_in_zone_set(Actor *, s32);
void bullshark_keep_in_range(Actor *);
void actor_follow_water_height(void *);
void actor_update_ground(Actor *, f32);
void actor_update_water_current(s32);
void actor_move(Actor *);
void math_approach_xz(f32, f32, f32, f32 *, f32 *);
void actor_apply_gravity(Actor *);
void actor_update_landing(Actor *, f32);
s32 actor_test_attack(Actor *, s32);
void actor_collide_with_actors(u8 *, s32);

void actor_update_physics(Actor *arg0) {
    f32 scale;
    s32 flags;
    s32 value;
    s32 step;

    scale = 0.5f;
    gActorTouchMask = 0;
    if ((arg0->carrierActor == 0 || arg0->scriptTimer < 16) &&
        arg0->moveMode != 8) {
        actor_move(arg0);
        actor_apply_gravity(arg0);
    }
    actor_collide_with_actors((u8 *)arg0, gDebugActorIndex);
    actor_keep_in_zone_set(arg0, arg0->zoneSetId);
    if (arg0->id == 8) {
        bullshark_keep_in_range(arg0);
    }
    if (arg0->carrierActor < 100) {
        actor_update_ground(arg0, arg0->old_y_position);
    }
    flags = arg0->movementControl;
    if ((flags & 0x40000) && ((flags & 0x12000) || gActorTouchMask != 0)) {
        arg0->scriptTimer = 0;
    }
    value = arg0->floatWeight;
    if (value != 0) {
        actor_update_floating(arg0, (f32)value * 0.01f, 1.0f);
    }
    if (arg0->noShoveFlags & 0x20000) {
        actor_follow_water_height(arg0);
    }
    if (arg0->in_water != 0) {
        actor_update_water_current((s32)arg0);
    }
    if (arg0->id == 10) {
        arg0->groundY = -5000.0f;
    }
    if (arg0->noShoveFlags & 0x180000) {
        actor_apply_ground_slope((u8 *)arg0);
    }
    actor_update_landing(arg0, arg0->groundY);
    if ((arg0->movementControl & 0x1000) &&
        arg0->heightAboveGround < 0.2f) {
        actor_run_script_movement(arg0);
    }
    if (arg0->noShoveFlags & 0x80000) {
        scale = 0.15f;
    }
    math_approach_xz(0.0f, 0.0f, scale,
                   &arg0->extraVelocityX, &arg0->extraVelocityZ);
    if (arg0->attackMoveIndexPlusOne != 0) {
        actor_test_attack(arg0, gDebugActorIndex);
    }
    if (arg0->carrierActor == 0) {
        value = gFrameSteps;
        step = arg0->actionFramesLeft;
        if (value >= step) {
            arg0->actionFramesLeft = 0;
        } else {
            arg0->actionFramesLeft = step - value;
        }
    }
    value = arg0->hasHit;
    if (value != 0) {
        arg0->hasHit = value - 1;
    }
    step = arg0->immune;
    if (step != 255) {
        value = gFrameSteps;
        if (value >= step) {
            arg0->immune = 0;
        } else {
            arg0->immune = step - value;
        }
    }
}
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);

void actor_apply_current(Actor *arg0, u16 arg1, f32 arg2, f32 arg3) {
    f32 sp2C;
    f32 sp28;
    f32 sp24;

    math_heading_offset(arg1, arg2, 0.0, &sp2C, &sp28, &sp24);
    arg0->extraVelocity2X += (sp2C - arg0->extraVelocity2X) * arg3;
    arg0->extraVelocity2Z += (sp28 - arg0->extraVelocity2Z) * arg3;
}
void actor_apply_current(Actor *, u16, f32, f32);
s32 spawn_find_index_by_id(s32);
s32 zone_test_actor_by_index(u32, u32);
void actor_apply_current_along_path(u8 *, s32);

void actor_update_water_current(s32 arg0) {
    s32 sp1C;

    sp1C = -1;
    switch (gLevel) {
    case LEVEL_W2_OUTSIDE_MOLEHOLE:
        actor_apply_current((Actor *)arg0, 0x4000U, 50.0f, 0.06f);
        break;
    case LEVEL_THE_WINDMILL:
        sp1C = spawn_find_index_by_id(0x1C);
        break;
    case LEVEL_W1_TRAINING: {
        s32 var_v0;

        if (zone_test_actor_by_index(gDebugActorIndex, 0x4028) == 0) {
            var_v0 = 0xC;
        } else if (zone_test_actor_by_index(gDebugActorIndex, 0x400E) == 0) {
            var_v0 = 0xA;
        } else if (zone_test_actor_by_index(gDebugActorIndex, 0x400D) == 0) {
            var_v0 = 9;
        } else {
            var_v0 = 6;
        }
        sp1C = spawn_find_index_by_id(var_v0 & 0xFF);
    }
        break;
    case LEVEL_WMP_BEACH:
        sp1C = spawn_find_index_by_id(0x12);
        break;
    case LEVEL_W3_HORROR_INTRO: {
        s32 var_v0;

        if (zone_test_actor_by_index(gDebugActorIndex, 0x401F) == 0) {
            var_v0 = 0x1B;
        } else {
            var_v0 = 0x1A;
        }
        sp1C = spawn_find_index_by_id(var_v0 & 0xFF);
    }
        break;
    }
    if (sp1C != -1) {
        actor_apply_current_along_path((u8 *)arg0, sp1C);
    }
}
typedef struct ActorActionPhase {
    u16 animationId;
    u8 speedPercent;
    u8 timeAndFlags;  // time with bit 0 cleared, bit 0 copied to hitActionFlags
} ActorActionPhase;

typedef struct ActorActionRecord {
    u8 kind;
    u8 unk_1[3];
    s32 sound;
    u8 actionFrames;
    u8 unk_9;
    ActorActionPhase phases[3];
    u8 unk_16[2];
} ActorActionRecord;

/*
 * This unit's .data from 0x800860C0 to 0x80086100: three six-entry tables actor_attach_to_carrier
 * indexes by its selection (the animation and rate passed to actor_play_animation and the value
 * passed to actor_find_action_by_kind), then the four morph offsets of actors_scroll_textures, defined below.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u16 gCarrierAnimations[6] = { 0xD5, 0x114, 0x17, 0x288, 0x34, 0x1FA };
f32 gCarrierAnimationSpeeds[6] = { 3.0f, 1.0f, 1.0f, 1.0f, 1.5f, 1.0f };
u16 gCarriedActionKinds[6] = { 0xD, 0xD, 0x39, 0xD, 0xD, 0xD };
u16 math_heading(f32, f32, s32);
u32 actor_find_action_by_kind(s32, Actor *);
void actor_start_action_phase(s32, void *);

void actor_attach_to_carrier(Actor *carried, s32 carrierIndex, void *carriedModel) {
    Actor *carrier;
    ActorActionRecord *animations;
    s32 selection;

    carried->noShoveFlags &= 0xFF7FFFFF;
    carried->carrierActor = carrierIndex + 0x64;
    carried->scriptTimer = 0;
    carrier = &gActors[carrierIndex];
    carried->gravity = 4.0f;
    carried->taskAttributes &= ~8;
    carrier->counter5 = 0xFF;
    carrier->disable_run = 0xFF;
    carriedModel = (void *)(u32)carried->id;
    selection = 0;
    if ((u32)carriedModel == 0x57) selection = 1;
    if (carrier->id == 0x9B) selection = 2;
    if ((u32)carriedModel == 0x5E) selection = 3;
    if ((u32)carriedModel == 0x3C) {
        carrier->carriedActor = 0;
        selection = 4;
        carrier->moveAngle = math_heading(
            carried->x_position - carrier->x_position,
            carrier->z_position - carried->z_position, 0);
    }
    carriedModel = (void *)(u32)carried->id;
    if ((u32)carriedModel == 0x89) selection = 5;
    actor_play_animation(carrier, gCarrierAnimations[selection], gCarrierAnimationSpeeds[selection],
        0.0f, 0.0f, 0.0f, 0);
    carried->stunned = 0xFE;
    carried->actionPhase = 0;
    carried->actionIndex = actor_find_action_by_kind(gCarriedActionKinds[selection], carried);
    carried->animationId.uh = 0xFFFF;
    actor_start_action_phase(gDebugActorIndex, carried);
    if (gModelAnimationRoutes[carried->id] != 0) {
        animations = ((ModelRouteHeader *)gModelAnimationRoutes[carried->id] - 1)->records;
        if (animations != 0 && (animations[carried->actionIndex].phases[2].timeAndFlags & 2)) {
            carried->facingAngle = carrier->facingAngle;
        }
        if (animations == 0 || !(animations[carried->actionIndex].phases[2].timeAndFlags & 1)) {
            carried->yawFromCarrier = (s32)(carried->facingAngle -
                carrier->facingAngle) >> 8;
            return;
        }
        carried->yawFromCarrier = 0;
        return;
    }
    carried->yawFromCarrier = (s32)(carried->facingAngle -
        carrier->facingAngle) >> 8;
}

void actor_attach_to_carrier(Actor *, s32, void *);

void actor_test_pick_up(Actor *arg0) {
    Actor *actor;
    ActorExtension *state;
    s32 mask;
    s32 i;

    mask = gActorTouchMask;
    for (i = 0; i < gPlayerCountWithBots; i++) {
        actor = &gActors[i];
        if (((1 << i) & mask) && actor->carriedActor == 0 && actor->disable_run == 0 && actor->interaction_state == 1 &&
            actor->stunned == 0 && actor->playerIndex != 0xFF) {
            break;
        }
    }
    if (i != gPlayerCountWithBots) {
        actor = &gActors[i];
        if (actor->carriedActor == 0) {
            state = actor->extension;
            if (state->jumpOnActor == 0 && actor->health != 0 && arg0->carrierActor == 0 &&
                (arg0->stunned != 0 || (arg0->taskAttributes & 0x1000) || arg0->id == 0x57) &&
                arg0->heightAboveGround == 0.0f && actor->heightAboveGround == 0.0f && (arg0->taskAttributes & 8) && state->grenadeThrowStage == 0 &&
                (arg0->id != 0xA9 || actor->team == 0) && (arg0->id != 0xA8 || actor->team != 0)) {
                actor->carriedActor = gDebugActorIndex + 0x64;
                actor->xz_velocity = 0.0f;
                state->unk_18 = 0;
                actor_attach_to_carrier(arg0, i, state);
            }
        }
    }
}

u8 actor_turn_towards(Game83300State585F0 *arg0, u8 arg1, u16 arg2) {
    s32 limit;
    s16 diff;
    s16 sign;
    s16 hi;
    s16 lo;
    s32 range;

    limit = ((arg1 << 8) + arg0->faceTurnStepLow) * gActorTimeStepPercent / 100;
    diff = arg2 - arg0->angle7A;
    if (arg0->maxTurnStepChange != 0) {
        range = arg0->maxTurnStepChange * gActorTimeStepPercent / 100;
        hi = arg0->lastTurnStep + range;
        lo = arg0->lastTurnStep - range;
        if (hi < diff) {
            diff = hi;
        }
        if (diff < lo) {
            diff = lo;
        }
    }
    sign = diff;
    if (diff < 0) {
        diff ^= 0xFFFF;
    }
    if (diff < limit) {
        limit = diff;
    }
    if (!(arg0->flagsF4 & 1) && arg0->field80 != 0) {
        if (sign < 0) {
            arg0->angle7A = arg0->angle7A - limit;
        } else {
            arg0->angle7A = arg0->angle7A + limit;
        }
    }
    return diff >> 8;
}

s32 actor_turn_move_angle(Actor *arg0, u16 turnStep) {
    s16 diff;
    s16 mag;
    s16 sign;
    s16 hi;
    s16 lo;
    s32 range;

    diff = arg0->targetAngle - arg0->moveAngle;
    mag = diff;
    if (diff < 0) {
        mag = diff ^ 0xFFFF;
    }
    if (arg0->maxTurnStepChange != 0) {
        range = arg0->maxTurnStepChange * gActorTimeStepPercent / 100;
        hi = arg0->lastTurnStep + range;
        lo = arg0->lastTurnStep - range;
        if (hi < diff) {
            diff = hi;
        }
        if (diff < lo) {
            diff = lo;
        }
    }
    sign = diff;
    if (diff < 0) {
        diff ^= 0xFFFF;
    }
    if (diff < turnStep) {
        turnStep = diff;
    }
    if (!(arg0->movementControl & 1)) {
        if (sign < 0) {
            arg0->moveAngle = arg0->moveAngle - turnStep;
            arg0->lastTurnStep = -turnStep;
        } else {
            arg0->moveAngle = arg0->moveAngle + turnStep;
            arg0->lastTurnStep = turnStep;
        }
    }
    return (mag >> 8) & 0xFF;
}
typedef struct Game83300Point {
    f32 values[3];
} Game83300Point;

typedef struct Game83300Triangle {
    Game83300Point vertices[3];
} Game83300Triangle;

void collision_compute_triangle_plane(Game83300Triangle);

void actor_move(Actor *arg0) {
    f32 x;
    f32 z;
    f32 y;
    f32 vertical;
    u16 angle;
    Game83300Triangle triangle;
    f32 speed;
    s32 i;
    f32 length;
    f32 scale;

    speed = arg0->xz_velocity;
    angle = arg0->moveAngle;
    if (gActorUpdateCount == 1) {
        return;
    }
    if (arg0->motionFlags & 8) {
        arg0->motionFlags &= ~8;
        return;
    }
    if (arg0->playerIndex != 0xFF) {
        if (arg0->extension->bitten > 0) {
            angle += arg0->extension->drunkAngle;
            arg0->facingAngle = angle;
        }
    }
    if (arg0->xz_velocity < 1.0f && arg0->xz_velocity >= 0.0f &&
        !(arg0->motionFlags & 1)) {
        if (arg0->unk7E < 0xFA) {
            arg0->unk7E += 1;
        }
        if (arg0->extraVelocityX == 0.0f && arg0->extraVelocityZ == 0.0f &&
            arg0->extraVelocity2X == 0.0f && arg0->extraVelocity2Z == 0.0f) {
            arg0->unk1F4 = 0.0f;
            return;
        }
    } else {
        arg0->unk7E = 0;
    }
    if ((arg0->in_water != 0 && (arg0->extension == NULL ||
                                        arg0->extension->unk_21 == 0)) ||
        (arg0->moveFlags & 8)) {
        x = arg0->pitch;
        if (x > 90.0f) {
            x = 90.0f;
        } else if (x < -90.0f) {
            x = -90.0f;
        }
    } else {
        x = 0.0f;
    }
    if (arg0->motionFlags & 1) {
        arg0->motionFlags &= ~1;
        if (gActorTimeStep) {
            speed = 2.0f * (arg0->unk1F4 * arg0->xz_scale / gActorTimeStep);
        }
        arg0->unk1F4 = arg0->xz_velocity;
        angle = arg0->facingAngle;
    }
    arg0->unk1F4 = speed;
    math_heading_offset(angle, speed, x, &x, &z, &y);
    x += arg0->extraVelocityX + arg0->extraVelocity2X;
    z += arg0->extraVelocityZ + arg0->extraVelocity2Z;
    if (arg0->in_water == 0xA) {
        y = 0.0f;
    }
    if ((arg0->interaction_state != 1 || arg0->extension->transportSurface == 0) &&
        arg0->heightAboveGround <= 0.0f && arg0->in_water == 0 &&
        !(arg0->moveFlags & 8)) {
        for (i = 0; i < 3; i++) {
            triangle.vertices[i].values[0] = arg0->groundVertices[i][0];
            triangle.vertices[i].values[1] = arg0->groundVertices[i][1];
            triangle.vertices[i].values[2] = arg0->groundVertices[i][2];
        }
        collision_compute_triangle_plane(triangle);
        if (gTrianglePlaneY != 0.0f) {
            vertical = (-gTrianglePlaneX * x - gTrianglePlaneZ * z) / gTrianglePlaneY;
            if (vertical > 4.0f || arg0->interaction_state != 1 ||
                arg0->extension->transport != 2) {
                length = sqrtf(x * x + z * z + vertical * vertical);
                if (length != 0.0f) {
                    scale = sqrtf(x * x + z * z);
                    x = x * scale / length;
                    y = vertical * scale / length;
                    z = z * scale / length;
                }
            }
        }
    }
    x *= gActorTimeStep;
    z *= gActorTimeStep;
    y *= gActorTimeStep;
    arg0->x_position += x;
    arg0->z_position += z;
    arg0->y_position += y;
}
f32 math_cos(f32);
f32 math_sin(f32);

void math_heading_offset(u16 heading, register f32 span, f32 pitchDegrees, f32 *outX,
    f32 *outZ, f32 *outY) {
    f32 cosHeading;
    f32 negSinHeading;
    f32 headingRadians;

    span *= 0.5f;
    pitchDegrees *= 0.017453292f;
    *outY = math_sin(pitchDegrees) * -span;
    span = math_cos(pitchDegrees) * span;
    headingRadians = (f32)heading * 0.0000958738f;
    cosHeading = math_cos(headingRadians);
    negSinHeading = -math_sin(headingRadians);
    *outX = cosHeading * span;
    *outZ = negSinHeading * span;
}

void math_approach_xz(f32 targetX, f32 targetZ, f32 speed, f32 *x, f32 *z) {
    f32 dx;
    f32 dz;
    f32 length;
    f32 stepX;
    f32 stepZ;

    dx = targetX - *x;
    dz = targetZ - *z;
    if ((dx != 0.0f) || (dz != 0.0f)) {
        length = sqrtf((dx * dx) + (dz * dz));
        speed *= gActorTimeStep;
        stepX = fabsf((dx / length) * speed);
        stepZ = fabsf((dz / length) * speed);
        if (dx >= 0.0f) {
            *x += stepX;
            if (targetX < *x) {
                *x = targetX;
            }
        } else {
            *x -= stepX;
            if (*x < targetX) {
                *x = targetX;
            }
        }
        if (dz >= 0.0f) {
            *z += stepZ;
            if (targetZ < *z) {
                *z = targetZ;
            }
        } else {
            *z -= stepZ;
            if (*z < targetZ) {
                *z = targetZ;
            }
        }
    }
}

void actor_approach_speed(f32 arg0, void *arg1, f32 arg2, f32 arg3, u8 arg4) {
    Game83300State585F0 *actor = arg1;
    u8 temp_v0;
    // RULE-EXCEPTION: once-used copy, the reference scales arg2 in $f20 (0x1505A3C8 mul.s $f20) before arg3 in $f14 (0x1505A3D0 mul.s $f14); scaling both in place scores 165 (20 with arg3 first), an unused decel 165, copying arg2 instead 165
    f32 decel = arg3;

    arg2 *= gActorTimeStep;
    arg3 = decel * gActorTimeStep;
    if ((gSlideClass != 0) && (actor->heightAboveGround < 5.0f) && (actor->kind != 0x1E)) {
        arg2 = 0.0f;
    }
    if (actor->kind == 1) {
        if (actor->modeAD != 0) {
            arg3 *= 0.4f;
            arg2 = 2.0f;
        }
        if (actor->unk_A8 != 0) {
            arg3 *= 0.25f;
        }
        temp_v0 = actor->field81;
        if (temp_v0 != 0) {
            if (temp_v0 & 0x40) {
                if (temp_v0 & 0x20) {
                    arg3 = 0.0f;
                } else {
                    arg3 = 1.3f;
                }
            } else {
                arg3 *= 0.35f;
                if ((s32) arg4 >= 0x2E) {
                    arg2 *= 0.5f;
                }
                if ((s32) arg4 >= 0x5B) {
                    arg0 *= 0.5f;
                }
            }
        }
        if (actor->unk_AE != 0) {
            arg3 *= 0.2f;
        }
    }
    if (arg0 < 0.0f) {
        if (actor->xzVelocity > 0.0f) {
            arg3 += arg2;
        } else {
            arg3 = arg2;
        }
    } else if (actor->xzVelocity < 0.0f) {
        arg2 += arg3;
    }
    if (arg0 < actor->xzVelocity) {
        actor->xzVelocity -= arg3;
        if (actor->xzVelocity < arg0) {
            actor->xzVelocity = arg0;
        }
    } else {
        if ((arg0 - 1.0f) < actor->xzVelocity) {
            arg2 *= 0.01f;
        }
        actor->xzVelocity += arg2;
        if (arg0 < actor->xzVelocity) {
            actor->xzVelocity = arg0;
        }
    }
}

f32 controller_stick_magnitude(OSContPad *arg0) {
    f32 temp_fa0;
    f32 temp_fv1;
    f32 result;

    temp_fv1 = (f32)arg0->stick_x;
    temp_fa0 = (f32)arg0->stick_y;
    /* The result-to-clamp handoff keeps IDO's scale and clamp FP registers. */
    result = sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0)) * 0.6f;
    temp_fv1 = result;
    if (temp_fv1 > 35.0f) {
        temp_fv1 = 35.0f;
    }
    return temp_fv1;
}
f32 math_atan2(f32, f32);

u16 math_heading(f32 horizontal, f32 vertical, s32 unused) {
    return (u16)(math_atan2(-horizontal, vertical) * 10430.378f) + 0x4000;
}
f32 actor_distance_xz(Actor *arg0, Actor *arg1) {
    f32 temp_fa0;
    f32 temp_fv1;

    temp_fv1 = arg0->x_position - arg1->x_position;
    temp_fa0 = arg0->z_position - arg1->z_position;
    temp_fv1 *= temp_fv1;
    temp_fa0 *= temp_fa0;
    return sqrtf(temp_fv1 + temp_fa0);
}
f32 actor_distance(Actor *arg0, Actor *arg1) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv1;

    temp_fv1 = arg0->x_position - arg1->x_position;
    temp_fa0 = arg0->z_position - arg1->z_position;
    temp_fa1 = arg0->y_position - arg1->y_position;
    temp_fv1 *= temp_fv1;
    temp_fa0 *= temp_fa0;
    temp_fa1 *= temp_fa1;
    return sqrtf(temp_fv1 + temp_fa0 + temp_fa1);
}

void actor_apply_gravity(Actor *arg0) {
    f32 velocity;
    f32 decrement;
    s32 count;
    s32 i;

    if ((arg0->heightAboveGround != 0.0f) ||
        (velocity = arg0->y_velocity, velocity > 0.0f)) {
        decrement = arg0->gravity * 0.1f;
        count = (s32)(gActorTimeStep / 0.1f);
        for (i = 0; i < count; i++) {
            arg0->y_velocity -= decrement;
            arg0->y_position += arg0->y_velocity * 0.05f;
        }
        if (arg0->y_velocity < -500.0f) {
            arg0->y_velocity = -500.0f;
        }
    } else {
        arg0->y_velocity = velocity - (arg0->gravity * gActorTimeStep);
        velocity = arg0->y_velocity; arg0->y_position += velocity * gActorTimeStep * 0.5f;
        if (velocity < -500.0f) {
            arg0->y_velocity = -500.0f;
        }
    }
}

typedef struct Game83300ActorState {
    u8 pad0[0x8];
    s16 unk_8;
    u8 padA[0xD];
    u8 unk_17;
    u8 pad18[0x2];
    u8 unk_1A;
    u8 pad1B[0x6];
    u8 unk_21;
    s8 unk_22;
    u8 pad23[0x3];
    s8 unk_26;
    u8 pad27[0x9];
    s8 unk_30;
    u8 unk_31;
    u8 pad32[0x4];
    u8 unk_36;
    u8 pad37[0x5];
    s8 unk_3C;
    u8 pad3D[0x9];
    s16 unk_46;
    u8 pad48[0x4];
    u16 unk_4C;
    u8 unk_4E;
    u8 unk_4F;
    u8 unk_50;
    u8 unk_51;
    u8 pad52;
    u8 unk_53;
    u8 unk_54;
    s8 unk_55;
    u8 pad56;
    u8 unk_57;
    s8 unk_58;
    u8 pad59[0xF];
    u16 unk_68;
    u8 pad6A;
    u8 unk_6B;
    u8 pad6C[0xC];
    u8 unk_78;
    u8 pad79[0x2];
    u8 unk_7B;
    u8 pad7C[0x8];
    u8 unk_84;
    u8 unk_85[0x10];
    u8 unk_95;
    u8 pad96;
    s8 unk_97;
    u8 climbRopeId;
    u8 pad99[0x7B];
    s16 unk_114;
    u8 pad116[0x4];
    u8 unk_11A;
    u8 pad11B[5];
    u8 unk_120;
    u8 pad121[0x76];
    u8 unk_197;
    u8 pad198[0x14];
    s8 unk_1AC;
} Game83300ActorState;

typedef struct {
    u8 pad_0[0x318];
    void *field_318;
} Game83300DispatchState;

void player_begin_shrinking_death(Actor *);
void actor_create_ground_puff(u8, s32, s32, s32, s32, s32, s32, s32, s32);
void player_die(void *, s32);
void actor_play_landing_sound(u16, s32);
void actor_play_voice_sound(s32, Game83300DispatchState *);
void player_burst_on_ground(void *, u8, s32);

void player_update_landing(Actor *actor, f32 floor) {
    f32 drop;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x70 that no instruction touches; without this local the frame is 0x70 not 0x78 (score 238)
    f32 groundOffset = 34.0f;
    u8 landing = 0;
    u8 resetFlags = 1;

    drop = actor->y_position - floor;
    if (((struct Game83300ActorState *)actor->extension)->unk_4F != 0) {
        if (drop < 0.0f) {
            actor->fallStartY = floor;
            drop = 0.0f;
        }
        actor->heightAboveGround = drop;
        // RULE-EXCEPTION: reuse, drop holds the second height above ground too (sub.s $fv1 at 0x1505AA28 as at 0x1505A9E0); a separate local scores 215
        drop = actor->y_position - (actor->waterY - groundOffset);
        if (drop < 70.0f && actor->y_velocity < 18.0f) {
            if (actor->y_velocity > -25.0f) {
                ((struct Game83300ActorState *)actor->extension)->unk_4F = 2;
            }
            if (drop < 0.0f) {
                if (actor->y_velocity < -12.0f) {
                    actor->counter3 = 0;
                    if (actor->y_velocity < -25.0f) {
                        actor->xz_velocity *= 0.4f;
                        actor->y_velocity = -30.0f;
                    }
                    actor->y_velocity *= 0.85f;
                }
                actor->gravity = -1.9f;
                return;
            }
            if (actor->y_velocity > 10.0f && actor->y_velocity < 25.0f) {
                actor->y_velocity = 10.0f;
            }
            actor->gravity = 2.2f;
        }
        return;
    }
    if (actor->parentIndexPlusOne != 0) {
        if (drop < 0.0f) {
            actor->fallStartY = floor;
            drop = 0.0f;
            actor->y_position = floor;
        }
        actor->heightAboveGround = drop;
    } else {
        if (drop < 0.0f) {
            f32 fallLimit;
            f32 minFall = 600.0f;
            u8 recoil;
            u8 turn;

            recoil = 0;
            if (actor->in_water == 0) {
                actor->unk137 = 0;
                actor->gravity = 5.0f;
            }
            if (actor->in_water == 0) {
                actor->extension->jumpGraceUpdates = 4;
            }
            if (actor->heightAboveGround > 0.0f) {
                ((struct Game83300ActorState *)actor->extension)->unk_51 = 1;
                actor->extension->jumpStage = 0;
            }
            actor->movementAnimationFlags &= 0xFD;
            if (((actor->groundMaterial >> 12) & 0xF) == 1) {
                if (gLevel == LEVEL_W1_DINO_ARENA) {
                    player_burst_on_ground(actor, 0xFF, 1);
                    player_die(actor, 8);
                    return;
                }
                player_begin_shrinking_death(actor);
                return;
            }
            // RULE-EXCEPTION: interchangeable, this switch and those on unkA9 and type emit the same code as if/else but add uopt blocks,
            // which orders the 0.0f and -25.0f registers ($fa1/$fa0 at 0x1505A9EC and 0x1505AA58); any one of them as an if scores 240
            switch (gLevel) {
                case LEVEL_W1_RAPTOR_NEST:
                    fallLimit = 1000.0f;
                    break;
                default:
                    fallLimit = minFall * 3.0f;
                    break;
            }
            if (actor->fallStartY - actor->y_position > minFall) {
                if (actor->extension->deathStage == 0 && actor->extension->currentAction != 1) {
                    s32 landed;
                    s32 animation;
                    s32 kind;
                    f32 rate;
                    s32 retry;

                    rate = 1.3f;
                    ((struct Game83300ActorState *)actor->extension)->unk_95 = 0;
                    ((struct Game83300ActorState *)actor->extension)->unk_51 = 2;
                    landed = 0;
                    kind = 0;
                    retry = 0;
                    animation = 0x30;
                    if (gLevel != LEVEL_W1_TRAINING) {
                        // RULE-EXCEPTION: mask, the reference masks the comparison result (xori, sltiu, andi 0x1F at 0x1505AD24)
                        if (((actor->groundMaterial >> 12) & 0xF) == 2 || ((actor->groundMaterial == 0x13) & 0x1F)) {
                            animation = 0xC8;
                            actor_play_landing_sound(0x1B8, (s32)actor);
                            rate = 1.0f;
                        } else {
                            if (actor->health != 0) {
                                if (actor->extension->currentAction == 0x21) {
                                    kind = 1;
                                }
                                if (actor->id == 0x75) {
                                    kind |= 2;
                                }
                            }
                            if (actor->fallStartY < 90000.0f && fallLimit < actor->fallStartY - actor->y_position) {
                                if (!(kind & 2)) {
                                    actor->health = 0;
                                    if ((actor->groundMaterial & 0x1F) != 0xE) {
                                        player_burst_on_ground(actor, 0xFF, 1);
                                        landed = 1;
                                    }
                                } else {
                                    retry = 1;
                                    if (actor->health != 0) {
                                        actor->health = actor->health - 1;
                                    }
                                }
                            }
                            if (kind == 0) {
                                actor->stunned = 8;
                                if (actor->health != 0) {
                                    actor->health = actor->health - 1;
                                }
                            }
                            if (kind & 1) {
                                rate = 1.0f;
                                animation = 0x19D;
                            } else if (kind & 2) {
                                if (retry) {
                                    animation = 0x27;
                                } else {
                                    animation = 9;
                                }
                            } else if (actor->health != 0) {
                                animation = 0x27;
                            }
                            if (animation == 0x27 && actor->extension->currentAction == 0x25) {
                                animation = 0x1AA;
                            }
                        }
                    }
                    if (!landed) {
                        actor_play_animation(actor, animation, rate, 2.0f, 6.0f, 0.0f, 0);
                    }
                    actor->stunned = 0;
                    actor->counter5 = 0xFF;
                    actor->disable_run = 0xFE;
                    if (kind != 0) {
                        actor->inputBlockTime = 10;
                    } else {
                        actor->inputBlockTime = 30;
                    }
                    actor->heightAboveGround = 0.0f;
                    actor->moveAngle = actor->facingAngle;
                    actor->movementAnimationFlags &= 0x8B;
                    actor->y_position = floor;
                    actor->unkA9 = 0;
                    actor->y_velocity = -4.0f;
                    actor->fallStartY = floor;
                    if (!landed) {
                        actor_create_ground_puff(gDebugActorIndex, 0, 0x1F, 0, 0x199, 4, 0xAA, 0xFF, 0);
                        return;
                    }
                    player_die(actor, 8);
                    return;
                }
            }
            actor->fallStartY = floor;
            if (actor->in_water != 0) {
                actor->y_position = floor;
                actor->heightAboveGround = 0.0f;
                return;
            }
            if (actor->stunned == 0) {
                if (actor->groundedUpdates == 0 && actor->xz_velocity < 9.0f) {
                    actor->moveAngle = actor->facingAngle;
                }
                turn = (actor->moveAngle - actor->facingAngle) >> 8;
                if (turn > 0x80) {
                    turn = -turn;
                }
                if (actor->groundedUpdates == 0 && turn < 0x50) {
                    actor->groundedUpdates = 10;
                }
                switch (actor->unkA9) {
                    case 2: {
                        u8 woken;
                        Actor *partner;

                        woken = 0;
                        if (actor->platformIndexPlusOne != 0) {
                            partner = &gActors[actor->platformIndexPlusOne - 1];
                            if (partner->landedOnScriptKey != 0) {
                                woken = 1;
                                partner->scriptCommand = 0;
                                partner->scriptKey = partner->landedOnScriptKey;
                            }
                        }
                        actor->xz_velocity = 0.0f;
                        actor->counter5 = 0xFF;
                        recoil = 0xFF;
                        actor_play_animation(actor, 0x4B, 1.0f, 2.0f, 0.0f, 0.0f, 0);
                        if (gDebugActorIndex < 4) {
                            actor->extension->slamLanded = 1;
                        }
                        if (!woken) {
                            actor_play_voice_sound(0x19, (Game83300DispatchState *)actor);
                        }
                    } break;
                    default: {
                        u32 type;
                        s32 animation;

                        animation = 0;
                        if ((s32)actor->heightAboveGround > 0) {
                            if (actor->extension->actionStage != 1 && actor->extension->actionStage != 3 && actor->extension->transport == 0 &&
                                ((actor->movementAnimationFlags & 0x10) ||
                                 (!(actor->movementAnimationFlags & 8) &&
                                  ((actor->stickSpeed == 0.0f && actor->unkA8 == 0) ||
                                   (actor->movementAnimationFlags & 4))))) {
                                if (actor->movementAnimationFlags & 0x10) {
                                    actor->counter5 = 8;
                                    if (!(actor->movementAnimationFlags & 0x40)) {
                                        actor->xz_velocity = 0.0f;
                                        actor->counter5 = 0xD;
                                        recoil = 5;
                                    }
                                } else if (actor->movementAnimationFlags & 4) {
                                    actor->xz_velocity *= 0.7f;
                                    actor->counter5 = 0x14;
                                } else {
                                    actor->xz_velocity = 0.0f;
                                    actor->counter5 = 0x10;
                                }
                                if (actor->extension->currentAction == 0x21) {
                                    animation = 0x19D;
                                } else if (actor->extension->currentAction == 0x25) {
                                    animation = 0xD8;
                                } else {
                                    animation = 0x36;
                                }
                            }
                        }
                        if (actor->animationId.uh == 0x3B || actor->animationId.uh == 0x3C) {
                            type = actor->groundMaterial & 0x1F;
                            recoil = 0xFE;
                            resetFlags = 0;
                            actor->counter5 = 0xFF;
                            if (type == 0xA || type == 0xB || type == 0xC || type == 0xF || type == 0x13) {
                                animation = 0xC8;
                                actor_play_landing_sound(0x1B8, (s32)actor);
                            } else {
                                switch (type) {
                                    case 1:
                                    case 2:
                                    case 7:
                                    case 0x11:
                                        animation = 0xC8;
                                        actor_play_landing_sound(0xA7, (s32)actor);
                                        break;
                                    default:
                                        animation = 0x27;
                                        actor_play_landing_sound(0xA7, (s32)actor);
                                        break;
                                }
                            }
                        }
                        if (animation != 0 && !(actor->movementAnimationFlags & 0x20)) {
                            actor_play_animation(actor, animation, 1.0f, 2.0f, 0.0f, 0.0f, 0);
                        }
                        if (!(actor->movementAnimationFlags & 0x80)) {
                            actor->movementAnimationFlags = 1;
                        }
                        if (!resetFlags) {
                            actor->movementAnimationFlags = 0x90;
                        }
                    } break;
                }
                if (actor->heightAboveGround > 0.0f && !(actor->movementAnimationFlags & 8)) {
                    if (gSlideClass != 0) {
                        if (actor->xz_velocity > 20.0f) {
                            actor->xz_velocity = 20.0f;
                        }
                    } else if (actor->unk_110 == 0) {
                        actor->extraVelocityX = 0.0f;
                        actor->extraVelocityZ = 0.0f;
                    }
                    actor->disable_run = recoil;
                    if (actor->extension->transport == 1 && actor->y_velocity < -10.0f) {
                        landing = 2;
                    }
                }
                actor->unkA9 = 0;
            }
            if (!(actor->movementAnimationFlags & 8)) {
                drop = 0.0f;
            } else {
                drop = 0.1f;
            }
            actor->y_position = floor;
            if (actor->stunned == 0 && !(landing & 2)) {
                actor->y_velocity = -4.0f;
            } else {
                if (actor->movementControl & 0x80) {
                    actor->y_velocity = -20.0f;
                } else if (actor->y_velocity > -10.0f) {
                    actor->y_velocity = 0.0f;
                } else {
                    actor->y_velocity *= -0.5f;
                    if (actor->y_velocity > 28.0f) {
                        actor->y_velocity = 28.0f;
                    }
                }
                if (actor->hitReactionParam != 0) {
                    actor->xz_velocity *= 0.6f;
                }
            }
            actor->counter3 = 0;
            if (actor->groundedUpdates < 250) {
                actor->groundedUpdates = actor->groundedUpdates + 1;
            }
            actor->movementAnimationFlags &= 0x9F;
        } else if (drop < 1.0f && actor->heightAboveGround > 0.0f) {
            drop = 1.0f;
        }
        if (drop > 20.0f) {
            actor->groundedUpdates = 0;
        }
        if (actor->in_water != 0) {
            actor->fallStartY = actor->y_position;
        }
        actor->heightAboveGround = drop;
    }
}

void actor_event_play_channel2_to_1800(void);

void actor_update_landing(Actor *arg0, f32 groundY) {
    f32 previousSpeed;
    f32 height;
    f32 factor;
    f32 speed;
    s32 count;
    s32 remaining;
    s32 step;
    s32 sound;
    SpawnRecord *owner;

    previousSpeed = arg0->heightAboveGround;
    if (!(arg0->noShoveFlags & 0x8000)) {
        if (arg0->fallAction != 0 && (f32)(arg0->fallActionHeight * 8) < arg0->fallStartY - arg0->y_position &&
            arg0->stunned == 0) {
            count = arg0->fallAction;
            arg0->stunned = 0xFE;
            arg0->actionPhase = 0;
            arg0->actionIndex = actor_find_action_by_kind(count, arg0);
            arg0->animationId.uh = 0xFF;
            actor_start_action_phase(gDebugActorIndex, arg0);
            arg0->y_position = arg0->old_y_position;
        }
        height = arg0->y_position;
        arg0->heightAboveGround = height - groundY;
        if (height <= groundY) {
            arg0->movementControl |= 0x8000;
            step = gSceneHeader->unk_13;
            if (step != 0 && previousSpeed != 0.0f) {
                actor_create_ground_puff(gDebugActorIndex, 0, 0x1000 / step, 0, 0x199, 4, 0xAA, 0xFF, 0);
            }
            arg0->y_position = groundY;
            arg0->heightAboveGround = 0.0f;
            if (arg0->stunned != 0 || !(arg0->noShoveFlags & 0x10000)) {
                if (arg0->interaction_state == 1) {
                    if (arg0->y_velocity < -6.0f) {
                        arg0->y_velocity = -6.0f;
                    }
                } else {
                    if (arg0->fallStartY - arg0->y_position > 450.0f) {
                        remaining = arg0->health;
                        if (remaining > 0) {
                            owner = arg0->spawnRecord;
                            if (owner != NULL && !(owner->healthAndFlags & 0x80)) {
                                arg0->health = remaining - 1;
                            }
                        }
                    }
                    arg0->fallStartY = groundY;
                    if (arg0->stunned == 0 && (speed = arg0->gravity) > 0.5f) {
                        if ((arg0->noShoveFlags & 0x800) && previousSpeed != 0.0f &&
                            arg0->y_velocity < -4.0f * speed * gActorTimeStep) {
                            sound = arg0->impactSound;
                            factor = (f32)arg0->bounceFactor * 0.01f;
                            arg0->y_velocity = (0.0f - arg0->y_velocity) * factor;
                            if (sound != 0 && arg0->y_velocity > 5.0f) {
                                gActorEventParameter = sound;
                                actor_event_play_channel2_to_1800();
                            }
                        } else if (arg0->interaction_state != 7) {
                            arg0->y_velocity = -4.0f * gActorTimeStep;
                        }
                    } else {
                        if (arg0->movementControl & 0x80) {
                            arg0->y_velocity = -4.0f;
                        } else if (previousSpeed == 0.0f ||
                                   arg0->y_velocity > -1.5f * arg0->gravity * gActorTimeStep) {
                            arg0->y_velocity = 0.0f;
                        } else {
                            factor = (f32)arg0->bounceFactor * 0.01f;
                            arg0->y_velocity = (0.0f - arg0->y_velocity) * factor;
                        }
                        arg0->xz_velocity *= 0.9f;
                    }
                }
            }
        }
    }
}
void sound_play_at_actor_overlap(u16, Game83300DispatchState *, s32, s32, s32);

typedef struct {
    void *actor;
    u8 team;
} Game83300TeamNotice;

f32 actor_run_animation_events(void *, f32, u8);
void rope_rider_release(void *);
void match_record_hit(void *, void *, s32);
void effect_send_event_to_types(s32, s32, s32, u8);
s32 actor_event_resolve_sound(void *, s32 *, s32);

void actor_apply_hit(Actor *attacker, Actor *victim, const ActorMove *moves, const ActorMove *reactions,
                   u8 moveIndex, s32 targetNumber, u8 damageMask) {
    u8 action;
    u8 handler;
    s32 index;

    if (reactions[moveIndex].action & 0x80) {
        action = reactions[moveIndex].action & 0x7F;
    } else {
        action = moves[moveIndex].action & 0x7F;
    }
    victim->hitActionFlags = 0;
    if ((moves[moveIndex].traits & 1) && victim->stunned != 0) {
        damageMask = 0;
    }
    if (!(reactions[moveIndex].damageAndFlags & 0x40)) {
        victim->moveAngle = attacker->moveAngle + (reactions[moveIndex].angle << 8);
        if (moves[moveIndex].traits & 0x10) {
            victim->moveAngle = math_heading(victim->x_position - attacker->x_position,
                                                  attacker->z_position - victim->z_position, 0);
        }
        if (attacker->id == 0x44) {
            victim->moveAngle = 0;
        }
    }
    if ((moves[moveIndex].damageAndFlags | reactions[moveIndex].damageAndFlags) & 0x20) {
        victim->hitActionFlags |= 2;
    }
    victim->hopVelocity = 0;
    victim->hitReactionParam = reactions[moveIndex].reactionParam;
    victim->y_velocity = reactions[moveIndex].lift;
    victim->xz_velocity = reactions[moveIndex].forward;
    victim->gravity = reactions[moveIndex].gravity;
    victim->movementAnimationFlags &= 0xD6;
    if ((reactions[moveIndex].damageAndFlags & damageMask) < victim->health) {
        victim->health -= reactions[moveIndex].damageAndFlags & damageMask;
    } else {
        victim->health = 0;
    }
    if (victim->interaction_state == 1) {
        void *savedActor;
        s32 savedIndex;

        savedActor = gActorCurrent;
        savedIndex = gDebugActorIndex;
        gActorCurrent = victim;
        gDebugActorIndex = victim - gActors;
        if (gActors[gDebugActorIndex].extension->transport != 2) {
            gActors[gDebugActorIndex].extension->transport = 0;
        }
        actor_run_animation_events(victim, 800.0f, 1);
        gActorCurrent = savedActor;
        gDebugActorIndex = savedIndex;
        victim->noShoveFlags &= 0xFEFF7FFF;
        ((struct Game83300ActorState *)victim->extension)->unk_95 = 0;
        victim->extension->liftMode = 0;
        if (((struct Game83300ActorState *)victim->extension)->climbRopeId != 0) {
            rope_rider_release(victim);
        }
        ((struct Game83300ActorState *)victim->extension)->unk_54 = 0;
        victim->unk137 = 0;
        if (victim->parentIndexPlusOne != 0) {
            u8 id;
            Actor *other;
            s8 mode;

            id = victim->parentIndexPlusOne - 1;
            other = &gActors[id];
            if ((other->id != 0x8A && other->id != 0x23) || victim->health == 0 ||
                (gMultiplayer != 0 && victim->y_velocity > 30.0f)) {
                mode = 0;
                if (other->id == 0x8A) {
                    mode = 1;
                }
                if (other->id == 0x23) {
                    mode = 0xA;
                }
                if (other->id == 0xC) {
                    mode = 0xF;
                }
                if (mode != 0) {
                    other->scriptKey = mode;
                    other->scriptCommand = 0;
                }
                other->forcedHiddenViews = 0;
                other->carriedActor = 0;
                victim->hitRuleSet = 0;
                victim->parentIndexPlusOne = 0;
            }
        }
    }
    handler = reactions[moveIndex].handler;
    if (handler == 0) {
        handler = moves[moveIndex].handler;
    }
    if (action != 0x27) {
        gActorImpactCallbacks[handler](attacker, victim, &action);
    }
    if (gMultiplayer != 0) {
        Actor *owner;

        if (attacker->owner != 0) {
            owner = &gActors[attacker->owner - 1];
        } else {
            owner = attacker;
        }
        match_record_hit(owner, victim, action);
    }
    {
        Game83300TeamNotice notice;

        notice.actor = attacker;
        notice.team = attacker->unique_id;
        effect_send_event_to_types(0, 0x68, (s32)&notice, 2);
        notice.actor = victim;
        notice.team = victim->unique_id;
        effect_send_event_to_types(0, 0x68, (s32)&notice, 2);
    }
    if (moves[moveIndex].sound != 0) {
        gActorEventParameter = moves[moveIndex].sound;
        if (actor_event_resolve_sound(victim, &gActorEventParameter, 0) != 0) {
            sound_play_at_actor_overlap(gActorEventParameterLowHalf, (Game83300DispatchState *)victim, 0x6D60,
                                        0x12C, 0x708);
        }
    } else if (reactions[moveIndex].sound != 0) {
        gActorEventParameter = reactions[moveIndex].sound;
        if (actor_event_resolve_sound(victim, &gActorEventParameter, 0) != 0) {
            sound_play_at_actor_overlap(gActorEventParameterLowHalf, (Game83300DispatchState *)victim, 0x6D60,
                                        0x12C, 0x708);
        }
    }
    attacker->hasHit = 0x3C;
    if (gMultiplayer == 0 || victim->interaction_state != 1) {
        victim->scriptTimer = 0;
        if (moves[moveIndex].traits & 0x100) {
            victim->scriptCommand = 0;
        }
    }
    index = targetNumber - 1;
    victim->attackMoveIndexPlusOne = 0;
    if (attacker->owner != 0) {
        victim->lastHitBy = attacker->owner + 0x7F;
    } else {
        victim->lastHitBy = gDebugActorIndex | 0x80;
    }
    attacker->lastHitActor = index | 0x80;
    if (action != 0x27) {
        if ((moves[moveIndex].traits & 0x40) && victim->interaction_state == 1) {
            ((struct Game83300ActorState *)gActors[index].extension)->unk_46 = 0x1F40;
        } else {
            if (victim->hitActionOverride != 0) {
                action = victim->hitActionOverride;
            }
            victim->stunned = 0xFE;
            victim->actionPhase = 0;
            victim->actionIndex = actor_find_action_by_kind(action, victim);
            victim->animationId.uh = 0xFFFF;
            actor_start_action_phase(index, victim);
            if (moves[moveIndex].traits & 0x200) {
                victim->hitActionFlags |= 0x20;
            }
            if (victim->y_velocity > 0.0f) {
                victim->heightAboveGround += 0.1f;
            }
            if (moves[moveIndex].traits & 8) {
                victim->hitActionFlags |= 0x40;
                gHitPullOriginX = attacker->x_position;
                gHitPullOriginZ = attacker->z_position;
                gHitPullOriginY = attacker->y_position;
            }
        }
        if (moves[moveIndex].traits & 2) {
            victim->hitActionFlags |= 0x80;
        }
    }
    if ((moves[moveIndex].traits & 0x400) || (reactions[moveIndex].traits & 0x400)) {
        victim->hitActionFlags |= 4;
    }
    if (moves[moveIndex].immunityOverride & 0x80) {
        victim->immune = moves[moveIndex].immunityOverride & 0x3F;
    }
}

s32 actor_get_angle_from_facing(const Actor *arg0, const Actor *arg1) {
    s16 temp_v1;
    s32 var_v1;

    temp_v1 = math_heading(arg0->x_position - arg1->x_position,
                           arg1->z_position - arg0->z_position, 0);
    temp_v1 = temp_v1 - arg1->facingAngle;
    var_v1 = temp_v1;
    if (temp_v1 < 0) {
        temp_v1 = (s16)-temp_v1;
        var_v1 = temp_v1;
    }
    return var_v1;
}

const ActorMove *actor_get_moves(Actor *actor) {
    const ActorMove *result;
    ActorMove **moves;
    u8 modelId;

    modelId = actor->id;
    if ((modelId != 0xFF) && (gModelAnimationRoutes[modelId] != 0)) {
        moves = &((ModelRouteHeader *)gModelAnimationRoutes[modelId] - 1)->moves;
        result = *moves;
    } else {
        result = gDefaultMoves;
    }
    return result;
}

void actor_play_voice_sound_at_volume(s32, Game83300DispatchState *, s32);

s32 actor_receive_attack(Actor *attacker, Actor *victim, const ActorMove *moves, s32 moveIndex,
                         s32 targetNumber, s32 hitMask, s32 damageMask) {
    s32 i;
    u8 handled;
    u8 actionId;
    u8 count;
    // RULE-EXCEPTION: biased base, actions 5 to 7 pass the alternate table shifted by
    // (param - moveIndex) rows. This can form a pointer before the array when param < moveIndex.
    // US 0x1505C450, 0x1505C48C and 0x1505C4E8 form the base. actor_apply_hit adds the
    // original index back at 0x1505B9E8. Separate address arithmetic changes both functions.
    const ActorMove *reactions;
    s32 angle;

    handled = 0;
    actionId = moves[moveIndex].action & 0x7F;
    reactions = moves;
    if (victim->hitRuleSet & 0x7F) {
        const ActorHitRule *rules;

        count = gActorHitRuleCounts[victim->hitRuleSet & 0x7F];
        rules = gActorHitRuleSets[victim->hitRuleSet & 0x7F];
        for (i = 0; i < count; i++) {
            if ((!(rules[i].action & 0x80) && actionId == rules[i].id) || ((rules[i].action & 0x80) && actionId != rules[i].id)) {
                u8 action = rules[i].action & 0x7F;

                if (rules[i].kind == 1 && actor_get_angle_from_facing(attacker, victim) > 0x4000) {
                    action = 0xFF;
                }
                if (rules[i].kind == 2 && actor_get_angle_from_facing(attacker, victim) < 0x4000) {
                    action = 0xFF;
                }
                if (rules[i].kind == 3 && victim->stunned == 0) {
                    action = 0xFF;
                }
                if (rules[i].kind == 4 && victim->stunned != 0) {
                    action = 0xFF;
                }
                if (action < 2) {
                    angle = math_heading(attacker->x_position - victim->x_position, victim->z_position - attacker->z_position, 0) - victim->facingAngle + 0x4000;
                    if ((angle >> 15 & 0xFFFF) == action) {
                        moveIndex = rules[i].scriptKey;
                    }
                    break;
                } else if (action == 2) {
                    moveIndex = rules[i].scriptKey;
                    break;
                } else if (action == 3) {
                    handled = 1;
                    break;
                } else if (action == 4) {
                    if (rules[i].scriptKey != 0xFF) {
                        moveIndex = rules[i].scriptKey;
                    }
                    damageMask = 0;
                    break;
                } else if (action == 5) {
                    u8 param = rules[i].scriptKey;

                    reactions = &gHitReactionMoves[param - moveIndex];
                    break;
                } else if (action == 6) {
                    u8 param = rules[i].scriptKey;

                    damageMask = 0;
                    reactions = &gHitReactionMoves[param - moveIndex];
                    break;
                } else if (action == 7) {
                    if ((moves[moveIndex].damageAndFlags & damageMask) >= victim->health) {
                        u8 param = rules[i].scriptKey;

                        reactions = &gHitReactionMoves[param - moveIndex];
                        victim->health = 0;
                        break;
                    }
                } else if (action == 8) {
                    handled = 1;
                    victim->movementControl &= 0xFFFBFFBF;
                    hitMask |= 1U << (targetNumber - 1);
                    attacker->lastHitActor = targetNumber + 0x7F;
                    attacker->hasHit = 0x3C;
                    victim->events = 0;
                    victim->scriptKey = rules[i].scriptKey;
                    victim->scriptCommand = 0;
                    victim->disable_run = 1;
                    victim->attackMoveIndexPlusOne = 0;
                    if ((gActorEventParameter = moves[moveIndex].sound) != 0) {
                        actor_event_play_channel2_to_1800();
                    }
                    if (victim->interaction_state == 1) {
                        if (victim->extension->transport == 2 && victim->extension->computerControlled == 0) {
                            ((struct Game83300ActorState *)victim->extension)->unk_50 = 0x1E;
                            victim->counter3 = 0;
                            victim->y_velocity = 50.0f;
                            victim->gravity = 2.0f;
                        }
                    }
                    break;
                } else if (action == 9) {
                    break;
                } else if (action == 10) {
                    if (victim->animationId.uh == 0x283) {
                        victim->moveAngle = attacker->facingAngle;
                        victim->xz_velocity = 25.0f;
                        gActorEventParameter = 0xFF0102E2;
                        actor_event_play_channel2_to_1800();
                        attacker->attackMoveIndexPlusOne = 0;
                        attacker->scriptKey = 0xD;
                        attacker->scriptCommand = 0;
                        handled = 1;
                    }
                    break;
                } else if (action == 11) {
                    if (victim->heightAboveGround > 8.0f) {
                        handled = 1;
                    }
                    break;
                } else if (action == 12) {
                    if (victim->heightAboveGround == 0.0f) {
                        attacker->unk2EC = 0x64;
                        attacker->attackMoveIndexPlusOne = 0;
                    }
                    handled = 1;
                    break;
                } else if (action == 13) {
                    u8 out[4];
                    u8 handler;
                    s32 target;

                    handler = moves[moveIndex].handler;
                    if ((gActorEventParameter = moves[moveIndex].sound) != 0) {
                        actor_event_play_channel2_to_1800();
                    }
                    gActorImpactCallbacks[handler](attacker, victim, out);
                    if (victim->hitVoice != 0) {
                        target = victim->hitVoice;
                        if (actor_event_resolve_sound(attacker, &target, 1) != 0) {
                            actor_play_voice_sound_at_volume(target, (Game83300DispatchState *)victim, 0x5DC0);
                        }
                    }
                    hitMask |= 1U << (targetNumber - 1);
                    handled = 1;
                    break;
                }
            }
        }
    }
    if (handled) {
        return hitMask;
    }
    actor_apply_hit(attacker, victim, moves, reactions, moveIndex, targetNumber, damageMask);
    hitMask |= 1U << (targetNumber - 1);
    return hitMask;
}
f32 collision_rotate_offset(f32, f32, f32, f32, f32 *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 math_cos(f32);
f32 math_sin(f32);
void actor_get_size(Actor *, s16 *, s16 *, s16 *);
// gActors biased by -0x80 elements (lastHitActor holds index + 0x80), not a second table
s32 actor_test_attack(Actor *actor, s32 attacker) {
    Actor *other;
    s32 count;
    const ActorMove *moves;
    s32 index;
    s32 i;
    s32 result;
    f32 dz;
    f32 dx;
    f32 x;
    f32 y;
    f32 z;
    f32 range;
    f32 dist;
    f32 limit;
    f32 dy;
    // RULE-EXCEPTION: frame, the ROM frame is 0x180 with named homes from 0x17C down to eyeHeight at 0xBA, most of them
    // never touched. ratio, eye, state, depth, rest and blocked only fill such homes; without them the frame is 0x168
    // (score 1046). The ROM does not show which locals fill them.
    f32 radius;
    f32 ratio;
    Vec3f *eye;
    ActorExtension *state;

    attacker = (attacker & 0x7F) + 1;
    result = 0;
    if (actor->attackMoveTimeLeft < 254.0f) {
        actor->attackMoveTimeLeft -= gActorTimeStep;
    }
    if (actor->attackMoveTimeLeft < 0.0f) {
        actor->attackMoveIndexPlusOne = 0;
        return 0;
    }
    if (gCutsceneState[0] == 1) {
        return 0;
    }
    index = actor->attackMoveIndexPlusOne - 1;
    moves = actor_get_moves(actor);
    if (moves[index].traits & 0x80) {
        y = actor->y_position;
    } else {
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dist holds the reach width, then the
        // height offset and the squared distance below; all are in $fs3 (0x1505C8E8, 0x1505C9E0, 0x1505CD68). A separate
        // local for the width scores 40.
        dist = moves[index].width;
        dist *= actor->xz_scale / 0.125f;
        math_heading_offset((moves[index].length << 8) + actor->facingAngle, dist, 0.0f, &x, &z, &y);
        x += actor->x_position;
        y += actor->y_position;
        z += actor->z_position;
        // RULE-EXCEPTION: in-place update, the ROM stores the converted reach (0x1505C998 swc1 $ft0,0x150($sp)) and reloads
        // it (0x1505C9A8); one expression scores 2140
        range = moves[index].reach;
        range = actor->xz_scale * 4.0f * range;
    }
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dist holds the height offset, converted into
    // the width's $fs3 at 0x1505C9E0; a separate local scores 20.
    dist = moves[index].height;
    y += dist * (actor->y_scale / 0.25f);
    if (actor->noShoveFlags & 0x100) {
        count = 4;
    } else {
        count = 26;
    }
    for (i = 1; i < count; i++) {
        other = &gActors[i - 1];
        if (other->interaction_state == 0 || i == attacker || other->health == 0 || other->immune != 0) {
            continue;
        }
        if (i == actor->owner && !(moves[index].traits & 0x1000)) {
            continue;
        }
        if (moves[index].traits & 0x80) {
            f32 sine;
            f32 cosine;
            f32 forward;
            f32 side;
            f32 length;
            f32 width;
            f32 height;
            s16 offset;
            f32 offsetZ;

            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): from here dist holds the distance
            // compared with limit, in the same $fs3 (0x1505CAA8 here, 0x1505CD68 in the other arm).
            dist = 2.0f;
            limit = 1.0f;
            dx = other->x_position - actor->x_position;
            side = other->z_position - actor->z_position;
            if (other->hitSideOffset != 0 || other->hitForwardOffset != 0) {
                dx += collision_rotate_offset(other->yaw, other->hitForwardOffset, other->hitSideOffset, 1.0f, &offsetZ);
                side += offsetZ;
            }
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): forward holds the angle, then the
            // rotated distance; both are in $ft5 (0x1505CB1C mul.s, 0x1505CB6C add.s). A separate angle local scores 20.
            forward = (actor->yaw - 90.0f) * 0.017453292f;
            sine = math_cos(-forward);
            cosine = math_sin(-forward);
            forward = dx * sine + side * cosine;
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): side holds the Z difference, then the
            // rotated side distance; both are in $fs1 (0x1505CAB8 sub.s, 0x1505CB88 add.s). dz or a separate local for the
            // Z difference scores 5294.
            side = -dx * cosine + side * sine;
            // RULE-EXCEPTION: in-place update, length and width are each converted and scaled in one register (length: 0x1505CB80
            // cvt.s.w $fa1, 0x1505CBC8 mul.s $fa1,$fa1,$fa0); one expression each scores 2305
            length = moves[index].length * 5;
            width = moves[index].width * 5;
            offset = (s8)moves[index].reach * 5;
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dy holds the scaled offset, then the
            // height difference; both are in $fv1 (0x1505CBC0 mul.s, 0x1505CBE0 sub.s). A separate local scores 7139.
            dy = offset * actor->xz_scale;
            length *= actor->xz_scale;
            width *= actor->xz_scale;
            // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): dx holds the X difference, then the
            // rotated distance less the offset; both are in $fs0 (0x1505CAB0 sub.s, 0x1505CBD8 sub.s). A separate X difference
            // local scores 2509, a separate local for this value 1740.
            dx = forward - dy;
            dy = y - (other->y_position + other->hitCenterY);
            length += other->hitRadius;
            width += other->hitRadius;
            // RULE-EXCEPTION: in-place update, 0x1505CBE8 cvt.s.w $fa0 and 0x1505CBF0 add.s $fa0,$fa0,$ft1 share the register;
            // one expression scores 545
            height = other->hitHalfHeight;
            height += 25.0f;
            if (-height < dy && dy < height && -length < dx && dx < length && -width < side && side < width) {
                dist = 0.0f;
            }
        } else {
            f32 height;
            f32 depth;
            f32 factor;
            f32 rest;
            f32 offsetZ;

            dx = x - other->x_position;
            dz = z - other->z_position;
            if (other->hitSideOffset != 0 || other->hitForwardOffset != 0) {
                dx -= collision_rotate_offset(other->yaw, other->hitForwardOffset, other->hitSideOffset, 1.0f, &offsetZ);
                dz -= offsetZ;
            }
            dy = y - (other->y_position + other->hitCenterY);
            radius = other->hitRadius;
            height = other->hitHalfHeight;
            if (height != 0.0f) {
                f32 k;
                f32 sum;

                depth = range + height;
                k = height / depth;
                sum = radius + range;
                limit = sum * sum;
                ratio = radius / height;
                rest = 1.0f - k;
                factor = ratio * k + rest;
                dy *= factor;
                dist = dx * dx + dy * dy + dz * dz;
            } else {
                continue;
            }
        }
        if (dist < limit) {
            if ((moves[index].traits & 0x2000) && i != actor->carrierActor) {
                Vec3f from;
                Vec3f hit;
                Vec3f dir;
                s32 blocked;
                f32 t;
                f32 targetX;
                f32 targetY;
                f32 targetZ;
                s16 eyeHeight;

                eye = (Vec3f *)actor->attachedEffects;
                if (eye != NULL) {
                    from = *eye;
                } else {
                    actor_get_size(actor, &eyeHeight, NULL, NULL);
                    from.x = actor->x_position;
                    from.y = actor->y_position + (eyeHeight >> 1);
                    from.z = actor->z_position;
                }
                targetX = other->x_position;
                state = other->extension;
                targetY = (state != NULL ? state->height * 0.5f : 20.0f) + other->y_position;
                targetZ = other->z_position;
                dir.x = targetX - from.x;
                dir.y = targetY - from.y;
                dir.z = targetZ - from.z;
                blocked = collision_cast_ray(from.x, from.y, from.z, dir.x, dir.y, dir.z, NULL, NULL, &hit.x, &hit.y,
                                        &hit.z, &t, NULL, NULL, 0.0f);
                if (blocked != 0 && t < vector_length(&dir)) {
                    continue;
                }
            }
            // RULE-EXCEPTION: uninitialised read, x and z are not set when traits & 0x80 (0x1505C8D0 branches past
            // math_heading_offset). With 0x2000 clear, the taken beqzl at 0x1505CD84 loads x from 0x15C($sp) in its
            // delay slot and jumps over the other x load at 0x1505CEE4. Both paths load z from 0x154($sp) at
            // 0x1505CEF8. On barn crate hits with traits 0x81, these slots still held words saved by
            // actor_keep_in_zone_set before the attack. Initialising them to 0.0f scores 2160.
            gActorHitPositionX = x;
            gActorHitPositionY = y;
            gActorHitPositionZ = z;
            result = actor_receive_attack(actor, other, moves, index, i, result, 0xF);
            index = actor->attackMoveIndexPlusOne - 1;
        }
    }
    if (result != 0) {
        if (gActorsByLastHitIndex[actor->lastHitActor].interaction_state == 1) {
            if (actor->hitPlayerScriptKey != 0) {
                actor->scriptKey = actor->hitPlayerScriptKey;
                actor->scriptCommand = 0;
            }
        }
        if (!(moves[index].traits & 4)) {
            actor->scriptTimer = 0;
        }
        if (!(moves[index].traits & 0x800)) {
            actor->attackMoveIndexPlusOne = 0;
        }
    }
    return result;
}

s32 actor_take_hit(Actor *actor, s32 attackFlags, u16 angle, s32 ownerIndex) {
    s32 index;
    s32 result;
    s32 mask;
    const ActorMove *moves;

    moves = gDefaultMoves;
    if (gCutsceneState[0] == 1) {
        return 0;
    }
    if (attackFlags & 0x20000) {
        if (actor->immune) {
            return 0;
        }
    }
    if (attackFlags & 0x40000) {
        if (actor->stunned) {
            return 0;
        }
    }
    if (!(attackFlags & 0x100000)) {
        if (!actor->health) {
            return 0;
        }
    }
    if (ownerIndex == -1) {
        gAreaAttackOwner = 0;
    } else {
        gAreaAttackOwner = ownerIndex + 1;
    }
    gAreaAttackMoveAngle = angle;
    gAreaAttackFacingAngle = angle;
    if (attackFlags & 0x10000) {
        moves = actor_get_moves(gActorCurrent);
    }
    index = actor - gActors;
    mask = 1 << index;
    result = mask;
    if (attackFlags & 0x80000) {
        result = actor_receive_attack(&gAreaAttackActor, actor, moves, attackFlags & 0xFF, index + 1, 0, 7);
    } else {
        actor_apply_hit(&gAreaAttackActor, actor, moves, moves, attackFlags & 0xFF, index + 1, 7);
    }
    return result;
}
void actor_reset(Actor *);
s32 actor_test_attack(Actor *, s32);

void area_attack_apply(f32 x, f32 y, f32 z, s32 attackFlags, s32 ownerIndex, u16 moveAngle, s32 carrier, s32 rayOrigin) {
    Actor *attackActor = &gAreaAttackActor;
    s32 savedActorIndex;

    savedActorIndex = gDebugActorIndex;
    actor_reset(attackActor);
    gAreaAttackX = x;
    gAreaAttackY = y;
    gAreaAttackZ = z;
    gAreaAttackOwner = ownerIndex + 1;
    gAreaAttackCarrier = carrier;
    gAreaAttackMoveAngle = moveAngle;
    gDebugActorIndex = 0x19;
    gAreaAttackRayOrigin = (WorldVector *)rayOrigin;
    gAreaAttackTimeLeft = 100.0f;
    gAreaAttackMoveIndexPlusOne = (attackFlags & 0xFF) + 1;
    gAreaAttackXZScale = 0.5f;
    gAreaAttackYScale = 0.5f;
    actor_test_attack(attackActor, 0x19);
    gDebugActorIndex = savedActorIndex;
}
u32 actor_find_action_by_kind(s32, Actor *);
void actor_start_action_phase(s32, void *);

void actor_start_death_action(Actor *actor, u8 reactionIndex) {
    const ActorMove *reaction;

    reaction = &gHitReactionMoves[reactionIndex];
    actor->y_velocity = reaction->lift;
    actor->xz_velocity = reaction->forward;
    actor->gravity = reaction->gravity;
    actor->stunned = 0xFE;
    actor->actionPhase = 0;
    actor->actionIndex = actor_find_action_by_kind((actor->deathActionKind & 0x7F), actor);
    actor->deathActionKind = 0xFF;
    actor_start_action_phase(gDebugActorIndex, actor);
}
f32 math_cos(f32);                             /* extern */
f32 math_sin(f32);                             /* extern */

f32 collision_rotate_offset(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4) {
    f32 sine;
    f32 cosine;
    f32 angle;

    if (arg3 != 1.0f) {
        arg1 *= arg3;
        arg2 *= arg3;
    }
    angle = (arg0 - 90.0f) * 0.017453292f;
    sine = math_cos(angle);
    cosine = math_sin(angle);
    *arg4 = (-arg1 * cosine) + (arg2 * sine);
    return (arg1 * sine) + (arg2 * cosine);
}

void actor_push_out_of_actor(Actor *actor, Actor *other, f32 dx, f32 dy, f32 dz, f32 distanceSquared,
                             f32 combinedRadius, s32 otherIndex) {
    f32 scale;
    f32 dist;
    f32 inv;
    u8 actorRank;
    u8 otherRank;

    scale = 0.4f;
    actorRank = 0;
    otherRank = 0;
    if (distanceSquared < 1.0f) {
        distanceSquared = 1.2f;
    }
    if ((dx == 0.0f) && (dz == 0.0f)) {
        dx = 1.0f;
    }
    gActorTouchMask |= 1 << otherIndex;
    if (other->noShoveFlags & 0x10) {
        gPushActorIndex = otherIndex;
        scale = 0.8f;
        if ((other->id == 0x61) && (actor->interaction_state == 1)) {
            return;
        }
    }
    if (actor->noShoveFlags & 1) {
        actorRank = 1;
    }
    if (actor->noShoveFlags & 0x200) {
        actorRank |= 2;
    }
    if (other->noShoveFlags & 1) {
        otherRank = 1;
    }
    if (other->noShoveFlags & 0x200) {
        otherRank |= 2;
    }
    if (otherRank < actorRank) {
        return;
    }
    if ((other->noShoveFlags & 0x400) && (other->heightAboveGround == 0.0f)) {
        gCarryCandidateCode = otherIndex + 0x64;
    }
    dist = sqrtf(distanceSquared);
    inv = 1.0f / dist;
    dx *= inv;
    dy *= inv;
    dz *= inv;
    combinedRadius -= dist;
    combinedRadius *= scale;
    actor->x_position += combinedRadius * dx;
    actor->z_position += combinedRadius * dz;
    actor->y_position += combinedRadius * dy;
}
void actor_collide_with_volume(Actor *arg0, Actor *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7, f32 arg8, f32 arg9, f32 arg10, f32 arg11, f32 arg12) {
    f32 offset;
    f32 scale;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 range;

    offset = collision_rotate_offset(arg1->yaw, arg11, arg12, arg1->xz_scale, &arg12);
    arg8 *= arg1->xz_scale;
    scale = arg1->y_scale;
    arg9 *= scale;
    dx = arg2 - (arg1->x_position + offset);
    dz = arg4 - (arg1->z_position + arg12);
    dy = arg3 - (arg1->y_position + (arg10 * scale));
    dy *= (arg5 + (arg8 / arg9)) * 0.5f;
    dist = (dx * dx) + (dy * dy) + (dz * dz);
    range = arg6 + arg8;
    if (dist < (range * range)) {
        actor_push_out_of_actor(arg0, arg1, dx, dy, dz, dist, range, arg7);
    }
}
void actor_push_out_of_actor(Actor *, Actor *, f32, f32, f32, f32, f32, s32);
void actor_collide_with_volume(Actor *, Actor *, f32, f32, f32, f32, f32, s32,
                   f32, f32, f32, f32, f32);

void actor_collide_with_actors(u8 *arg0, s32 arg1) {
    f32 dx, dz;
    f32 radius;
    f32 scale;
    f32 x, y, z;
    f32 distance;
    f32 otherRadius;
    f32 combinedRadius;
    f32 dy;
    Actor *other;
    s32 flags;
    s32 otherFlags;
    s32 index;
    s32 count;
    ActorExtension *initialDetail;
    u8 *detail;
    Actor *self;

    self = (Actor *)arg0;
    gActorTouchMask = 0;
    gPushActorIndex = 0;
    gCarryCandidateCode = 0;
    count = 25;
    if (self->interaction_state == 1) {
        initialDetail = *(ActorExtension **)((u8 *)&gFirstActorExtension + arg1 * 0x32C);
        if (initialDetail->transport != 0 || initialDetail->jumpOnActor != 0) {
            return;
        }
    }
    if (self->carrierActor >= 100 || self->collisionRadius == 0 || self->parentIndexPlusOne != 0) {
        return;
    }
    flags = self->noShoveFlags;
    if ((flags & 0x01000000) || (flags & 0x4000)) {
        return;
    }
    radius = (f32)self->collisionRadius;
    scale = self->collisionRadiusOverHeight;
    x = self->x_position;
    y = self->y_position + self->collisionCenterY;
    z = self->z_position;
    if (flags & 0x02000000) {
        count = 1;
    }
    index = 0;
    if (count <= 0) {
        return;
    }
    other = gActors;
    do {
        if (other->interaction_state != 0 && other->collisionRadius >= 2) {
            otherFlags = other->noShoveFlags;
            if ((!(otherFlags & 0x02000000) || self->playerIndex != 0xFF) && !(otherFlags & 0x01000000) &&
                index != arg1 && arg1 + 1 != other->parentIndexPlusOne && other->carrierActor < 100 && other->visibleFlags != 0) {
                otherRadius = (f32)other->collisionRadius;
                combinedRadius = radius + otherRadius;
                dx = x - other->x_position;
                dz = z - other->z_position;
                dy = y - (other->y_position + other->collisionCenterY);
                dy *= (scale + other->collisionRadiusOverHeight) * 0.5f;
                if (gMultiplayer != 0 && dx * dx + dy * dy + dz * dz < 30000.0f &&
                    self->interaction_state == 1 && other->interaction_state == 1 && self->team != other->team) {
                    detail = (u8 *)self->extension;
                    if (detail[0x78] == 0 && other->extension->currentAction != 0) {
                        detail[0x4A] = 0x14;
                    }
                }
                distance = dx * dx + dy * dy + dz * dz;
                if (distance < combinedRadius * combinedRadius) {
                    actor_push_out_of_actor(self, other, dx, dy, dz, distance, combinedRadius, index);
                }
                if (other->id == 0x34) {
                    if (other->scriptState == 2) {
                        actor_collide_with_volume(self, other, x, y, z, scale, radius, index,
                                       120.0f, 250.0f, 120.0f, -130.0f, 0.0f);
                    } else {
                        actor_collide_with_volume(self, other, x, y, z, scale, radius, index,
                                       130.0f, 140.0f, 250.0f, -50.0f, 0.0f);
                    }
                }
            }
        }
        index++;
        other++;
    } while (index != count);
}

f32 actor_get_offset_to_actor(Actor *, u8, s16 *, f32 *, f32 *, s32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *,
                   f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);

s32 actor_find_target_in_front(Actor *self, u16 *angleOut, u8 pitch, u8 excluded, u8 range) {
    u8 index;
    u8 priority;
    u16 angle;
    Actor *other;
    f32 bestDistance;
    u8 result;

    bestDistance = 10000000.0f;
    priority = 0;
    result = 0xFF;
    if (excluded == 0xFE) {
        bestDistance = 40000.0f;
    }
    for (index = 0; index < 25; index++) {
        other = gActors + index;
        if (other->interaction_state != 0 && other->health != 0 &&
            index != (u8)(self - gActors) &&
            (other->noShoveFlags & 0x40) && index != excluded && other->visibleFlags != 0) {
            f32 horizontalSquared;
            f32 vertical;
            f32 distance;

            // RULE-EXCEPTION: value-neutral cast, angle is read with lhu (0x1505DC24); s16 angle scores 600 and actor_get_offset_to_actor takes s16 *
            distance = actor_get_offset_to_actor(self, index, (s16 *)&angle, &horizontalSquared, &vertical, 0);
            if (distance < bestDistance || (other->stunned == 0 && priority != 0)) {
                if ((u8)(((s32)(angle - self->facingAngle) >> 8) + range) < range * 2) {
                    if ((u8)(((math_heading(sqrtf(horizontalSquared), -vertical, 0) >> 8) & 0xFF) - pitch + 0x10) < 0x20) {
                        s32 hit;
                        s16 vertices[9];
                        f32 hitX;
                        f32 hitY;
                        f32 hitZ;
                        f32 hitDistance;

                        if (collision_cast_ray(self->x_position, self->y_position + 80.0f, self->z_position, other->x_position - self->x_position,
                                          other->y_position - self->y_position, other->z_position - self->z_position, &hit, vertices,
                                          &hitX, &hitY, &hitZ, &hitDistance, 0, 0, 0.0f) == 0 ||
                            // RULE-EXCEPTION: in-place update, the squared hit distance is stored back to its home (0x1505DD2C swc1 $f0,0xAC($sp)); a plain product scores 675
                            !((hitDistance *= hitDistance) < distance)) {
                            priority = other->stunned;
                            result = index;
                            bestDistance = distance;
                            *angleOut = angle;
                        }
                    }
                }
            }
        }
    }
    return result;
}

f32 actor_get_offset_to_actor(Actor *, u8, s16 *, f32 *, f32 *, s32);

s8 actor_find_player_ahead(Actor *arg0, s32 arg1, u16 arg2, f32 arg3) {
    s16 i;
    s16 angle;
    f32 horizontal;
    f32 vertical;
    f32 range;

    for (i = 0; i <= gViewLastIndex; i = (u8)(i + 1)) {
        if (gActors[i].interaction_state == 0) {
            continue;
        }
        range = arg0->xz_velocity * arg3 * 0.5f;
        if (actor_get_offset_to_actor(arg0, i, &angle, &horizontal, &vertical, 0) < range * range
            && ((arg0->moveAngle - (u16)angle + arg2 / 2) & 0xFFFF) < arg2) {
            return i;
        }
    }
    return -1;
}

/* Call context: math_heading: unique active project prototype */

f32 actor_get_offset_to_actor(Actor *arg0, u8 arg1, s16 *arg2, f32 *arg3, f32 *arg4, s32 arg5) {
    Actor *target;
    f32 x;
    f32 y;
    f32 z;

    target = &gActors[arg1];
    x = target->x_position - arg0->x_position;
    y = arg0->y_position - target->y_position;
    z = arg0->z_position - target->z_position;
    *arg4 = y;
    *arg2 = math_heading(x, z, 0);
    x *= x;
    y *= y;
    z *= z;
    *arg3 = x + z;
    return x + y + z;
}

void bzero(void *, s32);

void actor_reset_animation(Actor *actor) {
    s32 modelId;
    AnimationPlayback *animation;
    u16 *jointCount;

    animation = actor->animation;
    actor->animationId.uh = 0xFFFF;
    if (animation != 0) {
        modelId = actor->id;
        animation->frameRom = 0;
        bzero(&animation->rootXBaseByte, 0x3A0);
        jointCount = &gModelJointCounts[modelId];
        animation->slotCountPlusOne = *jointCount + 1;
        animation->previousSlotCountPlusOne = *jointCount + 1;
        animation->frameData = 0;
        animation->previousFrameData = 0;
    }
}
/* Call context: bcopy: unique active project prototype */
void bcopy(void *, void *, s32);

void animation_save_for_blend(AnimationPlayback *playback) {
    playback->previousAnimationId = playback->animationId;
    playback->previousAnimationTime = playback->animationTime;
    playback->previousAnimationSpeed = playback->animationSpeed;
    playback->previousLoopStart = playback->loopStart;
    playback->previousDuration = playback->duration;
    playback->previousNextFrameOffset = playback->nextFrameOffset;
    playback->previousFrameRom = playback->frameRom;
    bcopy(&playback->rootXBaseByte, &playback->previousRootXBaseByte, 0x1D0);
}
s32 asset_read_directory_slice(u8 *, s32, s32, s32);
s32 asset_read_directory_slice_by_path(u8 *, s32, s32, u32, ...);
void rom_read_direct(s32, s32, s32);
void rom_read(s32, s32, s32, s32);
void actor_update_pose_flags(Actor *);

void animation_start(Actor *actor, AnimationRoute *route, AnimationPlayback *playback, s32 arg3,
                     s32 forceRestart, s32 animationId, s32 animationSet, f32 animationSpeed,
                     f32 blendDuration, f32 animationTime, f32 loopStart, s32 stopAtEnd) {
    s32 index;
    s32 restart;
    s32 descriptor;
    s32 bank;
    s32 descriptorSize;
    s32 descriptorRom;
    s32 *pair;
    s16 oldWeight;
    s32 mask;
    u8 directory[0x2C];

    restart = 0;
    if (forceRestart != 0) {
        restart = 1;
        blendDuration = 0.0f;
    } else if (animationId != (playback->animationId & 0xFFFF7FFF)) {
        restart = 1;
    } else if (actor != NULL &&
               (animationId != actor->animationId.uh || actor->animationId.uh == 0xFFFF || actor->unk103 != 0)) {
        restart = 1;
    }
    if (restart != 0) {
        if (actor != NULL) {
            index = ((s32)actor - (s32)gActors) / 812;
            bank = 2;
            animationSet = actor->animationModel;
        } else {
            bank = 10;
        }
        if (route != NULL) {
            descriptor = route->descriptor;
        } else {
            descriptor = animationId * 2;
        }
        if (actor != NULL) {
            actor->animationId.uh = animationId;
            actor->animation_speed = animationSpeed;
            actor->events = route->events;
            actor->specialCounter = 0;
            actor->unk103 = 0;
            actor->animationTime = 0.0f;
            if (index < gPlayerCountWithBots) {
                Actor *p = &gActors[index];
                p->extension->idleMode = 0;
                p->extension->idleTicks = 0;
                p->extension->idlePlaybackDelay = 0;
            }
        }
        if (playback->frameRom != 0) {
            oldWeight = playback->blendRemaining;
            if (blendDuration >= 1.0f) {
                playback->blendStep = 500 / (s16)blendDuration;
                if (playback->blendRemaining > 0 && animationId == (playback->previousAnimationId & 0xFFFF7FFF)) {
                    playback->blendRemaining = 0x3FF - playback->blendRemaining;
                    oldWeight = 0;
                } else if (oldWeight < 600) {
                    playback->blendRemaining = 0x3FF;
                }
            } else {
                playback->blendRemaining = 0;
            }
            if (oldWeight < 600) {
                playback->previousAnimationId = playback->animationId;
                playback->previousAnimationTime = playback->animationTime;
                playback->previousAnimationSpeed = playback->animationSpeed;
                playback->previousLoopStart = playback->loopStart;
                playback->previousDuration = playback->duration;
                playback->previousNextFrameOffset = playback->nextFrameOffset;
                playback->previousFrameRom = playback->frameRom;
                bcopy(&playback->rootXBaseByte, &playback->previousRootXBaseByte, 0x1D0);
            }
        }
        playback->animationId = animationId;
        if (stopAtEnd != 0) {
            playback->animationId |= 0x8000;
        }
        playback->animationTime = animationTime;
        playback->animationSpeed = animationSpeed;
        playback->loopStart = loopStart;
        if (route != NULL) {
            playback->endCallback = gAnimationEndCallbacks[route->endCallbackIndex];
        } else {
            playback->endCallback = NULL;
        }
        if (actor != NULL && actor->unk_58 != NULL) {
            pair = (s32 *)asset_read_directory_slice(actor->unk_58, (s32)directory, descriptor, 2);
        } else {
            pair = (s32 *)asset_read_directory_slice_by_path(NULL, 2, (s32)directory, 3,
                                                              bank, animationSet, descriptor);
        }
        if (pair != NULL) {
            descriptorSize = pair[1];
            descriptorRom = pair[0];
            playback->frameRom = pair[2];
        }
        {
            s32 size = (descriptorSize + 0xF) & ~0xF;
            if (descriptorSize == 0) {
                actor_reset_animation(actor);
                return;
            }
            if (size < 200) {
                rom_read_direct(descriptorRom, (s32)&playback->rootXBaseByte, size);
            } else {
                rom_read(descriptorRom, (s32)&playback->rootXBaseByte, size, 1);
            }
        }
        playback->duration = (u32)playback->durationByte;
        if (playback->durationByte == 0xFF && actor != NULL) {
            switch (actor->id) {
            case 0x92:
                playback->duration = (u32)gModel92AnimationDurations[actor->animationId.uh - 20];
                break;
            case 0xB7:
            case 0xB8:
            case 0xB9:
                playback->duration = 641.0f;
                break;
            }
        }
        mask = 0x303;
        if (actor != NULL) {
            actor->wallScriptKey = 0;
            actor->motionFlags |= 2;
            actor->motionFlags &= ~1;
            if (actor->stunned == 0) {
                mask = 0x30B;
            }
            actor->movementControl &= ~mask;
            if (actor->movementControl & 0x20) {
                actor->movementControl |= 2;
                actor->movementControl &= ~0x20;
            }
            if (playback->flagsAndRootZWidth & 0x20) {
                actor->animationEndTurn = playback->endTurnByte;
            } else {
                actor->animationEndTurn = 0;
            }
        }
        if (playback->frameStride == 0) {
            playback->frameRom = 1;
        }
    } else {
        if (actor != NULL) {
            actor->animation_speed = animationSpeed;
        }
        playback->animationSpeed = animationSpeed;
        if (stopAtEnd != 0) {
            playback->animationId |= 0x8000;
        } else {
            playback->animationId &= 0xFFFF7FFF;
        }
        if (gCutsceneState[0] == 1 && (playback->animationId & 0x8000)) {
            playback->animationTime = animationTime;
        }
    }
    if (actor != NULL && restart != 0) {
        actor_update_pose_flags(actor);
    }
}

s32 cutscene_controls_actor(void *);

void actor_play_animation(Actor *arg0, u16 arg1, f32 animationSpeed, f32 arg3, f32 animationTime, f32 arg5, s32 arg6) {
    AnimationRoute *record;
    s32 index;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x3C that no instruction touches; without this local animation spills to 0x3C not 0x38 (score 8)
    s32 count;

    index = arg0->id;
    if (gCutsceneActorsOnly != 0) {
        if (gCutsceneUpdateAllActors[0] == 0) {
            return;
        }
        if (cutscene_controls_actor(arg0) != 0) {
            return;
        }
    }
    // RULE-EXCEPTION: reread, the reference reloads id (lbu $v1,0x4($a0) at 0x1505E67C/0x1505E6B4) instead of using index; index here scores 2316
    if (arg0->id != 0xFF && (count = gModelAnimationRouteCounts[arg0->id]) != 0) {
        // RULE-EXCEPTION: redundant test, the reference tests count again (beqz $v0 at 0x1505E6E8); without it scores 570
        if (arg0->animation != NULL && count != 0 && arg1 < count) {
            if (gModelAnimationRoutes[index] == NULL) {
                actor_reset_animation(arg0);
            } else if (arg1 < gModelAnimationRouteCounts[index]) {
                // RULE-EXCEPTION: reuse, record holds the table base and then the entry (addu $a1,$v0,$t7 at 0x1505E748 reuses the base register); a separate base pointer scores 20
                record = gModelAnimationRoutes[index];
                if (record->descriptor != 0x3E7) {
                    record += arg1;
                    if (record->descriptor != 0x3E7) {
                        if (record->descriptor >= 0x7530) {
                            actor_reset_animation(arg0);
                        } else {
                            if (arg0->hasUpdated == 0) {
                                arg3 = 0.0f;
                            }
                            animation_start(arg0, record, arg0->animation, 0, 0, arg1, 0, animationSpeed, arg3, animationTime, arg5, arg6);
                        }
                    }
                }
            }
        }
    }
}
u32 actor_find_action_by_kind(s32 kind, Actor *actor) {
    u32 recordsSize;
    u32 index;
    ActorActionRecord *records;
    ActorActionRecord *record;
    u8 actorId;
    AnimationRoute *routes;

    actorId = actor->id;
    if (actorId == 0xFF) {
        return 0U;
    }
    routes = gModelAnimationRoutes[actorId];
    if (routes == 0) {
        return 0U;
    }
    recordsSize = ((ModelRouteHeader *)routes - 1)->recordsSize;
    if (recordsSize == 0) {
        return 0U;
    }
    recordsSize /= sizeof(ActorActionRecord);
    records = ((ModelRouteHeader *)routes - 1)->records;
    if (records == 0) {
        return 0U;
    }
    index = 0;
    if (recordsSize != 0) {
        record = records;
        do {
            if (kind == record->kind) {
                return index;
            }
            index += 1;
            record += 1;
        } while (index < recordsSize);
    }
    return 0U;
}
void actor_play_sound(s32, Game83300DispatchState *);
void actor_play_voice_sound_at_volume(s32, Game83300DispatchState *, s32);
void view_flash_start(s32, s32, s32, s32, s32, s32);
void actor_event_play_channel1_to_1800(void);

void actor_start_action_phase(s32 actorIndex, void *actorPtr) {
    Actor *actor;
    ActorActionRecord *records;
    f32 rate;
    f32 blend;
    ActorActionRecord **model;
    u16 animation;
    s32 sound;

    actor = actorPtr;
    blend = 6.0f;
    if (actor->id == 0xFF) {
        return;
    }
    animation = actor->actionIndex;
    model = (ActorActionRecord **)gModelAnimationRoutes[actor->id];
    records = model[-2];
    if (records == NULL) {
        return;
    }
    if (actor->actionPhase == 0) {
        actor->actionFramesLeft = records[(s32)animation].actionFrames;
        actor->disable_jump = 0;
        if (actor->extension != NULL) {
            actor->extension->breakStun = 0;
        }
        if (actor->id == 0x5E && actor->carrierActor != 0) {
            blend = 0.0f;
        }
        if (records[(s32)animation].sound != 0) {
            sound = records[(s32)animation].sound;
            if (actor_event_resolve_sound(actor, &sound, 1) != 0) {
                if (sound != 0x33) {
                    actor_play_sound(sound, (Game83300DispatchState *)actor);
                } else {
                    actor_play_voice_sound_at_volume(sound, (Game83300DispatchState *)actor, 0x5DC0);
                }
            }
        }
    }
    actor->movementControl &= 0xFFF3FEB1;
    if (actor->actionPhase < 3) {
        u8 phaseTime;
        u8 kind;
        Game83300ActorState *state;
        s32 next;
        Camera *camera;

        phaseTime = records[animation].phases[actor->actionPhase].timeAndFlags & 0xFE;
        actor->hitActionFlags &= ~1;
        actor->hitActionFlags |= records[animation].phases[actor->actionPhase].timeAndFlags & 1;
        if (actor->playerIndex != 0xFF && actor->actionPhase == 0) {
            state = (struct Game83300ActorState *)actor->extension;
            if (state != NULL) {
                camera = actor->camera;
                if (camera != NULL && state->unk_197 != 0) {
                    view_flash_start(0xFF, 0, 0, 0xB4, 0x14, camera->viewIndex);
                }
            }
        }
        if (actor->playerIndex != 0xFF && actor->health == 0) {
            s32 count;

            count = actor->actionPhase;
            while (records[animation].phases[count].animationId != 0) {
                count++;
            }
            if (count < 2) {
                count = 2;
            }
            if (count == actor->actionPhase + 1) {
                kind = records[animation].kind;
                if (actor->id == 0x9A) {
                    next = 0xE;
                } else if (actor->id == 0x53) {
                    next = 0xA;
                } else if (actor->in_water != 0) {
                    next = 4;
                } else if (((actor->groundMaterial & 0x1F) == 0xE || (actor->groundMaterial & 0x1F) == 0x13) &&
                           gLevel != LEVEL_WMP_TUNNELS) {
                    next = 0xD;
                } else {
                    switch (kind) {
                    case 0x20:
                    case 0x21:
                    case 0x25:
                    case 0x26:
                    case 0x33:
                    case 0x34:
                    case 0x48:
                        next = 0;
                        break;
                    case 0x2D:
                    case 0x2E:
                    case 0x2F:
                        next = 7;
                        break;
                    case 0x2C:
                        next = 8;
                        break;
                    case 0x42:
                        next = 0xC;
                        break;
                    case 0x43:
                        next = 0xB;
                        break;
                    case 0xE:
                    case 0xF:
                        next = 0x10;
                        break;
                    case 0x10:
                        ((struct Game83300ActorState *)actor->extension)->unk_1AC = 1;
                        gActorEventParameter = 0xFF010434;
                        next = 0;
                        actor_event_play_channel2_to_1800();
                        gActorEventParameter = 0xFF070169;
                        actor_event_play_channel1_to_1800();
                        break;
                    default:
                        next = 1;
                        break;
                    }
                }
                player_die(actor, next);
                actor->actionPhase = 3;
                return;
            }
        }
        if (phaseTime == 0xC8) {
            actor->movementControl |= 8;
            actor->hitActionFlags |= 1;
        }
        actor->actionPhaseTime = phaseTime * 100;
        rate = records[animation].phases[actor->actionPhase].speedPercent;
        rate /= 100.0f;
        animation = records[animation].phases[actor->actionPhase].animationId;
        if (animation != 0) {
            actor->actionPhase++;
        }
        if (rate == 0.0f) {
            rate = 1.0f;
        }
    } else {
        actor->actionPhaseTime = 20000;
        rate = 1.0f;
        animation = 0;
    }
    if (animation == 0) {
        actor->movementControl &= ~8;
        actor->stunned = 0;
        actor->hitActionFlags = 0;
        actor->actionFramesLeft = 0;
        if (actor->interaction_state == 1) {
            ((struct Game83300ActorState *)actor->extension)->unk_58 = 0;
            actor->noShoveFlags &= 0xFEFFFDFF;
        }
    } else {
        actor_play_animation(actor, animation, rate, blend, 0.0f, 0.0f, 0);
    }
}
void actor_remove(u8 *, s32);

u8 *actor_find_free(void) {
    s32 i;
    Actor *tmp;

    for (i = 0, tmp = gActors; i < 25 && tmp->interaction_state != 0; i++) {
        tmp++;
    }
    if (i == 25) {
        tmp = gActors;
        for (i = 0; i < 25 && (tmp->interaction_state != 0x27 || tmp->jointMatrices != NULL); i++) {
            tmp++;
        }
        if (i != 25 && tmp->interaction_state != 0) {
            actor_remove((u8 *)tmp, 0);
        }
    }
    if (i == 25) {
        tmp = gActors;
        for (i = 0; i < 25 && tmp->interaction_state != 0x27; i++) {
            tmp++;
        }
        if (i != 25 && tmp->interaction_state != 0) {
            actor_remove((u8 *)tmp, 0);
        }
    }
    if (i == 25 && tmp->interaction_state != 0) {
        actor_remove((u8 *)tmp, 0);
    }
    actor_reset(tmp);
    return (u8 *)tmp;
}

Actor *actor_find_by_interaction_state(s32 arg0, s32 *arg1) {
    Actor *tmp = gActors;
    s32 i = 0;

    while (i < 25 && arg0 != tmp->interaction_state) {
        i++;
        tmp++;
    }
    *arg1 = i;
    return tmp;
}

Actor *actor_find_by_spawn_index(s32 arg0) {
    Actor *tmp = gActors;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (arg0 == tmp->spawnIndex)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}

Actor *actor_find_by_player_index(s32 arg0) {
    Actor *tmp = gActors;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (arg0 == tmp->playerIndex)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}

Actor *actor_find_active_by_id(s32 arg0) {
    Actor *tmp = gActors;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((tmp->interaction_state != 0) && (arg0 == tmp->id)) {
            return tmp;
        }
        tmp++;
    }
    return NULL;
}
void actor_reset_opacity(void *);

void actor_reset(Actor *arg0) {
    s32 *p;
    f32 one;
    f32 initial;

    for (p = (s32 *)arg0; p < (s32 *)(arg0 + 1); p++) {
        *p = 0;
    }
    one = 1.0f;
    initial = -10000.0f;
    arg0->snapUpdates = 2;
    arg0->removeBelowY = -0x2710;
    arg0->xz_scale = one;
    arg0->y_scale = one;
    arg0->waterY = initial;
    arg0->groundY = initial;
    arg0->gravity = 3.3f;
    arg0->unk_1DC = 0xFF;
    arg0->playerIndex = 0xFF;
    arg0->animationId.uh = 0xFFFF;
    arg0->spawnIndex = 0xFF;
    arg0->representationModels = &arg0->id;
    arg0->automaticRepresentationCount = 1;
    arg0->representationCount = 1;
    arg0->id = 0xFF;
    arg0->bounceFactor = 0x32;
    arg0->timeScale = one;
    arg0->blinkTimer = (random_u32() % 50U) + 0x32;
    actor_reset_opacity(arg0);
    arg0->ambientColor[0] = 0xFF;
    arg0->ambientColor[1] = 0xFF;
    arg0->ambientColor[2] = 0xFF;
    arg0->groundVertices[0][0] = 0;
    arg0->groundVertices[0][1] = 0;
    arg0->groundVertices[0][2] = 0;
    arg0->groundVertices[1][0] = 0;
    arg0->groundVertices[1][1] = 0;
    arg0->groundVertices[1][2] = 0xA;
    arg0->groundVertices[2][0] = 0xA;
    arg0->groundVertices[2][1] = 0;
    arg0->groundVertices[2][2] = 0;
}

void player_leave_water(void *);
void player_update_context_action(Actor *, s32, s32, f32, s32);
void actor_clear_passenger_and_set_script(s32, s32);
void actor_fade(Actor *, u8, u8, u8, u8);
void animation_end_play_38(void);
void sound_stop_actor_channel2(s32);
void player_create_animation_e9_model(void *, u8, s32);
s32 sound_callback_follow_actor_animation_runtime(void *, s32, s32 *, u8 *, s32, s32 *, u16 *);

void player_choose_animation(Actor *actor, OSContPad *input) {
    s32 anim;
    s32 sound;
    f32 rate;
    f32 blend;
    f32 speed;
    s32 model;
    u8 sp77;
    f32 height;
    s32 stick;
    s32 buttons;
    f32 prevSpeed;
    s32 kind;
    s32 linked;
    u8 started;
    u8 mode;

    sp77 = actor->extension->jumpStage;
    sound = 0;
    rate = 1.0f;
    speed = 0.0f;
    if (actor->stunned != 0 || actor->health == 0) {
        actor->target_speed = 0.0f;
        return;
    }
    if (((struct Game83300ActorState *)actor->extension)->unk_46 > 0 || actor->extension->overEdge >= 100 ||
         actor->extension->liftMode != 0) {
        return;
    }
    height = actor->heightAboveGround;
    if (actor->extension->transport == 2) {
        height = actor->heightAboveGround - 150.0f;
    } else if (((struct Game83300ActorState *)actor->extension)->unk_4F == 2) {
        height = 0.0f;
    } else if (actor->y_velocity > 0.0f) {
        height += 50.0f;
    }
    if (actor->unk_110 != 0) {
        buttons = input->button & ~Z_TRIG;
    } else {
        buttons = input->button;
    }
    if (actor->in_water != 0 && ((struct Game83300ActorState *)actor->extension)->unk_95 == 0 && actor->animationId.uh != 0x262) {
        if (actor->in_water == 1) {
            speed = 2.0f;
            anim = 0;
            if ((gActorButtonsPressed & 0x8000) && (gLevel != LEVEL_W1_TRAINING || ((struct Game83300ActorState *)actor->extension)->unk_8 <= 0) &&
                actor->waterY - 60.0f - 30.0f < actor->y_position) {
                player_leave_water(actor);
                actor->extension->jumpStage = 0;
                if (((struct Game83300ActorState *)actor->extension)->unk_7B != 7 && ((struct Game83300ActorState *)actor->extension)->unk_7B != 8) {
                    actor->extension->jumpStage = 1;
                }
                actor->moveAngle = actor->facingAngle = actor->targetAngle = actor->extension->wantedHeading;
                if (((struct Game83300ActorState *)actor->extension)->unk_68 != 0 && ((actor->moveAngle - ((struct Game83300ActorState *)actor->extension)->unk_68 + 0x4000) & 0x8000)) {
                    actor->xz_velocity = 0.0f;
                    actor->disable_run = 0xFF;
                }
                actor->coastUpdates = 0xC;
                actor->y_velocity = 46.0f;
                actor->gravity = 3.3f;
                actor->counter3 = 2;
                actor->counter5 = 0;
                anim = 0x32;
                speed = 0.0f;
            }
            actor->target_speed = 0.0f;
            if ((gActorButtonsPressed & B_BUTTON) && !(input->button & R_TRIG) && ((struct Game83300ActorState *)actor->extension)->unk_22 < 105) {
                ((struct Game83300ActorState *)actor->extension)->unk_22 = 15;
            }
            if (((actor->xz_velocity > 2.0f && ((struct Game83300ActorState *)actor->extension)->unk_21 != 0) ||
                 (((struct Game83300ActorState *)actor->extension)->unk_21 == 0 &&
                  (((struct Game83300ActorState *)actor->extension)->unk_22 > 0 || (!(input->button & R_TRIG) && (input->button & B_BUTTON))))) &&
                anim != 0x32) {
                speed = 9.0f;
                actor->counter5 = 0;
                if (actor->waterY - 60.0f < actor->y_position) {
                    rate = 1.2f;
                    anim = 0x22;
                    actor->target_speed = 15.0f;
                } else {
                    rate = 1.2f;
                    anim = 0xCE;
                    actor->target_speed = 23.0f;
                }
            }
        }
        // RULE-EXCEPTION: uninitialised read, the ROM loads anim from 0x8C($sp) at 0x1505F61C with no store on the
        // path where in_water is neither 0 nor 1. Setting anim = 0 before the in_water test adds a store (score 2880).
        if (anim == 0) {
            speed = 10.0f;
            rate = 1.2f;
            anim = 0xD1;
            if (actor->waterY - actor->y_position < 70.0f) {
                anim = 0xCC;
                rate = 0.9f;
            }
            actor->target_speed -= 0.2f;
            if (actor->target_speed < 0.0f) {
                actor->target_speed = 0.0f;
            }
        }
        if (actor->in_water != 0 && actor->carriedActor != 0) {
            speed = 7.0f;
            anim = 0xCB;
        }
        if (actor->extension->actionStage != 0 || (actor->extension->currentAction != 0 && actor->extension->currentAction != 0x27)) {
            player_update_context_action(actor, 0, 0, height, 1);
        }
        if (anim != 0) {
            actor_play_animation(actor, anim, rate, speed, 0.0f, 0.0f, 0);
        }
        return;
    }
    if (actor->unk137 == 1) {
        anim = 0;
        if (((struct Game83300ActorState *)actor->extension)->unk_53 == 0) {
            stick = input->stick_y;
            if (stick > 50) {
                rate = 2.2f;
                ((struct Game83300ActorState *)actor->extension)->unk_54 = 0xC;
                anim = 0xEA;
                actor->unk137 = 0;
                actor->disable_run = 0x10;
                actor->counter3 = 1;
                actor->gravity = 5.0f;
                actor->y_velocity = 48.0f;
            } else if (stick < -50) {
                anim = 0x38;
                actor->unk137 = 0;
                actor->gravity = 3.5f;
            }
        }
        if ((gActorButtonsPressed & 0x8000) || actor->extension->computerControlled != 0) {
            actor->unk137 = 2;
            anim = 0x40;
            rate = 3.0f;
        }
        if (anim != 0) {
            actor_play_animation(actor, anim, rate, 4.0f, 0.0f, 0.0f, 0);
            return;
        }
    }
    kind = 0;
    linked = 0;
    anim = 0;
    if (actor->parentIndexPlusOne != 0) {
        model = gActors[actor->parentIndexPlusOne - 1].id;
        if ((model == 0x28 && gLevel != LEVEL_W2_WARBOSS) || model == 0x8A || model == 0x23) {
            kind = model + 1;
            linked = 1;
        }
    }
    if (kind != 0 || height <= 0.0f || actor->extension->jumpGraceUpdates != 0) {
        actor->unk137 = 0;
        started = 0;
        blend = 0.0f;
        if ((gActorButtonsPressed & 0x8000) && actor->extension->actionStage != 1 && actor->extension->actionStage != 3 &&
            (kind != 0 || (actor->carriedActor < 100 && actor->disable_jump == 0 && actor->disable_run != 0xFF))) {
            started = 1;
            blend = 15.0f;
            actor->movementAnimationFlags &= 0xFE;
            if (linked != 0) {
                actor_fade(actor, 1, 0xFF, 0, 0);
            }
            if (((struct Game83300ActorState *)actor->extension)->unk_17 != 0) {
                blend = 0.0f;
                anim = 0x279;
                rate = 1.25f;
                actor->animationId.uh = 0;
                actor->disable_jump = 10;
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
            } else if (((struct Game83300ActorState *)actor->extension)->unk_8 != 0) {
                actor->counter5 = 0xFF;
                actor->disable_run = 0xFF;
                started = 0;
                actor_play_animation(actor, 0x43, 1.3f, 2.0f, 0.0f, 0.0f, 0);
            } else {
                if (((struct Game83300ActorState *)actor->extension)->unk_1A != 0) {
                    anim = 0x32;
                    blend = 0.0f;
                    actor->disable_run = 0xFF;
                    actor->counter3 = 1;
                    actor->y_velocity = 47.0f;
                    actor->gravity = 6.0f;
                } else if (!(buttons & Z_TRIG) || ((struct Game83300ActorState *)actor->extension)->unk_7B == 7 || ((struct Game83300ActorState *)actor->extension)->unk_7B == 8) {
                    if (actor->disable_run != 0) {
                        actor->disable_run = 0;
                        actor->facingAngle = actor->moveAngle = actor->extension->wantedHeading;
                    }
                    anim = 0x32;
                    if (actor->xz_velocity < 9.0f) {
                        blend = 0.0f;
                        actor->extension->jumpStage = 1;
                    } else {
                        rate = 0.8f;
                        actor->extension->jumpStage = 2;
                        anim = 0x37;
                        if (actor->extension->currentAction == 0x21) {
                            anim = 0x19E;
                            rate = 1.4f;
                        }
                    }
                    if (((struct Game83300ActorState *)actor->extension)->unk_7B == 7 || ((struct Game83300ActorState *)actor->extension)->unk_7B == 8) {
                        actor->extension->jumpStage = 0;
                    }
                    if (actor->extension->transport == 1) {
                        actor->y_velocity = 40.0f;
                    } else {
                        actor->y_velocity = 59.0f;
                    }
                    if (actor->extension->transport == 2) {
                        actor->y_velocity = 80.0f;
                        sound = 0x7E2;
                    }
                    actor->gravity = 4.0f;
                    if ((actor->groundMaterial & 0x1F) == 0xC) {
                        actor->y_velocity *= 0.7f;
                    }
                    if ((actor->groundMaterial & 0x1F) == 0x13) {
                        anim = 0x32;
                        actor->y_velocity *= 0.55f;
                    }
                    if (gSlideClass != 0) {
                        mode = started ? 0x82 : 2;
                        actor->counter3 = mode;
                    } else {
                        actor->counter3 = 2;
                    }
                } else {
                    // RULE-EXCEPTION: self-restore, the ROM loads xz_velocity at 0x1505FC38 and stores it back at 0x1505FC84 (without it
                    // score 490).
                    prevSpeed = actor->xz_velocity;
                    if (gSlideClass == 0) {
                        actor->counter3 = 1;
                    } else {
                        actor->counter3 = 0x81;
                    }
                    blend = 0.0f;
                    rate = 1.08f;
                    actor->disable_run = 0x17;
                    actor->counter5 = 0x64;
                    anim = 0xEB;
                    if (gSlideClass != 0) {
                        actor->xz_velocity = prevSpeed;
                        actor->y_velocity *= 1.4f;
                        actor->gravity = 3.8f;
                    }
                }
            }
        }
        if (started) {
            if (sound != 0 && actor_event_resolve_sound(actor, &sound, 1) != 0) {
                actor_play_sound(sound, (Game83300DispatchState *)actor);
            }
            sp77 = 0;
            if (kind != 0) {
                actor->xz_velocity = 20.0f;
                if (kind == 0x29) {
                    actor_clear_passenger_and_set_script(actor->parentIndexPlusOne - 1, 0xE);
                } else if (kind == 0x8B) {
                    actor_clear_passenger_and_set_script(actor->parentIndexPlusOne - 1, 5);
                    actor->xz_velocity = 30.0f;
                    if (gMultiplayer != 0) {
                        actor->facingAngle = 0x3000;
                        if (actor->z_position > 0.0f) {
                            actor->facingAngle = 0xB000;
                        }
                    }
                } else if (kind == 0x24) {
                    actor_clear_passenger_and_set_script(actor->parentIndexPlusOne - 1, 0xE);
                    actor->xz_velocity = 27.0f;
                }
                ((struct Game83300ActorState *)actor->extension)->unk_30 = 0;
                actor->immune = 0x14;
                actor->moveAngle = actor->facingAngle + 0x1200;
                actor->parentIndexPlusOne = 0;
                actor->disable_run = 0xFF;
                actor->y_velocity = 30.0f;
                actor->extension->jumpStage = 0;
            }
            sound = 0;
            actor->extension->jumpGraceUpdates = 0;
            if (actor->extension->transport != 0) {
                actor->unkA9 = 5;
            }
            if (anim != 0xEB && anim != 0x279) {
                actor->counter5 = 0;
                actor->heightAboveGround = 80.0f;
            }
            if (actor->extension->transport != 2) {
                actor_play_animation(actor, anim, rate, 2.0f, blend, 0.0f, 0);
            }
            height = 25.0f;
            actor->pitch = 0.0f;
            actor->unk_110 = 0;
            actor->movementAnimationFlags &= 0x53;
        }
        anim = 0;
    }
    player_update_context_action(actor, buttons, gActorButtonsPressed, height, 0);
    {
        Game83300ActorState *state;
        u8 count;

        speed = 2.0f;
        if ((((struct Game83300ActorState *)actor->extension)->climbRopeId != 0 ||
             ((struct Game83300ActorState *)actor->extension)->unk_95 != 0) &&
            actor->disable_jump == 0 && (gActorButtonsPressed & 0x8000)) {
            actor->moveAngle = actor->facingAngle = actor->extension->wantedHeading;
            actor->extension->jumpStage = 1;
            actor->counter2 = 10;
            actor->counter5 = 0;
            actor->movementAnimationFlags |= 8;
            actor->disable_run = 0;
            actor->movementAnimationFlags &= 0xDE;
            anim = 0x37;
            rate = 1.3f;
            if (actor->in_water == 0) {
                actor->y_velocity = 40.0f;
                actor->gravity = 3.2f;
            }
            actor->xz_velocity = actor->stickSpeed * 0.6f + 15.0f;
            if (actor->stickSpeed < 4.0f) {
                actor->moveAngle = actor->facingAngle = actor->moveAngle + 0x8000;
            }
            ((struct Game83300ActorState *)actor->extension)->unk_95 = 0;
            ((struct Game83300ActorState *)actor->extension)->unk_97 = 0;
            if (((struct Game83300ActorState *)actor->extension)->climbRopeId != 0) {
                rope_rider_release(actor);
            }
            ((struct Game83300ActorState *)actor->extension)->unk_54 = 0;
        } else if ((gActorButtonsPressed & 0x8000) && actor->extension->transport == 0 && actor->animationId.uh != 0x3B &&
                   actor->animationId.uh != 0x3C && actor->unk137 == 0 && actor->carriedActor == 0 &&
                   ((struct Game83300ActorState *)actor->extension)->unk_95 == 0 && actor->extension->jumpStage == 0 && height > 55.0f &&
                   actor->waterY != -10000.0f && actor->waterY - actor->groundY > 100.0f) {
            actor->gravity = 6.0f;
            actor->counter3 = 1;
            actor->disable_run = 0x78;
            actor->unk137 = 0;
            anim = 0x3B;
            actor->fallStartY = actor->y_position;
        }
        if (gMultiplayer == 0 && sp77 != 0 && actor->in_water == 0 && actor->carriedActor < 101 && actor->id != 0x96) {
            state = (struct Game83300ActorState *)actor->extension;
            // RULE-EXCEPTION: copy, the ROM keeps a second copy of unk_31 (or $v0,$a0,$zero at 0x1506016C); reading the
            // member directly drops it (score 280).
            count = state->unk_31;
            if (count != 0 && state->unk_4E == 0) {
                if (state->unk_31 < 3) {
                    if ((gActorButtonsPressed & 0x8000) && actor->heightAboveGround > 1.0f) {
                        actor->xz_velocity *= 0.3f;
                        state->unk_31 = 3;
                        speed = 6.0f;
                        anim = 0xE9;
                        actor->y_velocity = 0.0f;
                        actor->counter3 = 1;
                        actor->fallStartY = actor->y_position;
                        actor->gravity = 1.0f;
                        if (actor->animationId.uh != 0xE9) {
                            sound_stop_actor_channel2((s32)actor);
                            sound_start_dynamic(0x61E, actor->x_position, actor->y_position, actor->z_position,
                                0x7FFF, 500, 200, sound_callback_follow_actor_animation_runtime,
                                          (s32)actor, (s32)gSound61EAnimations, 0, 0);
                            player_create_animation_e9_model((u8 *)actor, 0xFF, 1);
                        }
                    }
                    goto dispatch;
                } else {
                    state->unk_31 += gFrameSteps;
                }
                if (actor->extension->jumpStage < 13) {
                    actor->y_velocity = 8.0f;
                }
                if (actor->extension->jumpStage < 17) {
                    actor->animation_speed += 0.25f;
                } else {
                    actor->animation_speed += (0.6f - actor->animation_speed) * 0.1f;
                }
                anim = 0xE9;
                rate = actor->animation_speed;
                ((struct Game83300ActorState *)actor->extension)->unk_3C = 6;
                if ((!(input->button & A_BUTTON) && actor->extension->jumpStage >= 19) || actor->extension->jumpStage >= 62) {
                    actor->disable_run = 0xFF;
                    actor->movementAnimationFlags = 0x55;
                    actor->extension->jumpStage = 0;
                    actor->gravity = 4.5f;
                    animation_end_play_38();
                    anim = 0;
                } else {
                    actor->counter2 = 1;
                    actor->speedPercent = 0x4B;
                    actor->counter5 = 1;
                    if (actor->y_velocity < -8.0f) {
                        actor->y_velocity = -8.0f;
                    }
                }
            }
        }
    }
dispatch:
    if (anim != 0) {
        actor_play_animation(actor, anim, rate, speed, 0.0f, 0.0f, 0);
    }
    if (sound != 0) {
        actor_play_sound(sound, (Game83300DispatchState *)actor);
    }
    if ((actor->counter3 & 7) == 2 && !(input->button & A_BUTTON)) {
        actor->counter3--;
        actor->gravity = 6.2f;
    }
}

s32 action_has_dialogue(s32);
s32 player_dispatch_context_action(void *, s32, s32, f32, s32, s32, s32, s32, s32);
void player_handle_instant_context(void *, s32, f32, s32, s32);

void player_update_context_action(Actor *actor, s32 held, s32 pressed, f32 delay, s32 reset) {
    s32 flag;
    s32 desired;
    s32 expired;
    s32 special;
    s32 result = 0;
    s32 saved;

    if (gCutsceneState[0] != 1) {
        special = 0;
        flag = 0;
        expired = 0;
        if (actor->extension->contextExcludeTime != 0 && reset == 0) {
            if (gFrameTicks < actor->extension->contextExcludeTime) {
                actor->extension->contextExcludeTime -= gFrameTicks;
            } else {
                expired = 1;
                actor->extension->contextExcludeTime = 0;
            }
        }
        desired = actor->extension->availableAction;
        desired &= ~0x80;
        if (actor->extension->unk_7C != 0 && desired == 0) {
            desired = actor->extension->unk_7C;
        }
        if (gLevel != LEVEL_W1_TRAINING && gLevel != LEVEL_W1_TRAINING_CAVE &&
            actor->extension->currentAction == 0 && (gActorPad->button & 0x20)) {
            if (action_has_dialogue(desired)) {
                desired = 0x1A;
            }
        }
        if (actor->extension->currentAction == 0x1A) {
            desired = 0x1A;
        }
        if (actor->extension->currentAction == 0x2A) {
            desired = 0x2A;
        }
        if (actor->carriedActor != 0 || actor->unk137 != 0) {
            if (reset == 0) {
                desired = 0;
            } else {
                special = 1;
            }
        }
        if (actor->parentIndexPlusOne != 0 && reset == 0) {
            switch (gActors[actor->parentIndexPlusOne - 1].id) {
            case 0x23:
            case 0x8A: desired = 0x1B; break;
            case 0xC: desired = 8; break;
            case 0x28: desired = 0; break;
            default: desired = 0xE; break;
            }
        }
        if (actor->extension->environmentSuit != 0) {
            desired = 0x3C;
        }
        if (reset == 0 && actor->extension->currentAction &&
            desired != (actor->extension->currentAction & ~0x80)) {
            saved = actor->extension->availableAction;
            actor->extension->availableAction = actor->extension->currentAction;
            player_update_context_action(actor, held, pressed, delay, 1);
            actor->extension->availableAction = saved;
            actor->extension->currentAction = 0;
        }
        if (actor->stunned != 0) {
            flag = 1;
            pressed = 0;
            held = 0;
        }
        if (desired != 0 && actor->extension->transport == 0) {
            result = player_dispatch_context_action(actor, held, pressed, delay, reset, desired, flag, expired,
                special);
        }
        if (actor->extension->instantContext != 0 || (pressed & 0x4000)) {
            player_handle_instant_context(actor, pressed, delay, special, result);
        }
    }
}

void sound_set_parameter(u16, s32, s32);
void sound_update_position(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
u16 sound_start_at_position(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
u16 sound_start(u16, s32, s32, s32, s32, s32, s32);
s32 sound_get_id(u16);

void actor_play_sound_on_channel(s32 arg0, Game83300DispatchState *arg1, u16 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 channel;
    u32 handle;
    u16 *slot;

    handle = 0;
    slot = 0;
    if (arg6 & 8) {
        channel = 0;
    } else {
        channel = (*(u32 *)&arg1->pad_0[0x184] >> 3) & 0x30;
    }
    switch (arg6 & 3) {
    case 1:
        slot = (u16 *)&arg1->pad_0[0x8C];
        handle = *(u16 *)&arg1->pad_0[0x8C];
        break;
    case 2:
    case 3:
        slot = (u16 *)&arg1->pad_0[0x8E];
        handle = *(u16 *)&arg1->pad_0[0x8E];
        if ((arg6 & 3) == 2) {
            break;
        }
        if ((sound_get_id(handle) == arg0) & 0x7FFF) {
            if (arg6 & 4) {
                sound_update_position(handle, (u16)(arg2 + channel * 50),
                              (s16)(arg1->pad_0[0x13F] * 10 + arg3), channel & 0xFF, 0,
                              (s32)*(f32 *)&arg1->pad_0[0x14],
                              (s32)*(f32 *)&arg1->pad_0[0x18],
                              (s32)*(f32 *)&arg1->pad_0[0x1C], arg4, arg5);
            } else {
                sound_set_parameter(handle, 0x10, arg3);
                sound_set_parameter(handle, 8, arg2 + channel * 50);
            }
            return;
        }
        arg0 |= 0x8000;
        break;
    }
    if (arg6 & 4) {
        handle = sound_start_at_position(handle, arg0, (u16)(arg2 + channel * 50),
                              (s16)arg3, channel, 0,
                              (s32)*(f32 *)&arg1->pad_0[0x14],
                              (s32)*(f32 *)&arg1->pad_0[0x18],
                              (s32)*(f32 *)&arg1->pad_0[0x1C], arg4, arg5);
    } else {
        handle = sound_start(handle, arg0, (u16)(arg2 + channel * 50),
                              0x40, arg3, channel, 1);
    }
    if (slot != 0) {
        *slot = handle;
    }
}

/* Call context: sound_play_at_actor: unique active project prototype */
s32 sound_play_at_actor(s32, s32, u32, s16, s32);
void sound_play_at_actor_overlap(u16, Game83300DispatchState *, s32, s32, s32);
void actor_play_sound_on_channel(s32, Game83300DispatchState *, u16, s32, s32, s32, s32);

void actor_play_sound(s32 arg0, Game83300DispatchState *arg1) {
    if (arg1->field_318 == 0) {
        sound_play_at_actor((u16)arg0, (s32)arg1, 0x6D60U, 0x1F4, 0x9C4);
        return;
    }
    actor_play_sound_on_channel(arg0, arg1, 0x5DC0, 0, 0x1F4, 0x9C4, 1);
}

void actor_play_voice_sound(s32 arg0, Game83300DispatchState *arg1) {
    if (arg1->field_318 == 0) {
        sound_play_at_actor_overlap((u16)arg0, arg1, 0x5DC0, 0x1F4, 0x9C4);
        return;
    }
    actor_play_sound_on_channel(arg0, arg1, 0x5DC0, 0, 0x1F4, 0x9C4, 0);
}
void actor_play_voice_sound_at_volume(s32 arg0, Game83300DispatchState *arg1, s32 arg2) {
    if (arg1->field_318 == 0) {
        sound_play_at_actor_overlap((u16)arg0, arg1, arg2, 0x1F4, 0x9C4);
        return;
    }
    actor_play_sound_on_channel(arg0, arg1, (u16)arg2, 0, 0x1F4, 0x9C4, 0);
}
void sound_play_at_actor_channel2(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void actor_play_landing_sound(u16 sound, s32 actor) {
    sound_play_at_actor_channel2(sound, actor, 0x6D60, 0x1F4, 0x9C4);
}
s32 player_add_health(Actor *arg0, s32 arg1) {
    s32 health;

    health = arg0->health;
    if (health == 6) {
        return 0;
    }
    arg0->health = health + arg1;
    if (arg0->health >= 7) {
        arg0->health = 6U;
    }
    return 1;
}
void actor_update_joint_point(Actor *actor) {
    f32 pad0;
    f32 pad1;
    f32 pad2;
    f32 pad3;
    f32 offsetZ;
    f32 length;
    f32 axisX;
    f32 axisY;
    f32 axisZ;
    f32 distance;
    f32 offsetY;
    f32 scale;
    f32 offsetX;
    s32 haveMatrix;
    ModelDescriptor *model;
    f32 (*jointMatrices)[4][4];

    haveMatrix = 0;
    if (actor->id != 0xFF) {
        if ((actor->jointMatrices != 0) && (gActorMatricesFixed == 0)) {
            model = gModelDescriptors[actor->id];
            jointMatrices = actor->jointMatrices;
            jointMatrices += model->jointPointIndex;
            distance = (f32) model->jointPointOffset * actor->y_scale;
            if (distance) {
                axisX = (*jointMatrices)[1][0];
                axisY = (*jointMatrices)[1][1];
                axisZ = (*jointMatrices)[1][2];
                length = sqrtf((axisX * axisX) + (axisY * axisY) + (axisZ * axisZ));
                scale = length;
                if (length) {
                    scale = distance / length;
                }
                offsetX = axisX * scale;
                offsetY = axisY * scale;
                offsetZ = axisZ * scale;
            } else {
                offsetY = (offsetZ = 0.0f);
                offsetX = offsetY;
            }
            haveMatrix = 1;
            actor->jointPointX = (*jointMatrices)[3][0] + offsetX;
            actor->jointPointY = (*jointMatrices)[3][1] + offsetY;
            actor->jointPointZ = (*jointMatrices)[3][2] + offsetZ;
        }
    }
    if (haveMatrix == 0) {
        actor->jointPointX = actor->x_position;
        actor->jointPointY = actor->y_position;
        actor->jointPointZ = actor->z_position;
    }
}
void actor_detach_riders(Actor *arg0) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((gActors[i].interaction_state != 0) &&
            ((arg0 - gActors) + 1 == gActors[i].parentIndexPlusOne)) {
            gActors[i].parentIndexPlusOne = 0;
        }
    }
}

typedef struct Game83300CleanupHeader {
    u16 flags;
    u8 released;
} Game83300CleanupHeader;
typedef struct Game83300CleanupChild {
    u8 pad0[0x11C];
    s32 allocation;
} Game83300CleanupChild;
typedef struct Game83300CleanupActor {
    u8 pad0[5], kind, pad6[0x139], slot, pad140[4];
    Game83300CleanupHeader *header;
    u8 pad148[0x90];
    s32 allocation1D8;
    u8 pad1DC[0x84];
    s32 allocation260;
    // RULE-EXCEPTION: value-neutral cast, pointer member converted at the call (move a0,v0 at +0x214); s32 members score 405/645
    void *allocations[3];
    u8 pad270[0x60];
    s32 allocation2D0;
    u8 *effect;
    u8 pad2D8[0x2C];
    s32 viewAllocations[4];
    void *allocation314;
    u8 pad318[4];
    Game83300CleanupChild *child;
    u8 pad320[4];
    s32 allocation324;
} Game83300CleanupActor;

s32 actor_destroy_attached_effects(void *);
void effect_send_actor_event_to_all(void *, u8);
void actor_release_model_resources(void *);
void actor_remove_children(s32, s32);
void actor_update_placed_object_link(void *, s32, s32);
void detached_parts_release(s32);
void memory_free(s32);
void memory_set_tag(s32, s32);
void sound_stop_actor_sounds(u8 *);
s32 actor_remove_all_attachments(void *);
void actor_detach_riders(Actor *);
void motion_trail_remove_actor(s32);

void actor_remove(u8 *arg0, s32 arg1) {
    u8 i;

    actor_destroy_attached_effects(arg0);
    effect_send_actor_event_to_all(arg0, 0);
    if (((Game83300CleanupActor *)arg0)->kind != 2 && ((Game83300CleanupActor *)arg0)->kind != 3) {
        actor_release_model_resources(arg0);
        actor_remove_children((s32)arg0, arg1);
    }
    if (arg1 == 1) {
        actor_update_placed_object_link(arg0, 1, 0);
        detached_parts_release((Actor *)arg0 - gActors);
    }
    if (((Game83300CleanupActor *)arg0)->slot != 0xFF) {
        if (arg1 != 2) {
            if (((Game83300CleanupActor *)arg0)->header != NULL) {
                Game83300CleanupHeader *header;

                // RULE-EXCEPTION: once-used copy, header is re-read into a second register (move v1,v0 at +0xBC); a single read scores 610
                header = ((Game83300CleanupActor *)arg0)->header;
                if (header->flags & 0x20) {
                    header->released = 1;
                    gSpawnStates[((Game83300CleanupActor *)arg0)->slot] = 0;
                } else if (header->flags & 1) {
                    gSpawnStates[((Game83300CleanupActor *)arg0)->slot] = 0;
                } else {
                    header->released = 1;
                    gSpawnStates[((Game83300CleanupActor *)arg0)->slot] &= 0x80;
                }
            } else {
                gSpawnStates[((Game83300CleanupActor *)arg0)->slot] &= 0x80;
            }
        } else {
            gSpawnStates[((Game83300CleanupActor *)arg0)->slot] = 0;
        }
    }
    if (((Game83300CleanupActor *)arg0)->allocation260 != 0) {
        memory_free(((Game83300CleanupActor *)arg0)->allocation260);
    }
    if (((Game83300CleanupActor *)arg0)->allocations[0] != 0) {
        memory_free((s32)((Game83300CleanupActor *)arg0)->allocations[0]);
    }
    if (((Game83300CleanupActor *)arg0)->allocations[1] != 0) {
        memory_free((s32)((Game83300CleanupActor *)arg0)->allocations[1]);
    }
    if (((Game83300CleanupActor *)arg0)->allocations[2] != 0) {
        memory_free((s32)((Game83300CleanupActor *)arg0)->allocations[2]);
    }
    if (((Game83300CleanupActor *)arg0)->allocation1D8 != 0) {
        memory_free(((Game83300CleanupActor *)arg0)->allocation1D8);
    }
    if (((Game83300CleanupActor *)arg0)->effect != 0) {
        effect_destroy(((Game83300CleanupActor *)arg0)->effect);
    }
    if (((Game83300CleanupActor *)arg0)->viewAllocations[0] != 0) {
        for (i = 0; i <= gViewLastIndex; i++) {
            memory_set_tag(((Game83300CleanupActor *)arg0)->viewAllocations[i], 4);
        }
    }
    if (((Game83300CleanupActor *)arg0)->allocation314 != 0) {
        memory_set_tag((s32)((Game83300CleanupActor *)arg0)->allocation314, 4);
    }
    if (((Game83300CleanupActor *)arg0)->allocation2D0 != 0) {
        memory_free(((Game83300CleanupActor *)arg0)->allocation2D0);
    }
    if (((Game83300CleanupActor *)arg0)->allocation324 != 0) {
        memory_free(((Game83300CleanupActor *)arg0)->allocation324);
    }
    if (((Game83300CleanupActor *)arg0)->child != NULL && ((Game83300CleanupActor *)arg0)->child->allocation != 0) {
        memory_free(((Game83300CleanupActor *)arg0)->child->allocation);
    }
    sound_stop_actor_sounds(arg0);
    actor_remove_all_attachments(arg0);
    actor_detach_riders((Actor *)arg0);
    motion_trail_remove_actor((s32)arg0);
    if (((Game83300CleanupActor *)arg0)->child != NULL) {
        memory_free((s32)((Game83300CleanupActor *)arg0)->child);
    }
    actor_reset((Actor *)arg0);
}

/* Call context: math_heading: unique active declaration in the allowed source */

typedef struct Game83300PathRider {
    u8 unk_0[0x68];
    s16 angle;
} Game83300PathRider;

typedef struct Game83300PathActor {
    u8 unk_0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x2FC];
    Game83300PathRider *rider;
} Game83300PathActor;

void actor_apply_current_along_path(u8 *arg0, s32 arg1) {
    s32 count;
    // RULE-EXCEPTION: uninitialised read, the reference loads best's home before any store (0x1506127C lw $t4,0x30($sp) ahead of the loop; 0x15061444 lw $t4,0x30($sp) on the blez path); initialising it scores 1085
    s32 best;
    s32 i;
    s32 bestDist;
    s16 x;
    s16 z;
    u16 angle;
    f32 speed;
    f32 scale;
    s32 dx;
    s32 dz;

    count = gSpawnPathLengths[arg1];
    if (count >= 3) {
        x = ((Game83300PathActor *)arg0)->x;
        z = ((Game83300PathActor *)arg0)->z;
        bestDist = 0x7FFFFFFF;
        for (i = 0; i < count; i++) {
            dx = x - gSpawnPaths[arg1][i].x;
            dz = z - gSpawnPaths[arg1][i].z;
            if (dx * dx + dz * dz < bestDist) {
                best = i;
                bestDist = dx * dx + dz * dz;
            }
        }
        if (best != 0 && best != count - 1) {
            if (bestDist > 0x6D60) {
                s32 nextDist;

                dx = x - gSpawnPaths[arg1][best + 1].x;
                dz = z - gSpawnPaths[arg1][best + 1].z;
                nextDist = dx * dx + dz * dz;
                dx = x - gSpawnPaths[arg1][best - 1].x;
                dz = z - gSpawnPaths[arg1][best - 1].z;
                if (dx * dx + dz * dz < nextDist) {
                    best--;
                }
            }
            if (gSpawnPaths[arg1][best + 1].unk_6 == 0) {
                speed = 8.0f;
            } else {
                speed = gSpawnPaths[arg1][best + 1].unk_6;
            }
            scale = speed * 0.0025f;
            if (scale > 1.0f) {
                scale = 1.0f;
            }
            angle = math_heading(gSpawnPaths[arg1][best + 1].x - gSpawnPaths[arg1][best].x,
                                  gSpawnPaths[arg1][best].z - gSpawnPaths[arg1][best + 1].z, 0);
            if (((Game83300PathActor *)arg0)->rider != NULL && speed > 20.0f) {
                ((Game83300PathActor *)arg0)->rider->angle = angle | 1;
            }
            actor_apply_current((Actor *)arg0, angle, speed, scale);
        }
    }
}
void actor_reset_opacity(void *actor) {
    u8 *bytes = actor;

    bytes[7] = 0xFF;
    bytes[8] = 0xFF;
    bytes[0xF] = bytes[0xA] = bytes[9] = 0;
    bytes[0xE] = 0xFF;
    bytes[0xD] = 0xFF;
    bytes[0xC] = 0xFF;
    bytes[0xB] = 0xFF;
}

void actor_fade(Actor *actor, u8 fadeMode, u8 targetOpacity, u8 opacityStep, u8 view) {
    s32 snapBit;
    s32 fadeBit;
    s32 viewTarget;

    if (fadeMode >= 8) {
        if (fadeMode != 0xA) {
            if (fadeMode == 8) {
                fadeBit = 1 << view;
                actor->viewFadeFlags |= fadeBit;
                viewTarget = 0;
            } else {
                fadeBit = 1 << view;
                actor->viewFadeFlags &= ~fadeBit;
                viewTarget = 0xFF;
            }
            snapBit = fadeBit * 0x10;
            if (actor->viewFadeFlags & snapBit) {
                actor->viewOpacity[view] = viewTarget;
            }
            actor->viewFadeFlags &= ~snapBit;
        } else {
            actor->viewFadeFlags |= (1 << view) * 0x10;
            viewTarget = 0;
        }
        if ((actor->snapUpdates != 0) || (gCameraSnapFrames[view] != 0)) {
            actor->viewOpacity[view] = viewTarget;
        }
    } else if (fadeMode >= actor->fadeMode) {
        if (fadeMode == 4) {
            actor->fadeMode = fadeMode;
            actor->opacity = 0U;
            actor->targetOpacity = 0xFFU;
            actor->opacityStep = 0x20;
        } else if (fadeMode == 5) {
            actor->fadeMode = fadeMode;
            actor->targetOpacity = 0U;
            actor->opacityStep = 0x20;
        } else if (fadeMode == 6) {
            actor->fadeMode = fadeMode;
            actor->targetOpacity = 0U;
            actor->opacityStep = 8;
        } else if (fadeMode == 2) {
            actor->fadeMode = fadeMode;
            actor->targetOpacity = targetOpacity;
            actor->opacityStep = opacityStep;
        } else if (fadeMode == 1) {
            actor->fadeMode = 0U;
            actor->opacity = targetOpacity;
            actor->targetOpacity = targetOpacity;
        }
        if (*(s32 *)gCameraSnapFrames != 0) {
            actor->opacity = actor->targetOpacity;
        }
    }
}
/* Call context: actor_remove: unique active project prototype */
void actor_remove(u8 *, s32);

void actor_update_view_opacity(u8 *arg0) {
    s32 i;
    s32 mask;
    s32 value;

    if (*(s32 *)arg0 != 0) {
        mask = 1;
        for (i = 0; i <= gViewLastIndex; i++) {
            if (arg0[0xF] & mask) {
                if (arg0[i + 0xB] > 0) {
                    if (gCameraSnapFrames[i] == 0) {
                        value = arg0[i + 0xB] - 50;
                        if (value < 0) {
                            value = 0;
                        }
                    } else {
                        value = 0;
                    }
                    arg0[i + 0xB] = value;
                }
            } else {
                if (arg0[i + 0xB] < 0xFF) {
                    if (gCameraSnapFrames[i] == 0) {
                        value = arg0[i + 0xB] + 50;
                        if (value > 0xFF) {
                            value = 0xFF;
                        }
                    } else {
                        value = 0xFF;
                    }
                    arg0[i + 0xB] = value;
                }
            }
            mask <<= 1;
        }
        if (arg0[0xA] != 0) {
            if (arg0[8] != arg0[7]) {
                if (arg0[7] < arg0[8]) {
                    value = arg0[9] + arg0[7];
                    if (arg0[8] < value) {
                        value = arg0[8];
                    }
                } else {
                    value = arg0[7] - arg0[9];
                    if (value < arg0[8]) {
                        value = arg0[8];
                    }
                }
                arg0[7] = value;
            }
            if (arg0[8] == arg0[7]) {
                if (arg0[0xA] == 6) {
                    actor_remove(arg0, 1);
                } else if (arg0[0xA] == 5) {
                    actor_remove(arg0, 2);
                } else {
                    arg0[0xA] = 0;
                }
            }
        }
    }
}
s32 actor_get_view_opacity(Actor *actor, s32 view) {
    s32 opacity;

    opacity = actor->opacity * actor->viewOpacity[view];
    if (opacity == 0xFE01) {
        opacity = 0xFF;
    } else {
        opacity >>= 8;
    }
    return opacity;
}
s32 actor_should_update(Actor *);                            /* extern */
void *actor_find_by_id(u8);                            /* extern */

void actors_update_visibility(void) {
    s32 count;
    s32 i;
    u8 indices[25];
    s32 j;
    Actor *other;

    count = 0;
    for (i = 0; i < 25; i++) {
        Actor *actor = &gActors[i];

        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->snapUpdates != 0) {
            actor->snapUpdates--;
        }
        actor_update_view_opacity((u8 *)actor);
        if (actor_should_update(actor) != 0) {
            actor->visibleFlags |= 1;
        } else {
            actor->visibleFlags &= ~1;
            if (actor->visibleWithIds[0] != 0 || actor->visibleWithIds[1] != 0 || actor->visibleWithIds[2] != 0 || actor->visibleWithIds[3] != 0) {
                indices[count] = i;
                count++;
            }
        }
    }
    if (count != 0) {
        for (i = 0; i < count; i++) {
            // RULE-EXCEPTION: once-used index copy, without it IDO hoists the 0x32C multiply (li s7,812 + multu replace the sll/subu chain at 0x15061AA0); gActors[indices[i]] scores 2325
            s32 index = indices[i];
            Actor *target = &gActors[index];

            for (j = 0; j < 4; j++) {
                if (target->visibleWithIds[j] != 0) {
                    other = actor_find_by_id(target->visibleWithIds[j]);
                    if (other != NULL && (other->visibleFlags & 1)) {
                        target->visibleFlags |= 1;
                        break;
                    }
                }
            }
        }
    }
}
/* Shared model-specific updates. The 0x15061FA8..0x1506208C branch selects
 * model 75 (Haybot); within that branch +0x69 is its selector phase.
 * Do not name this entire routine or the shared actor field after Haybot.
 */
typedef struct ModelColorAngleSteps {
    u8 values[4];
} ModelColorAngleSteps;

void model_scroll_texture(s32, s32, s32, s32, s32, s32);
void actors_scroll_model_texture(s32, s32, s32, s32, s32, s32, s32);
void actor_scroll_texture(Actor *, s32, s32, s32, s32, s32, s32, s32);
void actor_apply_vertex_color_ramps(void *, f32 *, s32);
void model_7b_update_textures(void *);
/* The unit's last .data object, 0x800860F0 (see gCarrierAnimations). */
ModelColorAngleSteps gModel3AColorAngleSteps = { { 4, 6, 4, 5 } };

void actors_scroll_textures(void) {
    Actor *actor;
    s32 kind;
    s32 slot;
    u16 mode;
    u8 done[10];

    bzero(done, sizeof(done));
    for (slot = 0; slot < 25; slot++) {
        actor = &gActors[slot];
        if (actor->interaction_state != 0 && actor->visibleFlags != 0) {
            kind = actor->id;
            if (kind == 0x13 && done[0] == 0) {
                model_scroll_texture(kind, 0x5E, 0, -1, 0, 0);
                model_scroll_texture(kind, 0x60, 0, -1, 0, 0);
                model_scroll_texture(kind, 0x62, 0, -1, 0, 0);
                model_scroll_texture(kind, 0x64, 0, -1, 0, 0);
                done[0] = 1;
            } else if (kind == 0x23 && done[1] == 0) {
                model_scroll_texture(kind, 0x1E9, 0, -1, 0, 0);
                model_scroll_texture(kind, 0x1EB, 0, -1, 0, 0);
                model_scroll_texture(kind, 0x1ED, 0, -1, 0, 0);
                model_scroll_texture(kind, 0x1EF, 0, -1, 0, 0);
                done[1] = 1;
            } else if (kind == 0x24 && done[2] == 0) {
                if (random_u32() % 1000 < 300) {
                    gModelAnimationState.jitter = random_u32() % 5 - 2;
                }
                model_scroll_texture(kind, 4, -4, gModelAnimationState.jitter, 0, 0);
                if (gModelVertexOffsets[kind] != NULL) {
                    actors_scroll_model_texture(kind, gModelVertexOffsets[kind][0], 0x37, 0,
                        gModelAnimationState.slowSpin, 2, 1);
                    actors_scroll_model_texture(kind, gModelVertexOffsets[kind][1], 0x27, 0x37,
                        gModelAnimationState.spin, 1, 0);
                }
                gModelAnimationState.spin += -4.0f * gFrameTicks;
                if (gModelAnimationState.spin <= 0.0f) {
                    gModelAnimationState.spin += 360.0f;
                }
                gModelAnimationState.slowSpin += -0.5f * gFrameTicks;
                if (gModelAnimationState.slowSpin <= 0.0f) {
                    gModelAnimationState.slowSpin += 360.0f;
                }
                done[2] = 1;
            } else if (kind == 0x2C && done[3] == 0) {
                if (gModelAnimationState.scroll > 0x28) {
                    gModelAnimationState.scrollStep = -1;
                } else if (gModelAnimationState.scroll <= 0) {
                    gModelAnimationState.scrollStep = 1;
                }
                gModelAnimationState.scroll += gModelAnimationState.scrollStep;
                model_scroll_texture(kind, 0xAA, gModelAnimationState.scroll, 0, 0, 1);
                done[3] = 1;
            } else if (kind == 0x3A && done[4] == 0) {
                f32 weights[4];
                s32 i;
                ModelColorAngleSteps offsets;

                offsets = gModel3AColorAngleSteps;
                if (actor->jointMatrices != 0) {
                    for (i = 0; i < 4; i++) {
                        weights[i] = (math_cos_byte(gModelAnimationState.colorAngle[i]) + 1.0f) * 0.5f;
                        gModelAnimationState.colorAngle[i] += offsets.values[i];
                    }
                    actor_apply_vertex_color_ramps(actor, weights, 1);
                    done[4] = 1;
                }
            } else if (kind == 0x3F && done[5] == 0) {
                model_scroll_texture(kind, 4, 0, -4, 0, 0);
                done[5] = 1;
            } else if (kind == 0x4B) {
                if (done[6] == 0) {
                    done[6] = 1;
                    model_scroll_texture(kind, 0x173, -4, 0, 0, 0);
                    model_scroll_texture(kind, 0x175, -2, 0, 0, 0);
                    model_scroll_texture(kind, 0x177, -1, 0, 0, 0);
                }
                if (gModelAnimationState.timer >= 4) {
                    gModelAnimationState.timer = 0;
                    if (actor->textureIndex[1] == 5) {
                        actor->textureIndex[1] = 0;
                    } else {
                        actor->textureIndex[1]++;
                    }
                    if (actor->textureIndex[1] >= 3) {
                        actor->textureIndex[0] = 5 - actor->textureIndex[1];
                    } else {
                        actor->textureIndex[0] = actor->textureIndex[1];
                    }
                    actor->textureIndex[0] += 0xF;
                } else {
                    gModelAnimationState.timer += gFrameTicks;
                }
            } else if (kind == 0x45) {
                s32 level = actor->blinkCode[1];

                if (level >= 10) {
                    level -= 10;
                } else {
                    level = level * 2 + 6;
                }
                actor->textureIndex[0] = level;
            } else if (kind == 0x5B) {
                s32 i;
                s32 level;

                for (i = 0; i < 2; i++) {
                    level = actor->blinkCode[i];
                    if (level >= 10) {
                        level -= 10;
                    } else {
                        level = gModel5BBlinkTextures[level];
                    }
                    actor->textureIndex[i] = level;
                }
            } else if (kind == 0x54) {
                f32 fade;

                if (actor->unk2EC != 0) {
                    if (gModelAnimationState.fade < 0xEB) {
                        gModelAnimationState.fade += 20;
                    } else {
                        gModelAnimationState.fade = 0xFF;
                    }
                } else {
                    if (gModelAnimationState.fade > 20) {
                        gModelAnimationState.fade -= 20;
                    } else {
                        gModelAnimationState.fade = 0;
                    }
                }
                fade = (u32)gModelAnimationState.fade * 0.003921569f;
                actor_apply_vertex_color_ramps(actor, &fade, 0);
            } else if (kind == 0x8A) {
                if (gLevel != LEVEL_WMP_BEACH_WAR) {
                    if (actor->animationId.uh == 1) {
                        model_scroll_texture(kind, 0x253, 0, 0x10, 0, 0);
                        model_scroll_texture(kind, 0x255, 0, 8, 0, 0);
                        model_scroll_texture(kind, 0x257, 0, 4, 0, 0);
                    }
                } else {
                    s32 offsetY;

                    if (actor->animationId.uh == 1) {
                        offsetY = gFrameTicks * -40;
                    } else {
                        offsetY = 0;
                    }
                    actor_scroll_texture(actor, 0, 0, 0x1000, 0x1000, 0xC, 0, offsetY);
                }
            } else if (kind == 0x42) {
                mode = actor->animationId.uh;
                if (mode == 2 || mode == 1) {
                    if (actor->textureIndex[0] == 0xD) {
                        actor->textureIndex[0] = 0xC;
                    }
                    if (!(random_u32() & 3)) {
                        if (actor->textureIndex[0] == 0x15) {
                            actor->textureIndex[0] = 0xC;
                        } else {
                            actor->textureIndex[0] = 0x15;
                        }
                    }
                } else {
                    actor->textureIndex[0] = 0xD;
                }
            } else if (kind == 0x7B) {
                model_7b_update_textures(actor);
            } else if (kind == 0x92 && done[9] == 0) {
                model_scroll_texture(kind, 4, 0, -2, 0, 0);
                model_scroll_texture(kind, 0x13B, 0, -2, 0, 0);
                model_scroll_texture(kind, 0x20D, 0, -2, 0, 0);
                done[9] = 1;
            } else if (kind == 0x43) {
                model_scroll_texture(kind, 4, 0x14, 8, 0, 0);
            }
        }
    }
}
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);

s32 actor_should_update(Actor *actor) {
    f32 radius;
    f32 height;
    s32 clear;
    s32 i;
    u32 sum;
    u8 type;

    if (actor->spawnRecord != 0) {
        radius = (f32)(u32)actor->spawnRecord->updateRadius;
    } else {
        radius = 0.0f;
    }
    if (radius == 0.0f) {
        return 1;
    }
    if (actor->playerIndex != 0xFF) {
        return 1;
    }
    if (gCutsceneActorsOnly != 0 && cutscene_controls_actor(actor) != 0) {
        return 1;
    }
    sum = 0;
    for (i = 0; i <= gViewLastIndex; i++) {
        sum += actor->viewOpacity[i];
    }
    if (sum == 0) {
        return 0;
    }
    if ((actor->hiddenViews & 0xF) != 0xF) {
        return 1;
    }
    if (gSpawnPathLengths[actor->spawnIndex] != 0) {
        clear = 1;
        for (i = 0; i < gPlayerCountWithBots; i++) {
            f32 dx = (f32)gSpawnPaths[actor->spawnIndex]->x - gActors[i].x_position;
            f32 dz = (f32)gSpawnPaths[actor->spawnIndex]->z - gActors[i].z_position;

            if (dx * dx + dz * dz < (f32)(s32)((u32)gSpawnPaths[actor->spawnIndex]->unk_6 * (u32)gSpawnPaths[actor->spawnIndex]->unk_6)) {
                clear = 0;
                break;
            }
        }
        if (clear == 0) {
            return 1;
        }
    }
    type = actor->id;
    height = actor->y_scale * (f32)gModelDescriptors[type]->height;
    for (i = 0; i <= gViewLastIndex; i++) {
        clear = 1;
        if (view_test_box(&gViews[i], gViewMatricesFloat + i * 0x40, actor->x_position, actor->y_position + height, actor->z_position, radius, radius, 20000.0f) != 0) {
            clear = 0;
            break;
        }
    }
    if (clear == 0) {
        return 1;
    }
    return 0;
}

void actor_remove_children(s32 arg0, s32 arg1) {
    Actor *actor;
    s32 i;

    for (i = 0; i < 25; i++) {
        actor = &gActors[i];
        if ((actor->interaction_state != 0) &&
            (actor->parentIndexPlusOne == ((Actor *)arg0 - gActors) + 1) &&
            (actor->playerIndex == 0xFF)) {
            actor_remove((u8 *)actor, arg1);
        }
    }
}
void actor_check_chain_suppression(void *arg0);
void actor_look_check_suppression(void *arg0);

void actor_update_pose_flags(Actor *actor) {
    actor->poseFlags = 0;
    actor_check_chain_suppression(actor);
    actor_look_check_suppression(actor);
}

/* Whole actor copies (Actor, 0x32C) and bank arithmetic (this view, 0x9A0) prove the strides. */

void effect_send_actors_swapped_event(void *, void *);
void attachment_swap_actor_ids(s32, s32);
void actor_reset_opacity(void *);

void actors_swap(Actor *arg0, Actor *arg1) {
    SpawnRecord *header;
    s32 i;
    Actor copy;
    s32 owner;
    s32 firstIndex;
    s32 secondIndex;

    firstIndex = arg0 - gActors;
    secondIndex = arg1 - gActors;
    effect_send_actors_swapped_event(arg0, arg1);
    bcopy(arg1, &copy, 0x32C);
    bcopy(arg0, arg1, 0x32C);
    bcopy(&copy, arg0, 0x32C);
    arg1->playerIndex = secondIndex;
    arg1->unique_id = secondIndex + 1;
    arg1->spawnIndex = secondIndex;
    arg1->camera = &gCameras[secondIndex];
    arg0->playerIndex = firstIndex;
    arg0->unique_id = firstIndex + 1;
    arg0->spawnIndex = firstIndex;
    arg0->camera = NULL;
    header = arg0->spawnRecord;
    arg0->spawnRecord = arg1->spawnRecord;
    arg1->spawnRecord = header;
    gCameras[secondIndex].actorExtension = arg1->extension;
    arg1->extension->firstPersonView = 0;
    attachment_swap_actor_ids(arg1->unique_id, arg0->unique_id);
    if (arg1->groundShadow != NULL) {
        effect_destroy(arg1->groundShadow);
        arg1->groundShadow = NULL;
    }
    if (arg0->groundShadow != NULL) {
        effect_destroy(arg0->groundShadow);
        arg0->groundShadow = NULL;
    }
    actor_reset_opacity(arg1);
    for (i = 0; i < 25; i++) {
        if (i == secondIndex || i == firstIndex) {
            continue;
        }
        if (gActors[i].interaction_state == 0) {
            continue;
        }
        owner = gActors[i].parentIndexPlusOne;
        if (owner == 0) {
            continue;
        }
        // RULE-EXCEPTION: in-place update, the reference decrements owner in its own register (0x15062A38 addiu $v0,$v0,-0x1); comparing owner - 1 instead scores 829
        owner--;
        if (owner == secondIndex) {
            gActors[i].parentIndexPlusOne = firstIndex + 1;
        } else if (owner == firstIndex) {
            gActors[i].parentIndexPlusOne = secondIndex + 1;
        }
    }
    if (arg1->carriedActor >= 100) {
        u8 index = arg1->carriedActor - 100;

        gActors[index].carrierActor = secondIndex + 100;
    }
    actor_update_pose_flags(arg1);
}

void actor_update_collision_ratios(Actor *arg0) {
    s16 collisionHalfHeight;
    s16 collisionRadius;

    collisionHalfHeight = arg0->collisionHalfHeight;
    if ((collisionHalfHeight != 0) && ((collisionRadius = arg0->collisionRadius) != 0)) {
        f32 temp_fv0 = (f32) collisionRadius;
        f32 temp_fv1 = (f32) collisionHalfHeight;

        arg0->collisionRadiusOverHeight = temp_fv0 / temp_fv1;
        arg0->collisionHeightOverRadius = temp_fv1 / temp_fv0;
    } else {
        arg0->collisionRadiusOverHeight = 0.0f;
        arg0->collisionHeightOverRadius = 0.0f;
    }
}
void actor_update_collision_ratios(Actor *);
void actor_update_hit_ratios(Actor *);

void actor_set_collision_radius(Actor *arg0, f32 arg1) {
    arg0->collisionRadius = (s16)(s32)(arg0->xz_scale * arg1);
    actor_update_collision_ratios(arg0);
}
void actor_set_collision_half_height(Actor *arg0, f32 arg1) {
    arg0->collisionHalfHeight = (s16)(s32)(arg0->y_scale * arg1);
    actor_update_collision_ratios(arg0);
}
void actor_update_hit_ratios(Actor *arg0) {
    s16 hitHalfHeight;
    s16 hitRadius;

    hitHalfHeight = arg0->hitHalfHeight;
    if ((hitHalfHeight != 0) && ((hitRadius = arg0->hitRadius) != 0)) {
        f32 temp_fv0 = (f32) hitRadius;
        f32 temp_fv1 = (f32) hitHalfHeight;

        arg0->hitRadiusOverHeight = temp_fv0 / temp_fv1;
        arg0->hitHeightOverRadius = temp_fv1 / temp_fv0;
    } else {
        arg0->hitRadiusOverHeight = 0.0f;
        arg0->hitHeightOverRadius = 0.0f;
    }
}

void actor_set_scale(Actor *arg0, f32 arg1, f32 arg2) {
    f32 temp_fv0;
    f32 temp_fv1;
    u8 temp_v1;
    ModelDescriptor *temp_v0;

    temp_v1 = arg0->id;
    arg0->xz_scale = arg1;
    arg0->y_scale = arg2;
    if (temp_v1 != 0xFF) {
        temp_v0 = gModelDescriptors[temp_v1];
        temp_fv1 = arg0->xz_scale;
        temp_fv0 = arg0->y_scale;
        arg0->hitRadius = (f32)temp_v0->hitRadius * temp_fv1;
        arg0->hitHalfHeight = (f32)temp_v0->hitHalfHeight * temp_fv0;
        arg0->hitCenterY = (f32)temp_v0->hitCenterY * temp_fv0;
        arg0->collisionRadius = (f32)temp_v0->collisionRadius * temp_fv1;
        arg0->collisionHalfHeight = (f32)temp_v0->collisionHalfHeight * temp_fv0;
        arg0->collisionCenterY = (f32)temp_v0->collisionCenterY * temp_fv0;
        actor_update_collision_ratios(arg0);
        actor_update_hit_ratios(arg0);
    }
}

void model_scroll_texture(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Gfx *table;
    s32 word;
    // RULE-EXCEPTION: dead initialiser, compiler-deleted (no store); without it the index sll v0,a0,2 at 0x15062D1C targets t0 and every register shifts (score 295); any constant also scores 0
    s32 newX = 0;
    s32 newY;
    // RULE-EXCEPTION: dead initialiser, compiler-deleted (no store); without it the tile row loads into a0 not a1 at 0x15062D4C (lw a1,0(t1)) (score 230); any constant also scores 0
    s32 width = 0;
    // RULE-EXCEPTION: dead initialiser, compiler-deleted (no store); without it the tile row loads into a0 not a1 at 0x15062D4C (lw a1,0(t1)) (score 165); any constant also scores 0
    s32 height = 0;
    s32 temp;

    if (gModelVertices[arg0] != 0) {
        table = gModelDisplayLists[arg0][arg4];
        word = table[arg1].words.w1;
        width = ((word >> 0xC) & 0xFFF) + 2;
        height = (word & 0xFFF) + 2;
        word = table[arg1].words.w0;
        if (arg5 != 0) {
            newX = arg2 & 0xFFF;
        } else {
            temp = ((word >> 0xC) & 0xFFF) + arg2;
            newX = temp;
            if (width < temp) {
                newX = temp - width;
            } else if (temp < 0) {
                newX = temp + width;
            }
        }
        if (arg5 != 0) {
            newY = arg3 & 0xFFF;
        } else {
            temp = (word & 0xFFF) + arg3;
            newY = temp;
            if (height < temp) {
                newY = temp - height;
            } else if (temp < 0) {
                newY = temp + height;
            }
        }
        word = (word & 0xFF000000) | (newY & 0xFFF) | ((newX & 0xFFF) << 0xC);
        table[arg1].words.w0 = word;
    }
}
void texture_rotate_coordinates(Vtx *, s16 (*)[2], s32, f32, s32, s32);

void actors_scroll_model_texture(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6) {
    Vtx *target;
    s32 i;
    s32 width;
    s32 height;

    if (gModelSavedTextureCoords[arg0] != 0) {
        for (i = 0; i != 0x19; i++) {
            if (gActors[i].interaction_state == 0) {
                continue;
            }
            if (gActors[i].id != arg0) {
                continue;
            }
            if (gActors[i].visibleFlags == 0) {
                continue;
            }
            width = gModelTextures[arg0][arg5].width;
            height = gModelTextures[arg0][arg5].height;
            if (arg6 != 0) {
                width *= 2;
                height *= 2;
            }
            target = gActors[i].representationVertices[0][gFrameBufferIndex];
            if (target != 0) {
                target += arg1;
                texture_rotate_coordinates(target, gModelSavedTextureCoords[arg0] + arg3, arg2,
                              (f32)arg4, height, width);
            }
        }
    }
}
void actor_scroll_texture(Actor *arg0, s32 arg1, s32 arg2,
                   s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    Vtx *source;
    Vtx *target;
    s32 offset;
    s32 i;

    target = arg0->representationVertices[arg0->representationIndex][gFrameBufferIndex];
    source = arg0->representationVertices[arg0->representationIndex][!gFrameBufferIndex];
    if (target == 0) {
        return;
    }
    if (arg1 != -1) {
        offset = gModelVertexOffsets[arg0->id][arg1] * sizeof(Vtx);
        target = (Vtx *)((u8 *)target + offset);
        source = (Vtx *)((u8 *)source + offset);
    }
    if (arg6 != 0) {
        if (arg3 < target->v.tc[0]) {
            arg6 -= arg3;
        } else if (target->v.tc[0] < 0) {
            arg6 += arg3;
        }
    }
    if (arg7 != 0) {
        if (arg4 < target->v.tc[1]) {
            arg7 -= arg4;
        } else if (target->v.tc[1] < 0) {
            arg7 += arg4;
        }
    }
    for (i = 0; i < arg5; i++) {
        target[i].v.tc[0] = source[i].v.tc[0] + arg6;
        target[i].v.tc[1] = source[i].v.tc[1] + arg7;
    }
}
typedef struct ContactFireState {
    u8 unk_0[0x1AC];
    u8 active;
} ContactFireState;

void actor_start_impact_fire(Actor *, Actor *, u8);

void actor_burn_touching_players(Actor *source) {
    s32 i;
    Actor *target;
    ContactFireState *fireState;

    for (i = 0; i < gPlayerCountWithBots; i++) {
        if ((i != ((s32)source - (s32)gActors) / 0x32C) && ((1 << i) & gActorTouchMask)) {
            target = &gActors[i];
            fireState = (ContactFireState *)target->extension;
            if ((fireState != 0) && (fireState->active == 0)) {
                actor_start_impact_fire(source, target, 1);
            }
        }
    }
}
s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);

void player_change_kind(Actor *arg0, s32 arg1, s32 interactionState, f32 arg3) {
    SpawnRecord *ptr;
    s32 spawnIndex;
    s32 index;
    Camera *saved;
    f32 x;
    f32 y;
    f32 z;
    f32 b8;
    f32 f40;
    f32 c4;
    s32 rot;

    spawnIndex = arg0->spawnIndex;
    ptr = arg0->spawnRecord;
    ptr->kind = arg1;
    ptr->interactionState = interactionState;
    ptr->xzScale = arg3;
    ptr->yScale = arg3;
    ptr->inactive = 0;
    saved = arg0->camera;
    x = arg0->x_position;
    y = arg0->y_position;
    z = arg0->z_position;
    b8 = arg0->pitch;
    f40 = arg0->yaw;
    c4 = arg0->roll;
    rot = arg0->moveAngle;
    index = ((s32)arg0 - (s32)gActors) / 812;
    actor_remove((u8 *)arg0, 0);
    actor_spawn(ptr, spawnIndex, 0, 0, index + 1);
    arg0->camera = saved;
    arg0->x_position = x;
    arg0->y_position = y;
    arg0->z_position = z;
    arg0->pitch = b8;
    arg0->yaw = f40;
    arg0->roll = c4;
    arg0->moveAngle = rot;
    arg0->facingAngle = rot;
    arg0->old_x_position = x;
    arg0->old_y_position = y;
    arg0->old_z_position = arg0->z_position;
    arg0->fallStartY = arg0->y_position;
    arg0->camera->actorExtension = arg0->extension;
}
