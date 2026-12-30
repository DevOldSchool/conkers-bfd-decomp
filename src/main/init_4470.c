#include "types.h"
#include "rom_range.h"
#include "libultra_os.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_4470.c
 * Boundary evidence: docs/evidence/boundaries/main/main_allocator_transfer_controller_boundaries.md
 */

void osInvalDCache(void *, s32);
s32 osPiStartDma(OSIoMesg *, s32, s32, u32, void *, u32, OSMesgQueue *);

void osCreatePiManager(s32, OSMesgQueue *, void **, s32);

void rom_init(void) {
    s32 slot;

    osCreatePiManager(0x96, &gPiManagerQueue, gPiManagerMessages, 0xC8);
    slot = 0;
    for (;;) {
        osCreateMesgQueue(&gRomBlockingQueues[slot], &gRomBlockingMessages[slot], 1);
        slot++;
        if (gRomBlockingMessagesEnd == &gRomBlockingMessages[slot]) {
            break;
        }
    }
    osCreateMesgQueue(&gRomReadQueue, gRomReadMessages, 0x12C);
    gRomReadRequestIndex = 0;
    gRomPendingReads = 0;
}
void rom_read_direct(u32, void *, u32);

void rom_read(u32 source, void *destination, u32 size, s32 blocking) {
    OSMesgQueue *queue;
    OSIoMesg request;
    OSIoMesg *message;
    s32 queueIndex;
    u8 messageIndex;

    queueIndex = __osRunningThread->id - 3;
    if ((size < 0xC8U) && (queueIndex == 0)) {
        rom_read_direct(source, destination, size);
        return;
    }
    if ((queueIndex >= 4) || (queueIndex < 0)) {
        queueIndex = 0;
    }
    if (blocking == 0) {
        if (gRomPendingReads == 0x12C) {
            return;
        }
        messageIndex = gRomReadRequestIndex;
        message = &gRomReadRequests[messageIndex];
        queue = &gRomReadQueue;
        if (messageIndex == 0x12B) {
            gRomReadRequestIndex = 0;
        } else {
            gRomReadRequestIndex = messageIndex + 1;
        }
        gRomPendingReads++;
    } else {
        message = &request;
        queue = &gRomBlockingQueues[queueIndex];
    }
    osInvalDCache(destination, ((s32 *)&size)[0]);
    osPiStartDma(message, 0, 0, source, destination, size, queue);
    if (blocking != 0) {
        osRecvMesg(queue, 0, 1);
    }
}
void rom_wait_reads(void) {
    s32 i;

    for (i = 0; i < (s32)gRomPendingReads; i++) {
        osRecvMesg(&gRomReadQueue, 0, 1);
    }
    gRomPendingReads = 0;
}
void rom_read_chunked(u32 source, void *destination, u32 size) {
    OSIoMesg request;
    void *response;
    s32 queueIndex;
    u32 chunk;
    u32 processed;

    processed = 0;
    queueIndex = __osRunningThread->id - 3;
    if ((queueIndex >= 4) || (queueIndex < 0)) {
        queueIndex = 0;
    }
    osInvalDCache(destination, size);
    if (size != 0) {
        do {
            if (size - processed < 0x14000U) {
                chunk = size - processed;
            } else {
                chunk = 0x14000;
            }
            osPiStartDma(&request, 0, 0, source, destination, chunk, &gRomBlockingQueues[queueIndex]);
            osRecvMesg(&gRomBlockingQueues[queueIndex], &response, 1);
            processed += chunk;
            source += chunk;
            destination = (u8 *)destination + chunk;
        } while (processed < size);
    }
}
typedef union {
    s32 word;
    u16 half[2];
} TransferWord;

void osStartThread(OSThread *);

void rom_read_direct(u32 source, void *destination, u32 size) {
    u32 count;
    TransferWord data;
    u32 status;
    u32 offset;
    u32 readAddress;
    u8 *writeAddress;

    gRomDirectReadActive = 1;
    size = (size + 1) & ~1U;
    while (gPiReadActive != 0) {
    }
    while ((status = *(volatile u32 *)0xA4600010) & 3) {
    }
    source |= (u32)D_80000308;
    if (source & 2) {
        size -= 2;
        readAddress = source;
        data.word = *(volatile u32 *)((readAddress - 2) | 0xA0000000);
        count = size - 2;
        offset = 0;
        *(u16 *)((void **)&destination)[0] = data.half[1];
        if (count != 0) {
            readAddress = source + 2;
            writeAddress = ((void **)&destination)[0];
            do {
                data.word = *(volatile u32 *)((readAddress + offset) | 0xA0000000);
                offset += 4;
                ((s16 *)writeAddress)[1] = data.word >> 16;
                writeAddress += 4;
                *(u16 *)writeAddress = data.word & 0xFFFF;
            } while (offset < count);
        }
        if (size & 2) {
            data.word = *(volatile u32 *)((source + offset + 2) | 0xA0000000);
            *(u16 *)((u8 *)((void **)&destination)[0] + offset + 2) = data.half[0];
        }
    } else {
        count = size - 2;
        offset = 0;
        if (count != 0) {
            readAddress = source;
            writeAddress = ((void **)&destination)[0];
            do {
                *(u32 *)writeAddress = *(volatile u32 *)(readAddress | 0xA0000000);
                offset += 4;
                readAddress += 4;
                writeAddress += 4;
            } while (offset < count);
        }
        if (size & 2) {
            data.word = *(volatile u32 *)((offset + source) | 0xA0000000);
            *(u16 *)((u8 *)((void **)&destination)[0] + offset) = data.half[0];
        }
    }
    gRomDirectReadActive = 0;
    if (gPiWaitingForDirectRead != 0) {
        osStartThread(&piThread);
    }
}
