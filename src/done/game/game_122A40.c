#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_122A40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */


/* The moving picture of func_15169968 as callbacks 9 and 10 of D_8008CA20 use it. */
typedef struct Game122A40Picture {
    u8 unk_00[0x18];
    s32 unk_18;             // two times: fade in (high half), fade out
    s32 unk_1C;             // high half and low half: also times
    u8 unk_20[4];
    s16 time;
    u8 unk_26[0x12];
    s16 unk_38;
    s16 unk_3A;
    u8 unk_3C[9];
    u8 alpha;
} Game122A40Picture;

void func_150F5590(void *arg0) {
    s32 temp_v0;

    temp_v0 = 0x1000 - (((Game122A40Picture *)arg0)->time * 4);
    ((Game122A40Picture *)arg0)->unk_38 = (s16) temp_v0;
    ((Game122A40Picture *)arg0)->unk_3A = (s16) ((Game122A40Picture *)arg0)->unk_38;
    func_150F55C8(arg0);
}
void func_150F55C8(void *arg0) {
    s32 lo1C;
    s32 hi18;
    s32 lo18;
    s32 hi1C;
    s32 diff;

    lo1C = ((Game122A40Picture *)arg0)->unk_1C & 0xFFFF;
    hi18 = ((Game122A40Picture *)arg0)->unk_18 >> 16;
    lo18 = ((Game122A40Picture *)arg0)->unk_18 & 0xFFFF;
    hi1C = ((Game122A40Picture *)arg0)->unk_1C >> 16;
    diff = lo1C - hi18;
    if (diff < ((Game122A40Picture *)arg0)->time) {
        ((Game122A40Picture *)arg0)->alpha = ((lo1C - ((Game122A40Picture *)arg0)->time) * 0xFF) / hi18;
        return;
    }
    if (diff - lo18 < ((Game122A40Picture *)arg0)->time) {
        ((Game122A40Picture *)arg0)->alpha = 0xFF;
        return;
    }
    ((Game122A40Picture *)arg0)->alpha = (((Game122A40Picture *)arg0)->time * 0xFF) / hi1C;
}
void func_150F568C(s32 arg0) {
    func_15179008(0);
}
