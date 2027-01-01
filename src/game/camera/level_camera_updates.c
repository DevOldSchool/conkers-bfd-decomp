#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/level_camera_updates.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef void (*Game15D6E0Update)(void *);

void level_w1_cog_land_camera_update(void *);
void level_the_windmill_camera_update(void *);
void level_w1_dog_fish_camera_update(void *);
void level_w2_tank_factory_camera_update(void *);
void level_w1_barn_outside_camera_update(void *);
void level_w1_dino_arena_camera_update(void *);
void level_w1_barn_inside_camera_update(void *);
void level_wmp_heist_camera_update(s32);
void level_w2_harbour_camera_update(void *);
void level_w1_dog_fish_nursery_part1_camera_update(void *);
void level_wmp_tank_camera_update(void *);
void level_w2_tunnels_camera_update(void *);
void level_w1_inside_safe_camera_update(void *);
void level_w2_canyon_camera_update(s32);
void level_wmp_war_camera_update(void *);
void level_w1_poo_cabin_camera_update(u32 *);
void level_w2_warboss_camera_update(void *);
void level_w1_bull_paddock_camera_update(void *);
void level_wmp_arena_camera_update(void *);
void level_volcano_race_camera_update(void *);
void level_w1_barn_arena_camera_update(void *);
void level_w1_training_camera_update(Camera *);
void level_w5_bank_camera_update(void *);
void level_w3_horror_intro_camera_update(Camera *);
void level_wmp_raptor_camera_update(void *);
void level_w3_haunted_house_camera_update(u8 *);
void level_w1_bronto_cavern_camera_update(void *);
void level_w5_end_arena_camera_update(void *);
void level_w1_windmill_exploded_camera_update(void *);
void level_w1_u_bend_camera_update(void *);
void level_w1_rock_solid_camera_update(void *);
void level_w2_tanktunnel_camera_update(void *);
void level_w2_machinegunnest_camera_update(void *);
void level_w5_bank_entrance_camera_update(void *);
void level_w2_outside_molehole_camera_update(void *);

/*
 * This unit's .data section, a 36-entry update table at 0x80089670-0x80089700
 * indexed by gSceneHeader->cameraUpdateCallback (partial: the start is the nearest boundary).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game15D6E0Update gLevelCameraUpdateCallbacks[] = {
    NULL,
    level_w1_cog_land_camera_update,
    level_the_windmill_camera_update,
    level_w1_dog_fish_camera_update,
    level_w2_tank_factory_camera_update,
    level_w1_barn_outside_camera_update,
    level_w1_dino_arena_camera_update,
    level_w1_barn_inside_camera_update,
    (Game15D6E0Update)level_wmp_heist_camera_update,
    level_w2_harbour_camera_update,
    level_w1_dog_fish_nursery_part1_camera_update,
    level_wmp_tank_camera_update,
    level_w2_tunnels_camera_update,
    level_w1_inside_safe_camera_update,
    (Game15D6E0Update)level_w2_canyon_camera_update,
    level_wmp_war_camera_update,
    (Game15D6E0Update)level_w1_poo_cabin_camera_update,
    level_w2_warboss_camera_update,
    level_w1_bull_paddock_camera_update,
    level_wmp_arena_camera_update,
    level_volcano_race_camera_update,
    level_w1_barn_arena_camera_update,
    (Game15D6E0Update)level_w1_training_camera_update,
    level_w5_bank_camera_update,
    (Game15D6E0Update)level_w3_horror_intro_camera_update,
    level_wmp_raptor_camera_update,
    (Game15D6E0Update)level_w3_haunted_house_camera_update,
    level_w1_bronto_cavern_camera_update,
    level_w5_end_arena_camera_update,
    level_w1_windmill_exploded_camera_update,
    level_w1_u_bend_camera_update,
    level_w1_rock_solid_camera_update,
    level_w2_tanktunnel_camera_update,
    level_w2_machinegunnest_camera_update,
    level_w5_bank_entrance_camera_update,
    level_w2_outside_molehole_camera_update,
};

void camera_run_level_update(void *camera, void *level) {
    u8 cameraUpdateCallback;

    cameraUpdateCallback = gSceneHeader->cameraUpdateCallback;
    if (cameraUpdateCallback != 0) {
        gLevelCameraUpdateCallbacks[cameraUpdateCallback](camera);
    }
}
