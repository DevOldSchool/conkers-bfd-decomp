#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_mesh_and_sway.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

typedef struct ObjectSwingState {
    f32 wobblePhase;
    f32 angularVelocity;
    f32 angularAcceleration;
    f32 accelerationStep;
} ObjectSwingState;

f32 fabsf(f32);
#pragma intrinsic(fabsf)

void placed_object_update_jitter_tilt(PlacedObject *object) {
    f32 scale = (f32)object->settings.w;
    u32 roll;
    f32 diff;

    if (object->unk_7C.f != 75.0f * scale * 0.01f) {
        diff = 75.0f * scale * 0.01f - object->unk_7C.f;
        if (fabsf(diff) < 1.0f) {
            object->unk_7C.f = 75.0f * scale * 0.01f;
        } else {
            object->unk_7C.f += (diff < 0.0f) ? -1 : 1;
        }
        object->unk_80.f = 0.0f;
    } else {
        roll = random_u32() % 1000U;
        if ((s32)roll < 0x1F4) {
            object->unk_84.f = (s32)roll * 5.0f * scale * 0.002f * 0.01f;
        }
        diff = object->unk_84.f - object->unk_80.f;
        object->unk_80.f += diff * 0.4f;
    }
    object->angleX = object->unk_7C.f + object->unk_80.f;
}

s32 cutscene_has_object_track(s32, s32);
void placed_object_sync_door_group(void *, s32);
void placed_object_play_sound(void *, s32, s32, s16, s32, s32);
void sound_stop(u16);

/* unk_7C and unk_80 hold the closed x and z, the first with bit 31 set; unk_84 is the speed. */
void placed_object_update_sliding_door(PlacedObject *object) {
    f32 speed;
    f32 limit;
    s32 state;
    s32 mode;
    s32 targetX;
    s32 targetY;
    s32 delta;
    s32 moveX;
    s32 strict;
    s32 sound;

    limit = 7.0f;
    moveX = 0;
    strict = 0;
    sound = 0;
    if (gCutsceneState[0] == 1) {
        if (cutscene_has_object_track(object - gPlacedObjects, 0) != 0) {
            return;
        }
    }
    if (object->unk_7C.w == 0) {
        object->unk_7C.w = object->x | 0x80000000;
        object->unk_80.w = object->z;
    }
    targetX = (s16)object->unk_7C.w;
    targetY = object->unk_80.w;
    mode = object->settings.w & 0x3FF;
    if (mode >= 4 && mode < 7) {
        placed_object_sync_door_group(object, 1);
    }
    state = object->state & 3;
    if (state == 3 || state == 2) {
        switch (mode) {
        case 0:
            targetX = -0x45;
            targetY = -0x78;
            if (state == 2) {
                sound = 0x4E;
            }
            moveX = 1;
            break;
        case 1:
            targetX = -0x45;
            targetY = 0x78;
            moveX = 1;
            break;
        case 2:
            targetX = 0x64;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        case 3:
            targetX = 0;
            break;
        case 4:
            limit = 15.0f;
            targetX = 0x10E;
            targetY = -0x756;
            strict = 1;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        case 5:
            targetY = 0x8C;
            if (state == 2) {
                sound = 0x4C1;
            }
            break;
        case 6:
            targetY = -0x8C;
            break;
        case 7:
            limit = 15.0f;
            targetX = -0x1004;
            targetY = 0x1A6;
            moveX = 1;
            if (state == 2) {
                sound = 0x4E;
            }
            break;
        }
    } else {
        switch (mode) {
        case 4:
            limit = 15.0f;
            moveX = 1;
            if (state == 1) {
                sound = 0x4E;
            }
            break;
        case 7:
            limit = 15.0f;
            strict = 1;
            if (state == 1) {
                sound = 0x4E;
            }
            break;
        }
    }
    if (sound != 0) {
        placed_object_play_sound(object, sound, 0x7D00, 100, 0x9C4, 1);
    }
    speed = object->unk_84.f;
    if (state == 0 || state == 3) {
        speed = 0.0f;
        object->x = targetX;
        object->z = targetY;
    }
    if (speed < limit) {
        speed += (limit - speed) * 0.03f;
    }
    if ((moveX != 0 || targetY == object->z) && targetX != object->x &&
        (strict == 0 || targetY == object->z)) {
        delta = targetX - object->x;
        if (delta < -speed) {
            delta = -speed;
        } else if (speed < delta) {
            delta = speed;
        }
        object->x += delta;
        if (targetX == object->x) {
            speed = 0.0f;
            if (mode == 0) {
                placed_object_play_sound(object, 0x4E, 0x7D00, 100, 0x9C4, 1);
            }
        }
    } else if (targetY != object->z) {
        delta = targetY - object->z;
        if (delta < -speed) {
            delta = -speed;
        } else if (speed < delta) {
            delta = speed;
        }
        object->z += delta;
    } else if (state == 2 || state == 1) {
        s32 next = (state == 2) ? 3 : 0;

        object->state &= ~3;
        object->state |= next;
        if (object->sound != 0) {
            sound_stop(object->sound);
            object->sound = 0;
            placed_object_play_sound(object, 0x4C8, 0x7D00, 100, 0x9C4, 1);
        }
    }
    object->unk_84.f = speed;
}

typedef struct CavernRotation {
    u8 unk_0[8];
    f32 angleZ;
    u8 unk_C[0x30];
    s32 settings;
    u8 unk_40[0x33];
    u8 mode;
    u8 unk_74[8];
    f32 restitution, acceleration, velocity;
} CavernRotation;

f32 math_angle_difference(f32, f32);
void level_colors_blend(s32, s32);
void pulse_track_set_level(s32, f32);

void placed_object_update_cavern_angle(CavernRotation *object) {
    f32 velocity;
    f32 desired;
    f32 angle;
    f32 difference;
    f32 restitution;
    f32 acceleration;
    s32 mode;
    s32 sound;
    s32 target;
    f32 fraction;

    target = ((s16 *)&object->settings)[1];
    mode = object->mode & 3;
    desired = target;
    angle = object->angleZ;
    velocity = object->velocity;
    if (mode == 0 || mode == 1) {
        desired = 0.0f;
    }
    if (mode == 0 || mode == 3) {
        angle = desired;
        velocity = 0.0f;
    }
    if (angle == desired && velocity == 0.0f) {
        goto updateVelocity;
    } else {
        restitution = object->restitution;
        if (restitution == 0.0f) {
            restitution = 0.45f;
        }
        acceleration = object->acceleration;
        if (acceleration == 0.0f) {
            acceleration = 0.5f;
        }
        angle += velocity;
    }
    difference = math_angle_difference(angle, desired);
    if (!(fabsf(difference) < fabsf(velocity))) {
        goto accelerate;
    } else {
        velocity = -velocity * restitution;
    }
    if (fabsf(velocity) < acceleration * 0.05f) {
        velocity = 0.0f;
        angle = desired;
        mode = (desired == 0.0f) ? 0 : 3;
    }
    goto wrapAngle;

accelerate:
    if (difference > 0.0f) {
        velocity += (acceleration - velocity) * 0.01f;
    } else {
        velocity -= (acceleration + velocity) * 0.01f;
    }

wrapAngle:
    if (angle < 0.0f) {
        angle += 360.0f;
    } else if (angle >= 360.0f) {
        angle -= 360.0f;
    }
    object->mode &= ~3;
    object->mode |= mode;
updateVelocity:
    object->velocity = velocity;
    if (gLevelStartKind != 0 || angle != object->angleZ) {
        object->angleZ = angle;
        sound = (object->settings >> 24) & 0xFF;
        if (sound != 0 && target != 0) {
            fraction = fabsf((angle - (f32)target) / (f32)target);
            pulse_track_set_level(sound - 1, fraction);
            level_colors_blend((1.0f - fraction) * 255.0f, sound - 1);
        }
    }
}

f32 cosf(f32);
f32 sinf(f32);

typedef struct NeighborRotationVertex {
    s16 x, y, z;
    u8 unk_6[0xA];
} NeighborRotationVertex;

typedef struct NeighborRotationMesh {
    u8 unk_0[8];
    f32 angleZ;
    u8 unk_C[4];
    s16 x, y, z;
    u8 unk_16[0xA];
    NeighborRotationVertex *buffers[2];
    NeighborRotationVertex *source;
    u8 unk_2C[0x10];
    s32 settings;
    u8 unk_40[0x3C];
    s32 updates;
    f32 previousAngles[2];
    u8 unk_88[0x18];
} NeighborRotationMesh;

void placed_object_rotate_mesh_from_neighbors(NeighborRotationMesh *mesh) {
    const u8 *pairs;
    s32 count;
    s32 dx, dy;
    f32 angle, sine, cosine;
    s32 x, y;
    s32 rotated_y;
    s32 z;
    NeighborRotationMesh *neighbors[2];

    count = 0;
    // RULE-EXCEPTION: uninitialised read, pairs and neighbors are set only when flags == 0 and the reference reloads their homes on both paths (0x1511B838 lw $t9,0x5C($sp); 0x1511B840 lw $s4,0x8C($sp); 0x1511B848 lw $t0,0x60($sp)); setting them unconditionally scores 1259
    if (mesh->settings == 0) {
        pairs = &gPlacedObjectRotationPairs[1];
        count = gPlacedObjectRotationPairs[0];
        neighbors[0] = mesh - 1;
        neighbors[1] = mesh - 2;
    }
    if (mesh->previousAngles[0] != neighbors[0]->angleZ ||
        mesh->previousAngles[1] != neighbors[1]->angleZ) {
        mesh->previousAngles[0] = neighbors[0]->angleZ;
        mesh->previousAngles[1] = neighbors[1]->angleZ;
        mesh->updates = 2;
    }
    if (mesh->updates != 0) {
        mesh->updates--;
        while (count--) {
            dx = neighbors[pairs[1]]->x - mesh->x;
            angle = -neighbors[pairs[1]]->angleZ * 0.017453292f;
            dy = neighbors[pairs[1]]->y - mesh->y;
            sine = sinf(angle);
            cosine = cosf(angle);
            // RULE-EXCEPTION: reuse, x, y and z hold the vertex while it is moved to the pivot, rotated and moved back (0x1511B924 subu $v1,$v1,$s2; 0x1511B92C subu $v0,$v0,$s1; 0x1511B964 addu $a1,$a1,$t7; 0x1511B99C addu $v0,$v0,$s1 update in place); one expression per coordinate scores 845 (x), 835 (y), 1511 (z), 590 (rotated x), 695 (rotated y)
            x = mesh->source[pairs[0]].x;
            y = mesh->source[pairs[0]].y;
            z = mesh->source[pairs[0]].z;
            x -= dx;
            y -= dy;
            rotated_y = (f32)y * cosine - (f32)x * sine;
            x = (f32)y * sine + (f32)x * cosine;
            y = rotated_y;
            x += dx;
            y += dy;
            x += mesh->x;
            y += mesh->y;
            z += mesh->z;
            mesh->buffers[gFrameBufferIndex][pairs[0]].x = x;
            mesh->buffers[gFrameBufferIndex][pairs[0]].y = y;
            mesh->buffers[gFrameBufferIndex][pairs[0]].z = z;
            pairs += 2;
        }
    }
}

/* Call context: pulse_track_get_level: unique active project prototype */
void pulse_track_get_level(s32, f32 *);

void placed_object_alpha_from_pulse(PlacedObject *object) {
    f32 level;

    level = 0.0f;
    pulse_track_get_level(object->settings.w, &level);
    object->alpha = (u32) (level * 255.0f);
    if (object->alpha == 0) {
        object->alpha = 1;
    }
}
typedef struct ScrollReferenceActor {
    u8 unk_0[0x14];
    f32 x;
    u8 unk_18[4];
    f32 z;
} ScrollReferenceActor;

typedef struct TextureScrollVertex {
    s16 x, y, z;
    u8 unk_6[2];
    s16 s, t;
    u32 unk_C;
} TextureScrollVertex;

typedef struct TextureScrollCoords {
    s16 s, t;
} TextureScrollCoords;

typedef struct ActorScrollMesh {
    u8 unk_0[0x10];
    s16 x, y, z;
    u16 count;
    u8 unk_18[8];
    TextureScrollVertex *buffers[2];
    TextureScrollVertex *source;
    u8 unk_2C[0x13];
    u8 referenceId;
    u8 unk_40[0x3C];
    TextureScrollCoords *coords;
    ScrollReferenceActor *reference;
} ActorScrollMesh;

void *memory_alloc(s32, s32, s32, s32);

void placed_object_offset_texture_coords(ActorScrollMesh *object, f32 referenceX, f32 referenceZ,
                   f32 divisorS, f32 divisorT) {
    TextureScrollCoords *coords;
    s32 i;
    f32 sOffset;
    f32 tOffset;
    f32 sScale;
    f32 tScale;

    if (object->coords == 0) {
        coords = memory_alloc(object->count * 4, 1, 0, 0);
        object->coords = coords;
        for (i = 0; i < object->count; i++) {
            coords[i].s = object->source[i].s;
            coords[i].t = object->source[i].t;
            object->buffers[0][i] = object->source[i];
            object->buffers[1][i] = object->source[i];
            object->buffers[0][i].x += object->x;
            object->buffers[0][i].y += object->y;
            object->buffers[0][i].z += object->z;
            object->buffers[1][i].x += object->x;
            object->buffers[1][i].y += object->y;
            object->buffers[1][i].z += object->z;
        }
    }

    coords = object->coords;
    sOffset = referenceX - ((f32)object->x + 3128.0f);
    tOffset = referenceZ - ((f32)object->z + -2341.0f);
    sOffset = -sOffset;
    sOffset *= 4.3f;
    tOffset *= 4.3f;
    sOffset -= 1024.0f;
    tOffset -= 1024.0f;
    sScale = 1.0f;
    tScale = 1.0f;
    if (divisorS != 1.0f) {
        sScale = 1.0f / divisorS;
    }
    if (divisorT != 1.0f) {
        tScale = 1.0f / divisorT;
    }
    for (i = 0; i < object->count; i++) {
        object->buffers[gFrameBufferIndex][i].s =
            (s16)(((f32)coords[i].s + sOffset) * sScale + 1024.0f);
        object->buffers[gFrameBufferIndex][i].t =
            (s16)(((f32)coords[i].t + tOffset) * tScale + 1024.0f);
    }
}


ScrollReferenceActor *actor_find_by_id(u8);
void placed_object_offset_texture_coords(ActorScrollMesh *, f32, f32, f32, f32);

void placed_object_scroll_relative_to_actor(ActorScrollMesh *object) {
    ScrollReferenceActor *reference;

    if (object->reference != 0) {
        reference = object->reference;
    } else {
        reference = actor_find_by_id(object->referenceId);
    }
    if (reference != 0) {
        placed_object_offset_texture_coords(object, reference->x, reference->z, 1.0f, 1.0f);
    }
}
f32 math_atan2(f32, f32);                        /* extern */

void placed_object_face_camera_y(PlacedObject *object) {
    object->angleY = (f32) (math_atan2((f32) object->x - gCameras->position.x,
        (f32) object->z - gCameras->position.z) * 57.295776f);
}

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void actor_play_sound(s32, void *);
void boiler_lift_schedule_stream(void *);

#define SQ(x) ((x) * (x))

void placed_object_update_boiler_lift(PlacedObject *object) {
    f32 pos[3];
    s16 target;
    s32 i;
    Camera *player;
    Actor *obj;
    Actor *actor;
    s32 mode;
    f32 dy;
    f32 dz;
    s32 flag8;
    f32 distSq;
    s32 timer;
    f32 radiusSq;
    s32 flag4;
    s32 count;
    f32 speed;

    placed_object_face_camera_y(object);
    count = object->unk_80.w;
    mode = object->state & 3;
    flag4 = object->state & 4;
    flag8 = object->state & 8;
    speed = object->unk_84.f;
    if (gLevel == LEVEL_W2_BOILERROOM) {
        radiusSq = SQ(object->scaleZ * 100.0f);
        if (object->unk_7C.w == 0) {
            if (object->y == 0) {
                object->y = 1;
            }
            object->unk_7C.w = (u16)object->y;
            target = object->y;
            // RULE-EXCEPTION: same-value store, the reference writes (s16)y back under mode 3 (0x1511BF5C sh $t9,0x12($s0)); object->y = object->unk_7C.w scores 605, no store 2490
            if (mode == 3) {
                object->y = target;
            }
        }
        target = object->unk_7C.w & 0xFFFF;
        timer = object->unk_7C.w >> 16;
        actor = NULL;
        pos[0] = object->x;
        pos[1] = object->y + -729.0f;
        pos[2] = object->z;
        if (mode != 3 && mode != 1) {
            for (i = 0; i < gPlayerCountWithBots; i++) {
                player = &gCameras[i];
                if (player->actorExtension->liftMode >= 4) {
                    continue;
                }
                obj = player->actor;
                if (obj->y_position + 40.0f < pos[1]) {
                    dy = obj->y_position + obj->collisionHalfHeight - pos[1];
                    dz = obj->z_position - pos[2];
                    // RULE-EXCEPTION: in-place update, the reference squares dz, then adds the x and y squares to it (0x1511C084 mul.s $ft1,$fv1,$fv1; 0x1511C08C add.s $fa1,$ft1,$ft0); one expression scores 190, the x and y squares first 545 (float registers only)
                    distSq = dz * dz;
                    distSq += SQ(obj->x_position - pos[0]) + dy * dy;
                    if (distSq < radiusSq) {
                        actor = obj;
                        break;
                    }
                }
            }
        }
        if (actor == NULL && (mode == 2 || mode == 1)) {
            for (i = 0; i < gPlayerCountWithBots; i++) {
                if (gActors[i].extension->liftMode != 0) {
                    actor = &gActors[i];
                    break;
                }
            }
        }
        if (actor != NULL || mode == 2) {
            if (actor != NULL && count == 0) {
                actor_play_sound(0x16B, actor);
            }
            if (flag4 == 0) {
                mode = 2;
                if (count == 0) {
                    timer = 50;
                    count++;
                    // RULE-EXCEPTION: always-true test, the reference tests the function address (0x1511C190 beqz $v0); a direct call scores 1177
                    if (boiler_lift_schedule_stream != NULL) {
                        (*boiler_lift_schedule_stream)(object);
                    }
                }
                if (actor != NULL) {
                    if (timer != 0) {
                        actor->extension->liftMode = 1;
                    } else {
                        actor->extension->liftMode = 2;
                    }
                }
                if (timer != 0) {
                    if (gFrameTicks < timer) {
                        timer -= gFrameTicks;
                    } else {
                        timer = 0;
                        sound_play(0x1A4, 0x7FFF, 0, 0, 0, object->x, object->y, object->z, 0x5DC, 0xDAC);
                    }
                } else {
                    speed += 1.0f;
                    object->y -= speed;
                    if (object->y <= target - 300.0f) {
                        object->y = target - 300.0f;
                        speed = 0.0f;
                        mode = 3;
                        count = 0;
                        if (actor != NULL) {
                            actor->extension->liftMode = 0;
                        }
                        sound_play(0x1A5, 0x7FFF, 0, 0, 0, object->x, object->y, object->z, 0x5DC, 0xDAC);
                    }
                }
                // RULE-EXCEPTION: repeated stores, the reference writes the link position here (0x1511C36C) and again after the branch (0x1511C430); without these 8053
                if (actor != NULL) {
                    actor->extension->liftTargetX = pos[0];
                    actor->extension->liftTargetY = pos[1];
                    actor->extension->liftTargetZ = pos[2];
                }
            } else if (actor != NULL) {
                if (count == 0 && actor->extension->liftMode == 0) {
                    timer = 50;
                    count++;
                }
                if (timer != 0) {
                    actor->extension->liftMode = 3;
                } else if (actor->extension->liftMode == 3) {
                    actor->extension->liftMode = 4;
                    count = 0;
                }
                if (timer != 0) {
                    if (gFrameTicks < timer) {
                        timer -= gFrameTicks;
                    } else {
                        timer = 0;
                    }
                }
            }
            if (actor != NULL) {
                actor->extension->liftTargetX = pos[0];
                actor->extension->liftTargetY = pos[1];
                actor->extension->liftTargetZ = pos[2];
            }
        } else if (flag8 == 0 || mode == 1) {
            if (object->y < target) {
                if (count == 0) {
                    count++;
                }
                mode = 1;
                speed += 1.3f;
                object->y = object->y + speed;
                if (object->y >= target) {
                    object->y = target;
                    count = 0;
                    mode = 0;
                    speed = 0.0f;
                }
            }
            if (actor != NULL) {
                actor->extension->liftMode = 0;
            }
        }
        object->unk_80.w = count;
        object->state &= ~3;
        object->state |= mode;
        object->unk_7C.w &= 0xFFFF;
        object->unk_7C.w |= timer << 16;
        object->unk_84.f = speed;
    }
}
void placed_object_behavior_noop(void) {

}
f32 sinf(f32);                             /* extern */
f32 math_wrap_two_pi(f32);                             /* extern */

void placed_object_rock_xz(PlacedObject *object) {
    {
        f32 cosY;
        f32 sinX;

        sinX = sinf(object->unk_80.f);
        cosY = sinf(object->unk_84.f) * 16.0f;
        object->angleX = sinX * 16.0f;
        object->angleZ = cosY;
        object->unk_80.f = object->unk_80.f + 0.073f * gFrameTimeStep;
        object->unk_84.f = object->unk_84.f + 0.065f * gFrameTimeStep;
        object->unk_80.f = math_wrap_two_pi(object->unk_80.f);
        object->unk_84.f = math_wrap_two_pi(object->unk_84.f);
    }
    if ((object->angleZ == 0.0f) && (object->unk_84.f == 0.0f)) {
        object->angleX = 7.5f;
        object->angleZ = 8.0f;
    }
}
void sound_play_with_pan(s32, s32, s32, s32, s32);
void pipe_explosion_create(s32, u8);
void placed_object_break_child(u8 *, u8, s32);
s32 sound_callback_play_delayed_runtime(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);

void placed_object_update_group_visibility(PlacedObject *object) {
    s32 state;
    PlacedObject *child;
    PlacedObject *other;
    u16 first;
    u16 second;
    PlacedGroupPanSounds sounds;

    state = object->state & 3;
    child = &object[1];
    if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
        other = &object[2];
    } else {
        other = NULL;
    }
    if (state == 1) {
        state = 0;
        object->alpha = 0;
        child->disabled = 0;
        if (other != NULL) {
            other->disabled = 0;
        }
        if (object->settings.w != 0xFF) {
            level_colors_blend(0, object->settings.w);
        }
    }
    if (gLevelStartKind != 0) {
        if (state == 3) {
            object->alpha = 0xFF;
            child->disabled = 1;
            if (other != NULL) {
                other->disabled = 1;
            }
        } else {
            object->alpha = 0;
            child->disabled = 0;
            if (other != NULL) {
                other->disabled = 0;
            }
        }
    }
    if (state == 2) {
        if (object->unk_7C.w < 0) {
            object->unk_7C.w += gFrameTicks;
        } else {
            if (object->unk_80.w == 0) {
                switch (child->settings.w & 0xFF) {
                case 1:
                    placed_object_break_child((u8 *)child, 0xFF, 0);
                    sound_play_with_pan(0x2BE, 0x7FFF, 0x40, 0, 0);
                    break;
                case 0:
                    first = random_u32() % 3;
                    sounds = gPlacedGroupPanSounds;
                    second = ((random_u32() & 1) + first + 1) % 3;
                    first = sounds.id[first];
                    second = sounds.id[second];
                    sound_play_with_pan(0x2B7, 0x7FFF, 0x40, 0, 0);
                    sound_play_with_pan(first, 0x7FFF, 0xA, 0, 0);
                    sound_play_with_pan(second, 0x7FFF, 0x36, 0, 0);
                    first = random_u32() % 5;
                    second = ((random_u32() & 3) + first + 1) % 5;
                    sound_start_dynamic((u16)(first + 0x2B1), object->x, object->y,
                                  object->z, 0x4000, 0x2711, 0x2710, sound_callback_play_delayed_runtime, 0x1001E,
                                      0, 0x200, 0);
                    sound_start_dynamic((u16)(second + 0x2B1), object->x, object->y,
                                  object->z, 0x4000, 0x2711, 0x2710, sound_callback_play_delayed_runtime, 0x1001E,
                                      0, 0, 0);
                    first = random_u32() % 5;
                    second = ((random_u32() & 3) + first + 1) % 5;
                    sound_start_dynamic((u16)(first + 0x2B1), object->x, object->y,
                                  object->z, 0x4000, 0x2711, 0x2710, sound_callback_play_delayed_runtime, 0x3C, 0,
                                      0x300, 0);
                    sound_start_dynamic((u16)(second + 0x2B1), object->x, object->y,
                                  object->z, 0x4000, 0x2711, 0x2710, sound_callback_play_delayed_runtime, 0x3C, 0,
                                      0x100, 0);
                    break;
                case 3:
                    pipe_explosion_create((child->settings.w >> 8) & 0xFF, 0xFF);
                    break;
                case 2:
                    break;
                }
            }
            object->alpha = 0xFF;
            child->disabled = 1;
            if (other != NULL) {
                other->disabled = 1;
            }
            object->unk_80.w += gFrameTicks * 30;
            if (object->unk_80.w >= 0xFF) {
                object->unk_80.w = 0xFF;
                state = 3;
            }
            if (object->settings.w != 0xFF) {
                level_colors_blend(object->unk_80.w, object->settings.w);
            }
            if (state == 3) {
                object->unk_7C.w = 0;
                object->unk_80.w = 0;
            }
        }
    }
    object->state &= 0xFFFC;
    object->state |= state;
}

void placed_object_get_flame_base_z(s32 object, f32 *baseZ) {
    *baseZ = 22000.0f;
}
typedef struct FlameMeshVertex {
    s16 x, y, z, flag, s, t;
    u8 color[4];
} FlameMeshVertex;

typedef struct FlameMeshState {
    u8 *offsets;
    u16 phase;
    u16 speed;
    f32 amplitude;
    struct CharacterFlamethrowerPanel *panel;
    u8 pulse;
    u8 pulseOffset;
    u8 pulsing;
    u8 speedOffset;
    f32 angle;
    TextureScrollCoords *coords;
} FlameMeshState;

typedef struct FlameMeshObject {
    u8 unk_0[0x10];
    s16 x, y, z;
    u16 count;
    u8 unk_18[8];
    FlameMeshVertex *buffers[2];
    FlameMeshVertex *source;
    u8 unk_2C[0x46];
    u8 kind;
    u8 unk_73[9];
    FlameMeshState *state;
    u8 unk_80[0xA];
    u8 alpha;
} FlameMeshObject;

void *memory_alloc(s32, s32, s32, s32);
void texture_rotate_coordinates(void *, void *, s32, f32, s32, s32);

void placed_object_update_flame_mesh(FlameMeshObject *object) {
    FlameMeshVertex *dst;
    FlameMeshVertex *src;
    FlameMeshState *state;
    s32 i;
    f32 scale;
    f32 baseZ;
    f32 sine;
    s32 created;
    f32 weight;
    f32 z;
    u32 speed;
    u16 half;
    u32 shade;
    f32 height;
    f32 floor;
    f32 limit;
    u8 phase;
    s32 mode;
    s32 offset;
    f32 rate;
    s32 waveS;
    s32 waveT;

    rate = 0.0f;
    if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
        mode = 0;
    } else if (gLevel == LEVEL_W2_HARBOUR) {
        mode = 1;
        if (object->kind == 0xFE) {
            rate = 0.453f;
            waveS = 0x20;
            waveT = 0x20;
        }
    } else {
        return;
    }
    placed_object_get_flame_base_z((s32)object, &baseZ);
    baseZ -= object->z;
    if (object->state == NULL) {
        created = 1;
        object->state = memory_alloc(0x1C, 1, 0, 0);
        state = object->state;
        state->offsets = memory_alloc(object->count, 1, 0, 0);
        if (rate != 0.0f) {
            state->coords = memory_alloc(object->count * 4, 1, 0, 0);
            i = 0;
            while (i < object->count) {
                state->coords[i].s = object->source[i].s - 0x2000;
                state->coords[i].t = object->source[i].t - 0x2000;
                i++;
            }
            state->angle = 0.0f;
        }
    } else {
        created = 0;
    }
    state = object->state;
    if (created) {
        if (mode == 0) {
            state->speed = 0x1DA;
            state->speedOffset = 0x6D;
            state->amplitude = 100.0f;
            scale = 0.1f;
        } else {
            scale = 1.0f;
            state->speed = 0x259;
            state->speedOffset = 0x6D;
            state->amplitude = 36.0f;
        }
        state->phase = 0;
        src = object->source;
        dst = object->buffers[gFrameBufferIndex];
        for (i = 0; i < object->count; i++) {
            weight = baseZ - object->source[i].z;
            state->offsets[i] = weight * scale;
            dst->x = src->x + object->x;
            dst->z = src->z + object->z;
            dst++;
            src++;
        }
        state->pulsing = 0;
        state->pulse = 0;
        if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
            if (object->kind != 0xF2) {
                if (object->kind == 0xF1) {
                    state->pulseOffset = 0;
                } else {
                    state->pulseOffset = 0x80;
                }
                state->pulsing = 1;
            }
        }
        if (mode == 1) {
            state->panel = texture_scroll_add_to_object((PlacedObject *)object, gSharedTextureIds[16], 0, 0, 0, 0, 8);
        }
    }
    dst = object->buffers[gFrameBufferIndex];
    src = object->source;
    phase = state->phase >> 8;
    floor = 0.81f;
    limit = 12000.0f;
    for (i = 0; i < object->count; i++) {
        sine = math_cos_byte(state->offsets[i] + phase);
        height = (f32)(src->y + object->y) + sine * state->amplitude;
        if (mode == 0) {
            z = src->z + object->z;
            if (z < limit) {
                sine = sine + 1.0f;
                sine *= 0.5f;
                weight = (z - limit) * ((1.0f - floor) * sine + floor);
                z = limit + weight;
                dst->z = z;
            }
        }
        dst->y = height;
        if (state->pulsing == 0) {
            sine += 1.0f;
            shade = 32.5f * sine + 190.0f;
            dst->color[0] = shade;
            dst->color[1] = shade;
            dst->color[2] = shade;
        }
        dst++;
        src++;
    }
    speed = state->speed;
    if (mode == 0) {
        offset = state->speedOffset;
        half = state->speed >> 1;
        sine = (math_cos_byte((state->phase >> 8) + offset) + 1.0f) * 0.5f * half;
        speed = (u16)(half + sine);
    }
    state->phase -= speed * gFrameTicks;
    if (state->pulsing != 0) {
        state->pulse += gFrameTicks * 2;
        object->alpha = ((math_cos_byte(state->pulse + state->pulseOffset) + 1.0f) * 0.5f * 205.0f + 50.0f);
    }
    if (rate != 0.0f) {
        texture_rotate_coordinates(object->buffers[gFrameBufferIndex], state->coords, object->count, state->angle,
                                   waveS, waveT);
        state->angle += rate;
        if (state->angle >= 360.0f) {
            state->angle -= 360.0f;
        } else if (state->angle < 0.0f) {
            state->angle += 360.0f;
        }
    }
}

typedef struct LinkedScrollMesh {
    u8 unk_0[0x16];
    u16 count;
    u8 unk_18[8];
    TextureScrollVertex *buffers[2];
    TextureScrollVertex *source;
    u8 unk_2C[0x10];
    s32 settings;
    u8 unk_40[0x3C];
    s16 *coords;
    f32 velocity;
    f32 position;
    u8 unk_88[2];
    u8 alpha;
} LinkedScrollMesh;

typedef struct LinkedScrollAngle {
    u8 unk_0[4];
    u16 angle;
} LinkedScrollAngle;

typedef struct ScrollLinkOwner {
    u8 unk_0[0x7C];
    LinkedScrollAngle *target;
} ScrollLinkOwner;


void placed_object_update_linked_scroll(LinkedScrollMesh *object) {
    LinkedScrollAngle *target;
    ScrollLinkOwner *owner;
    s32 id;
    u8 phase;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x64 that no instruction touches; without this local the frame is 0x70 not 0x78 (score 150); an alpha temp or walking cursor pointer there also scores 0
    f32 sine;
    f32 wave;
    f32 delta;
    s32 shift;
    s32 scale;
    s32 base;
    s32 amplitude;
    s32 i;
    s16 *coords;
    PlacedObjectScrollPreset *entry;
    f32 rate;
    s32 reset;
    f32 diff;
    f32 step;
    u8 angle;

    id = object->settings & 0xFF;
    owner = placed_object_find_by_id(id);
    if (owner == NULL) {
        return;
    }
    target = owner->target;
    if (target == NULL) {
        return;
    }
    entry = &gPlacedObjectScrollPresets[(object->settings >> 8) & 0xFF];
    scale = entry->scale;
    base = entry->base;
    phase = entry->phase;
    rate = entry->rate;
    step = entry->step;
    amplitude = entry->amplitude;
    if (object->coords == NULL) {
        object->coords = coords = memory_alloc(object->count * 2, 1, 0, 0);
        for (i = 0; i < object->count; i++) {
            coords[i] = object->source[i].s;
        }
        entry->counter = 0;
        reset = 1;
    } else {
        coords = object->coords;
        reset = 0;
    }
    angle = target->angle >> 8;
    sine = math_cos_byte(angle + phase);
    wave = (sine + 1.0f) * 0.5f;
    delta = (math_sin_byte(angle + phase) + 0.5f) * 0.5f;
    if (reset) {
        object->position = wave;
        object->velocity = 0.0f;
    } else {
        diff = (wave - object->position) * rate;
        if (diff > 0.0f) {
            object->velocity += step;
            if (diff < object->velocity) {
                object->velocity = diff;
            }
        } else {
            object->velocity -= step;
            if (object->velocity < diff) {
                object->velocity = diff;
            }
        }
        object->position += object->velocity;
    }
    shift = object->position * scale;
    // RULE-EXCEPTION: in-place update, the reference reloads base after the conversion (0x25C lbu t7 before lw t5); (s32)(position * scale) + base scores 1245
    shift += base;
    // RULE-EXCEPTION: reuse, amplitude holds the scaled value in its own home 0x4C (sw/lw twice); a separate scaled local scores 3636
    amplitude *= delta;
    if (object->buffers[gFrameBufferIndex]->t > 0x800) {
        amplitude -= 0x800;
    }
    for (i = 0; i < object->count; i++) {
        object->buffers[gFrameBufferIndex][i].s = coords[i] - shift;
        object->buffers[gFrameBufferIndex][i].t = object->buffers[!gFrameBufferIndex][i].t + amplitude;
    }
    entry->counter += gFrameTicks * 2;
    object->alpha = (math_cos_byte(entry->counter + entry->speed) + 1.0f) * 0.5f * 205.0f + 50.0f;
}

typedef struct TextureWaveState {
    TextureScrollCoords *coords;
    s32 commandIndices;
    s32 frameState;
} TextureWaveState;

typedef struct TextureWaveMesh {
    u8 unk_0[0x16];
    u16 count;
    u8 unk_18[8];
    TextureScrollVertex *buffers[2];
    TextureScrollVertex *source;
    u8 unk_2C[0x10];
    s32 settings;
    u8 unk_40[0x3C];
    TextureWaveState *wave;
    s32 phase;
} TextureWaveMesh;

void placed_object_animate_texture(void *, void *, void *);

void placed_object_animate_wavy_texture(TextureWaveMesh *object) {
    f32 phaseCos;
    s32 index;
    TextureScrollCoords *coords;
    struct {
        s32 speed;
        s32 amplitudeT;
        s32 amplitudeS;
    } parameters;
    s16 deltaS;
    s16 deltaT;
    f32 phaseSin;
    u8 angle;
    TextureWaveState *state;

    state = object->wave;
    if (state == NULL) {
        state = memory_alloc(0xC, 1, 0, 0);
        object->wave = state;
        state->commandIndices = 0;
        state->frameState = 0;
        coords = memory_alloc(object->count * 4, 1, 0, 0);
        state->coords = coords;
        for (index = 0; index < object->count; index++) {
            coords[index].s = object->source[index].s;
            coords[index].t = object->source[index].t;
        }
    } else {
        coords = object->wave->coords;
    }
    parameters.amplitudeS = object->settings & 0xFFF;
    parameters.amplitudeT = (object->settings >> 12) & 0xFFF;
    parameters.speed = (object->settings >> 24) & 0xFF;
    angle = object->phase >> 4;
    phaseSin = math_sin_byte(angle);
    phaseCos = math_cos_byte(angle);
    object->phase += parameters.speed * gFrameTicks;
    deltaS = (f32)parameters.amplitudeS * phaseCos;
    deltaT = (f32)parameters.amplitudeT * phaseSin;
    for (index = 0; index < object->count; index++) {
        object->buffers[gFrameBufferIndex][index].s = coords[index].s + deltaS;
        object->buffers[gFrameBufferIndex][index].t = coords[index].t + deltaT;
    }
    placed_object_animate_texture(object, &state->commandIndices, &state->frameState);
}
typedef struct TextureRotationCoords {
    s16 s, t;
} TextureRotationCoords;
typedef struct TextureRotationMesh {
    u8 unk_0[0x10];
    s16 x, y, z;
    u16 count;
    u8 unk_18[8];
    FlameMeshVertex *buffers[2];
    FlameMeshVertex *source;
    u8 unk_2C[0x10];
    s32 settings;
    u8 unk_40[0x3C];
    TextureRotationCoords *coords;
    f32 phase;
} TextureRotationMesh;
void *memory_alloc(s32, s32, s32, s32);
void texture_rotate_coordinates(void *, void *, s32, f32, s32, s32);

void placed_object_rotate_texture(TextureRotationMesh *object) {
    TextureRotationCoords *coords;
    s32 index;
    s32 hi;
    u8 mid;
    f32 delta;

    if (object->coords == NULL) {
        object->coords = memory_alloc(object->count * 4, 1, 0, 0);
        coords = object->coords;
        for (index = 0; index < object->count; index++) {
            coords[index].s = object->source[index].s - 0x2000;
            coords[index].t = object->source[index].t - 0x2000;
        }
        for (index = 0; index < object->count; index++) {
            object->buffers[0][index].x = object->buffers[1][index].x = object->source[index].x + object->x;
            object->buffers[0][index].y = object->buffers[1][index].y = object->source[index].y + object->y;
            object->buffers[0][index].z = object->buffers[1][index].z = object->source[index].z + object->z;
        }
    } else {
        coords = object->coords;
    }
    hi = object->settings >> 24;
    mid = object->settings >> 16;
    delta = (f32)(s16)(object->settings & 0xFFFF) * 0.01;
    object->phase += delta * gFrameTicks;
    texture_rotate_coordinates(object->buffers[gFrameBufferIndex], coords, object->count, object->phase, hi, mid);
}
/* Call context: memory_alloc: unique active project prototype */
void * memory_alloc(s32, s32, s32, s32);
f32 cosf(f32);                             /* extern */

void placed_object_swing_to_right_angle(PlacedObject *object) {
    s32 mode;
    ObjectSwingState *state;

    if (object->unk_7C.p == NULL) {
        state = memory_alloc(0x10, 1, 0, 0);
        object->unk_7C.p = state;
        state->wobblePhase = 0.0f;
        state->angularVelocity = 0.0f;
        state->angularAcceleration = 0.0f;
        state->accelerationStep = 0.025f;
    } else {
        state = object->unk_7C.p;
    }
    mode = object->state & 3;
    if (mode == 0) {
        object->angleZ = 0.0f;
    } else if (mode == 3) {
        object->angleZ = 90.0f;
        object->angleZ += cosf(state->wobblePhase * 0.017453292f) * 0.5f;
        state->wobblePhase += 3.0f * gFrameTicks;
    } else if (mode == 2) {
        if (object->angleZ == 0.0f) {
            state->angularVelocity = 0.0f;
            state->angularAcceleration = 0.0f;
        }
        state->angularAcceleration += state->accelerationStep;
        state->angularVelocity += state->angularAcceleration;
        object->angleZ += state->angularVelocity;
        if (object->angleZ >= 90.0f) {
            mode = 3;
            object->angleZ = 90.0f;
        }
    } else if (gFrameTicks < object->angleZ) {
        object->angleZ -= gFrameTicks;
    } else {
        object->angleZ = 0.0f;
        mode = 0;
    }
    object->state &= ~3;
    object->state |= mode;
}
void sound_play_at_actor_overlap(u16, void *, s32, s32, s32);
void sound_play_at_actor_delayed(u16, void *, s32, s32, s32, s32);

void placed_object_play_sway_contact_sounds(PlacedObject *object, Actor *player) {
    s32 sound;
    s32 volume;
    s32 isModel3B;
    s32 isModel80;

    volume = 0x6590;
    isModel3B = player->id == 0x3B;
    isModel80 = player->id == 0x80;
    sound = 0;
    switch (object->modelIndex) {
    case 0x39:
    case 0x5C:
    case 0x5D:
    case 0x5E:
        if (isModel3B) {
            sound_play_at_actor_overlap(0x542, player, 0x6590, 100, 1000);
        } else if (isModel80) {
            sound_play_at_actor_overlap(0x567, player, 0x6590, 100, 1000);
        }
        sound = 0x2B0;
        break;
    case 0x3A:
        if (isModel3B) {
            sound = (random_u32() & 1) + 0x53E;
        } else if (isModel80) {
            sound = 0x567;
        } else {
            sound = 0x60A;
        }
        break;
    case 0x3B:
    case 0x51:
        sound = 0x181;
        break;
    case 0x3C:
    case 0x6A:
        sound = 0xB1;
        break;
    case 0x3D:
    case 0x6B:
        sound = 0x442;
        break;
    case 0x3E:
        sound = 0x444;
        break;
    case 0x46:
        sound = 0x2F0;
        break;
    case 0x47:
        sound = 0x4A3;
        break;
    case 0x50:
    case 0x55:
        sound = (random_u32() & 1) + 0xB;
        break;
    case 0x52:
    case 0x58:
        sound = 0x510;
        break;
    case 0x53:
        sound = 0x2AF;
        if (isModel80) {
            sound_play_at_actor_delayed(0x567, player, 0x7D00, 100, 1000, 30);
        }
        break;
    case 0x56:
        if (isModel80) {
            sound_play_at_actor_overlap(0x567, player, 0x6590, 100, 1000);
        }
        sound = 0x5AE;
        break;
    case 0x57:
    case 0x6D:
    case 0x6E:
        sound = 0x51;
        volume = 0x2328;
        break;
    case 0x64:
    case 0x65:
        sound = 0x629;
        volume = 0x7FFF;
        break;
    }
    if (sound != 0) {
        sound_play_at_actor_overlap(sound, player, volume, 100, 1000);
    }
}
typedef struct PlacedObjectSwayState {
    u16 angleX;
    u16 angleZ;
    u16 mode;
    u16 phase;
    f32 amplitude;
    f32 scale;
} PlacedObjectSwayState;

typedef struct SwayScriptState {
    u8 unk_0[0x1FE4];
    s32 health;
} SwayScriptState;

void bzero(void *, s32);
void *task_get_script_bss(s32);
void *actor_find_attachment(void *, s32, s32);
void actor_get_size(void *, s16 *, s16 *, s16 *);
void volcano_race_create_sway_contact_effects(s32, s32);

void placed_object_update_sway(PlacedObject *object) {
    PlacedObjectSwayState *state;
    s32 i;
    f32 radius;
    f32 distanceSq;
    s16 height;
    s16 width;
    s16 depth;
    u8 blocked;
    s32 attack;
    Actor *player;
    f32 contactScale;
    f32 waveX;
    f32 waveZ;

    if (object->unk_7C.p == NULL) {
        state = object->unk_7C.p = memory_alloc(0x10, 1, 0, 0);
        bzero(state, 0x10);
        state->scale = object->scaleX;
        object->scaleZ = 0.0f;
        object->scaleY = 0.0f;
        object->scaleX = 0.0f;
    } else {
        state = object->unk_7C.p;
    }
    blocked = 0;
    attack = -1;
    switch (object->modelIndex) {
    case 0x59:
    case 0x5A:
        break;
    case 0x54:
        attack = 0x17;
        if (gLevel == LEVEL_WMP_MAIN_WAR) {
            SwayScriptState *boss = task_get_script_bss(0xBA);

            if (boss != NULL) {
                // RULE-EXCEPTION: once-used copy, health lives in $v1 (0x1511E03C lw $v1,0x1FE4($v0); 0x1511E040 bgtz $v1); testing boss->health directly scores 1320
                s32 health = boss->health;

                if (health <= 0) {
                    blocked = 1;
                }
            }
        }
        /* fallthrough */
    default:
        object->angleY += gFrameTicks * 1.52f;
        waveX = cosf(state->angleX * 0.0000958738f);
        object->angleX = 8.0f * waveX;
        waveZ = cosf(state->angleZ * 0.0000958738f);
        object->yOffset = 12.0f * waveZ;
        state->angleX += gFrameTicks * 507.0f;
        state->angleZ += gFrameTicks * 419.0f;
        break;
    }
    if (state->mode < 3 && !blocked) {
        for (i = 0; i < gPlayerCountWithBots; i++) {
            player = &gActors[i];
            if (player->interaction_state == 0 || player->health <= 0 || player->playerIndex == 0xFF) {
                continue;
            }
            if (player->moved == 0) {
                continue;
            }
            if ((object->unk_84.w == 1 && player->team != 0) || (object->unk_84.w == 2 && player->team == 0) ||
                (object->unk_84.w == 3 && (player->team & 1))) {
                continue;
            }
            if (attack != -1 && actor_find_attachment(player, attack, 0) != NULL) {
                continue;
            }
            radius = 100.0f;
            distanceSq = (object->x - player->x_position) * (object->x - player->x_position) + (object->z -
                player->z_position) * (object->z - player->z_position);
            contactScale = (player->extension->swayContactScale & 0xFF) * 0.015625f;
            if (player->extension->computerControlled != 0) {
                contactScale *= 1.4f;
            }
            radius *= contactScale;
            if (distanceSq < radius * radius) {
                actor_get_size(player, &height, &width, &depth);
                if (object->y < player->ceilingY && player->y_position < object->y + radius &&
                    object->y - radius < player->y_position + height) {
                    object->unk_80.w = player->unique_id;
                    state->mode = 3;
                    placed_object_play_sway_contact_sounds(object, player);
                    volcano_race_create_sway_contact_effects((s32)player, (s32)object);
                    break;
                }
            }
        }
    }
    if (state->mode == 0) {
        object->scaleZ += 0.26f * state->scale;
        if (state->scale <= object->scaleZ) {
            object->scaleZ = state->scale;
            state->phase = 0;
            state->mode++;
            state->amplitude = 0.3f;
        }
        object->scaleX = object->scaleY = object->scaleZ;
    } else if (state->mode == 1) {
        state->amplitude -= 0.02f * state->scale;
        if (state->amplitude <= 0.0f) {
            state->mode++;
            state->amplitude = 0.0f;
        }
        object->scaleZ = cosf(state->phase * 0.0000958738f) * state->amplitude + state->scale;
        object->scaleX = object->scaleY = object->scaleZ;
        state->phase += gFrameTicks * 0x1613;
    } else if (state->mode != 2 && state->mode == 3) { // RULE-EXCEPTION: redundant test, the reference compares mode with 2 before 3 (0x1511E6FC li $at,2; 0x1511E700 beq $v0,$at); the alternative is an empty mode-2 branch (also 0); mode == 3 alone scores 405
        object->scaleZ -= 0.26f * state->scale;
        if (object->scaleZ <= 0.0f) {
            state->mode = 0;
            object->disabled = 1;
            object->scaleZ = 0.0f;
        }
        object->scaleX = object->scaleY = object->scaleZ;
    }
}
