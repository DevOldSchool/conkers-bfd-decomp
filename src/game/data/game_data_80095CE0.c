#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x80095CE0-0x80095F92 (690 bytes, placed with the zero bytes
 * up to 0x80095FA0).
 * Original file unknown. The table stands on a 16-byte address after the thirteen zero bytes that follow the
 * ground sprite tables of game_data_80095BE0.c, and fourteen zero bytes follow it up to 0x80095FA0. Zero
 * bytes that reach a 16-byte address are what an object's end looks like, so the table may be an object of
 * its own or, if those bytes are constants that nothing reads, part of the object before it or after it.
 * Candidates: the second original object inside zone_lights_and_ground_sprites that game_data_80095BE0.c describes (this
 * table is read by the same functions), or an object of its own. The unit boundary is not changed here.
 * Read by: zone_lights_and_ground_sprites (ground_sprites_find_textures, ground_sprite_type_init, ground_sprite_add), ground_sprite_rendering.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The ground sprite textures, indexed by the resource id of a level's list at gGroundSpriteChoices. No reader bounds the
 * index; 69 rows are what stands before the zero bytes, and a 70th row of zeros in their place is possible. */
const GroundSpriteTexture gGroundSpriteTextureInfo[69] = {
    { 57, 6, 3520, 30, 70, 32, 0 },
    { 9, 5, 2560, 24, 48, 32, 0 },
    { 3, 5, 2560, 18, 36, 32, 0 },
    { 3, 5, 2560, 18, 36, 32, 0 },
    { 83, 6, 3520, 35, 70, 32, 0 },
    { 67, 5, 3520, 20, 40, 32, 0 },
    { 65, 5, 3520, 40, 80, 32, 0 },
    { 32, 14, 1280, 64, 128, 16, 5 },
    { 32, 13, 880, 32, 192, 16, 0 },
    { 1, 5, 3520, 32, 64, 32, 0 },
    { 1, 5, 3520, 32, 64, 32, 0 },
    { 1, 5, 3520, 32, 64, 32, 0 },
    { 1, 5, 3520, 32, 64, 32, 0 },
    { 1, 5, 3520, 32, 64, 32, 0 },
    { 1, 5, 3520, 32, 64, 32, 0 },
    { 1, 5, 3520, 40, 80, 32, 0 },
    { 1, 5, 3520, 40, 80, 32, 0 },
    { 65, 6, 3520, 32, 64, 32, 0 },
    { 160, 8, 3520, 32, 64, 32, 0 },
    { 160, 8, 2560, 32, 128, 16, 0 },
    { 32, 6, 2560, 16, 32, 32, 0 },
    { 36, 1, 3520, 32, -64, 32, 0 },
    { 36, 1, 3520, 32, -64, 32, 0 },
    { 36, 1, 3520, 32, -64, 32, 0 },
    { 36, 1, 3520, 32, -64, 32, 0 },
    { 36, 1, 3520, 32, -64, 32, 0 },
    { 0, 1, 3520, 19, 46, 32, 0 },
    { 0, 1, 2560, 25, 40, 32, 0 },
    { 32, 1, 3520, 20, -40, 32, 0 },
    { 9, 5, 3520, 32, 80, 32, 0 },
    { 32, 1, 3520, 20, -40, 32, 0 },
    { 73, 5, 3520, 23, 100, 32, 0 },
    { 9, 5, 3520, 25, 50, 32, 0 },
    { 1, 5, 3520, 24, 60, 32, 0 },
    { 1, 5, 3520, 32, 80, 32, 0 },
    { 1, 5, 3520, 24, 60, 32, 0 },
    { 1, 5, 3520, 24, 60, 32, 0 },
    { 1, 5, 3520, 32, 80, 32, 0 },
    { 1, 5, 3520, 32, 80, 32, 0 },
    { 33, 10, 2560, 32, 80, 32, 0 },
    { 0, 1, 2560, 32, 80, 32, 0 },
    { 32, 1, 3520, 32, 80, 32, 0 },
    { 32, 1, 3520, 32, 80, 32, 0 },
    { 32, 1, 2560, 32, 80, 32, 0 },
    { 32, 1, 2560, 32, 80, 32, 0 },
    { 0, 1, 3520, 32, 80, 32, 0 },
    { 9, 5, 2560, 12, 60, 16, 0 },
    { 9, 5, 2560, 16, 80, 16, 0 },
    { 9, 5, 3520, 32, 80, 32, 0 },
    { 9, 5, 3520, 32, 80, 32, 0 },
    { 9, 5, 3520, 32, 80, 32, 0 },
    { 9, 5, 3520, 32, 80, 32, 0 },
    { 73, 2, 3520, 32, 80, 32, 0 },
    { 32, 6, 2560, 80, 80, 32, 0 },
    { 0, 1, 2560, 25, 40, 32, 0 },
    { 0, 1, 2560, 25, 40, 32, 0 },
    { 32, 1, 3520, 25, 40, 64, 0 },
    { 0, 1, 3520, 40, 48, 64, 0 },
    { 0, 1, 3520, 40, 48, 64, 0 },
    { 32, 25, 1280, 32, 128, 16, 5 },
    { 32, 6, 2560, 40, 40, 32, 0 },
    { 32, 5, 3520, 32, 64, 32, 0 },
    { 1, 5, 3840, 32, 64, 48, 0 },
    { 1, 5, 3520, 32, 64, 32, 0 },
    { 1, 8, 2560, 32, 64, 32, 0 },
    { 9, 6, 2560, 18, 56, 32, 0 },
    { 9, 6, 3520, 32, 90, 32, 0 },
    { 9, 6, 3520, 32, 77, 32, 0 },
    { 1, 5, 2560, 38, 77, 32, 0 },
};
