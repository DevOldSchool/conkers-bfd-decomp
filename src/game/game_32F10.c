#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_32F10.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_32F10_33080.md
 */

typedef void (*Game32F10Callback)(void *);

/*
 * This unit's .data section, 0x80082B40-0x80082BAC plus end-of-object padding to 0x80082BB0:
 * the scene callbacks func_15005A60 calls by gSceneHeader->cameraInitCallback (index 0 is unused).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game32F10Callback D_80082B40[] = {
    NULL, (Game32F10Callback)level_w1_cog_land_camera_init, (Game32F10Callback)level_the_windmill_camera_init,
    (Game32F10Callback)level_w1_dog_fish_camera_init, (Game32F10Callback)level_w2_tank_factory_camera_init,
    (Game32F10Callback)level_w1_barn_outside_camera_init, (Game32F10Callback)level_w1_dino_arena_camera_init,
    (Game32F10Callback)level_w1_barn_inside_camera_init, (Game32F10Callback)level_wmp_heist_camera_init, (Game32F10Callback)level_w2_tunnels_camera_init,
    (Game32F10Callback)level_wmp_tank_camera_init, (Game32F10Callback)level_w2_canyon_camera_init, (Game32F10Callback)level_wmp_war_camera_init,
    (Game32F10Callback)level_w1_poo_cabin_camera_init, (Game32F10Callback)level_w2_warboss_camera_init,
    (Game32F10Callback)level_wmp_arena_camera_init, (Game32F10Callback)level_volcano_race_camera_init,
    (Game32F10Callback)level_w1_training_camera_init, (Game32F10Callback)camera_reset_distance_preset,
    (Game32F10Callback)func_15005EE0, (Game32F10Callback)func_15005F20,
    (Game32F10Callback)level_w1_u_bend_camera_init, (Game32F10Callback)level_w3_horror_intro_camera_init, (Game32F10Callback)level_wmp_raptor_camera_init,
    (Game32F10Callback)level_w1_inside_safe_camera_init, (Game32F10Callback)level_w1_dog_fish_nursery_part1_camera_init,
    (Game32F10Callback)func_15006170,
};

void func_15005A60(void *arg0, s16 arg1) {
    u8 cameraInitCallback;

    cameraInitCallback = gSceneHeader->cameraInitCallback;
    if (cameraInitCallback != 0) {
        D_80082B40[cameraInitCallback](arg0);
    }
}
