#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_79F10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 *
 * Original object compiled with a raised uopt size limit: at the default
 * -Olimit 1000 uopt leaves the 18,000-byte player_update unoptimised (it warns
 * "this procedure not optimized because it exceeds size threshold"), but the
 * raw body is optimised (0x1C0 frame, only $s0 and $f20 callee-saved, values
 * kept in registers across blocks). Approved 2026-12-17; evidence in the
 * boundary document above.
 */
/* CONKER_COMPILE_WITH: -Olimit 2000 */

void actor_keep_height_between(void *, f32, f32, f32, f32, f32, f32);

void actor_hover_above_ground(Actor *actor) {
    f32 maxFallSpeed;
    f32 targetY;

    maxFallSpeed = 18.0f;
    targetY = actor->groundY + 20.0f;
    actor->fallStartY = actor->y_position;
    if (actor->heightAboveGround > 30.0f) {
        maxFallSpeed = 80.0f;
    }
    if (actor->counter3 != 0) {
        maxFallSpeed = 80.0f;
        targetY -= 30.0f;
        if ((actor->heightAboveGround < 5.0f) && (actor->y_velocity < 0.0f)) {
            actor->counter3 = 0;
            actor->y_velocity = 45.0f;
        }
    } else if (actor->heightAboveGround < 20.0f) {
        if (!(random_u32() & 0x3F)) {
            actor->y_velocity = 25.0f;
        }
    }
    actor_keep_height_between(actor, targetY, 3.8f, targetY, -3.5f, 80.0f,
                  -maxFallSpeed);
    actor->counter2 = 1;
}
typedef struct Game79F10ActorState {
    f32 unk_0;
    s32 unk_4;
    s16 unk_8;
    u8 padA[0x1];
    u8 unk_B;
    u8 padC[0x4];
    s16 unk_10;
    s16 unk_12;
    u8 pad14[0x3];
    u8 unk_17;
    u8 pad18[0x8];
    u8 unk_20;
    u8 unk_21;
    s8 unk_22;
    s8 unk_23;
    s16 unk_24;
    u8 unk_26;
    u8 pad27[0x1];
    f32 unk_28;
    f32 unk_2C;
    s8 unk_30;
    u8 unk_31;
    u16 walkAttributes;
    u16 walkSnapHeading;
    u8 unk_36;
    u8 pad37[0x1];
    s32 unk_38;
    u8 unk_3C;
    u8 pad3D[0x1];
    u16 unk_3E;
    f32 unk_40;
    s8 unk_44;
    u8 pad45[0x1];
    s16 unk_46;
    s16 unk_48;
    u8 pad4A[0x2];
    u16 unk_4C;
    u8 unk_4E;
    u8 unk_4F;
    s8 unk_50;
    u8 pad51[0x1];
    u8 unk_52;
    s8 unk_53;
    s8 unk_54;
    s8 unk_55;
    u8 pad56[0x15];
    u8 unk_6B;
    u8 pad6C[0x9];
    u8 unk_75;
    u8 pad76[0x2];
    u8 unk_78;
    u8 pad79[0x4];
    u8 unk_7D;
    u8 pad7E[0x6];
    u8 unk_84;
    s8 unk_85;
    s8 unk_86;
    u8 pad87[0x1];
    s16 unk_88;
    u16 unk_8A;
    u16 unk_8C;
    u8 pad8E[0x7];
    u8 unk_95;
    u8 unk_96;
    u8 unk_97;
    u8 climbRopeId;
    u8 pad99[0x3];
    struct ClimbRopeLength *climbRope;
    f32 ropeProgress;
    u8 padA4[0xB];
    u8 unk_AF;
    u8 padB0[0x58];
    u8 unk_108;
    u8 unk_109;
    u8 pad10A[0x10];
    u8 unk_11A;
    u8 pad11B[0x5];
    u8 unk_120;
    u8 pad121[0xB];
    u16 matchItemCharge;
    u8 pad12E[0x3E];
    f32 unk_16C;
    f32 unk_170;
    u8 pad174[0x23];
    u8 unk_197;
    u8 unk_198;
    u8 pad199[0x1];
    u8 unk_19A;
    u8 unk_19B;
    u8 pad19C[0x6];
    u16 unk_1A2;
    u8 pad1A4[0x8];
    u8 unk_1AC;
    u8 pad1AD[0x4];
    u8 unk_1B1;
    u8 pad1B2[0x1];
    u8 unk_1B3;
} Game79F10ActorState;

typedef struct ClimbRopeLength {
    u8 unk_0[0x2C];
    f32 length;
} ClimbRopeLength;

void player_update_context_action(Actor *, s32, s32, f32, s32);
void player_update_slide_and_tilt(Actor *, f32, f32, u16);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf, sqrtf)
s32 sound_pick_variant(s32, s32);
void cutscene_move_actor(void *, s32, s32);
void actor_start_pulsing_tint(Actor *, s32, s32, s32, s32, s32);
void actor_end_pulsing_tint(Actor *);
void player_set_ground_root_offset(void *);
void actor_consume_task_requests(Actor *);
void player_update_movement_animation(u8 *, s32, f32);
void actor_approach_aim_pitch(Actor *, s8, u8);
void actor_hover_above_ground(Actor *);
void actor_approach_root_offset(void *, s32);
void actor_update_stunned(u8 *, f32);
void actor_move(void *);
void actor_approach_speed(f32, void *, f32, f32, u8);
f32 controller_stick_magnitude(void *);
u16 math_heading(f32, f32, s32);
void actor_apply_gravity(void *);
void actor_update_landing(Actor *, f32);
s32 actor_take_hit(void *, s32, u16, s32);
void actor_collide_with_actors(void *, s32);
void actor_play_animation(void *, s32, f32, f32, f32, f32, s32);
void animation_end_play_38(void);
void actor_event_play_animation(s32, f32, f32);
void actor_event_lose_life(void);
void actor_event_play_channel2_to_1800(void);
void actor_event_play_channel1_to_1800(void);
void actor_event_play_channel1_to_4000(void);
s32 actor_add_attachment_set(s32, s32, f32, s32);
void * actor_find_by_id(u8);
void race_entry_limit_heading(s32, Actor *);
s32 collision_triangle_height(f32, f32, s32, void *, f32 *);
f32 math_sin(f32);
void race_use_item(u8 *, s32);
void collision_query_ground_with_fallback_mode(void *, s16 (*)[3], f32 *, f32 *, s32 *, s16 *, f32, f32, f32, f32,
                                               u16, Actor *, f32, f32, s32);
void rope_rider_release(void *);
s32 sound_actor_channel2_is_playing(void *);
s32 sound_actor_is_playing(void *, s32);
s32 actor_collide_with_triangles(f32, f32, f32, void *, s32, s32);
f32 player_update_swimming(void *, f32);
void player_update_timers(void *);
void player_update_drunk_movement(Actor *, u16 *, f32 *, s8 *);
void player_update_lift_motion(void *);
void actor_keep_in_zone_set(Actor *, s32);
void actor_run_script_movement(void *);
u8 actor_turn_towards(void *, u8, u16);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
void player_update_landing(void *, f32);
s32 actor_test_attack(Actor *, s32);
void player_choose_animation(Actor *, OSContPad *);
void actor_play_sound(s32, void *);
void actor_burn_touching_players(void *);
s32 actor_event_resolve_sound(void *, s32 *, s32);
void player_die(void *, s32);
void player_update_idle_state(void *);
void actor_explode_into_fragments(void *, u8, s32);
void player_update_aim_view(Actor *, OSContPad *);
s32 player_update_first_person(Actor *, OSContPad *);

/* Per-frame update of a player-controlled actor: reads the pad, picks heading and speed for the current state, moves the
 * actor against the world and starts the matching animations. */
void player_update(Actor *arg0) {
    u16 prevHeading;
    u16 heading;
    u8 side;
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): slope holds the size of the turn
    // left to the new heading, then the turn that actor_turn_towards returns. The ROM shows it only through registers: at
    // 0x1504E8B4-0x1504E8D8 heading is in v0 and the amount in t1; a separate amount variable puts them in a0 and v0
    // (11 words differ).
    u8 slope;
    u8 turnMode;
    f32 speed;
    f32 accel;
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): limit holds the lean target, then
    // the acceleration limit. Both are in f14 in the ROM, which does not prove one variable; with separate ones the
    // frame is 0x1C8 instead of 0x1C0.
    f32 limit;
    f32 dip;
    f32 divisor;
    f32 maxLean;
    // RULE-EXCEPTION: once-used locals (maintainer ruling 2026-12-22, MATCH-PENDING):
    // distance here and bank, leanChange, deltaX, bounce and edge below each name a value that is read once. The ROM
    // shows only the stack space they take: with any one of them written in place, later locals or saved values move to
    // other slots. Names and split are a guess.
    f32 distance;
    s32 animation;
    s8 tilt;
    f32 startX;
    f32 startZ;
    s32 heldButtons;
    OSContPad savedInput;
    s32 inputBlocked;
    f32 ceiling;

    speed = 0.0f;
    animation = 0;
    tilt = 0;
    gActorPadPressed = gControllerPressed[gDebugActorIndex];
    gActorButtonsHeld = gActorPad->button;
    gPlayerBlockZMovement = 0;
    gActorAimYawTarget = 0;
    gActorAimYawDivisor = 4.0f;
    prevHeading = arg0->moveAngle;
    inputBlocked = 0;
    savedInput = *gActorPad;
    gPlayerUpdateFlags = 1;
    arg0->extension->strafing = 0;
    if (arg0->extension->computerControlled != 0) {
        if (arg0->stunned == 0) {
            actor_run_script_movement(arg0);
        }
        savedInput = *gActorPad;
        gActorPad->stick_x = arg0->extension->unk85;
        gActorPad->stick_y = arg0->extension->unk86;
        gActorPad->button = arg0->extension->heldButtons;
        gActorButtonsPressed = arg0->extension->pressedButtons;
        heldButtons = arg0->extension->heldButtons;
        if (arg0->camera == NULL) {
            player_update_first_person(arg0, gActorPad);
            player_update_aim_view(arg0, gActorPad);
        }
        player_update_stored_buttons(arg0);
    } else {
        arg0->extension->heldButtons = gActorPad->button;
        gActorButtonsPressed = gControllerPressed[gDebugActorIndex];
        heldButtons = arg0->extension->heldButtons;
    }
    if ((gViewLastIndex >= gDebugActorIndex) && (gWipeOpenStages[gDebugActorIndex] != 0) &&
         (gWipeLevels[gDebugActorIndex] > 0.75f) && (gMenuScreen != 2)) {
        gActorPad->stick_x = 0;
        gActorPad->stick_y = 0;
        gActorPad->button = 0;
        gActorButtonsPressed = 0;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here, so its wording and position are a guess. The only effect is a stack slot: without it the two stores at
        // 0x150501D8 and 0x1505021C go to 0x60(sp) instead of 0x58(sp).
        if (prevHeading != arg0->moveAngle) {
        }
        inputBlocked = 1;
        gPlayerUpdateFlags |= 2;
    }
    if ((arg0->stunned != 0) && (arg0->health != 0)) {
        if (((arg0->extension->breakStun & 1) && (gActorButtonsPressed & 0x8000)) ||
            ((arg0->extension->breakStun & 2) && (controller_stick_magnitude(gActorPad) > 15.0f))) {
            arg0->actionPhaseTime = 0;
            arg0->actionPhase = 3;
            actor_update_stunned((u8 *) arg0, 0.05f);
        }
    }
    if (gMultiplayer != 0) {
        if (gFrameSteps < arg0->extension->unk_1B1) {
            arg0->extension->unk_1B1 -= gFrameSteps;
            if (arg0->tintMode != 4) {
                actor_start_pulsing_tint(arg0, 0xFF, 0xFF, 0xFF, 0xBF, 4);
            }
        } else if (arg0->tintMode == 4) {
            arg0->extension->unk_1B1 = 0;
            actor_end_pulsing_tint(arg0);
        }
        if (((gLevel == LEVEL_WMP_MAIN_WAR) || (gLevel == LEVEL_WMP_BEACH_WAR) || (gLevel == LEVEL_WMP_TUNNELS) || (gLevel == LEVEL_WMP_HEIST) || (gLevel == LEVEL_WMP_RAPTOR)) &&
            (gActorButtonsPressed & 4) && !(gActorButtonsPressed & 0xC000) && ((s32) arg0->heightAboveGround == 0) && (arg0->y_velocity < 0.0f) &&
            (arg0->disable_run == 0) && (arg0->carriedActor == 0) && (arg0->extension->grenadeThrowStage == 0) && (arg0->extension->currentAction == 0) &&
            ((arg0->extension->availableAction & ~0x80) != 3) && (arg0->extension->grenade_count != 0)) {
            if ((arg0->id == 0x3B) || (gLevel == LEVEL_WMP_HEIST) || (gLevel == LEVEL_WMP_RAPTOR)) {
                arg0->extension->grenadeThrowStage = 5;
            } else {
                arg0->extension->grenadeThrowStage = 1;
            }
        }
    }
    arg0->extension->unk38 = gActorPad->button;
    if (gCutsceneActorsOnly != 0) {
        gActorPad->stick_x = 0;
        gActorPad->stick_y = 0;
        gActorPad->button = 0;
        gActorButtonsPressed = 0;
        gPlayerUpdateFlags |= 4;
    }
    player_update_idle_state(arg0);
    actor_consume_task_requests(arg0);
    player_set_ground_root_offset(arg0);
    if ((arg0->inputBlockTime != 0) || (arg0->lookAndAnimationFlags & 0x10)) {
        gActorPad->stick_x = 0;
        gActorPad->stick_y = 0;
        gActorPad->button = 0;
        gActorButtonsPressed = 0;
        inputBlocked = 1;
        gPlayerUpdateFlags |= 8;
    }
    if (arg0->health == 0) {
        arg0->disable_run = 0x14;
        if ((arg0->stunned == 0) && (arg0->extension->deathStage == 0)) {
            if ((arg0->groundMaterial & 0x1F) == 0xE) {
                player_die(arg0, 0xD);
            } else if ((arg0->groundMaterial & 0x1F) == 0x13) {
                player_die(arg0, 0xD);
            } else {
                player_die(arg0, 0);
            }
        }
    }
    if (arg0->extension->currentAction != 0x1B) {
        if (((arg0->extension->aimState == 0) || (arg0->extension->currentAction == 3)) && (arg0->extension->currentAction != 0x12) &&
            (arg0->extension->currentAction != 2) && (arg0->extension->currentAction != 0x13) && (arg0->extension->currentAction != 0xA) &&
            (arg0->extension->currentAction != 0x34)) {
            s32 mode;

            mode = arg0->extension->currentAction;
            gPlayerUpdateFlags |= 0x10;
            heading = math_heading(gActorPad->stick_x, gActorPad->stick_y, 0);
            speed = controller_stick_magnitude(gActorPad);
            if (arg0->extension->transport == 2) {
                s16 turn;
                f32 lift;

                turn = gActorPad->stick_x * gActorTimeStepPercent;
                lift = gActorPad->stick_y;
                lift *= 0.6f;
                if (lift > 45.0f) {
                    lift = 45.0f;
                }
                if (lift < -35.0f) {
                    lift = -35.0f;
                }
                if (arg0->extension->unk_50 > 0) {
                    arg0->extension->unk_50 -= gFrameSteps;
                    turn /= 3;
                    arg0->disable_jump = 6;
                    lift -= 60.0f;
                } else if ((arg0->heightAboveGround > 100.0f) || (arg0->counter5 != 0)) {
                    turn /= 2;
                }
                speed = 135.0f + lift;
                arg0->hitRuleSet = 0x29;
                if (arg0->extension->computerControlled == 0) {
                    if (arg0->disable_run == 0) {
                        arg0->moveAngle -= turn / 9;
                    } else {
                        speed = 0.0f;
                    }
                    race_entry_limit_heading(gDebugActorIndex, arg0);
                    heading = arg0->moveAngle - gActorCameraYaw;
                }
            }
            if (arg0->extension->transport == 0x81) {
                s16 turn;
                u16 base;
                u16 high;
                u16 low;
                u16 offset;

                base = 0x6000;
                turn = gActorPad->stick_x * gActorTimeStepPercent;
                arg0->moveAngle -= turn / 8;
                if (gLevel == LEVEL_THE_WINDMILL) {
                    speed = 42.0f;
                    base = math_heading(2540.0f - arg0->x_position, arg0->z_position - -160.0f, 0);
                    high = 0xF000;
                    low = 0x8000;
                } else {
                    high = 0xB000;
                    low = 0x2000;
                    speed = 65.0f;
                }
                offset = arg0->moveAngle - base;
                if (offset > high) {
                    arg0->moveAngle = base + high;
                }
                if (offset < low) {
                    arg0->moveAngle = base + low;
                }
                heading = arg0->moveAngle - gActorCameraYaw;
                arg0->targetAngle = arg0->moveAngle;
                arg0->facingAngle = arg0->moveAngle;
            }
            if (arg0->extension->firstPersonView != 0) {
                f32 yaw;

                // RULE-EXCEPTION: second spelling of 0.1f (maintainer ruling 2026-12-22, MATCH-PENDING):
                // here and at blend below. The ROM shows separate words for this value (0x8009920C, 0x80099260,
                // 0x80099280) but not how they were spelled. With 0.1f in either place the smoothing at
                // 0x1504F290-0x1504F2B8 loads its word twice and later registers change.
                speed = 0.1;
                arg0->facingAngle = (s32) (arg0->extension->viewYaw * 182.04445f);
                heading = arg0->facingAngle - gActorCameraYaw;
                if (arg0->extension->computerControlled != 0) {
                    arg0->moveAngle = arg0->facingAngle;
                }
                yaw = arg0->extension->viewPitch;
                if (yaw > 180.0f) {
                    yaw -= 360.0f;
                }
                yaw *= 0.91022223f;
                tilt = yaw;
                if ((gMultiplayer != 0) && ((arg0->id == 0x3B) || (arg0->id == 0x80)) &&
                    ((mode == 0x18) || (mode == 0x41) || (mode == 0x23) || (mode == 0x24)) &&
                    (gActorPad->button & 0x2000) && ((((Game79F10ActorState *)arg0->extension)->unk_109 == 3) || (((Game79F10ActorState *)arg0->extension)->unk_109 == 2))) {
                    s32 chance;

                    chance = 0;
                    if (arg0->extension->unk_AF < 0x3C) {
                        chance = 0x30;
                    }
                    if ((sound_actor_is_playing(arg0, mode) == 0) && (chance >= (random_u32() & 0x5F))) {
                        if (arg0->id == 0x80) {
                            if ((mode == 0x23) && !(random_u32() & 7)) {
                                actor_play_sound(0x586, arg0);
                            } else {
                                actor_play_sound(sound_pick_variant(0x574, (mode == 0x23) ? 4 : 5), arg0);
                            }
                        } else if ((gActorPad->button & 8) && !(random_u32() & 1)) {
                            actor_play_sound(0x532, arg0);
                        } else if ((((Game79F10ActorState *)arg0->extension)->unk_109 == 3) && (((Game79F10ActorState *)arg0->extension)->unk_108 == 0xA) && !(random_u32() & 3)) {
                            actor_play_sound(0x533, arg0);
                        } else {
                            actor_play_sound((random_u32() & 3) + 0x534, arg0);
                        }
                    }
                    arg0->extension->unk_AF = 0x78;
                }
                if (arg0->extension->unk_AF != 0) {
                    if (gFrameTicks < arg0->extension->unk_AF) {
                        arg0->extension->unk_AF -= gFrameTicks;
                    } else {
                        arg0->extension->unk_AF = 0;
                    }
                }
            } else {
                arg0->extension->unk_AF = 0;
            }
            if (((Game79F10ActorState *)arg0->extension)->unk_48 > 0) {
                ((Game79F10ActorState *)arg0->extension)->unk_48 -= gActorTimeStepPercent;
                heading = arg0->moveAngle - gActorCameraYaw;
            }
            if (arg0->extension->bitten > 0) {
                arg0->extension->bitten -= gActorTimeStepPercent;
                if (gActorButtonsPressed & 0xC000) {
                    if (arg0->heightAboveGround == 0.0f) {
                        gActorEventParameter = -0xFCFE90;
                        arg0->xz_velocity *= 0.4f;
                        arg0->y_velocity = 10.0f;
                        arg0->gravity = 5.0f;
                    }
                    arg0->extension->bitten -= 0x190;
                }
                if (arg0->disable_run == 0) {
                    f32 wave;

                    wave = ((gActorUpdateSteps * 0xC) & 0xFF) * 0.024543693f;
                    if (speed < 5.0f) {
                        heading = arg0->moveAngle - gActorCameraYaw;
                    }
                    speed = 28.0f;
                    arg0->extension->turn = 4;
                    wave = math_sin(wave) * 10240.0f;
                    ((Game79F10ActorState *)arg0->extension)->unk_B += 0x10;
                    arg0->extension->drunkAngle = (s16)wave;
                }
            }
            if ((arg0->animationId.uh == 0xBF) || (arg0->animationId.uh == 0xC1)) {
                tilt = gActorPad->stick_y / 2;
            }
            if (arg0->extension->currentAction == 0x38) {
                tilt -= ((Game79F10ActorState *)arg0->extension)->unk_1A2 >> 8;
            }
        } else {
            heading = 0;
            speed = 0.0f;
            gPlayerUpdateFlags |= 0x20;
            if ((arg0->extension->currentAction == 2) || (arg0->extension->currentAction == 0x12) || (arg0->extension->currentAction == 0x13) ||
                (arg0->extension->currentAction == 0x10) || (arg0->extension->currentAction == 0xA) || (arg0->extension->currentAction == 0x34) ||
                ((gActorPad->button & 0x10) && (arg0->extension->currentAction == 0x16)) || (arg0->extension->currentAction == 9) ||
                (arg0->extension->currentAction == 0x38) || (arg0->extension->currentAction == 0x39) || (arg0->extension->currentAction == 0x37) ||
                (arg0->extension->currentAction == 0x3B) || (arg0->extension->currentAction == 0x15) || (arg0->extension->currentAction == 0x26) ||
                (arg0->extension->currentAction == 0x3A)) {
                if ((arg0->extension->currentAction == 0x10) || (arg0->extension->currentAction == 0x14) || (arg0->extension->currentAction == 0x3F)) {
                    tilt = gActorPad->stick_y / 2;
                }
                if ((arg0->extension->currentAction == 0xC) || (arg0->extension->currentAction == 0x16) || (arg0->extension->currentAction == 0x15) ||
                    (arg0->extension->currentAction == 0x38) || (arg0->extension->currentAction == 0x39) || (arg0->extension->currentAction == 0x37) ||
                    (arg0->extension->currentAction == 0x3B) || (arg0->extension->currentAction == 0x12) || (arg0->extension->currentAction == 9)) {
                    f32 yaw;

                    yaw = arg0->extension->viewPitch;
                    if (yaw > 180.0f) {
                        yaw -= 360.0f;
                    }
                    yaw *= 0.91022223f;
                    tilt = yaw;
                    if (arg0->extension->currentAction == 0x38) {
                        tilt -= ((Game79F10ActorState *)arg0->extension)->unk_1A2 >> 8;
                    }
                }
                if ((arg0->extension->currentAction != 9) && (arg0->extension->currentAction != 0x38) && (arg0->extension->currentAction != 0x39) &&
                    (arg0->extension->currentAction != 0x37) && (arg0->extension->currentAction != 0x3B) && (arg0->extension->currentAction != 0x15) &&
                    (arg0->extension->currentAction != 0x26) && (arg0->extension->currentAction != 0x3A)) {
                    arg0->facingAngle = (s32) ((arg0->extension->viewYaw + 90.0f) * 182.04445f);
                    arg0->moveAngle = arg0->facingAngle;
                }
            } else if ((arg0->extension->currentAction != 0x14) && (arg0->extension->currentAction != 0x3F)) {
                gPlayerUpdateFlags |= 0x100;
                gActorPad->button &= ~0x2000;
                gActorButtonsPressed &= ~0x2000;
            }
            if (arg0->extension->currentAction != 9) {
                gPlayerUpdateFlags |= 0x200;
                gActorPad->button &= ~0x8000;
                gActorButtonsPressed &= ~0x8000;
            }
        }
    }
    if (!(arg0->extension->transport & 0xF) && (arg0->health != 0) && (arg0->stunned == 0) && (arg0->heightAboveGround == 0.0f) &&
        ((gMultiplayer != 0) || ((arg0->extension->currentAction == 9) && (arg0->extension->matrix_physics == 0)) ||
         (arg0->extension->currentAction == 0x16) || (arg0->extension->currentAction == 0x3B)) &&
        ((arg0->extension->actionStage == 2) || (arg0->extension->actionStage == 0))) {
        s32 mask;
        s32 direction;
        u16 angle;

        mask = (arg0->extension->currentAction && ((arg0->extension->firstPersonView == 0) || (arg0->extension->currentAction == 0x16)) &&
            (arg0->extension->grenadeThrowStage == 0)) ? 0xF : 3;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no
        // separate test here, so its wording and position are a guess. The only effect is a stack slot: without it the
        // value saved at 0x1504FDDC and 0x1504FE40 goes to 0x5C(sp) instead of 0x60(sp).
        if (gActorPad->button) {
        }
        if (gActorPad->button & mask) {
            direction = gActorPad->button & mask;
            if ((arg0->extension->firstPersonView == 0) && (arg0->extension->aimState == 0)) {
                if (gActorPad->stick_y > 5) {
                    direction |= 8;
                } else if (gActorPad->stick_y < -5) {
                    direction |= 4;
                }
            }
            angle = gStrafeAngles[direction];
            arg0->extension->strafeUpdates = 2;
            if (angle != 0xFFFF) {
                if ((arg0->speedPercent == 0) || (arg0->speedPercent > 0x41)) {
                    arg0->speedPercent = 0x41;
                }
                if (arg0->xz_velocity > 12.0f) {
                    arg0->extension->turn = 4;
                }
                if (arg0->moveAngle != arg0->facingAngle) {
                    arg0->extension->turn = 0;
                }
                arg0->facingAngle -= (gActorPad->stick_x * gActorTimeStepPercent) >> 4;
                heading = arg0->facingAngle + angle - arg0->extension->aimYawOffset - gActorCameraYaw;
                speed = 34.0f;
                if (arg0->extension->firstPersonView != 0) {
                    arg0->moveAngle = heading + gActorCameraYaw;
                }
                arg0->extension->strafing = 1;
            } else {
                arg0->xz_velocity = 0.0f;
            }
        } else if (arg0->extension->strafeUpdates != 0) {
            arg0->moveAngle = arg0->facingAngle;
            if (arg0->extension->firstPersonView != 0) {
                arg0->xz_velocity = 0.0f;
            }
        }
    }
    if (arg0->extension->doorWalkTimer > 0) {
        arg0->disable_run = 0;
        arg0->counter5 = 0;
        speed = 18.0f;
        heading = arg0->moveAngle - gActorCameraYaw;
        gActorPad->stick_x = 0;
        gActorPad->stick_y = 0;
        gActorPad->button = 0;
        gActorButtonsPressed = 0;
        inputBlocked = 1;
        arg0->extension->doorWalkTimer -= gFrameSteps;
        gPlayerUpdateFlags |= 0x40;
    }
    if (arg0->extension->liftMode != 0) {
        player_update_lift_motion(arg0);
    }
    dip = arg0->waterY - arg0->previousWaterY;
    if (fabsf(dip) > 30.0f) {
        dip = 0.0f;
    }
    arg0->previousWaterY = arg0->waterY;
    if (arg0->extension->computerControlled == 0) {
        arg0->extension->heldButtons = gActorPad->button;
        arg0->extension->pressedButtons = gActorButtonsPressed;
    }
    if ((arg0->animationId.uh == 0) && (arg0->animation_speed == 0.0f)) {
        actor_play_animation(arg0, 0x24, 1.0f, 1.0f, 0.0f, 0.0f, 0);
    }
    if (gActorPad->stick_y == 0) {
        ((Game79F10ActorState *)arg0->extension)->unk_53 = 0;
    }
    if (arg0->unk137 == 0xFF) {
        arg0->unk137 = 0;
    }
    turnMode = 0xC;
    if ((arg0->extension->drunkenness > 0) || (arg0->extension->currentAction == 3)) {
        player_update_drunk_movement(arg0, &heading, &speed, &tilt);
    }
    actor_approach_aim_pitch(arg0, tilt, arg0->extension->currentAction);
    if (arg0->stunned == 0) {
        if (arg0->extension->computerControlled != 0) {
            heading = arg0->targetAngle;
            speed = arg0->stickSpeed;
        }
        if (speed > 0.0f) {
            arg0->extension->wantedHeading = heading + gActorCameraYaw;
            if (arg0->extension->walkAttributes & 2) {
                if (!((((Game79F10ActorState *)arg0->extension)->walkSnapHeading -
                       arg0->extension->wantedHeading + 0x2000) & 0xC000)) {
                    arg0->extension->wantedHeading = ((Game79F10ActorState *)arg0->extension)->walkSnapHeading;
                }
                if (!((((Game79F10ActorState *)arg0->extension)->walkSnapHeading -
                       arg0->extension->wantedHeading + 0xA000) & 0xC000)) {
                    arg0->extension->wantedHeading = ((Game79F10ActorState *)arg0->extension)->walkSnapHeading + 0x8000;
                }
                heading = arg0->extension->wantedHeading - gActorCameraYaw;
            }
        } else {
            arg0->extension->wantedHeading = arg0->facingAngle;
        }
        if (arg0->in_water != 0) {
            f32 swimSpeed;

            swimSpeed = player_update_swimming(arg0, dip);
            heading = arg0->extension->wantedHeading;
            if (((Game79F10ActorState *)arg0->extension)->unk_22 >= 0) {
                ((Game79F10ActorState *)arg0->extension)->unk_22 -= gFrameSteps;
                if ((((Game79F10ActorState *)arg0->extension)->unk_22 > 90) && (((Game79F10ActorState *)arg0->extension)->unk_22 < 100)) {
                    ((Game79F10ActorState *)arg0->extension)->unk_22 = 0;
                }
            }
            if (arg0->extension->unk_21 == 0) {
                speed = swimSpeed;
                heading = arg0->moveAngle;
                if (!(gActorPad->button & 0x4000)) {
                    if ((((Game79F10ActorState *)arg0->extension)->unk_22 <= 0) && (((arg0->waterY - 60.0f) - 30.0f) < arg0->y_position)) {
                        arg0->extension->unk_21 = 1;
                        arg0->disable_run = 0xC;
                    }
                }
            } else {
                if ((gActorButtonsPressed & 0x4000) && (gMultiplayer == 0) && (gLevel != LEVEL_W1_TRAINING)) {
                    if ((arg0->camera != NULL) && (arg0->camera->movementMode != 0x100) && !(((Game79F10ActorState *)arg0->extension)->unk_20 & 1)) {
                        arg0->extension->unk_21 = 0;
                        ((Game79F10ActorState *)arg0->extension)->unk_22 = 0x76;
                        if (((arg0->waterY - 60.0f) - 30.0f) < arg0->y_position) {
                            arg0->pitch = 20.0f;
                        }
                        actor_play_sound(0x66F, arg0);
                    }
                }
                arg0->extension->turn = 4;
                arg0->speedPercent = 0x28;
            }
        } else {
            // With action 0x1B and no override, heading can be uninitialized. On the mounted path the
            // delay slot at 0x1504E178 reads sp+0x1BC before 0x1504E344 writes it. The earlier instruction
            // at 0x1504CC28 stores prevHeading in the other half of this word.
            heading += gActorCameraYaw;
        }
        gPlayerMoveHeading = heading;
        arg0->stickSpeed = speed;
        if (arg0->speedPercent != 0) {
            speed *= (u32) arg0->speedPercent * 0.01f;
        }
        if (arg0->carriedActor >= 100) {
            speed *= 0.8f;
        }
        if ((arg0->disable_run != 0) || (arg0->counter3 > 120)) {
            speed = 0.0f;
        }
        player_update_timers(arg0);
        divisor = 4.0f;
        limit = 0.0f;
        if ((arg0->in_water != 0) && (arg0->extension->unk_21 == 0)) {
            if ((arg0->stunned == 0) && (arg0->animationId.uh != 0x262)) {
                limit = gActorPad->stick_x / 2;
            }
        } else if ((arg0->extension->currentAction == 2) || (arg0->extension->currentAction == 0x13) || (arg0->extension->currentAction == 0xA) ||
                   (arg0->extension->currentAction == 0x34)) {
            if (arg0->extension->aimState != 0) {
                f32 roll;
                s8 bank;
                roll = -arg0->extension->viewPitch;
                if ((arg0->extension->currentAction == 2) || (arg0->extension->currentAction == 0x13)) {
                    roll += 30.0f;
                } else {
                    roll = -roll;
                }
                bank = roll;
                limit = bank;
            } else {
                limit = gActorPad->stick_y / 2;
            }
        } else {
            if (arg0->disable_run != 0xFF) {
                s32 change;
                f32 leanChange;

                change = (s16) (heading - prevHeading);
                if ((arg0->heightAboveGround < 20.0f) && (arg0->xz_velocity < 1.5f)) {
                    limit = arg0->stickSpeed * 0.3f;
                } else {
                    limit = arg0->stickSpeed * 1.75f;
                    leanChange = change * 0.00390625f * 5.0f;
                    maxLean = fabsf(leanChange);
                    if (maxLean > 50.0f) {
                        maxLean = 50.0f;
                    }
                    if (maxLean < limit) {
                        limit = maxLean;
                    }
                    if (arg0->heightAboveGround > 30.0f) {
                        limit *= 0.6f;
                    }
                    if (change >= 0) {
                        limit = 0.0f - limit;
                    }
                }
            }
            if (((arg0->carriedActor != 0) && (gActors[gActorCurrent->carriedActor - 100].id != 0x57)) || (arg0->extension->aimState != 0) ||
                (gActorPad->button & 0x2000)) {
                limit = 0.0f;
            }
        }
        if (arg0->extension->environmentSuit != 0) {
            if (arg0->animationId.uh == 0x279) {
                if (arg0->disable_run == 0) {
                    if (gActorPad->button & 0x8000) {
                        arg0->gravity = 1.1f;
                    } else {
                        if (arg0->y_velocity > 0.0f) {
                            arg0->y_velocity *= 0.85f;
                        }
                        arg0->gravity = 2.5f;
                    }
                }
                if (arg0->heightAboveGround > 0.0f) {
                    arg0->roll += ((arg0->unk_54 * 4.0f) - arg0->roll) * 0.15f;
                    arg0->pitch = arg0->xz_velocity * 1.5f;
                }
                arg0->speedPercent = 0x3C;
                arg0->counter2 = 1;
                arg0->counter5 = 0xFF;
            }
            limit *= 0.6f;
            divisor = 12.0f;
        }
        if ((arg0->unk_110 == 2) || (arg0->animationId.uh == 0xCD)) {
            limit = -limit;
        }
        limit = (limit - arg0->unk_54) / (divisor / gActorTimeStep);
        if ((arg0->heightAboveGround < 30.0f) || (arg0->extension->environmentSuit != 0)) {
            if (((limit > 0.0f) && (((Game79F10ActorState *)arg0->extension)->unk_40 < 0.0f)) || ((limit < 0.0f) && (((Game79F10ActorState *)arg0->extension)->unk_40 > 0.0f))) {
                limit = 0.0f;
            } else if (fabsf(limit - ((Game79F10ActorState *)arg0->extension)->unk_40) > 2.0f) {
                if (limit > ((Game79F10ActorState *)arg0->extension)->unk_40) {
                    limit = ((Game79F10ActorState *)arg0->extension)->unk_40 + 2.0f;
                } else {
                    limit = ((Game79F10ActorState *)arg0->extension)->unk_40 - 2.0f;
                }
            }
        }
        ((Game79F10ActorState *)arg0->extension)->unk_40 = limit;
        if ((gPaused == 0) && (gFrameTimeDivisor == 0)) {
            arg0->unk_54 += limit;
        }
        if (speed != 0.0f) {
            if (heading != arg0->moveAngle) {
                s8 step;

                if (arg0->xz_velocity < 5.0f) {
                    step = 25;
                } else {
                    step = (64.0f - arg0->xz_velocity) * 0.25f;
                    if (arg0->extension->jumpStage >= 3) {
                        step++;
                    } else if (arg0->counter3 > 0) {
                        step = (51.0f - arg0->xz_velocity) / 13.0f;
                        if (arg0->y_velocity < -10.0f) {
                            step = 0;
                        }
                    }
                }
                slope = (heading - arg0->moveAngle) >> 8;
                side = slope & 0x80;
                if (slope >= 0x80) {
                    slope = -slope;
                }
                if (arg0->unk102 != 0) {
                    step = 5;
                } else if ((slope > 80) && !arg0->in_water && (arg0->extension->bitten <= 0) && (arg0->extension->drunkenness <= 0)) {
                    if ((arg0->extension->transport & 0xF) == 1) {
                        if (arg0->xz_velocity > 7.0f) {
                            step = 0;
                            arg0->xz_velocity -= 3.5f;
                        } else {
                            step = 6;
                        }
                    } else if (arg0->xz_velocity < 7.0f) {
                        if (arg0->xz_velocity > 3.0f) {
                            step = 12;
                            arg0->xz_velocity = 0.0f;
                            if ((arg0->counter5 >= 5) && (arg0->extension->actionStage != 1) && (arg0->extension->actionStage != 3)) {
                                arg0->counter5 = 4;
                            }
                        }
                    } else {
                        speed = 0.0f;
                        step = 0;
                        if (arg0->coastUpdates == 0) {
                            arg0->xz_velocity -= 2.0f;
                        }
                    }
                }
                step = (step * gActorTimeStepPercent) / 100;
                if (arg0->carriedActor >= 100) {
                    step = (step * 2) / 3;
                } else if (arg0->unk_110 != 0) {
                    step = 2;
                }
                if (arg0->in_water != 0) {
                    step /= 4;
                }
                if (arg0->extension->turn != 0) {
                    step = (arg0->extension->turn * gActorTimeStepPercent) / 100;
                }
                if (slope < step) {
                    step = slope;
                }
                if (side != 0) {
                    arg0->moveAngle -= (u32)step << 8;
                } else {
                    arg0->moveAngle += (u32)step << 8;
                }
            }
        }
        arg0->extension->turn = 0;
        if (arg0->unk_110 != 0) {
            turnMode = 0x10;
            if (arg0->unk_110 & 1) {
                heading = ((Game79F10ActorState *)arg0->extension)->unk_3E;
            } else {
                heading = ((Game79F10ActorState *)arg0->extension)->unk_3E ^ 0x8000;
            }
        } else if ((speed == 0.0f) || (arg0->in_water != 0) || (arg0->extension->environmentSuit != 0) || (arg0->heightAboveGround < 50.0f)) {
            heading = arg0->moveAngle;
        }
        slope = 0;
        if (arg0->extension->matrix_physics != 0) {
            heading = 0x4000;
            turnMode = 0x14;
        } else if ((arg0->extension->environmentSuit != 0) && (arg0->carriedActor == 0)) {
            f32 deltaX;
            Actor *target;
            target = actor_find_by_id(6);
            if (target != NULL) {
                distance = actor_distance_xz(target, arg0);
                if (distance < 600.0f) {
                    deltaX = target->x_position - arg0->x_position;
                    heading = math_heading(deltaX, arg0->z_position - target->z_position, 0);
                } else {
                    arg0->extension->turn = 5;
                }
            }
        }
        if (arg0->extension->strafeUpdates == 0) {
            slope = actor_turn_towards(arg0, turnMode, heading);
        }
        if ((slope > 90) && (arg0->xz_velocity > 12.0f) && (arg0->in_water == 0) && (arg0->counter3 == 0)) {
            speed = 0.0f;
        }
        if (arg0->moveAngle == arg0->facingAngle) {
            arg0->counter2 = 0;
        }
        accel = 0.0f;
        if ((arg0->extension->transport & 0xF) == 1) {
            if (arg0->extension->transportSurface != 0) {
                accel = 0.27f;
            } else {
                accel = 0.8f;
                if (arg0->extension->transport == 0x81) {
                    accel = 0.2f;
                }
            }
            limit = 0.65f;
        } else {
            limit = 2.5f;
            if (arg0->animationId.uh == 0x16) {
                limit = 3.2f;
                if (gActorPad->button & 0x2000) {
                    speed = 0.0f;
                }
            } else if (arg0->carriedActor != 0) {
                if (arg0->id == 0x13) {
                    limit = 0.75f;
                }
                accel = 0.75f;
            } else if (arg0->unk_110 != 0) {
                speed = 0.0f;
                limit = 2.0f;
            } else if (arg0->extension->bitten > 0) {
                accel = 4.0f;
            } else {
                accel = 1.0f;
            }
            if (arg0->extension->drunkenness > 0) {
                accel = 1.0f;
                limit = 2.0f;
            }
        }
        if (arg0->extension->matrix_physics != 0) {
            limit = 0.0f;
        }
        actor_approach_speed(speed, arg0, accel, limit, slope);
        player_choose_animation(arg0, gActorPad);
    } else {
        if (arg0->in_water != 0) {
            player_update_swimming(arg0, dip);
        }
        if (arg0->stunned != 0xFF) {
            player_update_context_action(arg0, gActorPad->button, gActorButtonsPressed, arg0->heightAboveGround, 0);
            arg0->unk_54 = 0.0f;
            arg0->disable_run = 0;
            arg0->counter5 = 0;
            if (((arg0->animationId.uh == 0xF1) || (arg0->animationId.uh == 0xF6)) && (arg0->heightAboveGround == 0.0f)) {
                arg0->y_velocity = 0.0f;
                arg0->gravity = 0.0f;
                arg0->noShoveFlags |= 0x01008000;
            }
            if (!(arg0->hitActionFlags & 1) && (arg0->xz_velocity < 2.0f) && (arg0->stunned < 210) &&
                (arg0->heightAboveGround < 10.0f) && (arg0->y_velocity < 0.5f)) {
                arg0->stunned = 1;
                arg0->actionPhaseTime = 1;
                arg0->actionPhase = 3;
            }
            actor_update_stunned((u8 *) arg0, 0.1f);
            if (arg0->hitActionFlags & 0x40) {
                f32 drop;

                drop = arg0->y_position - gHitPullOriginY;
                if (drop < 400.0f) {
                    f32 bounce;
                    f32 dropX;
                    f32 dropZ;
                    f32 dropY;

                    if (drop < 10.0f) {
                        drop = 10.0f;
                    }
                    arg0->moveAngle += (gActorTimeStepPercent * 0x1400) / 100;
                    bounce = (drop * 0.06f) + 6.0f;
                    arg0->y_velocity = bounce;
                    arg0->xz_velocity = 3.0f;
                    math_heading_offset(arg0->moveAngle, drop, 0.0f, &dropX, &dropZ, &dropY);
                    arg0->extension->pullX = dropX + gHitPullOriginX;
                    arg0->extension->pullZ = dropZ + gHitPullOriginZ;
                    arg0->extension->pullTicks = 2;
                } else {
                    arg0->hitActionFlags &= 0xFFBF;
                    arg0->xz_velocity = 30.0f;
                    arg0->y_velocity = 90.0f;
                    arg0->gravity = 4.0f;
                }
            }
            if (arg0->hitActionFlags & 0x80) {
                arg0->inputBlockTime = 0;
                arg0->immune = 0x5A;
                if ((arg0->heightAboveGround == 0.0f) && (arg0->y_velocity < 24.0f)) {
                    arg0->actionPhaseTime = 0;
                    if (arg0->hitActionFlags & 0x20) {
                        arg0->extension->bitten = 4000;
                    }
                }
                if (speed > 5.0f) {
                    f32 moveX;
                    f32 moveZ;
                    f32 moveY;

                    // RULE-EXCEPTION: eight compiler-deleted tests (maintainer ruling 2026-12-22, MATCH-PENDING): they
                    // have no ROM trace of their own. The ROM has no instruction for them and does not show their
                    // number, wording or position. They are here because the ROM keeps the address of gActorCameraYaw in a2
                    // from 0x1504E098 to 0x1504E33C. With bare address tests here, eight or nine give the ROM bytes;
                    // none, one to seven, ten and twelve do not, and neither do eight tests that read the value.
                    if (&gActorCameraYaw) {
                    }
                    if (&gActorCameraYaw) {
                    }
                    if (&gActorCameraYaw) {
                    }
                    if (&gActorCameraYaw) {
                    }
                    if (&gActorCameraYaw) {
                    }
                    if (&gActorCameraYaw) {
                    }
                    if (&gActorCameraYaw) {
                    }
                    if (&gActorCameraYaw) {
                    }
                    heading += gActorCameraYaw;
                    arg0->counter2 = 1;
                    actor_turn_towards(arg0, 6, heading);
                    math_heading_offset(heading, speed, 0.0f, &moveX, &moveZ, &moveY);
                    arg0->extraVelocity2X += (moveX - arg0->extraVelocity2X) * 0.1f;
                    arg0->extraVelocity2Z += (moveZ - arg0->extraVelocity2Z) * 0.1f;
                    arg0->moveAngle = arg0->facingAngle;
                }
            }
        }
    }
    if ((((Game79F10ActorState *)arg0->extension)->climbRopeId != 0) && (arg0->stunned == 0)) {
        s32 climbAnimation;
        f32 rate;
        f32 stickY;
        s16 stickX;
        f32 length;
        struct ClimbRopeLength *motion;

        stickX = gActorPad->stick_x;
        stickY = gActorPad->stick_y;
        arg0->extension->jumpStage = 0;
        arg0->unk_54 = 0.0f;
        arg0->disable_run = 0xFF;
        arg0->xz_velocity *= 0.95f;
        arg0->y_velocity = 0.0f;
        arg0->gravity = 0.0f;
        arg0->counter3 = 1;
        if ((arg0->camera != NULL) && (arg0->camera->movementMode == 0x100)) {
            stickY = 0.0f;
            stickX = 0;
        }
        rate = stickY;
        if ((stickY == 0.0f) || (stickY < -40.0f)) {
            rate = 40.0f;
            climbAnimation = 0xA4;
            if (stickY < -40.0f) {
                stickY *= 2.0f;
            }
        } else {
            climbAnimation = 0x16A;
            if (stickY > 0.0f) {
                climbAnimation = 0x98;
            } else {
                rate = -stickY;
            }
        }
        motion = ((Game79F10ActorState *)arg0->extension)->climbRope;
        length = motion->length;
        length = 0.08f / length;
        ((Game79F10ActorState *)arg0->extension)->ropeProgress += stickY * length * gActorTimeStep;
        if (((Game79F10ActorState *)arg0->extension)->ropeProgress > 1.0f) {
            ((Game79F10ActorState *)arg0->extension)->ropeProgress = 1.0f;
        } else if (((Game79F10ActorState *)arg0->extension)->ropeProgress < 0.0f) {
            rope_rider_release(arg0);
            arg0->gravity = 5.0f;
        }
        arg0->fallStartY = arg0->y_position;
        arg0->extension->noCollisionTicks = 8;
        arg0->moveAngle = arg0->facingAngle = arg0->targetAngle = arg0->moveAngle + ((stickX * gActorTimeStepPercent) / 5);
        actor_play_animation(arg0, (u16) climbAnimation, rate * 0.025f, 6.0f, 0.0f, 0.0f, 0);
    }
    if ((arg0->extension->climbZone != 0) && (arg0->stunned == 0) && (arg0->camera != NULL) && (arg0->camera->movementMode != 0x100)) {
        s32 index;
        Zone *point;
        f32 climb;

        climb = gActorPad->stick_y;
        index = (arg0->extension->climbZone & ~0x80) - 1;
        point = &gZones[index];
        if ((arg0->in_water != 0) && (arg0->y_position < arg0->waterY)) {
            ((Game79F10ActorState *)arg0->extension)->unk_96 = 8;
        }
        if (((Game79F10ActorState *)arg0->extension)->unk_96 != 0) {
            ((Game79F10ActorState *)arg0->extension)->unk_96--;
            climb = 60.0f;
        }
        arg0->extension->pullX = point->x;
        arg0->extension->pullZ = point->z;
        arg0->extension->pullTicks = 0xA;
        arg0->extension->jumpStage = 0;
        arg0->xz_velocity = 0.0f;
        arg0->unk_54 = 0.0f;
        arg0->disable_run = 0xFF;
        arg0->gravity = 0.0f;
        arg0->counter3 = 1;
        arg0->counter2 = 1;
        arg0->moveAngle = (s32) (point->yaw * 182.04445f) - 0x4000;
        arg0->y_velocity = climb * 0.14f;
        if (arg0->extension->climbFromTop != 0) {
            arg0->y_velocity = 0.0f;
        }
        arg0->fallStartY = arg0->y_position;
        arg0->extension->noCollisionTicks = 8;
    }
    if (arg0->extension->liftMode == 0) {
        actor_move(arg0);
        if (arg0->extension->pullTicks > 0) {
            arg0->extension->pullTicks -= gFrameSteps;
            arg0->x_position += (arg0->extension->pullX - arg0->x_position) * 0.2f;
            arg0->z_position += (arg0->extension->pullZ - arg0->z_position) * 0.2f;
        }
        cutscene_move_actor(arg0, 0, -1);
        actor_apply_gravity(arg0);
        actor_collide_with_actors(arg0, gDebugActorIndex);
        if ((gPushActorIndex != 0) && (arg0->extension->drunkenness <= 0) && (arg0->carriedActor == 0)) {
            u16 angle;

            angle = math_heading(gActors[gPushActorIndex].x_position - arg0->x_position,
                                 arg0->z_position - gActors[gPushActorIndex].z_position, 0);
            if ((arg0->heightAboveGround == 0.0f) && (speed > 15.0f) &&
                 ((gPlayerMoveHeading - angle - 0x4000) & 0x8000)) {
                f32 offsetX;
                f32 offsetZ;
                f32 offsetY;
                f32 blend;
                u8 follow;

                // RULE-EXCEPTION: second spelling of 0.1f, see the note at speed above.
                blend = 0.1;
                follow = 1;
                if (gActors[gPushActorIndex].id == 0x61) {
                    if (arg0->animationId.uh == 0x7A) {
                        u16 quarter;

                        quarter = (arg0->moveAngle - gActors[gPushActorIndex].facingAngle + 0x2000) & 0xC000;
                        if (quarter & 0x4000) {
                            gActors[gPushActorIndex].scriptCommand = 0;
                            // RULE-EXCEPTION: value-neutral cast, the store is made through a signed byte; with the plain u8 store the
                            // compiler picks other registers (first at object offset 0x638, a0 not a2) and the unit listing differs by 72 diff lines.
                            *(s8 *)&gActors[gPushActorIndex].scriptKey = 2;
                            gActors[gPushActorIndex].moveAngle = gActors[gPushActorIndex].facingAngle + quarter;
                            arg0->moveAngle = gActors[gPushActorIndex].moveAngle;
                            arg0->extension->turn = 1;
                            arg0->unk_54 *= 0.4f;
                        }
                    }
                } else {
                    f32 push;
                    f32 gain;

                    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): offsetX holds the
                    // height difference, the reach, the X offset math_heading_offset writes and the push speed; offsetZ holds
                    // the followed actor's speed, then the Z offset. The ROM shows both homes: it stores the first
                    // values to 0xD8(sp) at 0x1504F888, 0x1504F89C and 0x1504F8C8 and to 0xD4(sp) at
                    // 0x1504F918-0x1504F924, the slots it reads the two offsets from below.
                    push = 0.3f;
                    gain = 0.5f;
                    offsetX = fabsf(arg0->y_position - gActors[gPushActorIndex].y_position);
                    if (offsetX > 30.0f) {
                        offsetX = 30.0f;
                    }
                    offsetX = (2.0f * gActors[gPushActorIndex].collisionRadius) - offsetX;
                    arg0->unk_54 *= 0.6f;
                    arg0->xz_velocity = gActors[gPushActorIndex].stickSpeed;
                    if (gActors[gPushActorIndex].stickSpeed < gActors[gPushActorIndex].xz_velocity) {
                        offsetZ = gActors[gPushActorIndex].xz_velocity;
                    } else {
                        offsetZ = gActors[gPushActorIndex].stickSpeed;
                    }
                    arg0->extension->turn = (32.0f - offsetZ) * 0.125f;
                    if (gActors[gPushActorIndex].id == 0x34) {
                        if (gActors[gPushActorIndex].scriptState != 1) {
                            follow = 0;
                        }
                        animation = 0x23;
                        arg0->extension->turn = 2;
                        blend = 0.3f;
                        if (arg0->xz_velocity > 5.0f) {
                            blend = 0.6f;
                        }
                    } else {
                        animation = 0x18;
                    }
                    if ((animation != arg0->animationId.uh) && (gActors[gPushActorIndex].id != 0x17)) {
                        gActorEventParameter = -0xF7FED5;
                        actor_event_play_channel1_to_1800();
                    }
                    if (gActors[gPushActorIndex].unk224 != 0) {
                        push = gActors[gPushActorIndex].unk224 * 0.01f;
                    }
                    if (follow != 0) {
                        math_heading_offset(arg0->moveAngle, offsetX, 0.0f, &offsetX, &offsetZ, &offsetY);
                        arg0->x_position += (gActors[gPushActorIndex].x_position - offsetX +
                                            gActors[gPushActorIndex].unk_BC - arg0->x_position) * blend;
                        arg0->z_position += (gActors[gPushActorIndex].z_position - offsetZ +
                                            gActors[gPushActorIndex].unk148 - arg0->z_position) * blend;
                        gActors[gPushActorIndex].moveAngle = arg0->moveAngle;
                    }
                    gActors[gPushActorIndex].unk87 = 1;
                    offsetX = arg0->stickSpeed * push;
                    if (gActors[gPushActorIndex].id == 0x25) {
                        offsetX = arg0->stickSpeed * 0.6f;
                        arg0->xz_velocity += 2.0f;
                        gain = 1.0f;
                        arg0->extension->turn += 3;
                    }
                    if (gActors[gPushActorIndex].id != 0x34) {
                        if (gActors[gPushActorIndex].xz_velocity < offsetX) {
                            gActors[gPushActorIndex].xz_velocity += gain * gFrameTimeStep;
                        }
                    } else {
                        arg0->xz_velocity = gActors[gPushActorIndex].xz_velocity;
                    }
                }
            }
        }
    }
    if ((gMultiplayer != 0) && (gActorTouchMask != 0) && (arg0->extension->onFire != 0)) {
        actor_burn_touching_players(arg0);
    }
    arg0->yaw = (arg0->facingAngle + 0x4000) * 0.005493164f;
    cutscene_move_actor(arg0, 0, -1);
    startX = arg0->x_position;
    startZ = arg0->z_position;
    if (!(arg0->noShoveFlags & 0x8000)) {
        f32 ground;
        f32 margin;

        actor_keep_in_zone_set(arg0, arg0->zoneSetId);
        if (arg0->movementControl & 0x100000) {
            ceiling = 30000.0f;
        } else {
            ceiling = arg0->old_y_position;
        }
        if ((arg0->waterY != -10000.0f) || !(arg0->noShoveFlags & 2) ||
            (collision_triangle_height(arg0->x_position, arg0->z_position, (s32)arg0->groundTriangle,
                arg0->groundVertices, &ground) == 0)) {
            collision_query_ground_with_fallback_mode(&arg0->groundTriangle, arg0->groundVertices, &ground,
                                            &arg0->waterY, (s32 *)&arg0->groundMaterial,
                          (s16 *)&arg0->groundLayer, arg0->x_position, arg0->y_position, arg0->z_position, ceiling, 0, arg0, -10000.0f,
                          arg0->y_position, arg0->noShoveFlags & 0x04000000);
            if (arg0->waterY < arg0->minWaterY) {
                arg0->waterY = arg0->minWaterY;
            }
        }
        if (arg0->y_position < ground) {
            margin = 30.0f;
        } else {
            margin = 15.0f;
        }
        if ((arg0->noShoveFlags & 4) && (arg0->extension->noCollisionTicks <= 0) &&
             (arg0->extension->liftMode == 0) && (arg0->unk137 == 0) &&
            (arg0->parentIndexPlusOne == 0) && ((arg0->extension->computerControlled == 0) || (arg0->x_position != arg0->old_x_position) ||
                                    (arg0->y_position != arg0->old_y_position) || (arg0->z_position != arg0->old_z_position))) {
            if (arg0->noShoveFlags & 0x08000000) {
                gCollisionExtraPushTest = 1;
            }
            if (arg0->extension->transport == 2) {
                gCollisionSkipMoveLimit = 1;
            }
            actor_collide_with_triangles(arg0->old_x_position, arg0->old_y_position, arg0->old_z_position, arg0, 1, 1);
            gCollisionSkipMoveLimit = 0;
            gCollisionExtraPushTest = 0;
        } else {
            gLedgeAheadY = gLedgeBehindY = -32768.0f;
        }
        if ((startX != arg0->x_position) || (startZ != arg0->z_position)) {
            u16 angle;
            u16 difference;
            u16 turn;
            u16 deflect;

            arg0->movementControl |= 0x10000;
            if ((arg0->waterY != -10000.0f) || (ground != -10000.0f) || !(arg0->noShoveFlags & 2) ||
                (collision_triangle_height(arg0->x_position, arg0->z_position, (s32)arg0->groundTriangle,
                    arg0->groundVertices, &ground) == 0)) {
                collision_query_ground_with_fallback_mode(&arg0->groundTriangle, arg0->groundVertices, &ground,
                                                &arg0->waterY, (s32 *)&arg0->groundMaterial,
                              (s16 *)&arg0->groundLayer, arg0->x_position, arg0->y_position, arg0->z_position, ceiling, 0, arg0, -10000.0f,
                              arg0->y_position, arg0->noShoveFlags & 0x04000000);
                if (arg0->waterY < arg0->minWaterY) {
                    arg0->waterY = arg0->minWaterY;
                }
            }
            angle = math_heading(arg0->x_position - startX, startZ - arg0->z_position, 0);
            difference = arg0->moveAngle - angle;
            if (arg0->extension->transport == 2) {
                if ((difference > 0x1E00) && (difference < 0xE200)) {
                    turn = arg0->moveAngle - angle - 0x8000;
                    if (turn & 0x8000) {
                        deflect = (turn >> 2) + 0x9800;
                    } else {
                        deflect = (turn >> 2) + 0x2800;
                    }
                    arg0->moveAngle = angle - deflect;
                    if (arg0->extension->cameraJolt <= 0) {
                        if ((arg0->health == 1) || ((difference > 0x5E00) && (difference < 0xA200))) {
                            arg0->health = 0;
                            actor_explode_into_fragments(arg0, 0xFF, 1);
                            player_die(arg0, 8);
                        } else if (arg0->health != 0) {
                            if (gMultiplayer == 0) {
                                gActorEventParameter = -0xFDFE2A;
                                actor_event_play_channel1_to_4000();
                            }
                            arg0->health -= 1;
                        }
                        arg0->extension->cameraJolt = 0x14;
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM
                        // shows no test here, but it saves difference to 0x58(sp) before the calls above (0x150501D8,
                        // 0x1505021C) and never reads it back, so some later use was deleted. Its wording is a guess
                        // (a comparison or a mask of difference gives the same bytes, a bare `if (difference)` does
                        // not); without it both stores are missing and the function is 8 bytes short.
                        if (difference != 0) {
                        }
                    }
                }
                if (arg0->xz_velocity > 30.0f) {
                    arg0->xz_velocity *= 0.7f;
                    arg0->disable_run = 0xC;
                }
                if ((arg0->health != 0) && (sound_actor_channel2_is_playing(arg0) == 0)) {
                    gActorEventParameter = -0xF7FCF6;
                    actor_event_play_channel2_to_1800();
                }
            } else if (arg0->in_water == 0) {
                if (arg0->heightAboveGround > 60.0f) {
                    if ((difference > 0x5E00) && (difference < 0xA200) && (arg0->in_water != 100) && (arg0->xz_velocity > 14.0f)) {
                        arg0->xz_velocity = 14.0f;
                    }
                } else if ((arg0->extension->environmentSuit == 0) && (arg0->extension->strafing == 0) && (arg0->carriedActor == 0) &&
                           (difference > 0x5E00) && (difference < 0xA200) &&
                           ((arg0->xz_velocity > 10.0f) || ((arg0->extension->duckTilt == 0) && (arg0->xz_velocity > 2.0f)))) {
                    if (arg0->xz_velocity > 14.0f) {
                        arg0->xz_velocity = 14.0f;
                    }
                    if (!arg0->extension->transport && (arg0->extension->actionStage == 0)) {
                        animation = 0x7A;
                        if ((arg0->counter3 == 0) && (arg0->counter5 == 0)) {
                            arg0->yaw = (angle - 0x4000) * 0.005493164f;
                        }
                    }
                }
            }
        }
        gSlideClass = (arg0->groundMaterial >> 28) & 7;
        if (gSlideClass >= 7) {
            gSlideClass = 0;
        }
        arg0->groundY = ground;
        arg0->extension->transportSurface = 0;
        if ((arg0->extension->transport & 0xF) == 1) {
            if (arg0->gravity < 1.0f) {
                arg0->gravity = 5.0f;
            }
            if ((ground + 45.0f) < arg0->waterY) {
                arg0->extension->transportSurface = 1;
                margin = 0.0f;
            }
        } else if (arg0->extension->transport == 2) {
            if (ground == -10000.0f) {
                arg0->health = 0;
                actor_explode_into_fragments(arg0, 0xFF, 1);
                player_die(arg0, 8);
            }
            if (arg0->extension->unk_50 <= 0) {
                actor_hover_above_ground(arg0);
            }
            arg0->rootOffsetY = 0x1E;
            arg0->targetRootOffsetY = arg0->rootOffsetY;
            if ((gFrameTicks < arg0->extension->matchItemCharge) && (arg0->health != 0)) {
                arg0->extension->matchItemCharge -= gFrameTicks;
                arg0->xz_velocity = 254.0f;
            } else {
                arg0->extension->matchItemCharge = 0;
            }
            if ((arg0->extension->pressedButtons & 0x2000) && (arg0->health != 0)) {
                race_use_item((u8 *) arg0, arg0->extension->availableAction & 0x7F);
            }
        }
        if ((arg0->y_position < (ground + margin)) && (arg0->y_velocity < 0.0f) && ((margin > 20.0f) || (arg0->heightAboveGround == 0.0f))) {
            arg0->y_position = ground - 1.0f;
        }
        if ((arg0->extension->transport == 2) || (arg0->extension->matrix_physics != 0)) {
            actor_update_landing(arg0, arg0->groundY);
        } else {
            player_update_landing(arg0, arg0->groundY);
        }
        if (arg0->extension->climbZone != 0) {
            arg0->pitch = 0.0f;
            if ((arg0->stunned == 0) && (arg0->camera != NULL) && (arg0->camera->movementMode != 0x100)) {
                s32 index;
                s32 climbAnimation;
                Zone *point;
                f32 climb;
                f32 top;
                f32 edge;
                f32 rate;

                climb = gActorPad->stick_y;
                index = (arg0->extension->climbZone & ~0x80) - 1;
                point = &gZones[index];
                if (((Game79F10ActorState *)arg0->extension)->unk_96 != 0) {
                    climb = 60.0f;
                }
                top = point->y + point->height;
                rate = climb * 0.025f;
                arg0->fallStartY = arg0->y_position;
                if (arg0->extension->climbFromTop != 0) {
                    arg0->counter5 = 0xFF;
                    arg0->disable_run = 0xC;
                    rate = 1.0f;
                    arg0->movementAnimationFlags |= 0x20;
                    climbAnimation = 0x31A;
                } else {
                    if ((arg0->y_position >= top) && (climb >= 0.0f)) {
                        rate = 1.0f;
                        climbAnimation = 0x206;
                    } else {
                        climbAnimation = 0x297;
                        if (climb >= 0.0f) {
                            climbAnimation = 0x193;
                        } else {
                            rate = -rate;
                        }
                    }
                    arg0->groundMaterial &= ~0x1F;
                    if (gLevel == LEVEL_W2_WARBOSS) {
                        arg0->groundMaterial |= 9;
                    } else {
                        arg0->groundMaterial |= 3;
                    }
                    edge = top - 80.0f;
                    if (arg0->y_position >= edge) {
                        if (!(arg0->extension->climbZone & 0x80)) {
                            arg0->unk137 = 2;
                            rate = 3.0f;
                            climbAnimation = 0x262;
                            arg0->extension->climbZone = 0;
                        } else if (arg0->y_position >= top) {
                            rate = 1.0f;
                            climbAnimation = 0x206;
                            arg0->y_velocity = 0.0f;
                            arg0->y_position = top;
                        }
                    } else if (arg0->y_position < point->y) {
                        arg0->disable_run = 0;
                        arg0->extension->climbZone = 0;
                        arg0->gravity = 4.0f;
                    }
                    if ((arg0->extension->climbZone == 0) && (arg0->in_water != 0)) {
                        arg0->gravity = 0.0f;
                    }
                }
                if (climbAnimation != -1) {
                    actor_play_animation(arg0, (u16) climbAnimation, rate, 6.0f, 0.0f, 0.0f, 0);
                }
            }
            if ((arg0->heightAboveGround == 0.0f) && (arg0->extension->climbFromTop == 0)) {
                arg0->extension->climbZone = 0;
                arg0->disable_run = 6;
                arg0->gravity = 4.0f;
            }
        }
    }
    if ((arg0->heightAboveGround == 0.0f) && (arg0->extension->transport != 2) && (arg0->health != 0) && ((arg0->groundMaterial & 0x1F) == 0xE)) {
        actor_take_hit(arg0, 1, arg0->facingAngle, -1);
        arg0->hitActionFlags |= 0x80;
    }
    if ((arg0->groundY < -9000.0f) && (arg0->y_velocity < -120.0f)) {
        arg0->extension->overEdge += gFrameSteps;
        if (arg0->extension->overEdge > 35) {
            actor_event_lose_life();
        }
    } else {
        arg0->extension->overEdge = 0;
    }
    player_update_slide_and_tilt(arg0, startX, startZ, heading);
    if (!arg0->extension->transport) {
        if ((arg0->heightAboveGround > 5.0f) && (arg0->unk137 == 0) && (arg0->disable_run == 0) && (arg0->extension->currentAction == 0) &&
            (arg0->extension->environmentSuit == 0) && (arg0->stunned == 0) && (arg0->extension->bitten == 0) && (arg0->in_water == 0) &&
            (arg0->carriedActor == 0) && (arg0->groundY != -10000.0f) && (arg0->health != 0) && (arg0->extension->drunkenness == 0) &&
            (arg0->extension->transport == 0) && (arg0->unk_110 == 0) && ((arg0->fallStartY - arg0->y_position) < 450.0f)) {
            s16 ledgeAngle;
            s32 ledge;
            f32 ledgeY;

            ledge = 0;
            if (gLedgeAheadY != -32768.0f) {
                ledgeAngle = ((arg0->yaw + gLedgeAheadAngle) - 90.0f) / 1.40625f;
                ledgeY = gLedgeAheadY;
                ledge = 1;
            } else if ((gLedgeBehindY != -32768.0f) && (arg0->xz_velocity < 10.0f)) {
                ledgeAngle = (arg0->yaw + gLedgeBehindAngle + 90.0f) / 1.40625f;
                ledgeY = gLedgeBehindY;
                ledge = 2;
            }
            if (ledge != 0) {
                arg0->moveAngle = (u32)ledgeAngle << 8;
                arg0->facingAngle = arg0->moveAngle;
                arg0->y_position = ledgeY - 25.0f;
                arg0->x_position = gLedgeHangX;
                arg0->z_position = gLedgeHangZ;
                ((Game79F10ActorState *)arg0->extension)->unk_53 = 1;
                arg0->extension->jumpGraceUpdates = 0;
                arg0->disable_run = 0xFF;
                arg0->unk137 = 1;
                arg0->counter3 = 1;
                arg0->xz_velocity = 0.0f;
                arg0->y_velocity = 0.0f;
                arg0->gravity = 0.0f;
                arg0->fallStartY = arg0->y_position;
                actor_play_animation(arg0, 0x42, 1.0f, 1.0f, 0.0f, 0.0f, 0);
                arg0->extension->cameraJolt = 0xC;
            }
        }
        if ((arg0->y_velocity < 5.0f) && (arg0->waterY != -10000.0f) && (arg0->y_position < (arg0->waterY - 60.0f)) && (arg0->in_water != 1)) {
            f32 splash;

            splash = 4.0f;
            arg0->extension->jumpGraceUpdates = 0;
            arg0->extension->jumpStage = 0;
            arg0->in_water = 1;
            arg0->extraVelocityX = 0.0f;
            arg0->extraVelocityZ = 0.0f;
            arg0->unk_162 = 0;
            arg0->fallStartY = arg0->y_position;
            arg0->xz_velocity *= 0.5f;
            arg0->moveAngle = arg0->facingAngle;
            ((Game79F10ActorState *)arg0->extension)->unk_22 = 0;
            if (gLevelStartKind == 0) {
                arg0->extension->unk_21 = 1;
                arg0->airUsedTicks = 0;
            }
            if ((((Game79F10ActorState *)arg0->extension)->unk_20 & 1) && (gMultiplayer == 0)) {
                actor_add_attachment_set((s32) arg0, 0x38, 0.0f, 0);
            }
            if (arg0->unk_110 == 2) {
                arg0->facingAngle = arg0->moveAngle ^= 0x8000;
                arg0->xz_velocity = 20.0f;
                arg0->pitch = -30.0f;
            }
            arg0->unk_110 = 0;
            if ((arg0->animationId.uh == 0x3C) || (arg0->animationId.uh == 0x3B)) {
                splash = 0.0f;
                arg0->y_velocity *= 0.5f;
                arg0->gravity = -2.4f;
                arg0->pitch = 89.0f;
            } else {
                arg0->y_velocity *= 0.4f;
                arg0->gravity = -3.0f;
            }
            arg0->stunned = 0;
            arg0->target_speed = 0.0f;
            arg0->counter3 = 0;
            arg0->unkA9 = 0;
            if ((arg0->extension->climbZone == 0) && (arg0->health != 0)) {
                actor_event_play_animation(0xD1, 2.0f, splash);
                arg0->disable_run = 0;
            }
            if (arg0->health == 0) {
                arg0->disable_run = 0xFF;
                player_die(arg0, 4);
                arg0->stunned = 0xFF;
            }
        }
    }
    actor_approach_root_offset(arg0, 1);
    if (arg0->rootOffsetY < -93) {
        arg0->health = 0;
        player_die(arg0, 3);
    }
    if (arg0->attackMoveIndexPlusOne != 0) {
        actor_test_attack(arg0, gDebugActorIndex);
    }
    if (arg0->groundedUpdates > 8) {
        arg0->counter2 = 1;
    }
    if (arg0->counter5 != 0) {
        if (arg0->counter5 != 0xFF) {
            if (gFrameSteps >= arg0->counter5) {
                arg0->counter5 = 0;
            } else {
                arg0->counter5 -= gFrameSteps;
            }
        }
        if ((arg0->animationId.uh == 0x36) || (arg0->animationId.uh == 0x19D)) {
            if ((arg0->xz_velocity > 8.0f) && (arg0->disable_run == 0)) {
                arg0->counter5 = 0;
                speed = arg0->xz_velocity;
            }
        }
    } else {
        arg0->speedPercent = 0;
    }
    if (arg0->unkA8 != 0) {
        arg0->unkA8--;
    }
    if (arg0->unk102 != 0) {
        arg0->unk102--;
        arg0->gravity = 5.0f;
        if (arg0->unk102 == 0) {
            animation_end_play_38();
        }
    }
    if ((arg0->movementAnimationFlags & 1) && (arg0->extension->currentAction == 0) &&
         (arg0->extension->actionStage != 1) && (arg0->extension->actionStage != 3) &&
        (arg0->in_water == 0) && (arg0->stunned == 0) && (gPlayerBlockZMovement == 0) &&
        ((arg0->disable_run == 0) || (arg0->animationId.uh == 0x279)) &&
        (arg0->extension->drunkenness <= 0) && (arg0->heightAboveGround == 0.0f) && (gActorPad->button & 0x2000)) {
        arg0->counter3 = 0;
        arg0->counter5 = 0;
        arg0->movementAnimationFlags &= 0xFE;
        arg0->moveAngle = arg0->facingAngle;
    }
    if (((arg0->fallStartY - arg0->y_position) > 600.0f) && (arg0->extension->deathStage == 0) && (arg0->extension->actionStage != 1) &&
        (arg0->extension->actionStage != 3) && (arg0->waterY == -10000.0f) && (arg0->animationId.uh != 0x101) && (arg0->in_water == 0)) {
        if (arg0->animationId.uh != 0xCF) {
            s32 sound;

            sound = 0x2007E5;
            if (actor_event_resolve_sound(arg0, &sound, 1) != 0) {
                actor_play_sound(sound, arg0);
            }
        }
        arg0->extension->jumpStage = 0;
        actor_play_animation(arg0, 0xCF, 1.0f, 2.0f, 0.0f, 0.0f, 0);
        arg0->counter5 = 0xC8;
    }
    arg0->extension->duckTilt = 0;
    player_update_movement_animation((u8 *) arg0, animation, speed);
    {
        f32 dx;
        f32 dz;

        dx = arg0->x_position - arg0->old_x_position;
        dz = arg0->z_position - arg0->old_z_position;
        ((Game79F10ActorState *)arg0->extension)->unk_0 = 2.0f * sqrtf((dx * dx) + (dz * dz));
        arg0->extension->walkAttributes = 0;
        if ((arg0->extension->computerControlled != 0) || (inputBlocked != 0)) {
            *gActorPad = savedInput;
        }
        arg0->extension->previousButtons = heldButtons;
    }
}

void collision_get_slope_direction(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 actor_slope_angles(Actor *, f32, f32, f32 *, f32);
void math_approach_xz(f32, f32, f32, f32 *, f32 *);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf, sqrtf)

/* Tilts an actor standing on a surface: samples the surface slope, eases the
 * actor's pitch and roll toward it, then turns the clamped slope into the
 * push extraVelocityX/extraVelocityZ. Two constants are written in two ways because the ROM
 * keeps them apart: 0.7 has a separate pool word for gain (0x800992D8) and for
 * rise (0x800992E0), and the 1 compared with |x| and |z| stays in $f16 while
 * the 1.0f stored to x and z is built again. Equal spellings merge them; which
 * use had which spelling is not known. */
void actor_apply_ground_slope(Actor *actor) {
    f32 x;
    f32 z;
    f32 normalX;
    f32 normalZ;
    f32 length;

    if (actor->heightAboveGround <= 0.0f) {
        f32 roll;
        f32 gain;
        f32 damping;
        f32 scale;
        f32 rise;
        u32 tilt;

        gain = 0.7f;
        damping = 0.3f;
        scale = 35.0f;
        rise = 0.7;
        if (actor->id == 0x28 || actor->id == 0x77) {
            gain = 0.9f;
            damping = 0.2f;
            scale = 7.0f;
            rise = 0.6f;
        }
        collision_get_slope_direction(actor->groundTriangle, actor->groundVertices, &normalX, &normalZ, &length, &x,
                                      &z);
        if (actor->noShoveFlags & 0x100000) {
            f32 pitch;

            collision_get_slope_direction(actor->groundTriangle, actor->groundVertices, &normalX, &normalZ, &length,
                                          &x, &z);
            roll = actor_slope_angles(actor, x, z, &pitch, 50.0f);
            pitch *= gain;
            actor->pitch += (pitch - actor->pitch) * damping;
            actor->roll += (roll * gain - actor->roll) * damping;
        }
        if (!(actor->noShoveFlags & 0x80000)) {
            return;
        }
        tilt = actor->unk226;
        if (tilt != 0) {
            scale = tilt;
        }
        if (fabsf(x) < 0.09f && fabsf(z) < 0.09f) {
            x = 0.0f;
            length = 0.2f;
            z = 0.0f;
        } else {
            s32 clamped;

            clamped = 0;
            if (fabsf(x) > 1) {
                if (x < 0.0f) {
                    x = -1.0f;
                } else {
                    x = 1.0f;
                }
                clamped = 1;
            }
            if (fabsf(z) > 1) {
                if (z < 0.0f) {
                    z = -1.0f;
                } else {
                    z = 1.0f;
                }
                clamped = 1;
            }
            if (clamped && actor->id == 0x77) {
                if (actor->xz_velocity > 15.0f) {
                    actor->xz_velocity *= 0.8f;
                }
                if (actor->disable_run < 8) {
                    actor->disable_run = 6;
                }
            }
            length = sqrtf(x * x + z * z);
            x *= scale;
            z *= scale;
            length = length * rise + 0.05f;
        }
    } else {
        x = 0.0f;
        length = 0.1f;
        z = 0.0f;
    }
    math_approach_xz(-x, -z, length, &actor->extraVelocityX, &actor->extraVelocityZ);
}
u16 math_heading(f32, f32, s32);
// RULE-EXCEPTION: prototype, the callee definition (game_83300) takes u16 arg1 (lhu a3,78(sp) reload at 0x1505E65C).
// player_update_slide_and_tilt passes anim un-narrowed (li a1,0xD0/0x101 then jal).
// A u16 prototype here scores 1520 and u16 anim scores 769.
void actor_play_animation(void *, s32, f32, f32, f32, f32, s32);
void actor_event_play_channel1_to_1800(void);
void race_entry_turn_to_middle(s32, Actor *);

void player_update_slide_and_tilt(Actor *actor, f32 startX, f32 startZ, u16 heading) {
    f32 x;
    f32 z;
    f32 rate;
    f32 height;
    u8 flag;

    x = 0.0f;
    flag = 0;
    rate = 0.2f;
    height = actor->heightAboveGround;
    z = 0.0f;
    if (actor->in_water == 0) {
        s32 prev;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 dist;
        f32 nx;
        f32 nz;
        f32 len;
        s32 angle;
        f32 speed;
        s32 kind;
        f32 bonus;
        s32 anim;
        u16 dir;
        s32 cur;

        prev = actor->unk_162;
        nx = 0.0f;
        nz = 0.0f;
        len = 3.0f;
        if (actor->extension->transport == 2) {
            collision_get_slope_direction(actor->groundTriangle, actor->groundVertices, &nx, &nz, &len, &x, &z);
            if (1.4f < x * x + z * z && x * x + z * z < 1000.0f) {
                actor->disable_jump = 6;
                if (height < 80.0f && actor->disable_run == 0) {
                    race_entry_turn_to_middle(gDebugActorIndex, actor);
                }
            }
            if (height >= 0.0f) {
                nx = 0.0f;
                nz = 0.0f;
                x = 0.0f;
                z = 0.0f;
                len = 3.0f;
            }
        } else if ((height <= 0.0f || actor->unk_110 != 0) && ((Game79F10ActorState *)actor->extension)->unk_4F == 0) {
            collision_get_slope_direction(NULL, actor->groundVertices, &nx, &nz, &len, &x, &z);
        }
        if (actor->extension->transport == 0 && actor->extension->computerControlled == 0 &&
            ((gSlideClass == 0 && (x * x + z * z > 1.0f || ((actor->groundMaterial >> 12) & 0xF) == 4)) ||
             (gSlideClass != 0 && ((Game79F10ActorState *)actor->extension)->unk_17 != 0)) &&
            ((actor->groundMaterial >> 12) & 0xF) != 3) {
            gSlideClass = 1;
            flag = 1;
        }
        if (actor->platformIndexPlusOne != 0) {
            kind = gActors[actor->platformIndexPlusOne - 1].id;
        } else {
            kind = -1;
        }
        if (gSlideClass == 0) {
            nx = 0.0f;
            nz = 0.0f;
            len = 3.0f;
        }
        switch (kind) {
            case 8:
                flag = 0;
                break;
            case 0x49:
                flag = 0;
                break;
        }
        if (gSlideClass != 0 && actor->heightAboveGround < 5.0f && actor->unk_110 != 0) {
            actor->unk_162 = 1;
            if (actor->disable_run != 0xFE) {
                actor->disable_run = gFrameSteps + 1;
            }
        } else {
            actor->unk_162 = 0;
        }
        dx = startX - actor->old_x_position;
        dy = actor->y_position - actor->old_y_position;
        dz = startZ - actor->old_z_position;
        dist = 2.0f * sqrtf(dx * dx + dy * dy + dz * dz) * gFrameTimeStepInverse;
        cur = actor->unk_162;
        if (cur != prev) {
            if (cur != 0) {
                actor->extraVelocityX = dx * gFrameTimeStepInverse;
                actor->extraVelocityZ = dz * gFrameTimeStepInverse;
                actor->xz_velocity = 0.0f;
            } else {
                actor->xz_velocity = dist;
                if (dist < 22.0f) {
                    actor->xz_velocity = 22.0f;
                }
                // RULE-EXCEPTION: redundant mask, the compiler deletes the AND but its temp keeps the reference temp ring from 0x1505195C (lbu $t9,0x110($s0), not $t8); without it 745; & 0xFFFF also scores 0
                if ((actor->unk_110 & 0xFF) == 3) {
                    actor->unk_110 = 0;
                    if (actor->disable_run != 0xFE) {
                        actor->disable_run = 0;
                    }
                    actor->xz_velocity = 17.9f;
                }
                actor->moveAngle = math_heading(startX - actor->old_x_position, actor->old_z_position - startZ, 0);
                actor->extraVelocityX = 0.0f;
                actor->extraVelocityZ = 0.0f;
                actor->extraVelocity2X = 0.0f;
                actor->extraVelocity2Z = 0.0f;
            }
        }
        if (gSlideClass != 0 && actor->heightAboveGround < 5.0f) {
            speed = 1.0f;
            actor->disable_jump = gFrameSteps + 8;
            actor->slideHeading = math_heading(-nx, nz, 0);
            angle = math_heading(actor->x_position - actor->old_x_position,
                                 actor->old_z_position - actor->z_position, 0);
            gSlideClass = 1;
            if (actor->unk_110 == 0) {
                len = gSlideStartSpeed[gSlideClass];
                if ((u8)(((s32)(actor->slideHeading - angle) >> 8) + 0x30) < 0x60) {
                    if (actor->stickSpeed > 8.0f) {
                        dir = heading;
                    } else {
                        dir = actor->facingAngle;
                    }
                    if (flag != 0) {
                        actor->unk_110 = 3;
                        anim = 0x28E;
                        speed = 2.0f;
                    } else {
                        anim = 0xD0;
                        if ((u8)(((s32)(actor->slideHeading - dir) >> 8) + 0x58) < 0xB0) {
                            actor->unk_110 = 1;
                            anim = 0x101;
                        } else {
                            actor->unk_110 = 2;
                        }
                    }
                    if (actor->stunned == 0 && actor->carriedActor == 0 && actor->disable_run != 0xFF &&
                         actor->counter5 < 0xFA &&
                        actor->extension->actionStage != 1 && actor->extension->actionStage != 3 &&
                        actor->extension->deathStage == 0 && actor->extension->grenadeThrowStage == 0) {
                        actor_play_animation(actor, anim, speed, 6.0f, 0.0f, 0.0f, 0);
                    }
                }
            } else {
                len = gSlideContinueSpeed[gSlideClass];
            }
        }
        math_approach_xz(-nx, -nz, len, &actor->extraVelocityX, &actor->extraVelocityZ);
        actor->extraVelocity2X += (0.0f - actor->extraVelocity2X) * 0.15f;
        actor->extraVelocity2Z += (0.0f - actor->extraVelocity2Z) * 0.15f;
        if (actor->unk_110 != 0) {
            ((Game79F10ActorState *)actor->extension)->unk_3E =
                math_heading(actor->x_position - actor->old_x_position, actor->old_z_position - actor->z_position, 0);
            if (actor->animationId.uh == 0x28E || actor->animationId.uh == 0x101 || actor->animationId.uh == 0xD0) {
                if (actor->extension->actionStage != 1 && actor->extension->actionStage != 3) {
                    actor->counter5 = gFrameSteps + 1;
                }
            }
            if (gSlideClass == 0) {
                if (actor->unk_110 == 2) {
                    actor->moveAngle = actor->slideHeading;
                    ((Game79F10ActorState *)actor->extension)->unk_3E = actor->slideHeading;
                    if (actor->xz_velocity < 2.0f && actor->heightAboveGround == 0.0f) {
                        if (actor->stunned == 0) {
                            actor_play_animation(actor, 0xA5, 1.4f, 5.0f, 0.0f, 0.0f, 0);
                            actor->counter5 = 0x3C;
                            actor->disable_run = 0x3C;
                            actor->disable_jump = 0x1E;
                            actor->moveAngle ^= 0x8000;
                            actor->facingAngle = actor->moveAngle;
                            actor->movementAnimationFlags |= 0x20;
                        }
                        actor->unk_110 = 0;
                    }
                } else if (actor->xz_velocity < 12.0f) {
                    actor->unk_110 = 0;
                }
            }
        }
        if (height <= 0.0f) {
            x = actor_slope_angles(actor, x, z, &z, 50.0f);
            if (actor->extension->transport != 2) {
                if (((Game79F10ActorState *)actor->extension)->unk_4 == 0 && actor->unk_110 == 0 &&
                     (actor->extension->transport & 0xF) != 1) {
                    x *= ((Game79F10ActorState *)actor->extension)->unk_0 * 0.009f + 0.2f;
                    z *= ((Game79F10ActorState *)actor->extension)->unk_0 * 0.014f + 0.2f;
                } else {
                    x *= 0.8f;
                    z *= 0.8f;
                    if ((actor->extension->transport & 0xF) == 1) {
                        x *= 0.5f;
                        z = 0.0f;
                    }
                }
            }
        }
        if (actor->extension->transport == 2) {
            s16 w;

            bonus = actor->unk_54 * 6.0f;
            if (actor->y_velocity < -30.0f) {
                z -= -30.0f;
            } else {
                z -= actor->y_velocity;
            }
            rate = 0.4f;
            if (actor->extension->cameraJolt > 0) {
                // RULE-EXCEPTION: in-place update, the two statements consume the temps the reference shows (0x15051F0C lui $t8, 0x15051F30 andi $t2,$v0,0x4); w = (gActorUpdateSteps & 4) - 2 shifts them (150)
                w = gActorUpdateSteps & 4;
                w -= 2;
                w = w * (actor->extension->cameraJolt << 1);
                bonus += w;
                rate = 0.25f;
            }
            if (fabsf(actor->roll) > 70.0f && gMultiplayer == 0 && actor->health != 0 &&
                 actor->extension->gunBeforeReload == 0) {
                gActorEventParameter = 0xFF020146;
                actor_event_play_channel1_to_1800();
                actor->extension->gunBeforeReload = 1;
            }
            if (fabsf(actor->roll) < 20.0f) {
                actor->extension->gunBeforeReload = 0;
            }
            x += bonus;
        }
        actor->pitch += (z - actor->pitch) * rate;
    } else {
        f32 drop;

        drop = actor->waterY - 30.0f - actor->y_position;
        drop += actor->xz_velocity * 6.0f;
        if (drop > 250.0f) {
            drop = 2.5f;
        } else {
            drop *= 0.01f;
        }
        if (fabsf(actor->pitch) < 35.0f && drop > 0.0f) {
            x += actor->unk_54 * drop;
        }
        math_approach_xz(0.0f, 0.0f, 0.3f, &actor->extraVelocityX, &actor->extraVelocityZ);
    }
    actor->roll += (x - actor->roll) * rate;
}
/* Call context: math_atan2: unique active project prototype */
f32 math_atan2(f32, f32);
f32 math_cos(f32);                             /* extern */
f32 math_sin(f32);                             /* extern */

f32 actor_slope_angles(Actor *actor, f32 slopeX, f32 slopeZ, f32 *pitch, f32 limit) {
    f32 cosine;
    f32 yawCopy;
    f32 yawRadians;
    f32 sine;
    f32 minAngle;
    f32 pitchDegrees;
    f32 localX;

    slopeZ = -slopeZ;
    yawRadians = actor->yaw * 0.017453292f;
    yawCopy = yawRadians;
    cosine = math_cos(yawRadians);
    sine = math_sin(yawRadians);
    localX = (slopeX * cosine) + (slopeZ * sine);
    slopeZ = (-slopeX * sine) + (slopeZ * cosine);
    slopeX = math_atan2(localX, 1.0f) * 57.295776f;
    pitchDegrees = math_atan2(slopeZ, 1.0f) * 57.295776f;
    slopeZ = pitchDegrees;
    if (slopeX >= 180.0f) {
        slopeX -= 360.0f;
    }
    if (pitchDegrees >= 180.0f) {
        slopeZ = pitchDegrees - 360.0f;
    }
    minAngle = -limit;
    if (limit < slopeX) {
        slopeX = limit;
    }
    if (slopeX < minAngle) {
        slopeX = minAngle;
    }
    if (limit < slopeZ) {
        slopeZ = limit;
    }
    if (slopeZ < minAngle) {
        slopeZ = minAngle;
    }
    *pitch = slopeZ;
    return slopeX;
}
