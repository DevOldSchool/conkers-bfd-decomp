#include "types.h"

/*
 * Data-only source file: US GAME .data 0x80088C70-0x80088C90 (32 bytes).
 * Original file unknown. Not read.
 * Candidates: the twelve units from game_1368C0 to game_13AE20.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * The type is only a reading of the bytes: two equal records that start with two colours.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

u8 D_80088C70[2][16] = {
    { 0xE7, 0xFF, 0xFF, 0x00, 0x86, 0x6B, 0x1C, 0x00, 0x7D, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00 },
    { 0xE7, 0xFF, 0xFF, 0x00, 0x86, 0x6B, 0x1C, 0x00, 0x7D, 0x00, 0x00, 0x00, 0x32, 0x00, 0x00, 0x00 },
};
