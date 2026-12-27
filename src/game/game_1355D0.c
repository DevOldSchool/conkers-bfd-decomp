#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1355D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The one model id (0xE2) and its scale that func_15108120 gives to model_effect_emit.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800A2430[1] = { 226 };
const f32 D_800A2434[1] = { 1.0f };

void actor_burst_into_parts(Actor *, u8, u8, u8, u8, u8, u8, s32);
void model_effect_emit(Game152190Config *, const void *, const void *, u32, f32, u8, u8, s32);
void smoke_column_create(void *, s16, u8, s32);

void func_15108120(Actor *arg0, u8 arg1, s32 group) {
    Vec3f target;
    Vec3f source;
    Game152190Config packet;

    {
        s16 r;

        target.x = arg0->x_position;
        target.y = arg0->y_position;
        target.z = arg0->z_position;
        source.x = arg0->x_position;
        source.y = arg0->y_position + 30.0f;
        source.z = arg0->z_position;
        r = (random_u32() % 201U) + 0x1F4;
        smoke_column_create(&target, r, arg1, group);
    }
    packet.countBase = 0xF;
    packet.countRange = 8;
    packet.position = source;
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
    model_effect_emit(&packet, D_800A2430, D_800A2434, 1, 40.0f, 0, arg1, group);
    actor_burst_into_parts(arg0, 1, 1, 1, 0, 0, arg1, group);
}
