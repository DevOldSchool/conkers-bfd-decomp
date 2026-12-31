#include "types.h"
#include <PR/gbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/creature_flock_vertex_flap.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

f32 math_cos(f32);
f32 math_sin(f32);

void creature_flock_flap_vertices(f32 *angle, Vtx *vertices, f32 radius, f32 *angleStep,
                   f32 maxAngle, f32 minAngle, u8 *indices, u8 count) {
    s32 i;
    f32 cosine;
    f32 sine;
    s32 x;
    s32 y;
    f32 velocity;
    f32 current;

    current = *angle;
    velocity = *angleStep;
    sine = math_sin(current * 0.017453292f) * radius;
    cosine = math_cos(current * 0.017453292f);
    count = count >> 1;
    x = (s16)(cosine * radius);
    y = (s16)sine;
    for (i = 0; i < count; i++) {
        vertices[indices[i]].v.ob[0] = -x;
        vertices[indices[i]].v.ob[1] = y;
        vertices[indices[i + count]].v.ob[0] = x;
        vertices[indices[i + count]].v.ob[1] = y;
    }
    *angle += velocity * gFrameTicks;
    if (maxAngle <= *angle) {
        *angleStep = -velocity;
        *angle = maxAngle;
    } else if (*angle <= minAngle) {
        *angleStep = -velocity;
        *angle = minAngle;
    }
}
