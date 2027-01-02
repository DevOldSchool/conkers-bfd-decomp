#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x8009CDD0-0x8009D915 (2,885 bytes,
 * placed with its three alignment bytes).
 * Original file unknown. The block follows the last switch table of
 * actor_spawning_and_shots (it ends at 0x8009CDCC) and ends eleven zero bytes before the
 * first list of actor_animation_model (0x8009D920). actor_spawning_and_shots defines the two pointer
 * tables that reach it, but its own constants would stand before its switch
 * tables and literals, not after them.
 * Candidates: an object of its own between actor_spawning_and_shots and actor_animation_model, which
 * are adjacent in link order.
 * Read by: actor_spawning_and_shots (the entries: actor_add_attachment_set, actor_remove_attachment_set; the model
 * lists, through the pointer actor_apply_character_defaults stores in the actor: actor_spawn,
 * actor_prepare_representation_vertices, actor_release_representation_vertices,
     actor_load_representation_resources, actor_release_model_resources,
     actor_get_override_or_base_representation_model,
 * model_update_release_timers), actor_attachments (attachment_create), actor_animation_events (actor_event_play_surface_sound),
 * actor_draw_and_pose (actor_update_distance_representation, actor_apply_representation_override) and actor_expressions (actor_get_expression_action_table and
 * its callers).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Model index lists that gActorRepresentationModelLists points at. A model's defaults give
 * the number of entries used. The lengths are the largest any stored model uses. */
const u8 gActorModel0Representations[7] = { 0, 1, 2, 3, 4, 130, 150 };
const u8 gActorModel150Representations[6] = { 150, 150, 150, 150, 150, 130 };
const u8 gActorModel58Representations[6] = { 58, 58, 58, 58, 58, 61 };
const u8 gActorModel84Representations[2] = { 84, 104 };
const u8 gActorModel90Representations[3] = { 90, 90, 90 };

/* The 178 entries behind the 175 lists of gAttachmentSets, in address order. */
const AttachmentSetEntry gAttachmentSet1Rigid[1] = { { 12, 15, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet131Rigid[1] = { { 12, 10, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet18Rigid[1] = { { 12, 15, 0, 1, 0, 0, 0, 0, { 15, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet2Child[1] = { { 48, 11, 18, 0, 1, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet3Rigid[1] = { { 14, 6, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet4Rigid[1] = { { 13, 16, 0, 1, 0, 0, 0, 1, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet5ExpressionAnimated[1] = { { 132, 12, 6, 2, 0, 0, 1, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet6ExpressionRigid[1] = { { 15, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet7ExpressionRigid[1] = { { 16, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet8Rigid[1] = { { 17, 4, 14, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet9Rigid[1] = { { 19, 21, 1, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet12Rigid[1] = { { 20, 18, 0, 1, 0, 0, 0, 1, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet10ExpressionRigid[1] = { { 18, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet13Rigid[1] = { { 21, 9, 0, 1, 0, 0, 0, 0, { 68, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet11ExpressionMixedPair[2] = {
    { 132, 12, 6, 2, 0, 0, 1, 0, { 0, 0, 0 }, 0, 0 },
    { 18, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 },
};
const AttachmentSetEntry gAttachmentSet14RigidPair[2] = {
    { 23, 4, 0, 1, 0, 0, 0, 0, { 69, 0, 0 }, 0, 0 },
    { 22, 9, 0, 1, 0, 0, 0, 0, { 69, 0, 0 }, 0, 0 },
};
const AttachmentSetEntry gAttachmentSet15Child[1] = { { 64, 9, 5, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet16Rigid[1] = { { 24, 9, 0, 1, 0, 0, 0, 0, { 70, 476, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet21Rigid[1] = { { 25, 9, 2, 1, 0, 0, 0, 0, { 13, 415, 14 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet29Rigid[1] = { { 26, 4, 23, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet30Rigid[1] = { { 27, 9, 23, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet164Rigid[1] = { { 26, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 64, 1 } };
const AttachmentSetEntry gAttachmentSet165Rigid[1] = { { 27, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet141Rigid[1] = { { 108, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet145Rigid[1] = { { 35, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet140Rigid[1] = { { 107, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet22Rigid[1] = { { 65, 9, 16, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet36Rigid[1] = { { 32, 9, 24, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet174Rigid[1] = { { 32, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet146Rigid[1] = { { 32, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet44Rigid[1] = { { 76, 4, 18, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet31Animated[1] = { { 137, 0, 5, 2, 0, 0, 9, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet32Rigid[1] = { { 28, 9, 3, 1, 0, 0, 0, 0, { 85, 87, 86 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet53Rigid[1] = { { 36, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet55Animated[1] = { { 140, 0, 9, 2, 0, 0, 12, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet58Animated[1] = { { 142, 10, 5, 2, 0, 0, 6, 1, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet59Animated[1] = { { 141, 9, 5, 2, 0, 0, 7, 1, { 155, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet172Animated[1] = { { 141, 9, 5, 2, 0, 0, 7, 1, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet65Animated[1] = { { 143, 9, 5, 2, 0, 0, 13, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet64Animated[1] = { { 144, 4, 5, 2, 0, 0, 14, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet66Animated[1] = { { 145, 0, 5, 2, 0, 0, 15, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet77Rigid[1] = { { 50, 0, 10, 1, 0, 4, 0, 24, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet136Rigid[1] = { { 50, 0, 0, 1, 0, 4, 0, 8, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet78Rigid[1] = { { 50, 0, 0, 1, 0, 4, 0, 16, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet80Rigid[1] = { { 51, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet82Rigid[1] = { { 52, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet75Rigid[1] = { { 48, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet83Rigid[1] = { { 54, 51, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet84Animated[1] = { { 151, 21, 12, 2, 0, 0, 20, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet76Rigid[1] = { { 49, 9, 4, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet67Animated[1] = { { 146, 18, 5, 2, 0, 0, 16, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet70Animated[1] = { { 147, 14, 5, 2, 0, 0, 16, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet94Animated[1] = { { 148, 14, 5, 2, 0, 0, 16, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet71Animated[1] = { { 149, 2, 0, 2, 0, 0, 17, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet51Animated[1] = { { 139, 9, 0, 2, 0, 0, 11, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet39Rigid[1] = { { 31, 9, 0, 1, 0, 0, 0, 0, { 104, 145, 148 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet40Rigid[1] = { { 33, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet47Rigid[1] = { { 123, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet41Rigid[1] = { { 34, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet42Rigid[1] = { { 35, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet34Rigid[1] = { { 124, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet35Animated[1] = { { 133, 12, 5, 2, 0, 0, 2, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet68Rigid[1] = { { 29, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet101Rigid[1] = { { 30, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet102Rigid[1] = { { 80, 9, 19, 1, 0, 0, 0, 2, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet69Rigid[1] = { { 45, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet72Rigid[1] = { { 46, 16, 0, 1, 0, 0, 0, 4, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet73Rigid[1] = { { 150, 18, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet74Rigid[1] = { { 47, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet17Child[1] = { { 65, 0, 28, 0, 2, 4, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet19Animated[1] = { { 135, 9, 5, 2, 0, 0, 4, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet43Animated[1] = { { 131, 19, 5, 2, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet28Animated[1] = { { 136, 9, 5, 2, 0, 0, 5, 0, { 17, 38, 41 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet91Animated[1] = { { 152, 9, 5, 2, 0, 0, 5, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet168Animated[1] = { { 152, 9, 5, 2, 0, 0, 5, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet171Animated[1] = { { 159, 0, 5, 2, 0, 0, 28, 1, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet169Animated[1] = { { 159, 0, 5, 2, 0, 0, 28, 1, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet170Rigid[1] = { { 129, 0, 0, 1, 0, 0, 0, 1, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet26Animated[1] = { { 153, 18, 15, 2, 0, 0, 22, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet104Animated[1] = { { 154, 18, 5, 2, 0, 0, 24, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet116Animated[1] = { { 155, 9, 5, 2, 0, 0, 25, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet103Animated[1] = { { 156, 12, 5, 2, 0, 0, 25, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet143Animated[1] = { { 155, 9, 5, 2, 0, 0, 25, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet117Animated[1] = { { 157, 9, 5, 2, 0, 0, 26, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet144Animated[1] = { { 157, 9, 5, 2, 0, 0, 26, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet105Rigid[1] = { { 81, 19, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet49Rigid[1] = { { 79, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet50Rigid[1] = { { 78, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet79Child[1] = { { 29, 9, 28, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet85Child[1] = { { 110, 9, 28, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet46Child[1] = { { 47, 9, 28, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet57Rigid[1] = { { 39, 2, 11, 1, 0, 0, 0, 12, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet81Rigid[1] = { { 53, 2, 11, 1, 0, 0, 0, 12, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet60Rigid[1] = { { 40, 12, 8, 1, 0, 0, 0, 2, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet158Rigid[1] = { { 120, 9, 0, 1, 0, 0, 0, 2, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet62Rigid[1] = { { 43, 12, 0, 1, 0, 0, 0, 1, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet63Rigid[1] = { { 44, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet61Rigid[1] = { { 41, 9, 11, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet147Rigid[1] = { { 42, 0, 11, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet130Rigid[1] = { { 101, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet56RigidPair[2] = {
    { 38, 2, 7, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 },
    { 37, 7, 7, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 },
};
const AttachmentSetEntry gAttachmentSet54Child[1] = { { 18, 0, 2, 0, 0, 52, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet134Child[1] = { { 137, 9, 38, 0, 0, 4, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet159Child[1] = { { 186, 9, 38, 0, 0, 4, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet86Rigid[1] = { { 55, 9, 17, 1, 0, 0, 0, 5, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet87Rigid[1] = { { 56, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet160Rigid[1] = { { 57, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet33Rigid[1] = { { 122, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet88Rigid[1] = { { 58, 9, 0, 1, 0, 0, 0, 2, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet166Rigid[1] = { { 58, 9, 0, 1, 0, 0, 0, 2, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet25Rigid[1] = { { 64, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet89Rigid[1] = { { 60, 3, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet92Rigid[1] = { { 61, 1, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet24Rigid[1] = { { 63, 2, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet20Rigid[1] = { { 62, 2, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet90Rigid[1] = { { 59, 40, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet93Rigid[1] = { { 59, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet23Rigid[1] = { { 66, 12, 22, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet97Rigid[1] = { { 67, 9, 22, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet45Rigid[1] = { { 67, 9, 22, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet37Rigid[1] = { { 70, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet38Rigid[1] = { { 71, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet27Rigid[1] = { { 68, 2, 0, 1, 0, 0, 0, 2, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet52Rigid[1] = { { 69, 2, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet95Rigid[1] = { { 72, 17, 21, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet96Rigid[1] = { { 73, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet98Rigid[1] = { { 74, 19, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet106Rigid[1] = { { 82, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet107Rigid[1] = { { 83, 0, 0, 1, 0, 0, 0, 8, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet108Rigid[1] = { { 84, 14, 0, 1, 0, 0, 0, 8, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet109Rigid[1] = { { 85, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet112Rigid[1] = { { 86, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet118AppearanceRigid[1] = { { 90, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet119AppearanceRigid[1] = { { 91, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet120AppearanceRigid[1] = { { 92, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet121Rigid[1] = { { 93, 23, 20, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet123Rigid[1] = { { 95, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet161Rigid[1] = { { 127, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet124Rigid[1] = { { 94, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet122Rigid[1] = { { 93, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet113Rigid[1] = { { 87, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet114Rigid[1] = { { 88, 1, 0, 1, 0, 0, 0, 4, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet115Rigid[1] = { { 89, 0, 0, 1, 0, 0, 0, 4, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet100Rigid[1] = { { 75, 4, 18, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet99Rigid[1] = { { 77, 9, 16, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet125Rigid[1] = { { 96, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet126Rigid[1] = { { 97, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet127Rigid[1] = { { 99, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet128Rigid[1] = { { 98, 44, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet129Rigid[1] = { { 100, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet133Rigid[1] = { { 102, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet137Rigid[1] = { { 103, 9, 16, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet138Rigid[1] = { { 105, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet139Rigid[1] = { { 106, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet173Rigid[1] = { { 106, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet142Rigid[1] = { { 109, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet148Rigid[1] = { { 110, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet149Rigid[1] = { { 111, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 64, 1 } };
const AttachmentSetEntry gAttachmentSet162Rigid[1] = { { 111, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet150Rigid[1] = { { 112, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const AttachmentSetEntry gAttachmentSet163Rigid[1] = { { 112, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet151Rigid[1] = { { 113, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet152Rigid[1] = { { 117, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet157Rigid[1] = { { 119, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet153Rigid[1] = { { 118, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet154Rigid[1] = { { 114, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet155Rigid[1] = { { 115, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet156Rigid[1] = { { 116, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet132Animated[1] = { { 158, 9, 5, 2, 0, 0, 27, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet135Rigid[1] = { { 104, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet48Rigid[1] = { { 121, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet110Rigid[1] = { { 125, 15, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet111Rigid[1] = { { 126, 11, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet167Rigid[1] = { { 128, 2, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const AttachmentSetEntry gAttachmentSet175Rigid[1] = { { 130, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };

/* Five list numbers of gAttachmentSets (1-based) that actor_get_expression_action_table returns. */
const u8 gExpressionAttachmentSetIds[5] = { 5, 6, 7, 10, 11 };
