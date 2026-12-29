#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DE5A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_table_selected_collections.md
 */

/* Call context: math_heading_offset: unique active project prototype */
/* Call context: math_heading: unique active project prototype */
/* Call context: actor_play_animation: unique active project prototype */
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
u16 math_heading(f32, f32, s32);
void actor_play_animation(u8 *, u16, f32, f32, f32, f32, s32);

void func_150B10F0(Actor *arg0) {
    f32 temp_fv0;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 temp_fv0_2;
    f32 temp_ft4;
    f32 temp_fv1;
    s32 temp_v1;

    arg0->unk_174 = arg0->x_position;
    arg0->unk_178 = arg0->z_position;
    arg0->immune = 0x64;
    arg0->yaw = ((f32)(s16)(arg0->facingAngle + 0x4000) * 0.005493164f);
    if (actor_distance_xz(gActors, arg0) < 1100.0f) {
        temp_fv0 = actor_distance_xz(arg0, gActors);
        temp_ft4 = temp_fv0;
        temp_fv1 = arg0->y_position - gActors[0].y_position;
        if (temp_fv1 < 0.0f) {
            temp_fv1 = 1000.0f;
        } else {
            temp_fv1 = 1050.0f - (temp_fv1 * 0.7f);
        }
        if ((temp_fv0 < temp_fv1) && (gActors[0].in_water == 1)) {
            temp_fv0_2 = 1100.0f - temp_ft4;
            temp_v1 = math_heading(arg0->unk_174 - gActors[0].x_position, gActors[0].z_position - arg0->unk_178, 0) & 0xFFFF;
            if (850.0f < temp_fv0_2) {
                gFirstActorY = gActors[0].y_position - ((temp_fv0_2 - 820.0f) * 0.09f * gActorTimeStep);
            }
            math_heading_offset(temp_v1 - 0x3000, (temp_fv0_2 * 0.045f) + 5.0f, 0.0f, &sp50, &sp4C, &sp48);
            gActors[0].extraVelocityX = sp50;
            gActors[0].extraVelocityZ = sp4C;
        }
    }
    actor_play_animation((u8 *)arg0, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}
void cutscene_move_actor(void *, s32, s32);
s32 actor_check_death(u8 *);
void actor_keep_height_between(void *, f32, f32, f32, f32, f32, f32);
void actor_run_script_movement(u8 *);
void actor_update_physics(Actor *);

void func_150B12FC(Actor *owner) {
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

void func_150B1484(Actor *owner) {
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
            if (!(owner->unk100 & 0x40)) {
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

void func_150B17DC(Actor *arg0) {
    s32 sp3C;
    Actor *temp_s0;
    f32 sp34;
    f32 sp30;
    f32 sp2C;
    f32 t;

    temp_s0 = actor_find_by_interaction_state(0xA, &sp3C);
    actor_run_script_movement((u8 *)arg0);
    if (arg0->moveTurnStep == 2) {
        arg0->x_position = temp_s0->x_position;
        arg0->z_position = temp_s0->z_position;
        arg0->y_position = temp_s0->y_position + ((f32)((s32)arg0->scriptTimer / 5) + 160.0f);
        arg0->y_velocity = 0.0f;
        arg0->gravity = (f32) -0.35f;
        arg0->unk7E = 0U;
    } else {
        t = arg0->unk7E;
        t *= 0.2f;
        temp_s0->pitch = math_sin(t) * 6.0f;
        actor_apply_gravity(arg0);
        temp_s0->y_position = (arg0->y_position - 170.0f);
        temp_s0->carriedActor = (s8) (gDebugActorIndex + 0x64);
        math_heading_offset(temp_s0->facingAngle, temp_s0->pitch * -7.0f, 0.0f, &sp34, &sp30, &sp2C);
        temp_s0->x_position = (arg0->x_position + sp34);
        temp_s0->z_position = (arg0->z_position + sp30);
        temp_s0->facingAngle = (u16)(temp_s0->facingAngle + (gFrameSteps << 8));
        arg0->unk7E = (u8)(arg0->unk7E + gFrameSteps);
        temp_s0->in_water = 0;
        temp_s0->xz_velocity = 0.0f;
        temp_s0->extraVelocity2X = 0.0f;
        temp_s0->extraVelocity2Z = 0.0f;
    }
    arg0->facingAngle = math_heading(gActors[0].x_position - arg0->x_position, arg0->z_position - gActors[0].z_position, 0);
    arg0->yaw = (s16)(arg0->facingAngle + 0x4000) * 0.005493164f;
}
void actor_update_carried(u8 *);
void actor_test_pick_up(Actor *);
void collision_select_layer(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);

void func_150B19E0(Actor *arg0) {
    f32 target;
    f32 radius;
    f32 speed;
    f32 sine;
    f32 cosine;
    MovingEffectParams particle;
    s32 random;
    u8 angle;

    target = 0.0f;
    arg0->floatWeight = 0x19;
    arg0->noShoveFlags &= ~4;
    arg0->carriedActor = 0;
    arg0->noShoveFlags |= 0x80;
    if (arg0->xz_velocity > 1.0f) {
        arg0->noShoveFlags |= 4;
    }
    random = arg0->taskAttributes;
    arg0->stunned = 10;
    arg0->hitRuleSet = 3;
    arg0->hitVoice = 0xA7;
    arg0->counter2 = 1;
    if (random & 0x40) {
        arg0->taskAttributes = random & ~0x40;
        arg0->old_x_position = gFirstActorX;
        arg0->old_z_position = gFirstActorZ;
    }
    if (arg0->carrierActor != 0) {
        actor_update_carried((u8 *)arg0);
        if ((D_800B86A4[arg0->carrierActor * 0x32C] == 0 || (gActorUpdateSteps & 4)) && arg0->scriptTimer >= 9) {
            target = -20.0f;
        }
    }
    arg0->pitch += (target - arg0->pitch) * 0.2f;
    arg0->yaw = (f32)(s16)(arg0->facingAngle + 0x4000) * 0.005493164f;
    actor_update_physics(arg0);
    actor_test_pick_up(arg0);
    target = 0.0f;
    actor_play_animation((u8 *)arg0, 0, 1.0f, 0.0f, target, target, 0);
    cutscene_move_actor(arg0, 0, -1);
    if (arg0->carrierActor != 0 && (random_u32() & 0xFF) < 40U) {
        cosine = (f32)(random_u32() % 40U);
        radius = arg0->xz_scale * cosine;
        angle = random_u32();
        sine = math_cos_byte(angle);
        cosine = math_sin_byte(angle);
        particle.frame = 0;
        particle.step = 0;
        particle.source = (void *)D_8008CAE0;
        particle.x = arg0->x_position + sine * radius;
        particle.y = arg0->y_position;
        particle.z = arg0->z_position + cosine * radius;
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
