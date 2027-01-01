#include "types.h"
#include "game_functions.h"
#include "../lib/ultralib/include/compiler/ido/stdarg.h"
#include "globals.h"
#include "activity_ids.h"

/*
 * Reviewed source unit: src/game/events/task_scripts.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void camera_point_views_clear(void);
void task_move_done_bits(void);
void save_update_checkpoint(void);
EventScript *task_start(s32, s32);
s32 task_check_dependencies(s32);

void task_start_level_list(s16 arg0, s32 arg1) {
    s32 context;
    s32 index;

    context = arg1;
    gLastActivity = ACTIVITY_TASK;
    task_move_done_bits();
    camera_point_views_clear();
    for (index = 0; index < gLevelTaskCount; index++) {
        if (task_check_dependencies(gLevelTasks[index]) == 0) {
            continue;
        }
        task_start(gLevelTasks[index], context);
    }
    save_update_checkpoint();
    gLastActivity = 0;
}
EventScript *task_find_script(s16);                  /* extern */

void *task_get_script_bss(s32 taskId) {
    EventScript *node;

    node = task_find_script((s16)taskId);
    if (node != NULL) {
        return (u8 *)node + node->bssOffset;
    }
    return NULL;
}
EventScript *event_script_load(s16);
void event_script_insert(EventScript *);
void event_script_run(u16 *, s32);
void bzero(void *, u16);

EventScript *task_start(s32 arg0, s32 arg1) {
    EventScript *node;

    node = task_find_script((s16)arg0);
    if ((arg1 == 0) && (gTaskDoneBits[arg0 >> 3] & (1 << (arg0 & 7)))) {
        return NULL;
    }
    if (node == NULL) {
        node = event_script_load((s16)arg0);
        event_script_insert(node);
        if (!(gTaskDoneBits[(s32)(node->key & 0xFFFF03FF) >> 3] & (1 << ((node->key & 0xFFFF03FF) & 7)))) {
            gLastActivity = ACTIVITY_TASK_EXECUTE;
            event_script_run(&node->key, 0);
            gLastActivity = 0;
        }
        if ((arg1 == 0) || (node->key & TASK_FLAG_RUN_INIT_ONCE)) {
            node->key |= TASK_FLAG_INIT;
        }
    } else if (arg1 != 0) {
        if ((node->key & TASK_FLAG_PURGE_BETWEEN_SECTIONS) && !(node->key & TASK_FLAG_KEEP_BSS)) {
            bzero((u8 *)node + node->bssOffset, node->bssSize);
        }
    }
    return node;
}
EventScript *task_find_script(s16 arg0) {
    s32 index;
    s32 mask;
    EventScript *node;

    node = gEventScripts.head;
    mask = 0xFFFF03FF;
    for (index = 0; index < (s32) gEventScripts.count; index++) {
        if (arg0 == (node->key & mask)) {
            return node;
        }
        node = node->next;
    }
    return 0;
}
void memory_free(s32);

void event_script_unlink(EventScript *script) {
    if (gEventScripts.count == 1) {
        gEventScripts.head = 0;
        gEventScripts.tail = 0;
    } else {
        if (script == gEventScripts.head) {
            gEventScripts.head = script->next;
            script->next->prev = 0;
        } else {
            script->prev->next = script->next;
        }
        if (script == gEventScripts.tail) {
            gEventScripts.tail = script->prev;
            script->prev->next = 0;
        } else {
            script->next->prev = script->prev;
        }
    }
    memory_free((s32)script);
    gEventScripts.count -= 1;
}
void event_script_insert(EventScript *script) {
    EventScript *temp_v0;
    EventScript *var_v0;
    s32 var_a3;
    s32 mask;
    s32 key;

    mask = 0xFFFF03FF;
    var_v0 = gEventScripts.tail;
    key = script->key & mask;
    if (gEventScripts.count == 0) {
        gEventScripts.head = script;
        gEventScripts.tail = script;
        script->next = 0;
        script->prev = 0;
        gEventScripts.count += 1;
        return;
    }
    var_a3 = 0;
    if ((s32) gEventScripts.count > 0) {
        do {
        var_a3 += 1;
        if ((var_v0->key & mask) < key) {
            if (var_v0 == gEventScripts.tail) {
                script->prev = var_v0;
                script->next = 0;
                var_v0->next = script;
                gEventScripts.tail = script;
                gEventScripts.count += 1;
                return;
            }
            script->prev = var_v0;
            script->next = var_v0->next;
            var_v0->next->prev = script;
            var_v0->next = script;
            gEventScripts.count += 1;
            return;
        }
        var_v0 = var_v0->prev;
        } while (var_a3 < (s32)gEventScripts.count);
    }
    temp_v0 = gEventScripts.head;
    gEventScripts.head = script;
    script->prev = 0;
    script->next = temp_v0;
    temp_v0->prev = script;
    gEventScripts.count += 1;
}
EventScript *asset_load(void *, s32, ...);
void *event_script_allocate_with_bss(void *);

EventScript *event_script_load(s16 arg0) {
    EventScript *temp_v0;
    s32 sp18;

    temp_v0 = asset_load(&sp18, 2, 0x14, arg0);
    temp_v0->key |= arg0;
    temp_v0->scene = gLevel;
    return event_script_allocate_with_bss(temp_v0);
}
void *memory_alloc(s32, s32, s32, s32);
void bcopy(void *, void *, s32);
void bzero(void *, u16);

void *event_script_allocate_with_bss(void *arg) {
    EventScript *arg0 = arg;
    EventScript *new;
    s32 align;

    align = 8 - (((s32)arg0 + arg0->size) & 7);
    arg0->bssOffset = arg0->size + align;
    arg0->size = arg0->bssOffset + arg0->bssSize;
    arg0->size = (arg0->size - (((s32)arg0 + arg0->size) & 7)) + 8;
    new = memory_alloc(arg0->size, 0xFF, 2, 0);
    if (new == NULL) {
        for (;;) {
        }
    }
    bcopy(arg0, new, arg0->size);
    bzero((u8 *)new + new->bssOffset, new->bssSize);
    memory_free((s32)arg0);
    return new;
}
void task_update_swim_override(void);

void event_scripts_update(s32 arg0) {
    EventScript *node;
    EventScript *next;
    s32 count;
    s32 i;
    s32 key;
    s32 index;
    s32 mask;
    s32 original;

    count = gEventScripts.count;
    node = gEventScripts.head;
    if (gSwimOverrideUpdatePending != 0) {
        task_update_swim_override();
        gSwimOverrideUpdatePending = 0;
    }
    i = 0;
    if (count > 0) {
        do {
            original = node->key;
            key = original & 0xFFFF03FF;
            index = key >> 3;
            mask = 1 << (key & 7);
            next = node->next;
            if ((*(index + gTaskDoneBits) & mask) && arg0 == 0) {
                event_script_unlink(node);
                gTaskStates[key] = 3;
            } else if (arg0 != 0 || (original & TASK_FLAG_PURGE) ||
                       ((original & TASK_FLAG_PURGE_BETWEEN_SECTIONS) && gLevel != node->scene)) {
                gLastActivity = ACTIVITY_TASK_EXECUTE | 1;
                event_script_run(&node->key, 3);
                gLastActivity = 0;
                event_script_unlink(node);
                if (!(*(index + gTaskDoneBits) & mask)) {
                    gTaskStates[key] = 0;
                } else {
                    gTaskStates[key] = 3;
                }
            }
            i++;
            node = next;
        } while (i != count);
    }
}
void camera_point_views_update(void);
void task_start_level_list(s16, s32);
s32 event_script_query(s32, s32, s32, ...);

void task_run_scripts(s32 mode) {
    EventScript *node;
    u16 key;
    s32 marked;
    s32 index;
    s32 flags;

    node = gEventScripts.head;
    camera_point_views_update();
    if ((gMultiplayer == 0) && (gLevel != LEVEL_W1_VOLCANO_RACE) &&
        (event_script_query(0, 0x2000, 0x93) == 0) && (mode == 2)) {
        return;
    }
    task_update_swim_override();
    index = 0;
    if ((s32)gEventScripts.count > 0) {
        do {
            key = node->key & 0x3FF;
            gCurrentEventScriptKey = key;
            flags = node->key;
            marked = flags & TASK_FLAG_PURGE;
            if (marked != 0) {
                node = node->next;
                goto loop_tail;
            }
            if (mode == 4) {
                if (gTaskDoneBits[key >> 3] & (1 << (key & 7))) {
                    gLastActivity = ACTIVITY_TASK_EXECUTE | 2;
                    event_script_run(&node->key, 4);
                    gLastActivity = 0;
                    gTaskStates[key] = 3;
                    node->key |= TASK_FLAG_PURGE;
                    node = node->next;
                    goto loop_tail;
                }
            } else if (!(gTaskDoneBits[key >> 3] & (1 << (key & 7)))) {
                if (flags & TASK_FLAG_INIT) {
                    gLastActivity = ACTIVITY_TASK_EXECUTE | 3;
                    event_script_run(&node->key, 1);
                    gLastActivity = 0;
                    marked = (flags = node->key &= 0xBFFF) & TASK_FLAG_PURGE;
                }
                if (marked != 0) {
                    node = node->next;
                    goto loop_tail;
                }
                if (!(flags & TASK_FLAG_SUSPEND_BETWEEN_SECTIONS) || (gLevel == node->scene)) {
                    if (mode == 2 || ((mode == 1) && !(flags & TASK_FLAG_RUN_INIT_ONCE))) {
                        gLastActivity = ACTIVITY_TASK_EXECUTE | 4;
                        event_script_run(&node->key, mode);
                        gLastActivity = 0;
                    }
                    if (mode == 2) {
                        gTaskStates[key] = 1;
                    }
                } else {
                    gTaskStates[key] = 2;
                }
            } else {
                gTaskStates[key] = 3;
            }
            node = node->next;
loop_tail:
            index++;
        } while (index < (s32)gEventScripts.count);
    }
    if (gTasksChanged != 0) {
        gTasksChanged = 0;
        task_start_level_list(gLevelLowHalf, 0);
    }
    gEventInterpreterFrame = 0;
}
s32 gEventScriptArguments[20];

// descriptor and first are named parameters: the reference re-reads both with va_arg
// and keeps first in the a2 home (sw t4,0x38(sp) at 0x1509BEA8, lw a1,0x38(sp) at 0x1509BF8C).
s32 event_script_query(s32 count, s32 descriptor, s32 first, ...) {
    s32 result;
    va_list args;
    s32 type;
    s32 index;
    s32 savedCount;

    va_start(args, count); // RULE-EXCEPTION: va_start, the reference walks the list from count's home (addiu t6,sp,0x37 at 0x1509BE64); va_start(args, first) scores 2480, 3811 without the va_arg re-reads
    // RULE-EXCEPTION: reuse, the reference reads descriptor through the va_list (lw a3,0(v0) at 0x1509BE6C); a separate local scores 13
    descriptor = va_arg(args, s32);
    savedCount = gEventArgumentCount;
    type = ((descriptor & 0xF000) >> 12) - 1;
    descriptor &= 0xFFF;
    // RULE-EXCEPTION: reuse, the reference stores the value read here into the a2 home (sw t4,0x38(sp) at 0x1509BEA8); a separate local scores 45
    first = va_arg(args, s32);
    gEventScriptArguments[0] = descriptor;
    gEventScriptArguments[1] = first;
    for (index = 0; index < count; index++) {
        gEventScriptArguments[index + 2] = va_arg(args, s32);
    }
    va_end(args);
    gEventArgumentCount = count + 2;
    result = gEventQueryHandlers[type](descriptor, first, gEventScriptArguments);
    gEventArgumentCount = savedCount;
    return result;
}

// descriptor and first are named parameters: the reference re-reads both with va_arg
// and keeps first in the a2 home (sw t4,0x38(sp) at 0x1509C018, lw a1,0x38(sp) at 0x1509C0FC).
// Returns the handler's result: the frame keeps its home at 0x2C, and callers level_w1_dino_arena_camera_update and
// level_w2_tunnels_camera_update reproduce the ROM only with an s32 return (void changes 0x150C7E84 and 0x150E0E70).
s32 event_script_command(s32 count, s32 descriptor, s32 first, ...) {
    s32 result;
    va_list args;
    s32 type;
    s32 index;
    s32 savedCount;

    va_start(args, count); // RULE-EXCEPTION: va_start, the reference walks the list from count's home (addiu t6,sp,0x37 at 0x1509BFD4); va_start(args, first) scores 2480
    // RULE-EXCEPTION: reuse, the reference reads descriptor through the va_list (lw a3,0(v0) at 0x1509BFDC); a separate local scores 13
    descriptor = va_arg(args, s32);
    savedCount = gEventArgumentCount;
    type = ((descriptor & 0xF000) >> 12) - 1;
    descriptor &= 0xFFF;
    // RULE-EXCEPTION: reuse, the reference stores the value read here into the a2 home (sw t4,0x38(sp) at 0x1509C018); a separate local scores 45
    first = va_arg(args, s32);
    gEventScriptArguments[0] = descriptor;
    gEventScriptArguments[1] = first;
    for (index = 0; index < count; index++) {
        gEventScriptArguments[index + 2] = va_arg(args, s32);
    }
    va_end(args);
    gEventArgumentCount = count + 2;
    result = gEventCommandHandlers[type](descriptor, first, gEventScriptArguments);
    gEventArgumentCount = savedCount;
    return result;
}

typedef struct {
    void *old;
    void *entries[4];
} GameC8950SwapLocals;

void task_move_done_bits(void) {
    s32 n;
    s32 i;
    void *entries[4];
    void *old;

    n = random_u32() & 3;
    old = gTaskDoneBits;
    if (old == NULL || (random_u32() & 4)) {
        for (i = 0; i <= n; i++) {
            entries[i] = memory_alloc(0x1B, 0xFF, 2, 0);
        }
        for (i = 0; i <= n; i++) {
            if (i != n) {
                memory_free((s32)entries[i]);
            }
        }
        gTaskDoneBits = entries[n];
        if (old != NULL) {
            bcopy(old, gTaskDoneBits, 0x1B);
            memory_free((s32)old);
        }
    }
}

s32 event_script_command(s32, s32, s32, ...);

void task_update_swim_override(void) {
    if ((gKnownActionsLastByte & 8) ||
        (gTaskDoneBits[TASK_LEAVE_POO_CABIN >> 3] & (1 << (TASK_LEAVE_POO_CABIN & 7)))) {
        event_script_command(2, 0x2000, 0x36, 0, 1);
        return;
    }
    event_script_command(2, 0x2000, 0x36, 1, 1);
}

s32 level_allows_saving(void) {
    if ((gLevel == LEVEL_W2_MOLEHOLE) || (gLevel == LEVEL_INTRO_CUTSCENE) || (gLevel == LEVEL_HITS_TEST) || (gLevel == LEVEL_W2_WARZONE) || (gLevel == LEVEL_W2_MISSILE_SILO) || (gLevel == LEVEL_W1_DOG_FISH_NURSERY) || (gLevel == LEVEL_W3_ED_TEST) || (gLevel == LEVEL_MARK_TEST) || (gLevel == LEVEL_W5_THRONE_ROOM) || (gLevel == LEVEL_WMP_HEIST) || (gLevel == LEVEL_FRONTEND) || (gLevel == LEVEL_PRESENT_CUTSCENE) || (gLevel == LEVEL_FRONTEND_CUTSCENE) || (gLevel == LEVEL_WFRONTEND_TABLE) || (gLevel == LEVEL_WFRONTEND_HELL) || (gLevel == LEVEL_WMP_TANK) || (gLevel == LEVEL_GENERIC_CUTSCENES) || (gLevel == LEVEL_WMP_ARENA) || (gLevel == LEVEL_WMP_BEACH) || (gLevel == LEVEL_WMP_MAIN_WAR) || (gLevel == LEVEL_WMP_BEACH_WAR) || (gLevel == LEVEL_WMP_VOLCANO_RACE) || (gLevel == LEVEL_WMP_TUNNELS) || (gLevel == LEVEL_W5_BLADE_BOARDROOM) || (gLevel == LEVEL_WMP_HAUNTED_HOUSE) || (gLevel == LEVEL_WMP_RAPTOR) || (gSavingDisabled != 0)) {
        return 0;
    }
    return 1;
}

void save_update_checkpoint(void) {
    if ((gSavePending != 0) && (gSavingDisabled == 0) &&
        (level_allows_saving() != 0)) {
        gCheckpointLevel = gNextLevel;
        if (gPendingCutscene == 0) {
            save_request_write(gSaveSlotPlaying);
        }
        gSavePending = 0;
    }
}
s32 task_add_gas_mask_offset(s32 value) {
    return ((gTaskDoneBits[TASK_GAS_MASK >> 3] & (1 << (TASK_GAS_MASK & 7))) << 0xA) + value + 0x1400;
}
