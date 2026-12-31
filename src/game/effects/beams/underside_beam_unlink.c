#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/beams/underside_beam_unlink.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct UndersideBeamSlot {
    u8 unk_0[8];
    s32 beam;
} UndersideBeamSlot;

typedef struct UndersideBeamParent {
    u8 unk_0[0x28];
    UndersideBeamSlot slot;
} UndersideBeamParent;

typedef struct UndersideBeamChild {
    u8 unk_0[0x160];
    UndersideBeamParent *parent;
} UndersideBeamChild;

void underside_beam_unlink(UndersideBeamChild *child) {
    UndersideBeamParent **parentLink = &child->parent;

    if (*parentLink) {
        UndersideBeamSlot *state = &(*parentLink)->slot;

        state->beam = 0;
    }
}
