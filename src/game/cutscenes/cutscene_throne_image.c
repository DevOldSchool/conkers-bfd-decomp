#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_throne_image.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct ThroneImageParams {
    void *image;
    s32 palette;
    s32 fadeInAndHold;
    s32 fadeOutAndTotal;
    s32 unk_10;
    s16 timer;
    s16 frame;
    s16 frameSpeed;
    s16 unk_1A;
    f32 x;
    f32 y;
    s16 sOffset;
    s16 rightEdgeOffset;
    s16 scaleX;
    s16 scaleY;
    s16 imageWidth;
    s16 imageHeight;
    u8 callback;
    u8 frameCount;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 mode;
    u8 material;
    u8 blend;
    u8 flags;
} ThroneImageParams;

void cutscene_create_throne_image(s32 fadeIn, s32 hold, s32 fadeOut, s32 imageIndex) {
    ThroneImageParams spawn;
    s32 total;

    if (imageIndex != 0) {
        if (imageIndex == 2) {
            spawn.imageWidth = 0xF0;
            spawn.imageHeight = 0xBA;
            spawn.image = &gThroneImage2;
        } else {
            spawn.imageWidth = 0x10E;
            spawn.imageHeight = 0x7C;
            if (imageIndex == 1) {
                spawn.image = &gThroneImage1;
            } else {
                spawn.image = &gThroneImageDefault;
            }
        }
        spawn.callback = 9;
        spawn.flags = 0x10;
        spawn.scaleX = 0;
        spawn.scaleY = 0;
        spawn.mode = 8;
    } else {
        spawn.image = &gBootMainImage;
        spawn.callback = 0xA;
        spawn.imageWidth = 0xA0;
        spawn.imageHeight = 0xC0;
        spawn.flags = 0x20;
        spawn.scaleX = 0x1000;
        spawn.scaleY = 0x1000;
        spawn.mode = 0x18;
    }
    spawn.fadeInAndHold = (fadeIn << 16) | hold;
    total = fadeIn + hold + fadeOut;
    spawn.fadeOutAndTotal = (fadeOut << 16) | total;
    spawn.unk_10 = 0x2710;
    spawn.timer = total;
    spawn.frameSpeed = 0;
    spawn.sOffset = 0;
    spawn.rightEdgeOffset = 0;
    spawn.frameCount = 1;
    spawn.red = 0xFF;
    spawn.green = 0xFF;
    spawn.blue = 0xFF;
    spawn.material = 0x11;
    spawn.alpha = 0;
    spawn.frame = 0;
    spawn.x = 146.0f;
    spawn.y = 100.0f;
    tiled_image_effect_create_default(&spawn);
}
