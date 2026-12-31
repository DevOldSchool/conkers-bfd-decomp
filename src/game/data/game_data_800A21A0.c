#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A21A0-0x800A224F (175 bytes,
 * placed with its one alignment byte).
 * Original file unknown. The tables follow the literals of shotgun (which
 * end at 0x800A219C) and stand directly before the first literal of
 * actor_beam_create (0x800A2250); their only reader, actor_beam_presets, has its own
 * literals after those of actor_beam_create and actor_beam_vertices_and_release.
 * Candidates: actor_view_timer, camera_update_heist and multiplayer_heist, linked between
 * shotgun and actor_beam_create without .rodata of their own, and actor_beam_create,
 * whose beam_effect_create_for_actor receives the rows; none of them refers to the tables.
 * An object of its own at that place is as possible.
 * Read by: actor_beam_presets (beam_effect_create_preset).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Start and end point and a joint for each of seven kinds; beam_effect_create_preset passes row arg2 to
 * beam_effect_create_for_actor. */
const Vec3f gBeamPresetStarts[7] = {
    { 0.0f, 36.0f, 76.0f },
    { -6.0f, -25.0f, 119.0f },
    { 0.0f, 66.0f, 74.0f },
    { -6.0f, -25.0f, 119.0f },
    { 0.0f, -79.0f, 49.0f },
    { 7.0f, -54.0f, 57.0f },
    { 9.0f, -51.0f, 65.0f },
};
const Vec3f gBeamPresetEnds[7] = {
    { 0.0f, 36.0f, 130.0f },
    { -6.0f, -25.0f, 208.0f },
    { 0.0f, 66.0f, 274.0f },
    { -6.0f, -25.0f, 208.0f },
    { 0.0f, -114.0f, 49.0f },
    { 7.0f, -113.0f, 57.0f },
    { 9.0f, -64.0f, 72.0f },
};
const u8 gBeamPresetJoints[7] = { 12, 0, 12, 9, 9, 9, 9 };
