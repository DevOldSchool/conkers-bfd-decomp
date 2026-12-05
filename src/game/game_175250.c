#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_175250.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parametric_elements.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1514803C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void *func_10022EC0(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

typedef struct {
    s32 values[8];
} Struct15147DA0;

void *func_15147DA0(void *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4,
                    s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                    s32 arg10, void *arg11, s32 arg12, u8 arg13, s32 arg14) {
    void *temp_v0;
    void *temp_a0;

    *(s32 *)((u8 *)arg0 + 0x10) = 1;
    temp_v0 = func_15147A80(arg0, (u8 *)arg2 + 0x48, 0x14, 1, 0, 1,
                           arg9, arg10, arg12, arg13, arg14);
    if (temp_v0 == 0) {
        return 0;
    }
    temp_a0 = *(void **)((u8 *)temp_v0 + 0x98);
    func_10022EC0(temp_a0, arg1, 0x20);
    *(s8 *)((u8 *)temp_a0 + 0x20) = arg3;
    *(s8 *)((u8 *)temp_a0 + 0x21) = arg4;
    *(s8 *)((u8 *)temp_a0 + 0x22) = arg5;
    *(s8 *)((u8 *)temp_a0 + 0x23) = arg6;
    *(s8 *)((u8 *)temp_a0 + 0x24) = arg7;
    *(s8 *)((u8 *)temp_a0 + 0x25) = arg8;
    *(Struct15147DA0 *)((u8 *)temp_a0 + 0x28) = *(Struct15147DA0 *)arg11;
    return temp_v0;
}
typedef s32 (*Game175250Callback)();

extern Game175250Callback D_8008A3E0[];
extern Game175250Callback D_8008A3F8[];
extern Game175250Callback D_8008A42C[];

typedef struct {
    f32 x, y, z;
    f32 velocity;
    u16 phase;
    u8 pad12[2];
} Game175250Point;

typedef struct {
    f32 field0;
    f32 speedX;
    f32 speedY;
    f32 speedZ;
    f32 gravity;
    u8 pad14[4];
    u8 flags;
    u8 pad19[2];
    u8 unk_1B;
    s16 unk_1C;
    s16 unk_1E;
    u8 state;
    u8 unk_21;
    u8 unk_22;
    u8 callback23;
    u8 callback24;
    u8 pad25[3];
} Game175250Motion;

typedef struct {
    f32 height;
    u8 data[0x19];
    u8 kind;
    u8 pad1E[0x16];
} Game175250Collision;

typedef struct {
    u8 pad0[0x10];
    Vec3i position;
    s16 unk_1C;
    u8 pad1E[7];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 start;
    s8 end;
    u8 pad2F[0x25];
    Vec3f unk_54;
    Game175250Collision collision;
    Game175250Point *points;
    Game175250Motion *motion;
} Game175250Trail;

s8 func_15147EB8(Game175250Trail *arg0) {
    Game175250Motion *motion = arg0->motion;
    s8 state = 0;
    u8 index;
    Game175250Point *points;

    index = motion->state;
    if (index != 0) {
        if (D_8008A3E0[index](arg0) == 0) {
            state = 1;
        }
    }
    index = motion->unk_21;
    // RULE-EXCEPTION: mixed zero spellings, !state here and state == 0 below keep IDO from sharing one sltiu; one spelling hoists sltiu a3,a2,1 above the flags test (reference bnez a2 at 0x15147F58) and scores 1244
    if (index != 0 && !state) {
        if (D_8008A3F8[index](arg0) == 0) {
            state = 1;
        }
    }
    if ((motion->flags & 0x40) && state == 0) {
        s16 count;
        s32 product;

        count = arg0->unk_1C;
        if (count < motion->unk_1C) {
            product = count * motion->unk_1E;
            if (product < motion->unk_1B) {
                motion->unk_1B = product;
            }
        }
    }
    if (state != 0) {
        index = motion->unk_22;
        if (index != 0) {
            D_8008A42C[index](arg0, state == 0, state);
        }
    }
    points = arg0->points;
    if (arg0->count > 0) {
        // RULE-EXCEPTION: (u32) byte arithmetic as in func_151488C4; points + arg0->start swaps addu t8,v0,t7 at 0x15147FEC (scores 10)
        arg0->unk_54 = *(Vec3f *)((u32)points + arg0->start * 0x14);
    } else {
        arg0->unk_54.x = 0.0f;
        arg0->unk_54.y = 0.0f;
        arg0->unk_54.z = 0.0f;
    }
    return state == 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_175250/func_1514803C.s")
extern f32 D_800BE9A4;

s32 func_151488C4(Game175250Trail *arg0) {
    Game175250Point *points;
    Game175250Motion *motion;
    s32 phase;
    struct {
        u16 step;
        u8 pad2[2];
    } interval;
    s32 index;
    s32 count;
    s32 phaseIndex;
    Game175250Point *point;

    points = arg0->points;
    motion = arg0->motion;
    index = arg0->start;
    if (index != arg0->end) {
        do {
            point = (Game175250Point *)((u32)points + index * 0x14);
            index++;
            point->velocity -= motion->gravity * D_800BE9A4;
            point->x += motion->speedX * D_800BE9A4;
            point->y += point->velocity * D_800BE9A4;
            point->z += motion->speedZ * D_800BE9A4;
            if (index == arg0->capacity) {
                index = 0;
            }
        } while (index != arg0->end);
    }
    count = arg0->count;
    if (count < arg0->capacity - 1) {
        phase = (motion->flags & 0x20) ? 0x1000 : 0;
        if (count != 0) {
            interval.step = 0x1000 / count;
        }
        arg0->count = count + 1;
        *(Vec3i *)&points[arg0->end] = arg0->position;
        points[arg0->end].velocity = motion->speedY;
        arg0->end++;
        if (arg0->end == arg0->capacity) {
            arg0->end = 0;
        }
        phaseIndex = arg0->start;
        if (phaseIndex != arg0->end) {
            do {
                points[phaseIndex].phase = phase;
                if (motion->flags & 0x20) {
                    phase = (phase - interval.step) & 0xFFFF;
                } else {
                    phase += interval.step;
                    phase &= 0xFFFF;
                }
                phaseIndex++;
                if (phaseIndex == arg0->capacity) {
                    phaseIndex = 0;
                }
            } while (phaseIndex != arg0->end);
        }
    } else if (motion->flags & 0x17) {
        motion->state = 3;
    } else {
        motion->state = 2;
    }
    return 1;
}

extern f32 D_800BE9A4;

s32 func_15148AF4(void *arg0) {
    s32 var_a1;
    void *temp_a2;
    void *temp_v1;
    u8 *records = *(u8 **)((u8 *)arg0 + 0x94);

    temp_v1 = *(void **)((u8 *)arg0 + 0x98);
    var_a1 = *(s8 *)((u8 *)arg0 + 0x2E);
    do {
        var_a1 -= 1;
        if (var_a1 < 0) {
            var_a1 = *(u8 *)((u8 *)arg0 + 0x25) - 1;
        }
        temp_a2 = (void *)((s32)records + (var_a1 * 0x14));
        *(f32 *)((u8 *)temp_a2 + 0xC) = (f32) (*(f32 *)((u8 *)temp_a2 + 0xC) - (*(f32 *)((u8 *)temp_v1 + 0x10) * D_800BE9A4));
        *(f32 *)((u8 *)temp_a2 + 0) = (f32) ((*(f32 *)((u8 *)temp_v1 + 4) * D_800BE9A4) + *(f32 *)((u8 *)temp_a2 + 0));
        *(f32 *)((u8 *)temp_a2 + 4) = (f32) ((*(f32 *)((u8 *)temp_a2 + 0xC) * D_800BE9A4) + *(f32 *)((u8 *)temp_a2 + 4));
        *(f32 *)((u8 *)temp_a2 + 8) = (f32) ((*(f32 *)((u8 *)temp_v1 + 0xC) * D_800BE9A4) + *(f32 *)((u8 *)temp_a2 + 8));
    } while (var_a1 != *(s8 *)((u8 *)arg0 + 0x2D));
    return 1;
}

typedef s32 (*Game175250HitCallback)(void *, f32, f32, f32, f32, void *);
extern Game175250HitCallback D_8008A430[];
extern Game175250HitCallback D_8008A450[];
s32 func_15046C80(f32 *, u16, f32, void *);

s32 func_15148BA4(Game175250Trail *arg0) {
    s32 index;
    Game175250Motion *motion;
    s32 points;
    Vec3f oldPosition;
    Vec3f position;
    u8 callback;

    motion = arg0->motion;
    points = (s32)arg0->points;
    index = arg0->end;
    if (motion->flags & 7) {
        oldPosition = *(Vec3f *)((u32)points + arg0->start * 0x14);
    }
    do {
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        ((Game175250Point *)((u32)points + index * 0x14))->velocity -= motion->gravity * D_800BE9A4;
        ((Game175250Point *)((u32)points + index * 0x14))->x += motion->speedX * D_800BE9A4;
        ((Game175250Point *)((u32)points + index * 0x14))->y += ((Game175250Point *)((u32)points + index * 0x14))->velocity * D_800BE9A4;
        ((Game175250Point *)((u32)points + index * 0x14))->z += motion->speedZ * D_800BE9A4;
    } while (index != arg0->start);
    if (motion->flags & 0x17) {
        if (((Game175250Point *)((u32)points + arg0->start * 0x14))->y < oldPosition.y) {
            position.x = ((Game175250Point *)((u32)points + arg0->start * 0x14))->x;
            position.y = oldPosition.y;
            position.z = ((Game175250Point *)((u32)points + arg0->start * 0x14))->z;
            if (func_15046C80(&position.x, 0, ((Game175250Point *)((u32)points + arg0->start * 0x14))->y,
                              &arg0->collision) != 0) {
                if (arg0->collision.kind == 3) {
                    callback = motion->callback24;
                    if (callback != 0 &&
                        D_8008A450[callback](arg0, oldPosition.x, oldPosition.y,
                                             oldPosition.z, arg0->collision.height,
                                             arg0->collision.data) == 0) {
                        return 0;
                    }
                } else {
                    callback = motion->callback23;
                    if (callback != 0 &&
                        D_8008A430[callback](arg0, oldPosition.x, oldPosition.y,
                                             oldPosition.z, arg0->collision.height,
                                             arg0->collision.data) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

s32 func_15148DE0(Game175250Trail *arg0) {
    Game175250Motion *motion;
    Game175250Point *points;
    u16 step;
    u16 value;
    s32 i;

    if (arg0->count >= 3) {
        arg0->count--;
        points = arg0->points;
        motion = arg0->motion;
        i = arg0->start;
        step = 0x1000 / arg0->count;
        value = (motion->flags & 0x20) ? 0x1000 : 0;
        if (--arg0->end < 0) {
            arg0->end = arg0->capacity - 1;
        }
        while (i != arg0->end) {
            points[i].phase = value;
            if (motion->flags & 0x20) {
                value -= step;
            } else {
                value += step;
            }
            if (++i == arg0->capacity) {
                i = 0;
            }
        }
        return 1;
    }
    return 0;
}
s32 func_15148EF8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    void *temp_v1;

    temp_v1 = *(void **)((u8 *)arg0 + 0x98);
    *(u8 *)((u8 *)temp_v1 + 0x20) = 4;
    return 1;
}

typedef struct Game175250PrimaryPacket {
    f32 x;
    f32 y;
    f32 z;
    s16 angle;
    s16 enabled;
    s32 active;
    u8 pad14;
    s8 kind;
    u8 pad16[2];
} Game175250PrimaryPacket;

typedef struct Game175250SecondaryPacket {
    f32 value0;
    f32 value1;
    f32 value2;
    f32 value3;
    f32 value4;
    u8 pad14[4];
    u8 size;
    u8 type;
    u8 color0;
    u8 color1;
    u8 pad1C[4];
} Game175250SecondaryPacket;

void func_15148F1C(u8 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4,
                    s32 arg5, s32 arg6, f32 arg7, s16 arg8, f32 arg9,
                    f32 arg10, u8 arg11) {
    f32 amount;
    Game175250PrimaryPacket primary;
    Game175250SecondaryPacket secondary;
    f32 channel0;
    f32 channel1;
    f32 channel2;
    f32 channel3;
    Struct15147DA0 colors;

    channel0 = func_151423D8((u8)arg6);
    channel1 = func_151423D8((u8)(arg6 - 0x40));
    channel2 = func_151423D8((u8)arg5);
    channel3 = func_151423D8((u8)(arg5 - 0x40));

    primary.active = 1;
    primary.enabled = 1;
    secondary.color0 = 0xFF;
    secondary.size = 8;
    secondary.type = arg0;
    if (arg0 == 0xA) {
        secondary.size = 0x28;
    }

    primary.x = arg1;
    primary.y = arg2;
    primary.z = arg3;
    secondary.value0 = arg9;
    secondary.value4 = arg10;
    amount = arg7 * channel0;
    secondary.value1 = amount * channel3;
    secondary.value2 = -arg7 * channel1;
    secondary.color1 = 0xFF;
    secondary.value3 = amount * channel2;
    primary.kind = arg4 + 3;
    primary.angle = arg8;

    colors.values[0] = 0;
    colors.values[1] = 1;
    colors.values[2] = 0x160600;
    colors.values[3] = 3;
    colors.values[4] = 0x10;
    colors.values[5] = 0x80;
    colors.values[6] = 0x20;
    ((u8 *)&colors)[0x1C] = 0;
    ((u8 *)&colors)[0x1D] = 9;
    func_15147DA0(&primary, &secondary, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                  &colors, 0, arg11, 1);
}
s32 func_151490C8(void *arg0) {
    s32 var_v1;
    u8 *temp_v0;

    temp_v0 = *(u8 **)((u8 *)arg0 + 0x98);
    var_v1 = *(s16 *)((u8 *)arg0 + 0x1C) * 8;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    *(s8 *)(temp_v0 + 0x1B) = var_v1;
    // The ROM tests the stored byte unsigned (andi 0xFF; bgez), so this branch is never taken.
    if ((var_v1 & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
void func_15149104(void *arg0) {
    func_151478F4(arg0);
}
