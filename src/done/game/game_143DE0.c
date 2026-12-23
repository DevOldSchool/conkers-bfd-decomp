#include "types.h"
#include "globals.h"
#include "rom_range.h"

/*
 * Reviewed source unit: src/game/game_143DE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

void func_15116930(PlacedObject *arg0, struct127 *arg1) {
    u8 flags;

    if (arg0->flags & 4) {
        flags = arg0->state;
        if (!(flags & 3) && !(flags & 4)) {
            if (arg1->extension->unk57 == 1) {
                arg0->state = flags & 0xFFFC;
                arg0->state |= 2;
            }
        }
    }
}

void func_151169B4(void *);

void func_15116984(PlacedObject *arg0) {
    if (arg0->state & 2) {
        func_151169B4(arg0);
    }
}
void func_15114D24(s32, s32, s32, s16, s32, s32);

void func_15116BAC(u8 *);

void func_151169B4(void *arg0) {
    s32 step;
    s32 index;
    s32 i;
    s16 *current;
    s16 *previous;
    s32 *target;
    s16 sound;

    index = *(s32 *)((u8 *)arg0 + 0x3C) >> 10;
    if (*(s32 *)((u8 *)arg0 + 0x7C) != *(s16 *)((u8 *)arg0 + 0x10) ||
        *(s32 *)((u8 *)arg0 + 0x80) != *(s16 *)((u8 *)arg0 + 0x12) ||
        *(s32 *)((u8 *)arg0 + 0x84) != *(s16 *)((u8 *)arg0 + 0x14)) {
        if (index != 0 && D_80089260[index][4] != 0) {
            func_15116BAC(arg0);
            return;
        }
        step = *(s32 *)((u8 *)arg0 + 0x3C) & 0xFFFF03FF;
        if (index != 0 && *(u16 *)((u8 *)arg0 + 0x74) == 0) {
            sound = D_80089260[index][0];
            if (sound != 0) {
                func_15114D24((s32)arg0, sound, 0x5DC0, 0x7D0, 0xFA0, 0);
            }
        }
        current = (s16 *)((u8 *)arg0 + 0x10);
        target = (s32 *)((u8 *)arg0 + 0x7C);
        previous = (s16 *)((u8 *)arg0 + 0x5A);
        step = (step * D_800BE9E4) >> 1;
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
    *(s16 *)((u8 *)arg0 + 0x5A) = *(s16 *)((u8 *)arg0 + 0x5C) = *(s16 *)((u8 *)arg0 + 0x5E) = 0;
    if (*(u16 *)((u8 *)arg0 + 0x74) != 0) {
        if (index != 0) {
            sound = D_80089260[index][2];
            if (sound != 0) {
                func_15114D24((s32)arg0, sound, 0x5DC0, 0x7D0, 0xFA0, 4);
            }
        }
        *(u16 *)((u8 *)arg0 + 0x74) = 0;
    }
}

void func_15116BAC(u8 *arg0) {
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

    soundIndex = *(s32 *)(arg0 + 0x3C) >> 10;
    played = 0;
    maximum = 0;
    rate = *(s32 *)(arg0 + 0x3C) & 0xFFFF03FF;
    if (soundIndex != 0 && *(u16 *)(arg0 + 0x74) == 0 && D_80089260[soundIndex][0] != 0) {
        func_15114D24((s32)arg0, D_80089260[soundIndex][0], 0x5DC0, 0x7D0, 0xFA0, 0);
        played = 1;
    }
    current = (s16 *)(arg0 + 0x10);
    target = (s32 *)(arg0 + 0x7C);
    delta = (s16 *)(arg0 + 0x5A);
    step = (rate * D_800BE9E4) >> 1;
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
    if (soundIndex != 0 && D_80089260[soundIndex][4] != 0) {
        maximum -= (D_80089260[soundIndex][5] * rate) >> 1;
        if (maximum <= 0 && (-step < maximum || played != 0)) {
            func_15114D24((s32)arg0, D_80089260[soundIndex][4], 0x5DC0, 0x7D0, 0xFA0, 0);
        }
    }
}

void func_15116D7C(f32 *arg0) {
    f32 step = *(s32 *)((u8 *)arg0 + 0x3C) * 0.00390625f;
    f32 rate = D_800BE9E4;
    f32 *vel = (f32 *)((u8 *)arg0 + 0x60);
    f32 *target = (f32 *)((u8 *)arg0 + 0x7C);
    f32 *rot = arg0;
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
typedef struct Game143DE0MorphVertex {
    s16 x;
    s16 y;
    s16 z;
    u8 unk_06[0xA];
} Game143DE0MorphVertex;

typedef struct Game143DE0Morph {
    u8 unk_00[0x10];
    s16 unk_10;
    s16 unk_12;
    s16 unk_14;
    u8 unk_16[0xA];
    Game143DE0MorphVertex *vertices[2];
    u8 unk_28[0x14];
    s32 animation;
    u8 unk_40[0x3C];
    s32 target;
    s32 buffer;
    s32 current;
} Game143DE0Morph;

typedef struct Game143DE0MorphAnim {
    u8 bank;
    u8 frames;
} Game143DE0MorphAnim;

s32 func_10003C40(s32, s32, s32, s32);
void func_10004514(s32, s32, s32, s32);
extern Game143DE0MorphAnim D_80089320[];

void func_15116EA4(Game143DE0Morph *arg0) {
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

    id = arg0->animation;
    bank = D_80089320[id].bank;
    current = arg0->current;
    frames = D_80089320[id].frames;
    size = D_8002AAD0[bank].end - D_8002AAD0[bank].start;
    step = arg0->animation >> 16;
    if (arg0->buffer == 0) {
        arg0->buffer = func_10003C40(size, 1, 2, 0);
        func_10004514(D_8002AAD0[bank].start, arg0->buffer, size, 1);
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
    from = (s16 *)(arg0->buffer + frame * frameSize);
    if (frames != frame + 1) {
        to = (s16 *)(arg0->buffer + (frame + 1) * frameSize);
    } else {
        to = from;
    }
    for (i = 0; i < count; i++) {
        arg0->vertices[D_800BE9C0][i].x = arg0->unk_10 + ((f32)from[i * 3] + ((f32)to[i * 3] - (f32)from[i * 3]) * fraction);
        arg0->vertices[D_800BE9C0][i].z = arg0->unk_12 + ((f32)from[i * 3 + 2] + ((f32)to[i * 3 + 2] - (f32)from[i * 3 + 2]) * fraction);
        arg0->vertices[D_800BE9C0][i].y = arg0->unk_14 + ((f32)from[i * 3 + 1] + ((f32)to[i * 3 + 1] - (f32)from[i * 3 + 1]) * fraction);
    }
    if (arg0->target < current) {
        current -= step;
        if (current < arg0->target) {
            current = arg0->target;
        }
    } else if (current < arg0->target) {
        current += step;
        if (arg0->target < current) {
            current = arg0->target;
        }
    }
    arg0->current = current;
}
typedef struct Game143DE0Motion {
    u8 pad0[0x3C];
    s32 packedTarget;
    u8 pad40[0x3C];
    f32 damping;
    f32 acceleration;
    f32 velocity;
} Game143DE0Motion;



f32 func_15048A70(f32, f32);
void func_15114D24(s32, s32, s32, s16, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

f32 func_151172D8(Game143DE0Motion *arg0, f32 angle) {
    f32 velocity;
    f32 delta;
    f32 target;
    f32 magnitude;
    f32 damping;
    f32 acceleration;

    damping = arg0->damping;
    acceleration = arg0->acceleration;
    velocity = arg0->velocity;
    target = (f32)((arg0->packedTarget << 22) >> 22);
    if (angle != target || velocity != 0.0f) {
        if (velocity == 0.0f && (arg0->packedTarget >> 10) != 0) {
            if (D_80089260[arg0->packedTarget >> 10][0] != 0) {
                func_15114D24((s32)arg0, D_80089260[arg0->packedTarget >> 10][0], 0x5DC0, 0xC8, 0x9C4, 0);
            }
        }
        angle += velocity * (f32)D_800BE9E4;
        delta = func_15048A70(angle, target);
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
        arg0->velocity = velocity;
    }
    return angle;
}

/*
 * This unit's .data section, 0x80089260-0x80089320 (maintainer ruling 2026-12-12, one end fixed: the start
 * follows from the references, the end is the 16-byte address before the table at 0x80089324, which this unit
 * does not read): the sounds of each of 16 sound sets, which this unit, game_1449A0, game_144C70 and
 * game_14BC30 read. No reader bounds the row; 16 rows are what fits.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s16 D_80089260[16][6] = {
    { 0, 0, 0, 0, 0, 0 }, { 1205, 1206, 0, 1207, 0, 0 },
    { 1208, 1208, 1209, 1209, 0, 0 }, { 1217, 1218, -1, 1219, 0, 0 },
    { 865, 865, 1217, 1217, 0, 0 }, { 1212, 1212, 0, 0, 1213, 30 },
    { 0, 0, 130, 130, 0, 0 }, { 1214, 1215, 1216, 0, 0, 0 },
    { 1215, 1215, -1, 0, 0, 0 }, { 1218, 1218, -1, -1, 0, 0 },
    { 1220, 1221, -1, -1, 0, 0 }, { 26, 1221, -1, -1, 0, 0 },
    { 1210, 0, 1211, 0, 0, 0 }, { 75, 75, 1224, 1224, 0, 0 },
    { 1659, 1659, 1224, 1224, 0, 0 }, { 1580, 1580, 1218, 1218, 0, 0 },
};
