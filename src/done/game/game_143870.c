#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_143870.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

f32 func_15047C00(f32);
extern f32 D_800A2FB0;
extern f32 D_800A2FB4;
extern s32 D_800BE9E4;

void func_151163C0(u8 *actor) {
    f32 heightScale;
    s32 heightRate;
    s32 swayRate;
    f32 swayScale;
    s16 previousHeight;
    f32 previousSway;
    f32 result;

    heightRate = (*(s32 *)(actor + 0x3C) >> 16) & 0xFF;
    heightScale = (f32)(*(s32 *)(actor + 0x3C) & 0xFF);
    swayRate = (*(s32 *)(actor + 0x3C) >> 24) & 0xFF;
    swayScale = (f32)(u32)((*(s32 *)(actor + 0x3C) >> 8) & 0xFF) * 1.40625f;
    previousHeight = *(s16 *)(actor + 0x12);
    previousSway = *(f32 *)actor;
    *(f32 *)(actor + 0x18) = func_15047C00((f32)*(s32 *)(actor + 0x7C) * D_800A2FB0) * heightScale;
    result = func_15047C00((f32)*(s32 *)(actor + 0x80) * D_800A2FB4) * swayScale;
    *(f32 *)actor = result;
    *(s32 *)(actor + 0x7C) += heightRate * D_800BE9E4;
    *(s32 *)(actor + 0x80) += swayRate * D_800BE9E4;
    *(s16 *)(actor + 0x5C) = *(s16 *)(actor + 0x12) - previousHeight;
    *(f32 *)(actor + 0x60) = result - previousSway;
}
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_15116888(s32, s32, s32, void *);
void func_100111C8(u16);
void func_1511515C(void *);
extern u8 D_800CC2D0[];
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct Game143870Spinner {
    u8 unk_00[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x26];
    union {
        s32 packed;
        s16 speed;
    } unk_3C;
    u8 unk_40[0xF];
    u8 flags;
    u8 unk_50[0x14];
    f32 velocity;
    u8 unk_68[0xC];
    u16 sound;
    u8 unk_76[0x6];
    s32 unk_7C;
    s32 timer;
} Game143870Spinner;
void func_1511650C(Game143870Spinner *arg0, s32 arg1, s32 arg2, f32 arg3) {
    s32 push;
    s32 value;
    s32 timer;
    s32 adjustment;

    if (!(arg0->flags & 4)) {
        push = 0;
    } else {
        push = func_15116888(arg0->x, arg0->z, (s32)&arg0->unk_7C, D_800CC2D0) >> 3;
    }
    if ((arg1 & 1) && push < 0) {
        push = 0;
    }
    value = arg0->unk_3C.speed;
    // RULE-EXCEPTION: in-place update, speed loads into $v0 and addu $v0,$v0,$a0 at 0x1511657C sums in place; value = speed + push scores 350
    value += push;
    if (push != 0) {
        arg0->timer = 0;
    }
    timer = arg0->timer;
    // RULE-EXCEPTION: early computation, mul.d/trunc.w.d at 0x15116598 run before bgtz $v1 at 0x151165A4 on both paths; computing it inside the block scores 665
    adjustment = value * -0.0032;
    if (timer <= 0) {
        value += adjustment;
        if (value > 0) {
            value--;
            if (value <= 0) {
                if (push == 0) {
                    if (timer == 0) {
                        arg0->timer = 20;
                    } else {
                        arg0->timer = 0;
                        value = 0;
                    }
                } else {
                    value = 0;
                }
            }
        } else if (value < 0) {
            value++;
            if (value >= 0) {
                if (push == 0) {
                    if (timer == 0) {
                        arg0->timer = 20;
                    } else {
                        arg0->timer = 0;
                        value = 0;
                    }
                } else {
                    value = 0;
                }
            }
        }
    // RULE-EXCEPTION: redundant test, the reference re-tests timer with blezl $v1 at 0x15116630; a plain else scores 475
    } else if (timer > 0) {
        if (value > 0) {
            value++;
            arg0->timer = timer - D_800BE9E4;
            if (arg0->timer <= 0) {
                arg0->timer = -1;
            }
        } else {
            value--;
            arg0->timer = timer - D_800BE9E4;
            if (arg0->timer <= 0) {
                arg0->timer = -1;
            }
        }
    }
    // RULE-EXCEPTION: in-place update, sll $t1,$v0,16 at 0x15116684 is allocated before the lw $t2 of the packed word; | (value << 16) scores 50
    value <<= 16;
    arg0->unk_3C.packed = (arg0->unk_3C.packed & 0xFFFF) | value;
    func_1511515C(arg0);
    if (arg2 != 0) {
        f32 velocity;
        f32 amount;
        u32 pitch;
        u16 sound;

        velocity = arg0->velocity;
        amount = fabsf(velocity) * 0.1f;
        if (amount > 1.0f) {
            amount = 1.0f;
        }
        pitch = 12767.0f * amount + 20000.0f;
        sound = arg0->sound;
        // RULE-EXCEPTION: reuse, sub.s $fa0 at 0x15116794 writes the volume over amount's register; a separate volume local scores 9628
        amount = amount * arg3 - 500.0f;
        if (sound == 0) {
            if (velocity > 0.01f) {
                arg0->sound = func_10010F88(arg2, pitch, (s16)amount, 0, -1, arg0->x, arg0->y, arg0->z, 1000, 6000);
            }
        } else if (velocity > 0.01f) {
            func_1000F91C(sound, (u16)pitch, amount, 0, -1, arg0->x, arg0->y, arg0->z, 200, 2000);
        } else {
            func_100111C8(sound);
            arg0->sound = 0;
        }
    }
}

s32 func_15116888(s32 arg0, s32 arg1, s32 arg2, void *arg3) {
    s32 x;
    s32 z;
    s32 bearing;
    s32 angle;
    s32 tmp1;
    f32 result;
    f32 displacement[3];
    f32 cosine;

    x = (s32)*(f32 *)((u8 *)arg3 + 0x14);
    z = (s32)*(f32 *)((u8 *)arg3 + 0x1C);
    tmp1 = z;
    displacement[0] = (f32)(x - arg0);
    displacement[2] = tmp1 - arg1;
    bearing = func_150490A8(displacement);
    angle = *(u16 *)((u8 *)arg3 + 0x76);
    angle = 0x40 - (angle >> 8);
    angle -= bearing;
    cosine = func_15048A40(angle);
    result = *(f32 *)((u8 *)arg3 + 0x3C) * cosine;
    return (s32)result;
}
void func_15116924(s32 arg0) {

}
