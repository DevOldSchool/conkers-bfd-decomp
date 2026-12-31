#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/actor_beam_create.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct ActorBeamCamera {
    u8 unk_0[0x23D];
    u8 viewIndex;
} ActorBeamCamera;

typedef struct ActorBeamOwner {
    u8 unk_0[0x3B];
    u8 ownerKey;
    u8 unk_3C[0x318 - 0x3C];
    ActorBeamCamera *camera;
} ActorBeamOwner;

typedef struct ActorBeamFlarePrefix {
    f32 values[9];
    s32 handles[4];
    s32 links[4];
    s32 count;
    f32 multiplier;
    s16 angles[4];
    u8 colors[4];
    u8 callbackSet;
    s8 visibleCallback;
} ActorBeamFlarePrefix;

typedef struct ActorBeamChildLink {
    void *parent;
    s8 flags;
} ActorBeamChildLink;

typedef struct ActorBeamSurfaceInit {
    s8 flags;
    u8 unk_1[0x13];
    void *parent;
} ActorBeamSurfaceInit;

typedef struct ActorBeamStartPulse {
    f32 widthFactor;
    f32 heightFactor;
    f32 widthBase;
    f32 heightBase;
    f32 widthAmplitude;
    f32 heightAmplitude;
    f32 widthPhase;
    f32 heightPhase;
    f32 widthStep;
    f32 heightStep;
    void *parent;
    s8 flags;
} ActorBeamStartPulse;

typedef struct ActorBeamSurfaceInitEffect {
    u8 unk_0[0x110];
    ActorBeamSurfaceInit state;
} ActorBeamSurfaceInitEffect;

typedef struct ActorBeamStartInitEffect {
    u8 unk_0[0xA8];
    ActorBeamStartPulse state;
} ActorBeamStartInitEffect;

typedef struct ActorBeamEndInitEffect {
    u8 unk_0[0xA8];
    ActorBeamChildLink link;
} ActorBeamEndInitEffect;

typedef struct ActorBeamFlareInitEffect {
    u8 unk_0[0x170];
    ActorBeamChildLink link;
} ActorBeamFlareInitEffect;

typedef struct ActorBeamParams {
    ActorBeamOwner *owner;
    u8 ownerKey;
    u8 unk_5[3];
    Vec3f start;
    Vec3f end;
    u8 joint;
    s8 actorIndex;
    u8 viewIndex;
    s8 flags;
    ActorBeamStartInitEffect *startSprite;
    ActorBeamSurfaceInitEffect *surfaceGlow;
    LightEffect *light;
    ActorBeamFlareInitEffect *flare;
    ActorBeamEndInitEffect *endSprite;
    f32 width;
    f32 targetWidth;
    f32 widthBlend;
    f32 length;
    f32 textureRate;
    f32 textureAmplitude;
    f32 phase;
    f32 phaseStep;
    f32 textureS;
    f32 scrollSpeed;
    f32 targetSpeed;
    f32 speedRange;
    f32 speedTimer;
    f32 speedTimerRange;
    f32 speedBlend;
    f32 alpha;
    f32 targetAlpha;
    f32 alphaBase;
    f32 alphaRange;
    f32 alphaTimer;
    f32 alphaTimerRange;
    f32 alphaBlend;
    s16 sound;
} ActorBeamParams;

typedef struct ActorBeamSpawn {
    u8 unk_0[0x110];
    ActorBeamParams state;
} ActorBeamSpawn;

void *memcpy(void *, const void *, u32);
s32 sound_play_with_pan(s32, u16, u8, s16, s32);
f32 random_fraction(void);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void *beam_effect_create_with_vertex_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, u8, s32);
s32 flare_beam_effect_create(void *, u32, BeamEffectParams *, u8, u8, u8, u8, s8, u8, s32);

/*
 * Spawns a beam effect for an actor plus its attached glow, light, spark, ring and puff
 * effects; each child receives a link back to the beam. A lifetime of -1 means "no
 * lifetime" and is replaced with 300.
 */
ActorBeamSpawn *beam_effect_create_for_actor(ActorBeamOwner *owner, Vec3f *start, Vec3f *end, u8 joint,
                                             s16 lifetime, u8 red, u8 green, u8 blue, f32 targetWidth, f32 textureRate,
                                             f32 textureAmplitude, f32 phaseStep, u8 aimed, u8 eventKey, s32 group) {
    ActorBeamSpawn *beam;
    BeamEffectParams descriptor;
    ActorBeamParams state;
    u8 hasLifetime;
    ActorBeamParams *data;

    if (lifetime == -1) {
        hasLifetime = FALSE;
        lifetime = 300;
    } else {
        hasLifetime = TRUE;
    }
    state.actorIndex = (Actor *)owner - gActors;
    if (owner->camera != NULL) {
        state.viewIndex = owner->camera->viewIndex;
    } else {
        state.viewIndex = 0xFF;
    }
    state.owner = owner;
    state.ownerKey = owner->ownerKey;
    state.joint = joint;
    state.flags = (s32)(aimed ? 2 : 0);
    state.start = *start;
    state.end = *end;
    state.width = 0.0f;
    state.targetWidth = targetWidth;
    state.widthBlend = 0.102f;
    state.textureRate = textureRate;
    state.textureAmplitude = textureAmplitude;
    state.phase = 0.0f;
    state.phaseStep = phaseStep;
    state.textureS = -32768.0f;
    state.scrollSpeed = 0.0f;
    state.targetSpeed = 0.0f;
    state.speedRange = 250.0f;
    state.speedTimer = 0.0f;
    state.speedTimerRange = 25.0f;
    state.speedBlend = 0.45f;
    state.alpha = 255.0f;
    state.targetAlpha = 0.0f;
    state.alphaBase = 128.0f;
    state.alphaRange = 127.0f;
    state.alphaTimer = 0.0f;
    state.alphaTimerRange = 20.0f;
    state.alphaBlend = 0.4f;
    if (owner->camera != NULL) {
        state.sound = sound_play_with_pan(0x4D0, 0x7D0, 0x40, 0, 0);
    } else {
        state.sound = 0;
    }
    descriptor.texture = 0x59;
    descriptor.callbackSet = 1;
    descriptor.modes = 0x3103;
    descriptor.timer = lifetime;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red = red;
    descriptor.green = green;
    descriptor.blue = blue;
    descriptor.colorAlpha = 0xFF;
    descriptor.width = 100.0f;
    descriptor.height = 100.0f;
    descriptor.position.x = 0.0f;
    descriptor.position.y = 0.0f;
    descriptor.position.z = 0.0f;
    descriptor.unk_28.x = 0.0f;
    descriptor.unk_28.y = 0.0f;
    descriptor.unk_28.z = 0.0f;
    descriptor.unk_34.x = 1.0f;
    descriptor.unk_34.y = 1.0f;
    descriptor.unk_34.z = 1.0f;
    descriptor.flags = (hasLifetime ? 1 : 0) | 0x40000 | 0x80000 | 0x200000 | 0x400000 |
                         0x80000000;
    descriptor.alpha = 0xFF;
    descriptor.intensity = 0xFF;
    descriptor.unk_46 = 0;
    descriptor.unk_47 = 6;
    if ((beam = beam_effect_create_with_vertex_colors(&descriptor, &gBeamDefaultColors, 0x15, 0x1F, 0, 0x12, 0,
                              sizeof(ActorBeamParams), eventKey, group)) != NULL) {
        data = &beam->state;
        memcpy(data, &state, sizeof(ActorBeamParams));
        {
            BeamEffectParams glowDescriptor;
            ActorBeamSurfaceInit glow;
            LightSettings light;
            s32 position[3];
            void *lightParent;

            glow.parent = beam;
            glow.flags = 0;
            glowDescriptor.texture = 3;
            glowDescriptor.callbackSet = 2;
            glowDescriptor.modes = 0x3201;
            glowDescriptor.timer = lifetime;
            glowDescriptor.frame = 0;
            glowDescriptor.frameSpeed = 0;
            glowDescriptor.red = red;
            glowDescriptor.green = green;
            glowDescriptor.blue = blue;
            glowDescriptor.colorAlpha = 0xFF;
            glowDescriptor.height = 0.0f;
            glowDescriptor.width = 0.0f;
            glowDescriptor.position.x = 0.0f;
            glowDescriptor.position.y = 0.0f;
            glowDescriptor.position.z = 0.0f;
            glowDescriptor.unk_28.x = 0.0f;
            glowDescriptor.unk_28.y = 0.0f;
            glowDescriptor.unk_28.z = 0.0f;
            glowDescriptor.unk_34.x = 1.0f;
            glowDescriptor.unk_34.y = 1.0f;
            glowDescriptor.unk_34.z = 1.0f;
            glowDescriptor.flags = (hasLifetime ? 1 : 0) | 0x40000 | 0x80000 | 0x400000;
            glowDescriptor.alpha = 0xFF;
            glowDescriptor.intensity = 0xFF;
            glowDescriptor.unk_46 = 0;
            glowDescriptor.unk_47 = 6;
            if ((data->surfaceGlow = beam_effect_create_with_vertex_colors(&glowDescriptor, &gBeamDefaultColors, 0,
                 0, 0,
                 0x13, 0,
                                            sizeof(ActorBeamSurfaceInit), eventKey, group)) != NULL) {
                memcpy(&data->surfaceGlow->state, &glow, sizeof(ActorBeamSurfaceInit));
            }
            position[0] = 0;
            position[1] = 0;
            position[2] = 0;
            lightParent = beam;
            light.flags = (hasLifetime ? 1 : 0) | 2;
            light.updateCallback = -1;
            light.timer = lifetime;
            light.callbackSet = 7;
            if ((data->light = light_effect_create(&light, position, 5, red,
                                              green, blue, 0xFF, 0, 4, eventKey,
                                              group)) != NULL) {
                memcpy(data->light + 1, &lightParent, sizeof(lightParent));
            }
        }
        {
            SpriteEffectParams sparkDescriptor;
            ActorBeamStartPulse spark;

            spark.flags = 0;
            spark.widthFactor = 0.0f;
            spark.heightFactor = 0.0f;
            spark.widthBase = spark.heightBase = 10.250001f;
            spark.widthAmplitude = spark.heightAmplitude = 2.7500002f;
            spark.parent = beam;
            spark.widthPhase = random_fraction() * 6.2831855f;
            spark.heightPhase = random_fraction() * 6.2831855f;
            spark.widthStep = random_fraction() * 0.59999996f + -0.29999998f;
            spark.heightStep = random_fraction() * 0.59999996f + -0.29999998f;
            sparkDescriptor.texture = 0x2B;
            sparkDescriptor.modes = 0x3303;
            sparkDescriptor.geometrySet = 0x200005;
            sparkDescriptor.timer = lifetime;
            sparkDescriptor.geometryClear = 0;
            sparkDescriptor.frame = 0;
            sparkDescriptor.frameSpeed = 0;
            sparkDescriptor.red = 0xFF;
            sparkDescriptor.green = 0xFF;
            sparkDescriptor.blue = 0xFF;
            sparkDescriptor.colorAlpha = 0xFF;
            sparkDescriptor.red2 = red;
            sparkDescriptor.green2 = green;
            sparkDescriptor.blue2 = blue;
            sparkDescriptor.alpha = 0xFF;
            sparkDescriptor.intensity = 0xFF;
            sparkDescriptor.halfHeight = 0.0f;
            sparkDescriptor.halfWidth = 0.0f;
            sparkDescriptor.position.x = 0.0f;
            sparkDescriptor.position.y = 0.0f;
            sparkDescriptor.position.z = 0.0f;
            sparkDescriptor.offset.x = 0.0f;
            sparkDescriptor.offset.y = 0.0f;
            sparkDescriptor.offset.z = 0.0f;
            sparkDescriptor.velocity.x = 0.0f;
            sparkDescriptor.velocity.y = 0.0f;
            sparkDescriptor.velocity.z = 0.0f;
            sparkDescriptor.gravity = 0.0f;
            sparkDescriptor.fadeTime = 1;
            sparkDescriptor.fadeRate = 0xFF;
            sparkDescriptor.resizeTime = 1;
            sparkDescriptor.resizeRate = 1.0f;
            sparkDescriptor.flags = (hasLifetime ? 1 : 0) | ((random_u32() & 1) ? 0x40 : 0) |
                                      ((random_u32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000;
            sparkDescriptor.primMode = 6;
            sparkDescriptor.envMode = 6;
            sparkDescriptor.updateCallback = 0xB;
            sparkDescriptor.expiredCallback = -1;
            sparkDescriptor.drawCallback = 0;
            sparkDescriptor.callbackSet = 1;
            if ((data->startSprite = sprite_effect_create(&sparkDescriptor, 1, sizeof(ActorBeamStartPulse),
                                             eventKey, group)) != NULL) {
                memcpy(&data->startSprite->state, &spark, sizeof(ActorBeamStartPulse));
            }
        }
        {
            ActorBeamFlarePrefix ring;
            BeamEffectParams ringDescriptor;
            ActorBeamChildLink ringLink;

            ringLink.parent = beam;
            ringLink.flags = 0;
            ringDescriptor.texture = 3;
            ringDescriptor.callbackSet = 3;
            ringDescriptor.modes = 0x3403;
            ringDescriptor.timer = lifetime;
            ringDescriptor.frame = 0;
            ringDescriptor.frameSpeed = 0;
            ringDescriptor.red = red;
            ringDescriptor.green = green;
            ringDescriptor.blue = blue;
            ringDescriptor.colorAlpha = 0xFF;
            ringDescriptor.width = 100.0f;
            ringDescriptor.height = 100.0f;
            ringDescriptor.position.x = 0.0f;
            ringDescriptor.position.y = 0.0f;
            ringDescriptor.position.z = 0.0f;
            ringDescriptor.unk_28.x = 0.0f;
            ringDescriptor.unk_28.y = 0.0f;
            ringDescriptor.unk_28.z = 500.0f;
            ringDescriptor.unk_34.x = 1.0f;
            ringDescriptor.unk_34.y = 1.0f;
            ringDescriptor.unk_34.z = 1.0f;
            ringDescriptor.flags = (hasLifetime ? 1 : 0) | 0x2 | 0x10 | 0x2000 | 0x20000 |
                                     0x40000 | 0x80000 | 0x400000;
            ringDescriptor.intensity = 0xFF;
            ringDescriptor.alpha = 0xFF;
            ringDescriptor.unk_46 = 0;
            ringDescriptor.unk_47 = 6;
            ring.values[3] = 0.0f;
            ring.values[2] = 0.0f;
            ring.values[7] = 0.0f;
            ring.colors[0] = 0;
            ring.colors[1] = 0;
            ring.colors[2] = 0;
            ring.colors[3] = 0;
            ring.multiplier = 1.0f;
            ring.callbackSet = 1;
            ring.values[1] = 60.000004f;
            ring.values[0] = 60.000004f;
            ring.values[4] = 0.5f;
            ring.values[5] = 0.5f;
            ring.values[6] = 0.3f;
            ring.values[8] = 0.000001f;
            if ((data->flare = (ActorBeamFlareInitEffect *)flare_beam_effect_create(&ring, 0x68, &ringDescriptor, 0,
                                                              0, 0, 0, 0, eventKey, group)) != NULL) {
                memcpy(&data->flare->link, &ringLink, sizeof(ActorBeamChildLink));
            }
        }
        {
            SpriteEffectParams puffDescriptor;
            ActorBeamChildLink puffLink;

            puffLink.flags = 0;
            puffLink.parent = beam;
            puffDescriptor.texture = 0x15;
            puffDescriptor.modes = 0x3203;
            puffDescriptor.geometrySet = 0x200005;
            puffDescriptor.timer = lifetime;
            puffDescriptor.geometryClear = 0;
            puffDescriptor.frame = 0;
            puffDescriptor.frameSpeed = 0;
            puffDescriptor.red = 0xFF;
            puffDescriptor.green = 0xFF;
            puffDescriptor.blue = 0xFF;
            puffDescriptor.colorAlpha = 0xFF;
            puffDescriptor.red2 = red;
            puffDescriptor.green2 = green;
            puffDescriptor.blue2 = blue;
            puffDescriptor.alpha = 0xFF;
            puffDescriptor.intensity = 0xFF;
            puffDescriptor.halfHeight = 125.0f;
            puffDescriptor.halfWidth = 125.0f;
            puffDescriptor.position.x = 0.0f;
            puffDescriptor.position.y = 0.0f;
            puffDescriptor.position.z = 0.0f;
            puffDescriptor.offset.x = 0.0f;
            puffDescriptor.offset.y = 0.0f;
            puffDescriptor.offset.z = 0.0f;
            puffDescriptor.velocity.x = 0.0f;
            puffDescriptor.velocity.y = 0.0f;
            puffDescriptor.velocity.z = 0.0f;
            puffDescriptor.gravity = 0.0f;
            puffDescriptor.fadeTime = 1;
            puffDescriptor.fadeRate = 0xFF;
            puffDescriptor.resizeTime = 1;
            puffDescriptor.resizeRate = 1.0f;
            puffDescriptor.flags = (hasLifetime ? 1 : 0) | ((random_u32() & 1) ? 0x40 : 0) |
                                     ((random_u32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000;
            puffDescriptor.primMode = 6;
            puffDescriptor.envMode = 6;
            puffDescriptor.updateCallback = -1;
            puffDescriptor.expiredCallback = -1;
            puffDescriptor.drawCallback = 1;
            puffDescriptor.callbackSet = 5;
            if ((data->endSprite = sprite_effect_create(&puffDescriptor, 1, sizeof(ActorBeamChildLink), eventKey,
                                            group)) != NULL) {
                memcpy(&data->endSprite->link, &puffLink, sizeof(ActorBeamChildLink));
            }
        }
    }
    return beam;
}
