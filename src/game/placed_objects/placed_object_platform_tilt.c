#include "types.h"
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_platform_tilt.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_code_selected_callback_groups.md
 */

void placed_object_step_vertical_platform(PlacedObject *object) {
    s32 divisor;
    s32 count;
    s32 target;
    s32 enabled;
    s32 crossed;
    s32 start;
    s32 step;
    s16 next;

    divisor = (u8)(object->settings.w >> 16);
    count = (u8)(object->settings.w >> 24) + 1;
    target = (s16)object->settings.w;
    enabled = 0;
    crossed = 0;
    start = object->y;
    if ((object->flags & 4) == 4) {
        enabled = 1;
    }
    if (object->unk_7C.w == 0) {
        object->unk_7C.w = object->y;
    }
    step = (target - object->unk_7C.w) / divisor;
    if (object->unk_80.w == 0) {
        if (object->y == object->unk_7C.w) {
            if (enabled) {
                object->unk_80.w = count;
            }
        } else {
            next = object->y - step;
            if (object->unk_7C.w < target) {
                if (object->unk_7C.w < next) {
                    crossed = 1;
                }
            } else if (next < object->unk_7C.w) {
                crossed = 1;
            }
            if (crossed) {
                object->y = next;
            } else {
                object->y = object->unk_7C.w;
                object->unk_80.w = -count;
            }
        }
    }
    if (object->unk_80.w > 0) {
        next = object->y + step;
        if (object->unk_7C.w < target) {
            if (next < target) {
                crossed = 1;
            }
        } else if (target < next) {
            crossed = 1;
        }
        if (crossed) {
            object->y = next;
            object->unk_80.w = count;
        } else {
            object->y = target;
            object->unk_80.w = object->unk_80.w - 1;
        }
    }
    if (object->unk_80.w < 0) {
        object->unk_80.w = object->unk_80.w + 1;
    }
    object->velocityY = object->y - start;
}
u16 sound_start_at_position(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void sound_stop(u16);

void placed_object_move_with_progress_byte(PlacedObject *object) {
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
    s32 progress;
    s32 handle;
    u16 soundId;

    speed = object->settings.w >> 16;
    offX = (s8)object->settings.w << 6;
    offY = (s8)(object->settings.w >> 24) << 6;
    offZ = (s8)(object->settings.w >> 8) << 6;
    enabled = 0;
    soundId = object->unk_84.w;
    handle = (object->unk_84.w >> 16) & 0xFFFF;
    startX = object->x;
    startY = object->y;
    startZ = object->z;
    if ((object->flags & 4) == 4) {
        enabled = 1;
    }
    if (object->unk_7C.w == 0) {
        object->unk_7C.w = (object->x << 16) | (object->y & 0xFFFF);
        object->unk_80.w = object->z & 0xFFFF;
    }
    homeX = object->unk_7C.w >> 16;
    homeY = object->unk_7C.w;
    homeZ = object->unk_80.w;
    timer = (s8)(object->unk_80.w >> 16);
    progress = (object->unk_80.w >> 24) & 0xFF;
    targetX = homeX + offX;
    targetY = homeY + offY;
    targetZ = homeZ + offZ;
    if (timer == 0) {
        if (homeX == object->x && homeY == object->y && homeZ == object->z) {
            if (enabled) {
                timer = 100;
            }
        } else {
            progress -= (u8)(255.0f / speed);
            if (progress <= 0) {
                progress = 0;
                timer = -100;
                if (handle != 0) {
                    sound_stop(handle);
                    handle = 0;
                    sound_play(0x83, 0x5000, 0, 0, 0, object->x, object->y, object->z, 200, 1000);
                }
            } else if (soundId && handle == 0) {
                handle = sound_start_at_position(handle, soundId, 0x7FFF, 0, 0, 0, object->x, object->y, object->z,
                                                200, 1000) & 0xFFFF;
            }
            t = progress * 0.003921569f;
            object->x = homeX + (targetX - homeX) * t;
            object->y = homeY + (targetY - homeY) * t;
            object->z = homeZ + (targetZ - homeZ) * t;
        }
    }
    if (timer > 0) {
        if (progress < 0xFF) {
            progress += (u8)(255.0f / speed);
            timer = 100;
            if (soundId && handle == 0) {
                handle = sound_start_at_position(handle, soundId, 0x7FFF, 0, 0, 0, object->x, object->y, object->z,
                                                200, 1000) & 0xFFFF;
            }
            if (progress >= 0x100) {
                progress = 0xFF;
            }
        } else {
            timer--;
            progress = 0xFF;
            if (handle != 0) {
                sound_stop(handle);
                handle = 0;
                sound_play(0x83, 0x5000, 0, 0, 0, object->x, object->y, object->z, 200, 1000);
            }
        }
        t = progress * 0.003921569f;
        object->x = homeX + (targetX - homeX) * t;
        object->y = homeY + (targetY - homeY) * t;
        object->z = homeZ + (targetZ - homeZ) * t;
    }
    if (timer < 0) {
        timer++;
    }
    object->unk_80.w &= 0xFFFF;
    object->unk_80.w |= ((timer & 0xFF) << 16) | ((progress & 0xFF) << 24);
    object->velocityX = object->x - startX;
    object->velocityY = object->y - startY;
    object->velocityZ = object->z - startZ;
    object->unk_84.w = (handle << 16) | soundId;
}
f32 math_cos(f32);                             /* extern */
f32 math_sin(f32);                             /* extern */

void placed_object_add_contact_offset(PlacedObject *object, Actor *actor) {
    f32 cosine;
    f32 dx;
    f32 dz;
    f32 sine;

    cosine = math_cos(object->angleY * 0.017453292f);
    sine = math_sin(object->angleY * 0.017453292f);
    dx = actor->x_position - (f32)object->x;
    dz = actor->z_position - (f32)object->z;
    if ((object->flags & 4) == 4) {
        object->unk_7C.f = (object->unk_7C.f + ((sine * dx) + (cosine * dz)));
        object->unk_80.f = (object->unk_80.f - ((sine * dz) + (cosine * dx)));
    }
}
void placed_object_contact_tilt(PlacedObject *object, Actor *actor) {
    f32 adjustmentX;
    f32 secondAdjustment;
    f32 totalX;
    f32 secondTotal;

    adjustmentX = object->unk_7C.f;
    secondAdjustment = object->unk_80.f;
    placed_object_add_contact_offset(object, actor);
    if (actor->animationId.uh == 0x4B) {
        totalX = object->unk_7C.f;
        secondTotal = object->unk_80.f;
        adjustmentX = (totalX - adjustmentX) * 4.0f;
        secondAdjustment = (secondTotal - secondAdjustment) * 4.0f;
        object->unk_7C.f = totalX + adjustmentX;
        object->unk_80.f = secondTotal + secondAdjustment;
    }
}

void placed_object_tilt_x_from_contact(PlacedObject *object) {
    // RULE-EXCEPTION: layout, one declarator per line changes the bytes
    s8 divisor = object->settings.w, increment = object->settings.w >> 16;
    s8 upper = object->settings.w >> 8, lower = object->settings.w >> 24;

    if (divisor != 0) {
        object->angleX += object->unk_7C.f / (f32)divisor + (f32)increment;
    } else {
        object->angleX += (f32)(increment * gFrameTicks);
    }
    if (object->angleX > upper) {
        object->angleX = upper;
    } else if (object->angleX < lower) {
        object->angleX = lower;
    }
    object->unk_80.f = 0.0f;
    object->unk_7C.f = 0.0f;
}

typedef struct TexScrollRecord {
    /* 0x00 */ u8 unk_00[0x16];
    /* 0x16 */ u16 count;
    /* 0x18 */ u8 unk_18[0x8];
    /* 0x20 */ Vtx_t *vertices[2];
    /* 0x28 */ u8 unk_28[0x14];
    /* 0x3C */ s32 packed;
} TexScrollRecord;

void texture_scroll_update_vertices(TexScrollRecord *scroll) {
    s16 scrollS;
    s16 scrollT;
    s32 i;

    scrollS = (((scroll->packed >> 16) & 0xFFFF) << 16) >> 16;
    scrollT = ((scroll->packed & 0xFFFF) << 16) >> 16;
    for (i = 0; i < scroll->count; i++) {
        scroll->vertices[gFrameBufferIndex][i].tc[0] = scroll->vertices[!gFrameBufferIndex][i].tc[0] + scrollS;
        scroll->vertices[gFrameBufferIndex][i].tc[1] = scroll->vertices[!gFrameBufferIndex][i].tc[1] + scrollT;
    }
}
