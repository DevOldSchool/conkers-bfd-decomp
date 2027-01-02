#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A7230-0x800A7240 (16 bytes).
 * Original file unknown. The table is one 16-byte block between the zero word that ends tumbling_strips's
 * object and the literals of ground_sprite_rendering. It fits model_morph_vertices, the only unit linked between those two and
 * the main reader; it is not defined there because a second unit, actor_spawning_and_shots, reads it too, and the rule
 * for a table in its only reader asks for one reader. actor_spawning_and_shots links far earlier and cannot own it.
 * Candidates: model_morph_vertices; ground_sprite_rendering, as no zero bytes follow the table; an object of its own.
 * Read by: model_morph_vertices (model_tick_morph_cache, actor_blend_morph_vertices), actor_spawning_and_shots (actor_spawn).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The morph vertex sets of two model kinds: the set number, the number of slots and three vertex counts.
 * Every reader loops over two rows. */
const ModelMorphConfig gModelMorphConfigs[2] = { { 0, 16, { 337, 12, 12 } }, { 58, 7, { 109, 25, 24 } } };
