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

s32 func_15053430(struct127 *owner) {
    u8 flags;
    u8 index;

    index = owner->id;
    if (index == 0xFF) {
        func_15060F28((u8 *)owner, 1);
        return 1;
    }
    flags = gModelDescriptors[index]->flags;
    if (owner->unk10E != 0 && owner->unk10E < 0xF0) {
        func_1505D2B8(owner, 9);
    } else {
        s32 result = 0;

        if (owner->unk10E < 0xF0 && (flags & 0x20)) {
            func_151669A0(owner->x_position, owner->y_position + 50.0f, owner->z_position, 0.5f, 0xFF, 0);
        }
        if (flags & 4) {
            result = func_1507D754((u8 *)owner);
        }
        if (flags & 2) {
            owner->interaction_state = 0x2A;
        } else if (flags & 0x80) {
            func_15055B0C((u8 *)owner, 0x4B0);
        } else if (flags & 1) {
            func_15053694(owner);
        } else if (flags & 0x40) {
            D_800D2110[owner->spawnIndex] = 0x4E2;
            func_15060F28((u8 *)owner, 1);
        } else if (result == 1) {
            func_150536D0((u8 *)owner);
        } else if (result == 0) {
            func_15060F28((u8 *)owner, 1);
        }
        return 1;
    }
    return 0;
}

/* Call context: func_15060F28: unique active project prototype */
void func_15060F28(u8 *, s32);
s32 func_15053430(struct127 *);

s32 func_150535F4(struct127 *owner) {
    u8 flags;
    u8 temp_v1;

    if (owner->health == 0) {
        temp_v1 = owner->id;
        if (temp_v1 == 0xFF) {
            func_15060F28((u8 *)owner, 1);
            return 1;
        }
        flags = gModelDescriptors[temp_v1]->flags;
        if ((flags & 0x10) ||
            ((flags & 8) && (owner->heightAboveGround == 0.0f)) ||
            (owner->unk10F == 0)) {
            return func_15053430(owner);
        }
    }
    return 0;
}
/* Call context: func_1506160C: unique active project prototype */
void func_1506160C(struct127 *, u8, u8, u8, u8);

void func_15053694(struct127 *arg0) {
    arg0->interaction_state = 8;
    arg0->collisionRadius = 0;
    arg0->collisionHalfHeight = 0;
    func_1506160C(arg0, 6, 0, 0, 0U);
}
