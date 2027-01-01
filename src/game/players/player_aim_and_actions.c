#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/player_aim_and_actions.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * Original object compiled with a raised -Olimit: at IDO's default threshold
 * uopt leaves player_dispatch_context_action unoptimised ("this procedure not optimized because
 * it exceeds size threshold; to optimize this procedure, use -Olimit option
 * with value >= 1362"), while the ROM code is optimised (arg0 held in $s0,
 * $s0-$s3 saved, frame 0x158). The other members are under the default and
 * compile identically. Maintainer-approved 2026-12-17; evidence in the
 * boundary document above.
 */
/* CONKER_COMPILE_WITH: -Olimit 2000 */

/* gHeldItemActionAnimations: four animation numbers for each of the four held-item actions (actions 2, 19, 10 and
 * 52, in that order), which player_dispatch_context_action reads.
 * gAction9SoundAnimations, gAction56SoundAnimations, gAction27SoundAnimations:
 * The sound callback sound_callback_follow_actor_animation_runtime uses these zero-terminated lists.
 * The sound keeps playing while the actor uses a listed animation.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 gHeldItemActionAnimations[4][4] = {
    { 0x138, 0x3E, 0x3D, 0x139 },
    { 0x138, 0x3E, 0xD9, 0x139 },
    { 0x35, 0x3A, 0x3F, 0x5D },
    { 0x1CD, 0x1CE, 0x1CF, 0x1D0 },
};
const u16 gAction9SoundAnimations[4] = { 0x7C, 0x20D, 0x238, 0 };
const u16 gAction56SoundAnimations[4] = { 0x1E0, 0x253, 0x254, 0 };
const u16 gAction27SoundAnimations[3] = { 0x1A4, 0x350, 0 };

typedef struct PlayerActionState {
    u8 unk_0[8];
    s16 drunkenness;
    u8 unk_A[3];
    u8 unk_D;
    s16 drunkWalk;
    u8 unk_10[2];
    s16 aimYawOffset;
    u8 unk_14[2];
    u8 hangover;
    u8 environmentSuit;
    s16 unk_18;
    u8 unk_1A;
    u8 heldItemCycles;
    u8 unk_1C[7];
    s8 doorWalkTimer;
    s16 gunBeforeReload;
    u8 unk_26[2];
    f32 pullX;
    f32 pullZ;
    u8 pullTicks;
    u8 jumpStage;
    u8 unk_32[0xA];
    u8 turn;
    u8 unk_3D[0xF];
    u16 wantedHeading;
    u8 transport;
    u8 unk_4F[9];
    u8 unk_58;
    u8 unk_59[0x19];
    u16 contextExcludeTime;
    u8 unk_74;
    u8 availableAction;
    u8 unk_76[2];
    u8 currentAction;
    u8 unk_79;
    u8 contextZoneIndex;
    u8 instantContext;
    u8 fallbackAction;
    u8 matrixPhysics;
    u16 unk_7E;
    s16 unk_80;
    s16 unk_82;
    u8 computerControlled;
    u8 unk_85[3];
    u16 previousButtons;
    u8 unk_8A[0x90];
    u8 actionStage;
    u8 unk_11B[0x11];
    u16 action62SpeedTicks;
    u8 unk_12E[2];
    f32 viewDirectionX;
    f32 viewDirectionY;
    f32 viewDirectionZ;
    f32 viewOriginX;
    f32 viewOriginY;
    f32 viewOriginZ;
    u8 unk_148[0x28];
    f32 viewPitch;
    u8 unk_174[0x23];
    u8 firstPersonView;
    u8 aimState;
    u8 unk_199;
    u8 grenadeCount;
    u8 grenadeThrowStage;
    u16 grenadeFuse;
    u16 attackDelay;
    u8 unk_1A0[2];
    u16 unk_1A2;
    u16 unk_1A4;
    u8 unk_1A6[4];
    s16 attackCount;
    u8 unk_1AC[6];
    u8 unk_1B2;
    u8 unk_1B3;
    u8 shotRequests;
} PlayerActionState;

u16 math_heading(f32, f32, s32);

s16 player_target_heading(Actor *actor) {
    Actor *target = &gActors[actor->scriptTarget];

    return math_heading(target->x_position - actor->x_position, actor->z_position - target->z_position, 0);
}
s32 actor_add_attachment_set(void *, s32, f32, s32);
void actor_play_animation(void *, s32, f32, f32, f32, f32, s32);

void player_equip_action_9(Actor *actor) {
    Actor *player;

    player = &gActors[actor - gActors];
    player->extension->currentAction = 9;
    actor_add_attachment_set(actor, 0x1D, 1.0f, 0);
    actor_add_attachment_set(actor, 0x1E, 1.0f, 0);
    actor->disable_jump = 0x14;
    actor->disable_run = 0;
    actor->counter5 = 0;
    player->extension->gunBeforeReload = 0x3C;
    player->extension->actionStage = 2;
    actor_play_animation(actor, 0x7F, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void actor_remove_attachment_set(void *, s32);

void player_unequip_action_9(Actor *actor) {
    Actor *player;

    player = &gActors[actor - gActors];
    player->extension->currentAction = 0;
    player->extension->actionStage = 0;
    actor_remove_attachment_set(actor, 0x1D);
    actor_remove_attachment_set(actor, 0x1E);
    actor->disable_jump = 0;
    actor->disable_run = 0;
    actor->counter5 = 0;
}
void player_equip_shotgun(Actor *player) {
    Actor *actor;

    actor = &gActors[player - gActors];
    actor->extension->currentAction = 0x3B;
    actor->extension->actionStage = 2;
    actor_add_attachment_set(player, 0x89, 1.0f, 0);
    player->disable_jump = 0x14;
    player->disable_run = 0;
    player->counter5 = 0;
    actor_play_animation(player, 0x221, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void actor_trace_view_aim(Actor *shooter, f32 maxDistance) {
    ActorExtension *extension = shooter->extension;

    shot_cast_ray(shooter, extension->viewOrigin.x, extension->viewOrigin.y, extension->viewOrigin.z,
                  extension->viewDirection.x, extension->viewDirection.y, extension->viewDirection.z,
                  extension->unk_B0, maxDistance, 0, 0, 0, -1, 0, 0);
    actor_mark_snipe_target(shooter);
}

void actor_mark_snipe_target(Actor *shooter) {
    ActorExtension *extension;
    Actor *target;

    target = ((ShotPath *)shooter->extension->unk_B0)->actor;
    if (target != NULL) {
        extension = target->extension;
        if (target->extension != NULL) {
            extension->snipedTimer = 0x1E;
            target->extension->snipedByActorIndex = shooter - gActors;
        }
    }
}
void actor_trace_view_aim(Actor *, f32);
void player_throw_from_view(Actor *, s32);
void gun_trace_muzzle_aim(Actor *, s32);
s32 shot_apply_hit(Actor *, void *, u32);
s32 sound_actor_is_playing(void *);
void sound_play_at_actor_delayed(u16, void *, s32, s32, s32, s32);
void shotgun_hit_from_muzzle(void *, void *, void *, void *, void *);
void shotgun_emit_muzzle_sparks(f32 *, f32 *, u8, s32);

void actor_process_shot_requests(void) {
    Actor *actor;
    s32 index;
    s32 action;
    f32 position[3];
    f32 direction[3];
    f32 side[3];
    f32 up[3];
    ActorExtension *requests;
    void *resource;

    gActorShotRequestsPending = 0;
    actor = gActors;
    index = 0;
    do {
        if ((actor->interaction_state != 0) && (actor->extension != NULL) &&
            (actor->extension->shotRequests != 0)) {
            gDebugActorIndex = index;
            gActorCurrent = actor;
            requests = actor->extension;
            if (requests->shotRequests & 1) {
                actor_trace_view_aim(actor, 0.0f);
                requests = actor->extension;
            }
            if (requests->shotRequests & 4) {
                gun_trace_muzzle_aim(actor, 0);
                requests = actor->extension;
            }
            if (requests->shotRequests & 8) {
                gun_trace_muzzle_aim(actor, 1);
                requests = actor->extension;
            }
            if (requests->shotRequests & 2) {
                action = requests->currentAction & ~0x80;
                switch (action) {
                case 0x18:
                case 0x41:
                    player_throw_from_view(actor, 6);
                    requests = actor->extension;
                    requests->attackCount++;
                    resource = actor->camera;
                    if (resource != NULL) {
                        camera_start_view_animation(resource, 1);
                    }
                    break;
                case 0x14:
                case 0x3F:
                    if (action == 0x14) {
                        player_throw_from_view(actor, 2);
                    } else {
                        player_throw_from_view(actor, 0x12);
                    }
                    requests = actor->extension;
                    requests->attackCount++;
                    resource = actor->camera;
                    if (resource != NULL) {
                        camera_start_view_animation(resource, 1);
                    }
                    break;
                case 0x24:
                    if (shot_apply_hit(actor, requests->unk_B0, 7) != 2) {
                        requests = actor->extension;
                        if (requests->unk_AF != 0) {
                            requests->unk_AF = 0;
                            if (sound_actor_is_playing(actor) == 0) {
                                sound_play_at_actor_delayed((u16)(random_u32() % 3 + 0x53B),
                                             actor, 0x7D00, 0x320, 0xBB8, 0x1E);
                            }
                        }
                    }
                    resource = actor->camera;
                    if (resource != NULL) {
                        camera_start_view_animation(resource, 1);
                    }
                    break;
                case 0x3B:
                    shot_apply_hit(actor, requests->unk_B0, 0x10);
                    shotgun_hit_from_muzzle(actor, position, direction, side, up);
                    shotgun_emit_muzzle_sparks(position, direction, 0xFF, 1);
                    break;
                case 0x23:
                    shot_apply_hit(actor, requests->unk_B0, 8);
                    resource = actor->camera;
                    if (resource != NULL) {
                        camera_start_view_animation(resource, 0);
                    }
                    break;
                }
                requests = actor->extension;
            }
            requests->shotRequests = 0;
        }
        index++;
        actor++;
    } while (index != 0x19);
}

s16 player_cpu_aim_yaw_error(Actor *actor) {
    gActorAimYawTarget = (actor->facingAngle - actor->extension->aimYawOffset) - player_target_heading(actor);
    if (gActorAimYawTarget >= 0x3E81) {
        gActorAimYawTarget = 0x3E80;
    }
    if (gActorAimYawTarget < -0x3E80) {
        gActorAimYawTarget = -0x3E80;
    }
    return gActorAimYawTarget;
}

s32 player_update_held_aim_yaw(Actor *actor, s32 held, s32 mask) {
    s16 offset;
    u16 negativeLimitHeading;
    u16 positiveLimitHeading;

    if (held & mask) {
        gActorAimYawTarget = gActorPad->stick_x * 0xC8;
        if (actor->extension->computerControlled != 0) {
            gActorAimYawTarget = player_cpu_aim_yaw_error(actor);
        }
        gActorAimYawDivisor = 12.0f;
        gActorAimYawTarget = actor->extension->aimYawOffset + ((s32) (gActorAimYawTarget * gActorTimeStepPercent) / 2000);
        offset = gActorAimYawTarget;
        if (offset < -0x2328) {
            negativeLimitHeading = (actor->facingAngle - offset) - 0x2328;
            actor->facingAngle = negativeLimitHeading;
            actor->moveAngle = negativeLimitHeading;
            gActorAimYawTarget = -0x2328;
            offset = gActorAimYawTarget;
        }
        if (offset >= 0x2329) {
            positiveLimitHeading = (actor->facingAngle - offset) + 0x2328;
            actor->facingAngle = positiveLimitHeading;
            actor->moveAngle = positiveLimitHeading;
            gActorAimYawTarget = 0x2328;
            offset = gActorAimYawTarget;
        }
        actor->extension->aimYawOffset = offset;
        return 1;
    }
    return 0;
}
ActorAttachment *actor_find_attachment(Actor *, s32, s32);
void actor_dispatch_projectile_effect(void *, s32, void *);
void matrix_transform_offset(const f32 *, f32 *, s32);

typedef struct HeldGrenadePacket {
    Actor *actor;
    f32 position[3];
    s32 actorIndexPlusOne;
} HeldGrenadePacket;

void player_explode_held_grenade(Actor *actor) {
    s32 attachmentSet;
    HeldGrenadePacket packet;
    s32 count;

    if ((actor->id == 0x75) || (actor->id == 0xB1)) {
        attachmentSet = 0x64;
    } else {
        attachmentSet = 0x2C;
    }
    if (actor_find_attachment(actor, attachmentSet, 0) != 0) {
        if (actor->jointMatrices != NULL) {
            matrix_transform_offset(0, packet.position, (s32)&actor->jointMatrices[4]);
        } else {
            packet.position[0] = actor->x_position;
            packet.position[1] = actor->y_position;
            packet.position[2] = actor->z_position;
        }
        packet.actorIndexPlusOne = (actor - gActors) + 1;
        packet.actor = actor;
        actor_dispatch_projectile_effect(actor, 0xB, &packet);
        actor_remove_attachment_set(actor, attachmentSet);
        count = actor->extension->grenade_count;
        if (count != 0) {
            actor->extension->grenade_count = count - 1;
        }
        actor->extension->actionStage = 0;
    }
}
Actor *actor_find_child_by_id(Actor *parent, s32 actorId) {
    s32 index;

    for (index = 0; index < 25; index++) {
        if ((gActors[index].interaction_state != 0) &&
            (actorId == gActors[index].id) &&
            (((parent - gActors) + 1) == gActors[index].parentIndexPlusOne)) {
            return &gActors[index];
        }
    }
    return 0;
}
s32 player_try_action_transition(Actor *actor, u16 animation, u16 flags, s32 currentAction, s32 pressed) {
    if ((pressed & 0x4000) &&
        (actor->heightAboveGround == 0.0f) &&
        (actor->y_velocity <= 0.0f)) {
        if ((actor->extension->climbZone == 0) &&
            (actor->animationId.uh != animation) &&
            ((actor->extension->actionStage == 0) ||
             (actor->extension->actionStage == 2)) &&
            (actor->extension->jumpOnActor == 0)) {
            if ((currentAction != 0) && (actor->disable_jump != 0)) {
                return 0x3E7;
            }
            if (flags & 1) {
                actor->disable_jump = 0x14;
            }
            if (currentAction != 0) {
                if (actor->extension->actionStage == 2) {
                    return 0x3E7;
                }
                actor->extension->actionStage = 1;
            } else {
                actor->extension->actionStage = 3;
            }
            actor->extension->currentAction = currentAction;
            actor->disable_run = 0xFF;
            actor->counter5 = 0xFF;
            return animation;
        }
    }
    return 0x3E7;
}

typedef struct {
    u8 unk_0[0xB8];
    Vec3f target;
    u8 unk_C4[0x45];
    u8 aiming;
    u8 unk_10A[0x32];
    Vec3f viewOrigin;
    u8 unk_148[0x24];
    f32 viewYaw;
    f32 viewPitch;
} ThrowAimState;

f32 sinf(f32);
f32 cosf(f32);
f32 math_atan2(f32, f32);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
void *thrown_object_create(f32, f32, f32, f32, s32, s32, f32, f32,
                       f32 *, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void player_throw_from_view(Actor *actor, s32 kind) {
    f32 horizontal;
    f32 verticalVelocity;
    f32 unusedDirection;
    f32 magnitude;
    Vec3f position;
    f32 horizontalOffset[2];
    f32 height;
    f32 radius;
    f32 radians;
    f32 pitch;
    f32 heading;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;

    magnitude = 300.0f;
    height = 0.0f;
    radius = 0.0f;
    switch (kind) {
    case 2:
        radius = 27.0f;
        break;
    case 3:
    case 6:
        height = -11.0f;
        magnitude = 500.0f;
        break;
    }
    radians = ((ThrowAimState *)actor->extension)->viewYaw * 0.017453292f;
    horizontalOffset[0] = sinf(radians) * radius;
    horizontalOffset[1] = cosf(radians) * radius;
    position.x = horizontalOffset[0] + ((ThrowAimState *)actor->extension)->viewOrigin.x;
    position.y = ((ThrowAimState *)actor->extension)->viewOrigin.y + height;
    position.z = horizontalOffset[1] + ((ThrowAimState *)actor->extension)->viewOrigin.z;
    if (((ThrowAimState *)actor->extension)->aiming == 0) {
        pitch = -((ThrowAimState *)actor->extension)->viewPitch;
        heading = ((ThrowAimState *)actor->extension)->viewYaw + 90.0f;
    } else {
        deltaX = ((ThrowAimState *)actor->extension)->target.x - position.x;
        deltaY = ((ThrowAimState *)actor->extension)->target.y - position.y;
        deltaZ = ((ThrowAimState *)actor->extension)->target.z - position.z;
        pitch = math_atan2(deltaY, sqrtf(deltaX * deltaX + deltaZ * deltaZ)) * 57.295776f;
        heading = math_atan2(deltaX, deltaZ) * 57.295776f;
    }

    math_heading_offset((u16)(s16)(pitch * 182.04445f), magnitude, 0.0f,
                  &horizontal, &verticalVelocity, &unusedDirection);
    verticalVelocity = -verticalVelocity;
    thrown_object_create(heading, horizontal, verticalVelocity, 0.0f, 100, kind,
                  0.0f, 0.5f, &position.x, 1, 1);
}
s32 actor_find_target_in_front(void *, u16 *, u8, u8, u8);

u16 player_pick_attack_animation(Actor *actor, u16 first, u16 second, u16 followUp) {
    u16 selected;
    s32 target;
    u16 targetHeading;

    targetHeading = 0;
    selected = first;
    if (random_u32() & 1) {
        selected = second;
    }
    if ((actor->animationId.uh == first) || (actor->animationId.uh == second)) {
        if (actor->hasHit < 0x28) {
            return 0x3E7;
        }
        selected = followUp;
    }
    if (actor->animationId.uh == followUp) {
        selected = 0x3E7;
    }
    target = actor_find_target_in_front(actor, &targetHeading, 0, 0xFE, 0x40);
    if (target != 0xFF) {
        actor->moveAngle = targetHeading;
    }
    actor->counter5 = 0xFF;
    return selected;
}

// A joint matrix as fixed-point Mtx (matrix_array_to_fixed converts them in place): the integer half of the y translation.
typedef struct FixedJointTranslationY {
    u8 unk_0[0x1A];
    s16 y;
    u8 unk_1C[0x24];
} FixedJointTranslationY;

void actor_event_set_sound_filter(void);
Actor *actor_find_active_by_id(s32);
void actor_play_sound(s32, void *);
void math_approach_xz(f32, f32, f32, f32 *, f32 *);

void player_handle_instant_context(Actor *actor, s32 pressed, f32 delay, s32 special, s32 handled) {
    s32 anim;
    f32 speed;
    f32 blend;
    Actor *other;

    anim = 0;
    speed = 1.0f;
    blend = 4.0f;
    if (handled != 0) {
        pressed &= ~0x4000;
        gActorPadPressed &= ~0x4000;
    }
    if (((PlayerActionState *)actor->extension)->instantContext != 0) {
        switch (((PlayerActionState *)actor->extension)->instantContext) {
        case 1: {
            s32 hi = (s16)((actor->unk2E4.w >> 16) & 0xFFFF);
            s32 lo = (s16)(actor->unk2E4.w & 0xFFFF);

            actor->counter5 = 0xFF;
            actor->disable_run = 0xFF;
            actor->animationId.uh = 0;
            actor->extension->pullTicks = 0xD;
            anim = 0x96;
            ((PlayerActionState *)actor->extension)->pullX = hi;
            ((PlayerActionState *)actor->extension)->pullZ = lo;
            actor->moveAngle = actor->unk2E8 & 0xFFFF;
        }
            break;
        case 2:
            speed = 0.8f;
            anim = 0xDD;
            actor->disable_run = 0xFF;
            actor->counter5 = 0xFF;
            break;
        case 3:
            gActorEventParameter = 1;
            actor_event_set_sound_filter();
            if (actor->in_water != 0 || (s32)actor->heightAboveGround != 0) {
                actor_add_attachment_set(actor, 0x17, 1.0f, 0);
                actor->extension->actionStage = 2;
            } else {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->counter5 = 0xFF;
                speed = 3.0f;
                anim = 0x151;
                actor->extension->actionStage = 1;
            }
            break;
        case 4:
            gActorEventParameter = 0;
            actor_event_set_sound_filter();
            if (actor->in_water != 0 || (s32)actor->heightAboveGround != 0) {
                actor_remove_attachment_set(actor, 0x17);
                actor->extension->actionStage = 0;
            } else {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->counter5 = 0xFF;
                speed = 3.0f;
                anim = 0x14E;
                actor->extension->actionStage = 3;
            }
            break;
        case 5:
            other = actor_find_active_by_id(0x6C);

            actor->counter3 = 1;
            if (other->unk2E4.w == 0) {
                anim = 0x38;
                actor->fallStartY = actor->y_position;
                other->unk2E4.w = 100;
            }
            if (other->unk2E4.w >= 100 && other->jointMatrices != NULL) {
                FixedJointTranslationY *joint = &((FixedJointTranslationY *)other->jointMatrices)[5];

                actor->y_position = joint->y + 20;
            }
            if ((pressed & 0x8000) && other->unk2E4.w == 100) {
                other->unk2E4.w = 0x7A;
                other->unk2E8 = 0x7A;
                anim = 0x16;
                actor_play_sound(0x38E, actor);
            }
            break;
        case 6:
        case 8:
            if ((pressed & 0x4000) && delay <= 0.0f) {
                speed = 2.0f;
                actor->counter5 = 0xFF;
                actor->disable_run = 0xFF;
                anim = 0x33;
            }
            break;
        case 9:
            anim = 0x22D;
            actor->disable_run = 0xFF;
            actor->counter5 = 0xFF;
            break;
        case 10:
            if (actor->heightAboveGround <= 1.0f) {
                anim = 0x19A;
                actor->counter5 = 0xFF;
            }
            actor->disable_run = 0xC8;
            actor->disable_jump = 0xC8;
            break;
        case 12:
            if (actor->heightAboveGround <= 1.0f) {
                anim = 0x2E7;
                actor->counter5 = 0xFF;
            }
            actor->disable_run = 0xC8;
            actor->disable_jump = 0xC8;
            break;
        case 11: {
            f32 distance;
            f32 dx = actor->x_position - -1884.0f;
            f32 dz = actor->z_position - 100.0f;
            f32 forward;
            f32 side;
            f32 up;

            distance = sqrtf(dx * dx + dz * dz);
            if (distance < 1000.0f) {
                s32 angle = math_heading(-dx, dz, 0);

                math_heading_offset(angle, 20.0f, 0.0f, &forward, &side, &up);
                math_approach_xz(forward, side, (1200.0f - distance) * 0.001f, &actor->extraVelocity2X,
                              &actor->extraVelocity2Z);
            }
            break;
        }
        default:
            break;
        }
        ((PlayerActionState *)actor->extension)->instantContext = 0;
    }
    if (actor->extension->aimState == 0 && anim == 0 && (pressed & 0x4000)) {
        if ((actor->extension->transport & 0xF) != 1 && delay <= 0.0f && actor->disable_run != 0xFF) {
            if (actor->carriedActor >= 100) {
                if (!(actor->taskAttributes & 0x20)) {
                    anim = 0xD6;
                    speed = 1.15f;
                    if (gMultiplayer != 0) {
                        anim = 0x118;
                        speed = 1.0f;
                    }
                    if (gLevel == LEVEL_WMP_BEACH_WAR) {
                        anim = 0x28D;
                    }
                    actor->counter5 = 0xFF;
                    actor->disable_run = 0xFF;
                }
            } else if (((actor->extension->availableAction == 0 &&
                       ((PlayerActionState *)actor->extension)->fallbackAction == 0) ||
                        actor->extension->transport == 2) &&
                       gLevel != LEVEL_WMP_MAIN_WAR && gLevel != LEVEL_WMP_BEACH && gLevel != LEVEL_WMP_BEACH_WAR &&
                       gLevel != LEVEL_WMP_TUNNELS) {
                anim = 0x33;
                if (((PlayerActionState *)actor->extension)->drunkenness != 0) {
                    actor->counter5 = 0xFF;
                    actor->disable_run = 0xFF;
                    speed = 1.6f;
                } else {
                    actor->counter5 = 0xFF;
                    if (gMultiplayer == 0) {
                        anim = 0x1DC;
                    } else if (gCheatFlags & 0x400) {
                        anim = 0x355;
                    } else if (gCheatFlags & 0x800) {
                        anim = 0x1DC;
                    } else {
                        anim = 0x354;
                    }
                    speed = 1.35f;
                    if (actor->extension->computerControlled == 0 && actor->extension->transport == 0) {
                        actor->disable_run = 0xFF;
                        actor->y_velocity = -4.0f;
                        // RULE-EXCEPTION: int 1 for f32 speed, reference re-materialises 1.0f at +0x684 (lui at,0x3f80; mtc1 at,$f16)
                        speed = 1;
                        anim = 0x46;
                        actor->moveAngle = actor->extension->wantedHeading;
                    }
                    actor->counter2 = 1;
                    blend = 0.0f;
                }
            }
        }
    }
    if (anim != 0 && anim != 0x3E7 && special == 0) {
        actor_play_animation(actor, anim & 0xFFFF, speed, blend, 0.0f, 0.0f, 0);
    }
}

void actor_copy_animation_time(u32 sourceIndex, u32 destinationIndex) {
    AnimationPlayback *destination = gActors[destinationIndex].animation;
    AnimationPlayback *source = gActors[sourceIndex].animation;

    if ((destination != 0) && (source != 0)) {
        f32 limit = destination->duration;

        destination->animationTime = source->animationTime;
        if (limit <= destination->animationTime) {
            destination->animationTime = limit - 1.0f;
        }
    }
}
void actor_copy_animation_time(u32, u32);

void player_play_parent_animation(Actor *player) {
    Actor *parent;
    s32 animation;
    ActorExtension *extension;

    parent = &gActors[player->parentIndexPlusOne] - 1;
    animation = 0xF;

    if (parent->id == 0xC) {
        animation = 0x5A;
        if (parent->animationId.uh == 0xC) {
            animation = 0x5B;
        } else if (parent->animationId.uh == 0xD) {
            animation = 0x5C;
        }
    } else if (parent->id == 0x53) {
        animation = 0x8C;
        if (parent->animationId.uh == 0xB) {
            animation = 0xA2;
        } else if (parent->animationId.uh == 0xD) {
            animation = 0xA3;
        }
    } else if (parent->id == 0x21) {
        animation = 0x169;
    } else if (parent->id == 0x8A) {
        s32 active;

        extension = player->extension;
        if (extension != NULL && extension->unk_1B2 != 0) {
            active = 1;
        } else {
            active = 0;
        }
        if (parent->scriptKey == 4) {
            if (active != 0) {
                animation = 0x350;
            } else {
                animation = 0x1A4;
            }
        } else {
            if (active != 0) {
                animation = 0x34F;
            } else {
                animation = 0x1A1;
            }
        }
    }
    actor_play_animation(player, animation & 0xFFFF, 1.0f, 6.0f,
                   0.0f, 0.0f, 0);
    actor_copy_animation_time(player->parentIndexPlusOne - 1, gDebugActorIndex);
}
s32 player_try_play_idle(void);
s32 player_tunnel_walk_animation(void);
void actor_event_play_channel2_to_1800(void);

s32 player_play_special_movement_animation(Actor *actor, f32 playbackSpeed, f32 testSpeed, s32 requestedAnimation,
                                           f32 inputSpeed) {
    s32 anim;
    f32 blend;
    f32 speed;
    ActorExtension *inner;

    anim = 0;
    blend = 4.0f;
    inner = actor->extension;
    speed = 1.0f;
    if (inner->bitten > 0) {
        anim = 0x4C;
        speed = playbackSpeed / 24.0f;
    } else if (inner->transport == 2) {
        anim = 5;
        if (inner->unk_50 > 0) {
            anim = 0x54;
        }
        blend = 2.0f;
    } else if (actor->carriedActor >= 100) {
        if (actor->xz_velocity < 1.0f) {
            speed = 1.0f;
            anim = player_try_play_idle();
        } else {
            switch (gCarriedActorModelIds[gActorCurrent->carriedActor * 0x32C]) {
            case 0x8C:
                actor->speedPercent = 0x5A;
                anim = 0x1A6;
                speed = playbackSpeed / 6.0f + 0.4f;
                if (actor->xz_velocity > 14.0f) {
                    anim = 0x1A7;
                    speed = playbackSpeed / 26.0f + 0.5f;
                }
                break;
            case 0x57:
                actor->speedPercent = 0x5A;
                anim = 0x116;
                speed = playbackSpeed / 6.0f + 0.4f;
                if (actor->xz_velocity > 14.0f) {
                    anim = 0x117;
                    speed = playbackSpeed / 26.0f + 0.5f;
                }
                break;
            case 0xA8:
            case 0xA9:
                if (actor->xz_velocity > 14.0f) {
                    anim = 0x1B1;
                    speed = playbackSpeed / 22.0f + 0.4f;
                } else {
                    anim = 0x1B0;
                    speed = playbackSpeed * 0.0625f + 0.6f;
                }
                break;
            case 0x13:
                anim = 0x14C;
                speed = playbackSpeed / 6.0f;
                break;
            case 0x89:
                anim = 0x1FB;
                speed = playbackSpeed / 6.0f;
                break;
            default:
                if (actor->xz_velocity > 14.0f) {
                    anim = 0x2E4;
                    speed = playbackSpeed * 0.0625f + 0.5f;
                } else {
                    anim = 0xD7;
                    speed = playbackSpeed / 6.0f + 0.4f;
                }
                break;
            }
        }
    } else if (requestedAnimation != 0 && inner->currentAction == 0) {
        anim = requestedAnimation;
        speed = playbackSpeed / 15.0f + 0.6f;
    } else if (2.6f < actor->stickSpeed && (inner->walkAttributes & 1)) {
        actor->speedPercent = 0x28;
        blend = 5.0f;
        speed = actor->stickSpeed / 15.0f + 0.5f;
        anim = player_tunnel_walk_animation();
    } else if (inner->currentAction == 0x16) {
        if (actor->stickSpeed >= 1.0f) {
            anim = inner->unk_1B2 != 0 ? 0x2C6 : 0xE8;
            actor->speedPercent = 0x1E;
            speed = playbackSpeed * 0.0625f + 0.6f;
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 9) {
        if (actor->stickSpeed >= 1.0f) {
            if (gMultiplayer == 0) {
                actor->speedPercent = 0x37;
            }
            anim = 0x7E;
            if (gMultiplayer == 0) {
                speed = playbackSpeed * 0.0625f + 0.6f;
            } else if (actor->stickSpeed >= 20.0f) {
                anim = 0x22C;
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x38) {
        if (actor->stickSpeed >= 1.0f) {
            anim = 0x1E1;
            if (actor->stickSpeed >= 20.0f) {
                anim = 0x1E2;
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x39) {
        if (actor->animationId.uh != 0x1EB) {
            if (actor->stickSpeed >= 1.0f) {
                anim = 0x1EC;
                if (actor->stickSpeed >= 20.0f) {
                    anim = 0x1ED;
                    speed = playbackSpeed / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = player_try_play_idle();
            }
        } else {
            anim = 999;
        }
    } else if (inner->currentAction == 0x37) {
        if (actor->animationId.uh != 0x1F4) {
            if (actor->stickSpeed >= 1.0f) {
                anim = 0x1F5;
                if (actor->stickSpeed >= 20.0f) {
                    anim = 0x1F6;
                    speed = playbackSpeed / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = player_try_play_idle();
            }
        } else {
            anim = 999;
        }
    } else if (inner->currentAction == 0x3B) {
        if (actor->animationId.uh != 0x222 && actor->animationId.uh != 0x236) {
            if (actor->stickSpeed >= 1.0f || inner->doorWalkTimer > 0) {
                anim = 0x223;
                actor->speedPercent = 0x37;
                if (actor->stickSpeed >= 20.0f) {
                    anim = 0x224;
                    speed = playbackSpeed / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = player_try_play_idle();
            }
        } else {
            anim = 999;
        }
    } else if (inner->currentAction == 0x12 || inner->currentAction == 0x18 || inner->currentAction == 0x41) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x50;
            anim = 0xEC;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 20.0f) {
                anim = 0xF8;
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x24) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x50;
            anim = 0x158;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 20.0f) {
                anim = 0x159;
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x22) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x50;
            anim = 0x15B;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 20.0f) {
                anim = 0x15C;
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x21) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x6E;
            anim = 0x123;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 15.0f) {
                anim = 0x124;
                speed = playbackSpeed / 27.0f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x26) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x50;
            anim = 0x178;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 20.0f) {
                anim = 0x179;
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x3A) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x50;
            anim = 0x1FB;
            speed = playbackSpeed * 0.0625f + 0.6f;
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x25) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x50;
            anim = 0xD7;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 20.0f) {
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x2D || inner->currentAction == 0x2E) {
        if (actor->stickSpeed >= 1.0f) {
            anim = 0x1B0;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 20.0f) {
                anim = 0x1B1;
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x23) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x50;
            anim = 0x161;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 20.0f) {
                anim = 0x162;
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x15) {
        if (actor->stickSpeed >= 1.0f) {
            actor->speedPercent = 0x50;
            anim = 0xED;
            speed = playbackSpeed * 0.0625f + 0.6f;
            if (actor->stickSpeed >= 20.0f) {
                speed = playbackSpeed / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->currentAction == 0x19 || inner->currentAction == 0x40) {
        if (actor->xz_velocity >= 1.0f) {
            anim = 0x112;
            blend = 8.0f;
            speed = playbackSpeed * 0.125f + 0.3f;
            if (actor->xz_velocity >= 18.0f) {
                anim = 0x111;
                speed = playbackSpeed / 20.0f + 0.3f;
            }
        } else {
            speed = 1.0f;
            anim = player_try_play_idle();
        }
    } else if (inner->injured != 0 && testSpeed > 1.0f) {
        anim = 0x6D;
        speed = playbackSpeed / 6.5f + 0.3f;
        actor->speedPercent = 0x28;
        blend = 8.0f;
    } else if (inner->drunkenness > 0) {
        if (testSpeed < 1.0f) {
            speed = 1.0f;
            anim = player_try_play_idle();
        } else {
            anim = inner->drunkWalk;
            speed = playbackSpeed / 6.0f + 0.3f;
            blend = 16.0f;
        }
    } else if (inner->environmentSuit != 0) {
        blend = 5.0f;
        if (gActorPad->button & 0x2000) {
            if (actor->animationId.uh != 0x283) {
                actor->xz_velocity *= 0.2f;
                gActorEventParameter = 0xFF010604;
                actor_event_play_channel2_to_1800();
                speed = 1.0f;
            }
            anim = 0x283;
            actor->disable_run = 3;
            actor->disable_jump = 3;
        } else {
            if (actor->animationId.uh == 0x283) {
                gActorEventParameter = 0xFF010604;
                actor_event_play_channel2_to_1800();
            }
            if (actor->stickSpeed >= 1.0f && actor->disable_run == 0) {
                actor->speedPercent = 0x2D;
                speed = actor->xz_velocity / 9.0f;
                anim = 0x4E;
            } else {
                speed = 1.0f;
                anim = player_try_play_idle();
            }
        }
    } else if ((inner->walkAttributes & 2) && actor->stickSpeed >= 1.0f) {
        inner->turn = 0x1C;
        actor->speedPercent = 0xF;
        speed = inputSpeed / 5.0f + 0.3f;
        blend = 8.0f;
        anim = 0x64;
        if (random_u32() % 1000 >= 988) {
            anim = (random_u32() & 1) + 0x65;
            speed = 0.65f;
            actor->disable_run = 0xFF;
            actor->counter5 = 0xFF;
        }
    }
    if (anim != 0 && anim != 999) {
        actor_play_animation(actor, anim & 0xFFFF, speed, blend, 0.0f, 0.0f, 0);
    }
    return anim;
}

s32 sound_pick_variant(s32, s32);
void sound_play_at_actor_delayed(u16, void *, s32, s32, s32, s32);
s32 sound_actor_is_playing(void *);
s32 sound_stop_actor_channel2(void *);
ActorAttachment *actor_find_attachment(Actor *, s32, s32);
f32 math_angle_difference(f32, f32);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
void actor_play_animation(void *, s32, f32, f32, f32, f32, s32);
void actor_play_sound(s32, void *);

void actor_event_play_channel2_to_1800(void);
void actor_event_run_callback(void);
void actor_event_spawn_projectile(void);
s32 actor_find_script_command(s32, s32);
void action_dialogue_open(s32);
void action_dialogue_close(void);
s32 action_dialogue_is_closed(void);
s32 actor_add_attachment_set(void *, s32, f32, s32);
Actor *actor_find_by_id(u8);
void aimed_stream_create(void *);
void *liquid_stream_create(u8);
void actor_start_effect_fuse(void *);
void gun_smoke_stop(void *);
void gun_smoke_create(void *, u8, s16, u8, s32);
void gun_smoke_create_both_hands(void *);
void sound_stop_dynamic(void *, void *, s32);
s32 sound_find_dynamic(void *, s32, s32);
void sound_play_at_actor_overlap(u16, void *, s32, s32, s32);
void sound_play_at_actor_overlap_delayed(u16, void *, s32, s32, s32, s32);
s32 sound_stop_actor(void *);
void actor_set_timed_expression(Actor *, u8, u8, u16, s32);
void actor_set_default_expression(Actor *, s32);
void actor_gunfire_create(void *, void *, u8, u8);
s32 func_151F2CDC(void);
s32 sound_callback_play_delayed_runtime(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);
s32 sound_callback_follow_actor_animation_runtime(void *, s32, s32 *, u8 *, s32, s32 *, u16 *);
s32 sound_callback_action_57_voice(s32, s32, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 player_dispatch_context_action(Actor *actor, s32 held, s32 pressed, f32 delay, s32 reset, s32 desired, s32 flag,
                  s32 expired, s32 special) {
    s32 anim;
    f32 speed;
    f32 blend;
    f32 frame;
    s32 clearAction;
    s32 notify;
    u8 handled;
    s32 sound;

    clearAction = 1;
    notify = 0;
    handled = 0;
    sound = 0;
    speed = 1.0f;
    blend = 4.0f;
    frame = 0.0f;
    anim = 0;
    if (actor->extension->actionStage == 3 || actor->stunned != 0 || reset != 0) {
        pressed &= ~0x4000;
        gActorPadPressed &= ~0x4000;
        if (reset != 0) {
            if (actor->stunned == 0) {
                actor->events = 0;
            }
            pressed &= ~0x2000;
            gActorPadPressed &= ~0x2000;
        }
    }
    if (actor->y_velocity > 0.0f) {
        delay += 50.0f;
    }
    switch (desired) {
    case 2:
    case 10:
    case 19:
    case 52: {
        u32 index;

        handled = 1;
        if (desired == 2) {
            index = 0;
        } else if (desired == 19) {
            index = 1;
        } else if (desired == 10) {
            index = 2;
        } else {
            index = 3;
        }
        if (flag != 0) {
            switch (desired) {
            case 52:
                actor_remove_attachment_set(actor, 0x3D);
                actor->extension->actionStage = 0;
                break;
            case 10:
                actor_remove_attachment_set(actor, 0x28);
                actor_remove_attachment_set(actor, 0x29);
                actor->extension->actionStage = 0;
                break;
            }
        }
        if (desired == actor->extension->currentAction) {
            actor->xz_velocity = 0.0f;
        }
        if (actor->in_water != 0 && (desired == actor->extension->currentAction || actor->extension->actionStage != 0)) {
            actor->extension->currentAction = 0;
            actor->disable_run = 0;
            actor->counter5 = 0;
            if (desired == 10) {
                actor_remove_attachment_set(actor, 0x28);
                actor_remove_attachment_set(actor, 0x29);
                actor->extension->actionStage = 0;
            }
        } else if ((delay <= 0.0f && (pressed & 0x4000)) || reset != 0) {
            if (actor->extension->currentAction || reset != 0) {
                if (((PlayerActionState *)actor->extension)->contextExcludeTime == 0 || reset != 0) {
                    actor->disable_run = 0xFF;
                    actor->disable_jump = 0xFF;
                    actor->counter5 = 0xFF;
                    anim = gHeldItemActionAnimations[index][3];
                    actor->extension->actionStage = 3;
                    ((PlayerActionState *)actor->extension)->contextExcludeTime = 90;
                    notify = 1;
                }
            } else if (((PlayerActionState *)actor->extension)->contextExcludeTime == 0) {
                if (actor->camera->aiming != 1 &&
                    actor->camera->aiming != 3) {
                    ((PlayerActionState *)actor->extension)->heldItemCycles = 0;
                    actor->extension->actionStage = 1;
                    anim = gHeldItemActionAnimations[index][0];
                    actor->counter5 = 0xFF;
                    actor->disable_run = 0xFF;
                    ((PlayerActionState *)actor->extension)->contextExcludeTime = 90;
                }
            }
            pressed &= ~0x4000;
        }
        if (actor->extension->currentAction != 0 && (pressed & 0x2000) && anim == 0 &&
            actor->animationId.uh == gHeldItemActionAnimations[index][1]) {
            anim = gHeldItemActionAnimations[index][2];
            ((PlayerActionState *)actor->extension)->heldItemCycles++;
        }
        if ((actor->animationId.uh == gHeldItemActionAnimations[index][1] ||
             actor->animationId.uh == gHeldItemActionAnimations[index][0] ||
             actor->animationId.uh == gHeldItemActionAnimations[index][2] || anim != 0) &&
            anim != gHeldItemActionAnimations[index][3]) {
            actor->extension->currentAction = desired;
            gActorPad->button &= ~0x2000;
            notify = 1;
        } else {
            actor->extension->currentAction = 0;
        }
        if (gCutsceneActionRestoreTicks != 0) {
            if (actor->extension->actionStage == 1 || actor->extension->actionStage == 2) {
                anim = gHeldItemActionAnimations[index][1];
                actor->counter5 = 0xFF;
                actor->extension->currentAction = desired;
                actor->extension->actionStage = 2;
                switch (desired) {
                case 10:
                    actor_add_attachment_set(actor, 0x28, 1.0f, 0);
                    actor_add_attachment_set(actor, 0x29, 1.0f, 0);
                    break;
                case 2:
                case 19:
                    actor_add_attachment_set(actor, 8, 1.0f, 0);
                    break;
                }
            } else {
                actor->extension->actionStage = 0;
                actor->extension->currentAction = 0;
                switch (desired) {
                case 52:
                    actor_remove_attachment_set(actor, 0x3D);
                    break;
                case 10:
                    actor_remove_attachment_set(actor, 0x28);
                    actor_remove_attachment_set(actor, 0x29);
                    break;
                case 2:
                case 19:
                    actor_remove_attachment_set(actor, 8);
                    break;
                }
            }
        }
    }
        break;
    case 0x14:
    case 0x3F: {
        s32 startAnim;
        s32 stopAnim;
        s32 fireAnim;
        s32 slowAnim;
        s32 fastAnim;
        s32 object;

        if (desired == 0x14) {
            startAnim = 0x102;
            stopAnim = 0x103;
            object = 0x28;
            fireAnim = 0x12B;
            slowAnim = 0xF7;
            fastAnim = 0xC3;
        } else {
            startAnim = 0x2CA;
            stopAnim = 0x2CB;
            object = 0x2F;
            fireAnim = 0x2CE;
            slowAnim = 0x2CC;
            fastAnim = 0x2CD;
        }
        anim = 999;
        if (expired != 0 && actor->extension->currentAction != 0) {
            actor_add_attachment_set(actor, object, 1.0f, 0);
        }
        if ((pressed & 0x4000) && delay <= 0.0f) {
            if (actor->extension->currentAction != 0) {
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                actor->disable_jump = 0xFF;
                actor->extension->actionStage = 3;
                speed = 2.0f;
                anim = stopAnim;
                actor->extension->currentAction = 0;
            } else {
                actor->disable_run = 0x10;
                actor->counter5 = 0x10;
                actor->disable_jump = 0x10;
                speed = 2.0f;
                actor->extension->actionStage = 1;
                anim = startAnim;
                actor->extension->currentAction = desired;
            }
        }
        if (anim != 999) {
            speed = 2.0f;
        } else if (reset != 0 && actor->parentIndexPlusOne != 0) {
            actor_remove_attachment_set(actor, object);
            actor->extension->actionStage = 0;
        } else if (desired == actor->extension->currentAction) {
            actor->speedPercent = 0x4B;
            if (flag != 0) {
                clearAction = 0;
            } else if (actor->extension->firstPersonView != 0) {
                actor->disable_jump = 10;
                actor->disable_run = 0;
                if ((pressed & 0x2000) && ((PlayerActionState *)actor->extension)->contextExcludeTime == 0) {
                    actor->counter5 = 0xF;
                    ((PlayerActionState *)actor->extension)->shotRequests |= 3;
                    gActorShotRequestsPending = 1;
                    anim = fireAnim;
                    frame = 6.0f;
                    ((PlayerActionState *)actor->extension)->contextExcludeTime = 40;
                }
            } else if ((pressed & 0x2000) && delay <= 0.0f && actor->disable_run == 0 &&
                       ((PlayerActionState *)actor->extension)->contextExcludeTime == 0) {
                ((PlayerActionState *)actor->extension)->contextExcludeTime = 40;
                if (actor->xz_velocity > 2.0f) {
                    anim = fastAnim;
                } else {
                    anim = slowAnim;
                }
                actor->disable_run = 0xF;
                actor->counter5 = 0xF;
                actor->disable_jump = 0xF;
            }
        }
    }
        break;
    case 3:
        handled = 1;
        if (reset != 0 || flag != 0) {
            if (gLevel != LEVEL_W2_BOILERROOM) {
                actor->extension->currentAction = 0;
                ((PlayerActionState *)actor->extension)->unk_D = 0;
                actor->counter5 = 0;
            }
            if (flag != 0) {
                clearAction = 0;
            }
        } else if (actor->extension->hangover == 0) {
            if (((PlayerActionState *)actor->extension)->drunkenness != 0) {
                ((PlayerActionState *)actor->extension)->drunkenness -= gFrameSteps;
                if (((PlayerActionState *)actor->extension)->drunkenness < 100) {
                    ((PlayerActionState *)actor->extension)->drunkWalk = 0xAD;
                    actor->extension->hangover = 200;
                    actor_set_default_expression(actor, 0x2A);
                    speed = 1.3f;
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    anim = 0x2D;
                    actor->extension->currentAction = 0;
                }
            }
            if (actor->extension->hangover == 0) {
                if (delay <= 0.0f && (pressed & 0x4000)) {
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    if (actor->extension->currentAction != 0) {
                        anim = 0x2D;
                        speed = 1.3f;
                        actor->extension->currentAction = 0;
                    } else {
                        actor->extension->currentAction = 3;
                        anim = 0x2E;
                        ((PlayerActionState *)actor->extension)->unk_D = 0;
                        speed = 1.6f;
                    }
                } else if (actor->extension->currentAction == 3 && actor->disable_run != 0xFF) {
                    actor->extension->currentAction = 3;
                    anim = 0x2C;
                    if (gMultiplayer != 0) {
                        actor->disable_jump = 10;
                    }
                    gActorAimYawTarget = gActorPad->stick_x * 150;
                    if (actor->extension->computerControlled != 0) {
                        actor->extension->aimYawOffset = 0;
                    } else if (gActorAimYawTarget < -0x1F40 && actor->extension->aimYawOffset < -0x1B58) {
                        actor->moveAngle = actor->facingAngle = actor->moveAngle + gActorTimeStepPercent * 7;
                        anim = 0xE0;
                        speed = 3.0f;
                    } else if (gActorAimYawTarget > 0x1F40 && actor->extension->aimYawOffset > 0x1B58) {
                        actor->moveAngle = actor->facingAngle = actor->moveAngle - gActorTimeStepPercent * 7;
                        anim = 0xE0;
                        speed = 3.0f;
                    }
                    gActorAimYawDivisor = 10.0f;
                    blend = 8.0f;
                    actor->disable_run = 0x10;
                    actor->counter5 = 0x10;
                    if (((PlayerActionState *)actor->extension)->unk_D == 0) {
                        ((PlayerActionState *)actor->extension)->unk_D = 1;
                        aimed_stream_create(actor);
                    }
                }
            }
        }
        break;
    case 1:
    case 0x35:
        if ((pressed & 0x4000) && (delay <= 0.0f || desired == 0x35) && gFirstActorExtension->transport != 1 &&
            actor->carriedActor < 100 && actor->unkA9 == 0) {
            actor->counter3 = 1;
            actor->unkA9 = 2;
            actor->disable_run = 0x78;
            actor->gravity = 6.0f;
            actor->fallStartY = -100000.0f;
            anim = 0x4A;
            actor->xz_velocity *= 0.5f;
            speed = 1.8f;
            actor->y_velocity = 80.0f;
            actor->extension->jumpStage = 0;
        }
        break;
    case 4:
        if (pressed & 0x4000) {
            actor->extension->currentAction = desired;
            return 0;
        }
        actor->extension->currentAction = 0;
        return 0;
    case 0x42:
        if (!(gKnownActionsLastByte & 4)) {
            if (pressed & 0x4000) {
                actor->extension->currentAction = desired;
                return 0;
            }
            actor->extension->currentAction = 0;
        }
        return 0;
    case 5:
        if ((pressed & 0x4000) && delay <= 0.0f) {
            if (actor->animationId.uh == 0x2F) {
                anim = 999;
            } else {
                actor->extension->pullTicks = 0x12;
                anim = 0x2F;
                if (gLevel == LEVEL_W1_ROCK_SOLID) {
                    ((PlayerActionState *)actor->extension)->pullX = gZones[12].x;
                    ((PlayerActionState *)actor->extension)->pullZ = gZones[12].z;
                    liquid_stream_create(5);
                } else {
                    ((PlayerActionState *)actor->extension)->pullX = gZones[2].x;
                    ((PlayerActionState *)actor->extension)->pullZ = gZones[2].z;
                    liquid_stream_create(0);
                }
                actor->moveAngle = 0xC000;
                speed = 1.05f;
                blend = 6.0f;
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                sound = 0x143;
            }
        }
        break;
    case 6:
        if (actor->extension->currentAction == 0) {
            if ((pressed & 0x4000) && delay <= 0.0f &&
                 ((PlayerActionState *)actor->extension)->contextExcludeTime == 0) {
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                anim = 0x44;
                actor->extension->currentAction = 6;
            }
        } else if (actor->animationId.uh != 0x44) {
            actor->disable_run = 0;
            actor->counter5 = 0;
            actor->extension->currentAction = 0;
        } else {
            anim = 999;
        }
        break;
    case 0x36: {
        ActorAttachment *current;

        if ((pressed & 0x4000) && delay <= 0.0f) {
            current = actor_find_attachment(actor, 0x3C, 0);
            if (current != NULL && current->unk_38 < 300) {
                anim = 0x240;
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->counter5 = 0xFF;
            }
        }
    }
        break;
    case 7:
        if (actor->extension->currentAction == 0) {
            if ((pressed & 0x4000) && delay <= 0.0f &&
                 ((PlayerActionState *)actor->extension)->contextExcludeTime == 0) {
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                anim = 0x45;
                actor->extension->currentAction = 7;
            }
        } else if (actor->animationId.uh != 0x45) {
            actor->disable_run = 0;
            actor->counter5 = 0;
            actor->extension->currentAction = 0;
        } else {
            anim = 999;
        }
        break;
    case 8: {
        Actor *other;

        other = &gActors[actor->parentIndexPlusOne] - 1;
        actor->disable_jump = 0x14;
        if (pressed & 0xC000) {
            if (other->animationId.uh == 0 || other->sightDelay != 0 || other->animationId.uh == 0xC || other->animationId.uh == 0xD) {
                u8 mode;

                mode = 0x10;
                gActorCurrent = other;
                if (pressed & 0x4000) {
                    mode = 0xE;
                } else {
                    other->animationId.uh = 0;
                }
                other->scriptCommand = (ActorScriptCommand *)actor_find_script_command(1, mode);
                other->scriptTimer = 0;
                gActorCurrent = actor;
                other->sightDelay = 0;
            }
            anim = 999;
        }
    }
        break;
    case 0x27:
        if (desired != actor->extension->currentAction) {
            actor->extension->currentAction = 0x27;
            actor->representationOverride = 6;
            ((PlayerActionState *)actor->extension)->environmentSuit = 1;
        }
        break;
    case 9: {
        s16 delta;

        if (gCutsceneActionRestoreTicks != 0) {
            if (actor->extension->actionStage == 1 || actor->extension->actionStage == 2) {
                player_equip_action_9(actor);
            } else {
                player_unequip_action_9(actor);
            }
        }
        if (desired == actor->extension->currentAction) {
            delta = gActorPad->stick_x * -100 - actor->extension->unk80;
            if (delta > 600) {
                delta = 600;
            }
            if (delta < -600) {
                delta = -600;
            }
            actor->extension->unk80 += delta;
            delta = gActorPad->stick_y * 32 - actor->extension->unk82 + 0x240;
            if (delta > 300) {
                delta = 300;
            }
            if (delta < -300) {
                delta = -300;
            }
            actor->extension->unk82 += delta;
            if ((reset != 0 && (actor->parentIndexPlusOne != 0 || actor->stunned != 0 || actor->heightAboveGround != 0.0f)) ||
                actor->in_water != 0) {
                player_unequip_action_9(actor);
            } else if (reset != 0) {
                speed = 1.4f;
                pressed |= 0x4000;
                anim = player_try_action_transition(actor, 0x7D, 1, 0, pressed);
                if (anim == 999) {
                    player_unequip_action_9(actor);
                }
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->disable_jump = 10;
                if (actor->extension->matrix_physics != 0) {
                    if ((held & 0x2000) && actor->timeScale < 0.6f) {
                        u16 previous;

                        previous = ((PlayerActionState *)actor->extension)->unk_7E;

                        ((PlayerActionState *)actor->extension)->unk_7E += (gActorTimeStepPercent * 4) / 3;
                        if ((previous ^ ((PlayerActionState *)actor->extension)->unk_7E) & 0x100) {
                            gActorEventParameter = 0x13;
                            if (((PlayerActionState *)actor->extension)->unk_7E & 0x200) {
                                gActorEventParameter = 0x14;
                            }
                            actor_event_run_callback();
                            gActorEventParameter = 0xFF0306E0;
                            actor_event_play_channel2_to_1800();
                            sound_play_at_actor_overlap((random_u32() & 1) + 0x2F5, actor, 0x7D00, 500, 1000);
                            if (!(random_u32() & 7)) {
                                sound_play_at_actor_overlap_delayed(0x5CD, actor, 0x5DC0, 500, 1000, 60);
                            }
                        }
                    } else {
                        u8 next = (((PlayerActionState *)actor->extension)->unk_7E * 2) | 1;

                        ((PlayerActionState *)actor->extension)->unk_7E = (((PlayerActionState *)actor->extension)->unk_7E & 0xFF00) | next;
                    }
                } else {
                    player_update_held_aim_yaw(actor, held, 0x2010);
                    if (actor->animationId.uh != 0x11A && actor->animationId.uh != 0x7B) {
                        u8 smoke;

                        smoke = 0;
                        if (!(held & 0x2000) && (((PlayerActionState *)actor->extension)->previousButtons & 0x2000)) {
                            smoke = 1;
                        }
                        if (actor->extension->gunBeforeReload == 0 || (pressed & 0x8000)) {
                            anim = 0x11A;
                            if (!(pressed & 0x8000)) {
                                smoke = 1;
                            }
                            actor->extension->gunBeforeReload = 60;
                            actor->disable_run = 0xFF;
                            actor->counter5 = 0xFF;
                        } else if ((held & 0x2000) && actor->disable_run == 0) {
                            if (actor->xz_velocity != 0.0f) {
                                if (actor->stickSpeed >= 20.0f) {
                                    anim = 0x238;
                                    speed = actor->xz_velocity / 22.0f + 0.4f;
                                } else {
                                    anim = 0x20D;
                                }
                                if (!(held & 0x10)) {
                                    actor->extension->aimYawOffset = 0;
                                    ((PlayerActionState *)actor->extension)->turn = 3;
                                } else {
                                    ((PlayerActionState *)actor->extension)->turn = 0;
                                }
                                if (gMultiplayer == 0) {
                                    actor->speedPercent = 0x37;
                                }
                            } else {
                                anim = 0x7C;
                            }
                            actor->counter5 = 8;
                            if (actor->animationId.uh != 0x7C && actor->animationId.uh != 0x20D && actor->animationId.uh != 0x238) {
                                gun_smoke_stop(actor);
                                sound_start_dynamic(0x2CF, actor->x_position, actor->y_position, actor->z_position,
                                    0x7FFF, 1000, 500, sound_callback_follow_actor_animation_runtime,
                                              (s32)actor, (s32)gAction9SoundAnimations, 0, 0);
                                if ((actor->id == 0x3B || actor->id == 0x80) && !(random_u32() & 3)) {
                                    s32 voice;

                                    if (actor->id == 0x3B) {
                                        voice = sound_pick_variant(0x543, 4);
                                    } else {
                                        voice = sound_pick_variant(0x57C, 6);
                                    }
                                    sound_start_dynamic(voice, actor->x_position, actor->y_position,
                                        actor->z_position, 0x7FFF, 1000, 500,
                                        sound_callback_follow_actor_animation_runtime, (s32)actor,
                                                  (s32)gAction9SoundAnimations, 0, 0);
                                }
                            }
                        } else if (actor->unk2EC != 0 && gLevel == LEVEL_W5_BANK) {
                            if ((pressed & 0x4000) && actor->unk2EC == 1 && actor->heightAboveGround == 0.0f) {
                                blend = 16.0f;
                                speed = 0.7f;
                                anim = 0x20F;
                                actor->moveAngle = 0;
                                if (actor->x_position > 0.0f) {
                                    actor->moveAngle = 0x8000;
                                    anim = 0x20E;
                                }
                                actor->xz_velocity = 0.0f;
                                actor->disable_run = 0xFF;
                                actor->counter5 = 0xFF;
                                actor->counter3 = 1;
                            }
                        } else {
                            speed = 1.4f;
                            anim = player_try_action_transition(actor, 0x7D, 1, 0, pressed);
                        }
                        if (smoke != 0) {
                            gun_smoke_create_both_hands(actor);
                        }
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = player_try_action_transition(actor, 0x7B, 1, desired, pressed);
            if (anim != 999) {
                actor->extension->gunBeforeReload = 60;
            }
        }
    }
        break;
    case 0x38:
        if (desired == actor->extension->currentAction) {
            if (reset != 0 && actor->parentIndexPlusOne != 0) {
                actor_remove_attachment_set(actor, 0x7B);
                actor->extension->actionStage = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->disable_jump = 10;
                player_update_held_aim_yaw(actor, held, 0x2010);
                if (actor->animationId.uh != 0x1DD) {
                    u8 smoke;

                    smoke = 0;
                    if (!(held & 0x2000) && (((PlayerActionState *)actor->extension)->previousButtons & 0x2000)) {
                        smoke = 1;
                    }
                    if (held & 0x2000) {
                        if (actor->xz_velocity != 0.0f) {
                            if (actor->stickSpeed >= 20.0f) {
                                anim = 0x254;
                                speed = actor->xz_velocity / 22.0f + 0.4f;
                            } else {
                                anim = 0x253;
                            }
                            if (!(held & 0x10)) {
                                ((PlayerActionState *)actor->extension)->turn = 3;
                                actor->extension->aimYawOffset = 0;
                            }
                        } else {
                            anim = 0x1E0;
                        }
                        blend = 0;
                        actor->counter5 = 8;
                        if (actor->animationId.uh != 0x1E0 && actor->animationId.uh != 0x253 && actor->animationId.uh != 0x254) {
                            gun_smoke_stop(actor);
                            sound_start_dynamic(0x2CF, actor->x_position, actor->y_position, actor->z_position,
                                0x7FFF, 1000, 500, sound_callback_follow_actor_animation_runtime,
                                          (s32)actor, (s32)gAction56SoundAnimations, 0, 0);
                            if ((actor->id == 0x3B || actor->id == 0x80) && !(random_u32() & 3)) {
                                s32 voice;

                                if (actor->id == 0x3B) {
                                    voice = sound_pick_variant(0x543, 4);
                                } else {
                                    voice = sound_pick_variant(0x57C, 6);
                                }
                                sound_start_dynamic(voice, actor->x_position, actor->y_position, actor->z_position,
                                    0x7FFF, 1000, 500, sound_callback_follow_actor_animation_runtime, (s32)actor,
                                              (s32)gAction56SoundAnimations, 0, 0);
                            }
                        }
                        ((PlayerActionState *)actor->extension)->unk_1A4 += gFrameTicks * 10;
                        if (((PlayerActionState *)actor->extension)->unk_1A2 >= 0xB0) {
                            ((PlayerActionState *)actor->extension)->unk_1A2 = 0xAF;
                        }
                        ((PlayerActionState *)actor->extension)->unk_1A2 += ((PlayerActionState *)actor->extension)->unk_1A4 * gFrameTicks;
                        if (((PlayerActionState *)actor->extension)->unk_1A2 > 0x1E00) {
                            ((PlayerActionState *)actor->extension)->unk_1A2 = 0x1E00;
                        }
                    } else {
                        speed = 1.4f;
                        anim = player_try_action_transition(actor, 0x1DE, 1, 0, pressed);
                        ((PlayerActionState *)actor->extension)->unk_1A2 = 0;
                        ((PlayerActionState *)actor->extension)->unk_1A4 = 0;
                    }
                    if (smoke != 0) {
                        gun_smoke_create(actor, 5, 0x78, 0xFF, 1);
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = player_try_action_transition(actor, 0x1DD, 1, desired, pressed);
        }
        break;
    case 0x39:
        if (desired == actor->extension->currentAction) {
            if (reset != 0 && actor->parentIndexPlusOne != 0) {
                actor_remove_attachment_set(actor, 0x82);
                actor->extension->actionStage = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->disable_jump = 10;
                player_update_held_aim_yaw(actor, held, 0x2010);
                if (actor->animationId.uh != 0x1EE) {
                    if (actor->animationId.uh == 0x21E) {
                        actor->disable_run = 0xFF;
                    }
                    if (actor->extension->gunBeforeReload == 0 || ((pressed & 0x8000) && actor->animationId.uh != 0x21E)) {
                        if (actor->heightAboveGround == 0.0f) {
                            actor->extension->gunBeforeReload = 30;
                            actor->disable_run = 0xFF;
                            actor->counter5 = 0xFF;
                            anim = 0x21E;
                        }
                    } else if ((pressed & 0x2000) && actor->animationId.uh != 0x1EE && actor->animationId.uh != 0x21E) {
                        s32 voice;

                        if (actor->xz_velocity == 0.0f) {
                            anim = 0x1EB;
                        } else {
                            anim = 999;
                            gActorEventParameter = 0x53;
                            actor_event_run_callback();
                        }
                        sound_stop_dynamic(sound_callback_action_57_voice, actor, actor->unique_id);
                        voice = (random_u32() & 1) + 0x2F3;
                        sound_start_dynamic(voice, actor->x_position, actor->y_position, actor->z_position, 0x7D00,
                                            1500, 500, sound_callback_action_57_voice, (s32)actor,
                                      actor->unique_id, 0, 0);
                        if (actor->camera != NULL) {
                            sound_play_at_actor_delayed((random_u32() % 3) + 0x2EB, actor, 0x7D00, 100, 120, 30);
                        }
                    } else {
                        speed = 1.4f;
                        anim = player_try_action_transition(actor, 0x1EF, 1, 0, pressed);
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = player_try_action_transition(actor, 0x1EE, 1, desired, pressed);
            if (anim != 999) {
                actor->extension->gunBeforeReload = 30;
            }
        }
        break;
    case 0x37:
        if (desired == actor->extension->currentAction) {
            if (reset != 0 && actor->parentIndexPlusOne != 0) {
                actor_remove_attachment_set(actor, 0x85);
                actor->extension->actionStage = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->disable_jump = 10;
                player_update_held_aim_yaw(actor, held, 0x2010);
                if ((pressed & 0x2000) && actor->animationId.uh != 0x1F7 && actor->extension->attackDelay == 0) {
                    if (random_u32() & 3) {
                        anim = 0x1F4;
                    } else {
                        anim = 0x235;
                    }
                    blend = 0;
                    actor->extension->attackDelay = 120;
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                } else if (pressed & 0x4000) {
                    speed = 1.4f;
                    anim = player_try_action_transition(actor, 0x1F8, 1, 0, pressed);
                }
            }
        } else {
            speed = 1.4f;
            anim = player_try_action_transition(actor, 0x1F7, 1, desired, pressed);
        }
        break;
    case 0xB:
        if (actor->animationId.uh == 0x68) {
            if (actor->animation->animationTime < 68.0f && actor->scriptTarget != 0) {
                gActorAimYawTarget = actor->facingAngle - player_target_heading(actor) - 0x2000;
            }
            anim = 999;
            gActorAimYawDivisor = 4.0f;
        } else if ((pressed & 0x4000) && delay <= 0.0f) {
            speed = 1.2f;
            anim = 0x68;
            blend = 6.0f;
            actor->disable_run = 0xFF;
            actor->counter5 = 0xFF;
        }
        break;
    case 0xC:
    case 0x16: {
        anim = 999;
        if (reset != 0 && desired == 0x16) {
            if (desired == actor->extension->currentAction) {
                s32 stop;

                stop = 1;
                if ((s32)actor->heightAboveGround == 0) {
                    pressed |= 0x4000;
                    anim = player_try_action_transition(actor, 0x78, 1, 0, pressed);
                    if (anim != 999) {
                        stop = 0;
                    }
                }
                if (stop != 0) {
                    actor_remove_attachment_set(actor, 0x24);
                    actor->extension->actionStage = 0;
                    actor->counter5 = 0;
                    actor->disable_run = 0;
                }
            }
        } else if (desired == actor->extension->currentAction) {
            actor->disable_jump = 10;
            if (reset != 0 && (actor->parentIndexPlusOne != 0 || (s32)actor->heightAboveGround != 0)) {
                actor_remove_attachment_set(actor, 0x24);
                actor->extension->actionStage = 0;
            } else if (flag != 0) {
                if (desired == 0x16 || (desired == 0xC && actor->heightAboveGround == 0.0f && actor->health != 0)) {
                    clearAction = 0;
                } else {
                    actor_remove_attachment_set(actor, 0x24);
                    actor->extension->actionStage = 0;
                }
            } else if ((pressed & 0x4000) || reset != 0) {
                pressed |= 0x4000;
                anim = player_try_action_transition(actor, 0x78, 1, 0, pressed);
                if (anim == 999 && reset != 0) {
                    actor_remove_attachment_set(actor, 0x24);
                    actor->extension->actionStage = 0;
                    actor->counter5 = 0;
                }
            } else if ((pressed & 0x2000) && actor->animationId.uh != 0x76 && actor->extension->attackDelay == 0) {
                if (((PlayerActionState *)actor->extension)->unk_1B2 != 0) {
                    anim = 0x2C7;
                } else if (desired == 0xC || gLevel == LEVEL_WMP_BEACH || gMultiplayer == 0) {
                    anim = 0x207;
                } else {
                    anim = 0x77;
                }
                blend = 0;
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                if (actor->extension->firstPersonView != 0 && actor->camera != NULL) {
                    camera_start_view_animation((struct CameraViewAnimationState *)actor->camera, 0);
                }
                actor->extension->attackDelay = 120;
            } else if (actor->extension->firstPersonView != 0 && actor->camera != NULL && actor->id == 0x80 &&
                       sound_actor_is_playing(actor) == 0 && !(random_u32() & 0x7F)) {
                actor_play_sound(sound_pick_variant(0x568, 4), actor);
            }
        } else {
            anim = player_try_action_transition(actor, 0x76, 1, desired, pressed);
        }
        if (desired == 0xC && (desired == actor->extension->currentAction || actor->extension->actionStage != 0)) {
            actor->xz_velocity = 0.0f;
            if ((s32)actor->heightAboveGround != 0) {
                actor_remove_attachment_set(actor, 0x24);
                actor->extension->actionStage = 0;
                actor->extension->currentAction = 0;
            }
        }
    }
        break;
    case 0x19:
    case 0x40: {
        s32 enterAnim;
        s32 holdAnim;

        if (desired == 0x19) {
            enterAnim = 0x10E;
            holdAnim = 0x110;
        } else {
            enterAnim = 0x2C2;
            holdAnim = 0x2C3;
        }
        if (flag != 0) {
            clearAction = 0;
        } else if (desired == actor->extension->currentAction) {
            if (actor->extension->actionStage == 2) {
                if (pressed & 0x2000) {
                    anim = player_pick_attack_animation(actor, 0x113, 0x113, 0x119);
                    actor->disable_run = 0xFF;
                } else {
                    anim = player_try_action_transition(actor, holdAnim, 1, 0, pressed);
                }
            }
        } else {
            anim = player_try_action_transition(actor, enterAnim, 1, desired, pressed);
        }
    }
        break;
    case 0xE:
        actor->disable_jump = 0x14;
        anim = 999;
        break;
    case 0xF:
        anim = 999;
        if (desired == actor->extension->currentAction && (flag != 0 || actor->parentIndexPlusOne != 0 || reset != 0)) {
            actor_remove_attachment_set(actor, 0x3A);
            actor->extension->actionStage = 0;
            actor->disable_run = 0;
            actor->counter5 = 0;
        } else if ((pressed & 0x4000) && delay <= 0.0f) {
            anim = 0xB4;
            if (desired == actor->extension->currentAction) {
                anim = 0xB6;
            }
            actor->disable_run = 0xFF;
            actor->counter5 = 0xFF;
            actor->extension->currentAction = desired;
        }
        if (desired == actor->extension->currentAction) {
            actor->disable_jump = 10;
            actor->xz_velocity = 0.0f;
        }
        break;
    case 0x10:
        speed = 1.4f;
        if (desired == actor->extension->currentAction) {
            gActorAimYawTarget = gActorPad->stick_x * 200;
            actor->disable_jump = 10;
            if ((held & 0x2000) && actor->animationId.uh != 0xBE) {
                anim = 0xC1;
                speed = 1.0f;
            } else {
                anim = player_try_action_transition(actor, 0xC0, 1, 0, pressed);
            }
        } else {
            anim = player_try_action_transition(actor, 0xBE, 1, desired, pressed);
        }
        break;
    case 0x15:
        if (desired == actor->extension->currentAction) {
            if (reset != 0 && actor->parentIndexPlusOne != 0) {
                actor_remove_attachment_set(actor, 0x4B);
                actor->extension->actionStage = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->disable_jump = 10;
                player_update_held_aim_yaw(actor, held, 0x2010);
                if ((held & 0x2000) && actor->animationId.uh != 0x168) {
                    if (actor->xz_velocity != 0.0f) {
                        actor->speedPercent = 0x50;
                        ((PlayerActionState *)actor->extension)->turn = 3;
                        actor->extension->aimYawOffset = 0;
                        anim = 0x22B;
                        speed = actor->xz_velocity * 0.0625f + 0.6f;
                        if (actor->stickSpeed >= 20.0f) {
                            speed = actor->xz_velocity / 22.0f + 0.4f;
                        }
                    } else {
                        anim = 0xE7;
                    }
                    actor->disable_run = 0;
                    actor->counter5 = 8;
                    if (actor->animationId.uh != 0xE7 && actor->animationId.uh != 0x22B) {
                        s32 anims[2];

                        anims[0] = 0xE7;
                        anims[1] = 0x22B;
                        actor->extension->attackCount++;
                        actor_dispatch_projectile_effect(actor, 9, anims);
                    }
                } else {
                    anim = player_try_action_transition(actor, 0xE4, 1, 0, pressed);
                }
            }
        } else {
            anim = player_try_action_transition(actor, 0x168, 1, desired, pressed);
        }
        break;
    case 0x18:
    case 0x41: {
        s32 enterAnim;
        s32 fireAnim;

        if (desired == 0x18) {
            enterAnim = 0xFB;
            fireAnim = 0xFC;
        } else {
            enterAnim = 0x2C8;
            fireAnim = 0x2C9;
        }
        if (desired == actor->extension->currentAction) {
            if (flag != 0) {
                clearAction = 0;
            } else if (actor->extension->firstPersonView != 0 && actor->extension->actionStage == 2) {
                actor->disable_jump = 10;
                actor->disable_run = 0;
                actor->counter5 = 10;
                if ((gActorPad->button & 0x2000) ||
                     (((PlayerActionState *)actor->extension)->previousButtons & 0x2000)) {
                    ((PlayerActionState *)actor->extension)->shotRequests |= 1;
                    gActorShotRequestsPending = 1;
                }
                if (enterAnim != actor->animationId.uh) {
                    if (!(gActorPad->button & 0x2000) &&
                         (((PlayerActionState *)actor->extension)->previousButtons & 0x2000) &&
                        actor->extension->attackDelay == 0) {
                        ((PlayerActionState *)actor->extension)->shotRequests |= 2;
                        gActorShotRequestsPending = 1;
                        blend = 0;
                        actor->disable_run = 0xFF;
                        actor->counter5 = 0xFF;
                        anim = 0x10C;
                        actor->extension->attackDelay = 60;
                    } else if (actor->animationId.uh != 0x10C) {
                        anim = 0x10A;
                    }
                }
            } else {
                actor->disable_jump = 0x14;
                if ((pressed & 0x2000) && enterAnim != actor->animationId.uh && actor->extension->attackDelay == 0) {
                    anim = fireAnim;
                    blend = 0;
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    actor->extension->attackDelay = 60;
                } else {
                    anim = player_try_action_transition(actor, 0xC6, 1, 0, pressed);
                }
            }
        } else {
            anim = player_try_action_transition(actor, enterAnim, 1, desired, pressed);
        }
    }
        break;
    case 0x11:
        if (pressed & 0x4000) {
            Actor *bomb = actor_find_by_id(7);

            bomb->unk2E4.w = 1;
        }
        break;
    case 0x25:
    case 0x2D:
    case 0x2E:
        actor->extension->currentAction = desired;
        actor->disable_jump = 0x14;
        break;
    case 0x28:
        if (reset != 0) {
            actor->extension->currentAction = 0;
        } else if (delay <= 0.0f && (pressed & 0x4000)) {
            if (desired != actor->extension->currentAction) {
                actor->extension->currentAction = desired;
            }
        }
        break;
    case 0x3C: {
        u16 before;
        u16 after;
        f32 spin;
        s16 diff;

        before = gActorCameraYaw - actor->facingAngle;
        anim = 999;
        actor->hitRuleSet = 0x2F;
        if (actor->carriedActor != 0) {
            s16 previous;

            previous = ((PlayerActionState *)actor->extension)->unk_18;
            actor->counter5 = 0xFF;
            actor->disable_run = 0xFF;
            if (((PlayerActionState *)actor->extension)->unk_18 >= 0) {
                ((PlayerActionState *)actor->extension)->unk_18 -= 20;
            } else {
                ((PlayerActionState *)actor->extension)->unk_18 += 20;
            }
            if ((previous ^ ((PlayerActionState *)actor->extension)->unk_18) & 0x8000) {
                ((PlayerActionState *)actor->extension)->unk_18 = 0;
            }
            if (actor->stickSpeed > 10.0f) {
                diff = actor->extension->wantedHeading - ((PlayerActionState *)actor->extension)->unk_7E;
                if (diff < 0x2000 && diff > -0x2000 && (diff > 0x100 || diff < -0x100)) {
                    if (diff & 0x8000) {
                        ((PlayerActionState *)actor->extension)->unk_18 -= 40;
                    } else {
                        ((PlayerActionState *)actor->extension)->unk_18 += 40;
                    }
                    if (((PlayerActionState *)actor->extension)->unk_18 > 0x1000) {
                        ((PlayerActionState *)actor->extension)->unk_18 = 0x1000;
                    }
                    if (((PlayerActionState *)actor->extension)->unk_18 < -0x1000) {
                        ((PlayerActionState *)actor->extension)->unk_18 = -0x1000;
                    }
                }
            }
            actor->moveAngle = actor->facingAngle = actor->facingAngle + (((PlayerActionState *)actor->extension)->unk_18 * gActorTimeStepPercent) / 100;
            if (((PlayerActionState *)actor->extension)->unk_18 > 0x200 ||
                 ((PlayerActionState *)actor->extension)->unk_18 < -0x200) {
                after = gActorCameraYaw - actor->facingAngle;
                if (((before < 0x1000 || before > 0xF000) && after >= 0x1000 && after < 0x7000 &&
                     ((PlayerActionState *)actor->extension)->unk_18 < 0) ||
                    (before > 0x7000 && after <= 0x7000 && ((PlayerActionState *)actor->extension)->unk_18 > 0)) {
                    gActorEventParameter = 0xFF0105B6;
                    actor_event_play_channel2_to_1800();
                }
            }
            ((PlayerActionState *)actor->extension)->unk_7E = actor->extension->wantedHeading;
            anim = 0x288;
            spin = fabsf(((PlayerActionState *)actor->extension)->unk_18);
            if (spin > 200.0f) {
                anim = 0x286;
            }
            if (spin > 2000.0f) {
                anim = 0x27E;
            }
            blend = 16.0f;
            if (gLevelStartKind != 0) {
                blend = 0;
            }
            if (pressed & 0x4000) {
                Actor *ball;

                ball = actor_find_by_id(6);
                ball->xz_velocity = 80.0f;
                if (spin > 2000.0f) {
                    ball->xz_velocity = (spin + 1000.0f) / 36.0f;
                } else {
                    ball->xz_velocity = (spin + 2000.0f) / 80.0f;
                }
                ball->stunned = 0;
                ball->carrierActor = 0;
                ball->scriptCommand = 0;
                ball->scriptKey = 2;
                actor->carriedActor = 0;
                actor->counter5 = 0;
                actor->disable_run = 10;
            }
        } else if ((pressed & 0x4000) && delay <= 0.0f && actor->disable_jump == 0) {
            if (actor->animationId.uh != 0x27D) {
                if (actor->disable_run == 0 || actor->animationId.uh < 0x27A || actor->animationId.uh >= 0x27E) {
                    anim = 0x27A;
                } else if (actor->unk103 != 0 || actor->hasHit != 0) {
                    anim = actor->animationId.uh + 1;
                }
                if (anim != 999) {
                    actor->hasHit = 0;
                    actor->counter5 = 0xFF;
                    actor->disable_run = 0xFF;
                }
            }
        }
    }
        break;
    case 0x21:
        if (reset != 0 && actor->parentIndexPlusOne != 0) {
            actor_remove_attachment_set(actor, 0x58);
            actor->extension->actionStage = 0;
        } else if (flag != 0) {
            clearAction = 0;
        } else if (delay <= 0.0f) {
            if (desired == actor->extension->currentAction) {
                if (actor->extension->actionStage == 2) {
                    if (pressed & 0x2000) {
                        anim = player_pick_attack_animation(actor, 0x129, 0x12A, 0x128);
                        speed = 1.3f;
                        actor->disable_run = 0xFF;
                    } else {
                        anim = player_try_action_transition(actor, 0x121, 1, 0, pressed);
                        speed = 1.4f;
                    }
                }
            } else {
                anim = player_try_action_transition(actor, 0x120, 1, desired, pressed);
                speed = 1.4f;
            }
        }
        break;
    case 0x22:
        speed = 1.4f;
        if (reset != 0 && actor->parentIndexPlusOne != 0) {
            actor_remove_attachment_set(actor, 0x56);
            actor->extension->actionStage = 0;
        } else if (flag != 0) {
            clearAction = 0;
        } else if (desired == actor->extension->currentAction && delay <= 0.0f) {
            if (actor->extension->actionStage == 2) {
                if (pressed & 0x2000) {
                    anim = player_pick_attack_animation(actor, 0x15F, 0x15F, 0x15F);
                    speed = 1.3f;
                    actor->disable_run = 0xFF;
                } else {
                    anim = player_try_action_transition(actor, 0x15E, 1, 0, pressed);
                }
            }
        } else {
            anim = player_try_action_transition(actor, 0x15D, 1, desired, pressed);
        }
        break;
    case 0x24: {
        if (reset != 0) {
            if (desired == actor->extension->currentAction) {
                s32 stop;

                stop = 1;
                if ((s32)actor->heightAboveGround == 0 && actor->extension->actionStage == 2) {
                    pressed |= 0x4000;
                    anim = player_try_action_transition(actor, 0x155, 1, 0, pressed);
                    if (anim != 999) {
                        stop = 0;
                    }
                }
                if (stop != 0) {
                    actor_remove_attachment_set(actor, 0x63);
                    actor->extension->actionStage = 0;
                    actor->counter5 = 0;
                    actor->disable_run = 0;
                }
            }
        } else if (desired == actor->extension->currentAction) {
            if (reset != 0 && actor->parentIndexPlusOne != 0) {
                actor_remove_attachment_set(actor, 0x63);
                actor->extension->actionStage = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else if (actor->extension->firstPersonView != 0 && actor->extension->actionStage == 2 && reset == 0) {
                actor->disable_jump = 10;
                actor->disable_run = 0;
                actor->counter5 = 10;
                if (actor->extension->attackDelay == 0 &&
                    ((gActorPad->button & 0x2000) ||
                     (((PlayerActionState *)actor->extension)->previousButtons & 0x2000))) {
                    ((PlayerActionState *)actor->extension)->shotRequests |= 1;
                    gActorShotRequestsPending = 1;
                }
                if (actor->animationId.uh != 0x152) {
                    if (!(gActorPad->button & 0x2000) &&
                         (((PlayerActionState *)actor->extension)->previousButtons & 0x2000) &&
                        actor->animationId.uh == 0x157 && actor->extension->attackDelay == 0) {
                        ((PlayerActionState *)actor->extension)->shotRequests |= 2;
                        gActorShotRequestsPending = 1;
                        blend = 0;
                        actor->disable_run = 0xFF;
                        actor->counter5 = 0xFF;
                        actor->extension->attackDelay = 120;
                        anim = 0x156;
                        if (actor->camera != NULL) {
                            s32 kind = actor->groundMaterial & 0x1F;

                            if (kind == 5 || kind == 3 || kind == 6 || kind == 9) {
                                s32 voice = (random_u32() % 3) + 0x2EB;

                                sound_play_at_actor_delayed(voice, actor, 0x7D00, 100, 120, 110);
                            }
                        }
                    } else if (actor->animationId.uh != 0x156) {
                        anim = 0x157;
                    }
                }
            } else {
                actor->disable_jump = 0x14;
                if (reset != 0) {
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    anim = 0x155;
                    if ((s32)actor->heightAboveGround != 0) {
                        actor_remove_attachment_set(actor, 0x63);
                        actor->extension->actionStage = 0;
                    }
                } else if ((pressed & 0x2000) && actor->animationId.uh != 0x152 && actor->extension->attackDelay == 0) {
                    anim = 0x154;
                    blend = 0;
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    actor->extension->attackDelay = 120;
                } else {
                    anim = player_try_action_transition(actor, 0x155, 1, 0, pressed);
                }
            }
        } else {
            anim = player_try_action_transition(actor, 0x152, 1, desired, pressed);
        }
    }
        break;
    case 0x3B:
        if (gCutsceneActionRestoreTicks != 0) {
            if (desired == actor->extension->currentAction) {
                actor_add_attachment_set(actor, 0x89, 1.0f, 0);
                actor->extension->actionStage = 2;
            } else {
                actor_remove_attachment_set(actor, 0x89);
                actor->extension->actionStage = 0;
            }
        }
        if ((desired == actor->extension->currentAction || actor->extension->actionStage != 0) && actor->in_water != 0) {
            actor->extension->currentAction = 0;
            actor->disable_run = 0;
            actor->counter5 = 0;
            actor_remove_attachment_set(actor, 0x89);
            actor->extension->actionStage = 0;
        } else if (desired == actor->extension->currentAction) {
            if (reset != 0 && (actor->parentIndexPlusOne != 0 || actor->stunned != 0 || actor->carriedActor != 0)) {
                actor_remove_attachment_set(actor, 0x89);
                actor->extension->actionStage = 0;
                actor->extension->currentAction = 0;
            } else if (reset != 0) {
                pressed |= 0x4000;
                anim = player_try_action_transition(actor, 0x226, 1, 0, pressed);
                if (anim == 999) {
                    actor_remove_attachment_set(actor, 0x89);
                    actor->extension->actionStage = 0;
                    actor->extension->currentAction = 0;
                    actor->counter5 = 0;
                }
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->disable_jump = 0x14;
                player_update_held_aim_yaw(actor, held, 0x2010);
                if (actor->extension->attackDelay == 0 && ((gActorButtonsHeld & 0x2000) ||
                     (((PlayerActionState *)actor->extension)->previousButtons & 0x2000))) {
                    if (actor->extension->aimState == 2) {
                        ((PlayerActionState *)actor->extension)->shotRequests |= 4;
                        gActorShotRequestsPending = 1;
                    } else {
                        ((PlayerActionState *)actor->extension)->shotRequests |= 1;
                        gActorShotRequestsPending = 1;
                    }
                }
                if (reset != 0) {
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    anim = 0x226;
                    if ((s32)actor->heightAboveGround != 0) {
                        actor_remove_attachment_set(actor, 0x89);
                        actor->extension->actionStage = 0;
                    }
                } else if ((((gActorButtonsHeld & 0x10) && !(gActorButtonsHeld & 0x2000) &&
                           (((PlayerActionState *)actor->extension)->previousButtons & 0x2000)) ||
                            (!(gActorButtonsHeld & 0x10) && (gActorPadPressed & 0x2000))) &&
                           actor->animationId.uh != 0x225 && actor->animationId.uh != 0x222 && actor->animationId.uh != 0x236 &&
                           actor->animationId.uh != 0x227 && actor->animationId.uh != 0x237 && actor->extension->attackDelay == 0) {
                    if (gActorPad->button & 0x10) {
                        if (random_u32() & 3) {
                            anim = 0x227;
                        } else {
                            anim = 0x237;
                        }
                        ((PlayerActionState *)actor->extension)->shotRequests |= 2;
                        gActorShotRequestsPending = 1;
                    } else {
                        if (random_u32() & 3) {
                            anim = 0x222;
                        } else {
                            anim = 0x236;
                        }
                    }
                    blend = 0;
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    actor->extension->attackDelay = 60;
                } else if ((gActorButtonsHeld & 0x10) && (gActorButtonsHeld & 0x2000) && actor->animationId.uh != 0x225) {
                    actor->disable_run = 0;
                    actor->disable_jump = 8;
                    actor->counter5 = 8;
                    if (actor->animationId.uh != 0x222 && actor->animationId.uh != 0x236 && actor->animationId.uh != 0x227 &&
                        actor->animationId.uh != 0x237) {
                        if (actor->stickSpeed >= 1.0f || ((PlayerActionState *)actor->extension)->doorWalkTimer > 0) {
                            anim = 0x223;
                            if (actor->stickSpeed >= 20.0f) {
                                anim = 0x31B;
                                speed = actor->xz_velocity / 22.0f + 0.4f;
                            }
                        } else {
                            anim = 0x221;
                        }
                    }
                } else {
                    anim = player_try_action_transition(actor, 0x226, 1, 0, pressed);
                }
            }
        } else {
            anim = player_try_action_transition(actor, 0x225, 1, desired, pressed);
        }
        break;
    case 0x12:
        if ((desired == actor->extension->currentAction || actor->extension->actionStage != 0) && actor->in_water != 0) {
            actor->extension->currentAction = 0;
            actor->disable_run = 0;
            actor->counter5 = 0;
            actor->extension->actionStage = 0;
        } else if (desired == actor->extension->currentAction) {
            actor->xz_velocity = 0.0f;
            if (reset != 0 && actor->parentIndexPlusOne != 0) {
                actor->extension->actionStage = 0;
            } else {
                actor->disable_jump = 0x14;
                if ((gActorPad->button & 0x2000) ||
                     (((PlayerActionState *)actor->extension)->previousButtons & 0x2000)) {
                    if (actor->extension->aimState == 2) {
                        ((PlayerActionState *)actor->extension)->shotRequests |= 8;
                        gActorShotRequestsPending = 1;
                    } else {
                        ((PlayerActionState *)actor->extension)->shotRequests |= 1;
                        gActorShotRequestsPending = 1;
                    }
                }
                if (reset != 0) {
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    anim = 0xC6;
                    if ((s32)actor->heightAboveGround != 0) {
                        actor->extension->actionStage = 0;
                    }
                } else if (!(gActorPad->button & 0x2000) &&
                           (((PlayerActionState *)actor->extension)->previousButtons & 0x2000) &&
                           actor->animationId.uh != 0xC4 && actor->extension->attackDelay == 0) {
                    anim = 0xC7;
                    blend = 0;
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    actor->extension->attackDelay = 60;
                } else if ((gActorPad->button & 0x2000) && actor->animationId.uh != 0xC4) {
                    actor->disable_run = 0;
                    actor->disable_jump = 8;
                    actor->counter5 = 8;
                    if (actor->animationId.uh != 0xC7) {
                        anim = 0x10A;
                    }
                } else {
                    anim = player_try_action_transition(actor, 0xC6, 1, 0, pressed);
                }
            }
        } else {
            anim = player_try_action_transition(actor, 0xC4, 1, desired, pressed);
            if (anim != 999) {
                actor->xz_velocity = 0.0f;
            }
        }
        break;
    case 0x23:
        if (desired == actor->extension->currentAction) {
            if (reset != 0 && actor->parentIndexPlusOne != 0) {
                actor_remove_attachment_set(actor, 0x16);
                actor->extension->actionStage = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else if (actor->extension->firstPersonView != 0 && actor->extension->actionStage == 2) {
                actor->disable_jump = 10;
                actor->disable_run = 0;
                actor->counter5 = 10;
                if (actor->extension->attackDelay == 0 &&
                    ((gActorPad->button & 0x2000) ||
                     (((PlayerActionState *)actor->extension)->previousButtons & 0x2000))) {
                    ((PlayerActionState *)actor->extension)->shotRequests |= 1;
                    gActorShotRequestsPending = 1;
                }
                if (actor->animationId.uh != 0x163) {
                    if (((PlayerActionState *)actor->extension)->unk_199 >= 6 ||
                         ((pressed & 0x8000) && actor->animationId.uh != 0x26E)) {
                        if (actor->heightAboveGround == 0.0f) {
                            actor->disable_run = 0xFF;
                            actor->counter5 = 0xFF;
                            actor->extension->attackDelay = 180;
                            anim = 0x26E;
                            ((PlayerActionState *)actor->extension)->unk_199 = 0;
                        }
                    } else if (!(gActorPad->button & 0x2000) &&
                               (((PlayerActionState *)actor->extension)->previousButtons & 0x2000) &&
                               actor->animationId.uh == 0x165 && actor->extension->attackDelay == 0) {
                        ((PlayerActionState *)actor->extension)->shotRequests |= 2;
                        gActorShotRequestsPending = 1;
                        blend = 0;
                        actor->disable_run = 0xFF;
                        actor->counter5 = 0xFF;
                        anim = 0x167;
                        ((PlayerActionState *)actor->extension)->unk_199++;
                        actor->extension->attackDelay = 30;
                    } else if (actor->animationId.uh != 0x167) {
                        anim = 0x165;
                    }
                }
            } else {
                actor->disable_jump = 0x14;
                if (actor->animationId.uh != 0x163 &&
                    (((PlayerActionState *)actor->extension)->unk_199 >= 6 ||
                     ((pressed & 0x8000) && actor->animationId.uh != 0x26E))) {
                    if (actor->heightAboveGround == 0.0f) {
                        actor->disable_run = 0xFF;
                        actor->counter5 = 0xFF;
                        actor->extension->attackDelay = 180;
                        anim = 0x26E;
                        ((PlayerActionState *)actor->extension)->unk_199 = 0;
                    }
                } else if ((pressed & 0x2000) && actor->animationId.uh != 0x163 && actor->animationId.uh != 0x166 &&
                           actor->extension->attackDelay == 0) {
                    blend = 0;
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    anim = 0x166;
                    ((PlayerActionState *)actor->extension)->unk_199++;
                    actor->extension->attackDelay = 30;
                } else {
                    anim = player_try_action_transition(actor, 0x164, 1, 0, pressed);
                    if (anim == 0x163) {
                        ((PlayerActionState *)actor->extension)->unk_199 = 0;
                    }
                }
            }
        } else {
            anim = player_try_action_transition(actor, 0x163, 1, desired, pressed);
        }
        break;
    case 0x17: {
        s32 allowed;
        f32 angle;

        anim = 999;
        if ((pressed & 0x4000) && delay <= 0.0f) {
            allowed = 1;
            if (((PlayerActionState *)actor->extension)->contextZoneIndex != 0) {
                angle = math_angle_difference(gZones[((PlayerActionState *)actor->extension)->contextZoneIndex].yaw,
                    actor->yaw);
                if (gZones[((PlayerActionState *)actor->extension)->contextZoneIndex].unk_18.w != 0 && (angle < -90.0f || angle > 90.0f)) {
                    allowed = 0;
                }
            }
            if (allowed != 0) {
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                actor->extension->currentAction = 0x17;
                anim = 0x8E;
                actor->moveAngle = (u32)(gZones[((PlayerActionState *)actor->extension)->contextZoneIndex].yaw * 182.04445f) - 0x4000;
            }
        }
    }
        break;
    case 0x1A:
        handled = 1;
        anim = 999;
        if (desired != actor->extension->currentAction) {
            if ((pressed & 0x4000) && delay <= 0.0f) {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->counter5 = 0xFF;
                actor->xz_velocity = 0.0f;
                anim = 0x12C;
                actor->extension->currentAction = desired;
                action_dialogue_open(0);
            }
        } else if (flag != 0) {
            action_dialogue_close();
            actor->extension->currentAction = 0;
        } else if (action_dialogue_is_closed() != 0) {
            if (gActionDialogueId == 0x42) {
                actor->extension->currentAction = 0;
                anim = 0x358;
                gKnownActions[gActionDialogueId >> 3] |= 1 << (gActionDialogueId & 7);
            } else {
                anim = 0x12E;
            }
            actor->disable_run = 0xFF;
            actor->counter5 = 0xFF;
        } else if (actor->animationId.uh != 0x12C && (gControllerPressed[gDebugActorIndex] & 0x8000) &&
                   (!(gActionDialogueDescriptor.flags & 0x20) || func_151F2CDC() == 0)) {
            anim = 0x142;
        }
        break;
    case 0x2A:
        handled = 1;
        anim = 999;
        if (desired != actor->extension->currentAction) {
            if (delay <= 0.0f && actor->unk_110 == 0 && actor->disable_jump == 0) {
                actor->disable_run = 0xFF;
                actor->disable_jump = 0xFF;
                actor->counter5 = 0xFF;
                actor->xz_velocity = 0.0f;
                actor->extension->currentAction = desired;
                anim = 0x26F;
                actor->tileMotion = 6;
                actor->unk282 = 100;
                actor->unk278 = 0;
                actor->unk284 = 0;
                action_dialogue_open(1);
            }
        } else if (flag != 0) {
            action_dialogue_close();
            actor->extension->currentAction = 0;
        } else if (action_dialogue_is_closed() != 0) {
            actor->extension->currentAction = 0;
            actor->disable_run = 0xFF;
            actor->counter5 = 0;
            actor_restore_default_expression(actor);
        } else {
            s32 voices[2] = { 57, 53 };

            actor->unk282 = 100;
            if (actor->unk284 == 0) {
                actor->unk278 += gFrameTicks;
                if ((random_u32() % 120) + 180 < actor->unk278) {
                    actor_set_timed_expression(actor, voices[random_u32() & 1], 1, (random_u32() % 180) + 0x1A4, 0);
                    actor->unk278 = 0;
                    actor->unk284 = 1;
                }
            } else if (actor->unk284 != 0 && actor->expression == actor->defaultExpression) {
                actor->unk284 = 0;
            }
            actor->disable_run = 10;
            actor->disable_jump = 10;
            actor->counter5 = 10;
        }
        break;
    case 0x1B: {
        Actor *other;
        s32 mode;
        s32 pressAnim;
        s32 quietAnim;
        s32 kind;
        s32 boost;
        s32 next;

        other = &gActors[actor->parentIndexPlusOne] - 1;
        actor->extension->currentAction = 0x1B;
        actor->disable_jump = 0x14;
        if (gMultiplayer == 0 || actor->parentIndexPlusOne != 0) {
            clearAction = 0;
        }
        if (actor->extension->attackDelay == 0) {
            next = 0;
            mode = 4;
            if (other->id == 0x23) {
                mode = 0xD;
                pressAnim = 0x10;
                quietAnim = 0x15;
                kind = 0xA;
                boost = 0xC;
            } else {
                pressAnim = 0xB;
                quietAnim = 0xC;
                kind = 1;
                boost = 0;
            }
            if (gActorPad->button & 0x2000) {
                if (mode != other->scriptKey) {
                    sound_stop_actor(other);
                    sound_stop_actor_channel2(other);
                }
                other->scriptKey = mode;
                other->scriptCommand = 0;
                ((PlayerActionState *)actor->extension)->unk_199 = 1;
                if (kind != other->animationId.uh || (gCutsceneActionRestoreTicks != 0 && boost != 0)) {
                    actor_gunfire_create(other, actor, 0, kind);
                    sound_stop_actor(other);
                    if (actor->id == 0x80 && !(random_u32() & 3)) {
                        sound_start_dynamic(sound_pick_variant(0x57C, 6), actor->x_position, actor->y_position, actor->z_position, 0x7FFF, 1000, 500,
                                      sound_callback_follow_actor_animation_runtime, (s32)actor,
                                          (s32)gAction27SoundAnimations, 0, 0);
                    }
                }
                if (gFrameTicks < actor->extension->gunBeforeReload) {
                    actor->extension->gunBeforeReload -= gFrameTicks;
                } else {
                    next = quietAnim;
                    sound_stop_actor_channel2(other);
                }
            } else if (gCutsceneActionRestoreTicks != 0 && boost != other->scriptKey && boost != 0) {
                other->scriptKey = boost;
                other->scriptCommand = 0;
            } else if (((PlayerActionState *)actor->extension)->unk_199 == 1) {
                ((PlayerActionState *)actor->extension)->unk_199 = 0;
                if (sound_find_dynamic(sound_callback_play_delayed_runtime, -1, -1) == -1) {
                    sound_start_dynamic((random_u32() % 3) + 0x618, actor->x_position, actor->y_position, actor->z_position, 0x7D00, 500, 200,
                                  sound_callback_play_delayed_runtime, 30, 0, 0x300, 0);
                }
            }
            if (pressed & 0x4000) {
                next = pressAnim;
                sound_stop_actor(other);
                sound_stop_actor_channel2(other);
            }
            if (next != 0) {
                actor->extension->gunBeforeReload = 600;
                actor->extension->attackDelay = 150;
                sound_start_dynamic((random_u32() % 3) + 0x618, actor->x_position, actor->y_position, actor->z_position, 0x7D00, 500, 200,
                              sound_callback_play_delayed_runtime, 30, 0, 0x300, 0);
                other->scriptKey = next;
                other->scriptCommand = 0;
            }
        }
        anim = 999;
    }
        break;
    case 0x26: {
        s32 holdAnim;
        s32 fireAnim;
        s32 object;
        s32 voice;

        holdAnim = 0x176;
        if (actor->id == 0x75 || actor->id == 0xB1) {
            fireAnim = 0x16B;
            object = 0x64;
            voice = 0x11;
        } else {
            holdAnim = 0x175;
            fireAnim = 0x16C;
            object = 0x2C;
            voice = 0x12;
        }
        if (flag != 0) {
            if (desired == actor->extension->currentAction || actor->extension->grenadeThrowStage == 4) {
                if (actor_find_attachment(actor, object, 0) != NULL || actor->extension->grenadeThrowStage == 4) {
                    actor_remove_attachment_set(actor, object);
                    gActorEventParameter = (voice & 0xFFFF) | 0x10000;
                    actor_event_spawn_projectile();
                    if (actor->extension->grenade_count != 0) {
                        actor->extension->grenade_count--;
                    }
                }
                actor->extension->grenadeThrowStage = 0;
                actor->extension->actionStage = 0;
            }
        } else {
            player_update_held_aim_yaw(actor, held, 0x10);
            if (actor->extension->grenadeThrowStage == 1) {
                if (desired != actor->extension->currentAction) {
                    actor->extension->currentAction = desired;
                    actor->extension->actionStage = 1;
                    actor->disable_run = 0x1E;
                    actor->disable_jump = 0x1E;
                    actor->counter5 = 0x1E;
                    actor->extension->grenadeThrowStage = 2;
                    anim = holdAnim;
                    ((PlayerActionState *)actor->extension)->grenadeFuse = 240;
                    actor->extension->attackCount++;
                }
            } else if (actor->extension->grenadeThrowStage == 2) {
                if (!(gActorButtonsHeld & 4) && !(actor->lookAndAnimationFlags & 0x10)) {
                    actor->extension->grenadeThrowStage = 3;
                }
                if (gFrameTicks < ((PlayerActionState *)actor->extension)->grenadeFuse) {
                    ((PlayerActionState *)actor->extension)->grenadeFuse -= gFrameTicks;
                } else {
                    actor->extension->grenadeThrowStage = 0;
                    actor->extension->currentAction = 0;
                    actor->immune = 0;
                    player_explode_held_grenade(actor);
                }
            } else if (actor->extension->grenadeThrowStage == 3 && delay <= 0.0f && holdAnim != actor->animationId.uh) {
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                actor->extension->grenadeThrowStage = 4;
                anim = fireAnim;
                actor->extension->currentAction = 0;
                actor->extension->actionStage = 3;
                if (actor->extension->grenade_count != 0) {
                    actor->extension->grenade_count--;
                }
            }
        }
    }
        break;
    case 0x3A: {
        Actor *spawned;
        s32 kind;
        s16 angle;
        f32 x;
        f32 y;
        f32 z;

        if (gLevel == LEVEL_WMP_RAPTOR) {
            kind = 0xBA;
        } else {
            kind = 0x89;
        }
        if (flag != 0) {
            if (desired == actor->extension->currentAction) {
                spawned = actor_find_child_by_id(actor, kind);
                if (spawned != NULL) {
                    spawned->parentIndexPlusOne = 0;
                    spawned->gravity = 4.0f;
                    spawned->y_velocity = 0.0f;
                    spawned->xz_velocity = 0.0f;
                }
                actor->extension->grenadeThrowStage = 0;
                actor->extension->currentAction = 0;
                actor->extension->actionStage = 0;
            }
        } else {
            player_update_held_aim_yaw(actor, held, 0x10);
            if (actor->extension->grenadeThrowStage == 5) {
                if (desired != actor->extension->currentAction) {
                    if (kind == 0x89) {
                        spawned = (Actor *)actor_add_attachment_set(actor, 0x86, 1.0f, 0);
                    } else {
                        spawned = (Actor *)actor_add_attachment_set(actor, 0x9F, 1.0f, 0);
                    }
                    if (spawned != NULL) {
                        actor->extension->currentAction = desired;
                        anim = 0x1F9;
                        actor->extension->actionStage = 1;
                        actor->disable_run = 0x1E;
                        actor->disable_jump = 0xFF;
                        actor->counter5 = 0xFF;
                        actor->extension->grenadeThrowStage = 6;
                        spawned->immune = 0xFF;
                        actor_set_scale(spawned, 1.0f, 1.0f);
                        spawned->unk2E4.w = 0xF0;
                        spawned->unk2E8 = 0xF0;
                        spawned->owner = gDebugActorIndex + 1;
                        spawned->noShoveFlags = 0x401807;
                        actor_play_animation(spawned, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0);
                        actor_start_effect_fuse(spawned);
                    } else {
                        actor->extension->grenadeThrowStage = 0;
                    }
                }
            } else if (actor->extension->grenadeThrowStage == 6) {
                if (!(gActorButtonsHeld & 4)) {
                    actor->extension->grenadeThrowStage = 7;
                }
            } else if (actor->extension->grenadeThrowStage == 7 && delay <= 0.0f && actor->animationId.uh != 0x1F9) {
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                actor->extension->grenadeThrowStage = 0;
                anim = 0x1FC;
                actor->extension->currentAction = 0;
                actor->extension->actionStage = 0;
                if (actor->extension->grenade_count != 0) {
                    actor->extension->grenade_count--;
                }
                actor->extension->attackCount++;
                spawned = actor_find_child_by_id(actor, kind);
                if (spawned != NULL) {
                    f32 power = (0xF0 - spawned->unk2E4.w) * 210.0f / 240.0f;

                    power += 40.0f;
                    spawned->parentIndexPlusOne = 0;
                    if (actor->extension->aimState != 0) {
                        angle = (30.0f - ((PlayerActionState *)actor->extension)->viewPitch) * 182.04445f;
                    } else {
                        angle = 0x1555;
                    }
                    math_heading_offset(angle, power, 0.0f, &x, &y, &z);
                    spawned->y_velocity = -y;
                    spawned->xz_velocity = x;
                    spawned->gravity = 4.0f;
                    spawned->moveAngle = spawned->facingAngle = actor->facingAngle - actor->extension->aimYawOffset;
                }
            }
        }
    }
        break;
    case 0x3E:
        if (actor->team == 0) {
            if (actor->counter5 == 0) {
                actor->counter5 = 1;
            }
            if (((PlayerActionState *)actor->extension)->action62SpeedTicks >= gFrameTicks) {
                ((PlayerActionState *)actor->extension)->action62SpeedTicks -= gFrameTicks;
                actor->speedPercent = 0x96;
            } else {
                actor->speedPercent = 0x4B;
                ((PlayerActionState *)actor->extension)->action62SpeedTicks = 0;
            }
        }
        break;
    }
    if (reset != 0 || flag != 0) {
        ((PlayerActionState *)actor->extension)->contextExcludeTime = 0;
        if (flag != 0) {
            anim = 0;
            handled = 1;
            if (clearAction != 0) {
                actor->extension->currentAction = 0;
            }
        } else {
            actor->extension->availableAction = 0;
            actor->extension->currentAction = 0;
            if (actor->extension->actionStage != 3) {
                actor->extension->actionStage = 0;
            }
        }
    }
    if (anim != 0 && anim != 999 && special == 0) {
        actor_play_animation(actor, anim & 0xFFFF, speed, blend, frame, 0.0f, 0);
    }
    if (notify != 0) {
        actor->extension->idleMode = 1;
    }
    if (sound != 0) {
        actor_play_sound(sound, actor);
    }
    if (handled != 0) {
        return 1000;
    }
    return anim;
}
