#include "types.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_B21B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

/*
 * The seven model groups that actor_get_animation_model_representative scans and their sizes: this object's
 * whole .rodata, 0x8009D920-0x8009D95B plus end-of-object padding to 0x8009D960.
 * Evidence: docs/evidence/boundaries/game/game_object_seams.md
 */
const u8 D_8009D920[21] = { 0, 1, 2, 3, 4, 59, 117, 128, 130, 136, 144, 150, 152, 156, 157, 159, 160, 176, 177, 178, 180 };
const u8 D_8009D938[5] = { 90, 95, 116, 122, 141 };
const u8 D_8009D940[2] = { 58, 61 };
const u8 D_8009D944[3] = { 80, 154, 155 };
const u8 D_8009D948[2] = { 16, 56 };
const u8 D_8009D94C[2] = { 83, 165 };
const u8 D_8009D950[4] = { 5, 173, 174, 175 };
const u8 D_8009D954[7] = { 21, 5, 2, 3, 2, 2, 4 };

/* The groups in the order of their sizes: the whole .data, padded to 0x80087260. */
const u8 *D_80087240[7] = {
    D_8009D920, D_8009D938, D_8009D940, D_8009D944, D_8009D948, D_8009D94C, D_8009D950,
};

/* Semantic role: actor_get_animation_model_representative.
 * Scans seven model-sharing groups, returning the first member of the first
 * matching group or the current model byte unchanged. Model assignment stores
 * this bank-02 animation-resource model index separately at actor +6.
 * See docs/evidence/assets/naming/actor_animation_model_group_semantics.md.
 */
s32 actor_get_animation_model_representative(struct127 *arg0) {
    s32 i;
    s32 j;
    s32 value;

    value = arg0->id;
    for (i = 0; i < 7; i++) {
        for (j = 0; j < D_8009D954[i]; j++) {
            if (value == D_80087240[i][j]) {
                return D_80087240[i][0];
            }
        }
    }
    return value;
}
