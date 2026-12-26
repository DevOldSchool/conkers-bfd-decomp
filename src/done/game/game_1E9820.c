#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1E9820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void math_spherical_to_vector(s16, s16, f32, void *);
s32 func_151A26EC(f32 *, f32 *, f32 *, f32, f32, f32, s32, s32, s32,
                    s32, s32, s32, s32, s32, s32, s32, s32);
f32 func_150ADA68(void);

void func_151BC370(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, BloodTrailEffect *arg6) {
    f32 position[3];
    f32 velocity[3];
    f32 zero[3];
    f32 velocityScale;
    f32 randomScale1;
    u32 random1;
    u32 random0;
    f32 randomScale0;

    position[0] = arg0;
    position[1] = arg1;
    position[2] = arg2;
    random0 = func_150ADA20();
    random1 = func_150ADA20();
    randomScale0 = func_150ADA68();
    math_spherical_to_vector((s16)(random0 & 0xFF), (s16)((random1 % 65U) - 0x20),
                   randomScale0 * 1680.0f * 0.01f, velocity);
    velocityScale = ((func_150ADA68() * 202.0f) + 208.0f) * 0.001f;
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    velocity[0] += -arg3 * gFrameTimeStepInverse * velocityScale;
    velocity[1] += -arg4 * gFrameTimeStepInverse * velocityScale;
    velocity[2] += -arg5 * gFrameTimeStepInverse * velocityScale;
    randomScale0 = func_150ADA68();
    randomScale1 = func_150ADA68();
    random0 = func_150ADA20();
    random1 = func_150ADA20();
    func_151A26EC(position, zero, velocity, 1.0f,
                   ((randomScale0 * 1049.0f) + -1022.0f) * 0.001f,
                   (randomScale1 * 124.0f) + 202.0f,
                   (random0 & 0xF) + 0x14, (random1 % 201U) + 0x37,
                   0xF, 0xF, 0, -1, 0xCB, 0, 0,
                   arg6->unk_0C, arg6->link.group);
}
