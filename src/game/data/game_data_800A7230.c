#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A7230-0x800A7240 (16 bytes).
 * Original file unknown. The table is one 16-byte block between the zero word that ends game_1A7490's
 * object and the literals of game_1A89B0. It fits game_1A8060, the only unit linked between those two and
 * the main reader; it is not defined there because a second unit, game_AEB40, reads it too, and the rule
 * for a table in its only reader asks for one reader. game_AEB40 links far earlier and cannot own it.
 * Candidates: game_1A8060; game_1A89B0, as no zero bytes follow the table; an object of its own.
 * Read by: game_1A8060 (model_tick_morph_cache, actor_blend_morph_vertices), game_AEB40 (actor_spawn).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The morph vertex sets of two model kinds: the set number, the number of slots and three vertex counts.
 * Every reader loops over two rows. */
const ModelMorphConfig gModelMorphConfigs[2] = { { 0, 16, { 337, 12, 12 } }, { 58, 7, { 109, 25, 24 } } };
