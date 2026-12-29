#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_49BE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void rumble_stop_all(void);
void func_15016680(void);

void level_request_change(s32 arg0, s32 level, s32 arg2, s32 arg3, s32 arg4) {
    rumble_stop_all();
    gLevelChangeAirUsedTicks = 0;

    switch (arg0) {
        case 4:
        case 6:
            D_800BEA00 = arg4;
            D_800BEA04 = arg3;
            gNextLevel = level;
            gLevelEntrances[0] = arg2;
            gLevelChange = 2;
            break;
        case 1:
            gLevelChange = 3;
            gNextLevel = level;
            gLevelChangeAirUsedTicks = gFirstActorAirUsedTicks;
            break;
        case 2:
            gLevelChange = 3;
            gNextLevel = level;
            gLevelEntrances[0] = arg2;
            gLevelChangeAirUsedTicks = gFirstActorAirUsedTicks;
            break;
        case 3:
            if (gMultiplayer == 0) {
                gLevelChange = 4;
                func_15016680();
            }
            break;
        case 5:
            gNextLevel = LEVEL_INTRO_CUTSCENE;
            gLevelChange = 1;
            break;
        case 0:
            break;
    }
}
