#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_129EE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

/* Direction of the particles of three regions as a base and a random range, in 1/256 turns (func_150FCBC0), then the corner colours of the ground quad that game_12A460 spawns: red, green, blue, alpha and a vertex flag for each of four corners.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s16 D_800A1EE0[3][2] = { { -40, 80 }, { -13, 63 }, { -50, 63 } };
const s16 D_800A1EEC[4][5] = {
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 0, 0 },
    { 255, 255, 255, 0, 0 },
    { 255, 255, 255, 255, 0 },
};

void *camera_shake_effect_create(u8, u8, void *, u8, s32);
void func_150FCBC0(u8);
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);
s32 D_1000EC24(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);

void func_150FCA30(void) {
    s32 index;
    Game205C90EffectParams spawn;

    func_150FCBC0(0);
    func_150FCBC0(1);
    func_150FCBC0(2);
    sound_start_dynamic(0x2B8, -0x7F6, 0x618, -0xA47, 0x6D60, 0x2328, 0x1B58,
                  D_1000EC24, 0x2D, 0, 0, 0);
    sound_start_dynamic(0x2B7, -0x13F, -0x111, -0xD5B, 0x6D60, 0x2328, 0x1B58,
                  D_1000EC24, 0, 0, 0, 0);
    sound_start_dynamic(0x2B6, 0x5EF, 0x3B3, -0xA49, 0x6D60, 0x2328, 0x1B58,
                  D_1000EC24, 0x5A, 0, 0, 0);
    index = 0;
    if (gViewLastIndex + 1 > 0) {
        do {
            camera_shake_effect_create(4, (u8)index, 0, 0xFF, 1);
            index++;
        } while (gViewLastIndex >= index);
    }
    spawn.flags = 1;
    spawn.timer = 0x64;
    spawn.viewMask = 0xF;
    spawn.strength = 8;
    spawn.updateCallback = -1;
    rumble_effect_create(&spawn, 0, 0xFF, 0);
}
f32 random_fraction(void);
void particle_spread_create(s16 *, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);

typedef struct Game129EE0Values {
    f32 value0;
    f32 value1;
    f32 value2;
} Game129EE0Values;

typedef struct {
    s16 angle, spread, pitch, pitchSpread;
    s32 count, countSpread;
    Game129EE0Values position;
    f32 field1C, field20, field24, field28, field2C, field30;
    s32 field34, field38;
    f32 field3C, field40, field44, field48;
    s16 field4C, field4E, field50, field52, field54, field56;
    s8 field58;
} Game129EE0Particle;

void func_150FCBC0(u8 arg0) {
    s16 count;
    Game129EE0Values position;
    u8 angle;
    Game129EE0Particle particle;
    s16 *region;

    if (arg0 < 3) {
        region = D_800D9AA0[arg0];
        if (region != 0) {
            position.value0 = (f32)region[0];
            position.value1 = (f32)region[4] * 0.5f + (f32)region[1];
            position.value2 = (f32)region[2];
            model_effect_create_expanding(&position, random_fraction() * 4.0f + 12.0f, 6.694309711456299f, (f32)(random_u32() % 56U + 200), 2.6090002f, 0xFF, 1);
            count = (random_u32() & 1) + 3;
            if (count > 0) {
                particle.field1C = 249.0f;
                particle.field20 = 451.0f;
                particle.field24 = 506.0f;
                particle.field28 = 100.0f;
                particle.spread = 80;
                particle.pitch = -32;
                particle.pitchSpread = 43;
                particle.count = 1;
                particle.countSpread = 8;
                particle.field34 = 3;
                particle.field38 = 2;
                particle.field4C = 12;
                particle.field4E = 50;
                particle.field50 = 100;
                particle.field52 = 100;
                particle.field54 = 12;
                particle.field56 = 12;
                particle.field58 = -1;
                particle.field2C = 1505.0f;
                particle.field30 = 1511.0f;
                particle.field3C = 90.0f;
                particle.field40 = 0.813f;
                particle.field44 = -2.0f;
                particle.field48 = 1.085f;
                do {
                    angle = D_800A1EE0[arg0][0] + random_u32() % (D_800A1EE0[arg0][1] + 1);
                    particle.angle = angle - 40;
                    math_polar_to_xy(angle, (f32)region[3], &particle.position.value0, &particle.position.value2);
                    particle.position.value0 += (f32)region[0];
                    particle.position.value2 += (f32)region[2];
                    particle.position.value1 = (f32)region[1] + (f32)region[4] * random_fraction();
                    particle_spread_create((s16 *)&particle, 0xFF, 1);
                    count--;
                } while (count > 0);
            }
        }
    }
}
f32 func_15165BB0(void *, void *, f32, f32, f32);

f32 func_150FCF1C(void *arg0) {
    s16 *source;
    Game129EE0Values sp20;

    source = D_800D9AA0[0];

    if (source == 0) {
        return 1.0f;
    }
    sp20.value0 = (f32)source[0];
    sp20.value1 = (f32)source[1];
    sp20.value2 = (f32)source[2];
    return func_15165BB0(arg0, &sp20, 2007.0f, 9005.0f, 0.00011104942f);
}
