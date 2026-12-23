#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x8008FD70-0x8008FDE0 (112 bytes).
 * Original file unknown. These are 28 variables of the multiplayer and options menu, each alone on a 4-byte
 * address, between the placed .data of game_2062D0, which ends at 0x8008FD70, and that of game_20B0D0,
 * which starts at 0x8008FDE0 with the 16-byte block of its mode callback table. game_20B0D0 reads or writes
 * all of them and is the only unit to use 16 of them, among them the first; nothing shows at which
 * variable its object starts.
 * Candidates: game_20B0D0, of whose .data this would be the head; game_20B050, the one other unit linked
 * between the two neighbours that touches the stretch (it stores to D_8008FD8C, D_8008FD90 and
 * D_8008FDA4), for a part that ends on a 16-byte address. The other readers link outside the neighbours
 * and cannot own any of it.
 * Read by: game_20B0D0 (all 28) and game_20B050 (D_8008FD8C, D_8008FD90, D_8008FDA4). Twelve of the
 * variables have a reader besides game_20B0D0; apart from game_20B050 these are game_215960 and 37 units that
 * link before game_20B050:
 *   D_8008FD7C: game_215960.  D_8008FD84: game_49D30.  D_8008FDA4: game_20B050.
 *   D_8008FD8C (29 units): game_3BA70, game_43820, game_43D00, game_71820, game_77BE0, game_80B80, game_83300,
 *     game_981E0, game_A9820, game_A9D90, game_AC030, game_AEB40, game_B21B0, game_B4080, game_BC510, game_C4DC0,
 *     game_CCD00, game_FBBF0, game_100810, game_1028F0, game_11A680, game_144C70, game_147470, game_1483E0,
 *     game_14EE80, game_1E73B0, game_1ED0F0, game_20B050, game_215960.
 *   D_8008FD90 (14 units): game_2DF70, game_43D00, game_48FD0, game_70200, game_7FC10, game_B4080, game_BC510,
 *     game_C4DC0, game_CCD00, game_CD860, game_1C1150, game_1E73B0, game_20B050, game_215960.
 *   D_8008FD94: game_A9D90, game_B4080.  D_8008FDA8: game_A9D90, game_C8950, game_1E30A0, game_215960.
 *   D_8008FDBC: game_77BE0, game_80B80, game_A9D90, game_B21B0, game_B4080, game_BC510, game_C4DC0, game_CB3D0,
 *     game_CCD00, game_215960.  D_8008FDC0, D_8008FDCC: game_BC510, game_215960.  D_8008FDC8: game_215960.
 *   D_8008FDD4: game_B21B0, game_B4080, game_BC510, game_215960.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

/* The width of each variable is that of its loads and stores; the bytes after a one- or two-byte variable are
 * alignment. D_8008FD84, D_8008FD9C, D_8008FDA0, D_8008FDC4 and D_8008FDDC are only stored or have their
 * address taken. */
s8 D_8008FD70 = 0;
u8 D_8008FD74 = 8;
s32 D_8008FD78 = 1000;
s8 D_8008FD7C = 0;
u8 D_8008FD80 = 0;
s8 D_8008FD84 = 0;
s8 D_8008FD88 = 1;
/* The number of players, which 30 units read (game_20B0D0 and the 29 the header names). */
s8 D_8008FD8C = 1;
s8 D_8008FD90 = 1;
s8 D_8008FD94 = 1;
s8 D_8008FD98 = 0;
s8 D_8008FD9C = 0;
s8 D_8008FDA0 = 0;
u8 D_8008FDA4 = 0;
s8 D_8008FDA8 = -1;
s16 D_8008FDAC = 0;
s8 D_8008FDB0 = 0;
u8 D_8008FDB4 = 0;
u8 D_8008FDB8 = 0;
u16 D_8008FDBC = 0;
u16 D_8008FDC0 = 0;
s8 D_8008FDC4 = 0;
s8 D_8008FDC8 = 0;
s16 D_8008FDCC = 0;
f32 D_8008FDD0 = 1.0f;
/* The menu state. */
MenuState *D_8008FDD4 = NULL;
u8 *D_8008FDD8 = NULL;
s8 D_8008FDDC = 0;
