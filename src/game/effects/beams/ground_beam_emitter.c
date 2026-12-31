#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/ground_beam_emitter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct Game1FBB80Owner {
    s16 field00;
    s16 mask;
} Game1FBB80Owner;

typedef struct Game1FBB80Effect {
    void *shape;
    f32 rate;
    f32 accumulator;
    Game1FBB80Owner *owner;
    CollisionSurfaceHit ground;
} Game1FBB80Effect;

typedef struct Game1FBB80Object {
    u8 pad00, flags01;
    u8 pad02[0xA];
    u8 flags0C;
    u8 pad0D[0x1B];
    Game1FBB80Effect effect;
} Game1FBB80Object;

s32 collision_find_level_ceiling(void *, f32, void *);
f32 random_fraction(void);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void zone_random_ground_point(void *, f32 *, f32 *, f32 *, f32 *);

void ground_beam_emitter_update(Game1FBB80Object *arg0) {
    Game1FBB80Effect *effect;
    s32 index;
    s16 mask;

    effect = &arg0->effect;
    effect->accumulator += (5624.0f + random_fraction() * 3973.0f) * 1.0e-10f * gFrameTimeStep * effect->rate;
    if (effect->accumulator > 1.0f) {
        index = 0;
        mask = 0;
        for (; index <= gViewLastIndex; index++) {
            mask |= 1 << index;
        }
        if (!(effect->owner->mask & mask)) {
            do {
                effect->accumulator -= 1.0f;
            } while (effect->accumulator > 1.0f);
            return;
        }
        {
            BeamEffectParams packet;
            f32 upperHeight;

            packet.texture = 0x6A;
            packet.callbackSet = 0;
            packet.modes = 0x2203;
            packet.timer = 0x64;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.red = 0xFF;
            packet.green = 0xFF;
            packet.blue = 0xFF;
            packet.colorAlpha = 0xFF;
            packet.unk_28.y = 0.0f;
            packet.unk_28.z = 0.0f;
            packet.unk_34.y = 0.0f;
            packet.unk_34.z = 1.0f;
            packet.flags = 0x01CC0061;
            packet.intensity = 0xFF;
            packet.unk_46 = 0;
            packet.unk_47 = 7;
            packet.visibility = (s16 *)effect->owner;
            do {
                packet.unk_28.x = (random_fraction() * 409.0f + -1308.0f) * 0.001f;
                packet.unk_34.x = (random_fraction() * 121.0f + 23.0f) * 0.001f;
                packet.width = random_fraction() * 25.0f + 10.0f;
                packet.height = random_fraction() * 60.0f + 60.0f;
                zone_random_ground_point(effect->shape, &packet.position.x, &packet.position.z, &upperHeight, &packet.position.y);
                if (collision_find_level_ceiling(&packet.position.x, upperHeight, &effect->ground) != 0) {
                    packet.position.y = effect->ground.height;
                    packet.alpha = random_u32() % 101U + 0x9B;
                    beam_effect_create_with_colors(&packet, gBeamDefaultColors, 0x1C, 0, 0, 0x22, 0, 0, 0, 0, arg0->flags0C, arg0->flags01);
                }
                effect->accumulator -= 1.0f;
            } while (effect->accumulator > 1.0f);
        }
    }
}
