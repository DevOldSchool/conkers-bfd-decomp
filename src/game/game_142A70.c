#include "types.h"
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_142A70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1511575C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_151155C0(void *arg0) {
    s32 divisor;
    s32 count;
    s32 target;
    s32 enabled;
    s32 crossed;
    s32 start;
    s32 step;
    s16 next;

    divisor = (u8)(*(s32 *)((u8 *)arg0 + 0x3C) >> 16);
    count = (u8)(*(s32 *)((u8 *)arg0 + 0x3C) >> 24) + 1;
    target = (s16)*(s32 *)((u8 *)arg0 + 0x3C);
    enabled = 0;
    crossed = 0;
    start = *(s16 *)((u8 *)arg0 + 0x12);
    if ((*(u8 *)((u8 *)arg0 + 0x4F) & 4) == 4) {
        enabled = 1;
    }
    if (*(s32 *)((u8 *)arg0 + 0x7C) == 0) {
        *(s32 *)((u8 *)arg0 + 0x7C) = *(s16 *)((u8 *)arg0 + 0x12);
    }
    step = (target - *(s32 *)((u8 *)arg0 + 0x7C)) / divisor;
    if (*(s32 *)((u8 *)arg0 + 0x80) == 0) {
        if (*(s32 *)((u8 *)arg0 + 0x7C) == *(s16 *)((u8 *)arg0 + 0x12)) {
            if (enabled) {
                *(s32 *)((u8 *)arg0 + 0x80) = count;
            }
        } else {
            next = *(s16 *)((u8 *)arg0 + 0x12) - step;
            if (*(s32 *)((u8 *)arg0 + 0x7C) < target) {
                if (*(s32 *)((u8 *)arg0 + 0x7C) < next) {
                    crossed = 1;
                }
            } else if (next < *(s32 *)((u8 *)arg0 + 0x7C)) {
                crossed = 1;
            }
            if (crossed) {
                *(s16 *)((u8 *)arg0 + 0x12) = next;
            } else {
                *(s16 *)((u8 *)arg0 + 0x12) = *(s32 *)((u8 *)arg0 + 0x7C);
                *(s32 *)((u8 *)arg0 + 0x80) = -count;
            }
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0x80) > 0) {
        next = *(s16 *)((u8 *)arg0 + 0x12) + step;
        if (*(s32 *)((u8 *)arg0 + 0x7C) < target) {
            if (next < target) {
                crossed = 1;
            }
        } else if (target < next) {
            crossed = 1;
        }
        if (crossed) {
            *(s16 *)((u8 *)arg0 + 0x12) = next;
            *(s32 *)((u8 *)arg0 + 0x80) = count;
        } else {
            *(s16 *)((u8 *)arg0 + 0x12) = target;
            *(s32 *)((u8 *)arg0 + 0x80) = *(s32 *)((u8 *)arg0 + 0x80) - 1;
        }
    }
    if (*(s32 *)((u8 *)arg0 + 0x80) < 0) {
        *(s32 *)((u8 *)arg0 + 0x80) = *(s32 *)((u8 *)arg0 + 0x80) + 1;
    }
    *(s16 *)((u8 *)arg0 + 0x5C) = *(s16 *)((u8 *)arg0 + 0x12) - start;
}
typedef struct Game142A70Mover {
    u8 unk_00[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x26];
    s32 params;
    u8 unk_40[0xF];
    u8 flags;
    u8 unk_50[0xA];
    s16 deltaX;
    s16 deltaY;
    s16 deltaZ;
    u8 unk_60[0x1C];
    s32 home;
    s32 state;
    s32 sound;
} Game142A70Mover;

s32 func_10010E78(u16, u16, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_100111C8(u16);
extern f32 D_800A2F98;
extern f32 D_800A2F9C;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1511575C CURRENT (712) */
void func_1511575C(Game142A70Mover *arg0) {
    u8 speed;
    s16 offX;
    s32 enabled;
    s16 offY;
    s16 targetZ;
    s16 targetY;
    s16 offZ;
    s32 startX;
    s32 startY;
    s32 startZ;
    s16 homeX;
    s16 homeY;
    s16 homeZ;
    s16 targetX;
    s16 timer;
    f32 t;
    s32 alpha;
    s32 handle;
    u16 soundId;


    speed = arg0->params >> 16;
    offX = (s8)arg0->params << 6;
    offY = (s8)(arg0->params >> 24) << 6;
    offZ = (s8)(arg0->params >> 8) << 6;
    enabled = 0;
    soundId = arg0->sound;
    handle = (arg0->sound >> 16) & 0xFFFF;
    startX = arg0->x;
    startY = arg0->y;
    startZ = arg0->z;
    if ((arg0->flags & 4) == 4) {
        enabled = 1;
    }
    if (arg0->home == 0) {
        arg0->home = (arg0->x << 16) | (arg0->y & 0xFFFF);
        arg0->state = arg0->z & 0xFFFF;
    }
    homeX = arg0->home >> 16;
    homeY = arg0->home;
    homeZ = arg0->state;
    timer = (s8)(arg0->state >> 16);
    alpha = (arg0->state >> 24) & 0xFF;
    targetX = homeX + offX;
    targetY = homeY + offY;
    targetZ = homeZ + offZ;
    if (timer == 0) {
        if (homeX == arg0->x && homeY == arg0->y && homeZ == arg0->z) {
            if (enabled) {
                timer = 100;
            }
        } else {
            alpha -= (u8)(u32)(255.0f / speed);
            if (alpha <= 0) {
                alpha = 0;
                timer = -100;
                if (handle != 0) {
                    func_100111C8(handle);
                    handle = 0;
                    func_10010F88(0x83, 0x5000, 0, 0, 0, arg0->x, arg0->y, arg0->z, 200, 1000);
                }
            } else if (soundId != 0 && handle == 0) {
                handle = func_10010E78(handle, soundId, 0x7FFF, 0, 0, 0, arg0->x, arg0->y, arg0->z, 200, 1000) & 0xFFFF;
            }
            t = alpha * D_800A2F98;
            arg0->x = homeX + (targetX - homeX) * t;
            arg0->y = homeY + (targetY - homeY) * t;
            arg0->z = homeZ + (targetZ - homeZ) * t;
        }
    }
    if (timer > 0) {
        if (alpha < 0xFF) {
            alpha += (u8)(u32)(255.0f / speed);
            timer = 100;
            if (soundId != 0 && handle == 0) {
                handle = func_10010E78(handle, soundId, 0x7FFF, 0, 0, 0, arg0->x, arg0->y, arg0->z, 200, 1000) & 0xFFFF;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        } else {
            timer--;
            alpha = 0xFF;
            if (handle != 0) {
                func_100111C8(handle);
                handle = 0;
                func_10010F88(0x83, 0x5000, 0, 0, 0, arg0->x, arg0->y, arg0->z, 200, 1000);
            }
        }
        t = alpha * D_800A2F9C;
        arg0->x = homeX + (targetX - homeX) * t;
        arg0->y = homeY + (targetY - homeY) * t;
        arg0->z = homeZ + (targetZ - homeZ) * t;
    }
    if (timer < 0) {
        timer++;
    }
    arg0->state &= 0xFFFF;
    arg0->state = ((timer & 0xFF) << 16) | arg0->state | (alpha << 24);
    arg0->deltaX = arg0->x - startX;
    arg0->deltaY = arg0->y - startY;
    arg0->deltaZ = arg0->z - startZ;
    arg0->sound = (handle << 16) | soundId;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1511575C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_142A70/func_1511575C.s")
f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */
extern f32 D_800A2FA0;
extern f32 D_800A2FA4;

void func_15115E0C(void *arg0, void *arg1) {
    f32 sp1C;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv0;

    sp1C = func_150AD780(*(f32 *)((u8 *)arg0 + 4) * D_800A2FA0);
    temp_fv0 = func_150AD78C(*(f32 *)((u8 *)arg0 + 4) * D_800A2FA4);
    temp_fa0 = *(f32 *)((u8 *)arg1 + 0x14) - (f32) *(s16 *)((u8 *)arg0 + 0x10);
    temp_fa1 = *(f32 *)((u8 *)arg1 + 0x1C) - (f32) *(s16 *)((u8 *)arg0 + 0x14);
    if ((*(u8 *)((u8 *)arg0 + 0x4F) & 4) == 4) {
        *(f32 *)((u8 *)arg0 + 0x7C) = (f32) (*(f32 *)((u8 *)arg0 + 0x7C) + ((temp_fv0 * temp_fa0) + (sp1C * temp_fa1)));
        *(f32 *)((u8 *)arg0 + 0x80) = (f32) (*(f32 *)((u8 *)arg0 + 0x80) - ((temp_fv0 * temp_fa1) + (sp1C * temp_fa0)));
    }
}
void func_15115EDC(void *arg0, void *arg1) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x7C);
    temp_fa1 = *(f32 *)((u8 *)arg0 + 0x80);
    func_15115E0C(arg0, arg1);
    if (*(u16 *)((u8 *)arg1 + 0x84) == 0x4B) {
        temp_fv0 = *(f32 *)((u8 *)arg0 + 0x7C);
        temp_fv1 = *(f32 *)((u8 *)arg0 + 0x80);
        temp_fa0 = (temp_fv0 - temp_fa0) * 4.0f;
        temp_fa1 = (temp_fv1 - temp_fa1) * 4.0f;
        *(f32 *)((u8 *)arg0 + 0x7C) = temp_fv0 + temp_fa0;
        *(f32 *)((u8 *)arg0 + 0x80) = temp_fv1 + temp_fa1;
    }
}
extern s32 D_800BE9E4;

typedef struct PackedClampValue {
    /* 0x00 */ f32 value;
    /* 0x04 */ u8 unk_04[0x38];
    /* 0x3C */ s32 packed;
    /* 0x40 */ u8 unk_40[0x3C];
    /* 0x7C */ f32 unk_7C;
    /* 0x80 */ f32 unk_80;
} PackedClampValue;

void func_15115F68(PackedClampValue *arg0) {
    // RULE-EXCEPTION: layout, one declarator per line changes the bytes
    s8 divisor = arg0->packed, increment = arg0->packed >> 16;
    s8 upper = arg0->packed >> 8, lower = arg0->packed >> 24;

    if (divisor != 0) {
        arg0->value += arg0->unk_7C / (f32)divisor + (f32)increment;
    } else {
        arg0->value += (f32)(increment * D_800BE9E4);
    }
    if (arg0->value > upper) {
        arg0->value = upper;
    } else if (arg0->value < lower) {
        arg0->value = lower;
    }
    arg0->unk_80 = 0.0f;
    arg0->unk_7C = 0.0f;
}
extern u8 D_800BE9C0;

typedef struct TexScrollRecord {
    /* 0x00 */ u8 unk_00[0x16];
    /* 0x16 */ u16 count;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ Vtx_t *vertices[2];
    /* 0x28 */ u8 unk_28[0x14];
    /* 0x3C */ s32 packed;
} TexScrollRecord;

void func_15116058(TexScrollRecord *arg0) {
    s16 scrollS;
    s16 scrollT;
    s32 i;

    scrollS = (((arg0->packed >> 16) & 0xFFFF) << 16) >> 16;
    scrollT = ((arg0->packed & 0xFFFF) << 16) >> 16;
    for (i = 0; i < arg0->count; i++) {
        arg0->vertices[D_800BE9C0][i].tc[0] = arg0->vertices[!D_800BE9C0][i].tc[0] + scrollS;
        arg0->vertices[D_800BE9C0][i].tc[1] = arg0->vertices[!D_800BE9C0][i].tc[1] + scrollT;
    }
}
