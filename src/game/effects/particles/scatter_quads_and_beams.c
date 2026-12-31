#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/scatter_quads_and_beams.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct {
    s8 flags;
    u8 unk_1[3];
    s32 zone;
    f32 rate;
    f32 randomRate;
    f32 x;
    f32 y;
    f32 z;
    f32 lowerY;
    f32 radius;
    s8 eventMode;
    s8 testCallback;
    s8 emitCallback;
} ScatterParams;

void *memcpy(void *, const void *, u32);
s32 scatter_effect_create(ScatterParams *, s16, s32, u8, s32);

void zone_create_ground_quad_scatter(s32 zone, s32 index) {
    ScatterParams descriptor;
    f32 parity;
    s8 payload[1];
    s32 result;

    descriptor.flags = 2;
    descriptor.zone = zone;
    parity = (f32)(index & 1);
    if (parity) {
        descriptor.rate = 0.0000014f;
    } else {
        descriptor.rate = 0.0000004f;
    }
    if (parity) {
        descriptor.randomRate = 0.0000008f;
    } else {
        descriptor.randomRate = 0.0000006f;
    }
    descriptor.x = 0.0f;
    descriptor.y = 0.0f;
    descriptor.z = 0.0f;
    descriptor.lowerY = 0.0f;
    descriptor.radius = 0.0f;
    descriptor.eventMode = 1;
    descriptor.testCallback = -1;
    descriptor.emitCallback = 0;
    payload[0] = index;
    result = scatter_effect_create(&descriptor, -1, 1, 0xFF, 0);
    if (result != 0) {
        memcpy((ScatterEffect *)result + 1, payload, 1);
    }
}
typedef struct GroundQuadScatter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x4B];
    u8 triangleBytes;
} GroundQuadScatter;

f32 random_fraction(void);
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);

void scatter_emit_ground_quad(GroundQuadScatter *scatter, f32 *position, s32 arg2, s32 arg3) {
    void *result;
    QuadEffectParams particle;
    f32 size;
    ScatterQuadTextures choices;
    struct {
        u32 first;
        u32 second;
        u32 third;
    } random;

    choices = gScatterGroundQuadTextures;
    size = random_fraction() * 50.0f + 50.0f;
    particle.texture = choices.values[random_u32() % 3U];
    particle.callbackSet = 0;
    particle.unk_16 = 0;
    particle.unk_17 = 7;
    particle.frame = 0;
    particle.frameSpeed = 0;
    particle.flags = 0x1701;
    particle.timer = 0x3C;
    particle.alpha = 0xA0;
    particle.intensity = 0xFF;
    particle.red = 0;
    particle.green = 0;
    particle.blue = 0;
    particle.colorAlpha = 0xFF;
    particle.unk_18 = 0x3B0002;
    random.first = random_u32();
    random.second = random_u32();
    random.third = random_u32();
    result = quad_effect_create_on_triangle_with_lights(&particle, 1, 0, (s32)&scatter->triangleBytes,
                  position[0], position[1], position[2], size, size,
                  random.first & 0xFF, (random.third & 1) + (random.second & 1),
                  3, 0xFF, 0, scatter->eventKey, scatter->group);
}
void scatter_set_enabled_by_key(void *effect, u8 *event, u8 code) {
    if (code == 0x17) {
        ScatterState *state = &((ScatterEffect *)effect)->scatter;

        if (*(u8 *)((ScatterEffect *)effect + 1) == ((EffectEvent *)event)->subject.key) {
            state->flags |= 1;
        }
    } else if (code == 0x18) {
        ScatterState *state = &((ScatterEffect *)effect)->scatter;

        if (*(u8 *)((ScatterEffect *)effect + 1) == ((EffectEvent *)event)->subject.key) {
            state->flags &= ~1;
        }
    }
}
typedef struct RisingBeamScatter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x73];
    RisingBeamScatterSettings emitter;
} RisingBeamScatter;


void rising_beam_scatter_create(u8 options, u8 preset, void *zone, f32 *origin,
                   f32 lowerY, f32 radius, s16 lifetime, u8 eventKey, s32 group) {
    ScatterParams descriptor;
    s32 result;
    s32 visibilityFlag;
    LightSettings light;
    s32 position[3];
    s32 zoneFlag;
    RisingBeamScatterSettings *emitter;

    if (preset < 9) {
        visibilityFlag = (options & 1) ? 4 : 0;
        zoneFlag = zone != 0 ? 2 : 0;
        descriptor.flags = ((options & 2) ? 8 : 0) | 1 | zoneFlag | visibilityFlag;
        descriptor.zone = (s32)zone;
        descriptor.rate = gRisingBeamScatterPresets[preset].rate;
        descriptor.randomRate = gRisingBeamScatterPresets[preset].randomRate;
        if (origin != 0) {
            *(Vec3f *)&descriptor.x = *(Vec3f *)origin;
        } else {
            descriptor.x = 0.0f;
            descriptor.y = 0.0f;
            descriptor.z = 0.0f;
        }
        descriptor.eventMode = 2;
        descriptor.testCallback = -1;
        descriptor.emitCallback = 1;
        descriptor.lowerY = lowerY;
        descriptor.radius = radius;
        result = scatter_effect_create(&descriptor, lifetime, 0x2C, eventKey, group);
        if (result != 0) {
            emitter = &((RisingBeamScatter *)result)->emitter;
            memcpy(emitter, gRisingBeamScatterPresets[preset].settings, 0x2C);
            if (options & 8) {
                emitter->flags |= 1;
            }
            if (options & 0x10) {
                emitter->flags |= 2;
            }
        }
        if (options & 4) {
            light.flags = (lifetime == -1 ? 0 : 1) | 2;
            light.updateCallback = 2;
            light.timer = lifetime == -1 ? 300 : lifetime;
            light.callbackSet = gRisingBeamScatterPresets[preset].callbackSet;
            if (origin != 0) {
                position[0] = origin[0];
                position[1] = origin[1];
                position[2] = origin[2];
            } else {
                position[0] = ((s16 *)zone)[0];
                position[1] = ((s16 *)zone)[1];
                position[2] = ((s16 *)zone)[2];
            }
            light_effect_create_flicker_at(&light, position,
                gRisingBeamScatterPresets[preset].red, gRisingBeamScatterPresets[preset].green,
                gRisingBeamScatterPresets[preset].blue, 255, 0, 0,
                gRisingBeamScatterPresets[preset].lightPreset, 255, 1);
        }
    }
}
typedef struct RisingBeamSecondPhase {
    f32 acceleration;
    s16 timer;
} RisingBeamSecondPhase;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
s32 rising_beam_create(s32, f32 *, s16, s32, s32, f32, f32, f32,
    u8, u8, u8, s32, u8, s16, s16, s32, u8, s32);

/* What rising_beam_create makes: a beam with 0x50 bytes of its own before the payload of the caller. */
typedef struct RisingBeamEffect {
    BeamEffect beam;
    u8 unk_110[0x50];
} RisingBeamEffect;

void scatter_emit_rising_beam(RisingBeamScatter *scatter, s32 origin, s32 arg2, s32 arg3) {
    f32 size[2];
    s32 randomTexture;
    RisingBeamSecondPhase payload;
    s32 texture;
    s32 options;
    s32 result;
    RisingBeamScatterSettings *emitter;
    u32 alphaRoll;
    u32 lifeRoll;

    emitter = &scatter->emitter;
    size[0] = random_fraction() * emitter->widthRange + emitter->width;
    size[1] = random_fraction() * emitter->heightRange + emitter->height;
    payload.acceleration = random_fraction() * emitter->accelerationRange + emitter->acceleration;
    payload.timer = random_u32() % (u32)(emitter->secondLifeRange + 1) + emitter->secondLife;
    lifeRoll = random_u32();
    alphaRoll = random_u32();
    if (emitter->flags & 1) {
        texture = 0x71;
    } else {
        if (random_u32() & 1) {
            randomTexture = 0x13;
        } else {
            randomTexture = 0x14;
        }
        texture = randomTexture;
    }
    options = (emitter->flags & 2) ? 0 : 2;
    result = rising_beam_create(origin, size,
        (s16)(lifeRoll % (u32)(emitter->lifeRange + 1) + emitter->life),
        (alphaRoll % (u32)(emitter->alphaRange + 1) + emitter->alpha) & 0xFF,
        0, 0.0f, 1.0f, 1.0f, 0x21, 0x23, 2, texture, options,
        emitter->fadeTime, emitter->fadeRate, 8, scatter->eventKey, scatter->group);
    if (result != 0) {
        memcpy((RisingBeamEffect *)result + 1, &payload, 8);
    }
}
f32 random_fraction(void);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
s32 collision_find_ground(f32 *, u16, f32, void *);

void ground_points_run_callback(f32 *arg0, f32 arg1, f32 arg2, f32 *arg3,
                    s32 arg4, u8 arg5, s32 arg6, u8 arg7, s32 arg8) {
    struct { f32 f0; u8 pad4[0x14]; s32 f18; u8 f1C; u8 f1D; u8 pad1E[2]; s32 f20; } fallback;
    f32 position[3];
    f32 callbackPosition[3];
    f32 random;
    f32 angleScale;

    if (arg3 == 0) {
        arg3 = &fallback.f0;
        arg3[0] = 99999.9f;
        fallback.f18 = 0;
        fallback.f1C = 7;
        fallback.f1D = 0;
        fallback.f20 = 0;
    }
    position[1] = arg0[1];
    if (arg4 > 0) {
        angleScale = 3.1415927f;
        do {
            random = random_fraction();
            math_polar_to_xz((random + random) * angleScale,
                           random_fraction() * arg2,
                           &position[0], &position[2]);
            position[0] += arg0[0];
            position[2] += arg0[2];
            if (collision_find_ground(position, 0, arg1, arg3) != 0) {
                callbackPosition[0] = position[0];
                callbackPosition[1] = arg3[0];
                callbackPosition[2] = position[2];
                gGroundPointCallbacks[(u8)arg5](callbackPosition, (s32)arg3,
                                       arg6, (u8)arg7, arg8);
            }
            arg4--;
        } while (arg4 > 0);
    }
}
