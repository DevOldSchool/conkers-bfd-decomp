#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/action_dialogue_setup.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void bzero(void *, s32);

void action_dialogue_reset(void) {
    gActionDialogueId = 0;
    gActionDialogueActive = 0;
    gActionDialogueResource = 0;
    gActionDialoguePrefix = NULL;
    gActionDialogueJoinedText = 0;
    gActionDialogueBox = NULL;
    bzero(&gActionDialogueDescriptor, sizeof(gActionDialogueDescriptor));
    gActionDialogueX = 0.0f;
    gActionDialogueY = 0.0f;
    gActionDialogueAnglePercent = 0.0f;
    gActionDialogueVoiceIndex = 0;
    gActionDialogueVoiceCount = 0;
    gActionDialogueVoiceIds = 0;
}

void bzero(void *arg0, s32 arg1);
u8 *asset_find_rom_address(s32 *, s32, ...);

void action_dialogue_index_language(void) {
    s32 action;
    s32 byteIndex;
    s32 mask;
    s32 entrySize;

    bzero(gActionDialogueBits, 8);
    byteIndex = -1;
    for (action = 0; action != 0x43; action++) {
        if ((action & 7) == 0) {
            mask = 1;
            byteIndex++;
        } else {
            mask <<= 1;
        }
        asset_find_rom_address(&entrySize, 3, 0x1A, gLanguage, action);
        if (entrySize != 0) {
            gActionDialogueBits[byteIndex] |= mask;
        }
    }
}
