#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/levels/throne_room_image_fade.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */


void tiled_image_scale_and_fade(void *effect) {
    s32 scale;

    scale = 0x1000 - (((TiledImageEffect *)effect)->timer * 4);
    ((TiledImageEffect *)effect)->scaleX = (s16) scale;
    ((TiledImageEffect *)effect)->scaleY = (s16) ((TiledImageEffect *)effect)->scaleX;
    tiled_image_fade(effect);
}
void tiled_image_fade(void *effect) {
    s32 total;
    s32 fadeIn;
    s32 hold;
    s32 fadeOut;
    s32 afterFadeIn;

    total = ((TiledImageEffect *)effect)->own.words[1] & 0xFFFF;
    fadeIn = ((TiledImageEffect *)effect)->own.words[0] >> 16;
    hold = ((TiledImageEffect *)effect)->own.words[0] & 0xFFFF;
    fadeOut = ((TiledImageEffect *)effect)->own.words[1] >> 16;
    afterFadeIn = total - fadeIn;
    if (afterFadeIn < ((TiledImageEffect *)effect)->timer) {
        ((TiledImageEffect *)effect)->alpha = ((total - ((TiledImageEffect *)effect)->timer) * 0xFF) / fadeIn;
        return;
    }
    if (afterFadeIn - hold < ((TiledImageEffect *)effect)->timer) {
        ((TiledImageEffect *)effect)->alpha = 0xFF;
        return;
    }
    ((TiledImageEffect *)effect)->alpha = (((TiledImageEffect *)effect)->timer * 0xFF) / fadeOut;
}
void level_w5_throne_room_update(s32 arg0) {
    rain_update(0);
}
