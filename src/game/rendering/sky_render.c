#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "game_functions.h"
#include <PR/gbi.h>
#include "game_render_view.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/rendering/sky_render.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 */

typedef struct SkyViewCommand {
    u32 w0;
    u32 w1;
} SkyViewCommand;

typedef struct SkyCommand *(*SkyDrawCallback)(struct SkyCommand *, f32, f32, f32, f32, f32, f32, s32);

struct SkyCommand *sky_clear_depth(struct SkyCommand *);
struct SkyCommand *sky_fill_rect(struct SkyCommand *, s32, s32, s32, s32, s32, s32, u8);
s32 sky_get_draw_limit(f32, f32, f32, f32, f32);
void *view_set_scissor(void *, s16, s32, s32, s32, s32);

SkyViewCommand *sky_draw_view(SkyViewCommand *gdl, s32 level) {
    s32 left;
    f32 pitch;
    f32 yaw;
    f32 roll;
    s32 limit;
    f32 x;
    f32 y;
    f32 z;

    gViewPrimitiveColors[0][0] = 0;
    gView0PrimitiveGreen = 0;
    gView0PrimitiveBlue = 0;
    gViewEnvironmentColors[0][0] = 0;
    gView0EnvironmentGreen = 0;
    gView0EnvironmentBlue = 0;
    gView1PrimitiveRed = 0;
    gView1PrimitiveGreen = 0;
    gView1PrimitiveBlue = 0;
    gView1EnvironmentRed = 0;
    gView1EnvironmentGreen = 0;
    gView1EnvironmentBlue = 0;
    gView2PrimitiveRed = 0;
    gView2PrimitiveGreen = 0;
    gView2PrimitiveBlue = 0;
    gView2EnvironmentRed = 0;
    gView2EnvironmentGreen = 0;
    gView2EnvironmentBlue = 0;
    gView3PrimitiveRed = 0;
    gView3PrimitiveGreen = 0;
    gView3PrimitiveBlue = 0;
    gView3EnvironmentRed = 0;
    gView3EnvironmentGreen = 0;
    gView3EnvironmentBlue = 0;
    { SkyViewCommand *command = gdl++; command->w0 = 0xD9FFF9FF; command->w1 = 0; }
    gdl = (SkyViewCommand *)sky_clear_depth((struct SkyCommand *)gdl);
    { SkyViewCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (gSkyClearBlack != 0) {
        gdl = (SkyViewCommand *)sky_fill_rect((struct SkyCommand *)gdl, 0, 0, gScreenWidth, gScreenHeight, 0, 0, 0);
    }
    if (gCutsceneState[0] == 1 && gCutsceneSkipSky != 0) {
        return gdl;
    }
    pitch = 360.0f - (gCameras[gViewCurrent].pitch + gViewShakeOffsets[gViewCurrent][1].x);
    while (pitch < -180.0f) {
        pitch += 360.0f;
    }
    while (pitch >= 180.0f) {
        pitch -= 360.0f;
    }
    yaw = 360.0f - (gCameras[gViewCurrent].viewYaw + gViewShakeOffsets[gViewCurrent][1].y);
    while (yaw < 0.0f) {
        yaw += 360.0f;
    }
    while (yaw >= 360.0f) {
        yaw -= 360.0f;
    }
    roll = gCameras[gViewCurrent].roll + gViewShakeOffsets[gViewCurrent][1].z;
    while (roll < -180.0f) {
        roll += 360.0f;
    }
    while (roll >= 180.0f) {
        roll -= 360.0f;
    }
    x = gCameras[gViewCurrent].position.x;
    y = gCameras[gViewCurrent].position.y;
    z = gCameras[gViewCurrent].position.z;
    if (gSkyUseDarkFill != 0) {
        left = (s32)gViews[gViewCurrent].left;
        return (SkyViewCommand *)sky_fill_rect((struct SkyCommand *)gdl,
                                                   left, (s32)gViews[gViewCurrent].top,
                                                   (s32)(gViews[gViewCurrent].right - 1.0f),
                                                   (s32)gViews[gViewCurrent].bottom, 0x16, 0x1C, 0x1B);
    }
    limit = sky_get_draw_limit(x, y, z, pitch, yaw);
    if (limit != 0) {
        gdl = (SkyViewCommand *)gSkyDrawCallbacks[gSceneHeader->mode]((struct SkyCommand *)gdl, x, y, z, pitch, yaw,
               roll, limit);
    }
    gdl = view_set_scissor(gdl, gViewCurrent, 0, 0, 0, 0);
    { SkyViewCommand *command = gdl++; command->w0 = 0xD9FFFFFF; command->w1 = 0x400; }
    return gdl;
}
void matrix_rotate(void *, f32, f32, f32);
void sky_build_rotation(void *, f32, f32, f32);
void matrix_multiply(void *, void *, void *);
void sky_build_rotation(void *matrix, f32 pitch, f32 yaw, f32 roll) {
    f32 rotation[16];

    matrix_rotate(matrix, 0.0f, yaw, 0.0f);
    matrix_rotate(rotation, pitch, 0.0f, 0.0f);
    matrix_multiply(matrix, rotation, matrix);
    matrix_rotate(rotation, 0.0f, 0.0f, roll);
    matrix_multiply(matrix, rotation, matrix);
}


void sky_build_view_matrix(s32 view, void *matrix, f32 pitch, f32 yaw, f32 roll) {
    sky_build_rotation(matrix, pitch, yaw, roll);
    matrix_multiply(matrix, gViews[view].matrix, matrix);
}
void *view_set_scissor(void *, s16, s32, s32, s32, s32);
void *render_fill_rect(void *, s32, s32, s32, s32);
typedef struct SkyCommand {
    u32 w0;
    u32 w1;
} SkyCommand;

SkyCommand *sky_fill_rect(SkyCommand *, s32, s32, s32, s32, s32, s32, u8);

SkyCommand *sky_draw_solid(SkyCommand *gdl, s32 arg1, s32 arg2, s32 arg3) {

    gdl = sky_fill_rect(gdl,
                         (s32)gViews[gViewCurrent].left,
                         (s32)gViews[gViewCurrent].top,
                         (s32)(gViews[gViewCurrent].right - 1.0f),
                         (s32)gViews[gViewCurrent].bottom,
                         gSkyFillColor[0], gSkyFillColor[1], gSkyFillColor[2]);
    if (gViewLastIndex != 0 && gViewCurrent == 0) {
        { SkyCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
        gdl = view_set_scissor(gdl, 0xFF, 0, 0, 0, 0);
        { SkyCommand *command = gdl++; command->w0 = 0xF7000000; command->w1 = 0x10001; }
        gdl = render_fill_rect(gdl, 0, (gScreenHeight >> 1) - 6, gScreenWidth, (gScreenHeight >> 1) + 6);
        if (gViewLastIndex != 1) {
            gdl = render_fill_rect(gdl, (gScreenWidth >> 1) - 1, 0, (gScreenWidth >> 1) + 1, gScreenHeight);
        }
    }
    return gdl;
}

void *render_set_color_image(void *);
void *render_fill_rect(void *, s32, s32, s32, s32);

#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E) | ((a) & 0x1))
SkyCommand *sky_fill_rect(SkyCommand *gdl, s32 ulx, s32 uly, s32 lrx,
                                 s32 lry, s32 red, s32 green, u8 blue) {
    { SkyCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { SkyCommand *command = gdl++; command->w0 = 0xEF302C0F; command->w1 = 4; }
    gdl = render_set_color_image(gdl);
    { SkyCommand *command = gdl++; command->w0 = 0xF7000000; command->w1 = (GPACK_RGBA5551((u8)red, (u8)green, blue, 1) << 16) | GPACK_RGBA5551((u8)red, (u8)green, blue, 1); }
    return render_fill_rect(gdl, ulx, uly, lrx, lry);
}

s32 sky_draw_level_fill(s32 gdl, s32 arg1, s32 arg2, s32 arg3) {
    u8 *fill;

    if ((gLevel == LEVEL_W2_LIFTTUNNEL) || (gLevel == LEVEL_W2_FLAMETUNNEL) ||
        ((gLevel == LEVEL_W1_ROCK_SOLID) &&
         (gCameras->actorExtension->currentAction == 3))) {
        fill = gSkyFillColor;
        gdl = (s32)sky_fill_rect((void *)gdl, 2, 0, gScreenWidth - 2,
                                   gScreenHeight, fill[0], fill[1], fill[2]);
    }
    return gdl;
}
/* Call context: view_set_scissor: unique active project prototype */
void * view_set_scissor(void *, s16, s32, s32, s32, s32);
void *render_set_color_image(void *);                        /* extern */
void *render_fill_rect(void *, s32, s32, s32, s32);    /* extern */

SkyCommand *sky_clear_depth(SkyCommand *gdl) {
    if (gViewCurrent == 0) {
        { SkyCommand *command = gdl++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
        { SkyCommand *command = gdl++; command->w0 = 0xEF302C0F; command->w1 = 4; }
        { SkyCommand *command = gdl++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFE793C; }
        { SkyCommand *command = gdl++; command->w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(gScreenWidth - 1, 0, 12); command->w1 = (u32)gDepthBuffer; }
        { SkyCommand *command = gdl++; command->w0 = 0xF7000000; command->w1 = 0xFFFCFFFC; }
        gdl = view_set_scissor(gdl, 0xFF, 0, 0, 0, 0);
        { SkyCommand *command = gdl++; command->w0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(gScreenWidth - 2, 14, 10) | _SHIFTL(gScreenHeight, 2, 10); command->w1 = _SHIFTL(2, 14, 10) | _SHIFTL(0, 2, 10); }
        { SkyCommand *command = gdl++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
        gdl = render_set_color_image(gdl);
        if (gViewLastIndex != 0) {
            { SkyCommand *command = gdl++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
            gdl = view_set_scissor(gdl, 0xFF, 0, 0, 0, 0);
            { SkyCommand *command = gdl++; command->w0 = 0xF7000000; command->w1 = 0x10001; }
            gdl = render_fill_rect(gdl, 0, (gScreenHeight >> 1) - 6, gScreenWidth, (gScreenHeight >> 1) + 6);
            if (gViewLastIndex != 1) {
                gdl = render_fill_rect(gdl, (gScreenWidth >> 1) - 1, 0, (gScreenWidth >> 1) + 1, gScreenHeight);
            }
            if (gPauseEndFrames != 0) {
                gdl = render_fill_rect(gdl, 0, 0, gScreenWidth, gScreenHeight);
            }
        }
    }
    return gdl;
}
s32 zone_test_actor_by_index(u32, u32);

s32 sky_get_draw_limit(f32 x, f32 y, f32 z, f32 pitch, f32 yaw) {
    s32 limit;

    switch (gLevel) {
    case LEVEL_THE_WINDMILL:
    case LEVEL_W1_WINDMILL_EXPLODED:
        limit = y * 40.0f / 1800.0f + 200.0f;
        break;
    case LEVEL_W1_DINO_ARENA:
        limit = y * 22.0f / 1800.0f + 113.0f;
        break;
    case LEVEL_W1_BARN_OUTSIDE:
        limit = y * 90.0f / 1800.0f + 150.0f;
        break;
    case LEVEL_W1_BULL_PADDOCK:
        if (y < 1600.0f && pitch > 26.0f) {
            limit = 0;
        } else {
            limit = y * 51.0f / 1800.0f + 134.0f;
        }
        break;
    case LEVEL_W1_DOG_FISH:
        if (z < -1100.0f) {
            limit = 0x140;
        } else if (pitch > 20.0f) {
            limit = 0;
        } else {
            limit = y * 54.0f / 1800.0f + 167.0f;
        }
        break;
    case LEVEL_W3_HORROR_INTRO:
        limit = 0x89;
        break;
    case LEVEL_W3_HAUNTED_HOUSE:
        if (z < -1650.0f || (x > 3495.0f && x < 4578.0f && z < 2960.0f)) {
            limit = 0x140;
        } else {
            limit = 0;
        }
        break;
    case LEVEL_W1_COG_LAND: {
        s32 flag = 0;

        if (zone_test_actor_by_index(0, 0x18) == 1) {
            if (zone_test_actor_by_index(0, 0x2E) == 0) {
                if (pitch > 0.0f) {
                    limit = 0;
                } else {
                    flag = 1;
                }
            } else {
                limit = 0;
            }
        } else {
            flag = 1;
        }
        if (flag) {
            if (y < 1218.0f) {
                limit = 0x1E;
            } else if (y < 2000.0f) {
                limit = 0xA0;
            } else {
                limit = 0x140;
            }
        }
    }
        break;
    case LEVEL_W2_HARBOUR:
        if (gCutsceneState[0] == 1 && (gCutsceneIndex[0] == 2 || gCutsceneIndex[0] == 1)) {
            limit = 0x140;
        } else if (y < 1900.0f) {
            limit = 0x10E;
        } else {
            limit = 0x140;
        }
        break;
    case LEVEL_W2_CANYON:
        limit = y * 34.0f / 1800.0f + 130.0f;
        break;
    case LEVEL_W2_TANK_FACTORY:
        limit = 0xA5;
        break;
    case LEVEL_W5_BANK_ENTRANCE:
        limit = 0x54;
        break;
    case LEVEL_WMP_MAIN_WAR:
        limit = y * 53.0f / 1800.0f + 139.0f;
        break;
    case LEVEL_WMP_BEACH_WAR:
        limit = y * 53.0f / 1800.0f + 139.0f;
        break;
    default:
        limit = 0x140;
        break;
    }
    return limit;
}
typedef struct SkyTile {
    s32 image;
    s32 index;
} SkyTile;

s32 flat_asset_load(s32, s32 *, s32, s32);
s32 view_test_box_current(f32 *, f32, f32, f32, f32, f32, f32);

SkyCommand *sky_draw_face_tiles(SkyCommand *gdl, Vtx **vertices, s32 textureBase, s32 arg3, s32 arg4,
                                 u32 width, u32 height, u32 tileWidth, u32 tileHeight, f32 cornerX, f32 cornerY,
                                 f32 cornerZ, u8 axis, f32 *rotation, s32 limit, s32 *vertexCount, s32 *vertexBase,
                                 SkyTile *slots, s32 *previousTile, u8 *loadAdds, u8 *loadShifts, s16 *paletteOffsets,
                                 u8 *paletteCounts, u8 *tileIds, s32 faceSlot) {
    Vtx *vtxBase;
    s32 row;
    s32 col;
    s32 lastTile;
    s32 y;
    s32 u;
    s32 v;
    s32 x0;
    s32 y0;
    s32 z0;
    s32 x1;
    s32 y1;
    s32 z1;
    s32 x2;
    s32 y2;
    s32 z2;
    s32 x3;
    s32 y3;
    s32 z3;
    f32 cx;
    f32 cy;
    f32 cz;
    s32 rows;
    s32 cols;
    s32 x;
    s32 visible;
    s32 texture;
    s32 image;
    s32 slot;
    s32 i;
    s32 entry;
    s32 colIndex;
    s32 rowIndex;
    s32 tile;
    s32 tcS;
    s32 tcT;
    s32 count;
    s32 batch;
    s32 stepX = tileWidth * 8;
    s32 stepY = tileHeight * 8;

    vtxBase = *vertices;
    count = *vertexCount;
    batch = *vertexBase;
    lastTile = *previousTile;
    cornerX *= 8.0f;
    cornerY *= 8.0f;
    cornerZ *= 8.0f;
    if (axis == 'x') {
        u = cornerZ;
        v = cornerY;
    } else if (axis == 'y') {
        u = cornerX;
        v = cornerZ;
    } else if (axis == 'z') {
        u = cornerX;
        v = cornerY;
    }
    rowIndex = 0;
    rows = height / tileHeight;
    cols = width / tileWidth;
    if (faceSlot < 4) {
        if (limit > 320) {
            limit = 320;
        }
        limit = (limit * rows + 319) / 320;
    } else {
        limit = 0x7FFF;
    }
    y = v - stepY;
    for (row = 0; row < height; row += tileHeight, y -= stepY, rowIndex++) {
        colIndex = 0;
        for (col = 0, x = u; col < width; col += tileWidth, colIndex++, x += stepX) {
            switch (axis) {
                case 'X':
                case 'x':
                    x0 = x1 = x2 = x3 = cornerX;
                    y0 = y;
                    z0 = x;
                    y1 = y + stepY;
                    z1 = x + stepX;
                    y2 = y;
                    z2 = x + stepX;
                    y3 = y + stepY;
                    z3 = x;
                    break;
                case 'Y':
                case 'y':
                    y0 = y1 = y2 = y3 = cornerY;
                    x0 = x;
                    z0 = y;
                    x1 = x + stepX;
                    z1 = y + stepY;
                    x2 = x + stepX;
                    z2 = y;
                    x3 = x;
                    z3 = y + stepY;
                    break;
                case 'Z':
                case 'z':
                    z0 = z1 = z2 = z3 = cornerZ;
                    x0 = x;
                    y0 = y;
                    x1 = x + stepX;
                    y1 = y + stepY;
                    x2 = x + stepX;
                    y2 = y;
                    x3 = x;
                    y3 = y + stepY;
                    break;
            }
            cx = (x0 + x1) >> 1;
            cy = (y0 + y1) >> 1;
            cz = (z0 + z1) >> 1;
            visible = view_test_box_current(rotation, cx, cy, cz, stepX, stepY, 20000.0f);
            if (visible != 0 &&
                (gSkyLoadBeyondLimit != 0 || rowIndex < limit)) {
                texture = colIndex * rows + textureBase + rowIndex;
                if (gSkyUseHarbourReturnTiles != 0 && gSceneHeader->selection == 1 && faceSlot == 2 && rowIndex >= 4 &&
                    rowIndex < 7 && colIndex >= 2 && colIndex < 4) {
                    texture = (s32)&gSkyHarbourReturnFirstId[(colIndex - 2) * 3 + rowIndex - 4];
                }
                image = flat_asset_load(texture, NULL, 3, 0);
                if (gSkyLoadBeyondLimit != 0 && rowIndex >= limit) {
                    continue;
                } else {
                    tcT = (u16)(s32)((tileHeight + 0.5f) * 32.0f);
                    tcS = (u16)(s32)((tileWidth + 0.5f) * 32.0f);
                    if (axis == 'y' && (col == 0 || col == width - tileWidth)) {
                        x0 -= 3;
                        x3 -= 3;
                        x1 += 3;
                        x2 += 3;
                        z0 -= 3;
                        z1 += 3;
                        z2 -= 3;
                        z3 += 3;
                    }
                    vtxBase[batch + count].v.ob[0] = x0;
                    vtxBase[batch + count].v.ob[1] = y0;
                    vtxBase[batch + count].v.ob[2] = z0;
                    vtxBase[batch + count].v.tc[1] = 0x10;
                    vtxBase[batch + count].v.tc[0] = 0x10;
                    vtxBase[batch + count].v.flag = 0;
                    vtxBase[batch + count + 1].v.ob[0] = x2;
                    vtxBase[batch + count + 1].v.ob[1] = y2;
                    vtxBase[batch + count + 1].v.ob[2] = z2;
                    vtxBase[batch + count + 1].v.tc[1] = 0x10;
                    vtxBase[batch + count + 1].v.tc[0] = tcS;
                    vtxBase[batch + count + 1].v.flag = 0;
                    vtxBase[batch + count + 2].v.ob[0] = x1;
                    vtxBase[batch + count + 2].v.ob[1] = y1;
                    vtxBase[batch + count + 2].v.ob[2] = z1;
                    vtxBase[batch + count + 2].v.tc[1] = tcT;
                    vtxBase[batch + count + 2].v.tc[0] = tcS;
                    vtxBase[batch + count + 2].v.flag = 0;
                    vtxBase[batch + count + 3].v.ob[0] = x3;
                    vtxBase[batch + count + 3].v.ob[1] = y3;
                    vtxBase[batch + count + 3].v.ob[2] = z3;
                    vtxBase[batch + count + 3].v.tc[1] = tcT;
                    vtxBase[batch + count + 3].v.tc[0] = 0x10;
                    vtxBase[batch + count + 3].v.flag = 0;
                }
                slot = count >> 2;
                slots[slot].image = image;
                slots[slot].index =
                    *(colIndex * rows + rowIndex + faceSlot * cols * rows + (u8 *)gSkyData);
                count += 4;
                if (count == 16) {
                    gSPVertex(gdl++, &vtxBase[batch], 16, 0);
                    for (i = 0; i < 16; i += 4) {
                        entry = i >> 2;
                        tile = slots[entry].index;
                        gDPPipeSync(gdl++);
                        gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, slots[entry].image);
                        gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, ((loadAdds[tile] + 0x800) >> loadShifts[tile]) - 1,
                                     0);
                        gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1,
                                           slots[entry].image + paletteOffsets[tile]);
                        gDPLoadSync(gdl++);
                        gDPLoadTLUTCmd(gdl++, 6, paletteCounts[tile]);
                        if (tile != lastTile) {
                            lastTile = tile;
                            gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, tileIds[tile], 1);
                        }
                        gSP1Triangle(gdl++, i + 2, i, i + 1, 0);
                        gSP1Triangle(gdl++, i + 3, i, i + 2, 0);
                    }
                    count = 0;
                    batch += 16;
                }
            }
        }
    }
    *vertexCount = count;
    *vertexBase = batch;
    *vertices = vtxBase;
    return gdl;
}

void memory_free(s32);
void flat_asset_release(s32);
void sky_generate_points(void);
s32 asset_load_path(void **, s32, ...);

void sky_set_selection(s32 selection) {
    s32 i;

    if (selection == 1) {
        gSceneHeader->mode = 1;
        if (gSkyData != 0) {
            memory_free((s32) gSkyData);
        }
        sky_generate_points();
        return;
    }
    if ((selection != gSceneHeader->selection) && (gSceneHeader->mode == 4)) {
        i = 0;
        if (gMemoryExpanded != 0) {
            do {
                flat_asset_release(*gSkyFaceBases[gSceneHeader->selection] + i);
                i++;
            } while (i != 0x168);
        }
        memory_free((s32) gSkyData);
        gSceneHeader->selection = (u8) selection;
        asset_load_path(&gSkyData, 2, 0xD, gSceneHeader->selection);
    }
}
/* Call context: memory_alloc: unique active project prototype */
void * memory_alloc(s32, s32, s32, s32);
f32 math_cos(f32);                             /* extern */
f32 math_sin(f32);                             /* extern */
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void sky_generate_points(void) {
    s32 i;
    struct { u16 x, y, z; u8 kind, alpha; } *points;

    gSkyData = memory_alloc(0xFA00, 1, 0, 0);
    points = gSkyData;
    for (i = 0; i < 8000; i++) {
        f32 radius;
        f32 azimuth;
        f32 elevationSample;
        f32 elevation;
        s32 height;
        union { f32 value; u16 half[2]; } coordinate;

        azimuth = (f32) (random_u32() % 36000U) * 0.00017453292f;
        elevationSample = (f32) (s32) ((random_u32() % 1584400U) - 0xC1624) * 0.01f;
        if (elevationSample >= 0.0f) {
            elevation = 89.0f - sqrtf(elevationSample);
        } else {
            elevation = sqrtf(-elevationSample) + -89.0f;
        }
        elevation *= 0.017453292f;
        height = (s32) (math_sin(elevation) * 256.0f);
        coordinate.value = (f32) height;
        points[i].y = coordinate.half[0];
        radius = sqrtf((f32) (0x10000 - (height * height)));
        coordinate.value = (f32) (s32) (math_sin(azimuth) * radius);
        points[i].x = coordinate.half[0];
        coordinate.value = (f32) (s32) (math_cos(azimuth) * radius);
        points[i].z = coordinate.half[0];
        points[i].alpha = (s8) ((random_u32() % 191U) + 0x40);
        points[i].kind = (s8) (random_u32() % 5U);
    }
}
typedef struct SkyFace {
    u16 width;
    u16 height;
    s16 x0;
    s16 y0;
    s16 z0;
    s16 x1;
    s16 y1;
    s16 z1;
} SkyFace;

void matrix_to_fixed(void *, s32);
SkyCommand *sky_draw_face_tiles(SkyCommand *, Vtx **, s32, s32, s32, u32, u32, u32, u32, f32, f32, f32, u8, f32 *,
                                s32, s32 *, s32 *, SkyTile *, s32 *, u8 *, u8 *, s16 *, u8 *, u8 *, s32);
/* Size and corner coordinates of the six panels.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const SkyFace sSkyFaces[6] = {
    { 360, 360, -180, 180, -180, 180, -180, -180 },
    { 360, 360, -180, 180, -180, -180, -180, 180 },
    { 360, 360, -180, 180, 180, 180, -180, 180 },
    { 360, 360, 180, 180, -180, 180, -180, 180 },
    { 360, 360, -180, 180, 180, 180, 180, -180 },
    { 360, 360, -180, -180, 180, 180, -180, -180 },
};

struct SkyCommand *sky_draw_tiled(struct SkyCommand *, f32, f32, f32, f32, f32, f32, s32);
void sky_draw_points(void *, s32, s32, s32, f32, f32, f32);

/*
 * This unit's .data section, 0x80089130-0x800891FE plus end-of-object padding
 * to 0x80089200 (partial: the start is fixed by the pointer table, the
 * unreferenced record at 0x80089200 is in game_13F9D0). level_geometry and menu_and_hud_draw
 * also read gSkyFaceBases. sky_draw_tiled's local array initializers follow these
 * tables at 0x800891EC-0x800891FD, so the tables are defined before it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gSkyFaceBaseSets[7][5] = {
    { 0x17E1, 0x1829, 0x1799, 0x1871, 0x18B9 },
    { 0x1679, 0x16C1, 0x162B, 0x1709, 0x1751 },
    { 0x1CCB, 0x1D13, 0x1C83, 0x1D5B, 0x1DA3 },
    { 0x1949, 0x1991, 0x1901, 0x19D9, 0x1A21 },
    { 0x147B, 0x150B, 0x12CB, 0x159B, 0x15E3 },
    { 0x135B, 0x13A3, 0x1313, 0x13EB, 0x1433 },
    { 0x1AB1, 0x1AF9, 0x1A69, 0x1B41, 0x1B89 },
};
s32 *gSkyFaceBases[] = {
    gSkyFaceBaseSets[0], gSkyFaceBaseSets[1], gSkyFaceBaseSets[2], gSkyFaceBaseSets[3],
    gSkyFaceBaseSets[4], gSkyFaceBaseSets[6], gSkyFaceBaseSets[5],
};
SkyDrawCallback gSkyDrawCallbacks[] = {
    (SkyDrawCallback)sky_draw_solid,
    (SkyDrawCallback)sky_draw_points,
    (SkyDrawCallback)sky_draw_gradient,
    (SkyDrawCallback)sky_draw_level_fill,
    sky_draw_tiled,
};

SkyCommand *sky_draw_tiled(SkyCommand *gdl, f32 arg1, f32 arg2, f32 arg3, f32 pitch, f32 yaw,
                                 f32 roll, s32 limit) {
    s32 i;
    s32 end;
    s32 start;
    s32 axis;
    s32 slot;
    const SkyFace *panel;
    s32 *textures;
    f32 rotation[16];
    f32 viewMatrix[16];
    Vtx *vertices;
    s32 vertexCount;
    s32 vertexBase;
    SkyTile slots[4];
    s32 j;
    s32 lastTile;
    f32 fov;
    u8 color[3];
    u8 loadAdds[2] = { 1, 4 };
    u8 loadShifts[2] = { 1, 2 };
    s16 paletteOffsets[2] = { 0x800, 0x400 };
    u8 paletteCounts[2] = { 0xFF, 0x0F };
    u8 tileIds[2] = { 0, 1 };

    { SkyCommand *command = gdl++; command->w0 = 0xD7000002; command->w1 = -1; }
    gdl = view_set_scissor(gdl, gViewCurrent, 0, 0, 0, 0);
    gdl = render_set_color_image(gdl);
    if (gViewLastIndex != 1) {
        fov = 80.0f;
    } else {
        fov = 95.0f;
    }
    if (gLevel == LEVEL_W3_HORROR_INTRO) {
        yaw -= 119.0f;
        if (yaw < 0.0f) {
            yaw += 360.0f;
        }
    } else if (gLevel == LEVEL_W3_HAUNTED_HOUSE ||
               (gLevel == LEVEL_W2_HARBOUR && gCutsceneState[0] == 1 && (gCutsceneIndex[0] == 2 || gCutsceneIndex[0] == 1))) {
        gdl = sky_fill_rect(gdl, (s32)gViews[gViewCurrent].left, (s32)gViews[gViewCurrent].top,
                            (s32)(gViews[gViewCurrent].right - 1.0f),
                             (s32)gViews[gViewCurrent].bottom, 0, 0, 0);
    }
    color[0] = gSceneHeader->color[0];
    color[1] = gSceneHeader->color[1];
    color[2] = gSceneHeader->color[2];
    { SkyCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (color[0] + color[1] + color[2] == 0x2FD) {
        { SkyCommand *command = gdl++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF279; }
    } else {
        { SkyCommand *command = gdl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(color[0], 24, 8) | _SHIFTL(color[1], 16, 8) | _SHIFTL(color[2], 8, 8) | _SHIFTL(0xFF, 0, 8); }
        { SkyCommand *command = gdl++; command->w0 = 0xFC129A25; command->w1 = 0xFF37FFFF; }
    }
    { SkyCommand *command = gdl++; command->w0 = 0xEF08AC0F; command->w1 = 0x0F0A4004; }
    { SkyCommand *command = gdl++; command->w0 = 0xF5500000; command->w1 = 0x07000000; }
    { SkyCommand *command = gdl++; command->w0 = 0xF5481000; command->w1 = 0x00080200; }
    { SkyCommand *command = gdl++; command->w0 = 0xF2000000; command->w1 = 0x000F407C; }
    { SkyCommand *command = gdl++; command->w0 = 0xF5400800; command->w1 = 0x01080200; }
    { SkyCommand *command = gdl++; command->w0 = 0xF2000000; command->w1 = 0x010F407C; }
    { SkyCommand *command = gdl++; command->w0 = 0xF5000100; command->w1 = 0x06000000; }
    sky_build_rotation(rotation, pitch, yaw, roll);
    matrix_multiply(rotation, gViews[gViewCurrent].matrix, viewMatrix);
    matrix_to_fixed(viewMatrix, (s32)(gSkyMatrices + ((gViewCurrent * 2 + gFrameBufferIndex) << 6)));
    { SkyCommand *command = gdl++; command->w0 = 0xDA380007; command->w1 = (u32)(gSkyMatrices + ((gViewCurrent * 2 + gFrameBufferIndex) << 6)); }
    { SkyCommand *command = gdl++; command->w0 = 0xDA380003; command->w1 = (u32)&gMatrixIdentity; }
    { SkyCommand *command = gdl++; command->w0 = 0xDB0E0000; command->w1 = gViews[gViewCurrent].normalization; }
    textures = gSkyFaceBases[gSceneHeader->selection];
    vertexCount = 0;
    vertexBase = 0;
    vertices = gSkyVertices[gViewCurrent][gFrameBufferIndex];
    lastTile = -1;
    if (limit < 0) {
        limit = 0;
    }
    end = (gLevel == LEVEL_W1_BARN_OUTSIDE) ? 6 : 5;
    start = (gLevel != LEVEL_W1_VOLCANO_INSIDE) ? 0 : 4;
    for (i = start; i < end; i++) {
        switch (i) {
            case 0:
                if ((yaw <= 180.0f && fov < yaw) || (180.0f < yaw && yaw < 360.0f - fov)) {
                    continue;
                }
                break;
            case 1:
                if (270.0f + fov < yaw || yaw < 270.0f - fov) {
                    continue;
                }
                break;
            case 2:
                if (180.0f + fov < yaw || yaw < 180.0f - fov) {
                    continue;
                }
                break;
            case 3:
                if (90.0f + fov < yaw || yaw < 90.0f - fov) {
                    continue;
                }
                break;
            case 4:
                if (-90.0f + fov < pitch || pitch < -90.0f - fov) {
                    continue;
                }
                break;
            case 5:
                if (90.0f + fov < pitch || pitch < 90.0f - fov || limit < 300) {
                    continue;
                }
                break;
        }
        panel = &sSkyFaces[i];
        if (panel->x1 == panel->x0) {
            axis = 0x78;
        } else if (panel->y1 == panel->y0) {
            axis = 0x79;
        } else {
            axis = 0x7A;
        }
        slot = (i == 5) ? 0 : i;
        gdl = sky_draw_face_tiles(gdl, &vertices, textures[slot], 0, 2, panel->width, panel->height, 0x3C, 0x1E,
                             panel->x0, panel->y0, panel->z0, axis, rotation, limit, &vertexCount,
                             &vertexBase, slots, &lastTile, loadAdds, loadShifts, paletteOffsets, paletteCounts,
                                 tileIds, slot);
    }
    if (vertexCount != 0) {
        { SkyCommand *command = gdl++; command->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL(vertexCount, 12, 8) | _SHIFTL(vertexCount, 1, 7); command->w1 = (u32)&vertices[vertexBase]; }
        for (j = 0; j < vertexCount; j += 4) {
            s32 tile = slots[j >> 2].index;

            { SkyCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
            { SkyCommand *command = gdl++; command->w0 = 0xFD100000; command->w1 = slots[j >> 2].image; }
            { SkyCommand *command = gdl++; command->w0 = 0xF3000000; command->w1 = 0x077FF000; }
            { SkyCommand *command = gdl++; command->w0 = 0xFD100000; command->w1 = slots[j >> 2].image + paletteOffsets[tile]; }
            { SkyCommand *command = gdl++; command->w0 = 0xE6000000; command->w1 = 0; }
            { SkyCommand *command = gdl++; command->w0 = 0xF0000000; command->w1 = _SHIFTL(6, 24, 3) | _SHIFTL(paletteCounts[tile], 14, 10); }
            if (tile != lastTile) {
                lastTile = tile;
                { SkyCommand *command = gdl++; command->w0 = _SHIFTL(0xD7, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 11, 3) | _SHIFTL(tileIds[tile], 8, 3) | _SHIFTL(1, 1, 7); command->w1 = -1; }
            }
            { SkyCommand *command = gdl++; command->w0 = ((((j + 2) * 2) & 0xFF) << 16) | (((j * 2) & 0xFF) << 8) | (((j + 1) * 2) & 0xFF) | 0x05000000; command->w1 = 0; }
            { SkyCommand *command = gdl++; command->w0 = ((((j + 3) * 2) & 0xFF) << 16) | (((j * 2) & 0xFF) << 8) | (((j + 2) * 2) & 0xFF) | 0x05000000; command->w1 = 0; }
        }
    }
    return gdl;
}
