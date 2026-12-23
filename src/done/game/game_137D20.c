#include "types.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_137D20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_table_runs.md
 */

void func_1510A870(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    u8 *temp_v0;
    s32 temp_v1;

    temp_v0 = (u8 *)(arg0 + 1);
    if (arg2 == 0x2D) {
        temp_v1 = arg1->subject.address;
        if (temp_v1 == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = arg1->unk_04.address;
            *(u8 *)((u8 *)temp_v0 + 4) = arg1->unk_09;
            return;
        }
        if (arg1->unk_04.address == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = temp_v1;
            *(u8 *)((u8 *)temp_v0 + 4) = arg1->unk_08;
        }
    }
}
void func_1510A8CC(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    u8 *temp_v0;

    temp_v0 = (u8 *)(arg0 + 1);
    if (arg2 == 0x2D) {
        if (arg1->subject.address == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = arg1->unk_04.address;
            *(u8 *)(temp_v0 + 4) = arg1->unk_09;
        } else if (arg1->unk_04.address == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = arg1->subject.address;
            *(u8 *)(temp_v0 + 4) = arg1->unk_08;
        }
    }
}
