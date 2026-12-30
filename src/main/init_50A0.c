#include "types.h"
#include "libultra_os.h"
#include "main_sched.h"

/*
 * Reviewed source unit: src/main/init_50A0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_unassigned_code_owners.md
 *
 * Scheduler start, its client helpers and the pre-NMI thread. The object
 * owns the stacks, threads and queues it defines; config/main/us-sched-bss.ld
 * keeps them at their addresses.
 */

/* hoist-externs: leave, IDO orders this unit's static .bss (0x8003B260 and up) by the number of symbols
 * the file declares, modulo 256, so a changed globals.h in view can move its stacks, threads and
 * queues. Its globals come from main_sched.h. The count is close to a bad range: four more
 * declarations in view (types.h, libultra_os.h, main_sched.h or this file) move the storage, up
 * to 209 fewer do not. Evidence: docs/evidence/boundaries/main/main_unassigned_code_owners.md */

/* A thread with the 0x80 bytes that follow it; nothing refers to those bytes. */
typedef union SchedulerThread {
    OSThread thread;
    u8 storage[0x230];
} SchedulerThread;

void func_800037F0(OSThread *, s32, void (*)(void *), void *, void *, s32);
void video_init(void);
void osMotorStop(OSPfs *);
s32 osMotorInit(OSMesgQueue *, OSPfs *, s32);
void audio_stop_thread(void);
void osStartThread(OSThread *);
void osSetThreadPri(OSThread *, s32);
void osStopThread(OSThread *);
void __osViInit(void);
void osViSetEvent(OSMesgQueue *, OSMesg, u32);
void osWritebackDCacheAll(void);
u64 osGetTime(void);
void scheduler_thread_runtime(void *);
void reset_thread_runtime(void *);

static u64 sSchedulerStack[0x80];
static OSMesg sGraphicsTaskMessages[3];
static OSMesg sAudioTaskMessages[4];
static OSMesg sSchedulerMessages[8];
static SchedulerThread sSchedulerThread;
static u64 sResetStack[0x20];
static OSMesgQueue sResetQueue;
static OSMesg sResetMessages[2];
static SchedulerThread sResetThread;

void scheduler_init(OSMesgQueue *queue) {
    sSchedulerStack[0] = 0xFEFEFEFE;
    gSchedulerClients = 0;
    gSchedulerGameQueue = queue;
    gRetraceCount = 0xFF;
    gSchedulerRetraceTarget = 0;
    gSchedulerRetraceCountdown = 0;
    osCreateMesgQueue(&gGraphicsTaskQueue, sGraphicsTaskMessages, 3);
    osCreateMesgQueue(&gAudioTaskQueue, sAudioTaskMessages, 1);
    osCreateMesgQueue(&gSchedulerQueue, sSchedulerMessages, 8);
    video_init();
    osViSetEvent(&gSchedulerQueue, 0, 1);
    func_800237C0(9, &gSchedulerQueue, (OSMesg)1);
    func_800237C0(4, &gSchedulerQueue, (OSMesg)2);
    func_800037F0(&sSchedulerThread.thread, 0x14, scheduler_thread_runtime, 0, &sSchedulerStack[0x80], 13);
    osStartThread(&sSchedulerThread.thread);
}

void scheduler_add_client(SchedulerClient *client, OSMesgQueue *queue) {
    client->queue = queue;
    client->next = gSchedulerClients;
    gSchedulerClients = client;
}

void scheduler_notify_game(void) {
    osSendMesg(gSchedulerGameQueue, gSchedulerRetraceMessage, 0);
}

void reset_init(void) {
    osCreateMesgQueue(&sResetQueue, sResetMessages, 2);
    func_800237C0(14, &sResetQueue, (OSMesg)5);
    func_800037F0(&sResetThread.thread, 0x15, reset_thread_runtime, 0, &sResetStack[0x20], 250);
    osStartThread(&sResetThread.thread);
}

void func_80005298(void) {
}

void reset_thread(void *argument) {
    static u64 resetTime;
    OSMesg message = 0;
    s32 i;

    if (__osShutdown == 0) {
        osRecvMesg(&sResetQueue, &message, 1);
    }
    gShuttingDown = 1;
    osStopThread(&piThread);
    osStopThread(&gMainThread);
    audio_stop_thread();
    resetTime = osGetTime();
    __osViInit();
    gPagingRejectMiss = 1;
    osSetThreadPri(0, 11);
    if (gControllersInitialized != 0) {
        if (gControllerReadReady == 0) {
            osRecvMesg(&gSerialQueue, &gControllerReadMessage, 1);
        }
        for (i = 0; i < 4; i++) {
            if (gRumbleConnected[i] != 0) {
                osMotorInit(&gSerialQueue, &gRumblePaks[i], i);
                osMotorStop(&gRumblePaks[i]);
                gRumbleMotorOn[i] = 0;
            }
        }
    }
    while (osGetTime() < resetTime + 0x22ADD7) {
    }
    while (osGetTime() < resetTime + 0x7270E0) {
    }
    osWritebackDCacheAll();
    while (1) {
    }
}
