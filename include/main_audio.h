#ifndef CONKER_MAIN_AUDIO_H
#define CONKER_MAIN_AUDIO_H

#include "globals.h"

/* Settings of the audio driver, filled by audio_init and audio_create_manager. */

typedef void *(*ConkerBankFetch)(void *, s32);

/* The SDK's ALSynConfig with the wave data address, a second effect type and parameter set, and
 * callbacks for the bank data. audio_create_manager fills in the callbacks. */
typedef struct AudioDriverConfig {
    s32 maxVoices;
    s32 maxPhysicalVoices;
    s32 maxUpdates;
    s32 maxFxBuses;
    ALDMAproc (*dma)(void *);
    ConkerBankFetch (*fetch)(void);
    void (*release)(void *);
    void (*retain)(void *);
    void (*releaseNow)(void *);
    void *waveBase;
    ALHeap *heap;
    s32 outputRate;
    u8 fxTypes[2];
    u8 pad32[2];
    s32 *params[2];
} AudioDriverConfig;

typedef struct AudioDeviceConfig {
    u32 frequency;
    u32 frames;
    s32 maxCommands;
} AudioDeviceConfig;

#endif
