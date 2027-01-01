#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_death_and_projectiles.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct Game80B80State {
    u8 unk_0[0xAF];
    u8 unk_AF;
    u8 unk_B0[0x70];
    u8 unk_120;
} Game80B80State;

void actor_enter_death_effect_state(Actor *actor) {
    actor->interaction_state = 0xD;
    actor->collisionRadius = 0;
    actor->collisionHalfHeight = 0;
}
void actor_update_death_effect_yaw(Actor *actor) {
    actor->yaw = ((f32)(s16)(actor->facingAngle + 0x4000) * 0.005493164f);
}
void actor_update_fade_yaw(Actor *actor) {
    actor->yaw = ((f32)(s16)(actor->facingAngle + 0x4000) * 0.005493164f);
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void actor_approach_target_scale(Actor *actor) {
    f32 delta;
    f32 limit;

    delta = actor->targetXzScale - actor->xz_scale;
    if (delta != 0.0f) {
        limit = actor->scaleStep;
        if (fabsf(delta) < limit) {
            actor_set_scale(actor, actor->targetXzScale, actor->y_scale);
        } else {
            actor_set_scale(actor, actor->xz_scale + ((delta < 0.0f) ? -1 : 1) * limit, actor->y_scale);
        }
    }
    delta = actor->targetYScale - actor->y_scale;
    if (delta != 0.0f) {
        limit = actor->scaleStep;
        if (fabsf(delta) < limit) {
            actor_set_scale(actor, actor->xz_scale, actor->targetYScale);
        } else {
            actor_set_scale(actor, actor->xz_scale, actor->y_scale + ((delta < 0.0f) ? -1 : 1) * limit);
        }
    }
}
/* Call context: actor_remove: unique active project prototype */
void actor_remove(u8 *, s32);

void actor_update_removal_counter(u8 *actor) {
    if (++actor[0x7F] >= 0x1F) {
        actor_remove(actor, 1);
    }
}
s32 race_entry_find_by_actor(s32);
void race_entry_update(s32, s32, f32);
void *race_entry_find_nearest_in_direction(s32, s32, f32 *, s32 *);
s32 collision_find_nearest_upward_height(f32, f32, f32, f32 *);
u16 math_heading(f32, f32, s32);
s32 actor_turn_move_angle(void *, u16);
void actor_move(void *);
s32 sound_actor_channel2_is_playing(void *);
s32 guRandom(void);
s32 sound_play_at_actor_channel2(s32, void *, s32, s32, s32);
f32 math_atan2(f32, f32);
s8 actor_find_player_ahead(void *, s32, u16, f32);
void actor_apply_gravity(void *);
void actor_update_ground(void *, f32);
void actor_update_landing(void *, f32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 shot_apply_hit(void *, void *, s32);
s32 sound_actor_is_playing(void *);
void actor_play_sound(s32, void *);
void actor_play_sound_on_channel(s32, void *, u16, s32, s32, s32, s32);
void actor_create_ground_puff(u8, s32, s32, s32, s32, s32, s32, s32, s32);
s32 actor_test_attack(Actor *, s32);
void *actor_find_by_id(u8);
void actor_approach_speed(f32, void *, f32, f32, u8);
void actor_collide_with_actors(void *, s32);
void actor_event_play_channel2_to_4000(void);
void explosion_create_with_particle_spread(void *, u8, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
void explosion_create_with_particle_streams(void *, void *, f32 *, u8, s32);
void race_entry_free_extra(s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void thrown_object_update(Actor *actor) {
    s8 done;
    u16 elapsed;
    Actor *other;
    f32 prevY;
    s32 mode;
    s32 flags;
    s32 hit;
    s32 index;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 maxDist;
    f32 blend;
    s32 dir;
    s32 tracking;
    s32 countdown;
    f32 groundY;
    s32 bit;
    s32 roll;
    f32 range;
    f32 pitch;
    f32 motion[3];
    f32 length;
    f32 inverse;
    s32 result;
    Actor *owner;
    s32 slot;
    s32 found;

    done = FALSE;
    mode = actor->unk278;
    hit = actor->unk284;
    flags = 0;

    if (mode == 2 || mode == 0x12) {
        if (actor->unk282 != 0) {
            countdown = actor->unk282;
            if (gFrameTicks < countdown) {
                elapsed = gFrameTicks;
                actor->unk282 -= gFrameTicks;
            } else {
                actor->unk282 = 0;
                actor->gravity = 1.0f;
                elapsed = countdown;
            }
            // RULE-EXCEPTION: empty test (ruling of 2026-12-25), its wording is a guess; elapsed is set on both arms, 200 without the test
            // rom-leftover: 0x1505391C or $a0,$v0,$zero copies the countdown to $a0, which is overwritten before any read
            if (elapsed != 0) {
            }
        }
    }
    if (mode == 0xD || mode == 0xE) {
        index = race_entry_find_by_actor((s32)actor);
        if (index != -1) {
            if (mode == 0xD) {
                // RULE-EXCEPTION: reuse, dist carries the rate: the reference saves it in the home of dist around the call (swc1 $f16,0xCC(sp) at +0xf8); a separate local grows the frame 0xf8->0x100 (score 1962)
                dist = 0.2f;
                dir = 1;
                maxDist = 200.0f;
            } else {
                dist = 0.0f;
                dir = -1;
                maxDist = 30.0f;
            }
            race_entry_update(index, 0, dist);
            actor->teamPlusOne = 1;
            if (actor->pathStep == -1) {
                other = race_entry_find_nearest_in_direction(index, dir, &blend, &tracking);
                if (actor->owner != 0 && other == &gActors[actor->owner - 1]) {
                    other = NULL;
                }
            } else {
                other = &gActors[actor->pathStep];
            }
            if (other != NULL && (other->extension->deathStage != 0 || other->immune > 0)) {
                other = NULL;
                actor->pathStep = -1;
            }
            if (other != NULL) {
                dx = other->x_position - actor->x_position;
                dy = other->y_position - actor->y_position;
                dz = other->z_position - actor->z_position;
                dist = dx * dx + dz * dz;
            } else {
                tracking = (gMatchFlags & 0x40) != 0;
                blend = 0.5f;
            }
            if (actor->counter3 < 10) {
                other = NULL;
            }
            if (other == NULL || dist > 1000000.0f || mode == 0xE) {
                dx = gRaceTargetX - actor->x_position;
                dy = gRaceTargetY + 100.0f - actor->y_position;
                dz = gRaceTargetZ - actor->z_position;
                gRaceEntries[index].trackSide += (blend - gRaceEntries[index].trackSide) * 0.125f;
                gRaceEntries[index].group = tracking;
            } else {
                actor->pathStep = other - gActors;
            }
            dist = sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist > 1.0f) {
                if (dist < maxDist) {
                    maxDist = dist;
                }
                dist = maxDist / dist;
                dx *= dist;
                dy *= dist;
                dz *= dist;

                actor->moveAngle = math_heading(-dx, dz, 0);
            }
            actor->x_position += dx;
            actor->y_position += dy;
            actor->z_position += dz;
            {
                s32 surface;

                surface = collision_find_nearest_upward_height(actor->x_position, actor->z_position,
                    actor->y_position + 50.0f, &groundY);
                if (surface > 0) {
                    if (actor->y_position < groundY + 50.0f) {
                        actor->y_position = groundY + 50.0f;
                    }
                }
            }
            actor->disable_run = 1;
            actor->unk103 = 1;
            actor->xz_velocity = 0.0f;
        }
        actor->airUsedTicks++;
        if (actor->airUsedTicks &= 1) {
            actor->counter5++;
        }
        if (gMatchOver != 0 || gMenuScreen != 0) {
            actor->counter5 = 1;
            done = TRUE;
        }
        if (actor->counter3 < 10) {
            actor->counter3++;
        }
    }
    if (actor->counter2 < 100) {
        if (actor->unk102 != 0) {
            actor->homingHalfAngle = 40;
        }
        actor->targetAngle = math_heading(gActors[actor->homingTarget].x_position - actor->x_position,
                              actor->z_position - gActors[actor->homingTarget].z_position, 0);
        if (((((actor->targetAngle - actor->moveAngle) >> 8) + actor->homingHalfAngle) & 0xFF) < actor->homingHalfAngle * 2) {

            pitch = ((gActors[actor->homingTarget].y_position + actor->unk224) - actor->y_position) * 0.18f;
            range = actor_distance(&gActors[actor->homingTarget], actor);
            actor_turn_move_angle(actor, 0x300);
            if (actor->unk102 != 0 && range < actor->xz_velocity * 16.0f) {
                if (pitch > 90.0f) {
                    pitch = 90.0f;
                } else if (pitch < -90.0f) {
                    pitch = -90.0f;
                }
                actor->y_velocity += (pitch - actor->y_velocity) * 0.18f;
            }
        }
    }
    if (actor->homingHalfAngle >= 9) {
        actor->homingHalfAngle--;
    }
    if (actor->unk103 != 0) {
        actor_move(actor);
    }
    switch (mode) {
    case 2:
    case 12:
    case 18:
        if (actor->xz_velocity != 0.0f) {
            actor->pitch += 15.0f * gFrameTicks;
            if (sound_actor_channel2_is_playing(actor) == 0) {
                sound_play_at_actor_channel2((guRandom() % 2 + 0x22F) & 0xFFFF, actor, 0x7530, 500, 1000);
            }
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 9:
    case 10:
    case 11:
    case 13:
    case 15:
    case 17:
        actor->pitch = -math_atan2(actor->y_velocity, actor->xz_velocity) * 57.295776f;
        switch (mode) {
        case 4:
        case 5:
        case 9:
        case 10:
        case 13:
            if (actor->unkA8 < 30) {
                actor->unkA8 += gFrameTicks;
            } else if (sound_actor_channel2_is_playing(actor) == 0) {
                sound_play_at_actor_channel2((random_u32() % 3 + 0x2EE) & 0xFFFF, actor, 0x7530, 500, 1000);
            }
            break;
        case 3:
        case 6:
        case 11:
        case 17:
            if (actor_find_player_ahead(actor, actor->owner, 0x200, 15.0f) != -1 && actor->unkA9 == 0) {
                sound_play_at_actor_channel2(((random_u32() & 3) + 0x43E) & 0xFFFF, actor, 0x7530, 2000, 2100);
                actor->unkA9 = 1;
            }
            break;
        }
        break;
    }
    actor->stunned = 1;
    if (actor->unk103 != 0) {
        actor_apply_gravity(actor);
    }
    gThrownPreGroundX = actor->x_position;
    gThrownPreGroundY = actor->y_position;
    gThrownPreGroundZ = actor->z_position;
    prevY = actor->y_position;
    actor_update_ground(actor, actor->old_y_position);
    actor_update_landing(actor, actor->groundY);
    if (hit != 0) {
        motion[0] = actor->x_position - actor->old_x_position;
        motion[1] = actor->y_position - actor->old_y_position;
        motion[2] = actor->z_position - actor->old_z_position;
        length = motion[0] * motion[0] + motion[1] * motion[1] + motion[2] * motion[2];
        length = sqrtf(length);

        if (length != 0.0f) {
            inverse = 1.0f / length;
        } else {
            inverse = 0.0001f;
        }
        motion[0] *= inverse;
        motion[1] *= inverse;
        motion[2] *= inverse;
        shot_cast_ray(actor, actor->old_x_position, actor->old_y_position, actor->old_z_position, motion[0], motion[1], motion[2],
                      &((Game80B80State *)actor->extension)->unk_B0, length, 0, 0, 0, -1, 0, 0);
        result = shot_apply_hit(actor, &((Game80B80State *)actor->extension)->unk_B0, mode);
        if (result != 0) {
            done = TRUE;
            if (result == 1 && actor->owner > 0) {
                owner = gActors + actor->owner - 1;

                if (owner->extension != NULL && ((Game80B80State *)owner->extension)->unk_AF != 0) {
                    if (sound_actor_is_playing(owner) == 0) {
                        actor_play_sound(random_u32() % 3 + 0x53B, owner);
                    }
                }
            }
        }
    } else {
        if (actor->unk103 != 0 && ((actor->movementControl & 0x18000) || prevY != actor->y_position)) {
            if (actor->xz_velocity > 0.0f) {
                flags = 1;
                actor->xz_velocity *= 0.5f;
                if (mode == 0 && actor->xz_velocity > 20.0f && (actor->movementControl & 0x10000)) {
                    roll = random_u32() % 9;
                    actor_play_sound_on_channel((roll < 2) ? roll + 0x18 : roll + 0x29, actor, 0x7530, 0, 500, 1500, 5);
                    actor_create_ground_puff(gDebugActorIndex, 0, 0x14, 0, 0x199, 4, 0xAA, 0xFF, 0);
                }
            }
        }
        if (actor->attackMoveIndexPlusOne != 0) {
            found = actor_test_attack(actor, gDebugActorIndex);
            if (found != 0) {
                gThrownHitMask = found;
                actor->disable_run = 1;
                flags |= 8;
                actor->xz_velocity *= 0.3f;
                if (mode == 0xF) {
                    Actor *target;

                    target = actor_find_by_id(6);
                    if (target != NULL) {
                        if (target->stunned != 0) {
                            actor->noShoveFlags |= 0x01000000;
                            actor->counter5 = 6;

                        }
                        actor->moveAngle = math_heading(target->x_position - actor->x_position, actor->z_position - target->z_position, 0);
                        actor->y_velocity *= 0.4f;
                    }
                } else {
                    slot = actor->lastHitActor & 0x7F;
                    if (slot < 25) {
                        actor->moveAngle = math_heading(actor->old_x_position - gActors[slot].x_position,
                                                     gActors[slot].z_position - actor->old_z_position, 0);
                    }
                    actor->y_velocity = 35.0f;
                    actor->gravity = 6.0f;
                }
            }
        }
        if (mode == 0xF) {
            actor_approach_speed(0.0f, actor, 1.0f, 1.0f, 0);
            actor_collide_with_actors(actor, gDebugActorIndex);
            if (gActorTouchMask >> 1 != 0) {
                Actor *leader;

                leader = actor_find_by_id(6);
                bit = 1 << (leader - gActors);
                if (gActorTouchMask & bit) {

                    gActorEventParameter = 0xFF0100A7;
                    actor_event_play_channel2_to_4000();
                    if (leader != NULL) {
                        actor->moveAngle = math_heading(actor->x_position - leader->x_position, leader->z_position - actor->z_position, 0);
                    }
                    actor->y_velocity = 38.0f;
                    actor->gravity = 5.0f;
                    actor->xz_velocity = 40.0f;
                }
            }
        }
        if (actor->unk103 != 0 && actor->heightAboveGround == 0.0f) {
            flags |= 2;
        }
        if (flags != 0) {
            if (mode == 0x11) {
                actor->health = 0;
            }
            if (gMultiplayer != 0) {
                actor->health = 0;
            }
        }
        actor->yaw = (actor->moveAngle + 0x4000) * 0.005493164f;
        if (actor->heightAboveGround == 0.0f) {
            actor->groundedUpdates++;
            if (actor->scriptKey != 0) {
                actor->y_position = actor->old_y_position;
                done = TRUE;
            }
        }
    }
    if (actor->groundedUpdates >= 31) {
        done = TRUE;
    }
    if (--actor->counter5 == 0) {
        done = TRUE;
    }
    if (actor->health == 0) {
        done = TRUE;
    }
    if (done) {
        switch (mode) {
        case 13:
            if (flags & 8) {
                explosion_create_with_particle_spread((Vec3f *)&actor->x_position, 0xFF, 1);
            } else {
                Vec3f offset;

                offset.x = gThrownPreGroundX - actor->old_x_position;
                offset.y = gThrownPreGroundY - actor->old_y_position;
                offset.z = gThrownPreGroundZ - actor->old_z_position;
                if (vector_normalize(&offset, &offset, NULL, NULL) != 0) {
                    explosion_create_with_particle_streams(NULL, (Vec3f *)&actor->x_position, &offset, 0xFF, 1);
                }
            }
            race_entry_free_extra((s32)actor);
            break;
        case 14:
            race_entry_free_extra((s32)actor);
            break;
        }
        actor_remove(actor, 1);
        return;
    }
    actor->unk103 = 1;
}
void actor_state_5_noop(s32 actor) {

}
s32 sound_play_at_actor(s32, void *, u32, s16, s32);

void platform_start_parent_script(Actor *platform) {
    Actor *parent;
    s32 i;
    s32 sound;

    parent = &gActors[platform->parentIndexPlusOne - 1];
    for (i = 0; i < gPlayerCountWithBots; i++) {
        if (((platform - gActors) + 1 == gActors[i].platformIndexPlusOne) && (parent->scriptKey == 1)) {
            parent->scriptCommand = 0;
            if (random_u32() & 1) {
                parent->scriptKey = 2;
                sound = 0x1DB;
            } else {
                parent->scriptKey = 3;
                sound = 0x1DC;
            }
            sound_play_at_actor(sound & 0xFFFF, parent, 0x7D00, 0x1F4, 0x9C4);
        }
    }
}
void actor_remove_at_animation_end(Actor *actor) {
    AnimationPlayback *animation;

    animation = actor->animation;
    if ((animation != 0) && ((animation->duration - 1.0f) <= animation->animationTime)) {
        actor_remove((u8 *)actor, 0);
    }
}
void actor_finish_action_with_child(Actor *child, Actor *parent) {
    parent->extension->actionStage = 0;
    beam_effect_send_owner_event(parent);
    actor_remove((u8 *)child, 0);
}
void actor_play_animation(u8 *, u16, f32, f32, f32, f32, s32);
s32 actor_add_attachment_set(u8 *, s32, f32, s32);
void actor_remove_attachment_set(u8 *, s32);
void actor_sync_child_animation_time(void *, void *);
s32 beam_effect_create_preset(void *, s16, u8, u8, u8, s32);
void motion_trail_start(u8 *, s32, s32);

void actor_update_anvil_or_crossbow(Actor *actor) {
    AnimationPlayback *childAnim;
    Actor *parent;
    AnimationPlayback *parentAnim;
    s32 childMotion;
    s32 attach;
    s32 attachmentSet;
    s32 holdAnimation;
    s32 enterAnimation;
    ActorExtension *state;
    s32 index;
    u8 ready;

    childAnim = actor->animation;
    if (childAnim == NULL || actor->parentIndexPlusOne == 0) {
        return;
    }
    parent = &gActors[actor->parentIndexPlusOne - 1];
    parentAnim = parent->animation;
    if (parentAnim == NULL) {
        return;
    }
    if (actor->id == 0x41) {
        if (parent->animationId.uh != 0x48 && parent->animationId.uh != 0x4B) {
            actor_remove((u8 *)actor, 0);
            return;
        }
        if (actor->animationId.uh == 0 && childAnim->animationTime == 0.0f) {
            motion_trail_start((u8 *)actor, 0x64, 0);
        }
        if (actor->animationId.uh == 0 && parent->animationId.uh == 0x4B) {
            actor_play_animation((u8 *)actor, 1, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        }
        if (actor->animationId.uh == 1 && childAnim->duration - 1.0f <= childAnim->animationTime) {
            actor_remove((u8 *)actor, 0);
        }
        return;
    }
    if (actor->id != 0x1D && actor->id != 0x6E && actor->id != 0x2F) {
        return;
    }
    if (actor->parentIndexPlusOne == 0 || parent->parentIndexPlusOne != 0 || parent->health == 0) {
        actor_finish_action_with_child(actor, parent);
        return;
    }
    state = parent->extension;
    if (state->currentAction != 0x12 && state->currentAction != 0x18 && state->currentAction != 0x41 && state->actionStage != 3) {
        actor_finish_action_with_child(actor, parent);
        return;
    }
    if (actor->id == 0x1D) {
        enterAnimation = 0xC4;
        holdAnimation = 0xC7;
        attachmentSet = 0x39;
    } else if (actor->id == 0x6E) {
        enterAnimation = 0xFB;
        holdAnimation = 0xFC;
        attachmentSet = 0x51;
    } else {
        enterAnimation = 0x2C8;
        holdAnimation = 0x2C9;
        attachmentSet = 0x51;
    }
    if (parent->carriedActor != 0) {
        actor_finish_action_with_child(actor, parent);
        return;
    }
    if (actor->id == 0x1D && parent->stunned != 0) {
        actor_finish_action_with_child(actor, parent);
        return;
    }
    attach = 1;
    if (holdAnimation == parent->animationId.uh) {
        childMotion = 2;
        if (actor->unk2E4.w == 0) {
            if (parentAnim->animationTime >= 6.0f && parentAnim->animationTime < 11.0f) {
                actor->unk2E4.w = 1;
                actor_add_attachment_set((u8 *)actor, attachmentSet, 1.0f, 0);
            }
        } else if (parentAnim->animationTime >= 11.0f) {
            actor->unk2E4.w = 0;
            actor_remove_attachment_set((u8 *)actor, attachmentSet);
        }
    } else {
        if (actor->unk2E4.w == 1) {
            actor->unk2E4.w = 0;
            actor_remove_attachment_set((u8 *)actor, attachmentSet);
        }
        if (enterAnimation == parent->animationId.uh) {
            childMotion = 0;
        } else if (parent->animationId.uh == 0xC6) {
            childMotion = 3;
        } else {
            childMotion = 1;
            attach = 0;
        }
    }
    actor_play_animation((u8 *)actor, childMotion, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    if (attach) {
        actor_sync_child_animation_time(actor, parent);
    }
    state = parent->extension;
    if (state->currentAction == 0x12) {
        ready = 1;
    } else {
        ready = state->firstPersonView;
        if (state->computerControlled == 0) {
            index = parent - gActors;
            if (index < 4 && !(gPlayerControllers[index]->button & 0x10)) {
                ready = 0;
            }
        }
    }
    if (parent->animationId.uh == 0x10A && parentAnim->blendRemaining <= 0 && ready &&
        (state->heldButtons & 0x2000)) {
        if (actor->unk2E8 == 0) {
            beam_effect_create_preset(parent, -1, 3, 1, 0xFF, 1);
            actor->unk2E8 = 1;
        }
    } else if (actor->unk2E8 == 1) {
        actor->unk2E8 = 0;
        beam_effect_send_owner_event(parent);
    }
}
s32 actor_catch_owner(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_launch_owner(u8 *, f32, f32, s32, s32);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
u16 math_heading(f32, f32, s32);
void bot_add_danger_area(f32, f32, f32, f32);
s32 sound_play_at_actor_channel2(s32, void *, s32, s32, s32);

void actor_update_scripted_model(Actor *actor) {
    s32 kind;

    kind = actor->id;
    if (kind == 12) {
        if (gDebugActorIndex + 1 != gActors[actor->owner].parentIndexPlusOne) {
            if (actor->scriptKey == 0x12) {
                actor_catch_owner(actor, 50.0f, 0, 4, 0, 12, 0, 8, 0, 0);
                return;
            }
            if ((gActorTouchMask & 1) && (actor->taskAttributes & 0x400)) {
                actor->owner = 0;
                actor_launch_owner((u8 *)actor, 39.0f, 3.0f, 0x12, 0);
            }
        }
    } else if (kind == 0x4B) {
        f32 offsetX;
        f32 offsetY;
        f32 offsetZ;
        s16 target;
        u16 yaw;
        s16 high;
        s16 low;

        math_heading_offset(actor->facingAngle ^ 0x8000, 500.0f, 0.0f, &offsetX, &offsetZ, &offsetY);
        high = (s16)actor->x_position + offsetX;
        low = (s16)actor->z_position + offsetZ;
        actor->unk2EC = (high << 16) | (u16)low;
        if (actor->animationId.uh != 15) {
            target = math_heading(gActors[0].x_position - actor->x_position,
                                  actor->z_position - gActors[0].z_position, 0);
        } else {
            target = actor->facingAngle - 0x800;
        }
        yaw = actor->facingAngle;
        // RULE-EXCEPTION: reuse, target holds the yaw delta; a separate s16 delta grows the frame 0x58->0x60 (score 191)
        target -= yaw;
        target /= 3;
        actor->facingAngle = yaw + target;
        actor->xz_scale = 2.0f;
        actor->y_scale = 2.0f;
        actor->yaw = 90.0f;
    } else if (kind == 0x1B || kind == 0x7E) {
        if (actor->unk2E4.w != 0) {
            if (gMultiplayer != 0) {
                bot_add_danger_area(actor->x_position, actor->y_position, actor->z_position, 900.0f);
            }
            if (gFrameTicks < actor->unk2E4.w) {
                if (actor->unk2E4.w >= 120 && actor->unk2E4.w < gFrameTicks + 120) {
                    sound_play_at_actor_channel2(0x3A1, actor, 0x7D00, 500, 1000);
                }
                actor->unk2E4.w -= gFrameTicks;
            } else {
                actor->scriptKey = 6;
                actor->scriptCommand = 0;
            }
        }
    }
}

void projectile_attach_knife_at_joint(Actor *projectile, Actor *target, s32 joint) {
    attachment_create_from_actor_transform(projectile, target, 0x4D, joint, 0, 0);
}
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void sound_play_at_actor_overlap(u16, void *, s32, s32, s32);
void sound_stop_actor(s32);
void actor_set_attachment_opacity(void *, s32, s32, s32);
f32 math_atan2(f32, f32);
void actor_update_ground(void *, f32);
void actor_move(void *);
void actor_apply_gravity(void *);
void actor_update_landing(void *, f32);
s32 actor_test_attack(Actor *, s32);
void actor_event_play_channel2_to_1800(void);
s32 actor_attack_first_sphere_model(s32, f32, f32, void **, s32, s32);
void camera_shake(Camera *, s32, s32);
void flame_create_short_lived(Vec3f *, s32, s32);
void actor_kind_35_model_burst(void *, u8, s32);

void projectile_update_motion_and_hits(Actor *actor) {
    f32 x;
    f32 y;
    f32 z;
    f32 oldY;
    s32 kind;
    f32 floor;
    s32 flags;
    s32 alpha;
    void *target;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 position[3];

    kind = actor->unk278;
    flags = 0;
    floor = 0.0f;
    switch (kind) {
    case 0x1F:
        actor->pitch += actor->xz_velocity * gFrameTicks;
        if (actor->unk2E4.w == 1) {
            sound_play_at_actor(0x230, actor, 0x7D00, 0x1F4, 0x9C4);
            actor->unk2E4.w = 0;
        }
        break;
    case 0x42:
        {
            s32 hit;

            floor = 25.0f;
            if (actor->gravity && (actor->y_velocity > 0.0f || actor->heightAboveGround > floor)) {
                actor->pitch = -math_atan2(actor->y_velocity, actor->xz_velocity) * 57.295776f;
            }
            hit = actor_attack_first_sphere_model((s32)actor, 40.0f, 10.0f, &target, 0xF, 0x53);
            if (hit != 0) {
                projectile_attach_knife_at_joint(actor, target, hit - 1);
                actor_remove((u8 *)actor, 1);
                return;
            }
        }
        break;
    case 0x4E:
        floor = 25.0f;
        if (actor->heightAboveGround > floor) {
            actor->pitch += gFrameTicks * 3;
        }
        break;
    case 0x35:
        actor->pitch += gFrameTicks * 16;
        break;
    case 0x88:
        actor->pitch = -math_atan2(actor->y_velocity, actor->xz_velocity) * 57.295776f;
        actor->attackMoveIndexPlusOne = 0x10;
        if (actor_test_attack(actor, gDebugActorIndex) != 0) {
            actor_remove((u8 *)actor, 1);
            return;
        }
        break;
    }
    actor_move(actor);
    actor->stunned = 1;
    actor_apply_gravity(actor);
    x = actor->x_position;
    y = actor->y_position;
    z = actor->z_position;
    actor_update_ground(actor, actor->old_y_position);
    if (-10000.0f != actor->waterY && actor->y_position <= actor->waterY && actor->waterY <= actor->old_y_position) {
        actor->xz_velocity *= 0.1f;
        actor->unk2E4.w = 2;
        actor->gravity = 0.0f;
        actor->y_velocity = -3.0f;
    } else if (x != actor->x_position || y != actor->y_position || z != actor->z_position) {
        flags = 1;
        if (kind == 0x1F && actor->unk2E4.w != 2) {
            // RULE-EXCEPTION: value-neutral cast, the reference masks the sound id (andi t3,a0,0xffff at +0x36c); without the cast scores 780
            sound_play_at_actor((u16)(random_u32() % 5 + 0x3A4), actor, 0x7D00, 0x1F4, 0x9C4);
        }
    }
    actor_update_landing(actor, actor->groundY);
    if (actor->heightAboveGround <= floor) {
        actor->groundedUpdates++;
        flags |= 2;
        if ((actor->groundMaterial & 0x1F) == 0xE) {
            flame_create_short_lived((Vec3f *)&actor->x_position, 0xFF, 0);
            actor_remove((u8 *)actor, 1);
            return;
        }
        if (kind == 0x42) {
            f32 t;

            gActorEventParameter = 0xFF0100B0;
            if (actor->gravity) {
                actor_event_play_channel2_to_1800();
            }
            actor->gravity = 0.0f;
            // RULE-EXCEPTION: once-used copy, the reference loads y_position (lwc1 $f2,24(s0) at +0x444) before old_y_position; t = actor->y_position - actor->old_y_position scores 657 (555 with oldY left declared)
            oldY = actor->y_position;
            t = oldY - actor->old_y_position;
            actor->y_velocity = 0.0f;
            actor->xz_velocity = 0.0f;
            actor->y_position = actor->groundY + floor;
            if (t) {
                t = (actor->y_position - actor->old_y_position) / t;
            } else {
                t = 0.0f;
            }
            actor->x_position = actor->old_x_position + (actor->x_position - actor->old_x_position) * t;
            actor->z_position = actor->old_z_position + (actor->z_position - actor->old_z_position) * t;
        } else if (actor->y_position < actor->waterY) {
            actor->gravity = 0.0f;
            actor->y_velocity = 0.0f;
            actor->xz_velocity = 0.0f;
        } else if (actor->y_velocity > 5.0f && kind == 0x1F && actor->unk2E4.w != 2) {
            sound_play_at_actor(0x39E, actor, 0x7D00, 0x1F4, 0x9C4);
            actor->unk2E4.w = 2;
        }
    }
    actor->yaw = (actor->moveAngle + 0x4000) * 0.0054931640625f;
    if (flags != 0 && kind == 0x35) {
        sound_play_at_actor_overlap(0x360, actor, 0x4E20, 0x1F4, 0x9C4);
        if (actor->waterY < actor->y_position) {
            position[0] = actor->x_position;
            position[1] = actor->y_position + 20.0f;
            position[2] = actor->z_position;
            actor_kind_35_model_burst(position, 0xFF, 1);
        }
        actor_remove((u8 *)actor, 1);
        return;
    }
    if (--actor->counter5 == 0 || actor->groundedUpdates >= 0x1F) {
        actor_remove((u8 *)actor, 1);
        return;
    }
    if (actor->counter5 < 10) {
        alpha = actor->counter5 * 0xFF / 10;
    } else if (actor->groundedUpdates > 20) {
        alpha = (30 - actor->groundedUpdates) * 255 / 10;
    } else {
        alpha = 0xFF;
    }
    actor_set_attachment_opacity(actor, kind, alpha, 0);
    if (kind == 0x1F) {
        dx = gCameras->position.x - actor->x_position;
        dy = gCameras->position.y - actor->y_position;
        dist = dx * dx + dy * dy + (gCameras->position.z - actor->z_position) * (gCameras->position.z - actor->z_position);
        if (dist < 900.0f) {
            camera_shake(gCameras, 8, 0);
            sound_play(0x2E1, 0x6D60, 0, 0, 0, (s32)actor->x_position, (s32)actor->y_position, (s32)actor->z_position, 0x1F4, 0x3E8);
            sound_stop_actor((s32)actor);
            actor_remove((u8 *)actor, 1);
        }
    }
}

void explosion_play_sound(s32 arg0, f32 x, f32 y, f32 z, s32 variant) {
    s32 sound;
    s32 nearDistance;
    nearDistance = 1000;
    sound = 0x60D;
    if (variant == 1) {
        nearDistance = 100;
    } else {
        sound = gExplosionSoundChoices[random_u32() % 6];
    }
    sound_play(sound, 0x7FBC, (s16)(random_u32() % 500), 0, 0, x, y, z, nearDistance, 3000);
}
/* Call context: actor_play_animation: unique active project prototype */
void actor_play_animation(u8 *, u16, f32, f32, f32, f32, s32);

void actor_become_corpse(Actor *actor, s32 duration) {
    actor->interaction_state = 0x27;
    actor_play_animation((u8 *)actor, (s32)actor->animationId.uh, 0.0, 0.0f, 0.0f, 0.0f, 0);
    actor->collisionRadius = 0;
    actor->collisionHalfHeight = 0;
    actor->scriptTimer = (s16) duration;
}
/* Call context: actor_remove: unique active project prototype */

void actor_update_corpse(Actor *actor) {
    u16 remaining;

    actor->yaw = ((f32)(s16)(actor->facingAngle + 0x4000) * 0.005493164f);
    actor->noShoveFlags = (actor->noShoveFlags | 0x01000000);
    remaining = actor->scriptTimer;
    if ((s32) gFrameSteps < (s32) remaining) {
        actor->scriptTimer = (u16) (remaining - gFrameTicks);
        return;
    }
    actor->scriptTimer = 0U;
    if (actor->jointMatrices == 0) {
        actor_remove((u8 *)actor, 1);
    }
}
/* Call context: actor_remove: unique active project prototype */

void actor_update_sinking_death(Actor *actor) {
    actor->yaw = ((f32)(s16)(actor->facingAngle + 0x4000) * 0.005493164f);
    actor->noShoveFlags = (actor->noShoveFlags | 0x01000000);
    actor->y_position = (actor->y_position - gFrameTimeStep);
    if (actor->y_position < (actor->groundY - 100.0f)) {
        actor_remove((u8 *)actor, 0);
    }
}
void actor_fade(Actor *, u8, u8, u8, u8);
s32 actor_event_resolve_sound(void *, s32 *, s32);
void actor_play_sound();
void player_die(u8 *, s32);

void player_begin_shrinking_death(Actor *player) {
    s32 sound;

    sound = 0x2007E4;
    if (!(player->hiddenJoints & 0x1000) && actor_event_resolve_sound(player, &sound, 1) != 0) {
        actor_play_sound(sound, player);
    }
    player->extension->overEdge = 0x64;
    actor_fade(player, 2, 0, 6, 0);
    player->disable_run = 0xC8;
    player->counter5 = 0xC8;
    player->fallStartY = 70000.0f;
    player->interaction_state = 0x29;
    player->gravity = 0.0f;
    player->y_velocity = 0.0f;
    player->xz_velocity = 0.0f;
    player_die((u8 *)player, 9);
}
void actor_event_lose_life(void);

void player_update_shrinking_death(Actor *player) {
    f32 scale;

    player->extension->overEdge += gFrameSteps;
    if (player->extension->overEdge >= 0x8D) {
        if ((gPlayersOutMask |= (1 << (player - gActors))) != 0) {
            player->immune = 0xFF;
            player->stunned = 0xFF;
            player->disable_run = 0xFF;
            player->noShoveFlags |= 0x200;
            player->collisionRadius = 0;
            player->collisionHalfHeight = 0;
            player->opacity = 0;
            player->health = 0;
            player->interaction_state = 5;
            player->xz_velocity = 0.0f;
            player->y_velocity = 0.0f;
            player->gravity = 0.0f;
            return;
        }
        actor_event_lose_life();
    }
    scale = 0.95f;
    player->health = 0;
    player->xz_scale *= scale;
    player->y_scale *= scale;
    player->xz_velocity *= scale;
}
