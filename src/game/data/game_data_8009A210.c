#include "types.h"

/*
 * Data-only source file: US GAME .rodata 0x8009A210-0x8009A220 (16 bytes).
 * Original file unknown. Not read.
 * The trigonometry tables of game_data_8009A220.c follow directly; the bytes do not show
 * whether they were in the same file.
 * Candidates: that file or an object of its own.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * Each pair describes an octant on either side of a diagonal. The high two bits
 * give the starting quarter turn. Bit zero selects subtraction of the acute angle.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

const s16 gMathOctantAngleCodes[4][2] = {
    { 0, 16385 },
    { -32767, 16384 },
    { 1, -16384 },
    { -32768, -16383 },
};
