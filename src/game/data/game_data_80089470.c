#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80089470-0x800894B4 (68 bytes, placed with the twelve zero
 * bytes up to 0x800894C0).
 * Original file unknown. The identity matrix and the counter stand between the tables of
 * game_data_80089320.c, which end at 0x8008946C, and the placed .data of camera_swim_and_follow at 0x800894C0. Both
 * start on 16-byte addresses, so each could start an object, and none of the units linked between
 * placed_object_spin_and_drop and camera_swim_and_follow reads either.
 * Candidates: the original object mapped as placed_object_spin_and_drop to placed_object_follow_and_sink, whose scroll records end four bytes
 * before the matrix (the alignment of a matrix after them); or one of placed_object_door_groups, framebuffer_and_draw_hooks, camera_aim,
 * camera_overview, game_14F0B0, camera_behind_actor, camera_follow_and_face and game_14F620, which link after it. The two may be
 * objects of different files.
 * Read by: 15 units for the matrix (spark_light_model copies it; game_main_loop, slingshot_bands, spark_alpha_and_model_identity, sky_gradient,
 * level_draw, ground_shadows, sky_render, placed_object_update_and_draw, model_animation_effects, triple_strips, effect_dispatch_and_lifetime, level_scenery_callbacks,
 * motion_trails and menu_and_hud_draw use its address, most of them in display lists), camera/camera (it counts
 * gCameraFrameCount up), camera_setup (it clears gCameraFrameCount).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The identity matrix: integer parts, then fractions. */
Mtx gMatrixIdentity = { {
    { 0x00010000, 0x00000000, 0x00000001, 0x00000000 },
    { 0x00000000, 0x00010000, 0x00000000, 0x00000001 },
    { 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
    { 0x00000000, 0x00000000, 0x00000000, 0x00000000 },
} };
/* A frame counter: camera/camera adds one to it, and camera_setup clears it. */
s32 gCameraFrameCount = 0;
