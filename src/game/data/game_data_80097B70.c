#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x80097B70-0x80097C74 (260 bytes)
 * and .data 0x80084230-0x800842FC (204 bytes).
 * Original file unknown. The .rodata starts on the 16-byte address after the
 * last literal of game_5D2C0 (0x80097B68) and a zero word, and twelve zero
 * bytes follow it up to the jump table of game_61490 (0x80097C80); the .data
 * starts on the 16-byte address after the .data of game_5D2C0 and a zero word
 * follows it up to the vertices at 0x80084300, which game_32200 reads. Both
 * runs are padded as an object of their own is, so they do not belong to the
 * object that holds game_5D2C0's literals, nor to game_61490's.
 * Candidates: the tail of game_5D2C0, if a second object starts at one of the
 * three functions after attachment_hide_near_water that begin on a 16-byte address
 * (0x15033440, 0x15033E00, 0x15033F70; none of the fifteen functions there
 * reads .rodata, so such a seam can be neither shown nor excluded), or an
 * object without code. No unit is linked between game_5D2C0 and game_61490.
 * Count: the largest jointTable among the 186 models of bank 0x11 is 51; nine
 * values (1, 4, 7, 8, 15, 17, 19, 29, 34) occur in no model, so nine of the
 * lists are selected by no model in the ROM.
 * Read by: game_58F80 (actor_build_joint_matrices takes D_80084230[jointTable - 1] for a
 * model whose jointTable is not 0; the address the code builds is the list
 * minus one word, 0x8008422C, the last padding word of game_5D2C0's .data).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Joint remap lists: pairs of an index into the reader's 0x44-byte table and the value stored
 * there, ended by an index byte of 0xFF. Each list is named by exactly one pointer below. */
const u8 D_80097B70[3] = { 5, 2, 0xFF };
const u8 D_80097B74[3] = { 2, 2, 0xFF };
const u8 D_80097B78[5] = { 1, 2, 16, 2, 0xFF };
const u8 D_80097B80[5] = { 12, 2, 13, 2, 0xFF };
const u8 D_80097B88[3] = { 4, 2, 0xFF };
const u8 D_80097B8C[3] = { 4, 2, 0xFF };
const u8 D_80097B90[11] = { 1, 4, 4, 5, 14, 4, 18, 4, 22, 4, 0xFF };
const u8 D_80097B9C[5] = { 7, 1, 12, 1, 0xFF };
const u8 D_80097BA4[3] = { 12, 1, 0xFF };
const u8 D_80097BA8[3] = { 1, 3, 0xFF };
const u8 D_80097BAC[3] = { 5, 2, 0xFF };
const u8 D_80097BB0[3] = { 1, 2, 0xFF };
const u8 D_80097BB4[3] = { 4, 2, 0xFF };
const u8 D_80097BB8[3] = { 5, 2, 0xFF };
const u8 D_80097BBC[3] = { 4, 2, 0xFF };
const u8 D_80097BC0[5] = { 2, 2, 3, 2, 0xFF };
const u8 D_80097BC8[3] = { 3, 2, 0xFF };
const u8 D_80097BCC[3] = { 1, 2, 0xFF };
const u8 D_80097BD0[5] = { 43, 2, 44, 2, 0xFF };
const u8 D_80097BD8[3] = { 1, 2, 0xFF };
const u8 D_80097BDC[3] = { 1, 2, 0xFF };
const u8 D_80097BE0[3] = { 13, 2, 0xFF };
const u8 D_80097BE4[3] = { 5, 2, 0xFF };
const u8 D_80097BE8[7] = { 1, 2, 3, 2, 5, 2, 0xFF };
const u8 D_80097BF0[3] = { 29, 2, 0xFF };
const u8 D_80097BF4[3] = { 2, 2, 0xFF };
const u8 D_80097BF8[3] = { 4, 2, 0xFF };
const u8 D_80097BFC[3] = { 3, 2, 0xFF };
const u8 D_80097C00[3] = { 4, 2, 0xFF };
const u8 D_80097C04[3] = { 17, 2, 0xFF };
const u8 D_80097C08[3] = { 4, 2, 0xFF };
const u8 D_80097C0C[3] = { 4, 2, 0xFF };
const u8 D_80097C10[3] = { 4, 2, 0xFF };
const u8 D_80097C14[5] = { 3, 2, 5, 2, 0xFF };
const u8 D_80097C1C[3] = { 4, 2, 0xFF };
const u8 D_80097C20[3] = { 27, 2, 0xFF };
const u8 D_80097C24[3] = { 25, 2, 0xFF };
const u8 D_80097C28[7] = { 3, 2, 22, 2, 26, 2, 0xFF };
const u8 D_80097C30[3] = { 1, 2, 0xFF };
const u8 D_80097C34[5] = { 4, 2, 5, 2, 0xFF };
const u8 D_80097C3C[5] = { 4, 2, 5, 2, 0xFF };
const u8 D_80097C44[5] = { 4, 2, 5, 2, 0xFF };
const u8 D_80097C4C[3] = { 4, 2, 0xFF };
const u8 D_80097C50[3] = { 33, 2, 0xFF };
const u8 D_80097C54[3] = { 5, 2, 0xFF };
const u8 D_80097C58[3] = { 4, 2, 0xFF };
const u8 D_80097C5C[3] = { 4, 2, 0xFF };
const u8 D_80097C60[3] = { 12, 2, 0xFF };
const u8 D_80097C64[5] = { 4, 2, 5, 2, 0xFF };
const u8 D_80097C6C[3] = { 4, 2, 0xFF };
const u8 D_80097C70[3] = { 4, 2, 0xFF };

/* The pointer list: game_58F80 reads entry N - 1 for a jointTable of N. */
const u8 *D_80084230[51] = {
    D_80097BAC, D_80097B78, D_80097B74, D_80097B80,
    D_80097B88, D_80097B9C, D_80097BA8, D_80097B8C,
    D_80097B90, D_80097BB0, D_80097BB4, D_80097BB8,
    D_80097BBC, D_80097B70, D_80097BC0, D_80097BC8,
    D_80097BCC, D_80097BD0, D_80097BD8, D_80097BDC,
    D_80097BE0, D_80097BE4, D_80097BE8, D_80097BF0,
    D_80097BF4, D_80097BF8, D_80097BFC, D_80097C00,
    D_80097BA4, D_80097C04, D_80097C08, D_80097C0C,
    D_80097C10, D_80097C14, D_80097C20, D_80097C24,
    D_80097C28, D_80097C30, D_80097C34, D_80097C3C,
    D_80097C44, D_80097C4C, D_80097C50, D_80097C1C,
    D_80097C54, D_80097C58, D_80097C5C, D_80097C60,
    D_80097C64, D_80097C6C, D_80097C70,
};
