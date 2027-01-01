#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_spin_and_drop.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

/* Two tables that only placed_object_mesh_and_sway reads; they stand in one object with this unit's literals:
 * docs/evidence/data-layout/game_142560_float_constants.md.
 * placed_object_rotate_mesh_from_neighbors reads the count at gPlacedObjectRotationPairs,
 * then pairs of vertex index and neighbour selector.
 * placed_object_update_group_visibility copies the three sound IDs at gPlacedGroupPanSounds to a local. */
const u8 gPlacedObjectRotationPairs[17] = { 8, 0, 0, 1, 1, 2, 0, 3, 1, 4, 0, 5, 1, 6, 1, 7, 0 };
const PlacedGroupPanSounds gPlacedGroupPanSounds = { { 0x2B6, 0x2BD, 0x2BE } };

void placed_object_update_marker(PlacedObject *object) {

}

void placed_object_spin_z(PlacedObject *object) {
    f32 angle;
    f32 fullTurn = 360.0f;

    object->spinZ = ((object->settings.w >> 16) * gFrameTicks) * 0.00390625f;
    object->angleZ = object->angleZ + object->spinZ;
    angle = object->angleZ;
    if (angle < 0.0f) {
        object->angleZ = angle + fullTurn;
        return;
    }
    if (angle >= fullTurn) {
        object->angleZ = angle - fullTurn;
    }
}

void placed_object_spin_y(PlacedObject *object) {
    f32 angle;
    f32 fullTurn = 360.0f;

    object->spinY = ((object->settings.w >> 16) * gFrameTicks) * 0.00390625f;
    object->angleY = object->angleY + object->spinY;
    angle = object->angleY;
    if (angle < 0.0f) {
        object->angleY = angle + fullTurn;
        return;
    }
    if (angle >= fullTurn) {
        object->angleY = angle - fullTurn;
    }
}

void placed_object_spin_x(PlacedObject *object) {
    f32 angle;
    f32 fullTurn = 360.0f;

    object->spinX = ((object->settings.w >> 16) * gFrameTicks) * 0.00390625f;
    object->angleX = object->angleX + object->spinX;
    angle = object->angleX;
    if (angle < 0.0f) {
        object->angleX = angle + fullTurn;
        return;
    }
    if (angle >= fullTurn) {
        object->angleX = angle - fullTurn;
    }
}

void placed_object_update_55_noop(PlacedObject *object) {

}

void placed_object_lower_on_contact(PlacedObject *object) {
    if (object->unk_7C.w == 0) {
        object->unk_7C.w = object->y;
    }
    if (object->flags & 4) {
        if (object->unk_7C.w - object->y < (s16)object->settings.w) {
            object->y -= (s16)(object->settings.w >> 16) * gFrameTicks;
        }
    } else {
        object->y += (object->unk_7C.w - object->y) * 0.05f * gFrameTicks;
    }
}
f32 sinf(f32);

void placed_object_shake_and_drop(PlacedObject *object) {
    s32 start;
    s32 delay;
    f32 elapsed;
    // RULE-EXCEPTION: constant-only local twice, the reference multiplies by a materialised 2.0f (lui at,0x4000 at 0x15115438, mul.s at 0x1511544C); the 2.0f literal folds to add.s and scores 1008
    f32 twice = 2.0f;

    start = object->settings.w >> 24;
    delay = (s8)(object->settings.w >> 8);
    if (object->flags & 4) {
        object->unk_80.w += gFrameTicks;
    }
    if (object->unk_80.w <= start) {
        if (!(object->flags & 4) && object->unk_80.w != 0) {
            object->unk_80.w = start;
        }
    } else if (object->unk_80.w <= start + delay) {
        if (!(object->flags & 4)) {
            object->unk_80.w = start + delay;
        }
    } else {
        if (!(object->flags & 4)) {
            object->unk_80.w += gFrameTicks;
        }
        elapsed = object->unk_80.w - start - delay;
        if (object->unk_84.w == 0) {
            f32 sine;

            sine = sinf(elapsed * 0.628f * twice);
            object->angleX = -3.0f * sine;
            // RULE-EXCEPTION: reused local sine, the reference spills the shared phase to 0x1C($sp) (swc1 $fv1,0x1C($sp) at 0x15115454); separate sine_x/sine_z locals move it to 0x18 and score 8
            sine = sinf(elapsed * 0.628f * 3.0f);
            object->angleZ = twice * sine;
            if (elapsed > 10.0f) {
                if (object->unk_7C.w == 0) {
                    object->unk_7C.w = object->y;
                }
                object->y -= (s8)(object->settings.w >> 16) * gFrameTicks;
                if ((object->settings.w & 0xFF) * 16 < object->unk_7C.w - object->y) {
                    object->flags &= 0xFF9E;
                    object->flags |= 0x20;
                    object->unk_84.w = 1;
                }
            }
        } else {
            f32 dist;

            {
                f32 dx;
                f32 dz;

                dx = gActors[0].x_position - object->x;
                dz = gActors[0].z_position - object->z;
                // RULE-EXCEPTION: in-place square, the reference squares into the difference registers (mul.s $fv0,$fv0,$fv0 at 0x15115560); dist = dx * dx + dz * dz scores 230
                dx *= dx;
                dz *= dz;
                dist = dx + dz;
            }
            if (250000.0f < dist) {
                object->flags &= 0xFF9E;
                object->flags |= 1;
                object->y = object->unk_7C.w;
                object->unk_7C.w = 0;
                object->unk_84.w = 0;
                object->unk_80.w = 0;
            }
        }
    }
}
