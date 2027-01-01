#include "types.h"
#include <PR/os_cont.h>
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_task.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

EventScript *task_find_script(s16);
void level_request_change(s32, s32, s32, s32, s32);
void menu_show_game_over(void);
void game_end(s32);
void credits_start(void);
void bzero(void *, s32);
s32 osGetCount(void);
EventScript *task_start(s32, s32);
void event_script_abandon(void);

s32 task_command(s32 taskId, s32 command, s32 *operands) {
    EventScript *node3;
    EventScript *node5;
    EventScript *node4;
    EventScript *node11;
    u8 *doneByte;
    s32 osCount;
    s32 i;

    switch (command) {
    case 2: {
        EventScript *node2;

        node2 = task_find_script((s16)taskId);
        doneByte = &gTaskDoneBits[taskId >> 3];
        *doneByte &= 7 & (1 << (taskId & 7));
        gTasksChanged = 1;
        gSavePending = 1;
        if (node2 == NULL) {
            return 0;
        }
        node2->key |= TASK_FLAG_PURGE;
        return 1;
    }
    case 1:
        if (gTaskCompletionGuard[1] != 0) {
            gTaskCompletionGuard[1] = 0;
            return 0;
        }
        doneByte = &gTaskDoneBits[taskId >> 3];
        *doneByte |= 1 << (taskId & 7);
        gTasksChanged = 1;
        gSavePending = 1;
    case 3:
        node3 = task_find_script((s16)taskId);
        if (node3 == NULL) {
            return 0;
        }
        node3->key |= TASK_FLAG_PURGE;
        if (taskId == gCurrentEventScriptKey) {
            event_script_abandon();
            return 0;
        }
        return 1;
    case 5:
        node5 = task_find_script((s16)taskId);
        if (node5 == NULL) {
            return 0;
        }
        bzero((u8 *)node5 + node5->bssOffset, node5->bssSize);
        return 0;
    case 4:
        node4 = task_find_script((s16)taskId);
        if (node4 != NULL) {
            node4->key |= TASK_FLAG_INIT;
            return 1;
        }
        break;
    case 6:
        task_start(taskId, 0);
        return 0;
    case 7:
        if (gEventArgumentCount == 4) {
            level_request_change(2, operands[2], operands[3], 0, 0);
        }
        break;
    case 8:
        if (gEventArgumentCount == 4) {
            player_request_warp(gActors, operands[2] & 0xFFF, operands[3] & 0xFFF);
        }
        break;
    case 9:
        gSwimOverrideUpdatePending = 1;
        if (operands[2] != 0) {
            gKnownActions[operands[3] >> 3] |= 1 << (operands[3] & 7);
        } else {
            gKnownActions[operands[3] >> 3] &= 7 & (1 << (operands[3] & 7));
        }
        gSavePending = 1;
        break;
    case 10:
        game_end(operands[2]);
        return 0;
    case 11:
        node11 = task_find_script((s16)taskId);
        doneByte = &gTaskDoneBits[taskId >> 3];
        *doneByte |= 1 << (taskId & 7);
        gTasksChanged = 1;
        gSavePending = 1;
        if (node11 == NULL) {
            return 0;
        }
        node11->key |= TASK_FLAG_PURGE;
        game_end(0);
        event_script_abandon();
        return 0;
    case 12:
        if (operands[2] < 0) {
            osCount = osGetCount();
            gTaskLastOsCount = osCount;
            gTaskOsCountSnapshot = osCount;
        } else {
            osGetCount();
            gTaskLastOsCount = osGetCount();
            return 0;
        }
        break;
    case 13:
        gWipeOpenControl = 1;
        break;
    case 14:
        gCheatFlags |= operands[2];
        break;
    case 15:
        if (operands[3] == 0) {
            gRespawnMaskFirstTeam &= ~(1 << operands[2]);
        } else {
            gRespawnMaskOtherTeams &= ~(1 << operands[2]);
        }
        break;
    case 16:
        if (operands[3] == 0) {
            gRespawnMaskFirstTeam |= 1 << operands[2];
        } else {
            gRespawnMaskOtherTeams |= 1 << operands[2];
        }
        break;
    case 17:
        fade_start(0, 0, 0, 0, 1, 0);
        return 0;
    case 18:
        for (i = 0; i <= gViewLastIndex; i++) {
            fade_start(operands[2], operands[3], operands[4], operands[5], operands[6], i);
        }
        break;
    case 19:
        gCheckpointLevel = operands[2];
        gCheckpointEntrance = operands[3] & 0xFF;
        gNextLevel = gCheckpointLevel;
        break;
    case 20:
        credits_start();
        return 0;
    case 21:
        menu_show_game_over();
        return 0;
    case 22:
        hud_queue_layout_at_current_position((u8 *)"%d", operands[2]);
        return 0;
    case 23:
        if (operands[2] != 0) {
            gSavingDisabled = 1;
        } else {
            gSavingDisabled = 0;
        }
        break;
    }
    return 0;
}

EventScript *task_find_script(s16);
s32 player_get_team(s32);
f32 random_fraction(void);

s32 event_query_task(s32 taskId, s32 query, s32 *operands) {
    switch (query) {
    case 26:
        return gTaskDoneBits[taskId >> 3] & (1 << (taskId & 7));
    case 27:
        return task_find_script(taskId)->scene;
    case 28:
        return gLevel;
    case 29: {
        s32 mask;
        s32 i;
        s8 *player;

        mask = 0;
        i = 0;
        if (gPlayerCountWithBots > 0) {
            player = gPlayerAppearances;
            do {
                if (*player != 10) {
                    mask |= 1 << i;
                }
                i++;
                player++;
            } while (i < gPlayerCountWithBots);
        }
        // RULE-EXCEPTION: in-place update, masking mask before the return keeps the operand order of 0x1509FEE4 and $v0,$a0,$t9; return mask & ~gPlayersOutMask scores 10
        mask &= ~gPlayersOutMask;
        return mask;
    }
    case 30:
        return player_get_team(operands[2]);
    case 31:
        return gPreviousLevel;
    case 32:
        return gCheckpointLevel;
    case 33:
        return gCheckpointEntrance;
    case 34: {
        s32 i;
        s32 total;
        s32 threshold;

        total = 0;
        for (i = 0; i < operands[2]; i++) {
            total += operands[i + 3];
        }
        threshold = random_fraction() * total;
        total = 0;
        for (i = 0; i < operands[2]; i++) {
            total += operands[i + 3];
            if (total >= threshold && operands[i + 3] != 0) {
                return i;
            }
        }
        return operands[2] - 1;
    }
    case 35:
        return gPlayerCount;
    case 36:
        return gTeamSize;
    case 37:
        return gMatchFlags & 0x10;
    case 38:
        return gPlayerCountWithBots;
    case 39:
        return gPlayerPadPressed[operands[2]];
    case 40:
        return gPlayerPadState[operands[2]].button;
    case 41:
        return gMenuScreen == 2;
    case 42:
        return operands[2] & gCheatFlags;
    case 43: {
        EventScript *node = task_find_script(taskId);

        if (node != NULL) {
            return (node->key & TASK_FLAG_SUSPEND_BETWEEN_SECTIONS) == 0;
        } else {
            return 0;
        }
    }
    case 44: {
        s32 value;

        if (gEventArgumentCount == 3) {
            value = operands[2];
        } else {
            value = 0;
        }
        return fade_is_opaque(value);
    }
    case 45:
        return gChapterReplayMode;
    }
    return 0;
}
