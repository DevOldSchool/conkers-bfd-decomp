#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x800886F0-0x800886FB (11 bytes, placed with the zero bytes up
 * to 0x80088700).
 * Original file unknown. The three colours start on a 16-byte address after the placed .data of windmill_camera_and_death_drips,
 * whose 16-byte block ends there, and five zero bytes after them reach the placed .data of
 * effects/pipeexplode. Their only reader, effects/light, links far later.
 * Candidates: one of the units linked from trail_ring_burst to haybot_ground_effects, none of which refers to them;
 * windmill_camera_and_death_drips, if the eight zero bytes before them are a variable that nothing reads; an object of its own.
 * Read by: effects/light (level_set_flare_lighting).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* level_set_flare_lighting copies these into the ambient and scene colours.
 * They may be one table of three rows of four bytes. */
u8 gFlareOnAmbientColor[3] = { 255, 255, 255 };
u8 gFlareOnSceneColor[3] = { 255, 255, 255 };
u8 gFlareOffAmbientColor[3] = { 48, 56, 95 };
