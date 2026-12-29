#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_61950.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void func_1503B9BC(void);

s16 *func_150344A0(s16 *arg0, s32 arg1) {
    s32 value;

    arg0[0] = 0x12;
    value = gActors[arg1].unk2E4.h[1];
    arg0[1] = value * 3.640889f;
    arg0[2] = 0xE;
    value = -gActors[arg1].unk2E4.h[0];
    arg0[3] = value * 3.640889f;
    return arg0 + 4;
}
void func_1503453C(s32 arg0) {
    switch ((&gFirstActorModelId)[arg0 * 0x32C]) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x80:
    case 0xB0:
        func_1503B9BC();
        break;
    }
}
void func_15034EB4(void *, s32, s32);
void harbour_set_joint_1_position(Actor *);
void model_7b_scale_joint_62(Actor *);
void func_15036310(s32, s32, s32, s32);

void func_150345E4(s32 arg0) {
    if (gActors[arg0].jointMatrices != 0) {
        if (gActors[arg0].interaction_state == 1 || gActors[arg0].drawType == 7) {
            func_1503453C(arg0);
        }
        if (gActors[arg0].interaction_state == 0x22) {
            func_1503453C(arg0);
        }
        switch (gActors[arg0].id) {
        case 4:
            if (gMultiplayer == 0) {
                func_15036310(0, arg0, 9, 0);
                func_15036310(0, arg0, 4, 0);
                return;
            }
            break;
        case 0x70:
            func_15034EB4(&gActors[arg0], 10, 11);
            return;
        case 0x7B:
            model_7b_scale_joint_62(&gActors[arg0]);
            return;
        case 0x60:
            harbour_set_joint_1_position(&gActors[arg0]);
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
        end = &D_800D121C;
        do {
            if ((actor->interaction_state != 0) && (actor->hiddenJoints != 0)) {
                actor_hide_joints(actor);
            }
            actor++;
        } while (actor != end);
    }
}
