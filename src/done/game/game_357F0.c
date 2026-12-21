#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_357F0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

typedef struct Game357F0Region {
    s16 x, y, z;
    s16 radiusX, radiusY, radiusZ;
    u8 pad0C[4];
    f32 angle;
    u8 byte14, flags;
} Game357F0Region;
f32 func_15047C00(f32);
f32 func_15047D60(f32);
u32 func_10024770(void);

void func_15008340(Game357F0Region *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    switch (arg0->flags & 3) {
    default:
        *arg1 = (f32) arg0->x;
        *arg2 = (f32) arg0->z;
        *arg3 = (f32) arg0->y + (f32) arg0->radiusY;
        *arg4 = (f32) arg0->y - (f32) arg0->radiusY;
        return;
    case 2:
        {
            f32 angle2;
            f32 sine2;
            f32 cosine2;
            f32 offsetX;
            f32 offsetZ;

            angle2 = arg0->angle * 0.017453292f;
            sine2 = func_15047D60(angle2);
            cosine2 = func_15047C00(angle2);
            offsetX = ((f32) ((func_10024770() * func_150ADA20()) & 0xFFFF)) * 0.000015259022f * (2.0f * (f32) arg0->radiusX) + (f32) -arg0->radiusX;
            offsetZ = ((f32) ((func_10024770() * func_150ADA20()) & 0xFFFF)) * 0.000015259022f * (2.0f * (f32) arg0->radiusZ) + (f32) -arg0->radiusZ;
            *arg1 = (f32) arg0->x + (offsetX * cosine2 + offsetZ * sine2);
            *arg2 = (f32) arg0->z + (offsetZ * cosine2 - offsetX * sine2);
            *arg3 = (f32) arg0->y + (f32) arg0->radiusY;
            *arg4 = (f32) arg0->y;
        }
        break;
    case 0:
        {
            f32 angle0;
            f32 sine0;
            f32 cosine0;
            f32 distance0;

            angle0 = ((f32) ((func_10024770() * func_150ADA20()) & 0xFFFF)) * 0.000015259022f * 2.0f * 3.1415927f;
            sine0 = func_15047D60(angle0);
            cosine0 = func_15047C00(angle0);
            distance0 = ((f32) ((func_10024770() * func_150ADA20()) & 0xFFFF)) * 0.000015259022f * (f32) arg0->radiusX;
            *arg1 = (f32) arg0->x + distance0 * cosine0;
            *arg2 = (f32) arg0->z - distance0 * sine0;
            *arg3 = (f32) arg0->y + (f32) arg0->radiusY;
            *arg4 = (f32) arg0->y;
        }
        break;
    case 1:
        {
            f32 angle1;
            f32 sine1;
            f32 cosine1;
            f32 distance1;

            angle1 = ((f32) ((func_10024770() * func_150ADA20()) & 0xFFFF)) * 0.000015259022f * 2.0f * 3.1415927f;
            sine1 = func_15047D60(angle1);
            cosine1 = func_15047C00(angle1);
            distance1 = ((f32) ((func_10024770() * func_150ADA20()) & 0xFFFF)) * 0.000015259022f * (f32) arg0->radiusX;
            *arg1 = (f32) arg0->x + distance1 * cosine1;
            *arg2 = (f32) arg0->z - distance1 * sine1;
            *arg3 = (f32) arg0->y + (f32) arg0->radiusX;
            *arg4 = (f32) arg0->y - (f32) arg0->radiusX;
        }
        return;
    }
}
