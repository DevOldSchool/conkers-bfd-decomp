#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_update_training.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 zone_test_actor_by_index(u32, u32);
void wave_surface_update(void);

void level_w1_training_update(s32 unused) {
    s32 selected = 0;
    u32 random;

    wave_surface_update();
    if (gLevelAmbientSoundTicks != 0) {
        if (gFrameTicks < (s32)gLevelAmbientSoundTicks) {
            gLevelAmbientSoundTicks -= gFrameTicks;
            return;
        }
        gLevelAmbientSoundTicks = 0;
        return;
    }
    if (zone_test_actor_by_index(0, 0x15) == 0) {
        selected = 0x15;
    } else if (zone_test_actor_by_index(0, 0x1A) == 0) {
        selected = 0x1A;
    } else if (zone_test_actor_by_index(0, 0x1B) == 0) {
        selected = 0x1B;
    } else if (zone_test_actor_by_index(0, 0x1C) == 0) {
        selected = 0x1C;
    } else if (zone_test_actor_by_index(0, 0x1D) == 0) {
        selected = 0x1D;
    } else if (zone_test_actor_by_index(0, 0x20) == 0) {
        selected = 0x20;
    }
    if (selected != 0) {
        gLevelAmbientSoundTicks = (random_u32() & 0x7F) + 0x80;
        random = random_u32();
        sound_play((random % 3U) + 0x6C, 0x5DC0U, 0, 0, 0,
                      gZones[selected].x, gZones[selected].y,
                      gZones[selected].z, 0x320, 0x5DC);
    }
}
