#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x800886F0-0x800886FB (11 bytes, placed with the zero bytes up
 * to 0x80088700).
 * Original file unknown. The three colours start on a 16-byte address after the placed .data of game_DBA60,
 * whose 16-byte block ends there, and five zero bytes after them reach the placed .data of
 * effects/pipeexplode. Their only reader, effects/light, links far later.
 * Candidates: one of the units linked from game_DC360 to game_DF930, none of which refers to them;
 * game_DBA60, if the eight zero bytes before them are a variable that nothing reads; an object of its own.
 * Read by: effects/light (func_151645C4).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Three colours that func_151645C4 copies for four scenes: into gAmbientLightColor, into the scene's colour, and
 * into gAmbientLightColor again. They may be one table of three rows of four bytes. */
u8 D_800886F0[3] = { 255, 255, 255 };
u8 D_800886F4[3] = { 255, 255, 255 };
u8 D_800886F8[3] = { 48, 56, 95 };
