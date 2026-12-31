#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/actors/timed_tile_and_electrified_actor.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

s32 attachment_update_timed_tile(ActorAttachment *attachment, Actor *actor) {
    f32 timer;
    f32 intensity;
    s32 index;
    s32 tile;
    s8 *commands;
    u32 word;

    if (actor->unk2EC != 0) {
        attachment->hiddenParts = 2;
        actor->unk_2D8[0] = actor->unk_2D8[0] - gFrameTimeStep;
        timer = actor->unk_2D8[0];
        if (timer < 0.0f) {
            actor->unk2EC = 0;
            return 1;
        }
        intensity = 1.0f - (actor->unk_2D8[1] * timer);
    } else {
        intensity = 0.0f;
        attachment->hiddenParts = 0;
    }

    commands = (s8 *)*attachment->displayLists;
    if (commands != 0) {
        index = 0;
        while (commands[index << 3] != -0xE) {
            index++;
        }
        word = *(u32 *) ((s32) commands + (index << 3));
        tile = 2 - ((s32) ((word >> 12) & 0xFFF) / 3);
        while (tile < 0) {
            tile += 0x40;
        }
        *(u32 *) ((s32) commands + (index << 3)) = (((s32) ((500.0f * intensity) + 2.0f) & 0xFFF) << 12) | 0xF2000000 | (tile & 0xFFF);
    }
    return 0;
}
typedef struct Game10D280Parent {
    s32 active;
    u8 pad4[0x10];
    f32 position[3];
    u8 pad20[0x1B];
    u8 generation;
} Game10D280Parent;
typedef struct Game10D280EffectState {
    Game10D280Parent *parent;
    u8 generation, pad5;
    s16 lightTimer, particleTimer, ringTimer;
} Game10D280EffectState;
typedef struct Game10D280Effect {
    u8 pad0, kind;
    u8 pad2[0xA];
    u8 flags, padD;
    s16 life;
    u8 pad10[0x18];
    Game10D280EffectState state;
} Game10D280Effect;
f32 random_fraction(void);
void *actor_electric_arc_create(void *, s16, s16, s16, s32, f32, f32, s16, s16, u8 *, u8, s32);
void actor_spark_burst_create(void *, s16, s16, u8, s32);

void electrified_actor_effect_update(Game10D280Effect *arg0) {
    Game10D280EffectState *state;
    Game10D280Parent *parent;
    LightSettings light;
    s32 position[3];
    u32 yaw;
    u8 color[4];
    u32 pitch;

    parent = arg0->state.parent;
    state = &arg0->state;
    if (parent->active == 0 || parent->generation != state->generation) {
        arg0->life = -1;
        return;
    }
    state->lightTimer -= gFrameTicks;
    if (state->lightTimer < 0) {
        position[0] = parent->position[0];
        position[1] = parent->position[1];
        position[2] = parent->position[2];
        light.flags = 3;
        light.updateCallback = -1;
        light.timer = random_u32() % 11U + 5;
        light.callbackSet = 0;
        light_effect_create(&light, position, random_u32() % 121U + 50,
                       255, 255, 255, 255, 0, 0, arg0->flags, arg0->kind);
        state->lightTimer = random_u32() % 81U + 69;
    }
    state->particleTimer -= gFrameTicks;
    if (state->particleTimer < 0) {
        s8 count;

        count = random_u32() % 3U + 2;
        do {
            color[0] = 0xAE;
            color[1] = 0xD2;
            color[2] = 0xFF;
            color[3] = random_u32() % 61U + 150;
            yaw = random_u32();
            pitch = random_u32();
            actor_electric_arc_create(parent, (s16)(yaw & 255), (s16)(pitch % 129U - 63),
                           (s16)(random_u32() % 21U + 10), 4, 40.0f,
                           random_fraction() * 20.0f + 25.0f, 0, 2, color,
                           arg0->flags, arg0->kind);
            count--;
        } while (count > 0);
        state->particleTimer = random_u32() % 141U + 25;
    }
    state->ringTimer -= gFrameTicks;
    if (state->ringTimer < 0) {
        pitch = random_u32();
        actor_spark_burst_create(parent, (s16)(pitch & 255),
                       (s16)((random_u32() & 127) - 64), arg0->flags, arg0->kind);
        state->ringTimer = random_u32() % 26U + 15;
    }
}

void electrified_actor_effect_event(s32 effect, s32 payload, u8 eventId) {
    effect_forward_owner_event(payload, eventId, effect + 0x28, effect + 0x2C, effect);
}
