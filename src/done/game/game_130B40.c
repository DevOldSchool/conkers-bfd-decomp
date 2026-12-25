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

void level_wmp_main_war_update(s32 arg0) {
    func_15103828();
}
void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);

typedef struct Game130B40Params {
    s32 countBase;
    s32 countRange;
    Vec3i field_8;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 spinRange;
} Game130B40Params;

void func_151036B4(Vec3i *arg0, u8 arg1, s32 group) {
    Game130B40Params params;
    Game130B40Word word1;
    Game130B40Scale word2;

    word1 = D_800A2350;
    word2 = D_800A2354;
    params.countBase = 8;
    params.countRange = 4;
    params.field_8 = *arg0;
    params.speedBase = 8.0f;
    params.speedRange = 4.0f;
    params.yawBase = 0;
    params.yawRange = 0xFF;
    params.pitchBase = -0x40;
    params.pitchRange = 0x5D;
    params.lifeBase = 0x14;
    params.lifeRange = 0xA;
    params.gravityBase = -0.70600003f;
    params.gravityRange = 0.32200003f;
    params.sizeBase = 0.25100002f;
    params.sizeRange = 0.19900002f;
    params.spinRange = 30.696001f;
    func_15152190(&params, &word1, &word2, 1, 0.0f, 1, arg1, group);
}
s32 func_151037DC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return 0;
}
