#include "types.h"
#include "game_functions.h"
#include "game_objects.h"

/*
 * Reviewed source unit: src/game/effects/particles/particle_explosions.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct ImpactSpreadPreset {
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 streamCountBase;
    s32 streamCountRange;
    Vec3f position;
    f32 values[6];
    s32 countBase;
    s32 countRange;
    f32 values2[4];
    s16 ends[6];
    s8 callbackIndex;
} ImpactSpreadPreset;

void particle_spread_create(s16 *, u8, s32);

void explosion_create_with_particle_spread(Vec3f *position, u8 eventKey, s32 group) {
    ImpactSpreadPreset preset;

    explosion_fireball_create((f32 *)position, eventKey, group);
    explosion_large_shake((f32 *)position, eventKey, group);
    explosion_large_rumble((f32 *)position, eventKey, group);
    preset.yawBase = 0;
    preset.yawRange = 0xFF;
    preset.pitchBase = -0x40;
    preset.pitchRange = 0x47;
    preset.streamCountBase = 6;
    preset.streamCountRange = 4;
    preset.position = *position;
    preset.values[0] = 23.0f;
    preset.values[1] = 30.0f;
    preset.values[2] = 45.0f;
    preset.values[3] = 53.0f;
    preset.countBase = 7;
    preset.countRange = 3;
    preset.ends[0] = 0x19;
    preset.ends[1] = 0xF;
    preset.ends[2] = 0x64;
    preset.ends[3] = 0x64;
    preset.ends[4] = 0xC;
    preset.ends[5] = 0x14;
    preset.callbackIndex = 0;
    preset.values[4] = 203.0f;
    preset.values[5] = 414.0f;
    preset.values2[0] = 15.0f;
    preset.values2[1] = 0.87200004f;
    preset.values2[2] = -0.39800003f;
    preset.values2[3] = 0.36400002f;
    particle_spread_create((s16 *)&preset, eventKey, group);
}
void explosion_init_particles(ParticleSpreadConfig *, f32 *);
void particle_streams_emit_from_triangle(ParticleSurfaceEmitter *, u8, s32);
void particle_streams_emit_about_axis(ParticleEmitter *, u8, s32);

void explosion_create_with_particle_streams(ParticleTriangle *triangle, Vec3f *position,
                   f32 *direction, u8 eventKey, s32 group) {
    ParticleSurfaceEmitter surfaceEmitter;
    ParticleEmitter axisEmitter;

    explosion_fireball_create((f32 *)position, eventKey, group);
    explosion_large_shake((f32 *)position, eventKey, group);
    explosion_large_rumble((f32 *)position, eventKey, group);
    if (triangle != 0) {
        surfaceEmitter.axis.x = -direction[0];
        surfaceEmitter.axis.y = -direction[1];
        surfaceEmitter.axis.z = -direction[2];
        surfaceEmitter.triangle = *triangle;
        surfaceEmitter.config.position = *position;
        explosion_init_particles(&surfaceEmitter.config, &surfaceEmitter.spread);
        particle_streams_emit_from_triangle(&surfaceEmitter, eventKey, group);
        return;
    }
    axisEmitter.axis.x = -direction[0];
    axisEmitter.axis.y = -direction[1];
    axisEmitter.axis.z = -direction[2];
    explosion_init_particles(&axisEmitter.config, &axisEmitter.spread);
    axisEmitter.config.position = *position;
    particle_streams_emit_about_axis(&axisEmitter, eventKey, group);
}
