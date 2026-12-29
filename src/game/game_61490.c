#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_61490.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

GameCommand *func_150341BC(GameCommand *, s32);
GameCommand *func_15034340(GameCommand *, s32);
GameCommand *func_150343B0(GameCommand *, s32);
GameCommand *func_15034420(GameCommand *, s32);
s16 *func_150344A0(s16 *, s32);
void *func_150BE438(void *, s32);
GameCommand *func_150B58F0(GameCommand *, s32);
GameCommand *model_7b_append_joint_angles(GameCommand *, s32);
s32 model_get_data_byte(s32, s32);
s16 *func_15034860(GameCommand *, Actor *, s32, s32);

void func_15033FE0(GameCommand *arg0, s32 arg1) {
    Actor *actor;
    s32 first;
    GameCommand *cursor;

    actor = &gActors[arg1];
    cursor = arg0;
    if (actor->jointMatrices == 0) {
        arg0->opcode = 0x1000;
        return;
    }
    if (actor->interaction_state == 1) {
        cursor = func_150341BC(arg0, arg1);
    } else {
        switch (actor->id) {
        case 0x2B:
            cursor = func_150D8590(arg0, arg1);
            break;
        case 0x28:
        case 0x77:
            cursor = (GameCommand *)func_150344A0(&arg0->opcode, arg1);
            break;
        case 0x4B:
            cursor = func_150B58F0(arg0, arg1);
            break;
        case 0x7B:
            cursor = model_7b_append_joint_angles(arg0, arg1);
            break;
        case 0x8A:
            cursor = func_15034420(arg0, arg1);
            break;
        case 0x21:
            cursor = func_150BE438(arg0, arg1);
            break;
        case 0x98:
            cursor = func_15034340(arg0, arg1);
            break;
        case 0x5A:
        case 0x74:
        case 0x7A:
        case 0x8D:
            cursor = func_150343B0(arg0, arg1);
            break;
        }
    }
    first = model_get_data_byte(actor->id, 0);
    *func_15034860(cursor, actor, first, model_get_data_byte(actor->id, 1)) = 0x1000;
}

GameCommand *func_150341BC(GameCommand *arg0, s32 arg1) {
    Actor *actor = &gActors[arg1];
    ActorExtension *nested = actor->extension;

    if (nested != 0 && !(actor->unk2F8 & 0x80)) {
        s16 scaled = (s32)(actor->unk_54 * 182.04445f);
        s32 kind = actor->animationId.uh;

        if (kind != 0x42 && kind != 0x14 && kind != 0x76) {
            s32 mode = (nested->currentAction == 0xA) ? 0 : 4;

            arg0->opcode = mode + 6;
            arg0->value = scaled;
        } else {
            arg0->opcode = 0xA;
            arg0->value = scaled;
            arg0++;
            arg0->opcode = 4;
            arg0->value = -scaled;
        }
        arg0++;
    }
    if (actor->aimPitch != 0) {
        arg0->opcode = 6;
        arg0++;
        arg0[-1].value = actor->aimPitch * 0xC8;
    }
    if (gActors[gDebugActorIndex].extension != NULL && gActors[gDebugActorIndex].extension->aimYawOffset != 0) {
        arg0->opcode = 8;
        arg0++;
        arg0[-1].value = -gActors[gDebugActorIndex].extension->aimYawOffset;
    }
    return arg0;
}

GameCommand *func_15034340(GameCommand *arg0, s32 arg1) {
    Actor *actor;

    actor = &gActors[arg1];
    if (actor->aimPitch != 0) {
        arg0->opcode = 6;
        arg0++;
        arg0[-1].value = actor->aimPitch * 0xC8;
    }
    return arg0;
}
GameCommand *func_150343B0(GameCommand *arg0, s32 arg1) {
    Actor *actor;

    actor = &gActors[arg1];
    if (actor->aimPitch != 0) {
        arg0->opcode = 6;
        arg0++;
        arg0[-1].value = actor->aimPitch * 0xC8;
    }
    return arg0;
}

GameCommand *func_15034420(GameCommand *arg0, s32 arg1) {
    s16 part;
    s16 value;

    value = (f32)gActors[arg1].unk2E4.w * 18.204445f;
    part = value >> 4;
    value -= part;
    arg0[0].value = part;
    arg0[1].value = value;
    arg0[0].opcode = 0;
    arg0[1].opcode = 0x18;
    return arg0 + 2;
}
