#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Data-only source file: US main .rodata 0x8002C930-0x8002C960 (48 bytes).
 * Original file unknown. One display list of five commands (40 bytes) and
 * eight zero bytes, the alignment of the section to 16; they are the last
 * bytes of main .rodata, after the SDK member libm_vals.o and before the RSP
 * data. The canonical map links the section from this file's own object.
 * Candidates: the range lies after the .rodata of main's units and of its SDK
 * members, so its object was linked after them: an object of its own, or a
 * library member that has not been identified. No main object refers to the
 * list, so no main unit can be shown to be its owner.
 * Read by: GAME display_list_write_header (view_render_setup), which writes a display-list call
 * to this address; no other code takes it.
 * Evidence: docs/evidence/data-layout/main_unit_data.md
 */

/* Clears ten geometry modes, sets depth test, shading and smooth shading again, sets the
 * other-mode words, waits for the pipe and ends. */
const Gfx gViewSetupDL[5] = {
    gsSPClearGeometryMode(G_ZBUFFER | G_SHADE | G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN |
                          G_TEXTURE_GEN_LINEAR | G_LOD | G_SHADING_SMOOTH),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsDPSetOtherMode(0x00000F, 0x00000000),
    gsDPPipeSync(),
    gsSPEndDisplayList(),
};
