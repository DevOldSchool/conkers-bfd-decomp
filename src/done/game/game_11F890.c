#include "types.h"
#include "game_functions.h"
#include "game_effects.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_11F890.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_table_selected_collections.md
 */

/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15144B68(f32);

typedef struct Game11F890Wave {
    f32 phase_x;
    f32 phase_z;
    f32 rate_x;
    f32 rate_z;
    f32 amplitude_x;
    f32 amplitude_z;
} Game11F890Wave;
s32 func_150F23E0(ModelEffect *arg0) {
    Game11F890Wave *wave = (Game11F890Wave *)(arg0 + 1);
    arg0->rotation.x = wave->amplitude_x * func_15047D60(wave->phase_x);
    arg0->rotation.z = wave->amplitude_z * func_15047D60(wave->phase_z);
    wave->phase_x = func_15144B68(wave->phase_x + wave->rate_x * D_800BE9A4);
    wave->phase_z = func_15144B68(wave->phase_z + wave->rate_z * D_800BE9A4);
    return 1;
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15144B68(f32);                             /* extern */

/* What follows the vertices: it swings about two axes from `position`. */
typedef struct Game11F890Swing {
    f32 phaseX, phaseZ;     // radians
    f32 speedX, speedZ;
    f32 amplitudeX, amplitudeZ;
    Vec3f position;
    f32 angleX, angleZ;
} Game11F890Swing;

s32 func_150F2480(MeshEffect *arg0) {
    Game11F890Swing *temp_s0;

    temp_s0 = (Game11F890Swing *)((u8 *)arg0 + arg0->verticesSize + sizeof(MeshEffect));
    temp_s0->angleX = temp_s0->amplitudeX * func_15047D60(temp_s0->phaseX);
    temp_s0->angleZ = temp_s0->amplitudeZ * func_15047D60(temp_s0->phaseZ);
    temp_s0->phaseX = func_15144B68(temp_s0->phaseX + (temp_s0->speedX * D_800BE9A4));
    temp_s0->phaseZ = func_15144B68(temp_s0->phaseZ + (temp_s0->speedZ * D_800BE9A4));
    return 1;
}
void func_150A7790(void *, s32);
void func_150A8050(void *, f32, f32, f32);

s32 func_150F2518(MeshEffect *arg0, s32 arg1) {
    f32 matrix[4][4];
    Game11F890Swing *source;

    source = (Game11F890Swing *)((s32)arg0 + arg0->verticesSize + sizeof(MeshEffect));
    func_150A8050(matrix, source->angleX, 0.0f, source->angleZ);
    matrix[3][0] = source->position.x;
    matrix[3][1] = source->position.y;
    matrix[3][2] = source->position.z;
    func_150A7790(matrix, (s32)arg0->matrices[D_800BE9C0]);
    return 1;
}
typedef struct Game11F890Work {
    u8 transform[0x30];
    f32 position_x;
    f32 position_y;
    f32 position_z;
} Game11F890Work;

void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(void *, f32, f32, f32);

s32 func_150F25A0(LightEffect *arg0) {
    ModelEffect *source;
    f32 output_z;
    f32 output_y;
    f32 output_x;
    ModelEffect **link = (ModelEffect **)(arg0 + 1);
    Game11F890Work work;

    source = *link;
    func_150A8050(&work, source->rotation.x * 3.0f, 0.0f,
                  source->rotation.z * 3.0f);
    work.position_x = (*link)->position.x;
    work.position_y = (*link)->position.y;
    work.position_z = (*link)->position.z;
    func_150A7960(&work, 0.0f, -495.0f, 0.0f,
                  &output_x, &output_y, &output_z);
    arg0->light->position[0] = (s32)output_x;
    arg0->light->position[1] = (s32)output_y;
    arg0->light->position[2] = (s32)output_z;
    return 1;
}
