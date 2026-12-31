#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/system/game_bss_clear.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void bzero(void *arg0, s32 arg1);

void game_clear_bss(void) {
    bzero(&gCollisionTriangleEnd, (u8 *)&gCheatFlags - (u8 *)&gCollisionTriangleEnd);
    bzero(&gAudioHeapStorage, 0x3E000);
}
