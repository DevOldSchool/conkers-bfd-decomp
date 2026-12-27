#include "types.h"
#include "libultra_os.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/main/init_B1B0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_audio_driver_sequence_boundaries.md
 */

/* The debug ROM's tune listing labels jumpSync, jumpPoint and tuneOffChannels:
 * docs/evidence/names/README.md. */
typedef struct SequenceRecordState {
    s32 index;
    s32 id;
    void *field8;
    void *fieldC;
    struct SequenceRecordState *owner;
    u8 ownerSync;
    u8 pauseMode;
    u8 pad16[2];
    s32 startMask;
    s32 fadeMask;
    s32 jumpSync;
    s32 jumpPoint;
    s32 volumeOverride;
    s32 target;
    s32 current;
    s32 callbackState;
    s32 tuneOffChannels;
    u8 pad3C[0x10];
    u16 current4C;
    u16 value;
    s16 duration;
    u16 current52;
    u16 target54;
    s16 duration56;
    u16 current58;
    u16 target5A;
    s16 duration5C;
    u8 pad5E[2];
    struct SequenceRecordState *state;
} SequenceRecordState;

extern SequenceRecordState *gMusicPlayerRecords[];
extern SequenceRecordState *D_800417BC[];

s32 *music_find_player_record(s32 arg0) {
    s32 index;

    index = 0;
    for (;;) {
        if (gMusicPlayerRecords[index] != 0 && arg0 == gMusicPlayerRecords[index]->id) {
            return (s32 *)gMusicPlayerRecords[index];
        }
        index++;
        if (D_800417BC == &gMusicPlayerRecords[index]) {
            return 0;
        }
    }
}
void *music_find_record(s32 arg0) {
    s32 index;
    SequenceRecordState *child;

    index = 0;
    do {
        if (gMusicPlayerRecords[index] != 0 && arg0 == gMusicPlayerRecords[index]->id) {
            return gMusicPlayerRecords[index];
        }
        index++;
    } while (index < 3);
    index = 0;
    for (;;) {
        if (gMusicPlayerRecords[index] != 0) {
            child = gMusicPlayerRecords[index]->state;
            if (child != 0 && arg0 == child->id) {
                return child;
            }
        }
        index++;
        if (D_800417BC == &gMusicPlayerRecords[index]) {
            return 0;
        }
    }
}
void music_clear_owner(SequenceRecordState *arg0) {
    s32 index;
    SequenceRecordState *child;

    index = 0;
    for (;;) {
        if (gMusicPlayerRecords[index] != 0) {
            if (arg0 == gMusicPlayerRecords[index]->owner) {
                gMusicPlayerRecords[index]->owner = gMusicPlayerRecords[index];
            }
            child = gMusicPlayerRecords[index]->state;
            if (child != 0 && arg0 == child->owner) {
                child->owner = child;
            }
        }
        index++;
        if (D_800417BC == &gMusicPlayerRecords[index]) {
            return;
        }
    }
}
typedef s32 (*SequenceCallback)(s32, s32, f32, f32, f32);

typedef struct {
    u16 volume;
    s32 flags;
    SequenceCallback callback;
    u8 markerCount;
} SequenceVolumeEntry;

/* The callbacks below are functions of this unit, named by the address the
 * image runs them at (0x10000000 and up). */
s32 D_1000B638(s32, s32, s32, s32);
s32 D_1000B830(s32, s32, s32, s32);
s32 D_1000B8B8(s32, u8, f32, f32, f32);
s32 D_1000BA18(s32, s32, f32, f32, f32);
s32 D_1000BAFC(s32, s32, f32, f32, f32);
s32 D_1000BBE8(s32, s32, s32, s32);
s32 D_1000BC28(s32, s32, s32, s32);
s32 D_1000BCBC(s32, s32, f32, f32, f32);
s32 D_1000BF60(u32, s32, s32, s32);
s32 D_1000C350(s32, u8, s32, s32);
s32 D_1000C530(s32, u8, f32, f32, f32);
s32 D_1000C7E8(s32, s32, f32, s32, f32);
s32 D_1000C934(s32, s32, s32, s32);
s32 D_1000CA18(s32, s32, s32, s32);
s32 D_1000CAE4(s32, s32, s32, s32);

s32 D_8002B070 = 0;
/* One entry for each of the 150 sequences. */
SequenceVolumeEntry gMusicTuneInfo[150] = {
    { 18000, 0, 0, 0 },
    { 14400, 0x20, (SequenceCallback)D_1000B638, 1 },
    { 26000, 0, 0, 0 },
    { 30000, 0x20, 0, 0 },
    { 18000, 0x22, 0, 1 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0, 0, 1 },
    { 19000, 0x21, 0, 0 },
    { 18000, 0, 0, 0 },
    { 26000, 0, 0, 0 },
    { 20000, 0, 0, 0 },
    { 26000, 0x10, 0, 0 },
    { 26000, 0x1, 0, 0 },
    { 30000, 0, 0, 1 },
    { 18000, 0x4, 0, 0 },
    { 30000, 0, 0, 0 },
    { 18000, 0, (SequenceCallback)D_1000B830, 0 },
    { 18000, 0x4, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x10, (SequenceCallback)D_1000B8B8, 0 },
    { 18000, 0x1, (SequenceCallback)D_1000BBE8, 0 },
    { 18000, 0x85, 0, 0 },
    { 25000, 0x85, 0, 0 },
    { 21000, 0x85, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x52, (SequenceCallback)D_1000BC28, 0 },
    { 28000, 0x1, 0, 0 },
    { 32000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 32700, 0x1, 0, 0 },
    { 13000, 0x10, 0, 0 },
    { 24000, 0x10, 0, 0 },
    { 18000, 0x10, 0, 0 },
    { 32000, 0x10, (SequenceCallback)D_1000BCBC, 0 },
    { 320, 0x2, (SequenceCallback)D_1000BF60, 0 },
    { 260, 0x2, (SequenceCallback)D_1000C350, 0 },
    { 32767, 0x10, (SequenceCallback)D_1000C530, 0 },
    { 18000, 0x2, 0, 0 },
    { 28000, 0, 0, 0 },
    { 28000, 0, 0, 0 },
    { 32000, 0, 0, 0 },
    { 32000, 0, 0, 0 },
    { 28000, 0, 0, 0 },
    { 28000, 0, 0, 0 },
    { 32700, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 32000, 0, 0, 0 },
    { 32000, 0, 0, 0 },
    { 28000, 0, 0, 0 },
    { 30000, 0x20, 0, 0 },
    { 32700, 0x1, 0, 0 },
    { 25000, 0, 0, 0 },
    { 26000, 0x2, 0, 1 },
    { 18000, 0x2, 0, 0 },
    { 22000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 32767, 0x22, 0, 0 },
    { 18000, 0x30, (SequenceCallback)D_1000C7E8, 0 },
    { 32767, 0x10, 0, 0 },
    { 18000, 0, 0, 0 },
    { 32000, 0, 0, 0 },
    { 24000, 0x22, 0, 7 },
    { 32767, 0, 0, 0 },
    { 18000, 0x3, 0, 0 },
    { 28000, 0x1, 0, 0 },
    { 28000, 0x11, 0, 0 },
    { 28000, 0x1, 0, 0 },
    { 28000, 0x1, 0, 0 },
    { 18000, 0x2, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 32000, 0x10, 0, 0 },
    { 12000, 0x10, (SequenceCallback)D_1000C934, 0 },
    { 18000, 0x10, (SequenceCallback)D_1000BA18, 0 },
    { 18000, 0x1, 0, 0 },
    { 28000, 0x1, 0, 0 },
    { 28000, 0x1, 0, 0 },
    { 24000, 0, 0, 0 },
    { 24000, 0, 0, 0 },
    { 24000, 0, 0, 0 },
    { 18000, 0x10, (SequenceCallback)D_1000CA18, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 16000, 0, (SequenceCallback)D_1000CAE4, 0 },
    { 32000, 0x58, 0, 0 },
    { 20000, 0, 0, 0 },
    { 32767, 0x18, 0, 0 },
    { 25000, 0, 0, 0 },
    { 25000, 0, 0, 0 },
    { 25000, 0, 0, 0 },
    { 24000, 0x10, 0, 0 },
    { 18000, 0x10, 0, 0 },
    { 18000, 0x10, 0, 0 },
    { 15000, 0, 0, 0 },
    { 24000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 32000, 0x8, 0, 0 },
    { 18000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 26000, 0, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 26000, 0x1, 0, 0 },
    { 26000, 0, 0, 0 },
    { 32000, 0x1, 0, 0 },
    { 26000, 0x1, 0, 0 },
    { 18000, 0, 0, 0 },
    { 22000, 0x8, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 32767, 0x1, 0, 0 },
    { 18000, 0x3, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 24000, 0x1, 0, 0 },
    { 32000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x3, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 32000, 0x3, 0, 0 },
    { 24000, 0x3, 0, 0 },
    { 18000, 0x3, 0, 0 },
    { 18000, 0x3, 0, 0 },
    { 18000, 0x3, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 24000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 32000, 0x1, 0, 0 },
    { 18000, 0x10, (SequenceCallback)D_1000C530, 0 },
    { 18000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 28000, 0, 0, 0 },
    { 24000, 0, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 32000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 32000, 0x1, 0, 0 },
    { 24000, 0x2, 0, 1 },
    { 32767, 0x1, 0, 0 },
    { 32000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 28000, 0x10, 0, 0 },
    { 32767, 0x10, (SequenceCallback)D_1000BAFC, 0 },
    { 18000, 0x3, 0, 0 },
    { 18000, 0, 0, 0 },
};
/* What each of the eight bits of a queue message does, and the bits each of
 * its eight kinds sets; every record starts with pointers to these two. */
s32 gMusicBeatModes[8] = { 1, 0, 0, 0, 0, 0, 0, 0 };
u16 gMusicBeatMasks[8] = { 1, 3, 4, 8, 16, 32, 0, 0 };
extern SequenceRecordState gSoundTunes[];
void bzero(void *, s32);

SequenceRecordState *music_alloc_record(s32 arg0) {
    s32 index;

    index = 0;
    for (;;) {
        if (gSoundTunes[index].id == -1) {
            bzero(&gSoundTunes[index], 0x64);
            gSoundTunes[index].index = -1;
            if (arg0 < 0x96) {
                gSoundTunes[index].target = gMusicTuneInfo[arg0].volume;
            } else {
                gSoundTunes[index].target = 0x6590;
            }
            gSoundTunes[index].current = gSoundTunes[index].target;
            gSoundTunes[index].value = gSoundTunes[index].current4C = gSoundTunes[index].current52 =
                gSoundTunes[index].target54 = gSoundTunes[index].current58 = gSoundTunes[index].target5A = 0x8000;
            gSoundTunes[index].id = arg0;
            gSoundTunes[index].field8 = gMusicBeatModes;
            gSoundTunes[index].fieldC = gMusicBeatMasks;
            gSoundTunes[index].owner = &gSoundTunes[index];
            return &gSoundTunes[index];
        }
        index++;
        if ((SequenceRecordState *)gMusicBeatQueues == &gSoundTunes[index]) {
            return 0;
        }
    }
}
SequenceRecordState *music_alloc_record(s32);
void music_clear_owner(SequenceRecordState *);

void music_queue_record(SequenceRecordState *arg0, SequenceRecordState *arg1) {
    SequenceRecordState *found;
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 i;

    found = 0;
    i = 0;
    if (((SequenceRecordState **)&arg1)[0] != 0) {
        record = ((SequenceRecordState **)&arg1)[0]->state;
        if (record != 0 && arg0 != record) {
            if (record->id == arg0->id) {
                arg0->id = -1;
                return;
            }
            record->id = -1;
        }
        ((SequenceRecordState **)&arg1)[0]->state = arg0;
        return;
    }
    do {
        if (found == 0 && ((slot = &gMusicPlayerRecords[i], record = *slot) == 0 ||
                          (record->id <= 0 && record->state == 0))) {
            found = music_alloc_record(0);
            if (found != 0) {
                found->index = i;
                found->state = arg0;
                *slot = found;
            } else {
                arg0->id = -1;
                return;
            }
        } else if (found == 0) {
            slot = &gMusicPlayerRecords[i];
            record = *slot;
            if (record != 0 && record->state != 0 && record->state->id == 0) {
                found = (SequenceRecordState *)-1;
                music_clear_owner(record->state);
                (*slot)->state->id = -1;
                (*slot)->state->index = -1;
                (*slot)->state = arg0;
            }
        }
        i++;
    } while (i != 3);
}
s32 music_get_playing_ids(s32 (*arg0)[]) {
    s32 count;
    s32 index;

    count = 0;
    for (index = 0; index < 12; index++) {
        if (gSoundTunes[index].id != -1 && gSoundTunes[index].index != -1 && count < 3) {
            (*arg0)[0] = gSoundTunes[index].id;
            arg0 = (s32 (*)[])(*arg0 + 1);
            count++;
        }
    }
    return count;
}
void func_800085B8(u8, s32, u8);
void sequence_set_channels_enabled(u8, s32, s32);
void sequence_fade_channels(u8, s32, u8, s32);
void sound_set_filter(s32);
s32 func_8000E704(s32, s32, s32);

s32 func_8000B638(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 bit2;
    SequenceRecordState *record;

    bit2 = arg0 & 2;
    arg0 &= 1;
    record = gMusicPlayerRecords[(u8)arg1];
    if (record == 0 || record->current < 0x1F4) {
        gMusicCueFlags &= ~1;
    }
    if (gMusicCueFlags & 1) {
        if (arg0 == 0) {
            sequence_set_channels_enabled(((u8 *)&arg1)[3], 0x8000, 1);
            if (gLevel == LEVEL_W1_BARN_INSIDE || gLevel == LEVEL_W1_BARN_OUTSIDE) {
                sequence_fade_channels(((u8 *)&arg1)[3], 0x7000, 0, 0);
            } else if (gLevel != LEVEL_W1_DOG_FISH) {
                sequence_fade_channels(((u8 *)&arg1)[3], 0xCA, 0, 0);
            }
            func_800085B8(((u8 *)&arg1)[3], 0xF, 1);
        }
        arg0 = 1;
    } else if (arg0 != 0) {
        sequence_set_channels_enabled(((u8 *)&arg1)[3], 0x8000, 0);
        if (gLevel == LEVEL_W1_BARN_INSIDE || gLevel == LEVEL_W1_BARN_OUTSIDE) {
            sequence_fade_channels(((u8 *)&arg1)[3], 0x7000, 0xFF, 0);
        } else if (gLevel != LEVEL_W1_DOG_FISH) {
            sequence_fade_channels(((u8 *)&arg1)[3], 0xCA, 0xFF, 0);
        }
        func_800085B8(((u8 *)&arg1)[3], 0xF, 0);
        arg0 = 0;
    }
    if (gLevel == LEVEL_W1_BEE_CAVERN) {
        sound_set_filter(4);
        if (bit2 == 0) {
            bit2 = 2;
            func_8000E704(1, 1, 0xFFFF);
        }
    } else if (bit2 != 0) {
        func_8000E704(1, 0, 0xFFFF);
        bit2 = 0;
    }
    return bit2 | arg0;
}
void music_set_target_volume(s32, s32);

s32 music_update_underwater_volume(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 flag;

    flag = gCameras->specialFlags & 1;
    if (flag != 0 && arg0 == 0) {
        arg0 = 1;
        music_set_target_volume(0x10, 0x3E8);
    } else if (flag == 0 && arg0 != 0) {
        arg0 = 0;
        music_set_target_volume(0x10, 0x4650);
    }
    return arg0;
}
s32 music_update_cue_channels(s32, u8, f32, f32, f32);
s32 music_set_channel_volume(s32, s32, s32, s32);
s32 music_set_channels_percent(s32, s32, s32);
void music_set_volume(s32, s32, s32);

s32 music_update_molehole(s32 arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 volume;

    if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
        if ((arg0 & 1) && gMusicCueDetail == 0) {
            music_set_channel_volume(0x13, 0, 0x1000, 0);
            arg0 &= ~1;
        } else if (gMusicCueDetail != 0) {
            volume = gMusicCueValue / gMusicCueDetail / 80;
            if (volume >= 0x65) {
                volume = 0x64;
            }
            music_set_channels_percent(0x13, volume, 0x1000);
            arg0 |= 1;
        }
        gMusicCueValue = 0;
        gMusicCueDetail = 0;
        if (!(arg0 & 2)) {
            music_set_volume(0x13, 0, 1);
            music_set_volume(0x13, 0x8000, 0);
            arg0 |= 2;
        }
        return arg0;
    }
    return music_update_cue_channels(arg0, arg1, arg2, arg3, arg4);
}
s32 music_set_channels_percent(s32, s32, s32);
s32 music_update_cue_channels(s32, u8, f32, f32, f32);
s32 sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);

s32 func_8000BA18(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 volume;
    s32 pan;
    s32 state;

    state = arg0 & 0xFFFFFF;
    arg0 &= 0xFF000000;
    volume = 0;
    sound_get_listener_volume_and_pan(0, -0x179, 0x2023, 0x7FFF, 0xFA0, 0xBB8,
                  &pan, &volume, 0);
    volume = (volume << 16) & 0xFF000000;
    if (arg0 != volume) {
        arg0 = volume;
        music_set_channels_percent(0x4D, (u32)volume >> 24, 0x6000);
    }
    state = music_update_cue_channels(state, (u8)arg1, arg2, arg3, arg4);
    state &= 0xFFFFFF;
    arg0 |= state;
    return arg0;
}
s32 func_8000BAFC(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 volume;
    s32 pan;
    s32 state;

    state = arg0 & 0xFFFFFF;
    arg0 &= 0xFF000000;
    volume = 0;
    sound_get_listener_volume_and_pan(0, 0, 0, 0x7FF8, 0xE74, 0xA28, &pan, &volume, 0);
    volume = ((0x7FFF - volume) << 16) & 0xFF000000;
    if (arg0 != volume) {
        arg0 = volume;
        music_set_channels_percent(0x93, (u32)volume >> 24, 0x6000);
    }
    state = music_update_cue_channels(state, (u8)arg1, arg2, arg3, arg4);
    state &= 0xFFFFFF;
    arg0 |= state;
    return arg0;
}
s32 func_8000E704(s32, s32, s32);

s32 func_8000BBE8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg0 == 0) {
        func_8000E704(0x14, 1, 0xFFFF);
        arg0 = 1;
    }
    return arg0;
}
u8 sequence_get_channel_fade_volume(u8, u8);
void func_850C851C(s32);

s32 music_update_texture_swings(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 value;
    u8 first;

    first = sequence_get_channel_fade_volume(((u8 *)&arg1)[3], 0);
    value = sequence_get_channel_fade_volume(((u8 *)&arg1)[3], 6) + first + 1;
    if (value >= 0x100) {
        value = 0xFF;
    } else if (value < 0x10) {
        value = 1;
    }
    if (value != arg0) {
        func_850C851C(value - 1);
        arg0 = value;
    }
    return arg0;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_850A29C8(s32, s32);
void sequence_fade_channels(u8, s32, u8, s32);
void sequence_set_channels_volume(u8, s32, u8);

s32 music_update_harbour(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 distance;
    u8 volume;

    if (arg0 == 0) {
        sequence_fade_channels(((u8 *)&arg1)[3], 3, 0x10, 0);
        sequence_set_channels_volume(((u8 *)&arg1)[3], 4, 0);
        arg0 = 1;
    } else if (gLevel == LEVEL_W2_HARBOUR) {
        arg2 -= 24.0f;
        arg4 -= 3015.0f;
        distance = arg2 * arg2 + arg4 * arg4;
        if (36000000.0f < distance) {
            volume = 4;
        } else {
            volume = (u8)((6000.0f - sqrtf(distance)) * 0.041833334f) + 4;
        }
        if (arg0 != volume) {
            sequence_set_channels_volume(((u8 *)&arg1)[3], 3, volume);
        }
        if (func_850A29C8(0, 0x4041) == 0) {
            distance = 1290.0f - arg3;
            if (1290.0f < arg3) {
                volume = 0x20;
            } else {
                distance *= 0.37166667f;
                if (distance >= 223.0f) {
                    volume = 0xFF;
                } else {
                    volume = (u8)distance + 0x20;
                }
            }
        } else {
            volume = 0;
        }
        if (volume != sequence_get_channel_fade_volume(((u8 *)&arg1)[3], 2)) {
            sequence_set_channels_volume(((u8 *)&arg1)[3], 4, volume);
        }
    }
    return arg0;
}
void sequence_set_channel_behind(u8, u8, u8);
void sequence_set_channel_pan(u8, u8, u8);
void sequence_set_channels_volume(u8, s32, u8);
void sequence_stop(u8);
void sound_set_filter(s32);

s32 music_update_frontend(u32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 mode;
    s32 countdown;
    u32 packed;
    s32 initialized;
    s32 volume;
    s32 pan;
    u32 level;
    s32 volumeChanged;
    s32 panChanged;

    initialized = 0;
    mode = arg0 & 3;
    packed = arg0 >> 8;
    if (!(arg0 & 0x80)) {
        music_set_target_volume(0x22, 0x5DC0);
        if (gCutsceneState[0] == 1) {
            music_set_volume(0x22, 0x14, 1);
        }
        arg0 = 0x80;
        initialized = 1;
    }
    if (gLevel != LEVEL_FRONTEND) {
        sequence_stop(((u8 *)&arg1)[3]);
        return arg0;
    }
    volumeChanged = 0;
    panChanged = 0;
    sound_get_listener_volume_and_pan(-0x15F, 0, 0x197, 0x7FFF, 0xBB8, 0x12C, &pan, &volume, 0);
    if ((u32)volume < 0x4000) {
        volume = 0x40;
    } else {
        volume = (u32)volume >> 8;
    }
    level = packed >> 8;
    if (volume != level) {
        volumeChanged = 1;
        sequence_set_channels_volume(((u8 *)&arg1)[3], 6, volume);
    }
    if (pan != (packed & 0xFF)) {
        panChanged = 1;
        sequence_set_channel_pan(((u8 *)&arg1)[3], 1, pan & 0x7F);
        sequence_set_channel_pan(((u8 *)&arg1)[3], 2, pan & 0x7F);
        sequence_set_channel_behind(((u8 *)&arg1)[3], 1, (u32)pan >> 7);
        sequence_set_channel_behind(((u8 *)&arg1)[3], 2, (u32)pan >> 7);
    }
    packed = (pan << 8) | (volume << 16);
    sound_get_listener_volume_and_pan(-0x40, 0, 0x21F, 0x7FFF, 0xBB8, 0x12C, &pan, &volume, 0);
    if (volumeChanged != 0) {
        if ((u32)volume < 0x4000) {
            volume = 0x4000;
        }
        sequence_set_channels_volume(((u8 *)&arg1)[3], 1, (u8)((u32)volume >> 8));
    }
    if (panChanged != 0) {
        sequence_set_channel_pan(((u8 *)&arg1)[3], 0, 0x40);
        sequence_set_channel_behind(((u8 *)&arg1)[3], 0, 0);
    }
    sound_get_listener_volume_and_pan(-0x126, 0, 0x290, 0x7FFF, 0xBB8, 0x12C, &pan, &volume, 0);
    if (volumeChanged != 0) {
        if ((u32)volume < 0x4000) {
            volume = 0x4000;
        }
        sequence_set_channels_volume(((u8 *)&arg1)[3], 0x18, (u8)((u32)volume >> 8));
    }
    if (panChanged != 0) {
        sequence_set_channel_pan(((u8 *)&arg1)[3], 3, pan & 0x7F);
        sequence_set_channel_pan(((u8 *)&arg1)[3], 4, pan & 0x7F);
        sequence_set_channel_behind(((u8 *)&arg1)[3], 3, (u32)pan >> 7);
        sequence_set_channel_behind(((u8 *)&arg1)[3], 4, (u32)pan >> 7);
    }
    if (mode != gMusicCueValue) {
        switch (gMusicCueValue) {
        case 1:
            countdown = arg0 & 0x7C;
            if (countdown != 0) {
                countdown -= (gFrameTicks >> 1) * 4;
                if (countdown <= 0) {
                    func_8000E704(0x22, 0, 0xFFFF);
                    arg0 = 0x81;
                } else {
                    arg0 = countdown | 0x80;
                }
            }
            music_set_channel_volume(0x22, 0x64, 0xFE0, 0);
            break;
        case 2:
            arg0 = 0xF8;
            sound_set_filter(4);
            func_8000E704(0x22, 1, 0xFFFF);
            music_set_channel_volume(0x22, 0, 0xFE0, initialized);
            break;
        }
    }
    return arg0 | packed;
}
void func_85178EFC(s32);
void sequence_fade_channels(u8, s32, u8, s32);
void sequence_set_channels_volume(u8, s32, u8);
void sequence_stop(u8);

s32 func_8000C350(s32 arg0, u8 arg1, s32 arg2, s32 arg3) {
    s32 id;

    if (!(arg0 & 0x80)) {
        arg0 |= 0x80;
        if (gCutsceneState[0] != 1) {
            sequence_set_channels_volume(arg1, 0x1E, 1);
            sequence_set_channels_volume(arg1, 1, 1);
            music_set_target_volume(0x23, 0x61A8);
        } else if (gCutsceneIndex[0] == 3) {
            music_set_target_volume(0x23, 0xFA);
            func_85178EFC(2);
        } else if (gCutsceneIndex[0] == 6) {
            sequence_set_channels_volume(arg1, 0x1E, 1);
            sequence_set_channels_volume(arg1, 1, 0x40);
            func_85178EFC(2);
        } else {
            music_set_target_volume(0x23, 0x61A8);
        }
        return arg0;
    }
    id = arg0 & 0x7F;
    if (gLevel != LEVEL_FRONTEND) {
        sequence_stop(arg1);
    } else if (id != gMusicCueValue) {
        switch (gMusicCueValue) {
        case 1:
            sequence_fade_channels(arg1, 0x1E, 0, 0);
            sequence_fade_channels(arg1, 1, 0x40, 0);
            break;
        case 2:
            sequence_fade_channels(arg1, 0x18, 0xFF, 0);
            sequence_fade_channels(arg1, 6, 0, 0);
            sequence_fade_channels(arg1, 1, 1, 0);
            break;
        }
        arg0 = gMusicCueValue | 0x80;
    }
    return arg0;
}
void sequence_disable_channel(u8, s32);
void sequence_set_channel_behind(u8, u8, u8);
void sequence_set_channel_pan(u8, u8, u8);
void sequence_set_channel_volume(u8, u8, u8);

s32 music_update_cue_channels(s32 arg0, u8 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 oldMode;
    s32 mode;
    s32 countdown;
    u32 upper;
    s32 oldLow;
    u32 fade;
    s32 low;
    s32 high;
    s32 oldHigh;

    upper = (u32)arg0 >> 8;
    mode = oldMode = arg0 & 3;
    countdown = ((u32)arg0 >> 2) & 0x3F;
    oldLow = upper & 0xFF;
    oldHigh = ((u32)arg0 >> 16) & 0xFF;
    fade = arg0 & 0xFF000000;
    low = oldLow; high = oldHigh;
    if (gMusicCueValue != 0 &&
        (oldMode != 2 || countdown == 0 || gMusicCueValue == 2)) {
        mode = gMusicCueValue;
        low = gMusicCueDetail & 0xFF;
        high = gMusicCueDetail >> 8;
        countdown = 0x1E;
    }
    if (countdown != 0) {
        countdown -= gFrameTicks;
        if (countdown <= 0) {
            countdown = 0;
            mode = 0;
        }
    }
    if (mode != oldMode) {
        if (oldMode != 0) {
            sequence_disable_channel(((u8 *)&arg1)[0], oldMode + 9);
        }
        if (mode != 0) {
            sequence_set_channel_volume(((u8 *)&arg1)[0], (u8)(mode + 9), (u8)low);
            sequence_set_channel_behind(((u8 *)&arg1)[0], (u8)(mode + 9), (u8)(high >> 7));
            sequence_set_channel_pan(((u8 *)&arg1)[0], (u8)(mode + 9), high & 0x7F);
        }
    } else if (oldMode != 0 && gMusicCueValue != 0 && upper != gMusicCueDetail) {
        if (low != oldLow) {
            sequence_set_channel_volume(((u8 *)&arg1)[0], (u8)(oldMode + 9), (u8)low);
        }
        if (high != oldHigh) {
            if ((high ^ oldHigh) & 0x80) {
                sequence_set_channel_behind(((u8 *)&arg1)[0], (u8)(mode + 9), (u8)(high >> 7));
            }
            sequence_set_channel_pan(((u8 *)&arg1)[0], (u8)(mode + 9), high & 0x7F);
        }
    }
    if (gMusicCueFlags & 0x10) {
        gMusicCueFlags &= ~0x10;
        if (fade == 0) {
            sequence_set_channels_volume(((u8 *)&arg1)[0], 0xC0, 0x80);
        }
        fade = 0xFF000000;
    }
    if (fade != 0) {
        upper = ((u32)gFrameTicks << 23) & 0xFF000000;
        if (upper < fade) {
            fade -= upper;
        } else {
            sequence_fade_channels(((u8 *)&arg1)[0], 0xC0, 0, 0x5A);
            fade = 0;
        }
    }
    gMusicCueValue = 0;
    return (countdown * 4) | mode | (low << 8) | (high << 16) | fade;
}
f32 sqrtf(f32);
s32 *music_find_player_record(s32);
void music_change(s32, s32, s32);

s32 music_update_rock_solid(s32 arg0, s32 arg1, f32 arg2, s32 arg3, f32 arg4) {
    f32 distance;
    f32 value;

    if (gLevel == LEVEL_W1_ROCK_SOLID) {
        if (arg0 != 2) {
            if (music_find_player_record(9) == 0) {
                func_8000E704(0x3E, 0, 0xFFFF);
                music_set_target_volume(0x3E, 0x7FFF);
                music_change(0x3D, 0x3E, 4);
            }
            return 2;
        }
        return 0;
    }
    if (D_8002B070 == 0) {
        D_8002B070 = 1;
    }
    if (arg0 != D_8002B070) {
        arg0 = D_8002B070;
    }
    arg2 -= -4000.0f;
    value = 24000.0f - sqrtf(arg2 * arg2 + arg4 * arg4) * 10.0f;
    distance = value;
    if (distance < 100.0f) {
        value = 100.0f;
    } else if (24000.0f < distance) {
        value = 24000.0f;
    }
    music_set_target_volume(0x3E, (s32)value);
    return arg0;
}

s32 music_update_underwater(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    union {
        s32 output[1];
        s32 value;
    } result;
    s32 maximum;
    s32 flag;

    result.output[0] = 0;
    flag = gCameras->specialFlags & 1;
    if (flag != 0) {
        maximum = 0x7FFF;
    } else {
        maximum = 0x2EE0;
    }
    if (gLevel == LEVEL_W1_U_BEND && flag == 0) {
        sound_get_listener_volume_and_pan(0x898, 0x42A, -0x640, maximum,
                      0xBB8, 0x5DC, 0, result.output, 0);
        result.value = result.output[0];
        result.value = maximum - (result.value & 0xFF00);
        result.output[0] = result.value;
    }
    result.value = result.output[0];
    if ((u16)(result.value != arg0)) {
        music_set_target_volume(0x54, result.value);
    }
    return result.value | 0x80000000;
}
s32 sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);

s32 music_update_u_bend(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 value;

    if (gLevel == LEVEL_W1_U_BEND) {
        if (gCameras->specialFlags & 1) {
            value = 0;
        } else {
            sound_get_listener_volume_and_pan(0x898, 0x42A, -0x640, 0x5DC0,
                          0xBB8, 0x5DC, 0, &value, 0);
            value &= 0xFF00;
        }
    }
    else {
        value = 0x5DC0;
    }
    if ((u16)(value != arg0)) {
        music_set_target_volume(0x54, value);
    }
    return value | 0x80000000;
}
void sound_set_filter(s32);
void sequence_fade_channels(u8, s32, u8, s32);

s32 music_update_bronto_throat(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 bit2;

    bit2 = arg0 & 2;
    arg0 &= 1;
    if (gLevel == LEVEL_W1_BRONTO_THROAT) {
        sound_set_filter(4);
        if (arg0 == 0) {
            arg0 = 1;
            func_8000E704(0x58, 1, 0xFFFF);
        }
    } else if (arg0 != 0) {
        func_8000E704(0x58, 0, 0xFFFF);
        music_set_target_volume(0x58, 0x3E80);
        arg0 = 0;
    }
    if (bit2 == 0) {
        sequence_fade_channels((u8)arg1, 0x1000, 0, 1);
        bit2 = 2;
    }
    return bit2 | arg0;
}
void func_8000CBA8(s32 arg0) {
    if (gMusicPlayerRecords[0] != 0) {
        gMusicPlayerRecords[0]->value = arg0;
        gMusicPlayerRecords[0]->duration = 0x500;
    }
    if (gMusicPlayerRecords[1] != 0) {
        gMusicPlayerRecords[1]->value = arg0;
        gMusicPlayerRecords[1]->duration = 0x500;
    }
}
void music_fade_players(s32 arg0, s32 arg1, s32 arg2) {
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 i;

    for (i = 0; i != 3; i++) {
        if ((1 << i) & arg2) {
            slot = &gMusicPlayerRecords[i];
            record = *slot;
            if (record != 0) {
                record->target5A = arg0;
                (*slot)->duration5C = arg1;
                if (arg1 == 0) {
                    (*slot)->current58 = arg0;
                }
            }
        }
    }
}
void sequence_set_channel_mask(u8, s32, s32);
void sequence_set_volume(u8, s32);

void music_apply_volume(s32 arg0) {
    u32 value;
    SequenceRecordState *record;

    record = gMusicPlayerRecords[arg0];
    if (record != 0) {
        value = (record->current58
                 * ((u32)(record->current4C * record->current52) >> 15) >> 15)
                 * record->target >> 15;
        if (value != record->current) {
            if (record->current == 0) {
                sequence_set_channel_mask((u8)arg0, record->tuneOffChannels ^ 0xFFFF, 1);
            } else if (value == 0) {
                sequence_set_channel_mask((u8)arg0, record->tuneOffChannels ^ 0xFFFF, 0);
            }
            record->current = value;
            sequence_set_volume((u8)arg0, value);
        }
    }
}

s32 music_step_value(s32 arg0, s32 arg1, s32 arg2) {
    if (arg1 != arg0) {
        arg2 *= gFrameTicks;
        if (arg0 < arg1) {
            arg0 += arg2;
            if (arg1 < arg0) {
                arg0 = arg1;
            }
        } else {
            arg0 -= arg2;
            if (arg0 < arg1 || arg0 < 0) {
                arg0 = arg1;
            }
        }
    }
    return arg0;
}

s32 sequence_get_state(u8);

s32 music_sync_reached(u8 arg0, SequenceRecordState *record) {
    if (arg0 == 0) {
        return 1;
    }
    if (record != 0) {
        if (record->index >= 0) {
            if (gMusicPlayerRecords[record->index] == 0 || record->id <= 0) {
                return 1;
            }
            if (sequence_get_state(record->index) == 3) {
                return 1;
            }
            if (!(gMusicTuneInfo[record->id].flags & 0x20)) {
                gMusicSyncFlags[record->index] |= 3;
            }
            arg0 &= ~gMusicSyncFlags[record->index];
        } else {
            return 1;
        }
    } else {
        return 1;
    }
    return arg0 == 0;
}
void func_8507E7E4(void *, u8, u8, s32, s32);
void sequence_play(u8);
void func_80008F58(u8);

void music_update_beats(s32 arg0) {
    void *message;
    s32 *modes;
    s32 step;
    u32 index;
    s32 bit;
    u16 *masks;
    u16 remaining;

    if (gMusicPlayerRecords[arg0] != 0) {
        modes = gMusicPlayerRecords[arg0]->field8;
        masks = gMusicPlayerRecords[arg0]->fieldC;
        gMusicSyncFlags[arg0] = 0;
        while (osRecvMesg((OSMesgQueue *)(gMusicBeatQueues + arg0 * 0x18), &message, 0) == 0) {
            index = (s32)message & 7;
            if ((s32)message & 0x10) {
                if (index < 2) {
                    step = 0x514;
                    message = (void *)((s32)message >> 5);
                    if (gMusicBeatTime[arg0] != 0) {
                        gMusicBeatInterval[arg0] = (s32)message - gMusicBeatTime[arg0];
                    }
                    gMusicBeatTime[arg0] = (s32)message;
                    D_80041880[arg0] = (s32)message;
                }
                if (masks[index] != 0) {
                    remaining = masks[index];
                    bit = 0;
                    gMusicSyncFlags[arg0] |= remaining & 0x7F;
                    while (bit < 16 && remaining) {
                        if (remaining & 1) {
                            switch (modes[bit]) {
                            case 0:
                                gMusicBeatStates[arg0][bit] ^= 1;
                                gMusicBeatLevels[arg0][bit] = 0x8000;
                                gMusicBeatSteps[arg0][bit] = step;
                                break;
                            case 1:
                                gMusicBeatStates[arg0][bit] ^= 1;
                                step >>= 1;
                                if (gMusicBeatStates[arg0][bit] == 0) {
                                    gMusicBeatLevels[arg0][bit] = step * gFrameTicks + 0x8000;
                                }
                                gMusicBeatSteps[arg0][bit] = step;
                                break;
                            case 2:
                                gMusicBeatStates[arg0][bit & 7] ^= 1;
                                gMusicBeatStates[arg0][bit | 8] = gMusicBeatStates[arg0][bit & 7] ^ 1;
                                gMusicBeatLevels[arg0][bit & 7] = 0x8000;
                                gMusicBeatLevels[arg0][bit | 8] = 0x8000;
                                gMusicBeatSteps[arg0][bit] = 0;
                                break;
                            default:
                                gMusicBeatStates[arg0][bit] |= 1;
                                gMusicBeatLevels[arg0][bit] = step * gFrameTicks;
                                gMusicBeatSteps[arg0][bit] = step;
                                break;
                            }
                        }
                        bit++;
                        remaining >>= 1;
                    }
                }
                gMusicBeatPlayer = arg0;
            } else if (gMusicCueFlags & 1) {
                func_8507E7E4(gActors, 0x44, 1, 0x12, 5);
            }
        }
        if (gMusicPlayerRecords[arg0]->current == 0) {
            gMusicSyncFlags[arg0] |= 0x80;
            if (gMusicPlayerRecords[arg0]->pauseMode == 0) {
                func_80008F58(arg0);
                gMusicPlayerRecords[arg0]->pauseMode = 1;
            }
        } else if (gMusicPlayerRecords[arg0]->pauseMode == 1) {
            sequence_play(arg0);
            gMusicPlayerRecords[arg0]->pauseMode = 0;
        }
        for (bit = 0; bit != 16; bit++) {
            if (gMusicBeatLevels[arg0][bit] != 0) {
                gMusicBeatLevels[arg0][bit] -= gMusicBeatSteps[arg0][bit] * gFrameTicks;
                if (gMusicBeatLevels[arg0][bit] < 0) {
                    gMusicBeatLevels[arg0][bit] = 0;
                }
            }
        }
    }
}
s32 music_sync_reached(u8, SequenceRecordState *);
void music_queue_record(SequenceRecordState *, SequenceRecordState *);
void sequence_go_to_marker(u8, u8);
void sequence_fade_channel(u8, u8, u8, s32);
void sequence_find_markers(u8, u8, s32);
s32 sequence_load(u8, s32);

void music_update_player(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 status;
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 channel;
    s32 offset;
    SequenceRecordState *child;
    SequenceRecordState *owner;
    SequenceCallback callback;
    s32 i;

    channel = (u8)((u32 *)&arg0)[0];
    status = sequence_get_state((u8)((u32 *)&arg0)[0]);
    offset = (s32)((u32 *)&arg0)[0] * sizeof(*slot);
    slot = (SequenceRecordState **)&(*(u8 (*)[])gMusicPlayerRecords)[offset];
    record = *slot;
    if (record != 0) {
        if (record->jumpPoint != 0 &&
            music_sync_reached((u8)record->jumpSync, record->owner)) {
            sequence_go_to_marker(((u8 *)&channel)[3], (u8)((*slot)->jumpPoint - 1));
            record = *slot;
            if (((u32)record->volumeOverride) != 0) {
                record->current = ((u32)record->volumeOverride);
                (*slot)->target = ((u32)record->volumeOverride);
                record = *slot;
            }
            record->current4C = 0x7FFF;
            (*slot)->value = 0x7FFF;
            music_apply_volume((s32)((u32 *)&arg0)[0]);
            (*slot)->jumpPoint = 0;
            (*slot)->jumpSync = 0;
        }
        record = *slot;
        if (status == 0) {
            record->id = 0;
            record = *slot;
        }
        child = record->state;
        if (child != 0) {
            if (record->id == 0) {
                if (music_sync_reached((u8)child->startMask, child->owner)) {
                    (*slot)->id = -1;
                    music_clear_owner(*slot);
                    child = (*slot)->state;
                    if (child->id > 0) {
                        if (sequence_load(((u8 *)&channel)[3], child->id) == -1) {
                            (*slot)->state->owner = 0;
                            (*slot)->state->startMask = 0;
                            music_queue_record((*slot)->state, 0);
                            (*slot)->state = 0;
                            *slot = 0;
                        } else {
                            *slot = (*slot)->state;
                            (*slot)->index = (s32)((u32 *)&arg0)[0];
                            (*slot)->startMask = 0;
                            *(s32 *)((u8 *)gMusicBeatInterval + offset) = 0;
                            *(s32 *)((u8 *)gMusicBeatTime + offset) = 0;
                            *(s32 *)((u8 *)D_80041880 + offset) = 0;
                            record = *slot;
                            if (gMusicTuneInfo[record->id].markerCount != 0) {
                                sequence_find_markers(((u8 *)&channel)[3], gMusicTuneInfo[record->id].markerCount, 0x64);
                                record = *slot;
                            }
                            if (record->jumpPoint != 0) {
                                sequence_go_to_marker(((u8 *)&channel)[3], (u8)(record->jumpPoint - 1));
                                (*slot)->jumpPoint = 0;
                                record = *slot;
                            }
                            record->current = 0;
                            music_apply_volume((s32)((u32 *)&arg0)[0]);
                            sequence_play(((u8 *)&channel)[3]);
                            if ((*slot)->tuneOffChannels != 0) {
                                sequence_set_channels_enabled(((u8 *)&channel)[3], (*slot)->tuneOffChannels, 0);
                            }
                            i = 0;
                            do {
                                if ((*slot)->pad3C[i] != 0) {
                                    sequence_fade_channel(((u8 *)&channel)[3], (u8)i, (*slot)->pad3C[i], 1);
                                    (*slot)->pad3C[i] = 0;
                                }
                                i++;
                            } while (i != 16);
                        }
                    } else {
                        child->id = -1;
                        (*slot)->state->owner = 0;
                        (*slot)->state->startMask = 0;
                        (*slot)->index = -1;
                        *slot = 0;
                    }
                }
            } else if (music_sync_reached((u8)child->startMask, child->owner)) {
                (*slot)->pauseMode = 0;
                sequence_stop(((u8 *)&channel)[3]);
            }
            record = *slot;
        } else if (record->id == 0) {
            music_clear_owner(record);
            record = 0;
            (*slot)->id = -1;
            (*slot)->index = -1;
            *slot = 0;
        }
        if (record != 0) {
            if (record->id > 0) {
                callback = gMusicTuneInfo[record->id].callback;
                if (callback != 0) {
                    (*slot)->callbackState = callback(record->callbackState, ((u8 *)&channel)[3], arg1, arg2, arg3);
                    record = *slot;
                }
            }
            if (music_sync_reached((u8)record->fadeMask, record->owner)) {
                record = *slot;
                (*slot)->current4C = music_step_value(record->current4C, record->value, (u16)record->duration);
                record = *slot;
                (*slot)->current52 = music_step_value(record->current52, record->target54, (u16)record->duration56);
                record = *slot;
                (*slot)->current58 = music_step_value(record->current58, record->target5A, (u16)record->duration5C);
                (*slot)->fadeMask = 0;
            }
            music_apply_volume((s32)((u32 *)&arg0)[0]);
            record = *slot;
            if (record->ownerSync != 0 &&
                ((owner = record->owner) == 0 || owner == record || owner->id <= 0 ||
                 record->id <= 0 || owner->index < 0)) {
                record->ownerSync = 0;
                record = *slot;
                record->owner = record;
            }
        }
    }
}
s32 func_851F2CDC(void);
void music_update_beats(s32);
void music_update_player(s32, f32, f32, f32);

void music_update(f32 arg0, f32 arg1, f32 arg2) {
    SequenceVolumeEntry *entries;
    s32 mask5;
    s32 mask40;
    s32 mask34;
    s32 mask12;
    s32 i;
    s32 id;
    s32 flags;
    s32 mode;
    SequenceRecordState *record;

    mask5 = 0;
    mask40 = 0;
    mask34 = 0;
    mask12 = 0;
    if ((u8)gMusicPaused == 0) {
        entries = gMusicTuneInfo;
        for (i = 0; i < 3; i++) {
            record = gMusicPlayerRecords[i];
            if (record != 0) {
                id = record->id;
                if (id > 0) {
                    flags = entries[id].flags;
                    mode = flags & ~0xF0;
                    if (flags & 0x40) {
                        mask40 |= 1 << i;
                    }
                    if (mode == 5) {
                        mask5 |= 1 << i;
                    } else if (mode == 4 || mode == 3) {
                        mask34 |= 1 << i;
                    } else if (mode == 1 || mode == 2) {
                        mask12 |= 1 << i;
                    }
                }
            }
        }
        if (mask5 != 0) {
            music_fade_players(0x1770, 0x400, mask5 ^ 0xFF ^ mask40);
            music_fade_players(0x8000, 0x6400, mask5);
        } else if (mask34 != 0) {
            music_fade_players(0x1F4, 0x400, mask34 ^ 0xFF);
            music_fade_players(0x8000, 0x800, mask34);
        } else if (func_851F2CDC() == 1 &&
                   (gVoiceStream < 0x7D || gVoiceStream >= 0x81) &&
                   gVoiceStream < 0x1C9 && gVoiceStream != 0x170 &&
                   gVoiceStream != 0x171) {
            music_fade_players(0x36B0, 0x200, mask12 ^ 0xFF);
        } else {
            music_fade_players(0x8000, 0x800, 0xFF);
        }
        i = 0;
        do {
            music_update_beats(i);
            i++;
        } while (i < 3);
        i = 0;
        do {
            music_update_player(i, arg0, arg1, arg2);
            i++;
        } while (i != 3);
    }
}
void *music_find_record(s32);

void music_change(s32 arg0, s32 arg1, s32 arg2) {
    SequenceRecordState *outgoing;
    SequenceRecordState *incoming;
    s32 sync;

    outgoing = 0;
    incoming = 0;
    sync = 0;
    arg0 &= 0xFFF;
    arg1 &= 0xFFF;
    if (arg0 != 0 && music_find_record(arg0) != 0) {
        SequenceRecordState *record;
        SequenceRecordState *child;

        record = (SequenceRecordState *)music_find_player_record(arg0);
        if (record == 0) {
            return;
        }
        child = record->state;
        if (child != 0) {
            if (child->index == -1) {
                record->target54 = 0x8000;
                record->duration56 = 0x400;
                child->id = -1;
                record->state->index = -1;
                record->state = 0;
            }
            arg0 = 0;
            if (arg1 == 0) {
                return;
            }
            goto lookup_outgoing;
        } else if (record->pauseMode != 0 || record->target54 == 0) {
            record->target54 = 0x8000;
            record->current52 = 0;
            record->duration56 = 0x400;
            arg0 = 0;
            if (arg1 == 0) {
                return;
            }
lookup_outgoing:
            ;
        } else {
            return;
        }
    }
    if (arg1 != 0) {
        outgoing = (SequenceRecordState *)music_find_player_record(arg1);
    }
    if (outgoing != 0) {
        if (outgoing != 0 && outgoing->state != 0) {
            if (arg0 != 0) {
                return;
            }
        } else if (arg2 == 4 || arg2 == 6) {
            if (arg0 != 0) {
                incoming = music_alloc_record(arg0);
            }
            if (incoming != 0 || arg0 == 0) {
                if (arg0 != 0) {
                    SequenceVolumeEntry *entry;

                    entry = &gMusicTuneInfo[arg0];
                    if ((entry->flags & 0x20) && (gMusicTuneInfo[arg1].flags & 0x20)) {
                        sync = 1;
                    }
                    incoming->ownerSync = sync;
                    if (entry->flags & 8) {
                        incoming->target54 = 0x8000;
                        incoming->current52 = 0;
                        incoming->duration56 = 0x3C;
                    } else if (sync != 0) {
                        incoming->target54 = 0x8000;
                        incoming->current52 = 0;
                        incoming->duration56 = 0x100;
                    }
                    incoming->owner = outgoing;
                    incoming->startMask = 2;
                    music_queue_record(incoming, 0);
                }
                if (arg2 == 6) {
                    if (arg0 != 0) {
                        outgoing->fadeMask = 2;
                    }
                    outgoing->ownerSync = 0;
                    outgoing->owner = outgoing;
                    outgoing->target54 = 0;
                    if (gMusicTuneInfo[arg1].flags & 8) {
                        outgoing->duration56 = 0x28;
                        return;
                    }
                    outgoing->duration56 = 0xA0;
                    return;
                }
                incoming = music_alloc_record(0);
                if (incoming != 0) {
                    if (arg0 != 0) {
                        outgoing->fadeMask = 2;
                    }
                    outgoing->ownerSync = 0;
                    outgoing->owner = outgoing;
                    outgoing->target54 = 0;
                    if (sync != 0) {
                        outgoing->duration56 = 0x80;
                    } else {
                        outgoing->duration56 = 0x200;
                    }
                    incoming->startMask = 0x80;
                    incoming->owner = outgoing;
                    music_queue_record(incoming, outgoing);
                }
            }
        } else {
            goto simple_transition;
        }
        return;
    } else {
        goto fallback_lookup;
    }
fallback_lookup:
    if (arg1 != 0) {
        outgoing = music_find_record(arg1);
        if (outgoing != 0) {
            if (arg0 != 0) {
                bzero(outgoing, 0x64);
                outgoing->index = -1;
                if (arg0 < 0x96) {
                    outgoing->target = gMusicTuneInfo[arg0].volume;
                } else {
                    outgoing->target = 0x6590;
                }
                outgoing->current = outgoing->target;
                outgoing->value = outgoing->current4C = outgoing->current52 =
                    outgoing->target54 = outgoing->current58 =
                    outgoing->target5A = 0x8000;
                outgoing->field8 = gMusicBeatModes;
                outgoing->fieldC = gMusicBeatMasks;
                outgoing->owner = outgoing;
            } else {
                outgoing->startMask = 0x80;
            }
            outgoing->id = arg0;
            return;
        }
    }
simple_transition:
    if (arg0 != 0 || outgoing != 0) {
        incoming = music_alloc_record(arg0);
    }
    if (incoming != 0) {
        if (arg2 == 3) {
            incoming->target54 = 0x8000;
            incoming->current52 = 0;
            incoming->duration56 = 0x400;
        } else if (arg2 == 2) {
            incoming->startMask = 1;
            incoming->owner = outgoing;
        } else if (arg2 == 1) {
            incoming->startMask = 2;
            incoming->owner = outgoing;
        } else if (arg2 == 5) {
            incoming->startMask = 0x80;
            incoming->owner = outgoing;
            if (outgoing != 0) {
                outgoing->target54 = 0;
                outgoing->duration56 = 0x200;
            }
        }
        music_queue_record(incoming, outgoing);
    }
}
s32 music_get_playing_ids(s32 (*)[]);
void music_release_stopped(void);
void music_change(s32, s32, s32);

void music_stop(s32 arg0, s32 arg1) {
    s32 count;
    s32 i;
    s32 ids[3];
    s32 value;

    arg0 &= 0xFFF;
    if (arg0 == 0) {
        music_release_stopped();
        count = music_get_playing_ids(&ids);
        for (i = 0; i < count; i++) {
            value = ids[i];
            if (value > 0) {
                music_change(0, value, arg1);
            }
        }
    } else {
        music_change(0, arg0, arg1);
    }
}
s32 sequence_get_state(u8);

void music_release_stopped(void) {
    s32 index;

    for (index = 0; index < 12; index++) {
        if (gSoundTunes[index].index == -1) {
            if (gSoundTunes[index].id != -1) {
                gSoundTunes[index].id = -1;
            }
        } else if (sequence_get_state(gSoundTunes[index].index) == 0) {
            gMusicPlayerRecords[gSoundTunes[index].index] = 0;
            gSoundTunes[index].index = -1;
            gSoundTunes[index].id = -1;
        }
        gSoundTunes[index].state = 0;
    }
}
void *music_find_record(s32);

void music_set_volume(s32 arg0, s32 arg1, s32 arg2) {
    SequenceRecordState *record;

    record = music_find_record(arg0);
    if (record != 0) {
        record->value = arg1;
        if (arg2 == 1) {
            record->current4C = arg1;
            if (record->index >= 0) {
                music_apply_volume(record->index);
            }
        }
        if (arg2 >= 2) {
            s32 step;

            step = record->current4C - arg1;
            if (step < 0) {
                step = -step;
            }
            step /= arg2;
            if (step <= 0) {
                step = 2;
            } else if (step >= 0x8000) {
                step = 0x7FFF;
            }
            record->duration = step;
        } else {
            record->duration = 0x200;
        }
    }
}
s32 *music_find_player_record(s32);
void sequence_play(u8);
void func_80008F58(u8);
void music_apply_volume(s32);

void music_pause_tune(s32 arg0, s32 arg1) {
    SequenceRecordState *record;

    record = (SequenceRecordState *)music_find_player_record(arg0);
    if (record != 0) {
        if (record->pauseMode == 2 && arg1 == 0) {
            sequence_play((u8)record->index);
            record->pauseMode = 0;
            record->current = -1;
            music_apply_volume(record->index);
            return;
        }
        if (record->pauseMode != 2 && arg1 != 0) {
            if (record->pauseMode != 1) {
                func_80008F58((u8)record->index);
            }
            record->pauseMode = 2;
        }
    }
}
void *music_find_record(s32);

s32 music_has_no_successor(s32 arg0) {
    SequenceRecordState *record;

    arg0 &= 0xFFF;
    record = music_find_record(arg0);
    if (record != 0 && record->state == 0) {
        return 1;
    }
    return 0;
}

s32 func_8000E134(s32 arg0) {
    s32 mode;

    if (arg0 < 0x96) {
        mode = gMusicTuneInfo[arg0].flags & ~0xF0;
        if (mode == 1 || mode == 3) {
            return 1;
        }
    }
    return 0;
}
void music_stop_for_skip(void) {
    s32 index;
    SequenceRecordState *related;
    s32 id;

    index = 0;
    do {
        id = gSoundTunes[index].id;
        if (id > 0) {
            if (((gMusicTuneInfo[id].flags & ~0xF0) == 1 || (gMusicTuneInfo[id].flags & ~0xF0) == 3) && gSoundTunes[index].index == -1) {
                gSoundTunes[index].id = -1;
            }
        }
        index++;
    } while (index < 12);
    index = 0;
    do {
        if (gSoundTunes[index].id > 0) {
            related = gSoundTunes[index].state;
            if (related != 0 && related->id == -1) {
                gSoundTunes[index].state = 0;
            }
            related = gSoundTunes[index].owner;
            if (related != 0 && related->id == -1) {
                gSoundTunes[index].owner = 0;
            }
        }
        index++;
    } while (index < 12);
    index = 0;
    do {
        id = gSoundTunes[index].id;
        if (id > 0) {
            if (((gMusicTuneInfo[id].flags & ~0xF0) == 1 || (gMusicTuneInfo[id].flags & ~0xF0) == 3) && gSoundTunes[index].index != -1) {
                music_stop(id, 4);
            }
        }
        index++;
    } while ((SequenceRecordState *)gMusicBeatQueues != &gSoundTunes[index]);
}

void music_set_paused(s32 arg0) {
    s32 i;
    u8 channel;

    for (i = 0; i < 3; i++) {
        if (gMusicPlayerRecords[i] != 0 && gMusicPlayerRecords[i]->id > 0 && gMusicPlayerRecords[i]->pauseMode == 0) {
            if (arg0 != 0) {
                channel = i;
                sequence_set_volume(channel, 0);
                if (!(gMusicTuneInfo[gMusicPlayerRecords[i]->id].flags & 0x10)) {
                    func_80008F58(channel);
                }
            } else {
                if (!(gMusicTuneInfo[gMusicPlayerRecords[i]->id].flags & 0x10)) {
                    sequence_play((u8)i);
                }
                gMusicPlayerRecords[i]->current = -1;
                music_apply_volume(i);
            }
        }
    }
    gMusicPaused = arg0;
}
void music_set_target_volume(s32 arg0, s32 volume) {
    SequenceRecordState *record;

    if (volume >= 0x8000) {
        volume = 0x7FFF;
    } else if (volume < 0) {
        volume = 0;
    }
    record = music_find_record(arg0);
    if (record != 0) {
        if (record->index < 0) {
            record->current = volume;
        }
        record->target = volume;
    }
}
void sequence_set_channels_volume(u8, s32, u8);

s32 music_set_channel_volume(s32 arg0, s32 volume, s32 arg2, s32 duration) {
    SequenceRecordState *record;
    s32 i;

    record = music_find_record(arg0);
    volume = volume * 0xFF / 100;
    if (volume >= 0x100) {
        volume = 0xFF;
    } else if (volume < 0) {
        volume = 0;
    }
    if (record != 0) {
        if (record->index >= 0) {
            if (duration < 0) {
                sequence_set_channels_volume((u8)record->index, arg2, volume);
                return 1;
            }
            sequence_fade_channels((u8)record->index, arg2, volume, duration);
            return 1;
        }
        if (volume == 0) {
            record->tuneOffChannels |= arg2;
        } else if (volume > 0) {
            record->tuneOffChannels &= ~arg2;
        }
        i = 0;
        while (arg2 != 0) {
            if (arg2 & 1) {
                record->pad3C[i] = volume;
            }
            i++;
            arg2 >>= 1;
        }
        return 1;
    }
    return 0;
}
void sequence_set_channels_volume(u8, s32, u8);

s32 music_set_channels_percent(s32 arg0, s32 arg1, s32 arg2) {
    SequenceRecordState *record;

    record = music_find_record(arg0);
    if (record != 0) {
        if (record->index >= 0) {
            if (arg1 >= 0x65) {
                arg1 = 0x64;
            } else if (arg1 < 0) {
                arg1 = 0;
            }
            sequence_set_channels_volume((u8)record->index, arg2, arg1 * 0xFF / 100);
            return 1;
        }
        if (arg1 <= 0) {
            record->tuneOffChannels |= arg2;
            return 1;
        }
        if (arg1 > 0) {
            record->tuneOffChannels &= ~arg2;
            return 1;
        }
    }
    return 0;
}
void sequence_go_to_marker(u8, u8);

s32 music_jump_to_marker(s32 arg0, s32 jumpPoint, s32 jumpSync, s32 arg3) {
    SequenceRecordState *record;
    SequenceRecordState *owner;

    record = music_find_record(arg0);
    owner = 0;
    if (arg3 >= 0) {
        owner = music_find_record(arg3);
    }
    if (record != 0) {
        if (jumpSync == 0 && record->index >= 0) {
            sequence_go_to_marker(record->index, jumpPoint - 1);
            return 1;
        }
        record->jumpPoint = jumpPoint;
        record->jumpSync = jumpSync;
        if (owner != 0) {
            record->owner = owner;
        }
        return 1;
    }
    return 0;
}
void func_80008A94(u8, s32, s32);

s32 func_8000E704(s32 arg0, s32 arg1, s32 arg2) {
    s32 *record;

    record = music_find_player_record(arg0);
    if (record != 0 && *record >= 0) {
        func_80008A94((u8)*record, arg2, arg1);
        return 1;
    }
    return 0;
}

void func_8000E75C(s32 arg0) {
    D_8002B070 = arg0 >> 1;
}

s32 music_get_cue(s32 *arg0, s32 *arg1) {
    if (arg0 != 0) {
        *arg0 = gMusicCueValue;
    }
    if (arg1 != 0) {
        *arg1 = gMusicCueDetail;
    }
    return gMusicCueFlags;
}
void music_post_cue(s32 arg0, s32 arg1) {
    if (((u32)arg0 & 1U) == 1U) {
        gMusicCueFlags |= 1;
    } else if (arg0 & 2) {
        gMusicCueValue += arg1;
        gMusicCueDetail++;
    } else if (arg0 & 4) {
        gMusicCueValue = arg1 + 1;
        gMusicCueFlags |= 4;
    } else if (arg0 & 8) {
        gMusicCueDetail = arg1 >> 8;
        arg1 &= 0xFF;
        if (arg1 == 0 || arg1 == 4 || arg1 == 5) {
            gMusicCueValue = 2;
        } else if (arg1 == 0xA) {
            gMusicCueValue = 1;
        } else {
            gMusicCueValue = 3;
        }
    } else if (arg0 & 0x10) {
        gMusicCueFlags |= 0x10;
    }
}
void func_8000E8C4(s32 arg0) {
    if ((arg0 & 1) == 1) {
        gMusicCueFlags &= ~1;
    }
}

s32 music_get_sync_flags(s32 arg0) {
    s32 *record;

    record = music_find_player_record(arg0);
    if (record != 0 && *record >= 0) {
        return gMusicSyncFlags[*record];
    }
    return 0;
}
void sequence_stop(u8);

void music_reset(void) {
    u32 i;
    s32 j;
    s32 index;

    for (i = 0; i < 3; i++) {
        for (j = 0; j != 16; j++) {
            gMusicBeatLevels[i][j] = 0x8000;
            gMusicBeatSteps[i][j] = 0x100;
        }
        sequence_stop(i);
        gMusicPlayerRecords[i] = 0;
        gMusicBeatInterval[i] = 0;
        gMusicBeatTime[i] = 0;
        D_80041880[i] = 0;
    }
    bzero(gSoundTunes, 0x4B0);
    gMusicBeatPlayer = 0;
    for (index = 0; index < 12; index++) {
        gSoundTunes[index].id = -1;
    }
}

u16 music_play_sound_option(s32 arg0) {
    u16 selection;

    if (arg0 == 0) {
        selection = 0x52;
    } else if (arg0 == 2) {
        selection = 0x51;
    } else if (arg0 == 1) {
        selection = 0x53;
    }
    music_change(selection, 0, 0);
    return selection;
}
