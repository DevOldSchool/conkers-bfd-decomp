#include "types.h"
#include "globals.h"

/*
 * Data-only source file: US GAME .data 0x80088420-0x80088528 (264 bytes, placed with the eight zero bytes up
 * to 0x80088530).
 * Original file unknown. The tables stand between game_C9EC0's descriptor table, which ends at 0x80088420,
 * and game_D5650's placed .data at 0x80088540. Neither reader of the four handler tables links here.
 * Candidates for the handler tables, if game_C9EC0 defines the descriptor table (ruling of 2026-12-23,
 * neither end proven) and game_CD5A0 the two u16 tables (not shown): the eleven units that link from the
 * one to the other, game_C9EC0, game_CA630, game_CB1C0, game_CB3D0, game_CBAF0, game_CBBE0, game_CBDB0, game_CC4A0,
 * game_CCCB0, game_CCD00 and game_CD5A0. The handlers themselves are functions of fourteen units, from
 * game_C3E20 to game_CD860.
 * The two u16 tables at the end are read by game_CD5A0 alone, which does link here, but the one-end rule
 * of 2026-12-12 does not give it the range: neither end is fixed. Its start depends on who owns the handler
 * tables, which end on the 16-byte address where the first u16 table starts, with no padding to show a
 * boundary; and after the second table come eight zero bytes and, at 0x80088530, a string that nothing
 * reads, so the end could be 0x80088530 or 0x80088540.
 * Read by: game_DAFA0 (maintained assembly, all four handler tables: native script functions 3 to 6),
 * game_C8950 (event_script_query calls gEventQueryHandlers and event_script_command calls gEventCommandHandlers), game_CD5A0 (func_150A019C,
 * the two u16 tables).
 * Counts: 15 entries in each handler table; the index is bits 12-15 of a descriptor less one (game_DAFA0
 * does not call class 0; the two C callers do not test for it). Six entries in each u16 table by fit: the index is a 4-bit field with no bound in the
 * reader, the first table has six entries up to the address of the second, and the second is written with
 * six like it; its last entry and the eight zero bytes after it could as well be more zero entries.
 * The string "%d\n" at 0x80088530, which no code or data word refers to, is in game_data_80088530.c; the
 * padding of this file's section ends before it.
 * Casts: 14 of the 39 handlers are defined with another type than their table has and are cast below.
 * Twelve take a struct of their own unit laid over the argument words (four of them with a u32 command,
 * and one returns nothing), func_1509DDC4 takes a u16, and func_1509DFB4 has the table's parameters but
 * returns nothing.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

typedef struct GameCA630Command GameCA630Command;
typedef struct GameCA630Input GameCA630Input;
typedef struct GameCB1C0Record GameCB1C0Record;
typedef struct GameCB3D0Query GameCB3D0Query;
typedef struct GameCB3D0Record GameCB3D0Record;
typedef struct GameCBBE0Args GameCBBE0Args;
typedef struct GameCBDB0Query GameCBDB0Query;
typedef struct GameCD860Query GameCD860Query;
typedef struct struct215 struct215;

s32 func_15097910(s32 arg0, s32 *arg1);
s32 func_1509EFF0(s32 arg0, s32 *arg1);
s32 func_1509DD50(s32 arg0, GameCB1C0Record *arg1);
s32 func_150A0264(s32 arg0, s32 *arg1);
s32 func_1509D180(s32 arg0, GameCA630Command *arg1);
void func_1509DF20(s32 arg0, GameCB3D0Record *arg1);

s32 func_150979CC(s32 arg0, s32 *arg1);
s32 func_1509F248(s32 arg0, s32 *arg1);
s32 func_1509DDC4(s32 arg0, u16 arg1);
s32 func_1509D780(s32 arg0, s32 *arg1);
void func_1509DFB4(s32 arg0, s32 *arg1);

s32 event_query_cutscene(s32 arg0, s32 arg1, s32 *arg2);
s32 func_15099C14(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509ED74(s32 arg0, s32 arg1, GameCBDB0Query *arg2);
s32 func_150A04D8(s32 arg0, u32 arg1, GameCD860Query *arg2);
s32 func_1509FE0C(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509E6F0(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509F33C(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509DEC4(s32 arg0, s32 arg1, struct215 *arg2);
s32 event_query_camera(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509E8A0(s32 arg0, s32 arg1, s32 *arg2);
s32 func_150A0374(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509F800(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509DBBC(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509E3DC(s32 arg0, u32 arg1, GameCB3D0Query *arg2);

s32 event_command_cutscene(s32 arg0, s32 arg1, s32 *arg2);
s32 func_15097A8C(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509E900(s32 arg0, s32 arg1, GameCBDB0Query *arg2);
s32 func_150A03B0(s32 arg0, s32 arg1, s32 *arg2);
s32 task_command(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509E640(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509F284(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509DDFC(s32 arg0, s32 arg1, struct215 *arg2);
s32 event_command_camera(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509E730(s32 arg0, u32 kind, GameCBBE0Args *args);
s32 func_150A02D0(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509F818(s32 arg0, s32 arg1, s32 *arg2);
s32 func_1509D8FC(s32 arg0, s32 arg1, GameCA630Input *arg2);
s32 func_1509DFC4(s32 arg0, u32 arg1, GameCB3D0Query *arg2);

/* The handlers of the script's native functions 3 and 4, by descriptor class 1 to 15. game_DAFA0 calls an
 * entry with the descriptor without its class and the address of the script's argument words, and gives the
 * result back to the script. No C code calls these two tables. */
s32 (*D_80088420[15])(s32, s32 *) = {
    NULL,
    func_15097910,
    NULL,
    NULL,
    NULL,
    NULL,
    func_1509EFF0,
    (s32 (*)(s32, s32 *))func_1509DD50,
    NULL,
    NULL,
    func_150A0264,
    NULL,
    NULL,
    (s32 (*)(s32, s32 *))func_1509D180,
    (s32 (*)(s32, s32 *))func_1509DF20,
};
s32 (*D_8008845C[15])(s32, s32 *) = {
    NULL,
    func_150979CC,
    NULL,
    NULL,
    NULL,
    NULL,
    func_1509F248,
    (s32 (*)(s32, s32 *))func_1509DDC4,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    func_1509D780,
    (s32 (*)(s32, s32 *))func_1509DFB4,
};

/* The handlers of native functions 5 and 6: the descriptor without its class, a command and the address of
 * the argument words. event_script_query and event_script_command of game_C8950 call them from C with D_800D2F60 as the
 * argument words. */
s32 (*gEventQueryHandlers[15])(s32, s32, s32 *) = {
    event_query_cutscene,
    func_15099C14,
    (s32 (*)(s32, s32, s32 *))func_1509ED74,
    (s32 (*)(s32, s32, s32 *))func_150A04D8,
    func_1509FE0C,
    func_1509E6F0,
    func_1509F33C,
    (s32 (*)(s32, s32, s32 *))func_1509DEC4,
    event_query_camera,
    func_1509E8A0,
    func_150A0374,
    func_1509F800,
    NULL,
    func_1509DBBC,
    (s32 (*)(s32, s32, s32 *))func_1509E3DC,
};
s32 (*gEventCommandHandlers[15])(s32, s32, s32 *) = {
    event_command_cutscene,
    func_15097A8C,
    (s32 (*)(s32, s32, s32 *))func_1509E900,
    func_150A03B0,
    task_command,
    func_1509E640,
    func_1509F284,
    (s32 (*)(s32, s32, s32 *))func_1509DDFC,
    event_command_camera,
    (s32 (*)(s32, s32, s32 *))func_1509E730,
    func_150A02D0,
    func_1509F818,
    NULL,
    (s32 (*)(s32, s32, s32 *))func_1509D8FC,
    (s32 (*)(s32, s32, s32 *))func_1509DFC4,
};

/* By the kind of a counter of game_CD5A0 (func_150A019C): the time, in the units of gFrameTicks, after which
 * the counter goes up by one, and the count at which it starts again from zero, 0 for never. 20864 is
 * 0x5180. */
u16 D_80088510[6] = { 2, 6, 60, 3600, 20864, 0 };
u16 D_8008851C[6] = { 0, 10, 60, 60, 24, 0 };
