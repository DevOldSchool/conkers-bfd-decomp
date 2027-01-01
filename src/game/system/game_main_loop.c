#include "types.h"
#include <PR/os_cont.h>
#include <PR/os_message.h>
#include "game_functions.h"
#define F3DEX_GBI_2
#include "game_render_view.h"
#include <PR/gbi.h>
#include "game_view.h"
#include "game_main_loop.h"
#include "activity_ids.h"

/*
 * Reviewed source unit: src/game/system/game_main_loop.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

/* hoist-externs: leave, with globals.h in view IDO moves this unit's static locals (D_800BE5E8 and
 * others) to lower .bss offsets and .bss shrinks from 0x40 to 0x30 bytes. Its globals come from
 * game_main_loop.h, which declares gFrameStepTicks before most of them: with fewer than eight declarations
 * between that one and the static locals, the same static locals move. */

void paging_reset_for_level(void);
void display_list_write_header(void);
void menu_text_reset(void);
s32 game_update_message(void);
s32 eeprom_write_poll(s32);
/* Defined here; frame_update_time_step's statics follow it: docs/evidence/data-layout/game_unit_defined_globals.md. */
u8 gFrameStepTicks;

OSContPad **controller_read(void);

void game_run_level(void) {
    paging_reset_for_level();
    display_list_write_header();
    menu_text_reset();
    gFrameStepTicks = 1;
    gPlayersOutMask = 0;
    gPlayersOutFading = 0;
    *(s32 *)gPlayersOutAlpha = 0;
    gRaceCameraUpdatePending = 0;
    if (game_update_message() != 0) {
        do {
        } while (game_update_message() != 0);
    }
    gSchedulerLockupCountdownPaused = 1;
    gSchedulerLockupCountdown = 0xDAC;
    gPlayerControllers = controller_read();
    if (eeprom_write_poll(1) != 0) {
        do {
        } while (eeprom_write_poll(1) != 0);
    }
}
s32 osRecvMesg(OSMesgQueue *, OSMesg *, s32);
void flare_sample_depth(void);
void flare_beams_sample_depth(void);
void memory_free(s32);
void menu_update(void);
void views_apply_field_of_view(void);
void views_apply_clip_planes(void);
void game_begin_frame(void);
s32 level_update(void);
Gfx *render_set_color_image(Gfx *);
void point_lights_reset_views(void);
void effect_update_all(void);
void view_begin_frame(s16);
Gfx *view_draw_level(Gfx *, s16);
Gfx *view_begin_lighting(Gfx *, s32);
Gfx *view_draw_scene(Gfx *, s16);
void game_update_overlays(void);
Gfx *screen_draw_overlays(Gfx *);
Gfx *view_draw_front(Gfx *, s32);
Gfx *view_draw_fades(Gfx *, s32);
Gfx *screen_draw_hud(Gfx *);
void *menu_draw(void *);
Gfx *hud_draw_queued_layouts(Gfx *);
void actors_hide_joints(void);
void actor_matrices_to_fixed(void);
void motion_trails_limit_actor_step(s32);
void model_update_release_timers(void);
void cameras_update_snap_frames(void);
void rom_wait_reads(void);
void flat_asset_release_unused(void);
void placed_object_free_vertices(void);
void ground_sprites_unpack_textures(void);
void display_list_submit(s32, s32);
void music_set_paused(s32);
void sound_set_paused(s32);
s32 func_151F2CDC(void);
void func_151F2BE8(void);
void func_151F2C4C(void);

s32 game_update_message(void) {
    s16 *message;
    s16 i;

    message = NULL;
    osRecvMesg(&gGameQueue, (OSMesg *)&message, 1);
    gSchedulerLockupCountdownPaused = 0;
    gSchedulerLockupCountdown = 0x320;
    switch (*message) {
    case 2:
        flare_sample_depth();
        if (gFlareBeamCount != 0) {
            flare_beams_sample_depth();
        }
        gPendingFrames--;
        if (gLevelChange != 0 && gPendingFrames == 0) {
            memory_free((s32)gDisplayLists[0]);
            memory_free((s32)gDisplayListBuffer1);
            gDisplayLists[0] = 0;
            return 0;
        }
        break;
    case 1:
        if (gLevelChange == 0) {
            menu_update();
            if (gLevelChange == 0) {
                if (gViewHeaderPending != 0) {
                    display_list_write_header();
                    gViewHeaderPending = 0;
                }
                if (gViewFieldOfViewPending != 0) {
                    views_apply_field_of_view();
                }
                if (gViewClipPlanesPending != 0) {
                    views_apply_clip_planes();
                }
                game_begin_frame();
                if (gPaused != 0 || level_update() != 0) {
                    gDisplayListHead = render_set_color_image(gDisplayListHead);
                    point_lights_reset_views();
                    effect_update_all();
                    for (i = 0; i <= gViewLastIndex; i++) {
                        gViewCurrent = gViewOrder[i];
                        view_begin_frame(gViewCurrent);
                        gDisplayListHead = view_draw_level(gDisplayListHead, gViewCurrent);
                    }
                    if (gGraphicsStartWithPrimary == 0) {
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xE1000000; command->words.w1 = (u32)gGraphicsPrimaryData;
                            command = gDisplayListHead++; command->words.w0 = 0xDD0007FF; command->words.w1 = (u32)gGraphicsPrimaryText; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xD9C2F9FA; command->words.w1 = 0; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x220005; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xDC08000A; command->words.w1 = (u32)&gViewLookAt[gFrameBufferIndex].l[0]; }
                        { Gfx *command = gDisplayListHead++; command->words.w0 = 0xDC08060A; command->words.w1 = (u32)&gViewLookAt[gFrameBufferIndex].l[1]; }
                    }
                    {
                        Gfx *saved;

                        for (i = 0; i <= gViewLastIndex; i++) {
                            saved = gDisplayListHead;
                            gViewCurrent = gViewOrder[i];
                            gDisplayListHead = view_begin_lighting(gDisplayListHead, gViewCurrent);
                            gDisplayListHead = view_draw_scene(gDisplayListHead, gViewCurrent);
                            if ((gDisplayListLimit < gDisplayListHead - gDisplayLists[gFrameBufferIndex]) ? 1 : 0) {
                                gDisplayListHead = saved;
                            }
                        }
                        gViewCurrent = 0;
                        game_update_overlays();
                        gDisplayListHead = screen_draw_overlays(gDisplayListHead);
                        for (i = 0; i <= gViewLastIndex; i++) {
                            gViewCurrent = gViewOrder[i];
                            gDisplayListHead = view_begin_lighting(gDisplayListHead, gViewCurrent);
                            gDisplayListHead = view_draw_front(gDisplayListHead, gViewCurrent);
                            if (gPaused == 0 && gViewLastIndex > 0) {
                                gDisplayListHead = view_draw_fades(gDisplayListHead, gViewCurrent);
                            }
                        }
                        gDisplayListHead = screen_draw_hud(gDisplayListHead);
                        if (gPaused == 0 && gViewLastIndex == 0) {
                            for (i = 0; i <= gViewLastIndex; i++) {
                                gViewCurrent = gViewOrder[i];
                                gDisplayListHead = view_draw_fades(gDisplayListHead, gViewCurrent);
                            }
                        }
                        gDisplayListHead = menu_draw(gDisplayListHead);
                        gDisplayListHead = hud_draw_queued_layouts(gDisplayListHead);
                    }
                    actors_hide_joints();
                    actor_matrices_to_fixed();
                    motion_trails_limit_actor_step(0);
                    model_update_release_timers();
                    cameras_update_snap_frames();
                    { Gfx *command = gDisplayListHead++; command->words.w0 = 0xE9000000; command->words.w1 = 0; }
                    { Gfx *command = gDisplayListHead++; command->words.w0 = 0xDF000000; command->words.w1 = 0; }
                    rom_wait_reads();
                    flat_asset_release_unused();
                    placed_object_free_vertices();
                    ground_sprites_unpack_textures();
                    display_list_submit(0, 1);
                    gLevelStartKind = 0;
                    if (gPaused != 0) {
                        gPauseEndFrames = 2;
                    } else if (gPauseEndFrames > 0) {
                        gPauseEndFrames--;
                    }
                    if (gPaused != gPauseRequested) {
                        gPaused = gPauseRequested;
                        if (gPaused != 0) {
                            music_set_paused(1);
                            sound_set_paused(1);
                            if (func_151F2CDC() != 0) {
                                func_151F2BE8();
                            }
                        } else {
                            music_set_paused(0);
                            sound_set_paused(0);
                            if (func_151F2CDC() != 0) {
                                func_151F2C4C();
                            }
                        }
                    }
                }
            }
        }
        break;
    case 4:
        while (eeprom_write_poll(1) != 0) {
        }
        for (;;) {
        }
    }
    return 1;
}

void zone_update_all(s32);
void actors_update_visibility(void);
void actor_after_visibility_noop(void);
void cutscene_update_actors(void);
void actors_update(void);
void players_store_health(s16);
void players_update_size(void);
void player_update_deaths(void);

void level_update_actors(void) {
    zone_update_all(gFrameTicks);
    actors_update_visibility();
    actor_after_visibility_noop();
    if (gPaused == 0) {
        if (gCutsceneState[0] == 1) {
            cutscene_update_actors();
        } else {
            actors_update();
        }
        players_store_health(gPlayerMask);
    }
    players_update_size();
    player_update_deaths();
}
s32 effect_draw_layer(s32, s32, s16, s32);
union LevelDisplayCommand;
union LevelDisplayCommand *level_draw_second_callback();
union LevelDisplayCommand *level_draw_first_callback();
void ground_sprites_draw(s32 *, s32);

s32 view_draw_above_water(s32 gdl, s16 view) {
    if (gMultiplayer == 0) {
        ground_sprites_draw(&gdl, 1);
    }
    gdl = effect_draw_layer(gdl, 0, view, 0);
    gdl = effect_draw_layer(gdl, 0, view, 1);
    return (s32)level_draw_first_callback(gdl, gLevel, view);
}

s32 view_draw_second_level_pass(s32 gdl, s16 view) {
    s32 value;

    value = (s32) level_draw_second_callback(gdl, gLevel, view);
    gdl = value;
    value = effect_draw_layer(value, 1, view, 0);
    gdl = value;
    gdl = effect_draw_layer(value, 1, view, 1);
    ground_sprites_draw(&gdl, 2);
    return gdl;
}
s32 fade_is_finished(s32);
void fade_update(s32);
/* Both callers load a0 before the jal (view_begin_frame: or a0,s0,zero; level_load:
 * or a0,zero,zero) although the definition in view_light_direction.c ignores it. */
void view_prepare_light_direction(s32);
void view_begin_frame(s16 view) {
    Camera *camera;

    camera = &gCameras[view];
    gLastActivity = ACTIVITY_MAIN_UPDATE;
    if ((fade_is_finished(view) == 0) && (gPaused == 0)) {
        fade_update(view);
    }
    view_prepare_light_direction(view);
    gViewValueByPitchSign = (camera->pitch < 0.0f) ? -0x3E8 : 0x1388;
    player_update_warp(view);
    gLastActivity = 0;
}
void frame_update_time_step(void);
void rumble_update(void);
void controllers_schedule_read(void);
void actor_matrices_begin_frame(void);
void sound_update_listeners(void);
void sound_update_filter(void);
void random_set_seed(s32);
void music_update(f32, f32, f32);
OSContPad **controller_read(void);
void effect_send_event_to_all(s32, u8);

void game_begin_frame(void) {
    gDisplayListHead = gDisplayListStarts[gFrameBufferIndex];
    gPlayerControllers = controller_read();
    frame_update_time_step();
    if ((gPauseRequested != 0) && (gPaused == 0)) {
        effect_send_event_to_all(0, 0x47);
    }
    rumble_update();
    controllers_schedule_read();
    actor_matrices_begin_frame();
    music_update(gCameras->focus.x,
                  gCameras->focus.y,
                  gCameras->focus.z);
    sound_update_listeners();
    if (gMenuScreen == 2) {
        random_set_seed(0x81280783);
    }
    sound_update_filter();
}
void placed_object_reset_texture_binding_count(void);
void memory_age_blocks(void);
void actor_reflections_reset(void);
void view_update_projections(void);
void placed_objects_mark_updates(void);
void placed_object_dispatch_contacts(void);
void trigger_volumes_update(void);
void race_update_cameras(void);
void camera_update_all(void);
void actors_update_late(void);
void level_after_scenery_noop(void);
void effect_call_frame_callbacks(void);
void effect_call_second_callbacks(void);
void actor_prepare_all_for_draw(void);
void zones_queue_reflections(void);
void placed_objects_build_draw_matrices(void);
void actor_update_ground_shadows(void);
void placed_objects_update_shadows(void);
void actor_process_shot_requests(void);
void creature_flock_update_models(void);
void effect_call_first_callbacks(void);
void vertex_effects_update(void);
void wipes_update(void);
void view_flashes_update(void);
void screen_flash_update(void);
void actor_queue_water_reflections(void);
void level_after_reflection_queue_noop(void);
void event_scripts_update(s32);
void task_run_scripts(s32);
void cutscene_update(s32);
void collision_select_layer(s32);
void placed_objects_update(s32);
void cutscene_update_paths(s32);
void cutscene_apply_tracks(s32);
void cutscene_check_end(s32);
void view_update_leaf(s32);
void view_multiply_matrices(s32);
void placed_object_update_visibility(s32);
void frame_buffer_index_noop(s32);
void motion_trails_update(s32);
void fog_update_sky_color(s32);
void cutscene_run_events(s32, s32);
void level_update_scenery(s32, s32);

s32 level_update(void) {
    s32 index;
    u8 byteIndex;

    placed_object_reset_texture_binding_count();
    event_scripts_update(0);
    task_run_scripts(2);
    gAmbientLightPriority = 0;
    memory_age_blocks();
    cutscene_update(0);
    actor_reflections_reset();
    view_update_projections();
    collision_select_layer(0);
    placed_objects_mark_updates();
    if (gPaused == 0) {
        placed_objects_update(1);
    }
    if (gPaused == 0) {
        placed_object_dispatch_contacts();
    }
    trigger_volumes_update();
    level_update_actors();
    cutscene_run_events(1, 0);
    cutscene_update_paths(0);
    cutscene_run_events(0, 0);
    cutscene_apply_tracks(0);
    cutscene_check_end(0);
    if (gRaceCameraUpdatePending != 0) {
        race_update_cameras();
    }
    camera_update_all();
    actors_update_late();
    collision_select_layer(0);
    for (index = 0; gViewLastIndex >= index; index++) {
        view_update_leaf(index);
    }
    view_update_projections();
    for (byteIndex = 0; gViewLastIndex >= byteIndex; byteIndex++) {
        view_multiply_matrices(byteIndex);
    }
    placed_object_update_visibility(0);
    level_update_scenery(gLevel, 0);
    level_after_scenery_noop();
    frame_buffer_index_noop(gFrameBufferIndex);
    motion_trails_update(0);
    if (gPaused == 0) {
        effect_call_frame_callbacks();
        effect_call_second_callbacks();
    }
    actor_prepare_all_for_draw();
    if (gMultiplayer == 0) {
        zones_queue_reflections();
    }
    placed_objects_build_draw_matrices();
    motion_trails_update(1);
    fog_update_sky_color(gLevel);
    actor_update_ground_shadows();
    placed_objects_update_shadows();
    if (gActorShotRequestsPending != 0) {
        actor_process_shot_requests();
    }
    if (gPaused == 0) {
        creature_flock_update_models();
        effect_call_first_callbacks();
        vertex_effects_update();
    }
    if (gPaused == 0) {
        wipes_update();
    }
    view_flashes_update();
    screen_flash_update();
    actor_queue_water_reflections();
    level_after_reflection_queue_noop();
    for (index = 0; index < 508; index++) {
        gGamePageTable[index][1]++;
    }
    return 1;
}
void effect_call_init_callbacks(void);
void model_tick_morph_cache(void);
void hud_update(void);

void game_update_overlays(void) {
    if (gPaused == 0) {
        effect_call_init_callbacks();
    }
    model_tick_morph_cache();
    if (gMultiplayer == 0) {
        hud_update();
    }
}
void view_update_scale(s32);
Gfx *level_draw(Gfx *, s16);
s32 sky_draw_view(s32, s32);
Gfx *view_begin_lighting(Gfx *, s32);
void *view_set_scissor(void *, s16, s32, s32, s32, s32);

Gfx *view_draw_level(Gfx *dl, s16 viewport) {
    view_update_scale(viewport);
    { Gfx *command = dl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[viewport].viewports[gFrameBufferIndex]; }
    dl = view_set_scissor(dl, viewport, 0, 0, 0, 0);
    if (gPaused != 0) {
        return dl;
    }
    if (gViewDrawDisabled != 0) {
        return dl;
    }
    dl = (Gfx *)sky_draw_view((s32)dl, gLevel);
    if ((fade_is_opaque(viewport) != 0) || (gPlayersOutMask & (1 << viewport))) {
        return dl;
    }
    return level_draw(view_begin_lighting(dl, viewport), viewport);
}
Gfx *view_load_matrices(Gfx *, s32);
Gfx *placed_object_draw_all(Gfx *, s32, s16);
Gfx *motion_trail_draw(Gfx *);
void *shadow_draw_all(s32, s32);
s32 actor_draw_all(void *, s32, s16);
Gfx *actor_draw_queued_models(s32, s32);
Gfx *motion_trails_draw(Gfx *, s32, s16);

Gfx *view_draw_scene(Gfx *dl, s16 view) {
    Camera *camera = &gCameras[view];

    if (gPaused != 0) {
        return dl;
    }
    if (gViewDrawDisabled != 0) {
        return dl;
    }
    if ((fade_is_opaque(view) != 0) || (gPlayersOutMask & (1 << view))) {
        return dl;
    }
    if (gViewLastIndex > 0) {
        dl = view_begin_lighting(view_load_matrices(dl, view), view);
        view_update_scale(view);
        { Gfx *command = dl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[view].viewports[gFrameBufferIndex]; }
        dl = view_set_scissor(dl, view, 0, 0, 0, 0);
    }
    dl = placed_object_draw_all(dl, 1, view);
    if (gMotionTrailMode == 2) {
        dl = motion_trail_draw(dl);
    }
    dl = actor_draw_queued_models(actor_draw_all(view_set_scissor(shadow_draw_all(effect_draw_layer(effect_draw_layer((s32)dl, 6, view, 0), 6, view, 1), view), view, 0, 0, 0, 0), 1, view), view);
    { Gfx *command = dl++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
    if (camera->specialFlags & 1) {
        dl = (Gfx *)view_draw_second_level_pass(
            (s32)placed_object_draw_all((Gfx *)view_draw_above_water((s32)dl, view), 0, view), view);
    } else {
        dl = (Gfx *)view_draw_above_water(
            (s32)placed_object_draw_all((Gfx *)view_draw_second_level_pass((s32)dl, view), 0, view), view);
    }
    return (Gfx *)effect_draw_layer(effect_draw_layer(actor_draw_all(motion_trails_draw(motion_trails_draw(dl, 0,
            view), 1, view), 2, view), 2, view, 0), 2, view, 1);
}

/* u32, not the SDK macro's unsigned int: IDO folds the constant fields below, as the reference does, only with the u32 form. */
#undef _SHIFTL
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))

Gfx *framebuffer_draw_copy(Gfx *, u16 *, s32, s32);
void framebuffer_blur(void *);
Gfx *render_set_color_image(Gfx *);
Gfx *flares_draw(Gfx *, s32);
Gfx *white_overlay_draw(Gfx *);
Gfx *cutscene_draw_closing_bands(Gfx *);
Gfx *screen_flash_draw(Gfx *);
Gfx *hud_draw_in_play(Gfx *);
void *sprite_draw_end(void *);

Gfx *screen_draw_overlays(Gfx *gdl) {
    /* The unit's .data byte at 0x80082F90 (evidence: docs/evidence/data-layout/game_unit_data.md). */
    static s8 sPauseBlurStage = 0;

    if (gMotionTrailMode == 1) {
        gdl = motion_trail_draw(gdl);
    }
    if (gViewLastIndex != 0) {
        gViewCurrent = gViewLastIndex + 1;
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[gViewCurrent].viewports[0]; }
    } else {
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews->viewports[0]; }
    }
    gdl = view_set_scissor(gdl, 0xFF, 0, 0, 0, 0);
    if (gPaused != 0) {
        if (sPauseBlurStage == 0) {
            { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(gScreenWidth - 1, 0, 12); command->words.w1 = (u32)gDepthBuffer; }
            { Gfx *command = gdl++; command->words.w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)0 * 4.0f), 12, 12) | _SHIFTL((s32)((f32)0 * 4.0f), 0, 12); command->words.w1 = _SHIFTL(0, 24, 2) | _SHIFTL((s32)((f32)gScreenWidth * 4.0f), 12, 12) | _SHIFTL((s32)((f32)gScreenHeight * 4.0f), 0, 12); }
            gdl = render_set_color_image(framebuffer_draw_copy(gdl, gFrameBuffers[1 - gFrameBufferIndex], 0, 1));
            sPauseBlurStage = 1;
        } else if (sPauseBlurStage < 5) {
            sPauseBlurStage++;
            framebuffer_blur(gDepthBuffer);
        }
        gdl = framebuffer_draw_copy(gdl, gDepthBuffer, 0, 1);
    } else {
        sPauseBlurStage = 0;
    }
    if (fade_is_opaque(0) == 0) {
        gdl = cutscene_draw_closing_bands(white_overlay_draw(flares_draw(gdl, gLevel)));
    }
    gdl = screen_flash_draw(gdl);
    if (gPaused == 0 && gPauseRequested == 0) {
        gdl = hud_draw_in_play(gdl);
    }
    return sprite_draw_end((void *)effect_draw_layer(effect_draw_layer((s32)gdl, 3, 0, 0), 3, 0, 1));
}
s32 view_flash_draw(s32, s32);
s32 fade_draw(s32, s32);
s32 wipe_draw(s32, s32);
s32 player_out_draw(s32, s32);

Gfx *view_draw_fades(Gfx *gdl, s32 arg1) {
    { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[arg1].viewports[gFrameBufferIndex]; }
    gdl = view_set_scissor(gdl, arg1, 0, 0, 0, 0);
    gdl = (Gfx *)view_flash_draw((s32)gdl, arg1);
    gdl = (Gfx *)fade_draw((s32)gdl, arg1);
    gdl = (Gfx *)wipe_draw((s32)gdl, arg1);
    if ((gPlayersOutMask & (1 << arg1)) || (gPlayersOutFading & (1 << arg1))) {
        gdl = (Gfx *)player_out_draw((s32)gdl, arg1);
    }
    gdl = (Gfx *)effect_draw_layer((s32)gdl, 4, arg1, 0);
    return (Gfx *)effect_draw_layer((s32)gdl, 4, arg1, 1);
}

Gfx *view_draw_front(Gfx *commands, s32 viewport) {
    { Gfx *command = commands++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[viewport].viewports[gFrameBufferIndex]; }
    commands = view_set_scissor(commands, viewport, 0, 0, 0, 0);
    { Gfx *command = commands++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
    { Gfx *command = commands++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)&gViews[viewport].matrices[gFrameBufferIndex]; }
    if (gLevel == LEVEL_FRONTEND) {
        commands = (Gfx *)actor_draw_all(commands, 6, viewport);
    }
    commands = (Gfx *)effect_draw_layer((s32)commands, 5, 0, 0);
    commands = (Gfx *)effect_draw_layer((s32)commands, 5, 0, 1);
    { Gfx *command = commands++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)&gViews[viewport].matrices[gFrameBufferIndex]; }
    { Gfx *command = commands++; command->words.w0 = 0xDA380005; command->words.w1 = (u32)(gViewMatrices[gFrameBufferIndex] + (viewport << 6)); }
    return commands;
}
Gfx *hud_draw_screen(Gfx *);
Gfx *hud_draw_queued_layouts(Gfx *);

Gfx *screen_draw_hud(Gfx *gdl) {
    if (gViewLastIndex != 0) {
        gViewCurrent = gViewLastIndex + 1;
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews[gViewCurrent].viewports[0]; }
    } else {
        { Gfx *command = gdl++; command->words.w0 = 0xDC080008; command->words.w1 = (u32)&gViews->viewports[0]; }
    }
    return hud_draw_queued_layouts(hud_draw_screen(view_set_scissor(gdl, 0xFF, 0, 0, 0, 0)));
}
void event_counters_update(void);

void frame_update_time_step(void) {
    static f32 history[10]; /* 0x800BE5E8 */
    s32 ticks;
    f32 total;
    s32 i;

    ticks = gFrameTicks;
    gFrameTicksUnscaled = ticks;
    if (gFrameTimeDivisor) {
        static u32 accumulated; /* 0x800BE610 */

        if (gFrameTimeDivisor == 1) {
            gFrameTicks = 0;
            gFrameStepTicks = 0;
            ticks = 0;
            gFrameTimeStep = 0.0f;
        } else {
            accumulated += ticks;
            gFrameTimeStep = ticks / (f32)gFrameTimeDivisor;
            gFrameTicks = gFrameTimeStep;
            gFrameTimeStep *= 0.5f;
            if (accumulated >= gFrameTimeDivisor) {
                gFrameTicks = accumulated / gFrameTimeDivisor;
                /* The ROM multiplies by the accumulator, not by gFrameTimeDivisor (multu at 0x1501A000). */
                accumulated -= gFrameTicks * accumulated;
                ticks = gFrameTicks;
            } else {
                gFrameTicks = ticks = 0;
            }
        }
    } else {
        gFrameTimeStep = ticks * 0.5f;
    }
    gFrameStepTicks &= 1;
    gFrameStepTicks += ticks;
    gFrameSteps = gFrameStepTicks >> 1;
    if (gFrameTimeStep) {
        gFrameTimeStepInverse = 1.0f / gFrameTimeStep;
    } else {
        gFrameTimeStepInverse = 0.0f;
        gFrameTimeStep = 0.0f;
    }
    gDisplayTicks += ticks;
    gDisplayTickPhase30 = gDisplayTicks % 30;
    history[gFrameHistoryIndex] = gFrameTimeStep;
    gFrameHistoryIndex++;
    if (gFrameHistoryIndex == 10) {
        gFrameHistoryIndex = 0;
    }
    if (gFrameHistoryCount < 10) {
        gFrameHistoryCount++;
        gSmoothedFrameTimeStep = gFrameTimeStep;
        gSmoothedFrameTimeStepInverse = gFrameTimeStepInverse;
    } else {
        total = 0.0f;
        for (i = 0; i < 10; i++) {
            total += history[i];
        }
        gSmoothedFrameTimeStep = total * 0.1f;
        if (gSmoothedFrameTimeStep) {
            gSmoothedFrameTimeStepInverse = 1.0f / gSmoothedFrameTimeStep;
        } else {
            gSmoothedFrameTimeStepInverse = 0.0f;
        }
    }
    event_counters_update();
}
