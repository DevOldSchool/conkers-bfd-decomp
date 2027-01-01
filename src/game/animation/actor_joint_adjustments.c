#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/actor_joint_adjustments.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void actor_update_joint_chain(void);

s16 *model_append_paired_angles(s16 *commands, s32 actorIndex) {
    s32 value;

    commands[0] = 0x12;
    value = gActors[actorIndex].unk2E4.h[1];
    commands[1] = value * 3.640889f;
    commands[2] = 0xE;
    value = -gActors[actorIndex].unk2E4.h[0];
    commands[3] = value * 3.640889f;
    return commands + 4;
}
void actor_update_chain_for_model(s32 actorIndex) {
    switch ((&gFirstActorModelId)[actorIndex * 0x32C]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x80:
    case 0xB0:
        actor_update_joint_chain();
        break;
    }
}
void actor_offset_joint_heights(void *, s32, s32);
void harbour_set_joint_1_position(Actor *);
void model_7b_scale_joint_62(Actor *);
void actor_face_joint_to_camera(s32, s32, s32, s32);

void actor_adjust_joint_matrices(s32 actorIndex) {
    if (gActors[actorIndex].jointMatrices != 0) {
        if (gActors[actorIndex].interaction_state == 1 || gActors[actorIndex].drawType == 7) {
            actor_update_chain_for_model(actorIndex);
        }
        if (gActors[actorIndex].interaction_state == 0x22) {
            actor_update_chain_for_model(actorIndex);
        }
        switch (gActors[actorIndex].id) {
        case 4:
            if (gMultiplayer == 0) {
                actor_face_joint_to_camera(0, actorIndex, 9, 0);
                actor_face_joint_to_camera(0, actorIndex, 4, 0);
                return;
            }
            break;
        case 0x70:
            actor_offset_joint_heights(&gActors[actorIndex], 10, 11);
            return;
        case 0x7B:
            model_7b_scale_joint_62(&gActors[actorIndex]);
            return;
        case 0x60:
            harbour_set_joint_1_position(&gActors[actorIndex]);
            break;
        }
    }
}

void actor_hide_joints(Actor *arg0) {
    s32 count;
    s32 i;
    s32 row;
    s32 column;
    f32 (*matrices)[4][4];
    f32 (*matrix)[4];

    if (arg0->jointMatrices != 0 && arg0->hiddenJoints != 0) {
        count = model_get_joint_count(arg0->id) - 1;
        matrices = arg0->jointMatrices;
        i = 31;
        if (count < 31) {
            i = count;
        }
        for (; i >= 0; i--) {
            if (arg0->hiddenJoints & (1U << i)) {
                matrix = &matrices[i][0];
                for (row = 0; row < 3; row++) {
                    for (column = 0; column < 3; column++) {
                        matrix[row][column] = 0.0f;
                    }
                }
            }
        }
    }
}

void actors_hide_joints(void) {
    Actor *actor;
    Actor *end;

    if (gPaused == 0) {
        actor = gActors;
        end = &gAreaAttackActor;
        do {
            if ((actor->interaction_state != 0) && (actor->hiddenJoints != 0)) {
                actor_hide_joints(actor);
            }
            actor++;
        } while (actor != end);
    }
}
