#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "PR/mbi.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/rendering/level_draw.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */


typedef struct {
    u32 words[0x10];
} ViewProjectionWork;

void matrix_multiply(void *, void *, void *);
void guMtxL2F(void *, s32);
void view_update_planes(s32);

void view_update_projections(void) {
    s16 i;
    ViewProjectionWork projection;

    for (i = 0; i <= gViewLastIndex; i++) {
        guMtxL2F(&projection, (s32)&gViews[i].matrices[gFrameBufferIndex]);
        guMtxL2F(gViewMatricesFloat + i * 64, (s32)(gViewMatrices[gFrameBufferIndex] + (i << 6)));
        matrix_multiply(gViewMatricesFloat + i * 64, &projection, gViewProjectionMatrices[i]);
        view_update_planes(i);
    }
}

typedef struct ViewMatrixCommand {
    u32 word0;
    u32 word1;
} ViewMatrixCommand;

ViewMatrixCommand *view_load_matrices(ViewMatrixCommand *gdl, s32 view) {
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xE7000000; command->word1 = 0; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xF9000000; command->word1 = 1; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xDA380003; command->word1 = (s32)&gMatrixIdentity; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xDB0E0000; command->word1 = gViews[view].normalization; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xDB040004; command->word1 = 3; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xDB04000C; command->word1 = 3; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xDB040014; command->word1 = 0xFFFD; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xDB04001C; command->word1 = 0xFFFD; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xD9EFFFFF; command->word1 = 0; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xDA380007; command->word1 = (s32)&gViews[view].matrices[gFrameBufferIndex]; }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xDA380005; command->word1 = (s32)(gViewMatrices[gFrameBufferIndex] + (view << 6)); }
    { ViewMatrixCommand *command = gdl++; command->word0 = 0xEF082C3F; command->word1 = 0x552230; }
    return gdl;
}

void view_update_scale(s32 view) {
    gViewScaleX = gViews[view].baseScaleX + (((gViews[view].fovX / gViews[view].baseFovX) - 1.0f) * -1.0f);
    gViewScaleY = gViews[view].baseScaleY + (((gViews[view].fovY / gViews[view].baseFovY) - 1.0f) * -1.0f);
}

void view_update_tint(s32);
Gfx *render_set_tint_colors(Gfx *, s32, s32, s32);
Gfx *fog_display_list_passthrough(Gfx *, s32);
Gfx *level_w1_dino_arena_draw(Gfx *);
Gfx *level_wmp_heist_draw(Gfx *);
Gfx *level_w2_harbour_draw(Gfx *);
Gfx *level_w1_poo_boss_draw(Gfx *);
Gfx *level_wmp_volcano_race_draw(Gfx *);
void collision_select_layer(s32);
struct Game18A8F0LightOutput;
Gfx *lights_draw_nearest(Gfx *, s32, s32, s32, s32, u32, struct Game18A8F0LightOutput *, s32,
                   Ambient *, u8 *, s32, u8 *, s32, PointLight **);
Gfx *visibility_filter_level_list(Gfx *, Gfx *, u8 *, s32, s32, s32);
Gfx *visibility_filter_tri1_commands(Gfx *, Gfx *, u8 *, s32, s32, s32);
Gfx *camera_copy_depth_row(Gfx *, Camera *);
Gfx *lights_write_commands(Gfx *, const struct Game18A8F0LightOutput *, u8, u8, const Ambient *);
Gfx *depth_samples_process(Gfx *, s32);

Gfx *level_draw(Gfx *gdl, s16 viewport) {
    Camera *player;
    s32 skip;

    player = &gCameras[viewport];
    gGraphicsStartWithPrimary = 1;
    skip = 0;
    if (gCutsceneState[0] == 1 && gCutsceneHideLevel != 0) {
        skip = 1;
    }
    if (gPlayersOutMask & (1 << viewport)) {
        skip = 1;
    }
    gdl = (Gfx *)view_load_matrices((ViewMatrixCommand *)gdl, viewport);
    gSPLookAtX(gdl++, &gViewLookAt[gFrameBufferIndex].l[0]);
    gSPLight(gdl++, &gViewLookAt[gFrameBufferIndex].l[1], 1);
    view_update_tint(viewport);
    gdl = render_set_tint_colors(gdl, 0xFF, 0xFF, viewport);
    gdl = fog_display_list_passthrough(gdl, 1);
    gSPMatrix(gdl++, &gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    if (skip == 0) {
        switch (gLevel) {
        case LEVEL_W1_DINO_ARENA:
            gdl = level_w1_dino_arena_draw(gdl);
            break;
        case LEVEL_WMP_HEIST:
            gdl = level_wmp_heist_draw(gdl);
            break;
        case LEVEL_W2_HARBOUR:
            gdl = level_w2_harbour_draw(gdl);
            break;
        case LEVEL_W1_POO_BOSS:
            gdl = level_w1_poo_boss_draw(gdl);
            break;
        case LEVEL_WMP_VOLCANO_RACE:
            gdl = level_wmp_volcano_race_draw(gdl);
            break;
        }
    }
    collision_select_layer(0);
    if (gAmbientLightChanged == 0) {
        gDma2p(gdl++, G_MOVEMEM, &gLevelAmbientLights[viewport][gFrameBufferIndex], 48, G_MV_LIGHT, G_MVO_L2);
    }
    gdl = lights_draw_nearest(gdl, viewport, (s32)gCameras[viewport].position.x,
                        (s32)gCameras[viewport].position.y, (s32)gCameras[viewport].position.z, 0,
                        (struct Game18A8F0LightOutput *)gLevelLightBuffers[viewport], gLevelLightMax,
                        &gLevelAmbientLights[viewport][gFrameBufferIndex], &gLevelLightCount, 1, NULL, 0x25, gLevelLights);
    if (skip == 0) {
        if (gLevel != LEVEL_INTRO_CUTSCENE) {
            if (gLevelTreeDrawEnabled != 0) {
                gDPPipeSync(gdl++);
                if (gCollisionTreesReady != 0) {
                    if (gLevel != LEVEL_W1_DINO_ARENA && gLevel != LEVEL_WMP_VOLCANO_RACE && gLevel != LEVEL_W1_VOLCANO_RACE) {
                        gdl = visibility_filter_level_list(gLevelDisplayLists[0], gdl,
                                                           gViewMatricesFloat + viewport * 64, 0, 0, 1 << viewport);
                    } else {
                        gSPDisplayList(gdl++, gLevelDisplayLists[0]);
                    }
                    if (gLevelSecondaryDisplayList != NULL) {
                        gDPPipeSync(gdl++);
                        gdl = render_set_tint_colors(gdl, 0xFF, 0xFF, viewport);
                        gdl = fog_display_list_passthrough(gdl, 1);
                        if (gLevel == LEVEL_W1_POO_BOSS) {
                            gdl = level_w1_poo_boss_draw(gdl);
                        }
                        gSPDisplayList(gdl++, gLevelSecondaryDisplayList);
                    }
                    gGraphicsStartWithPrimary = 0;
                    if (player->depthRowValid != 0 && (player->availableModes & 8)) {
                        gdl = camera_copy_depth_row(gdl, player);
                        gDPPipeSync(gdl++);
                    }
                } else {
                    gSPDisplayList(gdl++, gLevelDisplayLists[0]);
                }
            } else if (gLevelTreeDrawEnabled != 0) {
                gdl = visibility_filter_tri1_commands(gLevelDisplayLists[0], gdl, gViewMatricesFloat + viewport * 64, 0, 0, 0);
            } else {
                gSPDisplayList(gdl++, gLevelDisplayLists[0]);
            }
        }
        gdl = lights_write_commands(gdl, (struct Game18A8F0LightOutput *)gLevelLightBuffers[viewport],
                            gLevelLightMax, gLevelLightCount, &gLevelAmbientLights[viewport][gFrameBufferIndex]);
        if (gLevelThirdDisplayList != NULL) {
            gDPPipeSync(gdl++);
            gdl = render_set_tint_colors(gdl, 0xFF, 0xFF, viewport);
            gSPDisplayList(gdl++, gLevelThirdDisplayList);
        }
    }
    gdl = depth_samples_process(gdl, viewport);
    gDPPipeSync(gdl++);
    return gdl;
}
