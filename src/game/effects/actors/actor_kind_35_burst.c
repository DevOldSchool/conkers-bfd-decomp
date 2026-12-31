#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_kind_35_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The single model and scale passed to model_effect_emit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gActorKind35BurstModels[1] = { 16 };
const f32 gActorKind35BurstScales[1] = { 1.0f };

void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

void actor_kind_35_model_burst(void *position, u8 eventKey, s32 group) {
    RandomModelBurst config;
    f32 size = 0.2f;

    config.countBase = 0xC;
    config.countRange = 5;
    config.position = *(Vec3f *)position;
    config.yawBase = 0;
    config.yawRange = 0xFF;
    config.pitchBase = -0x40;
    config.pitchRange = 0x31;
    config.lifeBase = 0x19;
    config.lifeRange = 0x14;
    config.sizeBase = size;
    config.sizeRange = size;
    config.speedBase = 3.0f;
    config.speedRange = 9.0f;
    config.gravityBase = -0.693f;
    config.gravityRange = 0.30400002f;
    config.spinRange = 25.714f;
    model_effect_emit(&config, gActorKind35BurstModels, gActorKind35BurstScales, 1, 26.0f, 0,
                  (s32)eventKey, group);
}
