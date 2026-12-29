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

void particle_spread_create(s16 *, u8, s32);

void func_150D7120(Vec3f *arg0, u8 arg1, s32 group) {
    Game1045D0Effect effect;

    explosion_fireball_create((f32 *)arg0, arg1, group);
    explosion_large_shake((f32 *)arg0, arg1, group);
    explosion_large_rumble((f32 *)arg0, arg1, group);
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
    particle_spread_create((s16 *)&effect, arg1, group);
}
void explosion_init_particles(ParticleSpreadConfig *, f32 *);
void particle_streams_emit_from_triangle(ParticleSurfaceEmitter *, u8, s32);
void particle_streams_emit_about_axis(ParticleEmitter *, u8, s32);

void func_150D728C(ParticleTriangle *arg0, Vec3f *arg1,
                   f32 *arg2, u8 arg3, s32 group) {
    ParticleSurfaceEmitter upper;
    ParticleEmitter lower;

    explosion_fireball_create((f32 *)arg1, arg3, group);
    explosion_large_shake((f32 *)arg1, arg3, group);
    explosion_large_rumble((f32 *)arg1, arg3, group);
    if (arg0 != 0) {
        upper.axis.x = -arg2[0];
        upper.axis.y = -arg2[1];
        upper.axis.z = -arg2[2];
        upper.triangle = *arg0;
        upper.config.position = *arg1;
        explosion_init_particles(&upper.config, &upper.spread);
        particle_streams_emit_from_triangle(&upper, arg3, group);
        return;
    }
    lower.axis.x = -arg2[0];
    lower.axis.y = -arg2[1];
    lower.axis.z = -arg2[2];
    explosion_init_particles(&lower.config, &lower.spread);
    lower.config.position = *arg1;
    particle_streams_emit_about_axis(&lower, arg3, group);
}
