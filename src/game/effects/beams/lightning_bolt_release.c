#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/beams/lightning_bolt_release.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

typedef struct LightningBoltSlot {
    u8 unk_0[8];
    u8 *parent;
    u8 index;
} LightningBoltSlot;

typedef struct LightningBoltObject {
    u8 unk_0[0x60];
    LightningBoltSlot *attachment;
} LightningBoltObject;

void lightning_beam_bolt_unlink(LightningBoltObject *arg0);

void lightning_beam_bolt_free_later_hook(LightningBoltObject *bolt) {
    lightning_beam_bolt_unlink(bolt);
}
void lightning_beam_bolt_free_hook(LightningBoltObject *bolt) {
    lightning_beam_bolt_unlink(bolt);
}
void lightning_beam_bolt_unlink(LightningBoltObject *bolt) {
    LightningBoltSlot *state = bolt->attachment;
    u8 *parent = state->parent;

    *(s32 *)(parent + (state->index * 4) + 0x12C) = 0;
}
