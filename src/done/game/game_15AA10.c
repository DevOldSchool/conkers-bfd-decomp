#include "types.h"

/*
 * Reviewed source unit: src/game/game_15AA10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

typedef struct Game15AA10Command {
    s32 type;
    void *data;
} Game15AA10Command;

/* One 20-entry command ring per view; game_32740 allocates them. */
typedef struct Game15AA10Queue {
    Game15AA10Command commands[20];
    u8 padA0[8];
    s32 readIndex;
    s32 writeIndex;
} Game15AA10Queue;

extern struct Game15AA10Queue *D_800DC2B0;

void func_1512D560(void *arg0, s32 arg1, void *arg2) {
    struct108 *view = arg0;

    D_800DC2B0[view->unk23D].commands[D_800DC2B0[view->unk23D].writeIndex].type = arg1;
    D_800DC2B0[view->unk23D].commands[D_800DC2B0[view->unk23D].writeIndex].data = arg2;
    D_800DC2B0[view->unk23D].writeIndex++;
    if (D_800DC2B0[view->unk23D].writeIndex == 20) {
        D_800DC2B0[view->unk23D].writeIndex = 0;
    }
}

void *func_1512D604(u8 *arg0) {
    struct108 *view = (struct108 *)arg0;
    Game15AA10Command *result;

    result = &D_800DC2B0[view->unk23D].commands[D_800DC2B0[view->unk23D].readIndex++];
    if (D_800DC2B0[view->unk23D].readIndex == 20) {
        D_800DC2B0[view->unk23D].readIndex = 0;
    }
    return result;
}
void func_1512D66C(void *arg0) {
    struct108 *view = arg0;

    D_800DC2B0[view->unk23D].readIndex = 0;
    D_800DC2B0[view->unk23D].writeIndex = 0;
}
extern struct Game15AA10Queue *D_800DC2B0;

s32 func_1512D6B0(void *arg0) {
    struct108 *view = arg0;

    return D_800DC2B0[view->unk23D].readIndex == D_800DC2B0[view->unk23D].writeIndex;
}
