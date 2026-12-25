#include "types.h"
#include "globals.h"
#include "game_mp3.h"

/*
 * Reviewed source unit: src/game/game_43620.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void func_100226F0(void *, s32);
s32 func_10012844(s32, s32, s32, s32, s32);
void func_151F3C34(void *, s16, s32);
extern void func_151F3C4C(void);

void func_15016170(s32 arg0) {
    func_100226F0(&D_800E0D80, sizeof(D_800E0D80));
    D_800E0D80.em_state = (void *)func_10012844(0, 0, arg0, 1, 0x50);
    D_800E0D80.var8009c3d4[0] = (void *)func_10012844(0, 0, arg0, 1, 0x440);
    D_800E0D80.filter.stateLeft = (void *)func_10012844(0, 0, arg0, 1, 8);
    D_800E0D80.em_pan = 0x40;
    D_800E0D80.targetpan = 0x40;
    D_800E0D80.state = 0;
    D_800E0D80.currentvol = 0x7FFF;
    D_800E0D80.unk_9A = 0;
    D_800E0D80.filter.amount = 0;
    D_800E0D80.filter.frequency = 0;
    D_800E0D80.currentpan = D_800E0D80.targetpan;
    D_800E0D80.em_volume = 0x7FFF;
    D_800E0D80.em_cvolL = (s16)((D_8002BC10[D_800E0D80.em_pan] * D_800E0D80.em_volume) >> 15);
    D_800E0D80.em_cvolR = (s16)((D_8002BC10[0x7F - D_800E0D80.em_pan] * D_800E0D80.em_volume) >> 15);
    D_800E0D80.em_first = 1;
    D_800E0D80.em_dryamt = 0x7FFC;
    D_800E0D80.em_wetamt = 0;
    func_151F3C34(&func_151F3C4C, D_800E0D80.em_volume, 0x40);
}
