#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/sky_gradient.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons.md
 */

typedef struct SkyGradientCommand { u32 w0, w1; } SkyGradientCommand;
void *view_set_scissor(void *, s16, s32, s32, s32, s32);
void *render_set_color_image(void *);
s32 texture_load_resolved(s32, ResolvedTexture *, s32, s32, s32, s32, s32, s32, s32, s32);
void matrix_to_fixed(void *, s32);
void matrix_multiply(void *, void *, void *);
void sky_build_rotation(void *, f32, f32, f32);

SkyGradientCommand *sky_draw_gradient(SkyGradientCommand *gdl, s32 arg1, s32 arg2, s32 arg3, f32 pitch, s32 arg5,
                                      f32 roll) {
    f32 rotation[16];
    f32 viewMatrix[16];
    s32 topOffset;
    s32 bottomOffset;
    s32 scroll;
    Vtx *vertices;
    ResolvedTexture gradient;

    if ((gLevel == LEVEL_WMP_VOLCANO_RACE) || (gLevel == LEVEL_W1_VOLCANO_RACE) || (gLevel == LEVEL_WMP_RAPTOR)) {
        topOffset = -0x62;
        bottomOffset = 0x27;
    } else {
        topOffset = -0x13;
        bottomOffset = 0x65;
    }
    gradient.image = (u32)gSkyData;
    gradient.width = 4;
    gradient.height = 0x100;
    gradient.format = 0;
    gradient.size = 3;
    gradient.frames = 0;
    { SkyGradientCommand *command = gdl++; command->w0 = 0xD7000002; command->w1 = 0xFFFFFFFF; }
    { SkyGradientCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { SkyGradientCommand *command = gdl++; command->w0 = 0xEF082C0F; command->w1 = 0x0F0A4004; }
    { SkyGradientCommand *command = gdl++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF279; }
    gdl = view_set_scissor(gdl, gViewCurrent, 0, 0, 0, 0);
    gdl = render_set_color_image(gdl);
    gdl = (SkyGradientCommand *) texture_load_resolved((s32) gdl, &gradient, 0, 0, 0, 0, 2, 0x100, 0x100, 3);
    sky_build_rotation(rotation, 0.0f, 0.0f, roll);
    matrix_multiply(rotation, gViews[gViewCurrent].matrix, viewMatrix);
    matrix_to_fixed(viewMatrix, (s32) (gSkyMatrices + (((gViewCurrent * 2) + gFrameBufferIndex) << 6)));
    scroll = (s32) (pitch * 81.0f);
    { SkyGradientCommand *command = gdl++; command->w0 = 0xDA380007; command->w1 = (u32) (gSkyMatrices + (((gViewCurrent * 2) + gFrameBufferIndex) << 6)); }
    { SkyGradientCommand *command = gdl++; command->w0 = 0xDA380003; command->w1 = (u32) &gMatrixIdentity; }
    { SkyGradientCommand *command = gdl++; command->w0 = 0xDB0E0000; command->w1 = gViews[gViewCurrent].normalization; }
    vertices = gSkyVertices[gViewCurrent][gFrameBufferIndex];
    vertices[1].v.tc[1] = ((topOffset + 0x100) << 5) + scroll;
    vertices[0].v.tc[1] = ((topOffset + 0x100) << 5) + scroll;
    vertices[3].v.tc[1] = ((bottomOffset + 0x1FF) << 5) + scroll;
    vertices[2].v.tc[1] = ((bottomOffset + 0x1FF) << 5) + scroll;
    { SkyGradientCommand *command = gdl++; command->w0 = 0x01004008; command->w1 = (u32) vertices; }
    { SkyGradientCommand *command = gdl++; command->w0 = 0x06000204; command->w1 = 0x406; }
    return gdl;
}
