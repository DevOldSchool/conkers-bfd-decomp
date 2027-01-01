#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/red_arc_emitter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct RedArcEmitterState {
    f32 accumulator;
    s16 *configuration;
    u8 flags;
} RedArcEmitterState;

typedef struct RedArcEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    RedArcEmitterState state;
} RedArcEmitter;

typedef struct RedArcSprite {
    u8 unk_0[0xA8];
    f32 timers[5];
} RedArcSprite;

void *memcpy(void *, const void *, u32);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
f32 random_fraction(void);

void red_arc_emitter_tick(RedArcEmitter *emitter) {
    f32 rateSample;
    SpriteEffectParams packet;
    f32 timers[5];
    RedArcEmitterState *state;

    state = &emitter->state;
    // RULE-EXCEPTION: once-used copy, rateSample is read before the 0.03f/0.01f literal loads at 0x1510831C; inline scores 563, an unused f32 355
    rateSample = random_fraction();
    state->accumulator = state->accumulator + (0.030000001f + rateSample * 0.010000001f) * gFrameTimeStep;
    if (state->accumulator > 1.0f) {
        if (state->flags & 1) {
            RedArcSprite *sprite;

            packet.texture = 0x74;
            packet.modes = 0x5310;
            packet.geometrySet = 0x200005;
            packet.geometryClear = 0x9F0600;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.red = 0xFF;
            packet.green = 0xFF;
            packet.blue = 0xFF;
            packet.colorAlpha = 0xFF;
            packet.intensity = 0xFF;
            packet.fadeTime = 1;
            packet.offset.x = 0.0f;
            packet.offset.y = 0.0f;
            packet.offset.z = 0.0f;
            packet.velocity.x = 0.0f;
            packet.velocity.y = 0.0f;
            packet.velocity.z = 0.0f;
            packet.gravity = 0.0f;
            packet.fadeRate = 0xFF;
            packet.resizeTime = 1;
            packet.resizeRate = 1.0f;
            packet.primMode = 6;
            packet.envMode = 6;
            packet.updateCallback = 0x18;
            packet.expiredCallback = -1;
            packet.drawCallback = -1;
            packet.callbackSet = 0;
            packet.visibility = 0;
            packet.timer = 0x12C;
            packet.red2 = 0xFF;
            packet.green2 = 0xFF;
            packet.blue2 = 0xFF;
            timers[4] = 0.0f;
            do {
                timers[1] = (random_fraction() * 20.0f) + 30.0f;
                timers[0] = timers[1];
                timers[2] = timers[1] * 0.15f;
                timers[3] = timers[2] * 0.5f;
                packet.halfWidth = (random_fraction() * 500.0f) + 600.0f;
                packet.halfHeight = packet.halfWidth * 0.5f;
                math_polar_to_xz(2.0f * (random_fraction() * 3.1415927f), state->configuration[3], &packet.position.x, &packet.position.z);
                packet.position.x += state->configuration[0];
                packet.position.z += state->configuration[2];
                packet.position.y = state->configuration[1] + (state->configuration[4] * random_fraction());
                // RULE-EXCEPTION: split flag bits, the reference's temporaries from 0x15108588 (ori t9,v0,0xc000) need the two constants; | 0xC000 scores 50
                packet.flags = ((random_u32() & 1) ? 0x40 : 0) | 0x8000 | 0x4000;
                packet.alpha = (random_u32() & 0x7F) + 0x80;
                sprite = sprite_effect_create_with_ground(&packet, 2, 0, 0x14, emitter->eventKey, emitter->group);
                if (sprite != NULL) {
                    memcpy(sprite->timers, timers, 0x14);
                }
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        } else {
            do {
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        }
    }
}
f32 random_fraction();                                /* extern */

s32 red_arc_sprite_update(SpriteEffect *sprite, s32 arg1) {
    f32 *timers;
    f32 elapsed;

    timers = (f32 *)(sprite + 1);
    elapsed = timers[1] - timers[0];
    if ((timers[0] < timers[3]) || (elapsed < timers[3])) {
        sprite->frame = 0;
    } else if ((timers[0] < timers[2]) || (elapsed < timers[2])) {
        sprite->frame = 0x10000;
    } else {
        sprite->frame = 0x20000;
    }
    if (timers[4] != 0) {
        f32 blinkElapsed = 11.0f - timers[4];

        if ((timers[4] < 1.5730001f) || (blinkElapsed < 1.5730001f)) {
            sprite->frame = 0;
            sprite->drawCallback = -1;
        } else {
            sprite->drawCallback = 3;
        }
        timers[4] -= gFrameTimeStep;
        if (timers[4] < 0.0f) {
            timers[4] = 0.0f;
            sprite->drawCallback = -1;
        }
    } else {
        timers[0] -= gFrameTimeStep;
        if (timers[0] < 0.0f) {
            return 0;
        }
        if (sprite->frame == 0x20000) {
            if (random_fraction() < 0.051000003f) {
                timers[4] = 11.0f;
            }
        }
    }
    return 1;
}
void red_arc_emitter_event(u8 *effect, u8 payloadByte, u8 event) {
    u8 *state = effect + 0x28;

    if (event == 0x2B) {
        state[8] |= 1;
    } else if (event == 0x2C) {
        state[8] &= ~1;
    }
}
