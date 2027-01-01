#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/lighting/switched_light_and_body_drip.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

typedef struct BodyDripSourceActor {
    u8 unk_0[0x3B];
    u8 actorKey;
} BodyDripSourceActor;

typedef struct BodyDripStart {
    BodyDripSourceActor *actor;
    u8 actorKey;
    u8 unk_5;
    s16 life;
    u8 flags;
    u8 unk_9;
    u8 emitter;
} BodyDripStart;

void *memcpy(void *, const void *, u32);

void zone_ambient_start_switched_light(s32 slot) {
    u8 *effect;
    f32 values[8];

    values[0] = 50.0f;
    values[1] = 50.0f;
    values[2] = 50.0f;
    values[3] = 50.0f;
    values[4] = 50.0f;
    values[5] = 50.0f;
    values[6] = 0.0f;
    values[7] = 0.0761f;
    effect = timer_callback_object_create(0x12C, -1, 0x1E, -1, 0, 0x41, 0x20, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 0x28, values, 0x20);
    }
}

void actor_start_effect_body_drip(BodyDripSourceActor *actor) {
    BodyDripStart descriptor;

    if (gLevel != LEVEL_W5_THRONE_ROOM) {
        descriptor.actor = actor;
        descriptor.actorKey = actor->actorKey;
        descriptor.life = 0x12C;
        descriptor.flags = 0;
        descriptor.unk_9 = 0;
        descriptor.emitter = 2;
        body_drip_create(&descriptor, 0, 0xFF, 1);
    }
}
