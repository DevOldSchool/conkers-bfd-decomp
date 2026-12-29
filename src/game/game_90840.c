#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_90840.c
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

/* D_800996A0: four animation numbers for each of the four held-item actions (actions 2, 19, 10 and
 * 52, in that order), which player_dispatch_context_action reads.
 * D_800996C0, D_800996C8, D_800996D0: lists of animation numbers, each ended by 0, that the unit
 * hands to the sound callback D_1000EFB4 with a sound: the sound keeps playing while the actor is in
 * one of them.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 D_800996A0[4][4] = {
    { 0x138, 0x3E, 0x3D, 0x139 },
    { 0x138, 0x3E, 0xD9, 0x139 },
    { 0x35, 0x3A, 0x3F, 0x5D },
    { 0x1CD, 0x1CE, 0x1CF, 0x1D0 },
};
const u16 D_800996C0[4] = { 0x7C, 0x20D, 0x238, 0 };
const u16 D_800996C8[4] = { 0x1E0, 0x253, 0x254, 0 };
const u16 D_800996D0[3] = { 0x1A4, 0x350, 0 };

typedef struct Game90840Inner {
    u8 pad0[8];
    s16 field_8;
    u8 padA[3];
    u8 field_D;
    s16 field_E;
    u8 pad10[2];
    s16 field_12;
    u8 pad14[2];
    u8 field_16;
    u8 field_17;
    s16 field_18;
    u8 pad1A;
    u8 field_1B;
    u8 pad1C[7];
    s8 field_23;
    s16 field_24;
    u8 pad26[2];
    f32 field_28;
    f32 field_2C;
    u8 field_30;
    u8 field_31;
    u8 pad32[0xA];
    u8 field_3C;
    u8 pad3D[0xF];
    u16 field_4C;
    u8 field_4E;
    u8 pad4F[9];
    u8 field_58;
    u8 pad59[0x19];
    u16 field_72;
    u8 pad74;
    u8 field_75;
    u8 pad76[2];
    u8 field_78;
    u8 pad79;
    u8 field_7A;
    u8 field_7B;
    u8 field_7C;
    u8 field_7D;
    u16 field_7E;
    s16 field_80;
    s16 field_82;
    u8 field_84;
    u8 pad85[3];
    u16 field_88;
    u8 pad8A[0x90];
    u8 field_11A;
    u8 pad11B[0x11];
    u16 field_12C;
    u8 pad12E[2];
    f32 field_130;
    f32 field_134;
    f32 field_138;
    f32 field_13C;
    f32 field_140;
    f32 field_144;
    u8 pad148[0x28];
    f32 field_170;
    u8 pad174[0x23];
    u8 field_197;
    u8 field_198;
    u8 field_199;
    u8 field_19A;
    u8 field_19B;
    u16 field_19C;
    u16 field_19E;
    u8 pad1A0[2];
    u16 field_1A2;
    u16 field_1A4;
    u8 pad1A6[4];
    s16 field_1AA;
    u8 pad1AC[6];
    u8 field_1B2;
    u8 pad1B3;
    u8 shotRequests;
} Game90840Inner;

u16 math_heading(f32, f32, s32);

s16 func_15063390(Actor *arg0) {
    Actor *other = &gActors[arg0->unk222];

    return math_heading(other->x_position - arg0->x_position, arg0->z_position - other->z_position, 0);
}
s32 actor_add_attachment_set(void *, s32, f32, s32);
void actor_play_animation(void *, s32, f32, f32, f32, f32, s32);

void func_15063404(Actor *arg0) {
    Actor *temp_v0;

    temp_v0 = &gActors[arg0 - gActors];
    temp_v0->extension->currentAction = 9;
    actor_add_attachment_set(arg0, 0x1D, 1.0f, 0);
    actor_add_attachment_set(arg0, 0x1E, 1.0f, 0);
    arg0->disable_jump = 0x14;
    arg0->disable_run = 0;
    arg0->counter5 = 0;
    temp_v0->extension->gunBeforeReload = 0x3C;
    temp_v0->extension->actionStage = 2;
    actor_play_animation(arg0, 0x7F, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void actor_remove_attachment_set(void *, s32);

void func_150634E4(Actor *arg0) {
    Actor *temp_v0;

    temp_v0 = &gActors[arg0 - gActors];
    temp_v0->extension->currentAction = 0;
    temp_v0->extension->actionStage = 0;
    actor_remove_attachment_set(arg0, 0x1D);
    actor_remove_attachment_set(arg0, 0x1E);
    arg0->disable_jump = 0;
    arg0->disable_run = 0;
    arg0->counter5 = 0;
}
void func_15063570(Actor *arg0) {
    Actor *actor;

    actor = &gActors[arg0 - gActors];
    actor->extension->currentAction = 0x3B;
    actor->extension->actionStage = 2;
    actor_add_attachment_set(arg0, 0x89, 1.0f, 0);
    arg0->disable_jump = 0x14;
    arg0->disable_run = 0;
    arg0->counter5 = 0;
    actor_play_animation(arg0, 0x221, 1.0f, 0.0f, 0.0f, 0.0f, 0);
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
void func_15063FA0(Actor *, s32);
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
                    func_15063FA0(actor, 6);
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
                        func_15063FA0(actor, 2);
                    } else {
                        func_15063FA0(actor, 0x12);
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

s16 func_150639BC(Actor *arg0) {
    D_800CC2B2 = (arg0->facingAngle - arg0->extension->aimYawOffset) - func_15063390(arg0);
    if (D_800CC2B2 >= 0x3E81) {
        D_800CC2B2 = 0x3E80;
    }
    if (D_800CC2B2 < -0x3E80) {
        D_800CC2B2 = -0x3E80;
    }
    return D_800CC2B2;
}

s32 func_15063A38(Actor *arg0, s32 arg1, s32 arg2) {
    s16 temp_v1;
    u16 temp_t0;
    u16 temp_t3;

    if (arg1 & arg2) {
        D_800CC2B2 = gActorPad->stick_x * 0xC8;
        if (arg0->extension->computerControlled != 0) {
            D_800CC2B2 = func_150639BC(arg0);
        }
        D_800CC2B4 = 12.0f;
        D_800CC2B2 = arg0->extension->aimYawOffset + ((s32) (D_800CC2B2 * gActorTimeStepPercent) / 2000);
        temp_v1 = D_800CC2B2;
        if (temp_v1 < -0x2328) {
            temp_t0 = (arg0->facingAngle - temp_v1) - 0x2328;
            arg0->facingAngle = temp_t0;
            arg0->moveAngle = temp_t0;
            D_800CC2B2 = -0x2328;
            temp_v1 = D_800CC2B2;
        }
        if (temp_v1 >= 0x2329) {
            temp_t3 = (arg0->facingAngle - temp_v1) + 0x2328;
            arg0->facingAngle = temp_t3;
            arg0->moveAngle = temp_t3;
            D_800CC2B2 = 0x2328;
            temp_v1 = D_800CC2B2;
        }
        arg0->extension->aimYawOffset = temp_v1;
        return 1;
    }
    return 0;
}
ActorAttachment *actor_find_attachment(Actor *, s32, s32);
void actor_dispatch_projectile_effect(void *, s32, void *);
void matrix_transform_offset(const f32 *, f32 *, s32);

typedef struct Game90840ActionPacket {
    Actor *actor;
    f32 position[3];
    s32 actorIndex;
} Game90840ActionPacket;

void func_15063B64(Actor *actor) {
    s32 animation;
    Game90840ActionPacket packet;
    s32 count;

    if ((actor->id == 0x75) || (actor->id == 0xB1)) {
        animation = 0x64;
    } else {
        animation = 0x2C;
    }
    if (actor_find_attachment(actor, animation, 0) != 0) {
        if (actor->jointMatrices != NULL) {
            matrix_transform_offset(0, packet.position, (s32)&actor->jointMatrices[4]);
        } else {
            packet.position[0] = actor->x_position;
            packet.position[1] = actor->y_position;
            packet.position[2] = actor->z_position;
        }
        packet.actorIndex = (actor - gActors) + 1;
        packet.actor = actor;
        actor_dispatch_projectile_effect(actor, 0xB, &packet);
        actor_remove_attachment_set(actor, animation);
        count = actor->extension->grenade_count;
        if (count != 0) {
            actor->extension->grenade_count = count - 1;
        }
        actor->extension->actionStage = 0;
    }
}
Actor *func_15063C60(Actor *arg0, s32 arg1) {
    s32 index;

    for (index = 0; index < 25; index++) {
        if ((gActors[index].interaction_state != 0) &&
            (arg1 == gActors[index].id) &&
            (((arg0 - gActors) + 1) == gActors[index].parentIndexPlusOne)) {
            return &gActors[index];
        }
    }
    return 0;
}
s32 func_15063E84(Actor *arg0, u16 arg1, u16 arg2, s32 currentAction, s32 arg4) {
    if ((arg4 & 0x4000) &&
        (arg0->heightAboveGround == 0.0f) &&
        (arg0->y_velocity <= 0.0f)) {
        if ((arg0->extension->climbZone == 0) &&
            (arg0->animationId.uh != arg1) &&
            ((arg0->extension->actionStage == 0) ||
             (arg0->extension->actionStage == 2)) &&
            (arg0->extension->jumpOnActor == 0)) {
            if ((currentAction != 0) && (arg0->disable_jump != 0)) {
                return 0x3E7;
            }
            if (arg2 & 1) {
                arg0->disable_jump = 0x14;
            }
            if (currentAction != 0) {
                if (arg0->extension->actionStage == 2) {
                    return 0x3E7;
                }
                arg0->extension->actionStage = 1;
            } else {
                arg0->extension->actionStage = 3;
            }
            arg0->extension->currentAction = currentAction;
            arg0->disable_run = 0xFF;
            arg0->counter5 = 0xFF;
            return arg1;
        }
    }
    return 0x3E7;
}

typedef struct {
    u8 pad0[0xB8];
    Vec3f target;
    u8 padC4[0x45];
    u8 aiming;
    u8 pad10A[0x32];
    Vec3f position;
    u8 pad148[0x24];
    f32 heading;
    f32 pitch;
} Game90840AimState;

f32 sinf(f32);
f32 cosf(f32);
f32 math_atan2(f32, f32);
void math_heading_offset(u16, f32, f32, f32 *, f32 *, f32 *);
void *thrown_object_create(f32, f32, f32, f32, s32, s32, f32, f32,
                       f32 *, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15063FA0(Actor *arg0, s32 arg1) {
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
    switch (arg1) {
    case 2:
        radius = 27.0f;
        break;
    case 3:
    case 6:
        height = -11.0f;
        magnitude = 500.0f;
        break;
    }
    radians = ((Game90840AimState *)arg0->extension)->heading * 0.017453292f;
    horizontalOffset[0] = sinf(radians) * radius;
    horizontalOffset[1] = cosf(radians) * radius;
    position.x = horizontalOffset[0] + ((Game90840AimState *)arg0->extension)->position.x;
    position.y = ((Game90840AimState *)arg0->extension)->position.y + height;
    position.z = horizontalOffset[1] + ((Game90840AimState *)arg0->extension)->position.z;
    if (((Game90840AimState *)arg0->extension)->aiming == 0) {
        pitch = -((Game90840AimState *)arg0->extension)->pitch;
        heading = ((Game90840AimState *)arg0->extension)->heading + 90.0f;
    } else {
        deltaX = ((Game90840AimState *)arg0->extension)->target.x - position.x;
        deltaY = ((Game90840AimState *)arg0->extension)->target.y - position.y;
        deltaZ = ((Game90840AimState *)arg0->extension)->target.z - position.z;
        pitch = math_atan2(deltaY, sqrtf(deltaX * deltaX + deltaZ * deltaZ)) * 57.295776f;
        heading = math_atan2(deltaX, deltaZ) * 57.295776f;
    }

    math_heading_offset((u16)(s16)(pitch * 182.04445f), magnitude, 0.0f,
                  &horizontal, &verticalVelocity, &unusedDirection);
    verticalVelocity = -verticalVelocity;
    thrown_object_create(heading, horizontal, verticalVelocity, 0.0f, 100, arg1,
                  0.0f, 0.5f, &position.x, 1, 1);
}
s32 actor_find_target_in_front(void *, u16 *, u8, u8, u8);

u16 func_150641D8(Actor *arg0, u16 arg1, u16 arg2, u16 arg3) {
    u16 selected;
    s32 target;
    u16 output;

    output = 0;
    selected = arg1;
    if (random_u32() & 1) {
        selected = arg2;
    }
    if ((arg0->animationId.uh == arg1) || (arg0->animationId.uh == arg2)) {
        if (arg0->hasHit < 0x28) {
            return 0x3E7;
        }
        selected = arg3;
    }
    if (arg0->animationId.uh == arg3) {
        selected = 0x3E7;
    }
    target = actor_find_target_in_front(arg0, &output, 0, 0xFE, 0x40);
    if (target != 0xFF) {
        arg0->moveAngle = output;
    }
    arg0->counter5 = 0xFF;
    return selected;
}

// A joint matrix as fixed-point Mtx (matrix_array_to_fixed converts them in place): the integer half of the y translation.
typedef struct Game90840Joint {
    u8 pad0[0x1A];
    s16 y;
    u8 pad1C[0x24];
} Game90840Joint;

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
    if (((Game90840Inner *)actor->extension)->field_7B != 0) {
        switch (((Game90840Inner *)actor->extension)->field_7B) {
        case 1: {
            s32 hi = (s16)((actor->unk2E4.w >> 16) & 0xFFFF);
            s32 lo = (s16)(actor->unk2E4.w & 0xFFFF);

            actor->counter5 = 0xFF;
            actor->disable_run = 0xFF;
            actor->animationId.uh = 0;
            actor->extension->pullTicks = 0xD;
            anim = 0x96;
            ((Game90840Inner *)actor->extension)->field_28 = hi;
            ((Game90840Inner *)actor->extension)->field_2C = lo;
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
                Game90840Joint *joint = &((Game90840Joint *)other->jointMatrices)[5];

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
        ((Game90840Inner *)actor->extension)->field_7B = 0;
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
            } else if (((actor->extension->availableAction == 0 && ((Game90840Inner *)actor->extension)->field_7C == 0) ||
                        actor->extension->transport == 2) &&
                       gLevel != LEVEL_WMP_MAIN_WAR && gLevel != LEVEL_WMP_BEACH && gLevel != LEVEL_WMP_BEACH_WAR &&
                       gLevel != LEVEL_WMP_TUNNELS) {
                anim = 0x33;
                if (((Game90840Inner *)actor->extension)->field_8 != 0) {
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

void func_150649A0(u32 arg0, u32 arg1) {
    struct197 *first = gActors[arg1].animation;
    struct197 *second = gActors[arg0].animation;

    if ((first != 0) && (second != 0)) {
        f32 limit = first->duration;

        first->animationTime = second->animationTime;
        if (limit <= first->animationTime) {
            first->animationTime = limit - 1.0f;
        }
    }
}
void func_150649A0(u32, u32);

void func_15064A14(Actor *arg0) {
    Actor *actor;
    s32 animation;
    ActorExtension *other;

    actor = &gActors[arg0->parentIndexPlusOne] - 1;
    animation = 0xF;

    if (actor->id == 0xC) {
        animation = 0x5A;
        if (actor->animationId.uh == 0xC) {
            animation = 0x5B;
        } else if (actor->animationId.uh == 0xD) {
            animation = 0x5C;
        }
    } else if (actor->id == 0x53) {
        animation = 0x8C;
        if (actor->animationId.uh == 0xB) {
            animation = 0xA2;
        } else if (actor->animationId.uh == 0xD) {
            animation = 0xA3;
        }
    } else if (actor->id == 0x21) {
        animation = 0x169;
    } else if (actor->id == 0x8A) {
        s32 active;

        other = arg0->extension;
        if (other != NULL && other->unk_1B2 != 0) {
            active = 1;
        } else {
            active = 0;
        }
        if (actor->scriptKey == 4) {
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
    actor_play_animation(arg0, animation & 0xFFFF, 1.0f, 6.0f,
                   0.0f, 0.0f, 0);
    func_150649A0(arg0->parentIndexPlusOne - 1, gDebugActorIndex);
}
s32 func_1504C078(void);
s32 func_1504C0B8(void);
void actor_event_play_channel2_to_1800(void);

s32 func_15064B94(Actor *arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4) {
    s32 anim;
    f32 blend;
    f32 speed;
    ActorExtension *inner;

    anim = 0;
    blend = 4.0f;
    inner = arg0->extension;
    speed = 1.0f;
    if (inner->bitten > 0) {
        anim = 0x4C;
        speed = arg1 / 24.0f;
    } else if (inner->transport == 2) {
        anim = 5;
        if (inner->unk_50 > 0) {
            anim = 0x54;
        }
        blend = 2.0f;
    } else if (arg0->carriedActor >= 100) {
        if (arg0->xz_velocity < 1.0f) {
            speed = 1.0f;
            anim = func_1504C078();
        } else {
            switch (D_800B85A4[gActorCurrent->carriedActor * 0x32C]) {
            case 0x8C:
                arg0->speedPercent = 0x5A;
                anim = 0x1A6;
                speed = arg1 / 6.0f + 0.4f;
                if (arg0->xz_velocity > 14.0f) {
                    anim = 0x1A7;
                    speed = arg1 / 26.0f + 0.5f;
                }
                break;
            case 0x57:
                arg0->speedPercent = 0x5A;
                anim = 0x116;
                speed = arg1 / 6.0f + 0.4f;
                if (arg0->xz_velocity > 14.0f) {
                    anim = 0x117;
                    speed = arg1 / 26.0f + 0.5f;
                }
                break;
            case 0xA8:
            case 0xA9:
                if (arg0->xz_velocity > 14.0f) {
                    anim = 0x1B1;
                    speed = arg1 / 22.0f + 0.4f;
                } else {
                    anim = 0x1B0;
                    speed = arg1 * 0.0625f + 0.6f;
                }
                break;
            case 0x13:
                anim = 0x14C;
                speed = arg1 / 6.0f;
                break;
            case 0x89:
                anim = 0x1FB;
                speed = arg1 / 6.0f;
                break;
            default:
                if (arg0->xz_velocity > 14.0f) {
                    anim = 0x2E4;
                    speed = arg1 * 0.0625f + 0.5f;
                } else {
                    anim = 0xD7;
                    speed = arg1 / 6.0f + 0.4f;
                }
                break;
            }
        }
    } else if (arg3 != 0 && inner->currentAction == 0) {
        anim = arg3;
        speed = arg1 / 15.0f + 0.6f;
    } else if (2.6f < arg0->stickSpeed && (inner->walkAttributes & 1)) {
        arg0->speedPercent = 0x28;
        blend = 5.0f;
        speed = arg0->stickSpeed / 15.0f + 0.5f;
        anim = func_1504C0B8();
    } else if (inner->currentAction == 0x16) {
        if (arg0->stickSpeed >= 1.0f) {
            anim = inner->unk_1B2 != 0 ? 0x2C6 : 0xE8;
            arg0->speedPercent = 0x1E;
            speed = arg1 * 0.0625f + 0.6f;
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 9) {
        if (arg0->stickSpeed >= 1.0f) {
            if (gMultiplayer == 0) {
                arg0->speedPercent = 0x37;
            }
            anim = 0x7E;
            if (gMultiplayer == 0) {
                speed = arg1 * 0.0625f + 0.6f;
            } else if (arg0->stickSpeed >= 20.0f) {
                anim = 0x22C;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x38) {
        if (arg0->stickSpeed >= 1.0f) {
            anim = 0x1E1;
            if (arg0->stickSpeed >= 20.0f) {
                anim = 0x1E2;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x39) {
        if (arg0->animationId.uh != 0x1EB) {
            if (arg0->stickSpeed >= 1.0f) {
                anim = 0x1EC;
                if (arg0->stickSpeed >= 20.0f) {
                    anim = 0x1ED;
                    speed = arg1 / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (inner->currentAction == 0x37) {
        if (arg0->animationId.uh != 0x1F4) {
            if (arg0->stickSpeed >= 1.0f) {
                anim = 0x1F5;
                if (arg0->stickSpeed >= 20.0f) {
                    anim = 0x1F6;
                    speed = arg1 / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (inner->currentAction == 0x3B) {
        if (arg0->animationId.uh != 0x222 && arg0->animationId.uh != 0x236) {
            if (arg0->stickSpeed >= 1.0f || inner->doorWalkTimer > 0) {
                anim = 0x223;
                arg0->speedPercent = 0x37;
                if (arg0->stickSpeed >= 20.0f) {
                    anim = 0x224;
                    speed = arg1 / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (inner->currentAction == 0x12 || inner->currentAction == 0x18 || inner->currentAction == 0x41) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x50;
            anim = 0xEC;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 20.0f) {
                anim = 0xF8;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x24) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x50;
            anim = 0x158;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 20.0f) {
                anim = 0x159;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x22) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x50;
            anim = 0x15B;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 20.0f) {
                anim = 0x15C;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x21) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x6E;
            anim = 0x123;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 15.0f) {
                anim = 0x124;
                speed = arg1 / 27.0f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x26) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x50;
            anim = 0x178;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 20.0f) {
                anim = 0x179;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x3A) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x50;
            anim = 0x1FB;
            speed = arg1 * 0.0625f + 0.6f;
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x25) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x50;
            anim = 0xD7;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 20.0f) {
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x2D || inner->currentAction == 0x2E) {
        if (arg0->stickSpeed >= 1.0f) {
            anim = 0x1B0;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 20.0f) {
                anim = 0x1B1;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x23) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x50;
            anim = 0x161;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 20.0f) {
                anim = 0x162;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x15) {
        if (arg0->stickSpeed >= 1.0f) {
            arg0->speedPercent = 0x50;
            anim = 0xED;
            speed = arg1 * 0.0625f + 0.6f;
            if (arg0->stickSpeed >= 20.0f) {
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->currentAction == 0x19 || inner->currentAction == 0x40) {
        if (arg0->xz_velocity >= 1.0f) {
            anim = 0x112;
            blend = 8.0f;
            speed = arg1 * 0.125f + 0.3f;
            if (arg0->xz_velocity >= 18.0f) {
                anim = 0x111;
                speed = arg1 / 20.0f + 0.3f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner->injured != 0 && arg2 > 1.0f) {
        anim = 0x6D;
        speed = arg1 / 6.5f + 0.3f;
        arg0->speedPercent = 0x28;
        blend = 8.0f;
    } else if (inner->drunkenness > 0) {
        if (arg2 < 1.0f) {
            speed = 1.0f;
            anim = func_1504C078();
        } else {
            anim = inner->drunkWalk;
            speed = arg1 / 6.0f + 0.3f;
            blend = 16.0f;
        }
    } else if (inner->environmentSuit != 0) {
        blend = 5.0f;
        if (gActorPad->button & 0x2000) {
            if (arg0->animationId.uh != 0x283) {
                arg0->xz_velocity *= 0.2f;
                gActorEventParameter = 0xFF010604;
                actor_event_play_channel2_to_1800();
                speed = 1.0f;
            }
            anim = 0x283;
            arg0->disable_run = 3;
            arg0->disable_jump = 3;
        } else {
            if (arg0->animationId.uh == 0x283) {
                gActorEventParameter = 0xFF010604;
                actor_event_play_channel2_to_1800();
            }
            if (arg0->stickSpeed >= 1.0f && arg0->disable_run == 0) {
                arg0->speedPercent = 0x2D;
                speed = arg0->xz_velocity / 9.0f;
                anim = 0x4E;
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        }
    } else if ((inner->walkAttributes & 2) && arg0->stickSpeed >= 1.0f) {
        inner->turn = 0x1C;
        arg0->speedPercent = 0xF;
        speed = arg4 / 5.0f + 0.3f;
        blend = 8.0f;
        anim = 0x64;
        if (random_u32() % 1000 >= 988) {
            anim = (random_u32() & 1) + 0x65;
            speed = 0.65f;
            arg0->disable_run = 0xFF;
            arg0->counter5 = 0xFF;
        }
    }
    if (anim != 0 && anim != 999) {
        actor_play_animation(arg0, anim & 0xFFFF, speed, blend, 0.0f, 0.0f, 0);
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
void func_150D8B88(void *);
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
s32 D_1000EC24(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);
s32 D_1000EFB4(void *, s32, s32 *, u8 *, s32, s32 *, u16 *);
s32 func_151037DC(s32, s32, s32, s32);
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
                if (((Game90840Inner *)actor->extension)->field_72 == 0 || reset != 0) {
                    actor->disable_run = 0xFF;
                    actor->disable_jump = 0xFF;
                    actor->counter5 = 0xFF;
                    anim = D_800996A0[index][3];
                    actor->extension->actionStage = 3;
                    ((Game90840Inner *)actor->extension)->field_72 = 90;
                    notify = 1;
                }
            } else if (((Game90840Inner *)actor->extension)->field_72 == 0) {
                if (actor->camera->aiming != 1 &&
                    actor->camera->aiming != 3) {
                    ((Game90840Inner *)actor->extension)->field_1B = 0;
                    actor->extension->actionStage = 1;
                    anim = D_800996A0[index][0];
                    actor->counter5 = 0xFF;
                    actor->disable_run = 0xFF;
                    ((Game90840Inner *)actor->extension)->field_72 = 90;
                }
            }
            pressed &= ~0x4000;
        }
        if (actor->extension->currentAction != 0 && (pressed & 0x2000) && anim == 0 &&
            actor->animationId.uh == D_800996A0[index][1]) {
            anim = D_800996A0[index][2];
            ((Game90840Inner *)actor->extension)->field_1B++;
        }
        if ((actor->animationId.uh == D_800996A0[index][1] || actor->animationId.uh == D_800996A0[index][0] ||
             actor->animationId.uh == D_800996A0[index][2] || anim != 0) &&
            anim != D_800996A0[index][3]) {
            actor->extension->currentAction = desired;
            gActorPad->button &= ~0x2000;
            notify = 1;
        } else {
            actor->extension->currentAction = 0;
        }
        if (D_800C3A58 != 0) {
            if (actor->extension->actionStage == 1 || actor->extension->actionStage == 2) {
                anim = D_800996A0[index][1];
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
                if ((pressed & 0x2000) && ((Game90840Inner *)actor->extension)->field_72 == 0) {
                    actor->counter5 = 0xF;
                    ((Game90840Inner *)actor->extension)->shotRequests |= 3;
                    gActorShotRequestsPending = 1;
                    anim = fireAnim;
                    frame = 6.0f;
                    ((Game90840Inner *)actor->extension)->field_72 = 40;
                }
            } else if ((pressed & 0x2000) && delay <= 0.0f && actor->disable_run == 0 &&
                       ((Game90840Inner *)actor->extension)->field_72 == 0) {
                ((Game90840Inner *)actor->extension)->field_72 = 40;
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
                ((Game90840Inner *)actor->extension)->field_D = 0;
                actor->counter5 = 0;
            }
            if (flag != 0) {
                clearAction = 0;
            }
        } else if (actor->extension->hangover == 0) {
            if (((Game90840Inner *)actor->extension)->field_8 != 0) {
                ((Game90840Inner *)actor->extension)->field_8 -= gFrameSteps;
                if (((Game90840Inner *)actor->extension)->field_8 < 100) {
                    ((Game90840Inner *)actor->extension)->field_E = 0xAD;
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
                        ((Game90840Inner *)actor->extension)->field_D = 0;
                        speed = 1.6f;
                    }
                } else if (actor->extension->currentAction == 3 && actor->disable_run != 0xFF) {
                    actor->extension->currentAction = 3;
                    anim = 0x2C;
                    if (gMultiplayer != 0) {
                        actor->disable_jump = 10;
                    }
                    D_800CC2B2 = gActorPad->stick_x * 150;
                    if (actor->extension->computerControlled != 0) {
                        actor->extension->aimYawOffset = 0;
                    } else if (D_800CC2B2 < -0x1F40 && actor->extension->aimYawOffset < -0x1B58) {
                        actor->moveAngle = actor->facingAngle = actor->moveAngle + gActorTimeStepPercent * 7;
                        anim = 0xE0;
                        speed = 3.0f;
                    } else if (D_800CC2B2 > 0x1F40 && actor->extension->aimYawOffset > 0x1B58) {
                        actor->moveAngle = actor->facingAngle = actor->moveAngle - gActorTimeStepPercent * 7;
                        anim = 0xE0;
                        speed = 3.0f;
                    }
                    D_800CC2B4 = 10.0f;
                    blend = 8.0f;
                    actor->disable_run = 0x10;
                    actor->counter5 = 0x10;
                    if (((Game90840Inner *)actor->extension)->field_D == 0) {
                        ((Game90840Inner *)actor->extension)->field_D = 1;
                        func_150D8B88(actor);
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
                    ((Game90840Inner *)actor->extension)->field_28 = gZones[12].x;
                    ((Game90840Inner *)actor->extension)->field_2C = gZones[12].z;
                    liquid_stream_create(5);
                } else {
                    ((Game90840Inner *)actor->extension)->field_28 = gZones[2].x;
                    ((Game90840Inner *)actor->extension)->field_2C = gZones[2].z;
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
            if ((pressed & 0x4000) && delay <= 0.0f && ((Game90840Inner *)actor->extension)->field_72 == 0) {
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
            if ((pressed & 0x4000) && delay <= 0.0f && ((Game90840Inner *)actor->extension)->field_72 == 0) {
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
                other->scriptCommand = (struct216 *)actor_find_script_command(1, mode);
                other->unk21C = 0;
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
            ((Game90840Inner *)actor->extension)->field_17 = 1;
        }
        break;
    case 9: {
        s16 delta;

        if (D_800C3A58 != 0) {
            if (actor->extension->actionStage == 1 || actor->extension->actionStage == 2) {
                func_15063404(actor);
            } else {
                func_150634E4(actor);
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
                func_150634E4(actor);
            } else if (reset != 0) {
                speed = 1.4f;
                pressed |= 0x4000;
                anim = func_15063E84(actor, 0x7D, 1, 0, pressed);
                if (anim == 999) {
                    func_150634E4(actor);
                }
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->disable_jump = 10;
                if (actor->extension->matrix_physics != 0) {
                    if ((held & 0x2000) && actor->timeScale < 0.6f) {
                        u16 previous;

                        previous = ((Game90840Inner *)actor->extension)->field_7E;

                        ((Game90840Inner *)actor->extension)->field_7E += (gActorTimeStepPercent * 4) / 3;
                        if ((previous ^ ((Game90840Inner *)actor->extension)->field_7E) & 0x100) {
                            gActorEventParameter = 0x13;
                            if (((Game90840Inner *)actor->extension)->field_7E & 0x200) {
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
                        u8 next = (((Game90840Inner *)actor->extension)->field_7E * 2) | 1;

                        ((Game90840Inner *)actor->extension)->field_7E = (((Game90840Inner *)actor->extension)->field_7E & 0xFF00) | next;
                    }
                } else {
                    func_15063A38(actor, held, 0x2010);
                    if (actor->animationId.uh != 0x11A && actor->animationId.uh != 0x7B) {
                        u8 smoke;

                        smoke = 0;
                        if (!(held & 0x2000) && (((Game90840Inner *)actor->extension)->field_88 & 0x2000)) {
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
                                    ((Game90840Inner *)actor->extension)->field_3C = 3;
                                } else {
                                    ((Game90840Inner *)actor->extension)->field_3C = 0;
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
                                sound_start_dynamic(0x2CF, actor->x_position, actor->y_position, actor->z_position, 0x7FFF, 1000, 500, D_1000EFB4,
                                              (s32)actor, (s32)D_800996C0, 0, 0);
                                if ((actor->id == 0x3B || actor->id == 0x80) && !(random_u32() & 3)) {
                                    s32 voice;

                                    if (actor->id == 0x3B) {
                                        voice = sound_pick_variant(0x543, 4);
                                    } else {
                                        voice = sound_pick_variant(0x57C, 6);
                                    }
                                    sound_start_dynamic(voice, actor->x_position, actor->y_position, actor->z_position, 0x7FFF, 1000, 500, D_1000EFB4, (s32)actor,
                                                  (s32)D_800996C0, 0, 0);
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
                            anim = func_15063E84(actor, 0x7D, 1, 0, pressed);
                        }
                        if (smoke != 0) {
                            gun_smoke_create_both_hands(actor);
                        }
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = func_15063E84(actor, 0x7B, 1, desired, pressed);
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
                func_15063A38(actor, held, 0x2010);
                if (actor->animationId.uh != 0x1DD) {
                    u8 smoke;

                    smoke = 0;
                    if (!(held & 0x2000) && (((Game90840Inner *)actor->extension)->field_88 & 0x2000)) {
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
                                ((Game90840Inner *)actor->extension)->field_3C = 3;
                                actor->extension->aimYawOffset = 0;
                            }
                        } else {
                            anim = 0x1E0;
                        }
                        blend = 0;
                        actor->counter5 = 8;
                        if (actor->animationId.uh != 0x1E0 && actor->animationId.uh != 0x253 && actor->animationId.uh != 0x254) {
                            gun_smoke_stop(actor);
                            sound_start_dynamic(0x2CF, actor->x_position, actor->y_position, actor->z_position, 0x7FFF, 1000, 500, D_1000EFB4,
                                          (s32)actor, (s32)D_800996C8, 0, 0);
                            if ((actor->id == 0x3B || actor->id == 0x80) && !(random_u32() & 3)) {
                                s32 voice;

                                if (actor->id == 0x3B) {
                                    voice = sound_pick_variant(0x543, 4);
                                } else {
                                    voice = sound_pick_variant(0x57C, 6);
                                }
                                sound_start_dynamic(voice, actor->x_position, actor->y_position, actor->z_position, 0x7FFF, 1000, 500, D_1000EFB4, (s32)actor,
                                              (s32)D_800996C8, 0, 0);
                            }
                        }
                        ((Game90840Inner *)actor->extension)->field_1A4 += gFrameTicks * 10;
                        if (((Game90840Inner *)actor->extension)->field_1A2 >= 0xB0) {
                            ((Game90840Inner *)actor->extension)->field_1A2 = 0xAF;
                        }
                        ((Game90840Inner *)actor->extension)->field_1A2 += ((Game90840Inner *)actor->extension)->field_1A4 * gFrameTicks;
                        if (((Game90840Inner *)actor->extension)->field_1A2 > 0x1E00) {
                            ((Game90840Inner *)actor->extension)->field_1A2 = 0x1E00;
                        }
                    } else {
                        speed = 1.4f;
                        anim = func_15063E84(actor, 0x1DE, 1, 0, pressed);
                        ((Game90840Inner *)actor->extension)->field_1A2 = 0;
                        ((Game90840Inner *)actor->extension)->field_1A4 = 0;
                    }
                    if (smoke != 0) {
                        gun_smoke_create(actor, 5, 0x78, 0xFF, 1);
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = func_15063E84(actor, 0x1DD, 1, desired, pressed);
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
                func_15063A38(actor, held, 0x2010);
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
                        sound_stop_dynamic(func_151037DC, actor, actor->unique_id);
                        voice = (random_u32() & 1) + 0x2F3;
                        sound_start_dynamic(voice, actor->x_position, actor->y_position, actor->z_position, 0x7D00, 1500, 500, func_151037DC, (s32)actor,
                                      actor->unique_id, 0, 0);
                        if (actor->camera != NULL) {
                            sound_play_at_actor_delayed((random_u32() % 3) + 0x2EB, actor, 0x7D00, 100, 120, 30);
                        }
                    } else {
                        speed = 1.4f;
                        anim = func_15063E84(actor, 0x1EF, 1, 0, pressed);
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = func_15063E84(actor, 0x1EE, 1, desired, pressed);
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
                func_15063A38(actor, held, 0x2010);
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
                    anim = func_15063E84(actor, 0x1F8, 1, 0, pressed);
                }
            }
        } else {
            speed = 1.4f;
            anim = func_15063E84(actor, 0x1F7, 1, desired, pressed);
        }
        break;
    case 0xB:
        if (actor->animationId.uh == 0x68) {
            if (actor->animation->animationTime < 68.0f && actor->unk222 != 0) {
                D_800CC2B2 = actor->facingAngle - func_15063390(actor) - 0x2000;
            }
            anim = 999;
            D_800CC2B4 = 4.0f;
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
                    anim = func_15063E84(actor, 0x78, 1, 0, pressed);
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
                anim = func_15063E84(actor, 0x78, 1, 0, pressed);
                if (anim == 999 && reset != 0) {
                    actor_remove_attachment_set(actor, 0x24);
                    actor->extension->actionStage = 0;
                    actor->counter5 = 0;
                }
            } else if ((pressed & 0x2000) && actor->animationId.uh != 0x76 && actor->extension->attackDelay == 0) {
                if (((Game90840Inner *)actor->extension)->field_1B2 != 0) {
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
                    camera_start_view_animation((struct Game159940Object *)actor->camera, 0);
                }
                actor->extension->attackDelay = 120;
            } else if (actor->extension->firstPersonView != 0 && actor->camera != NULL && actor->id == 0x80 &&
                       sound_actor_is_playing(actor) == 0 && !(random_u32() & 0x7F)) {
                actor_play_sound(sound_pick_variant(0x568, 4), actor);
            }
        } else {
            anim = func_15063E84(actor, 0x76, 1, desired, pressed);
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
                    anim = func_150641D8(actor, 0x113, 0x113, 0x119);
                    actor->disable_run = 0xFF;
                } else {
                    anim = func_15063E84(actor, holdAnim, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, enterAnim, 1, desired, pressed);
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
            D_800CC2B2 = gActorPad->stick_x * 200;
            actor->disable_jump = 10;
            if ((held & 0x2000) && actor->animationId.uh != 0xBE) {
                anim = 0xC1;
                speed = 1.0f;
            } else {
                anim = func_15063E84(actor, 0xC0, 1, 0, pressed);
            }
        } else {
            anim = func_15063E84(actor, 0xBE, 1, desired, pressed);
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
                func_15063A38(actor, held, 0x2010);
                if ((held & 0x2000) && actor->animationId.uh != 0x168) {
                    if (actor->xz_velocity != 0.0f) {
                        actor->speedPercent = 0x50;
                        ((Game90840Inner *)actor->extension)->field_3C = 3;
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
                    anim = func_15063E84(actor, 0xE4, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0x168, 1, desired, pressed);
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
                if ((gActorPad->button & 0x2000) || (((Game90840Inner *)actor->extension)->field_88 & 0x2000)) {
                    ((Game90840Inner *)actor->extension)->shotRequests |= 1;
                    gActorShotRequestsPending = 1;
                }
                if (enterAnim != actor->animationId.uh) {
                    if (!(gActorPad->button & 0x2000) && (((Game90840Inner *)actor->extension)->field_88 & 0x2000) &&
                        actor->extension->attackDelay == 0) {
                        ((Game90840Inner *)actor->extension)->shotRequests |= 2;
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
                    anim = func_15063E84(actor, 0xC6, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, enterAnim, 1, desired, pressed);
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

            previous = ((Game90840Inner *)actor->extension)->field_18;
            actor->counter5 = 0xFF;
            actor->disable_run = 0xFF;
            if (((Game90840Inner *)actor->extension)->field_18 >= 0) {
                ((Game90840Inner *)actor->extension)->field_18 -= 20;
            } else {
                ((Game90840Inner *)actor->extension)->field_18 += 20;
            }
            if ((previous ^ ((Game90840Inner *)actor->extension)->field_18) & 0x8000) {
                ((Game90840Inner *)actor->extension)->field_18 = 0;
            }
            if (actor->stickSpeed > 10.0f) {
                diff = actor->extension->wantedHeading - ((Game90840Inner *)actor->extension)->field_7E;
                if (diff < 0x2000 && diff > -0x2000 && (diff > 0x100 || diff < -0x100)) {
                    if (diff & 0x8000) {
                        ((Game90840Inner *)actor->extension)->field_18 -= 40;
                    } else {
                        ((Game90840Inner *)actor->extension)->field_18 += 40;
                    }
                    if (((Game90840Inner *)actor->extension)->field_18 > 0x1000) {
                        ((Game90840Inner *)actor->extension)->field_18 = 0x1000;
                    }
                    if (((Game90840Inner *)actor->extension)->field_18 < -0x1000) {
                        ((Game90840Inner *)actor->extension)->field_18 = -0x1000;
                    }
                }
            }
            actor->moveAngle = actor->facingAngle = actor->facingAngle + (((Game90840Inner *)actor->extension)->field_18 * gActorTimeStepPercent) / 100;
            if (((Game90840Inner *)actor->extension)->field_18 > 0x200 || ((Game90840Inner *)actor->extension)->field_18 < -0x200) {
                after = gActorCameraYaw - actor->facingAngle;
                if (((before < 0x1000 || before > 0xF000) && after >= 0x1000 && after < 0x7000 &&
                     ((Game90840Inner *)actor->extension)->field_18 < 0) ||
                    (before > 0x7000 && after <= 0x7000 && ((Game90840Inner *)actor->extension)->field_18 > 0)) {
                    gActorEventParameter = 0xFF0105B6;
                    actor_event_play_channel2_to_1800();
                }
            }
            ((Game90840Inner *)actor->extension)->field_7E = actor->extension->wantedHeading;
            anim = 0x288;
            spin = fabsf(((Game90840Inner *)actor->extension)->field_18);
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
                        anim = func_150641D8(actor, 0x129, 0x12A, 0x128);
                        speed = 1.3f;
                        actor->disable_run = 0xFF;
                    } else {
                        anim = func_15063E84(actor, 0x121, 1, 0, pressed);
                        speed = 1.4f;
                    }
                }
            } else {
                anim = func_15063E84(actor, 0x120, 1, desired, pressed);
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
                    anim = func_150641D8(actor, 0x15F, 0x15F, 0x15F);
                    speed = 1.3f;
                    actor->disable_run = 0xFF;
                } else {
                    anim = func_15063E84(actor, 0x15E, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0x15D, 1, desired, pressed);
        }
        break;
    case 0x24: {
        if (reset != 0) {
            if (desired == actor->extension->currentAction) {
                s32 stop;

                stop = 1;
                if ((s32)actor->heightAboveGround == 0 && actor->extension->actionStage == 2) {
                    pressed |= 0x4000;
                    anim = func_15063E84(actor, 0x155, 1, 0, pressed);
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
                    ((gActorPad->button & 0x2000) || (((Game90840Inner *)actor->extension)->field_88 & 0x2000))) {
                    ((Game90840Inner *)actor->extension)->shotRequests |= 1;
                    gActorShotRequestsPending = 1;
                }
                if (actor->animationId.uh != 0x152) {
                    if (!(gActorPad->button & 0x2000) && (((Game90840Inner *)actor->extension)->field_88 & 0x2000) &&
                        actor->animationId.uh == 0x157 && actor->extension->attackDelay == 0) {
                        ((Game90840Inner *)actor->extension)->shotRequests |= 2;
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
                    anim = func_15063E84(actor, 0x155, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0x152, 1, desired, pressed);
        }
    }
        break;
    case 0x3B:
        if (D_800C3A58 != 0) {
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
                anim = func_15063E84(actor, 0x226, 1, 0, pressed);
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
                func_15063A38(actor, held, 0x2010);
                if (actor->extension->attackDelay == 0 && ((gActorButtonsHeld & 0x2000) || (((Game90840Inner *)actor->extension)->field_88 & 0x2000))) {
                    if (actor->extension->aimState == 2) {
                        ((Game90840Inner *)actor->extension)->shotRequests |= 4;
                        gActorShotRequestsPending = 1;
                    } else {
                        ((Game90840Inner *)actor->extension)->shotRequests |= 1;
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
                } else if ((((gActorButtonsHeld & 0x10) && !(gActorButtonsHeld & 0x2000) && (((Game90840Inner *)actor->extension)->field_88 & 0x2000)) ||
                            (!(gActorButtonsHeld & 0x10) && (gActorPadPressed & 0x2000))) &&
                           actor->animationId.uh != 0x225 && actor->animationId.uh != 0x222 && actor->animationId.uh != 0x236 &&
                           actor->animationId.uh != 0x227 && actor->animationId.uh != 0x237 && actor->extension->attackDelay == 0) {
                    if (gActorPad->button & 0x10) {
                        if (random_u32() & 3) {
                            anim = 0x227;
                        } else {
                            anim = 0x237;
                        }
                        ((Game90840Inner *)actor->extension)->shotRequests |= 2;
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
                        if (actor->stickSpeed >= 1.0f || ((Game90840Inner *)actor->extension)->field_23 > 0) {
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
                    anim = func_15063E84(actor, 0x226, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0x225, 1, desired, pressed);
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
                if ((gActorPad->button & 0x2000) || (((Game90840Inner *)actor->extension)->field_88 & 0x2000)) {
                    if (actor->extension->aimState == 2) {
                        ((Game90840Inner *)actor->extension)->shotRequests |= 8;
                        gActorShotRequestsPending = 1;
                    } else {
                        ((Game90840Inner *)actor->extension)->shotRequests |= 1;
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
                } else if (!(gActorPad->button & 0x2000) && (((Game90840Inner *)actor->extension)->field_88 & 0x2000) &&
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
                    anim = func_15063E84(actor, 0xC6, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0xC4, 1, desired, pressed);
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
                    ((gActorPad->button & 0x2000) || (((Game90840Inner *)actor->extension)->field_88 & 0x2000))) {
                    ((Game90840Inner *)actor->extension)->shotRequests |= 1;
                    gActorShotRequestsPending = 1;
                }
                if (actor->animationId.uh != 0x163) {
                    if (((Game90840Inner *)actor->extension)->field_199 >= 6 || ((pressed & 0x8000) && actor->animationId.uh != 0x26E)) {
                        if (actor->heightAboveGround == 0.0f) {
                            actor->disable_run = 0xFF;
                            actor->counter5 = 0xFF;
                            actor->extension->attackDelay = 180;
                            anim = 0x26E;
                            ((Game90840Inner *)actor->extension)->field_199 = 0;
                        }
                    } else if (!(gActorPad->button & 0x2000) && (((Game90840Inner *)actor->extension)->field_88 & 0x2000) &&
                               actor->animationId.uh == 0x165 && actor->extension->attackDelay == 0) {
                        ((Game90840Inner *)actor->extension)->shotRequests |= 2;
                        gActorShotRequestsPending = 1;
                        blend = 0;
                        actor->disable_run = 0xFF;
                        actor->counter5 = 0xFF;
                        anim = 0x167;
                        ((Game90840Inner *)actor->extension)->field_199++;
                        actor->extension->attackDelay = 30;
                    } else if (actor->animationId.uh != 0x167) {
                        anim = 0x165;
                    }
                }
            } else {
                actor->disable_jump = 0x14;
                if (actor->animationId.uh != 0x163 &&
                    (((Game90840Inner *)actor->extension)->field_199 >= 6 || ((pressed & 0x8000) && actor->animationId.uh != 0x26E))) {
                    if (actor->heightAboveGround == 0.0f) {
                        actor->disable_run = 0xFF;
                        actor->counter5 = 0xFF;
                        actor->extension->attackDelay = 180;
                        anim = 0x26E;
                        ((Game90840Inner *)actor->extension)->field_199 = 0;
                    }
                } else if ((pressed & 0x2000) && actor->animationId.uh != 0x163 && actor->animationId.uh != 0x166 &&
                           actor->extension->attackDelay == 0) {
                    blend = 0;
                    actor->disable_run = 0xFF;
                    actor->counter5 = 0xFF;
                    anim = 0x166;
                    ((Game90840Inner *)actor->extension)->field_199++;
                    actor->extension->attackDelay = 30;
                } else {
                    anim = func_15063E84(actor, 0x164, 1, 0, pressed);
                    if (anim == 0x163) {
                        ((Game90840Inner *)actor->extension)->field_199 = 0;
                    }
                }
            }
        } else {
            anim = func_15063E84(actor, 0x163, 1, desired, pressed);
        }
        break;
    case 0x17: {
        s32 allowed;
        f32 angle;

        anim = 999;
        if ((pressed & 0x4000) && delay <= 0.0f) {
            allowed = 1;
            if (((Game90840Inner *)actor->extension)->field_7A != 0) {
                angle = math_angle_difference(gZones[((Game90840Inner *)actor->extension)->field_7A].yaw, actor->yaw);
                if (gZones[((Game90840Inner *)actor->extension)->field_7A].unk_18.w != 0 && (angle < -90.0f || angle > 90.0f)) {
                    allowed = 0;
                }
            }
            if (allowed != 0) {
                actor->disable_run = 0xFF;
                actor->counter5 = 0xFF;
                actor->extension->currentAction = 0x17;
                anim = 0x8E;
                actor->moveAngle = (u32)(gZones[((Game90840Inner *)actor->extension)->field_7A].yaw * 182.04445f) - 0x4000;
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
                ((Game90840Inner *)actor->extension)->field_199 = 1;
                if (kind != other->animationId.uh || (D_800C3A58 != 0 && boost != 0)) {
                    actor_gunfire_create(other, actor, 0, kind);
                    sound_stop_actor(other);
                    if (actor->id == 0x80 && !(random_u32() & 3)) {
                        sound_start_dynamic(sound_pick_variant(0x57C, 6), actor->x_position, actor->y_position, actor->z_position, 0x7FFF, 1000, 500,
                                      D_1000EFB4, (s32)actor, (s32)D_800996D0, 0, 0);
                    }
                }
                if (gFrameTicks < actor->extension->gunBeforeReload) {
                    actor->extension->gunBeforeReload -= gFrameTicks;
                } else {
                    next = quietAnim;
                    sound_stop_actor_channel2(other);
                }
            } else if (D_800C3A58 != 0 && boost != other->scriptKey && boost != 0) {
                other->scriptKey = boost;
                other->scriptCommand = 0;
            } else if (((Game90840Inner *)actor->extension)->field_199 == 1) {
                ((Game90840Inner *)actor->extension)->field_199 = 0;
                if (sound_find_dynamic(D_1000EC24, -1, -1) == -1) {
                    sound_start_dynamic((random_u32() % 3) + 0x618, actor->x_position, actor->y_position, actor->z_position, 0x7D00, 500, 200,
                                  D_1000EC24, 30, 0, 0x300, 0);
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
                              D_1000EC24, 30, 0, 0x300, 0);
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
            func_15063A38(actor, held, 0x10);
            if (actor->extension->grenadeThrowStage == 1) {
                if (desired != actor->extension->currentAction) {
                    actor->extension->currentAction = desired;
                    actor->extension->actionStage = 1;
                    actor->disable_run = 0x1E;
                    actor->disable_jump = 0x1E;
                    actor->counter5 = 0x1E;
                    actor->extension->grenadeThrowStage = 2;
                    anim = holdAnim;
                    ((Game90840Inner *)actor->extension)->field_19C = 240;
                    actor->extension->attackCount++;
                }
            } else if (actor->extension->grenadeThrowStage == 2) {
                if (!(gActorButtonsHeld & 4) && !(actor->unk2F8 & 0x10)) {
                    actor->extension->grenadeThrowStage = 3;
                }
                if (gFrameTicks < ((Game90840Inner *)actor->extension)->field_19C) {
                    ((Game90840Inner *)actor->extension)->field_19C -= gFrameTicks;
                } else {
                    actor->extension->grenadeThrowStage = 0;
                    actor->extension->currentAction = 0;
                    actor->immune = 0;
                    func_15063B64(actor);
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
                spawned = func_15063C60(actor, kind);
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
            func_15063A38(actor, held, 0x10);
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
                spawned = func_15063C60(actor, kind);
                if (spawned != NULL) {
                    f32 power = (0xF0 - spawned->unk2E4.w) * 210.0f / 240.0f;

                    power += 40.0f;
                    spawned->parentIndexPlusOne = 0;
                    if (actor->extension->aimState != 0) {
                        angle = (30.0f - ((Game90840Inner *)actor->extension)->field_170) * 182.04445f;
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
            if (((Game90840Inner *)actor->extension)->field_12C >= gFrameTicks) {
                ((Game90840Inner *)actor->extension)->field_12C -= gFrameTicks;
                actor->speedPercent = 0x96;
            } else {
                actor->speedPercent = 0x4B;
                ((Game90840Inner *)actor->extension)->field_12C = 0;
            }
        }
        break;
    }
    if (reset != 0 || flag != 0) {
        ((Game90840Inner *)actor->extension)->field_72 = 0;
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
        actor->extension->unk58 = 1;
    }
    if (sound != 0) {
        actor_play_sound(sound, actor);
    }
    if (handled != 0) {
        return 1000;
    }
    return anim;
}
