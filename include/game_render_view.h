#ifndef CONKER_GAME_RENDER_VIEW_H
#define CONKER_GAME_RENDER_VIEW_H

#include "types.h"
#include "PR/gbi.h"

/* Render records have an independently indexed 0x180-byte allocation stride.
 * Bounds and projection fields are backed by matched view_render_setup/view_projection
 * readers; normalization and matrices are backed by render-command users.
 */
typedef struct GameRenderView {
    u8 unk_0;
    u8 boundsFitScreen; /* set from the bounds check view_bounds_fit_screen */
    u8 unk_2[2];
    f32 width;
    f32 height;
    f32 halfWidth; /* half of width */
    f32 halfHeight; /* half of height */
    /* 0x14 */ f32 spriteScaleX;  // size of 2D drawing in this view, 1 for the full screen layout
    /* 0x18 */ f32 spriteScaleY;  // the same for y
    /* 0x1C */ f32 zoomedSpriteScaleX;  // spriteScaleX * tan(base field of view / 2) / tan(field of view / 2) * scale of the projection matrix; for sprites in the world, whose size is divided by w
    /* 0x20 */ f32 zoomedSpriteScaleY;  // the same for y
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    f32 centerX;
    f32 centerY;
    u8 unk_3C[4];
    Vp viewports[2];
    f32 aspect; /* width / height */
    f32 baseScaleX;
    f32 baseScaleY;
    f32 baseFovX;
    f32 baseFovY;
    f32 fovX;
    f32 fovY;
    /* 0x7C */ f32 tangentPerPixelX;  // tangent of half the base field of view / half the width
    /* 0x80 */ f32 tangentPerPixelY;  // tangent of half the base field of view / half the height
    f32 projectionScale;
    // the normals of the four side planes of the view, set by view_update_planes from half of fovX and fovY;
    // view_test_box tests a box against them
    Vec3f leftNormal;
    Vec3f rightNormal;
    Vec3f topNormal;
    Vec3f bottomNormal;
    u16 normalization;
    u8 unk_BA[2];
    f32 matrix[16];
    u8 unk_FC[4];
    Mtx matrices[2];
} GameRenderView;

extern GameRenderView *gViews;

#endif
