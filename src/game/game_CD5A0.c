#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_CD5A0.c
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

EventCounter D_800D3010[10];

void event_counters_reset(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        D_800D3010[i].active = 0;
        D_800D3010[i].value = 0;
        D_800D3010[i].ticks = 0;
    }
}

void event_counters_update(void) {
    s32 i;

    for (i = 0; i < 10; i++) {
        if (D_800D3010[i].active && D_800D3010[i].enabled == 1) {
            D_800D3010[i].ticks += gFrameTicks;
            if (D_800D3010[i].ticks >= gEventCounterTickIntervals[D_800D3010[i].kind]) {
                D_800D3010[i].ticks -= gEventCounterTickIntervals[D_800D3010[i].kind];
                D_800D3010[i].value++;
                if (gEventCounterModuli[D_800D3010[i].kind] != 0) {
                    D_800D3010[i].value %= gEventCounterModuli[D_800D3010[i].kind];
                }
            }
        }
    }
}

s32 event_create_counter(s32 index, s32 *args) {
    EventCounter *record;

    record = &D_800D3010[index];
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
        D_800D3010[index].enabled = 1;
        return 1;
    case 1:
        D_800D3010[index].enabled = 0;
        return 1;
    case 2:
        D_800D3010[index].value = args[2];
        return 1;
    default:
        return 0;
    }
}

s32 event_query_counter(s32 index, s32 query, s32 *args) {
    if (query == 3) {
        return D_800D3010[index].value;
    }
    return 0;
}
