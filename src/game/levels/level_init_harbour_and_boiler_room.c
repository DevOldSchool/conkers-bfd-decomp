#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/level_init_harbour_and_boiler_room.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void level_w2_harbour_init(void) {
    typedef struct {
        u8 ticks[3];
    } HarbourScrollCounters;
    HarbourScrollCounters *counters = (HarbourScrollCounters *)&gHarbourScrollTicks;

    counters->ticks[0] = counters->ticks[1] = counters->ticks[2] = 0;
    ((PlacedObject *)placed_object_find_by_id(0xF6))->unk_7C.f = 2.0f;
    gPatchMeshStarted = 0;
}

void *memcpy(void *, const void *, u32);

typedef struct Game3D9A0Packet {
    void *owner;
    u8 type;
    u8 pad5;
    s16 x;
    s16 y;
    s16 z;
} Game3D9A0Packet;

void actor_start_effect_electrified(Actor *arg0) {
    light_effect_create_on_actor(arg0, 2, 2, 0x12C, 0x1E, 0x64, 0xC8, 0xFF, 0xFF, 1);
    {
        Game3D9A0Packet packet;
        TimedEffect *object;

        packet.owner = arg0;
        packet.type = ((Actor *)packet.owner)->unique_id;
        packet.x = 0;
        packet.y = 0;
        packet.z = 0;
        object = timer_callback_object_create(0x12C, -1, 0x50, -1, 0, 0x3D, 0xC, 0xFF, 1);
        if (object != 0) {
            memcpy(object + 1, &packet, sizeof(packet));
        }
    }
}

void level_w2_boilerroom_init(void) {
    s32 i;

    gBoilerRoomEffectResetByte = 0;
    gEventEffect2Flag = 0;
    for (i = 0; i < 14; i++) {
        gBoilerRoomEffectResetArray0[i] = 0;
        gBoilerRoomEffectResetArray1[i] = 0;
    }
}
