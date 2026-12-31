#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x800859A0-0x800859E0 (64 bytes).
 * Original file unknown. The display list starts on a 16-byte address after the placed .data of
 * text_layout_and_draw, whose last pointer ends at 0x80085998 and whose 16-byte block ends here, and the placed
 * .data of hud_layouts_and_ring_buffer starts at 0x800859E0. No unit links between those two, and padding in the code
 * separates them. Both read the display list, and no function static or local initializer ties it to
 * either.
 * Candidates: hud_layouts_and_ring_buffer, if the eight zero bytes before the list are the end padding of text_layout_and_draw's
 * object, which is what they look like; text_layout_and_draw, if they are a variable that nothing reads.
 * task_list and game_197F20 link elsewhere and cannot own it.
 * Read by: text_layout_and_draw, hud_layouts_and_ring_buffer, task_list, game_197F20 (the display list).
 * Not read: the 24 bytes after the display list, 0x800859C8-0x800859E0. No code or data word refers to
 * them. They are defined because the linked section is padded to 0x800859D0 and the link check refuses
 * non-zero ROM bytes under padding; whether unread bytes may be defined is an open question for the
 * maintainer.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The display list that sets up text drawing; four units call it. It ends with its end command. */
Gfx gTextDrawSetupDL[5] = {
    gsDPPipeSync(),
    gsDPSetOtherMode(G_AD_PATTERN | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PRIM | G_RM_XLU_SURF | G_RM_XLU_SURF2),
    gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, 1, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0),
    gsDPSetCombineLERP(0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0,
                       0, 0, 0, PRIMITIVE, PRIMITIVE, 0, TEXEL0, 0),
    gsSPEndDisplayList(),
};
/* Not read: no code or data word refers to these 16 bytes or to the eight after them. Their types are read
 * from the bit patterns only, and they may be one record. */
f32 gTextUnitScales[4] = { 4096.0f, 4096.0f, 4096.0f, 4096.0f };
u8 D_800859D8[8] = { 16, 31, 0, 0, 0, 0, 0, 0 };
