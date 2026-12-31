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
    void *beatModes;
    void *beatMasks;
    struct SequenceRecordState *owner;
    u8 ownerSync;
    u8 pauseMode;
    u8 unk_16[2];
    s32 startMask;
    s32 fadeMask;
    s32 jumpSync;
    s32 jumpPoint;
    s32 volumeOverride;
    s32 baseVolume;
    s32 outputVolume;
    s32 callbackState;
    s32 tuneOffChannels;
    u8 pendingChannelVolumes[0x10];
    u16 tuneGain;
    u16 tuneTarget;
    s16 tuneStep;
    u16 fadeGain;
    u16 fadeTarget;
    s16 fadeStep;
    u16 mixGain;
    u16 mixTarget;
    s16 mixStep;
    u8 unk_5E[2];
    struct SequenceRecordState *queuedRecord;
} SequenceRecordState;

extern SequenceRecordState *gMusicPlayerRecords[];
extern SequenceRecordState *gMusicPlayerRecordsEnd[];

s32 *music_find_player_record(s32 tuneId) {
    s32 index;

    index = 0;
    for (;;) {
        if (gMusicPlayerRecords[index] != 0 && tuneId == gMusicPlayerRecords[index]->id) {
            return (s32 *)gMusicPlayerRecords[index];
        }
        index++;
        if (gMusicPlayerRecordsEnd == &gMusicPlayerRecords[index]) {
            return 0;
        }
    }
}
void *music_find_record(s32 tuneId) {
    s32 index;
    SequenceRecordState *child;

    index = 0;
    do {
        if (gMusicPlayerRecords[index] != 0 && tuneId == gMusicPlayerRecords[index]->id) {
            return gMusicPlayerRecords[index];
        }
        index++;
    } while (index < 3);
    index = 0;
    for (;;) {
        if (gMusicPlayerRecords[index] != 0) {
            child = gMusicPlayerRecords[index]->queuedRecord;
            if (child != 0 && tuneId == child->id) {
                return child;
            }
        }
        index++;
        if (gMusicPlayerRecordsEnd == &gMusicPlayerRecords[index]) {
            return 0;
        }
    }
}
void music_clear_owner(SequenceRecordState *owner) {
    s32 index;
    SequenceRecordState *child;

    index = 0;
    for (;;) {
        if (gMusicPlayerRecords[index] != 0) {
            if (owner == gMusicPlayerRecords[index]->owner) {
                gMusicPlayerRecords[index]->owner = gMusicPlayerRecords[index];
            }
            child = gMusicPlayerRecords[index]->queuedRecord;
            if (child != 0 && owner == child->owner) {
                child->owner = child;
            }
        }
        index++;
        if (gMusicPlayerRecordsEnd == &gMusicPlayerRecords[index]) {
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
s32 music_update_cue_and_cavern_runtime(s32, s32, s32, s32);
s32 music_update_underwater_volume_runtime(s32, s32, s32, s32);
s32 music_update_molehole_runtime(s32, u8, f32, f32, f32);
s32 music_update_near_cue_channels_runtime(s32, s32, f32, f32, f32);
s32 music_update_far_cue_channels_runtime(s32, s32, f32, f32, f32);
s32 music_init_channel_control_runtime(s32, s32, s32, s32);
s32 music_update_texture_swings_runtime(s32, s32, s32, s32);
s32 music_update_harbour_runtime(s32, s32, f32, f32, f32);
s32 music_update_frontend_runtime(u32, s32, s32, s32);
s32 music_update_frontend_cue_runtime(s32, u8, s32, s32);
s32 music_update_cue_channels_runtime(s32, u8, f32, f32, f32);
s32 music_update_rock_solid_runtime(s32, s32, f32, s32, f32);
s32 music_update_underwater_runtime(s32, s32, s32, s32);
s32 music_update_u_bend_runtime(s32, s32, s32, s32);
s32 music_update_bronto_throat_runtime(s32, s32, s32, s32);

s32 gMusicRockSolidState = 0;
/* One entry for each of the 150 sequences. */
SequenceVolumeEntry gMusicTuneInfo[150] = {
    { 18000, 0, 0, 0 },
    { 14400, 0x20, (SequenceCallback)music_update_cue_and_cavern_runtime, 1 },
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
    { 18000, 0, (SequenceCallback)music_update_underwater_volume_runtime, 0 },
    { 18000, 0x4, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x10, (SequenceCallback)music_update_molehole_runtime, 0 },
    { 18000, 0x1, (SequenceCallback)music_init_channel_control_runtime, 0 },
    { 18000, 0x85, 0, 0 },
    { 25000, 0x85, 0, 0 },
    { 21000, 0x85, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x52, (SequenceCallback)music_update_texture_swings_runtime, 0 },
    { 28000, 0x1, 0, 0 },
    { 32000, 0, 0, 0 },
    { 18000, 0, 0, 0 },
    { 32700, 0x1, 0, 0 },
    { 13000, 0x10, 0, 0 },
    { 24000, 0x10, 0, 0 },
    { 18000, 0x10, 0, 0 },
    { 32000, 0x10, (SequenceCallback)music_update_harbour_runtime, 0 },
    { 320, 0x2, (SequenceCallback)music_update_frontend_runtime, 0 },
    { 260, 0x2, (SequenceCallback)music_update_frontend_cue_runtime, 0 },
    { 32767, 0x10, (SequenceCallback)music_update_cue_channels_runtime, 0 },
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
    { 18000, 0x30, (SequenceCallback)music_update_rock_solid_runtime, 0 },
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
    { 12000, 0x10, (SequenceCallback)music_update_underwater_runtime, 0 },
    { 18000, 0x10, (SequenceCallback)music_update_near_cue_channels_runtime, 0 },
    { 18000, 0x1, 0, 0 },
    { 28000, 0x1, 0, 0 },
    { 28000, 0x1, 0, 0 },
    { 24000, 0, 0, 0 },
    { 24000, 0, 0, 0 },
    { 24000, 0, 0, 0 },
    { 18000, 0x10, (SequenceCallback)music_update_u_bend_runtime, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 18000, 0x1, 0, 0 },
    { 16000, 0, (SequenceCallback)music_update_bronto_throat_runtime, 0 },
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
    { 18000, 0x10, (SequenceCallback)music_update_cue_channels_runtime, 0 },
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
    { 32767, 0x10, (SequenceCallback)music_update_far_cue_channels_runtime, 0 },
    { 18000, 0x3, 0, 0 },
    { 18000, 0, 0, 0 },
};
/* What each of the eight bits of a queue message does, and the bits each of
 * its eight kinds sets; every record starts with pointers to these two. */
s32 gMusicBeatModes[8] = { 1, 0, 0, 0, 0, 0, 0, 0 };
u16 gMusicBeatMasks[8] = { 1, 3, 4, 8, 16, 32, 0, 0 };
extern SequenceRecordState gSoundTunes[];
void bzero(void *, s32);

SequenceRecordState *music_alloc_record(s32 tuneId) {
    s32 index;

    index = 0;
    for (;;) {
        if (gSoundTunes[index].id == -1) {
            bzero(&gSoundTunes[index], 0x64);
            gSoundTunes[index].index = -1;
            if (tuneId < 0x96) {
                gSoundTunes[index].baseVolume = gMusicTuneInfo[tuneId].volume;
            } else {
                gSoundTunes[index].baseVolume = 0x6590;
            }
            gSoundTunes[index].outputVolume = gSoundTunes[index].baseVolume;
            gSoundTunes[index].tuneTarget = gSoundTunes[index].tuneGain = gSoundTunes[index].fadeGain =
                gSoundTunes[index].fadeTarget = gSoundTunes[index].mixGain = gSoundTunes[index].mixTarget = 0x8000;
            gSoundTunes[index].id = tuneId;
            gSoundTunes[index].beatModes = gMusicBeatModes;
            gSoundTunes[index].beatMasks = gMusicBeatMasks;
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

void music_queue_record(SequenceRecordState *queued, SequenceRecordState *current) {
    SequenceRecordState *found;
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 i;

    found = 0;
    i = 0;
    if (((SequenceRecordState **)&current)[0] != 0) {
        record = ((SequenceRecordState **)&current)[0]->queuedRecord;
        if (record != 0 && queued != record) {
            if (record->id == queued->id) {
                queued->id = -1;
                return;
            }
            record->id = -1;
        }
        ((SequenceRecordState **)&current)[0]->queuedRecord = queued;
        return;
    }
    do {
        if (found == 0 && ((slot = &gMusicPlayerRecords[i], record = *slot) == 0 ||
                          (record->id <= 0 && record->queuedRecord == 0))) {
            found = music_alloc_record(0);
            if (found != 0) {
                found->index = i;
                found->queuedRecord = queued;
                *slot = found;
            } else {
                queued->id = -1;
                return;
            }
        } else if (found == 0) {
            slot = &gMusicPlayerRecords[i];
            record = *slot;
            if (record != 0 && record->queuedRecord != 0 && record->queuedRecord->id == 0) {
                found = (SequenceRecordState *)-1;
                music_clear_owner(record->queuedRecord);
                (*slot)->queuedRecord->id = -1;
                (*slot)->queuedRecord->index = -1;
                (*slot)->queuedRecord = queued;
            }
        }
        i++;
    } while (i != 3);
}
s32 music_get_playing_ids(s32 (*ids)[]) {
    s32 count;
    s32 index;

    count = 0;
    for (index = 0; index < 12; index++) {
        if (gSoundTunes[index].id != -1 && gSoundTunes[index].index != -1 && count < 3) {
            (*ids)[0] = gSoundTunes[index].id;
            ids = (s32 (*)[])(*ids + 1);
            count++;
        }
    }
    return count;
}
void sequence_set_channel_notifications(u8, s32, u8);
void sequence_set_channels_enabled(u8, s32, s32);
void sequence_fade_channels(u8, s32, u8, s32);
void sound_set_filter(s32);
s32 music_send_control_5c(s32, s32, s32);

s32 music_update_cue_and_cavern(s32 state, s32 player, s32 focusXBits, s32 focusYBits) {
    s32 cavernFlag;
    SequenceRecordState *record;

    cavernFlag = state & 2;
    state &= 1;
    record = gMusicPlayerRecords[(u8)player];
    if (record == 0 || record->outputVolume < 0x1F4) {
        gMusicCueFlags &= ~1;
    }
    if (gMusicCueFlags & 1) {
        if (state == 0) {
            sequence_set_channels_enabled(((u8 *)&player)[3], 0x8000, 1);
            if (gLevel == LEVEL_W1_BARN_INSIDE || gLevel == LEVEL_W1_BARN_OUTSIDE) {
                sequence_fade_channels(((u8 *)&player)[3], 0x7000, 0, 0);
            } else if (gLevel != LEVEL_W1_DOG_FISH) {
                sequence_fade_channels(((u8 *)&player)[3], 0xCA, 0, 0);
            }
            sequence_set_channel_notifications(((u8 *)&player)[3], 0xF, 1);
        }
        state = 1;
    } else if (state != 0) {
        sequence_set_channels_enabled(((u8 *)&player)[3], 0x8000, 0);
        if (gLevel == LEVEL_W1_BARN_INSIDE || gLevel == LEVEL_W1_BARN_OUTSIDE) {
            sequence_fade_channels(((u8 *)&player)[3], 0x7000, 0xFF, 0);
        } else if (gLevel != LEVEL_W1_DOG_FISH) {
            sequence_fade_channels(((u8 *)&player)[3], 0xCA, 0xFF, 0);
        }
        sequence_set_channel_notifications(((u8 *)&player)[3], 0xF, 0);
        state = 0;
    }
    if (gLevel == LEVEL_W1_BEE_CAVERN) {
        sound_set_filter(4);
        if (cavernFlag == 0) {
            cavernFlag = 2;
            music_send_control_5c(1, 1, 0xFFFF);
        }
    } else if (cavernFlag != 0) {
        music_send_control_5c(1, 0, 0xFFFF);
        cavernFlag = 0;
    }
    return cavernFlag | state;
}
void music_set_target_volume(s32, s32);

s32 music_update_underwater_volume(s32 callbackState, s32 player, s32 focusXBits, s32 focusYBits) {
    s32 flag;

    flag = gCameras->specialFlags & 1;
    if (flag != 0 && callbackState == 0) {
        callbackState = 1;
        music_set_target_volume(0x10, 0x3E8);
    } else if (flag == 0 && callbackState != 0) {
        callbackState = 0;
        music_set_target_volume(0x10, 0x4650);
    }
    return callbackState;
}
s32 music_update_cue_channels(s32, u8, f32, f32, f32);
s32 music_set_channel_volume(s32, s32, s32, s32);
s32 music_set_channels_percent(s32, s32, s32);
void music_set_volume(s32, s32, s32);

s32 music_update_molehole(s32 callbackState, u8 player, f32 focusX, f32 focusY, f32 focusZ) {
    s32 volume;

    if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
        if ((callbackState & 1) && gMusicCueDetail == 0) {
            music_set_channel_volume(0x13, 0, 0x1000, 0);
            callbackState &= ~1;
        } else if (gMusicCueDetail != 0) {
            volume = gMusicCueValue / gMusicCueDetail / 80;
            if (volume >= 0x65) {
                volume = 0x64;
            }
            music_set_channels_percent(0x13, volume, 0x1000);
            callbackState |= 1;
        }
        gMusicCueValue = 0;
        gMusicCueDetail = 0;
        if (!(callbackState & 2)) {
            music_set_volume(0x13, 0, 1);
            music_set_volume(0x13, 0x8000, 0);
            callbackState |= 2;
        }
        return callbackState;
    }
    return music_update_cue_channels(callbackState, player, focusX, focusY, focusZ);
}
s32 music_set_channels_percent(s32, s32, s32);
s32 music_update_cue_channels(s32, u8, f32, f32, f32);
s32 sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);

s32 music_update_near_cue_channels(s32 packedState, s32 player, f32 focusX, f32 focusY, f32 focusZ) {
    s32 volume;
    s32 pan;
    s32 state;

    state = packedState & 0xFFFFFF;
    packedState &= 0xFF000000;
    volume = 0;
    sound_get_listener_volume_and_pan(0, -0x179, 0x2023, 0x7FFF, 0xFA0, 0xBB8,
                  &pan, &volume, 0);
    volume = (volume << 16) & 0xFF000000;
    if (packedState != volume) {
        packedState = volume;
        music_set_channels_percent(0x4D, (u32)volume >> 24, 0x6000);
    }
    state = music_update_cue_channels(state, (u8)player, focusX, focusY, focusZ);
    state &= 0xFFFFFF;
    packedState |= state;
    return packedState;
}
s32 music_update_far_cue_channels(s32 packedState, s32 player, f32 focusX, f32 focusY, f32 focusZ) {
    s32 volume;
    s32 pan;
    s32 state;

    state = packedState & 0xFFFFFF;
    packedState &= 0xFF000000;
    volume = 0;
    sound_get_listener_volume_and_pan(0, 0, 0, 0x7FF8, 0xE74, 0xA28, &pan, &volume, 0);
    volume = ((0x7FFF - volume) << 16) & 0xFF000000;
    if (packedState != volume) {
        packedState = volume;
        music_set_channels_percent(0x93, (u32)volume >> 24, 0x6000);
    }
    state = music_update_cue_channels(state, (u8)player, focusX, focusY, focusZ);
    state &= 0xFFFFFF;
    packedState |= state;
    return packedState;
}
s32 music_send_control_5c(s32, s32, s32);

s32 music_init_channel_control(s32 initialized, s32 player, s32 focusXBits, s32 focusYBits) {
    if (initialized == 0) {
        music_send_control_5c(0x14, 1, 0xFFFF);
        initialized = 1;
    }
    return initialized;
}
u8 sequence_get_channel_fade_volume(u8, u8);
void texture_swings_set_target(s32);

s32 music_update_texture_swings(s32 callbackState, s32 player, s32 focusXBits, s32 focusYBits) {
    s32 value;
    u8 first;

    first = sequence_get_channel_fade_volume(((u8 *)&player)[3], 0);
    value = sequence_get_channel_fade_volume(((u8 *)&player)[3], 6) + first + 1;
    if (value >= 0x100) {
        value = 0xFF;
    } else if (value < 0x10) {
        value = 1;
    }
    if (value != callbackState) {
        texture_swings_set_target(value - 1);
        callbackState = value;
    }
    return callbackState;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 zone_test_actor_by_index(u32, u32);
void sequence_fade_channels(u8, s32, u8, s32);
void sequence_set_channels_volume(u8, s32, u8);

s32 music_update_harbour(s32 callbackState, s32 player, f32 focusX, f32 focusY, f32 focusZ) {
    f32 distance;
    u8 volume;

    if (callbackState == 0) {
        sequence_fade_channels(((u8 *)&player)[3], 3, 0x10, 0);
        sequence_set_channels_volume(((u8 *)&player)[3], 4, 0);
        callbackState = 1;
    } else if (gLevel == LEVEL_W2_HARBOUR) {
        focusX -= 24.0f;
        focusZ -= 3015.0f;
        distance = focusX * focusX + focusZ * focusZ;
        if (36000000.0f < distance) {
            volume = 4;
        } else {
            volume = (u8)((6000.0f - sqrtf(distance)) * 0.041833334f) + 4;
        }
        if (callbackState != volume) {
            sequence_set_channels_volume(((u8 *)&player)[3], 3, volume);
        }
        if (zone_test_actor_by_index(0, 0x4041) == 0) {
            distance = 1290.0f - focusY;
            if (1290.0f < focusY) {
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
        if (volume != sequence_get_channel_fade_volume(((u8 *)&player)[3], 2)) {
            sequence_set_channels_volume(((u8 *)&player)[3], 4, volume);
        }
    }
    return callbackState;
}
void sequence_set_channel_behind(u8, u8, u8);
void sequence_set_channel_pan(u8, u8, u8);
void sequence_set_channels_volume(u8, s32, u8);
void sequence_stop(u8);
void sound_set_filter(s32);

s32 music_update_frontend(u32 callbackState, s32 player, s32 focusXBits, s32 focusYBits) {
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
    mode = callbackState & 3;
    packed = callbackState >> 8;
    if (!(callbackState & 0x80)) {
        music_set_target_volume(0x22, 0x5DC0);
        if (gCutsceneState[0] == 1) {
            music_set_volume(0x22, 0x14, 1);
        }
        callbackState = 0x80;
        initialized = 1;
    }
    if (gLevel != LEVEL_FRONTEND) {
        sequence_stop(((u8 *)&player)[3]);
        return callbackState;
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
        sequence_set_channels_volume(((u8 *)&player)[3], 6, volume);
    }
    if (pan != (packed & 0xFF)) {
        panChanged = 1;
        sequence_set_channel_pan(((u8 *)&player)[3], 1, pan & 0x7F);
        sequence_set_channel_pan(((u8 *)&player)[3], 2, pan & 0x7F);
        sequence_set_channel_behind(((u8 *)&player)[3], 1, (u32)pan >> 7);
        sequence_set_channel_behind(((u8 *)&player)[3], 2, (u32)pan >> 7);
    }
    packed = (pan << 8) | (volume << 16);
    sound_get_listener_volume_and_pan(-0x40, 0, 0x21F, 0x7FFF, 0xBB8, 0x12C, &pan, &volume, 0);
    if (volumeChanged != 0) {
        if ((u32)volume < 0x4000) {
            volume = 0x4000;
        }
        sequence_set_channels_volume(((u8 *)&player)[3], 1, (u8)((u32)volume >> 8));
    }
    if (panChanged != 0) {
        sequence_set_channel_pan(((u8 *)&player)[3], 0, 0x40);
        sequence_set_channel_behind(((u8 *)&player)[3], 0, 0);
    }
    sound_get_listener_volume_and_pan(-0x126, 0, 0x290, 0x7FFF, 0xBB8, 0x12C, &pan, &volume, 0);
    if (volumeChanged != 0) {
        if ((u32)volume < 0x4000) {
            volume = 0x4000;
        }
        sequence_set_channels_volume(((u8 *)&player)[3], 0x18, (u8)((u32)volume >> 8));
    }
    if (panChanged != 0) {
        sequence_set_channel_pan(((u8 *)&player)[3], 3, pan & 0x7F);
        sequence_set_channel_pan(((u8 *)&player)[3], 4, pan & 0x7F);
        sequence_set_channel_behind(((u8 *)&player)[3], 3, (u32)pan >> 7);
        sequence_set_channel_behind(((u8 *)&player)[3], 4, (u32)pan >> 7);
    }
    if (mode != gMusicCueValue) {
        switch (gMusicCueValue) {
        case 1:
            countdown = callbackState & 0x7C;
            if (countdown != 0) {
                countdown -= (gFrameTicks >> 1) * 4;
                if (countdown <= 0) {
                    music_send_control_5c(0x22, 0, 0xFFFF);
                    callbackState = 0x81;
                } else {
                    callbackState = countdown | 0x80;
                }
            }
            music_set_channel_volume(0x22, 0x64, 0xFE0, 0);
            break;
        case 2:
            callbackState = 0xF8;
            sound_set_filter(4);
            music_send_control_5c(0x22, 1, 0xFFFF);
            music_set_channel_volume(0x22, 0, 0xFE0, initialized);
            break;
        }
    }
    return callbackState | packed;
}
void rain_set_mode(s32);
void sequence_fade_channels(u8, s32, u8, s32);
void sequence_set_channels_volume(u8, s32, u8);
void sequence_stop(u8);

s32 music_update_frontend_cue(s32 state, u8 player, s32 focusXBits, s32 focusYBits) {
    s32 lastCue;

    if (!(state & 0x80)) {
        state |= 0x80;
        if (gCutsceneState[0] != 1) {
            sequence_set_channels_volume(player, 0x1E, 1);
            sequence_set_channels_volume(player, 1, 1);
            music_set_target_volume(0x23, 0x61A8);
        } else if (gCutsceneIndex[0] == 3) {
            music_set_target_volume(0x23, 0xFA);
            rain_set_mode(2);
        } else if (gCutsceneIndex[0] == 6) {
            sequence_set_channels_volume(player, 0x1E, 1);
            sequence_set_channels_volume(player, 1, 0x40);
            rain_set_mode(2);
        } else {
            music_set_target_volume(0x23, 0x61A8);
        }
        return state;
    }
    lastCue = state & 0x7F;
    if (gLevel != LEVEL_FRONTEND) {
        sequence_stop(player);
    } else if (lastCue != gMusicCueValue) {
        switch (gMusicCueValue) {
        case 1:
            sequence_fade_channels(player, 0x1E, 0, 0);
            sequence_fade_channels(player, 1, 0x40, 0);
            break;
        case 2:
            sequence_fade_channels(player, 0x18, 0xFF, 0);
            sequence_fade_channels(player, 6, 0, 0);
            sequence_fade_channels(player, 1, 1, 0);
            break;
        }
        state = gMusicCueValue | 0x80;
    }
    return state;
}
void sequence_disable_channel(u8, s32);
void sequence_set_channel_behind(u8, u8, u8);
void sequence_set_channel_pan(u8, u8, u8);
void sequence_set_channel_volume(u8, u8, u8);

s32 music_update_cue_channels(s32 callbackState, u8 player, f32 focusX, f32 focusY, f32 focusZ) {
    s32 oldMode;
    s32 mode;
    s32 countdown;
    u32 upper;
    s32 oldLow;
    u32 fade;
    s32 low;
    s32 high;
    s32 oldHigh;

    upper = (u32)callbackState >> 8;
    mode = oldMode = callbackState & 3;
    countdown = ((u32)callbackState >> 2) & 0x3F;
    oldLow = upper & 0xFF;
    oldHigh = ((u32)callbackState >> 16) & 0xFF;
    fade = callbackState & 0xFF000000;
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
            sequence_disable_channel(((u8 *)&player)[0], oldMode + 9);
        }
        if (mode != 0) {
            sequence_set_channel_volume(((u8 *)&player)[0], (u8)(mode + 9), (u8)low);
            sequence_set_channel_behind(((u8 *)&player)[0], (u8)(mode + 9), (u8)(high >> 7));
            sequence_set_channel_pan(((u8 *)&player)[0], (u8)(mode + 9), high & 0x7F);
        }
    } else if (oldMode != 0 && gMusicCueValue != 0 && upper != gMusicCueDetail) {
        if (low != oldLow) {
            sequence_set_channel_volume(((u8 *)&player)[0], (u8)(oldMode + 9), (u8)low);
        }
        if (high != oldHigh) {
            if ((high ^ oldHigh) & 0x80) {
                sequence_set_channel_behind(((u8 *)&player)[0], (u8)(mode + 9), (u8)(high >> 7));
            }
            sequence_set_channel_pan(((u8 *)&player)[0], (u8)(mode + 9), high & 0x7F);
        }
    }
    if (gMusicCueFlags & 0x10) {
        gMusicCueFlags &= ~0x10;
        if (fade == 0) {
            sequence_set_channels_volume(((u8 *)&player)[0], 0xC0, 0x80);
        }
        fade = 0xFF000000;
    }
    if (fade != 0) {
        upper = ((u32)gFrameTicks << 23) & 0xFF000000;
        if (upper < fade) {
            fade -= upper;
        } else {
            sequence_fade_channels(((u8 *)&player)[0], 0xC0, 0, 0x5A);
            fade = 0;
        }
    }
    gMusicCueValue = 0;
    return (countdown * 4) | mode | (low << 8) | (high << 16) | fade;
}
f32 sqrtf(f32);
s32 *music_find_player_record(s32);
void music_change(s32, s32, s32);

s32 music_update_rock_solid(s32 callbackState, s32 player, f32 focusX, s32 focusYBits, f32 focusZ) {
    f32 distance;
    f32 value;

    if (gLevel == LEVEL_W1_ROCK_SOLID) {
        if (callbackState != 2) {
            if (music_find_player_record(9) == 0) {
                music_send_control_5c(0x3E, 0, 0xFFFF);
                music_set_target_volume(0x3E, 0x7FFF);
                music_change(0x3D, 0x3E, 4);
            }
            return 2;
        }
        return 0;
    }
    if (gMusicRockSolidState == 0) {
        gMusicRockSolidState = 1;
    }
    if (callbackState != gMusicRockSolidState) {
        callbackState = gMusicRockSolidState;
    }
    focusX -= -4000.0f;
    value = 24000.0f - sqrtf(focusX * focusX + focusZ * focusZ) * 10.0f;
    distance = value;
    if (distance < 100.0f) {
        value = 100.0f;
    } else if (24000.0f < distance) {
        value = 24000.0f;
    }
    music_set_target_volume(0x3E, (s32)value);
    return callbackState;
}

s32 music_update_underwater(s32 callbackState, s32 player, s32 focusXBits, s32 focusYBits) {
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
    if ((u16)(result.value != callbackState)) {
        music_set_target_volume(0x54, result.value);
    }
    return result.value | 0x80000000;
}
s32 sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);

s32 music_update_u_bend(s32 callbackState, s32 player, s32 focusXBits, s32 focusYBits) {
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
    if ((u16)(value != callbackState)) {
        music_set_target_volume(0x54, value);
    }
    return value | 0x80000000;
}
void sound_set_filter(s32);
void sequence_fade_channels(u8, s32, u8, s32);

s32 music_update_bronto_throat(s32 callbackState, s32 player, s32 focusXBits, s32 focusYBits) {
    s32 bit2;

    bit2 = callbackState & 2;
    callbackState &= 1;
    if (gLevel == LEVEL_W1_BRONTO_THROAT) {
        sound_set_filter(4);
        if (callbackState == 0) {
            callbackState = 1;
            music_send_control_5c(0x58, 1, 0xFFFF);
        }
    } else if (callbackState != 0) {
        music_send_control_5c(0x58, 0, 0xFFFF);
        music_set_target_volume(0x58, 0x3E80);
        callbackState = 0;
    }
    if (bit2 == 0) {
        sequence_fade_channels((u8)player, 0x1000, 0, 1);
        bit2 = 2;
    }
    return bit2 | callbackState;
}
void music_fade_pair(s32 gain) {
    if (gMusicPlayerRecords[0] != 0) {
        gMusicPlayerRecords[0]->tuneTarget = gain;
        gMusicPlayerRecords[0]->tuneStep = 0x500;
    }
    if (gMusicPlayerRecords[1] != 0) {
        gMusicPlayerRecords[1]->tuneTarget = gain;
        gMusicPlayerRecords[1]->tuneStep = 0x500;
    }
}
void music_fade_players(s32 gain, s32 step, s32 playerMask) {
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 i;

    for (i = 0; i != 3; i++) {
        if ((1 << i) & playerMask) {
            slot = &gMusicPlayerRecords[i];
            record = *slot;
            if (record != 0) {
                record->mixTarget = gain;
                (*slot)->mixStep = step;
                if (step == 0) {
                    (*slot)->mixGain = gain;
                }
            }
        }
    }
}
void sequence_set_channel_mask(u8, s32, s32);
void sequence_set_volume(u8, s32);

void music_apply_volume(s32 player) {
    u32 value;
    SequenceRecordState *record;

    record = gMusicPlayerRecords[player];
    if (record != 0) {
        value = (record->mixGain
                 * ((u32)(record->tuneGain * record->fadeGain) >> 15) >> 15)
                 * record->baseVolume >> 15;
        if (value != record->outputVolume) {
            if (record->outputVolume == 0) {
                sequence_set_channel_mask((u8)player, record->tuneOffChannels ^ 0xFFFF, 1);
            } else if (value == 0) {
                sequence_set_channel_mask((u8)player, record->tuneOffChannels ^ 0xFFFF, 0);
            }
            record->outputVolume = value;
            sequence_set_volume((u8)player, value);
        }
    }
}

s32 music_step_value(s32 current, s32 target, s32 step) {
    if (target != current) {
        step *= gFrameTicks;
        if (current < target) {
            current += step;
            if (target < current) {
                current = target;
            }
        } else {
            current -= step;
            if (current < target || current < 0) {
                current = target;
            }
        }
    }
    return current;
}

s32 sequence_get_state(u8);

s32 music_sync_reached(u8 mask, SequenceRecordState *record) {
    if (mask == 0) {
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
            mask &= ~gMusicSyncFlags[record->index];
        } else {
            return 1;
        }
    } else {
        return 1;
    }
    return mask == 0;
}
void actor_set_timed_expression(Actor *, u8, u8, u16, s32);
void sequence_play(u8);
void sequence_pause(u8);

void music_update_beats(s32 player) {
    void *message;
    s32 *modes;
    s32 step;
    u32 index;
    s32 bit;
    u16 *masks;
    u16 remaining;

    if (gMusicPlayerRecords[player] != 0) {
        modes = gMusicPlayerRecords[player]->beatModes;
        masks = gMusicPlayerRecords[player]->beatMasks;
        gMusicSyncFlags[player] = 0;
        while (osRecvMesg((OSMesgQueue *)(gMusicBeatQueues + player * 0x18), &message, 0) == 0) {
            index = (s32)message & 7;
            if ((s32)message & 0x10) {
                if (index < 2) {
                    step = 0x514;
                    message = (void *)((s32)message >> 5);
                    if (gMusicBeatTime[player] != 0) {
                        gMusicBeatInterval[player] = (s32)message - gMusicBeatTime[player];
                    }
                    gMusicBeatTime[player] = (s32)message;
                    gMusicBeatTimeCopy[player] = (s32)message;
                }
                if (masks[index] != 0) {
                    remaining = masks[index];
                    bit = 0;
                    gMusicSyncFlags[player] |= remaining & 0x7F;
                    while (bit < 16 && remaining) {
                        if (remaining & 1) {
                            switch (modes[bit]) {
                            case 0:
                                gMusicBeatStates[player][bit] ^= 1;
                                gMusicBeatLevels[player][bit] = 0x8000;
                                gMusicBeatSteps[player][bit] = step;
                                break;
                            case 1:
                                gMusicBeatStates[player][bit] ^= 1;
                                step >>= 1;
                                if (gMusicBeatStates[player][bit] == 0) {
                                    gMusicBeatLevels[player][bit] = step * gFrameTicks + 0x8000;
                                }
                                gMusicBeatSteps[player][bit] = step;
                                break;
                            case 2:
                                gMusicBeatStates[player][bit & 7] ^= 1;
                                gMusicBeatStates[player][bit | 8] = gMusicBeatStates[player][bit & 7] ^ 1;
                                gMusicBeatLevels[player][bit & 7] = 0x8000;
                                gMusicBeatLevels[player][bit | 8] = 0x8000;
                                gMusicBeatSteps[player][bit] = 0;
                                break;
                            default:
                                gMusicBeatStates[player][bit] |= 1;
                                gMusicBeatLevels[player][bit] = step * gFrameTicks;
                                gMusicBeatSteps[player][bit] = step;
                                break;
                            }
                        }
                        bit++;
                        remaining >>= 1;
                    }
                }
                gMusicBeatPlayer = player;
            } else if (gMusicCueFlags & 1) {
                actor_set_timed_expression(gActors, 0x44, 1, 0x12, 5);
            }
        }
        if (gMusicPlayerRecords[player]->outputVolume == 0) {
            gMusicSyncFlags[player] |= 0x80;
            if (gMusicPlayerRecords[player]->pauseMode == 0) {
                sequence_pause(player);
                gMusicPlayerRecords[player]->pauseMode = 1;
            }
        } else if (gMusicPlayerRecords[player]->pauseMode == 1) {
            sequence_play(player);
            gMusicPlayerRecords[player]->pauseMode = 0;
        }
        for (bit = 0; bit != 16; bit++) {
            if (gMusicBeatLevels[player][bit] != 0) {
                gMusicBeatLevels[player][bit] -= gMusicBeatSteps[player][bit] * gFrameTicks;
                if (gMusicBeatLevels[player][bit] < 0) {
                    gMusicBeatLevels[player][bit] = 0;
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

void music_update_player(s32 player, f32 focusX, f32 focusY, f32 focusZ) {
    s32 status;
    SequenceRecordState **slot;
    SequenceRecordState *record;
    s32 channel;
    s32 offset;
    SequenceRecordState *child;
    SequenceRecordState *owner;
    SequenceCallback callback;
    s32 i;

    channel = (u8)((u32 *)&player)[0];
    status = sequence_get_state((u8)((u32 *)&player)[0]);
    offset = (s32)((u32 *)&player)[0] * sizeof(*slot);
    slot = (SequenceRecordState **)&(*(u8 (*)[])gMusicPlayerRecords)[offset];
    record = *slot;
    if (record != 0) {
        if (record->jumpPoint != 0 &&
            music_sync_reached((u8)record->jumpSync, record->owner)) {
            sequence_go_to_marker(((u8 *)&channel)[3], (u8)((*slot)->jumpPoint - 1));
            record = *slot;
            if (((u32)record->volumeOverride) != 0) {
                record->outputVolume = ((u32)record->volumeOverride);
                (*slot)->baseVolume = ((u32)record->volumeOverride);
                record = *slot;
            }
            record->tuneGain = 0x7FFF;
            (*slot)->tuneTarget = 0x7FFF;
            music_apply_volume((s32)((u32 *)&player)[0]);
            (*slot)->jumpPoint = 0;
            (*slot)->jumpSync = 0;
        }
        record = *slot;
        if (status == 0) {
            record->id = 0;
            record = *slot;
        }
        child = record->queuedRecord;
        if (child != 0) {
            if (record->id == 0) {
                if (music_sync_reached((u8)child->startMask, child->owner)) {
                    (*slot)->id = -1;
                    music_clear_owner(*slot);
                    child = (*slot)->queuedRecord;
                    if (child->id > 0) {
                        if (sequence_load(((u8 *)&channel)[3], child->id) == -1) {
                            (*slot)->queuedRecord->owner = 0;
                            (*slot)->queuedRecord->startMask = 0;
                            music_queue_record((*slot)->queuedRecord, 0);
                            (*slot)->queuedRecord = 0;
                            *slot = 0;
                        } else {
                            *slot = (*slot)->queuedRecord;
                            (*slot)->index = (s32)((u32 *)&player)[0];
                            (*slot)->startMask = 0;
                            *(s32 *)((u8 *)gMusicBeatInterval + offset) = 0;
                            *(s32 *)((u8 *)gMusicBeatTime + offset) = 0;
                            *(s32 *)((u8 *)gMusicBeatTimeCopy + offset) = 0;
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
                            record->outputVolume = 0;
                            music_apply_volume((s32)((u32 *)&player)[0]);
                            sequence_play(((u8 *)&channel)[3]);
                            if ((*slot)->tuneOffChannels != 0) {
                                sequence_set_channels_enabled(((u8 *)&channel)[3], (*slot)->tuneOffChannels, 0);
                            }
                            i = 0;
                            do {
                                if ((*slot)->pendingChannelVolumes[i] != 0) {
                                    sequence_fade_channel(((u8 *)&channel)[3], (u8)i,
                                        (*slot)->pendingChannelVolumes[i], 1);
                                    (*slot)->pendingChannelVolumes[i] = 0;
                                }
                                i++;
                            } while (i != 16);
                        }
                    } else {
                        child->id = -1;
                        (*slot)->queuedRecord->owner = 0;
                        (*slot)->queuedRecord->startMask = 0;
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
                    (*slot)->callbackState = callback(record->callbackState, ((u8 *)&channel)[3],
                                                      focusX, focusY, focusZ);
                    record = *slot;
                }
            }
            if (music_sync_reached((u8)record->fadeMask, record->owner)) {
                record = *slot;
                (*slot)->tuneGain = music_step_value(record->tuneGain, record->tuneTarget, (u16)record->tuneStep);
                record = *slot;
                (*slot)->fadeGain = music_step_value(record->fadeGain, record->fadeTarget, (u16)record->fadeStep);
                record = *slot;
                (*slot)->mixGain = music_step_value(record->mixGain, record->mixTarget, (u16)record->mixStep);
                (*slot)->fadeMask = 0;
            }
            music_apply_volume((s32)((u32 *)&player)[0]);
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

void music_update(f32 focusX, f32 focusY, f32 focusZ) {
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
            music_update_player(i, focusX, focusY, focusZ);
            i++;
        } while (i != 3);
    }
}
void *music_find_record(s32);

void music_change(s32 incomingId, s32 outgoingId, s32 transition) {
    SequenceRecordState *outgoing;
    SequenceRecordState *incoming;
    s32 sync;

    outgoing = 0;
    incoming = 0;
    sync = 0;
    incomingId &= 0xFFF;
    outgoingId &= 0xFFF;
    if (incomingId != 0 && music_find_record(incomingId) != 0) {
        SequenceRecordState *record;
        SequenceRecordState *child;

        record = (SequenceRecordState *)music_find_player_record(incomingId);
        if (record == 0) {
            return;
        }
        child = record->queuedRecord;
        if (child != 0) {
            if (child->index == -1) {
                record->fadeTarget = 0x8000;
                record->fadeStep = 0x400;
                child->id = -1;
                record->queuedRecord->index = -1;
                record->queuedRecord = 0;
            }
            incomingId = 0;
            if (outgoingId == 0) {
                return;
            }
            goto lookup_outgoing;
        } else if (record->pauseMode != 0 || record->fadeTarget == 0) {
            record->fadeTarget = 0x8000;
            record->fadeGain = 0;
            record->fadeStep = 0x400;
            incomingId = 0;
            if (outgoingId == 0) {
                return;
            }
lookup_outgoing:
            ;
        } else {
            return;
        }
    }
    if (outgoingId != 0) {
        outgoing = (SequenceRecordState *)music_find_player_record(outgoingId);
    }
    if (outgoing != 0) {
        if (outgoing != 0 && outgoing->queuedRecord != 0) {
            if (incomingId != 0) {
                return;
            }
        } else if (transition == 4 || transition == 6) {
            if (incomingId != 0) {
                incoming = music_alloc_record(incomingId);
            }
            if (incoming != 0 || incomingId == 0) {
                if (incomingId != 0) {
                    SequenceVolumeEntry *entry;

                    entry = &gMusicTuneInfo[incomingId];
                    if ((entry->flags & 0x20) && (gMusicTuneInfo[outgoingId].flags & 0x20)) {
                        sync = 1;
                    }
                    incoming->ownerSync = sync;
                    if (entry->flags & 8) {
                        incoming->fadeTarget = 0x8000;
                        incoming->fadeGain = 0;
                        incoming->fadeStep = 0x3C;
                    } else if (sync != 0) {
                        incoming->fadeTarget = 0x8000;
                        incoming->fadeGain = 0;
                        incoming->fadeStep = 0x100;
                    }
                    incoming->owner = outgoing;
                    incoming->startMask = 2;
                    music_queue_record(incoming, 0);
                }
                if (transition == 6) {
                    if (incomingId != 0) {
                        outgoing->fadeMask = 2;
                    }
                    outgoing->ownerSync = 0;
                    outgoing->owner = outgoing;
                    outgoing->fadeTarget = 0;
                    if (gMusicTuneInfo[outgoingId].flags & 8) {
                        outgoing->fadeStep = 0x28;
                        return;
                    }
                    outgoing->fadeStep = 0xA0;
                    return;
                }
                incoming = music_alloc_record(0);
                if (incoming != 0) {
                    if (incomingId != 0) {
                        outgoing->fadeMask = 2;
                    }
                    outgoing->ownerSync = 0;
                    outgoing->owner = outgoing;
                    outgoing->fadeTarget = 0;
                    if (sync != 0) {
                        outgoing->fadeStep = 0x80;
                    } else {
                        outgoing->fadeStep = 0x200;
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
    if (outgoingId != 0) {
        outgoing = music_find_record(outgoingId);
        if (outgoing != 0) {
            if (incomingId != 0) {
                bzero(outgoing, 0x64);
                outgoing->index = -1;
                if (incomingId < 0x96) {
                    outgoing->baseVolume = gMusicTuneInfo[incomingId].volume;
                } else {
                    outgoing->baseVolume = 0x6590;
                }
                outgoing->outputVolume = outgoing->baseVolume;
                outgoing->tuneTarget = outgoing->tuneGain = outgoing->fadeGain =
                    outgoing->fadeTarget = outgoing->mixGain =
                    outgoing->mixTarget = 0x8000;
                outgoing->beatModes = gMusicBeatModes;
                outgoing->beatMasks = gMusicBeatMasks;
                outgoing->owner = outgoing;
            } else {
                outgoing->startMask = 0x80;
            }
            outgoing->id = incomingId;
            return;
        }
    }
simple_transition:
    if (incomingId != 0 || outgoing != 0) {
        incoming = music_alloc_record(incomingId);
    }
    if (incoming != 0) {
        if (transition == 3) {
            incoming->fadeTarget = 0x8000;
            incoming->fadeGain = 0;
            incoming->fadeStep = 0x400;
        } else if (transition == 2) {
            incoming->startMask = 1;
            incoming->owner = outgoing;
        } else if (transition == 1) {
            incoming->startMask = 2;
            incoming->owner = outgoing;
        } else if (transition == 5) {
            incoming->startMask = 0x80;
            incoming->owner = outgoing;
            if (outgoing != 0) {
                outgoing->fadeTarget = 0;
                outgoing->fadeStep = 0x200;
            }
        }
        music_queue_record(incoming, outgoing);
    }
}
s32 music_get_playing_ids(s32 (*)[]);
void music_release_stopped(void);
void music_change(s32, s32, s32);

void music_stop(s32 tuneId, s32 transition) {
    s32 count;
    s32 i;
    s32 ids[3];
    s32 value;

    tuneId &= 0xFFF;
    if (tuneId == 0) {
        music_release_stopped();
        count = music_get_playing_ids(&ids);
        for (i = 0; i < count; i++) {
            value = ids[i];
            if (value > 0) {
                music_change(0, value, transition);
            }
        }
    } else {
        music_change(0, tuneId, transition);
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
        gSoundTunes[index].queuedRecord = 0;
    }
}
void *music_find_record(s32);

void music_set_volume(s32 tuneId, s32 gain, s32 ticks) {
    SequenceRecordState *record;

    record = music_find_record(tuneId);
    if (record != 0) {
        record->tuneTarget = gain;
        if (ticks == 1) {
            record->tuneGain = gain;
            if (record->index >= 0) {
                music_apply_volume(record->index);
            }
        }
        if (ticks >= 2) {
            s32 step;

            step = record->tuneGain - gain;
            if (step < 0) {
                step = -step;
            }
            step /= ticks;
            if (step <= 0) {
                step = 2;
            } else if (step >= 0x8000) {
                step = 0x7FFF;
            }
            record->tuneStep = step;
        } else {
            record->tuneStep = 0x200;
        }
    }
}
s32 *music_find_player_record(s32);
void sequence_play(u8);
void sequence_pause(u8);
void music_apply_volume(s32);

void music_pause_tune(s32 tuneId, s32 paused) {
    SequenceRecordState *record;

    record = (SequenceRecordState *)music_find_player_record(tuneId);
    if (record != 0) {
        if (record->pauseMode == 2 && paused == 0) {
            sequence_play((u8)record->index);
            record->pauseMode = 0;
            record->outputVolume = -1;
            music_apply_volume(record->index);
            return;
        }
        if (record->pauseMode != 2 && paused != 0) {
            if (record->pauseMode != 1) {
                sequence_pause((u8)record->index);
            }
            record->pauseMode = 2;
        }
    }
}
void *music_find_record(s32);

s32 music_has_no_successor(s32 tuneId) {
    SequenceRecordState *record;

    tuneId &= 0xFFF;
    record = music_find_record(tuneId);
    if (record != 0 && record->queuedRecord == 0) {
        return 1;
    }
    return 0;
}

s32 music_omit_on_skip(s32 tuneId) {
    s32 mode;

    if (tuneId < 0x96) {
        mode = gMusicTuneInfo[tuneId].flags & ~0xF0;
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
            related = gSoundTunes[index].queuedRecord;
            if (related != 0 && related->id == -1) {
                gSoundTunes[index].queuedRecord = 0;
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

void music_set_paused(s32 paused) {
    s32 i;
    u8 channel;

    for (i = 0; i < 3; i++) {
        if (gMusicPlayerRecords[i] != 0 && gMusicPlayerRecords[i]->id > 0 && gMusicPlayerRecords[i]->pauseMode == 0) {
            if (paused != 0) {
                channel = i;
                sequence_set_volume(channel, 0);
                if (!(gMusicTuneInfo[gMusicPlayerRecords[i]->id].flags & 0x10)) {
                    sequence_pause(channel);
                }
            } else {
                if (!(gMusicTuneInfo[gMusicPlayerRecords[i]->id].flags & 0x10)) {
                    sequence_play((u8)i);
                }
                gMusicPlayerRecords[i]->outputVolume = -1;
                music_apply_volume(i);
            }
        }
    }
    gMusicPaused = paused;
}
void music_set_target_volume(s32 tuneId, s32 volume) {
    SequenceRecordState *record;

    if (volume >= 0x8000) {
        volume = 0x7FFF;
    } else if (volume < 0) {
        volume = 0;
    }
    record = music_find_record(tuneId);
    if (record != 0) {
        if (record->index < 0) {
            record->outputVolume = volume;
        }
        record->baseVolume = volume;
    }
}
void sequence_set_channels_volume(u8, s32, u8);

s32 music_set_channel_volume(s32 tuneId, s32 volume, s32 channels, s32 duration) {
    SequenceRecordState *record;
    s32 i;

    record = music_find_record(tuneId);
    volume = volume * 0xFF / 100;
    if (volume >= 0x100) {
        volume = 0xFF;
    } else if (volume < 0) {
        volume = 0;
    }
    if (record != 0) {
        if (record->index >= 0) {
            if (duration < 0) {
                sequence_set_channels_volume((u8)record->index, channels, volume);
                return 1;
            }
            sequence_fade_channels((u8)record->index, channels, volume, duration);
            return 1;
        }
        if (volume == 0) {
            record->tuneOffChannels |= channels;
        } else if (volume > 0) {
            record->tuneOffChannels &= ~channels;
        }
        i = 0;
        while (channels != 0) {
            if (channels & 1) {
                record->pendingChannelVolumes[i] = volume;
            }
            i++;
            channels >>= 1;
        }
        return 1;
    }
    return 0;
}
void sequence_set_channels_volume(u8, s32, u8);

s32 music_set_channels_percent(s32 tuneId, s32 percent, s32 channels) {
    SequenceRecordState *record;

    record = music_find_record(tuneId);
    if (record != 0) {
        if (record->index >= 0) {
            if (percent >= 0x65) {
                percent = 0x64;
            } else if (percent < 0) {
                percent = 0;
            }
            sequence_set_channels_volume((u8)record->index, channels, percent * 0xFF / 100);
            return 1;
        }
        if (percent <= 0) {
            record->tuneOffChannels |= channels;
            return 1;
        }
        if (percent > 0) {
            record->tuneOffChannels &= ~channels;
            return 1;
        }
    }
    return 0;
}
void sequence_go_to_marker(u8, u8);

s32 music_jump_to_marker(s32 tuneId, s32 jumpPoint, s32 jumpSync, s32 ownerId) {
    SequenceRecordState *record;
    SequenceRecordState *owner;

    record = music_find_record(tuneId);
    owner = 0;
    if (ownerId >= 0) {
        owner = music_find_record(ownerId);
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
void sequence_send_control_5c(u8, s32, s32);

s32 music_send_control_5c(s32 tuneId, s32 value, s32 channels) {
    s32 *record;

    record = music_find_player_record(tuneId);
    if (record != 0 && *record >= 0) {
        sequence_send_control_5c((u8)*record, channels, value);
        return 1;
    }
    return 0;
}

void music_set_rock_solid_door_state(s32 doorState) {
    gMusicRockSolidState = doorState >> 1;
}

s32 music_get_cue(s32 *cueOut, s32 *detailOut) {
    if (cueOut != 0) {
        *cueOut = gMusicCueValue;
    }
    if (detailOut != 0) {
        *detailOut = gMusicCueDetail;
    }
    return gMusicCueFlags;
}
void music_post_cue(s32 flags, s32 value) {
    if (((u32)flags & 1U) == 1U) {
        gMusicCueFlags |= 1;
    } else if (flags & 2) {
        gMusicCueValue += value;
        gMusicCueDetail++;
    } else if (flags & 4) {
        gMusicCueValue = value + 1;
        gMusicCueFlags |= 4;
    } else if (flags & 8) {
        gMusicCueDetail = value >> 8;
        value &= 0xFF;
        if (value == 0 || value == 4 || value == 5) {
            gMusicCueValue = 2;
        } else if (value == 0xA) {
            gMusicCueValue = 1;
        } else {
            gMusicCueValue = 3;
        }
    } else if (flags & 0x10) {
        gMusicCueFlags |= 0x10;
    }
}
void music_clear_channel_cue(s32 flags) {
    if ((flags & 1) == 1) {
        gMusicCueFlags &= ~1;
    }
}

s32 music_get_sync_flags(s32 tuneId) {
    s32 *record;

    record = music_find_player_record(tuneId);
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
        gMusicBeatTimeCopy[i] = 0;
    }
    bzero(gSoundTunes, 0x4B0);
    gMusicBeatPlayer = 0;
    for (index = 0; index < 12; index++) {
        gSoundTunes[index].id = -1;
    }
}

u16 music_play_sound_option(s32 option) {
    u16 selection;

    if (option == 0) {
        selection = 0x52;
    } else if (option == 2) {
        selection = 0x51;
    } else if (option == 1) {
        selection = 0x53;
    }
    music_change(selection, 0, 0);
    return selection;
}
