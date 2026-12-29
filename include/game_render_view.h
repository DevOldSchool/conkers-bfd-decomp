#ifndef CONKER_GAME_RENDER_VIEW_H
#define CONKER_GAME_RENDER_VIEW_H

#include "types.h"
#include "PR/gbi.h"

/* Render records have an independently indexed 0x180-byte allocation stride.
 * Bounds and projection fields are backed by matched game_476D0/game_138520
 * readers; normalization and matrices are backed by render-command users.
 */
typedef struct GameRenderView {
    u8 unknown00;
    u8 unk_01; /* set from the bounds check view_bounds_fit_screen */
    u8 unknown02[2];
    f32 width;
    f32 height;
    f32 field0C; /* half of width */
    f32 field10; /* half of height */
    /* 0x14 */ f32 spriteScaleX;  // size of 2D drawing in this view, 1 for the full screen layout
    /* 0x18 */ f32 spriteScaleY;  // the same for y
    /* 0x1C */ f32 zoomedSpriteScaleX;  // spriteScaleX * tan(base field of view / 2) / tan(field of view / 2) * scale of the projection matrix; for sprites in the world, whose size is divided by w
    /* 0x20 */ f32 zoomedSpriteScaleY;  // the same for y
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    f32 center_x;
    f32 center_y;
    u8 unknown3C[4];
    Vp viewports[2];
    f32 aspect; /* width / height */
    f32 base_x;
    f32 base_y;
    f32 scale_x;
    f32 scale_y;
    f32 value_x;
    f32 value_y;
    /* 0x7C */ f32 tangentPerPixelX;  // tangent of half the base field of view / half the width
    /* 0x80 */ f32 tangentPerPixelY;  // tangent of half the base field of view / half the height
    f32 field84;
    // the normals of the four side planes of the view, set by view_update_planes from half of value_x and value_y;
    // view_test_box tests a box against them
    Vec3f unk_88;
    Vec3f unk_94;
    Vec3f unk_A0;
    Vec3f unk_AC;
    u16 normalization;
    u8 unknownBA[2];
    f32 matrix[16];
    u8 unknownFC[4];
    Mtx matrices[2];
} GameRenderView;

extern GameRenderView *gViews;

#endif
