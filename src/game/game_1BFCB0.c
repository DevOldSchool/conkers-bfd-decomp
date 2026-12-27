#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1BFCB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct Game1BFCB0Record {
    u8 pad0[4];
    u8 id;
} Game1BFCB0Record;

typedef void (*Game1BFCB0Handler)(void *arg0);

extern s32 func_151928B0(void *arg0, s32 *arg1);
extern s32 material_get_kind(s32 arg0);

void actor_start_surface_effect(Actor *arg0, s32 arg1) {
    s32 sp2C;
    Game1BFCB0Handler callback;
    s32 temp_v0;
    s32 var_v0;

    if ((arg0 != 0) && (func_151928B0(arg0, &sp2C) != 0)) {
        temp_v0 = material_get_kind(arg0->groundMaterial);
        switch (temp_v0) {
        default:
            var_v0 = 1;
            break;
        case 5:
            if (gLevel == LEVEL_W1_DINO_ARENA) {
                var_v0 = 2;
            } else {
                var_v0 = 1;
            }
            break;
        case 6:
            var_v0 = 3;
            break;
        }
        callback = D_8008F860[sp2C][var_v0];
        if (callback != 0) {
            callback(arg0);
        }
    }
}

s32 func_151928B0(void *arg0, s32 *arg1) {
    s32 result;

    switch (((Game1BFCB0Record *)arg0)->id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        result = 1;
        *arg1 = 0;
        break;
    case 0x53:
        result = 1;
        *arg1 = 1;
        break;
    default:
        result = 0;
        break;
    }
    return result;
}

/*
 * This unit's .data from 0x8008F840 to 0x8008F868 plus end-of-object padding to
 * 0x8008F870 (maintainer ruling 2026-12-12, one end fixed): one four-entry
 * handler table per record kind, indexed by the mode 1-3 that actor_start_surface_effect
 * picks, and the kind table that points at them.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game1BFCB0Handler D_8008F840[] = { NULL, NULL, actor_feet_smoke_create, NULL };
Game1BFCB0Handler D_8008F850[] = { NULL, NULL, actor_joint_smoke_pair_create, NULL };
Game1BFCB0Handler *D_8008F860[] = { D_8008F840, D_8008F850 };
