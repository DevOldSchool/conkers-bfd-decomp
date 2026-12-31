#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x80095FA0-0x800960F0 (336 bytes).
 * Original file unknown. The table starts on a 16-byte address after the fourteen zero bytes that follow the
 * ground sprite textures (game_data_80095CE0.c) and ends where the placed .rodata of zone_model_and_sprite_spawns starts. Its
 * only reader, zone_effect_setup, links about 45 units later and has its own .rodata elsewhere.
 * Candidates: flock_reset, the one unit linked between zone_lights_and_ground_sprites and zone_model_and_sprite_spawns, which reads none of it; the
 * later part of zone_lights_and_ground_sprites; or an object of its own.
 * Read by: zone_effect_setup (zone_create_flame_emitter).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Emitter templates; zone_create_flame_emitter takes the one that the level object's word 0x18 names. The reader does not
 * bound the index: six are what fits up to the next object. */
const FlameEmitterTemplate gFlameEmitterTemplates[6] = {
    { 6.5e-07f, { 2.18f, 1.23f, 1.61f, 4.83f }, { 252, 50 }, { 0.39999998f, 0.099999994f }, { 0.0162f, 0.0053f,
      0.86f, 0.59400004f }, { 1, 255, 0 }, 0, 0, { 0 } },
    { 3.5e-07f, { 1.42f, 0.55f, 1.64f, 2.6299999f }, { 252, 50 }, { 0.59999996f, 0.17999999f }, { 0.0263f,
      0.011899999f, 0.46500003f, 0.179f }, { 1, 255, 0 }, 0, 0, { 0 } },
    { 3.5e-07f, { 1.42f, 0.55f, 1.64f, 2.6299999f }, { 252, 50 }, { 0.59999996f, 0.17999999f }, { 0.0263f,
      0.011899999f, 0.46500003f, 0.179f }, { 1, 255, 0 }, 0, 0, { 0 } },
    { 2.5e-05f, { 0.9f, 0.59999996f, 0.9f, 0.59999996f }, { 40, 110 }, { 0.25f, 0.25f }, { 0.0155f, 0.01f, 0.2f,
      0.10300001f }, { 0, 100, 100 }, 0, 0, { 0 } },
    { 8.51e-05f, { 0.7f, 0.5f, 1.15f, 0.74f }, { 15, 30 }, { 0.14999999f, 0.24f }, { 0.0335f, 0.0224f,
      0.053000003f, 0.192f }, { 1, 119, 118 }, 0, 1, { 0 } },
    { 5.15e-05f, { 0.28f, 0.26f, 0.22f, 0.26f }, { 10, 40 }, { 0.08f, 0.19999999f }, { 0.059f, 0.0092f,
      0.40100002f, 0.305f }, { 1, 78, 147 }, 0, 1, { 0 } },
};
