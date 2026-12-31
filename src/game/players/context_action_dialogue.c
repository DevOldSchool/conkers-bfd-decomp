#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/players/context_action_dialogue.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_periodic_actor_resource_groups.md
 */

s32 action_has_dialogue(s32);

void player_set_context_action(u8 *actor, Zone *zone, s32 slot, s32 action, s32 arg4) {
    ActorExtension *extension;

    if ((actor != 0) && (((Actor *)actor)->interaction_state != 0) && (((Actor *)actor)->playerIndex != 0xFF)) {
        if ((action == 0x2B) || (action == 0x2C)) {
            gActionDialogueId = action;
            gActionDialogueZone = zone;
            action = 0x2A;
        } else {
            if (action_has_dialogue(action) != 0) {
                gActionDialogueId = action;
                if (!(gKnownActions[action >> 3] & (1 << (action & 7)))) {
                    action = 0x1A;
                }
            }
        }
        if (slot == 0) {
            extension = ((Actor *)actor)->extension;
            if (!(extension->contextA & 0x80)) {
                extension->contextA = action;
            }
        } else {
            extension = ((Actor *)actor)->extension;
            if (!(extension->availableAction & 0x80)) {
                extension->availableAction = action;
                ((Actor *)actor)->extension->contextZoneIndex = zone - gZones;
            }
        }
    }
}

void player_force_context_action(s32 actorIndex, s32 slot, s32 action, s32 arg3) {
    if (action != 0) {
        action |= 0x80;
    }
    if (slot == 0) {
        (*(ActorExtension **)((u8 *)&gFirstActorExtension + actorIndex * 0x32C))->contextA = action;
        return;
    }
    (*(ActorExtension **)((u8 *)&gFirstActorExtension + actorIndex * 0x32C))->availableAction = action;
}
typedef struct PlayerContextActions {
    u8 unk_0[0x74];
    u8 contextA;
    u8 availableAction;
} PlayerContextActions;

void player_clear_zone_actions(s32 actorIndex) {
    Actor *actor;
    PlayerContextActions *actions;
    u8 contextA;
    u8 availableAction;

    actor = &gActors[actorIndex];
    actions = (PlayerContextActions *)actor->extension;
    contextA = actions->contextA;
    if ((contextA != 0) && !(contextA & 0x80)) {
        actions->contextA = 0;
    }
    actions = (PlayerContextActions *)actor->extension;
    availableAction = actions->availableAction;
    if ((availableAction != 0) && !(availableAction & 0x80)) {
        actions->availableAction = 0;
    }
}
void action_dialogue_bit(s32 action, s32 *byteOut, s32 *maskOut) {
    *maskOut = 1 << (action & 7);
    *byteOut = action >> 3;
}

s32 action_has_dialogue(s32 action) {
    s32 byteIndex;
    s32 mask;

    action_dialogue_bit(action, &byteIndex, &mask);
    if (gActionDialogueBits[byteIndex] & mask) {
        return 1;
    }
    return 0;
}
void voice_play(s32, s32, s32);

void action_dialogue_next_voice(void) {
    s32 voiceId;

    if (gActionDialogueVoiceIds != 0) {
        if (gActionDialogueVoiceIndex != gActionDialogueVoiceCount) {
            voiceId = gActionDialogueVoiceIds[gActionDialogueVoiceIndex];
            if (voiceId != 0) {
                voice_play(voiceId, 0x7FFF, 0x40);
            }
            gActionDialogueVoiceIndex++;
        }
    }
}

void action_dialogue_text_callback(TextDescriptor *descriptor, s32 arg1, s32 event) {
    if (event == 0x20) {
        action_dialogue_next_voice();
    }
}
typedef struct GameAD9B0TextResource {
    void *text;
    u8 pad4[4];
    u16 *codes;
    u32 codeBytes;
} GameAD9B0TextResource;
s32 strlen(const void *);
void bcopy(void *, void *, s32);
void *memory_alloc(s32, s32, s32, s32);
void *asset_load_relocated(u32 *, s32, s32 *, s32, ...);
void *text_box_create(u32, s32, s32, TextCallback, TextDescriptor *, s32);

void action_dialogue_open(s32 automatic) {
    void *text;
    s32 prepend;
    s32 prefixLength;
    s32 actionLength;

    if (automatic == 0) {
        if (!(gKnownActionsLastByte & 0x10)) {
            prepend = 1;
        } else {
            prepend = 0;
        }
    } else {
        prepend = 0;
    }
    gActionDialogueResource = asset_load_relocated(0, 0, 0, 3, 0x1A, gLanguage,
                                                   (u8)gActionDialogueId);
    if (gActionDialogueResource != 0) {
        gActionDialogueVoiceIndex = 0;
        gActionDialogueVoiceIds = gActionDialogueResource->codes;
        gActionDialogueVoiceCount = gActionDialogueResource->codeBytes >> 1;
        if (prepend != 0) {
            s32 length;
            s32 voiceCount;
            u32 prefixVoiceCount;

            gActionDialoguePrefix = asset_load_relocated(0, 0, 0, 3, 0x1A, gLanguage, 0x43);
            if (gActionDialogueResource == 0) {
                return;
            }
            prefixLength = strlen(gActionDialoguePrefix->text) + 1;
            actionLength = strlen(gActionDialogueResource->text) + 1;
            length = prefixLength + actionLength + 1;
            gActionDialogueJoinedText = (s32)memory_alloc(length, 1, 0, 0);
            bcopy(gActionDialoguePrefix->text,
                         (void *)gActionDialogueJoinedText, prefixLength);
            ((u8 *)gActionDialogueJoinedText)[prefixLength - 1] = 0xBD;
            bcopy(gActionDialogueResource->text,
                         (u8 *)gActionDialogueJoinedText + prefixLength, actionLength);
            prefixVoiceCount = gActionDialoguePrefix->codeBytes >> 1;
            voiceCount = gActionDialogueVoiceCount + prefixVoiceCount;
            gActionDialogueVoiceIds = memory_alloc(voiceCount * 2, 1, 0, 0);
            bcopy(gActionDialoguePrefix->codes,
                         gActionDialogueVoiceIds, prefixVoiceCount * 2);
            bcopy(gActionDialogueResource->codes,
                         gActionDialogueVoiceIds + prefixVoiceCount, gActionDialogueVoiceCount * 2);
            gActionDialogueVoiceCount = voiceCount;
        } else {
            gActionDialoguePrefix = NULL;
        }
        gActionDialogueActive = 1;
        if (prepend != 0) {
            text = (void *)gActionDialogueJoinedText;
        } else {
            text = gActionDialogueResource->text;
        }
        gActionDialogueDescriptor.flags = 0x38013;
        if ((prepend != 0 || automatic != 0 ||
             !(gKnownActions[(s32)(u8)gActionDialogueId >> 3] & (1 << ((u8)gActionDialogueId & 7)))) &&
            gChapterReplayMode == 0) {
            gActionDialogueDescriptor.flags |= 0x60;
        }
        if (automatic != 0 || (u8)gActionDialogueId == 0x42) {
            gActionDialogueDescriptor.flags |= 0x80;
        }
        gActionDialogueDescriptor.text.string = text;
        gActionDialogueDescriptor.countdownStart = 100;
        gActionDialogueDescriptor.count = 1;
        gActionDialogueDescriptor.unk_24 = 0;
        gActionDialogueDescriptor.unk_2B = 0;
        gActionDialogueDescriptor.x = &gActionDialogueX;
        gActionDialogueDescriptor.y = &gActionDialogueY;
        gActionDialogueDescriptor.anglePercent = &gActionDialogueAnglePercent;
        gActionDialogueDescriptor.rgb[0] = 255;
        gActionDialogueDescriptor.rgb[1] = 255;
        gActionDialogueDescriptor.rgb[2] = 255;
        gActionDialogueX = 78.0f;
        gActionDialogueY = 48.0f;
        gActionDialogueAnglePercent = 9.0f;
        gActionDialogueBox = text_box_create(0, 0, 0, action_dialogue_text_callback, &gActionDialogueDescriptor, 0);
        ((TextBoxEffect *)gActionDialogueBox)->blockButtonAdvance = 0;
    }
}

void memory_free(s32);
void func_151F2D6C(s32, s32);

void action_dialogue_close(void) {
    gActionDialogueActive = 0;
    text_box_destroy((void *)gActionDialogueBox);
    memory_free((s32)gActionDialogueResource);
    if (gActionDialoguePrefix != NULL) {
        memory_free((s32)gActionDialoguePrefix);
        memory_free(gActionDialogueJoinedText);
        memory_free((s32)gActionDialogueVoiceIds);
        gActionDialoguePrefix = NULL;
    }
    func_151F2D6C(0, 0x5622);
}
void action_dialogue_close(void);

void action_dialogue_update(void) {
    if ((gActionDialogueActive != 0) && (((TextBoxEffect *)gActionDialogueBox)->state == 0)) {
        action_dialogue_close();
        if ((gLevel != LEVEL_W1_TRAINING) && (gLevel != LEVEL_W1_TRAINING_CAVE)) {
            gKnownActions[8] = (u8)(gKnownActions[8] | 0x10);
        }
        if (gActionDialogueZone != 0) {
            gActionDialogueZone->disabled = 1;
            gActionDialogueZone = 0;
        }
    }
}

s32 action_dialogue_is_closed(void) {
    if (gActionDialogueActive == 0) {
        return 1;
    }
    return 0;
}
