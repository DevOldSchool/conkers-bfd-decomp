#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/zones/zone_sampling.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

typedef struct ZoneSampleBounds {
    s16 x, y, z;
    s16 halfWidth, height, halfDepth;
    u8 unk_C[4];
    f32 yaw;
    u8 disabled, kindAndShape;
} ZoneSampleBounds;
f32 cosf(f32);
f32 sinf(f32);
u32 osGetCount(void);

void zone_sample_xz_and_heights(ZoneSampleBounds *zone, f32 *x, f32 *z, f32 *top, f32 *bottom) {
    switch (zone->kindAndShape & 3) {
    default:
        *x = (f32) zone->x;
        *z = (f32) zone->z;
        *top = (f32) zone->y + (f32) zone->height;
        *bottom = (f32) zone->y - (f32) zone->height;
        return;
    case 2:
        {
            f32 angle2;
            f32 sine2;
            f32 cosine2;
            f32 offsetX;
            f32 offsetZ;

            angle2 = zone->yaw * 0.017453292f;
            sine2 = sinf(angle2);
            cosine2 = cosf(angle2);
            offsetX = ((f32) ((osGetCount() * random_u32()) & 0xFFFF)) * 0.000015259022f * (2.0f * (f32) zone->halfWidth) + (f32) -zone->halfWidth;
            offsetZ = ((f32) ((osGetCount() * random_u32()) & 0xFFFF)) * 0.000015259022f * (2.0f * (f32) zone->halfDepth) + (f32) -zone->halfDepth;
            *x = (f32) zone->x + (offsetX * cosine2 + offsetZ * sine2);
            *z = (f32) zone->z + (offsetZ * cosine2 - offsetX * sine2);
            *top = (f32) zone->y + (f32) zone->height;
            *bottom = (f32) zone->y;
        }
        break;
    case 0:
        {
            f32 angle0;
            f32 sine0;
            f32 cosine0;
            f32 distance0;

            angle0 = ((f32) ((osGetCount() * random_u32()) & 0xFFFF)) * 0.000015259022f * 2.0f * 3.1415927f;
            sine0 = sinf(angle0);
            cosine0 = cosf(angle0);
            distance0 = ((f32) ((osGetCount() * random_u32()) & 0xFFFF)) * 0.000015259022f * (f32) zone->halfWidth;
            *x = (f32) zone->x + distance0 * cosine0;
            *z = (f32) zone->z - distance0 * sine0;
            *top = (f32) zone->y + (f32) zone->height;
            *bottom = (f32) zone->y;
        }
        break;
    case 1:
        {
            f32 angle1;
            f32 sine1;
            f32 cosine1;
            f32 distance1;

            angle1 = ((f32) ((osGetCount() * random_u32()) & 0xFFFF)) * 0.000015259022f * 2.0f * 3.1415927f;
            sine1 = sinf(angle1);
            cosine1 = cosf(angle1);
            distance1 = ((f32) ((osGetCount() * random_u32()) & 0xFFFF)) * 0.000015259022f * (f32) zone->halfWidth;
            *x = (f32) zone->x + distance1 * cosine1;
            *z = (f32) zone->z - distance1 * sine1;
            *top = (f32) zone->y + (f32) zone->halfWidth;
            *bottom = (f32) zone->y - (f32) zone->halfWidth;
        }
        return;
    }
}
