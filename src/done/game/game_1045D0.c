#include "types.h"
#include "game_functions.h"
#include "game_objects.h"

/*
 * Reviewed source unit: src/game/game_1045D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game1045D0Effect {
    s16 control0;
    s16 control1;
    s16 control2;
    s16 control3;
    s32 control4;
    s32 control5;
    Vec3f position;
    f32 values[6];
    s32 control6;
    s32 control7;
    f32 values2[4];
    s16 ends[6];
    s8 final;
} Game1045D0Effect;

void func_1514FCE8(s16 *, u8, s32);

void func_150D7120(Vec3f *arg0, u8 arg1, s32 arg2) {
    Game1045D0Effect effect;

    func_151C04F8((f32 *)arg0, arg1, arg2);
    func_151C05A4((f32 *)arg0, arg1, arg2);
    func_151C05F0((f32 *)arg0, arg1, arg2);
    effect.control0 = 0;
    effect.control1 = 0xFF;
    effect.control2 = -0x40;
    effect.control3 = 0x47;
    effect.control4 = 6;
    effect.control5 = 4;
    effect.position = *arg0;
    effect.values[0] = 23.0f;
    effect.values[1] = 30.0f;
    effect.values[2] = 45.0f;
    effect.values[3] = 53.0f;
    effect.control6 = 7;
    effect.control7 = 3;
    effect.ends[0] = 0x19;
    effect.ends[1] = 0xF;
    effect.ends[2] = 0x64;
    effect.ends[3] = 0x64;
    effect.ends[4] = 0xC;
    effect.ends[5] = 0x14;
    effect.final = 0;
    effect.values[4] = 203.0f;
    effect.values[5] = 414.0f;
    effect.values2[0] = 15.0f;
    effect.values2[1] = 0.87200004f;
    effect.values2[2] = -0.39800003f;
    effect.values2[3] = 0.36400002f;
    func_1514FCE8((s16 *)&effect, arg1, arg2);
}
typedef struct GameD728CPayload {
    s16 values[9];
} GameD728CPayload;

void func_151BFC40(ParticleSpreadConfig *, f32 *);
void func_1514FBFC(void *, u8, s32);
void func_1514FB98(void *, u8, s32);

void func_150D728C(GameD728CPayload *arg0, Vec3f *arg1,
                   f32 *arg2, u8 arg3, s32 arg4) {
    struct {
        Vec3f axis;
        GameD728CPayload triangle;
        f32 spread;
        ParticleSpreadConfig config;
    } upper;
    struct {
        Vec3f axis;
        f32 spread;
        ParticleSpreadConfig config;
    } lower;

    func_151C04F8((f32 *)arg1, arg3, arg4);
    func_151C05A4((f32 *)arg1, arg3, arg4);
    func_151C05F0((f32 *)arg1, arg3, arg4);
    if (arg0 != 0) {
        upper.axis.x = -arg2[0];
        upper.axis.y = -arg2[1];
        upper.axis.z = -arg2[2];
        upper.triangle = *arg0;
        upper.config.position = *arg1;
        func_151BFC40(&upper.config, &upper.spread);
        func_1514FBFC(&upper, arg3, arg4);
        return;
    }
    lower.axis.x = -arg2[0];
    lower.axis.y = -arg2[1];
    lower.axis.z = -arg2[2];
    func_151BFC40(&lower.config, &lower.spread);
    lower.config.position = *arg1;
    func_1514FB98(&lower, arg3, arg4);
}
