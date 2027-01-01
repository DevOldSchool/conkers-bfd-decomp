#include "types.h"
#include "game_vec.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/animation/actor_animation_model.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

/*
 * The seven model groups that actor_get_animation_model_representative scans and their sizes: this object's
 * whole .rodata, 0x8009D920-0x8009D95B plus end-of-object padding to 0x8009D960.
 * Evidence: docs/evidence/boundaries/game/game_object_seams.md
 */
const u8 gAnimationModelsFor0[21] = { 0, 1, 2, 3, 4, 59, 117, 128, 130, 136, 144, 150, 152, 156, 157, 159, 160, 176,
    177, 178, 180 };
const u8 gAnimationModelsFor90[5] = { 90, 95, 116, 122, 141 };
const u8 gAnimationModelsFor58[2] = { 58, 61 };
const u8 gAnimationModelsFor80[3] = { 80, 154, 155 };
const u8 gAnimationModelsFor16[2] = { 16, 56 };
const u8 gAnimationModelsFor83[2] = { 83, 165 };
const u8 gAnimationModelsFor5[4] = { 5, 173, 174, 175 };
const u8 gAnimationModelGroupSizes[7] = { 21, 5, 2, 3, 2, 2, 4 };

/* The groups in the order of their sizes: the whole .data, padded to 0x80087260. */
const u8 *gAnimationModelGroups[7] = {
    gAnimationModelsFor0, gAnimationModelsFor90, gAnimationModelsFor58, gAnimationModelsFor80,
        gAnimationModelsFor16, gAnimationModelsFor83, gAnimationModelsFor5,
};

/* Semantic role: actor_get_animation_model_representative.
 * Scans seven model-sharing groups, returning the first member of the first
 * matching group or the current model byte unchanged. Model assignment stores
 * this bank-02 animation-resource model index separately at actor +6.
 * See docs/evidence/assets/naming/actor_animation_model_group_semantics.md.
 */
s32 actor_get_animation_model_representative(Actor *actor) {
    s32 group;
    s32 member;
    s32 modelId;

    modelId = actor->id;
    for (group = 0; group < 7; group++) {
        for (member = 0; member < gAnimationModelGroupSizes[group]; member++) {
            if (modelId == gAnimationModelGroups[group][member]) {
                return gAnimationModelGroups[group][0];
            }
        }
    }
    return modelId;
}
