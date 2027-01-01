#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/lip_sync.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

/* The five values that actor_update_lip_sync_from_level cycles through for Actor.morph.
 * The index wraps to 0 at 5.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gLipSyncMorphs[5] = { 0, 1, 2, 3, 4 };

void lip_sync_reset(void) {
    gLipSyncResetWord = gLipSyncMode = gLipSyncMorphIndex = 0;
}
void actor_set_mouth_shape(Actor *, s32, s32);
s32 voice_read_text(u8 *, s32);

void cutscene_update_lip_sync(void) {
    u8 buffer[0x100];
    s32 duration;

    if (voice_read_text(buffer, 0x100) != 0) {
        do {
            if (buffer[0] == 0x4C) {
                duration = buffer[4] & 0x7F;
                duration = (buffer[5] & 0x7F) | (duration << 7);
                duration = (buffer[6] & 0x7F) | (duration << 7);
                duration = (buffer[7] & 0x7F) | (duration << 7);
                duration /= 367;
                if (duration == 0) {
                    duration = 0x14;
                }
                actor_set_mouth_shape(&gActors[gCutsceneLipSyncActorIndex],
                              buffer[3] - 1, duration);
            }
        } while (voice_read_text(buffer, 0x100) != 0);
    }
}
s32 guRandom(void);

void actor_update_lip_sync_from_level(Actor *actor) {
    s32 morphIndex;
    s32 countdown;

    if ((gLipSyncMode != 0) && (actor != 0)) {
        if (gLipSyncMode == 1) {
            if (gLipSyncLevel < 0x3E8) {
                actor->firstJointMode = 0;
            } else {
                actor->firstJointMode = 1;
            }
        } else {
            morphIndex = gLipSyncMorphIndex;
            if (gLipSyncLevel >= 0x3E9) {
                countdown = actor->morphDuration;
                morphIndex += 1;
                countdown -= gFrameTicks;
                if (countdown < 0) {
                if (morphIndex >= 5) {
                    morphIndex = 0;
                }
                actor->morph = (s8)gLipSyncMorphs[morphIndex];
                actor->morphDuration = (u8)((guRandom() % 7) + 4);
                gLipSyncMorphIndex = morphIndex;
                }
            }
        }
        gLipSyncLevel = 0;
    }
}
void actor_set_expression(Actor *, s32, s32);
s32 actor_get_expression_count(Actor *);

void actor_set_mouth_shape(Actor *actor, s32 expressionIndex, s32 morphDurationOverride) {
    s32 active;

    if (actor != 0) {
        if (actor_get_expression_count(actor) > 0) {
            if (expressionIndex == 0) {
                gLipSyncMode = 0;
                actor->expressionTimer = 0x14;
                actor_set_expression(actor, 0, 0xA);
                return;
            }
            actor->expressionTimer = 0xFFFE;
            if (expressionIndex == 1) {
                gLipSyncMode = 2;
                return;
            }
            if (morphDurationOverride != 0) {
                if (morphDurationOverride >= 0x15) {
                    morphDurationOverride = 0x14;
                }
                if (morphDurationOverride <= 0) {
                    morphDurationOverride = 1;
                }
            }
            actor_set_expression(actor, expressionIndex, morphDurationOverride);
            return;
        }
        active = expressionIndex != 0;
        gLipSyncMode = active;
        if (active == 0) {
            actor->firstJointMode = 0;
        }
    }
}
