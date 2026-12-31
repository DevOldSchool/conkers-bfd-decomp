#include "types.h"

/*
 * Data-only source file: US GAME .rodata 0x800A6470-0x800A6498 (40 bytes).
 * Original file unknown. Not read.
 * Another copy of the default corner colours gBeamDefaultColors of quad_and_beam_effects.
 * Candidates: flat_quad_update and flat_quad_and_actor_velocity, which link here without .rodata.
 * No US code or data word refers to these bytes, and no reader was found in the EU,
 * debug or ECTS builds.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */

const s16 gBeamUnusedColorCopy[4][5] = {
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
};
