#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/camera_command_queue.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void camera_push_command(void *camera, s32 type, void *data) {
    Camera *view = camera;

    gViewCommandQueues[view->viewIndex].commands[gViewCommandQueues[view->viewIndex].writeIndex].type = type;
    gViewCommandQueues[view->viewIndex].commands[gViewCommandQueues[view->viewIndex].writeIndex].data.pointer = data;
    gViewCommandQueues[view->viewIndex].writeIndex++;
    if (gViewCommandQueues[view->viewIndex].writeIndex == 20) {
        gViewCommandQueues[view->viewIndex].writeIndex = 0;
    }
}

ViewCommand *camera_command_next(u8 *camera) {
    Camera *view = (Camera *)camera;
    ViewCommand *result;

    result = &gViewCommandQueues[view->viewIndex].commands[gViewCommandQueues[view->viewIndex].readIndex++];
    if (gViewCommandQueues[view->viewIndex].readIndex == 20) {
        gViewCommandQueues[view->viewIndex].readIndex = 0;
    }
    return result;
}
void camera_clear_commands(void *camera) {
    Camera *view = camera;

    gViewCommandQueues[view->viewIndex].readIndex = 0;
    gViewCommandQueues[view->viewIndex].writeIndex = 0;
}

s32 camera_command_is_empty(void *camera) {
    Camera *view = camera;

    return gViewCommandQueues[view->viewIndex].readIndex == gViewCommandQueues[view->viewIndex].writeIndex;
}
