#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/effect_reset_callbacks.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

void effect_lists_reset(s32 selector) {
    s32 start = 0;
    s32 end = 104;
    s32 row;
    s32 column;

    if (selector == 1) {
        end = 101;
    } else if (selector == 2) {
        start = 101;
    }

    for (row = 0; row < 2; row++) {
        for (column = start; column < end; column++) {
            gEffectLists[row][column] = NULL;
        }
    }
}

typedef void (*EffectResetCallback)(void);

void effect_run_reset_callbacks(s32 selector) {
    EffectResetCallback *callbacks;
    EffectResetCallback *callback;
    s32 index;
    s32 count;

    if (selector == 1) {
        callbacks = &gEffectResetCallback1;
        count = 1;
    } else if (selector == 2) {
        callbacks = &gEffectResetCallback2;
        count = 1;
    } else {
        count = 0;
    }
    index = 0;
    if (count > 0) {
        callback = callbacks;
        do {
            (*callback)();
            index += 1;
            callback += 1;
        } while (index != count);
    }
    gRenderLastTexture = -1;
}

/*
 * This unit's complete .data section, 0x80082BD0-0x80082BD8 plus end-of-object padding to 0x80082BE0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void particle_emitter_reset_elapsed_steps(void);

void (*gEffectResetCallback1)(void) = particle_emitter_reset_elapsed_steps;
void (*gEffectResetCallback2)(void) = particle_emitter_reset_elapsed_steps;
