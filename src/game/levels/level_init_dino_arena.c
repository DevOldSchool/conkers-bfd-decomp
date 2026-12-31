#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/level_init_dino_arena.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 */

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
void texture_swings_set_target(s32);

void texture_swings_init(void) {
    s32 index;

    gTextureSwings = memory_alloc(10 * sizeof(TextureSwing), 1, 0, 0);
    bzero(gTextureSwings, 10 * sizeof(TextureSwing));
    for (index = 0; index < 10; index++) {
        gTextureSwings[index].table = index / 5;
        gTextureSwings[index].dir = -1;
        gTextureSwings[index].pos = random_u32() % 5U;
    }
    texture_swings_set_target(0x64);
    for (index = 0; index < 10; index++) {
        gTextureSwings[index].speed = gTextureSwings[index].target;
    }
}
void *level_texture_orbit_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void level_dino_arena_init_texture_orbit(void) {
    level_texture_orbit_create(gDinoArenaOrbitTextureId, 0, 0xAD, 0x75);
}
void *memcpy(void *, const void *, u32);
void texture_swings_init(void);
void texture_scroll_add(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w1_dino_arena_init(void) {
    f32 first;
    TimedEffect *object;

    texture_scroll_add(gLevelDisplayLists[0], gSharedTextureIds[17], 1, -1, 0, 0, 0, -4);
    texture_scroll_add(gLevelSecondaryDisplayList, gSharedTextureIds[17], 1, -1, 0, 1, 0, -4);
    texture_swings_init();
    level_dino_arena_init_texture_orbit();
    first = 0.0f;
    object = timer_callback_object_create_without_draw_callback(0x12C, -1, 0x12, 0, 0xE, 4, 0xFF, 0);
    if (object != 0) {
        memcpy(object + 1, &first, 4);
    }
    {
        f32 second[2];

        second[0] = 0.0f;
        second[1] = 0.0f;
        gDinoArenaParticleTimer = (s32)timer_callback_object_create(0x12C, -1, 0x17, -1, 0, 0x14, 8, 0xFF, 1);
        if (gDinoArenaParticleTimer != 0) {
            memcpy((TimedEffect *)gDinoArenaParticleTimer + 1, second, 8);
        }
    }
}
