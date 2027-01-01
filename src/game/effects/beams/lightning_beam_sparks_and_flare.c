#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/lightning_beam_sparks_and_flare.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct LightningSparkMotion {
    f32 width;
    Vec3f velocity;
    f32 gravity;
    u8 flags, colorMode, alphaMode, red2, green2, blue2, alpha, red;
    u8 green, blue, intensity, blend, renderMode, combineMode;
    u8 unk_22[2];
    s32 geometry, geometryMask;
    s16 fadeOutStart, fadeOutRate, widthDecayStart;
    u8 widthDecayPaused, unk_33;
    f32 widthDecayFactor;
    s8 callbackIndex, updateCallbackIndex;
    u8 unk_3A[2];
} LightningSparkMotion;
typedef struct LightningSparkState {
    BeamEffect *parent;
    f32 accumulator;
} LightningSparkState;

f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
struct TrailGroundPacket;
void *colored_trail_create(TrailEffectParams *, s32, const void *, struct TrailGroundPacket *, u8, s32);

void lightning_beam_sparks_update(TimedEffect *emitter) {
    LightningSparkState *state;
    BeamEffect *parent;
    LightningSparkMotion *m;
    TrailEffectParams spawn;
    LightningSparkMotion motion;
    state = (LightningSparkState *)(emitter + 1);
    state->accumulator += (364.0f + random_fraction() * 300.0f) * 0.001f;
    if (state->accumulator > 1.0f) {
        parent = state->parent;
        if (((LightningBeamLink *)(parent + 1))->flags & 1) {
            spawn.position = parent->unk_40;
            spawn.flags = 5;
            spawn.callbackSet = 10;
            motion.flags = 4;
            motion.colorMode = 2;
            motion.alphaMode = 3;
            motion.red2 = 0x9D;
            motion.green2 = 0x72;
            motion.blue2 = 0x2E;
            motion.red = 0;
            motion.green = 0;
            motion.blue = 0;
            motion.intensity = 0;
            motion.blend = 0xFF;
            motion.renderMode = 3;
            motion.combineMode = 0x24;
            motion.geometry = 0x200005;
            motion.geometryMask = 0x60600;
            motion.fadeOutStart = 12;
            motion.fadeOutRate = 21;
            motion.widthDecayStart = 1;
            motion.widthDecayPaused = 0;
            motion.widthDecayFactor = 1.0f;
            motion.callbackIndex = -1;
            motion.updateCallbackIndex = 0;
            m = &motion;
            do {
                spawn.capacity = random_u32() % 3U + 3;
                spawn.timer = (random_u32() & 0xF) + 0x28;
                motion.width = random_fraction() * 10.0f + 22.0f;
                math_spherical_to_vector(random_u32() & 0xFF, random_u32() % 31U - 0x37,
                              random_fraction() * 15.0f + 25.0f, &motion.velocity);
                motion.gravity = (random_fraction() * 740.0f + -1761.0f) * 0.001f;
                motion.alpha = random_u32() % 101U + 0x9B;
                colored_trail_create(&spawn, 0, m, NULL, emitter->eventKey, emitter->link.group);
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
            return;
        }
        do {
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}

typedef struct LightningFlareParams {
    f32 values[9];
    s32 handles[4];
    s32 links[4];
    s32 count;
    f32 multiplier;
    s16 angles[4];
    u8 colors[4];
    u8 callbackSet;
    s8 mode;
} LightningFlareParams;

typedef struct LightningFlareLink {
    u8 *actor;
    u8 actorKey, slot;
    u8 unk_6[2];
    BeamEffect *parent;
} LightningFlareLink;

void *memcpy(void *, const void *, u32);
s32 flare_beam_effect_create();

s32 lightning_beam_flare_create(u8 *actor, u8 slot, u8 red, u8 green, u8 blue,
                   s32 parent, u8 eventKey, s32 group) {
    s32 flare;
    LightningFlareParams parameters;
    BeamEffectParams descriptor;
    LightningFlareLink owner;

    owner.actor = actor;
    owner.actorKey = actor[0x3B];
    owner.slot = slot;
    owner.parent = (BeamEffect *)parent;
    descriptor.texture = gLiquidDropTextureCallback12(actor, slot);
    descriptor.callbackSet = 3;
    descriptor.modes = 0x2203;
    descriptor.timer = 0x12C;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red = red;
    descriptor.green = green;
    descriptor.blue = blue;
    descriptor.colorAlpha = 0xFF;
    descriptor.height = 100.0f;
    descriptor.width = 100.0f;
    descriptor.position.x = 0.0f;
    descriptor.position.y = 0.0f;
    descriptor.position.z = 0.0f;
    descriptor.unk_28.x = 0.0f;
    descriptor.unk_28.y = 0.0f;
    descriptor.unk_28.z = 0.0f;
    descriptor.unk_34.x = 1.0f;
    descriptor.unk_34.y = 1.0f;
    descriptor.unk_34.z = 1.0f;
    descriptor.flags = 0xCD2002;
    descriptor.alpha = 0xFF;
    descriptor.intensity = 0xFF;
    descriptor.unk_46 = 0;
    descriptor.unk_47 = 6;
    descriptor.visibility = 0;
    parameters.values[1] = 160.0f;
    parameters.values[0] = 160.0f;
    parameters.values[3] = 80.0f;
    parameters.values[2] = 80.0f;
    parameters.values[4] = 0.5f;
    parameters.values[5] = 0.5f;
    parameters.values[6] = 1.0f;
    parameters.values[7] = 0.7f;
    parameters.values[8] = 0.000001f;
    parameters.handles[0] = -1;
    parameters.links[0] = -1;
    parameters.handles[1] = -1;
    parameters.links[1] = -1;
    parameters.handles[2] = -1;
    parameters.links[2] = -1;
    parameters.handles[3] = -1;
    parameters.links[3] = -1;
    parameters.count = 0;
    parameters.multiplier = 1.0f;
    parameters.angles[0] = 0;
    parameters.angles[1] = 0;
    parameters.angles[2] = 0;
    parameters.angles[3] = 0;
    parameters.colors[0] = 0xFF;
    parameters.colors[1] = 0xFF;
    parameters.colors[2] = 0xFF;
    parameters.colors[3] = 0xFF;
    parameters.callbackSet = 0xA;
    parameters.mode = -1;
    flare = flare_beam_effect_create(&parameters, 0x6C, &descriptor, 0x1E, 0, 0, 0, -1, eventKey, group);
    if (flare != 0) {
        memcpy((FlareBeamEffect *)flare + 1, &owner, 0xC);
    }
    return flare;
}

s32 lightning_beam_flare_update(FlareBeamEffect *flare) {
    BeamEffect *parent;
    LightningBeamLink *link;

    parent = ((LightningFlareLink *)(flare + 1))->parent;
    link = (LightningBeamLink *)(parent + 1);
    if (link->flags & 1) {
        flare->beam.position = parent->position;
        flare->beam.unk_40.x = parent->position.x + (link->direction.x * 500.0f);
        flare->beam.unk_40.y = parent->position.y + (link->direction.y * 500.0f);
        flare->beam.unk_40.z = parent->position.z + (link->direction.z * 500.0f);
        flare->beam.flags |= 6;
    } else {
        flare->beam.flags &= ~4;
        flare->beam.flags &= ~2;
    }
    return 1;
}
void *memcpy(void *, const void *, u32);

LightEffect *lightning_beam_light_create(u8 range, u8 red, u8 green, u8 blue, s32 parent, u8 eventKey, s32 group) {
    LightEffect *light;
    struct {
        s32 payload;
        s32 position[3];
        LightSettings settings;
    } locals;

    locals.payload = parent;
    locals.settings.flags = 2;
    locals.settings.updateCallback = -1;
    locals.settings.timer = 0x12C;
    locals.settings.callbackSet = 0x21;
    locals.position[0] = 0;
    locals.position[1] = 0;
    locals.position[2] = 0;
    light = light_effect_create(&locals.settings, &locals.position[0], range, red, green,
                          blue, 0xFF, 0, 4, eventKey, group);
    if (light != 0) {
        memcpy(light + 1, &locals.payload, 4);
    }
    return light;
}
