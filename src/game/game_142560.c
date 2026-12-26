#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_142560.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

/* Two tables that only game_1483E0 reads; they stand in one object with this unit's literals:
 * docs/evidence/data-layout/game_142560_float_constants.md.
 * D_800A2F70: a count, then that many pairs of a point's index and which of two neighbours it follows
 * (func_1511B7D4). D_800A2F84: the three sound ids that func_1511C638 copies to a local. */
const u8 D_800A2F70[17] = { 8, 0, 0, 1, 1, 2, 0, 3, 1, 4, 0, 5, 1, 6, 1, 7, 0 };
const Game1483E0SoundSet D_800A2F84 = { { 0x2B6, 0x2BD, 0x2BE } };

void func_151150B0(PlacedObject *arg0) {

}

void func_151150BC(PlacedObject *arg0) {
    f32 angle;
    f32 full_turn = 360.0f;

    arg0->spinZ = ((arg0->settings.w >> 16) * gFrameTicks) * 0.00390625f;
    arg0->angleZ = arg0->angleZ + arg0->spinZ;
    angle = arg0->angleZ;
    if (angle < 0.0f) {
        arg0->angleZ = angle + full_turn;
        return;
    }
    if (angle >= full_turn) {
        arg0->angleZ = angle - full_turn;
    }
}

void func_1511515C(PlacedObject *arg0) {
    f32 angle;
    f32 full_turn = 360.0f;

    arg0->spinY = ((arg0->settings.w >> 16) * gFrameTicks) * 0.00390625f;
    arg0->angleY = arg0->angleY + arg0->spinY;
    angle = arg0->angleY;
    if (angle < 0.0f) {
        arg0->angleY = angle + full_turn;
        return;
    }
    if (angle >= full_turn) {
        arg0->angleY = angle - full_turn;
    }
}

void func_151151FC(PlacedObject *arg0) {
    f32 angle;
    f32 full_turn = 360.0f;

    arg0->spinX = ((arg0->settings.w >> 16) * gFrameTicks) * 0.00390625f;
    arg0->angleX = arg0->angleX + arg0->spinX;
    angle = arg0->angleX;
    if (angle < 0.0f) {
        arg0->angleX = angle + full_turn;
        return;
    }
    if (angle >= full_turn) {
        arg0->angleX = angle - full_turn;
    }
}

void func_1511529C(PlacedObject *arg0) {

}

void func_151152A8(PlacedObject *arg0) {
    if (arg0->unk_7C.w == 0) {
        arg0->unk_7C.w = arg0->y;
    }
    if (arg0->flags & 4) {
        if (arg0->unk_7C.w - arg0->y < (s16)arg0->settings.w) {
            arg0->y -= (s16)(arg0->settings.w >> 16) * gFrameTicks;
        }
    } else {
        arg0->y += (arg0->unk_7C.w - arg0->y) * 0.05f * gFrameTicks;
    }
}
f32 func_15047D60(f32);

void func_15115368(PlacedObject *actor) {
    s32 start;
    s32 delay;
    f32 elapsed;
    // RULE-EXCEPTION: constant-only local twice, the reference multiplies by a materialised 2.0f (lui at,0x4000 at 0x15115438, mul.s at 0x1511544C); the 2.0f literal folds to add.s and scores 1008
    f32 twice = 2.0f;

    start = actor->settings.w >> 24;
    delay = (s8)(actor->settings.w >> 8);
    if (actor->flags & 4) {
        actor->unk_80.w += gFrameTicks;
    }
    if (actor->unk_80.w <= start) {
        if (!(actor->flags & 4) && actor->unk_80.w != 0) {
            actor->unk_80.w = start;
        }
    } else if (actor->unk_80.w <= start + delay) {
        if (!(actor->flags & 4)) {
            actor->unk_80.w = start + delay;
        }
    } else {
        if (!(actor->flags & 4)) {
            actor->unk_80.w += gFrameTicks;
        }
        elapsed = actor->unk_80.w - start - delay;
        if (actor->unk_84.w == 0) {
            f32 sine;

            sine = func_15047D60(elapsed * 0.628f * twice);
            actor->angleX = -3.0f * sine;
            // RULE-EXCEPTION: reused local sine, the reference spills the shared phase to 0x1C($sp) (swc1 $fv1,0x1C($sp) at 0x15115454); separate sine_x/sine_z locals move it to 0x18 and score 8
            sine = func_15047D60(elapsed * 0.628f * 3.0f);
            actor->angleZ = twice * sine;
            if (elapsed > 10.0f) {
                if (actor->unk_7C.w == 0) {
                    actor->unk_7C.w = actor->y;
                }
                actor->y -= (s8)(actor->settings.w >> 16) * gFrameTicks;
                if ((actor->settings.w & 0xFF) * 16 < actor->unk_7C.w - actor->y) {
                    actor->flags &= 0xFF9E;
                    actor->flags |= 0x20;
                    actor->unk_84.w = 1;
                }
            }
        } else {
            f32 dist;

            {
                f32 dx;
                f32 dz;

                dx = gActors[0].x_position - actor->x;
                dz = gActors[0].z_position - actor->z;
                // RULE-EXCEPTION: in-place square, the reference squares into the difference registers (mul.s $fv0,$fv0,$fv0 at 0x15115560); dist = dx * dx + dz * dz scores 230
                dx *= dx;
                dz *= dz;
                dist = dx + dz;
            }
            if (250000.0f < dist) {
                actor->flags &= 0xFF9E;
                actor->flags |= 1;
                actor->y = actor->unk_7C.w;
                actor->unk_7C.w = 0;
                actor->unk_84.w = 0;
                actor->unk_80.w = 0;
            }
        }
    }
}
