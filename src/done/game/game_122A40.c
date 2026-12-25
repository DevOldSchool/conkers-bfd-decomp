#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_122A40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */


void func_150F5590(void *arg0) {
    s32 temp_v0;

    temp_v0 = 0x1000 - (((Game196DB0RenderEffect *)arg0)->timer * 4);
    ((Game196DB0RenderEffect *)arg0)->width = (s16) temp_v0;
    ((Game196DB0RenderEffect *)arg0)->height = (s16) ((Game196DB0RenderEffect *)arg0)->width;
    func_150F55C8(arg0);
}
void func_150F55C8(void *arg0) {
    s32 lo1C;
    s32 hi18;
    s32 lo18;
    s32 hi1C;
    s32 diff;

    lo1C = ((Game196DB0RenderEffect *)arg0)->own.words[1] & 0xFFFF;
    hi18 = ((Game196DB0RenderEffect *)arg0)->own.words[0] >> 16;
    lo18 = ((Game196DB0RenderEffect *)arg0)->own.words[0] & 0xFFFF;
    hi1C = ((Game196DB0RenderEffect *)arg0)->own.words[1] >> 16;
    diff = lo1C - hi18;
    if (diff < ((Game196DB0RenderEffect *)arg0)->timer) {
        ((Game196DB0RenderEffect *)arg0)->alpha = ((lo1C - ((Game196DB0RenderEffect *)arg0)->timer) * 0xFF) / hi18;
        return;
    }
    if (diff - lo18 < ((Game196DB0RenderEffect *)arg0)->timer) {
        ((Game196DB0RenderEffect *)arg0)->alpha = 0xFF;
        return;
    }
    ((Game196DB0RenderEffect *)arg0)->alpha = (((Game196DB0RenderEffect *)arg0)->timer * 0xFF) / hi1C;
}
void level_w5_throne_room_update(s32 arg0) {
    func_15179008(0);
}
