#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1319D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */


void func_15104520(struct108 *arg0) {
    f32 temp_fv0;
    struct127 *temp_a1;

    if ((arg0->unk6FC != 0) || (arg0->unk6C8 == 0)) {
        arg0->unk348 = 117.0f;
        arg0->unk34C = 117.0f;
        arg0->unk374 = 370.0f;
        arg0->unk190 = 77.0f;
    }
    temp_a1 = arg0->unk3D0;
    if ((temp_a1->xz_velocity < 50.0f) && (arg0->unk3E8 == 0)) {
        temp_fv0 = arg0->unk374;
        if ((0.5f * temp_fv0) < (arg0->unk_370 - temp_fv0)) {
            func_15128774(arg0, temp_a1);
        }
    }
}
