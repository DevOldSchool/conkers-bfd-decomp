#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_FC550.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void func_15117798(PlacedObject *);

void func_150CF0A0(PlacedObject *arg0) {
    PlacedObject *temp_v0;
    PlacedObject *temp_v0_2;

    if ((arg0->state & 3) != 2) {
        if ((arg0->flags & 4) && (D_800CC5EC->unk57 != 0)) {
            temp_v0 = placed_object_find_by_id(0xFE);
            temp_v0->state &= 0xFFFC;
            temp_v0->state |= 2;
            temp_v0_2 = placed_object_find_by_id(0xFD);
            temp_v0_2->state &= 0xFFFC;
            temp_v0_2->state |= 2;
        }
    } else {
        func_15117798(arg0);
    }
}
