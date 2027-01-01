#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/effect_queue.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

typedef struct EffectQueueEntry {
    u8 unk_0[0x10];
    s32 payload;
    struct EffectQueueEntry *older;
    struct EffectQueueEntry *newer;
    u8 releaseCallback;
} EffectQueueEntry;

typedef struct EffectQueue {
    u8 unk_0[0x10];
    EffectQueueEntry *newest;
    EffectQueueEntry *oldest;
    s32 capacity;
    s32 count;
    s16 timeout;
    s16 timer;
    u8 flags;            // bit 0: count timer down
    u8 unk_25[3];
} EffectQueue;

void effect_queue_update(EffectQueue *queue) {
    EffectQueueEntry *next;
    EffectQueueEntry *node;
    s16 timer;

    if (queue->count == 0) {
        return;
    }
    timer = queue->timer;
    if (timer < 0) {
        node = queue->oldest;
        next = node->newer;
        if (next == 0) {
            queue->newest = 0;
            queue->oldest = 0;
        } else {
            next->older = 0;
            queue->oldest = node->newer;
        }
        if (node->releaseCallback != 0) {
            gEffectQueueReleaseCallbacks[node->releaseCallback](node->payload);
        }
        effect_destroy(node);
        queue->count -= 1;
        return;
    }
    if (queue->flags & 1) {
        queue->timer = timer - gFrameTicks;
    }
}
typedef struct EffectQueueEntryInit {
    u8 unk_0[0x10];
    s32 payload;
    s32 older;
    s32 newer;
    u8 releaseCallback;
    u8 unk_1D[3];
} EffectQueueEntryInit;

void *effect_queue_create(s32 capacity, s16 timeout, u8 flags) {
    s32 limit;
    EffectQueue *queue;

    queue = effect_create(0x1D, 0, 0x28, 1, 0xFF, 1);
    if (queue == 0) {
        return 0;
    }
    queue->count = 0;
    limit = capacity;
    queue->capacity = limit;
    queue->timer = timeout;
    queue->timeout = timeout;
    queue->newest = 0;
    queue->oldest = 0;
    queue->flags = flags;
    return queue;
}

void *effect_queue_entry_create(s32 payload, u8 releaseCallback) {
    EffectQueueEntryInit *entry;

    entry = effect_create(0x1E, 0, sizeof(EffectQueueEntryInit), 1, 0xFF, 1);
    if (entry == 0) {
        return 0;
    }
    entry->payload = payload;
    entry->releaseCallback = releaseCallback;
    entry->older = 0;
    entry->newer = 0;
    return entry;
}
void *effect_queue_entry_create(s32, u8);

s32 effect_queue_push(EffectQueue *queue, s32 payload, u8 releaseCallback) {
    EffectQueueEntry *oldest;
    EffectQueueEntry *node;

    if (queue == 0) {
        if (releaseCallback != 0) {
            gEffectQueueReleaseCallbacks[releaseCallback](payload);
        }
        return 0;
    }
    node = effect_queue_entry_create(payload, releaseCallback);
    if (node == 0) {
        if (releaseCallback != 0) {
            gEffectQueueReleaseCallbacks[releaseCallback](payload);
        }
        return 0;
    }
    node->older = queue->newest;
    if (node->older != 0) {
        node->older->newer = node;
    } else {
        queue->oldest = node;
    }
    queue->newest = node;
    node->newer = 0;
    queue->timer = queue->timeout;
    queue->count += 1;
    if (queue->capacity < queue->count) {
        oldest = queue->oldest;
        queue->count -= 1;
        if (oldest->newer == 0) {
            queue->newest = 0;
            queue->oldest = 0;
        } else {
            oldest->newer->older = 0;
            queue->oldest = oldest->newer;
        }
        if (oldest->releaseCallback != 0) {
            gEffectQueueReleaseCallbacks[oldest->releaseCallback](oldest->payload);
        }
        effect_destroy(oldest);
    }
    return 1;
}

/*
 * This unit's complete .data section, 0x8008D5C0-0x8008D5CC plus end-of-object padding to 0x8008D5D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void heavy_footstep_mark_start_fade(void *);
void buga_ground_mark_start_fade(void *);

void (*gEffectQueueReleaseCallbacks[])(s32) = {
    NULL,
    (void (*)(s32))heavy_footstep_mark_start_fade,
    (void (*)(s32))buga_ground_mark_start_fade,
};
