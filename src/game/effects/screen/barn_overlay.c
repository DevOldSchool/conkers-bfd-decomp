#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/screen/barn_overlay.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 */

void barn_overlay_start(void);
void barn_overlay_stop_rows(void);
void barn_overlay_clear(void);
void barn_overlay_open_top(void);
void barn_overlay_animate_top(void);
void barn_overlay_open_left(void);
void barn_overlay_open_right(void);
void barn_overlay_scroll_left(void);
void barn_overlay_scroll_right(void);

void level_w1_barn_update(s32 arg0) {
    switch ((u8)gBarnOverlayCommand) {
    case 1:
        barn_overlay_start();
        return;
    case 2:
        barn_overlay_stop_rows();
        return;
    case 4:
        barn_overlay_clear();
        return;
    case 5:
        barn_overlay_open_top();
        return;
    case 6:
        barn_overlay_animate_top();
        return;
    case 7:
        barn_overlay_open_left();
        return;
    case 8:
        barn_overlay_scroll_left();
        return;
    case 9:
        barn_overlay_open_right();
        return;
    case 10:
        barn_overlay_scroll_right();
    default:
        return;
    }
}
void *gBarnOverlayImages[10];

void barn_overlay_start(void) {
    s32 i;

    if (gBarnOverlayPulse != 0) {
        effect_destroy(gBarnOverlayPulse);
    }
    gBarnOverlayPulse = framebuffer_pulse_create(0, 0, 0xFF, 0, 0, gPlayerViewLastIndex, 0, 0);
    gBarnOverlayCommand = 3;
    for (i = 0; i < 10; i++) {
        gBarnOverlayImages[i] = 0;
    }
}

/* The effect allocator reserves 0x4C bytes and copies its 0x3C-byte payload at +0x10. */
typedef struct BarnOverlayRow {
    u8 unk_0[0x10];
    void *image;
    u8 unk_14[4];
    s32 targetFrameOrProgress;
    s32 targetY;
    s32 cycles;
    s16 timer;
    s16 frame;
    u8 unk_28[4];
    f32 x;
    f32 y;
    u8 unk_34[8];
    s16 imageWidth;
    s16 imageHeight;
    s8 callback;
    u8 frameCount;
    u8 unk_42[3];
    u8 opacity;
    u8 unk_46[6];
} BarnOverlayRow;

void barn_overlay_stop_rows(void) {
    s32 i;
    BarnOverlayRow *row;

    for (i = 0; i < 3; i++) {
        row = gBarnOverlayImages[i + 5];
        if (row != 0) {
            row->cycles = 1;
        }
    }
    gBarnOverlayCommand = 3;
}

void barn_overlay_clear(void) {
    void **slot;
    void **end;
    void *image;

    if (gBarnOverlayPulse != 0) {
        effect_destroy(gBarnOverlayPulse);
        gBarnOverlayPulse = 0;
    }
    end = (slot = gBarnOverlayImages, &gBarnOverlayImages[10]);
    do {
        image = *slot;
        if (image != 0) {
            effect_destroy(image);
            *slot = 0;
        }
        slot += 1;
    } while (slot != end);
    gBarnOverlayCommand = 3;
}

void barn_overlay_scroll_s(TiledImageEffect *image) {
    image->sOffset = (s16)(image->sOffset + (gFrameTicks * 0x30));
    if (image->sOffset >= 0x801) {
        image->sOffset = -0xC00;
    }
}
void barn_overlay_update_row(BarnOverlayRow *effect) {
    s32 distance;
    s32 opacity;
    // RULE-EXCEPTION: dead store, the compiler deletes this initialiser but it makes dist the first float range so the reference colours |y - target| f0, y f2, target f12 (0x150B6E64 lwc1 $f2,48(a0); 0x150B6E84 sub.s $f0,$f2,$f12); without it y/target take f0/f2 (210); any initial value scores 0
    f32 dist = 0.0f;

    // RULE-EXCEPTION: write-only store, dist is never read but the ternary arms assign it so |y - target| is computed in f0 (0x150B6E64 lwc1 $f2,48(a0); 0x150B6E84 sub.s $f0,$f2,$f12); the arms without the assignments score 210
    if (effect->cycles == 0 || effect->frame != effect->targetFrameOrProgress ||
        (effect->y < (f32)effect->targetY ? (dist = -(effect->y - (f32)effect->targetY)) : (dist = effect->y - (f32)effect->targetY)) > (f32)(gFrameTicks * 3)) {
        effect->y -= (f32)(gFrameTicks * 3);
        if (effect->y <= 140.0f) {
            effect->frame += 0x100;
            if (effect->frame >= (effect->frameCount << 8)) {
                effect->frame = 0;
            }
            effect->y = 200.0f - (140.0f - effect->y);
        }
        if (effect->y < 170.0f) {
            distance = (s32)-(effect->y - 170.0f);
        } else {
            distance = (s32)(effect->y - 170.0f);
        }
        opacity = 0xFF - distance * 8;
        if (opacity < 0) {
            opacity = 0;
        }
        effect->opacity = opacity;
    } else {
        effect->y = effect->targetY;
        if (effect->targetY == 170) {
            // RULE-EXCEPTION: in-place, the reference loads the opacity straight into its accumulator and adds in place (0x150B6FC4 lbu v1,69(a0); addu v1,v1,t3); the joined form scores 150
            opacity = effect->opacity;
            opacity += gFrameTicks * 8;
            if (opacity >= 0x100) {
                effect->cycles++;
                if (effect->cycles == 3) {
                    effect->image = &gBarnOverlayBannerImage;
                    effect->callback = 8;
                    effect->opacity = 0xFF;
                    effect->imageWidth = 0x80;
                    effect->imageHeight = 0x10;
                    effect->frame = 0;
                    effect->targetFrameOrProgress = 0;
                    return;
                }
                opacity = 0;
            }
            effect->opacity = opacity;
        } else {
            if (effect->y < 170.0f) {
                distance = (s32)-(effect->y - 170.0f);
            } else {
                distance = (s32)(effect->y - 170.0f);
            }
            opacity = 0xFF - distance * 9;
            if (opacity < 0) {
                opacity = 0;
            }
            effect->opacity = opacity;
        }
    }
}
void barn_overlay_move_banner(BarnOverlayRow *row) {
    s32 progress;
    s32 alpha;

    progress = row->targetFrameOrProgress;
    if (progress == 0x1E) {
        alpha = row->opacity;
        alpha += gFrameTicks * 8;
        if (alpha >= 0x100) {
            alpha = 0;
        }
        row->opacity = (u8) alpha;
    }
    progress += gFrameTicks * 2;
    if (progress >= 0x1F) {
        progress = 0x1E;
    }
    row->targetFrameOrProgress = progress;
    row->x = (f32) (((s32) (progress * -0x54) / 30) + 0xE6);
    row->y = (f32) (((s32) (progress * -0x32) / 30) + 0xAA);
}
void tiled_image_grow_axes(void *image) {
    s32 yScale;
    s32 limit;

    limit = 0x1000;
    if (limit != ((TiledImageEffect *)image)->scaleX) {
        ((TiledImageEffect *)image)->scaleX = (s16) (((TiledImageEffect *)image)->scaleX + ((u32)gFrameTicks << 8));
        if (((TiledImageEffect *)image)->scaleX >= 0x1001) {
            ((TiledImageEffect *)image)->scaleX = limit;
        }
    } else {
        yScale = ((TiledImageEffect *)image)->scaleY;
        if (limit != yScale) {
            ((TiledImageEffect *)image)->scaleY = (s16) (yScale + ((u32)gFrameTicks << 8));
            if (((TiledImageEffect *)image)->scaleY >= 0x1001) {
                ((TiledImageEffect *)image)->scaleY = limit;
            }
        }
    }
}
typedef struct {
    void *image;
    void *palette;
    s32 targetFrameOrEnd;
    s32 targetYOrDuration;
    s32 cyclesOrStart;
    s16 timing[3];
    u8 unk_1A[2];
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
} BarnOverlayImageParams;

void cutscene_create_sliding_markers(s32 endX, s32 endY, s32 duration, s32 key) {
    BarnOverlayImageParams descriptor;
    s32 y;
    s32 extent;
    s32 width;

    // RULE-EXCEPTION: copy, y holds endY in callee-saved $s2 (move $s2,$a1 at 0x150B7230); endY throughout gives frame 0x70 not 0x80 (score 4018)
    y = endY;
    descriptor.image = &gCutsceneMarkerImage;
    descriptor.targetFrameOrEnd = (endX << 16) | (y & 0xFFFF);
    descriptor.scaleX = 0x1000;
    descriptor.scaleY = 0x1000;
    descriptor.targetYOrDuration = duration;
    descriptor.timing[0] = duration;
    descriptor.timing[2] = 0;
    descriptor.sOffset = 0;
    descriptor.rightEdgeOffset = 0;
    descriptor.imageWidth = 0x10;
    descriptor.imageHeight = 0x10;
    descriptor.callback = 7;
    descriptor.frameCount = 2;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.mode = 7;
    descriptor.material = 0x11;
    width = gViewLayoutWidths[0];
    if (endX < (width >> 1)) {
        extent = width - endX;
    } else {
        extent = endX;
    }
    descriptor.cyclesOrStart = (endX << 16) | ((y - extent) & 0xFFFF);
    descriptor.flags = 0;
    descriptor.timing[1] = 0;
    descriptor.x = endX;
    descriptor.y = y - extent;
    tiled_image_effect_create(&descriptor, key);
    descriptor.cyclesOrStart = (endX << 16) | ((y + extent) & 0xFFFF);
    descriptor.flags = 8;
    descriptor.y = y + extent;
    tiled_image_effect_create(&descriptor, key);
    descriptor.x = endX - extent;
    // RULE-EXCEPTION: interchangeable, endY read beside its copy y lowers y's priority so extent takes $s1 (sw $s2,0x20($sp) at 0x150B7224); y here swaps $s1/$s2 (score 73); endY in the next cyclesOrStart also scores 0
    descriptor.cyclesOrStart = ((endX - extent) << 16) | (endY & 0xFFFF);
    descriptor.flags = 4;
    descriptor.timing[1] = 0x100;
    descriptor.y = y;
    tiled_image_effect_create(&descriptor, key);
    descriptor.cyclesOrStart = ((endX + extent) << 16) | (y & 0xFFFF);
    descriptor.flags = 0;
    descriptor.x = endX + extent;
    tiled_image_effect_create(&descriptor, key);
}
void tiled_image_slide(void *image) {
    s16 startY;
    s16 startX;
    s16 remaining;
    s16 endY;
    s32 duration;
    s16 endX;
    s32 fraction;

    endX = ((TiledImageEffect *)image)->own.slide.endX;
    endY = ((TiledImageEffect *)image)->own.slide.endY;
    startX = ((TiledImageEffect *)image)->own.slide.startX;
    startY = ((TiledImageEffect *)image)->own.slide.startY;
    duration = ((TiledImageEffect *)image)->own.slide.duration;
    remaining = ((TiledImageEffect *)image)->timer;
    fraction = (remaining * 0x10000) / duration;
    ((TiledImageEffect *)image)->x = (f32) (((s32) ((startX - endX) * fraction) >> 0x10) + endX);
    ((TiledImageEffect *)image)->y = (f32) (((s32) ((startY - endY) * fraction) >> 0x10) + endY);
}


void barn_overlay_open_top(void) {
    BarnOverlayImageParams descriptor;

    descriptor.frameCount = 1;
    descriptor.imageWidth = 0x58;
    descriptor.x = 60.0f;
    descriptor.y = 60.0f;
    descriptor.timing[0] = 0;
    descriptor.timing[1] = 0;
    descriptor.timing[2] = 0;
    descriptor.imageHeight = 0x58;
    descriptor.callback = 6;
    descriptor.image = &gBarnOverlayTopImage;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.sOffset = 0;
    descriptor.rightEdgeOffset = 0;
    descriptor.flags = 0;
    descriptor.mode = 7;
    descriptor.material = 0x15;
    descriptor.blend = 1;
    descriptor.scaleX = 0x51;
    descriptor.scaleY = 0x51;
    if (gBarnOverlayImages[0] != 0) {
        effect_destroy(gBarnOverlayImages[0]);
    }
    gBarnOverlayImages[0] = tiled_image_effect_create_default(&descriptor);
    gBarnOverlayCommand = 3;
}
void barn_overlay_animate_top(void) {
    BarnOverlayImageParams descriptor;

    if (gBarnOverlayImages[0] != 0) {
        effect_destroy(gBarnOverlayImages[0]);
        gBarnOverlayImages[0] = 0;
    }
    descriptor.timing[2] = 0x4D;
    descriptor.frameCount = 0xF;
    descriptor.timing[0] = 0;
    descriptor.timing[1] = 0;
    descriptor.imageWidth = 0x58;
    descriptor.imageHeight = 0x58;
    descriptor.callback = 0;
    descriptor.image = &gBarnOverlayTopImage;
    descriptor.sOffset = 0;
    descriptor.rightEdgeOffset = 0;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.mode = 7;
    descriptor.material = 0x11;
    descriptor.blend = 1;
    descriptor.flags = 0;
    descriptor.scaleX = 0x1000;
    descriptor.scaleY = 0x1000;
    descriptor.x = 60.0f;
    descriptor.y = 60.0f;
    if (gBarnOverlayImages[3] != 0) {
        effect_destroy(gBarnOverlayImages[3]);
    }
    gBarnOverlayImages[3] = tiled_image_effect_create_default(&descriptor);
    gBarnOverlayCommand = 3;
}
void barn_overlay_open_panel(s32 arg0, s32 arg1);

void barn_overlay_open_left(void) {
    barn_overlay_open_panel(0x3C, 1);
    gBarnOverlayCommand = 3;
}
void barn_overlay_open_right(void) {
    barn_overlay_open_panel(0xE6, 2);
    gBarnOverlayCommand = 3;
}

void barn_overlay_open_panel(s32 x, s32 slot) {
    BarnOverlayImageParams descriptor;

    descriptor.x = x;
    descriptor.y = 170.0f;
    descriptor.frameCount = 1;
    descriptor.imageWidth = 0x58;
    descriptor.timing[0] = 0;
    descriptor.timing[1] = 0;
    descriptor.timing[2] = 0;
    descriptor.imageHeight = 0x40;
    descriptor.callback = 6;
    descriptor.image = &gBarnOverlayPanelImage;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.sOffset = 0;
    descriptor.rightEdgeOffset = 0;
    descriptor.flags = 0;
    descriptor.mode = 7;
    descriptor.material = 0x15;
    descriptor.blend = 1;
    descriptor.scaleX = 0x51;
    descriptor.scaleY = 0x51;
    if (gBarnOverlayImages[slot] != 0) {
        effect_destroy(gBarnOverlayImages[slot]);
    }
    gBarnOverlayImages[slot] = tiled_image_effect_create_default(&descriptor);
}

void barn_overlay_scroll_left(void) {
    BarnOverlayImageParams descriptor;

    if (gBarnOverlayImages[1] != 0) {
        effect_destroy(gBarnOverlayImages[1]);
        gBarnOverlayImages[1] = 0;
    }
    descriptor.x = 60.0f;
    descriptor.y = 170.0f;
    descriptor.imageWidth = 0x40;
    descriptor.imageHeight = 0x40;
    descriptor.callback = 4;
    descriptor.image = &gBarnOverlayScrollImage;
    descriptor.palette = &gBarnOverlayScrollStrip;
    descriptor.timing[0] = 0;
    descriptor.timing[1] = 0;
    descriptor.timing[2] = 0;
    descriptor.frameCount = 0;
    descriptor.sOffset = -0x800;
    descriptor.rightEdgeOffset = 9;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0xFF;
    descriptor.mode = 0xD;
    descriptor.material = 0x12;
    descriptor.blend = 2;
    descriptor.flags = 3;
    descriptor.scaleX = 0x1000;
    descriptor.scaleY = 0x1000;
    if (gBarnOverlayImages[4] != 0) {
        effect_destroy(gBarnOverlayImages[4]);
    }
    gBarnOverlayImages[4] = tiled_image_effect_create_default(&descriptor);
    descriptor.sOffset = 0;
    descriptor.rightEdgeOffset = 0;
    descriptor.imageWidth = 0x58;
    descriptor.imageHeight = 0x40;
    descriptor.callback = 0;
    descriptor.mode = 7;
    descriptor.material = 0x11;
    descriptor.image = &gBarnOverlayPanelImage;
    descriptor.blend = 1;
    if (gBarnOverlayImages[8] != 0) {
        effect_destroy(gBarnOverlayImages[8]);
    }
    gBarnOverlayImages[8] = tiled_image_effect_create_default(&descriptor);
    gBarnOverlayCommand = 3;
}

void barn_overlay_scroll_right(void) {
    BarnOverlayImageParams descriptor;

    if (gBarnOverlayImages[2] != 0) {
        effect_destroy(gBarnOverlayImages[2]);
        gBarnOverlayImages[2] = 0;
    }
    descriptor.x = 230.0f;
    descriptor.frameCount = 3;
    descriptor.imageWidth = 0x40;
    descriptor.imageHeight = 0x10;
    descriptor.callback = 5;
    descriptor.sOffset = 0;
    descriptor.rightEdgeOffset = 0;
    descriptor.timing[0] = 0;
    descriptor.timing[1] = 0;
    descriptor.timing[2] = 0;
    descriptor.image = &gBarnOverlayRowImage;
    descriptor.y = 150.0f;
    descriptor.targetYOrDuration = (s32)descriptor.y;
    descriptor.palette = 0;
    descriptor.targetFrameOrEnd = 0;
    descriptor.cyclesOrStart = 0;
    descriptor.red = 0xFF;
    descriptor.green = 0;
    descriptor.blue = 0;
    descriptor.alpha = 0x80;
    descriptor.mode = 7;
    descriptor.material = 0x11;
    descriptor.blend = 1;
    descriptor.flags = 0;
    descriptor.scaleX = 0x1000;
    descriptor.scaleY = 0x1000;
    if (gBarnOverlayImages[5] != 0) {
        effect_destroy(gBarnOverlayImages[5]);
    }
    gBarnOverlayImages[5] = tiled_image_effect_create_default(&descriptor);
    descriptor.timing[1] = 0x100;
    descriptor.targetFrameOrEnd = 0x100;
    descriptor.y = 170.0f;
    descriptor.targetYOrDuration = (s32)descriptor.y;
    descriptor.alpha = 0xFF;
    if (gBarnOverlayImages[6] != 0) {
        effect_destroy(gBarnOverlayImages[5]);
    }
    gBarnOverlayImages[6] = tiled_image_effect_create_default(&descriptor);
    descriptor.timing[1] = 0x200;
    descriptor.targetFrameOrEnd = 0x200;
    descriptor.y = 190.0f;
    descriptor.targetYOrDuration = (s32)descriptor.y;
    descriptor.alpha = 0x80;
    if (gBarnOverlayImages[7] != 0) {
        effect_destroy(gBarnOverlayImages[5]);
    }
    gBarnOverlayImages[7] = tiled_image_effect_create_default(&descriptor);
    descriptor.timing[0] = 0;
    descriptor.timing[1] = 0;
    descriptor.timing[2] = 0;
    descriptor.frameCount = 0;
    descriptor.imageWidth = 0x58;
    descriptor.imageHeight = 0x40;
    descriptor.alpha = 0xFF;
    descriptor.callback = 0;
    descriptor.image = &gBarnOverlayPanelImage;
    descriptor.x = 230.0f;
    descriptor.y = 170.0f;
    if (gBarnOverlayImages[9] != 0) {
        effect_destroy(gBarnOverlayImages[9]);
    }
    gBarnOverlayImages[9] = tiled_image_effect_create_default(&descriptor);
    gBarnOverlayCommand = 3;
}
