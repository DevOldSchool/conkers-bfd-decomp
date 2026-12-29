#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3D5C0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

typedef struct Game3D5C0PositionBlock {
    f32 values[6];
} Game3D5C0PositionBlock;

/* The upper and lower end of six hanging lines, which level_w1_poo_cabin_init copies one by one into the request it
 * passes to func_151ACBD4.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game3D5C0PositionBlock D_800963A0[6] = {
    { { 17.0f, 96.0f, -1183.0f, 17.0f, -983.0f, -1183.0f } },
    { { 321.0f, 530.0f, -1506.0f, 321.0f, -8.0f, -1506.0f } },
    { { 585.0f, 642.0f, -1579.0f, 585.0f, -369.0f, -1579.0f } },
    { { 832.0f, 149.0f, -1461.0f, 832.0f, -1077.0f, -1461.0f } },
    { { 432.0f, 630.0f, -777.0f, 432.0f, -589.0f, -777.0f } },
    { { 440.0f, -260.0f, -601.0f, 440.0f, -1246.0f, -601.0f } },
};

typedef struct Game3D5C0Request {
    s8 enabled;
    u8 pad1[3];
    Game3D5C0PositionBlock position;
    f32 distance;
    s8 unused;
} Game3D5C0Request;

void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);
void func_151ACBD4(Game3D5C0Request *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void level_w1_poo_cabin_init(void) {
    Game3D5C0Request request;
    s32 i;
    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[0x50 / 4], 0, -1, 0, 0, 0, -8);
    texture_scroll_add(gLevelDisplayLists[1], gSharedTextureIds[0x50 / 4], 0, -1, 0, 1, 0, -8);
    request.unused = 0;
    for (i = 0; i < 6; i++) {
        request.position = D_800963A0[i];
        request.enabled = i + 1;
        request.distance = fabsf(request.position.values[1] - request.position.values[4]);
        func_151ACBD4(&request, 0);
    }
}
