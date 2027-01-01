#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/ui/hud_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void player_reset_health_display(void) {
    if ((gMultiplayer == 0) && !(gTaskDoneBits[TASK_THE_TABLE_PROBLEM >> 3] & (1 << (TASK_THE_TABLE_PROBLEM & 7)))) {
        gHealthPiecesTarget = gHealthPiecesShown = 3;
        return;
    }
    gHealthPiecesTarget = gHealthPiecesShown = 6;
}

void bzero(void *arg0, s32 arg1, void *arg2);
void guPerspective(void *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6);

void hud_reset(void) {
    f32 *value;
    AirBubble *entry;
    s32 entryIndex;

    gTimerDisplayEnabled = 0;
    gHealthPieceModel = 0;
    gHealthDisplayAngle[0] = 0.0f;
    gHealthDisplayAngle[1] = 0.0f;
    gHealthDisplayAngle[2] = 0.0f;
    gHealthDisplayPosition.x = gHealthDisplayPositions[0];
    gHealthDisplayPosition.y = gHealthDisplayPositions[1];
    gHealthDisplayPosition.z = gHealthDisplayPositions[2];
    gHealthDisplayTicks = 0;
    gFallingHealthPieces = NULL;

    for (entryIndex = 0; entryIndex < 6; entryIndex++) {
        gHealthPieceScales[entryIndex] = 1.0f;
    }

    for (entryIndex = 0; entryIndex < 6; entryIndex++) {
        entry = &gAirBubbles[entryIndex];
        entry->state = 0;
    }
    gAirBubbleTicks = 0;

    bzero(&gAirGauge, 0xC0, gHealthDisplayAngle);
    guPerspective(&gHudPerspective, &gHudPerspectiveNorm, 50.0f, 60.6f, 53.0f, 20000.0f, 1.0f);
}
