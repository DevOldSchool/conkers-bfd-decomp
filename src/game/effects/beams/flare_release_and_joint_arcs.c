#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/beams/flare_release_and_joint_arcs.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void flare_beam_set_16_free(void *beam) {
    flare_beam_release_noop(beam);
    flare_beam_free(beam);
}
typedef struct Game123960Effect {
    Actor *actor;
    u8 generation;
    u8 pad05;
    s16 timer;
} Game123960Effect;
typedef struct Game123960Object {
    u8 pad00, flags01;
    u8 pad02[0xA];
    u8 flags0C, pad0D;
    s16 lifetime;
    u8 pad10[0x18];
    Game123960Effect effect;
} Game123960Object;
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
f32 random_fraction(void);

void joint_arcs_update(Game123960Object *arg0) {
    Game123960Effect *effect;
    Actor *actor;
    s8 count;

    actor = arg0->effect.actor;
    effect = &arg0->effect;
    if (actor->interaction_state == 0 || actor->unique_id != effect->generation) {
        arg0->lifetime = -1;
        return;
    }
    if (actor->jointMatrices != NULL && !(actor->hiddenParts & 2)) {
        effect->timer -= gFrameTicks;
        if (effect->timer < 0) {
            sound_play(0x679, 0x18CE, 0, 0, 0, (s32)actor->x_position,
                (s32)actor->y_position, (s32)actor->z_position, 0x7918, 0x7D00);
            count = (random_u32() & 1) + 2;
            {
            f32 position[3];
            LightSettings light;
            s32 integerPosition[3];
            u8 color[4];
            matrix_transform_offset(gJointArcOrigin, position, (s32)actor->jointMatrices);
            light.flags = 3;
            light.updateCallback = -1;
            light.timer = random_u32() % 9U + 0xA;
            light.callbackSet = 0;
            integerPosition[0] = (s32)position[0];
            integerPosition[1] = (s32)position[1];
            integerPosition[2] = (s32)position[2];
            light_effect_create(&light, integerPosition, random_u32() % 61U + 0x3C,
                0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg0->flags0C, arg0->flags01);
            do {
                color[0] = 0xA0;
                color[1] = 0xA0;
                color[2] = 0xFF;
                color[3] = random_u32() % 101U + 0x9B;
                actor_joint_electric_arc_create(actor, 0, gJointArcOrigin, random_u32() & 0xFF,
                    random_u32() % 43U - 0x32, random_u32() % 18U + 5, 4, 27.0f,
                    random_fraction() * 16.0f + 20.0f, 0, 2, (struct ElectricArcColor *)color, arg0->flags0C,
                                    arg0->flags01);
                count--;
            } while (count > 0);
            }
            effect->timer = random_u32() % 91U + 0x5A;
        }
    }
}

void effect_follow_owner_event(s32 arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void joint_arcs_event(s32 effect, s32 payload, u8 eventId) {
    effect_follow_owner_event(payload, (s32) eventId, effect + 0x28, effect + 0x2C, effect);
}
