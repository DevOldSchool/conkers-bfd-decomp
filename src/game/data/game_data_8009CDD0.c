#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x8009CDD0-0x8009D915 (2,885 bytes,
 * placed with its three alignment bytes).
 * Original file unknown. The block follows the last switch table of
 * game_AEB40 (it ends at 0x8009CDCC) and ends eleven zero bytes before the
 * first list of game_B21B0 (0x8009D920). game_AEB40 defines the two pointer
 * tables that reach it, but its own constants would stand before its switch
 * tables and literals, not after them.
 * Candidates: an object of its own between game_AEB40 and game_B21B0, which
 * are adjacent in link order.
 * Read by: game_AEB40 (the entries: actor_add_attachment_set, actor_remove_attachment_set; the model
 * lists, through the pointer actor_apply_character_defaults stores in the actor: actor_spawn,
 * actor_prepare_representation_vertices, actor_release_representation_vertices,
     actor_load_representation_resources, actor_release_model_resources,
     actor_get_override_or_base_representation_model,
 * model_update_release_timers), game_5D2C0 (attachment_create), game_981E0 (actor_event_play_surface_sound),
 * game_58F80 (actor_update_distance_representation, actor_apply_representation_override) and game_AB760 (actor_get_expression_action_table and
 * its callers).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Model index lists that D_80086CAC points at. A model's defaults give the number of entries used; the
 * lengths are the largest any stored model uses. */
const u8 D_8009CDD0[7] = { 0, 1, 2, 3, 4, 130, 150 };
const u8 D_8009CDD8[6] = { 150, 150, 150, 150, 150, 130 };
const u8 D_8009CDE0[6] = { 58, 58, 58, 58, 58, 61 };
const u8 D_8009CDE8[2] = { 84, 104 };
const u8 D_8009CDEC[3] = { 90, 90, 90 };

/* The 178 entries behind the 175 lists of gAttachmentSets, in address order. */
const GameAEB40Entry D_8009CDF0[1] = { { 12, 15, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE00[1] = { { 12, 10, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE10[1] = { { 12, 15, 0, 1, 0, 0, 0, 0, { 15, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE20[1] = { { 48, 11, 18, 0, 1, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE30[1] = { { 14, 6, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE40[1] = { { 13, 16, 0, 1, 0, 0, 0, 1, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE50[1] = { { 132, 12, 6, 2, 0, 0, 1, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE60[1] = { { 15, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE70[1] = { { 16, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE80[1] = { { 17, 4, 14, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CE90[1] = { { 19, 21, 1, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CEA0[1] = { { 20, 18, 0, 1, 0, 0, 0, 1, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CEB0[1] = { { 18, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CEC0[1] = { { 21, 9, 0, 1, 0, 0, 0, 0, { 68, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CED0[2] = {
    { 132, 12, 6, 2, 0, 0, 1, 0, { 0, 0, 0 }, 0, 0 },
    { 18, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 },
};
const GameAEB40Entry D_8009CEF0[2] = {
    { 23, 4, 0, 1, 0, 0, 0, 0, { 69, 0, 0 }, 0, 0 },
    { 22, 9, 0, 1, 0, 0, 0, 0, { 69, 0, 0 }, 0, 0 },
};
const GameAEB40Entry D_8009CF10[1] = { { 64, 9, 5, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CF20[1] = { { 24, 9, 0, 1, 0, 0, 0, 0, { 70, 476, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CF30[1] = { { 25, 9, 2, 1, 0, 0, 0, 0, { 13, 415, 14 }, 0, 0 } };
const GameAEB40Entry D_8009CF40[1] = { { 26, 4, 23, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CF50[1] = { { 27, 9, 23, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CF60[1] = { { 26, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 64, 1 } };
const GameAEB40Entry D_8009CF70[1] = { { 27, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009CF80[1] = { { 108, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CF90[1] = { { 35, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CFA0[1] = { { 107, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CFB0[1] = { { 65, 9, 16, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CFC0[1] = { { 32, 9, 24, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CFD0[1] = { { 32, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009CFE0[1] = { { 32, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009CFF0[1] = { { 76, 4, 18, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D000[1] = { { 137, 0, 5, 2, 0, 0, 9, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D010[1] = { { 28, 9, 3, 1, 0, 0, 0, 0, { 85, 87, 86 }, 0, 0 } };
const GameAEB40Entry D_8009D020[1] = { { 36, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D030[1] = { { 140, 0, 9, 2, 0, 0, 12, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D040[1] = { { 142, 10, 5, 2, 0, 0, 6, 1, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D050[1] = { { 141, 9, 5, 2, 0, 0, 7, 1, { 155, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D060[1] = { { 141, 9, 5, 2, 0, 0, 7, 1, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D070[1] = { { 143, 9, 5, 2, 0, 0, 13, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D080[1] = { { 144, 4, 5, 2, 0, 0, 14, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D090[1] = { { 145, 0, 5, 2, 0, 0, 15, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D0A0[1] = { { 50, 0, 10, 1, 0, 4, 0, 24, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D0B0[1] = { { 50, 0, 0, 1, 0, 4, 0, 8, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D0C0[1] = { { 50, 0, 0, 1, 0, 4, 0, 16, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D0D0[1] = { { 51, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D0E0[1] = { { 52, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D0F0[1] = { { 48, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D100[1] = { { 54, 51, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D110[1] = { { 151, 21, 12, 2, 0, 0, 20, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D120[1] = { { 49, 9, 4, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D130[1] = { { 146, 18, 5, 2, 0, 0, 16, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D140[1] = { { 147, 14, 5, 2, 0, 0, 16, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D150[1] = { { 148, 14, 5, 2, 0, 0, 16, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D160[1] = { { 149, 2, 0, 2, 0, 0, 17, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D170[1] = { { 139, 9, 0, 2, 0, 0, 11, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D180[1] = { { 31, 9, 0, 1, 0, 0, 0, 0, { 104, 145, 148 }, 0, 0 } };
const GameAEB40Entry D_8009D190[1] = { { 33, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D1A0[1] = { { 123, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D1B0[1] = { { 34, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D1C0[1] = { { 35, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D1D0[1] = { { 124, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D1E0[1] = { { 133, 12, 5, 2, 0, 0, 2, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D1F0[1] = { { 29, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D200[1] = { { 30, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D210[1] = { { 80, 9, 19, 1, 0, 0, 0, 2, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D220[1] = { { 45, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D230[1] = { { 46, 16, 0, 1, 0, 0, 0, 4, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D240[1] = { { 150, 18, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D250[1] = { { 47, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D260[1] = { { 65, 0, 28, 0, 2, 4, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D270[1] = { { 135, 9, 5, 2, 0, 0, 4, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D280[1] = { { 131, 19, 5, 2, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D290[1] = { { 136, 9, 5, 2, 0, 0, 5, 0, { 17, 38, 41 }, 0, 0 } };
const GameAEB40Entry D_8009D2A0[1] = { { 152, 9, 5, 2, 0, 0, 5, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D2B0[1] = { { 152, 9, 5, 2, 0, 0, 5, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D2C0[1] = { { 159, 0, 5, 2, 0, 0, 28, 1, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D2D0[1] = { { 159, 0, 5, 2, 0, 0, 28, 1, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D2E0[1] = { { 129, 0, 0, 1, 0, 0, 0, 1, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D2F0[1] = { { 153, 18, 15, 2, 0, 0, 22, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D300[1] = { { 154, 18, 5, 2, 0, 0, 24, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D310[1] = { { 155, 9, 5, 2, 0, 0, 25, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D320[1] = { { 156, 12, 5, 2, 0, 0, 25, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D330[1] = { { 155, 9, 5, 2, 0, 0, 25, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D340[1] = { { 157, 9, 5, 2, 0, 0, 26, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D350[1] = { { 157, 9, 5, 2, 0, 0, 26, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D360[1] = { { 81, 19, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D370[1] = { { 79, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D380[1] = { { 78, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D390[1] = { { 29, 9, 28, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D3A0[1] = { { 110, 9, 28, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D3B0[1] = { { 47, 9, 28, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D3C0[1] = { { 39, 2, 11, 1, 0, 0, 0, 12, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D3D0[1] = { { 53, 2, 11, 1, 0, 0, 0, 12, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D3E0[1] = { { 40, 12, 8, 1, 0, 0, 0, 2, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D3F0[1] = { { 120, 9, 0, 1, 0, 0, 0, 2, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D400[1] = { { 43, 12, 0, 1, 0, 0, 0, 1, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D410[1] = { { 44, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D420[1] = { { 41, 9, 11, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D430[1] = { { 42, 0, 11, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D440[1] = { { 101, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D450[2] = {
    { 38, 2, 7, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 },
    { 37, 7, 7, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 },
};
const GameAEB40Entry D_8009D470[1] = { { 18, 0, 2, 0, 0, 52, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D480[1] = { { 137, 9, 38, 0, 0, 4, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D490[1] = { { 186, 9, 38, 0, 0, 4, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D4A0[1] = { { 55, 9, 17, 1, 0, 0, 0, 5, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D4B0[1] = { { 56, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D4C0[1] = { { 57, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D4D0[1] = { { 122, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D4E0[1] = { { 58, 9, 0, 1, 0, 0, 0, 2, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D4F0[1] = { { 58, 9, 0, 1, 0, 0, 0, 2, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D500[1] = { { 64, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D510[1] = { { 60, 3, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D520[1] = { { 61, 1, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D530[1] = { { 63, 2, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D540[1] = { { 62, 2, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D550[1] = { { 59, 40, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D560[1] = { { 59, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D570[1] = { { 66, 12, 22, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D580[1] = { { 67, 9, 22, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D590[1] = { { 67, 9, 22, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D5A0[1] = { { 70, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D5B0[1] = { { 71, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D5C0[1] = { { 68, 2, 0, 1, 0, 0, 0, 2, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D5D0[1] = { { 69, 2, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D5E0[1] = { { 72, 17, 21, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D5F0[1] = { { 73, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D600[1] = { { 74, 19, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D610[1] = { { 82, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D620[1] = { { 83, 0, 0, 1, 0, 0, 0, 8, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D630[1] = { { 84, 14, 0, 1, 0, 0, 0, 8, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D640[1] = { { 85, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D650[1] = { { 86, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D660[1] = { { 90, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D670[1] = { { 91, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D680[1] = { { 92, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D690[1] = { { 93, 23, 20, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D6A0[1] = { { 95, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D6B0[1] = { { 127, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D6C0[1] = { { 94, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D6D0[1] = { { 93, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D6E0[1] = { { 87, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D6F0[1] = { { 88, 1, 0, 1, 0, 0, 0, 4, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D700[1] = { { 89, 0, 0, 1, 0, 0, 0, 4, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D710[1] = { { 75, 4, 18, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D720[1] = { { 77, 9, 16, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D730[1] = { { 96, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D740[1] = { { 97, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D750[1] = { { 99, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D760[1] = { { 98, 44, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D770[1] = { { 100, 23, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D780[1] = { { 102, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D790[1] = { { 103, 9, 16, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D7A0[1] = { { 105, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D7B0[1] = { { 106, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D7C0[1] = { { 106, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D7D0[1] = { { 109, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D7E0[1] = { { 110, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D7F0[1] = { { 111, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 64, 1 } };
const GameAEB40Entry D_8009D800[1] = { { 111, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D810[1] = { { 112, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 65, 1 } };
const GameAEB40Entry D_8009D820[1] = { { 112, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D830[1] = { { 113, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D840[1] = { { 117, 0, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D850[1] = { { 119, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D860[1] = { { 118, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D870[1] = { { 114, 4, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D880[1] = { { 115, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D890[1] = { { 116, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D8A0[1] = { { 158, 9, 5, 2, 0, 0, 27, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D8B0[1] = { { 104, 9, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D8C0[1] = { { 121, 12, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D8D0[1] = { { 125, 15, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D8E0[1] = { { 126, 11, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D8F0[1] = { { 128, 2, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };
const GameAEB40Entry D_8009D900[1] = { { 130, 14, 0, 1, 0, 0, 0, 0, { 0, 0, 0 }, 0, 0 } };

/* Five list numbers of gAttachmentSets (1-based) that actor_get_expression_action_table returns. */
const u8 D_8009D910[5] = { 5, 6, 7, 10, 11 };
