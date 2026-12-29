#ifndef CONKER_MAIN_SCHED_H
#define CONKER_MAIN_SCHED_H

#include "types.h"

/*
 * Globals and the client type of the scheduler unit, src/main/init_50A0.c.
 * That unit cannot include globals.h (see its hoist-externs note), so they are
 * declared here and globals.h includes this header. Every declaration this
 * header gains or loses changes the unit's symbol count: four more move its
 * storage, so add nothing here without building main from fresh objects.
 */
#include <PR/os_thread.h>
#include <PR/os_message.h>
#include <PR/os_pfs.h>

/* A listener of the scheduler thread, linked in the list at gSchedulerClients: the SDK OSScClient plus a flag word. */
typedef struct SchedulerClient {
    struct SchedulerClient *next;
    OSMesgQueue *queue;
    u32 flags;  // bit 0 skips the retrace message
} SchedulerClient;

extern u8 D_8002AAE0;
extern u8 D_8002AAE4;
extern u8 gShuttingDown;
/* 0x230 bytes each in the ROM, as the note in globals.h says: do not use sizeof or fp2 to fp30. */
extern OSThread D_80031AE0;
extern OSThread piThread;
extern OSMesgQueue gGraphicsTaskQueue;
extern OSMesgQueue gAudioTaskQueue;
extern OSMesgQueue gSchedulerQueue;
extern OSMesgQueue *D_8003B230;
extern SchedulerClient *gSchedulerClients;
extern u8 gRetraceCount;
extern u8 D_8003B239;
extern u8 D_8003B23A;
extern u8 D_8003B240[];
extern u8 D_80084064;
extern OSPfs gRumblePaks[4];
extern OSMesgQueue gSerialQueue;
extern u8 gRumbleConnected[4];
extern u8 gRumbleMotorOn[4];
extern void *D_800BE990;
extern u32 __osShutdown;

#endif
