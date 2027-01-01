#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_smoke_column_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The one model id (0xE2) and its scale that actor_burst_with_smoke_column gives to model_effect_emit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gActorSmokeBurstModelIds[1] = { 226 };
const f32 gActorSmokeBurstScales[1] = { 1.0f };

void actor_burst_into_parts(Actor *, u8, u8, u8, u8, u8, u8, s32);
void model_effect_emit(RandomModelBurst *, const void *, const void *, u32, f32, u8, u8, s32);
void smoke_column_create(void *, s16, u8, s32);

void actor_burst_with_smoke_column(Actor *actor, u8 eventKey, s32 group) {
    Vec3f smokePosition;
    Vec3f burstPosition;
    RandomModelBurst packet;

    {
        s16 smokeLifetime;

        smokePosition.x = actor->x_position;
        smokePosition.y = actor->y_position;
        smokePosition.z = actor->z_position;
        burstPosition.x = actor->x_position;
        burstPosition.y = actor->y_position + 30.0f;
        burstPosition.z = actor->z_position;
        smokeLifetime = (random_u32() % 201U) + 0x1F4;
        smoke_column_create(&smokePosition, smokeLifetime, eventKey, group);
    }
    packet.countBase = 0xF;
    packet.countRange = 8;
    packet.position = burstPosition;
    packet.yawBase = 0;
    packet.yawRange = 0xFF;
    packet.pitchBase = -0x40;
    packet.pitchRange = 0x29;
    packet.lifeBase = 0x27;
    packet.lifeRange = 0x14;
    packet.sizeBase = 0.305f;
    packet.sizeRange = 0.305f;
    packet.speedBase = 8.0f;
    packet.speedRange = 10.0f;
    packet.gravityBase = -0.8f;
    packet.gravityRange = 0.344f;
    packet.spinRange = 26.411001f;
    model_effect_emit(&packet, gActorSmokeBurstModelIds, gActorSmokeBurstScales, 1, 40.0f, 0, eventKey, group);
    actor_burst_into_parts(actor, 1, 1, 1, 0, 0, eventKey, group);
}
