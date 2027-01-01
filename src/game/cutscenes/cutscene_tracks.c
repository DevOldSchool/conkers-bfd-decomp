#include "types.h"
#include "game_functions.h"
#include "game_path.h"
#include <PR/gbi.h>
#include <PR/sptask.h>
#include <PR/os_message.h>
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_tracks.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

void text_box_request_close(void *);

typedef struct GraphicsFrameTask {
    struct GraphicsFrameTask *next;
    u8 unk_4[8];
    u32 flags;
    void *framebuffer;
    u8 unk_14[4];
    OSTask task;
    OSMesgQueue *queue;
    OSMesg message;
} GraphicsFrameTask;
void osWritebackDCacheAll(void);
void display_list_write_header(void);
s32 osSendMesg(OSMesgQueue *, OSMesg, s32);
extern GraphicsFrameTask *gGraphicsTask, gGraphicsTaskSlots[];

void microcode_load(void);

void display_list_submit(s32 arg0, s32 swapBuffers) {
    s32 capacity;
    s32 used;
    s32 limit;
    Gfx *base;

    capacity = gDisplayLists[1] - gDisplayLists[0];
    gGraphicsTask = gGraphicsTaskSlots + gFrameBufferIndex;
    gGraphicsTask->next = NULL;
    base = *(gDisplayLists + gFrameBufferIndex);
    used = gDisplayListHead - base;
    if (used < 0 || capacity < used) {
        display_list_write_header();
        gDisplayListHead = *(gDisplayListStarts + gFrameBufferIndex);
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
    gGraphicsTask->task.t.ucode_boot = (u64 *)rspbootTextStart;
    gGraphicsTask->task.t.ucode_boot_size = rspbootTextEnd - rspbootTextStart;
    if (gGraphicsStartWithPrimary != 0) {
        gGraphicsTask->task.t.ucode = (u64 *)gGraphicsPrimaryText;
        gGraphicsTask->task.t.ucode_data = (u64 *)gGraphicsPrimaryData;
    } else {
        gGraphicsTask->task.t.ucode = (u64 *)gGraphicsAlternateText;
        gGraphicsTask->task.t.ucode_data = (u64 *)gGraphicsAlternateData;
    }
    gGraphicsTask->task.t.ucode_data_size = 0x800;
    gGraphicsTask->task.t.dram_stack = (u64 *)gGraphicsDramStack;
    gGraphicsTask->task.t.dram_stack_size = 0x400;
    gGraphicsTask->task.t.output_buff = (u64 *)gGraphicsOutputBuffer;
    gGraphicsTask->task.t.output_buff_size = (u64 *)gGraphicsOutputBufferEnd;
    gGraphicsTask->task.t.yield_data_ptr = (u64 *)gGraphicsYieldBuffer;
    gGraphicsTask->task.t.yield_data_size = 0xC00;
    gGraphicsTask->flags = 0x23;
    if (swapBuffers != 0) gGraphicsTask->flags |= 0x40;
    if (gViewCountPending != 0) {
        gGraphicsTask->flags |= (gViewLastIndex + 1) << 16;
        gViewCountPending = 0;
    }
    gGraphicsTask->queue = &gGameQueue;
    gGraphicsTask->message = *(gGraphicsDoneMessages + gFrameBufferIndex);
    gGraphicsTask->framebuffer = *(gFrameBuffers + gFrameBufferIndex);
    osWritebackDCacheAll();
    osSendMesg(&gGraphicsTaskQueue, gGraphicsTask, 1);
    if (swapBuffers != 0) gFrameBufferIndex ^= 1;
    gPendingFrames++;
}
typedef struct GraphicsMicrocodeRanges {
    s32 textStart;
    s32 textEnd;
    s32 dataStart;
    s32 dataEnd;
} GraphicsMicrocodeRanges;

void rom_read(s32, s32, s32, s32);
extern GraphicsMicrocodeRanges gGraphicsMicrocodeRanges[];

void microcode_load(void) {
    s32 index = gSceneHeader->microcode;
    s32 adjustment;
    s32 alternateIndex;

    if (index >= 2) {
        index -= 2;
        adjustment = 0;
    } else {
        adjustment = 4;
    }
    if (gGraphicsMicrocodePairSelect == 1) {
        index += 2;
    }
    if (index == gGraphicsLoadedMicrocodeIndex && adjustment == gGraphicsLoadedMicrocodeOffset) {
        return;
    }
    rom_read(gGraphicsMicrocodeRanges[index].textStart + (s32)gGraphicsMicrocodeRomBase, (s32)gGraphicsPrimaryText,
             gGraphicsMicrocodeRanges[index].textEnd - gGraphicsMicrocodeRanges[index].textStart, 1);
    gGraphicsPrimaryData = (gGraphicsMicrocodeRanges[index].textEnd -
                            gGraphicsMicrocodeRanges[index].textStart) + gGraphicsPrimaryText;
    rom_read(gGraphicsMicrocodeRanges[index].dataStart + (s32)gGraphicsMicrocodeRomBase, (s32)gGraphicsPrimaryData,
             gGraphicsMicrocodeRanges[index].dataEnd - gGraphicsMicrocodeRanges[index].dataStart, 1);
    gGraphicsLoadedMicrocodeIndex = index;
    alternateIndex = index + adjustment;
    gGraphicsLoadedMicrocodeOffset = adjustment;
    rom_read(gGraphicsMicrocodeRanges[alternateIndex].textStart + (s32)gGraphicsMicrocodeRomBase,
             (s32)gGraphicsAlternateText,
             gGraphicsMicrocodeRanges[alternateIndex].textEnd - gGraphicsMicrocodeRanges[alternateIndex].textStart,
             1);
    gGraphicsAlternateData = (gGraphicsMicrocodeRanges[alternateIndex].textEnd -
                            gGraphicsMicrocodeRanges[alternateIndex].textStart) + gGraphicsAlternateText;
    rom_read(gGraphicsMicrocodeRanges[alternateIndex].dataStart + (s32)gGraphicsMicrocodeRomBase,
             (s32)gGraphicsAlternateData,
             gGraphicsMicrocodeRanges[alternateIndex].dataEnd - gGraphicsMicrocodeRanges[alternateIndex].dataStart,
             1);
}
void cutscene_clear_event_selections(s32 owner) {
    s32 i;
    s32 j;
    u8 **rows;

    rows = gCutsceneEventSelections[owner];
    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        for (j = 0; j < 16; j++) {
            rows[i][j] = 0xFF;
        }
    }
}

typedef struct {
    u8 unk_0[0xA];
    s16 trackEndTime;
    u8 unk_C[6];
    s16 lengthOverride;
    u8 unk_14[0xC];
    s8 unk_20;
} CutsceneEventHeader;

typedef struct {
    u8 unk_0[6];
    s16 time;
} CutsceneKeyTime;

void cutscene_compute_length(s32 owner) {
    u16 *eventCounts;
    s32 i;
    s32 found;
    s16 value;

    gCutsceneLength[owner] = 0;
    if (gCutsceneTrackCount[owner] == 0) {
        return;
    }
    eventCounts = gCutsceneEventCounts[owner];
    if (eventCounts[0] >= 4) {
        if (((CutsceneEventHeader *(*)[30])gCutsceneEvents)[owner][0]->lengthOverride != -0x270F) {
            gCutsceneLength[owner] = ((CutsceneEventHeader *(*)[30])gCutsceneEvents)[owner][0]->lengthOverride;
            return;
        }
    }
    found = 0;
    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        if (((u16 *)gCutscenePathPointCounts[owner])[i] != 0 && eventCounts[i] != 0) {
            s16 endTime = ((CutsceneEventHeader *(*)[30])gCutsceneEvents)[owner][i]->trackEndTime;
            if (gCutsceneLength[owner] < endTime) {
                gCutsceneLength[owner] = endTime;
                found = 1;
            }
        }
    }
    if (found != 0) {
        return;
    }
    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        if (((u16 *)gCutscenePathPointCounts[owner])[i] != 0 && ((u16 **)&gCutsceneKeyCounts)[owner][i] != 0) {
            value = ((CutsceneKeyTime *(*)[30])gCutsceneKeys)[owner][i][((u16 **)&gCutsceneKeyCounts)[owner][i] -
                1].time;
            if (gCutsceneLength[owner] < value) {
                gCutsceneLength[owner] = value;
            }
        }
    }
}

s32 cutscene_count_event_records(s32 owner) {
    s32 i;
    s32 sum;
    u16 *entry;

    sum = 0;
    i = 0;
    if (gCutsceneTrackCount[owner] > 0) {
        entry = gCutsceneEventCounts[owner];
        do {
            sum += *entry;
            i++;
            entry++;
        } while (i < gCutsceneTrackCount[owner]);
    }
    return sum;
}
void cutscene_clear_text_slots(void);

void cutscene_reset_slot(s32 owner) {
    f32 zero = 0.0f;
    f32 initial_value = 999.0f;

    gCutscenePreviousTime[owner] = -0x64;
    gCutsceneTime[owner] = 0;
    gCutsceneEventsProcessed[owner] = 0;
    gCutsceneStartTime = 0;
    gCutsceneTrackCount[owner] = 0;
    gCutsceneState[owner] = 0;
    gCutsceneEventQueue = 0;
    gCutsceneCameraTrack = 0xFF;
    gCutsceneFovOffset = zero;
    gCutsceneNearPlane = zero;
    gCutsceneFarPlane = zero;
    gCutsceneUpdateAllActors[owner] = 0;
    gCutsceneDrawAllActors[owner] = 0;
    gCutsceneDrawAllObjects[owner] = 1;
    gCutsceneKeepSpawnedActors[owner] = 0;
    gCutsceneEvent13Values[owner] = 0;
    gCutsceneAllowAnimationEvents[owner] = 0;
    gCutsceneUseActorDrawDistance[owner] = 0;
    gCutsceneActorsOnly = 0;
    gCutsceneHideLevel = 0;
    gCutsceneEndHoldState = 0;
    gCutsceneSkipFadeDisabled = 0;
    gCutsceneNextIndexPlusOne = 0;
    gCutsceneActionRestoreTicks = 0;
    gCutsceneYawOffset = zero;
    gCutsceneLastFadeMode = -1;
    gCutsceneFadeAtEnd = 0;
    gCutsceneReturnYaw = initial_value;
    gCutsceneBlendYaw = initial_value;
    gCutsceneBlendDuration = 0;
    gCutsceneSkipCameraRestore = 0;
    gCutsceneWasSkipped = 0;
    gCutsceneChainLiftPercent = 0x64;
    gCutscenePauseScoreAdjustment = -1;
    cutscene_clear_text_slots();
    gCutsceneFrontendSkipRequest = 0;
    gCutsceneAssumeWatched = 0;
}
s32 asset_load_relocated(u32 *, s32, s32 *, s32, ...);

s32 cutscene_load_resource(s32 level, s32 sceneIndex, s32 owner) {
    s32 sp34;
    u32 sp30;
    s32 temp_v0;

    temp_v0 = asset_load_relocated(&sp30, 0, &sp34, 3, 6, level, sceneIndex);
    if (temp_v0 != 0) {
        gCutsceneResources[owner] = temp_v0;
    } else {
        gCutsceneResources[owner] = 0;
    }
    return temp_v0;
}
u64 __ll_lshift(u64, u64); /* __ll_lshift */

void cutscene_mark_watched(s32 level, s32 sceneIndex) {
    if (gCutsceneAssumeWatched == 0) {
        gCutscenesWatched[level] |= __ll_lshift(1, sceneIndex);
    }
}

s32 cutscene_is_watched(s32 level, s32 sceneIndex) {
    if (gCutsceneAssumeWatched != 0) {
        return 1;
    }
    if (gCutscenesWatched[level] & __ll_lshift(1, sceneIndex)) {
        return 1;
    }
    return 0;
}
typedef struct CutsceneResourceEntry {
    s32 value;
    u32 packed;
} CutsceneResourceEntry;

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *arg0, s32 arg1);
void level_request_change(s32, s32, s32, s32, s32);
void cutscene_read_start_events(s32);
void cutscene_end(s32, s32);
void cutscene_update_paths(s32);
void cutscene_measure_path(s32, s32);
void cutscene_apply_tracks(s32);
void cutscene_clear_spawned_actors(s32);
void cutscene_clear_enabled_objects(s32);
void cutscene_move_track_actors(s32);
void cutscene_enable_track_objects(s32);
void cutscene_prepare_track_actors(s32);
void cutscene_transform_paths(s32);
void cutscene_after_path_measure_noop(void);
void cutscene_run_events(s32, s32);
typedef struct CutsceneCurve {
    f32 length;
    f32 *pointDistances;
    f32 coefficients[4][3];
    f32 *sampleDistances;
    u8 unk_3C[4];  // first byte is the cached segment index, 0xFF when invalid
} CutsceneCurve;

void cutscene_start(s32 level, s32 sceneIndex, s32 owner, s32 setupIndex, s32 setupArgument) {
    s32 prev;
    CutsceneResourceEntry *keys;
    u16 *counts;
    s32 i;
    s32 k;
    s32 size;

    prev = gCutsceneState[owner];
    if (prev == 1 || gPendingCutscene != 0) {
        return;
    }
    gCutsceneSetupIndex = setupIndex;
    gCutsceneSetupArgument = setupArgument;
    if (level != gLevel) {
        gPendingCutscene = sceneIndex + 1;
        level_request_change(1, level, 0, 0, 0);
        if (gCutsceneState[owner] != 0) {
            gCutscenePendingFreshStart = 0;
        } else {
            gCutscenePendingFreshStart = 1;
        }
        return;
    }
    gCutsceneIndex[owner] = sceneIndex;
    if (prev != 2) {
        gCutsceneInitialLevel = gLevel;
        gCutsceneInitialIndex = sceneIndex;
    }
    cutscene_reset_slot(owner);
    if (cutscene_load_resource(level, sceneIndex, owner) == 0) {
        return;
    }
    keys = (CutsceneResourceEntry *)gCutsceneResources[owner];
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
    ((u16 **)&gCutsceneKeyCounts)[owner] = memory_alloc(size * 2, 1, 0, 0);
    bzero(((u16 **)&gCutsceneKeyCounts)[owner], size * 2);
    size = counts[2];
    if (size < counts[0]) {
        size = counts[0];
    }
    gCutsceneEventCounts[owner] = memory_alloc(size * 2, 1, 0, 0);
    bzero(gCutsceneEventCounts[owner], size * 2);
    gCutsceneStrings[owner] = memory_alloc(counts[3] * 4, 1, 0, 0);
    gCutsceneCurves[owner] = memory_alloc(counts[0] * sizeof(CutsceneCurve), 1, 0, 0);
    for (i = 0; i < counts[0]; i++) {
        if (((u16 *)gCutscenePathPointCounts[owner])[i] != 0) {
            ((CutsceneCurve *)gCutsceneCurves[owner])[i].pointDistances =
                memory_alloc(((u16 *)gCutscenePathPointCounts[owner])[i] * 4, 1, 0, 0);
            ((CutsceneCurve *)gCutsceneCurves[owner])[i].sampleDistances = memory_alloc(0x194, 1, 0, 0);
        }
    }
    gCutsceneTrackStates[owner] = memory_alloc(counts[0] * sizeof(GameTrackState), 1, 0, 0);
    for (i = 0; i < counts[0]; i++) {
        gCutsceneEventSelections[owner][i] = memory_alloc(0x10, 1, 0, 0);
    }
    for (i = 0; i < counts[0]; i++) {
        gCutsceneEventCounts[owner][i] = 0;
        ((u16 **)&gCutsceneKeyCounts)[owner][i] = 0;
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
        ((u16 **)&gCutsceneKeyCounts)[owner][i] = keys[k].packed >> 3;
        ((s32 (*)[30])gCutsceneKeys)[owner][i] = keys[k].value;
        k++;
    }
    for (i = 0; i < counts[2]; i++) {
        gCutsceneEventCounts[owner][i] = keys[k].packed >> 3;
        ((s32 (*)[30])gCutsceneEvents)[owner][i] = keys[k].value;
        k++;
    }
    for (i = 0; i < counts[3]; i++) {
        gCutsceneStrings[owner][i] = (u8 *)keys[k].value;
        k++;
    }
    if (setupIndex != 0) {
        gCutsceneSetupHandlers[setupIndex - 1](level, sceneIndex, owner, (void *)setupArgument);
    }
    gCutsceneEventQueueCapacity = cutscene_count_event_records(owner);
    gCutsceneEventQueue = (s32)memory_alloc(gCutsceneEventQueueCapacity * 12, 1, 0, 0);
    gCutsceneTime[owner] = 0;
    cutscene_clear_event_selections(owner);
    cutscene_compute_length(owner);
    cutscene_transform_paths(owner);
    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        cutscene_measure_path(i, owner);
    }
    cutscene_after_path_measure_noop();
    gCutsceneState[owner] = 1;
    gCutsceneActorsOnly = 1;
    cutscene_clear_spawned_actors(owner);
    cutscene_clear_enabled_objects(owner);
    if (gCutsceneTrackCount[owner] == 0) {
        cutscene_end(0, owner);
    }
    cutscene_run_events(1, owner);
    cutscene_update_paths(owner);
    cutscene_prepare_track_actors(owner);
    cutscene_enable_track_objects(owner);
    cutscene_move_track_actors(owner);
    cutscene_apply_tracks(owner);
    gCameraSnapFrames[0] = 4;
    cutscene_read_start_events(owner);
}
typedef struct CutsceneFadeEvent {
    u8 unk_0[5];
    s8 color;
    s16 mode;
} CutsceneFadeEvent;

s32 cutscene_find_event(u32, s32, s32, void **, s32, s32, s32, s32, s32, s32, s32);

void cutscene_read_start_events(s32 owner) {
    s32 i;
    s32 best;
    CutsceneFadeEvent *event;
    s32 result;
    u32 obj;

    gCutsceneSkipChain = 0;
    gCutsceneSuppressSkipFadeAtStart = 0;
    gCutsceneUnskippable = 0;
    gCutsceneKeepPlayerState = 0;
    gCutsceneStartTime = 0;
    best = -1;
    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        obj = ((s32 *)(gCutsceneEvents + owner * 0x78))[i];
        if (obj != 0) {
            event = NULL;
            cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0x1E, 0, 0, 0, 0, owner);
            if (event != NULL) {
                gCutsceneSkipChain = 1;
            }
            event = NULL;
            cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0xE, 0, 0, 0, 0, owner);
            if (event != NULL) {
                gCutsceneUnskippable = 1;
            }
            event = NULL;
            cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0x68, 0, 0, 0, 0, owner);
            if (event != NULL) {
                gCutsceneKeepPlayerState = 1;
            }
            event = NULL;
            cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0x44, 0, 0, 0, 0, owner);
            if (event != NULL) {
                gCutsceneSuppressSkipFadeAtStart = 1;
            }
            event = NULL;
            result = cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 0x77, 0, 0, 0, 0, owner);
            if (event != NULL) {
                gCutsceneStartTime = result;
            }
            event = NULL;
            result = cutscene_find_event(obj + 0x18, 5, i, (void **)&event, 1, 1, 1, 0, 0, 0, owner);
            if ((event != NULL) && ((best == -1) || (result < best))) {
                best = result;
                if (event->mode == 1) {
                    fade_start(gCutsceneFadeColors[event->color * 3 + 0],
                               gCutsceneFadeColors[event->color * 3 + 1],
                               gCutsceneFadeColors[event->color * 3 + 2], 0, 1, 0);
                } else {
                    fade_start(gCutsceneFadeColors[event->color * 3 + 0],
                               gCutsceneFadeColors[event->color * 3 + 1],
                               gCutsceneFadeColors[event->color * 3 + 2], 0, 0, 0);
                }
            }
        }
    }
    gCutsceneTime[owner] = gCutsceneStartTime;
}
void cutscene_run_events(s32, s32);
void cutscene_update_paths(s32);
void cutscene_apply_tracks(s32);
void cutscene_end(s32, s32);
s32 cutscene_controls_actor(Actor *);
void cutscene_move_actor(void *, s32, s32);

void cutscene_skip_to_end(s32 owner) {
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
void cutscene_skip_to_end(s32);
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
    temp_s0 = gCutsceneSkipChain;
    cutscene_skip_to_end(owner);
    if ((temp_s0 != 0) && (gPendingCutscene == 0)) {
        do {
            temp_s0_2 = gCutsceneSkipChain;
            cutscene_skip_to_end(owner);
        } while ((temp_s0_2 != 0) && (gPendingCutscene == 0));
    }
    if ((gCutsceneSuppressSkipFadeAtStart == 0) && (gCutsceneLastFadeMode != 1) && (gCutsceneSkipFadeDisabled == 0)) {
        fade_start(0, 0, 0, 0x1E, 0, 0);
    }
    end_v1 = (var_v0 = gActors, (Actor *)&gAreaAttackActor);
    do {
        if (var_v0->interaction_state != 0) {
            var_v0->tintMode = 0;
        }
        var_v0++;
    } while (var_v0 != end_v1);
    gCutsceneOriginSet = 0;
    music_stop_for_skip();
    gCameraSnapFrames[0] = 4;
    gCutsceneWasSkipped = 1;
}
s32 cutscene_is_watched(s32, s32);

s32 cutscene_can_skip(s32 owner) {
    if (gLevel == LEVEL_FRONTEND) {
        if (gCutsceneFrontendSkipRequest != 0) {
            gCutsceneFrontendSkipRequest = 0;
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
        if (gChapterReplayMode != 0) {
            return 1;
        }
        if ((cutscene_is_watched(gLevel, gCutsceneIndex[owner]) != 0) &&
            ((gCutsceneSkipChain != 0) || ((s32)(*(u32 *)((u32)gCutsceneTime + ((u32)owner << 2)) + 0x1EU) <
                *(s32 *)((u32)gCutsceneLength + ((u32)owner << 2))))) {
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
        gCutsceneFrontendSkipRequest = 0;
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
        if (gCutsceneEndHoldState == 0) {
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
            gCutsceneEndHoldState = 2;
        }
    }
}
void cutscene_update_lip_sync(void);
void cutscene_update_skip(s32);
s32 func_151F2CDC(void);

void cutscene_update(s32 owner) {
    if (gCutsceneActionRestoreTicks != 0) {
        gCutsceneActionRestoreTicks -= 1;
    }
    gCutscenePreviousTime[owner] = gCutsceneTime[owner];
    if (gCutsceneState[owner] == 1) {
        cutscene_update_skip(owner);
        if ((owner != 0) || (gPaused == 0)) {
            gCutsceneTime[owner] += gFrameTicksUnscaled;
        }
        if ((gCutsceneEventsProcessed[owner] == 0) &&
            (gCutsceneStartTime == gCutscenePreviousTime[owner]) &&
            (gCutsceneStartTime != gCutsceneTime[owner])) {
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

void cutscene_free(s32 owner) {
    s32 index;
    u16 *count;

    if (gCutsceneResources[owner] != 0) {
        count = *(u16 **)gCutsceneResources[owner];
        index = 0;
        if ((s32)*count > 0) {
            do {
                if (((u16 *)gCutscenePathPointCounts[owner])[index] != 0) {
                    memory_free(*(s32 *)((u8 *)gCutsceneCurves[owner] + (index << 6) + 4));
                    memory_free(*(s32 *)((u8 *)gCutsceneCurves[owner] + (index << 6) + 0x38));
                }
                index++;
            } while (index < (s32)*count);
            index = 0;
        }
        memory_free((s32)gCutsceneCurves[owner]);
        gCutsceneCurves[owner] = 0;
        memory_free((s32)gCutsceneTrackStates[owner]);
        gCutsceneTrackStates[owner] = 0;
        if ((s32)*count > 0) {
            u8 **cursor;

            cursor = gCutsceneEventSelections[owner];
            do {
                memory_free((s32)*cursor);
                *cursor = 0;
                index++;
                cursor++;
            } while (index < (s32)*count);
        }
        memory_free((s32)gCutscenePathPointCounts[owner]);
        memory_free(*(s32 *)((u8 *)&gCutsceneKeyCounts + owner * 4));
        memory_free((s32)gCutsceneEventCounts[owner]);
        memory_free((s32)gCutsceneStrings[owner]);
        gCutscenePathPointCounts[owner] = 0;
        *(s32 *)((u8 *)&gCutsceneKeyCounts + owner * 4) = 0;
        gCutsceneEventCounts[owner] = 0;
        gCutsceneStrings[owner] = 0;
        memory_free(gCutsceneEventQueue);
        gCutsceneEventQueue = 0;
        memory_free(gCutsceneResources[owner]);
        gCutsceneResources[owner] = 0;
    }
}
void *actor_find_by_id(u8);

void cutscene_restore_actor_expressions(s32 owner) {
    s32 i;
    Actor *actor;

    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        if (gCutsceneTrackChannels[owner][i].kind == 2) {
            actor = actor_find_by_id(gCutsceneTrackChannels[owner][i].index);
            if (actor == NULL) {
                continue;
            }
            if (actor->blinkCode[0] >= 0xA) {
                actor->blinkCode[0] = 0;
                actor->blinkControl[0] = 0;
            }
            if (actor->blinkCode[1] >= 0xA) {
                actor->blinkCode[1] = 0;
                actor->blinkControl[1] = 0;
            }
            actor_restore_default_expression(actor);
        }
    }
}

void cutscene_start(s32, s32, s32, s32, s32);
void cutscene_restore_camera_and_objects(s32);
void cutscene_destroy_text_boxes(void);
void view_set_field_of_view_twice(s32, f32, f32, f32);
void effect_send_event_to_all(s32, u8);

void cutscene_restore_player(s32);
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
        gCutsceneTime[owner] = gCutsceneStartTime;
        cutscene_mark_watched(gLevel, gCutsceneIndex[owner]);
        gCutsceneState[owner] = 0;
        gCutsceneActorsOnly = 0;
        cutscene_restore_actor_expressions(owner);
        cutscene_destroy_text_boxes();
        gCutsceneHideLevel = 0;
        gCutsceneBlockPause = 0;
        cutscene_restore_player(owner);
        cutscene_restore_camera_and_objects(owner);
        cutscene_free(owner);
        gCutsceneFovOffset = 0.0f;
        gCutsceneNearPlane = 0.0f;
        gCutsceneFarPlane = 0.0f;
        view_set_field_of_view_twice(0, view->fovOffsetX, view->fovOffsetY, 1.0f);
        if (gCutsceneNextIndexPlusOne != 0) {
            // RULE-EXCEPTION: uninitialised read on the non-0x25 path, the reference stores 0x38($sp) only at 0x1501E984 yet loads it at 0x1501E9B0; initialising it scores 645
            s32 previousMode;
            s32 mode;

            gCutsceneState[owner] = 2;
            mode = gCutsceneNextLevel;
            if (gCutsceneNextLevel == LEVEL_GENERIC_CUTSCENES) {
                previousMode = gLevel;
                gLevel = LEVEL_GENERIC_CUTSCENES;
                // RULE-EXCEPTION: same-value store, the reference copies 0x25 into $a0 at 0x1501E980 (move a0,t0); without it scores 200
                mode = 0x25;
            }
            gCutsceneIsGeneric = 0;
            cutscene_start(mode, gCutsceneNextIndexPlusOne - 1, owner, gCutsceneSetupIndex, gCutsceneSetupArgument);
            if (gCutsceneNextLevel == LEVEL_GENERIC_CUTSCENES) {
                gLevel = previousMode;
            }
            return;
        }
        if (gCutsceneFadeAtEnd != 0) {
            fade_start(0, 0, 0, 0x1E, 0, 0);
        }
        gCutsceneFrontendSkipRequest = 0;
        gCutsceneAssumeWatched = 0;
        gCutsceneIsGeneric = 0;
    }
}
typedef struct {
    s16 x;
    s16 y;
    s16 z;
} CutsceneOrigin;

extern CutsceneOrigin gCutsceneOrigin;

CameraPacket gCutsceneCameraPacket;
void camera_push_command(void *, s32, void *);
void cutscene_remove_spawned_actors(s32);
void cutscene_restore_disabled_objects(s32);

void cutscene_restore_camera_and_objects(s32 sceneSlot) {
    Camera *owner = gCameras;
    Actor *actor;

    gCutsceneCameraPacket.unk_0 = 1;
    gCutsceneCameraPacket.unk_4 = sceneSlot;
    gCutsceneCameraPacket.position.x = owner->position.x;
    gCutsceneCameraPacket.position.y = owner->position.y;
    gCutsceneCameraPacket.position.z = owner->position.z;
    gCutsceneCameraPacket.unk_20 = 0.0f;
    gCutsceneCameraPacket.unk_24 = owner->pitch;
    gCutsceneCameraPacket.unk_28 = owner->yaw;
    if (gCutsceneIsGeneric == 0) {
        camera_push_command(owner, 7, &gCutsceneCameraPacket);
        if (gCutsceneReturnYaw != 999.0f) {
            gCutsceneCameraPacket.returnYaw = gCutsceneReturnYaw;
            camera_push_command(owner, 8, &gCutsceneCameraPacket);
        }
        if (gCutsceneBlendYaw != 999.0f) {
            gCutsceneCameraPacket.returnYaw = gCutsceneBlendYaw;
            gCutsceneCameraPacket.blendDuration = gCutsceneBlendDuration;
            camera_push_command(owner, 0xA, &gCutsceneCameraPacket);
        }
    }
    if (gCutsceneNextIndexPlusOne == 0 && gCutsceneIsGeneric == 0) {
        if (gCutsceneSkipCameraRestore == 0) {
            camera_push_command(owner, 6, (void *)sceneSlot);
        } else {
            gCutsceneSkipCameraRestore = 0;
        }
    }
    if (gCutsceneKeepSpawnedActors[sceneSlot] == 0) {
        cutscene_remove_spawned_actors(sceneSlot);
    }
    cutscene_restore_disabled_objects(sceneSlot);
    // RULE-EXCEPTION: layout, the assignment and `do` must share a line (30 when split; same shape as actor_draw_and_pose.c).
    actor = gActors; do {
        if (actor->interaction_state != 0 && cutscene_controls_actor(actor) != 0) {
            actor->tintMode = 0;
            actor->pitch = 0.0f;
            actor->roll = 0.0f;
        }
        actor++;
    } while (actor != &gAreaAttackActor);
    if (gCutsceneNextIndexPlusOne == 0) {
        gCutsceneActionRestoreTicks = 2;
        gCutsceneOriginSet = 0;
        gCutsceneOriginYaw = gCutsceneSavedOriginYaw;
        gCutsceneOrigin.x = gCutsceneSavedOrigin[0];
        gCutsceneOrigin.y = gCutsceneSavedOrigin[1];
        gCutsceneOrigin.z = gCutsceneSavedOrigin[2];
    }
}

typedef struct CutsceneKey {
    f32 value;
    u8 interpolation;
    u8 channel;
    s16 time;
} CutsceneKey;

#define ARRAY_COUNT(array) (s32)(sizeof(array) / sizeof((array)[0]))
#define TRACK(set, track) (gCutsceneTrackStates[set][track])
#define KEYS(set, track) (((CutsceneKey *(*)[30])gCutsceneKeys)[set][track])
#define KEY_COUNT(set, track) (((u16 **)&gCutsceneKeyCounts)[set][track])
#define ORIGIN(set, track) (gCutscenePaths[set][track])
#define CHANNEL_KIND(set, track) (gCutsceneTrackChannels[set][track].kind)

void cutscene_get_path_position(s32, f32, f32 *, f32 *, f32 *, s32);
void cutscene_get_path_yaw(s32, f32, f32 *, s32);
f32 math_catmull_rom(f32 *, s32, f32);

void cutscene_update_paths(s32 owner) {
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
    CutsceneKey *key;
    s32 ch;
    s32 seen;
    s32 hi;
    s32 m;

    if (gCutsceneState[owner] != 1) {
        return;
    }
    gCutsceneActorsOnly = 0;
    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        if (((u16 *)gCutscenePathPointCounts[owner])[i] != 0) {
            TRACK(owner, i).x = ORIGIN(owner, i)->x;
            TRACK(owner, i).y = ORIGIN(owner, i)->y;
            TRACK(owner, i).z = ORIGIN(owner, i)->z;
        } else {
            TRACK(owner, i).x = 0.0f;
            TRACK(owner, i).y = 0.0f;
            TRACK(owner, i).z = 0.0f;
        }
        if (CHANNEL_KIND(owner, i) == 4) {
            TRACK(owner, i).unk_C = 64.0f;
            TRACK(owner, i).yaw = 0.0f;
            TRACK(owner, i).unk_14 = 20.0f;
            TRACK(owner, i).unk_18 = 255.0f;
            TRACK(owner, i).unk_1C = 62.5f;
            TRACK(owner, i).unk_20 = 50.0f;
            TRACK(owner, i).unk_24 = 0.0f;
            TRACK(owner, i).unk_28 = 0.0f;
            TRACK(owner, i).unk_2C = 0.0f;
            TRACK(owner, i).unk_34 = 0.0f;
        } else {
            TRACK(owner, i).unk_C = 0.0f;
            TRACK(owner, i).yaw = gCutsceneYawOffset;
            TRACK(owner, i).unk_14 = 0.0f;
            TRACK(owner, i).unk_18 = -9999.0f;
            TRACK(owner, i).unk_1C = -9999.0f;
            TRACK(owner, i).unk_20 = -9999.0f;
            TRACK(owner, i).unk_24 = 0.0f;
            TRACK(owner, i).unk_28 = 0.0f;
            TRACK(owner, i).unk_2C = 0.0f;
            TRACK(owner, i).unk_3C = -9999.0f;
            TRACK(owner, i).unk_40 = -9999.0f;
            TRACK(owner, i).unk_30 = -9999.0f;
        }
        TRACK(owner, i).height = 0.0f;
        if (CHANNEL_KIND(owner, i) == 1) {
            TRACK(owner, i).unk_34 = -9999.0f;
        } else if (CHANNEL_KIND(owner, i) == 2) {
            TRACK(owner, i).unk_34 = 255.0f;
        } else if (CHANNEL_KIND(owner, i) == 5) {
            TRACK(owner, i).unk_18 = 32.0f;
            TRACK(owner, i).unk_1C = 32.0f;
            TRACK(owner, i).unk_34 = 1.0f;
        } else if (CHANNEL_KIND(owner, i) == 3) {
            TRACK(owner, i).unk_18 = -9999.0f;
            TRACK(owner, i).unk_1C = -9999.0f;
            TRACK(owner, i).unk_20 = -9999.0f;
            TRACK(owner, i).unk_34 = 255.0f;
        }
        if (KEYS(owner, i) != NULL) {
            for (k = 0; k < ARRAY_COUNT(start); k++) {
                end[k] = -9999;
                start[k] = -9999;
                index[k] = -9999;
                mode[k] = 1;
                count[k] = 0;
                first[k] = -9999.0f;
                last[k] = -9999.0f;
            }
            for (k = 0; k < KEY_COUNT(owner, i); k++) {
                key = &KEYS(owner, i)[k];
                ch = key->channel;
                if (index[ch] == -9999) {
                    if (key->time >= gCutsceneTime[owner]) {
                        index[ch] = count[ch];
                        end[ch] = key->time;
                    } else {
                        mode[ch] = key->interpolation;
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
                    t = (f32)(gCutsceneTime[owner] - start[k]) / (f32)(end[k] - start[k]);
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
                        for (j = 0; j < KEY_COUNT(owner, i); j++) {
                            if (need == 0) {
                                break;
                            }
                            key = &KEYS(owner, i)[j];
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
                        for (m = 0; m < KEY_COUNT(owner, i); m++) {
                            key = &KEYS(owner, i)[m];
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
                        values[k] = KEYS(owner, i)[hi].value - KEYS(owner, i)[lo].value;
                        values[k] *= t;
                        values[k] += KEYS(owner, i)[lo].value;
                    }
                }
            }
            if (-9999.0f == values[10]) {
                values[10] = 0.0f;
            }
            if (*gCutsceneEventSelections[owner][i] != 0xFF) {
                cutscene_get_path_yaw(i, values[10], &TRACK(owner, i).yaw, owner);
            } else if (-9999.0f != values[7]) {
                TRACK(owner, i).yaw = values[7];
            }
            if (-9999.0f != values[8]) {
                TRACK(owner, i).unk_C = values[8];
            }
            if (-9999.0f != values[6]) {
                TRACK(owner, i).unk_14 = values[6];
            }
            if (-9999.0f != values[5]) {
                TRACK(owner, i).unk_18 = values[5];
            }
            if (-9999.0f != values[4]) {
                TRACK(owner, i).unk_1C = values[4];
            }
            if (-9999.0f != values[3]) {
                TRACK(owner, i).unk_20 = values[3];
            }
            if (-9999.0f != values[1]) {
                TRACK(owner, i).unk_24 = values[1];
            }
            if (-9999.0f != values[2]) {
                TRACK(owner, i).unk_28 = values[2];
            }
            if (-9999.0f != values[0]) {
                TRACK(owner, i).unk_2C = values[0];
            }
            if (-9999.0f != values[14]) {
                TRACK(owner, i).unk_30 = values[14];
            }
            if (-9999.0f != values[9]) {
                TRACK(owner, i).unk_34 = values[9];
            }
            if (-9999.0f != values[11]) {
                TRACK(owner, i).height = values[11];
            }
            if (-9999.0f != values[13]) {
                TRACK(owner, i).unk_3C = values[13];
            }
            if (-9999.0f != values[12]) {
                TRACK(owner, i).unk_40 = values[12];
            }
            cutscene_get_path_position(i, values[10], &TRACK(owner, i).x,
                          &TRACK(owner, i).y,
                          &TRACK(owner, i).z, owner);
        }
    }
    gCutsceneActorsOnly = 1;
}
void cutscene_cache_path_segment(s32, s32, s32);
void cutscene_get_control_points(void *, GameSpatialPoint *, s32, s32);

s32 cutscene_sample_path_segment(s32 track, f32 distance, f32 *samples, s32 owner, s32 *segmentIndex) {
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
    hi = *(u16 *)((u8 *)gCutscenePathPointCounts[owner] + track * 2) - 1;
    if (hi >= 0) {
        times = *(f32 **)((u8 *)gCutsceneCurves[owner] + (track << 6) + 4);
        do {
            key = (lo + hi) / 2;
            if (distance < times[key]) {
                hi = key - 1;
            } else {
                lo = key + 1;
            }
            if (times[key] <= distance && distance <= times[key + 1]) {
                break;
            }
        } while (hi >= lo);
    }
    *segmentIndex = key;
    if (key != *((u8 *)gCutsceneCurves[owner] + (track << 6) + 0x3C)) {
        cutscene_cache_path_segment(track, key, owner);
    }
    interp = gCutscenePaths[owner][track][key].unk_6;
    cutscene_get_control_points(points, gCutscenePaths[owner][track], key,
                  *(u16 *)((u8 *)gCutscenePathPointCounts[owner] + track * 2));
    if (interp == 0) {
        hi = 100;
        lo = 0;
        times = *(f32 **)((u8 *)gCutsceneCurves[owner] + (track << 6) + 0x38);
        do {
            sample = (lo + hi) / 2;
            if (distance < times[sample]) {
                hi = sample - 1;
            } else {
                lo = sample + 1;
            }
            if (times[sample] <= distance && distance <= times[sample + 1]) {
                break;
            }
        } while (hi >= lo);
        j = 0;
        for (i = 0; i < 2; i++) {
            t = (f32)(sample + i) * 0.01f;
            ((Vec3f *)samples)[j].x = ((((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[11] * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[8]) * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[5]) * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[2];
            ((Vec3f *)samples)[j].y = ((((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[12] * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[9]) * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[6]) * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[3];
            ((Vec3f *)samples)[j].z = ((((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[13] * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[10]) * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[7]) * t +
                ((f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)))[4];
            j ^= 1;
        }
    } else {
        t = (*(f32 **)((u8 *)gCutsceneCurves[owner] + (track << 6) + 4))[key + 1] -
            (*(f32 **)((u8 *)gCutsceneCurves[owner] + (track << 6) + 4))[key];
        distance = distance - (*(f32 **)((u8 *)gCutsceneCurves[owner] + (track << 6) + 4))[key];
        if (t != 0) {
            distance = distance / t;
        } else {
            distance = 0.0f;
        }
        j = 0;
        for (i = 0; i < 2; i++) {
            ((Vec3f *)samples)[j].x = (points[2].x - points[1].x) * distance + points[1].x;
            ((Vec3f *)samples)[j].y = (points[2].y - points[1].y) * distance + points[1].y;
            ((Vec3f *)samples)[j].z = (points[2].z - points[1].z) * distance + points[1].z;
            j ^= 1;
        }
    }
    return sample;
}
s32 cutscene_sample_path_segment(s32, f32, f32 *, s32, s32 *);

void cutscene_get_path_position(s32 track, f32 progress, f32 *outX, f32 *outY, f32 *outZ, s32 owner) {
    f32 distance;
    s32 keyIndex;
    s32 sampleIndex;
    f32 positions[6];
    f32 *sampleDistances;
    f32 numerator;
    f32 ratio;

    if (*(u16 *)((u8 *)gCutscenePathPointCounts[owner] + (u32)track * 2U) >= 2) {
        if (progress > 100.0f) {
            progress = 100.0f;
        }
        if (progress < 0.0f) {
            progress = 0.0f;
        }
        distance = *(f32 *)((u8 *)gCutsceneCurves[owner] + ((u32)track << 6)) * progress * 0.01f;
        sampleIndex = cutscene_sample_path_segment(track, distance, positions, owner, &keyIndex);
        if (gCutscenePaths[owner][track][keyIndex].unk_6 == 0) {
            sampleDistances = *(f32 **)((u8 *)gCutsceneCurves[owner] + ((u32)track << 6) + 0x38) + sampleIndex;
            progress = sampleDistances[1] - sampleDistances[0];
            numerator = distance - sampleDistances[0];
            if (progress != 0) {
                ratio = numerator / progress;
            } else {
                ratio = 0.0f;
            }
            *outX = positions[0] + (positions[3] - positions[0]) * ratio;
            *outY = positions[1] + (positions[4] - positions[1]) * ratio;
            *outZ = positions[2] + (positions[5] - positions[2]) * ratio;
            return;
        }
        *outX = positions[0];
        *outY = positions[1];
        *outZ = positions[2];
    }
}
f32 math_atan2(f32, f32);
s32 cutscene_sample_path_segment(s32, f32, f32 *, s32, s32 *);
void cutscene_get_control_points(void *, GameSpatialPoint *, s32, s32);

void cutscene_get_path_yaw(s32 track, f32 progress, f32 *yaw, s32 owner) {
    f32 t;
    Vec3f pos[2];
    f32 dx;
    f32 dz;
    s32 key;
    Vec3f points[4];

    if (*(u16 *)((u8 *)gCutscenePathPointCounts[owner] + track * 2) < 2) {
        return;
    }
    if (progress > 100.0f) {
        progress = 100.0f;
    }
    if (progress < 0.0f) {
        progress = 0.0f;
    }
    t = *(f32 *)((u8 *)gCutsceneCurves[owner] + (track << 6)) * progress * 0.01f;
    cutscene_sample_path_segment(track, t, (f32 *)pos, owner, &key);
    if (gCutscenePaths[owner][track][key].unk_6 == 0) {
        dx = pos[0].x - pos[1].x;
        dz = pos[0].z - pos[1].z;
    } else {
        cutscene_get_control_points(points, gCutscenePaths[owner][track], key,
                      *(u16 *)((u8 *)gCutscenePathPointCounts[owner] + track * 2));
        dx = points[2].x - points[1].x;
        dz = points[2].z - points[1].z;
    }
    *yaw = math_atan2(dx, dz) * 57.295776f;
}

void cutscene_get_control_points(void *points, GameSpatialPoint *path, s32 segment, s32 pointCount) {
    s32 flags;
    s32 index;
    s32 first;
    s32 count;
    s32 output;

    flags = 6;
    if (segment - 1 >= 0) {
        flags = 7;
        first = segment - 1;
        count = 3;
        output = 0;
    } else {
        first = segment;
        count = 2;
        output = 1;
    }
    if (segment + 2 < pointCount) {
        flags |= 8;
        count++;
    }
    for (index = first; index < first + count; index++) {
        ((Vec3f *)points)[output].x = path[index].x;
        ((Vec3f *)points)[output].y = path[index].y;
        ((Vec3f *)points)[output].z = path[index].z;
        output++;
    }
    if (!(flags & 1)) {
        ((Vec3f *)points)[0].x = ((Vec3f *)points)[1].x;
        ((Vec3f *)points)[0].y = ((Vec3f *)points)[1].y;
        ((Vec3f *)points)[0].z = ((Vec3f *)points)[1].z;
    }
    if (!(flags & 8)) {
        ((Vec3f *)points)[3].x = ((Vec3f *)points)[2].x;
        ((Vec3f *)points)[3].y = ((Vec3f *)points)[2].y;
        ((Vec3f *)points)[3].z = ((Vec3f *)points)[2].z;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void cutscene_measure_path(s32 track, s32 owner) {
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

    if (((u16 *)gCutscenePathPointCounts[owner])[track] >= 2) {
        ((CutsceneCurve *)gCutsceneCurves[owner])[track].unk_3C[0] = 0xFF;
        total = 0.0f;
        cur = 0;
        for (i = 0; i < ((u16 *)gCutscenePathPointCounts[owner])[track] - 1; i++) {
            kind = gCutscenePaths[owner][track][i].unk_6;
            cutscene_get_control_points(pts, gCutscenePaths[owner][track], i,
                                        ((u16 *)gCutscenePathPointCounts[owner])[track]);
            ((CutsceneCurve *)gCutsceneCurves[owner])[track].pointDistances[i] = total;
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
        ((CutsceneCurve *)gCutsceneCurves[owner])[track].pointDistances[i] = total;
        ((CutsceneCurve *)gCutsceneCurves[owner])[track].length = total;
        ((CutsceneCurve *)gCutsceneCurves[owner])[track].unk_3C[0] = 0xFF;
    }
}
#define CURVE(set, track) (((CutsceneCurve *)gCutsceneCurves[set])[track])

void cutscene_cache_path_segment(s32 track, s32 segment, s32 owner) {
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

    if (segment >= ((u16 *)gCutscenePathPointCounts[owner])[track] - 1) {
        return;
    }
    total = CURVE(owner, track).pointDistances[segment];
    interp = gCutscenePaths[owner][track][segment].unk_6;
    j = 0;
    cutscene_get_control_points(points, gCutscenePaths[owner][track], segment,
                                ((u16 *)gCutscenePathPointCounts[owner])[track]);
    if (interp == 0) {
        for (i = 0; i < 3; i++) {
            c3[i] = -0.5f * points[0][i] + 1.5f * points[1][i] + -1.5f * points[2][i] + points[3][i] * 0.5f;
            c2[i] = points[0][i] + -2.5f * points[1][i] + 2.0f * points[2][i] + points[3][i] * -0.5f;
            c1[i] = -0.5f * points[0][i] + points[2][i] * 0.5f;
            c0[i] = points[1][i];
            CURVE(owner, track).coefficients[0][i] = c0[i];
            CURVE(owner, track).coefficients[1][i] = c1[i];
            CURVE(owner, track).coefficients[2][i] = c2[i];
            CURVE(owner, track).coefficients[3][i] = c3[i];
        }
        CURVE(owner, track).sampleDistances[0] = total;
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
            CURVE(owner, track).sampleDistances[k] = total;
            k++;
            j ^= 1;
        }
    } else {
        total = CURVE(owner, track).pointDistances[segment + 1] - total;
        for (k = 0; k < 101; k++) {
            CURVE(owner, track).sampleDistances[k] = (f32)k * total / 101.0f;
        }
    }
    CURVE(owner, track).unk_3C[0] = segment;
}
typedef struct CutsceneTrackProp {
    f32 angles[3];
    u8 unk_0C[4];
    s16 position[3];
    u8 unk_16[0x16];
    f32 scales[3];
    u8 unk_38[0x16];
    u8 transformSource;
    u8 unk_4F[0x20];
    u8 viewMask;
    u8 unk_70[0x1A];
    u8 alpha;
} CutsceneTrackProp;

s32 cutscene_find_camera_track(s32, s32);
void camera_process_commands(void *);
void ground_sprite_queue_for_view(s16, s16, s16, s32, s32, s32);

void cutscene_apply_tracks(s32 sceneSlot) {
    s32 i;
    s32 pass;
    Camera *owner;
    f32 field3C;
    f32 field40;
    CutsceneTrackProp *model;
    f32 limited;
    s32 alpha;

    if (gCutsceneState[sceneSlot] != 1) {
        return;
    }
    gCutsceneActorsOnly = 0;
    if (gCutsceneCameraTrack == 0xFF) {
        gCutsceneCameraTrack = cutscene_find_camera_track(sceneSlot, gCutsceneTime[sceneSlot]);
    }
    for (pass = 0; pass != 2; pass++) {
        for (i = 0; i < gCutsceneTrackCount[sceneSlot]; i++) {
            if (((u16 **)&gCutsceneKeyCounts)[sceneSlot][i] == 0) {
                continue;
            }
            if (((u16 *)gCutscenePathPointCounts[sceneSlot])[i] == 0) {
                continue;
            }
            if (pass == 0) {
                if (gCutsceneTrackChannels[sceneSlot][i].kind == 1) {
                    continue;
                }
            } else if (gCutsceneTrackChannels[sceneSlot][i].kind != 1) {
                continue;
            }
            if (gCutsceneTrackChannels[sceneSlot][i].kind == 1) {
                owner = gCameras;
                if (i != gCutsceneCameraTrack) {
                    continue;
                }
                if (!(owner->movementMode & 0x40000)) {
                    if (gCutsceneIsGeneric == 0) {
                        camera_push_command(owner, 5, (void *)sceneSlot);
                    }
                    camera_process_commands(owner);
                }
                if (-9999.0f == TRACK(sceneSlot, i).unk_34) {
                    gCutsceneCameraPacket.fovOffset = 0.0f;
                } else {
                    if (TRACK(sceneSlot, i).unk_34 < -20.0f) {
                        TRACK(sceneSlot, i).unk_34 = -20.0f;
                    } else {
                        if (TRACK(sceneSlot, i).unk_34 > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(sceneSlot, i).unk_34;
                        }
                        TRACK(sceneSlot, i).unk_34 = limited;
                    }
                    gCutsceneCameraPacket.fovOffset = TRACK(sceneSlot, i).unk_34;
                }
                if (-9999.0f == TRACK(sceneSlot, i).unk_3C) {
                    field3C = 0.0f;
                } else {
                    if (TRACK(sceneSlot, i).unk_3C < -20.0f) {
                        TRACK(sceneSlot, i).unk_3C = -20.0f;
                    } else {
                        if (TRACK(sceneSlot, i).unk_3C > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(sceneSlot, i).unk_3C;
                        }
                        TRACK(sceneSlot, i).unk_3C = limited;
                    }
                    field3C = TRACK(sceneSlot, i).unk_3C;
                }
                if (-9999.0f == TRACK(sceneSlot, i).unk_40) {
                    field40 = 0.0f;
                } else {
                    if (TRACK(sceneSlot, i).unk_40 < -20.0f) {
                        TRACK(sceneSlot, i).unk_40 = -20.0f;
                    } else {
                        if (TRACK(sceneSlot, i).unk_40 > 40.0f) {
                            limited = 40.0f;
                        } else {
                            limited = TRACK(sceneSlot, i).unk_40;
                        }
                        TRACK(sceneSlot, i).unk_40 = limited;
                    }
                    field40 = TRACK(sceneSlot, i).unk_40;
                }
                gCutsceneCameraPacket.unk_4 = sceneSlot;
                gCutsceneCameraPacket.position.x = TRACK(sceneSlot, i).x;
                gCutsceneCameraPacket.position.y = TRACK(sceneSlot, i).y;
                gCutsceneCameraPacket.position.z = TRACK(sceneSlot, i).z;
                if (gCutsceneTrackChannels[sceneSlot][i].index == 1) {
                    gCutsceneCameraPacket.unk_0 = 0;
                    gCutsceneCameraPacket.unk_20 = TRACK(sceneSlot, gCutsceneTrackChannels[sceneSlot][i].target).x;
                    gCutsceneCameraPacket.unk_24 = (TRACK(sceneSlot,
                        gCutsceneTrackChannels[sceneSlot][i].target).y +
                        gCutsceneTrackChannels[sceneSlot][i].offsetY) + TRACK(sceneSlot, i).height;
                    gCutsceneCameraPacket.unk_28 = TRACK(sceneSlot, gCutsceneTrackChannels[sceneSlot][i].target).z;
                    gCutsceneCameraPacket.unk_2C = -TRACK(sceneSlot, i).unk_14;
                    gCutsceneCameraPacket.unk_30 = field3C;
                    gCutsceneCameraPacket.unk_34 = field40;
                } else if (gCutsceneTrackChannels[sceneSlot][i].index == 2) {
                    Actor *actor = actor_find_by_id(gCutsceneTrackChannels[sceneSlot][i].target);
                    if (actor == NULL) {
                        continue;
                    }
                    gCutsceneCameraPacket.unk_0 = 0;
                    gCutsceneCameraPacket.unk_20 = actor->x_position;
                    gCutsceneCameraPacket.unk_24 = (actor->y_position +
                        gCutsceneTrackChannels[sceneSlot][i].offsetY) + TRACK(sceneSlot, i).height;
                    gCutsceneCameraPacket.unk_28 = actor->z_position;
                    gCutsceneCameraPacket.unk_2C = -TRACK(sceneSlot, i).unk_14;
                    gCutsceneCameraPacket.unk_30 = field3C;
                    gCutsceneCameraPacket.unk_34 = field40;
                } else if (gCutsceneTrackChannels[sceneSlot][i].index == 3) {
                    CutsceneTrackProp *target = placed_object_find_by_id(gCutsceneTrackChannels[sceneSlot][i].target);
                    if (target == NULL) {
                        continue;
                    }
                    gCutsceneCameraPacket.unk_0 = 0;
                    gCutsceneCameraPacket.unk_20 = target->position[0];
                    gCutsceneCameraPacket.unk_24 = (target->position[1] +
                        gCutsceneTrackChannels[sceneSlot][i].offsetY) + TRACK(sceneSlot, i).height;
                    gCutsceneCameraPacket.unk_28 = target->position[2];
                    gCutsceneCameraPacket.unk_2C = -TRACK(sceneSlot, i).unk_14;
                    gCutsceneCameraPacket.unk_30 = field3C;
                    gCutsceneCameraPacket.unk_34 = field40;
                } else if (gCutsceneTrackChannels[sceneSlot][i].index == 0) {
                    gCutsceneCameraPacket.unk_0 = 1;
                    gCutsceneCameraPacket.unk_20 = -TRACK(sceneSlot, i).unk_14;
                    gCutsceneCameraPacket.unk_24 = TRACK(sceneSlot, i).unk_C;
                    gCutsceneCameraPacket.unk_28 = TRACK(sceneSlot, i).yaw;
                    gCutsceneCameraPacket.position.y += TRACK(sceneSlot, i).height;
                    gCutsceneCameraPacket.unk_2C = field3C;
                    gCutsceneCameraPacket.unk_30 = field40;
                }
                if (gCutsceneIsGeneric == 0) {
                    camera_push_command(owner, 7, &gCutsceneCameraPacket);
                }
            } else if (gCutsceneTrackChannels[sceneSlot][i].kind == 3) {
                model = placed_object_find_by_id(gCutsceneTrackChannels[sceneSlot][i].index);
                if (model == NULL) {
                    continue;
                }
                model->transformSource = 0;
                // RULE-EXCEPTION: same-value store, the reference stores the cleared byte twice (sb $t0,0x6F($v0) at 0x15021498 and 0x1502149C); a single `&=` scores 650
                model->viewMask = model->viewMask &= ~0x80;
                model->position[0] = TRACK(sceneSlot, i).x;
                model->position[1] = TRACK(sceneSlot, i).y + TRACK(sceneSlot, i).height;
                model->position[2] = TRACK(sceneSlot, i).z;
                model->angles[0] = TRACK(sceneSlot, i).unk_C;
                model->angles[1] = TRACK(sceneSlot, i).yaw;
                model->angles[2] = TRACK(sceneSlot, i).unk_14;
                if (-9999.0f != TRACK(sceneSlot, i).unk_18) {
                    model->scales[0] = TRACK(sceneSlot, i).unk_18 * 0.01f;
                }
                if (-9999.0f != TRACK(sceneSlot, i).unk_1C) {
                    model->scales[1] = TRACK(sceneSlot, i).unk_1C * 0.01f;
                }
                if (-9999.0f != TRACK(sceneSlot, i).unk_20) {
                    model->scales[2] = TRACK(sceneSlot, i).unk_20 * 0.01f;
                }
                alpha = TRACK(sceneSlot, i).unk_34;
                if (alpha >= 0x100) {
                    model->alpha = 0xFF;
                } else if (alpha < 0) {
                    model->alpha = 0;
                } else {
                    model->alpha = alpha;
                }
            } else if (gCutsceneTrackChannels[sceneSlot][i].kind == 2) {
                cutscene_move_actor(actor_find_by_id(gCutsceneTrackChannels[sceneSlot][i].index), sceneSlot, i);
            } else if (gCutsceneTrackChannels[sceneSlot][i].kind == 4) {
                // RULE-EXCEPTION: write-only stores, the reference stores the byte to 0x94/0x98/0x9C($sp) (sw at 0x15021648, 0x15021650, 0x15021658) and never reads them; without the array the frame is 0xB8 not 0xC8 (score 2457)
                s32 color[3];

                color[0] = gCutsceneTrackChannels[sceneSlot][i].index;
                color[1] = gCutsceneTrackChannels[sceneSlot][i].index;
                color[2] = gCutsceneTrackChannels[sceneSlot][i].index;
            } else if (gCutsceneTrackChannels[sceneSlot][i].kind == 5) {
                if (TRACK(sceneSlot, i).unk_34 >= 1.0f) {
                    ground_sprite_queue_for_view(TRACK(sceneSlot, i).x, TRACK(sceneSlot, i).y,
                                  TRACK(sceneSlot, i).z, 0, TRACK(sceneSlot, i).unk_18,
                                  TRACK(sceneSlot, i).unk_1C);
                }
            }
        }
    }
    gCutsceneActorsOnly = 1;
}
typedef struct {
    u8 unk_0[5];
    s8 index;
    s16 height;
} CutsceneLookSelection;


typedef struct CutsceneTrackActor {
    s32 interactionState;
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
    f32 unk_54;
    u8 unk_58[0x1E];
    u16 moveAngle;
    u16 targetAngle;
    u16 facingAngle;
    u8 unk_7C[0x31];
    u8 inWater;
    u8 unk_AE[0x4];
    s16 unk_B2;
    u8 unk_B4[0x4];
    f32 pitch;
    u8 unk_BC[0x8];
    f32 roll;
    u8 unk_C8[0x4];
    s16 rootOffsetY;
    u8 unk_CE[0x2];
    u8 attackMoveIndexPlusOne;
    u8 unk_D1[0x47];
    f32 waterY;
    u8 unk_11C[0x30];
    f32 xzScale;
    f32 yScale;
    f32 targetXzScale;
    f32 targetYScale;
    u8 unk_15C[0x24];
    f32 groundY;
    u8 groundMaterialStorage[4];
    u8 groundTriangleStorage[4];
    u8 groundVerticesStorage[0x16];
    u8 groundLayerStorage[0x2A];
    f32 fallStartY;
    u8 unk_1D0[0x14C];
    f32 *speedOut;
} CutsceneTrackActor;

void collision_query_ground_in_range(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void actor_fade(Actor *, u8, u8, u8, u8);

void cutscene_move_actor(void *target, s32 sceneSlot, s32 selectedTrack) {
    s32 track;
    f32 ground;
    s32 start;
    s32 end;
    CutsceneTrackActor *actor;
    s16 angle;
    f32 old[3];
    s32 slot;
    s32 scaled;
    f32 yaw;

    if (gCutsceneState[sceneSlot] == 1) {
        gCutsceneActorsOnly = 0;
        if (selectedTrack != -1) {
            start = selectedTrack;
            end = selectedTrack + 1;
        } else {
            start = 0;
            end = gCutsceneTrackCount[sceneSlot];
        }
        for (track = start; track < end; track++) {
            if (((u16 *)gCutscenePathPointCounts[sceneSlot])[track] == 0) {
                continue;
            }
            if (gCutsceneTrackChannels[sceneSlot][track].kind != 2) {
                continue;
            }
            actor = actor_find_by_id(gCutsceneTrackChannels[sceneSlot][track].index);
            if (actor == NULL || actor != target) {
                continue;
            }
            slot = (Actor *)target - gActors;
            old[0] = actor->x;
            old[1] = actor->y;
            old[2] = actor->z;
            actor->x = gCutsceneTrackStates[sceneSlot][track].x;
            actor->y = gCutsceneTrackStates[sceneSlot][track].y + gCutsceneTrackStates[sceneSlot][track].height;
            actor->z = gCutsceneTrackStates[sceneSlot][track].z;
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
            actor->unk_54 = 0.0f;
            actor->rootOffsetY = 0;
            gCollisionExcludedActorPlusOne = slot + 1;
            collision_query_ground_in_range((s32)actor->groundTriangleStorage, (s32)actor->groundVerticesStorage,
                                            &ground, (s32)&actor->waterY,
                          (s32)actor->groundMaterialStorage, (s32)actor->groundLayerStorage, actor->x, actor->y,
                           actor->z, actor->y, 0,
                          (s32)actor, -10000.0f, ((CutsceneTrackActor *)target)->y);
            gCollisionExcludedActorPlusOne = 0;
            actor->groundY = ground;
            actor->attackMoveIndexPlusOne = 0;
            actor->heightAboveGround = actor->y - actor->groundY;
            if (actor->interactionState == 1) {
                if (actor->waterY != -10000.0f && actor->y < actor->waterY) {
                    actor->inWater = 1;
                } else {
                    actor->inWater = 0;
                    actor->unk_B2 = 0;
                }
            }
            scaled = 0;
            if (gCutsceneTrackStates[sceneSlot][track].unk_18 != -9999.0f) {
                actor->xzScale = gCutsceneTrackStates[sceneSlot][track].unk_18 * 0.01f;
                actor->targetXzScale = gCutsceneTrackStates[sceneSlot][track].unk_18 * 0.01f;
                scaled = 1;
            }
            if (gCutsceneTrackStates[sceneSlot][track].unk_1C != -9999.0f) {
                actor->yScale = gCutsceneTrackStates[sceneSlot][track].unk_1C * 0.01f;
                actor->targetYScale = gCutsceneTrackStates[sceneSlot][track].unk_1C * 0.01f;
                scaled = 1;
            }
            if (scaled) {
                actor_set_scale((Actor *)actor, actor->xzScale, actor->yScale);
            }
            actor->pitch = gCutsceneTrackStates[sceneSlot][track].unk_C;
            yaw = gCutsceneTrackStates[sceneSlot][track].yaw + 180.0f;
            while (yaw >= 360.0f) {
                yaw -= 360.0f;
            }
            while (yaw < 0.0f) {
                yaw += 360.0f;
            }
            angle = (u32)(yaw * 182.04445f) - 0x4000;
            actor->targetAngle = angle;
            actor->facingAngle = angle;
            actor->moveAngle = angle;
            actor->yaw = yaw;
            actor->roll = gCutsceneTrackStates[sceneSlot][track].unk_14;
            gCutsceneTrackStates[sceneSlot][track].unk_34 =
                gCutsceneTrackStates[sceneSlot][track].unk_34 < 0.0f ? 0.0f
                : gCutsceneTrackStates[sceneSlot][track].unk_34 > 255.0f ? 255.0f
                : gCutsceneTrackStates[sceneSlot][track].unk_34;
            actor_fade((Actor *)actor, 1, (u8)gCutsceneTrackStates[sceneSlot][track].unk_34, 0, 0);
            actor->prevX = actor->x;
            actor->prevY = actor->y;
            actor->prevZ = actor->z;
        }
        gCutsceneActorsOnly = 1;
    }
}

s32 cutscene_get_actor_look(f32 *yaw, f32 *pitch, f32 *roll, f32 *target, s32 actorIndex, s32 owner) {
    s32 index;
    u8 *choices;
    Camera *camera;
    f32 sentinel;

    if (gCutsceneState[owner] != 1) {
        return 0;
    }
    for (index = 0; index < gCutsceneTrackCount[owner]; index++) {
        if (((u16 *)gCutscenePathPointCounts[owner])[index] == 0) {
            continue;
        }
        if (gCutsceneTrackChannels[owner][index].kind != 2 ||
            gActors[actorIndex].unique_id != gCutsceneTrackChannels[owner][index].index) {
            continue;
        }
        choices = gCutsceneEventSelections[owner][index];
        if (choices[2] != 0xFF) {
            CutsceneLookSelection *selection;
            s32 slot;

            selection = (CutsceneLookSelection *)(((u8 *(*)[30])gCutsceneEvents)[owner][index] + choices[2] * 8);
            slot = selection->index;
            target[0] = gCutsceneTrackStates[owner][slot].x;
            target[1] = gCutsceneTrackStates[owner][slot].y + (f32)selection->height;
            target[2] = gCutsceneTrackStates[owner][slot].z;
            return 0;
        }
        if (choices[1] != 0xFF) {
            CutsceneLookSelection *selection;

            selection = (CutsceneLookSelection *)(((u8 *(*)[30])gCutsceneEvents)[owner][index] + choices[1] * 8);
            if (selection->index == 0) {
                *yaw = gCutsceneTrackStates[owner][index].unk_28;
                *pitch = gCutsceneTrackStates[owner][index].unk_24;
                *roll = gCutsceneTrackStates[owner][index].unk_2C;
                return 1;
            }
            camera = gCameras;
            target[0] = camera->position.x;
            target[1] = camera->position.y + (f32)selection->height;
            target[2] = camera->position.z;
            return 0;
        }
        sentinel = -99999.0f;
        target[0] = sentinel;
        target[1] = sentinel;
        target[2] = sentinel;
        return 0;
    }
    return 0;
}

s32 cutscene_get_actor_tile_angles(f32 *yaw, f32 *pitch, s32 actorIndex, s32 owner) {
    s32 index;

    if (gCutsceneState[owner] != 1) {
        return 0;
    }
    for (index = 0; index < gCutsceneTrackCount[owner]; index++) {
        if (((u16 *)gCutscenePathPointCounts[owner])[index] == 0) {
            continue;
        }
        if (gCutsceneTrackChannels[owner][index].kind != 2 ||
            gActors[actorIndex].unique_id != gCutsceneTrackChannels[owner][index].index) {
            continue;
        }
        yaw[1] = 0.0f;
        pitch[1] = 0.0f;
        yaw[0] = 0.0f;
        pitch[0] = 0.0f;
        if (gCutsceneTrackStates[owner][index].unk_3C != -9999.0f) {
            pitch[0] = gCutsceneTrackStates[owner][index].unk_3C;
            pitch[1] = pitch[0];
        }
        if (gCutsceneTrackStates[owner][index].unk_40 != -9999.0f) {
            yaw[0] = gCutsceneTrackStates[owner][index].unk_40;
            yaw[1] = yaw[0];
        }
        return 1;
    }
    return 0;
}

void cutscene_set_origin(s16 x, s16 y, s16 z, f32 yaw) {
    gCutsceneOriginYaw = yaw;
    gCutsceneOrigin.x = x;
    gCutsceneOrigin.y = y;
    gCutsceneOrigin.z = z;
    gCutsceneOriginSet = 1;
}

void cutscene_save_origin(s16 x, s16 y, s16 z, f32 yaw) {
    gCutsceneSavedOriginYaw = yaw;
    gCutsceneSavedOrigin[0] = x;
    gCutsceneSavedOrigin[1] = y;
    gCutsceneSavedOrigin[2] = z;
}

void cutscene_clear_spawned_actors(s32 owner) {
    gCutsceneSpawnedActorCounts[owner] = 0;
}

void cutscene_clear_enabled_objects(s32 owner) {
    gCutsceneEnabledObjectCounts[owner] = 0;
}

void cutscene_record_spawned_actor(s32 actorIndex, s32 owner) {
    s32 i;

    for (i = 0; i < gCutsceneSpawnedActorCounts[owner]; i++) {
        if (actorIndex == *(owner * 0x19 + gCutsceneSpawnedActorIndices + i)) {
            return;
        }
    }
    *(owner * 0x19 + gCutsceneSpawnedActorIndices + gCutsceneSpawnedActorCounts[owner]) = actorIndex;
    gCutsceneSpawnedActorCounts[owner]++;
}
void actor_set_timed_expression(Actor *, u8, u8, u16, s32);
void *actor_find_by_id(u8);

void cutscene_init_actor_expression(s32 track, s32 owner) {
    Actor *actor;
    Actor *savedActor;
    GameTrackChannel *channel;

    if (*(u16 *)((u8 *)gCutscenePathPointCounts[owner] + (track * 2)) != 0) {
        channel = &gCutsceneTrackChannels[owner][track];
        if (channel->kind == 2) {
            actor = actor_find_by_id(channel->index);
            if (actor != 0) {
                actor->blinkCode[0] = 0;
                actor->blinkCode[1] = 0;
                actor->blinkControl[0] = 0;
                actor->blinkControl[1] = 0;
                actor->unk282 = 0;
                actor->tileOffsets[0] = 0;
                actor->tileOffsets[1] = 0;
                actor->tileOffsets[2] = 0;
                actor->tileOffsets[3] = 0;
                savedActor = actor;
                actor_set_timed_expression(actor, 0, 3, 0xFFFF, 0xA);
                savedActor->expressionPriority = 0;
            }
        }
    }
}
void actor_play_animation(u8 *, u16, f32, f32, f32, f32, s32);
u8 *actor_find_by_spawn_index(s32);
s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);
s32 spawn_find_index_by_id(u8);
void cutscene_record_spawned_actor(s32, s32);

void cutscene_prepare_actor_track(s32 track, s32 owner) {
    Actor *actor;
    s32 spawnIndex;
    s32 actorId;

    if (((u16 *)gCutscenePathPointCounts[owner])[track] != 0) {
        if (gCutsceneTrackChannels[owner][track].kind == 2) {
            actorId = gCutsceneTrackChannels[owner][track].index;
            spawnIndex = spawn_find_index_by_id(actorId);
            if (spawnIndex != -1) {
                actor = (Actor *)actor_find_by_spawn_index(spawnIndex);
                if (actor != NULL) {
                    if (actor->drawType == 3) {
                        if (gCutsceneTrackChannels != &gCutsceneTrackChannels[owner]) {
                            actor->drawType = 4;
                        } else {
                            actor->drawType = 0;
                        }
                    }
                    if (actorId == 1) {
                        actor->movementControl &= ~0x2A;
                    }
                } else if (spawnIndex < gSpawnRecordCount) {
                    actor_spawn(&gSpawnRecords[spawnIndex], spawnIndex, 0, owner, 0);
                    actor = (Actor *)actor_find_by_spawn_index(spawnIndex);
                    if (actor != NULL) {
                        actor_play_animation((u8 *)actor, 0, 0.0f, 0.0f, 0.0f, 0.0f, 1);
                        cutscene_record_spawned_actor(actor - gActors, owner);
                    }
                }
            }
        }
    }
}
void cutscene_move_actor(void *, s32, s32);
void *actor_find_by_id(u8);

void cutscene_move_track_actors(s32 owner) {
    s32 i;
    s32 count;
    u8 *countPtr;
    void *actor;

    countPtr = &gCutsceneTrackCount[owner];
    count = *countPtr;
    for (i = 0; i < count; i++) {
        if (((u16 **)&gCutsceneKeyCounts)[owner][i] == 0 || ((u16 *)gCutscenePathPointCounts[owner])[i] == 0) {
            continue;
        }
        if (gCutsceneTrackChannels[owner][i].kind == 2) {
            actor = actor_find_by_id(gCutsceneTrackChannels[owner][i].index);
            if (actor != NULL) {
                cutscene_move_actor(actor, owner, i);
            }
        }
        count = *countPtr;
    }
}

void cutscene_record_enabled_object(s32 objectId, s32 owner) {
    s32 i;

    for (i = 0; i < gCutsceneEnabledObjectCounts[owner]; i++) {
        if (objectId == gCutsceneEnabledObjectIds[owner][i]) {
            return;
        }
    }
    gCutsceneEnabledObjectIds[owner][gCutsceneEnabledObjectCounts[owner]] = objectId;
    gCutsceneEnabledObjectCounts[owner]++;
}

void cutscene_record_enabled_object(s32, s32);

void cutscene_enable_track_object(s32 track, s32 owner) {
    PlacedObject *object;
    PlacedObject *savedObject;
    GameTrackChannel *channel;

    if (*(u16 *)((u8 *)gCutscenePathPointCounts[owner] + (track * 2)) != 0) {
        channel = &gCutsceneTrackChannels[owner][track];
        if (channel->kind == 3) {
            object = placed_object_find_by_id(channel->index);
            if ((object != 0) && (object->disabled == 1)) {
                savedObject = object;
                cutscene_record_enabled_object(object->objectId, owner);
                savedObject->disabled = 0;
            }
        }
    }
}
void cutscene_enable_track_object(s32, s32);

void cutscene_enable_track_objects(s32 owner) {
    s32 track;
    u8 *trackCount;

    trackCount = &gCutsceneTrackCount[owner];
    track = 0;
    if (*trackCount > 0) {
        do {
            cutscene_enable_track_object(track, owner);
            track++;
        } while (track < *trackCount);
    }
}
void cutscene_restore_disabled_objects(s32 owner) {
    s32 i;
    u8 *count;

    count = &gCutsceneEnabledObjectCounts[owner];
    for (i = 0; i < *count; i++) {
        ((PlacedObject *)placed_object_find_by_id(gCutsceneEnabledObjectIds[owner][i]))->disabled = 1;
    }
}
void cutscene_prepare_actor_track(s32, s32);

void cutscene_prepare_track_actors(s32 owner) {
    s32 track;
    u8 *trackCount;

    if (gCutsceneState[owner] == 1) {
        gCutsceneActorsOnly = 0;
        trackCount = &gCutsceneTrackCount[owner];
        track = 0;
        if ((s32)*trackCount > 0) {
            do {
                cutscene_prepare_actor_track(track, owner);
                cutscene_init_actor_expression(track, owner);
                track += 1;
            } while (track < (s32)*trackCount);
        }
        gCutsceneActorsOnly = 1;
    }
}
void actor_remove(u8 *, s32);

void cutscene_remove_spawned_actors(s32 owner) {
    s32 i;
    s32 count;
    Actor *actor;
    u8 *countp;

    countp = &gCutsceneSpawnedActorCounts[owner];
    count = *countp;
    for (i = 0; i < count; i++) {
        actor = &gActors[*(owner * 0x19 + gCutsceneSpawnedActorIndices + i)];
        if (actor->interaction_state != 0) {
            actor_remove((u8 *)actor, 0);
            count = *countp;
        }
    }
}

void cutscene_run_actor_state_callback(s32 *actor) {
    void (*callback)(void);
    s32 state;

    state = *actor;
    if ((state == 0x1B) || (state == 4)) {
        callback = *(void (**)(void))((u8 *)gActorStateCallbacks + (state * 4));
        if (callback != 0) {
            callback();
        }
    }
}

s32 cutscene_controls_actor(Actor *actor) {
    s32 sceneSlot;
    s32 track;
    s32 parentIndexPlusOne;
    u8 actorId;

    sceneSlot = 0;
    if (actor == NULL) {
        return 0;
    }
    if (actor->interaction_state == 0) {
        return 0;
    }
    if (gCutscenePathPointCounts[sceneSlot] == NULL) {
        return 0;
    }
    if (actor->drawType == 4) {
        sceneSlot = 1;
    }
    parentIndexPlusOne = actor->parentIndexPlusOne;
    if (parentIndexPlusOne != 0) {
        actorId = *(u8 *)((u32)&gActorParentUniqueIdBase + parentIndexPlusOne * 0x32C);
    } else {
        actorId = actor->unique_id;
    }
    for (track = 0; track < gCutsceneTrackCount[sceneSlot]; track++) {
        if ((((u16 *)gCutscenePathPointCounts[sceneSlot])[track] != 0) &&
            (gCutsceneTrackChannels[sceneSlot][track].kind == 2) &&
            (gCutsceneTrackChannels[sceneSlot][track].index == actorId)) {
            if (parentIndexPlusOne == 0) {
                return 1;
            }
            return 2;
        }
    }
    return 0;
}

s32 cutscene_has_object_track(s32 objectIndex, s32 owner) {
    s32 i;

    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        if ((((u16 *)gCutscenePathPointCounts[owner])[i] != 0) &&
            (gCutsceneTrackChannels[owner][i].index == gPlacedObjects[objectIndex].objectId)) {
            return 1;
        }
    }
    return 0;
}
f32 cosf(f32);
f32 sinf(f32);

void cutscene_transform_paths(s32 owner) {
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
    f32 cosYaw;
    f32 sinYaw;
    f32 angle;
    s32 skip;
    GameSpatialPoint *origin;

    for (i = 0; i < gCutsceneTrackCount[owner]; i++) {
        if (((u16 *)gCutscenePathPointCounts[owner])[i] == 0) {
            continue;
        }
        if (gCutsceneTrackChannels[owner][i].kind == 6) {
            if (gCutsceneOriginSet == 0) {
                origin = gCutscenePaths[owner][i];
                cutscene_set_origin(origin->x, origin->y, origin->z, 0.0f);
            }
            if (gCutsceneTrackChannels[owner][i].index == 0) {
                CutsceneTrackActor *character = actor_find_by_id(gCutsceneTrackChannels[owner][i].target);
                if (character == NULL) {
                    return;
                }
                x = character->x;
                y = character->y;
                z = character->z;
            } else if (gCutsceneTrackChannels[owner][i].index == 1) {
                CutsceneTrackProp *prop;

                // RULE-EXCEPTION: once-used copy, the reference loads the id with lb into $v0 at 0x15022CF8 and narrows it with andi into $a0; passing the field directly emits lbu $a0 and scores 838 (frame 0xB0)
                id = gCutsceneTrackChannels[owner][i].target;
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
            origin = gCutscenePaths[owner][i];
            dx = x - origin->x;
            dy = y - origin->y;
            dz = z - origin->z;
            for (j = 0; j < gCutsceneTrackCount[owner]; j++) {
                for (k = 0; k < ((u16 *)gCutscenePathPointCounts[owner])[j]; k++) {
                    gCutscenePaths[owner][j][k].x += dx;
                    gCutscenePaths[owner][j][k].y += dy;
                    gCutscenePaths[owner][j][k].z += dz;
                }
            }
            return;
        }
        if (gCutsceneTrackChannels[owner][i].kind == 7) {
            f32 value;
            CutsceneKey *key;

            value = 0.0f;
            for (j = 0; j < KEY_COUNT(owner, i); j++) {
                key = &KEYS(owner, i)[j];
                if (key->channel == 7) {
                    value = key->value;
                    break;
                }
            }
            if (gCutsceneOriginSet == 0) {
                origin = gCutscenePaths[owner][i];
                cutscene_set_origin(origin->x, origin->y, origin->z, value);
            }
            angle = gCutsceneOriginYaw - value;
            gCutsceneYawOffset = angle;
            origin = gCutscenePaths[owner][i];
            x = origin->x;
            y = origin->y;
            z = origin->z;
            cosYaw = cosf(angle * 0.017453292f);
            sinYaw = sinf(angle * 0.017453292f);
            dy = gCutsceneOrigin.y - y;
            for (j = 0; j < gCutsceneTrackCount[owner]; j++) {
                // RULE-EXCEPTION: loop form, skip resets after k = 0 (move $t4,zero at 0x15023070); a separate skip = 0; before the loop scores 265
                for (k = 0, skip = 0; k < ((u16 *)gCutscenePathPointCounts[owner])[j]; k++) {
                    rx = gCutscenePaths[owner][j][k].x - x;
                    rz = gCutscenePaths[owner][j][k].z - z;
                    nx = rx * cosYaw + rz * sinYaw;
                    // RULE-EXCEPTION: reuse, rz holds the rotated z: the reference computes it into rz's $f12 (0x150230CC) before the first sh at 0x150230E0; a separate nz local is sunk past the stores and scores 7218 (frame 0xB0)
                    rz = -rx * sinYaw + rz * cosYaw;
                    gCutscenePaths[owner][j][k].x = gCutsceneOrigin.x + nx;
                    gCutscenePaths[owner][j][k].y += dy;
                    gCutscenePaths[owner][j][k].z = gCutsceneOrigin.z + rz;
                }
                if (gCutsceneEventCounts[owner][j] != 0 &&
                    ((CutsceneEventHeader *(*)[30])gCutsceneEvents)[owner][j]->unk_20 == 7) {
                    skip = 1;
                }
                if (skip == 0) {
                    for (k = 0; k < KEY_COUNT(owner, j); k++) {
                        key = &KEYS(owner, j)[k];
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

s32 cutscene_find_camera_track(s32 owner, s32 arg1) {
    s32 best;
    s32 bestDist;
    s32 i;
    void **entries;
    void *found;
    s32 dist;
    s32 count;
    void *entry;
    GameTrackChannel *channel;

    count = gCutsceneTrackCount[owner];
    best = -1;
    bestDist = 99999;
    i = 0;
    if (count > 0) {
        entries = (void **)(gCutsceneEvents + owner * 0x78);
        do {
            entry = *entries;
            if (entry != 0) {
                found = 0;
                dist = cutscene_find_event((u32)entry + 0x18, 3, i, &found, 0, 0, 0, 0, 0, 0, owner);
                if (found != 0 && dist < bestDist) {
                    bestDist = dist;
                    best = ((s16 *)found)[1];
                }
            }
            count = gCutsceneTrackCount[owner];
            i++;
            entries++;
        } while (i < count);
    }
    if (best == -1) {
        best = 0;
        i = 0;
        if (count > 0) {
            channel = gCutsceneTrackChannels[owner];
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

void cutscene_clear_text_slots(void) {
    bzero(gCutsceneTextSlots, sizeof(gCutsceneTextSlots));
}

void cutscene_destroy_text_boxes(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (gCutsceneTextSlots[i].owner != 0) {
            text_box_destroy(gCutsceneTextSlots[i].box);
            gCutsceneTextSlots[i].box = NULL;
            gCutsceneTextSlots[i].owner = 0;
        }
    }
}
void cutscene_release_text_slot(TextSlot *slot, s32 destroyNow) {
    if (destroyNow != 0) {
        text_box_destroy(slot->box);
        slot->box = 0;
    } else if (slot->descriptor.count != 0) {
        text_box_request_close(slot->box);
    } else {
        slot->box = 0;
    }
    slot->owner = 0;
}
TextSlot *cutscene_acquire_text_slot(s32 owner, s32 creating) {
    s32 i;
    TextSlot *found;
    TextSlot *slot;

    owner++;
    found = NULL;
    slot = NULL;
    for (i = 0; i < 3; i++) {
        if (gCutsceneTextSlots[i].owner == owner) {
            if (creating != 0 && gCutsceneTextSlots[i].descriptor.count != 0) {
                slot = gCutsceneTextSlots;
                cutscene_release_text_slot(slot, 1);
            } else {
                found = &gCutsceneTextSlots[i];
            }
            break;
        }
        if (gCutsceneTextSlots[i].owner == 0) {
            slot = &gCutsceneTextSlots[i];
            if (creating != 0 && slot->descriptor.count != 0) {
                cutscene_release_text_slot(slot, 1);
            }
            break;
        }
    }
    if (i == 3) {
        slot = gCutsceneTextSlots;
        cutscene_release_text_slot(slot, 1);
    }
    if (found != NULL) {
        return found;
    }
    if (slot != NULL) {
        slot->owner = owner;
    }
    return slot;
}
typedef struct CutscenePlayerExtension {
    f32 unk_0;
    u8 unk_4[0x1C];
    u8 swimFlags;
    u8 unk_21[2];
    u8 doorWalkTimer;
} CutscenePlayerExtension;

void player_play_idle(void);
void *actor_find_by_id(u8);
void air_bubbles_reset(void *, u8 *);

void cutscene_restore_player(s32 owner) {
    Actor *player;
    CutscenePlayerExtension *extension;
    f32 groundY;
    s8 temp_v0_2;

    gActors[0].taskAttributes &= ~0x200;
    if (gCutsceneKeepPlayerState == 0) {
        player = (Actor *)actor_find_by_id(1);
        if (player != 0) {
            gDebugActorIndex = (s8)(player - gActors);
            extension = (CutscenePlayerExtension *)player->extension;
            player->xz_velocity = 0.0f;
            if (extension != 0) {
                extension->unk_0 = 0.0f;
            }
            player->unk_54 = 0.0f;
            player->rootOffsetY = 0;
            player->attackMoveIndexPlusOne = 0;
            if ((-10000.0f != player->waterY) && (player->y_position < player->waterY)) {
                player->in_water = 1;
                player->y_velocity = 0.0f;
                player->gravity = 0.0f;
                if (((player->waterY - 50.0f) < (f32)player->boxFrontY) ||
                    (((CutscenePlayerExtension *)player->extension)->swimFlags & 1)) {
                    player->airUsedTicks = 0;
                    air_bubbles_reset(extension, (u8 *)gActors);
                }
            } else {
                groundY = player->groundY;
                player->in_water = 0;
                player->airUsedTicks = 0;
                player->y_velocity = -4.0f;
                player->y_position = groundY;
                player->fallStartY = groundY;
                player->gravity = 5.0f;
            }
            player->counter3 = 0;
            player->counter5 = 0;
            player->disable_run = 0;
            player->disable_jump = 0;
            player->stunned = 0;
            player->heightAboveGround = player->y_position - player->groundY;
            gActorCurrent = player;
            player_play_idle();
            ((CutscenePlayerExtension *)player->extension)->doorWalkTimer = 0;
            player->unk287 = 0;
            temp_v0_2 = player->unk287;
            player->tileMotion = 0;
            player->unk282 = 0;
            player->unk278 = 0;
            player->unk286 = temp_v0_2;
            player->unk285 = temp_v0_2;
            player->unk284 = temp_v0_2;
        }
    }
}
void actors_update(void);
void actors_scroll_textures(void);
void actor_update_expression(Actor *);
void player_update_idle_state(s32 *);
void actor_update_pose_flags(void *);
s32 cutscene_controls_actor(Actor *);

void cutscene_update_actors(void) {
    Actor *actor = gActors;
    s32 i;

    if (gCutsceneUpdateAllActors[0] != 0) {
        actors_update();
        return;
    }
    for (i = 0; i < 25; i++, actor++) {
        if (actor->interaction_state == 0) {
            continue;
        }
        gDebugActorIndex = i;
        cutscene_run_actor_state_callback((s32 *)actor);
        actor_update_expression(actor);
        if (cutscene_controls_actor(actor) != 0) {
            cutscene_move_actor((u8 *)actor, 0, -1);
            actor_update_pose_flags((u8 *)actor);
            player_update_idle_state((s32 *)actor);
            actor->hasUpdated = 1;
        }
    }
    actors_scroll_textures();
}

/*
 * This unit's .data section from 0x80084070 to 0x800840F8: the last
 * overlay index and adjustment microcode_load loaded, and the ROM ranges it loads
 * for each index (offsets from gGraphicsMicrocodeRomBase).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s8 gGraphicsLoadedMicrocodeIndex = -1;
s8 gGraphicsLoadedMicrocodeOffset = -1;
GraphicsMicrocodeRanges gGraphicsMicrocodeRanges[] = {
    { 0x4560, 0x5A70, 0x10460, 0x10B20 }, { 0x6F80, 0x84B0, 0x111E0, 0x118A0 },
    { 0x5A70, 0x6F80, 0x10B20, 0x111E0 }, { 0x84B0, 0x99E0, 0x118A0, 0x11F60 },
    { 0x99E0, 0xAE80, 0x11F60, 0x12620 }, { 0xC320, 0xD7C0, 0x12CE0, 0x133A0 },
    { 0xAE80, 0xC320, 0x12620, 0x12CE0 }, { 0xD7C0, 0xEC60, 0x133A0, 0x13A60 },
};
