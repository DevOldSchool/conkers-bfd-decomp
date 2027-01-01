#include "types.h"
#include "globals.h"
#include "game_mp3.h"

/*
 * Reviewed source unit: src/game/audio/mp3_playback_init.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_medium_single_function_units.md
 */

void bzero(void *, s32);
void *alHeapDBAlloc(u8 *, s32, ALHeap *, s32, s32);
void func_151F3C34(void *, s16, s32);
extern void func_151F3C4C(void);

void mp3_init_playback(ALHeap *heap) {
    bzero(&g_Mp3Vars, sizeof(g_Mp3Vars));
    g_Mp3Vars.em_state = alHeapDBAlloc(0, 0, heap, 1, 0x50);
    g_Mp3Vars.unk_74[0] = alHeapDBAlloc(0, 0, heap, 1, 0x440);
    g_Mp3Vars.filter.stateLeft = alHeapDBAlloc(0, 0, heap, 1, 8);
    g_Mp3Vars.em_pan = 0x40;
    g_Mp3Vars.targetpan = 0x40;
    g_Mp3Vars.state = 0;
    g_Mp3Vars.currentvol = 0x7FFF;
    g_Mp3Vars.unk_9A = 0;
    g_Mp3Vars.filter.amount = 0;
    g_Mp3Vars.filter.frequency = 0;
    g_Mp3Vars.currentpan = g_Mp3Vars.targetpan;
    g_Mp3Vars.em_volume = 0x7FFF;
    g_Mp3Vars.em_cvolL = (s16)((n_eqpower[g_Mp3Vars.em_pan] * g_Mp3Vars.em_volume) >> 15);
    g_Mp3Vars.em_cvolR = (s16)((n_eqpower[0x7F - g_Mp3Vars.em_pan] * g_Mp3Vars.em_volume) >> 15);
    g_Mp3Vars.em_first = 1;
    g_Mp3Vars.em_dryamt = 0x7FFC;
    g_Mp3Vars.em_wetamt = 0;
    func_151F3C34(&func_151F3C4C, g_Mp3Vars.em_volume, 0x40);
}
