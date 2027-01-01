#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/cutscenes/cutscene_frontend_image.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct {
    void *image;
    u8 palette[4];
    s32 fadeInAndHold;
    s32 fadeOutAndTotal;
    s32 unk_10;
    s16 timer;
    s16 frame;
    s16 frameSpeed;
    u8 unk_1A[2];
    f32 x;
    f32 y;
    s16 sOffset;
    s16 rightEdgeOffset;
    s16 scaleX;
    s16 scaleY;
    s16 imageWidth;
    s16 imageHeight;
    s8 callback;
    s8 frameCount;
    u8 red;
    u8 green;
    u8 blue;
    s8 alpha;
    s8 mode;
    s8 material;
    s8 blend;
    s8 flags;
} FrontendImageParams;

void cutscene_create_frontend_image(s32 fadeIn, s32 hold, s32 fadeOut) {
    FrontendImageParams descriptor;
    s32 total;

    descriptor.image = &gBootTopImage;
    descriptor.callback = 0xA;
    descriptor.imageWidth = 0x40;
    descriptor.imageHeight = 0x20;
    descriptor.scaleX = 0x18FC;
    descriptor.scaleY = 0x1A12;
    descriptor.mode = 7;
    total = fadeIn + hold + fadeOut;
    descriptor.flags = 0;
    descriptor.fadeInAndHold = (fadeIn << 16) | hold;
    descriptor.fadeOutAndTotal = (fadeOut << 16) | total;
    descriptor.unk_10 = 0x2710;
    descriptor.timer = total;
    descriptor.frameSpeed = 0;
    descriptor.sOffset = 0;
    descriptor.rightEdgeOffset = 0;
    descriptor.frameCount = 1;
    descriptor.red = 0xFF;
    descriptor.green = 0xFF;
    descriptor.blue = 0xFF;
    descriptor.material = 0x11;
    descriptor.alpha = 0;
    descriptor.frame = 0;
    descriptor.x = 228.0f;
    descriptor.y = 252.59259f;
    tiled_image_effect_create_default(&descriptor);
}
