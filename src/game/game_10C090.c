#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_10C090.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

extern void func_150DEC28(u8 arg0, s32 arg1);

void func_150DEBE0(s32 arg0) {
    u8 i;

    for (i = 0; i < 4; i++) {
        func_150DEC28(i, 1);
    }
}
void flare_beams_send_event(u8, u8);

void func_150DEC28(u8 arg0, s32 arg1) {
    // RULE-EXCEPTION: copy local (user ruling 2026-12-24): the ROM scales the index once
    // (`andi $a3,$a0,0xFF; sll $v0,$a3,2`) and keeps $v0 over the first call at 0x18($sp). The plain form
    // `D_800A0D08[arg0]` gives the same instructions with that slot at 0x1C($sp), so two words differ
    // (0x150DEC4C and 0x150DEC5C); with this local the slot is the ROM's. The older form reached the lists
    // through one-byte element names (D_800A0D0B and D_800A0D2B, the low byte of each word) and a local that
    // held arg0 * 4.
    s32 index = arg0;

    light_effect_send_event(D_800A0D08[index], 0x22, 0);
    flare_beams_send_event(D_800A0D28[index], 0x22);
}
