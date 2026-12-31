#include "types.h"
#include "game_functions.h"
#include "game_effects.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/lab_swing.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_table_selected_collections.md
 */

/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);

typedef struct LabModelSwing {
    f32 phase_x;
    f32 phase_z;
    f32 rate_x;
    f32 rate_z;
    f32 amplitude_x;
    f32 amplitude_z;
} LabModelSwing;
s32 lab_model_update_swing(ModelEffect *model) {
    LabModelSwing *wave = (LabModelSwing *)(model + 1);
    model->rotation.x = wave->amplitude_x * sinf(wave->phase_x);
    model->rotation.z = wave->amplitude_z * sinf(wave->phase_z);
    wave->phase_x = math_wrap_two_pi(wave->phase_x + wave->rate_x * gFrameTimeStep);
    wave->phase_z = math_wrap_two_pi(wave->phase_z + wave->rate_z * gFrameTimeStep);
    return 1;
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 lab_mesh_update_swing(MeshEffect *mesh) {
    MeshSwing *state;

    state = (MeshSwing *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    state->angleX = state->amplitudeX * sinf(state->phaseX);
    state->angleZ = state->amplitudeZ * sinf(state->phaseZ);
    state->phaseX = math_wrap_two_pi(state->phaseX + (state->speedX * gFrameTimeStep));
    state->phaseZ = math_wrap_two_pi(state->phaseZ + (state->speedZ * gFrameTimeStep));
    return 1;
}
void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);

s32 lab_mesh_build_matrix(MeshEffect *mesh, s32 viewport) {
    f32 matrix[4][4];
    MeshSwing *source;

    source = (MeshSwing *)((s32)mesh + mesh->verticesSize + sizeof(MeshEffect));
    matrix_rotate(matrix, source->angleX, 0.0f, source->angleZ);
    matrix[3][0] = source->position.x;
    matrix[3][1] = source->position.y;
    matrix[3][2] = source->position.z;
    matrix_to_fixed(matrix, (s32)mesh->matrices[gFrameBufferIndex]);
    return 1;
}
typedef struct ModelTiltLightTransform {
    u8 transform[0x30];
    f32 position_x;
    f32 position_y;
    f32 position_z;
} ModelTiltLightTransform;

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(void *, f32, f32, f32);

s32 light_effect_follow_model_tilt(LightEffect *light) {
    ModelEffect *source;
    f32 output_z;
    f32 output_y;
    f32 output_x;
    ModelEffect **link = (ModelEffect **)(light + 1);
    ModelTiltLightTransform work;

    source = *link;
    matrix_rotate(&work, source->rotation.x * 3.0f, 0.0f,
                  source->rotation.z * 3.0f);
    work.position_x = (*link)->position.x;
    work.position_y = (*link)->position.y;
    work.position_z = (*link)->position.z;
    matrix_transform_point(&work, 0.0f, -495.0f, 0.0f,
                  &output_x, &output_y, &output_z);
    light->light->position[0] = (s32)output_x;
    light->light->position[1] = (s32)output_y;
    light->light->position[2] = (s32)output_z;
    return 1;
}
