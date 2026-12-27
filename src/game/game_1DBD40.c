#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1DBD40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_trio.md
 */

f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, s32, f32,
                   f32, u8, s32, u8, u8, s32, s32);
void func_151AE984(f32 *, f32, f32, f32, s32, s32);
void func_151AEAB4(f32 *, s32, u8);

void func_151AE890(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, u8 *arg6) {
    f32 sp2C[3];
    s32 var_a1;
    f32 temp_fv0;
    s32 var_v0;

    sp2C[0] = arg0;
    sp2C[1] = arg1;
    sp2C[2] = arg2;
    temp_fv0 = random_fraction();
    if (!(temp_fv0 < 0.15f)) {
        if (temp_fv0 < 0.25f) {
            temp_fv0 = random_fraction();
            var_a1 = (0.0f < temp_fv0) ? 1 : 0;
            func_151AEAB4(sp2C, var_a1, arg6[0xC]);
            return;
        }
        temp_fv0 = random_fraction();
        var_v0 = (0.80500007f < temp_fv0) ? 1 : 0;
        func_151AE984(sp2C, arg3, arg4, arg5, var_v0, arg6[0xC]);
    }
}
void func_151AE984(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4,
                   s32 arg5) {
    f32 scale;
    f32 sp58[3];
    f32 shade;
    u32 sp50;
    u32 sp4C;
    f32 sp48;

    scale = 0.10300001f;
    sp58[0] = -arg1 * scale;
    sp58[1] = -arg2 * scale;
    sp58[2] = -arg3 * scale;
    sp48 = random_fraction();
    sp4C = random_u32();
    sp50 = random_u32();
    shade = (random_fraction() * 219.0f) + 77.0f;
    liquid_drop_create(arg0, sp58, 0, (sp48 * 0.60200006f) + -1.0450001f,
                  (sp4C % 31U) + 0x3C, (sp50 % 101U) + 0x9B,
                  shade, (u8)arg4,
                  1.0f, 1.0f, 0, 0, 1, 0, (u8)arg5, 1);
}
void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, s32,
                   f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);

void func_151AEAB4(f32 *arg0, s32 arg1, u8 arg2) {
    u32 phase;
    f32 velocity[3];
    u8 yaw;
    u8 pitch;
    f32 horizontal;
    f32 yawSin;
    f32 yawCos;
    f32 pitchSin;
    f32 pitchCos;
    f32 speed;

    yaw = random_u32() & 0xFF;
    pitch = (random_u32() & 0x7F) - 0x3F;
    yawSin = effect_cos_byte(yaw);
    phase = yaw - 0x40;
    yawCos = effect_cos_byte(phase);
    pitchSin = effect_cos_byte(pitch);
    pitchCos = effect_cos_byte(pitch - 0x40);
    speed = ((random_fraction() * 80.0f) + 20.0f) * 0.1f;
    horizontal = speed * pitchSin;
    velocity[0] = horizontal * yawCos;
    velocity[1] = -speed * pitchCos;
    velocity[2] = horizontal * yawSin;
    {
        f32 randomFloat1;
        u32 randomInt1;
        u32 randomInt0;
        f32 randomFloat0;

        randomFloat0 = random_fraction();
        randomInt0 = random_u32();
        randomInt1 = random_u32();
        randomFloat1 = random_fraction();
        liquid_trail_create(arg0, velocity, randomFloat0 * 0.40600002f + 0.21000001f,
                      (s16)(randomInt0 % 41U + 0x3C), randomInt1 % 101U + 0x9B,
                      randomFloat1 * 4.0f + 3.1000001f, random_u32() % 5U + 3,
                      (u8)arg1, 1.0f, 1.0f, 0, 0, 0, 0x10, 0xF, 0, arg2, 1);
    }
}
