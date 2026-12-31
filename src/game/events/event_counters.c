#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_counters.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_transform_state_groups.md
 */

typedef struct EventCounter {
    u32 active : 1;
    u32 enabled : 1;
    u32 kind : 4;
    u32 reserved : 26;
    u32 value;
    u32 ticks;
} EventCounter;

EventCounter gEventCounters[10];

void event_counters_reset(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        gEventCounters[i].active = 0;
        gEventCounters[i].value = 0;
        gEventCounters[i].ticks = 0;
    }
}

void event_counters_update(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (gEventCounters[i].active && gEventCounters[i].enabled == 1) {
            gEventCounters[i].ticks += gFrameTicks;
            if (gEventCounters[i].ticks >= gEventCounterTickIntervals[gEventCounters[i].kind]) {
                gEventCounters[i].ticks -= gEventCounterTickIntervals[gEventCounters[i].kind];
                gEventCounters[i].value++;
                if (gEventCounterModuli[gEventCounters[i].kind] != 0) {
                    gEventCounters[i].value %= gEventCounterModuli[gEventCounters[i].kind];
                }
            }
        }
    }
}

s32 event_create_counter(s32 index, s32 *args) {
    EventCounter *record;

    record = &gEventCounters[index];
    if (record->active) {
        return 0;
    }
    record->active = 1;
    record->enabled = 0;
    record->kind = args[1];
    record->value = 0;
    return 1;
}

s32 event_command_counter(s32 index, s32 command, s32 *args) {
    switch (command) {
    case 0:
        gEventCounters[index].enabled = 1;
        return 1;
    case 1:
        gEventCounters[index].enabled = 0;
        return 1;
    case 2:
        gEventCounters[index].value = args[2];
        return 1;
    default:
        return 0;
    }
}

s32 event_query_counter(s32 index, s32 query, s32 *args) {
    if (query == 3) {
        return gEventCounters[index].value;
    }
    return 0;
}
