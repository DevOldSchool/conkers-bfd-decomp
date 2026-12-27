#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_11F5A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void sound_play_with_pan(s32, s32, s32, s32, s32);
void sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);

void level_w2_warboss_update(s32 arg0) {
    f32 temp_fv0;
    f32 temp_fv1;
    s32 sp4C;
    s32 sp48;
    s32 sp44;
    Actor *temp_v0;

    temp_v0 = &gActors[arg0];
    temp_fv1 = temp_v0->x_position;
    temp_fv0 = temp_v0->z_position;
    temp_fv1 *= temp_fv1;
    temp_fv0 *= temp_fv0;
    temp_fv1 = temp_fv1 * temp_fv1 + temp_fv0 * temp_fv0;
    if (D_800D98F0 != 0) {
        if (gFrameTicks < (s32)D_800D98F0) {
            D_800D98F0 -= gFrameTicks;
            return;
        }
        D_800D98F0 = 0;
        return;
    }
    if (6760000.0f < temp_fv1) {
        sound_get_listener_volume_and_pan(0, (s32)gActors[arg0].y_position, 0, 0x7FFF,
                       0x4E20, 0x4A38, &sp4C, &sp48, &sp44);
        sp4C += 0x80;
        D_800D98F0 = (random_u32() & 0x7F) + 0x80;
        sound_play_with_pan((random_u32() % 3U) + 0x6C,
                       0x5DC0, *((u8 *)&sp4C + 3), 0, 0);
    }
}
