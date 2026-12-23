#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x800859A0-0x800859E0 (64 bytes).
 * Original file unknown. The display list starts on a 16-byte address after the placed .data of
 * game_6EA90, whose last pointer ends at 0x80085998 and whose 16-byte block ends here, and the placed
 * .data of game_70200 starts at 0x800859E0. No unit links between those two, and padding in the code
 * separates them. Both read the display list, and no function static or local initializer ties it to
 * either.
 * Candidates: game_70200, if the eight zero bytes before the list are the end padding of game_6EA90's
 * object, which is what they look like; game_6EA90, if they are a variable that nothing reads.
 * game_6CEA0 and game_197F20 link elsewhere and cannot own it.
 * Read by: game_6EA90, game_70200, game_6CEA0, game_197F20 (the display list).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The display list that sets up text drawing; four units call it. It ends with its end command. */
Gfx D_800859A0[5] = {
    gsDPPipeSync(),
    gsDPSetOtherMode(0x002C0F, 0x00504244),
    gsDPSetTile(G_IM_FMT_I, G_IM_SIZ_16b, 0, 0, 1, 0, G_TX_CLAMP, 0, 0, G_TX_CLAMP, 0, 0),
    { 0xFCFFB3FF, 0xFF65FEFF }, /* set combine */
    gsSPEndDisplayList(),
};
/* Not read: no code or data word refers to these 16 bytes or to the eight after them. Their types are read
 * from the bit patterns only, and they may be one record. */
f32 D_800859C8[4] = { 4096.0f, 4096.0f, 4096.0f, 4096.0f };
u8 D_800859D8[8] = { 16, 31, 0, 0, 0, 0, 0, 0 };
