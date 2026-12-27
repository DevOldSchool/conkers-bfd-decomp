#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1A0100.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

void level_reset_entrances(s32 arg0) {
    s32 i;

    for (i = 0; i < 16; i++) {
        D_800DD2B0[i] = -1;
        gLevelEntrances[i] = 0;
    }
    gLevelEntrances[0] = arg0;
}

void func_15172CA8(s32 arg0) {
    s8 *temp_v0;

    temp_v0 = &D_800DD2B0[arg0];
    if (*temp_v0 != -1) {
        *temp_v0 = -1;
        fade_start(0, 0, 0, 0, 1, arg0);
        fade_start(0, 0, 0, 0x32, 0, arg0);
    }
}
void player_place_at_respawn(void *, s32, s32);

void player_respawn_at_entrance(Actor *actor, s32 arg1) {
    ActorExtension *extension;

    player_place_at_respawn(actor, arg1, 1);
    actor->unk2F8 &= 0xFFEF;
    if (gLevelStartKind == 0) {
        extension = actor->extension;
        if (extension != 0) {
            extension->unk_56 = 3;
        }
    }
}
void level_request_change(s32, s32, s32, s32, s32);
s32 fade_is_finished(s32);
typedef struct Game1A0100Attachment {
    u8 pad0[0x23];
    s8 state;
} Game1A0100Attachment;

void func_15172D80(s32 arg0) {
    if (D_800DD2B0[arg0] != -1) {
        if (gActors[arg0].health == 0) {
            D_800DD2B0[arg0] = -1;
            fade_start(0, 0, 0, 0x32, 0, arg0);
        }
        if (fade_is_finished(arg0) != 0) {
            if (gLevel != D_800DD2B0[arg0]) {
                level_request_change(1, D_800DD2B0[arg0], 0, 0, 0);
                return;
            }
            func_15172CA8(arg0);
            player_respawn_at_entrance(&gActors[arg0], gLevelEntrances[arg0]);
        }
    }
}
void func_15172E7C(Actor *actor, s32 arg1, s32 arg2) {
    s32 slot;

    slot = actor->playerIndex;
    if (actor->health != 0 &&
        (actor->extension == 0 || ((Game1A0100Attachment *)actor->extension)->state <= 0)) {
        if (actor->camera != 0) {
            if (D_800DD2B0[slot] == -1) {
                fade_start(0, 0, 0, 0xA, 1, slot);
                actor->unk2F8 |= 0x10;
                D_800DD2B0[slot] = arg1;
                gLevelEntrances[slot] = arg2;
            }
        } else if (arg1 == gLevel) {
            player_respawn_at_entrance(actor, arg2);
        }
    }
}
