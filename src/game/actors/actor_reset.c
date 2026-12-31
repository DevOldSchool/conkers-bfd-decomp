#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_reset.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */

void bzero(void *arg0, s32 arg1);

void actors_reset(void) {
    bzero(gActors, 0x4F4C);
    gActorResetWord = 0;

    if (gPlayerState.viewMode == 2) {
        *(u8 *)&gActorResetViewMode = 2;
    } else if (gPlayerState.viewMode == 3) {
        *(u8 *)&gActorResetViewMode = 3;
    } else if (gPlayerState.viewMode == 4) {
        *(u8 *)&gActorResetViewMode = 4;
    } else {
        *(u8 *)&gActorResetViewMode = 0;
    }

    gActorShotRequestsPending = 0;
    bzero(&gModelAnimationState, 0x18);
    gModelAnimationState.scrollStep = 1;
    gCutsceneLipSyncActorIndex = 0;
}
