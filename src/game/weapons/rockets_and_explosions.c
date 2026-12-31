#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/rockets_and_explosions.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

/* Flash start, sprite and flash end offsets, then muzzle joints and their local offsets.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gRocketFlashStartOffset = { 3.0f, 125.0f, 35.0f };
const Vec3f gRocketFlashSpriteOffset = { 6.0f, -50.0f, 35.0f };
const Vec3f gRocketFlashEndOffset = { 3.0f, 200.0f, 35.0f };
const u8 gRocketMuzzleJoints[3] = { 9, 4, 4 };
const Vec3f gRocketMuzzleOffsets[3] = {
    { 5.0f, 29.0f, 37.0f },
    { 0.0f, 0.0f, 70.0f },
    { 0.0f, 0.0f, 70.0f },
};

void explosion_init_particles(ParticleSpreadConfig *config, f32 *spread) {
    s32 firstShift;
    s32 secondShift;

    config->streamCountBase = 3;
    firstShift = (gViewLastIndex >= 2) ? 1 : 0;
    config->streamCountRange = (s32) (4 >> firstShift);
    *spread = 494.0f;
    config->speedBase = (f32) 0.0609f;
    config->speedRange = (f32) 0.0252f;
    config->sizeBase = 45.0f;
    config->sizeRange = 53.0f;
    config->growthBase = 203.0f;
    config->growthRange = 414.0f;
    config->countBase = 7;
    secondShift = ((gViewLastIndex >= 2) || (gPlayerCountWithBots >= 8)) ? 1 : 0;
    config->countRange = (s32) (3 >> secondShift);
    config->scatterRadius = 15.0f;
    config->damping = (f32) 0.88000005f;
    config->gravityBase = (f32) -0.39800003f;
    config->gravityRange = (f32) 0.39100003f;
    config->lifeBase = 0x19;
    config->lifeRange = 0xF;
    config->alphaBase = 0x64;
    config->alphaRange = 0x64;
    config->fadeSteps = 0xC;
    config->trackSteps = 0x14;
    config->callbackIndex = ((gViewLastIndex >= 2) || (gPlayerCountWithBots >= 8)) ? -1 : 0;
}
void explosion_init_particles(ParticleSpreadConfig *, f32 *);
void explosion_large_light_create(Vec3f *, u8, s32);
void particle_streams_emit_about_axis(ParticleEmitter *, u8, s32);

void explosion_create_in_air(void *arg0, f32 *arg1, s32 arg2, u8 arg3, s32 group) {
    ParticleEmitter effect;

    explosion_large_light_create(arg0, arg3, group);
    explosion_fireball_create((s32)arg0, arg3, group);
    explosion_large_shake((s32)arg0, arg3, group);
    explosion_large_rumble((s32)arg0, arg3, group);
    if ((u8)arg2 != 0) {
        effect.axis.x = -arg1[0];
        effect.axis.y = -arg1[1];
        effect.axis.z = -arg1[2];
        explosion_init_particles(&effect.config, &effect.spread);
        effect.config.position = *(Vec3f *)arg0;
        particle_streams_emit_about_axis(&effect, arg3, group);
    }
}
s32 triangle_get_normal(void *, void *, void *, void *);
void explosion_smoke_create(s32, u8, s32);
void explosion_scorch_create(s32, s32, u8, s32);
void particle_streams_emit_from_triangle(ParticleSurfaceEmitter *, u8, s32);

void explosion_create_on_ground(void *arg0, void *arg1, void *arg2,
                   s32 arg3, u8 arg4, s32 group) {
    explosion_large_light_create(arg1, arg4, group);
    explosion_fireball_create((s32)arg1, arg4, group);
    explosion_large_shake((s32)arg1, arg4, group);
    explosion_large_rumble((s32)arg1, arg4, group);
    if (arg0 != 0 && (u8)arg3 != 0) {
        Vec3f first;
        Vec3f second;
        Vec3f third;

        if (triangle_get_normal(arg0, &first, &second, &third) != 0 && third.y < 0.0f) {
            explosion_smoke_create((s32)arg1, arg4, group);
        }
    }
    if (arg0 != 0 && (u8)arg3 != 0) {
        explosion_scorch_create((s32)arg0, (s32)arg1, arg4, group);
    }
    if (((u8 *)&arg3)[3] != 0) {
        if (arg0 != 0) {
            ParticleSurfaceEmitter upper;

            upper.axis.x = -((f32 *)arg2)[0];
            upper.axis.y = -((f32 *)arg2)[1];
            upper.axis.z = -((f32 *)arg2)[2];
            upper.triangle = *(ParticleTriangle *)arg0;
            upper.config.position = *(Vec3f *)arg1;
            explosion_init_particles(&upper.config, &upper.spread);
            particle_streams_emit_from_triangle(&upper, arg4, group);
        } else {
            ParticleEmitter lower;

            lower.axis.x = -((f32 *)arg2)[0];
            lower.axis.y = -((f32 *)arg2)[1];
            lower.axis.z = -((f32 *)arg2)[2];
            explosion_init_particles(&lower.config, &lower.spread);
            lower.config.position = *(Vec3f *)arg1;
            particle_streams_emit_about_axis(&lower, arg4, group);
        }
    }
}


typedef struct {
    s16 angleBase, angleRange, pitchBase, pitchRange;
    s32 countBase, countRange;
    Vec3f position;
    f32 field1C, field20, field24, field28, field2C, field30;
    s32 field34, field38;
    f32 field3C, field40, field44, field48;
    s16 field4C, field4E, field50, field52, field54, field56;
    u8 field58;
    u8 pad59[3];
} Game1C0098Config;

typedef struct {
    f32 height;
    u8 surface[0x20];
} Game1C0098Hit;

void particle_spread_create(s16 *, u8, s32);
void collision_get_actor_ground(Game1C0098Hit *, void *);
s32 collision_find_ground(Vec3f *, u16, f32, Game1C0098Hit *);

void explosion_create_on_actor(Vec3f *arg0, void *arg1, s32 arg2, u8 arg3, s32 group) {
    Game1C0098Config config;
    Vec3f start;
    Game1C0098Hit hit;
    Vec3f position;

    explosion_large_light_create(arg0, arg3, group);
    explosion_fireball_create(&arg0->x, arg3, group);
    explosion_large_shake(&arg0->x, arg3, group);
    explosion_large_rumble(&arg0->x, arg3, group);
    if (((u8 *)&arg2)[3] != 0) {
        config.angleBase = 0;
        config.angleRange = 0xFF;
        config.pitchBase = -0x40;
        config.pitchRange = 0x47;
        config.countBase = 6;
        config.countRange = 4;
        config.position = *arg0;
        config.field1C = 23.0f;
        config.field20 = 30.0f;
        config.field24 = 45.0f;
        config.field28 = 53.0f;
        config.field34 = 7;
        config.field38 = 3;
        config.field4C = 0x19;
        config.field4E = 0xF;
        config.field50 = 0x64;
        config.field52 = 0x64;
        config.field54 = 0xC;
        config.field56 = 0x14;
        config.field58 = 0;
        config.field2C = 203.0f;
        config.field30 = 414.0f;
        config.field3C = 15.0f;
        config.field40 = 0.87200004f;
        config.field44 = -0.39800003f;
        config.field48 = 0.36400002f;
        particle_spread_create(&config.angleBase, arg3, group);
    }
    if ((u8)arg2 != 0 && arg1 != 0) {
        start.x = arg0->x;
        start.y = arg0->y + 100.0f;
        start.z = arg0->z;
        collision_get_actor_ground(&hit, arg1);
        if (collision_find_ground(&start, 0, arg0->y - 1000.0f, &hit) != 0) {
            position.x = start.x;
            position.y = hit.height;
            position.z = start.z;
            explosion_scorch_create((s32)hit.surface, (s32)&position, arg3, group);
            explosion_smoke_create((s32)arg0, arg3, group);
        }
    }
}
s32 rocket_can_hit_actor(Actor *candidate, Actor *shooter, s32 ignoredCount, void **ignoredActors) {
    u8 i;

    for (i = 0; i < ignoredCount; i++) {
        if (candidate == ignoredActors[i]) {
            return 0;
        }
    }
    if (candidate == shooter) {
        return 0;
    }
    if (candidate->interaction_state == 0) {
        return 0;
    }
    if (candidate->id == 0xFF) {
        return 0;
    }
    return 1;
}
void *scorch_mark_create(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);

void explosion_scorch_create(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    f32 random_fraction(void);
    struct { f32 scale; u32 value; u32 duration; } random;

    random.scale = random_fraction();
    random.value = random_u32();
    random.duration = random_u32();
    scorch_mark_create((random.scale * 75.0f) + 75.0f,
                  ((random.value % 56U) + 0xC8) & 0xFF,
                  arg0, arg1,
                  (random.duration % 205U) + 0x12B,
                  1, 1, 0, 0, 0, (s32)arg2, 0);
}

void explosion_large_light_create(Vec3f *arg0, u8 arg1, s32 group) {
    LightSettings particle;
    Vec3i position;

    particle.flags = 3;
    particle.updateCallback = -1;
    particle.timer = (random_u32() % 11U) + 0x14;
    particle.callbackSet = 0;
    position.x = (s32)arg0->x;
    position.y = (s32)arg0->y;
    position.z = (s32)arg0->z;
    light_effect_create(&particle, &position.x,
                   (random_u32(arg0) % 121U) + 0x3C,
                   0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg1, group);
}
void *model_effect_create_expanding(void *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, s32 arg6);

f32 random_fraction(void);

void explosion_fireball_create(f32 *arg0, u8 arg1, s32 group) {
    struct { f32 scale; u32 duration; } random;

    random.scale = random_fraction();
    random.duration = random_u32();
    model_effect_create_expanding(arg0, (random.scale * 4.0f) + 14.0f, 1.1820899f,
                  (f32)((random.duration % 56U) + 0xC8), 0.0f, arg1, group);
}
void explosion_shake_views(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, u8 arg5, s32 arg6);

void explosion_large_shake(f32 *arg0, u8 arg1, s32 group) {
    explosion_shake_views(arg0, 800.0f, 2000.0f, 0.0005f, 5, arg1, group);
}
void explosion_large_rumble(f32 *arg0, u8 arg1, s32 arg2) {
    explosion_rumble_create(arg0, 800.0f, 2000.0f, 0.0005f, 0xF, 0x14, arg1, arg2);
}
void smoke_column_create(s32, s16, u8, s32);

void explosion_smoke_create(s32 arg0, u8 arg1, s32 group) {
    smoke_column_create(arg0, (s16) ((random_u32() % 62U) + 0x78), arg1, group);
}
typedef struct {
    u16 values[9];
} RocketSurface;

typedef struct RocketTrace {
    s32 actor;
    f32 distance;
    Vec3f position;
    Vec3f normal;
    Vec3f point;
    Vec3f start;
    Vec3f direction;
    RocketSurface surface;
    s16 joint;
    u8 priority;
    u8 hitType;
    u8 sphereIndex;
    u8 unk_5B;
    u8 *placedObject;
    s32 surfaceFlags;
} RocketTrace;

typedef struct RocketWaterHit {
    f32 height;
    RocketSurface surface;
    u8 unk_16[2];
    s32 surfaceFlags;
    u8 type, subtype;
    u8 unk_1E[2];
    void *placedObject;
} RocketWaterHit;

typedef struct RocketHitQuery {
    s32 ignoredCount;
    void *owner;
    void *partner;
    void *source;
} RocketHitQuery;

typedef struct {
    u8 unk_0[0x40];
    Vec3f position;
} RocketSprite;

typedef struct {
    RocketTrace trace;
    f32 lifetime;
    f32 speed;
    void *shooter;
    RocketHitQuery query;
    LightEffect *light;
    RocketSprite *sprite;
    void *ribbon;
    void *smokeTrail;
    u16 sound;
    u8 kind;
    u8 unk_93;
    f32 splashTimer;
    Vec3f waterPosition;
    RocketWaterHit waterHit;
    u8 flags;
    u8 unk_C9[3];
    s32 excludedActors;
} RocketState;

void rocket_get_muzzle_position(Actor *arg0, f32 *arg1);
s32 rocket_trace_path(RocketTrace *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3, Vec3f *arg4,
                  void *arg5, s32 arg6, Vec3f *arg7, f32 *arg8, RocketWaterHit *arg9, s32 arg10);
s32 rocket_update_sound(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6);
f32 camera_get_view_yaw(s32);
f32 cosf(f32);
f32 sinf(f32);
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 shot_get_excluded_actors(void *, void *, void *, s8, s32);
void vector_to_yaw_pitch(Vec3f *, f32 *, f32 *);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);
void *rocket_create_sprite(ModelEffect *);
void *rocket_create_ribbon(void *);
void *rocket_create_smoke_trail(s32, u8, s32);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
void *muzzle_flash_create(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void muzzle_flash_sprite_create(s32, s32, f32, Vec3f *, s32, u8, s32);
void rocket_launch_light_create(Vec3f *arg0, u8 arg1, s32 arg2);

void rocket_create(Actor *shooter, Actor *aimSource, RocketHitQuery *query,
                   u8 kind, u8 eventKey, s32 group) {
    RocketTrace trace;
    f32 waterDistance;
    Vec3f waterPosition;
    RocketWaterHit waterHit;
    u8 hasTarget;
    Vec3f position;
    Vec3f direction;
    Vec3f targetPosition;
    Vec3f targetDirection;
    s32 excludedActors;
    Vec3f *riderPosition;
    Camera *mount;

    waterDistance = 0.0f;
    if (gMultiplayer != 0) {
        if (shooter->jointMatrices != NULL) {
            rocket_get_muzzle_position(shooter, &position.x);
        } else {
            position.x = shooter->x_position;
            position.y = shooter->y_position + 65.0f;
            position.z = shooter->z_position;
        }
    } else {
        mount = shooter->camera;
        riderPosition = &shooter->extension->viewOrigin;
        if (mount != NULL) {
            if (shooter->parentIndexPlusOne != 0) {
                position.x = riderPosition->x;
                position.y = riderPosition->y + -13.0f;
                position.z = riderPosition->z;
            } else if (shooter->extension->firstPersonView != 0) {
                f32 angle;

                angle = camera_get_view_yaw(mount->viewIndex) * 0.017453292f;
                position.x = cosf(angle) * 25.0f + riderPosition->x;
                position.y = riderPosition->y;
                position.z = riderPosition->z - sinf(angle) * 25.0f;
            } else if (shooter->jointMatrices != NULL) {
                rocket_get_muzzle_position(shooter, &position.x);
            } else {
                position.x = shooter->x_position;
                position.y = shooter->y_position + 65.0f;
                position.z = shooter->z_position;
            }
        } else if (shooter->jointMatrices != NULL) {
            rocket_get_muzzle_position(shooter, &position.x);
        } else {
            position.x = shooter->x_position;
            position.y = shooter->y_position + 65.0f;
            position.z = shooter->z_position;
        }
    }
    if ((shooter->extension != NULL && shooter->extension->firstPersonView != 0) || aimSource != NULL) {
        Actor *source;
        Vec3f *sourcePosition;

        source = (aimSource != NULL) ? aimSource : shooter;
        hasTarget = 1;
        // RULE-EXCEPTION: once-used pointer, the reference materialises the address (addiu v1,v1,316 at 0x151C08A8) before the copy; reading source->extension->viewOrigin directly scores 2313
        sourcePosition = &source->extension->viewOrigin;
        targetPosition = *sourcePosition;
        targetDirection.x = source->extension->viewDirection.x;
        targetDirection.y = source->extension->viewDirection.y;
        targetDirection.z = source->extension->viewDirection.z;
    } else {
        Vec3f side;

        actor_get_aim_vectors(shooter, &direction, &side, NULL, 0.0f);
        hasTarget = 0;
        direction.x *= 0.001f;
        direction.y *= 0.001f;
        direction.z *= 0.001f;
    }
    if (gLevel == LEVEL_WMP_TANK) {
        excludedActors = 0;
    } else {
        excludedActors = shot_get_excluded_actors(hasTarget ? &targetPosition : &position,
                               hasTarget ? &targetDirection : &direction, shooter, 3, (s32)query);
    }
    if (rocket_trace_path(&trace, &position, hasTarget ? NULL : &direction,
                      hasTarget ? &targetPosition : NULL, hasTarget ? &targetDirection : NULL,
                      shooter, (s32)query, &waterPosition, &waterDistance, &waterHit, excludedActors) != 0) {
        RocketState state;
        ModelEffectParams spawn;
        ModelEffect *rocket;
        RocketState *rocketState;

        state.excludedActors = excludedActors;
        state.light = NULL;
        state.trace = trace;
        state.sprite = NULL;
        spawn.groundOffset = 1.0f;
        spawn.bounce = 1.0f;
        spawn.xzScale = 0.047000002f;
        spawn.yScale = 0.047000002f;
        spawn.rotation.x = 0.0f;
        spawn.rotation.y = 0.0f;
        spawn.rotation.z = 0.0f;
        spawn.scale.x = 1.0f;
        spawn.scale.y = 1.0f;
        spawn.scale.z = 1.0f;
        spawn.position = position;
        spawn.gravity = 0.0f;
        spawn.flags = 0x500920;
        spawn.timer = 300;
        spawn.modelIndex = 0x2F;
        spawn.callbackSet = 1;
        state.shooter = shooter;
        state.query = *query;
        state.splashTimer = waterDistance * 0.005f;
        state.waterPosition = waterPosition;
        // RULE-EXCEPTION: cast, the ternary goes through the word temp 0x58(sp) (sw at 0x151C0B78/0x151C0B80, lw at 0x151C0B88) before the sb; without it 2150, (s32) also scores 0
        state.flags = (u32)(waterDistance ? 1 : 0);
        state.waterHit = waterHit;
        state.speed = 200.0f;
        spawn.velocity.x = state.trace.direction.x * 200.0f;
        spawn.velocity.y = state.trace.direction.y * 200.0f;
        spawn.velocity.z = state.trace.direction.z * 200.0f;
        vector_to_yaw_pitch(&spawn.velocity, &spawn.rotation.y, &spawn.rotation.x);
        spawn.rotation.z = 0.0f;
        spawn.rotationSpeed.x = 0.0f;
        spawn.rotationSpeed.y = 0.0f;
        spawn.rotationSpeed.z = 0.0f;
        state.kind = kind;
        state.lifetime = state.trace.distance * 0.005f;
        spawn.visibility = 0;
        spawn.alpha = 0xFF;
        spawn.updateCallback = 0xA;
        spawn.updateCallback2 = 0;
        spawn.groundCallback = 0;
        spawn.secondListCallback = 0;
        spawn.wallCallback = 0;
        spawn.expiredCallback = 0;
        spawn.impactCallback = 0;
        spawn.matrixCallback = 2;
        spawn.lightMode = 2;
        spawn.actor = 0;
        spawn.actorKey = 0;
        spawn.fadeTime = 1;
        spawn.fadeRate = 0xFF;
        rocket = model_effect_create(&spawn, 3, 0xFF, sizeof(state), eventKey, group);
        if (rocket != NULL) {
            LightSettings light;
            Vec3i lightPosition;

            rocketState = (RocketState *)(rocket + 1);
            memcpy(rocketState, &state, sizeof(state));
            light.flags = 2;
            light.updateCallback = -1;
            light.timer = 300;
            light.callbackSet = 0;
            lightPosition.x = (s32)position.x;
            lightPosition.y = (s32)position.y;
            lightPosition.z = (s32)position.z;
            rocketState->light = light_effect_create(
                &light, &lightPosition.x, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, eventKey, group);
            rocketState->sprite = rocket_create_sprite(rocket);
            rocketState->sound = sound_start_dynamic((random_u32() % 3U) + 0x2EE, (s16)position.x,
                                               (s16)position.y, (s16)position.z, 0x7530, 0x3E8,
                                               0x1F4, rocket_update_sound, (s32)rocket, 0, 4, 0);
            rocketState->ribbon = rocket_create_ribbon(rocket);
            if (gViewLastIndex < 2 && gPlayerCountWithBots < 4) {
                rocketState->smokeTrail = rocket_create_smoke_trail((s32)rocket, eventKey, group);
            } else {
                rocketState->smokeTrail = NULL;
            }
        } else {
            if (state.light != NULL) {
                effect_destroy(state.light);
            }
            if (state.sprite != NULL) {
                effect_destroy(state.sprite);
            }
        }
        if (shooter->jointMatrices != NULL && (shooter->hiddenViews & 0xF) != 0xF) {
            if (shooter->id != 0x77 && shooter->id != 0x28) {
                Vec3f start;
                Vec3f middle;
                Vec3f end;
                f32 sizes[2];
                Vec3f flashPosition;
                Vec3f spritePosition;
                f32 *inputPointers[2];
                f32 *outputPointers[2];

                start = gRocketFlashStartOffset;
                middle = gRocketFlashSpriteOffset;
                end = gRocketFlashEndOffset;
                sizes[0] = random_fraction() * 10.0f + 25.0f;
                sizes[1] = random_fraction() * 1.0090001f + 2.013f;
                inputPointers[0] = &start.x;
                inputPointers[1] = &middle.x;
                outputPointers[0] = &flashPosition.x;
                outputPointers[1] = &spritePosition.x;
                matrix_transform_offsets(inputPointers, outputPointers, (s32)&shooter->jointMatrices[9], 2);
                muzzle_flash_create(shooter, 9, &start, &end, sizes,
                              (random_u32() % 3U) + 8, (random_u32() % 56U) + 0xC8,
                              random_fraction() * 204.0f + 601.0f, (s32)&flashPosition, 0xFF, 0,
                              -1, eventKey, group);
                muzzle_flash_sprite_create((s16)((random_u32() % 3U) + 8),
                              ((random_u32() % 56U) + 0xC8) & 0xFF,
                              random_fraction() * 204.0f + 601.0f, &spritePosition, 0xFF, eventKey, group);
                rocket_launch_light_create(&spritePosition, eventKey, group);
            }
        }
    }
}
s32 rocket_update_sound(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    ModelEffect *owner;

    owner = ((SoundSource *)arg0)->owner;
    if ((owner != 0) && (*arg2 != 0)) {
        ((SoundSource *)arg0)->x = (s16) (s32) owner->position.x;
        ((SoundSource *)arg0)->y = (s16) (s32) owner->position.y;
        ((SoundSource *)arg0)->z = (s16) (s32) owner->position.z;
        return 0;
    }
    *arg6 = 0;
    return 0;
}

typedef struct {
    void *actor;
    u8 unk_4[4];
    Vec3f position;
    u8 unk_14[0x45];
    u8 hitType;
    u8 unk_5A[0xA];
} RocketActorHit;

void explosion_play_sound(s32, f32, f32, f32, s32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void rocket_hit_actors(Vec3f *, s32, s32, u8, s32);
void explosion_create_in_air(void *, f32 *, s32, u8, s32);
void explosion_create_on_ground(void *, void *, void *, s32, u8, s32);
void surface_splash_create(void *, void *, s32, s32, s32);

s32 rocket_update(ModelEffect *rocket) {
    RocketState *state;
    f32 scale;
    Vec3f delta;

    state = (RocketState *)(rocket + 1);
    if (state->lifetime < gFrameTimeStep) {
        scale = state->speed * state->lifetime;
    } else {
        scale = state->speed * gFrameTimeStep;
    }
    delta.x = state->trace.direction.x * scale;
    delta.y = state->trace.direction.y * scale;
    delta.z = state->trace.direction.z * scale;
    if (gRocketStepCallback != NULL) {
        Vec3f callbackHit;

        if (gRocketStepCallback(&rocket->position, &delta, &callbackHit) != 0) {
            explosion_play_sound(0, callbackHit.x, callbackHit.y, callbackHit.z, 0);
            rocket_hit_actors(&callbackHit, (s32)&state->trace.direction, (s32)state->shooter, state->kind, 0);
            explosion_create_in_air(&callbackHit, &state->trace.direction.x, (u8)!(state->flags & 1),
                          rocket->eventKey, rocket->link.group);
            return 0;
        }
    }
    if (scale != 0) {
        RocketActorHit hit;

        shot_cast_ray(state->shooter, rocket->position.x, rocket->position.y, rocket->position.z,
                      delta.x, delta.y, delta.z, &hit, scale, 1, 0, 1, 3,
                      (s32)&state->query, state->excludedActors);
        if (hit.hitType >= 2) {
            explosion_play_sound(1, hit.position.x, hit.position.y, hit.position.z, 0);
            rocket_hit_actors(&hit.position, (s32)&state->trace.direction, (s32)state->shooter, state->kind, 0);
            explosion_create_on_actor(&hit.position, hit.actor, (u8)!(state->flags & 1),
                          rocket->eventKey, rocket->link.group);
            return 0;
        }
    }
    rocket->position.x += rocket->velocity.x * gFrameTimeStep;
    rocket->position.y += rocket->velocity.y * gFrameTimeStep;
    rocket->position.z += rocket->velocity.z * gFrameTimeStep;
    if (state->flags & 1) {
        scale = state->splashTimer;
        if (scale > 0.0f) {
            state->splashTimer = scale - gFrameTimeStep;
            if (state->splashTimer <= 0.0f) {
                surface_splash_create(&state->waterPosition, &state->waterHit, 2, rocket->eventKey,
                                      rocket->link.group);
            }
        }
    }
    state->lifetime -= gFrameTimeStep;
    if (state->lifetime <= 0.0f) {
        if (state->trace.hitType == 1) {
            explosion_play_sound(0, state->trace.position.x, state->trace.position.y, state->trace.position.z, 0);
            rocket_hit_actors(&state->trace.position, (s32)&state->trace.direction, (s32)state->shooter, state->kind,
                          (s32)&state->trace.surface);
            explosion_create_on_ground(&state->trace.surface, &state->trace.position, &rocket->velocity,
                          (u8)!(state->flags & 1), rocket->eventKey, rocket->link.group);
        }
        return 0;
    }
    if (state->light != NULL) {
        LightEffect *light = state->light;

        light->light->position[0] = rocket->position.x;
        light->light->position[1] = rocket->position.y;
        light->light->position[2] = rocket->position.z;
    }
    if (state->sprite != NULL) {
        state->sprite->position = rocket->position;
    }
    return 1;
}
void sound_stop_dynamic(s32 (*)(void *, s32, s32 *, s32, s32, s32, s16 *), s32, s32);

typedef struct { u8 unk_0[0x110]; s32 rocket; } RocketRibbon;
typedef struct {
    u8 unk_0[0x80];
    void *light;
    void *sprite;
    RocketRibbon *ribbon;
    void *smokeTrail;
} RocketAttachments;
void rocket_release(ModelEffect *owner) {
    RocketAttachments *attachments = (RocketAttachments *)(owner + 1);

    if (attachments->light != NULL) {
        effect_destroy(attachments->light);
    }
    if (attachments->sprite != NULL) {
        effect_destroy(attachments->sprite);
    }
    if (attachments->ribbon != NULL) {
        s32 *rocketLink = &attachments->ribbon->rocket;

        *rocketLink = 0;
    }
    if (attachments->smokeTrail != NULL) {
        effect_destroy(attachments->smokeTrail);
    }
    sound_stop_dynamic(rocket_update_sound, (s32)owner, 0);
}
void rocket_release(ModelEffect *arg0);

void rocket_free_later(void *owner) {
    rocket_release(owner);
    model_effect_free_later(owner);
}
void rocket_free(void *owner) {
    rocket_release(owner);
    model_effect_free(owner);
}
void explosion_hit_actors(void *, s32, s32, s32, s32, s32, s32, s32);
void explosion_hit_actors_once(void *, s32, s32, s32, s32);

void rocket_hit_actors(Vec3f *position, s32 direction, s32 shooter, u8 kind, s32 surface) {
    if (gRocketImpactCallback != 0) {
        gRocketImpactCallback((s32)position->x,
                   (s32)position->y,
                   (s32)position->z);
    }
    switch (kind) {
    case 1:
        explosion_hit_actors_once(position, direction, shooter, surface, 0x24);
        return;
    case 2:
        explosion_hit_actors_once(position, direction, shooter, surface, 0x25);
        return;
    case 3:
        explosion_hit_actors(position, direction, shooter, 0, surface, 0x16, 0x26, 0);
        return;
    default:
    case 0:
        explosion_hit_actors(position, direction, shooter, 0, surface, 0x16, 0x15, 0);
        return;
    }
}


void matrix_transform_offset(const f32 *, f32 *, s32); /* extern */

void rocket_get_muzzle_position(Actor *shooter, f32 *position) {
    s32 index;
    u8 type;

    type = shooter->id;
    if (type != 0x28) {
        if (type != 0x77) {
            index = 0;
        } else {
            index = 1;
        }
    } else {
        index = 2;
    }
    matrix_transform_offset((f32 *)&gRocketMuzzleOffsets[index].x, position,
                  (s32)&shooter->jointMatrices[gRocketMuzzleJoints[index]]);
}
void rocket_receive_event(u8 *rocket, u8 *event, u8 eventId) {
    s32 firstActor;
    RocketState *state;

    state = (RocketState *)((ModelEffect *)rocket + 1);
    if (eventId == 0x2D) {
        firstActor = ((EffectEvent *)event)->subject.address;
        if (firstActor == (s32)state->shooter) {
            state->shooter = (void *)((EffectEvent *)event)->unk_04.address;
            return;
        }
        if ((s32)state->shooter == ((EffectEvent *)event)->unk_04.address) {
            state->shooter = (void *)firstActor;
        }
    }
}
void rocket_launch_light_create(Vec3f *origin, u8 eventKey, s32 group) {
    LightSettings particle;
    Vec3i position;

    particle.flags = 3;
    particle.updateCallback = -1;
    particle.timer = (random_u32() % 5U) + 5;
    particle.callbackSet = 0;
    position.x = (s32)origin->x;
    position.y = (s32)origin->y;
    position.z = (s32)origin->z;
    light_effect_create(&particle, &position.x,
                   (random_u32(origin) % 11U) + 5,
                   0xFF, 0xFF, 0xFF, 0xFF, 0, 0, eventKey, group);
}
s32 rocket_can_hit_actor(Actor *arg0, Actor *arg1, s32 arg2, void **arg3);

void shot_filter_rocket(Actor *candidate, Actor *shooter, s32 *query) {
    rocket_can_hit_actor(candidate, shooter, *query, (void **)&query[1]);
}

void rocket_trace_through_water(void *, Vec3f *, Vec3f *, RocketTrace *, f32, s32, s32, s32,
                   s8, s32, Vec3f *, f32 *, RocketWaterHit *, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

s32 rocket_trace_path(RocketTrace *trace, Vec3f *muzzle, Vec3f *direction, Vec3f *aimStart, Vec3f *aimDirection,
                  void *shooter, s32 filterArg, Vec3f *waterPosition, f32 *waterDistance, RocketWaterHit *waterHit,
                      s32 excludedActors) {
    u8 again = 1;
    u8 hit = 0;
    f32 distance;

    if (aimStart != NULL && aimDirection != NULL) {
        trace->start = *aimStart;
        trace->direction = *aimDirection;
        rocket_trace_through_water(shooter, &trace->start, &trace->direction, trace, 0.0f, 0, 0, 1, 3, filterArg,
                                   waterPosition, waterDistance, waterHit, excludedActors);
        if (trace->hitType == 0) {
            if (muzzle->x != trace->start.x || muzzle->y != trace->start.y || muzzle->z != trace->start.z) {
                trace->start = *muzzle;
                trace->direction = *aimDirection;
            } else {
                again = 0;
            }
        } else if (muzzle->x != trace->start.x || muzzle->y != trace->start.y || muzzle->z != trace->start.z) {
            trace->start = *muzzle;
            trace->direction.x = trace->position.x - muzzle->x;
            trace->direction.y = trace->position.y - muzzle->y;
            trace->direction.z = trace->position.z - muzzle->z;
            if (vector_normalize(&trace->direction.x, &trace->direction.x, &trace->distance, NULL) == 0) {
                return 0;
            }
        }
    } else {
        trace->start = *muzzle;
        trace->direction = *direction;
    }
    if (again) {
        rocket_trace_through_water(shooter, &trace->start, &trace->direction, trace, 0.0f, 0, 1, 1, 3, filterArg,
                                   waterPosition, waterDistance, waterHit, excludedActors);
        if (trace->hitType != 0) {
            hit = 1;
        }
    }
    if (hit == 0) {
        distance = 5000.0f;
        trace->actor = 0;
        trace->distance = distance;
        trace->start = *muzzle;
        trace->direction = *((aimDirection != NULL) ? aimDirection : direction);
        trace->position.x = trace->start.x + trace->direction.x * distance;
        trace->position.y = trace->start.y + trace->direction.y * distance;
        trace->position.z = trace->start.z + trace->direction.z * distance;
        trace->normal = trace->position;
        trace->point = trace->position;
        trace->joint = 0;
        trace->priority = 0;
        trace->hitType = 0;
        trace->sphereIndex = 0;
        trace->placedObject = NULL;
        trace->surfaceFlags = 0;
    }
    return 1;
}

void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void rocket_trace_through_water(void *shooter, Vec3f *start, Vec3f *direction, RocketTrace *trace,
                   f32 maxDistance, s32 skipWorld, s32 skipActors, s32 skipJointSpheres,
                   s8 filterIndex, s32 filterArg, Vec3f *waterPosition,
                   f32 *waterDistance, RocketWaterHit *waterHit, s32 excludedActors) {
    f32 epsilon;
    Vec3f position;
    f32 distance;
    s32 again;

    distance = 0.0f;
    *waterDistance = 0.0f;
    position = *start;
    epsilon = 0.1f;
    do {
        shot_cast_ray(shooter, position.x, position.y, position.z,
                       direction->x, direction->y, direction->z, trace, maxDistance,
                       skipWorld, skipActors, skipJointSpheres, filterIndex, filterArg, excludedActors);
        distance += trace->distance;
        if (trace->placedObject != 0) {
            u8 *hit = trace->placedObject;
            if ((hit[0x4F] & 0x60) == 0x40) {
                position.x = trace->position.x + trace->direction.x * epsilon;
                position.y = trace->position.y + trace->direction.y * epsilon;
                position.z = trace->position.z + trace->direction.z * epsilon;
                *waterPosition = trace->position;
                *waterDistance = distance;
                distance += epsilon;
                waterHit->height = trace->position.y;
                waterHit->surface = trace->surface;
                waterHit->surfaceFlags = trace->surfaceFlags;
                waterHit->type = 7;
                waterHit->subtype = 3;
                waterHit->placedObject = hit;
                again = 1;
            } else {
                again = 0;
            }
        } else {
            again = 0;
        }
    } while (again != 0);
    trace->start = *start;
    trace->distance = distance;
}
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void rocket_launch_rumble(Actor *shooter) {
    RumbleEffectParams packet;

    if (shooter->camera != 0) {
        packet.flags = 1;
        packet.timer = (random_u32(shooter) & 7) + 0xD;
        packet.viewMask = 1 << shooter->camera->viewIndex;
        packet.strength = (random_u32(shooter) % 3U) + 6;
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
