#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_43B20.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void func_15016670(void) {
    D_800D18C0 = 0;
}
void func_15016680(void) {
    D_800D212C = NULL;
}

void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
s32 func_1502B7F0(SpawnPoint **arg0, s32 arg1, ...);

void func_15016690(s32 level) {
    u32 count;

    D_800D2120 = -1;
    D_800D2124 = -1;
    count = func_1502B7F0(&D_800D212C, 3, 0xC, level, 6) / sizeof(SpawnPoint);
    D_800D2128 = count;

    if (count == 0) {
        D_800D212C = func_10003C40(sizeof(SpawnPoint), 1, 0, 0);
        D_800D2128 = 1;
        if (D_800D20FC != 0) {
            D_800D212C->x = D_800D20FC->x;
            D_800D212C->y = D_800D20FC->y;
            D_800D212C->z = D_800D20FC->z;
            D_800D212C->cameraX = D_800D20FC->x + 100;
            D_800D212C->cameraY = D_800D20FC->y + 100;
            D_800D212C->cameraZ = D_800D20FC->z;
            D_800D212C->pitch = 0;
            D_800D212C->heading = D_800D20FC->heading;
            D_800D212C->unk_15 = 0;
            return;
        }

        D_800D212C->x = 0xE10;
        D_800D212C->y = -0xC80;
        D_800D212C->z = -0x898;
        D_800D212C->cameraX = D_800D212C->cameraY = D_800D212C->cameraZ = 1000.0f;
        D_800D212C->pitch = 0;
        D_800D212C->heading = 0;
        D_800D212C->unk_15 = 0;
    }
}
