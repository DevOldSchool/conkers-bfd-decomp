#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_803A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

/* Call context: func_1505E650: unique active project prototype */
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);

void func_15052EF0(u8 *arg0) {
    *(s8 *)((u8 *)arg0 + 0x125) = 0x64;
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) ((f32) (s16) (*(u16 *)((u8 *)arg0 + 0x7A) + 0x4000) * 0.005493164f);
    func_1505E650(arg0, 0, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}
extern struct127 D_800CC2D0[26];

void func_15052F58(s32 arg0, s32 arg1) {
    u8 *temp_v0;

    temp_v0 = (u8 *)&D_800CC2D0[arg0];
    temp_v0[0x13C] = 0;
    *(s32 *)(temp_v0 + 0x218) = 0;
    temp_v0[0x232] = arg1;
}
void *func_15033E84(void *);
void func_1506E5FC(void);
s32 func_15083568(s32, s32, f32, s32);
void func_15060F28(u8 *, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);

typedef struct Game803A0Info {
    u8 unk_0[6];
    u8 unk_6;
} Game803A0Info;

s32 func_15052F9C(struct127 *arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    struct127 *actor;
    s32 subtype;
    s32 removeOwner;
    Game803A0Info *info;

    removeOwner = 0;
    subtype = -1;
    if (arg0->id == 0x48) {
        info = func_15033E84(arg0);
        if (info != NULL) {
            subtype = info->unk_6;
        }
    }
    actor = &D_800CC2D0[arg0->unk124];
    if (arg8 != 0 || (actor->y_position < arg0->y_position + arg1 * arg0->y_scale && actor->y_velocity < 0.0f)) {
        arg0->unk13C = arg0->unk124 + 100;
        if (arg9 != 0) {
            D_800D1580 = arg9;
            func_1506E5FC();
        }
        actor->unk1CC = actor->y_position;
        actor->unk76 = arg0->unk7A;
        actor->unk31C->unk30 = 0;
        if (arg0->interaction_state == 0x20) {
            // RULE-EXCEPTION: frame, the reference reserves a home at 0x34 above mode (sw $v1,0x30($sp) at 0x15053118) that no instruction touches; an unused local fills it too, and without one mode moves to 0x34 (score 8)
            f32 scale;
            s32 mode;

            actor->y_velocity = 0.0f;
            mode = 2;
            arg0->y_velocity = 0.0f;
            if (arg0->id == 0x48) {
                if (subtype == 0x7A) {
                    arg0->unk65 = arg0->unk124 + 1;
                    arg0->unk5C = arg2;
                    arg0->unk101 |= arg3;
                    func_1505E650((u8 *)actor, 5, 1.0f, 0.0f, 0.0f, 0.0f, 0);
                    func_15083568((s32)actor, 0x79, 1.0f, 0);
                    removeOwner = 1;
                }
            } else {
                arg0->y_scale = 0.75f;
                actor->y_position = arg0->y_position;
                mode = 1;
                if (D_800BE9F0 == 6) {
                    mode = 0x81;
                }
            }
            actor->unk7A = actor->unk78 = actor->unk76 = arg0->unk7A;
            scale = 0.0054931640625f;
            actor->unk40 = (f32)(s16)(actor->unk7A + 0x4000) * scale;
            actor->unk31C->unk4E = mode;
            actor->unk83 = 0;
            actor->disable_run = 0;
        } else {
            actor->unk65 = D_800C3E78 + 1;
            actor->unk5C = arg2;
            actor->unk101 |= arg3;
            actor->disable_run = 0;
        }
        actor->immune = arg6;
        actor->unk239 = arg7;
        actor->unk31C->unk27 = 0;
        arg0->unk232 = arg5;
        arg0->unk218 = 0;
        if (arg4 != 0) {
            func_1506160C((u8 *)actor, 1, 0, 0, 0);
            actor->unk101 |= 0x40;
        }
    }
    if (removeOwner != 0) {
        func_15060F28((u8 *)arg0, 0);
    }
    // RULE-EXCEPTION: falls off the end, the reference sets no return value before its epilogue at 0x1505326C, but func_150D7928 tests $v0 right after the call (beql at 0x150D7CC0)
}

void func_1505327C(u8 *arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    u8 *source;
    u8 *actor;
    Vec3f position;
    u8 *object;

    actor = (u8 *)&D_800CC2D0[arg0[0x124]];
    if (actor[0x89] != 0 || actor[0x104] != 0) {
        return;
    }
    object = *(u8 **)(actor + 0x31C);
    if (object == NULL || object[0x6B] == 0) {
        actor[0x125] = 0xFF;
        *(f32 *)(actor + 0x20) = arg1;
        *(f32 *)(actor + 0x24) = arg2;
        actor[0x83] = 0xFF;
        actor[0x89] = 0xFF;
        *(u16 *)(actor + 0x76) = *(u16 *)(arg0 + 0x7A);
        arg0[0x232] = arg3;
        *(s32 *)(arg0 + 0x218) = 0;
        func_1505E650(actor, 0x32, 1.3f, 4.0f, 0.0f, 0.0f, 0);
        D_800CC2D0[arg0[0x124]].unk31C->unk30 = 0x46;
        *(f32 *)&D_800CC2D0[arg0[0x124]].unk31C->unk28 = *(f32 *)(arg0 + 0x14);
        *(f32 *)&D_800CC2D0[arg0[0x124]].unk31C->unk2C = *(f32 *)(arg0 + 0x1C);
        if (*(u8 **)(arg0 + 0x1D4) != NULL && arg4 != -1) {
            source = *(u8 **)(arg0 + 0x1D4) + (arg4 << 6);
            func_15043FF0(&position, (struct Game71240TransformSource *)source);
            *(f32 *)&D_800CC2D0[arg0[0x124]].unk31C->unk28 = position.x;
            *(f32 *)&D_800CC2D0[arg0[0x124]].unk31C->unk2C = position.z;
        }
        D_800CC2D0[arg0[0x124]].unk31C->unk27 = 1;
    }
}
