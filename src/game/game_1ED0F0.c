#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1ED0F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

/* Start, middle and end of a path, then three attachment joints and points.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800AA930 = { 3.0f, 125.0f, 35.0f };
const Vec3f D_800AA93C = { 6.0f, -50.0f, 35.0f };
const Vec3f D_800AA948 = { 3.0f, 200.0f, 35.0f };
const u8 D_800AA954[3] = { 9, 4, 4 };
const Vec3f D_800AA958[3] = {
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
s32 rocket_can_hit_actor(Actor *arg0, Actor *arg1, s32 arg2, void **arg3) {
    u8 i;

    for (i = 0; i < arg2; i++) {
        if (arg0 == arg3[i]) {
            return 0;
        }
    }
    if (arg0 == arg1) {
        return 0;
    }
    if (arg0->interaction_state == 0) {
        return 0;
    }
    if (arg0->id == 0xFF) {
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
} Game1ED0F0Surface;

typedef struct Game1ED0F0Trace {
    s32 field00;
    f32 distance;
    Vec3f position;
    Vec3f position14;
    Vec3f position20;
    Vec3f start;
    Vec3f normal;
    Game1ED0F0Surface surface;
    s16 field56;
    u8 field58;
    u8 field59;
    u8 field5A;
    u8 pad5B;
    u8 *hit;
    s32 field60;
} Game1ED0F0Trace;

typedef struct Game1ED0F0TraceHit {
    f32 height;
    Game1ED0F0Surface surface;
    u8 pad16[2];
    s32 field18;
    u8 type, subtype;
    u8 pad1E[2];
    void *hit;
} Game1ED0F0TraceHit;

typedef struct Game1ED0F0Query {
    s32 flags;
    void *owner;
    void *partner;
    void *source;
} Game1ED0F0Query;

typedef struct {
    u8 pad00[0x40];
    Vec3f position;
} Game1ED0F0PositionTarget;

typedef struct {
    Game1ED0F0Trace trace;
    f32 lifetime;
    f32 speed;
    void *object;
    Game1ED0F0Query query;
    LightEffect *light;
    Game1ED0F0PositionTarget *positionTarget;
    void *unk88;
    void *unk8C;
    u16 sound;
    u8 kind;
    u8 pad93;
    f32 timer;
    Vec3f effectPosition;
    Game1ED0F0TraceHit effectData;
    u8 flags;
    u8 padC9[3];
    s32 filter;
} Game1ED0F0UpdateState;

void rocket_get_muzzle_position(Actor *arg0, f32 *arg1);
s32 rocket_trace_path(Game1ED0F0Trace *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3, Vec3f *arg4,
                  void *arg5, s32 arg6, Vec3f *arg7, f32 *arg8, Game1ED0F0TraceHit *arg9, s32 arg10);
s32 rocket_update_sound(void *arg0, s32 arg1, s32 *arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6);
f32 camera_get_view_yaw(s32);
f32 cosf(f32);
f32 sinf(f32);
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 shot_get_excluded_actors(void *, void *, void *, s8, s32);
void vector_to_yaw_pitch(Vec3f *, f32 *, f32 *);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);
void *func_151B8908(ModelEffect *);
void *func_151B8400(void *);
void *func_151B8668(s32, u8, s32);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
void *muzzle_flash_create(void *, u8, Vec3f *, Vec3f *, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void muzzle_flash_sprite_create(s32, s32, f32, Vec3f *, s32, u8, s32);
void rocket_launch_light_create(Vec3f *arg0, u8 arg1, s32 arg2);

void rocket_create(Actor *arg0, Actor *arg1, Game1ED0F0Query *arg2,
                   u8 arg3, u8 arg4, s32 group) {
    Game1ED0F0Trace trace;
    f32 traceDistance;
    Vec3f hitPosition;
    Game1ED0F0TraceHit hit;
    u8 hasTarget;
    Vec3f position;
    Vec3f direction;
    Vec3f targetPosition;
    Vec3f targetDirection;
    s32 handle;
    Vec3f *riderPosition;
    Camera *mount;

    traceDistance = 0.0f;
    if (gMultiplayer != 0) {
        if (arg0->jointMatrices != NULL) {
            rocket_get_muzzle_position(arg0, &position.x);
        } else {
            position.x = arg0->x_position;
            position.y = arg0->y_position + 65.0f;
            position.z = arg0->z_position;
        }
    } else {
        mount = arg0->camera;
        riderPosition = &arg0->extension->viewOrigin;
        if (mount != NULL) {
            if (arg0->parentIndexPlusOne != 0) {
                position.x = riderPosition->x;
                position.y = riderPosition->y + -13.0f;
                position.z = riderPosition->z;
            } else if (arg0->extension->firstPersonView != 0) {
                f32 angle;

                angle = camera_get_view_yaw(mount->viewIndex) * 0.017453292f;
                position.x = cosf(angle) * 25.0f + riderPosition->x;
                position.y = riderPosition->y;
                position.z = riderPosition->z - sinf(angle) * 25.0f;
            } else if (arg0->jointMatrices != NULL) {
                rocket_get_muzzle_position(arg0, &position.x);
            } else {
                position.x = arg0->x_position;
                position.y = arg0->y_position + 65.0f;
                position.z = arg0->z_position;
            }
        } else if (arg0->jointMatrices != NULL) {
            rocket_get_muzzle_position(arg0, &position.x);
        } else {
            position.x = arg0->x_position;
            position.y = arg0->y_position + 65.0f;
            position.z = arg0->z_position;
        }
    }
    if ((arg0->extension != NULL && arg0->extension->firstPersonView != 0) || arg1 != NULL) {
        Actor *source;
        Vec3f *sourcePosition;

        source = (arg1 != NULL) ? arg1 : arg0;
        hasTarget = 1;
        // RULE-EXCEPTION: once-used pointer, the reference materialises the address (addiu v1,v1,316 at 0x151C08A8) before the copy; reading source->extension->viewOrigin directly scores 2313
        sourcePosition = &source->extension->viewOrigin;
        targetPosition = *sourcePosition;
        targetDirection.x = source->extension->viewDirection.x;
        targetDirection.y = source->extension->viewDirection.y;
        targetDirection.z = source->extension->viewDirection.z;
    } else {
        Vec3f side;

        actor_get_aim_vectors(arg0, &direction, &side, NULL, 0.0f);
        hasTarget = 0;
        direction.x *= 0.001f;
        direction.y *= 0.001f;
        direction.z *= 0.001f;
    }
    if (gLevel == LEVEL_WMP_TANK) {
        handle = 0;
    } else {
        handle = shot_get_excluded_actors(hasTarget ? &targetPosition : &position,
                               hasTarget ? &targetDirection : &direction, arg0, 3, (s32)arg2);
    }
    if (rocket_trace_path(&trace, &position, hasTarget ? NULL : &direction,
                      hasTarget ? &targetPosition : NULL, hasTarget ? &targetDirection : NULL,
                      arg0, (s32)arg2, &hitPosition, &traceDistance, &hit, handle) != 0) {
        Game1ED0F0UpdateState state;
        ModelEffectParams spawn;
        ModelEffect *actor;
        Game1ED0F0UpdateState *actorState;

        state.filter = handle;
        state.light = NULL;
        state.trace = trace;
        state.positionTarget = NULL;
        spawn.unk_00 = 1.0f;
        spawn.unk_04 = 1.0f;
        spawn.unk_08 = 0.047000002f;
        spawn.unk_0C = 0.047000002f;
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
        state.object = arg0;
        state.query = *arg2;
        state.timer = traceDistance * 0.005f;
        state.effectPosition = hitPosition;
        // RULE-EXCEPTION: cast, the ternary goes through the word temp 0x58(sp) (sw at 0x151C0B78/0x151C0B80, lw at 0x151C0B88) before the sb; without it 2150, (s32) also scores 0
        state.flags = (u32)(traceDistance ? 1 : 0);
        state.effectData = hit;
        state.speed = 200.0f;
        spawn.velocity.x = state.trace.normal.x * 200.0f;
        spawn.velocity.y = state.trace.normal.y * 200.0f;
        spawn.velocity.z = state.trace.normal.z * 200.0f;
        vector_to_yaw_pitch(&spawn.velocity, &spawn.rotation.y, &spawn.rotation.x);
        spawn.rotation.z = 0.0f;
        spawn.rotationSpeed.x = 0.0f;
        spawn.rotationSpeed.y = 0.0f;
        spawn.rotationSpeed.z = 0.0f;
        state.kind = arg3;
        state.lifetime = state.trace.distance * 0.005f;
        spawn.visibility = 0;
        spawn.alpha = 0xFF;
        spawn.updateCallback = 0xA;
        spawn.updateCallback2 = 0;
        spawn.groundCallback = 0;
        spawn.unk_64 = 0;
        spawn.wallCallback = 0;
        spawn.expiredCallback = 0;
        spawn.unk_67 = 0;
        spawn.matrixCallback = 2;
        spawn.unk_6A = 2;
        spawn.actor = 0;
        spawn.actorKey = 0;
        spawn.fadeTime = 1;
        spawn.fadeRate = 0xFF;
        actor = model_effect_create(&spawn, 3, 0xFF, sizeof(state), arg4, group);
        if (actor != NULL) {
            LightSettings particle;
            Vec3i lightPosition;

            actorState = (Game1ED0F0UpdateState *)(actor + 1);
            memcpy(actorState, &state, sizeof(state));
            particle.flags = 2;
            particle.updateCallback = -1;
            particle.timer = 300;
            particle.callbackSet = 0;
            lightPosition.x = (s32)position.x;
            lightPosition.y = (s32)position.y;
            lightPosition.z = (s32)position.z;
            actorState->light = light_effect_create(
                &particle, &lightPosition.x, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg4, group);
            actorState->positionTarget = func_151B8908(actor);
            actorState->sound = sound_start_dynamic((random_u32() % 3U) + 0x2EE, (s16)position.x,
                                               (s16)position.y, (s16)position.z, 0x7530, 0x3E8,
                                               0x1F4, rocket_update_sound, (s32)actor, 0, 4, 0);
            actorState->unk88 = func_151B8400(actor);
            if (gViewLastIndex < 2 && gPlayerCountWithBots < 4) {
                actorState->unk8C = func_151B8668((s32)actor, arg4, group);
            } else {
                actorState->unk8C = NULL;
            }
        } else {
            if (state.light != NULL) {
                effect_destroy(state.light);
            }
            if (state.positionTarget != NULL) {
                effect_destroy(state.positionTarget);
            }
        }
        if (arg0->jointMatrices != NULL && (arg0->hiddenViews & 0xF) != 0xF) {
            if (arg0->id != 0x77 && arg0->id != 0x28) {
                Vec3f start;
                Vec3f middle;
                Vec3f end;
                f32 sizes[2];
                Vec3f outputStart;
                Vec3f outputEnd;
                f32 *inputPointers[2];
                f32 *outputPointers[2];

                start = D_800AA930;
                middle = D_800AA93C;
                end = D_800AA948;
                sizes[0] = random_fraction() * 10.0f + 25.0f;
                sizes[1] = random_fraction() * 1.0090001f + 2.013f;
                inputPointers[0] = &start.x;
                inputPointers[1] = &middle.x;
                outputPointers[0] = &outputStart.x;
                outputPointers[1] = &outputEnd.x;
                matrix_transform_offsets(inputPointers, outputPointers, (s32)&arg0->jointMatrices[9], 2);
                muzzle_flash_create(arg0, 9, &start, &end, sizes,
                              (random_u32() % 3U) + 8, (random_u32() % 56U) + 0xC8,
                              random_fraction() * 204.0f + 601.0f, (s32)&outputStart, 0xFF, 0,
                              -1, arg4, group);
                muzzle_flash_sprite_create((s16)((random_u32() % 3U) + 8),
                              ((random_u32() % 56U) + 0xC8) & 0xFF,
                              random_fraction() * 204.0f + 601.0f, &outputEnd, 0xFF, arg4, group);
                rocket_launch_light_create(&outputEnd, arg4, group);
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
    void *surface;
    u8 pad04[4];
    Vec3f position;
    u8 pad14[0x45];
    u8 status;
    u8 pad5A[0xA];
} Game1ED0F0Collision;

void explosion_play_sound(s32, f32, f32, f32, s32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void rocket_hit_actors(Vec3f *, s32, s32, u8, s32);
void explosion_create_in_air(void *, f32 *, s32, u8, s32);
void explosion_create_on_ground(void *, void *, void *, s32, u8, s32);
void surface_splash_create(void *, void *, s32, s32, s32);

s32 rocket_update(ModelEffect *arg0) {
    Game1ED0F0UpdateState *state;
    f32 scale;
    Vec3f delta;

    state = (Game1ED0F0UpdateState *)(arg0 + 1);
    if (state->lifetime < gFrameTimeStep) {
        scale = state->speed * state->lifetime;
    } else {
        scale = state->speed * gFrameTimeStep;
    }
    delta.x = state->trace.normal.x * scale;
    delta.y = state->trace.normal.y * scale;
    delta.z = state->trace.normal.z * scale;
    if (D_800E0930 != NULL) {
        Vec3f callbackHit;

        if (D_800E0930(&arg0->position, &delta, &callbackHit) != 0) {
            explosion_play_sound(0, callbackHit.x, callbackHit.y, callbackHit.z, 0);
            rocket_hit_actors(&callbackHit, (s32)&state->trace.normal, (s32)state->object, state->kind, 0);
            explosion_create_in_air(&callbackHit, &state->trace.normal.x, (u8)!(state->flags & 1),
                          arg0->unk_0C, arg0->link.group);
            return 0;
        }
    }
    if (scale != 0) {
        Game1ED0F0Collision hit;

        shot_cast_ray(state->object, arg0->position.x, arg0->position.y, arg0->position.z,
                      delta.x, delta.y, delta.z, &hit, scale, 1, 0, 1, 3,
                      (s32)&state->query, state->filter);
        if (hit.status >= 2) {
            explosion_play_sound(1, hit.position.x, hit.position.y, hit.position.z, 0);
            rocket_hit_actors(&hit.position, (s32)&state->trace.normal, (s32)state->object, state->kind, 0);
            explosion_create_on_actor(&hit.position, hit.surface, (u8)!(state->flags & 1),
                          arg0->unk_0C, arg0->link.group);
            return 0;
        }
    }
    arg0->position.x += arg0->velocity.x * gFrameTimeStep;
    arg0->position.y += arg0->velocity.y * gFrameTimeStep;
    arg0->position.z += arg0->velocity.z * gFrameTimeStep;
    if (state->flags & 1) {
        scale = state->timer;
        if (scale > 0.0f) {
            state->timer = scale - gFrameTimeStep;
            if (state->timer <= 0.0f) {
                surface_splash_create(&state->effectPosition, &state->effectData, 2, arg0->unk_0C, arg0->link.group);
            }
        }
    }
    state->lifetime -= gFrameTimeStep;
    if (state->lifetime <= 0.0f) {
        if (state->trace.field59 == 1) {
            explosion_play_sound(0, state->trace.position.x, state->trace.position.y, state->trace.position.z, 0);
            rocket_hit_actors(&state->trace.position, (s32)&state->trace.normal, (s32)state->object, state->kind,
                          (s32)&state->trace.surface);
            explosion_create_on_ground(&state->trace.surface, &state->trace.position, &arg0->velocity,
                          (u8)!(state->flags & 1), arg0->unk_0C, arg0->link.group);
        }
        return 0;
    }
    if (state->light != NULL) {
        LightEffect *light = state->light;

        light->light->position[0] = arg0->position.x;
        light->light->position[1] = arg0->position.y;
        light->light->position[2] = arg0->position.z;
    }
    if (state->positionTarget != NULL) {
        state->positionTarget->position = arg0->position;
    }
    return 1;
}
void sound_stop_dynamic(s32 (*)(void *, s32, s32 *, s32, s32, s32, s16 *), s32, s32);

typedef struct { u8 pad0[0x110]; s32 unk110; } Game1ED0F0Obj88;
typedef struct { u8 pad0[0x80]; void *unk80; void *unk84; Game1ED0F0Obj88 *unk88; void *unk8C; } Game1ED0F0Sub170;
void rocket_release(ModelEffect *owner) {
    Game1ED0F0Sub170 *sub = (Game1ED0F0Sub170 *)(owner + 1);

    if (sub->unk80 != NULL) {
        effect_destroy(sub->unk80);
    }
    if (sub->unk84 != NULL) {
        effect_destroy(sub->unk84);
    }
    if (sub->unk88 != NULL) {
        s32 *p = &sub->unk88->unk110;

        *p = 0;
    }
    if (sub->unk8C != NULL) {
        effect_destroy(sub->unk8C);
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

void rocket_hit_actors(Vec3f *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    if (D_800E0934 != 0) {
        D_800E0934((s32)arg0->x,
                   (s32)arg0->y,
                   (s32)arg0->z);
    }
    switch (arg3) {
    case 1:
        explosion_hit_actors_once(arg0, arg1, arg2, arg4, 0x24);
        return;
    case 2:
        explosion_hit_actors_once(arg0, arg1, arg2, arg4, 0x25);
        return;
    case 3:
        explosion_hit_actors(arg0, arg1, arg2, 0, arg4, 0x16, 0x26, 0);
        return;
    default:
    case 0:
        explosion_hit_actors(arg0, arg1, arg2, 0, arg4, 0x16, 0x15, 0);
        return;
    }
}


void matrix_transform_offset(const f32 *, f32 *, s32); /* extern */

void rocket_get_muzzle_position(Actor *arg0, f32 *arg1) {
    s32 index;
    u8 type;

    type = arg0->id;
    if (type != 0x28) {
        if (type != 0x77) {
            index = 0;
        } else {
            index = 1;
        }
    } else {
        index = 2;
    }
    matrix_transform_offset((f32 *)&D_800AA958[index].x, arg1,
                  (s32)&arg0->jointMatrices[D_800AA954[index]]);
}
void rocket_receive_event(u8 *arg0, u8 *arg1, u8 arg2) {
    s32 temp_v1;
    Game1ED0F0UpdateState *temp_v0;

    temp_v0 = (Game1ED0F0UpdateState *)((ModelEffect *)arg0 + 1);
    if (arg2 == 0x2D) {
        temp_v1 = ((EffectEvent *)arg1)->subject.address;
        if (temp_v1 == (s32)temp_v0->object) {
            temp_v0->object = (void *)((EffectEvent *)arg1)->unk_04.address;
            return;
        }
        if ((s32)temp_v0->object == ((EffectEvent *)arg1)->unk_04.address) {
            temp_v0->object = (void *)temp_v1;
        }
    }
}
void rocket_launch_light_create(Vec3f *arg0, u8 arg1, s32 group) {
    LightSettings particle;
    Vec3i position;

    particle.flags = 3;
    particle.updateCallback = -1;
    particle.timer = (random_u32() % 5U) + 5;
    particle.callbackSet = 0;
    position.x = (s32)arg0->x;
    position.y = (s32)arg0->y;
    position.z = (s32)arg0->z;
    light_effect_create(&particle, &position.x,
                   (random_u32(arg0) % 11U) + 5,
                   0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg1, group);
}
s32 rocket_can_hit_actor(Actor *arg0, Actor *arg1, s32 arg2, void **arg3);

void shot_filter_rocket(Actor *arg0, Actor *arg1, s32 *arg2) {
    rocket_can_hit_actor(arg0, arg1, *arg2, (void **)&arg2[1]);
}

void rocket_trace_through_water(void *, Vec3f *, Vec3f *, Game1ED0F0Trace *, f32, s32, s32, s32,
                   s8, s32, Vec3f *, f32 *, Game1ED0F0TraceHit *, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

s32 rocket_trace_path(Game1ED0F0Trace *arg0, Vec3f *arg1, Vec3f *arg2, Vec3f *arg3, Vec3f *arg4,
                  void *arg5, s32 arg6, Vec3f *arg7, f32 *arg8, Game1ED0F0TraceHit *arg9, s32 arg10) {
    u8 again = 1;
    u8 hit = 0;
    f32 distance;

    if (arg3 != NULL && arg4 != NULL) {
        arg0->start = *arg3;
        arg0->normal = *arg4;
        rocket_trace_through_water(arg5, &arg0->start, &arg0->normal, arg0, 0.0f, 0, 0, 1, 3, arg6, arg7, arg8, arg9, arg10);
        if (arg0->field59 == 0) {
            if (arg1->x != arg0->start.x || arg1->y != arg0->start.y || arg1->z != arg0->start.z) {
                arg0->start = *arg1;
                arg0->normal = *arg4;
            } else {
                again = 0;
            }
        } else if (arg1->x != arg0->start.x || arg1->y != arg0->start.y || arg1->z != arg0->start.z) {
            arg0->start = *arg1;
            arg0->normal.x = arg0->position.x - arg1->x;
            arg0->normal.y = arg0->position.y - arg1->y;
            arg0->normal.z = arg0->position.z - arg1->z;
            if (vector_normalize(&arg0->normal.x, &arg0->normal.x, &arg0->distance, NULL) == 0) {
                return 0;
            }
        }
    } else {
        arg0->start = *arg1;
        arg0->normal = *arg2;
    }
    if (again) {
        rocket_trace_through_water(arg5, &arg0->start, &arg0->normal, arg0, 0.0f, 0, 1, 1, 3, arg6, arg7, arg8, arg9, arg10);
        if (arg0->field59 != 0) {
            hit = 1;
        }
    }
    if (hit == 0) {
        distance = 5000.0f;
        arg0->field00 = 0;
        arg0->distance = distance;
        arg0->start = *arg1;
        arg0->normal = *((arg4 != NULL) ? arg4 : arg2);
        arg0->position.x = arg0->start.x + arg0->normal.x * distance;
        arg0->position.y = arg0->start.y + arg0->normal.y * distance;
        arg0->position.z = arg0->start.z + arg0->normal.z * distance;
        arg0->position14 = arg0->position;
        arg0->position20 = arg0->position;
        arg0->field56 = 0;
        arg0->field58 = 0;
        arg0->field59 = 0;
        arg0->field5A = 0;
        arg0->hit = NULL;
        arg0->field60 = 0;
    }
    return 1;
}

void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void rocket_trace_through_water(void *arg0, Vec3f *arg1, Vec3f *arg2, Game1ED0F0Trace *arg3,
                   f32 arg4, s32 arg5, s32 arg6, s32 arg7,
                   s8 arg8, s32 arg9, Vec3f *arg10,
                   f32 *arg11, Game1ED0F0TraceHit *arg12, s32 arg13) {
    f32 epsilon;
    Vec3f position;
    f32 distance;
    s32 again;

    distance = 0.0f;
    *arg11 = 0.0f;
    position = *arg1;
    epsilon = 0.1f;
    do {
        shot_cast_ray(arg0, position.x, position.y, position.z,
                       arg2->x, arg2->y, arg2->z, arg3, arg4,
                       arg5, arg6, arg7, arg8, arg9, arg13);
        distance += arg3->distance;
        if (arg3->hit != 0) {
            u8 *hit = arg3->hit;
            if ((hit[0x4F] & 0x60) == 0x40) {
                position.x = arg3->position.x + arg3->normal.x * epsilon;
                position.y = arg3->position.y + arg3->normal.y * epsilon;
                position.z = arg3->position.z + arg3->normal.z * epsilon;
                *arg10 = arg3->position;
                *arg11 = distance;
                distance += epsilon;
                arg12->height = arg3->position.y;
                arg12->surface = arg3->surface;
                arg12->field18 = arg3->field60;
                arg12->type = 7;
                arg12->subtype = 3;
                arg12->hit = hit;
                again = 1;
            } else {
                again = 0;
            }
        } else {
            again = 0;
        }
    } while (again != 0);
    arg3->start = *arg1;
    arg3->distance = distance;
}
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);

void rocket_launch_rumble(Actor *arg0) {
    Game205C90EffectParams packet;

    if (arg0->camera != 0) {
        packet.flags = 1;
        packet.timer = (random_u32(arg0) & 7) + 0xD;
        packet.viewMask = 1 << arg0->camera->viewIndex;
        packet.strength = (random_u32(arg0) % 3U) + 6;
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
