#include "types.h"
#include <PR/os_cont.h>
#include <PR/os_pfs.h>
#include <PR/os_message.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_48FD0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_controller_io_group.md
 */

u64 __ll_mul(u64, u64);
u64 __ull_div(u64, u64);
s32 osSetTimer(void *, u64, u64, void *, void *);
void func_1501C0F0(u8, f32, f32);

void func_1501BB20(void) {
    u64 temp_ret;

    if (D_80084064 != 0) {
        temp_ret = __ll_mul(25ULL, osClockRate);
        temp_ret = __ull_div(temp_ret, 1000000ULL);
        osSetTimer(D_800BE6E0, temp_ret, 0ULL, &gSchedulerQueue, (void *)6);
        D_80084064 = 0;
    }
}
s32 func_10023440(OSMesgQueue *, OSMesg *, s32);
void osContGetReadData(OSContPad *);
void save_process_request(void);
void func_151DD8C0(void);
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
    func_10023440(&gSerialQueue, &D_800BE990, 1);
    osContGetReadData(pads);
    save_process_request();
    D_80084064 = 1;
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
            gControllerPads[channel].button |= D_800BE720[i];
            D_800BE720[i] = 0;
        } else {
            gControllerPads[channel].button = 0;
            gControllerPads[channel].stick_x = 0;
            gControllerPads[channel].stick_y = 0;
        }
    }
    for (i = 0; i < 4; i++) {
        value = gControllerPads[i].button;
        x = gControllerPads[i].stick_x;
        D_800BE930[i] = ~D_800BE708[i] & value;
        D_800BE918[i].button = value;
        D_800BE708[i] = value;
        if ((x < 0 ? -x : x) >= 8) {
            D_800BE918[i].stick_x = x - (x < 0 ? -1 : 1) * 7;
        } else {
            D_800BE918[i].stick_x = 0;
        }
        value = gControllerPads[i].stick_y;
        if ((value < 0 ? -value : value) >= 8) {
            D_800BE918[i].stick_y = value - (value < 0 ? -1 : 1) * 7;
        } else {
            D_800BE918[i].stick_y = 0;
        }
    }
    if (gMenuScreen == 2 || D_800E0B95 == 2) {
        mode = 1;
        func_151DD8C0();
    } else {
        mode = 0;
    }
    for (i = 0; i < 4; i++) {
        value = gControllerPads[i].button;
        gControllerPressed[i] = ~D_800BE700[i] & value;
        D_800BE700[i] = value;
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
    return D_800BE730;
}

void func_1501C010(u8 arg0, u8 arg1) {
    f32 offset;
    f32 first;
    f32 second;

    if (arg1 > 8) {
        arg1 = 8;
    }
    if (arg1 == 8) {
        first = 20.0f;
        second = 0.0f;
    } else if (arg1 == 0) {
        first = 0.0f;
        second = 99.0f;
    } else {
        offset = ((f32)arg1 - 1.0f) * 0.16666667f * 5.0f;
        first = offset + 2.0f;
        second = 7.0f - offset;
    }
    func_1501C0F0(arg0, first, second);
}

void func_1501C0F0(u8 arg0, f32 arg1, f32 arg2) {
    u8 temp_v0;

    temp_v0 = gPlayerPads[arg0];
    if ((temp_v0 < 4) && (D_800BE944[temp_v0] != 0)) {
        D_800BE93C[temp_v0] = 1;
        D_800BE950[temp_v0] = 0.0f;
        D_800BE960[temp_v0] = arg1;
        D_800BE970[temp_v0] = arg2;
        D_800BE980[temp_v0] = arg1 + arg2;
    }
}

void func_1501C17C(u8 arg0) {
    u8 temp_v0 = gPlayerPads[arg0];

    if ((s32)temp_v0 < 4) {
        D_800BE93C[temp_v0] = 0;
    }
}
s32 func_100057E0(OSMesgQueue *, OSPfs *, s32);
s32 func_10005570(OSPfs *);
s32 func_100056A0(OSPfs *);

void rumble_update(void) {
    s32 channel;
    u8 enabled;

    for (channel = 0; channel < 4; channel++) {
        if (D_800BE938 != 0) {
            if (func_100057E0(&gSerialQueue, &D_800BE760[channel], channel) == 0) {
                if (D_800BE944[channel] == 0) {
                    D_800BE944[channel] = 1;
                    D_800BE93C[channel] = 0;
                    D_800BE940[channel] = 0;
                    D_800BE948[channel] = 0;
                    D_800BE950[channel] = 0.0f;
                    D_800BE960[channel] = 1.0f;
                    D_800BE970[channel] = 1.0f;
                    D_800BE980[channel] = 2.0f;
                    func_10005570(&D_800BE760[channel]);
                }
            } else {
                D_800BE944[channel] = 0;
            }
        }
        if (D_800BE944[channel] != 0) {
            if (D_800BEAC3 != 0 || D_800E0A00 != 0) {
                func_100057E0(&gSerialQueue, &D_800BE760[channel], channel);
                func_10005570(&D_800BE760[channel]);
                D_800BE948[channel] = 0;
                D_800BE93C[channel] = 0;
            }
            if (gPauseRequested == 0 && gPaused == 0 && D_800BEAC2 == 0 &&
                D_800BEAC3 == 0 && D_800E0A00 == 0) {
                switch (D_800BE93C[channel]) {
                case 0:
                    if (D_800BE940[channel] == 1) {
                        func_100057E0(&gSerialQueue, &D_800BE760[channel], channel);
                        func_10005570(&D_800BE760[channel]);
                        D_800BE948[channel] = 0;
                    }
                    break;
                case 1:
                    D_800BE950[channel] += gFrameTimeStep;
                    while (D_800BE980[channel] < D_800BE950[channel]) {
                        D_800BE950[channel] -= D_800BE980[channel];
                    }
                    enabled = (D_800BE960[channel] <= D_800BE950[channel]) ? 0 : 1;
                    if (enabled != 0) {
                        if (D_800BE948[channel] == 0) {
                            func_100056A0(&D_800BE760[channel]);
                        }
                    } else if (D_800BE948[channel] == 1) {
                        func_10005570(&D_800BE760[channel]);
                    }
                    D_800BE948[channel] = enabled;
                    break;
                }
            }
            D_800BE940[channel] = D_800BE93C[channel];
        }
    }
    D_800BE938 = 0;
    D_800BEAC3 = 0;
    D_800E0A00 = 0;
}

void func_1501C17C(u8);

void func_1501C53C(void) {
    u8 i;

    for (i = 0; i < 4; i++) {
        func_1501C17C(i);
    }
}
void memory_free(s32);
void func_150064E0(void);
void func_15007168(void);
s32 eeprom_write_poll(s32);
void save_load_record(s8);
void save_write_slot(s32);
void func_1500707C(s8);
void func_1500727C(void);
void func_15007360(void);
void options_load(void);
void options_save(void);
u8 osEepromProbe(OSMesgQueue *);

void save_process_request(void) {
    eeprom_write_poll(0);
    if (gSaveRequest != 0) {
        if (D_80084068 != 2) {
            D_80084068 = osEepromProbe(&gSerialQueue);
        }
        if (D_80084068 != 2) {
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
                func_150064E0();
            } else if (gSaveRequest == 4) {
                func_15007168();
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
                    func_1500707C(gSaveRequestSlot);
                    break;
                case 4:
                    func_1500727C();
                    break;
                case 5:
                    func_15007360();
                    break;
                case 6:
                    options_load();
                    break;
                case 7:
                    options_save();
                    break;
            }
            gSaveRequest = 0;
            if (D_800BE3F0 != NULL) {
                memory_free((s32)(D_800BE3F0 - 8));
                D_800BE3F0 = NULL;
            }
        }
    }
}

/*
 * This unit's .data section, 0x80084060-0x80084069 plus end-of-object padding to 0x80084070.
 * gPlayerPads is also used by game_E7380, game_205C90 and game_20B0D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gPlayerPads[4] = { 0, 1, 2, 3 };
u8 D_80084064 = 1;
u8 D_80084068 = 3;
