#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .rodata 0x80097B70-0x80097C74 (260 bytes)
 * and .data 0x80084230-0x800842FC (204 bytes).
 * Original file unknown. The .rodata starts on the 16-byte address after the
 * last literal of actor_attachments (0x80097B68) and a zero word, and twelve zero
 * bytes follow it up to the jump table of actor_joint_commands (0x80097C80); the .data
 * starts on the 16-byte address after the .data of actor_attachments and a zero word
 * follows it up to the vertices at 0x80084300, which slingshot_band_init reads. Both
 * runs are padded as an object of their own is, so they do not belong to the
 * object that holds actor_attachments's literals, nor to actor_joint_commands's.
 * Candidates: the tail of actor_attachments, if a second object starts at one of the
 * three functions after attachment_hide_near_water that begin on a 16-byte address
 * (0x15033440, 0x15033E00, 0x15033F70; none of the fifteen functions there
 * reads .rodata, so such a seam can be neither shown nor excluded), or an
 * object without code. No unit is linked between actor_attachments and actor_joint_commands.
 * Count: the largest jointTable among the 186 models of bank 0x11 is 51; nine
 * values (1, 4, 7, 8, 15, 17, 19, 29, 34) occur in no model, so nine of the
 * lists are selected by no model in the ROM.
 * Read by: actor_draw_and_pose (actor_build_joint_matrices takes gJointHandlerLists[jointTable - 1] for a
 * model whose jointTable is not 0; the address the code builds is the list
 * minus one word, 0x8008422C, the last padding word of actor_attachments's .data).
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* Joint remap lists: pairs of an index into the reader's 0x44-byte table and the value stored
 * there, ended by an index byte of 0xFF. Each list is named by exactly one pointer below. */
const u8 gJointHandlerPairs14[3] = { 5, 2, 0xFF };
const u8 gJointHandlerPairs3[3] = { 2, 2, 0xFF };
const u8 gJointHandlerPairs2[5] = { 1, 2, 16, 2, 0xFF };
const u8 gJointHandlerPairs4[5] = { 12, 2, 13, 2, 0xFF };
const u8 gJointHandlerPairs5[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs8[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs9[11] = { 1, 4, 4, 5, 14, 4, 18, 4, 22, 4, 0xFF };
const u8 gJointHandlerPairs6[5] = { 7, 1, 12, 1, 0xFF };
const u8 gJointHandlerPairs29[3] = { 12, 1, 0xFF };
const u8 gJointHandlerPairs7[3] = { 1, 3, 0xFF };
const u8 gJointHandlerPairs1[3] = { 5, 2, 0xFF };
const u8 gJointHandlerPairs10[3] = { 1, 2, 0xFF };
const u8 gJointHandlerPairs11[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs12[3] = { 5, 2, 0xFF };
const u8 gJointHandlerPairs13[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs15[5] = { 2, 2, 3, 2, 0xFF };
const u8 gJointHandlerPairs16[3] = { 3, 2, 0xFF };
const u8 gJointHandlerPairs17[3] = { 1, 2, 0xFF };
const u8 gJointHandlerPairs18[5] = { 43, 2, 44, 2, 0xFF };
const u8 gJointHandlerPairs19[3] = { 1, 2, 0xFF };
const u8 gJointHandlerPairs20[3] = { 1, 2, 0xFF };
const u8 gJointHandlerPairs21[3] = { 13, 2, 0xFF };
const u8 gJointHandlerPairs22[3] = { 5, 2, 0xFF };
const u8 gJointHandlerPairs23[7] = { 1, 2, 3, 2, 5, 2, 0xFF };
const u8 gJointHandlerPairs24[3] = { 29, 2, 0xFF };
const u8 gJointHandlerPairs25[3] = { 2, 2, 0xFF };
const u8 gJointHandlerPairs26[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs27[3] = { 3, 2, 0xFF };
const u8 gJointHandlerPairs28[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs30[3] = { 17, 2, 0xFF };
const u8 gJointHandlerPairs31[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs32[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs33[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs34[5] = { 3, 2, 5, 2, 0xFF };
const u8 gJointHandlerPairs44[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs35[3] = { 27, 2, 0xFF };
const u8 gJointHandlerPairs36[3] = { 25, 2, 0xFF };
const u8 gJointHandlerPairs37[7] = { 3, 2, 22, 2, 26, 2, 0xFF };
const u8 gJointHandlerPairs38[3] = { 1, 2, 0xFF };
const u8 gJointHandlerPairs39[5] = { 4, 2, 5, 2, 0xFF };
const u8 gJointHandlerPairs40[5] = { 4, 2, 5, 2, 0xFF };
const u8 gJointHandlerPairs41[5] = { 4, 2, 5, 2, 0xFF };
const u8 gJointHandlerPairs42[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs43[3] = { 33, 2, 0xFF };
const u8 gJointHandlerPairs45[3] = { 5, 2, 0xFF };
const u8 gJointHandlerPairs46[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs47[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs48[3] = { 12, 2, 0xFF };
const u8 gJointHandlerPairs49[5] = { 4, 2, 5, 2, 0xFF };
const u8 gJointHandlerPairs50[3] = { 4, 2, 0xFF };
const u8 gJointHandlerPairs51[3] = { 4, 2, 0xFF };

/* The pointer list: actor_draw_and_pose reads entry N - 1 for a jointTable of N. */
const u8 *gJointHandlerLists[51] = {
    gJointHandlerPairs1, gJointHandlerPairs2, gJointHandlerPairs3, gJointHandlerPairs4,
    gJointHandlerPairs5, gJointHandlerPairs6, gJointHandlerPairs7, gJointHandlerPairs8,
    gJointHandlerPairs9, gJointHandlerPairs10, gJointHandlerPairs11, gJointHandlerPairs12,
    gJointHandlerPairs13, gJointHandlerPairs14, gJointHandlerPairs15, gJointHandlerPairs16,
    gJointHandlerPairs17, gJointHandlerPairs18, gJointHandlerPairs19, gJointHandlerPairs20,
    gJointHandlerPairs21, gJointHandlerPairs22, gJointHandlerPairs23, gJointHandlerPairs24,
    gJointHandlerPairs25, gJointHandlerPairs26, gJointHandlerPairs27, gJointHandlerPairs28,
    gJointHandlerPairs29, gJointHandlerPairs30, gJointHandlerPairs31, gJointHandlerPairs32,
    gJointHandlerPairs33, gJointHandlerPairs34, gJointHandlerPairs35, gJointHandlerPairs36,
    gJointHandlerPairs37, gJointHandlerPairs38, gJointHandlerPairs39, gJointHandlerPairs40,
    gJointHandlerPairs41, gJointHandlerPairs42, gJointHandlerPairs43, gJointHandlerPairs44,
    gJointHandlerPairs45, gJointHandlerPairs46, gJointHandlerPairs47, gJointHandlerPairs48,
    gJointHandlerPairs49, gJointHandlerPairs50, gJointHandlerPairs51,
};
