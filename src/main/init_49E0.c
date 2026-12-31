#include "types.h"
#include "libultra_os.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_49E0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_allocator_transfer_controller_boundaries.md
 */

typedef struct {
    u8 pad0[0xC];
    u32 flags;
    void *framebuffer;
    u8 pad14[4];
    OSTask task;
    OSMesgQueue *completionQueue;
    void *completionMessage;
} SchedulerTask;

SchedulerTask *gSchedulerGraphicsTask = 0;
SchedulerTask *gSchedulerAudioTask = 0;
SchedulerTask *gLastStartedGraphicsTask = 0;
u8 gShuttingDown = 0;
s8 gSchedulerLockupCountdownPaused = 1;
s16 gSchedulerLockupCountdown = 800;
/* Unreferenced by native code; reproduces the ROM word inside this unit's extent. */
s32 D_8002AC68 = -1;
s8 gAudioTimerPending = 0;
void colour_framebuffer_run_effects(s32);
void osViSwapBuffer(void *);

void scheduler_finish_graphics_task(void);

void scheduler_start_next_graphics_task(void);
void scheduler_try_finish_graphics_task(void);
void osSpTaskLoad(OSTask *);
void osSpTaskStartGo(OSTask *);
u32 osAiGetStatus(void);
s32 osSetTimer(void *, u64, u64, OSMesgQueue *, void *);
u32 osSpTaskYielded(OSTask *);
void osSpTaskYield(void);
s32 osContStartReadData(OSMesgQueue *);

void scheduler_thread(void *arg0) {
    void *message;
    SchedulerClient *client;
    u64 delay;

    gAudioTaskRunning = 0;
    gGraphicsTaskState = 0;
    gGraphicsDpDone = 1;
    gGraphicsSpBusy = 0;
    *(s16 *)gSchedulerRetraceMessage = 1;
    message = 0;
    arg0 = 0;
    gSchedulerPreNmiMessage = 4;
    while (1) {
        osRecvMesg(&gSchedulerQueue, &message, 1);
        switch ((s32)message) {
        case 0:
            client = gSchedulerClients;
            while (client != 0) {
                if ((client->flags & 1) == 0) {
                    osSendMesg(client->queue, gSchedulerRetraceMessage, 0);
                }
                client = client->next;
            }
            if ((gRetraceCount != 0xFF) && (gRetraceCount < 0xFF)) {
                gRetraceCount++;
            }
            if (gSchedulerRetraceCountdown != 0) {
                gSchedulerRetraceCountdown--;
            }
            arg0 = (void *)(u32)gAudioTaskRunning;
            if ((arg0 == 0) && (gAudioTimerPending == 0)) {
                if (osRecvMesg(&gAudioTaskQueue, (void **)&gSchedulerAudioTask, 0) == 0) {
                    delay = 200000;
                    if ((gGraphicsTaskState != 0) || ((osAiGetStatus() & 0x80000000U) == 0)) {
                        delay = 20000;
                    }
                    osSetTimer(&gSchedulerAudioTimer, delay, 0, &gSchedulerQueue, (void *)3);
                    gAudioTimerPending = 1;
                }
            }
            if (gAudioTaskRunning == 0) {
                scheduler_start_next_graphics_task();
            }
            arg0 = 0;
            break;
        case 2:
            if (gGraphicsTaskState == 3) {
                if (osSpTaskYielded(&gSchedulerGraphicsTask->task) == 1) {
                    osSpTaskLoad(&gSchedulerAudioTask->task);
                    osSpTaskStartGo(&gSchedulerAudioTask->task);
                    gAudioTaskRunning = 1;
                    gGraphicsTaskState = 4;
                } else {
                    gGraphicsTaskState = 1;
                    osSpTaskLoad(&gSchedulerAudioTask->task);
                    osSpTaskStartGo(&gSchedulerAudioTask->task);
                    gAudioTaskRunning = 1;
                    gGraphicsSpBusy = 0;
                }
            } else if (gAudioTaskRunning != 0) {
                osSendMesg(gSchedulerAudioTask->completionQueue, gSchedulerAudioTask->completionMessage, 1);
                gAudioTaskRunning = 0;
                if (gGraphicsTaskState == 4) {
                    osSpTaskLoad(&gSchedulerGraphicsTask->task);
                    osSpTaskStartGo(&gSchedulerGraphicsTask->task);
                    gGraphicsTaskResumed = 1;
                    gGraphicsTaskState = 1;
                }
            } else {
                gGraphicsSpBusy = 0;
                if (gGraphicsDpDone == 1) {
                    scheduler_try_finish_graphics_task();
                }
            }
            break;
        case 1:
            gGraphicsDpDone = 1;
            if (gGraphicsSpBusy == 0) {
                scheduler_try_finish_graphics_task();
            }
            break;
        case 3:
            gAudioTimerPending = (s32)arg0;
            if (gGraphicsSpBusy != 0) {
                osSpTaskYield();
                gGraphicsTaskState = 3;
            } else {
                osSpTaskLoad(&gSchedulerAudioTask->task);
                osSpTaskStartGo(&gSchedulerAudioTask->task);
                gAudioTaskRunning = 1;
            }
            break;
        case 6:
            if (gShuttingDown == 0) {
                osContStartReadData(&gSerialQueue);
            }
            break;
        }
    }
}
void scheduler_start_graphics_task(void);
void scheduler_try_finish_graphics_task(void);
void *osViGetCurrentFramebuffer(void);
void *osViGetNextFramebuffer(void);

void scheduler_start_next_graphics_task(void) {
    if (gGraphicsTaskState == 0) {
        if (osRecvMesg(&gGraphicsTaskQueue, (void **)&gSchedulerGraphicsTask, 0) == 0) {
            if ((osViGetCurrentFramebuffer() != gSchedulerGraphicsTask->framebuffer) &&
                (osViGetNextFramebuffer() != gSchedulerGraphicsTask->framebuffer) &&
                ((gSchedulerRetraceCountdown == 0) || (gRetraceCount >= gSchedulerRetraceTarget))) {
                if ((gRetraceCount != 0xFF) &&
                    ((gRetraceCount >= gSchedulerRetraceTarget) || (gSchedulerRetraceCountdown == 0))) {
                    gSchedulerRetraceTarget = gRetraceCount;
                }
                scheduler_start_graphics_task();
                return;
            }
            gGraphicsTaskState = 2;
        }
    } else if (gGraphicsTaskState == 2) {
        if ((gSchedulerRetraceCountdown == 0) || (gRetraceCount >= gSchedulerRetraceTarget)) {
            scheduler_start_graphics_task();
        }
    } else if (gGraphicsTaskState == 6) {
        scheduler_try_finish_graphics_task();
    }
}
void osSpTaskLoad(OSTask *);
void osSpTaskStartGo(OSTask *);

void scheduler_start_graphics_task(void) {
    if (gShuttingDown == 0) {
        osSpTaskLoad(&gSchedulerGraphicsTask->task);
        osSpTaskStartGo(&gSchedulerGraphicsTask->task);
        gGraphicsTaskResumed = 0;
        gLastStartedGraphicsTask = gSchedulerGraphicsTask;
        gGraphicsSpBusy = 1;
        gGraphicsDpDone = 0;
        if ((gRetraceCount == 0xFF) || ((gRetraceCount >= 0xB) && ((gRetraceCount >= 0x15) || (gCutsceneState[0] != 1)))) {
            gRetraceCount = 2;
        }
        gFrameTicks = gRetraceCount;
        gRetraceCount = 0;
        gGraphicsTaskState = 1;
        osSendMesg(gSchedulerGameQueue, gSchedulerRetraceMessage, 0);
    }
}
void scheduler_try_finish_graphics_task(void) {
    if ((s32)gRetraceCount <= 0) {
        gGraphicsTaskState = 6;
        return;
    }
    scheduler_finish_graphics_task();
}
void scheduler_finish_graphics_task(void) {
    void *framebuffer;

    gGraphicsTaskState = 0;
    framebuffer = gSchedulerGraphicsTask->framebuffer;
    if ((gSchedulerGraphicsTask->flags & 0x40) && (gShuttingDown == 0)) {
        colour_framebuffer_run_effects((s32)framebuffer);
        osViSwapBuffer(framebuffer);
    }
    osSendMesg(gSchedulerGraphicsTask->completionQueue, gSchedulerGraphicsTask->completionMessage, 1);
}
