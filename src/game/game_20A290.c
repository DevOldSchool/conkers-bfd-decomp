#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_20A290.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The one-entry texture list and scale list that func_151DCDE0 passes to the debris spawner model_effect_emit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800AB550[1] = { 16 };
const f32 D_800AB554[1] = { 1.0f };

void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

void func_151DCDE0(void *arg0, u8 arg1, s32 group) {
    RandomModelBurst config;
    f32 temp_fv0 = 0.2f;

    config.countBase = 0xC;
    config.countRange = 5;
    config.position = *(Vec3f *)arg0;
    config.yawBase = 0;
    config.yawRange = 0xFF;
    config.pitchBase = -0x40;
    config.pitchRange = 0x31;
    config.lifeBase = 0x19;
    config.lifeRange = 0x14;
    config.sizeBase = temp_fv0;
    config.sizeRange = temp_fv0;
    config.speedBase = 3.0f;
    config.speedRange = 9.0f;
    config.gravityBase = -0.693f;
    config.gravityRange = 0.30400002f;
    config.spinRange = 25.714f;
    model_effect_emit(&config, D_800AB550, D_800AB554, 1, 26.0f, 0,
                  (s32)arg1, group);
}
