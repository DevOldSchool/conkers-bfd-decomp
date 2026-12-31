#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A1D30-0x800A1D60 (48 bytes).
 * Original file unknown. The points stand between the tables that twin_jets_zone_lights_and_million_display
 * reads (up to 0x800A1D30) and that unit's first literal (0x800A1D60). They
 * start and end on a 16-byte address, and units without literals link before
 * twin_jets_zone_lights_and_million_display, so neither test for the owner applies.
 * Candidates: damage_release_and_cutscene_gun, camera_update_end_arena, sky_points and twin_jets_zone_lights_and_million_display, none of
 * which reads them, or an object of its own. Their reader links later.
 * Read by: screen_fade_and_joint_fire (cutscene_fire_joint_14).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Joint-space points of an effect; cutscene_fire_joint_14 copies each into a local. It transforms the first, third and
 * fourth, and passes the second on as it is. */
const Vec3f gSceneJoint14MuzzleOffset = { -108.0f, -9.0f, 85.0f };
const Vec3f gSceneJoint14FlashEndOffset = { -150.0f, -9.0f, 111.0f };
const Vec3f gSceneJoint14CasingOffset = { -32.0f, 4.0f, 40.0f };
const Vec3f gSceneJoint14CasingEndOffset = { -21.0f, 15.0f, 40.0f };
