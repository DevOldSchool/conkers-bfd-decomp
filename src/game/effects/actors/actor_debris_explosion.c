#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_debris_explosion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_continued.md
 */

typedef struct DeathDebrisParams {
    s16 count;
    u8 unk_2[2];
    Vec3f position;
    s16 timer;
    u8 unk_12[2];
    f32 radius;
    s16 azimuthBase, azimuthRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, upBase, upRange;
    f32 directionX, directionY, directionZ, sizeBase;
    f32 sizeRange, gravityBase, gravityRange, spinBase, spinRange;
    s8 spawnFlames, useExpiry;
    s16 flameLifeBase, flameLifeRange;
    u8 unk_5A[2];
} DeathDebrisParams;

void explosion_emit_debris(s16 *, u8, u8, s32);
f32 random_fraction(void);
void explosion_sparks_create(f32 *, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
void explosion_shake_views(f32 *, f32, f32, f32, u8, u8, s32);

void actor_create_debris_explosion(Actor *actor, u8 eventKey, s32 group) {
    Vec3f position;
    DeathDebrisParams debris;

    position.x = actor->x_position;
    position.y = actor->y_position;
    position.z = actor->z_position;
    if (actor != NULL) {
        debris.count = (random_u32() & 3) + 6;
        debris.position = position;
        debris.radius = 60.0f;
        debris.speedBase = 0.0f;
        debris.speedRange = 35.0f;
        debris.timer = 0x50;
        debris.azimuthBase = 0;
        debris.azimuthRange = 0xFF;
        debris.pitchBase = -0x3F;
        debris.pitchRange = 0x50;
        debris.spawnFlames = 0;
        debris.useExpiry = 0;
        debris.flameLifeBase = 0x32;
        debris.flameLifeRange = 0x19;
        debris.gravityBase = -1.0f;
        debris.gravityRange = -1.0f;
        debris.directionX = 0;
        debris.directionY = 0;
        debris.directionZ = 0;
        debris.upBase = 10.0f;
        debris.upRange = 40.0f;
        debris.sizeBase = 0.2f;
        debris.sizeRange = 0.5f;
        debris.spinBase = -2.0f;
        debris.spinRange = 4.0f;
        explosion_emit_debris(&debris.count, 0, eventKey, group);
        explosion_shake_views(&position.x, 506.0f, 1013.0f, 0.000987166888f, 5, eventKey, group);
        explosion_light_create(&position.x, eventKey, group);
        explosion_sparks_create(&position.x, eventKey, group);
        model_effect_create_expanding(&position.x, random_fraction() * 4.0f + 12.0f, 1.6409999f,
                                      random_u32() % 56U + 0xC8, 0.0f, eventKey, group);
        explosion_rumble_create(&position, 1502.0f, 3000.0f, 0.00033333333f, 0xC, 0xF, 0xFF, 0);
    }
}
