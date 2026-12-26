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
 * Reviewed source unit: src/game/game_13D350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 */

typedef struct Game13D350ViewWord {
    u32 w0;
    u32 w1;
} Game13D350ViewWord;

typedef struct Game13D350Command *(*Game13D350ViewDraw)(struct Game13D350Command *, f32, f32, f32, f32, f32, f32, s32);

struct Game13D350Command *func_151106A8(struct Game13D350Command *);
struct Game13D350Command *func_15110544(struct Game13D350Command *, s32, s32, s32, s32, s32, s32, u8);
s32 func_151108C4(f32, f32, f32, f32, f32);
void *view_set_scissor(void *, s16, s32, s32, s32, s32);

Game13D350ViewWord *func_1510FEA0(Game13D350ViewWord *arg0, s32 level) {
    s32 left;
    f32 pitch;
    f32 yaw;
    f32 roll;
    s32 visible;
    f32 x;
    f32 y;
    f32 z;

    D_800D9B68[0][0] = 0;
    D_800D9B69 = 0;
    D_800D9B6A = 0;
    D_800D9B78[0][0] = 0;
    D_800D9B79 = 0;
    D_800D9B7A = 0;
    D_800D9B6B = 0;
    D_800D9B6C = 0;
    D_800D9B6D = 0;
    D_800D9B7B = 0;
    D_800D9B7C = 0;
    D_800D9B7D = 0;
    D_800D9B6E = 0;
    D_800D9B6F = 0;
    D_800D9B70 = 0;
    D_800D9B7E = 0;
    D_800D9B7F = 0;
    D_800D9B80 = 0;
    D_800D9B71 = 0;
    D_800D9B72 = 0;
    D_800D9B73 = 0;
    D_800D9B81 = 0;
    D_800D9B82 = 0;
    D_800D9B83 = 0;
    { Game13D350ViewWord *command = arg0++; command->w0 = 0xD9FFF9FF; command->w1 = 0; }
    arg0 = (Game13D350ViewWord *)func_151106A8((struct Game13D350Command *)arg0);
    { Game13D350ViewWord *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (D_800BE635 != 0) {
        arg0 = (Game13D350ViewWord *)func_15110544((struct Game13D350Command *)arg0, 0, 0, gScreenWidth, gScreenHeight, 0, 0, 0);
    }
    if (gCutsceneState[0] == 1 && D_800C3681 != 0) {
        return arg0;
    }
    pitch = 360.0f - (gCameras[gViewCurrent].pitch + D_800DCDE0[gViewCurrent][1].x);
    while (pitch < -180.0f) {
        pitch += 360.0f;
    }
    while (pitch >= 180.0f) {
        pitch -= 360.0f;
    }
    yaw = 360.0f - (gCameras[gViewCurrent].viewYaw + D_800DCDE0[gViewCurrent][1].y);
    while (yaw < 0.0f) {
        yaw += 360.0f;
    }
    while (yaw >= 360.0f) {
        yaw -= 360.0f;
    }
    roll = gCameras[gViewCurrent].roll + D_800DCDE0[gViewCurrent][1].z;
    while (roll < -180.0f) {
        roll += 360.0f;
    }
    while (roll >= 180.0f) {
        roll -= 360.0f;
    }
    x = gCameras[gViewCurrent].position.x;
    y = gCameras[gViewCurrent].position.y;
    z = gCameras[gViewCurrent].position.z;
    if (D_800C3682 != 0) {
        left = (s32)gViews[gViewCurrent].left;
        return (Game13D350ViewWord *)func_15110544((struct Game13D350Command *)arg0,
                                                   left, (s32)gViews[gViewCurrent].top,
                                                   (s32)(gViews[gViewCurrent].right - 1.0f),
                                                   (s32)gViews[gViewCurrent].bottom, 0x16, 0x1C, 0x1B);
    }
    visible = func_151108C4(x, y, z, pitch, yaw);
    if (visible != 0) {
        arg0 = (Game13D350ViewWord *)D_800891D8[gSceneHeader->mode]((struct Game13D350Command *)arg0, x, y, z, pitch, yaw, roll, visible);
    }
    arg0 = view_set_scissor(arg0, gViewCurrent, 0, 0, 0, 0);
    { Game13D350ViewWord *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x400; }
    return arg0;
}
void matrix_rotate(void *, f32, f32, f32);
void func_151102CC(void *, f32, f32, f32);
void matrix_multiply(void *, void *, void *);
void func_151102CC(void *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp28[16];

    matrix_rotate(arg0, 0.0f, arg2, 0.0f);
    matrix_rotate(sp28, arg1, 0.0f, 0.0f);
    matrix_multiply(arg0, sp28, arg0);
    matrix_rotate(sp28, 0.0f, 0.0f, arg3);
    matrix_multiply(arg0, sp28, arg0);
}


void func_15110360(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4) {
    func_151102CC(arg1, arg2, arg3, arg4);
    matrix_multiply(arg1, gViews[arg0].matrix, arg1);
}
void *view_set_scissor(void *, s16, s32, s32, s32, s32);
void *render_fill_rect(void *, s32, s32, s32, s32);
typedef struct Game13D350Command {
    u32 w0;
    u32 w1;
} Game13D350Command;

Game13D350Command *func_15110544(Game13D350Command *, s32, s32, s32, s32, s32, s32, u8);

Game13D350Command *func_151103C8(Game13D350Command *arg0, s32 arg1, s32 arg2, s32 arg3) {

    arg0 = func_15110544(arg0,
                         (s32)gViews[gViewCurrent].left,
                         (s32)gViews[gViewCurrent].top,
                         (s32)(gViews[gViewCurrent].right - 1.0f),
                         (s32)gViews[gViewCurrent].bottom,
                         D_800DBEA8[0], D_800DBEA8[1], D_800DBEA8[2]);
    if (gViewLastIndex != 0 && gViewCurrent == 0) {
        { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        arg0 = view_set_scissor(arg0, 0xFF, 0, 0, 0, 0);
        { Game13D350Command *command = arg0++; command->w0 = 0xF7000000; command->w1 = 0x10001; }
        arg0 = render_fill_rect(arg0, 0, (gScreenHeight >> 1) - 6, gScreenWidth, (gScreenHeight >> 1) + 6);
        if (gViewLastIndex != 1) {
            arg0 = render_fill_rect(arg0, (gScreenWidth >> 1) - 1, 0, (gScreenWidth >> 1) + 1, gScreenHeight);
        }
    }
    return arg0;
}

void *render_set_color_image(void *);
void *render_fill_rect(void *, s32, s32, s32, s32);

#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E) | ((a) & 0x1))
Game13D350Command *func_15110544(Game13D350Command *arg0, s32 ulx, s32 uly, s32 lrx,
                                 s32 lry, s32 arg5, s32 arg6, u8 arg7) {
    { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game13D350Command *command = arg0++; command->w0 = 0xEF302C0F; command->w1 = 4; }
    arg0 = render_set_color_image(arg0);
    { Game13D350Command *command = arg0++; command->w0 = 0xF7000000; command->w1 = (GPACK_RGBA5551((u8)arg5, (u8)arg6, arg7, 1) << 16) | GPACK_RGBA5551((u8)arg5, (u8)arg6, arg7, 1); }
    return render_fill_rect(arg0, ulx, uly, lrx, lry);
}

s32 func_15110600(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *temp_v0;

    if ((gLevel == LEVEL_W2_LIFTTUNNEL) || (gLevel == LEVEL_W2_FLAMETUNNEL) ||
        ((gLevel == LEVEL_W1_ROCK_SOLID) &&
         (gCameras->actorExtension->currentAction == 3))) {
        temp_v0 = D_800DBEA8;
        arg0 = (s32)func_15110544((void *)arg0, 2, 0, gScreenWidth - 2,
                                   gScreenHeight, temp_v0[0], temp_v0[1], temp_v0[2]);
    }
    return arg0;
}
/* Call context: view_set_scissor: unique active project prototype */
void * view_set_scissor(void *, s16, s32, s32, s32, s32);
void *render_set_color_image(void *);                        /* extern */
void *render_fill_rect(void *, s32, s32, s32, s32);    /* extern */

Game13D350Command *func_151106A8(Game13D350Command *arg0) {
    if (gViewCurrent == 0) {
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
        { Game13D350Command *command = arg0++; command->w0 = 0xEF302C0F; command->w1 = 4; }
        { Game13D350Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFE793C; }
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(gScreenWidth - 1, 0, 12); command->w1 = (u32)gDepthBuffer; }
        { Game13D350Command *command = arg0++; command->w0 = 0xF7000000; command->w1 = 0xFFFCFFFC; }
        arg0 = view_set_scissor(arg0, 0xFF, 0, 0, 0, 0);
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(gScreenWidth - 2, 14, 10) | _SHIFTL(gScreenHeight, 2, 10); command->w1 = _SHIFTL(2, 14, 10) | _SHIFTL(0, 2, 10); }
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
        arg0 = render_set_color_image(arg0);
        if (gViewLastIndex != 0) {
            { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
            arg0 = view_set_scissor(arg0, 0xFF, 0, 0, 0, 0);
            { Game13D350Command *command = arg0++; command->w0 = 0xF7000000; command->w1 = 0x10001; }
            arg0 = render_fill_rect(arg0, 0, (gScreenHeight >> 1) - 6, gScreenWidth, (gScreenHeight >> 1) + 6);
            if (gViewLastIndex != 1) {
                arg0 = render_fill_rect(arg0, (gScreenWidth >> 1) - 1, 0, (gScreenWidth >> 1) + 1, gScreenHeight);
            }
            if (D_800BEAC2 != 0) {
                arg0 = render_fill_rect(arg0, 0, 0, gScreenWidth, gScreenHeight);
            }
        }
    }
    return arg0;
}
s32 zone_test_actor_by_index(u32, u32);

s32 func_151108C4(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 result;

    switch (gLevel) {
    case LEVEL_THE_WINDMILL:
    case LEVEL_W1_WINDMILL_EXPLODED:
        result = arg1 * 40.0f / 1800.0f + 200.0f;
        break;
    case LEVEL_W1_DINO_ARENA:
        result = arg1 * 22.0f / 1800.0f + 113.0f;
        break;
    case LEVEL_W1_BARN_OUTSIDE:
        result = arg1 * 90.0f / 1800.0f + 150.0f;
        break;
    case LEVEL_W1_BULL_PADDOCK:
        if (arg1 < 1600.0f && arg3 > 26.0f) {
            result = 0;
        } else {
            result = arg1 * 51.0f / 1800.0f + 134.0f;
        }
        break;
    case LEVEL_W1_DOG_FISH:
        if (arg2 < -1100.0f) {
            result = 0x140;
        } else if (arg3 > 20.0f) {
            result = 0;
        } else {
            result = arg1 * 54.0f / 1800.0f + 167.0f;
        }
        break;
    case LEVEL_W3_HORROR_INTRO:
        result = 0x89;
        break;
    case LEVEL_W3_HAUNTED_HOUSE:
        if (arg2 < -1650.0f || (arg0 > 3495.0f && arg0 < 4578.0f && arg2 < 2960.0f)) {
            result = 0x140;
        } else {
            result = 0;
        }
        break;
    case LEVEL_W1_COG_LAND: {
        s32 flag = 0;

        if (zone_test_actor_by_index(0, 0x18) == 1) {
            if (zone_test_actor_by_index(0, 0x2E) == 0) {
                if (arg3 > 0.0f) {
                    result = 0;
                } else {
                    flag = 1;
                }
            } else {
                result = 0;
            }
        } else {
            flag = 1;
        }
        if (flag) {
            if (arg1 < 1218.0f) {
                result = 0x1E;
            } else if (arg1 < 2000.0f) {
                result = 0xA0;
            } else {
                result = 0x140;
            }
        }
    }
        break;
    case LEVEL_W2_HARBOUR:
        if (gCutsceneState[0] == 1 && (gCutsceneIndex[0] == 2 || gCutsceneIndex[0] == 1)) {
            result = 0x140;
        } else if (arg1 < 1900.0f) {
            result = 0x10E;
        } else {
            result = 0x140;
        }
        break;
    case LEVEL_W2_CANYON:
        result = arg1 * 34.0f / 1800.0f + 130.0f;
        break;
    case LEVEL_W2_TANK_FACTORY:
        result = 0xA5;
        break;
    case LEVEL_W5_BANK_ENTRANCE:
        result = 0x54;
        break;
    case LEVEL_WMP_MAIN_WAR:
        result = arg1 * 53.0f / 1800.0f + 139.0f;
        break;
    case LEVEL_WMP_BEACH_WAR:
        result = arg1 * 53.0f / 1800.0f + 139.0f;
        break;
    default:
        result = 0x140;
        break;
    }
    return result;
}
typedef struct Game13D350Tile {
    s32 image;
    s32 index;
} Game13D350Tile;

s32 flat_asset_load(s32, s32 *, s32, s32);
s32 view_test_box_current(f32 *, f32, f32, f32, f32, f32, f32);

Game13D350Command *func_15110CFC(Game13D350Command *arg0, Vtx **arg1, s32 arg2, s32 arg3, s32 arg4,
                                 u32 width, u32 height, u32 tileWidth, u32 tileHeight, f32 arg9, f32 arg10,
                                 f32 arg11, u8 axis, f32 *arg13, s32 limit, s32 *arg15, s32 *arg16,
                                 Game13D350Tile *arg17, s32 *arg18, u8 *arg19, u8 *arg20, s16 *arg21,
                                 u8 *arg22, u8 *arg23, s32 kind) {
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

    vtxBase = *arg1;
    count = *arg15;
    batch = *arg16;
    lastTile = *arg18;
    arg9 *= 8.0f;
    arg10 *= 8.0f;
    arg11 *= 8.0f;
    if (axis == 'x') {
        u = arg11;
        v = arg10;
    } else if (axis == 'y') {
        u = arg9;
        v = arg11;
    } else if (axis == 'z') {
        u = arg9;
        v = arg10;
    }
    rowIndex = 0;
    rows = height / tileHeight;
    cols = width / tileWidth;
    if (kind < 4) {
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
        for (col = 0, x = u; col < width; colIndex++, x += stepX) {
            switch (axis) {
                case 'X':
                case 'x':
                    x0 = x1 = x2 = x3 = arg9;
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
                    y0 = y1 = y2 = y3 = arg10;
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
                    z0 = z1 = z2 = z3 = arg11;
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
            visible = view_test_box_current(arg13, cx, cy, cz, stepX, stepY, 20000.0f);
            if (visible != 0 &&
                (D_800DBEAB != 0 || rowIndex < limit)) {
                texture = colIndex * rows + arg2 + rowIndex;
                if (D_800DBEAC != 0 && gSceneHeader->selection == 1 && kind == 2 && rowIndex >= 4 &&
                    rowIndex < 7 && colIndex >= 2 && colIndex < 4) {
                    texture = (s32)&D_1673[(colIndex - 2) * 3 + rowIndex - 4];
                }
                image = flat_asset_load(texture, NULL, 3, 0);
                if (D_800DBEAB == 0 || rowIndex < limit) {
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
                    // RULE-EXCEPTION: R17, compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM
                    // shows no test here, so its condition is a guess (count > 16 or col == 0 also match). Only the
                    // position is fixed: it gives rows s6 / arg17 s7 and v1 for the tile entry at 0x15111454;
                    // without it CURRENT (8558).
                    if (image == 0) {
                    }
                    slot = count >> 2;
                    arg17[slot].image = image;
                    arg17[slot].index =
                        *(u8 *)(colIndex * rows + rowIndex + kind * cols * rows + (s32)D_800DBE80);
                    count += 4;
                    if (count == 16) {
                        gSPVertex(arg0++, &vtxBase[batch], 16, 0);
                        for (i = 0; i < 16; i += 4) {
                            entry = i >> 2;
                            tile = arg17[entry].index;
                            gDPPipeSync(arg0++);
                            gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, arg17[entry].image);
                            gDPLoadBlock(arg0++, G_TX_LOADTILE, 0, 0, ((arg19[tile] + 0x800) >> arg20[tile]) - 1, 0);
                            gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, arg17[entry].image + arg21[tile]);
                            gDPLoadSync(arg0++);
                            gDPLoadTLUTCmd(arg0++, 6, arg22[tile]);
                            if (tile != lastTile) {
                                lastTile = tile;
                                gSPTexture(arg0++, 0xFFFF, 0xFFFF, 0, arg23[tile], 1);
                            }
                            gSP1Triangle(arg0++, i + 2, i, i + 1, 0);
                            gSP1Triangle(arg0++, i + 3, i, i + 2, 0);
                        }
                        count = 0;
                        batch += 16;
                    }
                }
            }
            col += tileWidth;
        }
    }
    *arg15 = count;
    *arg16 = batch;
    *arg1 = vtxBase;
    return arg0;
}

void memory_free(s32);
void func_1510D694(s32);
void func_15111858(void);
s32 asset_load_path(void **, s32, ...);

void func_1511172C(s32 selection) {
    s32 i;

    if (selection == 1) {
        gSceneHeader->mode = 1;
        if (D_800DBE80 != 0) {
            memory_free((s32) D_800DBE80);
        }
        func_15111858();
        return;
    }
    if ((selection != gSceneHeader->selection) && (gSceneHeader->mode == 4)) {
        i = 0;
        if (D_80038080 != 0) {
            do {
                func_1510D694(*D_800891BC[gSceneHeader->selection] + i);
                i++;
            } while (i != 0x168);
        }
        memory_free((s32) D_800DBE80);
        gSceneHeader->selection = (u8) selection;
        asset_load_path(&D_800DBE80, 2, 0xD, gSceneHeader->selection);
    }
}
/* Call context: memory_alloc: unique active project prototype */
void * memory_alloc(s32, s32, s32, s32);
f32 math_cos(f32);                             /* extern */
f32 math_sin(f32);                             /* extern */
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15111858(void) {
    s32 var_s1;
    struct { u16 x, y, z; u8 kind, alpha; } *var_s0;

    D_800DBE80 = memory_alloc(0xFA00, 1, 0, 0);
    var_s0 = D_800DBE80;
    for (var_s1 = 0; var_s1 < 8000; var_s1++) {
        f32 temp_fs0;
        f32 temp_fs1;
        f32 temp_fv1;
        f32 var_fa0;
        s32 temp_ft3;
        union { f32 value; u16 half[2]; } sp78;

        temp_fs1 = (f32) (random_u32() % 36000U) * 0.00017453292f;
        temp_fv1 = (f32) (s32) ((random_u32() % 1584400U) - 0xC1624) * 0.01f;
        if (temp_fv1 >= 0.0f) {
            var_fa0 = 89.0f - sqrtf(temp_fv1);
        } else {
            var_fa0 = sqrtf(-temp_fv1) + -89.0f;
        }
        var_fa0 *= 0.017453292f;
        temp_ft3 = (s32) (math_sin(var_fa0) * 256.0f);
        sp78.value = (f32) temp_ft3;
        var_s0[var_s1].y = sp78.half[0];
        temp_fs0 = sqrtf((f32) (0x10000 - (temp_ft3 * temp_ft3)));
        sp78.value = (f32) (s32) (math_sin(temp_fs1) * temp_fs0);
        var_s0[var_s1].x = sp78.half[0];
        sp78.value = (f32) (s32) (math_cos(temp_fs1) * temp_fs0);
        var_s0[var_s1].z = sp78.half[0];
        var_s0[var_s1].alpha = (s8) ((random_u32() % 191U) + 0x40);
        var_s0[var_s1].kind = (s8) (random_u32() % 5U);
    }
}
typedef struct Game13D350Panel {
    u16 width;
    u16 height;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
    s16 unk_E;
} Game13D350Panel;

void matrix_to_fixed(void *, s32);
Game13D350Command *func_15110CFC(Game13D350Command *, Vtx **, s32, s32, s32, u32, u32, u32, u32, f32, f32, f32, u8, f32 *, s32, s32 *, s32 *, Game13D350Tile *, s32 *, u8 *, u8 *, s16 *, u8 *, u8 *, s32);
/* Size and corner coordinates of the six panels.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const Game13D350Panel D_800A2DA0[6] = {
    { 360, 360, -180, 180, -180, 180, -180, -180 },
    { 360, 360, -180, 180, -180, -180, -180, 180 },
    { 360, 360, -180, 180, 180, 180, -180, 180 },
    { 360, 360, 180, 180, -180, 180, -180, 180 },
    { 360, 360, -180, 180, 180, 180, 180, -180 },
    { 360, 360, -180, -180, 180, 180, -180, -180 },
};

struct Game13D350Command *func_15111AF4(struct Game13D350Command *, f32, f32, f32, f32, f32, f32, s32);
void func_150F9AB0(void *, s32, s32, s32, f32, f32, f32);

/*
 * This unit's .data section, 0x80089130-0x800891FE plus end-of-object padding
 * to 0x80089200 (partial: the start is fixed by the pointer table, the
 * unreferenced record at 0x80089200 is in game_13F9D0). game_2DF70 and game_215960
 * also read D_800891BC. func_15111AF4's local array initializers follow these
 * tables at 0x800891EC-0x800891FD, so the tables are defined before it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80089130[7][5] = {
    { 0x17E1, 0x1829, 0x1799, 0x1871, 0x18B9 },
    { 0x1679, 0x16C1, 0x162B, 0x1709, 0x1751 },
    { 0x1CCB, 0x1D13, 0x1C83, 0x1D5B, 0x1DA3 },
    { 0x1949, 0x1991, 0x1901, 0x19D9, 0x1A21 },
    { 0x147B, 0x150B, 0x12CB, 0x159B, 0x15E3 },
    { 0x135B, 0x13A3, 0x1313, 0x13EB, 0x1433 },
    { 0x1AB1, 0x1AF9, 0x1A69, 0x1B41, 0x1B89 },
};
s32 *D_800891BC[] = {
    D_80089130[0], D_80089130[1], D_80089130[2], D_80089130[3],
    D_80089130[4], D_80089130[6], D_80089130[5],
};
Game13D350ViewDraw D_800891D8[] = {
    (Game13D350ViewDraw)func_151103C8,
    (Game13D350ViewDraw)func_150F9AB0,
    (Game13D350ViewDraw)func_150D1810,
    (Game13D350ViewDraw)func_15110600,
    func_15111AF4,
};

Game13D350Command *func_15111AF4(Game13D350Command *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5,
                                 f32 arg6, s32 limit) {
    s32 i;
    s32 end;
    s32 start;
    s32 kind;
    s32 slot;
    const Game13D350Panel *panel;
    s32 *textures;
    f32 sp184[16];
    f32 sp144[16];
    Vtx *vertices;
    s32 vertexCount;
    s32 vertexBase;
    Game13D350Tile slots[4];
    s32 j;
    s32 lastTile;
    f32 fov;
    u8 color[3];
    u8 sp104[2] = { 1, 4 };
    u8 sp100[2] = { 1, 2 };
    s16 spFC[2] = { 0x800, 0x400 };
    u8 spF8[2] = { 0xFF, 0x0F };
    u8 spF4[2] = { 0, 1 };

    { Game13D350Command *command = arg0++; command->w0 = 0xD7000002; command->w1 = -1; }
    arg0 = view_set_scissor(arg0, gViewCurrent, 0, 0, 0, 0);
    arg0 = render_set_color_image(arg0);
    if (gViewLastIndex != 1) {
        fov = 80.0f;
    } else {
        fov = 95.0f;
    }
    if (gLevel == LEVEL_W3_HORROR_INTRO) {
        arg5 -= 119.0f;
        if (arg5 < 0.0f) {
            arg5 += 360.0f;
        }
    } else if (gLevel == LEVEL_W3_HAUNTED_HOUSE ||
               (gLevel == LEVEL_W2_HARBOUR && gCutsceneState[0] == 1 && (gCutsceneIndex[0] == 2 || gCutsceneIndex[0] == 1))) {
        arg0 = func_15110544(arg0, (s32)gViews[gViewCurrent].left, (s32)gViews[gViewCurrent].top, (s32)(gViews[gViewCurrent].right - 1.0f),
                             (s32)gViews[gViewCurrent].bottom, 0, 0, 0);
    }
    color[0] = gSceneHeader->color[0];
    color[1] = gSceneHeader->color[1];
    color[2] = gSceneHeader->color[2];
    { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (color[0] + color[1] + color[2] == 0x2FD) {
        { Game13D350Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF279; }
    } else {
        { Game13D350Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(color[0], 24, 8) | _SHIFTL(color[1], 16, 8) | _SHIFTL(color[2], 8, 8) | _SHIFTL(0xFF, 0, 8); }
        { Game13D350Command *command = arg0++; command->w0 = 0xFC129A25; command->w1 = 0xFF37FFFF; }
    }
    { Game13D350Command *command = arg0++; command->w0 = 0xEF08AC0F; command->w1 = 0x0F0A4004; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5500000; command->w1 = 0x07000000; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5481000; command->w1 = 0x00080200; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000F407C; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5400800; command->w1 = 0x01080200; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x010F407C; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5000100; command->w1 = 0x06000000; }
    func_151102CC(sp184, arg4, arg5, arg6);
    matrix_multiply(sp184, gViews[gViewCurrent].matrix, sp144);
    matrix_to_fixed(sp144, (s32)(D_800DBEB0 + ((gViewCurrent * 2 + gFrameBufferIndex) << 6)));
    { Game13D350Command *command = arg0++; command->w0 = 0xDA380007; command->w1 = (u32)(D_800DBEB0 + ((gViewCurrent * 2 + gFrameBufferIndex) << 6)); }
    { Game13D350Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)&gMatrixIdentity; }
    { Game13D350Command *command = arg0++; command->w0 = 0xDB0E0000; command->w1 = gViews[gViewCurrent].normalization; }
    textures = D_800891BC[gSceneHeader->selection];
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
                if ((arg5 <= 180.0f && fov < arg5) || (180.0f < arg5 && arg5 < 360.0f - fov)) {
                    continue;
                }
                break;
            case 1:
                if (270.0f + fov < arg5 || arg5 < 270.0f - fov) {
                    continue;
                }
                break;
            case 2:
                if (180.0f + fov < arg5 || arg5 < 180.0f - fov) {
                    continue;
                }
                break;
            case 3:
                if (90.0f + fov < arg5 || arg5 < 90.0f - fov) {
                    continue;
                }
                break;
            case 4:
                if (-90.0f + fov < arg4 || arg4 < -90.0f - fov) {
                    continue;
                }
                break;
            case 5:
                if (90.0f + fov < arg4 || arg4 < 90.0f - fov || limit < 300) {
                    continue;
                }
                break;
        }
        panel = &D_800A2DA0[i];
        if (panel->unk_A == panel->unk_4) {
            kind = 0x78;
        } else if (panel->unk_C == panel->unk_6) {
            kind = 0x79;
        } else {
            kind = 0x7A;
        }
        slot = (i == 5) ? 0 : i;
        arg0 = func_15110CFC(arg0, &vertices, textures[slot], 0, 2, panel->width, panel->height, 0x3C, 0x1E,
                             panel->unk_4, panel->unk_6, panel->unk_8, kind, sp184, limit, &vertexCount,
                             &vertexBase, slots, &lastTile, sp104, sp100, spFC, spF8, spF4, slot);
    }
    if (vertexCount != 0) {
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL(vertexCount, 12, 8) | _SHIFTL(vertexCount, 1, 7); command->w1 = (u32)&vertices[vertexBase]; }
        for (j = 0; j < vertexCount; j += 4) {
            s32 tile = slots[j >> 2].index;

            { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = slots[j >> 2].image; }
            { Game13D350Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = 0x077FF000; }
            { Game13D350Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = slots[j >> 2].image + spFC[tile]; }
            { Game13D350Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = 0xF0000000; command->w1 = _SHIFTL(6, 24, 3) | _SHIFTL(spF8[tile], 14, 10); }
            if (tile != lastTile) {
                lastTile = tile;
                { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xD7, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 11, 3) | _SHIFTL(spF4[tile], 8, 3) | _SHIFTL(1, 1, 7); command->w1 = -1; }
            }
            { Game13D350Command *command = arg0++; command->w0 = ((((j + 2) * 2) & 0xFF) << 16) | (((j * 2) & 0xFF) << 8) | (((j + 1) * 2) & 0xFF) | 0x05000000; command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = ((((j + 3) * 2) & 0xFF) << 16) | (((j * 2) & 0xFF) << 8) | (((j + 2) * 2) & 0xFF) | 0x05000000; command->w1 = 0; }
        }
    }
    return arg0;
}
