#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80088980-0x80088989 (9 bytes, placed with the zero bytes up
 * to 0x80088990).
 * Original file unknown. The three variables fill one 16-byte block between the placed .data of game_10C170
 * and of game_10ED10, and are interleaved by reader: a flag of game_10D7B0, three bytes of game_10CD70, a
 * byte of game_10D7B0. Two objects in link order would not interleave, so the bytes show the units from
 * game_10CD70 to game_10D7B0 as one original object.
 * Candidates: that one object (game_10CD70, game_10D080, game_10D280 and game_10D7B0 as mapped; no code
 * padding separates them). The unit boundaries are not changed here.
 * Read by: game_10D7B0 (gPatchMeshStarted, gCutsceneFlashJoint), game_10CD70 (gHarbourTextureZones), game_3BA70 and game_3D9A0 (they
 * clear gPatchMeshStarted).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* A flag that patch_mesh_enable_once sets once and the scene set-up code clears. */
u8 gPatchMeshStarted = 0;
/* Three indices that harbour_texture_zone_disabled copies whole to a local. */
ThreeByteIndices gHarbourTextureZones = { { 59, 60, 61 } };
/* An index of cutscene_flash_joint_2. */
u8 gCutsceneFlashJoint = 2;
