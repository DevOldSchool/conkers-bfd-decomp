#include "types.h"

/*
 * Data-only source file: US GAME .rodata 0x800A00E0-0x800A0100 (32 bytes).
 * Original file unknown. Not read.
 * Candidates: camera_update_bronto_cavern and bronto_cavern_and_impact_debris.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * The four triples lie along the cardinal axes at one height. The last field is always 200.
 * A radius is one possible reading. No particular level or use is known.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

const s16 gGeometryCardinalPoints[4][4] = {
    { 0, 1035, 505, 200 },
    { 0, 1035, -400, 200 },
    { 479, 1035, 0, 200 },
    { -479, 1035, 0, 200 },
};
