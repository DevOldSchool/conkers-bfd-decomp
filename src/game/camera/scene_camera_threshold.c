#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/camera/scene_camera_threshold.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_single_function_units_up_to_256_bytes.md
 */


s32 scene_camera_above_threshold(s32 level) {
    if (gSceneHeader->testCameraHeight == 1) {
        s32 value = (s32) gCameras->position.y;
        if (gSceneHeader->threshold < value) {
            return 1;
        }
    }
    return 0;
}
