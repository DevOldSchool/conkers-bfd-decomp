#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_music_and_views.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

void game_release_stopped_music(void) {
    music_release_stopped();
}
void music_change(s32, s32, s32);
void music_stop(s32, s32);
void music_set_volume(s32, s32, s32);
void music_set_paused(s32);
void music_set_target_volume(s32, s32);
s32 music_set_channel_volume(s32, s32, s32, s32);
s32 music_get_playing_ids(s32 *);
void func_10017944(s32, s32);

void music_start_level(void) {
    SceneMusic config;
    s32 active;
    s32 j;
    s32 ids[3];
    s32 i;
    s32 playing;
    s32 keep;

    playing = 0;
    keep = 0;
    gMusicPaused = 0;
    if (gSceneHeader) {
        config = gSceneHeader->music;
    } else {
        config.mode = 1;
        config.tracks[0].volume = 0;
        config.tracks[1].volume = 0;
        config.unk_D = 2;
        config.tracks[0].id = 0;
        config.tracks[1].id = 0;
    }
    gMusicCueFlags = 0;
    gMusicCueValue = 0;
    gMusicCueDetail = 0;
    if (config.tracks[0].id == 1 && (gTaskDoneBits[TASK_ROLL_AND_RAT >> 3] & (1 << (TASK_ROLL_AND_RAT & 7)))) {
        config.tracks[0].id = 0x46;
        config.tracks[0].fade = 0x10;
    }
    switch (config.mode) {
    case 2:
        keep = 1;
    case 0:
    case 4:
        music_release_stopped();
        break;
    case 3:
        keep = 1;
    case 1:
        if (gLevelStartKind == 2) {
            music_release_stopped();
        } else if (gPreviousLevel != LEVEL_WFRONTEND_HELL) {
            keep = 0;
            config.tracks[0].id = -1;
            config.tracks[1].id = -1;
        }
        break;
    }
    active = i = music_get_playing_ids(ids);
    for (; i < 3; i++) {
        ids[i] = -1;
    }
    if (config.mode == 4 && config.tracks[1].id >= 0) {
        for (i = 0; i < 3; i++) {
            if (config.tracks[1].id == ids[i]) {
                if (config.tracks[0].id >= 0) {
                    for (j = 0; j < 3; j++) {
                        if (config.tracks[0].id == ids[j]) {
                            config.tracks[1].id = 0;
                        }
                    }
                }
                if (config.tracks[1].id >= 0) {
                    config.tracks[0].id = config.tracks[1].id;
                    config.tracks[0].fade = config.tracks[1].fade;
                    config.tracks[0].volume = config.tracks[1].volume;
                }
            }
        }
        if (config.tracks[1].id >= 0) {
            config.tracks[1].id = 0;
        }
    }
    music_set_paused(0);
    if (!keep) {
        for (i = 0; i < 3; i++) {
            if (ids[i] != -1) {
                if (config.tracks[0].id == ids[i]) {
                    music_set_channel_volume(config.tracks[0].id, 0, config.tracks[0].fade, 0);
                    music_set_channel_volume(config.tracks[0].id, 100, config.tracks[0].fade ^ 0xFFFF, 0);
                    music_set_target_volume(config.tracks[0].id, config.tracks[0].volume);
                    music_set_volume(config.tracks[0].id, 0x7FFF, 0);
                    ids[i] = -1;
                    config.tracks[0].id = -1;
                    active--;
                } else if (config.tracks[1].id == ids[i]) {
                    music_set_channel_volume(config.tracks[1].id, 0, config.tracks[1].fade, 0);
                    music_set_channel_volume(config.tracks[1].id, 100, config.tracks[1].fade ^ 0xFFFF, 0);
                    music_set_target_volume(config.tracks[1].id, config.tracks[1].volume);
                    music_set_volume(config.tracks[1].id, 0x7FFF, 0);
                    ids[i] = -1;
                    config.tracks[1].id = -1;
                    active--;
                }
            }
        }
    }
    if (config.tracks[0].id >= 0) {
        playing = 1;
    }
    if (config.tracks[1].id >= 0) {
        playing++;
    }
    if (active != 0 && playing < active) {
        // RULE-EXCEPTION: reuse, j holds the number of extra tracks to stop here (inner index above, found slot below); a separate count local moves the playing and keep homes (0x150000D8 sw $zero,68(sp) becomes 64(sp)) and scores 158 to 239 by declaration position, counting active down in place scores 520
        j = active - playing;
        for (i = 2; i >= 0 && j != 0; i--) {
            if (ids[i] != -1) {
                music_stop(ids[i], 4);
                ids[i] = -1;
                j--;
            }
        }
    }
    if (config.tracks[0].id >= 0) {
        j = -1;
        for (i = 0; i < 3; i++) {
            if (ids[i] != -1) {
                j = i;
            }
        }
        if (j == -1) {
            if (config.tracks[0].id > 0) {
                music_change(config.tracks[0].id, 0, 0);
            }
        } else {
            if (config.tracks[0].id > 0) {
                music_change(config.tracks[0].id, ids[j], 5);
            } else {
                music_stop(ids[j], 4);
            }
            ids[j] = -1;
        }
        if (config.tracks[0].id > 0) {
            music_set_channel_volume(config.tracks[0].id, 0, config.tracks[0].fade, 0);
            music_set_target_volume(config.tracks[0].id, config.tracks[0].volume);
        }
    }
    j = -1;
    if (config.tracks[1].id >= 0) {
        for (i = 0; i < 3; i++) {
            if (ids[i] != -1) {
                j = i;
            }
        }
        if (j == -1) {
            if (config.tracks[1].id > 0) {
                music_change(config.tracks[1].id, 0, 0);
            }
        } else {
            if (config.tracks[1].id > 0) {
                music_change(config.tracks[1].id, ids[j], 5);
            } else {
                music_stop(ids[j], 4);
            }
            ids[j] = -1;
        }
        if (config.tracks[1].id > 0) {
            music_set_channel_volume(config.tracks[1].id, 0, config.tracks[1].fade, 0);
            music_set_target_volume(config.tracks[1].id, config.tracks[1].volume);
        }
    }
    func_10017944(1, config.unk_D);
}
void views_reset_tint(s32);
void *light_alloc_array(s32);

void views_init_level_lights_and_planes(s32 level) {
    s32 i;
    s32 view;
    u8 *first;
    u8 *second;

    gNearPlane = (f32)(u32)gSceneHeader->nearPlane;
    gFarPlane = (f32)(u32)gSceneHeader->farPlane;
    gVisibilityFarClipLimit = 100.0f - gFarPlane;
    views_reset_tint(level);
    for (view = 0; view < 4; view++) {
        for (i = 0; i < 3; i++) {
            gViewPrimitiveColors[view][i] = 0;
            gViewEnvironmentColors[view][i] = 0;
        }
    }
    for (i = 0; i < 3; i++) {
        gViewColorResetTriplet0[i] = 0;
        gViewColorResetTriplet1[i] = 0;
    }
    gViewColorResetByte0 = 0xFF;
    gViewColorResetByte1 = 0xFF;
    gLevelLightMax = 0xB;
    for (i = 0; i <= gViewLastIndex; i++) {
        gLevelLightBuffers[i] = (s32)light_alloc_array(gLevelLightMax);
    }
    for (view = 0; view <= gViewLastIndex; view++) {
        for (i = 0; i < 2; i++) {
            gLevelAmbientLights[view][i].l.col[0] = gLevelAmbientLights[view][i].l.colc[0] = 0xFF;
            gLevelAmbientLights[view][i].l.col[1] = gLevelAmbientLights[view][i].l.colc[1] = 0xFF;
            gLevelAmbientLights[view][i].l.col[2] = gLevelAmbientLights[view][i].l.colc[2] = 0xFF;
        }
    }
    for (view = 0; view <= gViewLastIndex; view++) {
        gViewPendingFieldOfView[view * 3] = -1.0f;
    }
    gViewFieldOfViewPending = 0;
    for (view = 0; view <= gViewLastIndex; view++) {
        gViewPendingClipPlanes[view * 2] = -1.0f;
    }
    gViewClipPlanesPending = 0;
}
