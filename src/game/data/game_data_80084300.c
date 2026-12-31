#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80084300-0x80084350 (80 bytes).
 * Original file unknown. The five vertices start and end on a 16-byte
 * address, after the pointer list of game_data_80097B70.c and before the
 * .data of slingshot_bands; whether they are one object with that list is not
 * shown.
 * Read by: slingshot_band_init (it puts their address in gSlingshotBandVertexSets[0]).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

Vtx gSlingshotBandVertices[5] = {
    { { { -7, -17, -7 }, 0, { 0x2000, 0x2100 }, { 255, 255, 255, 255 } } },
    { { { -14, -19, 57 }, 0, { 0x2400, 0x2000 }, { 255, 255, 255, 255 } } },
    { { { -21, -21, 60 }, 0, { 0x2400, 0x2200 }, { 255, 255, 255, 255 } } },
    { { { 26, -7, 60 }, 0, { 0x2400, 0x2000 }, { 255, 255, 255, 255 } } },
    { { { 14, -5, 57 }, 0, { 0x2400, 0x2200 }, { 255, 255, 255, 255 } } },
};
