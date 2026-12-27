#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_33660.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void func_10023790(OSMesgQueue *, void *, s32);
void func_100237C0(s32, OSMesgQueue *, s32);
void func_15007644(void);

void func_150061B0(void) {
    func_10023790(&gSerialQueue, D_800BE2D0, 8);
    func_100237C0(5, &gSerialQueue, D_800BE9E0);
    D_800BE730[0] = gControllerPads;
    D_800BE730[1] = &D_800BE74E;
    D_800BE730[2] = &D_800BE754;
    D_800BE730[3] = &D_800BE75A;
    func_15007644();
}
/* SDK controller status and Pak storage, four independent channel lanes. */
s32 osContInit(OSMesgQueue *, u8 *, OSContStatus *);
s32 func_10027660(OSMesgQueue *, OSPfs *, s32);
s32 func_100057E0(OSMesgQueue *, OSPfs *, s32);
s32 func_10005570(OSPfs *);

void controller_init(void) {
    s32 channel;
    s32 result;
    u8 present;

    while (osContInit(&gSerialQueue, &present, D_800BE2C0) != 0) {
    }
    D_800BE72C = 0;
    for (channel = 0; channel != 4; channel++) {
        gRumbleConnected[channel] = 0;
        gRumbleActive[channel] = 0;
        gRumblePreviousActive[channel] = 0;
        gRumbleMotorOn[channel] = 0;
        gRumbleTimer[channel] = 0.0f;
        gRumbleOnTime[channel] = 1.0f;
        gRumbleOffTime[channel] = 1.0f;
        gRumblePeriod[channel] = gRumbleOnTime[channel] + gRumbleOffTime[channel];
        gPadExtraButtons[channel] = 0;
        if (present & (1 << channel)) {
            if (!(D_800BE2C0[channel].errno & 8)) {
                gControllerConnectedMask |= 1 << channel;
                D_800BE72C++;
                if ((D_800BE2C0[channel].type & 4) && (D_800BE2C0[channel].status & 1)) {
                    result = func_10027660(&gSerialQueue, &gRumblePaks[channel], channel);
                    if (result == 10 || result == 11) {
                        if (func_100057E0(&gSerialQueue, &gRumblePaks[channel], channel) == 0) {
                            gRumbleConnected[channel] = 1;
                            func_10005570(&gRumblePaks[channel]);
                        }
                    }
                }
            }
        }
    }
    D_8002AAE4 = 1;
}
