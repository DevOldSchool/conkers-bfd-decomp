#include "types.h"

/*
 * Data-only source file: US GAME .rodata 0x800A6DF0-0x800A6DFF (15 bytes, placed
 * with the zero byte up to 0x800A6E00).
 * Original file unknown. Not read.
 * Candidates: particle_emitters_and_sprites, which has another table of RGB colours directly behind it,
 * and text_boxes.
 * No US code or data word refers to the colours, and no reader was found in the EU,
 * debug or ECTS builds.
 * particle_emitters_and_sprites reads the entry before a given one of gParticleSpriteColorThresholds; for entry 0 that would
 * be the zero byte at 0x800A6DFF, which is not one of these.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

/* Red, yellow, green, blue and magenta. */
const u8 gColorRgbSwatches[5][3] = {
    { 255, 0, 0 },
    { 255, 255, 0 },
    { 0, 255, 0 },
    { 0, 0, 255 },
    { 255, 0, 255 },
};
