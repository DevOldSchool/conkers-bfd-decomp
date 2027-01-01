#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/player_warps.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

void level_reset_entrances(s32 arg0) {
    s32 i;

    for (i = 0; i < 16; i++) {
        gPlayerWarpLevels[i] = -1;
        gLevelEntrances[i] = 0;
    }
    gLevelEntrances[0] = arg0;
}

void player_clear_pending_warp(s32 slot) {
    s8 *destination;

    destination = &gPlayerWarpLevels[slot];
    if (*destination != -1) {
        *destination = -1;
        fade_start(0, 0, 0, 0, 1, slot);
        fade_start(0, 0, 0, 0x32, 0, slot);
    }
}
void player_place_at_respawn(void *, s32, s32);

void player_respawn_at_entrance(Actor *actor, s32 arg1) {
    ActorExtension *extension;

    player_place_at_respawn(actor, arg1, 1);
    actor->lookAndAnimationFlags &= 0xFFEF;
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

void player_update_warp(s32 slot) {
    if (gPlayerWarpLevels[slot] != -1) {
        if (gActors[slot].health == 0) {
            gPlayerWarpLevels[slot] = -1;
            fade_start(0, 0, 0, 0x32, 0, slot);
        }
        if (fade_is_finished(slot) != 0) {
            if (gLevel != gPlayerWarpLevels[slot]) {
                level_request_change(1, gPlayerWarpLevels[slot], 0, 0, 0);
                return;
            }
            player_clear_pending_warp(slot);
            player_respawn_at_entrance(&gActors[slot], gLevelEntrances[slot]);
        }
    }
}
void player_request_warp(Actor *actor, s32 level, s32 entrance) {
    s32 slot;

    slot = actor->playerIndex;
    if (actor->health != 0 &&
        (actor->extension == 0 || ((Game1A0100Attachment *)actor->extension)->state <= 0)) {
        if (actor->camera != 0) {
            if (gPlayerWarpLevels[slot] == -1) {
                fade_start(0, 0, 0, 0xA, 1, slot);
                actor->lookAndAnimationFlags |= 0x10;
                gPlayerWarpLevels[slot] = level;
                gLevelEntrances[slot] = entrance;
            }
        } else if (level == gLevel) {
            player_respawn_at_entrance(actor, entrance);
        }
    }
}
