#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/projectile_effect_callbacks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void explosion_emit_debris(s16 *, u8, u8, s32);

typedef struct {
    s16 count;
    u8 unk_2[2];
    f32 x;
    f32 y;
    f32 z;
    s16 timer;
    u8 unk_12[2];
    f32 radius;
    s16 azimuthBase;
    s16 azimuthRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    u8 unk_28[8];
    f32 directionX;
    f32 directionY;
    f32 directionZ;
    f32 sizeBase;
    f32 sizeRange;
    f32 gravityBase;
    f32 gravityRange;
    f32 spinBase;
    f32 spinRange;
    s8 spawnFlames;
    s8 useExpiry;
    s16 flameLifeBase;
    s16 flameLifeRange;
} ProjectileDebrisParams;

void projectile_emit_debris(Actor *actor, s32 arg1) {
    ProjectileDebrisParams debris;

    debris.count = 3;
    debris.x = actor->x_position;
    debris.y = actor->y_position;
    debris.z = actor->z_position;
    debris.timer = 0x5A;
    debris.azimuthBase = 0;
    debris.azimuthRange = 0xFF;
    debris.pitchBase = -0x40;
    debris.pitchRange = 0x28;
    debris.radius = 151.5f;
    debris.speedBase = 15.1f;
    debris.speedRange = 25.2f;
    debris.directionX = 0.0f;
    debris.directionY = 0.0f;
    debris.directionZ = 0.0f;
    debris.sizeBase = 0.388f;
    debris.sizeRange = 0.24300002f;
    debris.gravityBase = -1.0200001f;
    debris.gravityRange = 0;
    debris.spinBase = -4.0f;
    debris.spinRange = 8.0f;
    debris.spawnFlames = 0;
    debris.useExpiry = 0;
    debris.flameLifeBase = 0x32;
    debris.flameLifeRange = 0x19;
    explosion_emit_debris(&debris.count, 1, 0xFF, 1);
}

void projectile_start_drip(void *actor, u8 arg1) {
    projectile_create_drip(actor, 0xFF, 1);
}
void explosion_create_along_segment(void *, void *, void *, u8, s32);

void projectile_explode_on_surface(void *actor, s32 arg1) {
    explosion_create_along_segment(actor, &gProjectileEffectStart, &gProjectileEffectEnd, 0xFF, 1);
}
void explosion_create_at_segment_center(void *, void *, void *, u8, s32);

void projectile_explode_at_midpoint(void *actor, s32 arg1) {
    explosion_create_at_segment_center(actor, &gProjectileEffectStart, &gProjectileEffectEnd, 0xFF, 1);
}
void shot_create_surface_impact(f32 *, f32 *, s32, u8, u8, s32);

void projectile_impact_model_34(Actor *actor, s32 arg1) {
    f32 position[3];
    f32 delta[3];

    position[0] = actor->x_position;
    position[1] = actor->y_position;
    position[2] = actor->z_position;
    delta[0] = gProjectileEffectEnd[0] - gProjectileEffectStart[0];
    delta[1] = gProjectileEffectEnd[1] - gProjectileEffectStart[1];
    delta[2] = gProjectileEffectEnd[2] - gProjectileEffectStart[2];
    shot_create_surface_impact(position, delta, 0, 0, 0xFF, 1);
}
void projectile_create_lit_trail(s32 arg0, u8 arg1, s32 arg2);

void projectile_start_lit_trail(s32 owner, u8 arg1) {
    projectile_create_lit_trail(owner, 0xFF, 1);
}
typedef struct {
    s32 position[3];
    f32 values[4];
    LightSettings descriptor;
} ProjectileLightParams;

void *memcpy(void *, const void *, u32);

void projectile_create_light(void *actor, s32 arg1) {
    LightEffect *result;
    ProjectileLightParams spawn;

    spawn.position[0] = (s32)((Actor *)actor)->x_position;
    spawn.position[1] = (s32)(((Actor *)actor)->y_position + 50.0f);
    spawn.position[2] = (s32)((Actor *)actor)->z_position;
    spawn.values[0] = 0.0f;
    spawn.values[2] = 0.0f;
    spawn.descriptor.flags = 2;
    spawn.descriptor.updateCallback = 0xF;
    spawn.descriptor.timer = 0x12C;
    spawn.descriptor.callbackSet = 5;
    spawn.values[1] = 80.0f;
    spawn.values[3] = 0.1021f;
    result = light_effect_create(&spawn.descriptor,
                                   spawn.position, 0, 0xFF, 0xFF, 0x5A,
                                   0xFF, 0, 0x10, 0xFF, 1);
    if (result != 0) {
        memcpy(result + 1, spawn.values, 0x10);
    }
}
void projectile_impact_model_4d(Actor *actor, s32 arg1) {
    f32 position[3];
    f32 delta[3];

    position[0] = actor->x_position;
    position[1] = actor->y_position;
    position[2] = actor->z_position;
    delta[0] = gProjectileEffectEnd[0] - gProjectileEffectStart[0];
    delta[1] = gProjectileEffectEnd[1] - gProjectileEffectStart[1];
    delta[2] = gProjectileEffectEnd[2] - gProjectileEffectStart[2];
    shot_create_surface_impact(position, delta, 0, 1, 0xFF, 1);
}
extern void projectile_create_sprite(void *arg0, u8 arg1, s32 arg2);

void projectile_start_sprite_and_trail(void *actor, s32 arg1) {
    projectile_create_sprite(actor, 0xFF, 1);
    projectile_create_actor_trail(actor, 0xFF, 1);
}
void *memcpy(void *, const void *, u32);
void projectile_start_flamethrower_timer(void *actor, void *animations) {
    typedef struct { s32 words[2]; } Copy2;
    TimedEffect *timer;
    FlamethrowerTimerParams packet;

    packet.owner.actor = actor;
    packet.owner.actorKey = ((Actor *)actor)->unique_id;
    *(Copy2 *)packet.animations = *(Copy2 *)animations;
    timer = timer_callback_object_create(0xA, 7, 0x23, -1, 1, 0x21, 0x10, 0xFF, 1);
    if (timer != 0) {
        memcpy(timer + 1, &packet, 0x10);
    }
}
