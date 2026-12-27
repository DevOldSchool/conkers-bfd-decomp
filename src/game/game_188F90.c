#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_188F90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_reconciled_pointer_singleton_15bae0.md
 */

s32 texture_animate_frame(u8, void *, void *, u8);
/* This unit's complete .data section, 0x8008B050-0x8008B080: two display lists
 * that native code does not reference (the record at 0x8008C858 points at
 * them) and the update and action callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_8008B050[] = {
    gsDPPipeSync(),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx D_8008B068[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*D_8008B078[])(u8 *) = { NULL };
s32 (*D_8008B07C[])(u8 *) = { NULL };

void func_1515BAE0(FlatQuadEffect *arg0) {
    s8 updateCallback;
    s16 expiredCallback;
    u8 var_v1;

    var_v1 = 0;
    if (arg0->flags & 1) {
        arg0->timer =
            (s16)(arg0->timer - gFrameTicks);
        if (arg0->timer < 0) {
            var_v1 = 1;
        }
    }
    if (var_v1 == 0) {
        updateCallback = arg0->updateCallback;
        if (updateCallback != -1) {
            if (D_8008B078[updateCallback]((u8 *)arg0) == 0) {
                var_v1 = 1;
            }
        }
        if (arg0->frameSpeed != 0) {
            var_v1 = texture_animate_frame(arg0->texture, &arg0->frameSpeed,
                                   &arg0->frame, arg0->unk_12);
        }
    }
    if (var_v1 != 0) {
        expiredCallback = arg0->expiredCallback;
        if (expiredCallback != -1) {
            if (D_8008B07C[expiredCallback]((u8 *)arg0) != 0) {
                effect_destroy(arg0);
            }
        } else {
            effect_destroy(arg0);
        }
    }
}
