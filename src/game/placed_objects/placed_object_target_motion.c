#include "types.h"
#include "globals.h"
#include "rom_range.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_target_motion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

void placed_object_contact_activate_motion(PlacedObject *object, Actor *actor) {
    u8 flags;

    if (object->flags & 4) {
        flags = object->state;
        if (!(flags & 3) && !(flags & 4)) {
            if (actor->extension->slamLanded == 1) {
                object->state = flags & 0xFFFC;
                object->state |= 2;
            }
        }
    }
}

void placed_object_move_to_target(PlacedObject *);

void placed_object_move_on_activation(PlacedObject *object) {
    if (object->state & 2) {
        placed_object_move_to_target(object);
    }
}
void placed_object_play_sound(s32, s32, s32, s16, s32, s32);

void placed_object_move_to_target_half_step(PlacedObject *);

void placed_object_move_to_target(PlacedObject *object) {
    s32 step;
    s32 index;
    s32 i;
    s16 *current;
    s16 *previous;
    s32 *target;
    s16 sound;

    index = object->settings.w >> 10;
    if (object->x != object->unk_7C.w ||
        object->y != object->unk_80.w ||
        object->z != object->unk_84.w) {
        if (index != 0 && gPlacedObjectMotionSounds[index][4] != 0) {
            placed_object_move_to_target_half_step(object);
            return;
        }
        step = object->settings.w & 0xFFFF03FF;
        if (index != 0 && object->sound == 0) {
            sound = gPlacedObjectMotionSounds[index][0];
            if (sound != 0) {
                placed_object_play_sound((s32)object, sound, 0x5DC0, 0x7D0, 0xFA0, 0);
            }
        }
        current = &object->x;
        target = &object->unk_7C.w;
        previous = &object->velocityX;
        step = (step * gFrameTicks) >> 1;
        for (i = 0; i < 3; i++) {
            previous[i] = current[i];
            if (current[i] != target[i]) {
                if (target[i] < current[i]) {
                    current[i] -= step;
                    if (current[i] < target[i]) {
                        current[i] = target[i];
                    }
                } else {
                    current[i] += step;
                    if (target[i] < current[i]) {
                        current[i] = target[i];
                    }
                }
            }
            previous[i] = current[i] - previous[i];
        }
        return;
    }
    object->velocityX = object->velocityY = object->velocityZ = 0;
    if (object->sound != 0) {
        if (index != 0) {
            sound = gPlacedObjectMotionSounds[index][2];
            if (sound != 0) {
                placed_object_play_sound((s32)object, sound, 0x5DC0, 0x7D0, 0xFA0, 4);
            }
        }
        object->sound = 0;
    }
}

void placed_object_move_to_target_half_step(PlacedObject *object) {
    s32 rate;
    s32 step;
    s32 soundIndex;
    s16 *current;
    s32 *target;
    s16 *delta;
    s32 i;
    s32 played;
    s32 distance;
    s32 maximum;

    soundIndex = object->settings.w >> 10;
    played = 0;
    maximum = 0;
    rate = object->settings.w & 0xFFFF03FF;
    if (soundIndex != 0 && object->sound == 0 && gPlacedObjectMotionSounds[soundIndex][0] != 0) {
        placed_object_play_sound((s32)object, gPlacedObjectMotionSounds[soundIndex][0], 0x5DC0, 0x7D0, 0xFA0, 0);
        played = 1;
    }
    current = &object->x;
    target = &object->unk_7C.w;
    delta = &object->velocityX;
    step = (rate * gFrameTicks) >> 1;
    for (i = 0; i < 3; i++) {
        delta[i] = current[i];
        if (current[i] != target[i]) {
            if (target[i] < current[i]) {
                current[i] -= step;
                distance = current[i] - target[i];
                if (distance < 0) {
                    current[i] = target[i];
                }
            } else {
                current[i] += step;
                distance = target[i] - current[i];
                if (distance < 0) {
                    current[i] = target[i];
                }
            }
            if (maximum < distance) {
                maximum = distance;
            }
        }
        delta[i] = current[i] - delta[i];
    }
    if (soundIndex != 0 && gPlacedObjectMotionSounds[soundIndex][4] != 0) {
        maximum -= (gPlacedObjectMotionSounds[soundIndex][5] * rate) >> 1;
        if (maximum <= 0 && (-step < maximum || played != 0)) {
            placed_object_play_sound((s32)object, gPlacedObjectMotionSounds[soundIndex][4], 0x5DC0, 0x7D0, 0xFA0, 0);
        }
    }
}

void placed_object_approach_spin_rates(PlacedObject *object) {
    f32 step = object->settings.w * 0.00390625f;
    f32 rate = gFrameTicks;
    f32 *vel = &object->spinX;
    f32 *target = &object->unk_7C.f;
    f32 *rot = &object->angleX;
    s32 i;

    for (i = 0; i < 3; i++) {
        if (vel[i] != target[i]) {
            if (target[i] < vel[i]) {
                vel[i] -= step;
                if (vel[i] < target[i]) {
                    vel[i] = target[i];
                }
            } else {
                vel[i] += step;
                if (target[i] < vel[i]) {
                    vel[i] = target[i];
                }
            }
        }
        rot[i] += vel[i] * rate;
        if (rot[i] < 0.0f) {
            rot[i] += 360.0f;
        } else if (rot[i] >= 360.0f) {
            rot[i] -= 360.0f;
        }
    }
}
typedef struct PlacedObjectMorphVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 unk_06[0xA];
} PlacedObjectMorphVertex;

typedef struct PlacedObjectMorph {
    u8 unk_00[0x10];
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 unk_16[0xA];
    PlacedObjectMorphVertex *vertices[2];
    u8 unk_28[0x14];
    s32 animation;
    u8 unk_40[0x3C];
    s32 target;
    s32 buffer;
    s32 current;
} PlacedObjectMorph;

s32 memory_alloc(s32, s32, s32, s32);
void rom_read(s32, s32, s32, s32);

void placed_object_interpolate_morph_frames(PlacedObjectMorph *object) {
    s32 size;
    u16 id;
    u8 bank;
    f32 position;
    s32 frame;
    f32 fraction;
    s32 frameSize;
    s32 count;
    s16 *from;
    s32 current;
    s16 *to;
    int frames;
    s32 step;
    s32 i;

    id = object->animation;
    bank = gPlacedObjectMorphAnimations[id].bank;
    current = object->current;
    frames = gPlacedObjectMorphAnimations[id].frames;
    size = gGameArchiveRanges[bank].end - gGameArchiveRanges[bank].start;
    step = object->animation >> 16;
    if (object->buffer == 0) {
        object->buffer = memory_alloc(size, 1, 2, 0);
        rom_read(gGameArchiveRanges[bank].start, object->buffer, size, 1);
    }
    position = frames * (current * 0.000015259022f);
    frame = position;
    fraction = position - frame;
    if (frames == frame) {
        fraction = 1.0f;
        frame--;
    }
    frameSize = (size / frames) & ~1;
    count = (u32)frameSize / 6;
    from = (s16 *)(object->buffer + frame * frameSize);
    if (frames != frame + 1) {
        to = (s16 *)(object->buffer + (frame + 1) * frameSize);
    } else {
        to = from;
    }
    for (i = 0; i < count; i++) {
        object->vertices[gFrameBufferIndex][i].x = object->unk_10 + ((f32)from[i * 3] + ((f32)to[i * 3] -
            (f32)from[i * 3]) * fraction);
        object->vertices[gFrameBufferIndex][i].z = object->unk_12 + ((f32)from[i * 3 + 2] + ((f32)to[i * 3 + 2] -
            (f32)from[i * 3 + 2]) * fraction);
        object->vertices[gFrameBufferIndex][i].y = object->unk_14 + ((f32)from[i * 3 + 1] + ((f32)to[i * 3 + 1] -
            (f32)from[i * 3 + 1]) * fraction);
    }
    if (object->target < current) {
        current -= step;
        if (current < object->target) {
            current = object->target;
        }
    } else if (current < object->target) {
        current += step;
        if (object->target < current) {
            current = object->target;
        }
    }
    object->current = current;
}
typedef struct PlacedObjectAngularSpring {
    u8 unk_00[0x3C];
    s32 packedTarget;
    u8 unk_40[0x3C];
    f32 damping;
    f32 acceleration;
    f32 velocity;
} PlacedObjectAngularSpring;



f32 math_angle_difference(f32, f32);
void placed_object_play_sound(s32, s32, s32, s16, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

f32 placed_object_step_spring_angle(PlacedObjectAngularSpring *motion, f32 angle) {
    f32 velocity;
    f32 delta;
    f32 target;
    f32 magnitude;
    f32 damping;
    f32 acceleration;

    damping = motion->damping;
    acceleration = motion->acceleration;
    velocity = motion->velocity;
    target = (f32)((motion->packedTarget << 22) >> 22);
    if (angle != target || velocity != 0.0f) {
        if (velocity == 0.0f && (motion->packedTarget >> 10) != 0) {
            if (gPlacedObjectMotionSounds[motion->packedTarget >> 10][0] != 0) {
                placed_object_play_sound((s32)motion, gPlacedObjectMotionSounds[motion->packedTarget >> 10][0],
                                         0x5DC0, 0xC8, 0x9C4, 0);
            }
        }
        angle += velocity * (f32)gFrameTicks;
        delta = math_angle_difference(angle, target);
        magnitude = fabsf(delta);
        if (delta > 0.0f) {
            velocity += magnitude * acceleration;
        } else {
            velocity -= magnitude * acceleration;
        }
        velocity *= damping;
        if (fabsf(delta) < 0.01f && fabsf(velocity) < 0.01f) {
            angle = target;
            velocity = 0.0f;
        } else if (angle < 0.0f) {
            angle += 360.0f;
        } else if (angle >= 360.0f) {
            angle -= 360.0f;
        }
        motion->velocity = velocity;
    }
    return angle;
}

/*
 * This unit's .data section, 0x80089260-0x80089320 (maintainer ruling 2026-12-12, one end fixed: the start
 * follows from the references, the end is the 16-byte address before the table at 0x80089324, which this unit
 * does not read): the sounds of each of 16 sound sets, which this unit, placed_object_spring_x_and_rebound, placed_object_doors_and_vertices and
 * placed_object_sound_and_slide read. No reader bounds the row; 16 rows are what fits.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s16 gPlacedObjectMotionSounds[16][6] = {
    { 0, 0, 0, 0, 0, 0 }, { 1205, 1206, 0, 1207, 0, 0 },
    { 1208, 1208, 1209, 1209, 0, 0 }, { 1217, 1218, -1, 1219, 0, 0 },
    { 865, 865, 1217, 1217, 0, 0 }, { 1212, 1212, 0, 0, 1213, 30 },
    { 0, 0, 130, 130, 0, 0 }, { 1214, 1215, 1216, 0, 0, 0 },
    { 1215, 1215, -1, 0, 0, 0 }, { 1218, 1218, -1, -1, 0, 0 },
    { 1220, 1221, -1, -1, 0, 0 }, { 26, 1221, -1, -1, 0, 0 },
    { 1210, 0, 1211, 0, 0, 0 }, { 75, 75, 1224, 1224, 0, 0 },
    { 1659, 1659, 1224, 1224, 0, 0 }, { 1580, 1580, 1218, 1218, 0, 0 },
};
