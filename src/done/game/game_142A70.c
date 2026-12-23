#include "types.h"
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_142A70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void func_151155C0(PlacedObject *arg0) {
    s32 divisor;
    s32 count;
    s32 target;
    s32 enabled;
    s32 crossed;
    s32 start;
    s32 step;
    s16 next;

    divisor = (u8)(arg0->settings.w >> 16);
    count = (u8)(arg0->settings.w >> 24) + 1;
    target = (s16)arg0->settings.w;
    enabled = 0;
    crossed = 0;
    start = arg0->y;
    if ((arg0->flags & 4) == 4) {
        enabled = 1;
    }
    if (arg0->unk_7C.w == 0) {
        arg0->unk_7C.w = arg0->y;
    }
    step = (target - arg0->unk_7C.w) / divisor;
    if (arg0->unk_80.w == 0) {
        if (arg0->y == arg0->unk_7C.w) {
            if (enabled) {
                arg0->unk_80.w = count;
            }
        } else {
            next = arg0->y - step;
            if (arg0->unk_7C.w < target) {
                if (arg0->unk_7C.w < next) {
                    crossed = 1;
                }
            } else if (next < arg0->unk_7C.w) {
                crossed = 1;
            }
            if (crossed) {
                arg0->y = next;
            } else {
                arg0->y = arg0->unk_7C.w;
                arg0->unk_80.w = -count;
            }
        }
    }
    if (arg0->unk_80.w > 0) {
        next = arg0->y + step;
        if (arg0->unk_7C.w < target) {
            if (next < target) {
                crossed = 1;
            }
        } else if (target < next) {
            crossed = 1;
        }
        if (crossed) {
            arg0->y = next;
            arg0->unk_80.w = count;
        } else {
            arg0->y = target;
            arg0->unk_80.w = arg0->unk_80.w - 1;
        }
    }
    if (arg0->unk_80.w < 0) {
        arg0->unk_80.w = arg0->unk_80.w + 1;
    }
    arg0->velocityY = arg0->y - start;
}
u16 func_10010E78(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_100111C8(u16);

void func_1511575C(PlacedObject *arg0) {
    u8 speed;
    s16 offX;
    s16 offY;
    s16 offZ;
    s32 enabled;
    s16 targetY;
    s16 targetZ;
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

    speed = arg0->settings.w >> 16;
    offX = (s8)arg0->settings.w << 6;
    offY = (s8)(arg0->settings.w >> 24) << 6;
    offZ = (s8)(arg0->settings.w >> 8) << 6;
    enabled = 0;
    soundId = arg0->unk_84.w;
    handle = (arg0->unk_84.w >> 16) & 0xFFFF;
    startX = arg0->x;
    startY = arg0->y;
    startZ = arg0->z;
    if ((arg0->flags & 4) == 4) {
        enabled = 1;
    }
    if (arg0->unk_7C.w == 0) {
        arg0->unk_7C.w = (arg0->x << 16) | (arg0->y & 0xFFFF);
        arg0->unk_80.w = arg0->z & 0xFFFF;
    }
    homeX = arg0->unk_7C.w >> 16;
    homeY = arg0->unk_7C.w;
    homeZ = arg0->unk_80.w;
    timer = (s8)(arg0->unk_80.w >> 16);
    alpha = (arg0->unk_80.w >> 24) & 0xFF;
    targetX = homeX + offX;
    targetY = homeY + offY;
    targetZ = homeZ + offZ;
    if (timer == 0) {
        if (homeX == arg0->x && homeY == arg0->y && homeZ == arg0->z) {
            if (enabled) {
                timer = 100;
            }
        } else {
            alpha -= (u8)(255.0f / speed);
            if (alpha <= 0) {
                alpha = 0;
                timer = -100;
                if (handle != 0) {
                    func_100111C8(handle);
                    handle = 0;
                    func_10010F88(0x83, 0x5000, 0, 0, 0, arg0->x, arg0->y, arg0->z, 200, 1000);
                }
            } else if (soundId && handle == 0) {
                handle = func_10010E78(handle, soundId, 0x7FFF, 0, 0, 0, arg0->x, arg0->y, arg0->z, 200, 1000) & 0xFFFF;
            }
            t = alpha * 0.003921569f;
            arg0->x = homeX + (targetX - homeX) * t;
            arg0->y = homeY + (targetY - homeY) * t;
            arg0->z = homeZ + (targetZ - homeZ) * t;
        }
    }
    if (timer > 0) {
        if (alpha < 0xFF) {
            alpha += (u8)(255.0f / speed);
            timer = 100;
            if (soundId && handle == 0) {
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
        t = alpha * 0.003921569f;
        arg0->x = homeX + (targetX - homeX) * t;
        arg0->y = homeY + (targetY - homeY) * t;
        arg0->z = homeZ + (targetZ - homeZ) * t;
    }
    if (timer < 0) {
        timer++;
    }
    arg0->unk_80.w &= 0xFFFF;
    arg0->unk_80.w |= ((timer & 0xFF) << 16) | ((alpha & 0xFF) << 24);
    arg0->velocityX = arg0->x - startX;
    arg0->velocityY = arg0->y - startY;
    arg0->velocityZ = arg0->z - startZ;
    arg0->unk_84.w = (handle << 16) | soundId;
}
f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */

void func_15115E0C(PlacedObject *arg0, struct127 *arg1) {
    f32 sp1C;
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv0;

    sp1C = func_150AD780(arg0->angleY * 0.017453292f);
    temp_fv0 = func_150AD78C(arg0->angleY * 0.017453292f);
    temp_fa0 = arg1->x_position - (f32)arg0->x;
    temp_fa1 = arg1->z_position - (f32)arg0->z;
    if ((arg0->flags & 4) == 4) {
        arg0->unk_7C.f = (arg0->unk_7C.f + ((temp_fv0 * temp_fa0) + (sp1C * temp_fa1)));
        arg0->unk_80.f = (arg0->unk_80.f - ((temp_fv0 * temp_fa1) + (sp1C * temp_fa0)));
    }
}
void func_15115EDC(PlacedObject *arg0, struct127 *arg1) {
    f32 temp_fa0;
    f32 temp_fa1;
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fa0 = arg0->unk_7C.f;
    temp_fa1 = arg0->unk_80.f;
    func_15115E0C(arg0, arg1);
    if (arg1->animationId.uh == 0x4B) {
        temp_fv0 = arg0->unk_7C.f;
        temp_fv1 = arg0->unk_80.f;
        temp_fa0 = (temp_fv0 - temp_fa0) * 4.0f;
        temp_fa1 = (temp_fv1 - temp_fa1) * 4.0f;
        arg0->unk_7C.f = temp_fv0 + temp_fa0;
        arg0->unk_80.f = temp_fv1 + temp_fa1;
    }
}

void func_15115F68(PlacedObject *arg0) {
    // RULE-EXCEPTION: layout, one declarator per line changes the bytes
    s8 divisor = arg0->settings.w, increment = arg0->settings.w >> 16;
    s8 upper = arg0->settings.w >> 8, lower = arg0->settings.w >> 24;

    if (divisor != 0) {
        arg0->angleX += arg0->unk_7C.f / (f32)divisor + (f32)increment;
    } else {
        arg0->angleX += (f32)(increment * D_800BE9E4);
    }
    if (arg0->angleX > upper) {
        arg0->angleX = upper;
    } else if (arg0->angleX < lower) {
        arg0->angleX = lower;
    }
    arg0->unk_80.f = 0.0f;
    arg0->unk_7C.f = 0.0f;
}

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
