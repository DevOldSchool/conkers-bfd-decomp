#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_pair_fd_fe.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void placed_object_rebound_z(PlacedObject *);

void placed_object_activate_pair_fd_fe(PlacedObject *object) {
    PlacedObject *objectFE;
    PlacedObject *objectFD;

    if ((object->state & 3) != 2) {
        if ((object->flags & 4) && (gFirstActorExtension->slamLanded != 0)) {
            objectFE = placed_object_find_by_id(0xFE);
            objectFE->state &= 0xFFFC;
            objectFE->state |= 2;
            objectFD = placed_object_find_by_id(0xFD);
            objectFD->state &= 0xFFFC;
            objectFD->state |= 2;
        }
    } else {
        placed_object_rebound_z(object);
    }
}
