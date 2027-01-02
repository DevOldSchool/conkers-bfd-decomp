#include "types.h"
#include <PR/os_cont.h>
#include <PR/os_pfs.h>
#include <PR/os_message.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/system/controller_rumble_and_saves.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_controller_io_group.md
 */

u64 __ll_mul(u64, u64);
u64 __ull_div(u64, u64);
s32 osSetTimer(void *, u64, u64, void *, void *);
void rumble_start(u8, f32, f32);

void controllers_schedule_read(void) {
    u64 delayTicks;

    if (gControllerReadReady != 0) {
        delayTicks = __ll_mul(25ULL, osClockRate);
        delayTicks = __ull_div(delayTicks, 1000000ULL);
        osSetTimer(gControllerReadTimer, delayTicks, 0ULL, &gSchedulerQueue, (void *)6);
        gControllerReadReady = 0;
    }
}
s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
void osContGetReadData(OSContPad *);
void save_process_request(void);
void demo_read_input(void);
/* SDK message queue and per-channel Pak records; see PR/os_message.h and PR/os_pfs.h. */
/* SDK OSContPad: a six-byte record, four controller channels. */

OSContPad **controller_read(void) {
    s32 channel;
    s32 playerCount;
    s32 mode;
    // RULE-EXCEPTION: same-role reuse (controller index), i also holds the mapped pad number, which keeps $a1 (0x1501BD7C) out of every range of the later loops except their loop-end address; a separate physical scores 3615
    s32 i;
    OSContPad pads[4];
    // RULE-EXCEPTION: variable reuse, value holds the button word and then stick Y, both in $v1 (0x1501BE24/0x1501BE84, 0x1501BF40/0x1501BFA4); a separate y in both loops scores 525 (button moves to $v0), a separate y in only one of them also matches
    s32 value;
    s8 x;

    for (i = 0; i < 4; i++) {
        gControllerPrevious[i] = gControllerPads[i].button;
    }
    osRecvMesg(&gSerialQueue, &gControllerReadMessage, 1);
    osContGetReadData(pads);
    save_process_request();
    gControllerReadReady = 1;
    gControllerConnectedMask = 0;
    for (i = 0; i < 4; i++) {
        if (pads[i].errno != 0) {
            pads[i].button = 0;
            pads[i].stick_x = 0;
            pads[i].stick_y = 0;
        } else {
            gControllerConnectedMask |= 1 << i;
        }
    }
    playerCount = (gLevel != LEVEL_FRONTEND) ? gPlayerCount : 4;
    for (channel = 0; channel < 4; channel++) {
        i = gPlayerPads[channel];
        if (i < 4 && channel < playerCount) {
            gControllerPads[channel].button = pads[i].button;
            gControllerPads[channel].stick_x = pads[i].stick_x;
            gControllerPads[channel].stick_y = pads[i].stick_y;
            gControllerPads[channel].button |= gPadExtraButtons[i];
            gPadExtraButtons[i] = 0;
        } else {
            gControllerPads[channel].button = 0;
            gControllerPads[channel].stick_x = 0;
            gControllerPads[channel].stick_y = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        value = gControllerPads[i].button;
        x = gControllerPads[i].stick_x;
        gPlayerPadPressed[i] = ~gPlayerPadHeld[i] & value;
        gPlayerPadState[i].button = value;
        gPlayerPadHeld[i] = value;
        if ((x < 0 ? -x : x) >= 8) {
            gPlayerPadState[i].stick_x = x - (x < 0 ? -1 : 1) * 7;
        } else {
            gPlayerPadState[i].stick_x = 0;
        }
        value = gControllerPads[i].stick_y;
        if ((value < 0 ? -value : value) >= 8) {
            gPlayerPadState[i].stick_y = value - (value < 0 ? -1 : 1) * 7;
        } else {
            gPlayerPadState[i].stick_y = 0;
        }
    }
    if (gMenuScreen == 2 || gMenuScreenPrevious == 2) {
        mode = 1;
        demo_read_input();
    } else {
        mode = 0;
    }
    for (i = 0; i < 4; i++) {
        value = gControllerPads[i].button;
        gControllerPressed[i] = ~gControllerHeld[i] & value;
        gControllerHeld[i] = value;
        if (mode == 0) {
            x = gControllerPads[i].stick_x;
            if ((x < 0 ? -x : x) >= 8) {
                gControllerPads[i].stick_x = x - (x < 0 ? -1 : 1) * 7;
            } else {
                gControllerPads[i].stick_x = 0;
            }
            value = gControllerPads[i].stick_y;
            if ((value < 0 ? -value : value) >= 8) {
                gControllerPads[i].stick_y = value - (value < 0 ? -1 : 1) * 7;
            } else {
                gControllerPads[i].stick_y = 0;
            }
        }
    }
    return gControllerPadPointers;
}

void rumble_start_level(u8 player, u8 level) {
    f32 offset;
    f32 onTime;
    f32 offTime;

    if (level > 8) {
        level = 8;
    }
    if (level == 8) {
        onTime = 20.0f;
        offTime = 0.0f;
    } else if (level == 0) {
        onTime = 0.0f;
        offTime = 99.0f;
    } else {
        offset = ((f32)level - 1.0f) * 0.16666667f * 5.0f;
        onTime = offset + 2.0f;
        offTime = 7.0f - offset;
    }
    rumble_start(player, onTime, offTime);
}

void rumble_start(u8 player, f32 onTime, f32 offTime) {
    u8 channel;

    channel = gPlayerPads[player];
    if ((channel < 4) && (gRumbleConnected[channel] != 0)) {
        gRumbleActive[channel] = 1;
        gRumbleTimer[channel] = 0.0f;
        gRumbleOnTime[channel] = onTime;
        gRumbleOffTime[channel] = offTime;
        gRumblePeriod[channel] = onTime + offTime;
    }
}

void rumble_stop(u8 player) {
    u8 channel = gPlayerPads[player];

    if ((s32)channel < 4) {
        gRumbleActive[channel] = 0;
    }
}
s32 osMotorInit(OSMesgQueue *, OSPfs *, s32);
s32 osMotorStop(OSPfs *);
s32 osMotorStart(OSPfs *);

void rumble_update(void) {
    s32 channel;
    u8 enabled;

    for (channel = 0; channel < 4; channel++) {
        if (gRumbleProbe != 0) {
            if (osMotorInit(&gSerialQueue, &gRumblePaks[channel], channel) == 0) {
                if (gRumbleConnected[channel] == 0) {
                    gRumbleConnected[channel] = 1;
                    gRumbleActive[channel] = 0;
                    gRumblePreviousActive[channel] = 0;
                    gRumbleMotorOn[channel] = 0;
                    gRumbleTimer[channel] = 0.0f;
                    gRumbleOnTime[channel] = 1.0f;
                    gRumbleOffTime[channel] = 1.0f;
                    gRumblePeriod[channel] = 2.0f;
                    osMotorStop(&gRumblePaks[channel]);
                }
            } else {
                gRumbleConnected[channel] = 0;
            }
        }
        if (gRumbleConnected[channel] != 0) {
            if (gPauseStarted != 0 || gRumbleStopRequested != 0) {
                osMotorInit(&gSerialQueue, &gRumblePaks[channel], channel);
                osMotorStop(&gRumblePaks[channel]);
                gRumbleMotorOn[channel] = 0;
                gRumbleActive[channel] = 0;
            }
            if (gPauseRequested == 0 && gPaused == 0 && gPauseEndFrames == 0 &&
                gPauseStarted == 0 && gRumbleStopRequested == 0) {
                switch (gRumbleActive[channel]) {
                case 0:
                    if (gRumblePreviousActive[channel] == 1) {
                        osMotorInit(&gSerialQueue, &gRumblePaks[channel], channel);
                        osMotorStop(&gRumblePaks[channel]);
                        gRumbleMotorOn[channel] = 0;
                    }
                    break;
                case 1:
                    gRumbleTimer[channel] += gFrameTimeStep;
                    while (gRumblePeriod[channel] < gRumbleTimer[channel]) {
                        gRumbleTimer[channel] -= gRumblePeriod[channel];
                    }
                    enabled = (gRumbleOnTime[channel] <= gRumbleTimer[channel]) ? 0 : 1;
                    if (enabled != 0) {
                        if (gRumbleMotorOn[channel] == 0) {
                            osMotorStart(&gRumblePaks[channel]);
                        }
                    } else if (gRumbleMotorOn[channel] == 1) {
                        osMotorStop(&gRumblePaks[channel]);
                    }
                    gRumbleMotorOn[channel] = enabled;
                    break;
                }
            }
            gRumblePreviousActive[channel] = gRumbleActive[channel];
        }
    }
    gRumbleProbe = 0;
    gPauseStarted = 0;
    gRumbleStopRequested = 0;
}

void rumble_stop(u8);

void rumble_stop_all(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        rumble_stop(i);
    }
}
void memory_free(s32);
void save_start_new_game(void);
void match_settings_reset(void);
s32 eeprom_write_poll(s32);
void save_load_record(s32);
void save_write_slot(s32);
void save_erase_slot(s32);
void match_settings_load(void);
void match_settings_save(void);
void options_load(void);
void options_save(void);
u8 osEepromProbe(OSMesgQueue *);

void save_process_request(void) {
    eeprom_write_poll(0);
    if (gSaveRequest != 0) {
        if (gEepromProbeResult != 2) {
            gEepromProbeResult = osEepromProbe(&gSerialQueue);
        }
        if (gEepromProbeResult != 2) {
            s32 count;

            // RULE-EXCEPTION: empty switch, the reference dispatches cases 1-7 through jtbl_80096964_game (0x1501C5E0..0x1501C5FC), all seven words 0x1501C604; without it scores 1035
            switch (gSaveRequest) {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 6:
                case 7:
                    break;
            }
            // RULE-EXCEPTION: loop form, the reference keeps the blez pre-test on the constant 19 (0x1501C608 blez $v0); a while (count > 0) loop scores 670
            count = 19;
            while (1) {
                if (count <= 0) {
                    break;
                }
                count--;
            }
            if (gSaveRequest == 1) {
                save_start_new_game();
            } else if (gSaveRequest == 4) {
                match_settings_reset();
            }
            gSaveRequest = 0;
        } else {
            switch (gSaveRequest) {
                case 1:
                    save_load_record(gSaveRequestSlot);
                    break;
                case 2:
                    save_write_slot(gSaveRequestSlot);
                    break;
                case 3:
                    save_erase_slot(gSaveRequestSlot);
                    break;
                case 4:
                    match_settings_load();
                    break;
                case 5:
                    match_settings_save();
                    break;
                case 6:
                    options_load();
                    break;
                case 7:
                    options_save();
                    break;
            }
            gSaveRequest = 0;
            if (gCutsceneCounts != NULL) {
                memory_free((s32)(gCutsceneCounts - 8));
                gCutsceneCounts = NULL;
            }
        }
    }
}

/*
 * This unit's .data section, 0x80084060-0x80084069 plus end-of-object padding to 0x80084070.
 * gPlayerPads is also used by wall_mark_and_spray, rumble_effects and menu_and_match_flow.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gPlayerPads[4] = { 0, 1, 2, 3 };
u8 gControllerReadReady = 1;
u8 gEepromProbeResult = 3;
