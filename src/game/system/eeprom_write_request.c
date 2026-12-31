#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/system/eeprom_write_request.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_loader_transfer_emission_groups.md
 */

u64 __ll_mul(u64, u64);
u64 __ull_div(u64, u64);
s32 osSetTimer(void *, u64, u64, void *, void *);
s32 eeprom_write_poll(s32);

s32 eeprom_write_start(OSMesgQueue *arg0, u8 arg1, s32 arg2, s32 arg3) {
    u64 value;

    if (eeprom_write_poll(1) != 0) {
        do {
        } while (eeprom_write_poll(1) != 0);
    }
    gEepromWriteQueue = arg0;
    gEepromWriteAddress = arg1;
    gEepromWriteData = arg2;
    gEepromWriteRemaining = arg3;
    value = __ll_mul(12000ULL, osClockRate);
    value = __ull_div(value, 1000000ULL);
    return osSetTimer(&__osEepromTimer, value, 0ULL, &__osEepromTimerQ, &__osEepromTimerMsg);
}
s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
s32 osEepromWrite(OSMesgQueue *, u8, u8 *);

s32 eeprom_write_poll(s32 arg0) {
    u64 value;

    if (gEepromWriteQueue == 0) {
        return 0;
    }
    if (osRecvMesg(&__osEepromTimerQ, 0, arg0) != -1) {
        if (gEepromWriteRemaining <= 0) {
            gEepromWriteQueue = 0;
            gEepromWriteRemaining = 0;
            return 0;
        }
        if (osEepromWrite(gEepromWriteQueue, gEepromWriteAddress, (u8 *)gEepromWriteData) != 0) {
            gEepromWriteQueue = 0;
            gEepromWriteRemaining = 0;
            return 0;
        }
        gEepromWriteRemaining -= 8;
        gEepromWriteAddress++;
        gEepromWriteData += 8;
        value = __ll_mul(12000ULL, osClockRate);
        value = __ull_div(value, 1000000ULL);
        osSetTimer(&__osEepromTimer, value, 0ULL, &__osEepromTimerQ, &__osEepromTimerMsg);
        return 1;
    }
    return 0;
}
