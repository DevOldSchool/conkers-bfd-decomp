#ifndef CONKER_GAME_OBJECTS_H
#define CONKER_GAME_OBJECTS_H

#include "types.h"

/*
 * Objects behind shared globals (docs/decompilation-workflow.md, ruling of 2026-12-23), one structure each. Sizes and
 * members come from the allocations, clears, loads and stores of the matched code. globals.h includes this header.
 * New shared structures go here and not into types.h: src/done/main/init_34E0.c sees types.h, and IDO moves that
 * unit's static storage when the number of types in view changes.
 */

/* A listener of the scheduler thread, linked in the list at D_8003B234: the SDK OSScClient plus a flag word. */
typedef struct SchedulerClient {
    struct SchedulerClient *next;
    OSMesgQueue *queue;
    u32 flags;  // bit 0 skips the retrace message
} SchedulerClient;

#endif
