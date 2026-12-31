#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/actors/actor_special_movement.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_table_selected_collections.md
 */

/* Call context: math_heading_offset: unique active project prototype */
/* Call context: math_heading: unique active project prototype */
/* Call context: actor_play_animation: unique active project prototype */
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
u16 math_heading(f32, f32, s32);
void actor_play_animation(u8 *, u16, f32, f32, f32, f32, s32);

void actor_update_water_pull(Actor *actor) {
    f32 distance;
    f32 pushX;
    f32 pushZ;
    f32 pushY;
    f32 pull;
    f32 radialDistance;
    f32 range;
    s32 heading;

    actor->unk_174 = actor->x_position;
    actor->unk_178 = actor->z_position;
    actor->immune = 0x64;
    actor->yaw = ((f32)(s16)(actor->facingAngle + 0x4000) * 0.005493164f);
    if (actor_distance_xz(gActors, actor) < 1100.0f) {
        distance = actor_distance_xz(actor, gActors);
        radialDistance = distance;
        range = actor->y_position - gActors[0].y_position;
        if (range < 0.0f) {
            range = 1000.0f;
        } else {
            range = 1050.0f - (range * 0.7f);
        }
        if ((distance < range) && (gActors[0].in_water == 1)) {
            pull = 1100.0f - radialDistance;
            heading = math_heading(actor->unk_174 - gActors[0].x_position, gActors[0].z_position - actor->unk_178,
                                   0) & 0xFFFF;
            if (850.0f < pull) {
                gFirstActorY = gActors[0].y_position - ((pull - 820.0f) * 0.09f * gActorTimeStep);
            }
            math_heading_offset(heading - 0x3000, (pull * 0.045f) + 5.0f, 0.0f, &pushX, &pushZ, &pushY);
            gActors[0].extraVelocityX = pushX;
            gActors[0].extraVelocityZ = pushZ;
        }
    }
    actor_play_animation((u8 *)actor, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}
void cutscene_move_actor(void *, s32, s32);
s32 actor_check_death(u8 *);
void actor_keep_height_between(void *, f32, f32, f32, f32, f32, f32);
void actor_run_script_movement(u8 *);
void actor_update_physics(Actor *);

void actor_update_banked_path(Actor *owner) {
    s16 delta;
    s16 original;
    f32 target;

    original = owner->moveAngle;
    owner->counter2 = 0xA;
    {
        f32 height = (f32)gSpawnPaths[owner->spawnIndex]->y;

        actor_keep_height_between(owner, height, 1.0f, height, -0.7f, 12.0f, -16.0f);
    }
    actor_run_script_movement((u8 *)owner);
    original -= owner->moveAngle;
    delta = original * 6;
    target = ((f32)delta * 0.00390625f) - owner->roll;
    if (target > 6.0f) {
        target = 6.0f;
    } else if (target < -6.0f) {
        target = -6.0f;
    }
    {
        f32 current = owner->unk148;

        owner->unk148 += (target - current) * 0.05f;
        owner->roll += owner->unk148;
    }
    owner->yaw = (f32)(s16)(owner->facingAngle + 0x4000) * 0.005493164f;
    actor_update_physics(owner);
    if (actor_check_death((u8 *)owner) == 0) {
        cutscene_move_actor(owner, 0, -1);
    }
}
void actor_update_turn_roll(void *, s16);
void actor_update_stunned(u8 *, f32);

void actor_update_scripted_flight(Actor *owner) {
    u16 original;
    f32 positive;
    f32 range;
    s32 offset;

    original = owner->moveAngle;
    owner->counter2 = 10;
    if (owner->stunned == 0) {
        f32 height;

        height = (f32)gSpawnRecords[owner->spawnIndex].y + 210.0f;
        if (!(owner->moveFlags & 8)) {
            if (owner->moveMode != 3) {
                owner->pitch = owner->y_velocity * -0.5f;
            } else {
                owner->pitch = 0.0f;
            }
        }
        if (owner->moveMode == 14) {
            f32 travelTime = actor_distance_xz(&gActors[owner->scriptTarget], owner) / owner->xz_velocity;

            owner->y_velocity =
                (gActors[owner->scriptTarget].y_position + (f32)owner->unk224 - owner->y_position) / travelTime;
            owner->gravity = 0.0f;
        } else {
            if (owner->moveMode == 1) {
                height = gActors[0].y_position + 210.0f;
            }
            offset = owner->unk224;
            if (offset != 0) {
                if (offset == 10000) {
                    height = (f32)gSpawnPaths[owner->spawnIndex][owner->pathPointIndex + 1].y;
                } else {
                    if (owner->id == 0x50 || owner->id == 5 || owner->id == 0xAD || owner->id == 0xAE || owner->id == 0xAF) {
                        height = (f32)(offset * 8);
                    } else {
                        height = (f32)(offset * 8);
                        height += owner->groundY;
                    }
                }
            }
            if (!(owner->movementAnimationFlags & 0x40)) {
                if (owner->id == 0x44) {
                    positive = 3.0f;
                    range = 12.0f;
                    height = (f32)gSpawnPaths[owner->spawnIndex][owner->pathPointIndex + 1].y;
                } else {
                    positive = 5.0f;
                    range = 35.0f;
                }
                actor_keep_height_between(owner, height, positive, height, -positive, range, -range);
            }
        }
        actor_run_script_movement((u8 *)owner);
    } else {
        actor_update_stunned((u8 *)owner, 0.05f);
    }
    owner->yaw = (f32)(s16)(owner->facingAngle + 0x4000) * 0.005493164f;
    actor_update_physics(owner);
    if (owner->id == 5 || owner->id == 0xAD || owner->id == 0xAE || owner->id == 0xAF || owner->id == 0x44) {
        actor_update_turn_roll(owner, (s16)original);
    }
    if (actor_check_death((u8 *)owner) == 0) {
        cutscene_move_actor(owner, 0, -1);
    }
}
/* Call context: actor_run_script_movement: unique active declaration in the allowed source */
/* Call context: math_heading_offset: unique active declaration in the allowed source */
/* Call context: math_heading: unique active declaration in the allowed source */
/* Call context: math_sin: unique active project prototype */
void actor_run_script_movement(u8 *);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
u16 math_heading(f32, f32, s32);
f32 math_sin(f32);

void actor_apply_gravity(void *);

void actor_update_swinging_carrier(Actor *carrier) {
    s32 cargoIndex;
    Actor *cargo;
    f32 offsetX;
    f32 offsetZ;
    f32 offsetY;
    f32 phase;

    cargo = actor_find_by_interaction_state(0xA, &cargoIndex);
    actor_run_script_movement((u8 *)carrier);
    if (carrier->moveTurnStep == 2) {
        carrier->x_position = cargo->x_position;
        carrier->z_position = cargo->z_position;
        carrier->y_position = cargo->y_position + ((f32)((s32)carrier->scriptTimer / 5) + 160.0f);
        carrier->y_velocity = 0.0f;
        carrier->gravity = (f32) -0.35f;
        carrier->unk7E = 0U;
    } else {
        phase = carrier->unk7E;
        phase *= 0.2f;
        cargo->pitch = math_sin(phase) * 6.0f;
        actor_apply_gravity(carrier);
        cargo->y_position = (carrier->y_position - 170.0f);
        cargo->carriedActor = (s8) (gDebugActorIndex + 0x64);
        math_heading_offset(cargo->facingAngle, cargo->pitch * -7.0f, 0.0f, &offsetX, &offsetZ, &offsetY);
        cargo->x_position = (carrier->x_position + offsetX);
        cargo->z_position = (carrier->z_position + offsetZ);
        cargo->facingAngle = (u16)(cargo->facingAngle + (gFrameSteps << 8));
        carrier->unk7E = (u8)(carrier->unk7E + gFrameSteps);
        cargo->in_water = 0;
        cargo->xz_velocity = 0.0f;
        cargo->extraVelocity2X = 0.0f;
        cargo->extraVelocity2Z = 0.0f;
    }
    carrier->facingAngle = math_heading(gActors[0].x_position - carrier->x_position,
                                        carrier->z_position - gActors[0].z_position, 0);
    carrier->yaw = (s16)(carrier->facingAngle + 0x4000) * 0.005493164f;
}
void actor_update_carried(u8 *);
void actor_test_pick_up(Actor *);
void collision_select_layer(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);

void actor_update_dripping_pickup(Actor *actor) {
    f32 targetPitch;
    f32 radius;
    f32 speed;
    f32 sine;
    f32 cosine;
    MovingEffectParams particle;
    s32 random;
    u8 angle;

    targetPitch = 0.0f;
    actor->floatWeight = 0x19;
    actor->noShoveFlags &= ~4;
    actor->carriedActor = 0;
    actor->noShoveFlags |= 0x80;
    if (actor->xz_velocity > 1.0f) {
        actor->noShoveFlags |= 4;
    }
    random = actor->taskAttributes;
    actor->stunned = 10;
    actor->hitRuleSet = 3;
    actor->hitVoice = 0xA7;
    actor->counter2 = 1;
    if (random & 0x40) {
        actor->taskAttributes = random & ~0x40;
        actor->old_x_position = gFirstActorX;
        actor->old_z_position = gFirstActorZ;
    }
    if (actor->carrierActor != 0) {
        actor_update_carried((u8 *)actor);
        if ((gCarrierStunnedById[actor->carrierActor * 0x32C] == 0 ||
             (gActorUpdateSteps & 4)) && actor->scriptTimer >= 9) {
            targetPitch = -20.0f;
        }
    }
    actor->pitch += (targetPitch - actor->pitch) * 0.2f;
    actor->yaw = (f32)(s16)(actor->facingAngle + 0x4000) * 0.005493164f;
    actor_update_physics(actor);
    actor_test_pick_up(actor);
    targetPitch = 0.0f;
    actor_play_animation((u8 *)actor, 0, 1.0f, 0.0f, targetPitch, targetPitch, 0);
    cutscene_move_actor(actor, 0, -1);
    if (actor->carrierActor != 0 && (random_u32() & 0xFF) < 40U) {
        cosine = (f32)(random_u32() % 40U);
        radius = actor->xz_scale * cosine;
        angle = random_u32();
        sine = math_cos_byte(angle);
        cosine = math_sin_byte(angle);
        particle.frame = 0;
        particle.step = 0;
        particle.source = (void *)gEffectTextureSource37;
        particle.x = actor->x_position + sine * radius;
        particle.y = actor->y_position;
        particle.z = actor->z_position + cosine * radius;
        collision_select_layer(0);
        particle.unk_04 = collision_get_level_height(particle.x, particle.y, particle.z, 0);
        angle = gActors[0].moveAngle >> 8;
        speed = gActors[0].xz_velocity * 64.0f;
        particle.vx = math_cos_byte(angle) * speed;
        particle.vz = math_sin_byte(angle) * -speed;
        particle.unk_1A = -30;
        particle.callback = 7;
        particle.vy = 0;
        particle.gravity = -80;
        random = random_u32() & 0xFF;
        particle.unk_2B = random;
        particle.scaleX = (random << 12) / 5100 + 0xCC;
        particle.scaleY = (random << 12) / 12750 + 0x51;
        particle.lifetime = 400;
        particle.fade = 0;
        particle.red = 0xFF;
        particle.green = 0xFF;
        particle.blue = 0;
        particle.alpha = 0xFF;
        particle.flags = 0;
        moving_effect_create(&particle, 0, 0, -1, 0xFF, 0);
    }
}
