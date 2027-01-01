#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_start.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void game_release_stopped_music(void);
void actor_reset_cull_candidates(void);
void cutscene_clear_pending(void);
void multiplayer_update_flag(s16, s32);
void player_state_init(s16, s16);
void player_reset_health_display(void);
void tasks_init(void);
void task_list_reset_motion(void);
void bots_reset(void);

void game_start_at_level(s16 viewMode, s16 playerMask, s16 level) {
    gLevelStartKind = 2;
    task_list_reset_motion();
    gLevel = gNextLevel = level;
    level_reset_entrances(gLevelEntrances[0]);
    cutscene_clear_pending();
    actor_reset_cull_candidates();
    player_state_init(viewMode, playerMask);
    multiplayer_update_flag(gViewCountsByPlayerState[gPlayerState.viewMode], level);
    player_reset_health_display();
    tasks_init();
    bots_reset();
    game_release_stopped_music();
    gRumbleProbe = 1;
    gRespawnAfterDeath = 0;
    gLoadScreenWhite = 0;
}
void views_init_level_lights_and_planes(s32);
void level_texture_orbit_reset(void);
void collision_set_actor_floor_margin(s32);
void level_load_header(s32);
void collision_load_level(s32);
void collision_build_trees(void);
void level_before_scene_groups_noop(s32);
void placed_object_cache_mesh_pointers(void);
void slingshot_init_band_vertices(void);
void detached_parts_reset(void);
void actor_matrices_alloc(void);
void actor_attachments_reset(void);
void actor_reset_joint_chains(void);
void level_clear_transient_pointers(void);
void cutscene_init_level(s32);
void cutscene_start_pending(void);
void ground_fire_sweeps_reset(void);
void effect_lists_reset(s32);
void effect_run_reset_callbacks(s32);
void fades_reset(void);
void model_morph_cache_reset(void);
void flares_init(s32);
void lights_reset(void);
void zones_setup_lights(void);
void ground_sprites_reset(void);
void model_resources_reset(void);
void effects_init_level(s32);
void level_reset_beach_event_state(s32);
void effects_set_detail(void);
void vertex_effects_reset(void);
void shared_model_reset(void);
void zones_run_init(void);
void text_reset_level_state(void);
void display_list_alloc(void);
void actors_reset(void);
void players_reset_size(void);
void zones_load_pillars(s32);
void action_dialogue_reset(void);
void player_reset_idle_requests(void);
void respawn_load_points(s32);
void player_init_mask_noop(s16);
void scene_groups_load(s32);
void hud_reset(void);
void task_start_level_scripts(void);
void views_init(s32, s32);
void view_prepare_light_direction(s32);
void controllers_schedule_read(void);
void rumble_stop_all(void);
void microcode_load(void);
void level_after_fog_init_noop(void);
void level_before_model_load_noop(s32);
void collision_reset_actor_width_offset(void);
void respawn_play_cutscene(s32, s32);
s32 respawn_find_checkpoint(s32);
void lip_sync_reset(void);
void path_nodes_load(void *);
void task_run_scripts(s32);
s32 level_allows_saving(void);
void save_update_checkpoint(void);
void views_set_clip_planes(s32);
void placed_object_reset_door_groups(void);
void camera_set_snap_frames(void *, s32);
void fog_init_level(s32);
void wipe_start_opening(s32);
void pulse_tracks_reset(void);
void lives_display_create(u8, s32);
void rumble_effect_destroy_all(void);
void menu_reset_on_level_load(void);
s8 player_get_count(void);
void paging_resize_pool(s32);
void framebuffer_fill(s32, s32, s32);
void memory_free_temporary(void);
void sound_init_level(s32);
void sound_reset_filters(void);
void voice_stop_for_level(s32);
void music_start_level(void);
void sky_init_level(s32);
void level_load_model(s32);
void placed_objects_load(s32, s32);
void placed_objects_init(s32);
void cameras_init_level(s32, s32);
void creature_flock_reset(void);
void spawns_load_level(s32);
void zones_load(s32);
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
    level_load_header(gNextLevel);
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
    paging_resize_pool(value);
    gRumbleStopRequested = 0;
    effects_set_detail();
    model_resources_reset();
    gFlareBeamCount = 0;
    gJointTrailPairWatch = 0;
    ground_fire_sweeps_reset();
    gAudioFreeUnusedBanksRequested = 1;
    resource = gLevelEntrances[0];
    slot = respawn_find_checkpoint((s32)&resource);
    if (gMenuScreen == 2) {
        resource = gDemoEntrance;
    }
    gPreviousLevel = gLevel;
    gLevel = gNextLevel;
    lights_reset();
    pulse_tracks_reset();
    gFrameHistoryIndex = 0;
    gFrameHistoryCount = 0;
    gFrameTimeDivisor = 0;
    level_clear_transient_pointers();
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
    collision_set_actor_floor_margin(gLevel);
    rumble_stop_all();
    display_list_alloc();
    actors_reset();
    zones_load(gLevel);
    action_dialogue_reset();
    views_init(gPlayerViewLastIndex, 1);
    shared_model_reset();
    fades_reset();
    level_texture_orbit_reset();
    vertex_effects_reset();
    ground_sprites_reset();
    collision_reset_actor_width_offset();
    player_reset_idle_requests();
    actor_attachments_reset();
    actor_matrices_alloc();
    task_start_level_scripts();
    fog_init_level(gLevel);
    level_after_fog_init_noop();
    level_before_model_load_noop(gLevel);
    level_load_model(gLevel);
    placed_objects_load(gLevel, 1);
    placed_object_cache_mesh_pointers();
    placed_object_reset_door_groups();
    collision_load_level(gLevel);
    collision_build_trees();
    level_before_scene_groups_noop(gLevel);
    scene_groups_load(gLevel);
    placed_objects_init(gLevel);
    cutscene_init_level(gLevel);
    music_start_level();
    sound_init_level(gLevel);
    voice_stop_for_level(gLevel);
    sound_reset_filters();
    controllers_schedule_read();
    effect_lists_reset(1);
    effect_run_reset_callbacks(1);
    respawn_load_points(gLevel);
    spawns_load_level(gLevel);
    cameras_init_level(gLevel, resource);
    players_reset_size();
    views_init_level_lights_and_planes(gLevel);
    views_set_clip_planes(0);
    for (i = 0; i <= gViewLastIndex; i++) {
        camera_set_snap_frames(&gCameras[i], 1);
    }
    level_reset_beach_event_state(gLevel);
    zones_load_pillars(gLevel);
    zones_setup_lights();
    sky_init_level(gLevel);
    if (gLevel == LEVEL_FRONTEND) {
        menu_characters_reset();
    }
    effects_init_level(gLevel);
    flares_init(gLevel);
    path_nodes_load((void *)gLevel);
    model_morph_cache_reset();
    view_prepare_light_direction(0);
    lip_sync_reset();
    gFrameTicks = 2;
    text_reset_level_state();
    actor_reset_joint_chains();
    player_init_mask_noop(gPlayerMask);
    creature_flock_reset();
    detached_parts_reset();
    slingshot_init_band_vertices();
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
    menu_reset_on_level_load();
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
    microcode_load();
    for (i = 0; i < 25; i++) {
        if ((gActors[i].interaction_state != 0) && (gActors[i].playerIndex != 0xFF)) {
            zone_check_actor(&gActors[i]);
        }
    }
    if ((gRespawnAfterDeath != 0) && (gLevel != LEVEL_WFRONTEND_HELL)) {
        gRespawnAfterDeath = 0;
        lives_display_create(0xFF, 1);
    }
    save_update_checkpoint();
    gNextLevel = gLevel;
    rumble_effect_destroy_all();
}

void level_clear_transient_pointers(void) {
    s32 i;

    gVisibilityTriangleMarks = 0;
    gTriggerVolumes = NULL;
    gFlares = NULL;
    for (i = 0; i < 2; i++) {
        gMotionTrails[i] = NULL;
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
    gCutsceneAssumeWatched = 0;
    cutscene_reset_slot(0);
    cutscene_reset_slot(1);
    gCutsceneOriginSet = 0;
    for (i = 0; i < 3; i++) {
        gCutsceneTextSlots[i].owner = 0;
        gCutsceneTextSlots[i].descriptor.count = 0;
    }
    gCutsceneSkipSky = 0;
    gSkyUseDarkFill = 0;
    gCutsceneBlockPause = 0;
}

void cutscene_start(s32, s32, s32, s32, s32);

void cutscene_start_pending(void) {
    s32 index = gPendingCutscene - 1;

    if (gPendingCutscene != 0) {
        if (gCutscenePendingFreshStart == 0) {
            gCutsceneState[0] = 2;
        }
        gPendingCutscene = 0;
        cutscene_start(gLevel, index, 0, gCutsceneSetupIndex, gCutsceneSetupArgument);
    }
}
