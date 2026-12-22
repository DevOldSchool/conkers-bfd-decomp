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
    u8 unk_01; /* set from the bounds check func_1501AE94 */
    u8 unknown02[2];
    f32 width;
    f32 height;
    f32 field0C; /* half of width */
    f32 field10; /* half of height */
    f32 unk_14; /* x scale of sprites and text drawn in this view */
    f32 unk_18; /* y scale of the same */
    f32 unk_1C;
    f32 unk_20;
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
    f32 unk_7C;
    f32 unk_80;
    f32 field84;
    u8 unknown88[0x30];
    u16 normalization;
    u8 unknownBA[2];
    f32 matrix[16];
    u8 unknownFC[4];
    Mtx matrices[2];
} GameRenderView;

extern GameRenderView *D_800BE628;

#endif
