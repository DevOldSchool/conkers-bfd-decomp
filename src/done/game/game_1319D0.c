#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1319D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */


void level_wmp_tank_camera_update(struct108 *arg0) {
    f32 targetDistance;
    struct127 *actor;

    if ((arg0->zoneSubtype != 0) || (arg0->zoneCommandApplied == 0)) {
        arg0->targetHeight = 117.0f;
        arg0->defaultHeight = 117.0f;
        arg0->targetDistance = 370.0f;
        arg0->targetVerticalOffset = 77.0f;
    }
    actor = arg0->actor;
    if ((actor->xz_velocity < 50.0f) && (arg0->collisionFree == 0)) {
        targetDistance = arg0->targetDistance;
        if ((0.5f * targetDistance) < (arg0->distance - targetDistance)) {
            func_15128774(arg0, actor);
        }
    }
}
