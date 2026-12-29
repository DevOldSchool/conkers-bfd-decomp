#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_35D20.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void effect_lists_reset(s32 arg0) {
    s32 start = 0;
    s32 end = 104;
    s32 row;
    s32 column;

    if (arg0 == 1) {
        end = 101;
    } else if (arg0 == 2) {
        start = 101;
    }

    for (row = 0; row < 2; row++) {
        for (column = start; column < end; column++) {
            gEffectLists[row][column] = NULL;
        }
    }
}

typedef void (*Game35D20Callback)(void);

void func_15008930(s32 arg0) {
    Game35D20Callback *sp2C;
    Game35D20Callback *var_s1;
    s32 var_s0;
    s32 var_s2;

    if (arg0 == 1) {
        sp2C = &D_80082BD0;
        var_s2 = 1;
    } else if (arg0 == 2) {
        sp2C = &D_80082BD4;
        var_s2 = 1;
    } else {
        var_s2 = 0;
    }
    var_s0 = 0;
    if (var_s2 > 0) {
        var_s1 = sp2C;
        do {
            (*var_s1)();
            var_s0 += 1;
            var_s1 += 1;
        } while (var_s0 != var_s2);
    }
    gRenderLastTexture = -1;
}

/*
 * This unit's complete .data section, 0x80082BD0-0x80082BD8 plus end-of-object padding to 0x80082BE0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void func_150089D0(void);

void (*D_80082BD0)(void) = func_150089D0;
void (*D_80082BD4)(void) = func_150089D0;
