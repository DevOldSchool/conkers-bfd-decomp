#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_20A3A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

u64 func_10026968(u64, u64);
u64 func_10026868(u64, u64);
s32 func_10024A40(void *, u64, u64, void *, void *);
s32 func_151DCFD8(s32);

s32 func_151DCEF0(OSMesgQueue *arg0, u8 arg1, s32 arg2, s32 arg3) {
    u64 value;

    if (func_151DCFD8(1) != 0) {
        do {
        } while (func_151DCFD8(1) != 0);
    }
    D_800E0A20 = arg0;
    D_800E0A24 = arg1;
    D_800E0A28 = arg2;
    D_800E0A2C = arg3;
    value = func_10026968(12000ULL, osClockRate);
    value = func_10026868(value, 1000000ULL);
    return func_10024A40(&__osEepromTimer, value, 0ULL, &__osEepromTimerQ, &__osEepromTimerMsg);
}
s32 func_10023440(u8 *, s32, s32);
s32 func_151DD4E0(OSMesgQueue *, u8, u8 *);

s32 func_151DCFD8(s32 arg0) {
    u64 value;

    if (D_800E0A20 == 0) {
        return 0;
    }
    if (func_10023440(&__osEepromTimerQ, 0, arg0) != -1) {
        if (D_800E0A2C <= 0) {
            D_800E0A20 = 0;
            D_800E0A2C = 0;
            return 0;
        }
        if (func_151DD4E0(D_800E0A20, D_800E0A24, (u8 *)D_800E0A28) != 0) {
            D_800E0A20 = 0;
            D_800E0A2C = 0;
            return 0;
        }
        D_800E0A2C -= 8;
        D_800E0A24++;
        D_800E0A28 += 8;
        value = func_10026968(12000ULL, osClockRate);
        value = func_10026868(value, 1000000ULL);
        func_10024A40(&__osEepromTimer, value, 0ULL, &__osEepromTimerQ, &__osEepromTimerMsg);
        return 1;
    }
    return 0;
}
