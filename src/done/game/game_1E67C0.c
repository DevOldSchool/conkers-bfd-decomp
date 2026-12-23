#include "types.h"
#include "game_functions.h"
#include "game_effects.h"
#include "game_objects.h"

/*
 * Reviewed source unit: src/game/game_1E67C0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);

s32 func_151B9310(s32 arg0, void *arg1) {
    struct {
        f32 pad[2];
        f32 matrix[16];
    } work;

    func_150A8050(work.matrix, 0.0f, 0.0f,
                  *(f32 *)((u8 *)arg1 + 0x170));
    work.matrix[12] = *(f32 *)((u8 *)arg1 + 0x38);
    work.matrix[13] = *(f32 *)((u8 *)arg1 + 0x3C);
    work.matrix[14] = *(f32 *)((u8 *)arg1 + 0x40);
    work.matrix[0] *= *(f32 *)((u8 *)arg1 + 0x18);
    work.matrix[1] *= *(f32 *)((u8 *)arg1 + 0x18);
    work.matrix[2] *= *(f32 *)((u8 *)arg1 + 0x18);
    work.matrix[4] *= *(f32 *)((u8 *)arg1 + 0x1C);
    work.matrix[5] *= *(f32 *)((u8 *)arg1 + 0x1C);
    work.matrix[6] *= *(f32 *)((u8 *)arg1 + 0x1C);
    work.matrix[8] *= *(f32 *)((u8 *)arg1 + 0x18);
    work.matrix[9] *= *(f32 *)((u8 *)arg1 + 0x18);
    work.matrix[10] *= *(f32 *)((u8 *)arg1 + 0x18);
    func_150A7790(work.matrix, arg0);
    return 1;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);

typedef struct Game1E67C0State {
    ModelEffect *source;
    u8 *target;
    f32 rate;
} Game1E67C0State;

s32 func_151B9408(LightEffect *arg0) {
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
    u8 *target;

    state = (Game1E67C0State *)(arg0 + 1);
    source = state->source;
    func_150A8050(work.matrix, 0.0f, 0.0f, *(f32 *)(source + 1));
    work.matrix[12] = source->position.x;
    work.matrix[13] = source->position.y;
    work.matrix[14] = source->position.z;
    work.matrix[0] *= source->unk_18;
    work.matrix[1] *= source->unk_18;
    work.matrix[2] *= source->unk_18;
    work.matrix[4] *= source->unk_1C;
    work.matrix[5] *= source->unk_1C;
    work.matrix[6] *= source->unk_1C;
    work.matrix[8] *= source->unk_18;
    work.matrix[9] *= source->unk_18;
    work.matrix[10] *= source->unk_18;
    func_150A7960(work.matrix, 0.0f, -150.0f, 0.0f, &work.x, &work.y, &work.z);
    arg0->light->position[0] = (s16)(s32)work.x;
    arg0->light->position[1] = (s16)(s32)work.y;
    arg0->light->position[2] = (s16)(s32)work.z;
    target = state->target;
    if (target != 0) {
        extend = 500.0f;
        reach = source->unk_1C * 65.0f;
        rate = state->rate * -0.006666667f;
        dx = -(work.x - source->position.x) * rate;
        dy = -(work.y - source->position.y) * rate;
        dz = -(work.z - source->position.z) * rate;
        *(f32 *)(target + 0x34) = (f32)(source->position.x + dx * reach);
        *(f32 *)(state->target + 0x38) = (f32)(source->position.y + dy * reach);
        *(f32 *)(state->target + 0x3C) = (f32)(source->position.z + dz * reach);
        target = state->target;
        *(f32 *)(target + 0x40) = (f32)(*(f32 *)(target + 0x34) + dx * extend);
        target = state->target;
        *(f32 *)(target + 0x44) = (f32)(*(f32 *)(target + 0x38) + dy * extend);
        target = state->target;
        *(f32 *)(target + 0x48) = (f32)(*(f32 *)(target + 0x3C) + dz * extend);
    }
    return 1;
}
