#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/level_init_barn_arena.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void vertex_effect_create(u8, u8, s16, s16, s16, f32, u16, f32, s8, s8, u8, u8, u8, u8, u8, u8);
void barn_arena_create_sparking_walls(void);

void level_w1_barn_arena_init(void) {
    vertex_effect_create(1, 0xD8, -0xDAC, 0, 0x4BB, 0.0f, 0x3A98, 30.0f,
                  0x4D, 0xF, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F, 0x7F);
    barn_arena_create_sparking_walls();
}

typedef struct SparkBurstActor {
    u8 unk_0[0x3B];
    u8 actorKey;
} SparkBurstActor;

typedef struct {
    SparkBurstActor *owner;
    u8 actorKey;
    u8 unk_5[3];
} SparkBurstOwner;

typedef struct {
    void *owner;
    f32 value;
    u8 type;
    u8 pad9[3];
} ElectricRingParams;

void *memcpy(void *, const void *, u32);

void actor_spark_bursts_create(SparkBurstActor *owner, s32 arg1, s32 arg2) {
    SparkBurstOwner packet;
    u8 *object;

    packet.owner = owner;
    packet.actorKey = owner->actorKey;
    object = timer_callback_object_create(0x12C, -1, 0x45, -1, 0, 0, 8, 0xFF, 1);
    if (object != 0) {
        memcpy(object + 0x28, &packet, sizeof(packet));
    }
}

void zone_create_electric_ring(void *owner) {
    ElectricRingParams packet;
    TimedEffect *effect;

    packet.owner = owner;
    packet.value = 0.0f;
    packet.type = ((Zone *)owner)->disabled;
    effect = timer_callback_object_create(0x12C, -1, 0x46, -1, 0, 0x39, 0xC, 0xFF, 1);
    if (effect != 0) {
        memcpy(effect + 1, &packet, 0xC);
    }
}
