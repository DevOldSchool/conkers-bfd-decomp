#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_130B40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_extended_code_selected_groups.md
 */

typedef struct Game130B40Word {
    s32 value;
} Game130B40Word;

typedef struct Game130B40Scale {
    f32 value;
} Game130B40Scale;

/* The one model id and its scale that func_151036B4 passes to the debris spawner func_15152190.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game130B40Word D_800A2350 = { 226 };
const Game130B40Scale D_800A2354 = { 1.0f };

void func_15103690(s32 arg0) {
    func_15103828();
}
void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);

typedef struct Game130B40Params {
    s32 field_0;
    s32 field_4;
    Vec3i field_8;
    s16 field_14;
    s16 field_16;
    s16 field_18;
    s16 field_1A;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s16 field_2C;
    s16 field_2E;
    f32 field_30;
    f32 field_34;
    f32 field_38;
} Game130B40Params;

void func_151036B4(Vec3i *arg0, u8 arg1, s32 arg2) {
    Game130B40Params params;
    Game130B40Word word1;
    Game130B40Scale word2;

    word1 = D_800A2350;
    word2 = D_800A2354;
    params.field_0 = 8;
    params.field_4 = 4;
    params.field_8 = *arg0;
    params.field_1C = 8.0f;
    params.field_20 = 4.0f;
    params.field_14 = 0;
    params.field_16 = 0xFF;
    params.field_18 = -0x40;
    params.field_1A = 0x5D;
    params.field_2C = 0x14;
    params.field_2E = 0xA;
    params.field_24 = -0.70600003f;
    params.field_28 = 0.32200003f;
    params.field_30 = 0.25100002f;
    params.field_34 = 0.19900002f;
    params.field_38 = 30.696001f;
    func_15152190(&params, &word1, &word2, 1, 0.0f, 1, arg1, arg2);
}
s32 func_151037DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return 0;
}
