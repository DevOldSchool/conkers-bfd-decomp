#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_7FA40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void func_1502178C(void *, s32, s32);
s32 func_150229E4(void *);
void func_1504BB88(struct127 *);
s32 func_150535F4(u8 *);
void func_15056B08(u8 *);
void func_150585F0(u8 *, f32);
void func_15059140(struct127 *);
void func_150AFC68(s32, s32, s32, s32, u8, s32);
void func_15053750(struct127 *);
void func_15054F74(u8 *);
void func_150562FC(u8 *);
void func_150597FC();

void func_15052590(struct127 *arg0) {
    s32 flags;

    flags = arg0->unk25C;
    if (flags & 0x80) {
        arg0->unk25C = flags & ~0x80;
        func_150AFC68(D_800C3E78, 3, 0x3FC, 6, 0xFF, 0);
        func_150AFC68(D_800C3E78, 2, 0x3FC, 6, 0xFF, 0);
    }
    if ((D_800C35EA[0] != 1) || ((D_800C3654[0] != 0) && (func_150229E4(arg0) == 0))) {
        func_15053750(arg0);
        func_1504BB88(arg0);
        arg0->unk80 = 0xA;
        if (arg0->stunned == 0) {
            func_15056B08((u8 *)arg0);
        } else if (arg0->carrierActor == 0) {
            func_150585F0((u8 *)arg0, 0.05f);
        }
        arg0->yaw = (f32)(s16)(arg0->facingAngle + 0x4000) * 0.0054931640625f;
        func_15059140(arg0);
        if ((arg0->heightAboveGround == 0.0f) && ((arg0->groundMaterial & 0x1F) == 0xE)) {
            arg0->health = 0;
        }
        func_150597FC((u8 *)arg0);
        if (arg0->carrierActor != 0) {
            func_150562FC((u8 *)arg0);
        } else {
            arg0->roll += (0.0f - arg0->roll) * 0.2f;
        }
        func_15054F74((u8 *)arg0);
        if (func_150535F4((u8 *)arg0) == 0) {
            func_1502178C(arg0, 0, -1);
        }
    }
}
