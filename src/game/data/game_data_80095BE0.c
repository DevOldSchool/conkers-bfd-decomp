#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x80095BE0-0x80095CD3 (243 bytes, placed with the zero bytes
 * up to 0x80095CE0).
 * Original file unknown. These are tables of the ground sprite code (grass, flowers and the like) in the
 * later part of zone_lights_and_ground_sprites. They stand after that unit's switch table and literals, which end at 0x80095BDC
 * with a zero word up to this 16-byte address. An object writes its tables before its literals, and the last
 * literal is loaded by zone_ambient_start_color_cycle, while every reader here is ground_sprites_find_textures or a later function. So the
 * bytes show a second original object inside zone_lights_and_ground_sprites. It starts at ground_sprites_load_choices: that is the only
 * function on a 16-byte address after zone_ambient_start_color_cycle
 * and no later than ground_sprite_type_init, which reads gGroundSpritePairDefaults here.
 * ground_sprites_place_pattern, ground_sprites_reset_vertex_buffers and ground_sprites_create also start on
 * 16-byte addresses, but a start at one of them would put ground_sprite_type_init in the first object.
 * It would have to read gGroundSpritePairDefaults as an extern of another object and
 * only then is a later start possible. The thirteen zero bytes after the last table reach a 16-byte address,
 * where an object can end; the textures at 0x80095CE0 are in a file of their own for that reason.
 * Candidates: that second object of zone_lights_and_ground_sprites. The unit boundary is not changed here.
 * Read by: zone_lights_and_ground_sprites (the three lists through its gGroundSpritePatterns).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Three lists of positions for ground_sprites_place_pattern, reached through gGroundSpritePatterns: the number of positions, then an x and
 * a z offset for each. The count word gives each list its length: 3, 5 and 7 positions. */
const f32 gGroundSpritePattern3[7] = { 3.0f, 32.0f, 22.0f, -30.0f, 25.0f, 0.0f, -28.0f };
const f32 gGroundSpritePattern5[11] = { 5.0f, 32.0f, 22.0f, -30.0f, 25.0f, 0.0f, 0.0f, 27.0f, -27.0f, -22.0f, -30.0f };
const f32 gGroundSpritePattern7[15] = {
    7.0f, 32.0f, 22.0f, -30.0f, 25.0f, 0.0f, 0.0f, 27.0f,
    -27.0f, -22.0f, -30.0f, 50.0f, 5.0f, -47.0f, -5.0f,
};
/* Pairs of weights for ground_sprites_scatter_on_triangle, ground_sprites_place_rising,
 * ground_sprites_place_held_frame and ground_sprites_place_arcing, which walk as many pairs
 * as the creator asks for; eight is the largest number in ground_sprite_rendering's gGroundSpriteVariantChoices. */
const f32 gGroundSpriteScatterWeights[8][2] = {
    { 0.5f, 0.5f },
    { 0.3f, 0.12f },
    { 0.7f, 0.88f },
    { 0.9f, 0.4f },
    { 0.1f, 0.6f },
    { 0.6f, 0.25f },
    { 0.3f, 0.75f },
    { 0.8f, 0.2f },
};
/* Not read: 32 bytes that no code or pointer reaches. How they divide into objects is not known; the first
 * eight, all zero, could be a ninth pair of the table before them. */
const u8 D_80095CA4[32] = {
    0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 2, 0, 0,
    7, 15, 4, 12, 3, 11, 5, 6, 0, 0, 2, 2, 0, 0, 0, 0,
};
/* One byte for each of the 15 slots that ground_sprites_create passes to ground_sprite_type_init. */
const u8 gGroundSpritePairDefaults[15] = { 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2 };
