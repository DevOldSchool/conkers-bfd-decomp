#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A1C00-0x800A1C60 (96 bytes).
 * Original file unknown. The tables start on a 16-byte address after the eight zero bytes that end
 * slow_bullet's object and stand directly before the literals of impact_sparks_and_damage_stages (0x800A1C60-0x800A1CBC), which
 * reads none of them. An object writes its tables before its literals, so they fit the head of the object
 * that holds impact_sparks_and_damage_stages's literals; damage_release_and_cutscene_gun, which reads three of them, links directly after that unit
 * and has no literals, so that object would hold both units. The literals start on a 16-byte address,
 * however, so the bytes also allow an object of tables only that ends at 0x800A1C60.
 * Candidates: one original object mapped as impact_sparks_and_damage_stages and damage_release_and_cutscene_gun (possibly with camera_update_end_arena and
 * sky_points, which link after them without .rodata); or an object of its own. level_init_war links far
 * earlier and cannot own the table it reads.
 * Read by: level_init_war (gDamageStageObjectIds), damage_release_and_cutscene_gun (the rest).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Object ids: zone_create_damage_stages of level_init_war takes one column, named by a byte of a level object, in a loop over
 * the eight rows. The reader does not bound the column; eight are what fits before the next table. */
const u8 gDamageStageObjectIds[8][8] = {
    { 253, 251, 249, 247, 245, 243, 241, 239 },
    { 252, 250, 248, 246, 244, 242, 240, 238 },
    { 230, 229, 228, 227, 226, 225, 224, 223 },
    { 222, 221, 220, 219, 218, 217, 216, 215 },
    { 214, 213, 212, 211, 210, 209, 208, 207 },
    { 206, 205, 204, 203, 202, 201, 200, 199 },
    { 198, 197, 196, 195, 194, 193, 192, 191 },
    { 190, 189, 188, 187, 186, 185, 184, 183 },
};
/* The two selectors that damage_stages_finish_pair sends for a number from a level message; four rows are what fits. */
const DamageStageSelectorPair gDamageStageSelectorPairs[4] = { { 0, 4 }, { 1, 5 }, { 2, 6 }, { 3, 7 } };
/* The two ends of a beam in a joint's space (cutscene_create_joint_23_flash). */
const Vec3f gSceneFlashMuzzleOffset = { -124.0f, -8.0f, 28.0f };
const Vec3f gSceneFlashEndOffset = { -170.0f, -8.0f, 28.0f };
