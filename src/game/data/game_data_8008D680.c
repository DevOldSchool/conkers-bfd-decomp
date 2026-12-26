#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Data-only source file: US GAME .data 0x8008D680-0x8008D68C (12 bytes, placed with the zero word up
 * to 0x8008D690).
 * Original file unknown. The two tables fill one 16-byte block between the placed .data of game_1BC650,
 * which ends at 0x8008D680 with a callback table of the same form (D_8008D67C), and the point records of
 * game_data_8008D690.c. game_1BC650's end was put there as the nearest 16-byte address, not by content.
 * Candidates: the object that holds game_1BC650's .data (one original object with game_1BA670 and
 * game_1BB950, see game_data_800A7460.c), of which this block would be the tail; or an object that holds
 * game_1BDA00, of which it would be the whole .data. No code padding separates the units from game_1BA670
 * to game_1BDB90, so the code does not decide. The unit boundaries are not changed here.
 * Read by: game_1BC650 (D_8008D680), game_1BDA00 (D_8008D684).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

void func_151906C4(CharacterFireEffect *);
void func_151906E0(CharacterFireEffect *, EffectEvent *, u8);

/* The end callback of the "fire on a character" effect: func_1518F858 of game_1BC650 calls D_8008D680[index] for the
 * effect's byte 0x89 unless that is -1. Every caller of func_1518F5D0 gives 0 or -1, so one entry. The call leaves the
 * effect in its argument register for the callee, func_151906C4 of game_1BDA00, which takes it. */
void (*D_8008D680[1])(void) = { (void (*)(void))func_151906C4 };
/* The event callback: func_15190550 of game_1BDA00 calls D_8008D684[index] for the effect's byte 0x8A if the entry is
 * not null. Every caller gives 0 or 1, so two entries; the zero word after them may be a third. The type is the
 * reader's call (include/game_effects.h); the one callee, func_151906E0 of game_1BDB90, declares the
 * event as EffectEvent *, so it is cast. */
Game1BDA00Callback D_8008D684[2] = { NULL, (Game1BDA00Callback)func_151906E0 };
