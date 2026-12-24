#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1D4AC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

f32 func_150ADA68(void);
s32 func_151A26EC(f32 *, f32 *, f32 *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_151A7610(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, BloodTrailEffect *arg6) {
    f32 position[3];
    f32 velocity[3];
    f32 zero[3];
    f32 factor;
    f32 radius;
    f32 spread;
    u32 random3;
    u32 random2;
    f32 random1;
    f32 random0;

    radius = *(f32 *)(arg6 + 1);
    position[0] = arg0;
    position[1] = arg1;
    position[2] = arg2;
    factor = func_150ADA68();
    zero[0] = 0.0f;
    zero[1] = 0.0f;
    zero[2] = 0.0f;
    factor = (factor * 166.0f + 160.0f) * 0.001f;
    velocity[0] = -arg3 * D_800BE9A8 * factor;
    velocity[1] = -arg4 * D_800BE9A8 * factor;
    velocity[2] = -arg5 * D_800BE9A8 * factor;
    random0 = func_150ADA68();
    random1 = func_150ADA68();
    random2 = func_150ADA20();
    random3 = func_150ADA20();
    spread = ((random0 * 591.0f) + -600.0f) * 0.001f;
    func_151A26EC(position, zero, velocity, 1.0f, spread,
                  ((random1 * 500.0f + 400.0f) * radius),
                  (random2 % 21U) + 15, (random3 % 101U) + 100,
                  15, 20, 0, -1, 86, 39, 0, arg6->unk_0C, arg6->link.group);
}

/* How a spark ends: once the timer is below a limit, colour and alpha are timer * rate and the size changes by sizeRate
 * for each 1/60 s. */
typedef struct Game1D4AC0SparkFade {
    s16 colorLimit, colorRate;
    s16 alphaLimit, alphaRate;
    s16 sizeLimit, sizeRate;
} Game1D4AC0SparkFade;

void func_151A77C0(u8 *arg0) {
    u8 temp_lo_2;
    Game1D4AC0SparkFade *temp_v0 = (Game1D4AC0SparkFade *)((Game1944C0MovingEffect *)arg0 + 1);

    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->alphaLimit) {
        ((Game1944C0MovingEffect *)arg0)->alpha = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->alphaRate;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->sizeLimit) {
        s16 temp_lo = temp_v0->sizeRate * D_800BE9E4;

        ((Game1944C0MovingEffect *)arg0)->scaleX += temp_lo;
        ((Game1944C0MovingEffect *)arg0)->scaleY += temp_lo;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->colorLimit) {
        ((Game1944C0MovingEffect *)arg0)->callback = 0x15;
        ((Game1944C0MovingEffect *)arg0)->flags |= 0x201;
        temp_lo_2 = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->colorRate;
        ((Game1944C0MovingEffect *)arg0)->unk_14 = 0xC000F;
        ((Game1944C0MovingEffect *)arg0)->env2 = temp_lo_2;
        ((Game1944C0MovingEffect *)arg0)->env1 = temp_lo_2;
        ((Game1944C0MovingEffect *)arg0)->env0 = temp_lo_2;
    }
}

void func_151A787C(u8 *arg0) {
    u8 temp_lo_2;
    Game1D4AC0SparkFade *temp_v0 = (Game1D4AC0SparkFade *)((Game1944C0MovingEffect *)arg0 + 1);

    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->alphaLimit) {
        ((Game1944C0MovingEffect *)arg0)->alpha = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->alphaRate;
    }
    if (((Game1944C0MovingEffect *)arg0)->lifetime < temp_v0->sizeLimit) {
        s16 temp_lo = temp_v0->sizeRate * D_800BE9E4;

        ((Game1944C0MovingEffect *)arg0)->scaleX += temp_lo;
        ((Game1944C0MovingEffect *)arg0)->scaleY += temp_lo;
    }
    temp_lo_2 = ((Game1944C0MovingEffect *)arg0)->lifetime * temp_v0->colorRate;
    ((Game1944C0MovingEffect *)arg0)->env2 = temp_lo_2;
    ((Game1944C0MovingEffect *)arg0)->env1 = temp_lo_2;
    ((Game1944C0MovingEffect *)arg0)->env0 = temp_lo_2;
}

void func_151A7908(ModelEffect *arg0) {
    Game1D43B0Entry *temp_v0;

    temp_v0 = (Game1D43B0Entry *)(arg0 + 1);
    if (((Game1D43B0Entry *)(arg0 + 1))->field_4 != 0) {
        func_1516972C(temp_v0->field_4);
        temp_v0->field_4 = 0;
    }
}
