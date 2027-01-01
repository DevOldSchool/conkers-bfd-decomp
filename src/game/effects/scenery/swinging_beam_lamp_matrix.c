#include "types.h"
#include "game_functions.h"
#include "game_effects.h"
#include "game_objects.h"

/*
 * Reviewed source unit: src/game/effects/scenery/swinging_beam_lamp_matrix.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);

s32 swinging_beam_lamp_build_matrix(s32 destination, void *model) {
    struct {
        f32 pad[2];
        f32 matrix[16];
    } work;

    matrix_rotate(work.matrix, 0.0f, 0.0f,
                  *(f32 *)((ModelEffect *)model + 1));
    work.matrix[12] = ((ModelEffect *)model)->position.x;
    work.matrix[13] = ((ModelEffect *)model)->position.y;
    work.matrix[14] = ((ModelEffect *)model)->position.z;
    work.matrix[0] *= ((ModelEffect *)model)->xzScale;
    work.matrix[1] *= ((ModelEffect *)model)->xzScale;
    work.matrix[2] *= ((ModelEffect *)model)->xzScale;
    work.matrix[4] *= ((ModelEffect *)model)->yScale;
    work.matrix[5] *= ((ModelEffect *)model)->yScale;
    work.matrix[6] *= ((ModelEffect *)model)->yScale;
    work.matrix[8] *= ((ModelEffect *)model)->xzScale;
    work.matrix[9] *= ((ModelEffect *)model)->xzScale;
    work.matrix[10] *= ((ModelEffect *)model)->xzScale;
    matrix_to_fixed(work.matrix, destination);
    return 1;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

typedef struct SwingingBeamLampLightState {
    ModelEffect *model;
    BeamEffect *flare;
    f32 inverseScale;
} SwingingBeamLampLightState;

s32 swinging_beam_lamp_update_light(LightEffect *effect) {
    f32 extend;
    ModelEffect *source;
    struct {
        f32 matrix[16];
        f32 x, y, z;
    } work;
    f32 reach;
    f32 directionFactor;
    register f32 dx, dy, dz;
    SwingingBeamLampLightState *state;
    BeamEffect *target;

    state = (SwingingBeamLampLightState *)(effect + 1);
    source = state->model;
    matrix_rotate(work.matrix, 0.0f, 0.0f, *(f32 *)(source + 1));
    work.matrix[12] = source->position.x;
    work.matrix[13] = source->position.y;
    work.matrix[14] = source->position.z;
    work.matrix[0] *= source->xzScale;
    work.matrix[1] *= source->xzScale;
    work.matrix[2] *= source->xzScale;
    work.matrix[4] *= source->yScale;
    work.matrix[5] *= source->yScale;
    work.matrix[6] *= source->yScale;
    work.matrix[8] *= source->xzScale;
    work.matrix[9] *= source->xzScale;
    work.matrix[10] *= source->xzScale;
    matrix_transform_point(work.matrix, 0.0f, -150.0f, 0.0f, &work.x, &work.y, &work.z);
    effect->light->position[0] = (s16)(s32)work.x;
    effect->light->position[1] = (s16)(s32)work.y;
    effect->light->position[2] = (s16)(s32)work.z;
    target = state->flare;
    if (target != 0) {
        extend = 500.0f;
        reach = source->yScale * 65.0f;
        directionFactor = state->inverseScale * -0.006666667f;
        dx = -(work.x - source->position.x) * directionFactor;
        dy = -(work.y - source->position.y) * directionFactor;
        dz = -(work.z - source->position.z) * directionFactor;
        target->position.x = (f32)(source->position.x + dx * reach);
        state->flare->position.y = (f32)(source->position.y + dy * reach);
        state->flare->position.z = (f32)(source->position.z + dz * reach);
        target = state->flare;
        target->unk_40.x = (f32)(target->position.x + dx * extend);
        target = state->flare;
        target->unk_40.y = (f32)(target->position.y + dy * extend);
        target = state->flare;
        target->unk_40.z = (f32)(target->position.z + dz * extend);
    }
    return 1;
}
