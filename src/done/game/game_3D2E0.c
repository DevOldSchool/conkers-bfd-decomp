#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_3D2E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_scene_setup_emission_controller.md
 */

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
void func_150C851C(s32);

void func_1500FE30(void) {
    s32 index;

    D_800BE4E0 = memory_alloc(10 * sizeof(TextureSwing), 1, 0, 0);
    bzero(D_800BE4E0, 10 * sizeof(TextureSwing));
    for (index = 0; index < 10; index++) {
        D_800BE4E0[index].table = index / 5;
        D_800BE4E0[index].dir = -1;
        D_800BE4E0[index].pos = func_150ADA20() % 5U;
    }
    func_150C851C(0x64);
    for (index = 0; index < 10; index++) {
        D_800BE4E0[index].speed = D_800BE4E0[index].target;
    }
}
void *func_1510C4AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void func_1500FF9C(void) {
    func_1510C4AC(D_800917B8, 0, 0xAD, 0x75);
}
void *memcpy(void *, const void *, u32);
void func_1500FE30(void);
void func_15195AA8(Gfx *, s32, s32, s32, s32, s32, s32, s32);

void level_w1_dino_arena_init(void) {
    f32 first;
    TimedEffect *object;

    func_15195AA8(D_800B0E00[0], D_80090298[17], 1, -1, 0, 0, 0, -4);
    func_15195AA8(D_800B0E04, D_80090298[17], 1, -1, 0, 1, 0, -4);
    func_1500FE30();
    func_1500FF9C();
    first = 0.0f;
    object = timer_callback_object_create_without_draw_callback(0x12C, -1, 0x12, 0, 0xE, 4, 0xFF, 0);
    if (object != 0) {
        memcpy(object + 1, &first, 4);
    }
    {
        f32 second[2];

        second[0] = 0.0f;
        second[1] = 0.0f;
        D_80088870 = (s32)timer_callback_object_create(0x12C, -1, 0x17, -1, 0, 0x14, 8, 0xFF, 1);
        if (D_80088870 != 0) {
            memcpy((TimedEffect *)D_80088870 + 1, second, 8);
        }
    }
}
