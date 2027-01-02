#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A08F0-0x800A0990 (160 bytes).
 * Original file unknown. Three units read tables for the six rotating lights. The unused colour pairs
 * have no known reader. The tables start on a 16-byte address after the twelve zero bytes that end the object of
 * red_flicker_and_rock_solid_camera's literal, and end on the 16-byte address where the placed .rodata of beam_fan starts, with
 * no zero bytes between.
 * Candidates: rotating_lights, which links first after red_flicker_and_rock_solid_camera, has no literals and reads the first table;
 * an object that holds rotating_lights with strobe_light_effect or ambient_color_cycle, which link after it without .rodata;
 * beam_fan, whose own table and literals follow; or an object of its own. zone_effect_setup and event_effect
 * link far earlier and cannot own any of it.
 * rotating_lights reads gRotatingLightDirections. zone_effect_setup reads gRotatingLightColors.
 * event_effect reads gRotatingLightPresets.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The six beam ends in the effect's own space, one along each axis direction; rotating_lights_update loops over six. */
const f32 gRotatingLightDirections[6][3] = {
    { 0.0f, 10.0f, 0.0f },
    { 0.0f, -10.0f, 0.0f },
    { 10.0f, 0.0f, 0.0f },
    { -10.0f, 0.0f, 0.0f },
    { 0.0f, 0.0f, 10.0f },
    { 0.0f, 0.0f, -10.0f },
};
/* The colours of the six lights, which zone_create_rotating_lights of zone_effect_setup gives the lights it creates for the effect. */
const u8 gRotatingLightColors[6][3] = {
    { 255, 0, 0 }, { 255, 0, 0 },
    { 0, 255, 0 }, { 0, 255, 0 },
    { 0, 0, 255 }, { 0, 0, 255 }
};
/* Not read: no code or pointer reaches these 18 bytes. They have the form of the table before them, a second
 * set of six colours. */
const u8 gLightUnusedColorPairs[6][3] = {
    { 255, 0, 0 },
    { 255, 0, 0 },
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 255, 255, 0 },
    { 255, 255, 0 },
};
/* event_command_effect sends a motion preset selected by index 0 to 2. */
const RotatingLightPreset gRotatingLightPresets[3] = {
    { { 0.91200006f, 2.4320002f, -1.064f }, 0.00129f },
    { { 1.2160001f, 5.6250005f, -0.76000005f }, 0.012363f },
    { { 3.3450003f, 9.882001f, -2.4320002f }, 0.03f },
};
