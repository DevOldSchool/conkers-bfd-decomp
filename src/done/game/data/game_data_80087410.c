#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80087410-0x80087414 (4 bytes).
 * Original file unknown. The bytes stand between the two display lists of game_C2350's placed .data, which
 * end on this 16-byte address, and game_C9EC0's descriptor table at 0x80087430. No function static or local
 * initializer ties them to a unit.
 * Candidates: game_C2350, if its object goes on after the display lists; game_C3E20, game_C4DC0,
 * game_C8950 or game_C98F0, which link after it and refer to none of this; game_C9EC0, if its object
 * starts before its table. game_CCD00, the one reader, links after game_C9EC0 and cannot own the bytes.
 * Read by: game_CCD00 (func_1509F850; the second byte only).
 * Not defined: the 28 bytes after D_80087410, 0x80087414-0x80087430, which hold the 20-byte string
 * "<NO TASK NAME SET!>" and eight zero bytes. No code or data word refers to them; they are left unowned.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* func_1509F850 tests and clears D_80087410[1]; the other three bytes are not read. */
u8 D_80087410[4] = { 0, 0, 0, 0 };
