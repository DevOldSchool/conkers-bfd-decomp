#include "types.h"
#include "game_functions.h"
#include "game_effects.h"
#include "game_objects.h"

/*
 * Reviewed source unit: src/game/game_1E67C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void matrix_to_fixed(void *, s32);
void matrix_rotate(void *, f32, f32, f32);

s32 func_151B9310(s32 arg0, void *arg1) {
    struct {
        f32 pad[2];
        f32 matrix[16];
    } work;

    matrix_rotate(work.matrix, 0.0f, 0.0f,
                  *(f32 *)((ModelEffect *)arg1 + 1));
    work.matrix[12] = ((ModelEffect *)arg1)->position.x;
    work.matrix[13] = ((ModelEffect *)arg1)->position.y;
    work.matrix[14] = ((ModelEffect *)arg1)->position.z;
    work.matrix[0] *= ((ModelEffect *)arg1)->xzScale;
    work.matrix[1] *= ((ModelEffect *)arg1)->xzScale;
    work.matrix[2] *= ((ModelEffect *)arg1)->xzScale;
    work.matrix[4] *= ((ModelEffect *)arg1)->yScale;
    work.matrix[5] *= ((ModelEffect *)arg1)->yScale;
    work.matrix[6] *= ((ModelEffect *)arg1)->yScale;
    work.matrix[8] *= ((ModelEffect *)arg1)->xzScale;
    work.matrix[9] *= ((ModelEffect *)arg1)->xzScale;
    work.matrix[10] *= ((ModelEffect *)arg1)->xzScale;
    matrix_to_fixed(work.matrix, arg0);
    return 1;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

typedef struct Game1E67C0State {
    ModelEffect *source;
    BeamEffect *target;
    f32 rate;
} Game1E67C0State;

s32 swinging_beam_lamp_update_light(LightEffect *arg0) {
    f32 extend;
    ModelEffect *source;
    struct {
        f32 matrix[16];
        f32 x, y, z;
    } work;
    f32 reach;
    f32 rate;
    register f32 dx, dy, dz;
    Game1E67C0State *state;
    BeamEffect *target;

    state = (Game1E67C0State *)(arg0 + 1);
    source = state->source;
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
    arg0->light->position[0] = (s16)(s32)work.x;
    arg0->light->position[1] = (s16)(s32)work.y;
    arg0->light->position[2] = (s16)(s32)work.z;
    target = state->target;
    if (target != 0) {
        extend = 500.0f;
        reach = source->yScale * 65.0f;
        rate = state->rate * -0.006666667f;
        dx = -(work.x - source->position.x) * rate;
        dy = -(work.y - source->position.y) * rate;
        dz = -(work.z - source->position.z) * rate;
        target->position.x = (f32)(source->position.x + dx * reach);
        state->target->position.y = (f32)(source->position.y + dy * reach);
        state->target->position.z = (f32)(source->position.z + dz * reach);
        target = state->target;
        target->unk_40.x = (f32)(target->position.x + dx * extend);
        target = state->target;
        target->unk_40.y = (f32)(target->position.y + dy * extend);
        target = state->target;
        target->unk_40.z = (f32)(target->position.z + dz * extend);
    }
    return 1;
}
