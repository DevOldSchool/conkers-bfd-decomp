#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_204310.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

f32 func_15144AA8(s32);
void func_150A8050(void *, f32, f32, f32);
extern f32 D_800AB278;
extern u8 D_800BE9C0;

s32 func_151D6E60(u8 *arg0) {
    f32 scale;

    func_150A8050(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x7C,
                   0.0f, func_15144AA8(0) + 25.0f, 0.0f);
    scale = D_800AB278;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0xAC) =
        *(f32 *)(*(u8 **)(arg0 + 0x4C) + 0x14);
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0xB0) =
        *(f32 *)(*(u8 **)(arg0 + 0x4C) + 0x18) + 120.0f;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0xB4) =
        *(f32 *)(*(u8 **)(arg0 + 0x4C) + 0x1C);
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x7C) *= scale;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x80) *= scale;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x84) *= scale;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x8C) *= scale;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x90) *= scale;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x94) *= scale;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0x9C) *= scale;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0xA0) *= scale;
    *(f32 *)(((u8 (*)[0x40])arg0)[D_800BE9C0] + 0xA4) *= scale;
    return 1;
}
void func_15042D78(u8);
void func_150432CC(s32, s32);
extern u8 D_800AB254[];

typedef struct Game204310Object {
    s32 unk_00;
    u8 unk_04[0x37];
    u8 unk_3B;
} Game204310Object;

typedef struct Game204310Entry {
    Game204310Object *object;
    u8 unk_04;
    u8 unk_05[3];
    s32 unk_08;
    s16 unk_0C;
    s16 unk_0E;
} Game204310Entry;

typedef struct Game204310Actor {
    u8 unk_00[0xE];
    s16 unk_0E;
    u8 unk_10[0x38];
    Game204310Entry *unk_48;
} Game204310Actor;

// RULE-EXCEPTION: falling off the end, the reference leaves $v0 unset after jal func_15042E3C (0x151D70B4); return 1 inserts li $v0,1 (scores 200)
s32 func_151D7000(Game204310Actor *arg0) {
    s32 amount;
    Game204310Entry *entry;
    Game204310Object *object;
    s16 value;

    entry = arg0->unk_48;
    object = entry->object;
    if (object->unk_00 == 0 || object->unk_3B != entry->unk_04) {
        return 0;
    }
    if (arg0->unk_0E < entry->unk_0C) {
        value = arg0->unk_0E * entry->unk_0E;
        if (value < 0) {
            value = 0;
        }
    } else {
        value = 0xFF;
    }
    func_150432CC((s32)object, 0x109);
    func_1504332C(0x32, 0x7D, 0x1C, value);
    func_15042D78(0x81);
    // RULE-EXCEPTION: once-used copy, its slot puts value at 0x1A($sp) (0x151D707C sh $v0,0x1A($sp)); passing entry->unk_08 directly moves it to 0x1E (scores 8)
    amount = entry->unk_08;
    func_15042E3C(D_800AB254, amount);
}
void func_15169850(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_151D70CC(void *arg0, s32 arg1, u8 arg2) {
    s32 temp_a2;

    temp_a2 = *(s32 *)((u8 *)arg0 + 0x48);
    func_15169850(arg1, (s32) arg2, temp_a2, temp_a2 + 4, (s32) arg0);
}
s32 func_15133EEC(s32, u16, u8, s32);
extern u8 D_80083740[];
extern u8 D_800838C0[];

typedef struct Game204310Command {
    u32 w0;
    u32 w1;
} Game204310Command;

s32 func_151D710C(Game204310Command *arg0, u8 *arg1, s32 arg2, s32 arg3, s8 *arg4) {
    s32 result;

    if (arg1[0x43] < 0xFF) {
        { Game204310Command *command = arg0++; command->w0 = 0xDB060020; command->w1 = (u32)D_80083740; }
    } else {
        { Game204310Command *command = arg0++; command->w0 = 0xDB060020; command->w1 = (u32)D_800838C0; }
    }
    result = func_15133EEC(func_15133EEC((s32)arg0, 0xC3, 6, 3), 0xC3, 7, 3);
    *arg4 = 1;
    return result;
}
