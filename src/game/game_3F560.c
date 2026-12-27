#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3F560.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_multi_function_units.md
 */

typedef struct Game3F560Actor {
    u8 pad0[0x3B];
    u8 field_3B;
} Game3F560Actor;

typedef struct Game3F560Descriptor {
    Game3F560Actor *actor;
    u8 field_4;
    u8 pad5;
    s16 field_6;
    u8 field_8;
    u8 field_9;
    u8 field_A;
} Game3F560Descriptor;

void *memcpy(void *, const void *, u32);

void zone_ambient_start_switched_light(s32 arg0) {
    u8 *temp_v0;
    f32 values[8];

    values[0] = 50.0f;
    values[1] = 50.0f;
    values[2] = 50.0f;
    values[3] = 50.0f;
    values[4] = 50.0f;
    values[5] = 50.0f;
    values[6] = 0.0f;
    values[7] = 0.0761f;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x1E, -1, 0, 0x41, 0x20, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, values, 0x20);
    }
}

void func_1501214C(Game3F560Actor *actor) {
    Game3F560Descriptor descriptor;

    if (gLevel != LEVEL_W5_THRONE_ROOM) {
        descriptor.actor = actor;
        descriptor.field_4 = actor->field_3B;
        descriptor.field_6 = 0x12C;
        descriptor.field_8 = 0;
        descriptor.field_9 = 0;
        descriptor.field_A = 2;
        body_drip_create(&descriptor, 0, 0xFF, 1);
    }
}
