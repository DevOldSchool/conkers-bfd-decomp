#include "types.h"
#include "globals.h"
#include "game_functions.h"

/*
 * Data-only source file: US GAME .data 0x80088C90-0x800890BC (1,068 bytes, placed with the four zero
 * bytes up to 0x800890C0).
 * Original file unknown. The table stands between the placed .data of game_1368C0, which ends at
 * 0x80088C70, and that of game_13AE20, which starts at 0x800890C0. Twelve units link there and could
 * have defined it: those two and game_137D20, game_137DE0, game_137ED0, game_138390, game_138520,
 * game_138B40, game_139410, game_139FC0, game_13AAE0 and game_13ABD0. None of them reads it and none of
 * the ten between has placed .data. The one-end rule of 2026-12-12 gives the range to neither neighbour.
 * Read by: game_30E90 (func_150039E0 indexes it with the handler id of a level placement record) and
 * game_CBDB0 (func_1509E900, case 10, indexes it with a script argument). Both link far earlier and
 * cannot own it. Neither tests the index against a count.
 * Count: 89 by fit. 87 elements are proven: the largest handler id in the ROM's placement records is 86
 * (727 records of the 54 bank-0B lists and 511 bank-0C child records; 69 different ids). Elements 87 and
 * 88 are all zero and rest on fit: 89 elements end at 0x800890BC, four bytes before the next object.
 * With 87 elements the 28 zero bytes after them would be padding and a 16-byte zero object that nothing
 * reads. All-zero elements also occur inside the proven part (0, 15 and 35).
 * Not defined: the two identical 16-byte records at 0x80088C70 and 0x80088C80 in front of the table,
 * which no code or data word refers to. They stay unowned.
 * Casts: 22 of the 82 update functions (83 entries) are defined with a unit-local type for the object
 * (a struct of their own, void *, u8 * or f32 *) instead of PlacedObject *; each is cast below. The five
 * contact functions (nine entries) have the member's type.
 * Evidence: docs/evidence/data-layout/game_data_files.md
 */

typedef struct Game120860Flags Game120860Flags;
typedef struct Game137ED0Clock Game137ED0Clock;
typedef struct Game143DE0Morph Game143DE0Morph;
typedef struct Game144C70MotionState Game144C70MotionState;
typedef struct Game144C70VertexState Game144C70VertexState;
typedef struct Game147C70State Game147C70State;
typedef struct Game1483E0Flame Game1483E0Flame;
typedef struct Game1483E0Lift Game1483E0Lift;
typedef struct Game1483E0Mesh Game1483E0Mesh;
typedef struct Game1483E0RotateMesh Game1483E0RotateMesh;
typedef struct Game1483E0ScrollMesh Game1483E0ScrollMesh;
typedef struct Game1483E0State Game1483E0State;
typedef struct Game1483E0WaveMesh Game1483E0WaveMesh;
typedef struct Game14C3F0Entry Game14C3F0Entry;
typedef struct Game150BF21CObj Game150BF21CObj;
typedef struct GameF4D20State7C90 GameF4D20State7C90;

void func_150BFA7C(PlacedObject *lift);
void func_15117D3C(PlacedObject *arg0, struct127 *arg1);
void func_1511B07C(PlacedObject *arg0);
void func_151193AC(PlacedObject *arg0, struct127 *arg1);
void func_1511515C(PlacedObject *arg0);
void func_15115F68(PlacedObject *arg0);
void func_15115EDC(PlacedObject *arg0, struct127 *arg1);
void func_151152A8(PlacedObject *arg0);
void func_15115368(PlacedObject *actor);
void func_150BF760(u8 *arg0);
void func_150BF21C(Game150BF21CObj *arg0);
void func_1511BA24(PlacedObject *arg0);
void func_1511BDF4(Game1483E0State *arg0);
void func_1511BEBC(Game1483E0Lift *arg0);
void func_1511B7D4(Game1483E0RotateMesh *mesh);
void func_1511C548(PlacedObject *arg0);
void func_15119FC0(PlacedObject *arg0);
void func_1511C638(void *arg0);
void func_1511CB44(Game1483E0Flame *arg0);
void func_1511D394(Game1483E0ScrollMesh *arg0);
void func_1511D7BC(Game1483E0WaveMesh *arg0);
void func_151150B0(PlacedObject *arg0);
void func_15117770(PlacedObject *arg0);
void func_150DE458(void *arg0);
void func_1511A6FC(PlacedObject *arg0);
void func_150C7C90(GameF4D20State7C90 *arg0);
void func_150C7870(PlacedObject *arg0);
void func_151155C0(PlacedObject *arg0);
void func_1511575C(PlacedObject *arg0);
void func_150C78E0(PlacedObject *arg0);
void func_150C7930(PlacedObject *arg0);
void func_150C7968(PlacedObject *arg0);
void func_151162D4(PlacedObject *arg0);
void func_1511A838(Game147C70State *arg0);
void func_150C4D20(PlacedObject *arg0);
void func_150C4E9C(PlacedObject *arg0);
void func_151193F4(PlacedObject *arg0);
void func_1511DBC4(PlacedObject *arg0);
void func_1511DF6C(PlacedObject *arg0);
void func_1511A738(PlacedObject *arg0);
void func_151174F0(PlacedObject *arg0);
void func_15116984(PlacedObject *arg0);
void func_15116930(PlacedObject *arg0, struct127 *arg1);
void func_150EB614(PlacedObject *arg0);
void func_150DFCA8(PlacedObject *arg0);
void func_1510AA44(Game137ED0Clock *clock);
void func_1510ADD8(PlacedObject *arg0);
void func_150DE6D8(PlacedObject *arg0);
void func_150CF0A0(PlacedObject *arg0);
void func_150BE210(PlacedObject *arg0);
void func_1511617C(PlacedObject *arg0);
void func_1511AF30(PlacedObject *arg0);
void func_15116110(PlacedObject *arg0);
void func_1511898C(PlacedObject *arg0);
void func_1511529C(PlacedObject *arg0);
void func_150BE2E8(PlacedObject *arg0);
void func_151151FC(PlacedObject *arg0);
void func_15182C5C(PlacedObject *water);
void func_151163C0(PlacedObject *object);
void func_150EA944(PlacedObject *arg0);
void func_1511D9E4(Game1483E0Mesh *arg0);
void func_1511F3E8(PlacedObject *arg0);
void func_1511F4D0(Game14C3F0Entry *arg0);
void func_1511F788(PlacedObject *arg0);
void func_1511F768(PlacedObject *arg0, struct127 *arg1);
void func_1511EF40(PlacedObject *arg0);
void func_1511EC50(PlacedObject *arg0);
void func_1511ED84(PlacedObject *arg0);
void func_1511E780(PlacedObject *arg0);
void func_151179BC(PlacedObject *arg0);
void func_15116924(PlacedObject *arg0);
void func_151177C0(PlacedObject *arg0);
void func_151169B4(void *arg0);
void func_15116D7C(f32 *arg0);
void func_15116EA4(Game143DE0Morph *arg0);
void func_151174A0(PlacedObject *arg0);
void func_15117F3C(Game144C70MotionState *arg0);
void func_151174C8(PlacedObject *arg0);
void func_1511896C(PlacedObject *arg0);
void func_15118F24(PlacedObject *arg0);
void func_15119938(Game144C70VertexState *arg0);
void func_1511F92C(PlacedObject *arg0);
void func_150F33B0(Game120860Flags *arg0);
void func_150E05F8(PlacedObject *arg0);
void func_150C7D7C(PlacedObject *arg0);

/* The update and contact callbacks of each kind of placed object, and whether contact is tested for all actors. */
PlacedObjectBehavior D_80088C90[89] = {
    { NULL, NULL, 0 },
    { func_150BFA7C, func_15117D3C, 0 },
    { func_150BFA7C, NULL, 0 },
    { func_1511B07C, func_151193AC, 0 },
    { func_1511515C, NULL, 0 },
    { func_15115F68, func_15115EDC, 0 },
    { func_151152A8, NULL, 0 },
    { func_15115368, NULL, 0 },
    { (void (*)(PlacedObject *))func_150BF760, NULL, 0 },
    { (void (*)(PlacedObject *))func_150BF21C, NULL, 0 },
    { func_1511BA24, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511BDF4, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511BEBC, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511B7D4, NULL, 0 },
    { func_1511C548, NULL, 0 },
    { NULL, NULL, 0 },
    { func_15119FC0, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511C638, NULL, 0 },
    { NULL, NULL, 1 },
    { (void (*)(PlacedObject *))func_1511CB44, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511D394, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511D7BC, NULL, 0 },
    { func_151150B0, NULL, 0 },
    { func_15117770, NULL, 0 },
    { (void (*)(PlacedObject *))func_150DE458, NULL, 0 },
    { func_1511A6FC, NULL, 0 },
    { (void (*)(PlacedObject *))func_150C7C90, NULL, 0 },
    { func_150C7870, NULL, 0 },
    { func_151155C0, NULL, 0 },
    { func_1511575C, NULL, 0 },
    { func_150C78E0, NULL, 0 },
    { func_150C7930, NULL, 0 },
    { func_150C7968, NULL, 0 },
    { func_151162D4, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511A838, NULL, 0 },
    { NULL, NULL, 0 },
    { func_150C4D20, NULL, 0 },
    { (void (*)(PlacedObject *))func_150C4E9C, NULL, 0 },
    { func_151193F4, NULL, 0 },
    { func_1511DBC4, NULL, 0 },
    { func_1511DF6C, NULL, 0 },
    { func_1511A738, NULL, 0 },
    { func_151174F0, NULL, 0 },
    { func_15116984, func_15116930, 0 },
    { func_150EB614, NULL, 0 },
    { func_150DFCA8, NULL, 0 },
    { (void (*)(PlacedObject *))func_1510AA44, NULL, 0 },
    { func_1510ADD8, NULL, 0 },
    { func_150DE6D8, NULL, 0 },
    { func_150CF0A0, NULL, 0 },
    { func_150BE210, NULL, 0 },
    { func_1511617C, NULL, 0 },
    { func_1511AF30, NULL, 0 },
    { func_15116110, NULL, 0 },
    { func_1511898C, func_151193AC, 0 },
    { func_1511529C, NULL, 0 },
    { func_150BE2E8, NULL, 0 },
    { func_151151FC, NULL, 0 },
    { func_15182C5C, NULL, 1 },
    { func_151163C0, NULL, 0 },
    { func_150EA944, NULL, 0 },
    { func_1511F31C, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511D9E4, NULL, 0 },
    { func_1511F3E8, NULL, 0 },
    { (void (*)(PlacedObject *))func_1511F4D0, NULL, 0 },
    { func_1511F788, func_1511F768, 0 },
    { func_1511EF40, NULL, 0 },
    { func_1511EC50, NULL, 0 },
    { func_1511ED84, NULL, 0 },
    { func_1511E780, NULL, 0 },
    { func_151179BC, NULL, 0 },
    { func_15116924, NULL, 0 },
    { func_151177C0, func_15117D3C, 0 },
    { func_151150BC, NULL, 0 },
    { (void (*)(PlacedObject *))func_151169B4, NULL, 0 },
    { (void (*)(PlacedObject *))func_15116D7C, NULL, 0 },
    { (void (*)(PlacedObject *))func_15116EA4, NULL, 0 },
    { func_151174A0, NULL, 0 },
    { (void (*)(PlacedObject *))func_15117F3C, NULL, 0 },
    { func_151174C8, NULL, 0 },
    { func_1511896C, func_151193AC, 0 },
    { func_15118F24, func_151193AC, 0 },
    { (void (*)(PlacedObject *))func_15119938, NULL, 1 },
    { func_1511F92C, NULL, 0 },
    { (void (*)(PlacedObject *))func_150F33B0, NULL, 0 },
    { func_150E05F8, NULL, 0 },
    { func_150C7D7C, NULL, 0 },
    { NULL, NULL, 0 }, /* 87: beyond the largest id in the data; by fit */
    { NULL, NULL, 0 }, /* 88: by fit */
};
