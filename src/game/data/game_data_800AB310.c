#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800AB310-0x800AB31D (13 bytes, placed
 * with the three zero bytes up to 0x800AB320).
 * Original file unknown. The table follows the one list of rumble_effects, whose
 * object ends at 0x800AB310, and stands before the first table that
 * liquid_effects reads (0x800AB320, a 16-byte address).
 * Candidates: liquid_effects, which does not read it, or an object of its own;
 * no other unit links between the two.
 * Read by: body_drips (body_drip_update), bite_blood_and_splatter (bite_blood_update).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Particle kind by material number. The count of 13 rests on the space (three zero bytes follow) and on the
 * 13-entry callback tables of liquid_effects with the same index; neither reader bounds it. */
const u8 gLiquidDripBeamTextures[13] = { 176, 164, 172, 169, 168, 170, 174, 175, 164, 177, 178, 171, 173 };
