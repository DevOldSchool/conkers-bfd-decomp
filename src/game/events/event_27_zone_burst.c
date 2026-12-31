#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/events/event_27_zone_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

/* Base angles and random ranges for event_27_emit_zone_burst, in 1/256 turns.
 * The second table gives red, green, blue, alpha and a flag for each corner
 * of the actor strike beam in sound_cooldowns_and_strike_beam.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s16 gEvent27ZoneAngles[3][2] = { { -40, 80 }, { -13, 63 }, { -50, 63 } };
const s16 gActorStrikeBeamColors[4][5] = {
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 0, 0 },
    { 255, 255, 255, 0, 0 },
    { 255, 255, 255, 255, 0 },
};

void *camera_shake_effect_create(u8, u8, void *, u8, s32);
void event_27_emit_zone_burst(u8);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);
s32 sound_callback_play_delayed_runtime(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);

void event_27_create_effects(void) {
    s32 index;
    RumbleEffectParams spawn;

    event_27_emit_zone_burst(0);
    event_27_emit_zone_burst(1);
    event_27_emit_zone_burst(2);
    sound_start_dynamic(0x2B8, -0x7F6, 0x618, -0xA47, 0x6D60, 0x2328, 0x1B58,
                  sound_callback_play_delayed_runtime, 0x2D, 0, 0, 0);
    sound_start_dynamic(0x2B7, -0x13F, -0x111, -0xD5B, 0x6D60, 0x2328, 0x1B58,
                  sound_callback_play_delayed_runtime, 0, 0, 0, 0);
    sound_start_dynamic(0x2B6, 0x5EF, 0x3B3, -0xA49, 0x6D60, 0x2328, 0x1B58,
                  sound_callback_play_delayed_runtime, 0x5A, 0, 0, 0);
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

typedef struct Event27Position {
    f32 x;
    f32 y;
    f32 z;
} Event27Position;

typedef struct {
    s16 angle, spread, pitch, pitchSpread;
    s32 streamCountBase, streamCountRange;
    Event27Position position;
    f32 speedBase, speedRange, sizeBase, sizeRange, growthBase, growthRange;
    s32 countBase, countRange;
    f32 scatterRadius, damping, gravityBase, gravityRange;
    s16 lifeBase, lifeRange, alphaBase, alphaRange, fadeSteps, trackSteps;
    s8 callbackIndex;
} Event27ParticleSpread;

void event_27_emit_zone_burst(u8 slot) {
    s16 count;
    Event27Position position;
    u8 angle;
    Event27ParticleSpread particle;
    s16 *region;

    if (slot < 3) {
        region = gEvent27Zones[slot];
        if (region != 0) {
            position.x = (f32)region[0];
            position.y = (f32)region[4] * 0.5f + (f32)region[1];
            position.z = (f32)region[2];
            model_effect_create_expanding(&position, random_fraction() * 4.0f + 12.0f, 6.694309711456299f, (f32)(random_u32() % 56U + 200), 2.6090002f, 0xFF, 1);
            count = (random_u32() & 1) + 3;
            if (count > 0) {
                particle.speedBase = 249.0f;
                particle.speedRange = 451.0f;
                particle.sizeBase = 506.0f;
                particle.sizeRange = 100.0f;
                particle.spread = 80;
                particle.pitch = -32;
                particle.pitchSpread = 43;
                particle.streamCountBase = 1;
                particle.streamCountRange = 8;
                particle.countBase = 3;
                particle.countRange = 2;
                particle.lifeBase = 12;
                particle.lifeRange = 50;
                particle.alphaBase = 100;
                particle.alphaRange = 100;
                particle.fadeSteps = 12;
                particle.trackSteps = 12;
                particle.callbackIndex = -1;
                particle.growthBase = 1505.0f;
                particle.growthRange = 1511.0f;
                particle.scatterRadius = 90.0f;
                particle.damping = 0.813f;
                particle.gravityBase = -2.0f;
                particle.gravityRange = 1.085f;
                do {
                    angle = gEvent27ZoneAngles[slot][0] + random_u32() % (gEvent27ZoneAngles[slot][1] + 1);
                    particle.angle = angle - 40;
                    math_polar_to_xy(angle, (f32)region[3], &particle.position.x, &particle.position.z);
                    particle.position.x += (f32)region[0];
                    particle.position.z += (f32)region[2];
                    particle.position.y = (f32)region[1] + (f32)region[4] * random_fraction();
                    particle_spread_create((s16 *)&particle, 0xFF, 1);
                    count--;
                } while (count > 0);
            }
        }
    }
}
f32 camera_shake_distance_scale(void *, void *, f32, f32, f32);

f32 camera_shake_scale_from_zone(void *shake) {
    s16 *source;
    Event27Position origin;

    source = gEvent27Zones[0];

    if (source == 0) {
        return 1.0f;
    }
    origin.x = (f32)source[0];
    origin.y = (f32)source[1];
    origin.z = (f32)source[2];
    return camera_shake_distance_scale(shake, &origin, 2007.0f, 9005.0f, 0.00011104942f);
}
