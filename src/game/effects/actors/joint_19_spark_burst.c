#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/actors/joint_19_spark_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void matrix_transform_offset(const f32 *, f32 *, s32);
void spark_burst_create(f32 *, u8, s32);

void actor_create_joint_19_spark_burst(Actor *arg0, u8 arg1, s32 group) {
    f32 vector[3];
    f32 transformed[3];

    if (arg0->jointMatrices == 0 ||
        (arg0->hiddenViews & 0xF) == 0xF) {
        return;
    }
    vector[0] = 0.0f;
    vector[1] = 0.0f;
    vector[2] = 0.0f;
    math_polar_to_xy((s16)(random_u32() & 0xFF), 100.0f,
                  &vector[0], &vector[2]);
    matrix_transform_offset(&vector[0], &transformed[0],
                  (s32)&arg0->jointMatrices[0x13]);
    spark_burst_create(&transformed[0], arg1, group);
}
