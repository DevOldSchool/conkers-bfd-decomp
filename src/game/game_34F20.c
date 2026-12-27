#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_34F20.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void func_15000090(void);
void func_15005270(void);
void cutscene_clear_pending(void);
void multiplayer_update_flag(s16, s32);
void player_state_init(s16, s16);
void player_reset_health_display(void);
void tasks_init(void);
void func_1503FB08(void);
void bots_reset(void);

void game_start_at_level(s16 arg0, s16 arg1, s16 arg2) {
    gLevelStartKind = 2;
    func_1503FB08();
    gLevel = gNextLevel = arg2;
    level_reset_entrances(gLevelEntrances[0]);
    cutscene_clear_pending();
    func_15005270();
    player_state_init(arg0, arg1);
    multiplayer_update_flag(D_80087280[gPlayerState.unk_00], arg2);
    player_reset_health_display();
    tasks_init();
    bots_reset();
    func_15000090();
    gRumbleProbe = 1;
    gRespawnAfterDeath = 0;
    gLoadScreenWhite = 0;
}
void func_150006E0(s32);
void func_15000AC0(void);
void func_15002F40(s32);
void func_15002FB4(s32);
void func_15003668(s32);
void func_150038A0(void);
void func_150039B0(s32);
void func_15004574(void);
void func_15004D50(void);
void func_15004E00(void);
void func_15004E80(void);
void func_15004F00(void);
void func_15004F10(void);
void func_150081E4(void);
void cutscene_init_level(s32);
void cutscene_start_pending(void);
void func_15008840(void);
void effect_lists_reset(s32);
void func_15008930(s32);
void fades_reset(void);
void func_15008DD0(void);
void func_15009150(s32);
void lights_reset(void);
void func_150092DC(void);
void func_1500BE68(void);
void model_resources_reset(void);
void effects_init_level(s32);
void func_1500E70C(s32);
void effects_set_detail(void);
void func_15012780(void);
void shared_model_reset(void);
void zones_run_init(void);
void func_15015910(void);
void display_list_alloc(void);
void actors_reset(void);
void func_15016370(void);
void zones_load_pillars(s32);
void func_15016500(void);
void func_15016670(void);
void respawn_load_points(s32);
void func_1501748C(s16);
void func_15017578(s32);
void hud_reset(void);
void task_start_level_scripts(void);
void views_init(s32, s32);
void func_1501B640(s32);
void controllers_schedule_read(void);
void func_1501C53C(void);
void func_1501CC3C(void);
void func_1502AAF0(void);
void func_1502AAF8(s32);
void func_15044370(void);
void respawn_play_cutscene(s32, s32);
s32 respawn_find_checkpoint(s32);
void func_15080200(void);
void func_15085B70(void *);
void task_run_scripts(s32);
s32 level_allows_saving(void);
void save_update_checkpoint(void);
void func_1510B070(s32);
void func_1511F980(void);
void func_15125690(void *, s32);
void fog_init_level(s32);
void wipe_start_opening(s32);
void func_15187F90(void);
void func_151BF340(u8, s32);
void rumble_effect_destroy_all(void);
void func_151E562C(void);
s8 player_get_count(void);
void func_100014C4(s32);
void framebuffer_fill(s32, s32, s32);
void memory_free_temporary(void);
void func_1000F248(s32);
void func_10011FEC(void);
void func_100125CC(s32);
void func_150000B0(void);
void func_15000AD0(s32);
void func_150031EC(s32);
void func_150039E0(s32, s32);
void func_150045C4(s32);
void cameras_init_level(s32, s32);
void func_1500C1E0(void);
void func_150169A0(s32);
void func_15017930(s32);
void player_set_stat(s16, s16, s32);
void zone_check_actor(void *);
void menu_characters_reset(void);

void level_load(void) {
    s32 i;
    s32 resource;
    s32 slot;
    s32 value;
    s32 j;
    s32 count;

    if (gLevelStartKind == 0) {
        gLevelStartKind = 1;
    }
    memory_free_temporary();
    func_15002FB4(gNextLevel);
    switch (gNextLevel) {
    case LEVEL_WMP_HEIST:
    case LEVEL_WMP_TANK:
    case LEVEL_WMP_BEACH:
    case LEVEL_WMP_MAIN_WAR:
    case LEVEL_WMP_BEACH_WAR:
    case LEVEL_WMP_VOLCANO_RACE:
    case LEVEL_WMP_TUNNELS:
    case LEVEL_WMP_RAPTOR:
        value = 0x103;
        if (gNextLevel == LEVEL_WMP_TANK) {
            value = 0xF3;
        }
        if (gNextLevel == LEVEL_WMP_VOLCANO_RACE) {
            value -= 8;
        }
        if (gNextLevel == LEVEL_WMP_RAPTOR) {
            value -= 8;
        }
        if (gNextLevel == LEVEL_WMP_TUNNELS) {
            value += 8;
        }
        break;
    case LEVEL_W2_HARBOUR:
        value = 0xEB;
        if (!(gTaskDoneBits[TASK_BEACH_ASSAULT >> 3] & (1 << (TASK_BEACH_ASSAULT & 7)))) {
            value = gSceneHeader->unk_11 + 0xEB;
        }
        break;
    default:
        value = gSceneHeader->unk_11 + 0xEB;
        break;
    }
    func_100014C4(value);
    gRumbleStopRequested = 0;
    effects_set_detail();
    model_resources_reset();
    D_800DC9F0 = 0;
    D_800E0920 = 0;
    func_15008840();
    D_8003E384 = 1;
    resource = gLevelEntrances[0];
    slot = respawn_find_checkpoint((s32)&resource);
    if (gMenuScreen == 2) {
        resource = gDemoEntrance;
    }
    gPreviousLevel = gLevel;
    gLevel = gNextLevel;
    lights_reset();
    func_15187F90();
    D_800BE619 = 0;
    D_800BE61A = 0;
    gFrameTimeDivisor = 0;
    func_150081E4();
    if (gLoadScreenWhite != 0) {
        framebuffer_fill(0xFF, 0xFF, 0xFF);
        gLoadScreenWhite = 0;
    } else {
        framebuffer_fill(0, 0, 0);
    }
    if ((gMultiplayer == 0) && !(gTaskDoneBits[TASK_THE_TABLE_PROBLEM >> 3] & (1 << (TASK_THE_TABLE_PROBLEM & 7)))) {
        gHealthPiecesTarget = gHealthPiecesShown = 3;
        player_set_stat(0, 5, 3);
    }
    func_15002F40(gLevel);
    func_1501C53C();
    display_list_alloc();
    actors_reset();
    func_15017930(gLevel);
    func_15016500();
    views_init(D_800BE9E8, 1);
    shared_model_reset();
    fades_reset();
    func_15000AC0();
    func_15012780();
    func_1500BE68();
    func_15044370();
    func_15016670();
    func_15004F00();
    func_15004E80();
    task_start_level_scripts();
    fog_init_level(gLevel);
    func_1502AAF0();
    func_1502AAF8(gLevel);
    func_150031EC(gLevel);
    func_150039E0(gLevel, 1);
    func_15004574();
    func_1511F980();
    func_15003668(gLevel);
    func_150038A0();
    func_150039B0(gLevel);
    func_15017578(gLevel);
    func_150045C4(gLevel);
    cutscene_init_level(gLevel);
    func_150000B0();
    func_1000F248(gLevel);
    func_100125CC(gLevel);
    func_10011FEC();
    controllers_schedule_read();
    effect_lists_reset(1);
    func_15008930(1);
    respawn_load_points(gLevel);
    func_150169A0(gLevel);
    cameras_init_level(gLevel, resource);
    func_15016370();
    func_150006E0(gLevel);
    func_1510B070(0);
    for (i = 0; i <= gViewLastIndex; i++) {
        func_15125690(&gCameras[i], 1);
    }
    func_1500E70C(gLevel);
    zones_load_pillars(gLevel);
    func_150092DC();
    func_15000AD0(gLevel);
    if (gLevel == LEVEL_FRONTEND) {
        menu_characters_reset();
    }
    effects_init_level(gLevel);
    func_15009150(gLevel);
    func_15085B70((void *)gLevel);
    func_15008DD0();
    func_1501B640(0);
    func_15080200();
    gFrameTicks = 2;
    func_15015910();
    func_15004F10();
    func_1501748C(gPlayerMask);
    func_1500C1E0();
    func_15004E00();
    func_15004D50();
    cutscene_start_pending();
    if (gMultiplayer == 0) {
        player_set_stat(0, 9, gStoryScore);
    }
    if (level_allows_saving() != 0) {
        gCheckpointEntrance = resource & 0xFF;
    }
    gSavePending = 1;
    task_run_scripts(4);
    task_run_scripts(1);
    zones_run_init();
    if (slot != 0) {
        respawn_play_cutscene(resource, slot - 1);
    }
    func_151E562C();
    if ((gWipeOpenOnLoad != 0) || (gWipeOpenControl == 2)) {
        s32 enabled = 1;

        if ((gCutsceneState[0] == 1) || (gWipeOpenControl == 1)) {
            enabled = 0;
        }
        if (enabled) {
            count = player_get_count();
            for (j = 0; j < count; j++) {
                wipe_start_opening(j);
            }
        }
        gWipeOpenOnLoad = 0;
    }
    hud_reset();
    func_1501CC3C();
    for (i = 0; i < 25; i++) {
        if ((gActors[i].interaction_state != 0) && (gActors[i].playerIndex != 0xFF)) {
            zone_check_actor(&gActors[i]);
        }
    }
    if ((gRespawnAfterDeath != 0) && (gLevel != LEVEL_WFRONTEND_HELL)) {
        gRespawnAfterDeath = 0;
        func_151BF340(0xFF, 1);
    }
    save_update_checkpoint();
    gNextLevel = gLevel;
    rumble_effect_destroy_all();
}

void func_150081E4(void) {
    s32 i;

    D_800D3668 = 0;
    D_800CBE00 = NULL;
    gFlares = NULL;
    for (i = 0; i < 2; i++) {
        D_800DF7C8[i] = NULL;
    }
    gFallingHealthPieces = NULL;
    gAirGauge.displayList = 0;
}

void cutscene_clear_pending(void) {
    gPendingCutscene = 0;
    gCutsceneSkipState = 0;
}
void cutscene_reset_slot(s32);

void cutscene_init_level(s32 level) {
    s32 i;

    gCutsceneActorsOnly = 0;
    gCutsceneIsGeneric = 0;
    D_800C3670 = 0;
    cutscene_reset_slot(0);
    cutscene_reset_slot(1);
    D_800C3663 = 0;
    for (i = 0; i < 3; i++) {
        D_800C3CA0[i].owner = 0;
        D_800C3CA0[i].descriptor.count = 0;
    }
    D_800C3681 = 0;
    D_800C3682 = 0;
    D_800C3683 = 0;
}

void cutscene_start(s32, s32, s32, s32, s32);

void cutscene_start_pending(void) {
    s32 index = gPendingCutscene - 1;

    if (gPendingCutscene != 0) {
        if (D_800C35C5 == 0) {
            gCutsceneState[0] = 2;
        }
        gPendingCutscene = 0;
        cutscene_start(gLevel, index, 0, D_800C3C90, D_800C3C94);
    }
}
