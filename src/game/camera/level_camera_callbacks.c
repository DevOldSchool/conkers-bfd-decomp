#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/level_camera_callbacks.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_32F10_33080.md
 */

typedef void (*LevelCameraInitCallback)(void *);

/*
 * This unit's .data section, 0x80082B40-0x80082BAC plus end-of-object padding to 0x80082BB0:
 * the scene callbacks camera_run_level_init calls by gSceneHeader->cameraInitCallback (index 0 is unused).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
LevelCameraInitCallback gLevelCameraInitCallbacks[] = {
    NULL,
    (LevelCameraInitCallback)level_w1_cog_land_camera_init,
    (LevelCameraInitCallback)level_the_windmill_camera_init,
    (LevelCameraInitCallback)level_w1_dog_fish_camera_init,
    (LevelCameraInitCallback)level_w2_tank_factory_camera_init,
    (LevelCameraInitCallback)level_w1_barn_outside_camera_init,
    (LevelCameraInitCallback)level_w1_dino_arena_camera_init,
    (LevelCameraInitCallback)level_w1_barn_inside_camera_init,
    (LevelCameraInitCallback)level_wmp_heist_camera_init,
    (LevelCameraInitCallback)level_w2_tunnels_camera_init,
    (LevelCameraInitCallback)level_wmp_tank_camera_init,
    (LevelCameraInitCallback)level_w2_canyon_camera_init,
    (LevelCameraInitCallback)level_wmp_war_camera_init,
    (LevelCameraInitCallback)level_w1_poo_cabin_camera_init,
    (LevelCameraInitCallback)level_w2_warboss_camera_init,
    (LevelCameraInitCallback)level_wmp_arena_camera_init,
    (LevelCameraInitCallback)level_volcano_race_camera_init,
    (LevelCameraInitCallback)level_w1_training_camera_init,
    (LevelCameraInitCallback)camera_reset_distance_preset,
    (LevelCameraInitCallback)camera_init_distance_2_angle_1,
    (LevelCameraInitCallback)camera_init_distance_3_angle_1,
    (LevelCameraInitCallback)level_w1_u_bend_camera_init,
    (LevelCameraInitCallback)level_w3_horror_intro_camera_init,
    (LevelCameraInitCallback)level_wmp_raptor_camera_init,
    (LevelCameraInitCallback)level_w1_inside_safe_camera_init,
    (LevelCameraInitCallback)level_w1_dog_fish_nursery_part1_camera_init,
    (LevelCameraInitCallback)camera_init_presets_0_and_2,
};

void camera_run_level_init(void *camera, s16 resource) {
    u8 cameraInitCallback;

    cameraInitCallback = gSceneHeader->cameraInitCallback;
    if (cameraInitCallback != 0) {
        gLevelCameraInitCallbacks[cameraInitCallback](camera);
    }
}
