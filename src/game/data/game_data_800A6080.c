#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x800A6080-0x800A6200 (384 bytes).
 * Original file unknown. The vertices follow the one literal of display_list_effects
 * (0x800A6070) after twelve zero bytes and run without a gap into data that
 * actor_state_effect_update reads (0x800A6200).
 * Candidates: actor_state_effect_create or actor_state_effect_update, the units linked next, neither of
 * which refers to them; or an object of its own.
 * Read by: no code. The five display lists of display_list_effects (gDebrisBipyramidDL to
 * gDebrisAltTetrahedronDL, which display_list_effect_draw submits) load them with gsSPVertex.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

const Vtx gDebrisBipyramidVertices[5] = {
    { { { 0, -127, -255 }, 0, { 0, 0 }, { 255, 255, 0, 255 } } },
    { { { 0, 25, 0 }, 0, { 0, 0 }, { 200, 200, 0, 255 } } },
    { { { -22, -12, 0 }, 0, { 0, 0 }, { 160, 80, 20, 255 } } },
    { { { 22, -12, 0 }, 0, { 0, 0 }, { 100, 130, 18, 255 } } },
    { { { 0, 51, 255 }, 0, { 0, 0 }, { 128, 64, 0, 255 } } },
};

const Vtx gDebrisTetrahedronVertices[4] = {
    { { { 0, 25, -255 }, 0, { 0, 0 }, { 200, 170, 20, 255 } } },
    { { { -22, -12, -255 }, 0, { 0, 0 }, { 128, 32, 8, 255 } } },
    { { { 22, -12, -255 }, 0, { 0, 0 }, { 100, 100, 0, 255 } } },
    { { { 0, 0, 255 }, 0, { 0, 0 }, { 128, 64, 0, 255 } } },
};

const Vtx gDisplayListEffectOctahedronVertices[6] = {
    { { { 0, 255, 0 }, 0, { 0, 0 }, { 255, 0, 0, 64 } } },
    { { { 255, 0, 0 }, 0, { 0, 0 }, { 255, 0, 0, 64 } } },
    { { { 0, -255, 0 }, 0, { 0, 0 }, { 255, 0, 0, 64 } } },
    { { { -255, 0, 0 }, 0, { 0, 0 }, { 255, 0, 0, 64 } } },
    { { { 0, 0, 255 }, 0, { 0, 0 }, { 255, 0, 0, 64 } } },
    { { { 0, 0, -255 }, 0, { 0, 0 }, { 255, 0, 0, 64 } } },
};

const Vtx gDebrisAltBipyramidVertices[5] = {
    { { { 0, -127, -255 }, 0, { 0, 0 }, { 252, 82, 5, 255 } } },
    { { { 0, 25, 0 }, 0, { 0, 0 }, { 254, 141, 48, 255 } } },
    { { { -22, -12, 0 }, 0, { 0, 0 }, { 240, 98, 28, 255 } } },
    { { { 22, -12, 0 }, 0, { 0, 0 }, { 249, 91, 20, 255 } } },
    { { { 0, 51, 255 }, 0, { 0, 0 }, { 133, 41, 0, 255 } } },
};

const Vtx gDebrisAltTetrahedronVertices[4] = {
    { { { 0, 25, -255 }, 0, { 0, 0 }, { 248, 88, 20, 255 } } },
    { { { -22, -12, -255 }, 0, { 0, 0 }, { 198, 62, 3, 255 } } },
    { { { 22, -12, -255 }, 0, { 0, 0 }, { 254, 143, 61, 255 } } },
    { { { 0, 0, 255 }, 0, { 0, 0 }, { 252, 82, 5, 255 } } },
};
