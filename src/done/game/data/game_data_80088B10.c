#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80088B10 (1 byte, placed with the zero bytes up to
 * 0x80088B20).
 * Original file unknown. The byte stands alone in a 16-byte block between the placed .data of game_11D830
 * and of game_121A20. No code names its address: the second entry of game_200930's pointer table
 * D_8008FC94 points at it, and the second entry of the table beside it at the 16 bytes at 0x800A19E0 in
 * .rodata, which are either the first table of game_121A20's .rodata or the whole .rodata of game_1218A0.
 * The first entries of the two tables are game_12CCF0's own byte and block, so this byte is most likely
 * the .data of the unit that defines 0x800A19E0.
 * Candidates: game_1218A0 or game_121A20; neither refers to the byte.
 * Read by: game_200930 (func_151D57F8, through D_8008FC94[1]).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* func_151D57F8 passes it to func_151D5A18; its width is that of the pointer that names it. */
u8 D_80088B10 = 9;
