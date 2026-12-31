#include "types.h"
#include "globals.h"
#include "main_audio.h"

/*
 * Reviewed source unit: src/main/init_8180.c
 * Boundary evidence: docs/evidence/boundaries/main/main_sequence_api_mp3_adapter_boundaries.md
 */

typedef struct SequencePlayer SequencePlayer;
typedef struct {
    s32 maxStates;
    s32 maxEvents;
    s32 maxSounds;
    ALHeap *heap;
    void *waveBase;
    u16 maxVolumes;
} AudioSoundConfig;

void rom_read_chunked(u32, void *, u32);
void audio_create_manager(AudioDriverConfig *, s32, AudioDeviceConfig *);
void alHeapInit(ALHeap *, u8 *, s32);
void *alHeapDBAlloc(u8 *, s32, ALHeap *, s32, s32);
void alSeqFileNew(ALSeqFile *, u8 *);
void func_80012934(ALBankFile *, u8 *, s32);
void func_800131FC(ALSeqpConfig *, s32);
void func_80013320(SequencePlayer *, ALSeqpConfig *);
void func_80015550(SequencePlayer *, ALBank *);
void func_800155A0(AudioSoundConfig *);
void func_80017870(u8);
void func_80017944(s32, s32);
u8 *asset_find_rom_address(s32 *, s32, ...);
s32 asset_load_path_into(s32, s32, s32, ...);
s32 asset_get_path_load_size(s32, ...);
s32 memory_alloc(s32, s32, s32, s32);
void memory_free(void *);
extern SequencePlayer *gSequencePlayers[];

void audio_init(void) {
    AudioSoundConfig soundConfig;
    s32 bankSize;
    u32 bankAddress;
    AudioDriverConfig driverConfig;
    s32 sequenceSize;
    ALSeqpConfig playerConfig;
    AudioDeviceConfig deviceConfig;
    ALBankFile *bankFile;
    ALSeqFile *header;
    u32 sequenceAddress;
    u8 *waveBase;
    s32 i;

    alHeapInit(&gAudioHeap, gAudioHeapStorage, 0x3E000);
    driverConfig.maxVoices = 0x2C;
    driverConfig.maxPhysicalVoices = 0x28;
    driverConfig.maxUpdates = 0x40;
    driverConfig.maxFxBuses = 2;
    driverConfig.dma = 0;
    driverConfig.fxTypes[0] = 6;
    driverConfig.fxTypes[1] = 6;
    driverConfig.outputRate = 0;
    driverConfig.heap = &gAudioHeap;
    deviceConfig.frequency = 0x5604;
    deviceConfig.frames = 1;
    deviceConfig.maxCommands = 0xC00;
    driverConfig.waveBase = asset_find_rom_address(0, 2, 0x17, 2);
    audio_create_manager(&driverConfig, 0xC, &deviceConfig);
    bankSize = asset_get_path_load_size(2, 0x17, 0);
    bankFile = (ALBankFile *)memory_alloc(bankSize, 0xFF, 2, 0);
    asset_load_path_into((s32)bankFile, bankSize, 2, 0x17, 0);
    bankAddress = (u32)asset_find_rom_address(0, 2, 0x17, 1);
    waveBase = asset_find_rom_address(0, 2, 0x17, 2);
    func_80012934(bankFile, waveBase, bankAddress);
    gSoundBank = bankFile->bankArray[0];
    sequenceAddress = (u32)asset_find_rom_address(0, 2, 0x17, 3);
    header = (ALSeqFile *)memory_alloc(0x10, 1, 2, 0);
    rom_read_chunked(sequenceAddress, header, 0x10);
    sequenceSize = header->seqCount * 8 + 4;
    memory_free(header);
    gSequenceFile = (ALSeqFile *)memory_alloc(sequenceSize, 0xFF, 2, 0);
    rom_read_chunked(sequenceAddress, gSequenceFile, (sequenceSize + 0xF) & ~0xF);
    alSeqFileNew(gSequenceFile, (u8 *)sequenceAddress);
    for (i = 0; i < 150; i++) {
        gSequenceLengths[i] = gSequenceFile->seqArray[i].len;
        if (gSequenceLengths[i] & 1) {
            gSequenceLengths[i]++;
        }
    }
    playerConfig.maxVoices = 0x2C;
    playerConfig.maxEvents = 0x68;
    playerConfig.debugFlags = 0;
    playerConfig.maxChannels = 0x10;
    playerConfig.heap = &gAudioHeap;
    func_800131FC(&playerConfig, 0x58);
    i = 0;
    do {
        gSequenceLoadedIds[i] = 0xFFFF;
        gSequenceBuffers[i] = 0;
        gSequencePlayers[i] = alHeapDBAlloc(0, 0, &gAudioHeap, 1, 0x90);
        func_80013320(gSequencePlayers[i], &playerConfig);
        func_80015550(gSequencePlayers[i], bankFile->bankArray[0]);
        i++;
    } while ((SequencePlayer **)gSequencePlayersEnd != &gSequencePlayers[i]);
    soundConfig.maxEvents = 0x40;
    soundConfig.maxStates = 0x40;
    soundConfig.maxSounds = 0x14;
    soundConfig.maxVolumes = 8;
    soundConfig.heap = &gAudioHeap;
    soundConfig.waveBase = waveBase;
    func_800155A0(&soundConfig);
    func_80017870(4);
    func_80017944(0, 2);
    func_80017944(1, 2);
}

/* The two SDK readers use target, uspt and state in the common prefix.
  * Keep the game view for the extended channels below. */
 s32 alCSPGetState(ALCSPlayer *seqp);
void func_80017AA0(SequencePlayer *);

void sequence_play(u8 player) {
    if (alCSPGetState((ALCSPlayer *)gSequencePlayers[player]) == 0 ||
        alCSPGetState((ALCSPlayer *)gSequencePlayers[player]) == 3) {
        func_80017AA0(gSequencePlayers[player]);
    }
}

s32 sequence_get_state(u8 player) {
    return alCSPGetState((ALCSPlayer *)gSequencePlayers[player]);
}
void func_80017AF0(SequencePlayer *player, void *value);

void sequence_set_message_queue(u8 player, void *queue) {
    s32 index;

    index = player;
    func_80017AF0(gSequencePlayers[index], queue);
}
void music_after_beat_queues_noop(s32 arg0, s32 arg1, s32 arg2) {
}
void func_80017B04(SequencePlayer *, s32, u8);

void sequence_set_channel_notifications(u8 player, s32 channel, u8 value) {
    func_80017B04(gSequencePlayers[player], channel, value);
}
void func_80017BB8(SequencePlayer *, s32);

void sequence_disable_channel(u8 player, s32 channel) {
    s32 index;

    index = player;
    func_80017BB8(gSequencePlayers[index], channel);
}
void func_80017C00(SequencePlayer *, s32);

void sequence_enable_channel(u8 player, s32 channel) {
    func_80017C00(gSequencePlayers[player], channel);
}
void func_80017C68(SequencePlayer *, s32, u8, u8);

void sequence_fade_channel(u8 player, u8 channel, u8 volume, s32 duration) {
    if (duration > 0) {
        duration = (duration * 10) / 60;
        if (duration == 0) {
            duration = 1;
        } else if (duration >= 0x80) {
            duration = 0x7F;
        }
    } else {
        duration = 0;
    }
    func_80017C68(gSequencePlayers[player], channel, volume, duration);
}
void func_80017CE0(SequencePlayer *, s32, u8);

void sequence_set_channel_behind(u8 player, u8 channel, u8 value) {
    func_80017CE0(gSequencePlayers[player], channel, value);
}
void func_80017D80(SequencePlayer *, u8, u8);

void sequence_set_channel_pan(u8 player, u8 channel, u8 value) {
    func_80017D80(gSequencePlayers[player], channel, value);
}
void sequence_fade_channel(u8, u8, u8, s32);

void sequence_fade_channels(u8 player, s32 channels, u8 volume, s32 duration) {
    s32 channel;

    for (channel = 0; channel != 0x10; channel++) {
        if ((1 << channel) & channels) {
            sequence_fade_channel(player, channel, volume, duration);
        }
    }
}
void func_80017D30(SequencePlayer *, s32, u8);

void sequence_set_channel_volume(u8 player, u8 channel, u8 value) {
    func_80017D30(gSequencePlayers[player], channel, value);
}
void sequence_set_channel_volume(u8, u8, u8);

void sequence_set_channels_volume(u8 player, s32 channels, u8 volume) {
    s32 channel;

    for (channel = 0; channel != 0x10; channel++) {
        if ((1 << channel) & channels) {
            sequence_set_channel_volume(player, channel, volume);
        }
    }
}
void sequence_disable_channel(u8, s32);
void sequence_enable_channel(u8, s32);

void sequence_set_channels_enabled(u8 playerIndex, s32 channels, s32 enabled) {
    s32 player;
    s32 channel;

    player = playerIndex;
    for (channel = 0; channel != 0x10; channel++) {
        if ((1 << channel) & channels) {
            if (enabled != 0) {
                sequence_enable_channel(playerIndex, channel);
            } else {
                sequence_disable_channel(player, channel);
            }
        }
    }
}
typedef struct {
    u8 pad0[0xD];
    u8 fadeVolume;
    u8 padE[0x2E];
} SequenceChannel;

struct SequencePlayer {
    u8 pad0[0x30];
    u16 channelMask;
    u8 pad32[0x2E];
    SequenceChannel *channels;
};

void sequence_set_channel_mask(u8 playerIndex, s32 channels, s32 enabled) {
    s32 channel;
    s32 player;

    player = playerIndex;
    for (channel = 0; channel != 0x10; channel++) {
        if ((1 << channel) & channels) {
            if (enabled != 0) {
                gSequencePlayers[player]->channelMask |= channels;
            } else {
                gSequencePlayers[player]->channelMask &= channels ^ 0xFFFF;
            }
        }
    }
}
u8 sequence_get_channel_fade_volume(u8 player, u8 channel) {
    return gSequencePlayers[player]->channels[channel].fadeVolume;
}
void func_80017E4C(SequencePlayer *, u8, u8);

void sequence_send_control_5c(u8 player, s32 channels, s32 value) {
    s32 channel;

    for (channel = 0; channel != 0x10; channel++) {
        if ((1 << channel) & channels) {
            func_80017E4C(gSequencePlayers[player], channel, value);
        }
    }
}
s32 alCSPGetTempo(ALCSPlayer *seqp);

s32 sequence_get_tempo(u8 player) {
    return alCSPGetTempo((ALCSPlayer *)gSequencePlayers[player]);
}
void func_80017F10(SequencePlayer *, u8, u8, u8, s32);

void sequence_set_effect_param(u8 player, u8 bus, u8 param, u8 section, s32 value) {
    func_80017F10(gSequencePlayers[player], bus, param, section, value);
}
void func_80017DF0(SequencePlayer *, f32, f32);

void sequence_set_effect_mix(u8 player, f32 major, f32 mega) {
    func_80017DF0(gSequencePlayers[player], major, mega);
}
void func_80018790(ALCSeq *, ALCSeqMarker *, u32, u32);

void sequence_find_markers(u8 player, u8 count, s32 first) {
    func_80018790(&gSequenceStreams[player], gSequenceMarkers[player],
                  count, first);
}
void alCSeqSetLoc(ALCSeq *, ALCSeqMarker *);

void sequence_go_to_marker(u8 player, u8 marker) {
    alCSeqSetLoc(&gSequenceStreams[player],
                  &gSequenceMarkers[player][marker]);
}

void rom_read(u32, void *, u32, s32);
void func_80017B30(SequencePlayer *);
void func_80017F80(ALCSeq *, u8 *);
void func_80018C60(SequencePlayer *);
void func_80018CB0(SequencePlayer *, ALCSeq *);

s32 sequence_load(u8 player, s32 sequence) {
    s32 address;
    u32 count;

    count = 0;
    func_80018C60(gSequencePlayers[player]);
    while (alCSPGetState((ALCSPlayer *)gSequencePlayers[player]) != 0 && count != 2000000) {
        count++;
    }
    if (count >= 2000000U) {
        func_80018C60(gSequencePlayers[player]);
        while (alCSPGetState((ALCSPlayer *)gSequencePlayers[player]) != 0 && count < 4000000U) {
            count++;
        }
    }
    if (sequence != gSequenceLoadedIds[player]) {
        if (gSequenceBuffers[player] != 0) {
            memory_free((void *)gSequenceBuffers[player]);
            gSequenceBuffers[player] = 0;
        }
        address = (s32)gSequenceFile->seqArray[sequence].offset;
        gSequenceBuffers[player] = memory_alloc(gSequenceLengths[sequence], 0xFF, 2, 2);
        if (gSequenceBuffers[player] == 0) {
            return -1;
        }
        rom_read(address, (void *)gSequenceBuffers[player],
                      (gSequenceLengths[sequence] + 0xF) & ~0xF, 1);
        gSequenceLoadedIds[player] = sequence;
    }
    func_80017F80(&gSequenceStreams[player], (u8 *)gSequenceBuffers[player]);
    func_80018CB0(gSequencePlayers[player], &gSequenceStreams[player]);
    func_80017B30(gSequencePlayers[player]);
    return 0;
}
void func_80018D00(SequencePlayer *, s16);

void sequence_set_volume(u8 player, s32 volume) {
    func_80018D00(gSequencePlayers[player], (s16)volume);
}

void sequence_stop(u8 player) {
    func_80018C60(gSequencePlayers[player]);
}
void func_80018D50(SequencePlayer *);

void sequence_pause(u8 player) {
    func_80018D50(gSequencePlayers[player]);
}
