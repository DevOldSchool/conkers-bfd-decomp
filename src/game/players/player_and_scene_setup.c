#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/player_and_scene_setup.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void bzero(void *arg0, s32 arg1);

/* Call context: bzero: unique active declaration in the allowed source */
/* Call context: player_init_mask_noop: unique active declaration in the allowed source */
/* Call context: player_set_stat: unique active project prototype */
void player_init_mask_noop(s16);
void player_set_stat(s16, s16, s32);

void player_state_init(s16 viewMode, s16 playerMask) {
    s32 i;
    PlayerState *state = &gPlayerState;

    bzero(state, 0x20C);
    state->viewMode = viewMode;
    for (i = 0; i < 16; i++) {
        if ((1 << i) & playerMask) {
            player_set_stat(i, 0, gPlayerAppearances[i]);
            gHealthPiecesTarget = gHealthPiecesShown = 6;
            player_set_stat(i, 5, gStartingHealth);
            player_set_stat(i, 2, gStartingLives);
            if (gMultiplayer != 0) {
                player_set_stat(i, 9, gStartingScore);
            }
        }
        player_init_mask_noop(playerMask);
    }
    gPlayerMask = playerMask;
    gLevelChangeAirUsedTicks = 0;
}
void player_init_mask_noop(s16 playerMask) {

}
void player_state_reset(void) {
    bzero(&gPlayerState, 0x20C);
}

typedef struct SceneGroupLoadRecord {
    u16 unk_0;
    u16 count;
    s32 unk_4;
    u16 entries[8];
} SceneGroupLoadRecord;

void scene_groups_rebase_objects(s32 objectBase) {
    s32 i;
    s32 j;

    for (i = 0; i < gSceneGroupCount; i++) {
        for (j = 0; j < ((SceneGroupLoadRecord *)gSceneGroups)[i].count; j++) {
            if ((((SceneGroupLoadRecord *)gSceneGroups)[i].entries[j] >> 12) == 2) {
                ((SceneGroupLoadRecord *)gSceneGroups)[i].entries[j] += objectBase;
            }
        }
    }
}
void *asset_load(u32 *, s32, ...);
void scene_groups_rebase_objects(s32);

void scene_groups_load(s32 level) {
    u32 size;

    size = 0;
    gSceneGroups = asset_load(&size, 3, 0xC, level, 4);
    gSceneGroupCount = size / 24U;
    scene_groups_rebase_objects(gPlacedObjectLevelCount);
}
