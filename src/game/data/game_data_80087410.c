#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80087410-0x80087428 (24 bytes, placed with the eight zero
 * bytes up to 0x80087430).
 * Original file unknown. The bytes stand between the two display lists of game_C2350's placed .data, which
 * end on this 16-byte address, and game_C9EC0's descriptor table at 0x80087430. No function static or local
 * initializer ties them to a unit.
 * Candidates: game_C2350, if its object goes on after the display lists; game_C3E20, game_C4DC0,
 * game_C8950 or game_C98F0, which link after it and refer to none of this; game_C9EC0, if its object
 * starts before its table. game_CCD00, the one reader, links after game_C9EC0 and cannot own the bytes.
 * Read by: game_CCD00 (task_command; the second byte only).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* task_command tests and clears gTaskCompletionGuard[1]; the other three bytes are not read. */
u8 gTaskCompletionGuard[4] = { 0, 0, 0, 0 };
/* Not read: no code or data word refers to the string. It is defined because the linked section is padded to
 * 0x80087420 and the link check refuses non-zero ROM bytes under padding; whether unread bytes may be defined
 * is an open question for the maintainer. A following definition of the same object would stand at
 * 0x80087428; the eight bytes there are zero and are left to the padding. */
char gTaskNameUnsetText[20] = "<NO TASK NAME SET!>";
