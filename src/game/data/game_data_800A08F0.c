#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A08F0-0x800A0990 (160 bytes).
 * Original file unknown. The four tables all serve the six-beam light effect that game_FF0E0 runs, but
 * three units read them. They start on a 16-byte address after the twelve zero bytes that end the object of
 * game_FEFF0's literal, and end on the 16-byte address where the placed .rodata of game_FFBA0 starts, with
 * no zero bytes between.
 * Candidates: game_FF0E0, which links first after game_FEFF0, has no literals and reads the first table;
 * an object that holds game_FF0E0 with game_FF5C0 or game_FF900, which link after it without .rodata;
 * game_FFBA0, whose own table and literals follow; or an object of its own. game_40490 and game_CA630
 * link far earlier and cannot own any of it.
 * Read by: game_FF0E0 (D_800A08F0), game_40490 (D_800A0938), game_CA630 (D_800A0960).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The six beam ends in the effect's own space, one along each axis direction; rotating_lights_update loops over six. */
const f32 D_800A08F0[6][3] = {
    { 0.0f, 10.0f, 0.0f },
    { 0.0f, -10.0f, 0.0f },
    { 10.0f, 0.0f, 0.0f },
    { -10.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 10.0f },
    { 0.0f, 0.0f, -10.0f },
};
/* The colours of the six lights, which zone_create_rotating_lights of game_40490 gives the lights it creates for the effect. */
const u8 D_800A0938[6][3] = { { 255, 0, 0 }, { 255, 0, 0 }, { 0, 255, 0 }, { 0, 255, 0 }, { 0, 0, 255 }, { 0, 0, 255 } };
/* Not read: no code or pointer reaches these 18 bytes. They have the form of the table before them, a second
 * set of six colours. */
const u8 D_800A094C[6][3] = {
    { 255, 0, 0 },
    { 255, 0, 0 },
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 255, 255, 0 },
    { 255, 255, 0 },
};
/* Three placements; event_command_effect of game_CA630 sends the row a level script names, 0 to 2, to the effect. */
const GameFF0E0Placement D_800A0960[3] = {
    { { 0.91200006f, 2.4320002f, -1.064f }, 0.00129f },
    { { 1.2160001f, 5.6250005f, -0.76000005f }, 0.012363f },
    { { 3.3450003f, 9.882001f, -2.4320002f }, 0.03f },
};
