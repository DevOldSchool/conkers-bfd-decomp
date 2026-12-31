#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80088B10 (1 byte, placed with the zero bytes up to
 * 0x80088B20).
 * Original file unknown. The byte stands alone in a 16-byte block between the placed .data of lightning_beam_and_actor_glow
 * and of drifting_models. No code names its address: the second entry of gunfire_and_explosion_effects's pointer table
 * gGunAimJoints points at it, and the second entry of the table beside it at the 16 bytes at 0x800A19E0 in
 * .rodata, which are either the first table of drifting_models's .rodata or the whole .rodata of camera_update_horror_intro.
 * The first entries of the two tables are shotgun's own byte and block, so this byte is most likely
 * the .data of the unit that defines 0x800A19E0.
 * Candidates: camera_update_horror_intro or drifting_models; neither refers to the byte.
 * Read by: gunfire_and_explosion_effects (gun_trace_muzzle_aim, through gGunAimJoints[1]).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* gun_trace_muzzle_aim passes it to gun_get_muzzle_and_aim; its width is that of the pointer that names it. */
u8 gGunAimJoint1 = 9;
