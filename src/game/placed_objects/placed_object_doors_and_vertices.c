#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_doors_and_vertices.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

void tunnels_switch_send_event(void *);

void placed_object_update_drop_and_return(PlacedObject *object) {
    s32 step = 0x28;
    s32 drop = 3;
    s32 boost = 0;
    void (*callback)(void *) = NULL;
    s32 state = object->state & 3;
    s32 locked = object->state & 4;
    s16 base;
    s16 target;

    if (object->modelIndex == 0x800B && gLevel == LEVEL_W1_BARN_OUTSIDE) {
        step = 0x22;
    } else if (gLevel == LEVEL_W1_ROCK_SOLID) {
        step = 0x14;
        boost = 1;
    } else if (gLevel == LEVEL_W2_BOILERROOM) {
        step = 0x14;
        boost = 1;
    } else if (gLevel == LEVEL_WMP_TUNNELS) {
        step = 0xA;
        boost = 1;
        drop = 6;
        callback = tunnels_switch_send_event;
    } else if (object->modelIndex == 4) {
        step = 0xF;
    }
    if (object->unk_7C.w == 0) {
        object->unk_7C.w = object->y | 0x80000000;
    }
    // RULE-EXCEPTION: value-neutral mask, the reference copies the word before sll/sra 16 (move $v1,$v0 at 0x15117880 / 0x15117894); base = object->unk_7C.w or a (s16)/(u16) cast scores 690
    base = object->unk_7C.w & 0xFFFF;
    if (state == 3) {
        target = base - step;
        if (object->y != target) {
            object->y = target;
        }
        if (boost != 0 && !(object->flags & 4) && !locked) {
            state = 1;
        }
    } else if (state == 0) {
        if (object->y != (s16)(base - step)) {
            object->y = base;
        }
    } else if (state == 2) {
        target = base - step;
        object->y -= drop;
        if (object->y <= target) {
            object->y = target;
            state = 3;
            if (callback != NULL) {
                callback(object);
            }
        }
    } else if (state == 1) {
        object->y += 3;
        if (object->y >= base) {
            object->y = base;
            state = 0;
        }
    }
    object->state &= ~3;
    object->state |= state;
}
f32 cosf(f32);                             /* extern */
f32 sinf(f32);                             /* extern */
s32 math_approximate_length(s32, s32, s32);              /* extern */

void placed_object_move_between_points(PlacedObject *object) {
    s16 x;
    s16 y;
    s16 z;
    s16 speed;
    s32 cur;
    s32 dist;
    f32 fdist;
    f32 m;
    s32 state;
    s32 delay;
    f32 cx;
    f32 sx;
    f32 cy;
    f32 sy;
    f32 cz;
    f32 sz;

    state = object->state & 3;
    speed = (object->settings.w >> 16) & 0xFFFF;
    delay = object->settings.w & 0xFFFF;
    if (object->unk_80.w == 0) {
        object->unk_7C.w = (object->x & 0xFFFF) | (object->y << 16);
        object->unk_80.w = object->z | 0x80000000;
    }
    x = object->unk_7C.w & 0xFFFF;
    y = object->unk_7C.w >> 16;
    z = object->unk_80.w & 0xFFFF;
    if (state == 0) {
        object->x = x;
        object->y = y;
        object->z = z;
        return;
    }
    cur = math_approximate_length(x - object->x, y - object->y, z - object->z);
    if (state == 3) {
        if (speed < 0) {
            dist = -speed;
        } else {
            dist = speed;
        }
        if ((delay != 0) && !(object->flags & 4) && !(object->state & 4)) {
            if (gFrameTicks < object->unk_84.w) {
                object->unk_84.w -= gFrameTicks;
            } else {
                state = 1;
            }
        } else {
            object->unk_84.w = delay;
        }
    } else if (state == 2) {
        dist = cur + 6;
        if (dist >= ((speed < 0) ? -speed : speed)) {
            state = 3;
            if (speed < 0) {
                dist = -speed;
            } else {
                dist = speed;
            }
            object->unk_84.w = delay;
        }
    } else if (state == 1) {
        if (cur < 3) {
            dist = 0;
            state = 0;
        } else {
            dist = cur - 3;
        }
    }
    if (cur != dist) {
        cx = cosf(object->angleX * 0.017453292f);
        sx = sinf(object->angleX * 0.017453292f);
        cy = cosf(object->angleY * 0.017453292f);
        sy = sinf(object->angleY * 0.017453292f);
        cz = cosf(object->angleZ * 0.017453292f);
        sz = sinf(object->angleZ * 0.017453292f);
        if (speed < 0) {
            dist = -dist;
        }
        fdist = dist;
        m = cx * sy;
        object->x = x + fdist * ((m * cz) + (sx * sz));
        object->y = y + fdist * ((m * sz) - (sx * cz));
        object->z = z + fdist * cx * cy;
    }
    object->state &= ~3;
    object->state |= state;
}
typedef struct HingePlayerExtension {
    u8 unk_0[0x17];
    u8 unk17;
    u8 unk_18[0xF];
    u8 unk27;
    u8 unk_28[0x2F];
    u8 enabled;
    u8 unk_58[0x13];
    u8 liftMode;
    s16 liftTargetX;
    s16 liftTargetY;
    s16 liftTargetZ;
} HingePlayerExtension;

typedef struct ProximityHinge {
    f32 angleX;
    u8 unk_4[0x28];
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    u8 unk_38[4];
    s32 settings;
    u8 unk_40[0xF];
    u8 flags;
    u8 unk_50[0x23];
    u8 state;
    u16 sound;
    u8 unk_76[6];
    s32 timerAndFlags;
    f32 acceleration;
    f32 speed;
} ProximityHinge;

void placed_object_contact_lift(PlacedObject *object, Actor *actor) {
    s32 lo;
    s32 motion;

    lo = object->settings.w & 0xFFFF;
    if ((actor->interaction_state == 1) && (object->flags & 4)) {
        motion = object->state;
        if (!(motion & 3) && !(motion & 4) && (lo == 0 || actor->extension->slamLanded == 1)) {
            object->state = motion & 0xFFFC;
            object->state |= 2;
        }
    }
}
f32 cosf(f32);
f32 sinf(f32);

void placed_object_transform_hinge_point(PlacedObject *object, f32 offsetX, f32 offsetY, f32 offsetZ,
                   f32 *point) {
    f32 angle;
    f32 sine;
    f32 cosine;
    f32 x;

    if (object->modelIndex == 0x8006 && gLevel == LEVEL_W1_POO_BOSS) {
        object = placed_object_find_by_id(0xFD);
        placed_object_follow_transformed_point(object);
        offsetY = -555.0f;
        offsetX = 0.0f;
        offsetZ = 0.0f;
    }
    angle = object->angleX * 0.017453292f;
    sine = sinf(angle);
    cosine = cosf(angle);
    point[0] = offsetX;
    point[1] = (offsetY * cosine) - (offsetZ * sine);
    point[2] = (offsetY * sine) + (offsetZ * cosine);
    angle = object->angleY * 0.017453292f;
    sine = sinf(angle);
    cosine = cosf(angle);
    x = point[0];
    point[0] = (point[2] * sine) + (x * cosine);
    point[2] = (point[2] * cosine) + (-x * sine);
    point[0] += (f32)object->x;
    point[1] += (f32)object->y;
    point[2] += (f32)object->z;
}
void actor_play_sound(s32, void *);
void placed_object_play_sound(void *, s32, s32, s16, s32, s32);

void placed_object_update_proximity_hinge(ProximityHinge *object) {
    f32 open;
    s32 i;
    f32 speed;
    f32 accel;
    Actor *actor;
    HingePlayerExtension *nested;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 flag8;
    s32 sound;
    f32 radius;
    f32 scale;
    Actor *found;
    f32 top;
    f32 x;
    f32 y;
    f32 z;
    f32 pos[3];
    Actor *other;
    s32 state;
    s32 started;
    s32 flag4;
    s32 timer;
    s32 delta;
    s32 delta2;

    open = 40;
    radius = 40000.0f;
    sound = 0x4B8;
    state = object->state & 3;
    flag4 = object->state & 4;
    flag8 = object->state & 8;
    switch (gLevel) {
        case LEVEL_W1_BARN_INSIDE:
        case LEVEL_W1_TRAINING:
            x = -13.0f;
            y = 76.0f;
            z = 354.0f;
            radius = 10000.0f;
            break;
        case LEVEL_W1_COG_LAND:
            x = 70.0f;
            y = 120.0f;
            z = 329.0f;
            sound = 0x4BA;
            flag8 = 8;
            break;
        case LEVEL_W1_DOG_FISH_NURSERY_PART1:
            x = 0.0f;
            y = 125.0f;
            z = 322.0f;
            break;
        case LEVEL_W2_TANKTUNNEL:
            open = 55;
            x = 0.0f;
            y = 99.0f;
            z = 168.0f;
            flag8 = 8;
            break;
        case LEVEL_W1_POO_BOSS:
            open = 20;
            x = 0.0f;
            y = -328.0f;
            z = 549.0f;
            break;
        case LEVEL_W2_LAB:
            open = 90;
            radius = 5625.0f;
            x = 0.0f;
            y = 61.0f;
            z = 104.0f;
            flag8 = 8;
            break;
        case LEVEL_W3_HAUNTED_HOUSE:
            open = 30;
            radius = 10000.0f;
            x = 22.0f;
            y = 13.0f;
            z = 419.0f;
            flag8 = 8;
            break;
        case LEVEL_W3_HORROR_INTRO:
            open = 45;
            if (flag4 == 4) {
                radius = -1.0f;
            }
            x = 0.0f;
            y = 25.0f;
            z = 336.0f;
            flag8 = 8;
            break;
        case LEVEL_W5_END_ARENA:
            open = 45;
            x = 0.0f;
            y = 47.0f;
            z = 72.0f;
            flag8 = 8;
            radius = 10000.0f;
            break;
        default:
            return;
    }
    x *= object->scaleX;
    y *= object->scaleY;
    scale = object->scaleZ;
    z *= scale;
    radius *= scale * scale;
    if (object->timerAndFlags == 0) {
        object->timerAndFlags = 2;
        if (state == 3) {
            object->angleX = open;
        }
    }
    timer = (object->timerAndFlags >> 8) & 0xFF;
    started = object->timerAndFlags & 1;
    accel = object->acceleration;
    speed = object->speed;
    placed_object_transform_hinge_point((PlacedObject *)object, x, y, z, pos);
    found = NULL;
    if (state != 3 && state != 1) {
        for (i = 0; i < gPlayerCountWithBots; i++) {
            actor = &gActors[i];
            if (actor->parentIndexPlusOne != 0) {
                continue;
            }
            if (actor->stunned != 0) {
                continue;
            }
            if (((HingePlayerExtension *)actor->extension)->unk17 != 0) {
                continue;
            }
            if (actor->extension->jumpOnActor != 0) {
                continue;
            }
            if (actor->extension->liftMode >= 4) {
                continue;
            }
            top = actor->y_position;
            if (top + 40.0f < pos[1]) {
                dy = top + actor->collisionHalfHeight - pos[1];
                dz = actor->z_position - pos[2];
                dist = dz * dz;
                dist += (actor->x_position - pos[0]) * (actor->x_position - pos[0]) + dy * dy;
                if (dist < radius) {
                    found = actor;
                    break;
                }
            }
        }
    }
    if (found == NULL && state == 2) {
        for (i = 0; i < gPlayerCountWithBots; i++) {
            other = &gActors[i];
            if (other->extension->liftMode != 0) {
                found = other;
                break;
            }
        }
    }
    if (found != NULL || state == 2) {
        if (found != NULL && !started) {
            actor_play_sound(0x16B, found);
        }
        if (!flag4) {
            state = 2;
            if (!started) {
                timer = 50;
                started++;
                accel = 0.0f;
            }
            if (found != NULL) {
                if (timer != 0) {
                    found->extension->liftMode = 1;
                } else {
                    found->extension->liftMode = 2;
                }
            }
            if (timer != 0) {
                delta = gFrameTicks;
                if (delta < timer) {
                    timer -= delta;
                } else {
                    timer = 0;
                }
            } else {
                speed += accel;
                if (speed > 30.0f) {
                    speed = 30.0f;
                }
                accel += 0.03f;
                if (accel > 0.2f && object->sound == 0) {
                    placed_object_play_sound(object, sound, 0x7D00, 0x5DC, 0xDAC, 0);
                }
                object->angleX += speed;
                if (object->angleX >= open) {
                    object->angleX = open;
                    state = 3;
                    started = 0;
                    speed = 0.0f;
                    accel = 0.0f;
                    placed_object_play_sound(object, 0x14, 0x7D00, 0x5DC, 0xDAC, 4);
                    if (found != NULL) {
                        found->extension->liftMode = 0;
                    }
                }
            }
            if (found != NULL) {
                placed_object_transform_hinge_point((PlacedObject *)object, x, y, z, pos);
                ((HingePlayerExtension *)found->extension)->liftTargetX = pos[0];
                ((HingePlayerExtension *)found->extension)->liftTargetY = pos[1];
                ((HingePlayerExtension *)found->extension)->liftTargetZ = pos[2];
            }
        } else if (found != NULL) {
            nested = (HingePlayerExtension *)found->extension;
            if (nested != NULL) {
                if (!started && nested->liftMode == 0) {
                    timer = 50;
                    started++;
                }
                if (timer != 0) {
                    nested->liftMode = 3;
                } else if (nested->liftMode == 3) {
                    nested->liftMode = 4;
                    started = 0;
                }
                if (timer != 0) {
                    delta2 = gFrameTicks;
                    if (delta2 < timer) {
                        timer -= delta2;
                    } else {
                        timer = 0;
                    }
                }
            }
        }
        if (found != NULL && found->extension != NULL) {
            placed_object_transform_hinge_point((PlacedObject *)object, x, y, z, pos);
            ((HingePlayerExtension *)found->extension)->liftTargetX = pos[0];
            ((HingePlayerExtension *)found->extension)->liftTargetY = pos[1];
            ((HingePlayerExtension *)found->extension)->liftTargetZ = pos[2];
        }
    } else if (!flag8 || state == 1) {
        if (object->angleX > 0.0f) {
            if (!started) {
                started++;
                accel = 0.1f;
            }
            state = 1;
            speed += 0.1f;
            if (speed > 30.0f) {
                speed = 30.0f;
            }
            accel += 0.05f;
            object->angleX -= speed;
            if (object->angleX <= 0.0f) {
                object->angleX = 0.0f;
                started = 0;
                state = 0;
                accel = 0.0f;
                speed = 0.0f;
            }
        }
        if (found != NULL) {
            found->extension->liftMode = 0;
        }
    }
    object->state &= ~3;
    object->state |= state;
    object->timerAndFlags &= 0xFE;
    object->timerAndFlags |= timer << 8;
    object->timerAndFlags |= started;
    object->acceleration = accel;
    object->speed = speed;
    object->flags &= ~0x60;
    // RULE-EXCEPTION: self-assigning ternary; the reference reloads and stores flags on the false path (+0xa14 lbu t6,79(s0) / +0xa18 sb t6,79(s0)); likewise f32 open keeps its int literals (open = 40 etc.), float literals change the bytes
    object->flags = (state == 2 || (state == 0 && timer != 0)) ? object->flags | 0x20 : object->flags;
}
void placed_object_update_y_door(PlacedObject *arg0, s32 arg1);

void placed_object_update_y_door_mode_0(PlacedObject *object) {
    placed_object_update_y_door(object, 0);
}
void placed_object_update_y_door_mode_3(PlacedObject *object) {
    placed_object_update_y_door(object, 3);
}
f32 math_angle_difference(f32, f32);
void level_colors_blend(s32, s32);
void object_blend_vertex_colors(s32, s32, s32);
void pulse_track_set_level(s32, f32);
void placed_object_sync_door_group(void *, s32);
s32 cutscene_has_object_track(s32, s32);
void music_set_rock_solid_door_state(s32);
void placed_object_play_sound(void *, s32, s32, s16, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

/* gPlacedObjectMotionSounds is the sound table, one row per door type: [0] opening, [1] closing, [2] opened,
 * [3] closed.
 * gPlacedObjectMotionSoundsFromClosing is the same table from column 1, so [row][0] there is the closing sound. */
void placed_object_update_y_door(PlacedObject *door, s32 initialMode) {
    f32 speed;
    f32 target;
    f32 angle;
    f32 remaining;
    f32 damping;
    f32 accel;
    s32 mode;
    s32 index;
    s32 openAngle;
    s32 row;
    s32 sound;
    s32 slow;
    f32 scale;

    sound = 0;
    slow = 0;
    placed_object_sync_door_group(door, initialMode);
    row = (door->settings.w & 0xFC00) >> 10;
    openAngle = (door->settings.w << 22) >> 22;
    mode = door->state & 3;
    target = openAngle;
    angle = door->angleY;
    speed = door->unk_84.f;
    if (mode == 0 || mode == 1) {
        target = 0.0f;
        if (mode == 1 && (door->state & 4)) {
            slow = 1;
        }
    }
    if (mode == 0 || mode == 3) {
        speed = 0.0f;
        angle = target;
    }
    if (angle != target || speed != 0.0f) {
        if (door->unk_7C.f == 0.0f) {
            if (slow) {
                door->unk_7C.f = 0.3f;
            } else {
                door->unk_7C.f = 0.3f;
            }
        }
        damping = door->unk_7C.f;
        if (door->unk_80.f == 0.0f) {
            if (slow) {
                door->unk_80.f = 0.075f;
            } else {
                door->unk_80.f = 0.075f;
            }
        }
        accel = door->unk_80.f;
        if (speed == 0.0f) {
            if (target == 0.0f) {
                sound = gPlacedObjectMotionSoundsFromClosing[row][0];
            } else {
                sound = gPlacedObjectMotionSounds[row][0];
            }
        }
        angle += speed;
        remaining = math_angle_difference(angle, target);
        if (fabsf(remaining) < fabsf(speed)) {
            speed = -speed * damping;
            if (fabsf(speed) < 1.0f) {
                speed = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    mode = 0;
                    sound = gPlacedObjectMotionSounds[row][3];
                } else {
                    mode = 3;
                    sound = gPlacedObjectMotionSounds[row][2];
                }
            } else {
                accel *= 0.5f;
                door->unk_80.f = accel;
            }
        } else if (remaining > 0.0f) {
            speed += accel;
            if (speed > 5.0f) {
                speed = 5.0f;
            }
        } else {
            speed -= accel;
            if (speed < -5.0f) {
                speed = -5.0f;
            }
        }
        if ((remaining < 0 ? -remaining : remaining) > 30.0f && remaining * speed < 0.0f) {
            speed = 0.0f;
        }
        if (angle < -180.0f) {
            angle += 360.0f;
        } else if (angle >= 180.0f) {
            angle -= 360.0f;
        }
        door->state &= ~3;
        door->state |= mode;
        if (sound != 0) {
            placed_object_play_sound(door, sound, 0x5DC0, 0x9C4, 0x1194, 0);
        }
    }
    door->unk_84.f = speed;
    if (gLevelStartKind != 0 || angle != door->angleY) {
        if (gCutsceneState[0] == 1 && cutscene_has_object_track(door - gPlacedObjects, 0) != 0) {
            angle = door->angleY;
        } else {
            door->angleY = angle;
        }
        index = (door->settings.w >> 24) & 0xFF;
        if (gLevel == LEVEL_W1_BRONTO_CAVERN) {
            music_set_rock_solid_door_state(255.0f - fabsf(((angle - (f32)openAngle) * 255.0f) / (f32)openAngle));
            return;
        }
        if (index != 0) {
            scale = 1.0f - fabsf((fabsf(angle) - (openAngle < 0 ? -openAngle : openAngle)) / (f32)openAngle);
            pulse_track_set_level(index - 1, scale);
            level_colors_blend(scale * 255.0f, index - 1);
            if (gLevel == LEVEL_W1_BARN_INSIDE && index - 1 == 0) {
                object_blend_vertex_colors(scale * 255.0f, 0, 0xF8);
            }
        }
    }
}
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 math_angle_difference(f32, f32);
void level_colors_blend(s32, s32);
void pulse_track_set_level(s32, f32);
void placed_object_sync_door_group(void *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void placed_object_update_z_door(PlacedObject *object) {
    f32 speed;
    f32 target;
    f32 angle;
    f32 remaining;
    f32 damping;
    f32 accel;
    s32 mode;
    s32 index;
    s32 openAngle;
    f32 scale;

    placed_object_sync_door_group(object, 1);
    mode = object->state & 3;
    openAngle = object->settings.h[1];
    target = openAngle;
    angle = object->angleZ;
    speed = object->unk_84.f;
    if (mode == 0 || mode == 1) {
        target = 0.0f;
    }
    if (mode == 0 || mode == 3) {
        speed = 0.0f;
        angle = target;
    }
    if (angle != target || speed != 0.0f) {
        if (object->unk_7C.f == 0.0f) {
            object->unk_7C.f = 0.3f;
        }
        damping = object->unk_7C.f;
        if (object->unk_80.f == 0.0f) {
            object->unk_80.f = 0.0075f;
        }
        if (angle > 90.0f) {
            accel = object->unk_80.f * (180.0f - angle);
        } else {
            accel = object->unk_80.f * angle;
        }
        if (speed == 0.0f) {
            if (target == 0.0f) {
                accel += 0.1f;
            } else {
                sound_play(0x4BA, 0x5DC0, 0, 0, 0, object->x, object->y,
                              object->z, 0xC8, 0x9C4);
                accel += 0.1f;
            }
        }
        angle += speed;
        remaining = math_angle_difference(angle, target);
        if (fabsf(remaining) < fabsf(speed)) {
            speed = -speed * damping;
            if (fabsf(speed) < object->unk_80.f * 133.33334f) {
                speed = 0.0f;
                angle = target;
                if (target == 0.0f) {
                    mode = 0;
                } else {
                    mode = 3;
                    sound_play(0x4BB, 0x5DC0, 0, 0, 0, object->x,
                                  object->y, object->z, 0xC8, 0x9C4);
                }
            } else {
                object->unk_80.f *= 0.5f;
            }
            triple_strip_create(object->x, object->y, object->z, 0.15f,
                          0xFF, 0);
        } else if (remaining > 0.0f) {
            speed += accel;
            if (speed > 10.0f) {
                speed = 10.0f;
            }
        } else {
            speed -= accel;
            if (speed < -10.0f) {
                speed = -10.0f;
            }
        }
        if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        object->state &= ~3;
        object->state |= mode;
    }
    object->unk_84.f = speed;
    if (gLevelStartKind != 0 || angle != object->angleZ) {
        object->angleZ = angle;
        index = (object->settings.w >> 24) & 0xFF;
        if (index != 0 && openAngle != 0) {
            scale = 1.0f - fabsf((angle - (f32)openAngle) / (f32)openAngle);
            pulse_track_set_level(index - 1, scale);
            level_colors_blend(scale * 255.0f, index - 1);
        }
    }
}
void placed_object_contact_door(PlacedObject *object, Actor *actor) {
    s32 state;

    if ((actor->interaction_state == 1) && (actor->parentIndexPlusOne == 0)) {
        state = object->state;
        if (!(state & 3)) {
            if (!(state & 4)) {
                object->state = state & 0xFFFC;
                object->state |= 2;
            }
        }
    }
}
void placed_object_update_vertical_door(PlacedObject *object) {
    s32 speed;
    s32 target;
    s32 scale;
    s32 rate;
    s32 base;

    if (object->unk_84.w == 0) {
        object->unk_84.w = object->y | 0x80000000;
    }
    speed = object->unk_7C.w;
    if (speed != 0) {
        // RULE-EXCEPTION: once-used copies rate/scale/base, each is needed (folding rate, scale or base into the target expression scores 175, 345, 830) and register-visible (lw $a1 at 0x15119420; move $a2,$t2 at 0x15119448; move $a3,$t4 at 0x15119450)
        rate = object->unk_80.w;
        // RULE-EXCEPTION: value-neutral mask, 0x15119424 lw $t9,0x84($a0) + sll/sra 16 needs the word read; (s16)object->unk_84.w loads lh 0x86 and scores 940
        base = (s16)(object->unk_84.w & 0xFFFF);
        scale = (object->settings.w >> 16) & 0xFFFF;
        object->state &= ~3;
        target = scale * rate / 256 + base;
        if (target != object->y) {
            s32 diff = object->y - target;

            if (diff < 0) {
                if (-diff < speed) {
                    object->y = target;
                } else {
                    object->y += speed;
                }
            } else if (diff < speed) {
                object->y = target;
            } else {
                object->y -= speed;
            }
            // RULE-EXCEPTION: same-value store, the unit's state idiom clears then ors the new state (`object->motion &= ~3; object->motion |= state;` in this file; here states 0 and 3); reference rereads and stores state at 0x151194B4 lbu $t3,0x73($a0) / sb $t3,0x73($a0); without it scores 1085
            object->state |= 0;
            return;
        }
        object->state |= 3;
    }
}
typedef struct {
    s16 x, y, z;
    u16 group;
    u8 unk_8[8];
} GroupedObjectVertex;

typedef struct VertexGroupMesh {
    u8 unk_0[4];
    f32 angleY;
    u8 unk_8[8];
    s16 x, y, z;
    u16 count;
    u8 unk_18[4];
    Gfx *commands;
    GroupedObjectVertex *outputs[2];
    GroupedObjectVertex *vertices;
    f32 scaleX, scaleY, scaleZ;
    u8 unk_38[0x1C];
    u16 modelIndex;
    u8 unk_56[0x26];
    s32 timer;
    f32 phase;
    s32 active;
} VertexGroupMesh;

void placed_object_mark_vertex_group(void *mesh, void *seed, s32 thresholdSquared, s32 group) {
    Gfx *cmd;
    u32 word;
    u32 base;
    s32 found;
    u32 i;
    u32 bits;
    GroupedObjectVertex *v;
    s32 z, x;

    cmd = ((VertexGroupMesh *)mesh)->commands;
    while (*(s8 *)cmd != -0x21) {
        switch (*(s8 *)cmd) {
        case 1:
            base = (cmd->words.w1 & 0xFFFFFF) >> 4;
            break;
        case 5:
            word = cmd->words.w1;
            found = 0;
            for (bits = word, i = 0; i < 3; i++) {
                v = &((VertexGroupMesh *)mesh)->vertices[(bits & 0xFF) / 10 + base];
                if (((GroupedObjectVertex *)seed)->x == v->x && ((GroupedObjectVertex *)seed)->y == v->y &&
                    ((GroupedObjectVertex *)seed)->z == v->z) {
                    found = 1;
                    v->group = group;
                } else {
                    bits >>= 8;
                }
            }
            if (found) {
                for (bits = word, i = 0; i != 3; i++) {
                    v = &((VertexGroupMesh *)mesh)->vertices[(bits & 0xFF) / 10 + base];
                    if (v->group == 0) {
                        x = v->x;
                        z = v->z;
                        if (thresholdSquared < z * z + x * x) {
                            v->group = group;
                            placed_object_mark_vertex_group(mesh, v, thresholdSquared, group);
                        }
                    }
                    bits >>= 8;
                }
            }
            break;
        }
        cmd++;
    }
}
void placed_object_mark_vertex_group(void *, void *, s32, s32);
f32 math_atan2(f32, f32);

void placed_object_init_vertex_groups(VertexGroupMesh *mesh) {
    GroupedObjectVertex *vertex;
    GroupedObjectVertex *base;
    s32 threshold;
    s32 group;
    s32 index;
    s32 sumX, sumZ;
    s32 angle;
    u8 inverse;
    s32 z;
    s32 x;
    s32 distance;
    f32 scale, cosine, sine;
    f32 originalZ;

    vertex = mesh->vertices;
    threshold = 100;
    if (mesh->modelIndex == 0x21 || mesh->modelIndex == 0x22) {
        threshold = 400;
    }
    mesh->active = 1;
    group = 0;
    for (index = 0; index < mesh->count; index++, vertex++) {
        if (vertex->group == 0) {
            z = vertex->z;
            // RULE-EXCEPTION: reuse, distance holds vertex->x before the squared sum (0x15119774 addu $v0,$t8,$t9 sums into the register that held x); a separate x local scores 155
            distance = vertex->x;
            distance = z * z + distance * distance;
            if (threshold < distance) {
                group++;
                vertex->group = group;
                placed_object_mark_vertex_group(mesh, vertex, threshold, group);
            }
        }
    }
    if (group != 0) {
        scale = 40.743664f;
        do {
            base = mesh->vertices;
            sumX = 0;
            sumZ = 0;
            vertex = base;
            for (index = 0; index < mesh->count; index++, vertex++) {
                if (group == vertex->group) {
                    sumX += vertex->x;
                    sumZ += vertex->z;
                }
            }
            if (sumX != 0 || sumZ != 0) {
                angle = (s32)(math_atan2((f32)sumX, (f32)sumZ) * scale) & 0xFF;
                vertex = base;
                if (group < angle) {
                    inverse = -angle;
                    cosine = math_sin_byte(inverse);
                    sine = math_cos_byte(inverse);
                    for (index = 0; index < mesh->count; index++, vertex++) {
                        if (group == vertex->group) {
                            vertex->group = (((group - 1) & 3) << 8) | angle;
                            originalZ = vertex->z;
                            x = vertex->x;
                            vertex->x = (s32)(originalZ * cosine + x * sine);
                            vertex->z = (s32)(originalZ * sine - x * cosine);
                        }
                    }
                }
            }
            group--;
        } while (group != 0);
    }
}
s32 guRandom(void);
Actor *actor_find_by_player_index(s32);

void placed_object_animate_vertex_transform(VertexGroupMesh *object) {
    f32 dist;
    GroupedObjectVertex *vertex;
    GroupedObjectVertex *out;
    s32 offset;
    s32 i;
    f32 *pair;
    Actor *player;
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 x;
    f32 y;
    f32 z;
    f32 sine;
    f32 rot[4][2];
    f32 rotCos;
    f32 rotSin;
    f32 cosine;
    f32 angle;

    vertex = object->vertices;
    out = object->outputs[gFrameBufferIndex];
    posX = object->x;
    posY = object->y;
    posZ = object->z;
    scaleX = object->scaleX;
    scaleY = object->scaleY;
    scaleZ = object->scaleZ;
    offset = object->angleY * 0.7111111f;
    if (object->active == 0) {
        placed_object_init_vertex_groups(object);
    }
    if (object->timer >= 0x400) {
        object->phase += ((f32)(object->timer - 0x400) - object->phase) * 0.1f * gFrameTimeStep;
        if (object->timer != 0x420) {
            object->timer--;
            if (object->timer == 0x400) {
                object->timer = 0;
                object->phase = 0.0f;
            }
        }
    } else {
        object->phase += (0.01953125f + 0.00390625f * (guRandom() % 6)) * gFrameTimeStep;
        object->timer -= guRandom() % 3;
        if (object->timer < 0x14) {
            object->timer = 0xEC;
        }
    }
    for (i = 0; i < 4; i++) {
        if (object->timer >= 0x400) {
            rot[i][0] = math_sin_byte(object->phase);
            rot[i][1] = math_cos_byte(object->phase);
        } else {
            angle = object->phase * 6.2831855f - 0.3926991f * i;
            if (angle <= 0.0f) {
                angle = 5.0f;
            } else {
                sine = math_sin_byte(object->timer >> 1);
                angle = sinf(angle) * (2.0f * sine) + 5.0f;
            }
            rot[i][0] = math_sin_byte(angle);
            rot[i][1] = math_cos_byte(angle);
        }
    }
    if (object->timer != 0x420) {
        player = actor_find_by_player_index(0);
        if (player != NULL) {
            x = player->x_position - object->x;
            y = player->y_position - object->y;
            z = player->z_position - object->z;
            dist = x * x + y * y + z * z;
            if (dist < 3072.0f) {
                if (player->extension->slamLanded == 1) {
                    object->timer = 0x420;
                } else {
                    object->timer = 0x41F;
                }
            }
        }
    }
    for (i = 0; i < object->count; i++) {
        if (vertex->group != 0) {
            sine = math_sin_byte(vertex->group + offset);
            cosine = math_cos_byte(vertex->group + offset);
            pair = rot[vertex->group >> 8];
            rotCos = pair[0];
            rotSin = pair[1];
            z = vertex->y * rotCos + vertex->z * rotSin;
            y = vertex->y * rotSin - vertex->z * rotCos;
            if (y < 1.0f) {
                z -= y;
                y = 1.0f;
            }
            x = vertex->x * cosine + z * sine;
            z = z * cosine - vertex->x * sine;
        } else {
            x = vertex->x;
            y = vertex->y;
            z = vertex->z;
        }
        out->x = x * scaleX + posX;
        out->y = y * scaleY + posY;
        out->z = z * scaleZ + posZ;
        out++;
        vertex++;
    }
}
