#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/liquids/spray_emitter_diameter.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

typedef struct SpraySource {
    s16 x, y, z, radius;
    u8 unk_8[4];
    f32 pitch;
    f32 yaw;
    u8 unk_14[2];
    u8 flags;
    u8 unk_17[4];
    u8 style;
} SpraySource;

typedef struct SpraySourceParams {
    s16 yaw, yawSpread, pitch, pitchRange;
    f32 x, y, z;
    f32 deltaX, deltaY, deltaZ;
    f32 speedBase, speedRange, rateBase, rateRange, widthBase, widthRange;
    s16 alphaBase, alphaRange;
    f32 gravityBase, gravityRange;
    s16 timerBase, timerRange;
    s32 capacityBase, capacityRange;
} SpraySourceParams;

void spray_emitter_create(void *, u8);

s32 spray_emitter_create_across_diameter(SpraySource *source) {
    SpraySourceParams descriptor;
    f32 sine;
    f32 cosine;

    source->flags |= 4;
    descriptor.rateBase = (f32)source->radius * 0.19600001f * 0.0021881838f;
    descriptor.rateRange = 0.0f;
    descriptor.capacityBase = 4;
    descriptor.capacityRange = 2;
    descriptor.alphaBase = 100;
    descriptor.alphaRange = 100;
    descriptor.timerBase = 40;
    descriptor.timerRange = 20;
    descriptor.widthBase = 7.0f;
    descriptor.widthRange = 6.0f;
    descriptor.speedBase = 20.1f;
    descriptor.speedRange = 7.5f;
    descriptor.gravityBase = 0.4f;
    descriptor.gravityRange = 0.60700005f;
    descriptor.yaw = (s32)(source->yaw * 0.7111111f);
    descriptor.yawSpread = 20;
    descriptor.pitch = (s32)(source->pitch * 0.7111111f - 64.0f);
    descriptor.pitchRange = 8;
    math_polar_to_xy((s16)(descriptor.yaw - 64), source->radius, &cosine, &sine);
    descriptor.x = source->x - cosine;
    descriptor.y = source->y;
    descriptor.z = source->z - sine;
    descriptor.deltaX = 2.0f * cosine;
    descriptor.deltaY = 0.0f;
    descriptor.deltaZ = 2.0f * sine;
    spray_emitter_create(&descriptor, source->style);
    return 1;
}
