#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/flying_carrier.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */


f32 actor_flight_animation_speed(s32 actor, f32 pitch) {
    f32 speed;

    if (pitch < -5.0f) {
        speed = (pitch * -0.01f) + 0.7f;
    } else {
        speed = 0.75f;
    }
    return speed;
}

void actor_update_stunned(u8 *, f32);
void actor_update_physics(Actor *);
/* Raw callee overwrites a2 at 15059628 before reading it. */
void actor_attach_to_carrier(void *, s32);
u8 actor_turn_towards(u8 *, u8, u16);
void actor_approach_speed(f32, void *, f32, f32, u8);
f32 controller_stick_magnitude(void *);
u16 math_heading(f32, f32, s32);
void actor_event_play_channel2_to_1800(void);
void actor_event_play_channel1_to_1800(void);
f32 actor_flight_animation_speed(s32, f32);

void actor_play_animation(void *, s32, f32, f32, f32, f32, s32);
/* Raw callee consumes global gActorEventParameter, not incoming arguments. */
void actor_event_spawn_projectile(void);
f32 fabsf(f32);
#pragma intrinsic (fabsf)

void actor_update_flying_carrier(Actor *owner) {
    u16 angle;
    f32 magnitude;
    Actor *rider;
    s32 index;
    f32 pitch;
    f32 speed;
    f32 accel;
    f32 limit;
    f32 dist;
    f32 floor;
    s32 buttons;
    s32 i;
    s32 count;
    f32 best;
    s32 anim;
    f32 animSpeed;

    floor = 0.0f;
    owner->unkAB = 1;
    owner->counter2 = 1;
    owner->scriptTarget = 0;
    gActorButtonsPressed = gControllerPressed[0];
    gActorPad = gPlayerControllers[0];
    if ((gViewLastIndex >= gDebugActorIndex) && (gWipeOpenStages[gDebugActorIndex] != 0) &&
         (gWipeLevels[gDebugActorIndex] > 0.75f) && (gMenuScreen != 2)) {
        gActorPad->stick_x = 0;
        gActorPad->stick_y = 0;
        gActorPad->button = 0;
        gActorButtonsPressed = 0;
    }
    owner->noShoveFlags |= 0x40;
    owner->fallStartY = owner->y_position;
    if (owner->unk103 != 0) {
        owner->unk103--;
    }
    if (owner->stunned != 0) {
        actor_update_stunned((u8 *) owner, 0.25f);
        actor_update_physics(owner);
        owner->yaw = ((s16) owner->facingAngle + 0x4000) * 0.005493164f;
        if (owner->carriedActor != 0) {
            s32 slot;

            slot = owner->carriedActor - 100;
            rider = &gActors[slot];
            rider->carrierActor = 0;
            rider->xz_velocity = owner->xz_velocity;
            rider->scriptKey = 0x21;
            rider->scriptCommand = 0;
            rider->stunned = 0;
            rider->noShoveFlags &= ~0x400;
            owner->carriedActor = 0;
        }
    } else if (owner->unk102 == 0) {
        owner->in_water = 0;
        angle = math_heading(gActorPad->stick_x, gActorPad->stick_y, 0);
        magnitude = controller_stick_magnitude(gActorPad);
        if (gActorPad->button & 0x10) {
            magnitude = 0.0f;
        }
        angle += gActorCameraYaw;
        owner->targetAngle = owner->facingAngle;
        if (magnitude > 1.0f) {
            owner->targetAngle = angle;
        }
        owner->stickSpeed = magnitude * 0.35f;
        owner->scriptKey = 7;
        owner->scriptCommand = 0;
        if ((gActorButtonsPressed & 0xC000) || (owner->heightAboveGround > 100.0f)) {
            owner->scriptKey = 8;
            owner->unk102 = 1;
        }
        actor_update_scripted_movement(owner);
        if (gCarryCandidateCode != 0) {
            if (owner->heightAboveGround > 30.0f) {
                gActorEventParameter = 0xFF010074;
                actor_event_play_channel1_to_1800();
                actor_attach_to_carrier(&gActors[gCarryCandidateCode - 100], gDebugActorIndex);
                owner->carriedActor = gCarryCandidateCode;
                owner->unk102 = 1;
            }
            owner->y_velocity = 23.0f;
        }
        if (owner->y_position < owner->waterY) {
            owner->unk102 = 1;
            owner->unk86 = 1;
            owner->y_velocity = -6.0f;
        }
    } else {
        speed = owner->xz_velocity;
        if (speed > 60.0f) {
            speed = 60.0f;
        }
        pitch = gActorPad->stick_y * 1.25f;
        if (gActorPad->button & 0x10) {
            pitch = 0.0f;
        }
        if (owner->carriedActor != 0) {
            if (!(gActorPad->button & 0x10)) {
                owner->y_position -= 16.0f * gActorTimeStep;
            }
        } else {
            best = 1000.0f;
            for (i = 0; i < 25; i++) {
                if ((gActors[i].interaction_state != 0) && (gActors[i].health != 0) && (gActors[i].heightAboveGround == 0.0f) && (gActors[i].scriptKey != 0x21) && ((gActors[i].id == 0x9C) || (gActors[i].id == 0x9D))) {
                    dist = actor_distance_xz(gActorCurrent, &gActors[i]);
                    if (dist < best) {
                        owner->scriptTarget = i;
                        best = dist;
                    }
                }
            }
        }
        if (pitch < -90.0f) {
            pitch = -90.0f;
        }
        if (pitch > 90.0f) {
            pitch = 90.0f;
        }
        if (2100.0f < owner->y_position) {
            if (owner->y_velocity > -30.0f) {
                owner->y_velocity -= 1.5f;
            }
            pitch = 40.0f;
        }
        // RULE-EXCEPTION: reuse, limit holds the stick value before its fabsf clamp (reference 0x150F3AA8 cvt.s.w $f12 shares limit's $f12 at 0x150F3D14); a separate stick local scores 28
        limit = gActorPad->stick_x;
        owner->roll += (limit - owner->roll) * (0.2f * gActorTimeStep);
        owner->moveAngle -= (s16) (owner->roll * gActorTimeStep * 0.04f * ((100.0f - speed) * 0.015f) * 220.0f);
        owner->unk7E = 0x19;
        actor_turn_towards((u8 *) owner, 8, owner->moveAngle);
        owner->target_speed = 0.0f;
        // RULE-EXCEPTION: reuse, speed carries the clamped forward speed and then the actor_approach_speed move factor; a separate move local scores 2913 over the 10 alias baseline
        speed = 0.0f;
        accel = 1.3f;
        if (owner->y_position < owner->waterY) {
            if (owner->unk86 == 0) {
                owner->unk86 = 1;
                owner->xz_velocity = 0.0f;
                owner->y_velocity = -6.0f;
            }
        } else if (owner->unk86 != 0) {
            owner->unk86 = 0;
            owner->y_velocity = 9.0f;
        }
        buttons = gActorPad->button;
        if (!(buttons & 0x10)) {
            if (buttons & 0x8000) {
                owner->target_speed = -22.0f;
                speed = 1.0f;
                accel = 1.8f;
                buttons = gActorPad->button;
            }
            if (buttons & 0x4000) {
                owner->target_speed = 30.0f;
                if (owner->y_velocity < 0.0f) {
                    owner->target_speed -= owner->y_velocity * 0.6f;
                }
                speed = 1.5f;
                accel = 0.3f;
            }
        }
        actor_approach_speed(owner->target_speed, owner, speed, accel, 1);
        owner->yaw = ((s16) owner->facingAngle + 0x4000) * 0.005493164f;
        owner->gravity = pitch * 0.000125f * (200.0f - owner->xz_velocity);
        if (owner->carriedActor == 0) {
            if (owner->y_velocity > 26.0f) {
                owner->y_velocity = 26.0f;
            }
            if (owner->y_velocity < -34.0f) {
                owner->y_velocity = -34.0f;
            }
        }
        limit = fabsf(pitch * 0.5f);
        if (owner->unk86 != 0) {
            limit *= 0.4f;
            owner->gravity *= 0.6f;
        }
        if (owner->gravity == 0.0f) {
            if (fabsf(owner->y_velocity) < 1.5f) {
                owner->y_velocity = 0.0f;
            } else if (owner->y_velocity > 0.0f) {
                owner->gravity = 1.6f;
            } else {
                owner->gravity = -1.6f;
            }
        } else if ((limit * 1.2f < owner->y_velocity) && (owner->gravity < 0.0f)) {
            owner->gravity = 0.0f;
        } else if ((owner->y_velocity < -limit * 1.5f) && (owner->gravity > 0.0f)) {
            owner->gravity = 0.0f;
        }
        owner->in_water = 0xA;
        if (gActorPad->button & 0x10) {
            owner->pitch += (gActorPad->stick_y - owner->pitch) * 0.2f;
            owner->y_velocity = 0.0f;
            owner->gravity = 0.0f;
        } else {
            owner->pitch = (owner->y_velocity - floor) * -2.0f;
            if (owner->pitch > 40.0f) {
                owner->pitch = 40.0f;
            } else if (owner->pitch < -55.0f) {
                owner->pitch = -55.0f;
            }
        }
        // RULE-EXCEPTION: reuse, speed saves y_velocity in its home (0x150F3EB4 swc1 $fv1,0x68($sp)); a separate local scores 106
        speed = owner->y_velocity;
        gCollisionExtraPushTest = 1;
        actor_update_physics(owner);
        gCollisionExtraPushTest = 0;
        if ((owner->carriedActor != 0) && (owner->heightAboveGround < 50.0f)) {
            floor = 50.0f;
        }
        if (!(gActorPad->button & 0x10)) {
            if ((gCarryCandidateCode != 0) && (owner->carriedActor == 0)) {
                if (gActors[gCarryCandidateCode - 100].heightAboveGround == 0.0f) {
                    owner->y_position = gActors[gCarryCandidateCode - 100].y_position + 70.0f;
                    owner->y_velocity = 20.0f;
                    actor_attach_to_carrier(&gActors[gCarryCandidateCode - 100], gDebugActorIndex);
                    owner->carriedActor = gCarryCandidateCode;
                    gActorEventParameter = 0xFF010074;
                    actor_event_play_channel1_to_1800();
                }
            }
            if (owner->carriedActor != 0) {
                if (owner->taskAttributes & 2) {
                    s32 slot;

                    owner->taskAttributes &= ~2;
                    slot = owner->carriedActor - 100;
                    rider = &gActors[slot];
                    rider->carrierActor = 0;
                    rider->xz_velocity = owner->xz_velocity;
                    rider->scriptKey = 0x21;
                    rider->scriptCommand = 0;
                    rider->stunned = 0;
                    rider->noShoveFlags &= ~0x400;
                    owner->carriedActor = 0;
                    owner->y_velocity = 0.0f;
                    gActorEventParameter = 0x76;
                    actor_event_play_channel1_to_1800();
                }
            } else if ((gActorButtonsPressed & 0x2000) && (owner->unk103 == 0)) {
                count = 0;
                if (gLevel == LEVEL_W3_HAUNTED_HOUSE) {
                    for (index = 0; index < 24; index++) {
                        if ((gActorsAfterFirst[index].interaction_state != 0) && (gActorsAfterFirst[index].id == 0x25)) {
                            count++;
                        }
                    }
                    if (count < 5) {
                        gActorEventParameter = 6;
                        owner->unk103 = 4;
                        actor_event_spawn_projectile();
                    }
                }
            }
        }
        if (owner->heightAboveGround <= floor) {
            owner->xz_velocity *= 0.6f;
            if ((gActorPad->button & 0x4000) || (owner->unk86 != 0) || (owner->carriedActor != 0)) {
                if (owner->carriedActor != 0) {
                    if (owner->y_velocity < -10.0f) {
                        gActorEventParameter = 0xFF0100A7;
                        actor_event_play_channel2_to_1800();
                        gActorEventParameter = 0xFF060372;
                        actor_event_play_channel1_to_1800();
                    }
                } else if (owner->y_position < 0.0f) {
                    gActorEventParameter = 0xFF010072;
                    actor_event_play_channel1_to_1800();
                }
                if (owner->carriedActor == 0) {
                    owner->y_velocity = 20.0f;
                } else if (owner->unk86 == 0) {
                    owner->y_velocity = 38.0f;
                }
                pitch = -80.0f;
            } else {
                // RULE-EXCEPTION: multiply by -1.0f, the reference loads -1.0 (0x150F414C lui $at,0xBF80) and multiplies (0x150F4228 mul.s); -speed scores 1030
                owner->y_velocity = speed * -1.0f;
                owner->unk102 = 0;
                owner->heightAboveGround = 0.1f;
                owner->pitch = 0.0f;
            }
        }
        if (!(gActorPad->button & 0x10)) {
            owner->pitch += 20.0f;
        } else {
            owner->y_velocity = owner->pitch * -0.35f;
        }
        if (owner->unk86 != 0) {
            owner->counter5 = 0;
            if ((fabsf(pitch) > 8.0f) || (owner->target_speed > 7.0f)) {
                animSpeed = 1.0f;
            } else {
                animSpeed = 0.5f;
            }
        } else {
            animSpeed = actor_flight_animation_speed((s32) owner, pitch);
        }
        anim = 0xF;
        if ((owner->pitch > 40.0f) && (pitch > 20.0f)) {
            anim = 0x11;
        }
        if ((owner->xz_velocity < 20.0f) && (owner->target_speed <= 0.0f) && (pitch == 0.0f)) {
            anim = 0x18;
        }
        // RULE-EXCEPTION: int zero, 0x150F4354 mtc1 $zero,$ft0 is scheduled ahead of the compare; 0.0f scores 240
        if (owner->xz_velocity < 0) {
            anim = 0x1F;
        }
        if (owner->carriedActor != 0) {
            anim = 0x17;
            animSpeed += 0.2f;
        }
        // RULE-EXCEPTION: value-neutral mask, plain anim scores 240 (0x150F430C li $v0,15 keeps anim out of $a1); most units and the callee draft declare arg1 s32
        actor_play_animation(owner, anim & 0xFFFF, animSpeed, 9.0f, 0.0f, 0.0f, 0);
    }
}
