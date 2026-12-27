#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3F1F0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void func_15103800(void);

void level_wmp_main_war_init(void) {
    func_15103800();
}

typedef struct Game3F1F0State {
    void *owner;
    u8 index;
    s8 flag;
    s16 randomValue;
    s8 unk8;
    u8 pad9[3];
    s32 values[8];
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    s16 unk3C;
    u8 pad3E[2];
    f32 positionX;
    f32 positionZ;
    f32 radius;
} Game3F1F0State;

typedef struct Game3F1F0Descriptor {
    u8 pad0[0x15];
    s8 unk15;
    u8 pad16;
    s8 unk17;
    s32 index;
    u8 pad1C[0x24];
} Game3F1F0Descriptor;

void bzero(void *arg0, s32 arg1);
void *memcpy(void *, const void *, u32);
Zone *func_151438D8(s32 arg0, s32 arg1, u16 arg2, Zone *arg3);

s32 zone_create_damage_stages(void *owner) {
    Game3F1F0State state;
    Game3F1F0Descriptor descriptor;
    u8 *object;
    u8 i;
    s8 flag;

    bzero(&state, sizeof(state));
    state.unk8 = 0;
    state.randomValue = (random_u32() % 121U) + 0x12C;
    state.owner = owner;
    state.index = ((s32 *)owner)[7];
    if (state.index >= 4) {
        flag = 1;
    } else {
        flag = 0;
    }
    state.flag = flag;

    for (i = 0; i < 8; i++) {
        state.values[i] = (s32)placed_object_find_by_id(gDamageStageObjectIds[i][state.index]);
    }

    state.unk3C = 0;
    state.unk2C = 0.0f;
    state.unk30 = 0.0f;
    state.unk34 = 0.0f;
    state.unk38 = 0.0f;
    {
        Zone *position;

        descriptor.unk15 = 3;
        descriptor.unk17 = 0x15;
        descriptor.index = state.index;
        position = func_151438D8(0, gZoneCount, 0x11A0, (Zone *)&descriptor);
        if (position != 0) {
            state.positionX = position->x;
            state.positionZ = position->z;
            state.radius = position->halfWidth;
        } else {
            state.radius = 10.0f;
        }
    }

    object = timer_callback_object_create(0x12C, -1, -1, -1, 0, 0x38, 0x4C, 0xFF, 1);
    if (object != 0) {
        memcpy(object + 0x28, &state, sizeof(state));
    }

    return 1;
}
