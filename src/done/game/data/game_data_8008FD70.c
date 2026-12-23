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
 * Read by: game_20B0D0 and game_20B050; game_215960 and about 35 earlier units read D_8008FD8C,
 * D_8008FD90, D_8008FDBC, D_8008FDD4 and nine more of the variables.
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
/* The number of players, which about 30 units read. */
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
