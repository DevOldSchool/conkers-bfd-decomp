#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A19E0-0x800A19EC (12 bytes).
 * Original file unknown. The point starts on a 16-byte address and is
 * padded to the next, where drifting_models's tables start.
 * Read by: gunfire_and_explosion_effects (gGunAimOffsets names it beside gShotgunMuzzleOffset, a Vec3f of
 * shotgun, and gun_get_muzzle_and_aim takes either as the same argument).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

const Vec3f gGunAimOffset1 = { 6.0f, 0.0f, 59.0f };
