#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_15AA10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void camera_push_command(void *arg0, s32 arg1, void *arg2) {
    struct108 *view = arg0;

    D_800DC2B0[view->viewIndex].commands[D_800DC2B0[view->viewIndex].writeIndex].type = arg1;
    D_800DC2B0[view->viewIndex].commands[D_800DC2B0[view->viewIndex].writeIndex].data.pointer = arg2;
    D_800DC2B0[view->viewIndex].writeIndex++;
    if (D_800DC2B0[view->viewIndex].writeIndex == 20) {
        D_800DC2B0[view->viewIndex].writeIndex = 0;
    }
}

ViewCommand *func_1512D604(u8 *arg0) {
    struct108 *view = (struct108 *)arg0;
    ViewCommand *result;

    result = &D_800DC2B0[view->viewIndex].commands[D_800DC2B0[view->viewIndex].readIndex++];
    if (D_800DC2B0[view->viewIndex].readIndex == 20) {
        D_800DC2B0[view->viewIndex].readIndex = 0;
    }
    return result;
}
void func_1512D66C(void *arg0) {
    struct108 *view = arg0;

    D_800DC2B0[view->viewIndex].readIndex = 0;
    D_800DC2B0[view->viewIndex].writeIndex = 0;
}

s32 func_1512D6B0(void *arg0) {
    struct108 *view = arg0;

    return D_800DC2B0[view->viewIndex].readIndex == D_800DC2B0[view->viewIndex].writeIndex;
}
