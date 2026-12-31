#include "types.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/events/event_cutscene.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

/* Call context: cutscene_start: unique active project prototype */
/* Call context: cutscene_set_origin: unique active declaration in the allowed source */
/* Call context: cutscene_save_origin: unique active declaration in the allowed source */
void cutscene_start(s32, s32, s32, s32, s32);
void cutscene_set_origin(s16, s16, s16, f32);
void cutscene_save_origin(s16, s16, s16, f32);
void cutscene_set_origin_to_actor(s32, s32);

s32 event_command_cutscene(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 1:
        if (gCutsceneState[0] == 0) {
            s32 value;

            value = gLevel;
            if (gEventArgumentCount == 6) {
                cutscene_set_origin(arg2[2], arg2[3], arg2[4], arg2[5] * (1.0f / 65536.0f));
            } else if (gEventArgumentCount == 3) {
                if ((arg2[2] & 0xF000) == 0x2000) {
                    cutscene_set_origin_to_actor(arg2[2], 0);
                } else {
                    value = arg2[2];
                }
            }
            cutscene_start(value, arg0, 0, 0, 0);
            return 1;
        }
        return 0;
    case 4:
        if (gCutsceneState[0] == 0) {
            s32 saved;

            if (gEventArgumentCount == 6) {
                cutscene_set_origin(arg2[2], arg2[3], arg2[4], arg2[5] * (1.0f / 65536.0f));
            }
            saved = gLevel;
            gLevel = LEVEL_GENERIC_CUTSCENES;
            cutscene_start(gLevel, arg0, 0, 0, 0);
            gLevel = saved;
            return 1;
        }
        return 0;
    case 3:
        if (gCutsceneState[0] == 0) {
            s32 value;
            s32 flags;
            s32 extra;

            // RULE-EXCEPTION: once-used copies, the reference reads arg2[2] and arg2[3] before the cutscene_set_origin call and keeps them across it (0x1509C5E8 lw $t7,0x8($s0); 0x1509C5F4 sw $t7,0x30($sp); 0x1509C5F8 lw $v1,0xC($s0); 0x1509C664 lw $a3,0x30($sp)); passing arg2[2] and arg2[3] directly scores 1120
            flags = arg2[2];
            extra = arg2[3];
            value = gLevel;
            if (gEventArgumentCount == 8) {
                cutscene_set_origin(arg2[4], arg2[5], arg2[6], arg2[7] * (1.0f / 65536.0f));
            } else if (gEventArgumentCount == 5) {
                value = arg2[4];
            }
            cutscene_start(value, arg0, 0, flags, extra);
            return 1;
        }
        return 0;
    case 2: {
        s32 value;

        // RULE-EXCEPTION: once-used copy, gLevel loads into $v1 at 0x1509C694 before the gCutsceneNextIndexPlusOne store; a direct read scores 415
        value = gLevel;
        gCutsceneNextIndexPlusOne = arg0 + 1;
        gCutsceneNextLevel = value;
        gCutsceneSkipChain = 1;
        if (gEventArgumentCount == 6) {
            cutscene_save_origin(arg2[2], arg2[3], arg2[4], arg2[5] * (1.0f / 65536.0f));
        } else if (gEventArgumentCount == 3) {
            s32 id;

            id = arg2[2];
            if ((id & 0xF000) == 0x2000) {
                cutscene_set_origin_to_actor(id, 1);
            } else {
                gCutsceneNextLevel = id;
            }
        }
        break;
    }
    case 5:
        gCutsceneNextIndexPlusOne = arg0 + 1;
        gCutsceneNextLevel = LEVEL_GENERIC_CUTSCENES;
        if (gEventArgumentCount == 6) {
            cutscene_save_origin(arg2[2], arg2[3], arg2[4], arg2[5] * (1.0f / 65536.0f));
        }
        break;
    case 6:
        gCutsceneUnskippable = 1;
        break;
    }
    // RULE-EXCEPTION: fall-off, cases 2/5/6/default reach 0x1509C7B4 with $v0 unset; a final return 0 adds move $v0,$zero and scores 1435
}

s32 event_query_cutscene(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 1:
        if (gPendingCutscene != 0) {
            return 0;
        }
        if (gCutsceneState[0] == 0) {
            return 1;
        }
        if (arg0 == gCutsceneInitialIndex) {
            return 0;
        }
        return 1;
    case 2:
        if ((gCutsceneState[0] == 1) && (arg0 == gCutsceneInitialIndex)) {
            return 1;
        }
        return 0;
    case 3:
        if ((gCutsceneState[0] == 1) && (arg0 == gCutsceneIndex[0])) {
            return 1;
        }
        return 0;
    case 4:
        return gCutsceneState[0] != 1;
    case 5:
        return gCutsceneWasSkipped;
    case 6:
        if ((gCutsceneState[0] == 1) && (arg0 == gCutsceneIndex[0])) {
            return 1;
        }
        return 0;
    }
}
/* Call context: cutscene_set_origin: unique active project prototype */
/* Call context: cutscene_save_origin: unique active project prototype */
void cutscene_set_origin(s16, s16, s16, f32);
void cutscene_save_origin(s16, s16, s16, f32);
s32 *actor_find_by_spawn_index(s32);

void cutscene_set_origin_to_actor(s32 arg0, s32 arg1) {
    f32 var_fv0;
    Actor *temp_v0;

    temp_v0 = (Actor *)actor_find_by_spawn_index(arg0 & 0xFFF);
    if (temp_v0 != 0) {
        if (gCameras->movementMode & 0x100) {
            var_fv0 = gCameras->unk_760;
        } else {
            var_fv0 = gCameras->yaw;
        }
        if (arg1 != 0) {
            cutscene_save_origin((s16)(s32)temp_v0->x_position, (s16)(s32)temp_v0->y_position,
                                 (s16)(s32)temp_v0->z_position, var_fv0 + 180.0f);
            return;
        }
        cutscene_set_origin((s16)(s32)temp_v0->x_position, (s16)(s32)temp_v0->y_position, (s16)(s32)temp_v0->z_position, var_fv0 + 180.0f);
    }
}
