#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_808E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

void func_1505D2B8(void *, u8);
s32 func_1507D754(u8 *);
void func_15055B0C(u8 *, s32);
void func_15053694(struct127 *);
void func_150536D0(u8 *);
void func_15060F28(u8 *, s32);

s32 func_15053430(struct127 *arg0) {
    u8 flags;
    u8 index;

    index = arg0->id;
    if (index == 0xFF) {
        func_15060F28((u8 *)arg0, 1);
        return 1;
    }
    flags = D_800D1C90[index]->flags;
    if (arg0->unk10E != 0 && arg0->unk10E < 0xF0) {
        func_1505D2B8(arg0, 9);
    } else {
        s32 result = 0;

        if (arg0->unk10E < 0xF0 && (flags & 0x20)) {
            func_151669A0(arg0->x_position, arg0->y_position + 50.0f, arg0->z_position, 0.5f, 0xFF, 0);
        }
        if (flags & 4) {
            result = func_1507D754((u8 *)arg0);
        }
        if (flags & 2) {
            arg0->interaction_state = 0x2A;
        } else if (flags & 0x80) {
            func_15055B0C((u8 *)arg0, 0x4B0);
        } else if (flags & 1) {
            func_15053694(arg0);
        } else if (flags & 0x40) {
            D_800D2110[arg0->spawnIndex] = 0x4E2;
            func_15060F28((u8 *)arg0, 1);
        } else if (result == 1) {
            func_150536D0((u8 *)arg0);
        } else if (result == 0) {
            func_15060F28((u8 *)arg0, 1);
        }
        return 1;
    }
    return 0;
}

/* Call context: func_15060F28: unique active project prototype */
void func_15060F28(u8 *, s32);
s32 func_15053430(struct127 *);

s32 func_150535F4(u8 *arg0) {
    u8 temp_v0;
    u8 temp_v1;

    if (*(u8 *)(arg0 + 0x1CA) == 0) {
        temp_v1 = *(u8 *)(arg0 + 4);
        if (temp_v1 == 0xFF) {
            func_15060F28(arg0, 1);
            return 1;
        }
        temp_v0 = D_800D1C90[temp_v1]->flags;
        if ((temp_v0 & 0x10) ||
            ((temp_v0 & 8) && (*(f32 *)(arg0 + 0x28) == 0.0f)) ||
            (*(u8 *)(arg0 + 0x10F) == 0)) {
            return func_15053430((struct127 *)arg0);
        }
    }
    return 0;
}
/* Call context: func_1506160C: unique active project prototype */
void func_1506160C(u8 *, u8, u8, u8, u8);

void func_15053694(struct127 *arg0) {
    arg0->interaction_state = 8;
    arg0->collisionRadius = 0;
    arg0->collisionHalfHeight = 0;
    func_1506160C((u8 *)arg0, 6, 0, 0, 0U);
}
