#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/system/controller_init.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
void osSetEventMesg(OSEvent, OSMesgQueue *, OSMesg);
void serial_after_pad_setup_noop(void);

void serial_init(void) {
    osCreateMesgQueue(&gSerialQueue, gSerialMessages, 8);
    osSetEventMesg(5, &gSerialQueue, gSerialEventMessage);
    gControllerPadPointers[0] = gControllerPads;
    gControllerPadPointers[1] = &gControllerPadChannel1;
    gControllerPadPointers[2] = &gControllerPadChannel2;
    gControllerPadPointers[3] = &gControllerPadChannel3;
    serial_after_pad_setup_noop();
}
/* SDK controller status and Pak storage, four independent channel lanes. */
s32 osContInit(OSMesgQueue *, u8 *, OSContStatus *);
s32 osPfsInit_runtime(OSMesgQueue *, OSPfs *, s32);
s32 osMotorInit(OSMesgQueue *, OSPfs *, s32);
s32 osMotorStop(OSPfs *);

void controller_init(void) {
    s32 channel;
    s32 result;
    u8 present;

    while (osContInit(&gSerialQueue, &present, gControllerStatus) != 0) {
    }
    gControllerCount = 0;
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
            if (!(gControllerStatus[channel].errno & 8)) {
                gControllerConnectedMask |= 1 << channel;
                gControllerCount++;
                if ((gControllerStatus[channel].type & 4) && (gControllerStatus[channel].status & 1)) {
                    result = osPfsInit_runtime(&gSerialQueue, &gRumblePaks[channel], channel);
                    if (result == 10 || result == 11) {
                        if (osMotorInit(&gSerialQueue, &gRumblePaks[channel], channel) == 0) {
                            gRumbleConnected[channel] = 1;
                            osMotorStop(&gRumblePaks[channel]);
                        }
                    }
                }
            }
        }
    }
    gControllersInitialized = 1;
}
