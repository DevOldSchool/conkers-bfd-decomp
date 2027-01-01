#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/lighting/canyon_lights.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_internal_call_callback_clusters.md
 */

extern void canyon_clear_light_pair(u8 arg0, s32 arg1);

void canyon_lock_clear_lights(s32 timer) {
    u8 i;

    for (i = 0; i < 4; i++) {
        canyon_clear_light_pair(i, 1);
    }
}
void flare_beams_send_event(u8, u8);

void canyon_clear_light_pair(u8 pairIndex, s32 unused) {
    // RULE-EXCEPTION: copy local (user ruling 2026-12-24): the ROM scales the index once
    // (`andi $a3,$a0,0xFF; sll $v0,$a3,2`) and keeps $v0 over the first call at 0x18($sp). The plain form
    // `gCanyonLightSelectors[pairIndex]` gives the same instructions with that slot at 0x1C($sp), so two words differ
    // (0x150DEC4C and 0x150DEC5C); with this local the slot is the ROM's. The older form reached the lists
    // through one-byte element names (D_800A0D0B and D_800A0D2B, the low byte of each word) and a local that
    // held pairIndex * 4.
    s32 index = pairIndex;

    light_effect_send_event(gCanyonLightSelectors[index], 0x22, 0);
    flare_beams_send_event(gCanyonFlareSelectors[index], 0x22);
}
