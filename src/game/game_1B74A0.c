#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1B74A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void *func_10022EC0(void *, const void *, u32);
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);

s32 func_15189FF0(void *arg0, void *arg1, void *arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6) {
    s32 result;

    *(u8 *)((u8 *)arg1 + 0x58) = 0xB;
    result = func_151407D0(arg1, 0x80, arg0, arg3, arg4, arg5, arg6, -1, 0xFF, 1);
    if (result != 0) {
        u8 *inner = (u8 *)result + 0x170;

        func_10022EC0(inner, arg2, 0x20);
    } else {
        return 0;
    }
    return result;
}
typedef s32 (*Game18A094Callback)(void *, u8 *);
extern Game18A094Callback D_8008D5A0[];
void *func_15083E90(u8);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);

typedef struct Game18A094Target {
    /* 0x000 */ s32 unk_000;
    /* 0x004 */ u8 unk_004[0x37];
    /* 0x03B */ u8 id;
    /* 0x03C */ u8 unk_03C[0x198];
    /* 0x1D4 */ u8 *frames;
} Game18A094Target;

typedef struct Game18A094Inner {
    /* 0x00 */ f32 posA[3];
    /* 0x0C */ f32 posB[3];
    /* 0x18 */ Game18A094Target *target;
    /* 0x1C */ u8 frameIndex;
    /* 0x1D */ u8 id;
    /* 0x1E */ s8 callback;
    /* 0x1F */ u8 unk_1F;
} Game18A094Inner;

typedef struct Game18A094Actor {
    /* 0x000 */ u8 unk_000[0x34];
    /* 0x034 */ f32 posA[3];
    /* 0x040 */ f32 posB[3];
    /* 0x04C */ u8 unk_04C[0xC];
    /* 0x058 */ s32 flags;
    /* 0x05C */ u8 unk_05C[0x114];
    /* 0x170 */ Game18A094Inner inner;
} Game18A094Actor;

s32 func_1518A094(Game18A094Actor *arg0) {
    Game18A094Inner *inner = &arg0->inner;

    if (inner->target == NULL) {
        if ((inner->target = func_15083E90(inner->id)) == NULL) {
            return 0;
        }
    }
    if (inner->target->unk_000 != 0 && inner->target->id == inner->id) {
        if (inner->callback != -1) {
            u8 value;

            if (D_8008D5A0[inner->callback](arg0, &value) != 0) {
                if (value == 0) {
                    return 1;
                }
            } else {
                return 0;
            }
        }
        if (inner->target->frames != NULL) {
            u8 *frame = inner->target->frames + (inner->frameIndex << 6);

            func_150A7960(frame, inner->posA[0], inner->posA[1], inner->posA[2],
                          &arg0->posA[0], &arg0->posA[1], &arg0->posA[2]);
            func_150A7960(frame, inner->posB[0], inner->posB[1], inner->posB[2],
                          &arg0->posB[0], &arg0->posB[1], &arg0->posB[2]);
            arg0->flags |= 2;
            arg0->flags &= ~4;
        } else {
            arg0->flags &= ~2;
        }
    } else {
        return 0;
    }
    return 1;
}
extern f32 D_800A73C0;
extern f32 D_800A73C4;
extern f32 D_800A73C8;

s32 func_1518A214(void *arg0, s8 *arg1) {
    s32 mode;
    u8 *scale = (u8 *)arg0 + 0x110;
    f32 value;

    mode = *(u8 *)(*(u8 **)((u8 *)arg0 + 0x188) + 0x68) - 0xF;
    switch (mode) {
    default:
        value = D_800A73C0;
        *(f32 *)(scale + 0x18) = value;
        *(f32 *)(scale + 0x1C) = value;
        *(u8 *)((u8 *)arg0 + 0x2A) = 0;
        *(u8 *)((u8 *)arg0 + 0x29) = 0;
        *(u8 *)((u8 *)arg0 + 0x28) = 0xFF;
        *(u8 *)arg1 = 1;
        break;
    case 0:
        *(s32 *)((u8 *)arg0 + 0x58) &= ~2;
        *(u8 *)arg1 = 0;
        break;
    case 1:
        value = D_800A73C4;
        *(f32 *)(scale + 0x18) = value;
        *(f32 *)(scale + 0x1C) = value;
        *(u8 *)((u8 *)arg0 + 0x28) = 0x80;
        *(u8 *)((u8 *)arg0 + 0x29) = 0;
        *(u8 *)((u8 *)arg0 + 0x2A) = 0;
        *(u8 *)arg1 = 1;
        break;
    case 2:
        value = D_800A73C8;
        *(f32 *)(scale + 0x18) = value;
        *(f32 *)(scale + 0x1C) = value;
        *(u8 *)((u8 *)arg0 + 0x28) = 0xFF;
        *(u8 *)((u8 *)arg0 + 0x29) = 0;
        *(u8 *)((u8 *)arg0 + 0x2A) = 0;
        *(u8 *)arg1 = 1;
        break;
    }
    return 1;
}
s32 func_1518A2E8(void *arg0, s8 *arg1) {
    s32 var_v0;
    u8 temp_t0;

    temp_t0 = 1;
    var_v0 = 1;
    if (*(u8 *)(*(u8 **)((u8 *)arg0 + 0x188) + 0x6A) != 0) {
        *(s32 *)((u8 *)arg0 + 0x58) = *(s32 *)((u8 *)arg0 + 0x58) & ~2;
        *arg1 = 0;
    } else {
        *arg1 = temp_t0;
    }
    return var_v0;
}
s32 func_1518A324(void *arg0, s8 *arg1) {
    s32 var_v0;
    s32 temp_t0;

    var_v0 = 1;
    temp_t0 = 1;
    if (*(u8 *)(*(u8 **)((u8 *)arg0 + 0x188) + 0x6F) == 0) {
        *(s32 *)((u8 *)arg0 + 0x58) = *(s32 *)((u8 *)arg0 + 0x58) & ~2;
        *arg1 = 0;
    } else {
        *arg1 = temp_t0;
    }
    return var_v0;
}
void func_1518A360(u8 *arg0, u8 *arg1, u8 arg2) {
    s32 temp_v1;
    u8 *temp_v0;

    temp_v0 = (void *)(arg0 + 0x170);
    if (arg2 == 0x2D) {
        temp_v1 = *(s32 *)((u8 *)arg1 + 0);
        if (temp_v1 == *(s32 *)((u8 *)temp_v0 + 0x18)) {
            *(s32 *)((u8 *)temp_v0 + 0x18) = (s32) *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)((u8 *)temp_v0 + 0x1D) = (u8) *(u8 *)((u8 *)arg1 + 9);
            return;
        }
        if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)((u8 *)temp_v0 + 0x18)) {
            *(s32 *)((u8 *)temp_v0 + 0x18) = temp_v1;
            *(u8 *)((u8 *)temp_v0 + 0x1D) = (u8) *(u8 *)((u8 *)arg1 + 8);
        }
    }
}

/*
 * This unit's complete .data section, 0x8008D5A0-0x8008D5B0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game18A094Callback D_8008D5A0[] = {
    (Game18A094Callback)func_1518A214,
    (Game18A094Callback)func_1518A2E8,
    (Game18A094Callback)func_1518A324,
    (Game18A094Callback)func_151C9B64,
};
