#include "types.h"
#include "PR/os_message.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/system/save_slots_and_settings.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

extern void task_reset_all(void);

void save_start_new_game(void) {
    s32 index;
    u64 (*table)[69];

    task_reset_all();
    table = (u64 (*)[69])&gCutscenesWatched;
    index = 0;
    do {
        (*table)[index++] = 0;
    } while (index < 69);
    gCheckpointLevel = LEVEL_W5_THRONE_ROOM;
    gPlaySeconds = 0;
    gSaveNewGameMarker = 1;
}
void osWritebackDCacheAll(void);
s32 osEepromWrite(OSMesgQueue *, u8, u8 *);
typedef struct Game33990SaveBlock {
    u16 checksum;
    u8 data[0x7E];
} Game33990SaveBlock;

extern Game33990SaveBlock gSaveBuffer;
s8 gSaveCopySlots[4];

/* One 8-byte EEPROM block. */
typedef struct Game33990EepromBlock {
    u8 bytes[8];
} Game33990EepromBlock;

s32 eeprom_write_start(OSMesgQueue *, u8, u8 *, s32);
s32 asset_load(u32 *, s32, ...);
s32 player_get_stat(s16, s16);

void osInvalDCache(void *, s32);
void osWritebackDCache(void *, s32);
void player_set_stat(s16, s16, s32);
void osEepromLongRead(OSMesgQueue *, s32, s16 *, s32);

void save_load_record(s32 arg0) {
    u64 bit;
    u8 byte;
    s32 i;
    s32 j;
    s32 time;
    u8 mask;
    u8 *src;
    u8 bits;
    Game33990SaveBlock *save;
    u16 sum;
    s32 count;
    u8 slotIndex;
    s32 value;
    u8 saved[27];

    for (i = 0; i < 27; i++) {
        saved[i] = gTaskDoneBits[i];
    }
    if (gCutsceneCounts == NULL) {
        gCutsceneCounts = (u8 *)(asset_load(NULL, 1, 7) + 8);
    }
    save = &gSaveBuffer;
    osWritebackDCache(save, 0x80);
    osInvalDCache(save, 0x80);
    osEepromLongRead(&gSerialQueue, (arg0 * 16 + 4) & 0xFF, (s16 *)save, 0x80);
    src = (u8 *)save;
    sum = 0xCC;
    i = 2;
    do {
        sum += src[i] << (i & 3);
        i++;
    } while (i < 0x80);
    src += 2;
    if (gSaveBuffer.checksum != sum) {
        save_start_new_game();
        if (gSaveMostTasks >= 0 && gSaveScanning != 0) {
            for (i = 0; i < 27; i++) {
                gTaskDoneBits[i] = saved[i];
            }
        }
        if (arg0 * 16 + 4 == 0x34) {
            gSaveScanning = 0;
        }
        return;
    }
    slotIndex = *src++;
    value = *src++ << 24;
    value |= *src++ << 16;
    value |= *src++ << 8;
    value |= *src++;
    for (i = 0; i < 27; i++) {
        gTaskDoneBits[i] = *src++;
    }
    for (i = 0; i < 9; i++) {
        gKnownActions[i] = *src++;
    }
    gCheckpointLevel = *src++;
    gCheckpointEntrance = *src++;
    gStoryScore = *src++ << 8;
    gStoryScore |= *src++;
    player_set_stat(0, 9, gStoryScore);
    time = *src++ << 24;
    time |= *src++ << 16;
    time |= *src++ << 8;
    time |= *src++;
    gPlaySeconds = time;
    bits = *src++;
    mask = 0x80;
    for (i = 0; i < 69; i++) {
        gCutscenesWatched[i] = 0;
        bit = (u64)1 << (gCutsceneCounts[i] - 1);
        for (j = 0; j < gCutsceneCounts[i]; j++) {
            if (bits & mask) {
                gCutscenesWatched[i] |= bit;
            }
            if (mask == 1) {
                bits = *src++;
                mask = 0x80;
            } else {
                mask >>= 1;
            }
            bit >>= 1;
        }
    }
    if (gSaveScanning != 0 && slotIndex < 3) {
        gSaveCopySlots[arg0] = slotIndex;
        if (gSaveSlots[slotIndex].index < value) {
            count = 0;
            for (i = 0; i < 27; i++) {
                byte = gTaskDoneBits[i];
                for (j = 8; j != 0; j--) {
                    if (byte & 1) {
                        count++;
                    }
                    byte >>= 1;
                }
            }
            gSaveSlots[slotIndex].time = gPlaySeconds;
            gSaveSlots[slotIndex].count = count;
            gSaveSlots[slotIndex].status = gCheckpointLevel;
            gSaveSlots[slotIndex].score = gStoryScore;
            gSaveSlots[slotIndex].index = value;
            gSaveSlots[slotIndex].unk_0E = arg0;
            if (gSaveSlots[slotIndex].count >= gSaveMostTasks) {
                gSaveMostTasks = gSaveSlots[slotIndex].count;
                if (gKnownActionsLastByte & 0x20) {
                    gChapter8Task3Unlocked = 1;
                }
            } else {
                for (i = 0; i < 27; i++) {
                    gTaskDoneBits[i] = saved[i];
                }
            }
        } else {
            for (i = 0; i < 27; i++) {
                gTaskDoneBits[i] = saved[i];
            }
        }
    }
    if (arg0 * 16 + 4 == 0x34) {
        gSaveScanning = 0;
    }
}

void save_write_slot(s32 slot) {
    u64 mask;
    u16 checksum;
    s32 i;
    volatile s32 result; // volatile: the ROM stores this unused call result to its stack home at 0x4C(sp)
    s32 bits;
    s32 copy;
    s32 index;
    u8 bit;
    u8 byte;
    u8 *out;
    u8 *clear;
    SlotRecord *record;

    record = &gSaveSlots[slot];
    index = (record->index + 1) & 0x7FFFFFFF;
    bits = -1;
    for (i = 0; i < 3; i++) {
        if (gSaveSlots[i].index >= 0) {
            bits &= ~(1 << gSaveSlots[i].unk_0E);
        }
    }
    copy = 0;
    for (i = 0; i < 4; i++) {
        if ((1 << i) & bits) {
            copy = i;
        }
    }
    record->unk_0E = copy;
    record->index = index;
    if (gShuttingDown == 0) {
        // RULE-EXCEPTION: layout, the fill loop and its body must share a line (+20 when split).
        for (i = 0; i < 8; i++) ((Game33990EepromBlock *)&gSaveBuffer)->bytes[i] = 0xFE;
        osWritebackDCacheAll();
        osEepromWrite(&gSerialQueue, copy * 16 + 0x13, (u8 *)&gSaveBuffer);
    }
    if (gCutsceneCounts == NULL) {
        gCutsceneCounts = (u8 *)(asset_load(NULL, 1, 7, copy) + 8);
    }
    /* The ROM builds the cursor from the buffer address as an integer, like save_erase_slot. */
    out = (u8 *)(u32)gSaveBuffer.data;
    out[0] = slot;
    out[1] = (index >> 24) & 0xFF;
    out[2] = (index >> 16) & 0xFF;
    out[3] = (index >> 8) & 0xFF;
    out[4] = index & 0xFF;
    out += 5;
    for (i = 0; i < 0x1B; i++) {
        *out++ = gTaskDoneBits[i];
    }
    for (i = 0; i < 9; i++) {
        *out++ = gKnownActions[i];
    }
    *out++ = gCheckpointLevel;
    *out++ = gCheckpointEntrance;
    gStoryScore = player_get_stat(0, 6);
    out[0] = ((u32)gStoryScore >> 8) & 0xFF;
    out[1] = gStoryScore & 0xFF;
    out[2] = ((u32)gPlaySeconds >> 24) & 0xFF;
    out[3] = ((u32)gPlaySeconds >> 16) & 0xFF;
    out[4] = ((u32)gPlaySeconds >> 8) & 0xFF;
    out[5] = gPlaySeconds & 0xFF;
    out += 6;
    clear = out;
    for (i = 0; i < 0x45; i++) {
        *clear++ = 0;
    }
    byte = 0;
    bit = 0x80;
    for (i = 0; i < 0x45; i++) {
        mask = (u64)1 << (gCutsceneCounts[i] - 1);
        for (bits = 0; bits < gCutsceneCounts[i]; bits++) {
            if (gCutscenesWatched[i] & mask) {
                byte |= bit;
            }
            if (bit == 1) {
                *out++ = byte;
                byte = 0;
                bit = 0x80;
            } else {
                bit >>= 1;
            }
            mask >>= 1;
        }
    }
    checksum = 0xCC;
    // RULE-EXCEPTION: layout, the checksum loop and its body must share a line (+330 when split).
    for (i = 2; i < 0x80; i++) checksum += gSaveBuffer.data[i - 2] << (i & 3);
    gSaveBuffer.checksum = checksum;
    osWritebackDCacheAll();
    if (gShuttingDown == 0) {
        result = eeprom_write_start(&gSerialQueue, copy * 16 + 4, (u8 *)&gSaveBuffer, 0x80);
    }
}

void save_erase_slot(s32 arg0) {
    s32 i;
    u8 *buffer;
    s8 *flags;
    s32 id;
    s32 next;
    s32 result;
    s32 status;

    buffer = (u8 *)&gSaveBuffer;
    for (i = 0; i < 8; i++) {
        buffer[i] = 0xFF;
    }
    osWritebackDCacheAll();
    flags = gSaveCopySlots;
    i = 0;
    if (gShuttingDown == 0) {
        do {
            id = i * 16 + 4;
            result = 0;
            status = 0;
            if (arg0 == *flags) {
                next = id + 1;
                result = osEepromWrite(&gSerialQueue, id, buffer);
                osEepromWrite(&gSerialQueue, next, buffer);
                status = result;
            }
            // RULE-EXCEPTION: empty test, the reference keeps the first call result in s1 across the second call (move s1,v0 at +0xa0) and never consumes it; result and status are read only here; without the test and status the move is dropped (score 210)
            if (status != result) {
            }
            i++;
            flags++;
        } while (i != 4);
    }
}
void match_settings_reset(void) {
    s32 i;

    for (i = 0; i < 0x68; i++) {
        gMatchSettingsBlock[i] = 0;
    }
    for (i = 0; i < 10; i++) {
        gMatchSettings[i].lives = 3;
        gMatchSettings[i].botLevel = 2;
        gMatchSettings[i].showRadar = 1;
        gMatchSettings[i].timeLimit = 10;
        switch (i) {
        case 0:
            gMatchSettings[i].unk_05 = 3;
            break;
        case 1:
        case 2:
            gMatchSettings[i].unk_05 = 5;
            break;
        case 7:
            gMatchSettings[i].unk_05 = 0x14;
            break;
        case 5:
            gMatchSettings[i].unk_05 = 0x14;
            gMatchSettings[i].timeLimit = 0;
            break;
        case 8:
        case 9:
            gMatchSettings[i].unk_05 = 3;
            break;
        }
        gMatchSettings[i].scoreLimit = 0;
    }
}
void match_settings_reset(void);
void osEepromLongRead(OSMesgQueue *, s32, s16 *, s32);

void match_settings_load(void) {
    s32 i;
    u16 sum;

    osEepromLongRead(&gSerialQueue, 0x44, (s16 *)gMatchSettingsBlock, 0x70);
    sum = 0xCC;
    i = 2;
    do {
        sum += gMatchSettingsBlock[i] << (i & 3);
        i++;
    } while (i < 0x68);
    if (*(u16 *)gMatchSettingsBlock != sum) {
        match_settings_reset();
    }
}
s32 eeprom_write_start(OSMesgQueue *, u8, u8 *, s32);

void match_settings_save(void) {
    s32 i;
    volatile s32 result; // volatile: the ROM stores this unused call result to its stack home at 0x18(sp)
    u16 sum;

    sum = 0xCC;
    i = 2;
    do {
        sum += gMatchSettingsBlock[i] << (i & 3);
        i++;
    } while (i < 0x68);
    *(u16 *)gMatchSettingsBlock = sum;
    if (gShuttingDown == 0) {
        result = eeprom_write_start(&gSerialQueue, 0x44, gMatchSettingsBlock, 0x70);
    }
}
void options_reset_invalid(void);
void menu_check_code(void);

void options_load(void) {
    s32 i;
    u16 sum;
    s8 saved;

    osEepromLongRead(&gSerialQueue, 0, (s16 *)&gSaveBuffer, 0x20);
    sum = 0xCC;
    // RULE-EXCEPTION: layout, the checksum loop and its body must share a line (90 when split).
    for (i = 2; i < 0x1E; i++) sum += gSaveBuffer.data[i - 2] << (i & 3);
    saved = gOptions[0x10];
    if (gSaveBuffer.checksum != sum) {
        i = 0;
        do {
            gOptions[i] = -1;
            i++;
        } while (i < 0x1C);
    } else {
        i = 0;
        do {
            gOptions[i] = gSaveBuffer.data[i];
            i++;
        } while (i < 0x1C);
    }
    gOptions[0x10] = saved;
    options_reset_invalid();
    menu_check_code();
    gOptionsLoaded = 1;
}


void options_save(void) {
    s32 i;
    volatile s32 result; // volatile: the ROM stores this unused call result to its stack home at 0x18(sp)
    u16 sum;

    for (i = 0; i < 0x1C; i++) {
        gSaveBuffer.data[i] = gOptions[i];
    }
    sum = 0xCC;
    // RULE-EXCEPTION: layout, the checksum loop and its body must share a line (+6 when split).
    for (i = 2; i < 0x1E; i++) sum += gSaveBuffer.data[i - 2] << (i & 3);
    gSaveBuffer.checksum = sum;
    if (gShuttingDown == 0) {
        result = eeprom_write_start(&gSerialQueue, 0, (u8 *)&gSaveBuffer, 0x20);
    }
}
void serial_after_pad_setup_noop(void) {

}

void options_request_load(void) {
    gSaveRequest = 6;
    gSaveRequestSlot = 0;
}
void options_request_save(void) {
    gSaveRequest = 7;
    gSaveRequestSlot = 0;
}
void match_settings_request_load(void) {
    gSaveRequest = 4;
    gSaveRequestSlot = 0;
}
void match_settings_request_save(void) {
    gSaveRequest = 5;
    gSaveRequestSlot = 0;
}
void save_start_new_game(void);

void save_request_load(s32 arg0) {
    if (arg0 < 0) {
        save_start_new_game();
    }
    if ((arg0 >= 0) && (arg0 < 4) && (gMultiplayer == 0)) {
        gSaveRequest = 1;
        gSaveRequestSlot = arg0;
    }
}
void save_request_write(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 3) && (gMultiplayer == 0)) {
        gSaveRequest = 2;
        gSaveRequestSlot = arg0;
    }
}
void save_request_erase(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 3)) {
        gSaveRequest = 3;
        gSaveRequestSlot = arg0;
    }
}

void save_reset_state(void) {
    s32 i;

    gSaveSlots[0].index = -1;
    gSaveSlots[1].index = -1;
    gSaveSlots[2].index = -1;
    gSaveSlots[0].unk_0E = -1;
    gSaveSlots[1].unk_0E = -1;
    gSaveSlots[2].unk_0E = -1;
    gSaveMostTasks = -1;
    gChapter8Task3Unlocked = 0;
    gSaveScanning = 1;
    for (i = 0; i < 27; i++) {
        gTaskDoneBits[i] = 0;
    }
    for (i = 0; i < 9; i++) {
        gKnownActions[i] = 0;
    }
    i = 0;
    do {
        gSaveCopySlots[i] = -1;
    } while (++i < 4);
}

/*
 * This unit's .data section, 0x80082BB0-0x80082BC1 plus end-of-object padding to 0x80082BD0.
 * gSaveRequest is also read by game_48FD0, and gMatchSettings and gSaveScanning by menu_and_match_flow.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Unreferenced by native code: the byte 0xFF and three zero bytes. */
u8 D_80082BB0[4] = { 0xFF, 0, 0, 0 };
s8 gSaveRequest = 0;
/* Unreferenced by native code: one zero word. */
u8 D_80082BB8[4] = { 0 };
MatchSettings *gMatchSettings = gMatchSettingsRecords;
u8 gSaveScanning = 0;
