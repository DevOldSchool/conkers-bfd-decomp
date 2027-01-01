#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/level_update_warboss.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void sound_play_with_pan(s32, s32, s32, s32, s32);
void sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);

void level_w2_warboss_update(s32 actorIndex) {
    f32 zSquared;
    f32 distanceTerm;
    s32 pan;
    s32 volume;
    s32 distance;
    Actor *actor;

    actor = &gActors[actorIndex];
    distanceTerm = actor->x_position;
    zSquared = actor->z_position;
    distanceTerm *= distanceTerm;
    zSquared *= zSquared;
    distanceTerm = distanceTerm * distanceTerm + zSquared * zSquared;
    if (gLevelAmbientSoundTicks != 0) {
        if (gFrameTicks < (s32)gLevelAmbientSoundTicks) {
            gLevelAmbientSoundTicks -= gFrameTicks;
            return;
        }
        gLevelAmbientSoundTicks = 0;
        return;
    }
    if (6760000.0f < distanceTerm) {
        sound_get_listener_volume_and_pan(0, (s32)gActors[actorIndex].y_position, 0, 0x7FFF,
                       0x4E20, 0x4A38, &pan, &volume, &distance);
        pan += 0x80;
        gLevelAmbientSoundTicks = (random_u32() & 0x7F) + 0x80;
        sound_play_with_pan((random_u32() % 3U) + 0x6C,
                       0x5DC0, *((u8 *)&pan + 3), 0, 0);
    }
}
