#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_447B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void bzero(void *arg0, s32 arg1);

/* Call context: bzero: unique active declaration in the allowed source */
/* Call context: func_1501748C: unique active declaration in the allowed source */
/* Call context: player_set_stat: unique active project prototype */
void func_1501748C(s16);
void player_set_stat(s16, s16, s32);

void player_state_init(s16 arg0, s16 arg1) {
    s32 i;
    PlayerState *state = &gPlayerState;

    bzero(state, 0x20C);
    state->unk_00 = arg0;
    for (i = 0; i < 16; i++) {
        if ((1 << i) & arg1) {
            player_set_stat(i, 0, gPlayerAppearances[i]);
            gHealthPiecesTarget = gHealthPiecesShown = 6;
            player_set_stat(i, 5, gStartingHealth);
            player_set_stat(i, 2, gStartingLives);
            if (gMultiplayer != 0) {
                player_set_stat(i, 9, gStartingScore);
            }
        }
        func_1501748C(arg1);
    }
    gPlayerMask = arg1;
    D_800D2132 = 0;
}
void func_1501748C(s16 arg0) {

}
void player_state_reset(void) {
    bzero(&gPlayerState, 0x20C);
}

typedef struct Game447B0Record {
    u16 unk0;
    u16 count;
    s32 unk4;
    u16 entries[8];
} Game447B0Record;

void func_150174C0(s32 arg0) {
    s32 i;
    s32 j;

    for (i = 0; i < D_80087380; i++) {
        for (j = 0; j < ((Game447B0Record *)D_800D23C0)[i].count; j++) {
            if ((((Game447B0Record *)D_800D23C0)[i].entries[j] >> 12) == 2) {
                ((Game447B0Record *)D_800D23C0)[i].entries[j] += arg0;
            }
        }
    }
}
void *asset_load(u32 *, s32, ...);
void func_150174C0(s32);

void func_15017578(s32 level) {
    u32 sp24;

    sp24 = 0;
    D_800D23C0 = asset_load(&sp24, 3, 0xC, level, 4);
    D_80087380 = sp24 / 24U;
    func_150174C0(gPlacedObjectLevelCount);
}
