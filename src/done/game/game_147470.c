#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_147470.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

f32 func_15047C00(f32);
f32 func_15047D60(f32);
s32 func_15060BA4(void *, s32);
s32 func_10010344(s32, void *, u32, s16, s32);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
void func_1508EE0C(u16, s32);
void func_151D69B4(void *, void *);
extern PlacedObject *D_800DBEF4;

/* unk_7C is the bobbing phase, unk_80 the base height, unk_84 the respawn timer. */
void func_15119FC0(PlacedObject *arg0) {
    s32 i;
    f32 actorY;
    s16 height;
    s16 width;
    s16 depth;
    f32 distance;

    if (arg0->unk_84.w < 0x20) {
        if (arg0->unk_80.w == 0) {
            arg0->unk_80.w = arg0->y;
        }
        arg0->angleX = func_15047D60(arg0->unk_7C.f) * 15.0f;
        arg0->angleY = arg0->unk_7C.f * 19.098593f;
        arg0->angleZ = func_15047C00(arg0->unk_7C.f) * 15.0f;
        arg0->unk_7C.f += 0.08726647f * D_800BE9A4;
        if (18.849556f <= arg0->unk_7C.f) {
            arg0->unk_7C.f -= 18.849556f;
        }
        arg0->y = (s32)(func_15047C00(arg0->unk_7C.f + arg0->unk_7C.f) * 10.0f) + arg0->unk_80.w + 10;
        if (arg0->unk_84.w == 0) {
            for (i = 0; i < D_8008FD8C; i++) {
                if (D_800CC2D0[i].interaction_state == 0 || D_800CC2D0[i].unk127 == 0xFF || arg0->settings.w < 0) {
                    continue;
                }
                distance = ((f32)arg0->x - D_800CC2D0[i].x_position) * ((f32)arg0->x - D_800CC2D0[i].x_position) +
                           ((f32)arg0->z - D_800CC2D0[i].z_position) * ((f32)arg0->z - D_800CC2D0[i].z_position);
                if (distance < 6400.0f) {
                    func_1507C3E0(&D_800CC2D0[i], &height, &width, &depth);
                    arg0->flags = 0x31;
                    actorY = D_800CC2D0[i].y_position;
                    if (actorY < (f32)arg0->y + 80.0f && (f32)arg0->y - 80.0f < actorY + (f32)height &&
                        D_800CC2D0[i].health > 0) {
                        if (func_15060BA4(&D_800CC2D0[i], 1) != 0) {
                            if (arg0->settings.w != 0) {
                                arg0->unk_84.w = ((arg0->settings.w >> 16) & 0xFFFF) * 60;
                                arg0->flags70 |= 4;
                            } else {
                                arg0->disabled = 1;
                                func_1508EE0C(2, (arg0 - D_800DBEF4) & 0xFFFF);
                            }
                            arg0->flags = 0x20;
                            func_10010344(0x1CF, &D_800CC2D0[i], 0x7D00, 0xC8, 0x9C4);
                            func_151D69B4(arg0, &D_800CC2D0[i]);
                        } else {
                            distance *= 0.0001171875f;
                            arg0->flags = 0x31;
                            arg0->alpha = (0.25f + distance) * 255.0f;
                        }
                        break;
                    }
                } else {
                    arg0->alpha = 0xFF;
                    arg0->flags = 0x21;
                }
            }
        } else {
            arg0->flags = 0x31;
            arg0->alpha = (0x20 - arg0->unk_84.w) << 3;
        }
    }
    if (arg0->unk_84.w > 0) {
        arg0->unk_84.w -= D_800BE9E4;
        if (arg0->unk_84.w <= 0) {
            arg0->unk_84.w = 0;
            arg0->alpha = 0xFF;
            arg0->flags = 0x21;
        }
    }
}
