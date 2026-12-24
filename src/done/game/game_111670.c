#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_111670.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_resource_helpers.md
 */

f32 func_15047D60(f32);
f32 func_15047C00(f32);

void func_150E41C0(void) {
    s32 x;
    s32 y;
    s32 z;
    f32 zero = 0.0f;
    f32 horizontal;
    f32 depth;
    f32 trig;
    f32 cosine;
    f32 angle;

    x = (s32)D_800DBFF0->position.x;
    y = (s32)D_800DBFF0->position.y;
    z = (s32)D_800DBFF0->position.z;
    angle = D_800DBFF0->pitchRadians;
    trig = func_15047D60(angle);
    cosine = func_15047C00(angle);
    horizontal = 500.0f * trig;
    depth = -500.0f * cosine;
    angle = D_800DBFF0->viewYawRadians;
    trig = func_15047D60(angle);
    cosine = func_15047C00(angle);
    x = (s32)((f32)x + (zero + (depth * trig)));
    z = (s32)((f32)z + ((depth * cosine) - zero));
    y = (s32)((f32)y + horizontal);
    D_800D99F0[0] = x;
    D_800D99F0[2] = z;
    D_800D99F0[1] = y;
}
/* Call context: func_1510F8CC: matched US definition in src/game/game_13BB20.c */
s32 func_1510F8CC(s32);

void func_150E4550(f32, f32, f32, s32, s32, s32, s32); /* extern */
s32 func_1510F8D8(s32, s32, s32, s32 *);        /* extern */

void func_150E42F8(s32 arg0) {
    s32 x;
    s32 y;
    s32 z;
    s32 baseX;
    s32 result;
    s32 baseZ;
    s32 index;
    s32 i;
    f32 limit;
    s16 *(*surface)[3];

    surface = NULL;
    limit = -10000.0f;
    baseX = (s32) D_800D99F0[0];
    baseZ = (s32) D_800D99F0[2];
    for (i = 0; i < arg0; i++) {
        y = 10000;
        x = ((s32)func_150ADA20() % 500) + baseX;
        z = ((s32)func_150ADA20() % 500) + baseZ;
        y = func_1510F8D8(x, y, z, (s32 *)&surface);
        if ((limit != (f32) y) && (surface != NULL)) {
            index = surface - D_800DBE3C;
            if ((index >= 0) && (index < D_800DBE4C)) {
                result = func_1510F8CC(D_800DBE5C[index]);
                if (result != 0) {
                    func_150E4550((f32) x, (f32) y, (f32) z, 0, result, (s32)surface, 0xFF);
                }
            }
        }
    }
}
void func_150E4514(s32 arg0) {
    func_150E41C0();
    func_150E42F8(arg0 / 30);
}
