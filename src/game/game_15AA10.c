#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_15AA10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void camera_push_command(void *arg0, s32 arg1, void *arg2) {
    Camera *view = arg0;

    gViewCommandQueues[view->viewIndex].commands[gViewCommandQueues[view->viewIndex].writeIndex].type = arg1;
    gViewCommandQueues[view->viewIndex].commands[gViewCommandQueues[view->viewIndex].writeIndex].data.pointer = arg2;
    gViewCommandQueues[view->viewIndex].writeIndex++;
    if (gViewCommandQueues[view->viewIndex].writeIndex == 20) {
        gViewCommandQueues[view->viewIndex].writeIndex = 0;
    }
}

ViewCommand *camera_command_next(u8 *arg0) {
    Camera *view = (Camera *)arg0;
    ViewCommand *result;

    result = &gViewCommandQueues[view->viewIndex].commands[gViewCommandQueues[view->viewIndex].readIndex++];
    if (gViewCommandQueues[view->viewIndex].readIndex == 20) {
        gViewCommandQueues[view->viewIndex].readIndex = 0;
    }
    return result;
}
void camera_clear_commands(void *arg0) {
    Camera *view = arg0;

    gViewCommandQueues[view->viewIndex].readIndex = 0;
    gViewCommandQueues[view->viewIndex].writeIndex = 0;
}

s32 camera_command_is_empty(void *arg0) {
    Camera *view = arg0;

    return gViewCommandQueues[view->viewIndex].readIndex == gViewCommandQueues[view->viewIndex].writeIndex;
}
