#include "types.h"

/*
 * Reviewed source unit: src/game/game_19EAB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

void func_151717FC(PlacedObject *, f32, f32, f32, f32, f32, s32, s32, s32, s32, f32, u8, s32);

void func_15171600(PlacedObject *arg0, u8 arg1, s32 group) {
    switch (arg0->objectId) { /* irregular */
    case 0xEB:
        func_151717FC(arg0, 400.0f, 500.0f, 0.0f, -1270.0f, 0.0f, 2, 5, 0x14, 0x14, 1.0f, arg1, group);
        return;
    case 0xF6:
        func_151717FC(arg0, 200.0f, 400.0f, -1800.0f, -1000.0f, -1200.0f, 2, 5, 4, 0xA, 1.0f, arg1, group);
        return;
    case 0xF8:
        func_151717FC(arg0, 100.0f, 160.0f, -2500.0f, -650.0f, 0.0f, 2, 5, 4, 4, 0.5f, arg1, group);
        return;
    case 0xF9:
        func_151717FC(arg0, 200.0f, 100.0f, 100.0f, -300.0f, 0.0f, 1, 5, 4, 4, 1.0f, arg1, group);
        return;
    }
}
void particle_sprite_scatter_on_square(f32 (*)[3], f32, f32, s32, f32, s32, s32, s32, u8, s32);

void func_151717FC(PlacedObject *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   f32 arg10, u8 arg11, s32 group) {
    f32 vertices[4][3];
    f32 x;
    f32 y;
    f32 z;

    x = arg0->x + arg3;
    y = arg0->y + arg4;
    z = arg0->z + arg5;
    vertices[0][0] = arg1 + x;
    vertices[0][1] = y;
    vertices[0][2] = arg2 + z;
    vertices[1][0] = x - arg1;
    vertices[1][1] = y;
    vertices[1][2] = arg2 + z;
    vertices[2][0] = x - arg1;
    vertices[2][1] = y;
    vertices[2][2] = z - arg2;
    vertices[3][0] = arg1 + x;
    vertices[3][1] = y;
    vertices[3][2] = z - arg2;
    particle_sprite_scatter_on_square(vertices, x, z, arg7, arg10, arg6, arg8, arg9, arg11, group);
}
