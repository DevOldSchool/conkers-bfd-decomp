#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/war_update_and_hit_fragments.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_extended_code_selected_groups.md
 */

typedef struct FragmentModelIndex {
    s32 modelIndex;
} FragmentModelIndex;

typedef struct FragmentModelScale {
    f32 multiplier;
} FragmentModelScale;

/* The one model id and its scale that fragment_model_226_burst passes to the debris spawner model_effect_emit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const FragmentModelIndex gFragmentModel226 = { 226 };
const FragmentModelScale gFragmentModel226Scale = { 1.0f };

void level_wmp_main_war_update(s32 arg0) {
    event_sound_tick_actor_cooldowns();
}
void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);

void fragment_model_226_burst(Vec3i *origin, u8 eventKey, s32 group) {
    RandomModelBurst params;
    FragmentModelIndex model;
    FragmentModelScale scale;

    model = gFragmentModel226;
    scale = gFragmentModel226Scale;
    params.countBase = 8;
    params.countRange = 4;
    params.position = *(Vec3f *)origin;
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
    model_effect_emit(&params, &model, &scale, 1, 0.0f, 1, eventKey, group);
}
s32 sound_callback_action_57_voice(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return 0;
}
