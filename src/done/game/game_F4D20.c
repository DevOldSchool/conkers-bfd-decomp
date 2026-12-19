#include "types.h"
#include "game_functions.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_F4D20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct GameF4D20GlobalState {
    u8 pad0[0xA];
    u8 field_A;
} GameF4D20GlobalState;

typedef struct GameF4D20Flags {
    u8 pad0[0x73];
    u8 field_73;
} GameF4D20Flags;

void func_1511650C(void *, s32, s32, f32);
extern GameF4D20GlobalState *D_800D2E4C;
extern void *D_800DBEF4;

void func_150C7870(void *arg0) {
    if (!(D_800D2E4C->field_A & 8)) {
        if (!(((GameF4D20Flags *)D_800DBEF4)->field_73 & 4)) {
            func_1511650C(arg0, 1, 0x353, 1000.0f);
            return;
        }
        func_1511650C(arg0, 1, 0x43, 400.0f);
    }
}
extern void * D_800DBEF4;

void func_150C78E0(void *arg0) {
    u8 *state;

    if (!(*(u8 *)((u8 *)arg0 + 0x73) & 4)) {
        state = D_800DBEF4;
        state += 0x1E0;
        *(s32 *)((u8 *)arg0 + 0x3C) = (s32) (-(*(s32 *)(state + 0x3C) & 0xFFFF0000) & 0xFFFF0000);
        func_151150BC(arg0);
    }
}
extern void *D_800DBEF4;

void func_150C7930(void *arg0) {
    u8 *temp_v0;

    temp_v0 = D_800DBEF4;
    temp_v0 += 0x1E0;
    *(s32 *)((u8 *)arg0 + 0x3C) = *(s32 *)(temp_v0 + 0x3C) & 0xFFFF0000;
    func_151150BC(arg0);
}
typedef struct {
    u8 pad_0[0x73];
    u8 field_73;
    u8 pad_74[8];
    void *field_7C;
} GameF4D20State;

extern void *D_800DBEF4;
void func_15116110(void *);

void func_150C7968(GameF4D20State *arg0) {
    u8 *var_v0;
    void *temp_v1;
    s32 value;

    func_15116110(arg0);
    if (!(arg0->field_73 & 4)) {
        var_v0 = D_800DBEF4;
        var_v0 += 0x1E0;
        temp_v1 = arg0->field_7C;
        value = *(s16 *)(var_v0 + 0x3C) >> 4;
        if (temp_v1 != 0) {
            *(s8 *)((u8 *)temp_v1 + 0x13) = value;
        }
    }
}
void func_1000D96C(s32, s32, s32);
void func_1000DE1C(s32, s32);
void func_15179FE0(u8, s16, s16, s16, s8, u16, u16, u8, u8, u8, s32);
/* This unit's complete .data section, 0x800887F0-0x800887F8 plus end-of-object
 * padding to 0x80088800.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Unreferenced by native code: one zero word before the state flag. */
u32 D_800887F0[1] = { 0 };
s32 D_800887F4 = 0;
extern f32 D_800A04D0, D_800A04D4;

void func_150C79BC(s32 arg0) {
    s32 x;
    s32 z;
    s32 dy;
    s32 distance;
    s32 yaw;
    u8 angle;

    x = (s32)D_800DBFF0[arg0].unk2F8 + 0x972;
    dy = (s32)D_800DBFF0[arg0].unk2FC - 0x9C4;
    z = (s32)D_800DBFF0[arg0].unk300 - 0x6EF;
    if (dy >= -0xC7 && x * x + z * z < 0x15F900) {
        if (D_800887F4 == 0) {
            func_1000D96C(0x5F, 0xF, 6);
            func_1000DE1C(0x10, 4);
            D_800887F4 = 1;
        }
    } else if (D_800887F4 != 0) {
        func_1000D96C(0xF, 0x5F, 4);
        func_1000D96C(0x10, 0, 3);
        D_800887F4 = 0;
    }
    // RULE-EXCEPTION: reuse, dy holds the height above 0x62F after 0x150C7A78 (addiu $v1,$a1,-0x62F shares dy's $v1); a separate local scores 53 (45 block-scoped)
    dy = (s32)D_800DBFF0[arg0].unk2FC - 0x62F;
    if (dy < 0 && x * x + z * z < 0xC5C10 && (func_150ADA20() & 0xFFFF) < 0x2000) {
        distance = func_150ADA20() % 900U;
        angle = func_150ADA20();
        // RULE-EXCEPTION: reuse, x and z hold the spawn position after 0x150C7BB4/0x150C7BD8 (mfc1 $s0,$ft2 / mfc1 $s1,$ft0 overwrite the offset registers); separate spawn locals score 5179
        x = func_150489B0(angle) * (f32)distance + D_800A04D0;
        z = func_15048A40(angle) * (f32)distance + D_800A04D4;
        yaw = (func_150ADA20() & 0xFFFF) * 2 * (1.0f / 65536.0f);
        func_15179FE0(yaw, x, 0x62F, z, 7, 0x4B0, 0x25, 0xA, 0x1E, 3, 8);
    }
}

typedef struct GameF4D20Entry7C90 {
    union {
        s8 marker;
        s32 bits;
    } head;
    u8 unk_4[4];
} GameF4D20Entry7C90;

typedef struct GameF4D20State7C90 {
    u8 pad0[0x1C];
    GameF4D20Entry7C90 *entries;
    u8 pad20[0x1C];
    s32 flags;
    u8 pad40[0x3C];
    s32 index;
} GameF4D20State7C90;

typedef struct GameF4D20Object7C90 {
    u8 pad0[0x12];
    s16 angle;
} GameF4D20Object7C90;

void func_150C7C90(GameF4D20State7C90 *arg0) {
    s32 angle;
    GameF4D20Entry7C90 *entry;
    s32 index;
    s32 current;

    current = arg0->index;
    if (current == 0) {
        // RULE-EXCEPTION: pointer local reused for array base then selected element, 150C7CA8 lw a1,0x1C(a2) scan base and 150C7CEC addu a1,t0,t1 element share one variable
        entry = arg0->entries;
        index = 0;
        while ((entry + index)->head.marker != -14) {
            index++;
        }
        arg0->index = index;
        current = index;
    }
    entry = &arg0->entries[current];
    angle = -0x29D - ((GameF4D20Object7C90 *)func_151149AC(arg0->flags & 0xFF))->angle;
    if (arg0->flags & 0x8000) {
        angle = 0x344 - angle;
    }
    while (angle < 0) {
        angle += 0x400;
    }
    while (angle >= 0x400) {
        angle -= 0x400;
    }
    entry->head.bits &= ~0xFFF;
    entry->head.bits |= angle;
}
/* Call context: func_15083E90: unique active project prototype */
void * func_15083E90(u8);

void func_150C7D7C(void *arg0) {
    void *temp_v0;

    temp_v0 = func_15083E90(0xCU);
    *(s16 *)((u8 *)arg0 + 0x10) = (s16) (s32) (*(f32 *)((u8 *)temp_v0 + 0x14) - 30.0f);
    *(s16 *)((u8 *)arg0 + 0x12) = (s16) (s32) (*(f32 *)((u8 *)temp_v0 + 0x18) + 50.0f);
    *(s16 *)((u8 *)arg0 + 0x14) = (s16) (s32) (*(f32 *)((u8 *)temp_v0 + 0x1C) + 30.0f);
}
