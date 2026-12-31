#include "types.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_spring_yz.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

f32 placed_object_step_spring_angle(void *motion, f32 angle);            /* extern */

void placed_object_spring_z(PlacedObject *object) {
    object->angleZ = placed_object_step_spring_angle(object, object->angleZ);
}
void placed_object_spring_y(PlacedObject *object) {
    object->angleY = placed_object_step_spring_angle(object, object->angleY);
}
