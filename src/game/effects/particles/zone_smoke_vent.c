#include "types.h"

/*
 * Reviewed source unit: src/game/effects/particles/zone_smoke_vent.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_small_units_3D6F0_3FC30.md
 */

typedef struct SmokeVentScatterParams {
    s8 flags;
    u8 unk_1[3];
    s32 zone;
    f32 rate;
    f32 randomRate;
    f32 circle[5];
    s8 eventMode;
    s8 testCallback;
    s8 emitCallback;
} SmokeVentScatterParams;

void *scatter_effect_create(void *, s16, s32, u8, s32);

void zone_create_smoke_vent_scatter(s32 zone, s32 slot) {
    SmokeVentScatterParams descriptor;

    descriptor.flags = 7;
    descriptor.zone = zone;
    descriptor.circle[0] = 0.0f;
    descriptor.circle[1] = 0.0f;
    descriptor.circle[2] = 0.0f;
    descriptor.circle[3] = 0.0f;
    descriptor.circle[4] = 0.0f;
    descriptor.eventMode = 0;
    descriptor.testCallback = -1;
    descriptor.emitCallback = 3;
    descriptor.rate = 7.0e-08f;
    descriptor.randomRate = 0.00000018f;
    scatter_effect_create(&descriptor, -1, 0, 0xFF, 0);
}
