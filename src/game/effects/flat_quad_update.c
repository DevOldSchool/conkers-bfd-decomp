#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/flat_quad_update.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_reconciled_pointer_singleton_15bae0.md
 */

s32 texture_animate_frame(u8, void *, void *, u8);
/* This unit's complete .data section, 0x8008B050-0x8008B080: two display lists
 * that native code does not reference (the record at 0x8008C858 points at
 * them) and the update and action callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gFlatQuadSetupDL[] = {
    gsDPPipeSync(),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gFlatQuadEndDL[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*gFlatQuadUpdateCallbacks[])(u8 *) = { NULL };
s32 (*gFlatQuadExpiryCallbacks[])(u8 *) = { NULL };

void flat_quad_effect_update(FlatQuadEffect *effect) {
    s8 updateCallback;
    s16 expiredCallback;
    u8 expired;

    expired = 0;
    if (effect->flags & 1) {
        effect->timer =
            (s16)(effect->timer - gFrameTicks);
        if (effect->timer < 0) {
            expired = 1;
        }
    }
    if (expired == 0) {
        updateCallback = effect->updateCallback;
        if (updateCallback != -1) {
            if (gFlatQuadUpdateCallbacks[updateCallback]((u8 *)effect) == 0) {
                expired = 1;
            }
        }
        if (effect->frameSpeed != 0) {
            expired = texture_animate_frame(effect->texture, &effect->frameSpeed,
                                   &effect->frame, effect->animationFlags);
        }
    }
    if (expired != 0) {
        expiredCallback = effect->expiredCallback;
        if (expiredCallback != -1) {
            if (gFlatQuadExpiryCallbacks[expiredCallback]((u8 *)effect) != 0) {
                effect_destroy(effect);
            }
        } else {
            effect_destroy(effect);
        }
    }
}
