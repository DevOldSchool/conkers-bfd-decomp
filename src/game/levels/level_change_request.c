#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_change_request.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void rumble_stop_all(void);
void respawn_clear_points(void);

void level_request_change(s32 request, s32 level, s32 entrance, s32 viewMode, s32 playerMask) {
    rumble_stop_all();
    gLevelChangeAirUsedTicks = 0;

    switch (request) {
        case 4:
        case 6:
            gNextPlayerMask = playerMask;
            gNextViewMode = viewMode;
            gNextLevel = level;
            gLevelEntrances[0] = entrance;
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
            gLevelEntrances[0] = entrance;
            gLevelChangeAirUsedTicks = gFirstActorAirUsedTicks;
            break;
        case 3:
            if (gMultiplayer == 0) {
                gLevelChange = 4;
                respawn_clear_points();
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
