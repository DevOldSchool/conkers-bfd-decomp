#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_FECC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct GameFECC0Command { u32 w0, w1; } GameFECC0Command;
void *view_set_scissor(void *, s16, s32, s32, s32, s32);
void *render_set_color_image(void *);
s32 texture_load_resolved(s32, ResolvedTexture *, s32, s32, s32, s32, s32, s32, s32, s32);
void matrix_to_fixed(void *, s32);
void matrix_multiply(void *, void *, void *);
void func_151102CC(void *, f32, f32, f32);

GameFECC0Command *func_150D1810(GameFECC0Command *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, f32 arg6) {
    f32 spC0[16];
    f32 sp80[16];
    s32 sp7C;
    s32 sp78;
    s32 scroll;
    Vtx *vertices;
    ResolvedTexture sp64;

    if ((gLevel == LEVEL_WMP_VOLCANO_RACE) || (gLevel == LEVEL_W1_VOLCANO_RACE) || (gLevel == LEVEL_WMP_RAPTOR)) {
        sp7C = -0x62;
        sp78 = 0x27;
    } else {
        sp7C = -0x13;
        sp78 = 0x65;
    }
    sp64.image = (u32)D_800DBE80;
    sp64.width = 4;
    sp64.height = 0x100;
    sp64.format = 0;
    sp64.size = 3;
    sp64.frames = 0;
    { GameFECC0Command *command = arg0++; command->w0 = 0xD7000002; command->w1 = 0xFFFFFFFF; }
    { GameFECC0Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { GameFECC0Command *command = arg0++; command->w0 = 0xEF082C0F; command->w1 = 0x0F0A4004; }
    { GameFECC0Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF279; }
    arg0 = view_set_scissor(arg0, gViewCurrent, 0, 0, 0, 0);
    arg0 = render_set_color_image(arg0);
    arg0 = (GameFECC0Command *) texture_load_resolved((s32) arg0, &sp64, 0, 0, 0, 0, 2, 0x100, 0x100, 3);
    func_151102CC(spC0, 0.0f, 0.0f, arg6);
    matrix_multiply(spC0, gViews[gViewCurrent].matrix, sp80);
    matrix_to_fixed(sp80, (s32) (D_800DBEB0 + (((gViewCurrent * 2) + gFrameBufferIndex) << 6)));
    scroll = (s32) (arg4 * 81.0f);
    { GameFECC0Command *command = arg0++; command->w0 = 0xDA380007; command->w1 = (u32) (D_800DBEB0 + (((gViewCurrent * 2) + gFrameBufferIndex) << 6)); }
    { GameFECC0Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32) &gMatrixIdentity; }
    { GameFECC0Command *command = arg0++; command->w0 = 0xDB0E0000; command->w1 = gViews[gViewCurrent].normalization; }
    vertices = gSkyVertices[gViewCurrent][gFrameBufferIndex];
    vertices[1].v.tc[1] = ((sp7C + 0x100) << 5) + scroll;
    vertices[0].v.tc[1] = ((sp7C + 0x100) << 5) + scroll;
    vertices[3].v.tc[1] = ((sp78 + 0x1FF) << 5) + scroll;
    vertices[2].v.tc[1] = ((sp78 + 0x1FF) << 5) + scroll;
    { GameFECC0Command *command = arg0++; command->w0 = 0x01004008; command->w1 = (u32) vertices; }
    { GameFECC0Command *command = arg0++; command->w0 = 0x06000204; command->w1 = 0x406; }
    return arg0;
}
