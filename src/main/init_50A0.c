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
void func_800039C0(void);
void func_80005570(OSPfs *);
s32 func_800057E0(OSMesgQueue *, OSPfs *, s32);
void func_800093CC(void);
void osStartThread(OSThread *);
void osSetThreadPri(OSThread *, s32);
void osStopThread(OSThread *);
void __osViInit(void);
void osViSetEvent(OSMesgQueue *, OSMesg, u32);
void osWritebackDCacheAll(void);
u64 osGetTime(void);
void D_100049E0(void *);
void D_100052A0(void *);

static u64 D_8003B260[0x80];
static OSMesg D_8003B660[3];
static OSMesg D_8003B670[4];
static OSMesg D_8003B680[8];
static SchedulerThread D_8003B6A0;
static u64 D_8003B8D0[0x20];
static OSMesgQueue D_8003B9D0;
static OSMesg D_8003B9E8[2];
static SchedulerThread D_8003B9F0;

void scheduler_init(OSMesgQueue *queue) {
    D_8003B260[0] = 0xFEFEFEFE;
    gSchedulerClients = 0;
    D_8003B230 = queue;
    gRetraceCount = 0xFF;
    D_8003B239 = 0;
    D_8003B23A = 0;
    osCreateMesgQueue(&gGraphicsTaskQueue, D_8003B660, 3);
    osCreateMesgQueue(&D_8003B200, D_8003B670, 1);
    osCreateMesgQueue(&gSchedulerQueue, D_8003B680, 8);
    func_800039C0();
    osViSetEvent(&gSchedulerQueue, 0, 1);
    func_800237C0(9, &gSchedulerQueue, (OSMesg)1);
    func_800237C0(4, &gSchedulerQueue, (OSMesg)2);
    func_800037F0(&D_8003B6A0.thread, 0x14, D_100049E0, 0, &D_8003B260[0x80], 13);
    osStartThread(&D_8003B6A0.thread);
}

void scheduler_add_client(SchedulerClient *client, OSMesgQueue *queue) {
    client->queue = queue;
    client->next = gSchedulerClients;
    gSchedulerClients = client;
}

void func_800051E8(void) {
    osSendMesg(D_8003B230, D_8003B240, 0);
}

void func_80005218(void) {
    osCreateMesgQueue(&D_8003B9D0, D_8003B9E8, 2);
    func_800237C0(14, &D_8003B9D0, (OSMesg)5);
    func_800037F0(&D_8003B9F0.thread, 0x15, D_100052A0, 0, &D_8003B8D0[0x20], 250);
    osStartThread(&D_8003B9F0.thread);
}

void func_80005298(void) {
}

void func_800052A0(void *argument) {
    static u64 resetTime;
    OSMesg message = 0;
    s32 i;

    if (__osShutdown == 0) {
        osRecvMesg(&D_8003B9D0, &message, 1);
    }
    gShuttingDown = 1;
    osStopThread(&piThread);
    osStopThread(&D_80031AE0);
    func_800093CC();
    resetTime = osGetTime();
    __osViInit();
    D_8002AAE0 = 1;
    osSetThreadPri(0, 11);
    if (D_8002AAE4 != 0) {
        if (D_80084064 == 0) {
            osRecvMesg(&gSerialQueue, &D_800BE990, 1);
        }
        for (i = 0; i < 4; i++) {
            if (gRumbleConnected[i] != 0) {
                func_800057E0(&gSerialQueue, &gRumblePaks[i], i);
                func_80005570(&gRumblePaks[i]);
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
