#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/animation/actor_animation_events.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 */

typedef struct ThrownObjectSpawnOffset {
    s16 x;
    s16 y;
    s16 z;
    s16 bone;
} ThrownObjectSpawnOffset;

/* Front tables: the event ids that actor_run_animation_events's loop looks for (ended by 0), the turn table, two lists of
 * eight animation ids from which player_pick_drunk_walk picks one at random, and one move number for each of the 19 thrown
 * or fired objects (thrown_object_create; actor_spawning_and_shots reads it too).
 *
 * The turn table has one row for each turn animation set: columns 0, 2 and 7 are angle limits and the others are
 * the animations for the ranges between them. game_83300 and game_A28B0 read it as rows; actor_play_turn_to_player reads row
 * 0 only. The US GAME symbol map assigns names to two limits in that row and one entry in gThrownObjectMoves.
 * Each has a declaration in include/globals.h. The ROM loads these three addresses independently. With
 * gTurnAnimationSets[0][2] and gTurnAnimationSets[0][7], the compiler keeps the table address in a register
 * and actor_play_turn_to_player compiles to other code. For the same reason that function reads row 0 by its column as
 * gAnimationEventFilterIds[index + 12], past the end of the id list and its three alignment bytes: any read of the column
 * through the turn table's own name shares the address with the read of column 0. A form to replace if a natural
 * one is found: docs/evidence/data-layout/game_981e0_front_tables.md. */
const u8 gAnimationEventFilterIds[9] = { 105, 106, 157, 148, 126, 127, 122, 41, 0 };
const u8 gTurnAnimationSets[12][10] = {
    { 16, 0, 48, 4, 5, 2, 3, 255, 2, 3 },  /* [0][2], also named gTurnSet0MiddleLimit
                                              [0][7], also named gTurnSet0UpperLimit */
    { 32, 3, 255, 6, 5, 6, 5, 255, 6, 5 },
    { 32, 0, 64, 10, 11, 4, 3, 112, 8, 9 },
    { 14, 0, 32, 4, 3, 2, 1, 255, 2, 1 },
    { 32, 255, 64, 5, 4, 5, 4, 255, 5, 4 },
    { 21, 0, 48, 12, 13, 12, 13, 255, 12, 13 },
    { 40, 255, 104, 5, 4, 13, 16, 255, 13, 16 },
    { 64, 0, 255, 5, 4, 5, 4, 255, 5, 4 },
    { 16, 0, 21, 11, 12, 16, 15, 255, 16, 15 },
    { 22, 0, 255, 5, 4, 5, 4, 255, 5, 4 },
    { 32, 0, 255, 9, 8, 9, 8, 80, 18, 18 },
    { 96, 255, 96, 13, 16, 13, 16, 255, 13, 16 },
};
const u8 gDrunkWalkAnimations[8] = { 166, 167, 166, 166, 166, 167, 166, 168 };
const u8 gHangoverWalkAnimations[8] = { 172, 173, 172, 172, 172, 173, 172, 169 };
const u8 gThrownObjectMoves[19] = {
    0, 0, 16, 16, 0, 19, 16, 18, 35, 36, 37, 16, 16,
    16,  /* [13], also named gThrowExplosionMove */
    16, 60, 26, 16, 16,
};

/* Tables of the thrown and fired objects and of single effects: where each of 19 objects leaves its
 * joint (thrown_object_create), three pairs of ray ends, four joints from which actor_callback_sparks_at_foot picks one,
 * the point of actor_callback_drip_over_stunned_player, and the three points, six debris models and their sizes of
 * actor_callback_wound_spray_and_pieces. The name passed by actor_impact_smoke_create follows them as a string literal.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const ThrownObjectSpawnOffset gThrownObjectSpawnOffsets[19] = {
    { -2, -14, 60, 4 },
    { -2, -14, 60, 4 },
    { -1, -22, 77, 9 },
    { 0, 0, 0, 2 },
    { 14, -28, 37, 9 },
    { -4, 23, 201, 3 },
    { 0, 0, 0, 2 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 0 },
    { -4, 23, 201, 3 },
    { -4, 23, 201, 3 },
    { -1, -20, 12, 14 },
    { -1, -20, 12, 14 },
    { 60, 0, 0, 23 },
    { -40, 0, 0, 23 },
    { 48, 148, 74, 0 },
    { 0, 0, 0, 0 },
    { 0, 0, 0, 9 },
    { -1, -22, 77, 9 },
};
const Vec3f gActorRocketFlashStart = { 0.0f, 12.0f, 120.0f };
const Vec3f gActorRocketFlashEnd = { 0.0f, 27.0f, 215.0f };
const Vec3f gActorMuzzleFlashStart = { 0.0f, 0.0f, 544.0f };
const Vec3f gActorMuzzleFlashEnd = { 0.0f, 0.0f, 700.0f };
const Vec3f gActorTwinFlashStart = { 0.0f, 0.0f, 278.0f };
const Vec3f gActorTwinFlashEnd = { 0.0f, 0.0f, 556.0f };

typedef struct {
    f32 time;
    u8 unk_4[3];
    u8 id;
    s32 parameter;
} AnimationEventRecord;

typedef struct {
    u8 unk_0[8];
    f32 time;
    u8 unk_C[0x1C];
    s32 token;
} AnimationEventState;

typedef struct {
    u8 unk_0[5];
    u8 kind;
    u8 unk_6[0xAE];
    f32 previousTime;
    u8 unk_B8[0x80];
    u8 index;
    u8 unk_139[0x8B];
    AnimationEventRecord *events;
    u8 unk_1C8[0x108];
    AnimationEventState *state;
} AnimationEventActor;

typedef void ActorEventCallback(void);

f32 actor_run_animation_events(AnimationEventActor *actor, f32 time, u8 filtered) {
    s32 token;
    u8 id;

    if (actor->kind == 4) {
        return 0.0f;
    }
    gActorEventNewTime = 0.0f;
    if (time < actor->previousTime) {
        actor->index = 0;
    }
    gActorEventsContinue = 1;
    while (actor->events != 0 && actor->events[actor->index].time <= time && gActorEventsContinue != 0) {
        if (actor->events[actor->index].time < 900.0f) {
            gActorEventParameter = actor->events[actor->index].parameter;
            gActorEventParameterFloat = *(f32 *)&gActorEventParameter;
            token = actor->state->token;
            if (gCutsceneState[0] == 0 || gCutsceneAllowAnimationEvents[0] != 0) {
                id = actor->events[actor->index].id;
                if (filtered) {
                    s32 i;
                    for (i = 0; filtered; i++) {
                        if (gAnimationEventFilterIds[i] == 0) {
                            id = 0;
                        }
                        if (id == gAnimationEventFilterIds[i]) {
                            break;
                        }
                    }
                }
                if (id != 0) {
                    gActorEventCallbacks[id]();
                }
            }
            if (token != actor->state->token) {
                time = actor->state->time;
            } else {
                actor->index++;
            }
        }
    }
    return gActorEventNewTime;
}

/* Call context: actor_play_animation: unique active project prototype */
void actor_play_animation(Actor *, s32, f32, f32, f32, f32, s32);
void actor_play_voice_sound();
void player_pick_drunk_walk(s32 arg0);

void animation_end_play_38(void) {
    s32 var_v1;

    var_v1 = gActorCurrent->movementAnimationFlags;
    if (var_v1 & 8) {
        gActorCurrent->movementAnimationFlags = (u8) (var_v1 | 4);
        var_v1 = gActorCurrent->movementAnimationFlags;
    }
    gActorCurrent->movementAnimationFlags = (u8) (var_v1 & 0xF7);
    actor_play_animation(gActorCurrent, 0x38, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
void player_lose_life(s32 arg0);
extern void actor_play_animation(Actor *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

void animation_end_play_48(void) {
    actor_play_animation(gActorCurrent, 0x48, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
/* Call context: actor_play_animation: unique active project prototype */

void animation_end_play_39(void) {
    gActorCurrent->unk1CB = 1;
    actor_play_animation(gActorCurrent, 0x39, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
void animation_end_noop_5(void) {

}
/* Call context: actor_event_play_animation: unique active project prototype */
void actor_event_play_animation(s32, f32, f32);

void animation_end_play_d1(void) {
    f32 temp_fv0;
    f32 var_fv0;

    temp_fv0 = (gActorCurrent->y_position - (gActorCurrent->waterY - 150.0f)) * 0.005f;
    if (temp_fv0 < 0.0f) {
        temp_fv0 = 1.0f;
    } else {
        temp_fv0 += 1.0f;
    }
    actor_event_play_animation(0xD1, temp_fv0, 4.0f);
}
void actor_event_play_animation(s32 arg0, f32 animationSpeed, f32 arg2) {
    actor_play_animation(gActorCurrent, (s32)(u16)arg0, animationSpeed, arg2, 0.0f, 0.0f, 0);
}
/* Call context: actor_play_animation: unique active project prototype */

void actor_event_next_animation(void) {
    actor_play_animation(gActorCurrent, (gActorCurrent->animationId.uh + 1) & 0xFFFF, gActorCurrent->animation_speed, 3.0f, 0.0f, 0.0f, 0);
}
/* Call context: actor_play_animation: unique active project prototype */

void animation_end_play_next_and_hold(void) {
    actor_play_animation(gActorCurrent, (gActorCurrent->animationId.uh + 1) & 0xFFFF, gActorCurrent->animation_speed, 3.0f, 0.0f, 0.0f, 1);
}
void animation_end_play_3c(void) {
    actor_play_animation(gActorCurrent, 0x3C, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void animation_end_play_54(void) {
    actor_play_animation(gActorCurrent, 0x54, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
/* Call context: actor_play_animation: unique active project prototype */

void animation_end_play_0f(void) {
    gActorCurrent->counter5 = 0;
    gActorCurrent->disable_run = 0;
    actor_play_animation(gActorCurrent, 0xF, 1.0f, 6.0f, 0.0f, 0.0f, 0);
}

void *actor_get_first_child(void *);

void animation_end_carry_player(void) {
    Actor *temp_v0;
    Actor *base;
    s32 index;

    temp_v0 = actor_get_first_child(gActorCurrent);
    if (temp_v0 != 0) {
        base = gActors;
        index = (temp_v0 - base) + 1;
        if (index == base->platformIndexPlusOne) {
            gActorCurrent->scriptCommand = 0;
            gActorCurrent->scriptKey = 4;
        }
    }
}
void animation_end_play_3e(void) {
    actor_play_animation(gActorCurrent, 0x3E, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
void animation_end_noop_15(void) {

}
void animation_end_lose_life(void) {
    player_lose_life(gActorCurrent - gActors);
    return;
}
void animation_end_noop_29(void) {
}
/* Call context: math_heading: unique active declaration in the allowed source */
u16 math_heading(f32, f32, s32);

void actor_play_turn_to_player(void) {
    s32 heading;
    s16 diff;
    u8 index;
    u8 angle;

    index = 0;
    heading = math_heading(gActors[0].x_position - gActorCurrent->x_position, gActorCurrent->z_position - gActors[0].z_position, 0);
    diff = gActorCurrent->facingAngle + (gActorCurrent->animationEndTurn << 8) - heading;
    angle = diff >> 8;
    if (angle & 0x80) {
        angle = -angle;
    }
    if (angle < gTurnAnimationSets[0][0]) {
        index = 1;
    } else {
        if (gTurnSet0UpperLimit < angle) {
            index = 5;
        } else if (gTurnSet0MiddleLimit < angle) {
            index = 2;
        }
        if (diff < 0) {
            index += 4;
        } else {
            index += 3;
        }
    }
    gActorCurrent->specialCounter = 0;
    gActorCurrent->wantedAnimation = gAnimationEventFilterIds[index + 12];
    gActorCurrent->scriptTimer = 20000;
}

void actor_event_turn_to_player(void) {
    actor_play_turn_to_player();
}
void actor_start_ground_effect(u8 *arg0, s32 arg1);
void player_finish_death();
void player_play_idle(void);
void camera_shake(Camera *arg0, s32 arg1, s32 arg2);

void animation_end_finish_script_wait(void) {
    gActorCurrent->scriptTimer = 0;
}
void player_die(void *, s32);

void animation_end_get_up_or_die(void) {
    f32 var_a2;
    f32 var_a3;
    s32 var_v0;
    ActorExtension *extension;

    var_a2 = 1.5f;
    var_a3 = 3.0f;
    if (gActorCurrent->health != 0) {
        extension = gActorCurrent->extension;
        if ((extension != 0) && (extension->currentAction == 0x25)) {
            var_v0 = 0x1AB;
        } else {
            var_v0 = 0xF0;
        }
        actor_play_animation(gActorCurrent, var_v0 & 0xFFFF, var_a2, var_a3, 0.0f, 0.0f, 0);
        return;
    }
    player_die(gActorCurrent, 1);
}
void animation_end_noop_19(void) {
}
void animation_end_noop_20(void) {
}
void animation_end_21_set_flag(void) {
    gActorCurrent->unk1CB = 1;
}
void animation_end_22_set_flag(void) {
    gActorCurrent->unk1CB = 1;
}
void actor_fade(Actor *, u8, u8, u8, u8);

void animation_end_fade_out(void) {
    actor_fade(gActorCurrent, 2, 7, 8, 0U);
    gActorCurrent->animation_speed = 0.0f;
    gActorCurrent->animation->animationSpeed = 0.0f;
}
void actor_event_play_channel1_to_1800(void);

void player_pick_drunk_walk(s32 choiceCount) {
    u8 hangoverChoice;
    u32 choice;
    ActorExtension *extension;

    choice = (u32)random_u32() % (u8)choiceCount;
    hangoverChoice = choice;
    extension = gActorCurrent->extension;
    if (extension->hangover != 0) {
        if ((gLevel == LEVEL_W1_TRAINING) && ((choice & 0xFF) == 7)) {
            hangoverChoice = 0;
        }
        extension->drunkWalk = gHangoverWalkAnimations[hangoverChoice];
    } else {
        extension->drunkWalk = gDrunkWalkAnimations[choice & 0xFF];
    }
    if (gActorCurrent->extension->drunkWalk == 0xA7) {
        gActorEventParameter = 0xFF020144;
        gActorCurrent->extension->drunkStumble =
            (random_u32() % 3U) + 2;
        actor_event_play_channel1_to_1800();
        gActorCurrent->xz_velocity *= 0.2f;
    }
}
void animation_end_drunk_walk(void) {
    u8 var_a1;
    s32 temp_a0;
    u8 *extension;

    /* Redundant after u8 conversion, but keeps IDO's move/ANDI/move sequence. */
    var_a1 = random_u32() & 0xFFFF;
    /* Keep this expression shape: a named 0x118 local reverses the FP compare
     * operands in IDO. */
    if (((gActorCurrent->waterY) != -10000.0f) &&
        (gActorCurrent->y_position < (gActorCurrent->waterY))) {
        gActorCurrent->extension->drunkWalk = 0x2D0;
        return;
    }
    if (gActorCurrent->animationId.uh == 0xA7) {
        extension = (u8 *)gActorCurrent->extension;
        var_a1 = 0xFF;
        temp_a0 = extension[0xC];
        if (temp_a0 == 0) {
            var_a1 = 0;
        } else {
            extension[0xC] = temp_a0 - 1;
        }
    }
    if (var_a1 < 0x80) {
        player_pick_drunk_walk(8);
    }
}
void player_pick_drunk_walk(s32 arg0);

void animation_end_resume_drunk_walk(void) {
    gActorCurrent->disable_run = 0;
    gActorCurrent->counter5 = 0;
    player_pick_drunk_walk(2);
}
void animation_end_unblock_run(void) {
    gActorCurrent->disable_run = 0;
    gActorCurrent->counter5 = 0;
    player_play_idle();
}
void actor_event_play_animation(s32 arg0, f32 arg1, f32 arg2);

void animation_end_play_b5(void) {
    actor_event_play_animation(0xB5, 0.63f, 5.0f);
}
void animation_end_play_b6(void) {
    actor_event_play_animation(0xB6, 1.0f, 4.0f);
}
void animation_end_finish_action(void) {
    gActorCurrent->extension->currentAction = 0;
    gActorCurrent->disable_run = 0;
    gActorCurrent->counter5 = 0;
    player_play_idle();
}
void animation_end_play_de(void) {
    actor_event_play_animation(0xDE, 0.75f, 4.0f);
}
void animation_end_play_bf(void) {
    actor_event_play_animation(0xBF, 1.0f, 4.0f);
}
/* Call context: actor_event_play_animation: unique active project prototype */

void animation_end_play_c5(void) {
    gActorCurrent->disable_run = 0;
    gActorCurrent->counter5 = 0;
    actor_event_play_animation(0xC5, 1.0f, 4.0f);
}
void animation_end_play_af(void) {
    actor_event_play_animation(0xAF, 1.0f, 4.0f);
}
void animation_end_clear_wanted(void) {
    gActorCurrent->wantedAnimation = 0;
}

void animation_end_learn_action(void) {
    u16 *temp_v0;
    u8 *temp_v1;
    ActorExtension *extension;
    s32 temp_d1940;

    temp_v0 = &gPadExtraButtons[gDebugActorIndex];
    *temp_v0 |= 0x4000;
    extension = gActorCurrent->extension;
    if (extension != 0) {
        extension->currentAction = 0;
        temp_v1 = gKnownActions;
        temp_d1940 = gActionDialogueId;
        temp_v1 += temp_d1940 >> 3;
        *temp_v1 |= 1 << (temp_d1940 & 7);
    }
    player_play_idle();
}
void sound_play_at_actor_channel2(s32, u8 *, u32, s32, s32);
void sound_stop_actor_channel2(s32);

void actor_event_play_channel2(s32 arg0, s32 arg1) {
    if (gActorEventParameter == 0) {
        sound_stop_actor_channel2((s32) gActorCurrent);
        return;
    }
    if (gActorCurrent->camera == 0) {
        sound_play_at_actor_channel2(gActorEventParameter & 0xFFFF, (u8 *)gActorCurrent, 0x6D60, (s32) (s16) arg0, arg1);
        return;
    }
    sound_play_at_actor_channel2(gActorEventParameter & 0xFFFF, (u8 *)gActorCurrent, 0x5DC0, 0x1F4, 0x9C4);
}
void sound_stop_actor(s32);
s32 sound_play_at_actor(s32, u8 *, u32, s16, s32);

void actor_event_play_channel1(s32 arg0, s32 arg1) {
    if (gActorEventParameter == 0) {
        sound_stop_actor((s32) gActorCurrent);
        return;
    }
    if (gActorCurrent->camera == 0) {
        sound_play_at_actor(gActorEventParameter & 0xFFFF, (u8 *)gActorCurrent, 0x6D60U, (s16) arg0, arg1);
        return;
    }
    sound_play_at_actor(gActorEventParameter & 0xFFFF, (u8 *)gActorCurrent, 0x5DC0U, 0x1F4, 0x9C4);
}
extern void voice_play_at_actor(u16 arg0, u8 *arg1, s32 arg2, s16 arg3, s32 arg4);
void actor_play_current_voice(s32 arg0, s32 arg1) {
    voice_play_at_actor(gActorEventParameterLowHalf, (u8 *)gActorCurrent, 0x6D60, (s16) arg0, arg1);
}
/* Call context: sound_play_at_actor_channel2: unique active project prototype */
void sound_play_at_actor_channel2(s32, u8 *, u32, s32, s32);
void actor_event_play_channel2_quiet(s32, s32);

void actor_event_play_channel2_quiet(s32 arg0, s32 arg1) {
    Actor *sp24;

    sp24 = gActorCurrent;
    if (sp24->camera == 0) {
        sound_play_at_actor_channel2((s32) gActorEventParameterLowHalf, (u8 *)sp24, 0x36B0, (s32) (s16) arg0, arg1);
        return;
    }
    sound_play_at_actor_channel2((s32) gActorEventParameterLowHalf, (u8 *)sp24, 0x2EE0, 0x1F4, 0x9C4);
}
/* Call context: sound_play_at_actor: unique active project prototype */
s32 sound_play_at_actor(s32, u8 *, u32, s16, s32);

void actor_event_play_channel1_quiet(s32 arg0, s32 arg1) {
    Actor *sp24;

    sp24 = gActorCurrent;
    if (sp24->camera == 0) {
        sound_play_at_actor((s32) gActorEventParameterLowHalf, (u8 *)sp24, 0x36B0U, (s16) arg0, arg1);
        return;
    }
    sound_play_at_actor((s32) gActorEventParameterLowHalf, (u8 *)sp24, 0x2EE0U, 0x1F4, 0x9C4);
}
void actor_event_set_y_velocity(void) {
    gActorCurrent->y_velocity = (f32) gActorEventParameter;
}
s32 guRandom(Actor **);                           /* extern */

void actor_event_bounce(void) {
    f32 temp_fv0_2;
    Actor *temp_v1;

    temp_v1 = gActorCurrent;
    if (temp_v1->interaction_state == 0x16) {
        if (temp_v1->y_position == temp_v1->groundY) {
            gActorCurrent->y_velocity = (f32) ((guRandom(&gActorCurrent) % 8) + gActorEventParameter);
            temp_v1 = gActorCurrent;
            if (0.0f != temp_v1->xz_velocity) {
                temp_v1->y_velocity *= temp_v1->xz_velocity / 40.0f;
            } else {
                temp_v1->y_velocity = 0.0f;
            }
        }
    } else {
        temp_fv0_2 = temp_v1->y_position - temp_v1->groundY;
        if ((temp_fv0_2 > -5.0f) && (temp_fv0_2 < 5.0f)) {
            temp_v1->y_velocity = gActorEventParameter;
        }
    }
}

void actor_event_set_y_velocity_deep(void) {
    if (gActorCurrent->y_position < -1750.0f) {
        gActorCurrent->y_velocity = (f32) gActorEventParameter;
    }
}
void actor_event_set_gravity(void) {
    gActorCurrent->gravity = (f32) gActorEventParameter;
}

void actor_event_set_gravity_tenths(void) {
    gActorCurrent->gravity = (f32) ((f32) gActorEventParameter * 0.1f);
}
void actor_event_clear_disable_run(void) {
    gActorCurrent->disable_run = 0;
}
void actor_event_set_target_speed(void) {
    gActorCurrent->target_speed = (f32) gActorEventParameter;
}
void actor_event_set_disable_run(void) {
    gActorCurrent->disable_run = (s8)gActorEventParameter;
}
void actor_event_start_attack_move(void) {
    gActorCurrent->attackMoveIndexPlusOne = (s8) gActorEventParameter;
    gActorCurrent->attackMoveTimeLeft = (f32) ((s32) gActorEventParameter >> 8);
}
extern void actor_event_play_surface_sound(void);

void actor_event_play_surface_sound_above_water(void) {
    if (gActorCurrent->waterY <= gActorCurrent->y_position) {
        actor_event_play_surface_sound();
    }
}
s32 sound_pick_variant(s32, s32);
void sound_play_at_actor_overlap(u16, void *, u32, s32, s32);
s32 sound_pick_surface_sound(s32, u16 *, s32);
s32 sound_get_id(u16);
s32 material_get_kind(s32);


/* Quietest fraction of the full volume, reached at zero speed. */
#define SOUND_MIN_SCALE 0.5f

void actor_event_play_surface_sound(void) {
    s32 sound;
    s32 type;
    u16 volume;
    f32 speed;
    f32 limit;
    u32 requestedKind;
    s32 material;
    s32 kind;
    ModelDescriptor *definition;

    sound = gActorEventParameter & 0x7FF;
    type = gActorCurrent->id;
    definition = gModelDescriptors[type];
    requestedKind = (u32)gActorEventParameter >> 24;
    kind = (definition->linkedCount != 0) ? *gActorRepresentationModelLists[definition->linkedList] : type;
    gActorEventPendingSound = 0;
    switch (gActorEventParameter & 0xC000) {
    case 0x4000:
        if (kind != requestedKind) {
            return;
        }
        break;
    case 0x8000:
        if (kind == requestedKind) {
            return;
        }
        break;
    }
    if (gActorEventParameter & 0x10000) {
        gActorEventPendingSound = gActorEventParameter + 1;
        return;
    }
    volume = 32000;
    switch (gActorEventParameter & 0x3800) {
    case 0x2000:
        if (gViewLastIndex >= 2) {
            return;
        }
        material = material_get_kind(gActorCurrent->groundMaterial);
        if (material == 12 && gActorCurrent->rootOffsetY > -17.0f) {
            sound = sound_pick_variant(156, 2);
        } else if (-10000.0f != gActorCurrent->waterY && gActorCurrent->y_position <= gActorCurrent->waterY) {
            sound = sound_pick_surface_sound(8, NULL, sound);
            material = 8;
        } else {
            sound = sound_pick_surface_sound(material, &volume, sound);
        }
        if (sound == 0) {
            return;
        }
        if (gActorCurrent->extension != NULL) {
            speed = *(f32 *)gActorCurrent->extension;
        } else {
            speed = gActorCurrent->y_velocity;
        }
        if (material == 12) {
            limit = 10.0f;
        } else {
            limit = 30.0f;
        }
        if (limit < speed) {
            speed = limit;
        }
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        // RULE-EXCEPTION: in-place update, speed holds the scale factor (mul.s $fv0,$fv0,$ft1 at 0x1506C1B4 and add.s $fv0,$fv0,$ft0 at 0x1506C1C8 write its register); one expression scores 130, a factor local 301
        // RULE-EXCEPTION: constant spelling, the reference materialises 0.5 twice (mtc1 $at,$ft5 at 0x1506C18C, mtc1 $at,$ft0 at 0x1506C1BC); 0.5f in both places shares one register and scores 2195
        speed *= (1.0f - SOUND_MIN_SCALE) / limit;
        speed += SOUND_MIN_SCALE;
        volume = volume * speed;
        if (material == 8) {
            sound_play_at_actor_overlap((u16)sound, gActorCurrent, volume, 500, 2500);
            return;
        }
        /* fallthrough */
    case 0:
        sound_play_at_actor_channel2((u16)sound, (u8 *)gActorCurrent, volume, 500, 2500);
        return;
    case 0x1000:
        sound_play_at_actor((u16)sound, (u8 *)gActorCurrent, 32000, 500, 2500);
        return;
    case 0x3800:
        if (sound_get_id(gActorCurrent->soundHandle2) != sound) {
            sound_play_at_actor_channel2((u16)sound, (u8 *)gActorCurrent, volume, 500, 2500);
            return;
        }
        break;
    case 0x3000:
        sound_play_at_actor_overlap((u16)sound, gActorCurrent, 32000, 500, 2500);
        break;
    }
}


void actor_event_play_sound_variant(void) {
    s32 selector;
    s32 values[4];

    if (gActorEventPendingSound != 0) {
        gActorEventPendingSound--;
        values[0] = gActorEventPendingSound & 0x7FF;
        values[1] = gActorEventParameter & 0x7FF;
        values[2] = (gActorEventParameter >> 11) & 0x7FF;
        values[3] = (gActorEventParameter >> 22) & 0x7FF;
        if (values[3] != 0) {
            selector = 4;
        } else if (values[2] != 0) {
            selector = 3;
        } else {
            selector = (values[1] != 0) ? 2 : 0;
        }
        if (selector != 0) {
            selector = sound_pick_variant(values[0], selector) - values[0];
        }
        if (values[selector] != 0) {
            gActorEventPendingSound &= 0xFFFEF800;
            gActorEventParameter = values[selector] | gActorEventPendingSound;
            actor_event_play_surface_sound();
        }
    }
}
void actor_event_stop_sound(void) {
    sound_stop_actor((s32) gActorCurrent);
}
void actor_event_stop_sound_channel2(void) {
    sound_stop_actor_channel2((s32) gActorCurrent);
}
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
u8 *actor_find_free(void);
void actor_remove(u8 *, s32);
void guMtxL2F(void *, s32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void *light_alloc_array(s32);
s32 actor_add_attachment_set(void *, s32, f32, s32);
s32 actor_find_target_in_front(void *, u16 *, u8, u8, u8);
f32 math_atan2(f32, f32);
void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
void actor_dispatch_projectile_effect(void *, s32, s32);
u8 *actor_state_effect_create(void *, u8, s32);
void sound_play_at_actor_channel2(s32, u8 *, u32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *thrown_object_create(f32 yaw, f32 horizontalSpeed, f32 verticalSpeed, f32 gravity, u8 initialCounter,
                           s32 kind, f32 minimumHeight, f32 scale, f32 *position, s32 launchFlags, s32 skipAttack)
{
    Actor *actor;
    u16 direction;
    s16 angle;
    s32 slot;
    s32 animation;
    s32 count;
    s32 i;
    f32 (*bones)[4][4];
    f32 x;
    f32 y;
    f32 z;
    f32 matrix[4][4];
    s32 index;
    unsigned int found;
    Actor *target;
    f32 targetY;
    f32 time;
    f32 destX;
    f32 destY;
    f32 destZ;
    f32 horizontal;
    f32 height;
    Vec3f delta;
    f32 offsetX;
    f32 offsetZ;
    f32 offsetY;
    Actor *leader;
    s32 heading;
    f32 pitch;
    f32 unusedOut;
    s32 spread;
    count = 0;
    for (i = 0; i < 25; i++)
    {
        if (gActors[i].interaction_state == 4)
        {
            count++;
        }
    }

    if (count >= 5)
    {
        actor = actor_find_by_interaction_state(4, &slot);
        actor_remove((u8 *) actor, 0);
    }
    else
    {
        actor = (Actor *) actor_find_free();
        index = actor - gActors;
        if ((((u32) index) >= 25) && (count > 0))
        {
            actor = actor_find_by_interaction_state(4, &slot);
            actor_remove((u8 *) actor, 0);
        }
    }
    actor->unk_136 = 0xB;
    actor->interaction_state = 4;
    actor->health = 1;
    actor->facingAngle = gActorCurrent->facingAngle;
    if (position != 0)
    {
        actor->x_position = position[0];
        actor->y_position = position[1];
        actor->z_position = position[2];
    }
    else
        if (gActorCurrent->jointMatrices == 0)
    {
        actor->x_position = gActorCurrent->x_position;
        actor->y_position = gActorCurrent->y_position + 50.0f;
        actor->z_position = gActorCurrent->z_position;
    }
    else
    {
        bones = gActorCurrent->jointMatrices;
        if (gActorMatricesFixed != 0)
        {
            guMtxL2F(matrix, (s32) (bones + gThrownObjectSpawnOffsets[kind].bone));
            bones = &matrix;
        }
        else
        {
            bones = bones + gThrownObjectSpawnOffsets[kind].bone;
        }
        matrix_transform_point(bones, gThrownObjectSpawnOffsets[kind].x, gThrownObjectSpawnOffsets[kind].y,
                               gThrownObjectSpawnOffsets[kind].z, &x, &y, &z);
        actor->x_position = x;
        actor->y_position = y;
        actor->z_position = z;
    }
    if ((minimumHeight != 0.0f) && (actor->y_position < (gActorCurrent->y_position + minimumHeight)))
    {
        actor->y_position = gActorCurrent->y_position + minimumHeight;
    }
    actor->shadowSize = 0x6E;
    actor->unique_id = 0xFF - (actor - gActors);
    if ((kind == 0) || (kind == 1))
    {
        actor->drawType = 2;
        actor->unk103 = 1;
    }
    else
    {
        actor->drawType = 5;
        for (i = 0; i <= gViewLastIndex; i++)
        {
            actor->viewLights[i] = light_alloc_array(1);
        }

        if (actor->viewLights[i - 1] != 0)
        {
            actor->lightCounts[0] = 1;
        }
        actor->ambientLight = light_alloc_ambient();
        switch (kind)
        {
            case 2:
                animation = 0x2A;
                actor->unk103 = 1;
                actor->pitch = 260.0f;
                break;

            case 18:
                animation = 0x22;
                actor->unk103 = 1;
                actor->pitch = 260.0f;
                break;

            case 11:
                animation = 0x6D;
                break;

            case 12:
                animation = 0x6B;
                break;

            case 3:
                animation = 0x39;
                break;

            case 6:
                animation = 0x51;
                break;

            case 15:
                animation = 0x93;
                break;

            case 17:
                animation = 0x39;
                break;

            default:
                animation = 0x50;
                break;

        }

        actor_add_attachment_set(actor, animation, 1.0f, 0);
    }
    angle = ((s16) (yaw * 182.04445f)) - 0x4000;
    if ((((((gMultiplayer != 0) && (!(launchFlags & 1))) && (kind != 5)) && (kind != 9)) && (kind != 10)) &&
         (kind != 4))
    {
        heading = math_heading(horizontalSpeed, verticalSpeed, 0);
        direction = heading;
        found = actor_find_target_in_front(actor, &direction, heading >> 8, 0xFF, 0x14);
        index = found & 0xFF;
        if (found != 0xFF)
        {
            target = &gActors[index];
            targetY = target->y_position;
            time = actor_distance_xz(gActorCurrent, target) / horizontalSpeed;
            angle = direction;
            if ((kind == 2) || (kind == 18))
            {
                targetY -= 30.0f;
            }
            verticalSpeed = (targetY - gActorCurrent->y_position) / time;
            gravity = 0.0f;
        }
    }
    if (launchFlags & 2)
    {
        angle = math_heading(gActors[0].x_position - actor->x_position, actor->z_position - gActors[0].z_position, 0);
    }
    if (launchFlags & 4)
    {
        verticalSpeed = ((gActors[0].y_position + 60.0f) - actor->y_position) / (actor_distance_xz(actor,
                         gActors) / horizontalSpeed);
    }
    if (launchFlags & 8)
    {
        spread = (u16)(random_u32() % 4608);
        angle = (angle + spread) - 0x900;
    }
    if (launchFlags & 0x10)
    {
        leader = &gActors[gActorCurrent->scriptTarget];
        math_heading_offset(leader->moveAngle, leader->xz_velocity * 4.0f, 0.0f, &offsetX, &offsetZ, &offsetY);
        destX = leader->x_position + offsetX;
        destZ = leader->z_position + offsetZ;
        destY = (leader->y_position + 30.0f) + (leader->y_velocity * 4.0f);
        delta.z = destX - actor->x_position;
        height = destY - actor->y_position;
        delta.x = destZ - actor->z_position;
        horizontal = sqrtf((delta.z * delta.z) + (delta.x * delta.x));
        pitch = math_atan2(height, horizontal) * 10430.378f;
        angle = math_heading(delta.z, -delta.x, 0);
        math_heading_offset((s16) pitch, horizontalSpeed, 0.0f, &horizontalSpeed, &verticalSpeed, &unusedOut);
        verticalSpeed = -verticalSpeed;
    }
    actor->facingAngle = angle;
    actor->moveAngle = angle;
    actor->yaw = ((s16) ((u16) angle + 0x4000)) * 0.005493164f;
    actor->gravity = gravity;
    actor->y_velocity = verticalSpeed;
    actor->xz_velocity = horizontalSpeed;
    actor->counter5 = initialCounter;
    actor->counter3 = 0;
    actor->groundedUpdates = 0;
    actor->counter2 = 0xFF;
    if (launchFlags & 0x20)
    {
        actor->homingTarget = (actor->counter2 = gActorCurrent->scriptTarget);
    }
    actor->homingHalfAngle = 0x26;
    if (skipAttack == 0)
    {
        actor->attackMoveIndexPlusOne = gThrownObjectMoves[kind] + 1;
    }
    actor->heightAboveGround = 100.0f;
    actor->attackMoveTimeLeft = 255.0f;
    actor->collisionRadius = 5;
    actor->collisionHalfHeight = 5;
    actor->collisionRadiusOverHeight = 1.0f;
    actor->collisionHeightOverRadius = 1.0f;
    actor->hitRadiusOverHeight = 1.0f;
    actor->hitHeightOverRadius = 1.0f;
    actor->owner = gDebugActorIndex + 1;
    actor->spriteSize = 0x11;
    actor->scriptKey = 0;
    actor->immune = 0xFF;
    actor->noShoveFlags = 0x100E;
    if (skipAttack != 0)
    {
        actor->noShoveFlags |= 0x8000;
        actor->extension = memory_alloc(0x1C0, 1, 0, 0);
        bzero(actor->extension, 0x1C0);
        actor->unk103 = 1;
    }
    actor->xz_scale = scale;
    actor->y_scale = scale;
    actor->drawFlags = gActorCurrent->drawFlags & 0xC;
    actor->unk278 = kind;
    actor->unk284 = skipAttack;
    if ((kind == 2) || (kind == 18))
    {
        actor->unk282 = 0x3C;
    }
    switch (kind)
    {
        case 1:
            actor_dispatch_projectile_effect(actor, 1, 0);
            actor_attach_effect((s32) actor_state_effect_create(actor, 1, 0), (s32) actor, 0x13);
            break;

        case 15:
            actor_dispatch_projectile_effect(actor, 0xD, 0);
            break;

        case 13:
            sound_play_at_actor_channel2(0x237, (u8 *) actor, 0x7530, 0x1F4, 0x7D0);

        case 5:

        case 9:

        case 10:
            actor_dispatch_projectile_effect(actor, 0xC, 0);
            break;

        case 0:
            actor_dispatch_projectile_effect(actor, 8, 0);
            actor_attach_effect((s32) actor_state_effect_create(actor, 1, 0), (s32) actor, 0x13);
            break;

    }

    return actor;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 math_atan2(f32, f32);
void vector_to_yaw_pitch(void *, f32 *, f32 *);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
void *thrown_object_create(f32, f32, f32, f32, u8, s32, f32, f32, f32 *, s32, s32);

void actor_event_throw_object(void) {
    f32 tilt;
    s32 mode;
    f32 rotX;
    f32 rotY;
    f32 dist;
    f32 speed;
    f32 outX;
    f32 outY;
    f32 scale;
    f32 outZ;
    s32 bone;
    f32 px;
    f32 py;
    f32 pz;
    f32 yaw;
    f32 pitch;
    f32 (*bones)[4][4];
    s32 flag;
    s32 extra;
    Vec3f *target;
    Vec3f pos;
    f32 angle;

    extra = 0;
    speed = 0.0f;
    rotX = 45.0f;
    dist = 323.0f;
    scale = 0.5f;
    rotY = (gActorCurrent->facingAngle + 0x4000) * 0.0054931640625f;
    mode = gActorEventParameter;
    bone = -1;
    flag = 0;
    target = NULL;
    if (mode == 5 || mode == 9 || mode == 10) {
        bone = 3;
    }
    if (bone != -1) {
        if (gActorCurrent->jointMatrices != NULL) {
            bones = gActorCurrent->jointMatrices;
            matrix_transform_point(bones[bone], 0.0f, 0.0f, 1.0f, &px, &py, &pz);
            px -= bones[bone][3][0];
            py -= bones[bone][3][1];
            pz -= bones[bone][3][2];
            yaw = math_atan2(px, pz);
            tilt = sqrtf(px * px + pz * pz);
            pitch = math_atan2(py, tilt) * 57.295776f;
            yaw *= 57.295776f;
            angle = pitch;
            if (yaw > 180.0f) {
                yaw -= 360.0f;
            }
            if (pitch > 180.0f) {
                angle = pitch - 360.0f;
            }
            rotY = yaw;
            rotX = angle;
        }
    } else {
        if (gActorCurrent->camera != NULL && gActorCurrent->camera->movementMode == 0x100) {
            rotX = gActorCurrent->camera->unk780;
            if (rotX < 0.0f) {
                rotX = rotX * -0.5f + rotX * -0.2333f + 7.0f;
            } else {
                rotX = rotX * -0.5f + (60.0f - rotX) * 0.133f;
            }
            rotX *= 1.40625f;
        } else {
            rotX = -gActorCurrent->aimPitch;
        }
    }
    switch (mode) {
    case 2:
    case 11:
    case 12:
    case 18:
        flag = 1;
        break;
    case 15:
        // RULE-EXCEPTION: in-place update, the second rotX store/load keeps rotX in $f12 across the switch (lwc1 $f12,0x94($sp) at 0x1506D0F4 and the case stores); rotX = rotX * 2.2f + 7.0f scores 2942
        rotX *= 2.2f;
        rotX += 7.0f;
        speed = 3.3f;
        break;
    case 1:
        speed = 2.4f;
        break;
    case 3:
        dist = 500.0f;
        vector_to_yaw_pitch(gFirstActorExtension->unk_E8, &rotY, &rotX);
        pos.x = gFirstActorExtension->unk_DC[0];
        pos.y = gFirstActorExtension->unk_DC[1];
        pos.z = gFirstActorExtension->unk_DC[2];
        flag = 1;
        target = &pos;
        rotX = -rotX;
        break;
    case 6:
        flag = 1;
        rotX = 0.0f;
        dist = 500.0f;
        break;
    case 17:
        extra = 0x30;
        rotX = 0.0f;
        dist = 150.0f;
        break;
    case 4:
        dist = 250.0f;
        break;
    case 5:
    case 9:
    case 10:
        speed = 5.0f;
        dist = 593.0f;
        scale = 1.5f;
        flag = 1;
        break;
    }
    // RULE-EXCEPTION: value-neutral cast, the (u16) before the mask takes one more ugen temp so the call temps match (mfc1 $t6 / andi $a0,$t6 at 0x1506D274); without it every later temp is one behind and scores 60, (s16) or (u32) also 60
    math_heading_offset((u16)(s32)(rotX * 182.04445f) & 0xFFFF, dist, 0.0f, &outX, &outY, &outZ);
    outY = -outY;
    thrown_object_create(rotY, outX, outY, speed, 100, mode, 0.0f, scale, &target->x, extra, flag);
}

s32 spawn_find_index_by_id(u8);
void *actor_find_by_spawn_index(s32);
void missile_effects_create(Actor *, u8);

void actor_event_launch_missile(void) {
    Actor *actor;
    f32 x;
    f32 z;
    f32 y;
    s32 heading;
    s32 actor_id;
    f32 offset;

    actor_id = gActorEventParameter & 0xFF;
    actor = actor_find_by_spawn_index(spawn_find_index_by_id(actor_id));
    if (actor != 0) {
        offset = 0.0f;
        missile_effects_create(actor, 0xFF);
        if (gActorEventParameter & 0xFF00) {
            offset = gActorCurrent->camera->unk780 - 15.0f;
        }
        heading = gActorCurrent->facingAngle;
        actor->targetAngle = heading;
        actor->facingAngle = heading;
        actor->moveAngle = heading;
        math_heading_offset(heading, 5000.0f, offset, &x, &z, &y);
        gSpawnPaths[actor->spawnIndex][1].x = (s32)(gActorCurrent->x_position + x);
        gSpawnPaths[actor->spawnIndex][1].z = (s32)(gActorCurrent->z_position + z);
        gSpawnPaths[actor->spawnIndex][1].y = (s32)(gActorCurrent->y_position + y);
        actor->parentIndexPlusOne = 0;
        actor->scriptCommand = NULL;
        if (gActorEventParameter & 0xFF00) {
            actor->y_position = gActorCurrent->y_position + 70.0f;
            actor->scriptKey = 4;
            actor->xz_scale = 0.25f;
            actor->y_scale = 0.25f;
            return;
        }
        actor->scriptKey = 2;
        actor->xz_velocity = -15.0f;
        actor->y_velocity = 34.0f;
        actor->gravity = 1.1f;
        actor->xz_scale = 0.5f;
        actor->y_scale = 0.5f;
    }
}
void actor_event_noop_16(void) {
}
void actor_event_freeze_animation(void) {
    actor_play_animation(gActorCurrent, gActorCurrent->animationId.uh,
                   0.01f, 0.0f, 0.0f, 0.0f, 0);
}

void actor_event_lose_life(void) {
    if (gCutsceneState[0] != 1) {
        player_lose_life(gDebugActorIndex);
    }
}
void actor_event_blink(void) {
    gActorCurrent->blinkTimer = 0;
}
void actor_set_timed_expression(Actor *, u8, u8, u16, s32);

void actor_event_set_expression(void) {
    f32 scale;
    u16 packed;
    u8 channel1;
    u8 channel2;

    if (gActorCurrent->defaultExpression != 0x2A) {
        channel1 = gActorEventParameter >> 24;
        channel2 = (gActorEventParameter >> 16) & 0xFF;
        packed = gActorEventParameter & 0xFFFF;
        scale = gActorCurrent->animation->animationSpeed;
        if (scale == 0.0f) {
            scale = 0.01f;
        }
        if (packed != 0xFFFF) {
            packed = packed / scale;
        }
        actor_set_timed_expression(gActorCurrent, channel1, channel2, packed, 0);
    }
}

/* Choose the underwater expression at priority zero and preserve the duration. */
void actor_event_set_underwater_expression(void) {
    Actor *actor = gActorCurrent;
    u16 expression;

    if (actor->waterY == -10000.0f || actor->waterY < actor->boxFrontY) {
        return;
    }
    if (actor->health >= 2) {
        expression = 0x2C;
    } else {
        expression = 0x29;
    }
    gActorEventParameter = _SHIFTL(expression, 24, 8) | (gActorEventParameter & 0xFFFF);
    actor_event_set_expression();
}

void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);

void actor_event_finish_climb_up(void) {
    f32 sp34;
    f32 sp30;
    f32 sp2C;

    if (gActorCurrent->in_water == 0) {
        gActorCurrent->gravity = 5.0f;
        gActorCurrent->y_velocity = 0.0f;
    }
    gActorCurrent->y_position += 70.0f;
    gActorCurrent->unk137 = 0;
    gActorCurrent->disable_run = 0;
    math_heading_offset(gActorCurrent->moveAngle, (f32)gActorEventParameter, 0.0f,
                    &sp34, &sp30, &sp2C);
    actor_play_animation(gActorCurrent, 0xF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    gActorCurrent->x_position += sp34;
    gActorCurrent->z_position += sp30;
    gActorCurrent->movementAnimationFlags |= 2;
    gActorCurrent->heightAboveGround = 0.0f;
    gActorCurrent->counter5 = 0x14;
    gActorCurrent->extension->cameraJolt = 0xC;
    gActorCurrent->extension->noCollisionTicks = 0xA;
}
void animation_end_start_climb_down(void) {
    gActorCurrent->y_position = (f32) (gActorCurrent->y_position - 80.0f);
    actor_play_animation(gActorCurrent, 0x297, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    gActorCurrent->movementAnimationFlags = (u8) (gActorCurrent->movementAnimationFlags & 0xFFDF);
    gActorCurrent->counter5 = 0;
    gActorCurrent->disable_run = 0;
    gActorCurrent->extension->climbFromTop = 0;
    gActorCurrent->extension->cameraJolt = 0xC;
}
void actor_event_allow_restart(void) {
    gActorCurrent->unk103 = (s8)gActorEventParameter;
}
void actor_animation_shared_noop(void) {
}

void actor_event_set_child_flag(void) {
    s32 id = gActorEventParameter & 0xFF;
    s32 flag = (gActorEventParameter >> 8) & 0xFF;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((gActors[i].interaction_state != 0) && (id == gActors[i].unkAB) && ((gDebugActorIndex + 1) == gActors[i].parentIndexPlusOne)) {
            gActors[i].unk101 &= ~1;
            gActors[i].unk101 |= flag;
            return;
        }
    }
}
void actor_event_set_immune(void) {
    gActorCurrent->immune = (s8)gActorEventParameter;
}
/* Call context: actor_create_ground_puff: unique active project prototype */
void actor_create_ground_puff(u8, s32, s32, s32, s32, s32, s32, s32, s32);

void actor_event_ground_puff(void) {
    if ((gActorEventParameter != 0) && (gActorCurrent->stickSpeed > 20.0f) && (gActorCurrent->xz_velocity > 20.0f)) {
        gActorCurrent->counter5 = 0;
    }
    actor_create_ground_puff(gDebugActorIndex, 0, 0x18, 0, 0x199, 4, 0xAA, 0xFF, 0);
}
void actor_script_noop_70(void);

void actor_event_copy_script_argument(void) {
    gActorScriptArgument0 = (s8) gActorEventParameter;
    actor_script_noop_70();
}
void actor_event_set_xz_velocity(void) {
    gActorCurrent->xz_velocity = (f32) gActorEventParameter;
}
void actor_event_set_hit_rule_set(void) {
    gActorCurrent->hitRuleSet = (s8)gActorEventParameter;
}
void actor_event_set_turn_steps(void) {
    /* Redundant for byte stores, but both masks preserve IDO's register allocation. */
    gActorCurrent->moveTurnStep = (s8) (gActorEventParameter & 0xFFFF);
    gActorCurrent->faceTurnStep = (s8) (((s32) gActorEventParameter >> 8) & 0xFF);
}
void actor_finish_action_with_child(Actor *, void *);
void *actor_find_child(void *, s32);

void actor_event_remove_child(void) {
    void *temp_v0;

    temp_v0 = actor_find_child(gActorCurrent, 0);
    if (temp_v0 != 0) {
        actor_finish_action_with_child(temp_v0, gActorCurrent);
    }
}
void actor_event_play_effort_voice(void) {
    Actor *temp_a1 = gActorCurrent;
    s32 a0;
    s32 temp_v1;

    if (((temp_a1->waterY - 60.0f) < temp_a1->y_position) || (-10000.0f == temp_a1->waterY)) {
        temp_v1 = random_u32() & 3;
        if (temp_v1 >= 2) {
            a0 = temp_v1 + 0x612;
        } else {
            a0 = temp_v1 + 0x8F;
        }
        temp_a1 = gActorCurrent;
    } else {
        a0 = 9;
    }
    actor_play_voice_sound(a0, temp_a1);
}
void actor_event_set_work_word_1(void) {
    gActorCurrent->unk2E8 = gActorEventParameter;
}
void actor_event_set_work_word_2(void) {
    gActorCurrent->unk2EC = gActorEventParameter;
}
void actor_event_set_health(void) {
    gActorCurrent->health = (s8)gActorEventParameter;
}
void actor_event_noop_45(void) {
}
void actor_event_add_no_shove_flags(void) {
    if (gActorEventParameter == 0) {
        gActorCurrent->noShoveFlags = gActorCurrent->spawnRecord->flags;
        return;
    }
    gActorCurrent->noShoveFlags |= gActorEventParameter;
}
void actor_event_clear_no_shove_flags(void) {
    gActorCurrent->noShoveFlags = (s32) (gActorCurrent->noShoveFlags & ~gActorEventParameter);
}
void actor_event_set_matrix_physics(void) {
    ActorExtension *extension;

    extension = gActorCurrent->extension;
    if (extension != 0) {
        extension->matrix_physics = gActorEventParameter & 0x7F;
    }
    if (gActorEventParameter == 0) {
        gActorCurrent->moveAngle = (u16) gActorCurrent->facingAngle;
    }
}
void actor_event_noop_50(void) {
}
extern s32 scene_camera_above_threshold(s32 arg0);
void particle_emitter_create_if_ready(s32 arg0, s32 arg1, u8 arg2, s32 arg3);

void actor_event_emit_above_threshold(void) {
    if (scene_camera_above_threshold(gLevel) != 0) {
        particle_emitter_create_if_ready(gDebugActorIndex, gActorEventParameter, 0xFF, 0);
    }
}
void actor_create_ground_puff(u8, s32, s32, s32, s32, s32, s32, s32, s32);

void actor_event_two_ground_puffs(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        actor_create_ground_puff(gDebugActorIndex, 0xA, 0x12, 0xC, 0x199, 4, 0xAA, 0xFF, 0);
    }
}
void particle_emitter_create_ground_single(s32, s32, u8, s32);
void particle_emitter_create_ground_pair(s32, s32, s32, s32, u8, s32);
void radial_spikes_create(f32, f32, f32, s32, s32, s32, f32, f32);
void actor_destroy_group_zero_particle_emitters(void);
void actor_fire_joint_2_or_3_tracers(s32);
void actor_create_large_square_effect(void);
void actor_create_small_square_effect(void);

void actor_event_ground_effect(void) {
    switch (gActorEventParameter) {
    case 0:
        if (gActorCurrent->heightAboveGround == 0.0f) {
            radial_spikes_create(gActorCurrent->x_position,
                          gActorCurrent->y_position,
                          gActorCurrent->z_position,
                          30, 30, 7, 0.1f, 0.1f);
        }
        return;
    case 1:
        if ((u32)(random_u32() & 0xFF) < 0x40U) {
            radial_spikes_create(gActorCurrent->x_position,
                          gActorCurrent->y_position,
                          gActorCurrent->z_position,
                          10, 20, 7, 0.03f, 0.02f);
            gActorEventParameter = 0x106;
            actor_event_play_channel2(0x12C, 0x708);
        }
        return;
    case 2:
        particle_emitter_create_ground_single(gDebugActorIndex, 0x10, 0xFF, 0);
        return;
    case 3:
        particle_emitter_create_ground_single(gDebugActorIndex, 0x28, 0xFF, 0);
        return;
    case 4:
        particle_emitter_create_ground_single(gDebugActorIndex, 0x28, 0xFF, 0);
        return;
    case 5:
        particle_emitter_create_ground_pair(gDebugActorIndex, 30, 20, 2, 0xFF, 0);
        return;
    case 6:
        particle_emitter_create_ground_pair(gDebugActorIndex, 18, 12, 2, 0xFF, 0);
        return;
    case 7:
        particle_emitter_create_ground_pair(gDebugActorIndex, 60, 120, 2, 0xFF, 0);
        return;
    case 8:
        actor_create_large_square_effect();
        return;
    case 9:
        actor_fire_joint_2_or_3_tracers(0);
        return;
    case 10:
        actor_fire_joint_2_or_3_tracers(1);
        return;
    case 11:
        actor_create_small_square_effect();
        return;
    case 12:
        particle_emitter_create_ground_pair(gDebugActorIndex, 18, 12, 0, 0xFF, 0);
        return;
    case 13:
        actor_destroy_group_zero_particle_emitters();
        break;
    }
}

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void particle_sprite_scatter_on_square(f32 (*)[3], f32, f32, s32, f32, s32, s32, s32, u8, s32);
void radial_spikes_create(f32, f32, f32, s32, s32, s32, f32, f32);

void actor_create_large_square_effect(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 height;
    f32 width;
    f32 depth;
    s32 i;
    f32 vertices[4][3];
    f32 pos_x;
    f32 pos_z;

    if (gActorCurrent->jointMatrices != 0) {
        width = 270.0f;
        depth = width;
        x = width;
        z = depth;
        height = gActorCurrent->groundY;
        for (i = 0; i < 4; i++) {
            y = 0.0f;
            matrix_transform_point(gActorCurrent->jointMatrices, x, 0.0f, z, &x, &y, &z);
            vertices[i][0] = x;
            vertices[i][1] = height;
            vertices[i][2] = z;
            radial_spikes_create(x, y, z, 0x1E, 0x14, 7, 0.13f, 0.1f);
            if (i == 0) {
                z = depth;
                x = -width;
            } else if (i == 1) {
                x = -width;
                z = -depth;
            } else if (i == 2) {
                x = width;
                z = -depth;
            }
        }
        pos_x = gActorCurrent->x_position;
        pos_z = gActorCurrent->z_position;
        particle_sprite_scatter_on_square(vertices, pos_x, pos_z, 4, gActorCurrent->xz_scale, 0, 4, 4, 0xFF, 0);
    }
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void actor_create_small_square_effect(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 height;
    f32 width;
    f32 depth;
    s32 i;
    f32 vertices[4][3];
    f32 pos_x;
    f32 pos_z;

    if (gActorCurrent->jointMatrices != 0) {
        width = 100.0f;
        depth = width;
        height = gActorCurrent->groundY;
        x = width;
        z = depth;
        for (i = 0; i < 4; i++) {
            y = 0.0f;
            matrix_transform_point(gActorCurrent->jointMatrices, x, 0.0f, z, &x, &y, &z);
            vertices[i][0] = x;
            vertices[i][1] = height;
            vertices[i][2] = z;
            if (i == 0) {
                z = depth;
                x = -width;
            } else if (i == 1) {
                x = -width;
                z = -depth;
            } else if (i == 2) {
                x = width;
                z = -depth;
            }
        }
        pos_x = gActorCurrent->x_position;
        pos_z = gActorCurrent->z_position;
        particle_sprite_scatter_on_square(vertices, pos_x, pos_z, 5, gActorCurrent->xz_scale * 0.5f, 0, 4, 4, 0xFF, 0);
    }
}
s32 sound_actor_is_playing(s32);
s32 sound_actor_channel2_is_playing(u8 *);
s32 func_151F2CDC(void);

s32 actor_event_resolve_sound(Actor *arg0, s32 *arg1, s32 arg2) {
    u32 id;
    u32 value;
    s32 index;
    u8 chance;

    value = *arg1;
    id = value & 0x7FFF;
    if (value & 0x200000) {
        switch (arg2) {
        case 0:
            if (sound_actor_channel2_is_playing((u8 *)arg0) != 0) {
                return 0;
            }
            break;
        case 1:
            if (sound_actor_is_playing((s32)arg0) != 0) {
                return 0;
            }
            break;
        case 2:
            if (func_151F2CDC() == 1) {
                return 0;
            }
            break;
        }
    }
    if (id >= 2000) {
        index = id - 2000;
        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-26): id holds the masked id, then the sound table entry. The debug
        // build (0x1506E334) shows it: this source with chance rolled first gives its code when id is reused, apart from
        // linked addresses and one member offset, and a separate entry grows its stack frame from 48 to 56 bytes. The US ROM
        // alone does not show it, it has the masked id in $v1 and the entry in $v0 (0x1506E54C). With a variable of its own
        // the mask at 0x1506E48C sinks below the switch (score 2030); without index one spill slot moves (score 36).
        id = gActorSoundTables[arg0->soundTableIndex][index];
        if (id == 0) {
            return 0;
        }
        value &= 0xFF200000;
        if (value != 0) {
            value |= id & 0xFFFFFF;
        } else {
            value |= id;
        }
    }
    if ((value >> 16) != 0) {
        chance = random_u32();
        if ((value >> 24) >= chance) {
            u8 shift = (value >> 16) & 0x1F;

            value &= 0x7FFF;
            if (shift) {
                value = sound_pick_variant(value, shift);
            }
        } else {
            return 0;
        }
    }
    *arg1 = value;
    return 1;
}
extern void actor_event_play_channel2(s32 arg0, s32 arg1);
extern s32 actor_event_resolve_sound(Actor *arg0, s32 *arg1, s32 arg2);

void actor_event_play_channel2_to_1800(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0x12C, 0x708);
    }
}
void actor_event_play_channel2_to_800(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0x64, 0x320);
    }
}
void actor_event_play_channel2_to_1300(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0xBE, 0x514);
    }
}
void actor_event_play_channel2_to_3000(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0x12C, 0xBB8);
    }
}
void actor_event_play_channel2_to_4000(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0x2BC, 0xFA0);
    }
}
void actor_event_play_channel2_to_8000(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2(0xBB8, 0x1F40);
    }
}
extern void actor_event_play_channel2_quiet(s32 arg0, s32 arg1);

void actor_event_play_channel2_quiet_to_1800(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2_quiet(0x12C, 0x708);
    }
}
void actor_event_play_channel2_quiet_to_3000(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) {
        actor_event_play_channel2_quiet(0x12C, 0xBB8);
    }
}
/* Call context: actor_event_play_channel2_to_1800: unique active project prototype */

void actor_event_play_sound_on_ground(void) {
    if ((gActorCurrent->heightAboveGround == 0.0f) && (gActorCurrent->hasHit == 0)) {
        actor_event_play_channel2_to_1800();
    }
}
/* Call context: actor_event_play_channel2: unique active project prototype */
/* Call context: actor_event_resolve_sound: unique active project prototype */
s32 sound_id_is_playing(u16);                             /* extern */

void actor_event_play_sound_if_not_playing(void) {
    if ((actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 0) != 0) &&
         (sound_id_is_playing(gActorEventParameterLowHalf) == 0)) {
        actor_event_play_channel2(0x50, 0x320);
    }
}
extern void actor_play_current_voice(s32 arg0, s32 arg1);

void actor_event_play_voice(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 2) != 0) {
        actor_play_current_voice(0x12C, 0x708);
    }
}
extern void actor_event_play_channel1(s32 arg0, s32 arg1);

void actor_event_play_channel1_to_1800(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0x12C, 0x708);
    }
}
void actor_event_play_channel1_to_800(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0x64, 0x320);
    }
}
void actor_event_play_channel1_to_1300(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0xBE, 0x514);
    }
}
void actor_event_play_channel1_to_3000(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0x12C, 0xBB8);
    }
}
void actor_event_play_channel1_to_4000(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0x2BC, 0xFA0);
    }
}
void actor_event_play_channel1_to_8000(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1(0xBB8, 0x1F40);
    }
}
extern void actor_event_play_channel1_quiet(s32 arg0, s32 arg1);

void actor_event_play_channel1_quiet_to_3000(void) {
    if (actor_event_resolve_sound(gActorCurrent, &gActorEventParameter, 1) != 0) {
        actor_event_play_channel1_quiet(0x12C, 0xBB8);
    }
}
u32 actor_find_action_by_kind(s32, void *);
void actor_start_action_phase(u8, void *);

void actor_event_throw_carried(void) {
    u8 index;
    Actor *actor;
    Actor *player;

    player = gActorCurrent;
    index = player->carriedActor - 0x64;
    if (player->carriedActor == 0) {
        return;
    }
    actor = &gActors[index];
    if ((s32)actor->carrierActor >= 0x64) {
        actor->carrierActor = 0;
        actor->xz_velocity = 18.0f;
        actor->y_velocity = 40.0f;
        actor->gravity = 6.0f;
        actor->moveAngle = player->facingAngle;
        actor->parentIndexPlusOne = 0;
        if (actor->id == 0x20) {
            actor->y_velocity = 0.0f;
            actor->noShoveFlags |= 0x200;
            actor->gravity = 0.0f;
            actor->xz_velocity = 0.0f;
        }
        actor->stunned = 0xFE;
        actor->actionPhase = 0;
        actor->actionIndex = actor_find_action_by_kind(0xC, actor);
        actor->animationId.uh = 0xFFFF;
        actor->fallStartY = 1000000.0f;
        actor_start_action_phase(index, actor);
        actor->taskAttributes |= 0x40;
    }
    player = gActorCurrent;
    player->carriedActor = 0;
}

void actor_event_drop_carried(void) {
    u8 index;

    index = gActorCurrent->carriedActor - 0x64;
    if (gActorCurrent->carriedActor == 0) {
        return;
    }
    if ((s32) gActors[index].carrierActor >= 0x64) {
        gActors[index].parentIndexPlusOne = 0;
        gActors[index].carrierActor = 0U;
        gActors[index].xz_velocity = 0.0f;
        gActors[index].y_velocity = 0.0f;
        gActors[index].gravity = 6.0f;
        gActors[index].fallStartY = 1000000.0f;
    }
    gActorCurrent->carriedActor = 0U;
}

void actor_event_loop_in_air(void) {
    if ((0.2f < gActorCurrent->heightAboveGround) && (!(gActorEventParameter & 0x8000) ||
         (gFirstActorY < gActorCurrent->y_position))) {
        gActorEventNewTime = (f32) (gActorEventParameter & 0xFF);
        gActorEventsContinue = 0;
        gActorCurrent->specialCounter = (u8) (gActorCurrent->specialCounter - 1);
    }
}
void actor_event_hold_last_frame(void) {
    AnimationPlayback *entry = gActorCurrent->animation;

    entry->animationId |= 0x8000;
}
void actor_event_set_hop_velocity(void) {
    gActorCurrent->hopVelocity = (s8)gActorEventParameter;
}
void actor_event_start_jump(void) {
    gActorCurrent->counter5 = (s8) gActorEventParameter;
    gActorCurrent->movementAnimationFlags = (s8) (gActorCurrent->movementAnimationFlags | 0x10);
    gActorCurrent->extension->jumpStage = 1;
}
void actor_event_set_movement_animation_flags(void) {
    gActorCurrent->movementAnimationFlags = (s8)gActorEventParameter;
}
void actor_event_block_hover_and_slam(void) {
    gActorCurrent->unkA9 = 5;
    gActorCurrent->extension->jumpStage = 0;
}
void actor_event_set_script_time(void) {
    gActorCurrent->scriptTimer = (s16)gActorEventParameter;
}
void actor_event_set_movement_control(void) {
    gActorCurrent->movementControl = gActorEventParameter;
}
void actor_event_clear_movement_control(void) {
    gActorCurrent->movementControl = (s32) (gActorCurrent->movementControl & ~gActorEventParameter);
}
void actor_event_add_movement_control(void) {
    gActorCurrent->movementControl |= gActorEventParameter;
}
void actor_event_add_task_attributes(void) {
    gActorCurrent->taskAttributes |= gActorEventParameter;
}
void actor_event_clear_task_attributes(void) {
    gActorCurrent->taskAttributes = (s32) (gActorCurrent->taskAttributes & ~gActorEventParameter);
}
void motion_trail_start(void *arg0, s32 arg1, s32 arg2);
void motion_trail_stop(s32 arg0);

void actor_event_motion_trail(void) {
    if (gActorEventParameter != 0) {
        motion_trail_start(gActorCurrent, gActorEventParameter & 0xFFFF, (s32)gActorEventParameter >> 0x10);
        return;
    }
    motion_trail_stop((s32)gActorCurrent);
}
/* Call context: motion_trail_set_hidden_parts: unique active project prototype */
void motion_trail_set_hidden_parts(s32, s32);

void actor_event_hide_trail_parts(void) {
    motion_trail_set_hidden_parts((s32) gActorCurrent, gActorEventParameter);
}
void actor_event_set_wall_script(void) {
    gActorCurrent->wallScriptKey = (s8)gActorEventParameter;
}
void actor_event_start_tile_motion(void) {
    gActorCurrent->tileMotion = (s8) (((s32) gActorEventParameter >> 0x10) & 0xFF);
    gActorCurrent->unk278 = (s16) (((s32) gActorEventParameter >> 0x18) & 0xFF);
    gActorCurrent->unk282 = (s16) (gActorEventParameter & 0xFFFF);
    gActorCurrent->unk284 = 0;
    gActorCurrent->unk285 = 0;
    gActorCurrent->unk286 = 0;
    gActorCurrent->unk287 = 0;
}
void actor_event_set_tile_offset(void) {
    s32 index;
    s16 first;
    s16 second;

    index = (gActorEventParameter >> 16) & 0xFF;
    first = (gActorEventParameter >> 8) & 0xFF;
    second = gActorEventParameter & 0xFF;
    gActorCurrent->unk282 = 0xFFFF;
    gActorCurrent->tileMotion = 5;
    index *= 2;
    (&gActorCurrent->unk284)[index] = first;
    (&gActorCurrent->unk285)[index] = second;
}
void actor_event_stop_tile_motion(void) {
    gActorCurrent->unk282 = 0;
}
s32 actor_shed_piece_ahead(u8 *);

void actor_callback_shed_piece_ahead(s32 selector) {
    if (gActorCurrent->id != 0x8C) {
        actor_shed_piece_ahead((u8 *)gActorCurrent);
    }
}
s32 actor_shed_piece_aside(u8 *arg0);

void actor_callback_shed_piece_aside(s32 selector) {
    actor_shed_piece_aside((u8 *)gActorCurrent);
}

void actor_callback_debris_burst(s32 selector) {
    actor_debris_burst_create(gActorCurrent, 0xFF, 0);
}
s32 actor_start_liquid_stream(Actor *, s16, u8, s32);

void actor_callback_liquid_stream_50(s32 selector) {
    actor_start_liquid_stream(gActorCurrent, 0x32, 0xFF, 1);
}
void actor_callback_liquid_stream(s32 selector) {
    actor_start_liquid_stream(gActorCurrent, -1, 0xFF, 1);
}
void heavy_step_effect_create(u8 *arg0, u8 arg1);

void actor_callback_heavy_step_left(s32 selector) {
    heavy_step_effect_create((u8 *)gActorCurrent, 0);
}
void actor_callback_heavy_step_right(s32 selector) {
    heavy_step_effect_create((u8 *)gActorCurrent, 1);
}
void actor_create_heavy_footstep(u8 *arg0, u8 arg1, u8 arg2);

void actor_callback_heavy_footstep_0(s32 selector) {
    actor_create_heavy_footstep((u8 *)gActorCurrent, 0, 0xFF);
}
void actor_callback_heavy_footstep_1(s32 selector) {
    actor_create_heavy_footstep((u8 *)gActorCurrent, 1, 0xFF);
}
void actor_create_trail_ring_burst(void *arg0, u8 arg1);

void actor_callback_trail_ring_burst(s32 selector) {
    actor_create_trail_ring_burst(gActorCurrent, 0xFF);
}
/* The provider copies descriptor ranges [0x04,0x50), [0x58,0x9C),
 * [0x9C,0xE0), and [0xE0,0x11C), including the final two halfwords.
 * The internal opaque gaps preserve the copied object representation. */
typedef struct Game981E0FlameDescriptor {
    s32 field_000; /* +0x000 */
    u8 * field_004; /* +0x004 */
    u8 field_008; /* +0x008 */
    u8 field_009; /* +0x009 */
    u8 opaque_00A[0x2];
    f32 field_00C; /* +0x00C */
    f32 field_010; /* +0x010 */
    f32 field_014; /* +0x014 */
    f32 field_018; /* +0x018 */
    f32 field_01C; /* +0x01C */
    f32 field_020; /* +0x020 */
    f32 field_024; /* +0x024 */
    f32 field_028; /* +0x028 */
    f32 field_02C; /* +0x02C */
    f32 field_030; /* +0x030 */
    f32 field_034; /* +0x034 */
    s8 field_038; /* +0x038 */
    s8 field_039; /* +0x039 */
    s8 field_03A; /* +0x03A */
    u8 field_03B; /* +0x03B */
    u8 field_03C; /* +0x03C */
    u8 field_03D; /* +0x03D */
    u8 field_03E; /* +0x03E */
    u8 opaque_03F[0x1];
    f32 field_040; /* +0x040 */
    f32 field_044; /* +0x044 */
    f32 field_048; /* +0x048 */
    s8 field_04C; /* +0x04C */
    u8 opaque_04D[0x3];
    u8 field_050; /* +0x050 */
    u8 field_051; /* +0x051 */
    u8 field_052; /* +0x052 */
    u8 field_053; /* +0x053 */
    u8 field_054; /* +0x054 */
    u8 opaque_055[0x3];
    f32 field_058; /* +0x058 */
    f32 field_05C; /* +0x05C */
    s16 field_060; /* +0x060 */
    s16 field_062; /* +0x062 */
    f32 field_064; /* +0x064 */
    f32 field_068; /* +0x068 */
    f32 field_06C; /* +0x06C */
    f32 field_070; /* +0x070 */
    f32 field_074; /* +0x074 */
    f32 field_078; /* +0x078 */
    f32 field_07C; /* +0x07C */
    f32 field_080; /* +0x080 */
    f32 field_084; /* +0x084 */
    f32 field_088; /* +0x088 */
    s16 field_08C; /* +0x08C */
    s16 field_08E; /* +0x08E */
    f32 field_090; /* +0x090 */
    u8 field_094; /* +0x094 */
    u8 field_095; /* +0x095 */
    u8 opaque_096[0x2];
    f32 field_098; /* +0x098 */
    f32 field_09C; /* +0x09C */
    f32 field_0A0; /* +0x0A0 */
    f32 field_0A4; /* +0x0A4 */
    f32 field_0A8; /* +0x0A8 */
    f32 field_0AC; /* +0x0AC */
    s32 field_0B0; /* +0x0B0 */
    s32 field_0B4; /* +0x0B4 */
    s16 field_0B8; /* +0x0B8 */
    s16 field_0BA; /* +0x0BA */
    f32 field_0BC; /* +0x0BC */
    f32 field_0C0; /* +0x0C0 */
    f32 field_0C4; /* +0x0C4 */
    f32 field_0C8; /* +0x0C8 */
    f32 field_0CC; /* +0x0CC */
    f32 field_0D0; /* +0x0D0 */
    f32 field_0D4; /* +0x0D4 */
    s16 field_0D8; /* +0x0D8 */
    s16 field_0DA; /* +0x0DA */
    s16 field_0DC; /* +0x0DC */
    s16 field_0DE; /* +0x0DE */
    f32 field_0E0; /* +0x0E0 */
    f32 field_0E4; /* +0x0E4 */
    f32 field_0E8; /* +0x0E8 */
    f32 field_0EC; /* +0x0EC */
    f32 field_0F0; /* +0x0F0 */
    s16 field_0F4; /* +0x0F4 */
    s16 field_0F6; /* +0x0F6 */
    s16 field_0F8; /* +0x0F8 */
    s16 field_0FA; /* +0x0FA */
    f32 field_0FC; /* +0x0FC */
    f32 field_100; /* +0x100 */
    f32 field_104; /* +0x104 */
    f32 field_108; /* +0x108 */
    f32 field_10C; /* +0x10C */
    f32 field_110; /* +0x110 */
    f32 field_114; /* +0x114 */
    s16 field_118; /* +0x118 */
    s16 field_11A; /* +0x11A */
} Game981E0FlameDescriptor;

void *flamethrower_trail_create(s32, Game981E0FlameDescriptor *, u8, s32);

void actor_callback_flamethrower_joint_12(s32 selector) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = (u8 *)gActorCurrent;
    descriptor.field_008 = gActorCurrent->unique_id;
    descriptor.field_009 = 12;
    descriptor.field_00C = 0.0f;
    descriptor.field_010 = 0.0f;
    descriptor.field_014 = 80.0f;
    descriptor.field_018 = 0.0f;
    descriptor.field_01C = 0.0f;
    descriptor.field_020 = 102.0f;
    descriptor.field_024 = 0.122299999f;
    descriptor.field_028 = 0.600000024f;
    descriptor.field_02C = 1200.0f;
    descriptor.field_040 = 0.656000018f;
    descriptor.field_030 = 26.0f;
    descriptor.field_034 = 4.80000019f;
    descriptor.field_03E = 200;
    descriptor.field_038 = -1;
    descriptor.field_039 = 2;
    descriptor.field_03A = -1;
    descriptor.field_03B = 0;
    descriptor.field_03C = 0;
    descriptor.field_03D = 0;
    descriptor.field_044 = -187.0f;
    descriptor.field_048 = 4.63999987f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 15;
    descriptor.field_054 = 1;
    descriptor.field_050 = 60;
    descriptor.field_051 = 255;
    descriptor.field_052 = 235;
    descriptor.field_053 = 82;
    descriptor.field_058 = 0.00502000004f;
    descriptor.field_05C = 0.00300000003f;
    descriptor.field_060 = 30;
    descriptor.field_062 = 15;
    descriptor.field_064 = 0.606000006f;
    descriptor.field_06C = 0.418000013f;
    descriptor.field_068 = 0.239000008f;
    descriptor.field_070 = 0.205000013f;
    descriptor.field_074 = 1.17700005f;
    descriptor.field_078 = 0.572000027f;
    descriptor.field_07C = 0.819000065f;
    descriptor.field_080 = 0.846000016f;
    descriptor.field_084 = 0.940859973f;
    descriptor.field_088 = 0.942411005f;
    descriptor.field_08C = 12;
    descriptor.field_08E = 21;
    descriptor.field_090 = 0.39200002f;
    descriptor.field_094 = 80;
    descriptor.field_095 = 120;
    descriptor.field_098 = 0.00800000038f;
    descriptor.field_09C = 0.0f;
    descriptor.field_0A0 = 5.0f;
    descriptor.field_0A4 = 100.0f;
    descriptor.field_0A8 = 0.249000013f;
    descriptor.field_0AC = 0.352000028f;
    descriptor.field_0B0 = 4;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 30;
    descriptor.field_0BA = 17;
    descriptor.field_0BC = 14.0f;
    descriptor.field_0C0 = 9.0f;
    descriptor.field_0C4 = 0.5f;
    descriptor.field_0C8 = 0.5f;
    descriptor.field_0CC = 25.0f;
    descriptor.field_0D0 = 0.440000027f;
    descriptor.field_0D4 = 0.451000035f;
    descriptor.field_0D8 = 80;
    descriptor.field_0DA = 120;
    descriptor.field_0DC = 16;
    descriptor.field_0DE = 15;
    descriptor.field_0E0 = 0.0f;
    descriptor.field_0E4 = 5.0f;
    descriptor.field_0E8 = 100.0f;
    descriptor.field_0EC = 0.309000015f;
    descriptor.field_0F0 = 0.312000006f;
    descriptor.field_0F4 = 40;
    descriptor.field_0F6 = 15;
    descriptor.field_0F8 = 80;
    descriptor.field_0FA = 80;
    descriptor.field_0FC = 402.0f;
    descriptor.field_100 = 303.0f;
    descriptor.field_104 = 0.101000004f;
    descriptor.field_108 = 0.198000014f;
    descriptor.field_10C = 45.0f;
    descriptor.field_110 = -0.655000031f;
    descriptor.field_114 = 0.308000028f;
    descriptor.field_118 = 20;
    descriptor.field_11A = 12;
    flamethrower_trail_create(0, &descriptor, 0xFF, 0);
}
void flame_jet_stop();

void actor_callback_stop_flame_jet(s32 selector) {
    flame_jet_stop(gActorCurrent);
}
void actor_callback_flamethrower_joint_13(s32 selector) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = (u8 *)gActorCurrent;
    descriptor.field_008 = gActorCurrent->unique_id;
    descriptor.field_009 = 13;
    descriptor.field_00C = 22.0f;
    descriptor.field_010 = 22.0f;
    descriptor.field_014 = 165.0f;
    descriptor.field_018 = 22.0f;
    descriptor.field_01C = 22.0f;
    descriptor.field_020 = 193.0f;
    descriptor.field_024 = 1.13800001f;
    descriptor.field_028 = 0.795000017f;
    descriptor.field_02C = 370.0f;
    descriptor.field_040 = 0.61500001f;
    descriptor.field_030 = 17.8000011f;
    descriptor.field_034 = 4.9000001f;
    descriptor.field_03E = 159;
    descriptor.field_038 = 0;
    descriptor.field_039 = -1;
    descriptor.field_03A = 0;
    descriptor.field_03B = 0;
    descriptor.field_03C = 0;
    descriptor.field_03D = 0;
    descriptor.field_044 = -191.0f;
    descriptor.field_048 = 7.8499999f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 15;
    descriptor.field_054 = 1;
    descriptor.field_050 = 60;
    descriptor.field_051 = 255;
    descriptor.field_052 = 235;
    descriptor.field_053 = 82;
    descriptor.field_058 = 0.00289999996f;
    descriptor.field_05C = 0.00234999997f;
    descriptor.field_060 = 35;
    descriptor.field_062 = 10;
    descriptor.field_064 = 0.802000046f;
    descriptor.field_06C = 0.367000014f;
    descriptor.field_068 = 0.589000046f;
    descriptor.field_070 = 0.307000011f;
    descriptor.field_074 = 0.614000022f;
    descriptor.field_078 = 0.299000025f;
    descriptor.field_07C = 0.0f;
    descriptor.field_080 = 0.738000035f;
    descriptor.field_084 = 0.962646008f;
    descriptor.field_088 = 0.961867988f;
    descriptor.field_08C = 15;
    descriptor.field_08E = 17;
    descriptor.field_090 = 0.369000018f;
    descriptor.field_094 = 80;
    descriptor.field_095 = 80;
    descriptor.field_098 = 0.0240000002f;
    descriptor.field_09C = 22.0f;
    descriptor.field_0A0 = 58.0f;
    descriptor.field_0A4 = 212.0f;
    descriptor.field_0A8 = 0.200000003f;
    descriptor.field_0AC = 0.105000004f;
    descriptor.field_0B0 = 3;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 25;
    descriptor.field_0BA = 10;
    descriptor.field_0BC = 6.0f;
    descriptor.field_0C0 = 10.0f;
    descriptor.field_0C4 = 0.300000012f;
    descriptor.field_0C8 = 0.200000003f;
    descriptor.field_0CC = 37.0f;
    descriptor.field_0D0 = 0.751000047f;
    descriptor.field_0D4 = 0.322000027f;
    descriptor.field_0D8 = 80;
    descriptor.field_0DA = 80;
    descriptor.field_0DC = 15;
    descriptor.field_0DE = 17;
    descriptor.field_0E0 = 22.0f;
    descriptor.field_0E4 = 130.0f;
    descriptor.field_0E8 = 306.0f;
    descriptor.field_0EC = 0.208000004f;
    descriptor.field_0F0 = 0.193000004f;
    descriptor.field_0F4 = 35;
    descriptor.field_0F6 = 15;
    descriptor.field_0F8 = 80;
    descriptor.field_0FA = 100;
    descriptor.field_0FC = 198.0f;
    descriptor.field_100 = 102.0f;
    descriptor.field_104 = 0.0400000028f;
    descriptor.field_108 = 0.0400000028f;
    descriptor.field_10C = 89.0f;
    descriptor.field_110 = -0.495000035f;
    descriptor.field_114 = 0.443000019f;
    descriptor.field_118 = 15;
    descriptor.field_11A = 17;
    flamethrower_trail_create(0, &descriptor, 0xFF, 0);
}
/* Call context: actor_callback_11_noop: unique active project prototype */
void actor_callback_11_noop(s32, s32, s32);

void actor_callback_11_pass_zeros(s32 parameter) {
    actor_callback_11_noop((s32) gActorCurrent, 0, 0);
}
f32 random_fraction(void);

void actor_callback_tracer_joint_20_x482(s32 owner) {
    register f32 random;

    random = random_fraction();
    owner = (s32)gActorCurrent;
    shot_tracer_attach_sized(owner, *(u8 *)(owner + 0x3B), 0x14, -1, 482.0f,
                  -127.0f, -45.0f, 659.0f, -211.0f, -114.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}
void actor_callback_tracer_joint_20_x241(s32 owner) {
    register f32 random;

    random = random_fraction();
    owner = (s32)gActorCurrent;
    shot_tracer_attach_sized(owner, *(u8 *)(owner + 0x3B), 0x14, -1, 241.0f,
                  -127.0f, -45.0f, 418.0f, -211.0f, -114.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}

void actor_callback_tracer_joint_26(s32 owner) {
    register f32 random;

    random = random_fraction();
    owner = (s32)gActorCurrent;
    shot_tracer_attach_sized(owner, *(u8 *)(owner + 0x3B), 0x1A, -1, -181.0f,
                  -218.0f, -1.0f, -681.0f, -584.0f, -2.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}
u8 player_get_matrix_physics(void);
void twin_gun_fire_slow_bullet(u8 *, u8, u8, s32);
void *twin_gun_fire(u8 *, s32, u8, s32, s16, u8, s32);

void actor_callback_fire_twin_gun(s32 selector) {
    if (player_get_matrix_physics() != 0) {
        twin_gun_fire_slow_bullet((u8 *)gActorCurrent, selector - 0x13, 0xFF, 0);
        return;
    }
    twin_gun_fire((u8 *)gActorCurrent, (selector - 0x13) & 0xFF, 0, 0, -1, 0xFF, 0);
}
void ground_bits_ring_create(Actor *, s16, u8, s32);

void actor_callback_ground_bits_ring_70(s32 selector) {
    ground_bits_ring_create(gActorCurrent, 0x46, 0xFF, 0);
}
void actor_callback_ground_bits_ring_40(s32 selector) {
    ground_bits_ring_create(gActorCurrent, 0x28, 0xFF, 0);
}
void actor_callback_joint_trail_pair_stop(s32 selector) {
    joint_trail_pair_stop();
}
void joint_trail_pair_watch_animation(u8 *arg0);

void actor_callback_joint_trail_pair_watch(s32 selector) {
    joint_trail_pair_watch_animation((u8 *)gActorCurrent);
}
void actor_create_joint_25_impact();

void actor_callback_joint_25_impact(s32 selector) {
    actor_create_joint_25_impact(gActorCurrent, 0xFF);
}
void *flame_jet_create(void *arg0, s32 arg1, u8 arg2, s32 arg3);

void actor_callback_flame_jet_6(s32 selector) {
    flame_jet_create(gActorCurrent, 6, 0xFF, 0);
}
void actor_callback_flame_jet_5(s32 selector) {
    flame_jet_create(gActorCurrent, 5, 0xFF, 0);
}
f32 random_fraction(void);

void actor_callback_tracer_joint_1(s32 selector) {
    register f32 random;

    random = random_fraction();
    // RULE-EXCEPTION: value-neutral (s32) round trip, it makes the ID read share the pointer the first argument loads into $a0 (0x1506FD58
    // lui $a0; lbu $a1,0x3B($a0)); a plain gActorCurrent->unique_id loads it into $v0 and moves it to $a0 (8 instruction diff lines)
    shot_tracer_attach_sized((s32)gActorCurrent, ((Actor *)(s32)gActorCurrent)->unique_id, 1, -1,
                  0.0f, 0, 345.0f, 0.0f, 0, 414.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  1, 50.0f);
}
void actor_create_foot_ripple(u8 *arg0, s32 arg1);

void actor_callback_foot_ripple_0(s32 selector) {
    actor_create_foot_ripple((u8 *)gActorCurrent, 0);
}
void actor_callback_foot_ripple_1(s32 selector) {
    actor_create_foot_ripple((u8 *)gActorCurrent, 1);
}

void actor_callback_four_foot_ripple_0(s32 selector) {
    actor_create_foot_ripple((u8 *)gActorCurrent, 0);
}
/* Call context: actor_create_foot_ripple: unique active project prototype */

void actor_callback_four_foot_ripple_1(s32 selector) {
    actor_create_foot_ripple((u8 *)gActorCurrent, 1);
}
/* Call context: actor_create_foot_ripple: unique active project prototype */

void actor_callback_four_foot_ripple_2(s32 selector) {
    actor_create_foot_ripple((u8 *)gActorCurrent, 2);
}
/* Call context: actor_create_foot_ripple: unique active project prototype */

void actor_callback_four_foot_ripple_3(s32 selector) {
    actor_create_foot_ripple((u8 *)gActorCurrent, 3);
}
/* Call context: actor_callback_41_42_noop: unique active project prototype */
void actor_callback_41_42_noop(s32, s32);

void actor_callback_41_pass_zero(s32 parameter) {
    actor_callback_41_42_noop((s32) gActorCurrent, 0);
}
/* Call context: actor_callback_41_42_noop: unique active project prototype */

void actor_callback_42_pass_one(s32 parameter) {
    actor_callback_41_42_noop((s32) gActorCurrent, 1);
}

void actor_callback_liquid_spray(s32 selector) {
    actor_liquid_spray_create(gActorCurrent);
}
void actor_create_ground_impact(void *arg0, u8 arg1, s32 arg2, u8 arg3);

void actor_callback_ground_impact_0(s32 selector) {
    actor_create_ground_impact(gActorCurrent, 0, 1, 0xFF);
}
void actor_callback_ground_impact_1(s32 selector) {
    actor_create_ground_impact(gActorCurrent, 1, 1, 0xFF);
}
void actor_callback_ground_impact_2(s32 selector) {
    actor_create_ground_impact(gActorCurrent, 2, 1, 0xFF);
}
void actor_create_stomp(Actor *arg0);

void actor_callback_stomp(s32 selector) {
    actor_create_stomp(gActorCurrent);
}
void bite_blood_burst_create(void *, void *);
void *bite_blood_create(void *, u8 *, s16, u8, s32);

void actor_callback_bite_blood(s32 selector) {
    bite_blood_burst_create(gActorCurrent, 0);
    bite_blood_create(gActorCurrent, 0, 0x3E8, 0xFF, 0);
}
void actor_create_ground_splatter(Actor *, u8, s32);

void actor_callback_ground_splatter(s32 selector) {
    actor_create_ground_splatter(gActorCurrent, 0xFF, 1);
}
void actor_create_wide_splatter(u8 *arg0, s32 arg1, s32 arg2);

void actor_callback_wide_splatter(s32 selector) {
    actor_create_wide_splatter((u8 *)gActorCurrent, 0xFF, 1);
}
void actor_create_joint_10_pieces(u8 *arg0, u8 arg1, s32 arg2);

void actor_callback_joint_10_pieces(s32 selector) {
    actor_create_joint_10_pieces((u8 *)gActorCurrent, 0xFF, 1);
}

void actor_callback_joint_0_blood_spray(s32 selector) {
    actor_create_joint_0_blood_spray(gActorCurrent, 0xFF, 1);
}
void rocket_create(u8 *, s32, s32 *, u8, u8, s32);
void actor_callback_fire_rocket(s32 selector) {
    struct { s32 ignoredCount; u8 *owner; s32 zero8; s32 zeroC; } packet;
    s32 kind;
    u8 *owner;

    owner = (u8 *)gActorCurrent;
    packet.ignoredCount = 1;
    packet.zero8 = 0;
    packet.zeroC = 0;
    packet.owner = owner;
    if (gLevel == LEVEL_WMP_BEACH) {
        kind = 3;
    } else {
        kind = 0;
    }
    rocket_create(owner, 0, &packet.ignoredCount, kind, 0xFF, 1);
    rocket_launch_rumble(gActorCurrent);
}
void attached_gun_fire(void *arg0, u8 arg1, s32 arg2);

void actor_callback_fire_attached_gun(s32 selector) {
    attached_gun_fire(gActorCurrent, 0xFF, 1);
}
void actor_create_explosion(Actor *arg0, u8 arg1, s32 arg2);

void actor_callback_explosion(s32 selector) {
    actor_create_explosion(gActorCurrent, 0xFF, 1);
}

void actor_callback_flicker_light(s32 selector) {
    LightSettings descriptor;
    s32 position[3];

    descriptor.flags = 3;
    descriptor.updateCallback = -1;
    descriptor.timer = (random_u32() % 5U) + 4;
    descriptor.callbackSet = 0;
    position[0] = (s32)gActorCurrent->x_position;
    position[1] = (s32)gActorCurrent->y_position;
    position[2] = (s32)gActorCurrent->z_position;
    light_effect_create(&descriptor, position,
                  (random_u32() % 3U) + 4,
                  0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
}
s32 *actor_find_rider(s32);
void actor_event_throw_object(void);
void matrix_transform_offsets(s32 *, s32 *, s32, s32);
void rocket_launch_light_create(void *, u8, s32);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

typedef struct Game981E0NestedState {
    u8 pad0[0x12];
    s16 unk_12;
    u8 unk_14[0x10];
    s16 unk_24;
    u8 unk_26[0xF4];
    s8 field_11A;
    u8 unk_11B[0xD];
    u8 unk_128;
    u8 unk_129[0x3];
    u16 matchItemCharge;
    u8 unk_12E[0x69];
    u8 unk_197;
} Game981E0NestedState;

void actor_callback_launch_rocket(s32 selector) {
    u8 active;
    Actor *owner;
    u8 mode;
    Actor *partner;
    Actor *self;
    struct { s32 ignoredCount; Actor *owner; Actor *partner; u8 *source; } request;
    Vec3f flashStart;
    Vec3f flashEnd;
    f32 ranges[2];
    f32 transformed[3];
    f32 *startPointer;
    f32 *positionPointer;
    s32 index;
    u32 secondRandom;
    u32 firstRandom;

    self = gActorCurrent;
    partner = NULL;
    if (self->id == 0x77) {
        s32 partnerIndex;

        mode = 1;
        owner = self;
        index = (u8)(owner - gActors);
        // RULE-EXCEPTION: compiler-deleted re-assignment, the dead re-fetch of self stops uopt forwarding owner = self into the
        // owner->extension test, so the reference reloads owner from its home (0x15070394 lw t0,168(sp)); without it 720 (+1 t-reg cascade)
        self = gActorCurrent;
        if (index < 2 && (partnerIndex = gMatchPartnerSlots[index]) != 0) {
            active = 1;
            partner = &gActors[partnerIndex];
        } else if (owner->extension->firstPersonView != 0) {
            active = 1;
        } else {
            active = 0;
        }
    } else if (self->id == 0x28) {
        owner = (Actor *)actor_find_rider((s32)self);
        mode = 0;
        if (owner->extension->firstPersonView != 0) {
            active = 1;
        } else {
            active = 0;
        }
    } else {
        return;
    }
    rocket_launch_rumble(owner);
    if (partner != NULL) {
        rocket_launch_rumble(partner);
    }
    if (gMultiplayer != 0) {
        self = gActorCurrent;
        if (self->extension->matchItemFlags & 0x10) {
            gActorEventParameter = 10;
            mode = 2;
            ((struct Game981E0NestedState *)self->extension)->matchItemCharge--;
        } else {
            gActorEventParameter = 9;
        }
    } else {
        gActorEventParameter = 5;
    }
    if (active != 0) {
        request.ignoredCount = 3;
        request.owner = owner;
        request.partner = partner;
        request.source = (u8 *)gActorCurrent;
        rocket_create((u8 *)owner, (s32)partner, &request.ignoredCount, mode, 0xFF, 1);
    } else {
        actor_event_throw_object();
    }
    self = gActorCurrent;
    if (self->jointMatrices != NULL && (self->hiddenViews & 0xF) != 0xF) {
        flashStart = gActorRocketFlashStart;
        flashEnd = gActorRocketFlashEnd;
        ranges[0] = random_fraction() * 30.0f + 40.0f;
        ranges[1] = random_fraction() * 2.512f + 3.5900002f;
        startPointer = &flashStart.x;
        positionPointer = transformed;
        matrix_transform_offsets((s32 *)&startPointer, (s32 *)&positionPointer,
                      (s32)&gActorCurrent->jointMatrices[4], 1);
        firstRandom = random_u32();
        secondRandom = random_u32();
        muzzle_flash_create((s32)gActorCurrent, 4, (s32)&flashStart, (s32)&flashEnd,
                      ranges, firstRandom % 5U + 5, secondRandom % 56U + 200,
                      random_fraction() * 510.0f + 1296.0f,
                      (s32)transformed, 0xFF, 0, -1, 0xFF, 1);
        rocket_launch_light_create(transformed, 0xFF, 1);
    }
}

void actor_fire_lightning_beam(void *arg0, s32 arg1, s32 arg2);

void actor_callback_fire_lightning_beam(s32 selector) {
    actor_fire_lightning_beam(gActorCurrent, (selector - 0x3E) & 0xFF, selector);
}
void actor_stop_lightning_beam(void *arg0, s32 arg1, s32 arg2);

void actor_callback_stop_lightning_beam(s32 selector) {
    actor_stop_lightning_beam(gActorCurrent, (selector - 0x3E) & 0xFF, selector);
}
void *actor_fire_side_bullet(Actor *, s32, s32, s32);

void actor_callback_fire_side_bullets(s32 selector) {
    s32 hiddenParts;
    Actor *actor;

    actor = gActorCurrent;
    hiddenParts = actor->hiddenParts;
    if (!(hiddenParts & 0x10)) {
        actor_fire_side_bullet(actor, 0, 0xFF, 1);
        actor = gActorCurrent;
        hiddenParts = actor->hiddenParts;
    }
    if (!(hiddenParts & 8)) {
        actor_fire_side_bullet(actor, 1, 0xFF, 1);
    }
}
s32 actor_fire_scattered_bullet(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

void actor_callback_fire_scattered_bullet_0(s32 selector) {
    actor_fire_scattered_bullet((u8 *)gActorCurrent, 0, 0xFF, 1);
}
void actor_callback_fire_scattered_bullet_1(s32 selector) {
    actor_fire_scattered_bullet((u8 *)gActorCurrent, 1, 0xFF, 1);
}

void actor_callback_fire_gun_slot_3(s32 selector) {
    gun_slot_3_fire(gActorCurrent, 0xFF, 1);
}

void actor_callback_blast_gun_slot_3(s32 selector) {
    gun_slot_3_blast(gActorCurrent, 0xFF, 1, 0, 0);
}

void actor_callback_fire_gun_slot_2(s32 selector) {
    gun_slot_2_fire(gActorCurrent, 0xFF, 1);
}

void actor_callback_blast_gun_slot_2(s32 selector) {
    gun_slot_2_blast(gActorCurrent, 0xFF, 1, 0, 0);
}

void actor_callback_flamethrower_joint_9(s32 selector) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = (u8 *)gActorCurrent;
    descriptor.field_008 = gActorCurrent->unique_id;
    descriptor.field_009 = 9;
    descriptor.field_00C = -4.73400116f;
    descriptor.field_010 = -111.957596f;
    descriptor.field_014 = 33.4733963f;
    descriptor.field_018 = -8.83799744f;
    descriptor.field_01C = -159.75f;
    descriptor.field_020 = 33.4733963f;
    descriptor.field_024 = 0.277999997f;
    descriptor.field_028 = 0.828000069f;
    descriptor.field_02C = 312.0f;
    descriptor.field_040 = 0.324999988f;
    descriptor.field_030 = 7.0999999f;
    descriptor.field_034 = 5.0f;
    descriptor.field_03E = 0xB4;
    descriptor.field_038 = -1;
    descriptor.field_039 = 1;
    descriptor.field_03A = -1;
    *(s8 *)&descriptor.field_03B = -1;
    *(s8 *)&descriptor.field_03C = -1;
    *(s8 *)&descriptor.field_03D = -1;
    descriptor.field_044 = -232.0f;
    descriptor.field_048 = 9.06999969f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 0xF;
    descriptor.field_054 = 0x11;
    descriptor.field_050 = 0x3C;
    descriptor.field_051 = 0xFF;
    descriptor.field_052 = 0xEB;
    descriptor.field_053 = 0x52;
    descriptor.field_058 = 0.00688999984f;
    descriptor.field_05C = 0.0103799999f;
    descriptor.field_060 = 0x19;
    descriptor.field_062 = 0xA;
    descriptor.field_064 = 0.367000014f;
    descriptor.field_06C = 0.256000012f;
    descriptor.field_068 = 0.350000024f;
    descriptor.field_070 = 0.205000013f;
    descriptor.field_074 = 0.776000023f;
    descriptor.field_078 = 0.811000049f;
    descriptor.field_07C = 0.125f;
    descriptor.field_080 = 1.31100011f;
    descriptor.field_084 = 0.935118973f;
    descriptor.field_088 = 0.943452001f;
    descriptor.field_08C = 0xC;
    descriptor.field_08E = 0x15;
    descriptor.field_090 = 0.307000011f;
    descriptor.field_094 = 0x50;
    descriptor.field_095 = 0x50;
    descriptor.field_098 = 0.00200000009f;
    descriptor.field_09C = -8.83799744f;
    descriptor.field_0A0 = -159.75f;
    descriptor.field_0A4 = 33.4733963f;
    descriptor.field_0A8 = 0.300000012f;
    descriptor.field_0AC = 0.401000023f;
    descriptor.field_0B0 = 4;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 0x1A;
    descriptor.field_0BA = 0x10;
    descriptor.field_0BC = 6.0f;
    descriptor.field_0C0 = 5;
    descriptor.field_0C4 = 0.300000012f;
    descriptor.field_0C8 = 0.300000012f;
    descriptor.field_0CC = 50.0f;
    descriptor.field_0D0 = 0.0f;
    descriptor.field_0D4 = 0.712000012f;
    descriptor.field_0D8 = 0x50;
    descriptor.field_0DA = 0x78;
    descriptor.field_0DC = 0xF;
    descriptor.field_0DE = 0x11;
    descriptor.field_0E0 = -8.83799744f;
    descriptor.field_0E4 = -159.75f;
    descriptor.field_0E8 = 33.4733963f;
    descriptor.field_0EC = 0.204000011f;
    descriptor.field_0F0 = 0.504000008f;
    descriptor.field_0F4 = 0x1E;
    descriptor.field_0F6 = 0xF;
    descriptor.field_0F8 = 0x50;
    descriptor.field_0FA = 0x50;
    descriptor.field_0FC = 140.0f;
    descriptor.field_100 = 182.0f;
    descriptor.field_104 = 0.160000011f;
    descriptor.field_108 = 0.113000005f;
    descriptor.field_10C = 42.0f;
    descriptor.field_110 = -0.518000007f;
    descriptor.field_114 = 0.376000017f;
    descriptor.field_118 = 0xA;
    descriptor.field_11A = 0x19;
    flamethrower_trail_create(0, &descriptor, 0xFF, 0);
}
void flamethrower_trail_stop();

void actor_callback_stop_flamethrower(s32 selector) {
    flamethrower_trail_stop(gActorCurrent);
}
void actor_explode_as_missile(u8 hitMode);

void missile_explode(Actor *, Actor *, WorldVector *, u8, s32, s32, s32);

void actor_explode_as_missile(u8 hitMode) {
    WorldVector position;
    Actor *missile = gActorCurrent;

    position.x = missile->x_position;
    position.y = missile->y_position;
    position.z = missile->z_position;
    missile_explode(
        missile->owner ? &gActors[missile->owner - 1] : missile,
        missile, &position, hitMode, 0, 0xFF, 0);
}
void actor_callback_explode_as_missile_1(s32 selector) {
    actor_explode_as_missile(1);
}
void actor_callback_explode_as_missile_0(s32 selector) {
    actor_explode_as_missile(0);
}

void matrix_transform_offset(const f32 *, f32 *, s32);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void actor_callback_muzzle_flash(s32 selector) {
    Vec3f flashStart;
    Vec3f flashEnd;
    f32 ranges[2];
    f32 transformed[3];
    LightSettings descriptor;
    s32 position[3];

    flashStart = gActorMuzzleFlashStart;
    flashEnd = gActorMuzzleFlashEnd;
    if ((gActorCurrent->jointMatrices != 0) &&
        ((gActorCurrent->hiddenViews & 0xF) != 0xF)) {
        ranges[0] = random_fraction() * 101.0f + 151.0f;
        ranges[1] = random_fraction() * 4.0f + 4.0f;
        matrix_transform_offset(&flashStart.x, transformed,
                      (s32)&gActorCurrent->jointMatrices[1]);
        muzzle_flash_create((s32)gActorCurrent, 1, (s32)&flashStart, (s32)&flashEnd,
                      ranges, random_u32() % 6U + 5,
                      random_u32() % 156U + 100,
                      random_fraction() * 2496.0f + 3496.0f,
                      (s32)transformed, 0xFF, 0, -1, 0xFF, 0);
        descriptor.flags = 3;
        descriptor.updateCallback = -1;
        descriptor.timer = random_u32() % 6U + 10;
        descriptor.callbackSet = 0;
        position[0] = (s32)transformed[0];
        position[1] = (s32)transformed[1];
        position[2] = (s32)transformed[2];
        light_effect_create(&descriptor, position,
                      random_u32() % 201U + 55,
                      0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0);
    }
}
void actor_create_twin_muzzle_flash(s32 arg0);

void explosion_shake_views(f32 *, f32, f32, f32, u8, u8, s32);

void actor_create_twin_muzzle_flash(s32 firstJoint) {
    Vec3f flashStart;
    Vec3f flashEnd;
    f32 ranges[2];
    Vec3f transformed;
    LightSettings descriptor;
    s32 position[3];

    flashStart = gActorTwinFlashStart;
    flashEnd = gActorTwinFlashEnd;
    if ((gActorCurrent->jointMatrices != 0) &&
        ((gActorCurrent->hiddenViews & 0xF) != 0xF)) {
        ranges[0] = random_fraction() * 180.0f + 150.0f;
        ranges[1] = 2.0f * random_fraction() + 2.5f;
        matrix_transform_offset(&flashStart.x, (f32 *)&transformed,
                      (s32)&gActorCurrent->jointMatrices[((u8 *)&firstJoint)[3] != 0 ? 1 : 2]);
        muzzle_flash_create((s32)gActorCurrent, ((u8 *)&firstJoint)[3] != 0 ? 1 : 2,
                      (s32)&flashStart, (s32)&flashEnd, ranges,
                      random_u32() % 5U + 5,
                      random_u32() % 156U + 100,
                      random_fraction() * 4000.0f + 4000.0f,
                      (s32)&transformed, 0xFF, 0, -1, 0xFF, 0);
        descriptor.flags = 3;
        descriptor.updateCallback = -1;
        descriptor.timer = random_u32() % 5U + 3;
        descriptor.callbackSet = 0;
        position[0] = (s32)transformed.x;
        position[1] = (s32)transformed.y;
        position[2] = (s32)transformed.z;
        light_effect_create(&descriptor, position,
                      random_u32() % 201U + 55,
                      0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0);
        explosion_rumble_create(&transformed, 506.0f, 1013.0f,
                      0.0009871669f, 0xF, 0x14, 0xFF, 0);
        explosion_shake_views((f32 *)&transformed, 506.0f, 1013.0f,
                      0.0009871669f, 5, 0xFF, 0);
    }
}
void actor_callback_twin_muzzle_flash_joint_2(s32 selector) {
    actor_create_twin_muzzle_flash(0);
}
void actor_callback_twin_muzzle_flash_joint_1(s32 selector) {
    actor_create_twin_muzzle_flash(1);
}
void actor_gunfire_create(Actor *arg0, Actor *arg1, u8 arg2, u8 arg3);

void actor_callback_start_gunfire(s32 selector) {
    actor_gunfire_create(gActorCurrent, 0, 1, gActorCurrent->animationId.ub[1]);
}
void gun_slot_5_fire(u8 *, s32, s32);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void actor_callback_fire_gun_slot_5(s32 selector) {
    RumbleEffectParams packet;

    gun_slot_5_fire((u8 *)gActorCurrent, 0xFF, 1);
    if (gActorCurrent->camera != 0) {
        packet.flags = 1;
        packet.timer = (s16) ((random_u32() % 7U) + 0xA);
        packet.viewMask = (s8) (1 << gActorCurrent->camera->viewIndex);
        packet.strength = (s8) ((random_u32() % 7U) + 2);
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
u8 player_get_matrix_physics(void);
void actor_gun_fire_bullet(u8 *, s32, s32);
void actor_gun_fire_slow_bullet(u8 *, s32, s32);

void actor_callback_fire_carried_gun(s32 selector) {
    RumbleEffectParams packet;

    if (player_get_matrix_physics() != 0) {
        actor_gun_fire_slow_bullet((u8 *)gActorCurrent, 0xFF, 1);
    } else {
        actor_gun_fire_bullet((u8 *)gActorCurrent, 0xFF, 1);
    }
    if (gActorCurrent->camera != 0) {
        packet.flags = 1;
        packet.timer = (s16)((random_u32() % 5U) + 0xF);
        packet.viewMask = (s8)(1 << gActorCurrent->camera->viewIndex);
        packet.strength = (s8)((random_u32() & 3) + 3);
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
void shotgun_fire(Actor *, u8, u8, u8, s32);

void actor_callback_shotgun_far(s32 selector) {
    shotgun_fire(gActorCurrent, 1, 0, 0xFF, 1);
}
void actor_callback_shotgun(s32 selector) {
    shotgun_fire(gActorCurrent, 0, 0, 0xFF, 1);
}
void actor_callback_shotgun_last(s32 selector) {
    shotgun_fire(gActorCurrent, 0, 1, 0xFF, 1);
}
void shell_casing_create_at_joint(void *, void *, void *, u8, f32, u8, s32);

void actor_callback_shotgun_casing(s32 selector) {
    shell_casing_create_at_joint(gActorCurrent, &gShotgunCasingOffset, &gShotgunCasingEndOffset, gShotgunJoint,
                                 1.0f, 0xFF, 1);
}
extern void gun_smoke_stop(void *arg0);
void gun_smoke_create(u8 *, u8, s16, u8, s32);

void actor_callback_gun_smoke_4(s32 selector) {
    gun_smoke_stop(gActorCurrent);
    gun_smoke_create((u8 *)gActorCurrent, 4, 0x78, 0xFF, 1);
}
void actor_callback_gun_smoke_2(s32 selector) {
    gun_smoke_stop(gActorCurrent);
    gun_smoke_create((u8 *)gActorCurrent, 2, 0x78, 0xFF, 1);
}
void actor_callback_gun_smoke_3(s32 selector) {
    gun_smoke_stop(gActorCurrent);
    gun_smoke_create((u8 *)gActorCurrent, 3, 0x78, 0xFF, 1);
}
void actor_callback_noop_91(s32 parameter) {

}

void actor_callback_start_joint_strand(s32 code) {
    joint_strand_create(gActorCurrent, code - 0x55, 0xFF, 1);
}

void actor_callback_stop_joint_strands(s32 selector) {
    joint_strands_stop(gActorCurrent);
}
void actor_get_joint_5_point(void *, f32 *);
void spark_trail_burst_create_large();

void actor_callback_large_spark_trail_burst(s32 selector) {
    f32 position[3];

    if ((gActorCurrent->jointMatrices != 0) && ((gActorCurrent->hiddenViews & 0xF) != 0xF)) {
        actor_get_joint_5_point(gActorCurrent, &position[0]);
        spark_trail_burst_create_large(&position[0], 0xFF, 1);
    }
}


void actor_callback_rumble(s32 selector) {
    Vec3f position;
    Actor *source;

    source = gActorCurrent;
    position.x = source->x_position;
    position.y = source->y_position;
    position.z = source->z_position;
    explosion_rumble_create(&position, 1502.0f, 3000.0f, 0.00033333333f, 0xC, 0xF, 0xFF, 0);
}
void *actor_find_by_id(u8);
void actor_create_glow(void *);
void actor_mist_trail_create(void *);

void actor_callback_start_glow_of_actor_18(s32 selector) {
    void *object;

    object = actor_find_by_id(0x12);
    if (object != 0) {
        actor_create_glow(object);
        actor_mist_trail_create(object);
        light_effect_create_on_actor(object, 1, 2, 0x12C, 0x46, 0xFF, 0x82, 0, 0xFF, 1);
    }
}

void actor_callback_stop_glow_of_actor_18(s32 selector) {
    struct {
        Actor *actor;
        u8 actorKey;
        u8 unk_5[3];
    } event;
    void *actor = actor_find_by_id(0x12);
    if (actor != 0) {
        event.actor = actor;
        event.actorKey = ((Actor *)actor)->unique_id;
        /* Both callees take pointers, but the integer address (s32)&event is
         * what IDO saves once and reloads for the second call; a plain &event
         * is recomputed per call (CURRENT 300). */
        sprite_effect_send_event((void *)(s32)&event, 0x43);
        timed_effect_send_event((void *)(s32)&event, 0x43);
    }
}
void twin_jets_create_timed(u8 *arg0, u8 arg1, s32 arg2);

void actor_callback_twin_jets(s32 selector) {
    twin_jets_create_timed((u8 *)gActorCurrent, 0xFF, 1);
}
void actor_stop_particle_emitters(void *arg0);

void actor_callback_stop_particle_emitters(s32 selector) {
    actor_stop_particle_emitters(gActorCurrent);
}

void actor_callback_small_casing(s32 selector) {
    shell_casing_create_at_joint(gActorCurrent, &gSmallCasingOffset, &gSmallCasingEndOffset, gSmallCasingJoint,
                                 0.7f, 0xFF, 1);
}
void matrix_transform_offset(const f32 *, f32 *, s32);
void spark_burst_create(f32 *, u8, s32);

void actor_callback_sparks_at_foot(s32 selector) {
    f32 vector[3];
    const u8 joints[4] = { 13, 16, 24, 27 };

    if ((gActorCurrent->jointMatrices != 0) ||
        ((gActorCurrent->hiddenViews & 0xF) == 0xF)) {
        matrix_transform_offset(&gVectorZero.x, vector,
                      (s32)&gActorCurrent->jointMatrices[joints[random_u32() & 3]]);
        vector[1] = gActorCurrent->groundY + 20.0f;
        spark_burst_create(vector, 0xFF, 1);
    }
}

/* The tables of the next functions; they stand after the four joint numbers above in the ROM. */
const f32 gActorStunnedDripOffset[3] = { 0.0f, 17.0f, 7.0f };
const f32 gWoundSprayAndPiecesOffsets[3][3] = { { 0.0f, 2.0f, 145.0f }, { 62.0f, 11.0f, 114.0f }, { -62.0f, 11.0f, 114.0f } };
const s32 gActorWoundPieceModels[6] = { 57, 17, 18, 19, 20, 21 };
const f32 gActorWoundPieceScales[6] = { 1.0f, 1.0f, 1.0f, 1.0f, 1.0f, 1.0f };
void actor_create_joint_5_splash(u8 *arg0, u8 arg1, u8 arg2, s32 arg3);

void actor_callback_joint_5_splash_0(s32 selector) {
    actor_create_joint_5_splash((u8 *)gActorCurrent, 0, 0xFF, 1);
}
void actor_callback_joint_5_splash_1(s32 selector) {
    actor_create_joint_5_splash((u8 *)gActorCurrent, 1, 0xFF, 1);
}
void actor_callback_joint_5_splash_2(s32 selector) {
    actor_create_joint_5_splash((u8 *)gActorCurrent, 2, 0xFF, 1);
}
void actor_create_joint_2_spray(u8 *arg0, u8 arg1, s32 arg2);

void actor_callback_joint_2_spray(s32 selector) {
    actor_create_joint_2_spray((u8 *)gActorCurrent, 0xFF, 1);
}
void collision_get_actor_ground(void *, void *);
void matrix_transform_offset(const f32 *, f32 *, s32);
void liquid_wound_spray_create_small(f32 *, void *, u8, u8, s32);

void actor_callback_drip_over_stunned_player(s32 selector) {
    struct {
        u8 packet[0x24];
        f32 result;
        u8 pad[8];
    } locals;

    if (!(random_u32() & 1) &&
        (gActorCurrent->jointMatrices != 0) &&
        ((gActorCurrent->hiddenViews & 0xF) != 0xF) &&
        (gActors[0].stunned != 0) &&
        (gActors[0].health > 0)) {
        collision_get_actor_ground(locals.packet, gActorCurrent);
        matrix_transform_offset(gActorStunnedDripOffset, &locals.result,
                      (s32)&gActorCurrent->jointMatrices[15]);
        liquid_wound_spray_create_small(&locals.result, locals.packet, 0, 0xFF, 1);
    }
}
void liquid_wound_spray_create(f32 *, void *, u8, u8, s32);
void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

void actor_callback_wound_spray_and_pieces(s32 selector) {
    Vec3f point;
    u8 collision[0x24];

    if ((gActorCurrent->jointMatrices != 0) &&
        ((gActorCurrent->hiddenViews & 0xF) != 0xF)) {
        matrix_transform_offset(gWoundSprayAndPiecesOffsets[random_u32() % 3U], &point.x,
                      (s32)&gActorCurrent->jointMatrices[7]);
        collision_get_actor_ground(collision, gActorCurrent);
        if (random_u32() & 1) {
            if (random_u32() & 1) {
                liquid_wound_spray_create(&point.x, collision, 0, 0xFF, 1);
            } else {
                liquid_wound_spray_create_small(&point.x, collision, 0, 0xFF, 1);
            }
        }
        if (random_u32() & 1) {
            RandomModelBurst config;

            config.countBase = 8;
            config.countRange = 5;
            config.position = point;
            config.yawBase = 0;
            config.yawRange = 0xFF;
            config.pitchBase = -0x40;
            config.pitchRange = 0x3C;
            config.speedBase = 10.0f;
            config.speedRange = 10.0f;
            config.lifeBase = 0x19;
            config.lifeRange = 0x14;
            config.gravityBase = -0.97800004f;
            config.gravityRange = 0.263f;
            config.sizeBase = 0.096f;
            config.sizeRange = 0.07f;
            config.spinRange = 21.892f;
            model_effect_emit(&config, gActorWoundPieceModels, gActorWoundPieceScales,
                          6, 25.0f, 0, 0xFF, 1);
        }
    }
}

void actor_callback_joint_19_spark_burst(s32 selector) {
    actor_create_joint_19_spark_burst(gActorCurrent, 0xFF, 1);
}

void actor_event_run_callback(void) {
    void (*callback)(s32);

    callback = gActorCallbacks[gActorEventParameter];
    if (callback != 0) {
        callback(gActorEventParameter);
    }
}
/* Call context: actor_event_run_callback: unique active project prototype */
/* Call context: actor_get_first_child: unique active project prototype */
void * actor_get_first_child(void *);

void actor_event_run_callback_on_child(void) {
    Actor *actor;
    Actor *saved;

    actor = actor_get_first_child(gActorCurrent);
    if (actor != 0) {
        saved = gActorCurrent;
        gActorCurrent = actor;
        actor_event_run_callback();
        gActorCurrent = saved;
    }
}
void actor_event_start_ground_effect(void) {
    actor_start_ground_effect((u8 *)gActorCurrent, gActorEventParameter);
}
void actor_event_start_surface_effect(void) {
    actor_start_surface_effect(gActorCurrent, gActorEventParameter);
}
void actor_event_set_acceleration(void) {
    gActorCurrent->acceleration = (s8)gActorEventParameter;
}
void actor_event_set_deceleration(void) {
    gActorCurrent->deceleration = (s8)gActorEventParameter;
}
/* Call context: actor_play_animation: unique active project prototype */

void actor_event_play_animation_from(void) {
    gActorEventNewTime = (f32) (gActorEventParameter & 0xFF);
    gActorCurrent->wantedAnimation = (u16) (((s32) gActorEventParameter >> 8) & 0xFF);
    actor_play_animation(gActorCurrent, (s32) gActorCurrent->wantedAnimation, 1.2f, 3.0f, gActorEventNewTime, 0.0f, 0);
}
void animation_end_play_59(void) {
    actor_play_animation(gActorCurrent, 0x59, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void animation_end_play_24(void) {
    actor_play_animation(gActorCurrent, 0x24, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void actor_event_finish_death(void) {
    player_finish_death(gActorCurrent, gActorEventParameter);
}

void actor_event_skip_in_cutscene(void) {
    if (gCutsceneState[0] == 1) {
        gActorCurrent->specialCounter = (u8) (gActorCurrent->specialCounter + 1);
    }
}
void actor_event_end_action_phase_on_ground(void) {
    if (gActorCurrent->heightAboveGround == 0.0f) {
        gActorCurrent->actionPhaseTime = 0;
    }
}
/* Call context: actor_play_animation: unique active project prototype */

void actor_event_throw_rider(void) {
    Actor *base;
    Actor *entry;
    s32 found;
    s32 mode;
    s32 visible;
    s32 i;

    visible = 1;
    mode = 0x194;
    base = gActors;
    if (gActorEventParameter == 0) {
        found = -1;
        entry = base;
        for (i = 0; i < 0x19; i++) {
            if (entry->parentIndexPlusOne == (gDebugActorIndex + 1)) {
                found = i;
                break;
            }
            entry++;
        }
        if ((found + 1) != base->platformIndexPlusOne) {
            return;
        }
        base->moveAngle = gActorCurrent->moveAngle + 0x8000;
        base->fallStartY = -5000.0f;
    } else {
        if (gActorCurrent->unk2E8 >= 0x71) {
            mode = 0x2E5;
            gActorCurrent->unk_2D8[2] = 0.0f;
        } else {
            mode = 0x32;
            base->moveAngle = gActorCurrent->moveAngle;
            if (gActorCurrent->scriptState != 0) {
                base->fallStartY = gFirstActorY + 800.0f;
            }
            visible = 0;
        }
        gActorCurrent->unk2E4.w = 0x32;
    }
    base->y_velocity = gActorCurrent->unk_2D8[0];
    base->gravity = gActorCurrent->unk_2D8[1];
    base->xz_velocity = gActorCurrent->unk_2D8[2];
    base->counter3 = 1;
    actor_play_animation(base, mode & 0xFFFF, 1.0f, 2.0f, 6.0f, 0.0f, 0);
    gFirstActorExtension->jumpStage = visible;
    if (base->camera != 0) {
        base->camera->specialFlags |= 0x400;
    }
}
extern void actor_fade(Actor *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);

void actor_event_fade(void) {
    s32 red;
    s32 green;
    s32 blue;

    blue = gActorEventParameter & 0xFF;
    green = (gActorEventParameter >> 8) & 0xFF;
    red = (gActorEventParameter >> 16) & 0xFF;
    actor_fade(gActorCurrent, red, blue, green, 0);
}
void *actor_find_child(void *arg0, s32 arg1);

void *actor_get_first_child(void *arg0) {
    return actor_find_child(arg0, 0);
}

void *actor_find_child(void *arg0, s32 arg1) {
    s32 id;
    s32 count;
    s32 i;

    id = ((Actor *)arg0 - gActors) + 1;
    count = 0;
    for (i = 0; i < 25; i++) {
        if (id == gActors[i].parentIndexPlusOne) {
            if (count == arg1) {
                return &gActors[i];
            }
            count++;
        }
    }
    return NULL;
}
void actor_event_fade_child(void) {
    Actor *actor;
    s32 hi;
    s32 lo;

    actor = actor_get_first_child(gActorCurrent);
    if (actor != 0) {
        hi = gActorEventParameter >> 8;
        lo = gActorEventParameter & 0xFF;
        actor_fade(actor, 2, hi, lo, 0);
    }
}
void actor_event_show_only_parts(void) {
    gActorCurrent->hiddenParts = ~(gActorEventParameter | 1);
}
void actor_event_show_parts(void) {
    gActorCurrent->hiddenParts = (s32) (gActorCurrent->hiddenParts & ~gActorEventParameter);
}
void actor_event_hide_parts(void) {
    gActorCurrent->hiddenParts |= gActorEventParameter;
}
/* Call context: actor_remove: unique active project prototype */
/* Call context: actor_find_by_id: unique active project prototype */
void actor_remove(u8 *, s32);
void * actor_find_by_id(u8);

void actor_event_remove_actor(void) {
    u8 *temp_v0;

    temp_v0 = actor_find_by_id(gActorEventParameterLowByte);
    if (temp_v0 != 0) {
        actor_remove(temp_v0, 0);
    }
}
/* Call context: actor_remove: unique active project prototype */
/* Call context: actor_find_by_id: unique active project prototype */

void actor_event_remove_attached_actor(void) {
    Actor *temp_v0;

    temp_v0 = actor_find_by_id(gActorEventParameterLowByte);
    if ((temp_v0 != 0) && (temp_v0->parentIndexPlusOne != 0)) {
        actor_remove((u8 *)temp_v0, 0);
    }
}
typedef struct Game981E0ActorState {
    u8 unk_0[0x12];
    s16 unk_12;
    u8 unk_14[0x64];
    s8 unk_78;
    u8 unk_79[0xF7];
    f32 unk_170;
    u8 unk_174[0x24];
    u8 unk_198;
    u8 unk_199[2];
    s8 unk_19B;
    u16 unk_19C;
} Game981E0ActorState;


void actor_reset(Actor *);
s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);

void actor_event_spawn_child(void) {
    Actor *object;
    s32 value;
    s32 parameter;
    s32 index;
    s32 result;
    s32 enabled;
    Actor *actor;

    parameter = (gActorEventParameter >> 8) & 0x7F;
    enabled = (gActorEventParameter >> 15) & 1;
    value = (gActorEventParameter >> 16) & 0xFF;
    result = spawn_find_index_by_id(gActorEventParameter);
    if (result != -1) {
        gSpawnStates[result] = 0;
        index = result;
        if (!(value & 0x80)) {
            index = result;
            object = actor_find_by_spawn_index(result);
            if (object != 0) {
                actor_remove((u8 *)object, 0);
                actor_reset(object);
            }
        }
        gSpawnRecords[index].inactive = 0;
        result = actor_spawn(&gSpawnRecords[index], index, 0, 0, 0);
        if (result != 0) {
            actor = gActors + result - 1;
            if (actor != 0) {
                actor->parentIndexPlusOne = (gActorCurrent - gActors) + 1;
                actor->parentJoint = parameter;
                if (enabled != 0) {
                    actor->unk101 = 0;
                } else {
                    actor->unk101 = 4;
                }
                actor->scriptKey = value & 0x7F;
                actor->owner = gDebugActorIndex + 1;
                actor->x_position = gActorCurrent->x_position;
                actor->y_position = gActorCurrent->y_position;
                actor->z_position = gActorCurrent->z_position;
                if (gMultiplayer != 0 && gActorCurrent->id == 0x53) {
                    gActorCurrent->scriptTarget = actor - gActors;
                }
                if (gLevel == LEVEL_WMP_RAPTOR && actor->id == 0x16) {
                    actor->hiddenParts |= 2;
                }
            }
        }
    }
}
struct GrabDripActor;
void actor_maybe_create_grab_drip(struct GrabDripActor *, struct GrabDripActor *);

void actor_event_grab_target(void) {
    s32 high_value;
    u8 value;
    Actor *actor;

    if ((gMultiplayer == 0) && (gActorCurrent->scriptTarget == 0)) {
        return;
    }
    value = gActorEventParameter;
    high_value = gActorEventParameter >> 16;
    actor = &gActors[gActorCurrent->scriptTarget];
    actor->parentIndexPlusOne = gDebugActorIndex + 1;
    actor->parentJoint = high_value;
    actor->unk101 = 4;
    actor->stunned = 0;
    actor->immune = 0xFF;
    actor->scriptCommand = 0;
    actor->collisionRadius = 0;
    actor->collisionHalfHeight = 0;
    actor->scriptKey = value;
    actor->collisionRadiusOverHeight = 1.0f;
    actor->collisionHeightOverRadius = 1.0f;
    actor->hitRadiusOverHeight = 1.0f;
    actor->hitHeightOverRadius = 1.0f;
    actor_maybe_create_grab_drip((struct GrabDripActor *) &gActors[gDebugActorIndex], (struct GrabDripActor *) actor);
}
void actor_event_attach_target(void);

void actor_event_attach_target(void) {
    s32 value = gActorEventParameter >> 16;
    Actor *record = &gActors[gActorCurrent->scriptTarget];

    record->parentIndexPlusOne = gDebugActorIndex + 1;
    record->parentJoint = value;
    record->unk101 = 4;
}

void actor_event_set_animation_speed(void) {
    gActorCurrent->animation_speed = (f32) gActorEventParameter * 0.1f;
    gActorCurrent->animation->animationSpeed = gActorCurrent->animation_speed;
}

void actor_event_set_children_script(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((gActors[i].interaction_state != 0) && ((gDebugActorIndex + 1) == gActors[i].parentIndexPlusOne)) {
            gActors[i].scriptCommand = 0;
            gActors[i].scriptKey = gActorEventParameter;
        }
    }
}
void actor_remove(u8 *arg0, s32 arg1);

void animation_end_remove(void) {
    actor_remove((u8 *)gActorCurrent, 0);
}
void animation_end_remove_mode_1(void) {
    actor_remove((u8 *)gActorCurrent, 1);
}
/* Call context: actor_play_animation: unique active project prototype */

void animation_end_play_2c(void) {
    actor_play_animation(gActorCurrent, 0x2C, 1.5f, 12.0f, 0.0f, 0.0f, 0);
    gActorCurrent->disable_run = 0x19;
}
void actor_event_set_work_word_0(void) {
    gActorCurrent->unk2E4.w = gActorEventParameter;
}
void actor_set_default_expression(Actor *, s32);

void animation_end_nearly_sober(void) {
    gActorCurrent->extension->drunkenness = 1;
    actor_set_default_expression(gActorCurrent, 0x15);
    animation_end_unblock_run();
}
void animation_end_restart_idle(void) {
    gActorCurrent->extension->bodyDripTicks = 0;
    player_play_idle();
}
void animation_end_finish_grenade_throw(void) {
    gActorCurrent->extension->grenadeThrowStage = 0;
    gActorCurrent->extension->currentAction = 0;
    player_play_idle();
}

void animation_end_play_18a_at_random(void) {
    ActorExtension *counter_state;

    counter_state = gActorCurrent->extension;
    if (counter_state != 0) {
        counter_state->unk1A9++;
        if ((u32)(random_u32() & 7) <
            gActorCurrent->extension->unk1A9) {
            actor_play_animation(gActorCurrent, 0x18A, 1.0f, 4.0f, 0.0f, 0.0f, 0);
        }
    }
}

/* Call context: actor_play_animation: unique active project prototype */

void animation_end_play_next(void) {
    actor_play_animation(gActorCurrent, (gActorCurrent->animationId.uh + 1) & 0xFFFF, 1.0f, 6.0f, 0.0f, 0.0f, 0);
}

void animation_end_play_follow_up(void) {
    s32 model;
    s32 next;
    Actor *actor;

    actor = gActorCurrent;
    next = -1;
    model = actor->animationId.uh;
    switch (model) {
    case 0x26F:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
        next = model + 1;
        break;
    case 0x274:
        next = 0x26F;
        break;
    case 0x1D6:
        next = 0x1D7;
        break;
    case 0x1D7:
        next = 0x1D8;
        break;
    case 0x175:
        next = 0x177;
        break;
    case 0x176:
        next = 0x177;
        break;
    case 0x35:
        next = 0x3A;
        break;
    case 0x3F:
        next = 0x3A;
        break;
    case 0x1CD:
        next = 0x1CE;
        break;
    case 0x1CF:
        next = 0x1CE;
        break;
    case 0xFD:
        next = 0xFE;
        break;
    case 0x10A:
        next = 0x10A;
        break;
    case 0x12C:
        next = 0x12D;
        break;
    case 0x142:
        next = 0x12D;
        break;
    case 0x138:
        next = 0x3E;
        break;
    case 0x10C:
        if (actor->extension->firstPersonView != 0) {
            next = 0x10A;
        } else {
            player_play_idle();
        }
        break;
    case 0x156:
        if (actor->extension->firstPersonView != 0) {
            next = 0x157;
        } else {
            player_play_idle();
        }
        break;
    case 0x167:
        if (actor->extension->firstPersonView != 0) {
            next = 0x165;
        } else {
            player_play_idle();
        }
        break;
    default:
        if (model == 0xBE || (model == 0xC1 &&
            !(actor->extension->unk38 & 0x2000))) {
            next = 0xBF;
        }
        break;
    }
    if (next != -1) {
        actor_play_animation(gActorCurrent, next & 0xFFFF, 1.0f, 4.0f, 0.0f, 0.0f, 0);
    }
}
void actor_event_set_look_mode(void) {
    gActorCurrent->lookAndAnimationFlags = (u16) (gActorCurrent->lookAndAnimationFlags & 0xFFF8);
    gActorCurrent->lookAndAnimationFlags = (u16) (gActorCurrent->lookAndAnimationFlags | gActorEventParameter);
}
/* Call context: actor_add_attachment_set: unique active project prototype */
s32 actor_add_attachment_set(void *, s32, f32, s32);

void actor_event_add_attachment_set(void) {
    ActorExtension *extension;

    actor_add_attachment_set(gActorCurrent, gActorEventParameter, 1.0f, 0);
    extension = gActorCurrent->extension;
    if ((extension != 0) && (extension->actionStage == 1)) {
        extension->actionStage = 2U;
    }
}
extern void actor_remove_attachment_set(void *arg0, s32 arg1);

void actor_event_remove_attachment_set(void) {
    u8 *extension;

    actor_remove_attachment_set(gActorCurrent, gActorEventParameter);
    extension = (u8 *)gActorCurrent->extension;
    if (extension != 0) {
        extension[0x11A] = 0;
    }
}
void actor_event_set_action_time(void) {
    gActorCurrent->actionPhaseTime = (s16)gActorEventParameter;
}

void actor_event_scale_animation_speed(void) {
    AnimationPlayback *animation;

    animation = gActorCurrent->animation;
    animation->animationSpeed = animation->animationSpeed * gActorEventParameterFloat;
}
void actor_event_end_action_phase_at_slow_animation(void) {
    AnimationPlayback *animation;

    animation = gActorCurrent->animation;
    if (animation->animationSpeed < gActorEventParameterFloat) {
        gActorCurrent->actionPhaseTime = 0;
    }
}
void actor_event_set_stunned(void) {
    gActorCurrent->stunned = (s8)gActorEventParameter;
}
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
s32 shot_hit_first_actor(Actor *, f32, f32, f32, f32, f32, f32, s32, s32);

void actor_event_fire_shot(void) {
    f32 x;
    f32 z;
    f32 y;
    s16 angle;

    angle = gActorCurrent->aimPitch * 200;
    gActorCurrent->extension->gunBeforeReload--;
    math_heading_offset(gActorCurrent->facingAngle -
                      gActorCurrent->extension->aimYawOffset,
                  2000.0f, angle * 0.005493164f, &x, &z, &y);
    x = x * 5000.0f + gActorCurrent->x_position;
    z = z * 5000.0f + gActorCurrent->z_position;
    y = y * 5000.0f + gActorCurrent->y_position;
    shot_hit_first_actor(gActorCurrent, gActorCurrent->x_position,
                  gActorCurrent->y_position +
                      gActorCurrent->hitCenterY,
                  gActorCurrent->z_position, x, y, z, gDebugActorIndex, 0x12);
}
void actor_event_noop_120(void) {
}
void actor_event_set_sight_delay(void) {
    gActorCurrent->sightDelay = (s16)gActorEventParameter;
}

void actor_event_unassigned_noop(void) {
}
void actor_event_shake_camera(void) {
    camera_shake(0, gActorEventParameter, 1);
}
void actor_event_time_first_joint(void) {
    gActorCurrent->firstJointMode = 3;
    gActorCurrent->firstJointTicks = (s8) gActorEventParameter;
}
void actor_event_set_primary_look_override(void) {
    if (gActorEventParameter == 1) {
        gActorCurrent->lookAndAnimationFlags = (u16) (gActorCurrent->lookAndAnimationFlags | 0x100);
        return;
    }
    gActorCurrent->lookAndAnimationFlags = (u16) (gActorCurrent->lookAndAnimationFlags & 0xFEFF);
}
u8 *actor_find_free(void);
void guMtxL2F(void *, s32);
void *light_alloc_array(s32);
u8 *actor_state_effect_create(void *, u8, s32);

u8 *thrown_sprite_create(Actor *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4,
                  f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 gravity, s32 arg10) {
    Actor *actor;
    f32 matrix[4][4];
    f32 (*transform)[4];
    f32 x, y, z;
    s32 i;
    u16 angle;
    u32 index;

    actor = (Actor *)actor_find_free();
    actor->gravity = gravity;
    actor->y_velocity = arg8;
    actor->xz_velocity = arg7;
    actor->counter5 = arg10;
    if (arg0->jointMatrices != NULL && arg1 != -1) {
        transform = arg0->jointMatrices[arg1];
        if (gActorMatricesFixed != 0) {
            guMtxL2F(matrix, (s32)transform);
            transform = matrix;
        }
        matrix_transform_point(transform, arg3, arg4, arg5, &x, &y, &z);
    } else {
        x = arg0->x_position;
        y = arg0->y_position;
        z = arg0->z_position;
    }
    actor->x_position = x;
    actor->y_position = y;
    actor->z_position = z;
    angle = arg0->facingAngle + arg6 * 182.04445f;
    actor->facingAngle = angle;
    actor->moveAngle = angle;
    actor->interaction_state = 0x21;
    actor->immune = 0xFF;
    actor->noShoveFlags = 2;
    if (arg2 != 0x42) {
        actor->noShoveFlags = 0x100E;
    }
    actor->drawFlags = arg0->drawFlags & 0xC;
    actor->collisionRadius = 10;
    actor->collisionHalfHeight = 10;
    actor->collisionRadiusOverHeight = 1.0f;
    actor->collisionHeightOverRadius = 1.0f;
    actor->hitRadiusOverHeight = 1.0f;
    actor->hitHeightOverRadius = 1.0f;
    actor->xz_scale = 0.5f;
    actor->y_scale = 0.5f;
    if (arg2 == 0x1F) {
        actor->modelOffsetY = 10.0f;
    }
    actor->unk278 = arg2;
    actor->drawType = 5;
    index = actor - gActors;
    actor->unique_id = 0xFF - index;
    actor_add_attachment_set(actor, arg2, 1.0f, 0);
    for (i = 0; i <= gViewLastIndex; i++) {
        actor->viewLights[i] = light_alloc_array(1);
    }
    if (actor->viewLights[i - 1] != NULL) {
        actor->lightCounts[0] = 1;
    }
    actor->ambientLight = light_alloc_ambient();
    actor_attach_effect((s32)actor_state_effect_create(actor, 1, 0), (s32)actor, 0x13);
    return (u8 *)actor;
}
s32 actor_look_accept_target(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
f32 math_atan2(f32, f32);
u8 *thrown_sprite_create(Actor *, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void actor_event_throw_sprite(void) {
    Actor *obj;
    s32 rot;
    f32 y;
    f32 x;
    f32 unk84[5];

    if (gActorEventParameter == 0) {
        f32 aimPosition[3];
        Camera *target;
        s32 hit;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 angle;
        f32 unk48;

        hit = 0;
        target = gActorCurrent->camera;
        if (actor_look_accept_target(gActorCurrent - gActors, 0x17, 0x17, target->position.x,
                                     target->position.y, target->position.z, aimPosition, 30.0f, 0, 0) != 0 &&
            random_u32() % 1000 < 200) {
            hit = 1;
        }
        obj = (Actor *)thrown_sprite_create(gActorCurrent, 0x17, 0x1F, 0.0f, 0.0f, 16.0f, 0.0f, 42.8f, 49.9f, 2.9f, 100);
        obj->noShoveFlags |= 0x01000000;
        if (hit != 0) {
            dx = target->position.x - obj->x_position;
            dy = target->position.y - obj->y_position;
            dz = target->position.z - obj->z_position;
            angle = math_atan2(dx, dz) * 57.295776f;
            unk48 = angle;
            if (angle > 180.0f) {
                unk48 = angle - 360.0f;
            }
            angle = obj->xz_velocity * dy / sqrtf(dx * dx + dz * dz);
            obj->y_velocity = angle;
            obj->gravity = 0.0f;
            obj->unk2E4.w = 1;
            rot = (s16)(unk48 * 182.04445f) - 0x4000;
            obj->facingAngle = rot;
            obj->moveAngle = rot;
        } else {
            obj->unk2E4.w = 0;
        }
    } else if (gActorEventParameter == 1) {
        f32 t;
        f32 spread;

        spread = gActorCurrent->unk2E4.w * 0.01f;
        t = (s32)(random_u32() % 40 - 20) * spread;
        y = 58.4f + t;
        t = (s32)(random_u32() % 40 - 20) * spread;
        x = 42.8f + t;
        thrown_sprite_create(gActorCurrent, 0xE, 0x42, 0.0f, 0.0f, 16.0f, (s32)(random_u32() % 40 - 20) * spread, x, y, 2.9f, 100);
    } else if (gActorEventParameter == 2) {
        obj = (Actor *)thrown_sprite_create(gActorCurrent, 9, 0x35, 0.0f, 27.3f, 0.0f, 180.0f, 23.4f, 45.2f, 3.5f, 100);
        obj->pitch = 180.0f;
        obj->noShoveFlags |= 0x01000000;
    } else if (gActorEventParameter == 3) {
        f32 t;

        t = (s32)(random_u32() % 40 - 20) * 10.0f;
        y = 58.4f + t;
        t = (s32)(random_u32() % 40 - 20) * 10.0f;
        x = 42.8f + t;
        thrown_sprite_create(gActorCurrent, 0xE, 0x88, 0.0f, 0.0f, 16.0f, (s32)(random_u32() % 40 - 20) * 10.0f, x, y, 2.9f, 100);
    }
}
/* Call context: actor_play_animation: unique active project prototype */

void actor_event_launch_carried(void) {
    Actor *temp_v0_2;
    u8 index;

    index = gActorCurrent->carriedActor - 0x64;
    if (gActorCurrent->carriedActor != 0) {
        gActorCurrent->carriedActor = 0U;
        temp_v0_2 = &gActors[index];
        temp_v0_2->noShoveFlags = 0x8200;
        temp_v0_2->carrierActor = 0;
        temp_v0_2->moveAngle = gActorCurrent->facingAngle;
        temp_v0_2->parentIndexPlusOne = 0;
        temp_v0_2->scriptKey = 6;
        temp_v0_2->scriptCommand = 0;
        temp_v0_2->stunned = 0;
        temp_v0_2->facingAngle = 0xE000;
        actor_play_animation(gActorCurrent, 0x97, 1.0f, 5.0f, 0.0f, 0.0f, 0);
    }
}
void actor_event_set_loop_time(void) {
    gActorCurrent->animationLoopTicks = (s8)gActorEventParameter;
}

void actor_event_loop_for_time(void) {
    gActorCurrent->animationLoopTicks = (s8) (gActorCurrent->animationLoopTicks - gFrameSteps);
    if (gActorCurrent->animationLoopTicks >= 0) {
        gActorEventsContinue = 0;
        gActorCurrent->specialCounter = (u8) (gActorCurrent->specialCounter - 1);
        gActorEventNewTime = (f32) gActorEventParameter;
    }
}
void actor_event_set_stick_speed(void) {
    gActorCurrent->stickSpeed = (f32) gActorEventParameter;
}
/* Call context: actor_take_hit: unique active project prototype */
s32 actor_take_hit(void *, s32, u16, s32);

void actor_event_hit_grabbed(void) {
    u8 *parent;
    s32 flags;
    s32 index;

    parent = (u8 *)gActorCurrent;
    index = parent[0x124];
    if ((gActors + index)->parentIndexPlusOne != 0) {
        flags = gActorEventParameter;
        parent[0x13C] = 0;
        (gActors + index)->immune = 0;
        actor_take_hit(gActors + index, gActorEventParameter & 0xFF00FF, 0, gDebugActorIndex);
        (gActors + index)->fallStartY = 100000.0f;
        if (flags & 0x40000000) {
            (gActors + index)->fallStartY = gActorCurrent->y_position;
        }
        (gActors + index)->immune = 0x14;
        (gActors + index)->moveAngle = gActorCurrent->facingAngle + flags;
    }
}
void actor_event_set_rope_swing(void) {
    f32 speed;
    f32 angle;
    Actor **actor = &gActorCurrent;
    speed = (f32)(gActorEventParameter & 0xFFFF);
    (*actor)->extension->ropeSwingSpeed = speed;
    angle = (f32)((gActorEventParameter >> 0x10) & 0xFF);
    (*actor)->extension->ropeSwingAngle = (u8)((u32)angle);
    (*actor)->extension->ropeSwingTimer = (char)((u8)(gActorEventParameter >> 0x18));
}
void animation_end_play_idle(void) {
    player_play_idle();
}
void animation_end_noop_50(void) {
}
void actor_event_fly_at_target_height(void) {
    gActorCurrent->unk224 = (s16) (s32) (*(f32 *)((u8 *) &gFirstActorY + (gActorCurrent->scriptTarget * 0x32C)) +
                                             (f32) gActorEventParameter);
}
/* Call context: actor_find_active_by_id: unique active project prototype */
Actor *actor_find_active_by_id(s32);

void actor_event_release_fangy(void) {
    Actor *temp_v0;

    temp_v0 = actor_find_active_by_id(0x53U);
    if ((temp_v0 != 0) && (temp_v0->wantedAnimation == 0x1F)) {
        temp_v0->scriptTimer = 0;
    }
}
/* Call context: actor_set_collision_radius: unique active project prototype */
void actor_set_collision_radius(void *, f32);

void actor_event_set_collision_radius(void) {
    actor_set_collision_radius(gActorCurrent, (f32) gActorEventParameter);
}
/* Call context: actor_set_collision_half_height: unique active project prototype */
void actor_set_collision_half_height(void *, f32);

void actor_event_set_collision_half_height(void) {
    actor_set_collision_half_height(gActorCurrent, (f32) gActorEventParameter);
}
void *actor_find_by_id(u8);                            /* extern */

void actor_event_detach_actor(void) {
    Actor *temp_v0;

    temp_v0 = actor_find_by_id(gActorEventParameterLowByte);
    if (temp_v0 != 0) {
        temp_v0->parentIndexPlusOne = 0;
    }
}
/* Call context: thrown_object_create: unique active project prototype */
void *thrown_object_create(f32, f32, f32, f32, u8, s32, f32, f32, f32 *, s32, s32);

void actor_event_throw_object_row_2_or_18(void) {
    s32 var_v0;

    if (gActorEventParameter != 0) {
        var_v0 = 0x12;
    } else {
        var_v0 = 2;
    }
    thrown_object_create(gActorCurrent->yaw, 150.0f, 0.0f, 0.0f, 0x64, var_v0, 60.0f, 0.5f, 0, 0, 1);
}
void *thrown_object_create(f32, f32, f32, f32, u8, s32, f32, f32, f32 *, s32, s32);

void actor_event_throw_object_row_11(void) {
    thrown_object_create(gActorCurrent->yaw, 80.0f, 0.0f, 0.0f, 0x64, 0xB, 40.0f, 0.5f, 0, 0xE, 1);
}
void actor_event_throw_object_row_12(void) {
    thrown_object_create(gActorCurrent->yaw, 60.0f, 0.0f, 0.0f, 0x64, 0xC, 40.0f, 0.5f, 0, 0xE, 1);
}
ActorAttachment *actor_find_attachment(Actor *, s32, s32);

void actor_event_set_attachment_3c_time(void) {
    ActorAttachment *temp_v0;

    temp_v0 = actor_find_attachment(gActorCurrent, 0x3C, 0);
    if (temp_v0 != 0) {
        temp_v0->unk_38 = 0x960;
    }
}
void animation_end_noop_53(void) {
}
void actor_event_set_bounce_factor(void) {
    gActorCurrent->bounceFactor = (s8)gActorEventParameter;
}
void actor_event_clear_action_flags(void) {
    gActorCurrent->hitActionFlags = (u8) (gActorCurrent->hitActionFlags & ~gActorEventParameter);
}
s32 attachment_update_dynamic_sound(void *, s32, s32 *, s32, s32, s32, s16 *);
s32 sound_callback_follow_actor_runtime(void *, s32, s32 *, s32, s32, s32 *, s32);
void sound_change_dynamic_owner(void *, void *, void *, void *, void *, s32);
void actor_create_side_muzzle_flash(void *, u8, u8, u8, s32);
void actor_dispatch_projectile_effect(void *, s32, s32);

#define PATH_POINTS(o) (gSpawnPaths[(o)->spawnIndex])

void actor_event_spawn_projectile(void) {
    s32 state;
    s32 index;
    s32 useDefault;
    s32 mode;
    f32 height;
    s16 yaw;
    s16 offset;
    s32 bone;
    Actor *actor;
    ActorAttachment *model;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    s32 angle;

    mode = gActorEventParameter & 0xFFFF;
    index = spawn_find_index_by_id(mode);
    if (index == -1) {
        return;
    }
    state = 1;
    gSpawnStates[index] = 0;
    index = actor_spawn(&gSpawnRecords[index], index, 0, 0, 0);
    if (index == 0) {
        return;
    }
    index--;
    gActors[index].owner = gDebugActorIndex + 1;
    gActors[index].unique_id = gDebugActorIndex + 0x96;
    actor = gActorCurrent;
    height = 40.0f;
    useDefault = 1;
    if (actor->jointMatrices != 0) {
        useDefault = 0;
        switch (actor->id) {
        case 0x75:
        case 0x80:
            bone = 4;
            break;
        case 0x5A:
            bone = 0x13;
            break;
        case 0x7B:
            if (mode == 0x10) {
                bone = (gActorEventParameter >> 16) & 0xFF;
            } else {
                useDefault = 1;
            }
            break;
        default:
            useDefault = 1;
            break;
        }
        if (useDefault == 0) {
            {
                s32 transform = (s32)&actor->jointMatrices[bone];

                matrix_transform_offset(NULL, &gActors[index].x_position, transform);
            }
            actor = gActorCurrent;
        }
    }
    if (useDefault != 0) {
        gActors[index].x_position = actor->x_position;
        gActors[index].y_position = actor->y_position + 100.0f;
        gActors[index].z_position = actor->z_position;
    }
    if (gMultiplayer != 0) {
        s32 flag;

        gActors[index].unk2E4.w = ((Game981E0ActorState *)actor->extension)->unk_19C;
        state = 5;
        ((Game981E0ActorState *)actor->extension)->unk_19B = 0;
        ((Game981E0ActorState *)gActorCurrent->extension)->unk_78 = 0;
        flag = (gActorEventParameter >> 16) & 1;
        gActors[index].gravity = 4.0f;
        actor = gActorCurrent;
        height = (0xF0 - ((Game981E0ActorState *)actor->extension)->unk_19C) * 60.0f / 240.0f;
        height += 40.0f;
        if (flag) {
            height = 0.0f;
        }
        if (actor->extension->aimState != 0) {
            {
                Game981E0ActorState *ext = (Game981E0ActorState *)actor->extension;

                math_heading_offset((s16)((45.0f - ext->unk_170) * 182.04445f), height * 4, 0.0f, &sp60, &sp5C, &sp58);
                gActors[index].y_velocity = -sp5C;
            }
            actor = gActorCurrent;
        } else {
            gActors[index].y_velocity = 50.0f;
        }
        if (actor->id == 0x75) {
            model = actor_find_attachment(actor, 0x64, 0);
        } else {
            model = actor_find_attachment(actor, 0x2C, 0);
        }
        if (model != NULL) {
            gActors[index].soundHandle2 = model->unk_3C;
            sound_change_dynamic_owner(attachment_update_dynamic_sound, model, gActorCurrent,
                                       sound_callback_follow_actor_runtime,
                                       &gActors[index], gActors[index].unique_id);
        }
        actor = gActorCurrent;
    }
    yaw = actor->facingAngle;
    if (actor->extension != NULL) {
        yaw -= actor->extension->aimYawOffset;
    }
    gActors[index].facingAngle = yaw;
    gActors[index].moveAngle = yaw;
    gActors[index].xz_velocity = height;
    gActors[index].fallStartY = gActors[index].y_position;
    if (actor->id == 0x4A) {
        state = 5;
        gActors[index].xz_velocity = 0.0f;
        missile_effects_create(&gActors[index], 0xFF);
        PATH_POINTS(&gActors[index])[1].x = gFirstActorX;
        PATH_POINTS(&gActors[index])[1].z = gFirstActorZ;
    } else if (actor->id == 0x7B) {
        if (mode == 0x10) {
            state = 7;
            PATH_POINTS(&gActors[index])[1].x = gFirstActorX;
            PATH_POINTS(&gActors[index])[1].y = 0x3D4;
            PATH_POINTS(&gActors[index])[1].z = gFirstActorZ;
            gActors[index].unique_id = 0xFF - index;
            actor_dispatch_projectile_effect(&gActors[index], 0xC, 0);
            {
                s32 random = random_u32();

                actor_create_side_muzzle_flash(gActorCurrent, random & 1, random_u32() & 3, 0xFF, 1);
            }
        } else if (mode == 0xA) {
            state = 0xE;
            gActors[index].y_position = actor->y_position;
        } else {
            state = 4;
            gActors[index].unique_id = 0x12;
            gActors[index].y_position = 1040.0f;
            gActors[index].xz_velocity = 0.0f;
        }
    } else if (actor->id == 0x9A) {
        angle = (random_u32() & 0xFFF) - 0x800;
        offset = random_u32() % 800U;
        state = 7;
        math_heading_offset(gActorCurrent->moveAngle + angle, 30.0f - offset * 0.01f, 0.0f, &sp54, &sp50, &sp4C);
        gActors[index].x_position -= sp54;
        gActors[index].z_position -= sp50;
        actor = gActorCurrent;
        gActors[index].xz_velocity = actor->xz_velocity * 1.35f + 6.0f;
        gActors[index].y_velocity = actor->y_velocity;
        gActors[index].immune = 0xFF;
        gActors[index].y_position = actor->y_position - 40.0f;
        gActors[index].scriptTarget = actor->scriptTarget;
    }
    gActors[index].scriptKey = state;
    gActors[index].health |= 0x80;
}
void actor_event_set_action_stage(void) {
    ((Game981E0NestedState *)gActorCurrent->extension)->field_11A = (s8)gActorEventParameter;
}
typedef struct Game981E0FlagState {
    u8 pad0[0x94];
    u8 field_94;
} Game981E0FlagState;

void sound_set_actor_filter(s32);

void actor_event_set_sound_filter(void) {
    Game981E0FlagState *state;

    state = (Game981E0FlagState *)gActorCurrent->extension;
    if (state != 0) {
        if (gActorEventParameter == 1) {
            sound_set_actor_filter(5);
            state = (Game981E0FlagState *)gActorCurrent->extension;
        } else if (state->field_94 == 1) {
            sound_set_actor_filter(0);
            state = (Game981E0FlagState *)gActorCurrent->extension;
        }
        state->field_94 = (u8) gActorEventParameter;
    }
}
void view_flash_start(s32, s32, s32, s32, s32, s32);

void actor_event_take_health(void) {
    Actor *actor;
    ActorExtension *state;
    Camera *camera;

    actor = NULL;
    if (gMultiplayer != 0) {
        actor = gActorCurrent;
    } else if (gActorCurrent->carriedActor != 0) {
        actor = gActors;
    }
    if (actor != NULL) {
        if (gActorEventParameter >= actor->health) {
            actor->health = 0;
            gActorCurrent->health = 0;
            if (actor->interaction_state == 1) {
                actor->immune = 0xFF;
                player_die(actor, 6);
            }
        } else {
            state = actor->extension;
            actor->health -= gActorEventParameter;
            if (state != NULL) {
                camera = actor->camera;
                if (camera != NULL && state->firstPersonView != 0) {
                    view_flash_start(0xFF, 0, 0, 0xB4, 0x14, camera->viewIndex);
                }
            }
        }
    }
}
void actor_event_set_parent_script(void) {
    s32 v0 = gActorCurrent->parentIndexPlusOne;
    s32 v1 = v0;
    if (v0 != 0) {
        Actor *a0;
        v1--;
        a0 = &gActors[v1];
        a0->scriptKey = gActorEventParameter;
        a0->scriptCommand = 0;
    }
}
void actor_event_add_attack_count(void) {
    ActorExtension *extension;

    extension = gActorCurrent->extension;
    if (extension != 0) {
        extension->attackCount = extension->attackCount + gActorEventParameter;
    }
}
void actor_event_set_turn_animation_set(void) {
    gActorCurrent->turnAnimationSet = (s8)gActorEventParameter;
}
void actor_event_skip_by_work_word(void) {
    u8 index;
    u8 mask;
    u8 enabled;

    index = gActorEventParameter >> 0x10;
    mask = gActorEventParameter >> 8;
    enabled = gActorEventParameter & 1;
    if ((&gActorCurrent->unk2E4.w)[index] & mask) {
        enabled ^= 1;
    }
    if (enabled != 0) {
        gActorCurrent->specialCounter += (u8)(gActorEventParameter >> 0x18);
    }
}

void actor_event_set_player_has_hit(void) {
    gActorFirstHasHit = (u8)gActorEventParameter;
}
void actor_event_set_carried_script(void) {
    u8 kind;
    u8 index;
    Actor *actor;

    kind = gActorCurrent->carriedActor;
    index = gActorCurrent->carriedActor - 100;
    actor = &gActors[index];
    if (kind != 0) {
        if (actor->carrierActor >= 100) {
            actor->scriptKey = gActorEventParameter;
            actor->scriptCommand = 0;
            actor->stunned = 0;
        }
    }
}

void actor_event_mark_near_players(void) {
    f32 range;
    s32 i;
    ActorExtension *state;

    range = (f32)(gActorEventParameter * 8);
    for (i = 0; i < gPlayerCountWithBots; i++) {
        if (actor_distance(gActorCurrent, &gActors[i]) < range) {
            state = gActors[i].extension;
            if (state != 0) {
                state->chasing = 0x14;
            }
        }
    }
}
void actor_event_set_break_stun(void) {
    ActorExtension *extension;

    extension = gActorCurrent->extension;
    if (extension != 0) {
        extension->breakStun = gActorEventParameter;
    }
}
void actor_event_skip_if_not_carrying(void) {
    if (gActorCurrent->carriedActor == 0) {
        gActorCurrent->specialCounter = (u8) (gActorCurrent->specialCounter + 1);
    }
}

void actor_event_scale_by_distance(void) {
    f32 temp_f0;
    f32 var_f2;
    f32 range;

    temp_f0 = actor_distance(gActors, gActorCurrent);
    if (gActorCurrent->unk148 < 0.2f) {
        gActorCurrent->unk148 = gActorCurrent->targetXzScale;
    }
    if (temp_f0 < 200.0f) {
        var_f2 = 0.3f;
    } else if (temp_f0 > 1500.0f) {
        var_f2 = gActorCurrent->unk148;
    } else {
        range = gActorCurrent->unk148 - 0.3f;
        var_f2 = 0.3f + (temp_f0 - 200.0f) / 1300.0f * range;
    }
    gActorCurrent->targetYScale = var_f2;
    gActorCurrent->targetXzScale = gActorCurrent->targetYScale;
    gActorCurrent->scaleStep = 0.02f;
}

void actor_event_go_to_time(void) {
    gActorEventsContinue = 0;
    gActorEventNewTime = (f32) gActorEventParameter;
    if (gActorEventParameter == 0) {
        gActorEventNewTime = 0.1f;
        gActorCurrent->motionFlags = (u8) (gActorCurrent->motionFlags | 4);
        gActorCurrent->specialCounter = 0;
    }
}
void actor_impact_noop_0(s32 attacker, s32 target, s32 action) {
}
void actor_impact_noop_1(s32 attacker, s32 target, s32 action) {
}
typedef struct ImpactRuleTarget {
    u8 unk_0[0x239];
    u8 hitRuleSet;
} ImpactRuleTarget;

void collision_get_actor_ground(void *, void *);
void impact_create_splitting_debris(void *, s32, s32, u8, u8, s32);

void actor_impact_rule_5_debris(s32 attacker, ImpactRuleTarget *target, s32 action) {
    f32 position[3];
    u8 ground[0x24];

    if ((target->hitRuleSet & 0x7F) == 5) {
        collision_get_actor_ground(ground, target);
        position[0] = gActorHitPositionX;
        position[1] = gActorHitPositionY;
        position[2] = gActorHitPositionZ;
        impact_create_splitting_debris(position, (s32) ground, 0x16, 1, 0xFF, 0);
    }
}
f32 math_atan2(f32, f32);
void expanding_quad_create_rotated(s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void actor_impact_thrown_object(Actor *attacker, Actor *victim, s32 outAction) {
    s32 effect;

    if (attacker->unk278 == 0x11) {
        actor_impact_wound_spray_small((s32)attacker, (s32)victim, outAction);
    }
    if ((attacker->unk278 == 2) || (attacker->unk278 == 0x12) || (attacker->unk278 == 3) || (attacker->unk278 == 6)) {
        if (victim->health == 0) {
            if (attacker->unk278 == 2) {
                effect = 0x2A;
            } else if (attacker->unk278 == 0x12) {
                effect = 0x2F;
            } else if (attacker->unk278 == 3) {
                effect = 0x39;
            } else {
                effect = 0x51;
            }
            attachment_create_from_actor_transform(attacker, victim, effect, 0xC, 1, 0);
        }
        attacker->health = 0;
    }
    if (victim->interaction_state == 0x19) {
        expanding_quad_create_rotated((s32)(256.0f - (math_atan2(attacker->y_velocity,
                                      attacker->xz_velocity) * 40.743664f)), 0xC0 - ((s32)attacker->moveAngle >> 8),
                                      (s32)attacker->x_position, (s32)attacker->y_position, (s32)attacker->z_position,
                                      0x10, 0x14, 0, 0xFF, 0);
    }
}
void actor_impact_set_attacker_word_1(Actor *attacker, s32 target, s32 action) {
    attacker->unk2E8 = 1;
}
void particle_emitter_create_impact_pair(s32, s32, u8, s32);
void *joint_emitter_create_preset(void *, s16, s16, u8, u8, s32, const void *);

void actor_impact_smoke_create(s32 attacker, void *owner, s32 outAction) {
    particle_emitter_create_impact_pair((Actor *)owner - gActors, 0xB4, 0xFF, 0);
    joint_emitter_create_preset(owner, 0xB, 0, 1, 0xFF, 0, "mvmt_imp_set_up_smoke");
}

typedef struct ImpactGrabActor {
    s32 interactionState;
    u8 unk_4[0x121];
    u8 immune;
} ImpactGrabActor;

void actor_impact_start_bite_blood();

void actor_impact_bite_and_grab(ImpactGrabActor *attacker, ImpactGrabActor *victim, s32 outAction) {
    s8 biteAction = 0;

    actor_impact_start_bite_blood(attacker, victim, &biteAction);
    if (victim->interactionState == 1) {
        attacker->immune = 0xFF;
        victim->immune = 0xC8;
        gActorEventParameter = 0x60000;
        actor_event_attach_target();
    }
}

void actor_impact_grab_joint_7(u8 *attacker, u8 *victim, s32 outAction) {
    if (*(s32 *)victim == 1) {
        attacker[0x125] = 0xFF;
        victim[0x125] = 0xC8;
        gActorEventParameter = 0x70000;
        actor_event_attach_target();
    }
}
void actor_impact_set_attacker_script(Actor *attacker, Actor *victim, s32 outAction) {
    attacker->scriptKey = victim->hitReactionParam;
    attacker->scriptCommand = 0;
}
/* Call context: math_heading: unique active project prototype */
/* Call context: actor_impact_create_drip_and_trails: unique active project prototype */
u16 math_heading(f32, f32, s32);
void actor_impact_create_drip_and_trails(s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void actor_impact_throw_to_spot(Actor *attacker, Actor *victim, s32 outAction) {
    f32 deltaX;
    f32 deltaZ;

    deltaX = -2641.0f - attacker->x_position;
    deltaZ = attacker->z_position - 3039.0f;
    victim->moveAngle = math_heading(deltaX, deltaZ, 0);
    victim->xz_velocity = (f32) (sqrtf((deltaX * deltaX) + (deltaZ * deltaZ)) * 0.03f);
    actor_impact_create_drip_and_trails((s32)attacker, (s32)victim);
}
/* Call context: actor_event_attach_target: unique active project prototype */

void actor_impact_grab(Actor *attacker, Actor *victim, s32 outAction) {
    if (victim->interaction_state == 1) {
        attacker->immune = 0xFF;
        victim->immune = 0xC8;
        gActorEventParameter = 0x60000;
        if (attacker->id == 0x8E) {
            gActorEventParameter = 0x140000;
        }
        actor_event_attach_target();
    }
    actor_impact_wound_spray((s32)attacker, (s32)victim, outAction);
}
void actor_impact_recoil(Actor *attacker, s32 victim, s32 outAction) {
    attacker->pitch = 5.0f;
    if (attacker->xz_velocity > 0.0f) {
        attacker->pitch = -5.0f;
    }
    attacker->gravity = 5.0f;
    attacker->y_velocity = 12.0f;
}
void actor_impact_set_gravity_5(f32 *attacker, s32 target, s32 action) {
    attacker[9] = 5.0f;
}
/* Call context: actor_hide_body: unique active project prototype */
void actor_hide_body(u8 *);

void actor_impact_kill(Actor *attacker, Actor *victim, s8 *outAction) {
    if ((victim->id == 0x88) && (attacker->hasHit < 0x37)) {
        attacker->specialCounter = attacker->specialCounter + 3;
    }
    actor_impact_start_bite_blood(attacker, victim, outAction);
    if (victim->id != 0x53) {
        actor_hide_body((u8 *)victim);
        victim->health = 0;
        player_die(victim, 8);
        *outAction = 0x27;
    }
}

/* The attachment stores the parent slot plus one. Search all 26 slots for its rider. */
s32 *actor_find_rider(s32 arg0) {
    Actor *rider;
    s32 i;

    rider = gActors;
    for (i = 0; i < 26; i++, rider++) {
        if (rider->interaction_state != 0 && rider->id != 0xFF &&
            rider->parentIndexPlusOne == ((Actor *)arg0 - gActors) + 1) {
            return (s32 *)rider;
        }
    }
    return NULL;
}

void animation_end_play_follow_up(void);

typedef void (*ActorImpactCallback)(void *, void *, u8 *);

/*
 * This unit's complete .data section, 0x80086150-0x80086728 plus
 * end-of-object padding to 0x80086730, in address order. game_A28B0 reads
 * gActorCallbacks and game_83300 reads gAnimationEndCallbacks and gActorImpactCallbacks; both keep
 * their extern.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Event handlers taking the event parameter, indexed by gActorEventParameter. */
void (*gActorCallbacks[])(s32) = {
    actor_callback_shed_piece_ahead, actor_callback_shed_piece_aside, NULL, actor_callback_debris_burst,
    actor_callback_liquid_stream_50, NULL, actor_callback_heavy_step_left, actor_callback_heavy_step_right,
    actor_callback_trail_ring_burst, actor_callback_flamethrower_joint_12, actor_callback_stop_flame_jet,
        actor_callback_11_pass_zeros,
    actor_callback_flamethrower_joint_13, actor_callback_stop_flamethrower, NULL, actor_callback_tracer_joint_20_x482,
    actor_callback_tracer_joint_20_x241, actor_callback_tracer_joint_26, NULL, actor_callback_fire_twin_gun,
    actor_callback_fire_twin_gun, NULL, NULL, actor_callback_ground_bits_ring_70,
    actor_callback_joint_trail_pair_stop, actor_callback_ground_bits_ring_40, NULL, actor_callback_heavy_footstep_0,
    actor_callback_heavy_footstep_1, actor_callback_joint_25_impact, NULL, actor_callback_stop_flame_jet,
    actor_callback_tracer_joint_1, actor_callback_flame_jet_5, actor_callback_joint_trail_pair_watch,
        actor_callback_foot_ripple_0,
    actor_callback_foot_ripple_1, actor_callback_four_foot_ripple_0, actor_callback_four_foot_ripple_1, actor_callback_four_foot_ripple_2,
    actor_callback_four_foot_ripple_3, actor_callback_41_pass_zero, actor_callback_42_pass_one,
        actor_callback_liquid_spray,
    actor_callback_ground_impact_0, actor_callback_ground_impact_1, actor_callback_ground_impact_2, actor_callback_stomp,
    actor_callback_bite_blood, actor_callback_wide_splatter, actor_callback_ground_splatter, actor_callback_flame_jet_6,
    actor_callback_stop_flame_jet, actor_callback_joint_10_pieces, actor_callback_joint_0_blood_spray,
        actor_callback_fire_rocket,
    actor_callback_fire_attached_gun, NULL, NULL, actor_callback_explosion,
    actor_callback_flicker_light, actor_callback_launch_rocket, actor_callback_fire_lightning_beam, actor_callback_fire_lightning_beam,
    actor_callback_stop_lightning_beam, actor_callback_stop_lightning_beam, actor_callback_fire_side_bullets, actor_callback_fire_scattered_bullet_0,
    actor_callback_fire_scattered_bullet_1, actor_callback_fire_gun_slot_3, actor_callback_blast_gun_slot_3,
        actor_callback_fire_gun_slot_2,
    actor_callback_blast_gun_slot_2, actor_callback_flamethrower_joint_9, actor_callback_explode_as_missile_1,
        actor_callback_explode_as_missile_0,
    actor_callback_muzzle_flash, actor_callback_twin_muzzle_flash_joint_2, actor_callback_twin_muzzle_flash_joint_1, NULL,
    NULL, actor_callback_start_gunfire, actor_callback_fire_gun_slot_5, actor_callback_fire_carried_gun,
    actor_callback_shotgun_far, actor_callback_start_joint_strand, actor_callback_start_joint_strand, actor_callback_stop_joint_strands,
    actor_callback_gun_smoke_4, actor_callback_gun_smoke_2, actor_callback_gun_smoke_3, actor_callback_noop_91,
    actor_callback_shotgun, actor_callback_shotgun_last, actor_callback_shotgun_casing, actor_callback_large_spark_trail_burst,
    actor_callback_rumble, actor_callback_start_glow_of_actor_18, actor_callback_stop_glow_of_actor_18, actor_callback_twin_jets,
    actor_callback_stop_particle_emitters, actor_callback_small_casing, actor_callback_sparks_at_foot, actor_callback_joint_5_splash_0,
    actor_callback_joint_5_splash_1, actor_callback_joint_5_splash_2, actor_callback_joint_2_spray, actor_callback_drip_over_stunned_player,
    actor_callback_liquid_stream, actor_callback_wound_spray_and_pieces, actor_callback_joint_19_spark_burst,
};
/* Handlers game_83300 stores by event id. */
void (*gAnimationEndCallbacks[])(void) = {
    actor_animation_shared_noop, player_play_idle, animation_end_play_38, animation_end_play_48,
    animation_end_play_39, animation_end_noop_5, animation_end_play_d1, actor_animation_shared_noop,
    actor_event_next_animation, animation_end_play_next_and_hold, animation_end_play_3c, animation_end_play_54,
    animation_end_play_0f, animation_end_play_3e, animation_end_carry_player, animation_end_noop_15,
    animation_end_play_next, animation_end_lose_life, NULL, animation_end_noop_19,
    animation_end_noop_20, animation_end_21_set_flag, animation_end_22_set_flag, NULL,
    animation_end_fade_out, actor_animation_shared_noop, actor_animation_shared_noop, actor_animation_shared_noop,
    NULL, animation_end_noop_29, NULL, actor_play_turn_to_player,
    animation_end_finish_script_wait, animation_end_get_up_or_die, animation_end_play_59, animation_end_play_24,
    animation_end_drunk_walk, animation_end_unblock_run, animation_end_resume_drunk_walk, animation_end_remove,
    animation_end_play_2c, animation_end_nearly_sober, animation_end_play_follow_up, animation_end_restart_idle,
    animation_end_play_b5, animation_end_play_b6, animation_end_finish_action, animation_end_play_bf,
    animation_end_play_af, animation_end_play_idle, animation_end_noop_50, animation_end_play_c5,
    animation_end_play_de, animation_end_noop_53, animation_end_clear_wanted, animation_end_learn_action,
    animation_end_finish_grenade_throw, animation_end_play_18a_at_random, animation_end_remove_mode_1, animation_end_start_climb_down,
};
/* Event handlers, indexed by event id (actor_run_animation_events). */
ActorEventCallback *gActorEventCallbacks[] = {
    actor_animation_shared_noop, actor_event_set_y_velocity, actor_event_bounce, actor_event_set_gravity,
    actor_event_clear_disable_run, actor_event_set_target_speed, actor_event_set_disable_run, actor_event_start_attack_move,
    actor_event_play_surface_sound_above_water, actor_event_play_surface_sound, actor_event_play_sound_variant, actor_event_throw_object,
    actor_event_set_expression, actor_event_blink, actor_event_set_tile_offset, actor_animation_shared_noop,
    actor_event_noop_16, actor_event_stop_tile_motion, actor_event_freeze_animation, actor_event_lose_life,
    actor_event_set_turn_animation_set, actor_animation_shared_noop, actor_event_finish_climb_up,
        actor_event_set_gravity_tenths,
    actor_event_set_carried_script, actor_event_drop_carried, actor_event_allow_restart, actor_animation_shared_noop,
    action_marker_actor_event, actor_event_set_child_flag, actor_event_set_player_has_hit, actor_event_set_immune,
    actor_event_ground_puff, actor_event_mark_near_players, actor_event_copy_script_argument,
        actor_event_set_break_stun,
    actor_event_set_xz_velocity, actor_event_set_work_word_2, actor_event_set_hit_rule_set, actor_event_set_turn_steps,
    actor_event_play_effort_voice, actor_event_remove_child, actor_event_set_collision_half_height, actor_event_set_work_word_1,
    actor_event_set_health, actor_event_noop_45, actor_event_skip_if_not_carrying, actor_event_scale_by_distance,
    actor_event_add_no_shove_flags, actor_event_set_matrix_physics, actor_event_noop_50,
        actor_event_emit_above_threshold,
    actor_event_two_ground_puffs, actor_event_play_channel2_to_1800, actor_event_throw_carried, actor_event_play_channel1_to_8000,
    actor_event_play_channel2_to_8000, actor_event_go_to_time, NULL, NULL,
    actor_event_loop_in_air, actor_event_hold_last_frame, NULL, actor_event_set_hop_velocity,
    NULL, NULL, actor_event_start_jump, NULL,
    actor_event_set_movement_animation_flags, actor_event_block_hover_and_slam, actor_event_set_script_time,
        actor_event_turn_to_player,
    actor_event_set_movement_control, actor_event_add_task_attributes, actor_event_clear_task_attributes, actor_event_clear_movement_control,
    actor_event_play_sound_on_ground, actor_event_play_channel2_quiet_to_1800, actor_event_ground_effect, actor_event_motion_trail,
    actor_event_play_channel2_to_800, actor_event_set_wall_script, actor_event_play_channel1_to_1800, actor_event_play_channel1_to_800,
    actor_event_play_channel1_quiet_to_3000, actor_event_add_movement_control, actor_event_set_acceleration, actor_event_set_deceleration,
    actor_event_play_animation_from, actor_event_skip_in_cutscene, actor_event_run_callback, actor_event_start_tile_motion,
    actor_event_finish_death, actor_event_end_action_phase_on_ground, actor_event_throw_rider, actor_event_fade_child,
    actor_event_grab_target, actor_event_start_ground_effect, actor_event_start_surface_effect, actor_event_set_animation_speed,
    actor_event_set_children_script, actor_event_run_callback_on_child, actor_event_set_underwater_expression, actor_event_set_work_word_0,
    actor_event_set_look_mode, actor_event_add_attachment_set, actor_event_remove_attachment_set,
        actor_event_stop_sound,
    actor_event_stop_sound_channel2, actor_event_play_sound_if_not_playing, actor_event_play_channel2_to_3000, actor_event_play_channel2_quiet_to_3000,
    actor_event_fade, actor_event_set_action_time, actor_event_scale_animation_speed, actor_event_end_action_phase_at_slow_animation,
    actor_event_set_stunned, actor_event_fire_shot, actor_event_set_y_velocity_deep, actor_event_launch_missile,
    actor_event_noop_120, actor_event_set_sight_delay, actor_event_spawn_child, actor_event_show_only_parts,
    actor_event_show_parts, actor_event_hide_parts, actor_event_remove_actor, actor_event_remove_attached_actor,
    actor_event_shake_camera, actor_event_time_first_joint,
    actor_event_throw_sprite, actor_event_set_primary_look_override,
    actor_event_launch_carried, actor_event_set_loop_time, actor_event_loop_for_time, actor_event_set_stick_speed,
    actor_event_hit_grabbed, actor_event_hide_trail_parts, actor_event_set_rope_swing,
        actor_event_fly_at_target_height,
    actor_event_attach_target, actor_event_play_channel1_to_3000, actor_event_release_fangy, actor_event_play_channel1_to_4000,
    actor_event_play_channel2_to_4000, actor_event_play_channel2_to_1300, actor_event_play_channel1_to_1300, actor_event_set_collision_radius,
    actor_event_detach_actor, actor_event_throw_object_row_2_or_18, animation_end_unblock_run, actor_event_set_bounce_factor,
    actor_event_clear_no_shove_flags, actor_event_clear_action_flags, actor_event_play_voice, actor_event_spawn_projectile,
    actor_event_take_health, actor_event_set_action_stage, actor_event_set_sound_filter, actor_event_set_parent_script,
    actor_event_add_attack_count, actor_event_skip_by_work_word, actor_event_throw_object_row_11, actor_event_throw_object_row_12,
    actor_event_set_attachment_3c_time,
};
/* Unreferenced by native code. */
u32 D_80086690[] = { 0x0FA10CDF };
/* Action handlers game_83300 calls by handler index. */
void (*gActorImpactCallbacks[])(void *, void *, u8 *) = {
    (ActorImpactCallback)actor_impact_noop_0,
    (ActorImpactCallback)actor_impact_noop_1,
    (ActorImpactCallback)effect_impact_lava_boulder,
    (ActorImpactCallback)actor_impact_rule_5_debris,
    (ActorImpactCallback)actor_impact_thrown_object,
    (ActorImpactCallback)effect_impact_fire_imp,
    (ActorImpactCallback)actor_impact_set_attacker_word_1,
    (ActorImpactCallback)actor_impact_smoke_create,
    (ActorImpactCallback)actor_impact_attacker_blood_sprays,
    (ActorImpactCallback)actor_impact_bite_and_grab,
    (ActorImpactCallback)actor_impact_blood_ahead,
    (ActorImpactCallback)actor_impact_blood_burst,
    (ActorImpactCallback)actor_impact_grab_joint_7,
    (ActorImpactCallback)actor_impact_set_attacker_script,
    (ActorImpactCallback)actor_impact_throw_to_spot,
    (ActorImpactCallback)actor_impact_grab,
    (ActorImpactCallback)actor_impact_noop_16,
    (ActorImpactCallback)actor_impact_recoil,
    (ActorImpactCallback)actor_impact_gib,
    (ActorImpactCallback)actor_impact_fire_with_damage,
    (ActorImpactCallback)actor_impact_lose_head,
    (ActorImpactCallback)actor_impact_throw_pieces,
    (ActorImpactCallback)actor_impact_burst_upper_body,
    (ActorImpactCallback)actor_impact_flash_and_gib,
    (ActorImpactCallback)actor_impact_explode,
    (ActorImpactCallback)actor_impact_white_sparks,
    (ActorImpactCallback)actor_impact_fire,
    (ActorImpactCallback)actor_impact_hit_from_side,
    (ActorImpactCallback)actor_impact_wound_spray,
    (ActorImpactCallback)actor_impact_set_gravity_5,
    (ActorImpactCallback)actor_impact_kill,
    (ActorImpactCallback)actor_impact_damage_part_4,
    (ActorImpactCallback)actor_impact_bite_blood,
    (ActorImpactCallback)actor_impact_wound_spray_small,
    (ActorImpactCallback)actor_impact_burst_dead_player,
    (ActorImpactCallback)effect_impact_lava,
    (ActorImpactCallback)actor_impact_rumble_view_0,
};
