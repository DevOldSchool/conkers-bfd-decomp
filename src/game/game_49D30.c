#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include <PR/gbi.h>
#include <PR/sptask.h>
#include <PR/os_message.h>
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_49D30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

void func_1516D328(void *);

typedef struct Game1C880Task {
    struct Game1C880Task *next;
    u8 pad4[8];
    u32 flags;
    void *framebuffer;
    u8 pad14[4];
    OSTask task;
    OSMesgQueue *queue;
    OSMesg message;
} Game1C880Task;
void osWritebackDCacheAll(void);
void display_list_write_header(void);
s32 osSendMesg(OSMesgQueue *, OSMesg, s32);
extern Game1C880Task *gGraphicsTask, D_800BEAD8[];

void microcode_load(void);

void display_list_submit(s32 arg0, s32 arg1) {
    s32 capacity;
    s32 used;
    s32 limit;
    Gfx *base;

    capacity = gDisplayLists[1] - gDisplayLists[0];
    gGraphicsTask = D_800BEAD8 + gFrameBufferIndex;
    gGraphicsTask->next = NULL;
    base = *(gDisplayLists + gFrameBufferIndex);
    used = gDisplayListHead - base;
    if (used < 0 || capacity < used) {
        display_list_write_header();
        gDisplayListHead = *(D_800BE9D8 + gFrameBufferIndex);
        { Gfx *packet = gDisplayListHead++; packet->words.w0 = 0xE9000000; packet->words.w1 = 0; }
        { Gfx *packet = gDisplayListHead++; packet->words.w0 = 0xDF000000; packet->words.w1 = 0; }
        base = *(gDisplayLists + gFrameBufferIndex);
        used = gDisplayListHead - base;
    }
    limit = capacity - 0x190;
    if (used < 0 || limit < used) {
        gDisplayListHead = (Gfx *)((s32)base + (limit << 3));
        { Gfx *packet = gDisplayListHead++; packet->words.w0 = 0xE9000000; packet->words.w1 = 0; }
        { Gfx *packet = gDisplayListHead++; packet->words.w0 = 0xDF000000; packet->words.w1 = 0; }
        base = *(gDisplayLists + gFrameBufferIndex);
    }
    gGraphicsTask->task.t.data_ptr = (u64 *)base;
    gGraphicsTask->task.t.data_size = (gDisplayListHead - *(gDisplayLists + gFrameBufferIndex)) * 8;
    microcode_load();
    gGraphicsTask->task.t.type = 1;
    gGraphicsTask->task.t.flags = 4;
    gGraphicsTask->task.t.ucode_boot = (u64 *)D_100290D0;
    gGraphicsTask->task.t.ucode_boot_size = D_100291A0 - D_100290D0;
    if (D_800BEBA0 != 0) {
        gGraphicsTask->task.t.ucode = (u64 *)D_800C1060;
        gGraphicsTask->task.t.ucode_data = (u64 *)D_800BEB9C;
    } else {
        gGraphicsTask->task.t.ucode = (u64 *)D_800BEBB0;
        gGraphicsTask->task.t.ucode_data = (u64 *)D_800BEAD0;
    }
    gGraphicsTask->task.t.ucode_data_size = 0x800;
    gGraphicsTask->task.t.dram_stack = (u64 *)D_800CBE10;
    gGraphicsTask->task.t.dram_stack_size = 0x400;
    gGraphicsTask->task.t.output_buff = (u64 *)D_80038090;
    gGraphicsTask->task.t.output_buff_size = (u64 *)D_80038094;
    gGraphicsTask->task.t.yield_data_ptr = (u64 *)D_8003A5E8;
    gGraphicsTask->task.t.yield_data_size = 0xC00;
    gGraphicsTask->flags = 0x23;
    if (arg1 != 0) gGraphicsTask->flags |= 0x40;
    if (D_800BE617 != 0) {
        gGraphicsTask->flags |= (gViewLastIndex + 1) << 16;
        D_800BE617 = 0;
    }
    gGraphicsTask->queue = &gGameQueue;
    gGraphicsTask->message = *(D_800BEA68 + gFrameBufferIndex);
    gGraphicsTask->framebuffer = *(gFrameBuffers + gFrameBufferIndex);
    osWritebackDCacheAll();
    osSendMesg(&gGraphicsTaskQueue, gGraphicsTask, 1);
    if (arg1 != 0) gFrameBufferIndex ^= 1;
    gPendingFrames++;
}
typedef struct Game1CC3CEntry {
    s32 start0;
    s32 end0;
    s32 start1;
    s32 end1;
} Game1CC3CEntry;

void rom_read(s32, s32, s32, s32);
extern Game1CC3CEntry D_80084078[];

void microcode_load(void) {
    s32 index = gSceneHeader->microcode;
    s32 adjustment;
    s32 total;

    if (index >= 2) {
        index -= 2;
        adjustment = 0;
    } else {
        adjustment = 4;
    }
    if (D_800BEB98 == 1) {
        index += 2;
    }
    if (index == D_80084070 && adjustment == D_80084074) {
        return;
    }
    rom_read(D_80084078[index].start0 + (s32)D_2D4B0, (s32)D_800C1060, D_80084078[index].end0 - D_80084078[index].start0, 1);
    D_800BEB9C = (D_80084078[index].end0 - D_80084078[index].start0) + D_800C1060;
    rom_read(D_80084078[index].start1 + (s32)D_2D4B0, (s32)D_800BEB9C, D_80084078[index].end1 - D_80084078[index].start1, 1);
    D_80084070 = index;
    total = index + adjustment;
    D_80084074 = adjustment;
    rom_read(D_80084078[total].start0 + (s32)D_2D4B0, (s32)D_800BEBB0, D_80084078[total].end0 - D_80084078[total].start0, 1);
    D_800BEAD0 = (D_80084078[total].end0 - D_80084078[total].start0) + D_800BEBB0;
    rom_read(D_80084078[total].start1 + (s32)D_2D4B0, (s32)D_800BEAD0, D_80084078[total].end1 - D_80084078[total].start1, 1);
}
void func_1501CDC0(s32 arg0) {
    s32 i;
    s32 j;
    u8 **rows;

    rows = D_800C3960[arg0];
    for (i = 0; i < gCutsceneTrackCount[arg0]; i++) {
        for (j = 0; j < 16; j++) {
            rows[i][j] = 0xFF;
        }
    }
}

typedef struct {
    u8 pad0[0xA];
    s16 unkA;
    u8 padC[6];
    s16 unk12;
    u8 unk_14[0xC];
    s8 unk_20;
} Func1501CE54Entry;

typedef struct {
    u8 pad0[6];
    s16 unk6;
} Func1501CE54Pair;

void func_1501CE54(s32 arg0) {
    u16 *codes;
    s32 i;
    s32 found;
    s16 value;

    gCutsceneLength[arg0] = 0;
    if (gCutsceneTrackCount[arg0] == 0) {
        return;
    }
    codes = gCutsceneEventCounts[arg0];
    if (codes[0] >= 4) {
        if (((Func1501CE54Entry *(*)[30])gCutsceneEvents)[arg0][0]->unk12 != -0x270F) {
            gCutsceneLength[arg0] = ((Func1501CE54Entry *(*)[30])gCutsceneEvents)[arg0][0]->unk12;
            return;
        }
    }
    found = 0;
    for (i = 0; i < gCutsceneTrackCount[arg0]; i++) {
        if (((u16 *)gCutscenePathPointCounts[arg0])[i] != 0 && codes[i] != 0) {
            s16 score = ((Func1501CE54Entry *(*)[30])gCutsceneEvents)[arg0][i]->unkA;
            if (gCutsceneLength[arg0] < score) {
                gCutsceneLength[arg0] = score;
                found = 1;
            }
        }
    }
    if (found != 0) {
        return;
    }
    for (i = 0; i < gCutsceneTrackCount[arg0]; i++) {
        if (((u16 *)gCutscenePathPointCounts[arg0])[i] != 0 && ((u16 **)&D_800C35D0)[arg0][i] != 0) {
            value = ((Func1501CE54Pair *(*)[30])D_800C3778)[arg0][i][((u16 **)&D_800C35D0)[arg0][i] - 1].unk6;
            if (gCutsceneLength[arg0] < value) {
                gCutsceneLength[arg0] = value;
            }
        }
    }
}

s32 func_1501CFF8(s32 arg0) {
    s32 i;
    s32 sum;
    u16 *entry;

    sum = 0;
    i = 0;
    if (gCutsceneTrackCount[arg0] > 0) {
        entry = gCutsceneEventCounts[arg0];
        do {
            sum += *entry;
            i++;
            entry++;
        } while (i < gCutsceneTrackCount[arg0]);
    }
    return sum;
}
void func_150233BC(void);

void cutscene_reset_slot(s32 arg0) {
    f32 zero = 0.0f;
    f32 initial_value = 999.0f;

    gCutscenePreviousTime[arg0] = -0x64;
    gCutsceneTime[arg0] = 0;
    D_800C35C0[arg0] = 0;
    D_800C3C8E = 0;
    gCutsceneTrackCount[arg0] = 0;
    gCutsceneState[arg0] = 0;
    D_800C3D50 = 0;
    D_800C35F8 = 0xFF;
    D_800C3648 = zero;
    D_800C364C = zero;
    D_800C3650 = zero;
    D_800C3654[arg0] = 0;
    D_800C3656[arg0] = 0;
    D_800C3658[arg0] = 1;
    D_800C365A[arg0] = 0;
    D_800C365C[arg0] = 0;
    D_800C365E[arg0] = 0;
    D_800C3660[arg0] = 0;
    gCutsceneActorsOnly = 0;
    D_800C3662 = 0;
    D_800C3C8C = 0;
    D_800C3C8D = 0;
    D_800C35C2 = 0;
    D_800C3A58 = 0;
    D_800C35A4 = zero;
    D_800C3C8A = -1;
    D_800C3C8B = 0;
    D_800C3674 = initial_value;
    D_800C3678 = initial_value;
    D_800C367C = 0;
    D_800C3680 = 0;
    D_800C3672 = 0;
    D_800C3C9D = 0x64;
    D_800C3C9E = -1;
    func_150233BC();
    D_8008FD84 = 0;
    D_800C3670 = 0;
}
s32 asset_load_relocated(u32 *, s32, s32 *, s32, ...);

s32 cutscene_load_resource(s32 arg0, s32 arg1, s32 arg2) {
    s32 sp34;
    u32 sp30;
    s32 temp_v0;

    temp_v0 = asset_load_relocated(&sp30, 0, &sp34, 3, 6, arg0, arg1);
    if (temp_v0 != 0) {
        gCutsceneResources[arg2] = temp_v0;
    } else {
        gCutsceneResources[arg2] = 0;
    }
    return temp_v0;
}
u64 __ll_lshift(u64, u64); /* __ll_lshift */

void cutscene_mark_watched(s32 level, s32 arg1) {
    if (D_800C3670 == 0) {
        gCutscenesWatched[level] |= __ll_lshift(1, arg1);
    }
}

s32 cutscene_is_watched(s32 level, s32 arg1) {
    if (D_800C3670 != 0) {
        return 1;
    }
    if (gCutscenesWatched[level] & __ll_lshift(1, arg1)) {
        return 1;
    }
    return 0;
}
typedef struct Game49D30LoadEntry {
    s32 value;
    u32 packed;
} Game49D30LoadEntry;

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *arg0, s32 arg1);
void level_request_change(s32, s32, s32, s32, s32);
void func_1501DAAC(s32);
void cutscene_end(s32, s32);
void cutscene_update_paths(s32);
void func_15020388(s32, s32);
void cutscene_apply_tracks(s32);
void func_15022234(s32);
void func_15022248(s32);
void func_15022528(s32);
void func_15022754(s32);
void func_15022848(s32);
void func_15022BA4(s32);
void func_150238D0(void);
void cutscene_run_events(s32, s32);
typedef struct Game49D30Curve {
    f32 unk_0;
    f32 *unk_4;
    f32 unk_8[4][3];
    f32 *unk_38;
    u8 unk_3C[4];
} Game49D30Curve;

void cutscene_start(s32 level, s32 arg1, s32 owner, s32 arg3, s32 arg4) {
    s32 prev;
    Game49D30LoadEntry *keys;
    u16 *counts;
    s32 i;
    s32 k;
    s32 size;

    prev = gCutsceneState[owner];
    if (prev == 1 || gPendingCutscene != 0) {
        return;
    }
    D_800C3C90 = arg3;
    D_800C3C94 = arg4;
    if (level != gLevel) {
        gPendingCutscene = arg1 + 1;
        level_request_change(1, level, 0, 0, 0);
        if (gCutsceneState[owner] != 0) {
            D_800C35C5 = 0;
        } else {
            D_800C35C5 = 1;
        }
        return;
    }
    gCutsceneIndex[owner] = arg1;
    if (prev != 2) {
        D_800C35A8 = gLevel;
        D_800C3C98 = arg1;
    }
    cutscene_reset_slot(owner);
    if (cutscene_load_resource(level, arg1, owner) == 0) {
        return;
    }
    keys = (Game49D30LoadEntry *)gCutsceneResources[owner];
    counts = (u16 *)keys[0].value;
    gCutscenePathPointCounts[owner] = memory_alloc(counts[0] * 2, 1, 0, 0);
    k = 1;
    for (i = 0; i < counts[0]; i++, k++) {
        ((u16 *)gCutscenePathPointCounts[owner])[i] = keys[k].packed >> 3;
    }
    size = counts[1];
    if (size < counts[0]) {
        size = counts[0];
    }
    ((u16 **)&D_800C35D0)[owner] = memory_alloc(size * 2, 1, 0, 0);
    bzero(((u16 **)&D_800C35D0)[owner], size * 2);
    size = counts[2];
    if (size < counts[0]) {
        size = counts[0];
    }
    gCutsceneEventCounts[owner] = memory_alloc(size * 2, 1, 0, 0);
    bzero(gCutsceneEventCounts[owner], size * 2);
    D_800C35E0[owner] = memory_alloc(counts[3] * 4, 1, 0, 0);
    gCutsceneCurves[owner] = memory_alloc(counts[0] * sizeof(Game49D30Curve), 1, 0, 0);
    for (i = 0; i < counts[0]; i++) {
        if (((u16 *)gCutscenePathPointCounts[owner])[i] != 0) {
            ((Game49D30Curve *)gCutsceneCurves[owner])[i].unk_4 = memory_alloc(((u16 *)gCutscenePathPointCounts[owner])[i] * 4, 1, 0, 0);
            ((Game49D30Curve *)gCutsceneCurves[owner])[i].unk_38 = memory_alloc(0x194, 1, 0, 0);
        }
    }
    gCutsceneTrackStates[owner] = memory_alloc(counts[0] * sizeof(GameTrackState), 1, 0, 0);
    for (i = 0; i < counts[0]; i++) {
        D_800C3960[owner][i] = memory_alloc(0x10, 1, 0, 0);
    }
    for (i = 0; i < counts[0]; i++) {
        gCutsceneEventCounts[owner][i] = 0;
        ((u16 **)&D_800C35D0)[owner][i] = 0;
        ((u16 *)gCutscenePathPointCounts[owner])[i] = 0;
    }
    gCutsceneTrackCount[owner] = counts[0];
    k = 1;
    for (i = 0; i < counts[0]; i++) {
        ((u16 *)gCutscenePathPointCounts[owner])[i] = keys[k].packed >> 3;
        gCutscenePaths[owner][i] = (GameSpatialPoint *)keys[k].value;
        k++;
    }
    gCutsceneTrackChannels[owner] = (GameTrackChannel *)keys[k].value;
    k += counts[0];
    for (i = 0; i < counts[1]; i++) {
        ((u16 **)&D_800C35D0)[owner][i] = keys[k].packed >> 3;
        ((s32 (*)[30])D_800C3778)[owner][i] = keys[k].value;
        k++;
    }
    for (i = 0; i < counts[2]; i++) {
        gCutsceneEventCounts[owner][i] = keys[k].packed >> 3;
        ((s32 (*)[30])gCutsceneEvents)[owner][i] = keys[k].value;
        k++;
    }
    for (i = 0; i < counts[3]; i++) {
        D_800C35E0[owner][i] = (u8 *)keys[k].value;
        k++;
    }
    if (arg3 != 0) {
        D_80084100[arg3 - 1](level, arg1, owner, (void *)arg4);
    }
    D_800C3C9A = func_1501CFF8(owner);
    D_800C3D50 = (s32)memory_alloc(D_800C3C9A * 12, 1, 0, 0);
    gCutsceneTime[owner] = 0;
    func_1501CDC0(owner);
    func_1501CE54(owner);
    func_15022BA4(owner);
    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        func_15020388(i, owner);
    }
    func_150238D0();
    gCutsceneState[owner] = 1;
    gCutsceneActorsOnly = 1;
    func_15022234(owner);
    func_15022248(owner);
    if (gCutsceneTrackCount[owner] == 0) {
        cutscene_end(0, owner);
    }
    cutscene_run_events(1, owner);
    cutscene_update_paths(owner);
    func_15022848(owner);
    func_15022754(owner);
    func_15022528(owner);
    cutscene_apply_tracks(owner);
    gCameraSnapFrames[0] = 4;
    func_1501DAAC(owner);
}
typedef struct Game49D30ColorEvent {
    u8 pad0[5];
    s8 color;
    s16 mode;
} Game49D30ColorEvent;

s32 cutscene_find_event(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);

void func_1501DAAC(s32 arg0) {
    s32 i;
    s32 best;
    Game49D30ColorEvent *event;
    s32 result;
    u32 obj;

    D_800C3C99 = 0;
    D_800C35A9 = 0;
    gCutsceneUnskippable = 0;
    D_800C35AA = 0;
    D_800C3C8E = 0;
    best = -1;
    for (i = 0; i < gCutsceneTrackCount[arg0]; i++) {
        obj = ((s32 *)(gCutsceneEvents + arg0 * 0x78))[i];
        if (obj != 0) {
            event = NULL;
            cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0x1E, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C3C99 = 1;
            }
            event = NULL;
            cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0xE, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                gCutsceneUnskippable = 1;
            }
            event = NULL;
            cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0x68, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C35AA = 1;
            }
            event = NULL;
            cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0x44, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C35A9 = 1;
            }
            event = NULL;
            result = cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0x77, 0, 0, 0, 0, arg0);
            if (event != NULL) {
                D_800C3C8E = result;
            }
            event = NULL;
            result = cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 1, 1, 0, 0, 0, arg0);
            if ((event != NULL) && ((best == -1) || (result < best))) {
                best = result;
                if (event->mode == 1) {
                    fade_start(D_80084110[event->color * 3 + 0], D_80084110[event->color * 3 + 1], D_80084110[event->color * 3 + 2], 0, 1, 0);
                } else {
                    fade_start(D_80084110[event->color * 3 + 0], D_80084110[event->color * 3 + 1], D_80084110[event->color * 3 + 2], 0, 0, 0);
                }
            }
        }
    }
    gCutsceneTime[arg0] = D_800C3C8E;
}
void cutscene_run_events(s32, s32);
void cutscene_update_paths(s32);
void cutscene_apply_tracks(s32);
void cutscene_end(s32, s32);
s32 cutscene_controls_actor(Actor *);
void cutscene_move_actor(void *, s32, s32);

void func_1501DE18(s32 owner) {
    s32 i;

    gCutsceneTime[owner] = gCutsceneLength[owner] + gFrameTicksUnscaled;
    cutscene_run_events(1, 0);
    cutscene_update_paths(0);
    cutscene_run_events(0, 0);
    cutscene_apply_tracks(0);
    for (i = 0; i < 25; i++) {
        if (gActors[i].interaction_state == 0) {
            continue;
        }
        gDebugActorIndex = i;
        if (cutscene_controls_actor(&gActors[i]) != 0) {
            cutscene_move_actor(&gActors[i], owner, -1);
        }
    }
    cutscene_end(1, owner);
}
void func_1501DE18(s32);
s32 voice_is_playing(void);
void func_151F2BA8(void);
void *actor_find_child(void *, s32);
void actor_remove(u8 *, s32);
void music_stop_for_skip(void);

void cutscene_skip(s32 owner) {
    u8 *temp_v0;
    Actor *var_v0;
    Actor *end_v1;
    u8 temp_s0;
    u8 temp_s0_2;

    if (voice_is_playing() != 0) {
        func_151F2BA8();
    }
    temp_v0 = actor_find_child(gActors, 0);
    if (temp_v0 != 0) {
        actor_remove(temp_v0, 0);
    }
    temp_s0 = D_800C3C99;
    func_1501DE18(owner);
    if ((temp_s0 != 0) && (gPendingCutscene == 0)) {
        do {
            temp_s0_2 = D_800C3C99;
            func_1501DE18(owner);
        } while ((temp_s0_2 != 0) && (gPendingCutscene == 0));
    }
    if ((D_800C35A9 == 0) && (D_800C3C8A != 1) && (D_800C3C8D == 0)) {
        fade_start(0, 0, 0, 0x1E, 0, 0);
    }
    end_v1 = (var_v0 = gActors, (Actor *)&D_800D121C);
    do {
        if (var_v0->interaction_state != 0) {
            var_v0->unk_A4 = 0;
        }
        var_v0++;
    } while (var_v0 != end_v1);
    D_800C3663 = 0;
    music_stop_for_skip();
    gCameraSnapFrames[0] = 4;
    D_800C3672 = 1;
}
s32 cutscene_is_watched(s32, s32);

s32 cutscene_can_skip(s32 arg0) {
    if (gLevel == LEVEL_FRONTEND) {
        if (D_8008FD84 != 0) {
            D_8008FD84 = 0;
            return 1;
        }
        if (gCutsceneIndex[0] != 5) {
            return 0;
        }
    }
    if (gLevel == LEVEL_WFRONTEND_TABLE) {
        if ((gControllerPressed[0] & 0x1000) && (osResetType == 1) && (gCutsceneTime[0] >= 0x12D)) {
            return 1;
        }
        return 0;
    }
    if ((gControllerPressed[0] & 0x20) && (gCutsceneUnskippable == 0)) {
        if (D_800D2E40 != 0) {
            return 1;
        }
        if ((cutscene_is_watched(gLevel, gCutsceneIndex[arg0]) != 0) &&
            ((D_800C3C99 != 0) || ((s32)(*(u32 *)((u32)gCutsceneTime + ((u32)arg0 << 2)) + 0x1EU) < *(s32 *)((u32)gCutsceneLength + ((u32)arg0 << 2))))) {
            return 1;
        }
    }
    return 0;
}
void music_stop_for_skip(void);
void cutscene_skip(s32);
s32 cutscene_can_skip(s32);
void func_151F2D6C(s32, s32);

s32 func_151F2CDC(void);

void cutscene_update_skip(s32 owner) {
    if (gCutsceneSkipState == 0) {
        if (gCutsceneState[owner] != 1) {
            return;
        }
        if (cutscene_can_skip(owner) == 0) {
            return;
        }
        D_8008FD84 = 0;
        if (gCutsceneLength[owner] - gCutsceneTime[owner] < 0x5B) {
            return;
        }
        gCutsceneSkipState = 1;
        gCutsceneSkipTicks = 0x1E;
        fade_start(0, 0, 0, 0x1E, 1, 0);
        music_stop_for_skip();
        if ((func_151F2CDC() == 1) || (func_151F2CDC() == 2)) {
            func_151F2D6C(0, 0x2B02);
        }
    } else if (gCutsceneSkipState == 1) {
        if (gFrameTicksUnscaled < gCutsceneSkipTicks) {
            gCutsceneSkipTicks -= gFrameTicksUnscaled;
            return;
        }
        gCutsceneSkipTicks = 0;
        gCutsceneSkipState = 2;
        cutscene_skip(owner);
        gCutsceneSkipState = 0;
    }
}
void cutscene_update(s32);

void cutscene_check_end(s32 owner) {
    if ((gCutsceneState[owner] == 1) && (gCutsceneTime[owner] >= gCutsceneLength[owner])) {
        if (D_800C3C8C == 0) {
            cutscene_end(0, owner);
            if (gCutsceneState[owner] == 1) {
                cutscene_update(0);
                cutscene_run_events(1, 0);
                cutscene_update_paths(0);
                cutscene_run_events(0, 0);
                cutscene_apply_tracks(0);
                cutscene_check_end(0);
            }
        } else {
            D_800C3C8C = 2;
        }
    }
}
void cutscene_update_lip_sync(void);
void cutscene_update_skip(s32);
s32 func_151F2CDC(void);

void cutscene_update(s32 owner) {
    if (D_800C3A58 != 0) {
        D_800C3A58 -= 1;
    }
    gCutscenePreviousTime[owner] = gCutsceneTime[owner];
    if (gCutsceneState[owner] == 1) {
        cutscene_update_skip(owner);
        if ((owner != 0) || (gPaused == 0)) {
            gCutsceneTime[owner] += gFrameTicksUnscaled;
        }
        if ((D_800C35C0[owner] == 0) &&
            (D_800C3C8E == gCutscenePreviousTime[owner]) &&
            (D_800C3C8E != gCutsceneTime[owner])) {
            gCutscenePreviousTime[owner] = -1;
        }
        if (func_151F2CDC() == 1) {
            cutscene_update_lip_sync();
        }
        if (gCutsceneTime[owner] >= gCutsceneLength[owner]) {
            gCutsceneTime[owner] = gCutsceneLength[owner];
        }
    }
}
void memory_free(s32);

void cutscene_free(s32 arg0) {
    s32 index;
    u16 *count;

    if (gCutsceneResources[arg0] != 0) {
        count = *(u16 **)gCutsceneResources[arg0];
        index = 0;
        if ((s32)*count > 0) {
            do {
                if (((u16 *)gCutscenePathPointCounts[arg0])[index] != 0) {
                    memory_free(*(s32 *)((u8 *)gCutsceneCurves[arg0] + (index << 6) + 4));
                    memory_free(*(s32 *)((u8 *)gCutsceneCurves[arg0] + (index << 6) + 0x38));
                }
                index++;
            } while (index < (s32)*count);
            index = 0;
        }
        memory_free((s32)gCutsceneCurves[arg0]);
        gCutsceneCurves[arg0] = 0;
        memory_free((s32)gCutsceneTrackStates[arg0]);
        gCutsceneTrackStates[arg0] = 0;
        if ((s32)*count > 0) {
            u8 **cursor;

            cursor = D_800C3960[arg0];
            do {
                memory_free((s32)*cursor);
                *cursor = 0;
                index++;
                cursor++;
            } while (index < (s32)*count);
        }
        memory_free((s32)gCutscenePathPointCounts[arg0]);
        memory_free(*(s32 *)((u8 *)&D_800C35D0 + arg0 * 4));
        memory_free((s32)gCutsceneEventCounts[arg0]);
        memory_free((s32)D_800C35E0[arg0]);
        gCutscenePathPointCounts[arg0] = 0;
        *(s32 *)((u8 *)&D_800C35D0 + arg0 * 4) = 0;
        gCutsceneEventCounts[arg0] = 0;
        D_800C35E0[arg0] = 0;
        memory_free(D_800C3D50);
        D_800C3D50 = 0;
        memory_free(gCutsceneResources[arg0]);
        gCutsceneResources[arg0] = 0;
    }
}
void *actor_find_by_id(u8);

void func_1501E73C(s32 arg0) {
    s32 i;
    Actor *obj;

    for (i = 0; i < gCutsceneTrackCount[arg0]; i++) {
        if (gCutsceneTrackChannels[arg0][i].kind == 2) {
            obj = actor_find_by_id(gCutsceneTrackChannels[arg0][i].index);
            if (obj == NULL) {
                continue;
            }
            if (obj->blinkCode[0] >= 0xA) {
                obj->blinkCode[0] = 0;
                obj->blinkControl[0] = 0;
            }
            if (obj->blinkCode[1] >= 0xA) {
                obj->blinkCode[1] = 0;
                obj->blinkControl[1] = 0;
            }
            actor_restore_default_expression(obj);
        }
    }
}

void cutscene_start(s32, s32, s32, s32, s32);
void func_1501EA18(s32);
void func_150233E4(void);
void view_set_field_of_view_twice(s32, f32, f32, f32);
void effect_send_event_to_all(s32, u8);

void func_150235DC(s32);
void cutscene_end(s32 arg0, s32 owner) {
    Camera *view;

    view = gCameras;
    if (gCutsceneState[owner] != 0) {
        {
            // RULE-EXCEPTION: one-byte buffer, the reference stores the event byte at word-aligned 0x40($sp) (0x1501E870 addiu $a0,$sp,0x40); a scalar u8 sits at 0x43 and scores 8
            u8 event[1];
            s32 code;

            event[0] = gCutsceneIndex[owner];
            code = arg0 != 0 ? 0xF : 0x10;
            effect_send_event_to_all((s32)event, code);
        }
        gCutscenePreviousTime[owner] = -0x64;
        gCutsceneTime[owner] = D_800C3C8E;
        cutscene_mark_watched(gLevel, gCutsceneIndex[owner]);
        gCutsceneState[owner] = 0;
        gCutsceneActorsOnly = 0;
        func_1501E73C(owner);
        func_150233E4();
        D_800C3662 = 0;
        D_800C3683 = 0;
        func_150235DC(owner);
        func_1501EA18(owner);
        cutscene_free(owner);
        D_800C3648 = 0.0f;
        D_800C364C = 0.0f;
        D_800C3650 = 0.0f;
        view_set_field_of_view_twice(0, view->fovOffsetX, view->fovOffsetY, 1.0f);
        if (D_800C35C2 != 0) {
            // RULE-EXCEPTION: uninitialised read on the non-0x25 path, the reference stores 0x38($sp) only at 0x1501E984 yet loads it at 0x1501E9B0; initialising it scores 645
            s32 previousMode;
            s32 mode;

            gCutsceneState[owner] = 2;
            mode = D_800C35C3;
            if (D_800C35C3 == LEVEL_GENERIC_CUTSCENES) {
                previousMode = gLevel;
                gLevel = LEVEL_GENERIC_CUTSCENES;
                // RULE-EXCEPTION: same-value store, the reference copies 0x25 into $a0 at 0x1501E980 (move a0,t0); without it scores 200
                mode = 0x25;
            }
            gCutsceneIsGeneric = 0;
            cutscene_start(mode, D_800C35C2 - 1, owner, D_800C3C90, D_800C3C94);
            if (D_800C35C3 == LEVEL_GENERIC_CUTSCENES) {
                gLevel = previousMode;
            }
            return;
        }
        if (D_800C3C8B != 0) {
            fade_start(0, 0, 0, 0x1E, 0, 0);
        }
        D_8008FD84 = 0;
        D_800C3670 = 0;
        gCutsceneIsGeneric = 0;
    }
}
typedef struct {
    s16 field_0;
    s16 field_2;
    s16 field_4;
} Game49D30Position;

extern Game49D30Position D_800C358C;

CameraPacket D_800C3600;
void camera_push_command(void *, s32, void *);
void func_150228E4(s32);
void func_150227BC(s32);

void func_1501EA18(s32 arg0) {
    Camera *owner = gCameras;
    Actor *actor;

    D_800C3600.unk_0 = 1;
    D_800C3600.unk_4 = arg0;
    D_800C3600.position.x = owner->position.x;
    D_800C3600.position.y = owner->position.y;
    D_800C3600.position.z = owner->position.z;
    D_800C3600.unk_20 = 0.0f;
    D_800C3600.unk_24 = owner->pitch;
    D_800C3600.unk_28 = owner->yaw;
    if (gCutsceneIsGeneric == 0) {
        camera_push_command(owner, 7, &D_800C3600);
        if (D_800C3674 != 999.0f) {
            D_800C3600.returnYaw = D_800C3674;
            camera_push_command(owner, 8, &D_800C3600);
        }
        if (D_800C3678 != 999.0f) {
            D_800C3600.returnYaw = D_800C3678;
            D_800C3600.blendDuration = D_800C367C;
            camera_push_command(owner, 0xA, &D_800C3600);
        }
    }
    if (D_800C35C2 == 0 && gCutsceneIsGeneric == 0) {
        if (D_800C3680 == 0) {
            camera_push_command(owner, 6, (void *)arg0);
        } else {
            D_800C3680 = 0;
        }
    }
    if (D_800C365A[arg0] == 0) {
        func_150228E4(arg0);
    }
    func_150227BC(arg0);
    // RULE-EXCEPTION: layout, the assignment and `do` must share a line (30 when split; same shape as game_58F80.c).
    actor = gActors; do {
        if (actor->interaction_state != 0 && cutscene_controls_actor(actor) != 0) {
            actor->unk_A4 = 0;
            actor->pitch = 0.0f;
            actor->roll = 0.0f;
        }
        actor++;
    } while (actor != &D_800D121C);
    if (D_800C35C2 == 0) {
        D_800C3A58 = 2;
        D_800C3663 = 0;
        D_800C3594 = D_800C35A0;
        D_800C358C.field_0 = D_800C3598[0];
        D_800C358C.field_2 = D_800C3598[1];
        D_800C358C.field_4 = D_800C3598[2];
    }
}

typedef struct Game49D30Key {
    f32 value;
    u8 unk4;
    u8 channel;
    s16 time;
} Game49D30Key;

#define ARRAY_COUNT(array) (s32)(sizeof(array) / sizeof((array)[0]))
#define TRACK(set, track) (gCutsceneTrackStates[set][track])
#define KEYS(set, track) (((Game49D30Key *(*)[30])D_800C3778)[set][track])
#define KEY_COUNT(set, track) (((u16 **)&D_800C35D0)[set][track])
#define ORIGIN(set, track) (gCutscenePaths[set][track])
#define CHANNEL_KIND(set, track) (gCutsceneTrackChannels[set][track].kind)

void func_1501FC8C(s32, f32, f32 *, f32 *, f32 *, s32);
void func_1501FE68(s32, f32, f32 *, s32);
f32 math_catmull_rom(f32 *, s32, f32);

void cutscene_update_paths(s32 arg0) {
    s32 start[15];
    s32 end[15];
    s32 index[15];
    s32 mode[15];
    f32 first[15];
    f32 last[15];
    s32 count[15];
    f32 values[15];
    s32 j;
    s32 k;
    s32 i;
    f32 t;
    s32 flags;
    s32 need;
    s32 skip;
    f32 points[4];
    s32 slot;
    s32 lo;
    Game49D30Key *key;
    s32 ch;
    s32 seen;
    s32 hi;
    s32 m;

    if (gCutsceneState[arg0] != 1) {
        return;
    }
    gCutsceneActorsOnly = 0;
    for (i = 0; i < gCutsceneTrackCount[arg0]; i++) {
        if (((u16 *)gCutscenePathPointCounts[arg0])[i] != 0) {
            TRACK(arg0, i).x = ORIGIN(arg0, i)->x;
            TRACK(arg0, i).y = ORIGIN(arg0, i)->y;
            TRACK(arg0, i).z = ORIGIN(arg0, i)->z;
        } else {
            TRACK(arg0, i).x = 0.0f;
            TRACK(arg0, i).y = 0.0f;
            TRACK(arg0, i).z = 0.0f;
        }
        if (CHANNEL_KIND(arg0, i) == 4) {
            TRACK(arg0, i).unk_C = 64.0f;
            TRACK(arg0, i).yaw = 0.0f;
            TRACK(arg0, i).unk_14 = 20.0f;
            TRACK(arg0, i).unk_18 = 255.0f;
            TRACK(arg0, i).unk_1C = 62.5f;
            TRACK(arg0, i).unk_20 = 50.0f;
            TRACK(arg0, i).unk_24 = 0.0f;
            TRACK(arg0, i).unk_28 = 0.0f;
            TRACK(arg0, i).unk_2C = 0.0f;
            TRACK(arg0, i).unk_34 = 0.0f;
        } else {
            TRACK(arg0, i).unk_C = 0.0f;
            TRACK(arg0, i).yaw = D_800C35A4;
            TRACK(arg0, i).unk_14 = 0.0f;
            TRACK(arg0, i).unk_18 = -9999.0f;
            TRACK(arg0, i).unk_1C = -9999.0f;
            TRACK(arg0, i).unk_20 = -9999.0f;
            TRACK(arg0, i).unk_24 = 0.0f;
            TRACK(arg0, i).unk_28 = 0.0f;
            TRACK(arg0, i).unk_2C = 0.0f;
            TRACK(arg0, i).unk_3C = -9999.0f;
            TRACK(arg0, i).unk_40 = -9999.0f;
            TRACK(arg0, i).unk_30 = -9999.0f;
        }
        TRACK(arg0, i).height = 0.0f;
        if (CHANNEL_KIND(arg0, i) == 1) {
            TRACK(arg0, i).unk_34 = -9999.0f;
        } else if (CHANNEL_KIND(arg0, i) == 2) {
            TRACK(arg0, i).unk_34 = 255.0f;
        } else if (CHANNEL_KIND(arg0, i) == 5) {
            TRACK(arg0, i).unk_18 = 32.0f;
            TRACK(arg0, i).unk_1C = 32.0f;
            TRACK(arg0, i).unk_34 = 1.0f;
        } else if (CHANNEL_KIND(arg0, i) == 3) {
            TRACK(arg0, i).unk_18 = -9999.0f;
            TRACK(arg0, i).unk_1C = -9999.0f;
            TRACK(arg0, i).unk_20 = -9999.0f;
            TRACK(arg0, i).unk_34 = 255.0f;
        }
        if (KEYS(arg0, i) != NULL) {
            for (k = 0; k < ARRAY_COUNT(start); k++) {
                end[k] = -9999;
                start[k] = -9999;
                index[k] = -9999;
                mode[k] = 1;
                count[k] = 0;
                first[k] = -9999.0f;
                last[k] = -9999.0f;
            }
            for (k = 0; k < KEY_COUNT(arg0, i); k++) {
                key = &KEYS(arg0, i)[k];
                ch = key->channel;
                if (index[ch] == -9999) {
                    if (key->time >= gCutsceneTime[arg0]) {
                        index[ch] = count[ch];
                        end[ch] = key->time;
                    } else {
                        mode[ch] = key->unk4;
                        start[ch] = key->time;
                    }
                }
                last[ch] = key->value;
                if (-9999.0f == first[ch]) {
                    first[ch] = key->value;
                }
                count[ch]++;
            }
            for (k = 0; k < ARRAY_COUNT(values); k++) {
                values[k] = -9999.0f;
                if (start[k] == -9999 && end[k] == -9999) {
                    continue;
                }
                if (start[k] == -9999) {
                    values[k] = first[k];
                } else if (end[k] == -9999) {
                    values[k] = last[k];
                } else {
                    t = (f32)(gCutsceneTime[arg0] - start[k]) / (f32)(end[k] - start[k]);
                    flags = 6;
                    lo = -1;
                    if (mode[k] == 0) {
                        s32 found;
                        if (index[k] - 2 >= 0) {
                            flags = 7;
                            skip = index[k] - 2;
                            need = 3;
                            slot = 0;
                        } else {
                            skip = index[k] - 1;
                            need = 2;
                            slot = 1;
                        }
                        if (index[k] + 1 < count[k]) {
                            flags |= 8;
                            need++;
                        }
                        found = 0;
                        for (j = 0; j < KEY_COUNT(arg0, i); j++) {
                            if (need == 0) {
                                break;
                            }
                            key = &KEYS(arg0, i)[j];
                            if (k == key->channel) {
                                if (found == skip) {
                                    points[slot++] = key->value;
                                    need--;
                                } else {
                                    found++;
                                }
                            }
                        }
                        if (!(flags & 1)) {
                            points[0] = points[1];
                        }
                        if (!(flags & 8)) {
                            points[3] = points[2];
                        }
                        values[k] = math_catmull_rom(points, 0, t);
                    } else {
                        seen = 0;
                        for (m = 0; m < KEY_COUNT(arg0, i); m++) {
                            key = &KEYS(arg0, i)[m];
                            if (k == key->channel) {
                                if (lo == -1) {
                                    if (seen == index[k] - 1) {
                                        lo = m;
                                    } else {
                                        seen++;
                                    }
                                } else {
                                    hi = m;
                                    break;
                                }
                            }
                        }
                        values[k] = KEYS(arg0, i)[hi].value - KEYS(arg0, i)[lo].value;
                        values[k] *= t;
                        values[k] += KEYS(arg0, i)[lo].value;
                    }
                }
            }
            if (-9999.0f == values[10]) {
                values[10] = 0.0f;
            }
            if (*D_800C3960[arg0][i] != 0xFF) {
                func_1501FE68(i, values[10], &TRACK(arg0, i).yaw, arg0);
            } else if (-9999.0f != values[7]) {
                TRACK(arg0, i).yaw = values[7];
            }
            if (-9999.0f != values[8]) {
                TRACK(arg0, i).unk_C = values[8];
            }
            if (-9999.0f != values[6]) {
                TRACK(arg0, i).unk_14 = values[6];
            }
            if (-9999.0f != values[5]) {
                TRACK(arg0, i).unk_18 = values[5];
            }
            if (-9999.0f != values[4]) {
                TRACK(arg0, i).unk_1C = values[4];
            }
            if (-9999.0f != values[3]) {
                TRACK(arg0, i).unk_20 = values[3];
            }
            if (-9999.0f != values[1]) {
                TRACK(arg0, i).unk_24 = values[1];
            }
            if (-9999.0f != values[2]) {
                TRACK(arg0, i).unk_28 = values[2];
            }
            if (-9999.0f != values[0]) {
                TRACK(arg0, i).unk_2C = values[0];
            }
            if (-9999.0f != values[14]) {
                TRACK(arg0, i).unk_30 = values[14];
            }
            if (-9999.0f != values[9]) {
                TRACK(arg0, i).unk_34 = values[9];
            }
            if (-9999.0f != values[11]) {
                TRACK(arg0, i).height = values[11];
            }
            if (-9999.0f != values[13]) {
                TRACK(arg0, i).unk_3C = values[13];
            }
            if (-9999.0f != values[12]) {
                TRACK(arg0, i).unk_40 = values[12];
            }
            func_1501FC8C(i, values[10], &TRACK(arg0, i).x,
                          &TRACK(arg0, i).y,
                          &TRACK(arg0, i).z, arg0);
        }
    }
    gCutsceneActorsOnly = 1;
}
void func_15020878(s32, s32, s32);
void func_1501FFE8(void *, GameSpatialPoint *, s32, s32);

s32 func_1501F72C(s32 arg0, f32 arg1, f32 *arg2, s32 arg3, s32 *arg4) {
    s32 key;
    s32 lo;
    s32 hi;
    s32 sample;
    Vec3f points[4];
    f32 *times;
    s32 i;
    u8 j;
    s32 interp;
    f32 t;

    lo = 0;
    hi = *(u16 *)((u8 *)gCutscenePathPointCounts[arg3] + arg0 * 2) - 1;
    if (hi >= 0) {
        times = *(f32 **)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6) + 4);
        do {
            key = (lo + hi) / 2;
            if (arg1 < times[key]) {
                hi = key - 1;
            } else {
                lo = key + 1;
            }
            if (times[key] <= arg1 && arg1 <= times[key + 1]) {
                break;
            }
        } while (hi >= lo);
    }
    *arg4 = key;
    if (key != *((u8 *)gCutsceneCurves[arg3] + (arg0 << 6) + 0x3C)) {
        func_15020878(arg0, key, arg3);
    }
    interp = gCutscenePaths[arg3][arg0][key].unk_6;
    func_1501FFE8(points, gCutscenePaths[arg3][arg0], key,
                  *(u16 *)((u8 *)gCutscenePathPointCounts[arg3] + arg0 * 2));
    if (interp == 0) {
        hi = 100;
        lo = 0;
        times = *(f32 **)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6) + 0x38);
        do {
            sample = (lo + hi) / 2;
            if (arg1 < times[sample]) {
                hi = sample - 1;
            } else {
                lo = sample + 1;
            }
            if (times[sample] <= arg1 && arg1 <= times[sample + 1]) {
                break;
            }
        } while (hi >= lo);
        j = 0;
        for (i = 0; i < 2; i++) {
            t = (f32)(sample + i) * 0.01f;
            ((Vec3f *)arg2)[j].x = ((((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[11] * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[8]) * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[5]) * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[2];
            ((Vec3f *)arg2)[j].y = ((((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[12] * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[9]) * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[6]) * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[3];
            ((Vec3f *)arg2)[j].z = ((((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[13] * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[10]) * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[7]) * t + ((f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)))[4];
            j ^= 1;
        }
    } else {
        t = (*(f32 **)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6) + 4))[key + 1] - (*(f32 **)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6) + 4))[key];
        arg1 = arg1 - (*(f32 **)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6) + 4))[key];
        if (t != 0) {
            arg1 = arg1 / t;
        } else {
            arg1 = 0.0f;
        }
        j = 0;
        for (i = 0; i < 2; i++) {
            ((Vec3f *)arg2)[j].x = (points[2].x - points[1].x) * arg1 + points[1].x;
            ((Vec3f *)arg2)[j].y = (points[2].y - points[1].y) * arg1 + points[1].y;
            ((Vec3f *)arg2)[j].z = (points[2].z - points[1].z) * arg1 + points[1].z;
            j ^= 1;
        }
    }
    return sample;
}
s32 func_1501F72C(s32, f32, f32 *, s32, s32 *);

void func_1501FC8C(s32 arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4, s32 arg5) {
    f32 time;
    s32 key_index;
    s32 sample_index;
    f32 positions[6];
    f32 *times;
    f32 numerator;
    f32 ratio;

    if (*(u16 *)((u8 *)gCutscenePathPointCounts[arg5] + (u32)arg0 * 2U) >= 2) {
        if (arg1 > 100.0f) {
            arg1 = 100.0f;
        }
        if (arg1 < 0.0f) {
            arg1 = 0.0f;
        }
        time = *(f32 *)((u8 *)gCutsceneCurves[arg5] + ((u32)arg0 << 6)) * arg1 * 0.01f;
        sample_index = func_1501F72C(arg0, time, positions, arg5, &key_index);
        if (gCutscenePaths[arg5][arg0][key_index].unk_6 == 0) {
            times = *(f32 **)((u8 *)gCutsceneCurves[arg5] + ((u32)arg0 << 6) + 0x38) + sample_index;
            arg1 = times[1] - times[0];
            numerator = time - times[0];
            if (arg1 != 0) {
                ratio = numerator / arg1;
            } else {
                ratio = 0.0f;
            }
            *arg2 = positions[0] + (positions[3] - positions[0]) * ratio;
            *arg3 = positions[1] + (positions[4] - positions[1]) * ratio;
            *arg4 = positions[2] + (positions[5] - positions[2]) * ratio;
            return;
        }
        *arg2 = positions[0];
        *arg3 = positions[1];
        *arg4 = positions[2];
    }
}
f32 math_atan2(f32, f32);
s32 func_1501F72C(s32, f32, f32 *, s32, s32 *);
void func_1501FFE8(void *, GameSpatialPoint *, s32, s32);

void func_1501FE68(s32 arg0, f32 arg1, f32 *arg2, s32 arg3) {
    f32 t;
    Vec3f pos[2];
    f32 dx;
    f32 dz;
    s32 key;
    Vec3f points[4];

    if (*(u16 *)((u8 *)gCutscenePathPointCounts[arg3] + arg0 * 2) < 2) {
        return;
    }
    if (arg1 > 100.0f) {
        arg1 = 100.0f;
    }
    if (arg1 < 0.0f) {
        arg1 = 0.0f;
    }
    t = *(f32 *)((u8 *)gCutsceneCurves[arg3] + (arg0 << 6)) * arg1 * 0.01f;
    func_1501F72C(arg0, t, (f32 *)pos, arg3, &key);
    if (gCutscenePaths[arg3][arg0][key].unk_6 == 0) {
        dx = pos[0].x - pos[1].x;
        dz = pos[0].z - pos[1].z;
    } else {
        func_1501FFE8(points, gCutscenePaths[arg3][arg0], key,
                      *(u16 *)((u8 *)gCutscenePathPointCounts[arg3] + arg0 * 2));
        dx = points[2].x - points[1].x;
        dz = points[2].z - points[1].z;
    }
    *arg2 = math_atan2(dx, dz) * 57.295776f;
}

void func_1501FFE8(void *arg0, GameSpatialPoint *arg1, s32 arg2, s32 arg3) {
    s32 flags;
    s32 index;
    s32 first;
    s32 count;
    s32 output;

    flags = 6;
    if (arg2 - 1 >= 0) {
        flags = 7;
        first = arg2 - 1;
        count = 3;
        output = 0;
    } else {
        first = arg2;
        count = 2;
        output = 1;
    }
    if (arg2 + 2 < arg3) {
        flags |= 8;
        count++;
    }
    for (index = first; index < first + count; index++) {
        ((Vec3f *)arg0)[output].x = arg1[index].x;
        ((Vec3f *)arg0)[output].y = arg1[index].y;
        ((Vec3f *)arg0)[output].z = arg1[index].z;
        output++;
    }
    if (!(flags & 1)) {
        ((Vec3f *)arg0)[0].x = ((Vec3f *)arg0)[1].x;
        ((Vec3f *)arg0)[0].y = ((Vec3f *)arg0)[1].y;
        ((Vec3f *)arg0)[0].z = ((Vec3f *)arg0)[1].z;
    }
    if (!(flags & 8)) {
        ((Vec3f *)arg0)[3].x = ((Vec3f *)arg0)[2].x;
        ((Vec3f *)arg0)[3].y = ((Vec3f *)arg0)[2].y;
        ((Vec3f *)arg0)[3].z = ((Vec3f *)arg0)[2].z;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15020388(s32 arg0, s32 arg1) {
    s32 i;
    s32 k;
    f32 pts[4][3];
    f32 buf[2][3];
    f32 t;
    f32 d[3];
    f32 c[3];
    f32 b[3];
    f32 a[3];
    f32 total;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 kind;
    u8 cur;

    if (((u16 *)gCutscenePathPointCounts[arg1])[arg0] >= 2) {
        ((Game49D30Curve *)gCutsceneCurves[arg1])[arg0].unk_3C[0] = 0xFF;
        total = 0.0f;
        cur = 0;
        for (i = 0; i < ((u16 *)gCutscenePathPointCounts[arg1])[arg0] - 1; i++) {
            kind = gCutscenePaths[arg1][arg0][i].unk_6;
            func_1501FFE8(pts, gCutscenePaths[arg1][arg0], i, ((u16 *)gCutscenePathPointCounts[arg1])[arg0]);
            ((Game49D30Curve *)gCutsceneCurves[arg1])[arg0].unk_4[i] = total;
            if (kind == 0) {
                for (k = 0; k < 3; k++) {
                    a[k] = -0.5f * pts[0][k] + 1.5f * pts[1][k] + -1.5f * pts[2][k] + 0.5f * pts[3][k];
                    b[k] = pts[0][k] + -2.5f * pts[1][k] + 2.0f * pts[2][k] + pts[3][k] * -0.5f;
                    c[k] = -0.5f * pts[0][k] + pts[2][k] * 0.5f;
                    d[k] = pts[1][k];
                }
                for (k = 0; k < 3; k++) {
                    buf[!cur][k] = d[k];
                }
                for (t = 0.01f; t <= 1.0f; t += 0.01f) {
                    buf[cur][0] = ((a[0] * t + b[0]) * t + c[0]) * t + d[0];
                    buf[cur][1] = ((a[1] * t + b[1]) * t + c[1]) * t + d[1];
                    buf[cur][2] = ((a[2] * t + b[2]) * t + c[2]) * t + d[2];
                    dist = buf[cur][0] - buf[!cur][0];
                    dist *= dist;
                    dy = buf[cur][1] - buf[!cur][1];
                    dy *= dy;
                    dz = buf[cur][2] - buf[!cur][2];
                    dz *= dz;
                    dist += dy + dz;
                    if (dist != 0.0f) {
                        total += sqrtf(dist);
                    }
                    cur ^= 1;
                }
            } else {
                total += sqrtf((pts[2][0] - pts[1][0]) * (pts[2][0] - pts[1][0]) + (pts[2][1] - pts[1][1]) * (pts[2][1] - pts[1][1]) + (pts[2][2] - pts[1][2]) * (pts[2][2] - pts[1][2]));
            }
        }
        ((Game49D30Curve *)gCutsceneCurves[arg1])[arg0].unk_4[i] = total;
        ((Game49D30Curve *)gCutsceneCurves[arg1])[arg0].unk_0 = total;
        ((Game49D30Curve *)gCutsceneCurves[arg1])[arg0].unk_3C[0] = 0xFF;
    }
}
#define CURVE(set, track) (((Game49D30Curve *)gCutsceneCurves[set])[track])

void func_15020878(s32 arg0, s32 arg1, s32 arg2) {
    // RULE-EXCEPTION: frame, the reference keeps one named home at the top of the frame that the code never touches;
    // without this local the homes below it move up 4 bytes (151)
    s32 count;
    s32 i;
    f32 points[4][3];
    f32 pos[2][3];
    u8 j;
    f32 c0[3];
    f32 c1[3];
    f32 c2[3];
    f32 c3[3];
    f32 total;
    s32 k;
    f32 t;
    f32 dx;
    f32 dy;
    s32 interp;
    f32 dz;

    if (arg1 >= ((u16 *)gCutscenePathPointCounts[arg2])[arg0] - 1) {
        return;
    }
    total = CURVE(arg2, arg0).unk_4[arg1];
    interp = gCutscenePaths[arg2][arg0][arg1].unk_6;
    j = 0;
    func_1501FFE8(points, gCutscenePaths[arg2][arg0], arg1, ((u16 *)gCutscenePathPointCounts[arg2])[arg0]);
    if (interp == 0) {
        for (i = 0; i < 3; i++) {
            c3[i] = -0.5f * points[0][i] + 1.5f * points[1][i] + -1.5f * points[2][i] + points[3][i] * 0.5f;
            c2[i] = points[0][i] + -2.5f * points[1][i] + 2.0f * points[2][i] + points[3][i] * -0.5f;
            c1[i] = -0.5f * points[0][i] + points[2][i] * 0.5f;
            c0[i] = points[1][i];
            CURVE(arg2, arg0).unk_8[0][i] = c0[i];
            CURVE(arg2, arg0).unk_8[1][i] = c1[i];
            CURVE(arg2, arg0).unk_8[2][i] = c2[i];
            CURVE(arg2, arg0).unk_8[3][i] = c3[i];
        }
        CURVE(arg2, arg0).unk_38[0] = total;
        for (i = 0; i < 3; i++) {
            pos[!j][i] = c0[i];
        }
        k = 1;
        for (t = 0.01f; t <= 1.0f; t += 0.01f) {
            pos[j][0] = ((c3[0] * t + c2[0]) * t + c1[0]) * t + c0[0];
            pos[j][1] = ((c3[1] * t + c2[1]) * t + c1[1]) * t + c0[1];
            pos[j][2] = ((c3[2] * t + c2[2]) * t + c1[2]) * t + c0[2];
            dx = pos[j][0] - pos[!j][0];
            dx *= dx;
            dy = pos[j][1] - pos[!j][1];
            dy *= dy;
            dz = pos[j][2] - pos[!j][2];
            dz *= dz;
            dx += dy + dz;
            if (dx != 0.0f) {
                dx = sqrtf(dx);
                total += dx;
            }
            CURVE(arg2, arg0).unk_38[k] = total;
            k++;
            j ^= 1;
        }
    } else {
        total = CURVE(arg2, arg0).unk_4[arg1 + 1] - total;
        for (k = 0; k < 101; k++) {
            CURVE(arg2, arg0).unk_38[k] = (f32)k * total / 101.0f;
        }
    }
    CURVE(arg2, arg0).unk_3C[0] = arg1;
}
typedef struct Game49D30Prop {
    f32 unk_00[3];
    u8 unk_0C[4];
    s16 position[3];
    u8 unk_16[0x16];
    f32 unk_2C[3];
    u8 unk_38[0x16];
    u8 unk_4E;
    u8 unk_4F[0x20];
    u8 unk_6F;
    u8 unk_70[0x1A];
    u8 unk_8A;
} Game49D30Prop;

s32 func_15023264(s32, s32);
void camera_process_commands(void *);
void func_1517D5FC(s16, s16, s16, s32, s32, s32);

void cutscene_apply_tracks(s32 arg0) {
    s32 i;
    s32 pass;
    Camera *owner;
    f32 field3C;
    f32 field40;
    Game49D30Prop *model;
    f32 limited;
    s32 alpha;

    if (gCutsceneState[arg0] != 1) {
        return;
    }
    gCutsceneActorsOnly = 0;
    if (D_800C35F8 == 0xFF) {
        D_800C35F8 = func_15023264(arg0, gCutsceneTime[arg0]);
    }
    for (pass = 0; pass != 2; pass++) {
        for (i = 0; i < gCutsceneTrackCount[arg0]; i++) {
            if (((u16 **)&D_800C35D0)[arg0][i] == 0) {
                continue;
            }
            if (((u16 *)gCutscenePathPointCounts[arg0])[i] == 0) {
                continue;
            }
            if (pass == 0) {
                if (gCutsceneTrackChannels[arg0][i].kind == 1) {
                    continue;
                }
            } else if (gCutsceneTrackChannels[arg0][i].kind != 1) {
                continue;
            }
            if (gCutsceneTrackChannels[arg0][i].kind == 1) {
                owner = gCameras;
                if (i != D_800C35F8) {
                    continue;
                }
                if (!(owner->movementMode & 0x40000)) {
                    if (gCutsceneIsGeneric == 0) {
                        camera_push_command(owner, 5, (void *)arg0);
                    }
                    camera_process_commands(owner);
                }
                if (-9999.0f == TRACK(arg0, i).unk_34) {
                    D_800C3600.fovOffset = 0.0f;
                } else {
                    if (TRACK(arg0, i).unk_34 < -20.0f) {
                        TRACK(arg0, i).unk_34 = -20.0f;
                    } else {
                        if (TRACK(arg0, i).unk_34 > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(arg0, i).unk_34;
                        }
                        TRACK(arg0, i).unk_34 = limited;
                    }
                    D_800C3600.fovOffset = TRACK(arg0, i).unk_34;
                }
                if (-9999.0f == TRACK(arg0, i).unk_3C) {
                    field3C = 0.0f;
                } else {
                    if (TRACK(arg0, i).unk_3C < -20.0f) {
                        TRACK(arg0, i).unk_3C = -20.0f;
                    } else {
                        if (TRACK(arg0, i).unk_3C > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(arg0, i).unk_3C;
                        }
                        TRACK(arg0, i).unk_3C = limited;
                    }
                    field3C = TRACK(arg0, i).unk_3C;
                }
                if (-9999.0f == TRACK(arg0, i).unk_40) {
                    field40 = 0.0f;
                } else {
                    if (TRACK(arg0, i).unk_40 < -20.0f) {
                        TRACK(arg0, i).unk_40 = -20.0f;
                    } else {
                        if (TRACK(arg0, i).unk_40 > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(arg0, i).unk_40;
                        }
                        TRACK(arg0, i).unk_40 = limited;
                    }
                    field40 = TRACK(arg0, i).unk_40;
                }
                D_800C3600.unk_4 = arg0;
                D_800C3600.position.x = TRACK(arg0, i).x;
                D_800C3600.position.y = TRACK(arg0, i).y;
                D_800C3600.position.z = TRACK(arg0, i).z;
                if (gCutsceneTrackChannels[arg0][i].index == 1) {
                    D_800C3600.unk_0 = 0;
                    D_800C3600.unk_20 = TRACK(arg0, gCutsceneTrackChannels[arg0][i].target).x;
                    D_800C3600.unk_24 = (TRACK(arg0, gCutsceneTrackChannels[arg0][i].target).y + gCutsceneTrackChannels[arg0][i].offsetY) + TRACK(arg0, i).height;
                    D_800C3600.unk_28 = TRACK(arg0, gCutsceneTrackChannels[arg0][i].target).z;
                    D_800C3600.unk_2C = -TRACK(arg0, i).unk_14;
                    D_800C3600.unk_30 = field3C;
                    D_800C3600.unk_34 = field40;
                } else if (gCutsceneTrackChannels[arg0][i].index == 2) {
                    Actor *actor = actor_find_by_id(gCutsceneTrackChannels[arg0][i].target);
                    if (actor == NULL) {
                        continue;
                    }
                    D_800C3600.unk_0 = 0;
                    D_800C3600.unk_20 = actor->x_position;
                    D_800C3600.unk_24 = (actor->y_position + gCutsceneTrackChannels[arg0][i].offsetY) + TRACK(arg0, i).height;
                    D_800C3600.unk_28 = actor->z_position;
                    D_800C3600.unk_2C = -TRACK(arg0, i).unk_14;
                    D_800C3600.unk_30 = field3C;
                    D_800C3600.unk_34 = field40;
                } else if (gCutsceneTrackChannels[arg0][i].index == 3) {
                    Game49D30Prop *target = placed_object_find_by_id(gCutsceneTrackChannels[arg0][i].target);
                    if (target == NULL) {
                        continue;
                    }
                    D_800C3600.unk_0 = 0;
                    D_800C3600.unk_20 = target->position[0];
                    D_800C3600.unk_24 = (target->position[1] + gCutsceneTrackChannels[arg0][i].offsetY) + TRACK(arg0, i).height;
                    D_800C3600.unk_28 = target->position[2];
                    D_800C3600.unk_2C = -TRACK(arg0, i).unk_14;
                    D_800C3600.unk_30 = field3C;
                    D_800C3600.unk_34 = field40;
                } else if (gCutsceneTrackChannels[arg0][i].index == 0) {
                    D_800C3600.unk_0 = 1;
                    D_800C3600.unk_20 = -TRACK(arg0, i).unk_14;
                    D_800C3600.unk_24 = TRACK(arg0, i).unk_C;
                    D_800C3600.unk_28 = TRACK(arg0, i).yaw;
                    D_800C3600.position.y += TRACK(arg0, i).height;
                    D_800C3600.unk_2C = field3C;
                    D_800C3600.unk_30 = field40;
                }
                if (gCutsceneIsGeneric == 0) {
                    camera_push_command(owner, 7, &D_800C3600);
                }
            } else if (gCutsceneTrackChannels[arg0][i].kind == 3) {
                model = placed_object_find_by_id(gCutsceneTrackChannels[arg0][i].index);
                if (model == NULL) {
                    continue;
                }
                model->unk_4E = 0;
                // RULE-EXCEPTION: same-value store, the reference stores the cleared byte twice (sb $t0,0x6F($v0) at 0x15021498 and 0x1502149C); a single `&=` scores 650
                model->unk_6F = model->unk_6F &= ~0x80;
                model->position[0] = TRACK(arg0, i).x;
                model->position[1] = TRACK(arg0, i).y + TRACK(arg0, i).height;
                model->position[2] = TRACK(arg0, i).z;
                model->unk_00[0] = TRACK(arg0, i).unk_C;
                model->unk_00[1] = TRACK(arg0, i).yaw;
                model->unk_00[2] = TRACK(arg0, i).unk_14;
                if (-9999.0f != TRACK(arg0, i).unk_18) {
                    model->unk_2C[0] = TRACK(arg0, i).unk_18 * 0.01f;
                }
                if (-9999.0f != TRACK(arg0, i).unk_1C) {
                    model->unk_2C[1] = TRACK(arg0, i).unk_1C * 0.01f;
                }
                if (-9999.0f != TRACK(arg0, i).unk_20) {
                    model->unk_2C[2] = TRACK(arg0, i).unk_20 * 0.01f;
                }
                alpha = TRACK(arg0, i).unk_34;
                if (alpha >= 0x100) {
                    model->unk_8A = 0xFF;
                } else if (alpha < 0) {
                    model->unk_8A = 0;
                } else {
                    model->unk_8A = alpha;
                }
            } else if (gCutsceneTrackChannels[arg0][i].kind == 2) {
                cutscene_move_actor(actor_find_by_id(gCutsceneTrackChannels[arg0][i].index), arg0, i);
            } else if (gCutsceneTrackChannels[arg0][i].kind == 4) {
                // RULE-EXCEPTION: write-only stores, the reference stores the byte to 0x94/0x98/0x9C($sp) (sw at 0x15021648, 0x15021650, 0x15021658) and never reads them; without the array the frame is 0xB8 not 0xC8 (score 2457)
                s32 color[3];

                color[0] = gCutsceneTrackChannels[arg0][i].index;
                color[1] = gCutsceneTrackChannels[arg0][i].index;
                color[2] = gCutsceneTrackChannels[arg0][i].index;
            } else if (gCutsceneTrackChannels[arg0][i].kind == 5) {
                if (TRACK(arg0, i).unk_34 >= 1.0f) {
                    func_1517D5FC(TRACK(arg0, i).x, TRACK(arg0, i).y,
                                  TRACK(arg0, i).z, 0, TRACK(arg0, i).unk_18,
                                  TRACK(arg0, i).unk_1C);
                }
            }
        }
    }
    gCutsceneActorsOnly = 1;
}
typedef struct {
    u8 pad0[5];
    s8 index;
    s16 height;
} Game49D30Selection;


typedef struct Game49D30PlacedActor {
    s32 kind;
    u8 id[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x8];
    f32 heightAboveGround;
    f32 prevX;
    f32 prevY;
    f32 prevZ;
    u8 unk_38[0x4];
    f32 speed;
    f32 yaw;
    u8 unk_44[0x10];
    f32 field54;
    u8 unk_58[0x1E];
    u16 rotY;
    u16 rotX;
    u16 rotZ;
    u8 unk_7C[0x31];
    u8 inWater;
    u8 unk_AE[0x4];
    s16 fieldB2;
    u8 unk_B4[0x4];
    f32 pitch;
    u8 unk_BC[0x8];
    f32 roll;
    u8 unk_C8[0x4];
    s16 rootOffsetY;
    u8 unk_CE[0x2];
    u8 attackMoveIndexPlusOne;
    u8 unk_D1[0x47];
    f32 floorY;
    u8 unk_11C[0x30];
    f32 scaleX;
    f32 scaleZ;
    f32 scaleX2;
    f32 scaleZ2;
    u8 unk_15C[0x24];
    f32 groundY;
    u8 field184[4];
    u8 field188[4];
    u8 field18C[0x16];
    u8 field1A2[0x2A];
    f32 fallStartY;
    u8 unk_1D0[0x14C];
    f32 *speedOut;
} Game49D30PlacedActor;

void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void actor_fade(Actor *, u8, u8, u8, u8);

void cutscene_move_actor(void *arg0, s32 arg1, s32 arg2) {
    s32 i;
    f32 ground;
    s32 start;
    s32 end;
    Game49D30PlacedActor *actor;
    s16 angle;
    f32 old[3];
    s32 slot;
    s32 scaled;
    f32 yaw;

    if (gCutsceneState[arg1] == 1) {
        gCutsceneActorsOnly = 0;
        if (arg2 != -1) {
            start = arg2;
            end = arg2 + 1;
        } else {
            start = 0;
            end = gCutsceneTrackCount[arg1];
        }
        for (i = start; i < end; i++) {
            if (((u16 *)gCutscenePathPointCounts[arg1])[i] == 0) {
                continue;
            }
            if (gCutsceneTrackChannels[arg1][i].kind != 2) {
                continue;
            }
            actor = actor_find_by_id(gCutsceneTrackChannels[arg1][i].index);
            if (actor == NULL || actor != arg0) {
                continue;
            }
            slot = (Actor *)arg0 - gActors;
            old[0] = actor->x;
            old[1] = actor->y;
            old[2] = actor->z;
            actor->x = gCutsceneTrackStates[arg1][i].x;
            actor->y = gCutsceneTrackStates[arg1][i].y + gCutsceneTrackStates[arg1][i].height;
            actor->z = gCutsceneTrackStates[arg1][i].z;
            actor->fallStartY = actor->y;
            if (gCutsceneSkipState == 0) {
                actor->speed = (actor->x - old[0]) * (actor->x - old[0]) + (actor->z - old[2]) * (actor->z - old[2]);
                if (actor->speed != 0) {
                    actor->speed = sqrtf(actor->speed) * 2.0f;
                }
            } else {
                actor->speed = 0.0f;
            }
            if (actor->speedOut != NULL) {
                *actor->speedOut = actor->speed + actor->speed;
            }
            actor->field54 = 0.0f;
            actor->rootOffsetY = 0;
            D_800D35DC = slot + 1;
            func_1510E7A4((s32)actor->field188, (s32)actor->field18C, &ground, (s32)&actor->floorY,
                          (s32)actor->field184, (s32)actor->field1A2, actor->x, actor->y, actor->z, actor->y, 0,
                          (s32)actor, -10000.0f, ((Game49D30PlacedActor *)arg0)->y);
            D_800D35DC = 0;
            actor->groundY = ground;
            actor->attackMoveIndexPlusOne = 0;
            actor->heightAboveGround = actor->y - actor->groundY;
            if (actor->kind == 1) {
                if (actor->floorY != -10000.0f && actor->y < actor->floorY) {
                    actor->inWater = 1;
                } else {
                    actor->inWater = 0;
                    actor->fieldB2 = 0;
                }
            }
            scaled = 0;
            if (gCutsceneTrackStates[arg1][i].unk_18 != -9999.0f) {
                actor->scaleX = gCutsceneTrackStates[arg1][i].unk_18 * 0.01f;
                actor->scaleX2 = gCutsceneTrackStates[arg1][i].unk_18 * 0.01f;
                scaled = 1;
            }
            if (gCutsceneTrackStates[arg1][i].unk_1C != -9999.0f) {
                actor->scaleZ = gCutsceneTrackStates[arg1][i].unk_1C * 0.01f;
                actor->scaleZ2 = gCutsceneTrackStates[arg1][i].unk_1C * 0.01f;
                scaled = 1;
            }
            if (scaled) {
                actor_set_scale((Actor *)actor, actor->scaleX, actor->scaleZ);
            }
            actor->pitch = gCutsceneTrackStates[arg1][i].unk_C;
            yaw = gCutsceneTrackStates[arg1][i].yaw + 180.0f;
            while (yaw >= 360.0f) {
                yaw -= 360.0f;
            }
            while (yaw < 0.0f) {
                yaw += 360.0f;
            }
            angle = (u32)(yaw * 182.04445f) - 0x4000;
            actor->rotX = angle;
            actor->rotZ = angle;
            actor->rotY = angle;
            actor->yaw = yaw;
            actor->roll = gCutsceneTrackStates[arg1][i].unk_14;
            gCutsceneTrackStates[arg1][i].unk_34 =
                gCutsceneTrackStates[arg1][i].unk_34 < 0.0f ? 0.0f
                : gCutsceneTrackStates[arg1][i].unk_34 > 255.0f ? 255.0f
                : gCutsceneTrackStates[arg1][i].unk_34;
            actor_fade((Actor *)actor, 1, (u8)gCutsceneTrackStates[arg1][i].unk_34, 0, 0);
            actor->prevX = actor->x;
            actor->prevY = actor->y;
            actor->prevZ = actor->z;
        }
        gCutsceneActorsOnly = 1;
    }
}

s32 func_15021DB8(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4, s32 arg5) {
    s32 index;
    u8 *choices;
    Camera *camera;
    f32 sentinel;

    if (gCutsceneState[arg5] != 1) {
        return 0;
    }
    for (index = 0; index < gCutsceneTrackCount[arg5]; index++) {
        if (((u16 *)gCutscenePathPointCounts[arg5])[index] == 0) {
            continue;
        }
        if (gCutsceneTrackChannels[arg5][index].kind != 2 ||
            gActors[arg4].unique_id != gCutsceneTrackChannels[arg5][index].index) {
            continue;
        }
        choices = D_800C3960[arg5][index];
        if (choices[2] != 0xFF) {
            Game49D30Selection *selection;
            s32 slot;

            selection = (Game49D30Selection *)(((u8 *(*)[30])gCutsceneEvents)[arg5][index] + choices[2] * 8);
            slot = selection->index;
            arg3[0] = gCutsceneTrackStates[arg5][slot].x;
            arg3[1] = gCutsceneTrackStates[arg5][slot].y + (f32)selection->height;
            arg3[2] = gCutsceneTrackStates[arg5][slot].z;
            return 0;
        }
        if (choices[1] != 0xFF) {
            Game49D30Selection *selection;

            selection = (Game49D30Selection *)(((u8 *(*)[30])gCutsceneEvents)[arg5][index] + choices[1] * 8);
            if (selection->index == 0) {
                *arg0 = gCutsceneTrackStates[arg5][index].unk_28;
                *arg1 = gCutsceneTrackStates[arg5][index].unk_24;
                *arg2 = gCutsceneTrackStates[arg5][index].unk_2C;
                return 1;
            }
            camera = gCameras;
            arg3[0] = camera->position.x;
            arg3[1] = camera->position.y + (f32)selection->height;
            arg3[2] = camera->position.z;
            return 0;
        }
        sentinel = -99999.0f;
        arg3[0] = sentinel;
        arg3[1] = sentinel;
        arg3[2] = sentinel;
        return 0;
    }
    return 0;
}

s32 func_15022024(f32 *arg0, f32 *arg1, s32 arg2, s32 arg3) {
    s32 index;

    if (gCutsceneState[arg3] != 1) {
        return 0;
    }
    for (index = 0; index < gCutsceneTrackCount[arg3]; index++) {
        if (((u16 *)gCutscenePathPointCounts[arg3])[index] == 0) {
            continue;
        }
        if (gCutsceneTrackChannels[arg3][index].kind != 2 ||
            gActors[arg2].unique_id != gCutsceneTrackChannels[arg3][index].index) {
            continue;
        }
        arg0[1] = 0.0f;
        arg1[1] = 0.0f;
        arg0[0] = 0.0f;
        arg1[0] = 0.0f;
        if (gCutsceneTrackStates[arg3][index].unk_3C != -9999.0f) {
            arg1[0] = gCutsceneTrackStates[arg3][index].unk_3C;
            arg1[1] = arg1[0];
        }
        if (gCutsceneTrackStates[arg3][index].unk_40 != -9999.0f) {
            arg0[0] = gCutsceneTrackStates[arg3][index].unk_40;
            arg0[1] = arg0[0];
        }
        return 1;
    }
    return 0;
}

void cutscene_set_origin(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    D_800C3594 = arg3;
    D_800C358C.field_0 = arg0;
    D_800C358C.field_2 = arg1;
    D_800C358C.field_4 = arg2;
    D_800C3663 = 1;
}

void func_150221E8(s16 arg0, s16 arg1, s16 arg2, f32 arg3) {
    D_800C35A0 = arg3;
    D_800C3598[0] = arg0;
    D_800C3598[1] = arg1;
    D_800C3598[2] = arg2;
}

void func_15022234(s32 arg0) {
    D_800C3510[arg0] = 0;
}

void func_15022248(s32 arg0) {
    D_800C354A[arg0] = 0;
}

void func_1502225C(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < D_800C3510[arg1]; i++) {
        if (arg0 == *(arg1 * 0x19 + D_800C3518 + i)) {
            return;
        }
    }
    *(arg1 * 0x19 + D_800C3518 + D_800C3510[arg1]) = arg0;
    D_800C3510[arg1]++;
}
void actor_set_timed_expression(Actor *, u8, u8, u16, s32);
void *actor_find_by_id(u8);

void func_150222E0(s32 arg0, s32 arg1) {
    Actor *temp_v0;
    Actor *sp24;
    GameTrackChannel *temp_v1;

    if (*(u16 *)((u8 *)gCutscenePathPointCounts[arg1] + (arg0 * 2)) != 0) {
        temp_v1 = &gCutsceneTrackChannels[arg1][arg0];
        if (temp_v1->kind == 2) {
            temp_v0 = actor_find_by_id(temp_v1->index);
            if (temp_v0 != 0) {
                temp_v0->blinkCode[0] = 0;
                temp_v0->blinkCode[1] = 0;
                temp_v0->blinkControl[0] = 0;
                temp_v0->blinkControl[1] = 0;
                temp_v0->unk282 = 0;
                temp_v0->tileOffsets[0] = 0;
                temp_v0->tileOffsets[1] = 0;
                temp_v0->tileOffsets[2] = 0;
                temp_v0->tileOffsets[3] = 0;
                sp24 = temp_v0;
                actor_set_timed_expression(temp_v0, 0, 3, 0xFFFF, 0xA);
                sp24->expressionPriority = 0;
            }
        }
    }
}
void actor_play_animation(u8 *, u16, f32, f32, f32, f32, s32);
u8 *actor_find_by_spawn_index(s32);
s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);
s32 spawn_find_index_by_id(u8);
void func_1502225C(s32, s32);

void func_15022398(s32 arg0, s32 arg1) {
    Actor *actor;
    s32 id;
    s32 kind;

    if (((u16 *)gCutscenePathPointCounts[arg1])[arg0] != 0) {
        if (gCutsceneTrackChannels[arg1][arg0].kind == 2) {
            kind = gCutsceneTrackChannels[arg1][arg0].index;
            id = spawn_find_index_by_id(kind);
            if (id != -1) {
                actor = (Actor *)actor_find_by_spawn_index(id);
                if (actor != NULL) {
                    if (actor->drawType == 3) {
                        if (gCutsceneTrackChannels != &gCutsceneTrackChannels[arg1]) {
                            actor->drawType = 4;
                        } else {
                            actor->drawType = 0;
                        }
                    }
                    if (kind == 1) {
                        actor->movementControl &= ~0x2A;
                    }
                } else if (id < gSpawnRecordCount) {
                    actor_spawn(&gSpawnRecords[id], id, 0, arg1, 0);
                    actor = (Actor *)actor_find_by_spawn_index(id);
                    if (actor != NULL) {
                        actor_play_animation((u8 *)actor, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1);
                        func_1502225C(actor - gActors, arg1);
                    }
                }
            }
        }
    }
}
void cutscene_move_actor(void *, s32, s32);
void *actor_find_by_id(u8);

void func_15022528(s32 arg0) {
    s32 i;
    s32 count;
    u8 *countPtr;
    void *actor;

    countPtr = &gCutsceneTrackCount[arg0];
    count = *countPtr;
    for (i = 0; i < count; i++) {
        if (((u16 **)&D_800C35D0)[arg0][i] == 0 || ((u16 *)gCutscenePathPointCounts[arg0])[i] == 0) {
            continue;
        }
        if (gCutsceneTrackChannels[arg0][i].kind == 2) {
            actor = actor_find_by_id(gCutsceneTrackChannels[arg0][i].index);
            if (actor != NULL) {
                cutscene_move_actor(actor, arg0, i);
            }
        }
        count = *countPtr;
    }
}

void func_15022640(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < D_800C354A[arg1]; i++) {
        if (arg0 == D_800C3550[arg1][i]) {
            return;
        }
    }
    D_800C3550[arg1][D_800C354A[arg1]] = arg0;
    D_800C354A[arg1]++;
}

void func_15022640(s32, s32);

void func_150226BC(s32 arg0, s32 arg1) {
    PlacedObject *temp_v0;
    PlacedObject *sp1C;
    GameTrackChannel *temp_v1;

    if (*(u16 *)((u8 *)gCutscenePathPointCounts[arg1] + (arg0 * 2)) != 0) {
        temp_v1 = &gCutsceneTrackChannels[arg1][arg0];
        if (temp_v1->kind == 3) {
            temp_v0 = placed_object_find_by_id(temp_v1->index);
            if ((temp_v0 != 0) && (temp_v0->disabled == 1)) {
                sp1C = temp_v0;
                func_15022640(temp_v0->objectId, arg1);
                sp1C->disabled = 0;
            }
        }
    }
}
void func_150226BC(s32, s32);

void func_15022754(s32 arg0) {
    s32 var_s0;
    u8 *temp_s1;

    temp_s1 = &gCutsceneTrackCount[arg0];
    var_s0 = 0;
    if (*temp_s1 > 0) {
        do {
            func_150226BC(var_s0, arg0);
            var_s0++;
        } while (var_s0 < *temp_s1);
    }
}
void func_150227BC(s32 arg0) {
    s32 i;
    u8 *count;

    count = &D_800C354A[arg0];
    for (i = 0; i < *count; i++) {
        ((PlacedObject *)placed_object_find_by_id(D_800C3550[arg0][i]))->disabled = 1;
    }
}
void func_15022398(s32, s32);

void func_15022848(s32 arg0) {
    s32 var_s0;
    u8 *temp_s2;

    if (gCutsceneState[arg0] == 1) {
        gCutsceneActorsOnly = 0;
        temp_s2 = &gCutsceneTrackCount[arg0];
        var_s0 = 0;
        if ((s32)*temp_s2 > 0) {
            do {
                func_15022398(var_s0, arg0);
                func_150222E0(var_s0, arg0);
                var_s0 += 1;
            } while (var_s0 < (s32)*temp_s2);
        }
        gCutsceneActorsOnly = 1;
    }
}
void actor_remove(u8 *, s32);

void func_150228E4(s32 arg0) {
    s32 i;
    s32 count;
    Actor *actor;
    u8 *countp;

    countp = &D_800C3510[arg0];
    count = *countp;
    for (i = 0; i < count; i++) {
        actor = &gActors[*(arg0 * 0x19 + D_800C3518 + i)];
        if (actor->interaction_state != 0) {
            actor_remove((u8 *)actor, 0);
            count = *countp;
        }
    }
}

void func_15022998(s32 *arg0) {
    void (*temp_v1)(void);
    s32 temp_v0;

    temp_v0 = *arg0;
    if ((temp_v0 == 0x1B) || (temp_v0 == 4)) {
        temp_v1 = *(void (**)(void))((u8 *)D_80086014 + (temp_v0 * 4));
        if (temp_v1 != 0) {
            temp_v1();
        }
    }
}

s32 cutscene_controls_actor(Actor *arg0) {
    s32 set;
    s32 i;
    s32 owner;
    u8 team;

    set = 0;
    if (arg0 == NULL) {
        return 0;
    }
    if (arg0->interaction_state == 0) {
        return 0;
    }
    if (gCutscenePathPointCounts[set] == NULL) {
        return 0;
    }
    if (arg0->drawType == 4) {
        set = 1;
    }
    owner = arg0->parentIndexPlusOne;
    if (owner != 0) {
        team = *(u8 *)((u32)&D_800CBFDF + owner * 0x32C);
    } else {
        team = arg0->unique_id;
    }
    for (i = 0; i < gCutsceneTrackCount[set]; i++) {
        if ((((u16 *)gCutscenePathPointCounts[set])[i] != 0) &&
            (gCutsceneTrackChannels[set][i].kind == 2) &&
            (gCutsceneTrackChannels[set][i].index == team)) {
            if (owner == 0) {
                return 1;
            }
            return 2;
        }
    }
    return 0;
}

s32 func_15022B08(s32 arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < gCutsceneTrackCount[arg1]; i++) {
        if ((((u16 *)gCutscenePathPointCounts[arg1])[i] != 0) &&
            (gCutsceneTrackChannels[arg1][i].index == gPlacedObjects[arg0].objectId)) {
            return 1;
        }
    }
    return 0;
}
f32 cosf(f32);
f32 sinf(f32);

void func_15022BA4(s32 arg0) {
    s32 i;
    s32 j;
    s32 k;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 rx;
    f32 rz;
    f32 nx;
    s8 id;
    f32 sine;
    f32 cosine;
    f32 angle;
    s32 skip;
    GameSpatialPoint *origin;

    for (i = 0; i < gCutsceneTrackCount[arg0]; i++) {
        if (((u16 *)gCutscenePathPointCounts[arg0])[i] == 0) {
            continue;
        }
        if (gCutsceneTrackChannels[arg0][i].kind == 6) {
            if (D_800C3663 == 0) {
                origin = gCutscenePaths[arg0][i];
                cutscene_set_origin(origin->x, origin->y, origin->z, 0.0f);
            }
            if (gCutsceneTrackChannels[arg0][i].index == 0) {
                Game49D30PlacedActor *character = actor_find_by_id(gCutsceneTrackChannels[arg0][i].target);
                if (character == NULL) {
                    return;
                }
                x = character->x;
                y = character->y;
                z = character->z;
            } else if (gCutsceneTrackChannels[arg0][i].index == 1) {
                Game49D30Prop *prop;

                // RULE-EXCEPTION: once-used copy, the reference loads the id with lb into $v0 at 0x15022CF8 and narrows it with andi into $a0; passing the field directly emits lbu $a0 and scores 838 (frame 0xB0)
                id = gCutsceneTrackChannels[arg0][i].target;
                prop = placed_object_find_by_id(id);
                if (prop == NULL) {
                    return;
                }
                x = prop->position[0];
                y = prop->position[1];
                z = prop->position[2];
            } else {
                return;
            }
            origin = gCutscenePaths[arg0][i];
            dx = x - origin->x;
            dy = y - origin->y;
            dz = z - origin->z;
            for (j = 0; j < gCutsceneTrackCount[arg0]; j++) {
                for (k = 0; k < ((u16 *)gCutscenePathPointCounts[arg0])[j]; k++) {
                    gCutscenePaths[arg0][j][k].x += dx;
                    gCutscenePaths[arg0][j][k].y += dy;
                    gCutscenePaths[arg0][j][k].z += dz;
                }
            }
            return;
        }
        if (gCutsceneTrackChannels[arg0][i].kind == 7) {
            f32 value;
            Game49D30Key *key;

            value = 0.0f;
            for (j = 0; j < KEY_COUNT(arg0, i); j++) {
                key = &KEYS(arg0, i)[j];
                if (key->channel == 7) {
                    value = key->value;
                    break;
                }
            }
            if (D_800C3663 == 0) {
                origin = gCutscenePaths[arg0][i];
                cutscene_set_origin(origin->x, origin->y, origin->z, value);
            }
            angle = D_800C3594 - value;
            D_800C35A4 = angle;
            origin = gCutscenePaths[arg0][i];
            x = origin->x;
            y = origin->y;
            z = origin->z;
            sine = cosf(angle * 0.017453292f);
            cosine = sinf(angle * 0.017453292f);
            dy = D_800C358C.field_2 - y;
            for (j = 0; j < gCutsceneTrackCount[arg0]; j++) {
                // RULE-EXCEPTION: loop form, skip resets after k = 0 (move $t4,zero at 0x15023070); a separate skip = 0; before the loop scores 265
                for (k = 0, skip = 0; k < ((u16 *)gCutscenePathPointCounts[arg0])[j]; k++) {
                    rx = gCutscenePaths[arg0][j][k].x - x;
                    rz = gCutscenePaths[arg0][j][k].z - z;
                    nx = rx * sine + rz * cosine;
                    // RULE-EXCEPTION: reuse, rz holds the rotated z: the reference computes it into rz's $f12 (0x150230CC) before the first sh at 0x150230E0; a separate nz local is sunk past the stores and scores 7218 (frame 0xB0)
                    rz = -rx * cosine + rz * sine;
                    gCutscenePaths[arg0][j][k].x = D_800C358C.field_0 + nx;
                    gCutscenePaths[arg0][j][k].y += dy;
                    gCutscenePaths[arg0][j][k].z = D_800C358C.field_4 + rz;
                }
                if (gCutsceneEventCounts[arg0][j] != 0 && ((Func1501CE54Entry *(*)[30])gCutsceneEvents)[arg0][j]->unk_20 == 7) {
                    skip = 1;
                }
                if (skip == 0) {
                    for (k = 0; k < KEY_COUNT(arg0, j); k++) {
                        key = &KEYS(arg0, j)[k];
                        if (key->channel == 7) {
                            key->value += angle;
                        }
                    }
                }
            }
            return;
        }
    }
}
s32 cutscene_find_event(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);

s32 func_15023264(s32 arg0, s32 arg1) {
    s32 best;
    s32 bestDist;
    s32 i;
    void **entries;
    void *found;
    s32 dist;
    s32 count;
    void *entry;
    GameTrackChannel *channel;

    count = gCutsceneTrackCount[arg0];
    best = -1;
    bestDist = 99999;
    i = 0;
    if (count > 0) {
        entries = (void **)(gCutsceneEvents + arg0 * 0x78);
        do {
            entry = *entries;
            if (entry != 0) {
                found = 0;
                dist = cutscene_find_event((u32)entry + 0x18, 3, i, &found, 0, 0, 0, 0, 0, 0, arg0);
                if (found != 0 && dist < bestDist) {
                    bestDist = dist;
                    best = ((s16 *)found)[1];
                }
            }
            count = gCutsceneTrackCount[arg0];
            i++;
            entries++;
        } while (i < count);
    }
    if (best == -1) {
        best = 0;
        i = 0;
        if (count > 0) {
            channel = gCutsceneTrackChannels[arg0];
            do {
                if (channel->kind == 1) {
                    best = i;
                } else {
                    i++;
                    channel++;
                    if (i < count) {
                        continue;
                    }
                }
                break;
            } while (1);
        }
    }
    return best;
}
void bzero(void *arg0, s32 arg1);

void func_150233BC(void) {
    bzero(D_800C3CA0, sizeof(D_800C3CA0));
}

void func_150233E4(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (D_800C3CA0[i].owner != 0) {
            func_1516D2E0(D_800C3CA0[i].box);
            D_800C3CA0[i].box = NULL;
            D_800C3CA0[i].owner = 0;
        }
    }
}
void func_15023440(TextSlot *arg0, s32 arg1) {
    if (arg1 != 0) {
        func_1516D2E0(arg0->box);
        arg0->box = 0;
    } else if (arg0->descriptor.count != 0) {
        func_1516D328(arg0->box);
    } else {
        arg0->box = 0;
    }
    arg0->owner = 0;
}
TextSlot *func_150234A4(s32 owner, s32 arg1) {
    s32 i;
    TextSlot *found;
    TextSlot *slot;

    owner++;
    found = NULL;
    slot = NULL;
    for (i = 0; i < 3; i++) {
        if (D_800C3CA0[i].owner == owner) {
            if (arg1 != 0 && D_800C3CA0[i].descriptor.count != 0) {
                slot = D_800C3CA0;
                func_15023440(slot, 1);
            } else {
                found = &D_800C3CA0[i];
            }
            break;
        }
        if (D_800C3CA0[i].owner == 0) {
            slot = &D_800C3CA0[i];
            if (arg1 != 0 && slot->descriptor.count != 0) {
                func_15023440(slot, 1);
            }
            break;
        }
    }
    if (i == 3) {
        slot = D_800C3CA0;
        func_15023440(slot, 1);
    }
    if (found != NULL) {
        return found;
    }
    if (slot != NULL) {
        slot->owner = owner;
    }
    return slot;
}
typedef struct Game49D30Inner235DC {
    f32 field0;
    u8 pad4[0x1C];
    u8 field20;
    u8 pad21[2];
    u8 field23;
} Game49D30Inner235DC;

void player_play_idle(void);
void *actor_find_by_id(u8);
void air_bubbles_reset(void *, u8 *);

void func_150235DC(s32 arg0) {
    Actor *temp_v0;
    Game49D30Inner235DC *extension;
    f32 temp_fv0_2;
    s8 temp_v0_2;

    gActors[0].taskAttributes &= ~0x200;
    if (D_800C35AA == 0) {
        temp_v0 = (Actor *)actor_find_by_id(1);
        if (temp_v0 != 0) {
            gDebugActorIndex = (s8)(temp_v0 - gActors);
            extension = (Game49D30Inner235DC *)temp_v0->extension;
            temp_v0->xz_velocity = 0.0f;
            if (extension != 0) {
                extension->field0 = 0.0f;
            }
            temp_v0->unk_54 = 0.0f;
            temp_v0->rootOffsetY = 0;
            temp_v0->attackMoveIndexPlusOne = 0;
            if ((-10000.0f != temp_v0->waterY) && (temp_v0->y_position < temp_v0->waterY)) {
                temp_v0->in_water = 1;
                temp_v0->y_velocity = 0.0f;
                temp_v0->gravity = 0.0f;
                if (((temp_v0->waterY - 50.0f) < (f32)temp_v0->unk1A6) || (((Game49D30Inner235DC *)temp_v0->extension)->field20 & 1)) {
                    temp_v0->unkB2 = 0;
                    air_bubbles_reset(extension, (u8 *)gActors);
                }
            } else {
                temp_fv0_2 = temp_v0->groundY;
                temp_v0->in_water = 0;
                temp_v0->unkB2 = 0;
                temp_v0->y_velocity = -4.0f;
                temp_v0->y_position = temp_fv0_2;
                temp_v0->fallStartY = temp_fv0_2;
                temp_v0->gravity = 5.0f;
            }
            temp_v0->counter3 = 0;
            temp_v0->counter5 = 0;
            temp_v0->disable_run = 0;
            temp_v0->disable_jump = 0;
            temp_v0->stunned = 0;
            temp_v0->heightAboveGround = temp_v0->y_position - temp_v0->groundY;
            gActorCurrent = temp_v0;
            player_play_idle();
            ((Game49D30Inner235DC *)temp_v0->extension)->field23 = 0;
            temp_v0->unk287 = 0;
            temp_v0_2 = temp_v0->unk287;
            temp_v0->tileMotion = 0;
            temp_v0->unk282 = 0;
            temp_v0->unk278 = 0;
            temp_v0->unk286 = temp_v0_2;
            temp_v0->unk285 = temp_v0_2;
            temp_v0->unk284 = temp_v0_2;
        }
    }
}
void actors_update(void);
void actors_scroll_textures(void);
void actor_update_expression(Actor *);
void func_1507FEA0(s32 *);
void func_150627D4(void *);
s32 cutscene_controls_actor(Actor *);

void cutscene_update_actors(void) {
    Actor *actor = gActors;
    s32 i;

    if (D_800C3654[0] != 0) {
        actors_update();
        return;
    }
    for (i = 0; i < 25; i++, actor++) {
        if (actor->interaction_state == 0) {
            continue;
        }
        gDebugActorIndex = i;
        func_15022998((s32 *)actor);
        actor_update_expression(actor);
        if (cutscene_controls_actor(actor) != 0) {
            cutscene_move_actor((u8 *)actor, 0, -1);
            func_150627D4((u8 *)actor);
            func_1507FEA0((s32 *)actor);
            actor->hasUpdated = 1;
        }
    }
    actors_scroll_textures();
}

/*
 * This unit's .data section from 0x80084070 to 0x800840F8: the last
 * overlay index and adjustment microcode_load loaded, and the ROM ranges it loads
 * for each index (offsets from D_2D4B0).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s8 D_80084070 = -1;
s8 D_80084074 = -1;
Game1CC3CEntry D_80084078[] = {
    { 0x4560, 0x5A70, 0x10460, 0x10B20 }, { 0x6F80, 0x84B0, 0x111E0, 0x118A0 },
    { 0x5A70, 0x6F80, 0x10B20, 0x111E0 }, { 0x84B0, 0x99E0, 0x118A0, 0x11F60 },
    { 0x99E0, 0xAE80, 0x11F60, 0x12620 }, { 0xC320, 0xD7C0, 0x12CE0, 0x133A0 },
    { 0xAE80, 0xC320, 0x12620, 0x12CE0 }, { 0xD7C0, 0xEC60, 0x133A0, 0x13A60 },
};
