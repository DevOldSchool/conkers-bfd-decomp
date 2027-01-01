#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/actor_joint_commands.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

GameCommand *player_append_joint_commands(GameCommand *, s32);
GameCommand *model_98_append_aim_pitch(GameCommand *, s32);
GameCommand *model_append_aim_pitch(GameCommand *, s32);
GameCommand *model_8a_append_split_angle(GameCommand *, s32);
s16 *model_append_paired_angles(s16 *, s32);
void *model_21_append_joint_angles(void *, s32);
GameCommand *model_4b_append_facing_angle(GameCommand *, s32);
GameCommand *model_7b_append_joint_angles(GameCommand *, s32);
s32 model_get_data_byte(s32, s32);
s16 *actor_append_model_joint_angles(GameCommand *, Actor *, s32, s32);

void actor_build_joint_commands(GameCommand *commands, s32 actorIndex) {
    Actor *actor;
    s32 firstJoint;
    GameCommand *cursor;

    actor = &gActors[actorIndex];
    cursor = commands;
    if (actor->jointMatrices == 0) {
        commands->opcode = 0x1000;
        return;
    }
    if (actor->interaction_state == 1) {
        cursor = player_append_joint_commands(commands, actorIndex);
    } else {
        switch (actor->id) {
        case 0x2B:
            cursor = model_2b_append_zero_angle(commands, actorIndex);
            break;
        case 0x28:
        case 0x77:
            cursor = (GameCommand *)model_append_paired_angles(&commands->opcode, actorIndex);
            break;
        case 0x4B:
            cursor = model_4b_append_facing_angle(commands, actorIndex);
            break;
        case 0x7B:
            cursor = model_7b_append_joint_angles(commands, actorIndex);
            break;
        case 0x8A:
            cursor = model_8a_append_split_angle(commands, actorIndex);
            break;
        case 0x21:
            cursor = model_21_append_joint_angles(commands, actorIndex);
            break;
        case 0x98:
            cursor = model_98_append_aim_pitch(commands, actorIndex);
            break;
        case 0x5A:
        case 0x74:
        case 0x7A:
        case 0x8D:
            cursor = model_append_aim_pitch(commands, actorIndex);
            break;
        }
    }
    firstJoint = model_get_data_byte(actor->id, 0);
    *actor_append_model_joint_angles(cursor, actor, firstJoint, model_get_data_byte(actor->id, 1)) = 0x1000;
}

GameCommand *player_append_joint_commands(GameCommand *commands, s32 actorIndex) {
    Actor *actor = &gActors[actorIndex];
    ActorExtension *extension = actor->extension;

    if (extension != 0 && !(actor->lookAndAnimationFlags & 0x80)) {
        s16 scaled = (s32)(actor->unk_54 * 182.04445f);
        s32 animation = actor->animationId.uh;

        if (animation != 0x42 && animation != 0x14 && animation != 0x76) {
            s32 mode = (extension->currentAction == 0xA) ? 0 : 4;

            commands->opcode = mode + 6;
            commands->value = scaled;
        } else {
            commands->opcode = 0xA;
            commands->value = scaled;
            commands++;
            commands->opcode = 4;
            commands->value = -scaled;
        }
        commands++;
    }
    if (actor->aimPitch != 0) {
        commands->opcode = 6;
        commands++;
        commands[-1].value = actor->aimPitch * 0xC8;
    }
    if (gActors[gDebugActorIndex].extension != NULL && gActors[gDebugActorIndex].extension->aimYawOffset != 0) {
        commands->opcode = 8;
        commands++;
        commands[-1].value = -gActors[gDebugActorIndex].extension->aimYawOffset;
    }
    return commands;
}

GameCommand *model_98_append_aim_pitch(GameCommand *commands, s32 actorIndex) {
    Actor *actor;

    actor = &gActors[actorIndex];
    if (actor->aimPitch != 0) {
        commands->opcode = 6;
        commands++;
        commands[-1].value = actor->aimPitch * 0xC8;
    }
    return commands;
}
GameCommand *model_append_aim_pitch(GameCommand *commands, s32 actorIndex) {
    Actor *actor;

    actor = &gActors[actorIndex];
    if (actor->aimPitch != 0) {
        commands->opcode = 6;
        commands++;
        commands[-1].value = actor->aimPitch * 0xC8;
    }
    return commands;
}

GameCommand *model_8a_append_split_angle(GameCommand *commands, s32 actorIndex) {
    s16 part;
    s16 value;

    value = (f32)gActors[actorIndex].unk2E4.w * 18.204445f;
    part = value >> 4;
    value -= part;
    commands[0].value = part;
    commands[1].value = value;
    commands[0].opcode = 0;
    commands[1].opcode = 0x18;
    return commands + 2;
}
