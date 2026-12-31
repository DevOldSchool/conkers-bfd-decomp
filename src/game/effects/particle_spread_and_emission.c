#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_objects.h"

/*
 * Reviewed source unit: src/game/effects/particle_spread_and_emission.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_descriptor_groups.md
 */

/* Five red, green and blue colours; particle_color_from_palette picks one at random for a particle.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gFadingBeamPalette[15] = { 222, 162, 42, 56, 136, 204, 151, 193, 42, 189, 36, 9, 176, 170, 142 };

f32 vec3f_dot(Vec3f *, Vec3f *);                  /* extern */
s32 triangle_get_normal(void *, void *, void *, void *);  /* extern */
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);      /* extern */

typedef struct ParticleCone {
    u8 flags;               // 1: the normal has its length, 2: the tangents are made, 4: they have length 1
    u8 unk_01[3];
    Vec3f normal;           // of length 1000
    Vec3f tangent0;
    Vec3f tangent1;
    f32 spread;
} ParticleCone;

void particle_cone_from_surface(s32 surface, u8 *cone) {

    ((ParticleCone *)cone)->flags = 2;
    ((ParticleCone *)cone)->spread = (f32) ((ParticleSurfaceEmitter *)surface)->spread;
    if ((triangle_get_normal(&((ParticleSurfaceEmitter *)surface)->triangle,
                             &((ParticleCone *)cone)->tangent0,
                             &((ParticleCone *)cone)->tangent1,
                             &((ParticleCone *)cone)->normal) != 0) &&
        (vec3f_dot(&((ParticleCone *)cone)->normal, &((ParticleSurfaceEmitter *)surface)->axis) < 0.0f)) {
        ((ParticleCone *)cone)->normal.x = (f32) -((ParticleCone *)cone)->normal.x;
        ((ParticleCone *)cone)->normal.y = (f32) -((ParticleCone *)cone)->normal.y;
        ((ParticleCone *)cone)->normal.z = (f32) -((ParticleCone *)cone)->normal.z;
    }
}
s32 vector_get_perpendiculars(void *, void *, void *);

s32 particle_cone_normalize(void *cone) {
    f32 *normal;
    f32 *firstTangent;
    f32 *secondTangent;
    s32 flags;

    flags = ((ParticleCone *)cone)->flags;
    normal = &((ParticleCone *)cone)->normal.x;
    if (!(flags & 1)) {
        if (vector_normalize(normal, normal, 0, 0) == 0) {
            return 0;
        }
        ((ParticleCone *)cone)->flags |= 1;
        ((ParticleCone *)cone)->normal.x *= 1000.0f;
        flags = ((ParticleCone *)cone)->flags;
        ((ParticleCone *)cone)->normal.y *= 1000.0f;
        ((ParticleCone *)cone)->normal.z *= 1000.0f;
    }
    if (!(flags & 2)) {
        if ((flags = vector_get_perpendiculars(&((ParticleCone *)cone)->normal, &((ParticleCone *)cone)->tangent0,
                          &((ParticleCone *)cone)->tangent1)) == 0) {
            return 0;
        }
        ((ParticleCone *)cone)->flags |= 6;
        flags = ((ParticleCone *)cone)->flags;
    }
    firstTangent = &((ParticleCone *)cone)->tangent0.x;
    if (!(flags & 4)) {
        if (vector_normalize(firstTangent, firstTangent, 0, 0) == 0) {
            return 0;
        }
        secondTangent = &((ParticleCone *)cone)->tangent1.x;
        if (vector_normalize(secondTangent, secondTangent, 0, 0) == 0) {
            return 0;
        }
        ((ParticleCone *)cone)->flags |= 4;
    }
    return 1;
}
f32 random_fraction(void);

void particle_cone_random_direction(ParticleCone *cone, f32 speedFactor, f32 *velocity) {
    f32 second;
    f32 first;

    math_polar_to_xy((s16)(random_u32() & 0xFF), cone->spread * random_fraction(), &first, &second);
    velocity[0] = ((cone->tangent0.x * first + cone->tangent1.x * second) + cone->normal.x) * speedFactor;
    velocity[1] = ((cone->tangent0.y * first + cone->tangent1.y * second) + cone->normal.y) * speedFactor;
    velocity[2] = ((cone->tangent0.z * first + cone->tangent1.z * second) + cone->normal.z) * speedFactor;
}

void particle_stream_emit_by_vector(Vec3f *, Vec3f *, f32, f32, s32, f32, f32, f32, f32,
                  s16, s16, s16, s16, s16, s16, s8, u8, s32);

void particle_streams_emit_in_cone(ParticleSpreadConfig *config, Vec3f *base,
                   Vec3f *axis0, Vec3f *axis1,
                   f32 spread, u8 eventKey, s32 group) {
    s32 count;
    Vec3f velocity;
    struct { f32 first, second; } cone;
    f32 speed;

    base->x *= 1000.0f;
    base->y *= 1000.0f;
    base->z *= 1000.0f;
    count = (random_u32() % ((u32)config->streamCountRange + 1)) + config->streamCountBase;
    while (count != 0) {
        speed = random_fraction() * config->speedRange + config->speedBase;
        math_polar_to_xy((s16)(random_u32() & 0xFF), random_fraction() * spread, &cone.first, &cone.second);
        velocity.x = (axis0->x * cone.first + axis1->x * cone.second + base->x) * speed;
        velocity.y = (axis0->y * cone.first + axis1->y * cone.second + base->y) * speed;
        velocity.z = (axis0->z * cone.first + axis1->z * cone.second + base->z) * speed;
        particle_stream_emit_by_vector(&config->position, &velocity,
            random_fraction() * config->sizeRange + config->sizeBase,
            random_fraction() * config->growthRange + config->growthBase,
            (random_u32() % ((u32)config->countRange + 1)) + config->countBase,
            config->scatterRadius, config->damping, config->gravityBase, config->gravityRange,
            config->lifeBase, config->lifeRange, config->alphaBase, config->alphaRange,
            config->fadeSteps, config->trackSteps, config->callbackIndex, eventKey, group);
        count--;
    }
}



void particle_streams_emit_about_axis(ParticleEmitter *emitter, u8 eventKey, s32 group) {
    Vec3f axis0;
    Vec3f axis1;

    if (vector_get_perpendiculars(&emitter->axis, &axis0, &axis1) != 0) {
        particle_streams_emit_in_cone(&emitter->config, &emitter->axis, &axis0, &axis1,
                      emitter->spread,
                      eventKey, group);
    }
}
void particle_streams_emit_from_triangle(ParticleSurfaceEmitter *emitter, u8 eventKey, s32 group) {
    struct {
        f32 inverseNormalLength;
        f32 normalLength;
        Vec3f third;
        f32 inverseEdgeLength;
        f32 edgeLength;
        Vec3f second;
        f32 inverseTangentLength;
        f32 tangentLength;
        Vec3f first;
    } locals;

    if (triangle_get_normal(emitter->triangle.values, &locals.first, &locals.second, &locals.third)) {
        vector_normalize(&locals.first.x, &locals.first.x, &locals.tangentLength, &locals.inverseTangentLength);
        vector_normalize(&locals.second.x, &locals.second.x, &locals.edgeLength, &locals.inverseEdgeLength);
        vector_normalize(&locals.third.x, &locals.third.x, &locals.normalLength, &locals.inverseNormalLength);
        if (vec3f_dot(&locals.third, &emitter->axis) < 0.0f) {
            locals.third.x = -locals.third.x;
            locals.third.y = -locals.third.y;
            locals.third.z = -locals.third.z;
        }
        particle_streams_emit_in_cone(
            &emitter->config,
            &locals.third,
            &locals.first,
            &locals.second,
            emitter->spread,
            eventKey,
            group);
    }
}
typedef struct {
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 streamCountBase;
    s32 streamCountRange;
    Vec3f position;
    f32 speedBase;
    f32 speedRange;
    f32 sizeBase;
    f32 sizeRange;
    f32 growthBase;
    f32 growthRange;
    s32 countBase;
    s32 countRange;
    f32 scatterRadius;
    f32 damping;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 alphaBase;
    s16 alphaRange;
    s16 fadeSteps;
    s16 trackSteps;
    s8 callbackIndex;
} ParticleAngleSpread;

void particle_stream_emit_by_angles(s32, s16, s16, f32, f32, f32, s32, f32, f32, f32,
                    f32, s16, s16, s16, s16, s16, s16, s8, u8, s32);

void particle_spread_create(s16 *settings, u8 eventKey, s32 group) {
    ParticleAngleSpread *config;
    s32 streamCount;

    config = (ParticleAngleSpread *)settings;
    streamCount = (random_u32() % (u32)(config->streamCountRange + 1)) + config->streamCountBase;
    while (streamCount != 0) {
        particle_stream_emit_by_angles((s32)&config->position,
            (s16)((random_u32() % (u32)(config->yawRange + 1)) + config->yawBase),
            (s16)((random_u32() % (u32)(config->pitchRange + 1)) + config->pitchBase),
            (random_fraction() * config->speedRange) + config->speedBase,
            (random_fraction() * config->sizeRange) + config->sizeBase,
            (random_fraction() * config->growthRange) + config->growthBase,
            (random_u32() % (u32)(config->countRange + 1)) + config->countBase,
            config->scatterRadius, config->damping, config->gravityBase, config->gravityRange,
            config->lifeBase, config->lifeRange, config->alphaBase,
            config->alphaRange, config->fadeSteps, config->trackSteps,
            config->callbackIndex, eventKey, group);
        streamCount--;
    }
}
void particle_cone_from_surface(s32, u8 *);
typedef struct LiquidDropEmission {
    Vec3f position;
    s16 countBase;
    s16 countRange;
    f32 directionBase;
    f32 directionRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 gravityBase;
    f32 gravityRange;
    u8 alphaBase;
    u8 alphaRange;
    u8 unk_26[2];
    f32 sizeBase;
    f32 sizeRange;
    u8 unk_30;
    u8 kind;
    u8 unk_32[2];
    f32 landingChance;
    u8 wobble;
    u8 unk_39[3];
    f32 bounceChance;
} LiquidDropEmission;
void liquid_drop_emit_in_cone(void *, LiquidDropEmission *, s32, u8, s32);

void liquid_drop_emit_from_surface(s32 surface, LiquidDropEmission *config, s32 ground, u8 eventKey, s32 group) {
    u8 coneBuffer[0x30];

    particle_cone_from_surface(surface, coneBuffer + 4);
    liquid_drop_emit_in_cone(coneBuffer + 4, config, ground, eventKey, group);
}

void particle_cone_random_direction(ParticleCone *, f32, f32 *);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

void liquid_drop_emit_in_cone(void *cone, LiquidDropEmission *config, s32 ground, u8 eventKey, s32 group) {
    s32 count;
    f32 direction[3];

    if (particle_cone_normalize(cone) != 0) {
        count = (random_u32() % (u32)(config->countRange + 1)) + config->countBase;
        if (count != 0) {
            do {
                particle_cone_random_direction(cone,
                    random_fraction() * config->directionRange + config->directionBase,
                    direction);
                liquid_drop_create(&config->position.x, direction, config->kind,
                    random_fraction() * config->gravityRange + config->gravityBase,
                    (random_u32() % (u32)(config->lifeRange + 1)) + config->lifeBase,
                    (random_u32() % (u32)(config->alphaRange + 1)) + config->alphaBase,
                    random_fraction() * config->sizeRange + config->sizeBase,
                    random_fraction() < config->landingChance,
                    1.4f, 1.4f, 1, (void *)ground, config->wobble,
                    random_fraction() < config->bounceChance, eventKey, group);
                count--;
            } while (count != 0);
        }
    }
}

void math_spherical_to_vector(s16, s16, f32, void *);

void liquid_drop_emit(s16 *angles, LiquidDropEmission *config, s32 ground, u8 eventKey, s32 group) {
    s32 count;
    Vec3f direction;

    count = (random_u32() % (u32)(config->countRange + 1)) + config->countBase;
    if (count != 0) {
        do {
            math_spherical_to_vector(
                (s16)(angles[0] + (random_u32() % (u32)(angles[1] + 1))),
                (s16)(angles[2] + (random_u32() % (u32)(angles[3] + 1))),
                random_fraction() * config->directionRange + config->directionBase,
                &direction);
            liquid_drop_create(&config->position.x, &direction.x, config->kind,
                random_fraction() * config->gravityRange + config->gravityBase,
                config->lifeBase + (random_u32() % (u32)(config->lifeRange + 1)),
                config->alphaBase + (random_u32() % (u32)(config->alphaRange + 1)),
                random_fraction() * config->sizeRange + config->sizeBase,
                random_fraction() < config->landingChance,
                1.4f, 1.4f, 1, (void *)ground, config->wobble,
                random_fraction() < config->bounceChance, eventKey, group);
            count--;
        } while (count != 0);
    }
}
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct GroundModelBurst {
    s32 countBase, countRange;
    f32 position[3];
    f32 speedBase, speedRange;
    f32 gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange;
    f32 spinRange;
    s32 ground;
    f32 groundChance;
    f32 bounceBase, bounceRange;
    f32 groundOffsetFactor;
    s32 *models;
    f32 *scales;
    u32 modelCount;
    f32 radius;
    u8 flags;
    u8 groundCallback;
    u32 payloadSize;
    void *payload;
} GroundModelBurst;

void model_effect_emit_with_ground(GroundModelBurst *burst, s16 *angles, u8 eventKey, s32 group) {
    u8 *result;
    ModelEffectParams particle;
    s32 count;
    s16 yaw;
    s16 pitch;

    particle.scale.x = 1.0f;
    particle.scale.y = 1.0f;
    particle.scale.z = 1.0f;
    particle.rotationSpeed.y = 0.0f;
    particle.flags = ((burst->flags & 1) ? 0x800 : 0) | 0x21E8 | 1 | 0x10000;
    particle.callbackSet = 0;
    particle.visibility = 0;
    particle.alpha = 0xFF;
    particle.updateCallback2 = 0;
    particle.secondListCallback = 0;
    particle.wallCallback = 0;
    particle.expiredCallback = 0;
    particle.impactCallback = 0;
    particle.matrixCallback = 2;
    particle.drawCallback = -1;
    particle.lightMode = 0;
    particle.actor = 0;
    particle.actorKey = 0;
    particle.fadeTime = 0xC;
    particle.fadeRate = 0x15;
    particle.soundHandle = 0;
    count = (random_u32() % (burst->countRange + 1)) + burst->countBase;
    if (count != 0) {
        do {
            yaw = angles[0] + random_u32() % (angles[1] + 1);
            pitch = angles[2] + random_u32() % (angles[3] + 1);
            if (random_fraction() < burst->groundChance) {
                particle.updateCallback = 0xD;
                particle.groundCallback = burst->groundCallback;
            } else {
                particle.updateCallback = 8;
                particle.groundCallback = 0;
            }
            particle.bounce = random_fraction() * burst->bounceRange + burst->bounceBase;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            math_spherical_to_vector(yaw, pitch, random_fraction() * burst->speedRange + burst->speedBase,
                                     &particle.velocity.x);
            particle.rotationSpeed.x = random_fraction() * (burst->spinRange + burst->spinRange) - burst->spinRange;
            particle.rotationSpeed.z = random_fraction() * (burst->spinRange + burst->spinRange) - burst->spinRange;
            particle.gravity = random_fraction() * burst->gravityRange + burst->gravityBase;
            particle.timer = (random_u32() % (burst->lifeRange + 1)) + burst->lifeBase;
            math_spherical_to_vector(yaw, pitch, burst->radius, &particle.position.x);
            particle.position.x += burst->position[0];
            particle.position.y += burst->position[1];
            particle.position.z += burst->position[2];
            {
                s32 index;

                index = random_u32() % burst->modelCount;
                particle.modelIndex = burst->models[index];
                particle.yScale = (burst->sizeBase + random_fraction() * burst->sizeRange) * burst->scales[index];
                particle.xzScale = particle.yScale;
                particle.groundOffset = burst->groundOffsetFactor * particle.xzScale;
                result = model_effect_create_with_params(&particle, (burst->flags & 1) ? 3 : 0, 0xFF, burst->ground,
                    burst->payloadSize, eventKey, group);
                if ((s32)burst->payloadSize > 0 && result != NULL) {
                    memcpy(result + 0x170, burst->payload, burst->payloadSize);
                }
            }
            count--;
        } while (count != 0);
    }
}
void *memory_alloc(s32, s32, s32, s32);

void model_effect_emit_each(ModelListBurst *burst, const s32 *models, const f32 *scales, s32 modelCount,
                            void *payload, u32 payloadSize, u8 callbackSet, u8 arg7,
                            s8 drawCallback, s32 ground, f32 radius, u8 arg11, u8 arg12, u8 eventKey, s32 group) {
    s32 j;
    ModelEffectParams desc;
    u8 *used;
    u8 *result;
    s32 i;
    s32 done;
    s32 count;
    s32 remaining;
    s16 yaw;
    s16 pitch;

    used = memory_alloc(modelCount, 2, 2, 1);
    if (used == NULL) {
        return;
    }
    for (j = 0; j < modelCount; j++) {
        used[j] = 0;
    }
    {
        s32 flagA;
        s32 flagB;
        s32 flagC;

        remaining = modelCount;
        desc.groundOffset = 1.0f;
        desc.scale.x = 1.0f;
        desc.scale.y = 1.0f;
        desc.scale.z = 1.0f;
        desc.bounce = 0.56100005f;
        desc.rotationSpeed.y = 0.0f;
        flagA = arg11 ? 0x4000 : 0;
        // RULE-EXCEPTION: layout, flagB, flagC and the flags store must share a line; split, lui $at,0x1 at 0x15150904 drops into the beqz delay slot at 0x15150908 (120 split, 120 with any two of the three joined)
        flagB = arg7 ? 0x80 : 0; flagC = arg12 ? 0x100000 : 0; desc.flags = flagC | 0x68 | flagB | (1 << 13) | (1 << 12) | (1 << 11) | (1 << 8) | 0x10000 | flagA;
        count = random_u32() % (burst->countRange + 1) + burst->countBase;
        if (modelCount < count) {
            count = modelCount;
        }
    }
    desc.callbackSet = callbackSet;
    desc.visibility = 0;
    desc.alpha = 0xFF;
    desc.updateCallback2 = 0;
    desc.secondListCallback = 0;
    desc.wallCallback = 0;
    desc.expiredCallback = 0;
    desc.impactCallback = 0;
    desc.matrixCallback = 2;
    desc.lightMode = 0;
    desc.actor = 0;
    desc.actorKey = 0;
    desc.fadeTime = 0xC;
    desc.fadeRate = 0x15;
    desc.drawCallback = drawCallback;
    while (count != 0) {
        yaw = random_u32() % (burst->yawRange + 1) + burst->yawBase;
        pitch = random_u32() % (burst->pitchRange + 1) + burst->pitchBase;
        math_spherical_to_vector(yaw, pitch, random_fraction() * burst->speedRange + burst->speedBase,
                                 &desc.velocity.x);
        math_spherical_to_vector(yaw, pitch, radius, &desc.position.x);
        desc.position.x += burst->position.x;
        desc.position.y += burst->position.y;
        desc.position.z += burst->position.z;
        desc.rotation.x = random_fraction() * 360.0f;
        desc.rotation.y = random_fraction() * 360.0f;
        desc.rotation.z = random_fraction() * 360.0f;
        desc.rotationSpeed.x = random_fraction() * (burst->spinRange + burst->spinRange) - burst->spinRange;
        desc.rotationSpeed.z = random_fraction() * (burst->spinRange + burst->spinRange) - burst->spinRange;
        desc.gravity = random_fraction() * burst->gravityRange + burst->gravityBase;
        desc.timer = random_u32() % (burst->lifeRange + 1) + burst->lifeBase;
        {
            s32 skip;

            skip = random_u32() % remaining;
            i = 0;
            done = 0;

            do {
                while (used[i] != 0) {
                    i++;
                }
                if (skip != 0) {
                    skip--;
                    i++;
                    if (i >= modelCount) {
                        i = 0;
                    }
                } else {
                    done = 1;
                }
            } while (done == 0);
            desc.modelIndex = models[i];
            desc.xzScale = desc.yScale = (burst->sizeBase + random_fraction() * burst->sizeRange) * scales[i];
            remaining--;
            used[i] = 1;
        }
        if (random_fraction() < burst->chance) {
            desc.flags |= 1;
            desc.groundCallback = burst->groundCallback;
            desc.updateCallback = 0xD;
        } else {
            desc.flags &= ~1;
            desc.groundCallback = 0;
            desc.updateCallback = 8;
        }
        result = model_effect_create_with_params(&desc, 3, 0xFF, ground, payloadSize, eventKey, group);
        if (payload != NULL && result != NULL) {
            memcpy(result + 0x170, payload, payloadSize);
        }
        count--;
    }
}
typedef struct LiquidSplatRays {
    s32 countBase, countRange;
    Vec3f origin;
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 maxDistance;
    f32 sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    u8 kind;
} LiquidSplatRays;
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void math_spherical_to_vector(s16, s16, f32, void *);
s32 placed_object_allows_surface_mark(s32);
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

void liquid_splat_emit_by_rays(LiquidSplatRays *rays, u8 eventKey, s32 group) {
    s32 count;
    Vec3f direction;
    s16 triangle[9];
    Vec3f point;
    f32 distance;
    s32 surface;

    count = (random_u32() % (u32)(rays->countRange + 1)) + rays->countBase;
    if (count != 0) {
        do {
            math_spherical_to_vector((s16)((random_u32() % (u32)(rays->angleRange + 1)) + rays->angleBase),
                (s16)((random_u32() % (u32)(rays->pitchRange + 1)) + rays->pitchBase),
                100.0f, &direction);
            if (collision_cast_ray(rays->origin.x, rays->origin.y, rays->origin.z,
                    direction.x, direction.y, direction.z, 0, triangle,
                    &point.x, &point.y, &point.z, &distance, &surface, 0, 0.0f) != 0 &&
                placed_object_allows_surface_mark(surface) != 0 && distance < rays->maxDistance) {
                liquid_splat_create(rays->kind, random_fraction() * rays->sizeRange + rays->sizeBase,
                    (random_u32() % 156U) + 100, triangle, &point.x,
                    (random_u32() % (u32)(rays->lifeRange + 1)) + rays->lifeBase,
                    1, 1, 1, eventKey, group);
            }
            count--;
        } while (count != 0);
    }
}

void math_spherical_to_vector(s16, s16, f32, void *);
void *display_list_debris_create(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, f32, u8, s16, u8, s32, u8, s32);

void display_list_debris_emit(ParticleBurstConfig *config, u8 alternate, u8 eventKey, s32 group) {
    Vec3f spin;
    f32 width;
    s32 count;
    Vec3f angles;
    Vec3f velocity;

    width = config->spin + config->spin;
    spin.y = 0.0f;
    count = (random_u32() % (u32)(config->countRange + 1)) + config->countBase;
    if (count != 0) {
        do {
            angles.x = random_fraction() * 360.0f;
            angles.y = random_fraction() * 360.0f;
            angles.z = random_fraction() * 360.0f;
            math_spherical_to_vector(
                (s16)((random_u32() % (u32)(config->angleRange + 1)) + config->angleBase),
                (s16)((random_u32() % (u32)(config->pitchRange + 1)) + config->pitchBase),
                random_fraction() * config->speedRange + config->speedBase,
                &velocity);
            spin.x = random_fraction() * width - config->spin;
            spin.z = random_fraction() * width - config->spin;
            display_list_debris_create(&config->position, &angles,
                random_fraction() * config->scaleRange + config->scaleBase,
                &velocity, &spin,
                random_fraction() * config->gravityRange + config->gravityBase,
                config->damping, config->kind,
                (random_u32() % (u32)(config->lifeRange + 1)) + config->lifeBase,
                alternate, 0, eventKey, group);
            count--;
        } while (count != 0);
    }
}
typedef struct SurfaceBeamSprayParams {
    s16 countBase;
    s16 countRange;
    Vec3f position;
    Vec3f normal;
    u8 triangle[0x14];
    f32 spread;
    u8 texture;
    u8 callbackSet;
    u16 modes;
    s16 timerBase;
    s16 timerRange;
    f32 scaleBase;
    f32 scaleRange;
    s32 flags;
    u8 alphaBase;
    u8 alphaRange;
    u8 unk_4A[2];
    f32 gravityBase;
    f32 gravityRange;
    f32 speedBase;
    f32 speedRange;
    u8 unk_5C;
    u8 unk_5D;
    u8 unk_5E[2];
    s32 maxLights;
    s32 mask;
    s16 fadeTime;
    s16 fadeRate;
    f32 damping;
    f32 jitter;
} SurfaceBeamSprayParams;

typedef struct {
    Vec3f velocity;
    f32 gravity;
    f32 damping;
    f32 rotationRateX;
    f32 rotationRateY;
    f32 rotationRateZ;
} SurfaceBeamMotion;

void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void beam_emit_surface_spray(SurfaceBeamSprayParams *params, u8 eventKey, s32 group) {
    BeamEffect *result;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    BeamEffectParams packet;
    SurfaceBeamMotion motion;
    f32 speed;
    f32 second;
    f32 first;
    s32 count;
    u32 random;

    packet.fadeTime = params->fadeTime;
    packet.fadeRate = params->fadeRate;
    packet.texture = params->texture;
    packet.callbackSet = params->callbackSet;
    packet.modes = params->modes;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.position = params->position;
    packet.unk_34.x = 1.0f;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.flags = params->flags | 0x08000000;
    packet.intensity = 0xFF;
    packet.unk_46 = params->unk_5C;
    packet.unk_47 = params->unk_5D;
    motion.damping = params->damping;
    if (triangle_get_normal(params->triangle, &basis1, &basis2, &basis3) != 0) {
        vector_normalize(&basis1.x, &basis1.x, &magnitude1, &inverse1);
        vector_normalize(&basis2.x, &basis2.x, &magnitude2, &inverse2);
        vector_normalize(&basis3.x, &basis3.x, &magnitude3, &inverse3);
        if (vec3f_dot(&basis3, &params->normal) < 0.0f) {
            basis3.x = -basis3.x;
            basis3.y = -basis3.y;
            basis3.z = -basis3.z;
        }
        motion.rotationRateY = 0.0f;
        basis3.x *= 1000.0f;
        basis3.y *= 1000.0f;
        basis3.z *= 1000.0f;
        count = random_u32() % (u32)(params->countRange + 1) + params->countBase;
        if (count != 0) {
            do {
                random = random_u32();
                math_polar_to_xy((s16)(random & 0xFF), random_fraction() * params->spread, &first, &second);
                speed = random_fraction() * params->speedRange + params->speedBase;
                packet.timer = random_fraction() * (f32)params->timerRange + (f32)params->timerBase;
                packet.height = random_fraction() * params->scaleRange + params->scaleBase;
                packet.width = packet.height;
                packet.unk_28.x = random_fraction() * 360.0f;
                packet.unk_28.y = random_fraction() * 360.0f;
                packet.unk_28.z = random_fraction() * 360.0f;
                packet.alpha = random_u32() % (u32)(params->alphaRange + 1) + params->alphaBase;
                motion.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
                motion.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
                motion.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
                motion.gravity = random_fraction() * params->gravityRange + params->gravityBase;
                motion.rotationRateX = random_fraction() * (2.0f * params->jitter) - params->jitter;
                motion.rotationRateZ = random_fraction() * (2.0f * params->jitter) - params->jitter;
                result = beam_effect_create_with_colors(&packet, gBeamDefaultColors, 0x19, 0, 0, 0x17,
                                       (random_u32() & 1) * 2 + (random_u32() & 1),
                                       params->maxLights, params->mask, 0x20, eventKey, group);
                if (result != NULL) {
                    memcpy((u8 *)(result + 1), &motion, sizeof(motion));
                }
                count--;
            } while (count != 0);
        }
    }
}
typedef struct SurfaceTrailBurstConfig {
    Vec3f position;
    Vec3f normal;
    s16 triangle[9];
    u8 unk_2A[2];
    f32 spread;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, trailFlags, motionFlags, unk_57;
    s32 callbacks[6];
    u8 intensity, alphaBase, alphaRange, unk_73;
    s32 maxLights, lightMask;
    TrailRenderParams render;
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} SurfaceTrailBurstConfig;

void trail_motion_emit_from_surface(SurfaceTrailBurstConfig *config, u8 eventKey, s32 group) {
    TrailEffectParams spawn;
    TrailMotionParams motion;
    u8 key;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    f32 speed;
    f32 second;
    f32 first;
    s32 count;
    u32 random;

    key = eventKey;
    if (triangle_get_normal(config->triangle, &basis1, &basis2, &basis3) != 0) {
        vector_normalize(&basis1.x, &basis1.x, &magnitude1, &inverse1);
        vector_normalize(&basis2.x, &basis2.x, &magnitude2, &inverse2);
        vector_normalize(&basis3.x, &basis3.x, &magnitude3, &inverse3);
        if (vec3f_dot(&basis3, &config->normal) < 0.0f) {
            basis3.x = -basis3.x;
            basis3.y = -basis3.y;
            basis3.z = -basis3.z;
        }
        basis3.x *= 1000.0f;
        basis3.y *= 1000.0f;
        basis3.z *= 1000.0f;
        spawn.callbackSet = 1;
        spawn.flags = config->trailFlags;
        motion.texture = config->texture;
        motion.intensity = config->intensity;
        motion.flags = config->motionFlags;
        motion.fadeOutStart = config->fadeOutStart;
        motion.fadeOutRate = config->fadeOutRate;
        spawn.position = config->position;
        spawn.groundMaterial = config->groundMaterial;
        count = random_u32() % (u32)(config->countRange + 1) + config->countBase;
        if (count != 0) {
            do {
                random = random_u32();
                math_polar_to_xy((s16)(random & 0xFF), random_fraction() * config->spread,
                              &first, &second);
                speed = random_fraction() * config->speedRange + config->speedBase;
                motion.alpha = random_u32() % (u32)(config->alphaRange + 1) + config->alphaBase;
                spawn.capacity = random_u32() % (u32)(config->capacityRange + 1) + config->capacityBase;
                spawn.timer = random_u32() % (u32)(config->lifeRange + 1) + config->lifeBase;
                motion.width = random_fraction() * config->widthRange + config->widthBase;
                motion.gravity = random_fraction() * config->gravityRange + config->gravityBase;
                motion.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
                motion.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
                motion.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
                trail_effect_create_with_motion(&spawn, &motion, 0, config->callbacks[0], config->callbacks[1],
                             config->callbacks[2], config->callbacks[3], config->callbacks[4],
                             config->callbacks[5], config->maxLights, config->lightMask,
                             &config->render, 0, key, group);
                count--;
            } while (count != 0);
        }
    }
}

typedef struct TrailBurstConfig {
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, trailFlags, motionFlags, unk_3B;
    s32 callbacks[6];
    u8 intensity, alphaBase, alphaRange, unk_57;
    s32 maxLights, lightMask;
    TrailRenderParams render;
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} TrailBurstConfig;

void trail_motion_emit(TrailBurstConfig *config, u8 eventKey, s32 group) {
    TrailEffectParams spawn;
    TrailMotionParams motion;
    f32 speed;
    f32 cosinePitch;
    f32 sineYaw;
    f32 cosineYaw;
    f32 sinePitch;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;

    spawn.callbackSet = 1;
    spawn.flags = config->trailFlags;
    motion.texture = config->texture;
    motion.intensity = config->intensity;
    motion.flags = config->motionFlags;
    spawn.position = config->position;
    motion.fadeOutStart = config->fadeOutStart;
    motion.fadeOutRate = config->fadeOutRate;
    spawn.groundMaterial = config->groundMaterial;
    count = random_u32() % (u32)(config->countRange + 1) + config->countBase;
    if (count != 0) {
        do {
            yaw = random_u32() % (u32)(config->yawRange + 1) + config->yawBase;
            pitch = random_u32() % (u32)(config->pitchRange + 1) + config->pitchBase;
            sinePitch = effect_cos_byte(pitch);
            cosinePitch = effect_cos_byte(pitch - 64);
            sineYaw = effect_cos_byte(yaw);
            cosineYaw = effect_cos_byte(yaw - 64);
            speed = random_fraction() * config->speedRange + config->speedBase;
            motion.alpha = random_u32() % (u32)(config->alphaRange + 1) + config->alphaBase;
            spawn.capacity = random_u32() % (u32)(config->capacityRange + 1) + config->capacityBase;
            spawn.timer = random_u32() % (u32)(config->lifeRange + 1) + config->lifeBase;
            motion.width = random_fraction() * config->widthRange + config->widthBase;
            horizontal = speed * sinePitch;
            motion.gravity = random_fraction() * config->gravityRange + config->gravityBase;
            motion.velocity.x = horizontal * cosineYaw;
            motion.velocity.y = -speed * cosinePitch;
            motion.velocity.z = horizontal * sineYaw;
            trail_effect_create_with_motion(&spawn, &motion, 0, config->callbacks[0], config->callbacks[1],
                         config->callbacks[2], config->callbacks[3], config->callbacks[4],
                         config->callbacks[5], config->maxLights, config->lightMask,
                         &config->render, 0, eventKey, group);
            count--;
        } while (count != 0);
    }
}

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void model_effect_emit_from_surface(SurfaceModelBurst *burst, s32 *models, f32 *scales, u32 modelCount,
                                    u8 eventKey, s32 group) {
    s32 count;
    ModelEffectParams packet;
    Vec3f basis1;
    f32 magnitude1, inverse1;
    Vec3f basis2;
    f32 magnitude2, inverse2;
    Vec3f basis3;
    f32 magnitude3, inverse3;
    f32 second;
    f32 first;
    f32 speed;
    u32 random;

    if (triangle_get_normal(burst->triangle.values, &basis1, &basis2, &basis3) == 0) {
        return;
    }
    vector_normalize(&basis1.x, &basis1.x, &magnitude1, &inverse1);
    vector_normalize(&basis2.x, &basis2.x, &magnitude2, &inverse2);
    vector_normalize(&basis3.x, &basis3.x, &magnitude3, &inverse3);
    if (vec3f_dot(&basis3, &burst->normal) < 0.0f) {
        basis3.x = -basis3.x;
        basis3.y = -basis3.y;
        basis3.z = -basis3.z;
    }
    basis3.x *= 1000.0f;
    basis3.y *= 1000.0f;
    basis3.z *= 1000.0f;
    packet.groundOffset = 1.0f;
    packet.bounce = 1.0f;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.position = burst->position;
    packet.rotationSpeed.y = 0.0f;
    packet.flags = 0x29E8;
    count = random_u32() % (u32)(burst->countRange + 1) + burst->countBase;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = 0xFF;
    packet.updateCallback = 8;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.secondListCallback = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.impactCallback = 0;
    packet.matrixCallback = 2;
    packet.lightMode = 0;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 12;
    packet.fadeRate = 21;
    if (count != 0) {
        do {
            speed = random_fraction() * burst->speedRange + burst->speedBase;
            random = random_u32();
            math_polar_to_xy((s16)(random & 0xFF), random_fraction() * burst->spread, &first, &second);
            packet.velocity.x = (basis1.x * first + basis2.x * second + basis3.x) * speed;
            packet.velocity.y = (basis1.y * first + basis2.y * second + basis3.y) * speed;
            packet.velocity.z = (basis1.z * first + basis2.z * second + basis3.z) * speed;
            packet.rotation.x = random_fraction() * 360.0f;
            packet.rotation.y = random_fraction() * 360.0f;
            packet.rotation.z = random_fraction() * 360.0f;
            {
                u32 index;

                index = random_u32() % modelCount;
                packet.modelIndex = models[index];
                packet.yScale = (burst->sizeBase + random_fraction() * burst->sizeRange) * scales[index];
                packet.xzScale = packet.yScale;
            }
            packet.rotationSpeed.x = random_fraction() * (2.0f * burst->spinRange) - burst->spinRange;
            packet.rotationSpeed.z = random_fraction() * (2.0f * burst->spinRange) - burst->spinRange;
            packet.gravity = random_fraction() * burst->gravityRange + burst->gravityBase;
            packet.timer = random_u32() % (u32)(burst->lifeRange + 1) + burst->lifeBase;
            model_effect_create(&packet, 3, 0xFF, 0, eventKey, group);
            count--;
        } while (count != 0);
    }
}

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void model_effect_emit(RandomModelBurst *burst, const s32 *models, const f32 *scales, u32 modelCount,
                   f32 radius, u8 keepLoaded, u8 eventKey, s32 group) {
    u32 flags;
    ModelEffectParams packet;
    s16 yaw;
    s16 pitch;
    s32 count;

    packet.groundOffset = 1.0f;
    packet.bounce = 1.0f;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.rotationSpeed.y = 0.0f;
    if (keepLoaded != 0) {
        flags = 0x100000;
    } else {
        flags = 0;
    }
    packet.flags = flags | 0x29E8;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = 0xFF;
    packet.updateCallback = 8;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.secondListCallback = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.impactCallback = 0;
    packet.matrixCallback = 2;
    packet.lightMode = 0;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 12;
    packet.fadeRate = 21;
    count = random_u32() % (u32)(burst->countRange + 1) + burst->countBase;
    if (count != 0) {
        do {
            yaw = random_u32() % (u32)(burst->yawRange + 1) + burst->yawBase;
            pitch = random_u32() % (u32)(burst->pitchRange + 1) + burst->pitchBase;
            packet.rotation.x = random_fraction() * 360.0f;
            packet.rotation.y = random_fraction() * 360.0f;
            packet.rotation.z = random_fraction() * 360.0f;
            math_spherical_to_vector(yaw, pitch, random_fraction() * burst->speedRange + burst->speedBase,
                          &packet.velocity);
            packet.rotationSpeed.x = random_fraction() * (2.0f * burst->spinRange) - burst->spinRange;
            packet.rotationSpeed.z = random_fraction() * (2.0f * burst->spinRange) - burst->spinRange;
            packet.gravity = random_fraction() * burst->gravityRange + burst->gravityBase;
            packet.timer = random_u32() % (u32)(burst->lifeRange + 1) + burst->lifeBase;
            math_spherical_to_vector(yaw, pitch, radius, &packet.position);
            packet.position.x += burst->position.x;
            packet.position.y += burst->position.y;
            packet.position.z += burst->position.z;
            {
                u32 index;

                index = random_u32() % modelCount;
                packet.modelIndex = models[index];
                packet.yScale = (burst->sizeBase + random_fraction() * burst->sizeRange) * scales[index];
                packet.xzScale = packet.yScale;
            }
            model_effect_create(&packet, 3, 0xFF, 0, eventKey, group);
            count--;
        } while (count != 0);
    }
}

typedef struct EmitterColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} EmitterColor;

typedef struct AnimatedModelBurst {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, damping, gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    s32 modelId, animationSet, animationId;
    f32 animationSpeedBase, animationSpeedRange, scaleBase, scaleRange;
    Vec3f spinBase, spinRange;
    EmitterColor firstColor, secondColor;
    u8 flags, motionFlags;
    s16 fadeTime, fadeRate;
} AnimatedModelBurst;

typedef struct {
    u8 flags, updateCallback, updateCallback2;
    s8 preCallback, postCallback;
    u8 unk_5;
    s16 timer;
    s32 modelId, animationSet, state, geometrySet, geometryClear;
    s32 presetIndex, combineWord, modeBits1, modeBits2;
    u8 primColorMode, envColorMode, unk_2E[2];
    EmitterColor firstColor, secondColor;
    u8 unk_38, unk_39[3];
    s32 actor;
    u8 actorKey, attachmentMode, unk_42[2];
    Vec3f position;
    u8 unk_50[4];
    s16 fadeTime, fadeRate;
} AnimatedModelBurstParams;

typedef struct {
    Vec3f angles;
    f32 scale;
    Vec3f velocity, spin;
    f32 gravity, damping;
    u8 flags, unk_31[3];
} AnimatedModelMotionPrefix;

s32 animated_model_effect_create_with_motion(void *, void *, s32, f32, s32, s32, s32, u8, s32);

void animated_model_effect_emit(AnimatedModelBurst *burst, u8 eventKey, s32 group) {
    s32 count;
    AnimatedModelBurstParams descriptor;
    AnimatedModelMotionPrefix motion;
    u32 yaw;
    u32 pitch;

    descriptor.unk_38 = 0;
    descriptor.flags = burst->flags | 2;
    descriptor.updateCallback = 0;
    descriptor.updateCallback2 = 1;
    descriptor.preCallback = -1;
    descriptor.postCallback = -1;
    descriptor.modelId = burst->modelId;
    descriptor.animationSet = burst->animationSet;
    descriptor.modeBits1 = 0x80;
    descriptor.modeBits2 = 0x20;
    descriptor.state = 0;
    descriptor.geometrySet = 0x220405;
    descriptor.geometryClear = 0x40200;
    descriptor.primColorMode = 0;
    descriptor.envColorMode = 8;
    descriptor.presetIndex = 1;
    descriptor.combineWord = 0x38;
    descriptor.actor = 0;
    descriptor.actorKey = 0;
    descriptor.attachmentMode = 2;
    descriptor.position = burst->position;
    motion.damping = burst->damping;
    descriptor.firstColor = burst->firstColor;
    descriptor.secondColor = burst->secondColor;
    descriptor.fadeTime = burst->fadeTime;
    descriptor.fadeRate = burst->fadeRate;
    motion.flags = burst->motionFlags;
    count = random_u32() % (u32)(burst->countRange + 1) + burst->countBase;
    if (count != 0) {
        do {
            descriptor.timer = random_u32() % (u32)(burst->lifeRange + 1) + burst->lifeBase;
            motion.angles.x = random_fraction() * 360.0f;
            motion.angles.y = random_fraction() * 360.0f;
            motion.angles.z = random_fraction() * 360.0f;
            motion.scale = random_fraction() * burst->scaleRange + burst->scaleBase;
            yaw = random_u32();
            pitch = random_u32();
            math_spherical_to_vector(yaw % (burst->yawRange + 1) + burst->yawBase,
                          pitch % (burst->pitchRange + 1) + burst->pitchBase,
                          random_fraction() * burst->speedRange + burst->speedBase, &motion.velocity);
            motion.spin.x = random_fraction() * burst->spinRange.x + burst->spinBase.x;
            motion.spin.y = random_fraction() * burst->spinRange.y + burst->spinBase.y;
            motion.spin.z = random_fraction() * burst->spinRange.z + burst->spinBase.z;
            motion.gravity = random_fraction() * burst->gravityRange + burst->gravityBase;
            animated_model_effect_create_with_motion(&descriptor, &motion, burst->animationId,
                random_fraction() * burst->animationSpeedRange + burst->animationSpeedBase,
                0, 0, 0, eventKey, group);
            count--;
        } while (count != 0);
    }
}

typedef struct FadingBeamBurst {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, drag;
    f32 gravityBase, gravityRange;
    s8 colorIndex;
    u8 unk_31;
    s16 lifeBase, lifeRange;
    u8 unk_36[2];
    f32 widthBase, heightBase, widthRange, heightRange, minVy;
} FadingBeamBurst;

typedef struct {
    Vec3f position, velocity;
    f32 drag, gravity;
    EmitterColor color;
    s32 lifetime;
    f32 width, height, minVy;
} FadingBeamSpawn;

void math_spherical_to_vector(s16, s16, f32, void *);
void *fading_beam_create(FadingBeamSpawn *, u8, u8);
typedef void (*FadingBeamColorCallback)(EmitterColor *);

extern FadingBeamColorCallback gFadingBeamColorCallbacks[];

void fading_beam_emit(FadingBeamBurst *burst, u8 eventKey, s32 groupOrYaw) {
    u8 key;
    FadingBeamSpawn packet;
    s32 count;
    u32 randomPitch;
    u8 group;

    key = eventKey;
    count = (random_u32() % (u32)(burst->countRange + 1)) + burst->countBase;
    packet.position = burst->position;
    packet.drag = burst->drag;
    packet.minVy = burst->minVy;
    group = groupOrYaw;
    if (count != 0) {
        do {
            groupOrYaw = random_u32();
            randomPitch = random_u32();
            math_spherical_to_vector(
                ((u32)groupOrYaw % (u32)(burst->yawRange + 1)) + burst->yawBase,
                (randomPitch % (u32)(burst->pitchRange + 1)) + burst->pitchBase,
                random_fraction() * burst->speedRange + burst->speedBase,
                &packet.velocity);
            packet.gravity = random_fraction() * burst->gravityRange + burst->gravityBase;
            packet.lifetime = (random_u32() % (u32)(burst->lifeRange + 1)) + burst->lifeBase;
            packet.width = random_fraction() * burst->widthRange + burst->widthBase;
            packet.height = random_fraction() * burst->heightRange + burst->heightBase;
            if (burst->colorIndex != -1) {
                gFadingBeamColorCallbacks[burst->colorIndex](&packet.color);
            } else {
                packet.color.red = 0xFF;
                packet.color.green = 0xFF;
                packet.color.blue = 0xFF;
                packet.color.alpha = 0xFF;
            }
            fading_beam_create(&packet, key, group);
            count--;
        } while (count != 0);
    }
}

void particle_color_from_palette(EmitterColor *result) {
    struct {
        u8 *color;
        u8 *unused;
    } locals;

    locals.color = (((random_u32() % 5U) & 0xFF) * 3) + gFadingBeamPalette;
    result->alpha = (random_u32() % 101U) + 0x9B;
    result->red = locals.color[0];
    result->green = locals.color[1];
    result->blue = locals.color[2];
}
typedef struct {
    Vec3f position;
    s16 timer;
    u16 flags;
    s32 callbackSet;
    s8 updateCallback3, capacity;
} ColoredTrailSpawnPrefix;

typedef struct {
    f32 width;
    Vec3f velocity;
    f32 gravity;
    u8 flags, primMode, envMode, secondRed, secondGreen, secondBlue, alpha;
    u8 red, green, blue, colorAlpha, intensity, renderMode, combineMode;
    s32 geometrySet, geometryClear;
    s16 fadeOutStart, fadeOutRate, widthDecayStart;
    u8 widthDecayPaused;
    f32 widthDecayFactor;
    s8 pointCallback, lengthCallback;
} ColoredTrailMotionParams;

void *colored_trail_create(TrailEffectParams *, void *, s32, s32, u8, s32);

void colored_trail_emit(ColoredTrailEmission *emission, u8 eventKey, s32 group) {
    s32 count;
    ColoredTrailSpawnPrefix spawn;
    ColoredTrailMotionParams motion;
    ColoredTrailMotionParams *motionPtr;

    count = random_u32() % (u32)(emission->countRange + 1) + emission->countBase;
    spawn.position = emission->position;
    spawn.flags = emission->trailFlags;
    spawn.callbackSet = 10;
    motion.flags = emission->motionFlags;
    motion.primMode = emission->primMode;
    motion.envMode = emission->envMode;
    motion.renderMode = emission->renderMode;
    motion.combineMode = emission->combineMode;
    motion.geometrySet = emission->geometrySet;
    motion.geometryClear = emission->geometryClear;
    motion.fadeOutStart = emission->fadeOutStart;
    motion.fadeOutRate = emission->fadeOutRate;
    motion.pointCallback = emission->pointCallback;
    motion.lengthCallback = emission->lengthCallback;
    motion.widthDecayStart = emission->widthDecayStart;
    motion.widthDecayPaused = emission->widthDecayPaused;
    motion.widthDecayFactor = emission->widthDecayFactor;
    motionPtr = &motion;
    if (count != 0) {
        do {
            spawn.capacity = random_u32() % (u32)(emission->capacityRange + 1) + emission->capacityBase;
            spawn.timer = random_u32() % (u32)(emission->lifeRange + 1) + emission->lifeBase;
            motion.width = random_fraction() * emission->widthRange + emission->widthBase;
            motion.gravity = random_fraction() * emission->gravityRange + emission->gravityBase;
            math_spherical_to_vector(
                random_u32() % (u32)(emission->yawRange + 1) + emission->yawBase,
                random_u32() % (u32)(emission->pitchRange + 1) + emission->pitchBase,
                random_fraction() * emission->speedRange + emission->speedBase,
                &motion.velocity);
            motion.secondRed = emission->secondColorBase[0] + random_u32() % (u32)(emission->secondColorRange[0] + 1);
            motion.secondGreen = emission->secondColorBase[1] + random_u32() % (u32)(emission->secondColorRange[1] + 1);
            motion.secondBlue = emission->secondColorBase[2] + random_u32() % (u32)(emission->secondColorRange[2] + 1);
            motion.alpha = emission->secondColorBase[3] + random_u32() % (u32)(emission->secondColorRange[3] + 1);
            motion.red = emission->colorBase[0] + random_u32() % (u32)(emission->colorRange[0] + 1);
            motion.green = emission->colorBase[1] + random_u32() % (u32)(emission->colorRange[1] + 1);
            motion.blue = emission->colorBase[2] + random_u32() % (u32)(emission->colorRange[2] + 1);
            motion.colorAlpha = emission->colorBase[3] + random_u32() % (u32)(emission->colorRange[3] + 1);
            motion.intensity = emission->intensityBase + random_u32() % (u32)(emission->intensityRange + 1);
            colored_trail_create((TrailEffectParams *)&spawn, NULL, (s32)motionPtr, 0, eventKey, group);
            count--;
        } while (count != 0);
    }
}
typedef struct MotionTrailEmission {
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, motionFlags, unk_3A[2];
    s32 callbacks[6];
    u8 intensity, alpha;
} MotionTrailEmission;
void motion_trail_emit(MotionTrailEmission *emission, u8 eventKey) {
    TrailEffectParams spawn;
    TrailMotionParams motion;
    f32 speed;
    TrailRenderParams flags;
    f32 pitchCosine;
    f32 pitchSine;
    f32 yawCosine;
    f32 yawSine;
    s16 yaw;
    s16 pitch;
    s32 count;

    spawn.callbackSet = 1;
    spawn.flags = 1;
    motion.texture = emission->texture;
    motion.intensity = emission->intensity;
    motion.flags = emission->motionFlags;
    motion.alpha = emission->alpha;
    spawn.position = emission->position;
    flags.renderFlags = 0;
    flags.geometrySet = 1;
    flags.geometryClear = 0x160600;
    flags.renderMode = 3;
    flags.combineMode = 16;
    flags.renderFlags2 = 128;
    flags.renderFlags3 = 32;
    flags.primMode = 0;
    flags.envMode = 9;
    count = random_u32() % (u32)(emission->countRange + 1) + emission->countBase;
    if (count != 0) {
        do {
            yaw = random_u32() % (u32)(emission->yawRange + 1) + emission->yawBase;
            pitch = random_u32() % (u32)(emission->pitchRange + 1) + emission->pitchBase;
            pitchCosine = effect_cos_byte(pitch);
            pitchSine = effect_cos_byte(pitch - 64);
            yawCosine = effect_cos_byte(yaw);
            yawSine = effect_cos_byte(yaw - 64);
            speed = random_fraction() * emission->speedRange + emission->speedBase;
            spawn.capacity = random_u32() % (u32)(emission->capacityRange + 1) + emission->capacityBase;
            spawn.timer = random_u32() % (u32)(emission->lifeRange + 1) + emission->lifeBase;
            motion.width = random_fraction() * emission->widthRange + emission->widthBase;
            motion.gravity = random_fraction() * emission->gravityRange + emission->gravityBase;
            motion.velocity.x = (speed * pitchCosine) * yawSine;
            motion.velocity.y = -speed * pitchSine;
            motion.velocity.z = (speed * pitchCosine) * yawCosine;
            trail_effect_create_with_motion(&spawn, &motion, 0, emission->callbacks[0], emission->callbacks[1],
                         emission->callbacks[2], emission->callbacks[3], emission->callbacks[4],
                         emission->callbacks[5], 0, 0, &flags, 0, (u8)eventKey, 1);
            count--;
        } while (count != 0);
    }
}
typedef struct MovingEffectEmission {
    Vec3f position;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange;
    s16 lifeBase, lifeRange, gravityBase, gravityRange;
    s8 callback;
    u8 flags;
    s16 fadeBase, fadeRange, frameStep;
    s16 scaleXBase, scaleXRange, scaleYBase, scaleYRange;
    s32 source;
    u8 intensity, alpha;
} MovingEffectEmission;

void moving_effect_emit(MovingEffectEmission *emission, u8 eventKey, s32 group) {
    MovingEffectParams packet;
    f32 speed;
    f32 pitchSine;
    f32 yawCosine;
    f32 yawSine;
    f32 pitchCosine;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;

    packet.x = (s32)emission->position.x;
    packet.y = (s32)emission->position.y;
    packet.z = (s32)emission->position.z;
    packet.fx = (u16)(s32)(emission->position.x * 256.0f);
    packet.fz = (u16)(s32)(emission->position.y * 256.0f);
    packet.fy = (u16)(s32)(emission->position.z * 256.0f);
    packet.red = emission->intensity;
    packet.green = emission->intensity;
    packet.blue = emission->intensity;
    packet.env0 = 0;
    packet.env1 = 0;
    packet.env2 = 0;
    packet.alpha = emission->alpha;
    packet.callback = emission->callback;
    packet.flags = emission->flags;
    packet.frame = 0;
    packet.step = emission->frameStep;
    packet.source = (void *)emission->source;
    count = random_u32() % (u32)(emission->countRange + 1) + emission->countBase;
    if (count != 0) {
        do {
            yaw = random_u32() % (u32)(emission->yawRange + 1) + emission->yawBase;
            pitch = random_u32() % (u32)(emission->pitchRange + 1) + emission->pitchBase;
            pitchCosine = effect_cos_byte(pitch);
            pitchSine = effect_cos_byte(pitch - 64);
            yawCosine = effect_cos_byte(yaw);
            yawSine = effect_cos_byte(yaw - 64);
            speed = random_fraction() * emission->speedRange + emission->speedBase;
            packet.lifetime = random_u32() % (u32)(emission->lifeRange + 1) + emission->lifeBase;
            horizontal = speed * pitchCosine;
            packet.vx = (s32)(horizontal * yawSine);
            packet.vy = (s32)(-speed * pitchSine);
            packet.vz = (s32)(horizontal * yawCosine);
            packet.gravity = random_u32() % (u32)(emission->gravityRange + 1) + emission->gravityBase;
            packet.fade = random_u32() % (u32)(emission->fadeRange + 1) + emission->fadeBase;
            packet.scaleX = random_u32() % (u32)(emission->scaleXRange + 1) + emission->scaleXBase;
            packet.scaleY = random_u32() % (u32)(emission->scaleYRange + 1) + emission->scaleYBase;
            moving_effect_create(&packet, 0, 0, -1, eventKey, group);
            count--;
        } while (count != 0);
    }
}
typedef struct SpriteEmission {
    s16 countBase, countRange;
    u8 texture, unk_5;
    u16 renderModes;
    s32 geometrySet, geometryClear;
    s16 lifeBase, lifeRange;
    s32 frameSpeedBase, frameSpeedRange;
    u8 colors[7], alphaBase, alphaRange, intensity;
    s16 fadeTime, fadeRate, resizeTime;
    f32 resizeRate, sizeBase, sizeRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s32 spriteFlags;
    s8 callbacks[2];
    u8 primMode, envMode, spawnKind, unk_65[3];
    f32 extra;
} SpriteEmission;

void *memcpy(void *, const void *, u32);

void sprite_effect_emit(SpriteEmission *emission, u8 viewMask, u8 eventKey, s32 group) {
    SpriteEffectParams packet;
    f32 extra;
    f32 speed;
    f32 cosineYaw;
    f32 sinePitch;
    f32 cosinePitch;
    f32 sineYaw;
    f32 horizontal;
    s16 yaw;
    s16 pitch;
    s32 count;
    SpriteEffect *result;

    count = random_u32() % (u32)(emission->countRange + 1) + emission->countBase;
    extra = emission->extra;
    packet.texture = emission->texture;
    packet.modes = emission->renderModes;
    packet.geometryClear = emission->geometryClear;
    packet.geometrySet = emission->geometrySet;
    packet.frame = 0;
    packet.red = emission->colors[0];
    packet.green = emission->colors[1];
    packet.blue = emission->colors[2];
    packet.colorAlpha = emission->colors[3];
    packet.red2 = emission->colors[4];
    packet.green2 = emission->colors[5];
    packet.blue2 = emission->colors[6];
    packet.position = emission->position;
    packet.flags = emission->spriteFlags;
    packet.intensity = emission->intensity;
    packet.updateCallback = emission->callbacks[0];
    packet.expiredCallback = emission->callbacks[1];
    packet.fadeTime = emission->fadeTime;
    packet.fadeRate = emission->fadeRate;
    packet.primMode = emission->primMode;
    packet.envMode = emission->envMode;
    packet.resizeTime = emission->resizeTime;
    packet.resizeRate = emission->resizeRate;
    packet.viewMask = viewMask;
    if (count != 0) {
        do {
            yaw = (random_u32() % (u32) (emission->yawRange + 1)) + emission->yawBase;
            pitch = (random_u32() % (u32) (emission->pitchRange + 1)) + emission->pitchBase;
            sinePitch = effect_cos_byte(pitch);
            cosinePitch = effect_cos_byte(pitch - 0x40);
            sineYaw = effect_cos_byte(yaw);
            cosineYaw = effect_cos_byte(yaw - 0x40);
            speed = (random_fraction() * emission->speedRange) + emission->speedBase;
            packet.timer = (random_u32() % (u32) (emission->lifeRange + 1)) + emission->lifeBase;
            packet.frameSpeed = (random_u32() % (u32) (emission->frameSpeedRange + 1)) + emission->frameSpeedBase;
            packet.halfHeight = (random_fraction() * emission->sizeRange) + emission->sizeBase;
            horizontal = speed * sinePitch;
            packet.halfWidth = packet.halfHeight;
            packet.velocity.x = horizontal * cosineYaw;
            packet.velocity.y = -speed * cosinePitch;
            packet.velocity.z = horizontal * sineYaw;
            packet.gravity = (random_fraction() * emission->gravityRange) + emission->gravityBase;
            packet.alpha = (random_u32() % (u32) (emission->alphaRange + 1)) + emission->alphaBase;
            result = sprite_effect_create_with_ground(&packet, emission->spawnKind, NULL, 4, eventKey, group);
            if (result != NULL) {
                memcpy(result + 1, &extra, 4U);
            }
            count -= 1;
        } while (count != 0);
    }
}
typedef struct LineEmission {
    s16 countBase, countRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 startSpeedBase, startSpeedRange, endSpeedBase, endSpeedRange;
    EmitterColor firstColor, secondColor;
    u8 flags;
    s16 lifeBase, lifeRange;
    u16 modes;
    f32 widthBase, widthRange;
    u8 alphaBase, alphaRange;
    s16 fadeStart, fadeRate;
    u8 kind;
} LineEmission;

typedef struct {
    Vec3f position, direction;
    f32 startSpeed, endSpeed;
    EmitterColor firstColor, secondColor;
    u8 flags;
    s16 lifetime;
    u16 modes;
    f32 width;
    u8 alpha;
    s16 fadeStart, fadeRate;
} EmittedLineParams;

void *line_effect_create(s32, u8, s32, u8, s32);

void line_effect_emit(LineEmission *emission, u8 eventKey) {
    EmittedLineParams packet;
    EmittedLineParams *p = &packet;
    s32 count;
    s16 yaw, pitch;
    f32 pitchCosine, pitchSine, yawCosine;
    f32 yawSine;

    count = random_u32() % (u32)(emission->countRange + 1) + emission->countBase;
    p->position = emission->position;
    p->firstColor.red = emission->firstColor.red;
    p->firstColor.green = emission->firstColor.green;
    p->firstColor.blue = emission->firstColor.blue;
    p->firstColor.alpha = emission->firstColor.alpha;
    p->secondColor.red = emission->secondColor.red;
    p->secondColor.green = emission->secondColor.green;
    p->secondColor.blue = emission->secondColor.blue;
    p->secondColor.alpha = emission->secondColor.alpha;
    p->flags = emission->flags;
    p->modes = emission->modes;
    p->fadeStart = emission->fadeStart;
    p->fadeRate = emission->fadeRate;
    if (count != 0) {
        do {
            yaw = random_u32() % (u32)(emission->yawRange + 1) + emission->yawBase;
            pitch = random_u32() % (u32)(emission->pitchRange + 1) + emission->pitchBase;
            pitchCosine = effect_cos_byte(pitch);
            pitchSine = effect_cos_byte(pitch - 0x40);
            yawCosine = effect_cos_byte(yaw);
            yawSine = effect_cos_byte(yaw - 0x40);
            p->direction.x = (10.0f * pitchCosine) * yawSine;
            p->direction.y = -10.0f * pitchSine;
            p->direction.z = (10.0f * pitchCosine) * yawCosine;
            p->startSpeed = random_fraction() * emission->startSpeedRange + emission->startSpeedBase;
            p->endSpeed = random_fraction() * emission->endSpeedRange + emission->endSpeedBase;
            p->lifetime = random_u32() % (u32)(emission->lifeRange + 1) + emission->lifeBase;
            p->width = random_fraction() * emission->widthRange + emission->widthBase;
            p->alpha = random_u32() % (u32)(emission->alphaRange + 1) + emission->alphaBase;
            line_effect_create((s32)p, emission->kind, 0, eventKey, 0);
            count--;
        } while (count != 0);
    }
}
void particle_cone_from_surface(s32, u8 *);
void liquid_trail_emit_in_cone(void *, LiquidTrailEmission *, void *, u8, s32);

void liquid_trail_emit_from_surface(void *surface, LiquidTrailEmission *emission, void *ground,
                                    u8 eventKey, s32 group) {
    u8 coneBuffer[0x30];

    particle_cone_from_surface((s32)surface, coneBuffer + 4);
    liquid_trail_emit_in_cone(coneBuffer + 4, emission, ground, eventKey, group);
}

void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, void *, s16, s16, s32, u8, s32);

void liquid_trail_emit_in_cone(void *cone, LiquidTrailEmission *emission, void *ground, u8 eventKey, s32 group) {
    s32 count;
    f32 direction[3];

    if (particle_cone_normalize(cone) != 0) {
        count = (random_u32() % (u32)(emission->countRange + 1)) + emission->countBase;
        if (count != 0) {
            do {
                particle_cone_random_direction(cone, random_fraction() * emission->speedRange + emission->speedBase,
                    direction);
                liquid_trail_create(&emission->position.x, direction,
                    random_fraction() * emission->gravityRange + emission->gravityBase,
                    (random_u32() % (u32)(emission->lifeRange + 1)) + emission->lifeBase,
                    (random_u32() % (u32)(emission->alphaRange + 1)) + emission->alphaBase,
                    random_fraction() * emission->widthRange + emission->widthBase,
                    (random_u32() % (u32)(emission->capacityRange + 1)) + emission->capacityBase,
                    random_fraction() < emission->chance, 1.7f, 1.7f, 1,
                    emission->kind, ground, emission->fadeOutStart, emission->fadeOutRate,
                    emission->groundMaterial, eventKey, group);
                count--;
            } while (count != 0);
        }
    }
}

void math_spherical_to_vector(s16, s16, f32, void *);

void liquid_trail_emit(LiquidTrailAngles *angles, LiquidTrailEmission *emission, void *ground,
                   u8 eventKey, s32 group) {
    s32 count;
    f32 direction[3];

    count = (random_u32() % (u32)(emission->countRange + 1)) + emission->countBase;
    if (count != 0) {
        do {
            math_spherical_to_vector((s16)((random_u32() % (u32)(angles->yawRange + 1)) + angles->yawBase),
                (s16)((random_u32() % (u32)(angles->pitchRange + 1)) + angles->pitchBase),
                random_fraction() * emission->speedRange + emission->speedBase, direction);
            liquid_trail_create(&emission->position.x, direction,
                random_fraction() * emission->gravityRange + emission->gravityBase,
                (s16)((random_u32() % (u32)(emission->lifeRange + 1)) + emission->lifeBase),
                (random_u32() % (u32)(emission->alphaRange + 1)) + emission->alphaBase,
                random_fraction() * emission->widthRange + emission->widthBase,
                (random_u32() % (u32)(emission->capacityRange + 1)) + emission->capacityBase,
                random_fraction() < emission->chance, 1.7f, 1.7f, 1,
                emission->kind, ground, emission->fadeOutStart, emission->fadeOutRate, emission->groundMaterial,
                eventKey, group);
            count--;
        } while (count != 0);
    }
}
typedef struct {
    f32 elapsed, duration, size, alpha, decay;
    u8 mode;
    u8 unk_15[3];
} ExpandingModelExtra;

void *memcpy(void *, const void *, u32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void *model_effect_create_expanding(void *position, f32 duration, f32 size, f32 alpha,
                    f32 fixedYScale, u8 eventKey, s32 group) {
    ModelEffect *result;
    ModelEffectParams descriptor;
    ExpandingModelExtra extra;
    s8 mode;

    if (duration <= 0.0f) {
        return 0;
    }
    extra.elapsed = 0.0f;
    extra.duration = duration;
    extra.size = size;
    extra.alpha = alpha;
    extra.decay = alpha / (duration * duration);
    if (fixedYScale) {
        mode = 1;
    } else {
        mode = 0;
    }
    extra.mode = mode;
    descriptor.xzScale = 0.0f;
    descriptor.yScale = fixedYScale;
    descriptor.groundOffset = 1.0f;
    descriptor.bounce = 1.0f;
    if (fixedYScale) {
        descriptor.rotation.x = 0.0f;
    } else {
        descriptor.rotation.x = random_fraction() * 360.0f;
    }
    descriptor.rotation.y = random_fraction() * 360.0f;
    if (fixedYScale) {
        descriptor.rotation.z = 0.0f;
    } else {
        descriptor.rotation.z = random_fraction() * 360.0f;
    }
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    descriptor.position = *(Vec3f *)position;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    if (fixedYScale) {
        descriptor.rotationSpeed.x = 0.0f;
    } else {
        descriptor.rotationSpeed.x = random_fraction() * 8.512f + -4.256f;
    }
    if (fixedYScale) {
        descriptor.rotationSpeed.y = random_fraction() * 8.512f + -4.256f;
    } else {
        descriptor.rotationSpeed.y = 0.0f;
    }
    if (fixedYScale) {
        descriptor.rotationSpeed.z = 0.0f;
    } else {
        descriptor.rotationSpeed.z = random_fraction() * 8.512f + -4.256f;
    }
    descriptor.gravity = 0.0f;
    descriptor.flags = 0x100140;
    descriptor.modelIndex = 0x54;
    descriptor.callbackSet = 0;
    descriptor.visibility = 0;
    descriptor.alpha = (u32)alpha;
    descriptor.updateCallback = 0xF;
    descriptor.updateCallback2 = 0;
    descriptor.groundCallback = 0;
    descriptor.secondListCallback = 0;
    descriptor.wallCallback = 0;
    descriptor.expiredCallback = 0;
    descriptor.impactCallback = 0;
    descriptor.matrixCallback = 2;
    descriptor.lightMode = 0;
    descriptor.actor = 0;
    descriptor.actorKey = 0;
    descriptor.fadeTime = 1;
    descriptor.fadeRate = 0xFF;
    descriptor.timer = 0x12C;
    result = model_effect_create(&descriptor, 0, 0, 0x18, eventKey, group);
    if (result != 0) {
        memcpy((u8 *)(result + 1), &extra, 0x18U);
    }
    return result;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

s32 model_effect_update_expanding(ModelEffect *effect) {
    f32 currentScale;
    ExpandingModelExtra *expansion;

    expansion = (ExpandingModelExtra *)(effect + 1);
    currentScale = expansion->size * sqrtf(expansion->elapsed);
    effect->xzScale = currentScale;
    if (!(expansion->mode & 1)) {
        effect->yScale = currentScale;
    }
    {
        f32 elapsed = expansion->elapsed;
    effect->alpha = (s8)(u32)(expansion->alpha - (expansion->decay * elapsed * elapsed));
    expansion->elapsed += gFrameTimeStep;
    if (expansion->duration < expansion->elapsed) {
        return 0;
    }
    effect->rotation.x += effect->rotationSpeed.x * gFrameTimeStep;
    effect->rotation.y += effect->rotationSpeed.y * gFrameTimeStep;
    effect->rotation.z += effect->rotationSpeed.z * gFrameTimeStep;
    return 1;
    }
}
void math_spherical_to_vector(s16, s16, f32, void *);
s32 stuffing_sprite_create(s32, f32 *, f32, f32, u8, s16, f32, u8, s32, u8, s32);

typedef struct {
    s16 countBase;
    s16 countRange;
    s32 position;
    s16 unk_08;
    s16 pitchBase;
    s16 unk_0C;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    f32 damping;
    u8 alphaBase;
    u8 alphaRange;
    s16 lifeBase;
    s16 lifeRange;
    u8 unk_2A[2];
    f32 sizeBase;
    f32 sizeRange;
    f32 landingChance;
    s32 ground;
} StuffingBurst;

void stuffing_emit_sprites(s16 *countBase, u8 eventKey, s32 group) {
    StuffingBurst *packet = (StuffingBurst *)countBase;
    f32 velocity[3];
    s32 count;

    count = (random_u32() % (u32)(packet->countRange + 1)) + packet->countBase;
    if (count > 0) {
        do {
            math_spherical_to_vector((s16)(random_u32() & 0xFF),
                (s16)((random_u32() % (u32)(packet->pitchRange + 1)) + packet->pitchBase),
                (random_fraction() * packet->speedRange) + packet->speedBase, velocity);
            stuffing_sprite_create(packet->position, velocity,
                (random_fraction() * packet->gravityRange) + packet->gravityBase,
                packet->damping,
                (random_u32() % (u32)(packet->alphaRange + 1)) + packet->alphaBase,
                (random_u32() % (u32)(packet->lifeRange + 1)) + packet->lifeBase,
                random_fraction() * packet->sizeRange + packet->sizeBase,
                random_fraction() < packet->landingChance, packet->ground, eventKey, group);
            count--;
        } while (count > 0);
    }
}

void *memcpy(void *, const void *, u32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

typedef struct PulsingModelExtra {
    f32 timer;
    f32 size;
    f32 alpha;
    f32 angle;
    f32 angleSpeed;
} PulsingModelExtra;

void *model_effect_create_pulse(Vec3f *position, f32 timer, f32 size,
                    f32 alpha, u8 eventKey, s32 group) {
    ModelEffect *result;
    ModelEffectParams descriptor;
    PulsingModelExtra payload;
    f32 random;

    if (timer <= 0.0f) {
        return 0;
    }
    payload.timer = timer;
    payload.size = size;
    payload.angle = 0.0f;
    descriptor.xzScale = 0.0f;
    descriptor.yScale = 0.0f;
    descriptor.groundOffset = 1.0f;
    descriptor.bounce = 1.0f;
    payload.alpha = alpha;
    payload.angleSpeed = 3.1415927f / timer;
    descriptor.rotation.x = random_fraction() * 360.0f;
    descriptor.rotation.y = random_fraction() * 360.0f;
    random = random_fraction();
    descriptor.scale.x = 1.0f;
    descriptor.scale.y = 1.0f;
    descriptor.scale.z = 1.0f;
    descriptor.rotation.z = random * 360.0f;
    descriptor.position = *position;
    descriptor.velocity.x = 0.0f;
    descriptor.velocity.y = 0.0f;
    descriptor.velocity.z = 0.0f;
    random = random_fraction();
    descriptor.rotationSpeed.y = 0.0f;
    descriptor.rotationSpeed.x = (random * 26.296001f) + -13.148001f;
    descriptor.rotationSpeed.z = random_fraction() * 26.296001f + -13.148001f;
    descriptor.gravity = 0.0f;
    descriptor.flags = 0x140;
    descriptor.modelIndex = 0x55;
    descriptor.callbackSet = 0;
    descriptor.visibility = 0;
    descriptor.alpha = 0xFF;
    descriptor.updateCallback = 0x12;
    descriptor.updateCallback2 = 0;
    descriptor.groundCallback = 0;
    descriptor.secondListCallback = 0;
    descriptor.wallCallback = 0;
    descriptor.expiredCallback = 0;
    descriptor.impactCallback = 0;
    descriptor.matrixCallback = 2;
    descriptor.lightMode = 0;
    descriptor.actor = 0;
    descriptor.actorKey = 0;
    descriptor.fadeTime = 1;
    descriptor.fadeRate = 0xFF;
    descriptor.timer = 0x12C;
    result = model_effect_create(&descriptor, 0, 0, 0x14, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 0x14);
    }
    return result;
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);

s32 model_effect_update_pulse(ModelEffect *effect) {
    f32 scale;
    PulsingModelExtra *pulse;

    pulse = (PulsingModelExtra *)(effect + 1);
    scale = sinf(pulse->angle);
    effect->xzScale = effect->yScale = pulse->size * scale;
    effect->alpha = (u32)(((u32)pulse->alpha & 0xFF) * scale);
    pulse->timer -= gFrameTimeStep;
    if (pulse->timer <= 0.0f) {
        return 0;
    }
    pulse->angle += pulse->angleSpeed * gFrameTimeStep;
    effect->rotation.x += effect->rotationSpeed.x * gFrameTimeStep;
    effect->rotation.y += effect->rotationSpeed.y * gFrameTimeStep;
    effect->rotation.z += effect->rotationSpeed.z * gFrameTimeStep;
    return 1;
}

/*
 * This unit's complete .data section, a one-entry color callback table at
 * 0x8008AC60 plus end-of-object padding to 0x8008AC70.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
FadingBeamColorCallback gFadingBeamColorCallbacks[] = { particle_color_from_palette };
