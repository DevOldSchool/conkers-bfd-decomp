#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BFCB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct Game1BFCB0Record {
    u8 pad0[4];
    u8 field_4;
} Game1BFCB0Record;

typedef void (*Game1BFCB0Handler)(void *arg0);

extern s32 func_151928B0(void *arg0, s32 *arg1);
extern s32 func_1510F8CC(s32 arg0);
extern Game1BFCB0Handler *D_8008F860[];
extern s32 D_800BE9F0;

void func_15192800(void *arg0, s32 arg1) {
    s32 sp2C;
    Game1BFCB0Handler callback;
    s32 temp_v0;
    s32 var_v0;

    if ((arg0 != 0) && (func_151928B0(arg0, &sp2C) != 0)) {
        temp_v0 = func_1510F8CC(*(s32 *)((u8 *)arg0 + 0x184));
        switch (temp_v0) {
        default:
            var_v0 = 1;
            break;
        case 5:
            if (D_800BE9F0 == 0x14) {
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

    switch (((Game1BFCB0Record *)arg0)->field_4) {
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
 * handler table per record kind, indexed by the mode 1-3 that func_15192800
 * picks, and the kind table that points at them.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game1BFCB0Handler D_8008F840[] = { NULL, NULL, func_15192920, NULL };
Game1BFCB0Handler D_8008F850[] = { NULL, NULL, func_151B1AB0, NULL };
Game1BFCB0Handler *D_8008F860[] = { D_8008F840, D_8008F850 };
