#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80088980-0x80088989 (9 bytes, placed with the zero bytes up
 * to 0x80088990).
 * Original file unknown. The three variables fill one 16-byte block between the placed .data of explosion_aftermath
 * and of camera_update_outside_molehole, and are interleaved by reader: a flag of patch_drips_fade_and_flash, three bytes of level_update_harbour, a
 * byte of patch_drips_fade_and_flash. Two objects in link order would not interleave, so the bytes show the units from
 * level_update_harbour to patch_drips_fade_and_flash as one original object.
 * Candidates: that one object (level_update_harbour, harbour_draw_and_yaw, timed_tile_and_electrified_actor and patch_drips_fade_and_flash as mapped; no code
 * padding separates them). The unit boundaries are not changed here.
 * Read by: patch_drips_fade_and_flash (gPatchMeshStarted, gCutsceneFlashJoint), level_update_harbour (gHarbourTextureZones), level_effect_defaults and level_init_harbour_and_boiler_room (they
 * clear gPatchMeshStarted).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* A flag that patch_mesh_enable_once sets once and the scene set-up code clears. */
u8 gPatchMeshStarted = 0;
/* Three indices that harbour_texture_zone_disabled copies whole to a local. */
ThreeByteIndices gHarbourTextureZones = { { 59, 60, 61 } };
/* An index of cutscene_flash_joint_2. */
u8 gCutsceneFlashJoint = 2;
