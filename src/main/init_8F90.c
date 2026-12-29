#include "types.h"
#include "libultra_os.h"
#include "../lib/ultralib/include/PR/abi.h"
#include "globals.h"
#include "main_audio.h"
#include "activity_ids.h"

/*
 * Reviewed source unit: src/main/init_8F90.c
 * Boundary evidence: docs/evidence/boundaries/main/main_audio_driver_sequence_boundaries.md
 */

typedef struct AudioBufferState {
    struct AudioBufferState *next;
    struct AudioBufferState *prev;
    s32 savedValue;
    s32 *ownerSlot;
    void *buffer;
    s8 refCount;
    u8 state;
    u8 fetchMode;
} AudioBufferState;

typedef struct {
    u8 initialized;
    u8 unk_1[3];
    AudioBufferState *active;
    void *available;
    AudioBufferState *pending;
    AudioBufferState *freeAnchor;
} AudioBankManager;

extern AudioBankManager gAudioBankState;

typedef struct AudioTaskRecord AudioTaskRecord;
typedef struct {
    s16 type;
    u8 pad2[2];
    AudioTaskRecord *record;
} AudioCompletionMessage;
typedef struct {
    void *next;
    u8 pad4[8];
    u32 flags;
    void *framebuffer;
    u8 pad14[4];
    OSTask task;
    OSMesgQueue *completionQueue;
    void *completionMessage;
} AudioSchedulerTask;

struct AudioTaskRecord {
    u8 *buffer;
    u8 *adjustedBuffer;
    s16 samples;
    u8 padA[6];
    AudioSchedulerTask scheduler;
    AudioCompletionMessage completion;
};

typedef struct AudioDmaNode {
    struct AudioDmaNode *next;
    struct AudioDmaNode *prev;
    u32 address;
    u32 frame;
    u8 *buffer;
} AudioDmaNode;

typedef struct {
    s32 values[2][66];
} AudioEffectParameters;

u8 gAudioStarted = 0;
u32 gAudioFrameCount = 0;
u32 gAudioDmaReadCount = 0;
s32 gAudioCommandIndex = 0;
u32 gAudioBankReadCount = 0;
AudioEffectParameters gAudioEffectParameters = { {
    {
        8, 0x1A38,
        0, 192, 0x2666, -0x2666, 0, 0, 0, 0,
        192, 0x188, 0x2666, -0x2666, 0x2B84, 0, 0, 0x2500,
        0x370, 0xB00, 0x4000, -0x4000, 0x11EB, 0, 0, 0x3000,
        0x420, 0x840, 0x2000, -0x2000, 0, 0, 0, 0,
        0xDC0, 0x1810, 0x4000, -0x4000, 0x11EB, 0, 0, 0x3500,
        0xE70, 0x14A0, 0x2000, -0x2000, 0, 0, 0, 0,
        0x14A0, 0x1738, 0x2000, -0x2000, 0, 0, 0, 0,
        0, 0x1970, 0x32C8, -0x32C8, 0, 0x17C, 10, 0x4500,
    },
    {
        1, 0x6E0,
        0, 0x600, 0x3334, 0, 0x7335, 0, 0, 0,
    },
} };

void voice_init(s32);
void *alHeapDBAlloc(u8 *, s32, ALHeap *, s32, s32);
void func_80018DA0(void *, AudioDriverConfig *);
void osStartThread(OSThread *);
s32 osAiSetFrequency(u32);
void func_800037F0(OSThread *, s32, void (*)(void *), void *, void *, s32);
void audio_thread_runtime(void *);
ALDMAproc audio_dma_new_runtime(void *);
ConkerBankFetch audio_bank_fetch_new_runtime(void);
void audio_bank_release_runtime(void *);
void audio_bank_retain_runtime(void *);
void audio_bank_release_now_runtime(void *);
void bzero(void *, s32);
extern AudioTaskRecord *gAudioTaskRecords[3];
extern AudioDmaNode gAudioDmaBuffers[];
extern AudioBufferState gAudioBankBuffers[];

#define AUDIO_LINK(ln, to)                      \
    {                                           \
        (ln)->next = (to)->next;                \
        (ln)->prev = (to);                      \
        if ((to)->next != NULL) {               \
            (to)->next->prev = (ln);            \
        }                                       \
        (to)->next = (ln);                      \
    }

typedef struct {
    Acmd *commands[2];
    AudioTaskRecord *tasks[3];
} AudioWorkSlots;

void audio_create_manager(AudioDriverConfig *c, s32 pri, AudioDeviceConfig *amc) {
    u32 i;
    f32 fsize;

    voice_init((s32)&gAudioHeap);
    c->dma = audio_dma_new_runtime;
    c->outputRate = osAiSetFrequency(amc->frequency);
    c->fetch = audio_bank_fetch_new_runtime;
    c->release = audio_bank_release_runtime;
    c->retain = audio_bank_retain_runtime;
    c->releaseNow = audio_bank_release_now_runtime;
    fsize = (f32)amc->frames * c->outputRate / 30.0f;
    gAudioFrameSamples = (s32)fsize;
    if (gAudioFrameSamples < fsize) {
        gAudioFrameSamples++;
    }
    gAudioFrameSamples = (gAudioFrameSamples / 184) * 184 + 184;
    gAudioShortFrameSamples = gAudioFrameSamples - 184;
    gAudioBufferSampleCapacity = gAudioFrameSamples + 0x54;
    gAudioShortFrameCooldown = 0;
    {
        AudioEffectParameters effects = gAudioEffectParameters;

        c->params[0] = effects.values[0];
        c->params[1] = effects.values[1];
        func_80018DA0(gAudioDriverGlobals, c);
    }
    gAudioDriverGlobalsPtr = gAudioDriverGlobals;
    gAudioDmaBuffers[0].prev = NULL;
    gAudioDmaBuffers[0].next = NULL;
    for (i = 0; i < 51; i++) {
        {
            AudioDmaNode *ln = &gAudioDmaBuffers[i + 1];
            AudioDmaNode *to = &gAudioDmaBuffers[i];

            AUDIO_LINK(ln, to);
        }
        gAudioDmaBuffers[i].buffer = alHeapDBAlloc(0, 0, c->heap, 1, 0x800);
    }
    gAudioDmaBuffers[i].buffer = alHeapDBAlloc(0, 0, c->heap, 1, 0x800);
    bzero(gAudioBankBuffers, 0x4B0);
    gAudioBankBuffers[0].prev = NULL;
    gAudioBankBuffers[0].next = NULL;
    for (i = 0; i < 49; i++) {
        {
            AudioBufferState *ln = &gAudioBankBuffers[i + 1];
            AudioBufferState *to = &gAudioBankBuffers[i];

            AUDIO_LINK(ln, to);
        }
        gAudioBankBuffers[i].buffer = NULL;
    }
    gAudioBankBuffers[i].buffer = NULL;
    for (i = 0; i < 2; i++) {
        ((AudioWorkSlots *)gAudioSlots)->commands[i] =
            alHeapDBAlloc(0, 0, c->heap, 1, amc->maxCommands * sizeof(Acmd));
    }
    gAudioMaxCommands = amc->maxCommands;
    for (i = 0; i < 3; i++) {
        ((AudioWorkSlots *)gAudioSlots)->tasks[i] = alHeapDBAlloc(0, 0, c->heap, 1, 0x90);
        ((AudioWorkSlots *)gAudioSlots)->tasks[i]->completion.type = 2;
        ((AudioWorkSlots *)gAudioSlots)->tasks[i]->completion.record = ((AudioWorkSlots *)gAudioSlots)->tasks[i];
        ((AudioWorkSlots *)gAudioSlots)->tasks[i]->buffer = alHeapDBAlloc(0, 0, c->heap, 1,
         gAudioBufferSampleCapacity * 4);
    }
    osCreateMesgQueue(&gAudioCompletionQueue, gAudioCompletionMessages, 8);
    osCreateMesgQueue(&gAudioQueue, gAudioMessages, 8);
    osCreateMesgQueue(&gAudioDmaQueue, gAudioDmaMessages, 0x20);
    osCreateMesgQueue(&gAudioBankQueue, gAudioBankMessages, 0x28);
    func_800037F0((OSThread *)gAudioThread, 4, audio_thread_runtime, 0, &gAudioBankState, pri);
    gAudioStarted = 1;
    osStartThread((OSThread *)gAudioThread);
}
void osStopThread(OSThread *);

void audio_stop_thread(void) {
    if (gAudioStarted != 0) {
        osStopThread((OSThread *)gAudioThread);
    }
}

void scheduler_add_client(SchedulerClient *, OSMesgQueue *);
s32 audio_make_frame(AudioTaskRecord *, AudioTaskRecord *);
void func_80018E0C(void *);

void audio_thread(s32 arg0) {
    u32 done;
    AudioTaskRecord *previous;
    void *message;
    s32 first;
    SchedulerClient client;
    u32 cadence;
    s16 type;

    done = 0;
    message = 0;
    previous = 0;
    cadence = 0;
    first = 1;
    client.flags = 0;
    scheduler_add_client(&client, &gAudioQueue);
    while (done == 0) {
        osRecvMesg(&gAudioQueue, &message, 1);
        if (gShuttingDown != 0) {
            *(s16 *)message = 4;
        }
        type = *(s16 *)message;
        switch (type) {
        case 1:
            if (cadence >= 2) {
                cadence = 0;
            }
            if (cadence == 0 &&
                audio_make_frame(gAudioTaskRecords[gAudioFrameCount % 3U], previous) != 0) {
                if (first == 0) {
                    osRecvMesg(&gAudioCompletionQueue, &message, 1);
                    previous = ((AudioCompletionMessage *)message)->record;
                }
                first = 0;
            }
            cadence++;
            break;
        case 4:
            done = 1;
            break;
        case 10:
            done = 1;
            break;
        }
    }
    func_80018E0C(gAudioDriverGlobals);
    for (;;) {
        osRecvMesg(&gAudioQueue, &message, 1);
    }
}
u32 osVirtualToPhysical(void *);
s32 osAiSetNextBuffer(void *, u32);
void audio_dma_release_old(void);
void audio_bank_finish_reads(void);
Acmd *func_80019498(Acmd *, s32 *, s16 *, s32);
void osWritebackDCacheAll(void);

s32 audio_make_frame(AudioTaskRecord *info, AudioTaskRecord *lastInfo) {
    s16 *audioPtr;
    Acmd *cmdp;
    s32 cmdLen;
    s32 samplesLeft;
    AudioSchedulerTask *t;
    u32 end;

    audioPtr = (s16 *)osVirtualToPhysical(info->buffer);
    audio_dma_release_old();
    audio_bank_finish_reads();
    samplesLeft = *(volatile u32 *)0xA4500004 >> 2;
    if (lastInfo != NULL) {
        osAiSetNextBuffer(lastInfo->adjustedBuffer, lastInfo->samples << 2);
    }
    if (samplesLeft >= 0xF9 && gAudioShortFrameCooldown == 0) {
        info->samples = gAudioShortFrameSamples;
        gAudioShortFrameCooldown = 2;
    } else {
        info->samples = gAudioFrameSamples;
        if (gAudioShortFrameCooldown != 0) {
            gAudioShortFrameCooldown--;
        }
    }
    end = (u32)audioPtr + (info->samples << 2);
    if ((end & 0x1FFF) == 0) {
        audioPtr += 8;
        info->adjustedBuffer = info->buffer + 0x10;
    } else {
        info->adjustedBuffer = info->buffer;
    }
    cmdp = func_80019498(gAudioSlots[gAudioCommandIndex], &cmdLen, audioPtr, info->samples);
    if (cmdLen == 0) {
        return 0;
    }
    t = &info->scheduler;
    t->next = NULL;
    t->completionQueue = &gAudioCompletionQueue;
    t->completionMessage = &info->completion;
    t->flags = 2;
    t->framebuffer = NULL;
    t->task.t.data_ptr = (u64 *)gAudioSlots[gAudioCommandIndex];
    t->task.t.data_size = (cmdp - gAudioSlots[gAudioCommandIndex]) * sizeof(Acmd);
    t->task.t.type = 2;
    t->task.t.ucode_boot = (u64 *)rspbootTextStart;
    t->task.t.ucode_boot_size = (s32)rspbootTextEnd - (s32)rspbootTextStart;
    t->task.t.flags = 0;
    /* aspMain text begins where the 0xD0-byte rspboot text ends. */
    t->task.t.ucode = (u64 *)(rspbootTextStart + 0xD0);
    t->task.t.ucode_data = (u64 *)aspMainDataStart;
    t->task.t.ucode_data_size = 0x800;
    t->task.t.yield_data_ptr = NULL;
    t->task.t.yield_data_size = 0x400;
    osWritebackDCacheAll();
    osSendMesg(&gAudioTaskQueue, t, 1);
    gAudioCommandIndex ^= 1;
    return 1;
}
/* SDK ALDMAproc contract, using the project scalar aliases. */

typedef struct {
    u8 initialized;
    u8 unk_1[3];
    s32 active;
    void *available;
} AudioDmaManager;

extern AudioDmaManager gAudioDmaState;
s32 audio_dma_read_runtime(s32, s32, void *);

s32 osPiStartDma(OSIoMesg *, s32, s32, u32, void *, u32,
                 OSMesgQueue *);

s32 audio_dma_read(s32 addr, s32 len, void *state) {
    u8 *foundBuffer;
    s32 delta;
    s32 addrEnd;
    s32 buffEnd;
    AudioDmaNode *dmaPtr;
    AudioDmaNode *lastDmaPtr;

    lastDmaPtr = 0;
    dmaPtr = (AudioDmaNode *)gAudioDmaState.active;
    addrEnd = addr + len;
    while (dmaPtr != 0) {
        buffEnd = dmaPtr->address + 0x800;
        if (dmaPtr->address > addr) {
            break;
        } else if (addrEnd <= buffEnd) {
            dmaPtr->frame = gAudioFrameCount;
            foundBuffer = dmaPtr->buffer + addr - dmaPtr->address;
            return (s32)osVirtualToPhysical(foundBuffer);
        }
        lastDmaPtr = dmaPtr;
        dmaPtr = dmaPtr->next;
    }
    dmaPtr = gAudioDmaState.available;
    if (dmaPtr == 0 || gAudioDmaReadCount >= 0x20) {
        return 0;
    }
    gAudioDmaState.available = dmaPtr->next;
    if (dmaPtr->next != 0) {
        dmaPtr->next->prev = dmaPtr->prev;
    }
    if (dmaPtr->prev != 0) {
        dmaPtr->prev->next = dmaPtr->next;
    }
    if (lastDmaPtr != 0) {
        AudioDmaNode *linkNode = dmaPtr;
        AudioDmaNode *linkAfter = lastDmaPtr;

        linkNode->next = linkAfter->next;
        linkNode->prev = linkAfter;
        if (linkAfter->next != 0) {
            linkAfter->next->prev = linkNode;
        }
        linkAfter->next = linkNode;
    } else if (gAudioDmaState.active != 0) {
        lastDmaPtr = (AudioDmaNode *)gAudioDmaState.active;
        gAudioDmaState.active = (s32)dmaPtr;
        dmaPtr->next = lastDmaPtr;
        dmaPtr->prev = 0;
        lastDmaPtr->prev = dmaPtr;
    } else {
        gAudioDmaState.active = (s32)dmaPtr;
        dmaPtr->next = 0;
        dmaPtr->prev = 0;
    }
    foundBuffer = dmaPtr->buffer;
    delta = addr & 1;
    addr -= delta;
    dmaPtr->address = addr;
    dmaPtr->frame = gAudioFrameCount;
    osPiStartDma(&gAudioDmaRequests[gAudioDmaReadCount++], 1, 0, addr, foundBuffer, 0x800,
                  &gAudioDmaQueue);
    return (s32)(osVirtualToPhysical(foundBuffer) + delta);
}

ALDMAproc audio_dma_new(void *state) {
    if (gAudioDmaState.initialized == 0) {
        gAudioDmaState.active = 0;
        gAudioDmaState.available = gAudioDmaBuffers;
        gAudioDmaState.initialized = 1;
    }
    *(void **)state = 0;
    return audio_dma_read_runtime;
}
void audio_dma_release_old(void) {
    u32 i;
    void *message;
    AudioDmaNode *record;
    AudioDmaNode *next;

    message = 0;
    i = 0;
    if (gAudioDmaReadCount != 0) {
        do {
            if (osRecvMesg(&gAudioDmaQueue, &message, 0) == -1) {
                osRecvMesg(&gAudioDmaQueue, &message, 1);
            }
            i++;
        } while (i < gAudioDmaReadCount);
    }
    record = (AudioDmaNode *)gAudioDmaState.active;
    if (record != 0) {
        do {
            next = record->next;
            if (record->frame + 1 < gAudioFrameCount) {
                if (record == (AudioDmaNode *)gAudioDmaState.active) {
                    gAudioDmaState.active = (s32)next;
                }
                {
                    AudioDmaNode *element = record;

                    if (element->next != 0) {
                        element->next->prev = element->prev;
                    }
                    if (element->prev != 0) {
                        element->prev->next = element->next;
                    }
                }
                if (gAudioDmaState.available != 0) {
                    AudioDmaNode *linkNode = record;
                    AudioDmaNode *linkAfter = gAudioDmaState.available;

                    linkNode->next = linkAfter->next;
                    linkNode->prev = linkAfter;
                    if (linkAfter->next != 0) {
                        linkAfter->next->prev = linkNode;
                    }
                    linkAfter->next = linkNode;
                } else {
                    gAudioDmaState.available = record;
                    record->next = 0;
                    record->prev = 0;
                }
            }
            record = next;
        } while (next != 0);
    }
    gAudioDmaReadCount = 0;
    gAudioFrameCount++;
}
void audio_bank_release(void *handle) {
    if (((u32)handle & 1) == 0) {
        ((AudioBufferState *)handle)->refCount--;
    }
}
void audio_bank_free(void *);

void audio_bank_release_now(void *handle) {
    if (((u32)handle & 1) == 0) {
        ((AudioBufferState *)handle)->refCount--;
        if (((AudioBufferState *)handle)->refCount == 0) {
            audio_bank_free(handle);
        }
    }
}
void audio_bank_retain(void *handle) {
    if (((u32)handle & 1) == 0) {
        if (((AudioBufferState *)handle)->state == 1) {
            if (((AudioBufferState *)handle)->fetchMode == 1) {
                ((AudioBufferState *)handle)->refCount++;
            }
            ((AudioBufferState *)handle)->state = 2;
            return;
        }
        ((AudioBufferState *)handle)->refCount++;
    }
}
void func_850AD770(void);

void audio_bank_free(void *handle) {
    AudioBufferState *record = handle;

    if ((u32)handle & 1) {
        gLastActivity = ACTIVITY_AUDIO_TIMER | 4;
        func_850AD770();
        return;
    }
    {
        s32 *ownerSlot = record->ownerSlot;

        *ownerSlot = record->savedValue;
    }
    if (record == gAudioBankState.active) {
        gAudioBankState.active = record->next;
    }
    if (record->next != 0) {
        record->next->prev = record->prev;
    }
    if (record->prev != 0) {
        record->prev->next = record->next;
    }
    if (gAudioBankState.freeAnchor != 0) {
        AudioBufferState *linkNode = record;
        AudioBufferState *linkAfter = gAudioBankState.freeAnchor;

        linkNode->next = linkAfter->next;
        linkNode->prev = linkAfter;
        if (linkAfter->next != 0) {
            linkAfter->next->prev = linkNode;
        }
        linkAfter->next = linkNode;
    } else {
        gAudioBankState.freeAnchor = record;
        record->next = 0;
        record->prev = 0;
    }
}
s32 memory_alloc(s32, s32, s32, s32);
void memory_set_tag(void *, s32);
void osInvalDCache(void *, s32);
void osWritebackDCache(void *, s32);

void *audio_bank_fetch(void *entrySlot, s32 mode) {
    AudioBufferState *record;
    AudioBufferState *reuse;
    s32 size;
    s32 alignedSize;
    AudioBufferState *anchor;
    u32 value;
    s32 *ownerSlot;

    reuse = 0;
    value = *(u32 *)entrySlot;
    if (value & 1) {
        if (mode == 0) {
            size = (value & 0xFF) + 1;
        } else {
            size = (value & 0xFF & ~1) << 6;
        }
        record = gAudioBankState.available;
        if (record == 0) {
            record = gAudioBankState.active;
            while (record != 0) {
                if (record->refCount == 0 && record->fetchMode == 0 && record->state == 2) {
                    reuse = record;
                }
                record = record->next;
            }
            record = reuse;
            if (record != 0) {
                ownerSlot = record->ownerSlot;
                *ownerSlot = record->savedValue;
                memory_set_tag(record->buffer, 4);
                record->buffer = 0;
                record->ownerSlot = 0;
                if (record == gAudioBankState.active) {
                    gAudioBankState.active = record->next;
                }
                {
                    AudioBufferState *element = record;

                    if (element->next != 0) {
                        element->next->prev = element->prev;
                    }
                    if (element->prev != 0) {
                        element->prev->next = element->next;
                    }
                }
            }
        } else {
            gAudioBankState.available = record->next;
            {
                AudioBufferState *element = record;

                if (element->next != 0) {
                    element->next->prev = element->prev;
                }
                if (element->prev != 0) {
                    element->prev->next = element->next;
                }
            }
        }
        if (record != 0) {
            record->next = 0;
            record->prev = 0;
            if (gAudioBankState.pending != 0) {
                AudioBufferState *linkNode = record;
                AudioBufferState *linkAfter = gAudioBankState.pending;

                linkNode->next = linkAfter->next;
                linkNode->prev = linkAfter;
                if (linkAfter->next != 0) {
                    linkAfter->next->prev = linkNode;
                }
                linkAfter->next = linkNode;
            } else {
                gAudioBankState.pending = record;
                record->next = 0;
                record->prev = 0;
            }
            record->savedValue = value;
            record->refCount = 0;
            record->fetchMode = mode;
            record->ownerSlot = entrySlot;
            record->state = 0;
            if (gAudioBankReadCount < 0x28U) {
                alignedSize = (size + 0xF) & ~0xF;
                record->buffer = (void *)memory_alloc(alignedSize, 0xFF, 2, 0);
                bzero(record->buffer, alignedSize);
            } else {
                record->buffer = 0;
            }
            if (record->buffer != 0) {
                osWritebackDCache(record->buffer, alignedSize);
                osInvalDCache(record->buffer, alignedSize);
                osPiStartDma(&gAudioBankRequests[gAudioBankReadCount++], 1, 0,
                             (value >> 5) & ~7U, record->buffer, alignedSize,
                             &gAudioBankQueue);
                *(u32 *)entrySlot = (u32)record;
            }
        }
        return 0;
    }
    *(u32 *)entrySlot = value;
    record = (AudioBufferState *)value;
    if (record->state != 0) {
        if (mode == 1) {
            if (record->state == 1) {
                record->state = 2;
            } else {
                record->refCount++;
            }
        }
        return record->buffer;
    }
    return 0;
}

void *audio_bank_fetch_runtime(void *, s32);

ConkerBankFetch audio_bank_fetch_new(void) {
    if (gAudioBankState.initialized == 0) {
        gAudioBankState.active = 0;
        gAudioBankState.available = gAudioBankBuffers;
        gAudioBankState.pending = 0;
        gAudioBankState.freeAnchor = 0;
        gAudioBankState.initialized = 1;
    }
    return audio_bank_fetch_runtime;
}
typedef struct {
    u8 pad0[0xA];
    u8 fieldA;
} AudioWaveState;

typedef struct {
    u8 pad0[8];
    AudioWaveState *wave;
} AudioBankSound;

typedef struct {
    u8 pad0[0xE];
    s16 soundCount;
    AudioBankSound *sounds[1];
} AudioInstrument;

void memory_free(s32);
void audio_bank_free_unused(void);

void audio_bank_finish_reads(void) {
    u32 i;
    u32 sound;
    s32 found;
    s32 received;
    void *message;
    AudioBufferState *record;
    AudioBufferState *next;
    AudioInstrument *instrument;
    AudioWaveState *wave;
    s32 busy;

    received = 0;
    message = 0;
    for (i = 0; i < gAudioBankReadCount; i++) {
        if (osRecvMesg(&gAudioBankQueue, &message, 0) != -1) {
            record = gAudioBankState.pending;
            received++;
            found = 0;
            while (record != 0 && found == 0) {
                if (record->buffer == ((OSIoMesg *)message)->dramAddr) {
                    if (record == gAudioBankState.pending) {
                        gAudioBankState.pending = record->next;
                    }
                    {
                        AudioBufferState *element = record;

                        if (element->next != 0) {
                            element->next->prev = element->prev;
                        }
                        if (element->prev != 0) {
                            element->prev->next = element->next;
                        }
                    }
                    record->next = 0;
                    record->prev = 0;
                    if (gAudioBankState.active != 0) {
                        AudioBufferState *linkNode = record;
                        AudioBufferState *linkAfter = gAudioBankState.active;

                        linkNode->next = linkAfter->next;
                        linkNode->prev = linkAfter;
                        if (linkAfter->next != 0) {
                            linkAfter->next->prev = linkNode;
                        }
                        linkAfter->next = linkNode;
                    } else {
                        gAudioBankState.active = record;
                        record->next = 0;
                        record->prev = 0;
                    }
                    if (record->fetchMode == 1) {
                        instrument = record->buffer;
                        for (sound = 0; sound < (u32)instrument->soundCount; sound++) {
                            instrument->sounds[sound] = (AudioBankSound *)
                                ((u32)instrument->sounds[sound] + (u32)record->buffer);
                        }
                    }
                    record->state = 1;
                    record->refCount++;
                    found = 1;
                } else {
                    record = record->next;
                }
            }
        }
    }
    gAudioBankReadCount -= received;
    record = gAudioBankState.freeAnchor;
    if (record != 0) {
        do {
            busy = 0;
            next = record->next;
            if (record->fetchMode == 1) {
                AudioInstrument *cleanupInstrument = record->buffer;
                for (sound = 0; sound < (u32)cleanupInstrument->soundCount; sound++) {
                    wave = cleanupInstrument->sounds[sound]->wave;
                    if (wave->fieldA != 0) {
                        wave->fieldA = 0;
                        busy = 1;
                    }
                }
            }
            if (busy == 0) {
                record->refCount = 0;
                record->state = 0;
                memory_free((s32)record->buffer);
                record->ownerSlot = 0;
                if (record == gAudioBankState.freeAnchor) {
                    gAudioBankState.freeAnchor = next;
                }
                {
                    AudioBufferState *element = record;

                    if (element->next != 0) {
                        element->next->prev = element->prev;
                    }
                    if (element->prev != 0) {
                        element->prev->next = element->next;
                    }
                }
                if (gAudioBankState.available != 0) {
                    AudioBufferState *linkNode = record;
                    AudioBufferState *linkAfter = gAudioBankState.available;

                    linkNode->next = linkAfter->next;
                    linkNode->prev = linkAfter;
                    if (linkAfter->next != 0) {
                        linkAfter->next->prev = record;
                    }
                    linkAfter->next = record;
                    record = next;
                    continue;
                } else {
                    gAudioBankState.available = record;
                    record->next = 0;
                    record->prev = 0;
                }
            }
            record = next;
        } while (next != 0);
    }
    if (gAudioFreeUnusedBanksRequested != 0) {
        audio_bank_free_unused();
        gAudioFreeUnusedBanksRequested = 0;
    }
}
void audio_bank_free_unused(void) {
    AudioBufferState *record;
    AudioBufferState *next;
    AudioBufferState *anchor;
    s32 *ownerSlot;

    record = gAudioBankState.active;
    if (record != 0) {
        do {
            next = record->next;
            if ((record->refCount == 0) && (record->fetchMode == 0)) {
                ownerSlot = record->ownerSlot;
                *ownerSlot = record->savedValue;
                record->ownerSlot = 0;
                if (record == gAudioBankState.active) {
                    gAudioBankState.active = next;
                }
                if (record->next != 0) {
                    record->next->prev = record->prev;
                }
                if (record->prev != 0) {
                    record->prev->next = record->next;
                }
                anchor = gAudioBankState.freeAnchor;
                if (anchor != 0) {
                    {
                        AudioBufferState *linkNode = record;
                        AudioBufferState *linkAfter;

                        linkNode->next = anchor->next;
                        linkNode->prev = anchor;
                        linkAfter = anchor;
                        anchor = linkAfter->next;
                        if (linkAfter->next != 0) {
                            linkAfter->next->prev = linkNode;
                        }
                        linkAfter->next = linkNode;
                    }
                } else {
                    gAudioBankState.freeAnchor = record;
                    record->next = 0;
                    record->prev = 0;
                }
            }
            record = next;
        } while (next != 0);
    }
}
