#include "types.h"
#include "PR/os_cont.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "activity_ids.h"

/*
 * Reviewed source unit: src/game/ui/menu_and_hud_draw.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 */

/* The four team colours of the multiplayer score display (four bytes each; the readers use the first three as
 * red, green and blue) and the printf formats and one-character labels that menu_and_hud_draw prints through hud_queue_layout_at.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gTeamHudColors[4][4] = { { 255, 0, 0, 255 }, { 0, 0, 255, 255 }, { 0, 255, 0, 255 }, { 255, 255, 0, 255 } };

typedef void *(*MenuDrawCallback)(void *);

typedef struct HudCommand HudCommand;
struct HudCommand {
    u32 w0;
    u32 w1;
};

typedef Gfx *(*HudDrawCallback)(Gfx *, s32);

typedef struct UiModel {
    HudCommand **original;
    HudCommand *copies[4];
    u8 count;
    u8 textureTimer;
    u8 unk_16[6];
    void *vertices;
    void *unk_20;
    AttachedModel *actor;
    f32 matrix0[16];
    f32 matrix1[16];
} UiModel;

typedef struct HudDecimalPowers { s32 value[7]; } HudDecimalPowers;

HudCommand *hud_draw(HudCommand *);
HudCommand *menu_draw_results(HudCommand *);
HudCommand *menu_draw_boot_logos(HudCommand *);
HudCommand *menu_draw_demo(HudCommand *);
HudCommand *menu_draw_title(HudCommand *);
HudCommand *menu_draw_end_picture(HudCommand *);
s32 menu_draw_credits(s32);
s32 menu_draw_title_intro(s32);

/* This unit's .data from 0x8008FFC0 (maintainer ruling 2026-12-12, one end fixed):
 * mode callback tables, a display list, the shared sprite record and the digit tables. */
HudDrawCallback gHudDrawCallbacks[13] = {
    (HudDrawCallback)hud_draw, 0, 0, (HudDrawCallback)menu_draw_title, 0, 0,
    (HudDrawCallback)menu_draw_results, 0, 0, 0, 0, (HudDrawCallback)menu_draw_boot_logos, 0,
};
MenuDrawCallback gMenuDrawCallbacks[13] = {
    0, (MenuDrawCallback)menu_draw_title_intro, (MenuDrawCallback)menu_draw_demo, 0,
    (MenuDrawCallback)menu_draw_end_picture, 0, 0, 0, (MenuDrawCallback)menu_draw_credits, 0, 0, 0, 0,
};
Gfx gHudDrawSetup[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetEnvColor(255, 255, 255, 255),
    gsDPSetCombineLERP(TEXEL0, 0, ENVIRONMENT, 0, ENVIRONMENT, 0, TEXEL0, 0,
                       TEXEL0, 0, ENVIRONMENT, 0, ENVIRONMENT, 0, TEXEL0, 0),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PRIM | G_RM_XLU_SURF | G_RM_XLU_SURF2),
    gsSPEndDisplayList(),
};
UiModel *gPauseScoreModel = NULL;
UiModel *gPauseLivesModel = NULL;
TextureSource gHudImage = { { 0x7BC }, 1, 0, 32, 32, 0, 3 };
u8 gHudDigitColumns[4] = { 1, 8, 15, 21 };
u8 gHudDigitRows[4] = { 0, 8, 16, 0 };
s32 gHudDigitTextureIds[10] = { 0x8B2, 0x890, 0x8AB, 0x8A8, 0x882, 0x881, 0x8A2, 0x8A1, 0x880, 0x88F };
HudDecimalPowers gHudDigitPowers = { { 1, 10, 100, 1000, 10000, 100000, 1000000 } };

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#undef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#undef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

HudCommand *menu_draw_fade(HudCommand *);

void *menu_draw(void *gdl) {
    s32 effect = 0;
    MenuDrawCallback callback;

    gLastActivity = ACTIVITY_DRAW_FRONTEND | 1;
    gdl = menu_draw_fade(gdl);
    callback = gMenuDrawCallbacks[gMenuScreen];
    if (callback != 0) {
        gdl = callback(gdl);
    }
    if (osTvType != 0) {
        if ((gMultiplayer != 0) && (gPlayerCount >= 2)) {
            if ((gControllerConnectedMask & 0xF) == 0) {
                if (gMenuTextKind == 1) {
                    effect = 0x33;
                } else if (gMenuTextKind == 2) {
                    effect = 0x16;
                }
            }
        } else if ((gControllerConnectedMask & 1) == 0) {
            if (gMenuTextKind == 1) {
                effect = 0x32;
            } else if (gMenuTextKind == 2) {
                effect = 0x15;
            }
        }
    }
    if (effect != 0) {
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
        hud_queue_layout_at(0x94, 0xC8, 0x81, gMenuTexts[effect]);
    }
    gLastActivity = 0;
    return gdl;
}

Gfx *hud_draw_screen(Gfx *gdl) {
    HudDrawCallback callback;
    Gfx *original;
    s32 result;
    u8 mode;

    mode = gMenuScreen;
    original = gdl;
    gLastActivity = ACTIVITY_DRAW_FRONTEND;
    callback = gHudDrawCallbacks[mode];
    if (callback != 0) {
        gdl = callback(gdl, (s32) callback);
    }
    if (gMenuScreen != 0) {
        gPauseScoreModel = 0;
        gMatchHudInactiveResetHalfword = 0;
    }
    gLastActivity = 0;
    if (gDisplayListLimit < gdl - gDisplayLists[gFrameBufferIndex]) {
        result = 1;
    } else {
        result = 0;
    }
    if (result != 0) {
        return original;
    }
    return gdl;
}

HudCommand *hud_draw_texture_rect(HudCommand *gdl, s32 xl, s32 yl, s32 xh, s32 yh,
                                  s32 tile, s32 sStart, s32 tStart, s32 dsdx, s32 dtdy) {
    f32 sx;
    f32 sy;

    if (gHudScaleX != 1.0f) {
        sx = gHudScaleX;
        sy = gHudScaleY;
        xl *= sx;
        xh *= sx;
        yl *= sy;
        yh *= sy;
        dsdx /= sx;
        dtdy /= sy;
    }
    { HudCommand *command = gdl++; command->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(MAX((s16)(xh), 0), 12, 12) | _SHIFTL(MAX((s16)(yh), 0), 0, 12)); command->w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((s16)(xl), 0), 12, 12) | _SHIFTL(MAX((s16)(yl), 0), 0, 12)); { HudCommand *command = gdl++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = (u32)((_SHIFTL(((sStart) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)(xl) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((tStart) - (((yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)(yl) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); } { HudCommand *command = gdl++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = (u32)((_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); } }
    return gdl;
}

typedef struct MatchHudPlayerLink {
    u8 unk_00[0x75];
    u8 mode;
    u8 unk_76[0xB2];
    u8 flags;
} MatchHudPlayerLink;

s32 player_get_stat(s16, s16);
s32 path_node_get_position(s32, f32 *, f32 *, f32 *);
s32 path_node_find_index_by_id(s32);
s32 flat_asset_load(s32, s32 *, s32, s32);
HudCommand *hud_draw_texture_rect(HudCommand *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
HudCommand *hud_draw_score_icons(HudCommand *, s32, s32, s8, u8);
HudCommand *hud_draw_team_scores(HudCommand *, s32, s32);

HudCommand *hud_draw_match(HudCommand *gdl, s32 arg1, s32 alpha) {
    s32 texture;
    s32 x;
    s32 y;
    s32 i;
    Actor *player;
    MatchHudPlayerLink *owner;
    s32 score;
    s32 spacing;
    s32 divisor;
    s32 digit;
    s32 team;
    s32 left;
    s32 width;
    s32 row;
    s32 mask;
    u8 near;
    u8 flags;
    s8 started;
    s8 done;
    s32 top;
    u8 *color;
    f32 posX;
    f32 posY;
    f32 posZ;
    s32 kind;
    s32 column;
    s32 line;

    flags = 0;
    gMatchFlags &= ~0x10;
    gSPDisplayList(gdl++, gHudDrawSetup);
    gDPSetCombine(gdl++, 0x12FE25, 0xFFFFF3F9);
    if (gViewLastIndex == 0) {
        y = 0x320;
    } else {
        y = 0x198;
    }
    spacing = 0x124;
    // RULE-EXCEPTION: layout, the test and the division share a source line, so the assembler loads &gCarrierMask before the 0x151E8A48 branch as the reference does; split over lines scores 120
    if (gTeamCount > 0) { spacing = 0x124 / gTeamCount; }
    gCarrierMask = 0;
    near = 0;
    team = -1;
    for (i = 0; i < gPlayerCountWithBots; i++) {
        player = &gActors[i];
        mask = 1 << i;
        owner = (MatchHudPlayerLink *)player->extension;
        kind = owner->mode & 0x7F;
        if (player->carriedActor != 0 || (owner->flags & 0x20)) {
            team = player->team;
            gCarrierMask |= mask;
        }
        if (team != -1 && (gMatchHudFlags & 0x8000)) {
            if (team == 0) {
                flags |= 2;
            } else {
                flags |= 1;
            }
            team = -1;
        }
        if (player->team == 1 && player->unk2E4.w != 0 && (gMatchHudFlags & 0x4000)) {
            flags |= 4;
        }
        if (kind == 0x25) {
            s32 point = path_node_find_index_by_id(0x49);

            path_node_get_position(point, &posX, &posY, &posZ);
            posX -= player->x_position;
            posZ -= player->z_position;
            // RULE-EXCEPTION: reuse, the squared distance is stored over the z delta (swc1 $ft3, 0x104($sp) in the delay slot at 0x151E8C08); a direct test scores 200
            posZ = posX * posX + posZ * posZ;
            if (posZ < 6250000.0f) {
                gMatchFlags |= 0x10;
                near = 1;
            }
            gCarrierMask |= mask;
        }
    }
    if ((gDisplayTicks & 0x1F) < 0xB) {
        gCarrierMask = 0;
        near = 0;
        team = -1;
        flags = 0;
    }
    texture = 0;
    if (gMatchHudFlags & 9) {
        texture = flat_asset_load((s32)gMatchDigitSheetId, NULL, 3, 0);
        if (texture != (s32)0x80000000) {
            gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0,
                                 G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
            gDPSetOtherMode(gdl++, 0x2C3F, 0x504244);
        } else {
            texture = 0;
        }
    }
    if ((gMatchHudFlags & 8) && texture != 0) {
        x = spacing >> 1;
        for (i = 0; i < gTeamCount; i++) {
            score = player_get_stat(i, 6);
            started = 0;
            done = 0;
            gDPPipeSync(gdl++);
            // RULE-EXCEPTION: index form, the byte offset (i << 2) keeps the colour address out of strength reduction (reference recomputes it at 0x151E8E7C) as in hud_draw_score_icons; gTeamHudColors[i] and i * 4 both score 4829
            color = (u8 *)gTeamHudColors + (i << 2);
            gDPSetEnvColor(gdl++, color[0], color[1], color[2], alpha);
            gdl = hud_draw_texture_rect(gdl, (x + 3) << 2, y, (x + 10) << 2, y + 0x1C, 0, 0x1C0, 0x200, 0x400, 0x400);
            left = (x + 10) << 2;
            divisor = 10000;
            do {
                digit = score / divisor;
                if (digit != 0 || started != 0 || divisor == 1) {
                    started = 1;
                    column = gHudDigitColumns[digit & 3] << 5;
                    line = gHudDigitRows[digit >> 2] << 5;
                    gdl = hud_draw_texture_rect(gdl, left, y, left + 0x14, y + 0x1C, 0, column, line, 0x400, 0x400);
                    left += 0x18;
                }
                score -= digit * divisor;
                if (divisor == 1) {
                    done = 1;
                }
                divisor /= 10;
            } while (done == 0);
            x += spacing;
        }
    }
    if (gMatchHudFlags & 1) {
        gdl = hud_draw_score_icons(gdl, y, team, 0, 1);
    }
    if (near || team != -1) {
        if (gMatchHudFlags & 0x4000) {
            // RULE-EXCEPTION: reuse, i holds the resource address here and below (reference sw to the home of i, 0x148(sp), at 0x151E90C0/0x151E90CC and 0x151E9398/0x151E93AC); a separate local scores 3443
            i = (s32)(gHudIconSheetsFirstId + 1);
        } else {
            i = (s32)gHudIconSheetsFirstId;
        }
        texture = flat_asset_load(i, NULL, 3, 0);
        if (texture != (s32)0x80000000) {
            gDPLoadTextureBlock_4bS(gdl++, texture, G_IM_FMT_CI, 64, 64, 0,
                                    G_TX_CLAMP, G_TX_CLAMP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
            gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, texture + 0x800);
            gDPLoadSync(gdl++);
            gDPLoadTLUTCmd(gdl++, 6, 15);
            gDPSetOtherMode(gdl++, 0xAC3F, 0x504244);
            gDPSetEnvColor(gdl++, 0xFF, 0xFF, 0xFF, alpha);
            if (near != 0) {
                gdl = hud_draw_texture_rect(gdl, 0x238, 0xC, 0x268, 0x48, 0, 0x640, 0x660, 0x400, 0x400);
            }
            if (team != -1) {
                if (gMatchHudFlags & 0x4000) {
                    gdl = hud_draw_texture_rect(gdl, 0x220, 0xC, 0x250, 0x48, 0, 0x600, 0x540, 0x400, 0x400);
                } else {
                    row = 0;
                    if (gMatchHudFlags & 1) {
                        // RULE-EXCEPTION: reuse, line is the texture row again as in the digit loop, both in $t0 (0x151E8F74 and 0x151E9324); a separate local scores 43 or more in every declaration position tried
                        line = 0x1A;
                    } else {
                        line = 0x26;
                        row = 0xB;
                    }
                    gdl = hud_draw_texture_rect(gdl, 0x238, (row + 3) << 2, 0x268, (row + 0xE) << 2,
                                                0, 0x640, line << 5, 0x400, 0x400);
                }
            }
        }
    }
    width = 0x20;
    if (flags) {
        if (flags & 4) {
            i = (s32)(gTeamScoreIconsFirstId + 1);
            width = 0x10;
        } else {
            i = (s32)gTeamScoreIconsFirstId;
        }
        texture = flat_asset_load(i, NULL, 3, 0);
        if (texture != (s32)0x80000000) {
            gDPPipeSync(gdl++);
            gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, width, 32, 0,
                                 G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
            gDPSetOtherMode(gdl++, 0xC3F, 0x504244);
            gDPSetEnvColor(gdl++, 0xFF, 0xFF, 0xFF, 0xFF);
            top = y - 0x10;
            if (flags & 1) {
                gdl = hud_draw_texture_rect(gdl, 0xA0, top, 0xE0, top + 0x40, 0, 0, 0x200, 0x400, 0x400);
            }
            if (flags & 2) {
                gdl = hud_draw_texture_rect(gdl, 0x3B0, top, 0x3F0, top + 0x40, 0, 0x200, 0x200, 0x400, 0x400);
            }
            if (flags & 4) {
                gdl = hud_draw_texture_rect(gdl, 0x250, 0xC, 0x280, 0x48, 0, 0, 0x200, 0x400, 0x400);
            }
        }
    }
    if (gMatchHudFlags & 0x6340) {
        gdl = hud_draw_team_scores(gdl, y, 1);
    }
    return gdl;
}
s32 player_get_stat(s16, s16);
s32 flat_asset_load(s32, s32 *, s32, s32);
HudCommand *hud_draw_texture_rect(HudCommand *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

HudCommand *hud_draw_score_icons(HudCommand *gdl, s32 y, s32 scoringTeam, s8 paused, u8 refreshScores) {
    s8 hidden;
    s32 texture;
    s32 i;
    s32 j;
    s32 score;
    s32 left;
    s32 x;
    s32 spacing;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0xDC that no instruction touches; without this local (icon reusing texture) the frame is 0xF8 not 0x100 (score 270)
    s32 icon;
    u8 *color;

    hidden = 0;
    if (paused != 0) {
        texture = flat_asset_load((s32)gMatchDigitSheetId, NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return gdl;
        }
        gDPPipeSync(gdl++);
        gDPSetCombine(gdl++, 0x12FE25, 0xFFFFF3F9);
        gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0,
                             G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(gdl++, 0x2C3F, 0x504244);
    }
    spacing = 0x124;
    if (gTeamCount > 0) {
        spacing = 0x124 / gTeamCount;
    }
    // RULE-EXCEPTION: test form, changing both refreshScores tests to != 0 scores 608
    if (refreshScores) {
        hidden = 0xF;
        for (i = 0; i < gPlayerCountWithBots; i++) {
            if (player_get_stat(i, 3) != 0) {
                hidden &= ~(1 << gMenuSlotTeams[i]);
            }
        }
    }
    x = spacing >> 1;
    for (i = 0; i < gTeamCount; i++) {
        if (refreshScores) {
            score = player_get_stat(i, 6);
            gTeamScoresShown[i] = score;
        } else {
            score = gTeamScoresShown[i];
        }
        if (!(hidden & (1 << i))) {
            if (i == scoringTeam) {
                score++;
            }
            gDPPipeSync(gdl++);
            // RULE-EXCEPTION: index form, the byte offset (i << 2) keeps the colour address out of
            // loop-invariant/strength-reduction (reference computes it after the i == scoringTeam test at +0x2C4);
            // gTeamHudColors[i] here scores 1315 and i * 4 scores 1375. Only loop 1 needs it: loop 2 indexes
            // gTeamHudColors[i] (the pointer form there also scores 0)
            color = (u8 *)gTeamHudColors + (i << 2);
            gDPSetEnvColor(gdl++, color[0], color[1], color[2], 0xFF);
            left = x - gMatchScoreTarget * 4;
            for (j = 0; j < gMatchScoreTarget; j++) {
                if (j == score) {
                    gDPPipeSync(gdl++);
                    gDPSetEnvColor(gdl++, 0x40, 0x40, 0x40, 0x40);
                }
                // RULE-EXCEPTION: shift form, the call arguments keep << 2; left * 4 and (left + 7) * 4 score 4036 (the (x - 8) << 2 pair below as * 4 scores 936)
                gdl = hud_draw_texture_rect(gdl, left << 2, y, (left + 7) << 2, y + 0x1C,
                                            0, 0x1C0, 0x200, 0x400, 0x400);
                left += 8;
            }
        }
        x += spacing;
    }
    if (hidden != 0) {
        icon = flat_asset_load((s32)gHudIconSheetsFirstId + 1, NULL, 3, 0);
        if (icon == (s32)0x80000000) {
            return gdl;
        }
        gDPPipeSync(gdl++);
        gDPLoadTextureBlock_4bS(gdl++, icon, G_IM_FMT_CI, 64, 64, 0,
                                G_TX_CLAMP, G_TX_CLAMP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, icon + 0x800);
        gDPLoadSync(gdl++);
        gDPLoadTLUTCmd(gdl++, 6, 15);
        gDPSetOtherMode(gdl++, 0xAC3F, 0x504244);
        x = spacing >> 1;
        for (i = 0; i < gTeamCount; i++) {
            if (hidden & (1 << i)) {
                gDPPipeSync(gdl++);
                gDPSetEnvColor(gdl++, gTeamHudColors[i][0], gTeamHudColors[i][1], gTeamHudColors[i][2], 0xFF);
                gdl = hud_draw_texture_rect(gdl, (x - 8) << 2, y - 0x18, (x + 8) << 2, y + 0x28,
                                            0, 0x600, 0x280, 0x400, 0x400);
            }
            x += spacing;
        }
    }
    gDPPipeSync(gdl++);
    return gdl;
}

s32 player_get_stat(s16, s16);
s32 flat_asset_load(s32, s32 *, s32, s32);
HudCommand *hud_draw_texture_rect(HudCommand *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

HudCommand *hud_draw_team_scores(HudCommand *gdl, s32 baseY, s32 refreshScores) {
    s32 texture;
    s32 t;
    s32 resource;
    s32 width;
    s32 red;
    s32 blue;
    s32 score;
    s32 y;
    s32 leftS;
    s32 rightS;
    s32 i;
    s32 flags;

    y = baseY - 0x10;
    if ((gMatchHudFlags & 0x4000) || gMenuState->rules == 8) {
        if (gMenuState->rules == 8) {
            resource = (s32)(gTeamScoreIconsFirstId + 2);
        } else {
            resource = (s32)(gTeamScoreIconsFirstId + 1);
        }
        width = 16;
        leftS = 0;
        rightS = 0x200;
    } else {
        resource = (s32)gTeamScoreIconsFirstId;
        width = 32;
        leftS = 0x200;
        rightS = 0;
    }
    texture = flat_asset_load(resource, NULL, 3, 0);
    if (texture == (s32)0x80000000) {
        return gdl;
    }
    gDPPipeSync(gdl++);
    gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, width, 32, 0,
                         G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetOtherMode(gdl++, 0xC3F, 0x504244);
    gDPSetEnvColor(gdl++, 0xFF, 0xFF, 0xFF, 0xFF);
    t = 0;
    red = 0;
    blue = 0;
    if (refreshScores != 0) {
        flags = gMatchHudFlags;
        if (flags & 0x6040) {
            red = player_get_stat(0, 6);
            blue = player_get_stat(1, 6);
        } else if (flags & 0x100) {
            Actor *player = gActors;

            for (i = 0; i < gPlayerCountWithBots; i++) {
                score = player_get_stat(i, 3);
                if (score < 0) {
                    score = 0;
                }
                if (player->team == 0) {
                    red += score;
                } else {
                    blue += score;
                }
                player++;
            }
        } else {
            t = 0x200;
            for (i = 0; i < gPlayerCountWithBots; i++) {
                score = gMenuState->scores[i];
                if (score < 0) {
                    score = 0;
                }
                if (gMenuSlotTeams[i] == 0) {
                    red += score;
                } else {
                    blue += score;
                }
            }
        }
        gTeamScoresShown[0] = red;
        gTeamScoresShown[1] = blue;
    } else {
        red = gTeamScoresShown[0];
        blue = gTeamScoresShown[1];
    }
    gdl = hud_draw_texture_rect(gdl, 0x108, y, 0x148, y + 0x40, 0, leftS, t, 0x400, 0x400);
    gdl = hud_draw_texture_rect(gdl, 0x318, y, 0x358, y + 0x40, 0, 0, t + rightS, 0x400, 0x400);
    hud_set_primary_rgba(0xC0, 0xC0, 0xC0, 0xFF);
    hud_queue_layout_at(0x4F, (y >> 2) + 1, 0x80, " %d", blue);
    hud_queue_layout_at(0xD3, (y >> 2) + 1, 0x80, " %d", red);
    return gdl;
}
HudCommand *hud_draw_score_icons(HudCommand *, s32, s32, s8, u8);

HudCommand *hud_draw_result_table(HudCommand *gdl, s32 baseY, s32 opacity, s32 paused) {
    s32 texture;
    s32 i;
    s32 y;
    s32 frame;
    u8 alpha;
    s32 x;
    s32 left;
    s32 top;
    s32 base;
    s32 percent;
    s32 total;
    s32 column;
    s32 team;
    s8 showZero;
    s8 loaded;
    s8 teams;
    s8 rank;

    if (gMenuState->rules == 11 || gMenuState->rules == 12) {
        if (paused != 0) {
            return gdl;
        }
        gDPPipeSync(gdl++);
        gDPSetEnvColor(gdl++, 0xFF, 0xFF, 0xFF, opacity);
        gDPSetCombine(gdl++, 0x12D225, 0xFFA7FFFF);
        texture = flat_asset_load((s32)gResultPlayerNumbersId, NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return gdl;
        }
        gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0,
                             G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(gdl++, 0x2C3F, 0x504244);
        y = 0x48;
        for (i = 0; i < 4; i++) {
            if (gMenuSlotPlayers[i] >= 0) {
                frame = gMenuSlotPlayers[i] & 3;
                gdl = hud_draw_texture_rect(gdl, 0x120, (y - 2) << 2, 0x160, (y + 0xE) << 2,
                                            0, (frame & 1) << 9, (frame >> 1) << 9, 0x400, 0x400);
                y += 0x12;
            }
        }
        return gdl;
    }
    y = baseY;
    if (gMatchHudFlags & 1) {
        x = 0x1A;
    } else {
        x = 0x34;
    }
    if (gMenuScreen != 0 && gMatchFreeForAll != 0) {
        y = baseY - 0x28;
    }
    alpha = opacity;
    hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
    if (gMenuTextKind == 2) {
        base = 9;
        teams = 1;
    } else {
        base = 0x5E;
        teams = 0;
    }
    if (gMenuState->rules == 8) {
        showZero = 0;
    } else {
        showZero = 1;
    }
    gDPPipeSync(gdl++);
    gDPSetEnvColor(gdl++, 0xFF, 0xFF, 0xFF, opacity);
    gDPSetCombine(gdl++, 0x12D225, 0xFFA7FFFF);
    loaded = 0;
    for (i = 0; i < 4; i++) {
        if (gMenuSlotPlayers[i] >= 0 && gPlayerAppearances[i] != 10) {
            team = gMenuSlotTeams[i];
            if (team != 0 || (team == 0 && showZero != 0)) { // RULE-EXCEPTION: redundant condition; the reference tests team twice (bnez s6 at 0x1EA4E8 and 0x1EA4F0), cf. cutscene_events.c
                if (!loaded) {
                    texture = flat_asset_load((s32)gHudClockAndGraveId, NULL, 3, 0);
                    if (texture == (s32)0x80000000) {
                        return gdl;
                    }
                    gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0,
                                         G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                    gDPSetOtherMode(gdl++, 0xC3F, 0x504244);
                    left = (x - 0x28) << 2;
                    if (gMatchHudFlags & 1) {
                        top = (y - 0x11) << 2;
                        gdl = hud_draw_texture_rect(gdl, left + 0x1D4, top, left + 0x214, top + 0x40,
                                                    0, 0x200, 0, 0x400, 0x400);
                        left += 0x78;
                    }
                    top = (y - 0x11) << 2;
                    left += 0x1D4;
                    if (gMenuState->rules == 1) {
                        left -= 0x78;
                    }
                    gdl = hud_draw_texture_rect(gdl, left + 0x164, top, left + 0x1A4, top + 0x3C,
                                                0, 0, 0x200, 0x400, 0x400);
                    if (gMenuState->rules == 1) {
                        left += 0x78;
                    }
                    gDPPipeSync(gdl++);
                    texture = flat_asset_load((s32)gResultSkullAndTargetId, NULL, 3, 0);
                    if (texture == (s32)0x80000000) {
                        return gdl;
                    }
                    gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0,
                                         G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                    gdl = hud_draw_texture_rect(gdl, left, top, left + 0x40, top + 0x40, 0, 0x200, 0, 0x400, 0x400);
                    left += 0x74;
                    gdl = hud_draw_texture_rect(gdl, left, top, left + 0x40, top + 0x40, 0, 0, 0, 0x400, 0x400);
                    if (gMenuState->rules != 1) {
                        left += 0x4C;
                        gdl = hud_draw_texture_rect(gdl, left, top, left + 0x80, top + 0x40, 0, 0, 0x200, 0x400, 0x400);
                    }
                    gDPPipeSync(gdl++);
                    texture = flat_asset_load((s32)gResultPlayerNumbersId, NULL, 3, 0);
                    if (texture == (s32)0x80000000) {
                        return gdl;
                    }
                    gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0,
                                         G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                    gDPSetOtherMode(gdl++, 0x2C3F, 0x504244);
                    loaded = 1;
                }
                hud_set_primary_rgba(gTeamHudColors[team][0], gTeamHudColors[team][1], gTeamHudColors[team][2], alpha);
                percent = 0;
                frame = gMenuSlotPlayers[i] & 3;
                gdl = hud_draw_texture_rect(gdl, (x + 8) << 2, (y - 2) << 2, (x + 0x18) << 2, (y + 0xE) << 2,
                                            0, (frame & 1) << 9, (frame >> 1) << 9, 0x400, 0x400);
                if (paused != 0) {
                    total = (*(ActorExtension **)((u8 *)&gFirstActorExtension + i * 0x32C))->attackCount;
                } else {
                    total = gMenuState->players[i].attackCount;
                }
                if (total > 0) {
                    percent = gMenuState->players[i].hits * 100 / total;
                }
                if (percent >= 10000) {
                    percent = 9999;
                }
                if (gMatchFreeForAll != 0) {
                    team = i;
                }
                column = x;
                rank = gMatchPlaces[team] - 1;
                if (rank < 0) {
                    rank = 0;
                }
                hud_queue_layout_at(column + 0x3C, y, 0x81, "%s", gMenuTexts[rank + base]);
                if (gMatchHudFlags & 1) {
                    hud_queue_layout_at(column + 0x54, y, 0x81, "%d", gTeamScoresShown[team]);
                    column = x + 0x1E;
                }
                column += 0x58;
                hud_queue_layout_at(column, y, 0x81, "%d%%", percent);
                column += 0x1A;
                hud_queue_layout_at(column, y, 0x81, "%d", gMenuState->scores[i]);
                column += 0x1E;
                if (gMenuState->rules != 1) {
                    if (gPlayerAppearances[i] == 9 || (i == 0 && gMatchFirstAppearance == 9)) {
                        hud_queue_layout_at(column, y, 0x81, "X");
                    } else {
                        hud_queue_layout_at(column, y, 0x81, "%d", gMenuState->players[i].unk_04);
                    }
                    column += 0x1E;
                }
                hud_queue_layout_at(column, y, 0x81, "%d", gPlayerDeaths[i]);
                y += 0xF;
            }
        }
    }
    if (gMatchHudFlags & 0x6340) {
        // RULE-EXCEPTION: layout, splitting the statement changes the bytes
        { HudCommand *command = gdl++; command->w0 = 0xDE000000; command->w1 = (u32)gHudDrawSetup; }
        gDPSetCombine(gdl++, 0x12FE25, 0xFFFFF3F9);
        gdl = hud_draw_team_scores(gdl, 0x320, teams);
    }
    if (paused != 0 && (gMatchHudFlags & 1)) {
        gdl = hud_draw_score_icons(gdl, 0x320, -1, 1, teams);
    }
    return gdl;
}
s32 flat_asset_load(s32, s32 *, s32, s32);
HudCommand *hud_draw_texture_rect(HudCommand *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

HudCommand *hud_draw_number(HudCommand *gdl, s32 x, s32 y, s32 value) {
    s32 i;
    s32 digit;
    s32 started;
    s32 texture;
    HudDecimalPowers powers;

    powers = gHudDigitPowers;
    x <<= 2; y <<= 2;
    if (value >= 10000000) {
        value = 9999999;
    }
    started = 0;
    if (value < 0) {
        value = 0;
    }
    for (i = 6; i >= 0; i--) {
        digit = value / powers.value[i];
        value %= powers.value[i];
        if (digit > 0 || started != 0 || i == 0) {
            texture = flat_asset_load(gHudDigitTextureIds[digit], NULL, 3, 0);
            started = 1;
            if (texture != (s32)0x80000000) {
                gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                gdl = hud_draw_texture_rect(gdl, x, y, x + 0x80, y + 0x80, 0, 0, 0, 0x400, 0x400);
            }
            x += 0x60;
        }
    }
    return gdl;
}

typedef struct LavaRaceHudProgress {
    u8 unk_00[0x64];
    s32 stage;
} LavaRaceHudProgress;

s8 match_is_free_for_all(void);
HudCommand *hud_draw_match(HudCommand *, s32, s32);
void ui_release_model_resources(void *);
void flat_asset_release(s32);
s32 event_script_query(s32, s32, s32, ...);
void *task_get_script_bss(s32);
HudCommand *hud_draw_health(HudCommand *, s32);
void guOrtho(void *, f32, f32, f32, f32, f32, f32, f32);
UiModel *ui_model_create(s32, s32, s32, f32);
Gfx *ui_model_draw(Gfx *, UiModel *, f32, f32, f32);
HudCommand *image_draw_blocks(HudCommand *, TextureSource *, s32, s32, s32, s32, f32, s32);


HudCommand *hud_draw(HudCommand *gdl) {
    s32 showTimer;
    s32 value;
    s32 offset;
    s32 showValue;
    static s8 sPauseHudFrames = 0;

    showTimer = (gTaskDoneBits[TASK_FIRST_DEATH >> 3] & (1 << (TASK_FIRST_DEATH & 7))) != 0 || gSaveSlotPlaying < 0;
    if (gMultiplayer != 0 && gPaused == 0 && gPauseRequested == 0) {
        if (match_is_free_for_all() == 0 || gMenuState->rules == 1) {
            gdl = hud_draw_match(gdl, 0, 0xFF);
        }
    } else {
        gMatchHudInactiveResetHalfword = 0;
    }
    if (gPaused == 0 || gPauseCloseFrames != 0) {
        if (gPauseScoreModel != 0) {
            ui_release_model_resources(gPauseScoreModel);
            ui_release_model_resources(gPauseLivesModel);
            gPauseScoreModel = 0;
        }
        gHudFade = 0;
        sPauseHudFrames = 0;
        return gdl;
    }
    if (gSceneHeader->mode == 4 && sPauseHudFrames == 0) {
        s32 i;
        s32 start;

        if (gLevel == LEVEL_W2_HARBOUR) {
            s32 id = gSkyFaceBases[gSceneHeader->selection][2];

            for (i = 0; i < 0x48; i++, id++) {
                if (id != (s32)gSkyHarbourColumn2Row4Id &&
                    id != (s32)gSkyHarbourColumn2Row5Id &&
                    id != (s32)(gSkyHarbourColumn2Row5Id + 1) &&
                    id != (s32)gSkyHarbourColumn3Row4Id &&
                    id != (s32)gSkyHarbourColumn3Row5Id &&
                    id != (s32)(gSkyHarbourColumn3Row5Id + 1)) {
                    flat_asset_release(id);
                }
            }
            start = 0x4E;
        } else {
            start = 0;
        }
        for (i = start; i < 0x168; i++) {
            flat_asset_release(gSkyFaceBases[gSceneHeader->selection][2] + i);
        }
    }
    if (sPauseHudFrames < 5) {
        sPauseHudFrames++;
        return gdl;
    }
    gHudFade += 0x20;
    if (gHudFade >= 0x100) {
        gHudFade = 0xFF;
    }
    { HudCommand *command = gdl++; command->w0 = 0xDE000000; command->w1 = (u32)gHudDrawSetup; }
    gDPSetEnvColor(gdl++, 255, 255, 255, gHudFade);
    gHudImage.image.id = (u32)gPauseHeadingFirstId;
    {
        s32 status;

        flat_asset_load((s32)gPauseContinueLeftId, &status, 3, 0);
        flat_asset_load((s32)gPauseContinueRightId, &status, 3, 0);
        flat_asset_load((s32)gPauseQuitFirstId, &status, 3, 0);
        flat_asset_load((s32)(gPauseQuitFirstId + 1), &status, 3, 0);
        flat_asset_load((s32)gPauseNoDarkId, &status, 3, 0);
        flat_asset_load((s32)gPauseNoLitId, &status, 3, 0);
        flat_asset_load((s32)gPauseYesDarkId, &status, 3, 0);
        flat_asset_load((s32)gPauseYesLitId, &status, 3, 0);
        if (gMultiplayer != 0) {
            flat_asset_load((s32)gPauseRestartFirstId, &status, 3, 0);
            flat_asset_load((s32)(gPauseRestartFirstId + 1), &status, 3, 0);
        }
    }
    if (gMultiplayer == 0) {
        value = player_get_stat(0, 6);
        if (value == 0x7D00) {
            value = 1000000;
        }
        if (event_script_query(0, 0x5000 | TASK_UGGA_LAVA_RACE_START, 0x1A) != 0 && event_script_query(0, 0x5000 | TASK_UGGA_LAVA_RACE, 0x1A) == 0) {
            LavaRaceHudProgress *progress;
            s32 stage;

            progress = task_get_script_bss(0x83);
            if (progress != NULL) {
                stage = progress->stage;
                if (stage == 0) {
                    value = 0;
                } else if (stage < 3) {
                    value = value * stage / 3;
                }
            } else {
                value = 0;
            }
        }
        if (gCutsceneState[0] == 1 && gCutscenePauseScoreAdjustment != -1) {
            if (gCutscenePauseScoreAdjustment == 0) {
                value = 0;
            } else {
                if (gCutscenePauseScoreAdjustment == 0x7D00) {
                    value = 1000000;
                } else {
                    value -= gCutscenePauseScoreAdjustment;
                }
            }
        }
        if (value > 0) {
            showValue = 1;
        } else {
            showValue = 0;
        }
        gdl = image_draw_blocks(gdl, &gHudImage, 0x94, 0x3C, 3, 1, 1.0f, 0);
        if (gPauseScoreModel == 0) {
            gPauseScoreModel = ui_model_create(0xA4, 0x17, 0, 1.0f);
            gPauseLivesModel = ui_model_create(0xA2, 8, 0, 1.0f);
        }
        { HudCommand *command = gdl++; command->w0 = 0xD9FFFFFF; command->w1 = 0x220404; }
        gDPSetEnvColor(gdl++, 255, 255, 255, 255);
        gdl = hud_draw_health(gdl, 1);
        guOrtho(gHudProjection, -(gViews->width * 0.5f), gViews->width * 0.5f, -(gViews->height * 0.5f), gViews->height * 0.5f, 1.0f, 20000.0f, 1.0f);
        gHudModelAlpha = gHudFade;
        if (gPauseScoreModel != 0 && showValue != 0) {
            s32 power;

            power = 10;
            offset = -0x10;
            while (power < value) {
                power *= 10;
                offset -= 0x10;
            }
            gdl = (HudCommand *)ui_model_draw((Gfx *)gdl, gPauseScoreModel, offset + -10.0f, -83.0f, 0.26999998f);
        }
        if (gPauseLivesModel != NULL && showTimer != 0) {
            gdl = (HudCommand *)ui_model_draw((Gfx *)gdl, gPauseLivesModel, 70.0f, 80.0f, 0.3f);
        }
        { HudCommand *command = gdl++; command->w0 = 0xDE000000; command->w1 = (u32)gHudDrawSetup; }
        gDPSetOtherMode(gdl++, 0x2C3F, 0x504244);
        if (showTimer != 0) {
            s32 timer = player_get_stat(0, 3);

            if (timer != 0) {
                timer--;
            }
            if (timer >= 100) {
                timer = 99;
            }
            gDPSetEnvColor(gdl++, 255, 255, 255, gHudFade);
            gdl = hud_draw_number(gdl, 0xEC, 0x1E, timer);
        }
        if (showValue != 0) {
            s32 x = offset + 0xA5;

            gDPPipeSync(gdl++);
            gDPSetEnvColor(gdl++, 255, 255, 255, gHudFade);
            gHudImage.image.id = (u32)gPauseCashIconId;
            gdl = hud_draw_number(image_draw_blocks(gdl, &gHudImage, x, 0xAA, 1, 1, 1.0f, 0), offset + 0xAD, 0x9B, value);
        }
    } else {
        gdl = hud_draw_result_table(image_draw_blocks(gdl, &gHudImage, 0x94, 0x12, 3, 1, 1.0f, 0), 0x85, gHudFade, 1);
    }
    return gdl;
}

s32 gTitlePageImages[6] = { 0x88C, 0x7F3, 0x7CA, 0x7E1, 0x7DE, 0x7DB };

HudCommand *menu_draw_results(HudCommand *gdl) {
    if (gHudFade != 0) {
        gdl = hud_draw_result_table(gdl, 0x6A, gHudFade, 0);
    }
    return gdl;
}

s32 menu_draw_credits(s32 gdlAddress) {
    s16 alpha;
    s16 index;
    s32 x;
    s32 count;
    s32 firstX;
    u8 opacity;
    s32 spacing;
    u8 *text;

    if (gCreditsText < 0) {
        return gdlAddress;
    }
    if (gMenuTicks < 0x168) {
        alpha = gMenuTicks * 4;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    } else {
        alpha = 0x1A9 - gMenuTicks;
        alpha = alpha * 4;
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    index = gCreditsText;
    count = 0;
    opacity = alpha;
    while (gMenuTexts[index][0] != 0x2A) {
        index++;
        count++;
    }
    if (count >= 0xE) {
        spacing = 0xB;
    } else {
        spacing = 0x11;
    }
    hud_set_primary_rgba(0xFF, 0, 0, opacity);
    index = gCreditsText;
    x = (0xD0 - count * spacing) >> 1;
    firstX = x;
    text = gMenuTexts[index];
    while (text[0] != 0x2A) {
        hud_queue_layout_at(0x94, x, 1, text);
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, opacity);
        if (x == firstX) {
            x += 0xC;
        }
        index++;
        text = gMenuTexts[index];
        x += spacing;
    }
    return gdlAddress;
}
void *render_fill_rect(void *, s32, s32, s32, s32);
void hud_set_layout_scale(f32);
HudCommand *image_draw_blocks(HudCommand *, TextureSource *, s32, s32, s32, s32, f32, s32);

HudCommand *menu_draw_boot_logos(HudCommand *arg0) {
    s32 alpha;

    alpha = 0xFF - ((gMenuTicks - 0xF0) << 3);
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    { HudCommand *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { HudCommand *command = arg0++; command->w0 = 0xEF082C3F; command->w1 = 0x504340; }
    { HudCommand *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFEFB7D; }
    { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = 0xFF; }
    arg0 = render_fill_rect(arg0, 0, 0, gScreenWidth, gScreenHeight);
    if (osTvType == 0) {
        return arg0;
    }
    { HudCommand *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)gHudDrawSetup; }
    if (gMenuTicks < 0xF0) {
        f32 scale;
        alpha = 0xFF - ((gMenuTicks - 0xB4) << 3);
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        scale = (f32)gMenuTicks / 180.0f + 0.75f;
        if (scale > 1.5f) {
            scale = 1.5f;
        }
        hud_set_layout_scale(scale);
        hud_set_primary_rgba(0xFF, 0, 0, alpha);
        hud_queue_layout_at(0x94, 0x69, 1, gMenuTexts[0x238 / 4]);
        hud_set_layout_scale(1.0f);
    } else if (gMenuTicks < 0x21C) {
        if (gMenuTicks < 0x12C) {
            alpha = (gMenuTicks - 0xF0) << 3;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        } else {
            alpha = 0xFF - ((gMenuTicks - 0x1E0) << 3);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        }
        { HudCommand *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha >> 2, 0, 8); }
        arg0 = image_draw_blocks(arg0, &gBootMainImage, 0x92, 0x67, 5, 6, 1.0f, 0);
        { HudCommand *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        arg0 = image_draw_blocks(arg0, &gBootTopImage, 0x92, 0x1C, 2, 1, 1.0f, 0);
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
        hud_queue_layout_at(0x94, 0x9D, 1, gMenuTexts[0x204 / 4]);
        hud_queue_layout_at(0x94, 0xAA, 1, gMenuTexts[0x208 / 4]);
        hud_queue_layout_at(0x94, 0xBC, 1, gMenuTexts[0x20C / 4]);
        hud_set_layout_scale(0.9f);
        hud_queue_layout_at(0x94, 0x2D, 1, gMenuTexts[0x210 / 4]);
        hud_queue_layout_at(0x94, 0x37, 1, gMenuTexts[0x214 / 4]);
        hud_queue_layout_at(0x94, 0x41, 1, gMenuTexts[0x218 / 4]);
        hud_queue_layout_at(0x94, 0x4B, 1, gMenuTexts[0x21C / 4]);
        hud_queue_layout_at(0x94, 0x55, 1, gMenuTexts[0x220 / 4]);
        hud_queue_layout_at(0x94, 0x5F, 1, gMenuTexts[0x224 / 4]);
        hud_queue_layout_at(0x94, 0x69, 1, gMenuTexts[0x228 / 4]);
        hud_queue_layout_at(0x94, 0x73, 1, gMenuTexts[0x22C / 4]);
        hud_queue_layout_at(0x94, 0x7D, 1, gMenuTexts[0x230 / 4]);
        hud_queue_layout_at(0x94, 0x87, 1, gMenuTexts[0x234 / 4]);
        hud_set_layout_scale(1.0f);
        { HudCommand *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        gHudImage.image.id = (u32)gBootRareLogoId;
        gHudImage.width = 0x10;
        gHudImage.height = 0x10;
        arg0 = image_draw_blocks(arg0, &gHudImage, 0xC7, 0xB0, 1, 1, 1.0f, 0);
        gHudImage.width = 0x20;
        gHudImage.height = 0x20;
    } else {
        if (gMenuTicks < 0x258) {
            alpha = (gMenuTicks - 0x21C) << 3;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        } else {
            alpha = 0xFF - ((gMenuTicks - 0x30C) << 3);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        }
        { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(alpha, 0, 8); }
        gHudImage.format = 4;
        gHudImage.size = 1;
        gHudImage.image.id = (u32)gBootNintendoLogoFirstId;
        gHudImage.width = 0x40;
        gHudImage.height = 0x40;
        arg0 = image_draw_blocks(arg0, &gHudImage, 0x94, 0x69, 3, 1, 1.0f, 0);
        gHudImage.width = 0x20;
        gHudImage.height = 0x20;
        gHudImage.format = 0;
        gHudImage.size = 3;
    }
    return arg0;
}

s32 menu_draw_title_intro(s32 gdlAddress) {
    s32 alpha;

    if (gMenuTicks >= 0x5DD) {
        alpha = gMenuTicks - 0x5DC;
        alpha <<= 3;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, alpha);
        hud_queue_layout_at(0xDC, 0x130, 1, gMenuTexts[0x74]);
    }
    return gdlAddress;
}

/* Raw helper15096934 returns its incoming command pointer plus eight bytes. */
void *sprite_draw_end(void *);
HudCommand *image_draw_blocks(HudCommand *, TextureSource *, s32, s32, s32, s32, f32, s32);

HudCommand *menu_draw_demo(HudCommand *arg0) {
    s32 alpha;

    if (gLevel == LEVEL_WFRONTEND_TABLE) return arg0;
    { HudCommand *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)gHudDrawSetup; }
    alpha = gMenuTicks;
    if (alpha >= 301) {
        alpha = 428 - alpha;
        alpha *= 2;
        if (alpha < 0) alpha = 0;
    } else {
        alpha = gMenuTicks * 8;
        if (alpha >= 256) alpha = 255;
    }
    if (alpha != 0) {
        { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        arg0 = image_draw_blocks(arg0, &gBootMainImage, 146, 99, 5, 6, 1.0f, 0);
    }
    { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(255, 0, 8); }
    arg0 = image_draw_blocks(arg0, &gDemoBottomColorImage, 146, 203, 5, 2, 1.0f, 0);
    { HudCommand *command = arg0++; command->w0 = 0xFCFFD3FF; command->w1 = 0xFFA6FF7F; }
    { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0x20, 24, 8) | _SHIFTL(0xFF, 16, 8) | _SHIFTL(0x20, 8, 8) | _SHIFTL(gMenuPulse, 0, 8); }
    arg0 = sprite_draw_end(image_draw_blocks(arg0, &gDemoBottomIntensityImage, 146, 203, 5, 2, 1.0f, 0));
    alpha = 490 - gDemoFrame;
    if (alpha < 0) alpha = 0;
    else {
        alpha *= 16;
        if (alpha >= 256) alpha = 255;
    }
    alpha = 255 - alpha;
    gMenuFade = alpha;
    return arg0;
}

HudCommand *menu_draw_join(HudCommand *);
HudCommand *ui_text_entry_update_and_draw(HudCommand *);
HudCommand *menu_draw_save_slot(HudCommand *, s32);

HudCommand *menu_draw_title(HudCommand *arg0) {
    static u8 fade = 0;
    s32 alpha;

    if (gCutsceneState[0] == 1) {
        fade = 0;
        return arg0;
    }
    alpha = fade + gFrameTicks * 4;
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    fade = alpha;
    { HudCommand *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)gHudDrawSetup; }
    if (gMenuState->mode == 1) {
        return menu_draw_join(arg0);
    }
    if (gMenuState->mode == 0) {
        if (gMenuState->page == 1 && gCheatEntryOpen != 0) {
            arg0 = ui_text_entry_update_and_draw(arg0);
        } else {
            alpha = (gMenuState->turn - 0.5f) * 512.0f;
            if (alpha < 0) {
                alpha = -alpha;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            if (fade < alpha) {
                alpha = fade;
            }
            if (gMenuState->page == 1) {
                alpha = (gMenuPageFade * alpha) >> 8;
                if (alpha >= 0xFE) {
                    alpha = 0xFF;
                }
            }
            { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0xFF, 16, 8) | _SHIFTL(0xFF, 8, 8) | _SHIFTL(alpha, 0, 8); }
            { HudCommand *command = arg0++; command->w0 = 0xEF002C3F; command->w1 = 0x504244; }
            gHudImage.image.id = gTitlePageImages[gMenuState->page];
            arg0 = image_draw_blocks(arg0, &gHudImage, 0x94, 0x1E, 3, 1, 1.0f, 0);
        }
        if (gMenuState->travel >= 0.5f) {
            if (gMenuState->page >= 3) {
                if (gSaveSlots[gMenuState->page - 3].index != -1) {
                    arg0 = menu_draw_save_slot(arg0, gSaveSlots[gMenuState->page - 3].status);
                }
            }
        }
    }
    return arg0;
}

f32 cosf(f32);
f32 sinf(f32);
void actor_remove(u8 *, s32);
s32 match_add_partners(s32 *);
void menu_spawn_character(s32, s32);

s32 gMatchPageImages[8] = { 0x831, 0x884, 0x8A4, 0x80B, 0x7BC, 0x7B9, 0x822, 0x808 };


f32 cosf(f32);
f32 sinf(f32);
void actor_remove(u8 *, s32);
s32 match_add_partners(s32 *);
void menu_spawn_character(s32, s32);

HudCommand *menu_draw_join(HudCommand *gdl) {
    static s8 sJoinImagePage = 0;
    s32 alpha;
    s32 fade;
    s32 y;
    s32 width;
    s32 height;
    f32 scale;
    f32 slide;
    f32 phase;
    s8 count;
    s32 shade;
    f32 angle;
    s32 prevY;
    s32 nextY;
    s32 slot;
    s32 step;
    s32 centerY;
    s32 rows;
    s32 glow;
    s32 i;
    s32 found;

    alpha = (s32)((gMenuState->turn - 0.5f) * 512.0f);
    if (alpha < 0) alpha = -alpha;
    if (alpha >= 0x100) alpha = 0xFF;
    { HudCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (gMenuState->travel == 0.0f && gMenuState->travelSpeed == 0.0f) {
        sJoinImagePage = gMenuState->page;
    } else if (gMenuState->page == 0 && gMenuState->travelSpeed < 0.0f) {
        sJoinImagePage = 4;
    }
    if (gMenuState->page == 0) {
        y = 0x6A;
        fade = 0xFF - (s32)(gMenuState->travel * 300.0f);
    } else {
        fade = alpha;
        if (sJoinImagePage == 4) {
            slide = 68.0f;
        } else {
            slide = 76.0f;
        }
        y = 0x6A - (s32)(gMenuState->travel * slide);
    }
    if (gMenuState->drawnSetupScreen != 3) {
        if (fade > 0 && gMatchPageImages[sJoinImagePage] != NULL) {
            { HudCommand *command = gdl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(fade, 0, 8); }
            width = 2;
            if (sJoinImagePage == 4) {
                scale = 0.8f;
                height = 2;
            } else {
                scale = 1.0f;
                height = 1;
                if (sJoinImagePage != 0) width = 3;
            }
            gHudImage.image.id = gMatchPageImages[sJoinImagePage];
            gdl = image_draw_blocks(gdl, &gHudImage, 0x94, y, width, height, scale, 0);
        }
        fade = 0xFF - (s32)(gMenuState->travel * 300.0f);
        if (fade > 0) {
            { HudCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
            { HudCommand *command = gdl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(fade, 0, 8); }
            gHudImage.image.id = (u32)gJoinMultiFirstId;
            gdl = image_draw_blocks(gdl, &gHudImage, 0x94, 0x1E, 3, 1, 1.0f, 0);
        }
    }
    switch (gMenuState->drawnSetupScreen) {
    case 0:
        gMenuJoinFades[0] = 0;
        gMenuJoinFades[1] = 0xFF;
        gMenuJoinFades[2] = 0xFF;
        gMenuJoinFades[3] = 0xFF;
        if (gMenuState->travel >= 0.5f && gMenuState->page == 4) {
            shade = (gMenuTravelFade * gMenuPageFade) >> 8;
            if (shade >= 0xFE) shade = 0xFF;
            angle = 0.62831855f;
            angle += angle + angle * gMenuMarkerMove;
            prevY = 0x7E - (s32)(cosf(angle) * 52.0f);
            slot = gMenuState->cursor - 4;
            if (slot < 0) slot += 5;
            for (step = 1; step != 8; step++) {
                angle -= 0.62831855f;
                nextY = 0x7E - (s32)(cosf(angle) * 52.0f);
                if (prevY < nextY) {
                    rows = nextY - prevY;
                    { HudCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
                    { HudCommand *command = gdl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(shade, 0, 8); }
                    centerY = (rows >> 1) + prevY;
                    scale = rows * 0.03125f;
                    gHudImage.image.id = gMatchRuleImages[slot];
                    gdl = image_draw_blocks(gdl, &gHudImage, 0x53, centerY, 2, 1, scale, -1);
                    if (gMenuMarkerMove == 0.0f && step == 5 && gMenuChoice == 0) {
                        glow = (gDisplayTicks * 2) & 0x7F;
                        if (glow >= 0x40) glow = 0x7F - glow;
                        // RULE-EXCEPTION: reuse, alpha holds the pulse level here (0x151ECB78 addu/addu/addiu 0x3F before the multu); folding it into the multiply scores 10, a block local 532; reusing fade instead also scores 0 (interchangeable)
                        alpha = glow + glow + glow + 0x3F;
                        glow = (shade * alpha) >> 8;
                        if (glow >= 0x100) glow = 0xFF;
                        { HudCommand *command = gdl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(glow, 0, 8); }
                        gHudImage.image.id = gMatchRuleImages[slot] + 2;
                        gdl = image_draw_blocks(gdl, &gHudImage, 0x53, centerY, 2, 1, scale, -1);
                    }
                }
                slot++;
                if (slot >= 5) slot -= 5;
                prevY = nextY;
            }
        }
        break;
    case 4: {
        s32 dir;
        s32 x;
        s32 pulse;
        s32 remaining;
        s32 index;
        s32 scores[3];

        phase = (gDisplayTicks & 0x3F) * 0.09817469f;
        pulse = (sinf(phase + 0.7853975f) + 1.0f) * 127.0f;
        pulse = (gMenuPageFade * pulse) >> 8;
        if (gMenuState->page == 7) {
            x = 0x70;
            count = 2;
        } else {
            x = 0x28;
            count = 4;
        }
        remaining = match_add_partners(scores);
        if (remaining != 0) index = 0;
        for (i = 0; i < count; i++, x += 0x48) {
            s32 j;

            found = -1;
            dir = 1;
            for (j = 0; j < gJoinedPlayerCount; j++) {
                if (i == gMenuSlotPlayers[j]) {
                    found = j;
                    j = gJoinedPlayerCount;
                    dir = -1;
                }
            }
            if (i != 0 && gMenuCharacters[0] != NULL) {
                if (gMenuJoinFades[i] != 0xFF) {
                    if (gMenuCharacters[i] == NULL && found != -1) {
                        menu_spawn_character(i, gMenuCharacterChoices[found]);
                    }
                } else if (gMenuCharacters[i] != NULL) {
                    actor_remove((u8 *)gMenuCharacters[i], 1);
                    gMenuCharacters[i] = NULL;
                }
            }
            fade = gMenuJoinFades[i];
            fade += dir * (gFrameTicks << 3);
            if (fade >= 0x100) {
                fade = 0xFF;
            } else if (fade < 0) {
                fade = 0;
            }
            gMenuJoinFades[i] = fade;
            { HudCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
            { HudCommand *command = gdl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(gMenuPageFade, 0, 8); }
            /* Both values are asset IDs. Storing them as pointers keeps their loads in the loop.
             * With u32 the compiler moves them out. */
            gHudImage.image.table = (u32 *)(gBootRareLogoId + 2);
            gdl = image_draw_blocks(gdl, &gHudImage, x, 0x8C - (s32)(fade * (1.0f / 7.0f)), 1, 1, 1.0f, 0);
            if (fade > 0) {
                { HudCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
                { HudCommand *command = gdl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(pulse, 0, 8); }
                gdl = image_draw_blocks(gdl, &gHudImage, x, 0x8C - (s32)(fade * (1.0f / 7.0f)), 1, 1, 1.0f, 1);
            }
            if (fade > 0) {
                { HudCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
                fade = (gMenuPageFade * fade) >> 8;
                if (fade >= 0xFE) fade = 0xFF;
                { HudCommand *command = gdl++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(fade, 0, 8); }
                gHudImage.image.table = (u32 *)gJoinPurpleMarkerId;
                gdl = image_draw_blocks(gdl, &gHudImage, x, 0x82, 1, 1, 1.0f, 0);
            }
            hud_set_primary_rgba(0xFF, 0xFF, 0xFF, gMenuPageFade);
            hud_queue_layout_at(x, 0x41, 0x80, (u8 *)"#\0", i + 1);
            if (remaining != 0 && found >= 0 && gMenuSlotPlayers[found] >= 0) {
                remaining--;
                hud_queue_layout_at(x, 0xA8, 0, (u8 *)"#\0", 0x38);
                hud_queue_layout_at(x, 0xA2, 0x81, "%d", scores[index] + 1);
                index++;
            }
        }
    }
        break;
    case 3:
        gdl = hud_draw_result_table(gdl, 0x6A, 0xFF, 0);
        break;
    }
    return gdl;
}
s32 gMatchRuleImages[5] = { 0x7C0, 0x7C6, 0x7CF, 0x825, 0x81C };
void *sprite_draw_end(void *);
HudCommand *image_draw_blocks(HudCommand *, TextureSource *, s32, s32, s32, s32, f32, s32);

HudCommand *menu_draw_end_picture(HudCommand *arg0) {
    s32 alpha;

    { HudCommand *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)gHudDrawSetup; }
    alpha = gMenuTicks * 4;
    if (alpha >= 256) alpha = 255;
    { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
    arg0 = image_draw_blocks(arg0, &gEndPictureColorImage, 146, 108, 8, 3, 1.0f, 0);
    { HudCommand *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { HudCommand *command = arg0++; command->w0 = 0xFCFFD3FF; command->w1 = 0xFFA6FF7F; }
    { HudCommand *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0x80, 16, 8) | _SHIFTL(0x20, 8, 8) | _SHIFTL((gMenuPulse * (alpha + 1)) >> 8, 0, 8); }
    return sprite_draw_end(image_draw_blocks(arg0, &gEndPictureIntensityImage, 146, 108, 8, 3, 1.0f, 0));
}
void *render_fill_rect(void *, s32, s32, s32, s32);

HudCommand *menu_draw_fade(HudCommand *gdl) {
    if (gMenuFade == 0) {
        return gdl;
    }
    { HudCommand *command = gdl++; command->w0 = 0xE7000000; command->w1 = 0; }
    { HudCommand *command = gdl++; command->w0 = 0xEF082C3F; command->w1 = 0x00504340; }
    { HudCommand *command = gdl++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFEFB7D; }
    {
        HudCommand *command = gdl++;
        command->w0 = 0xFB000000;
        command->w1 = _SHIFTL(0, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(gMenuFade, 0, 8);
    }
    return render_fill_rect(gdl, 0, 0, gScreenWidth, gScreenHeight);
}

void *image_set_tile(Gfx *gdl, TextureSource *texture, s32 *blockSizeOut) {
    s32 masks;
    s32 maskt;
    s32 i;
    s32 fmt;
    s32 size;

    size = texture->width * texture->height + gTextureLoadRoundBias[texture->size];
    size >>= gTextureLoadCountShift[texture->size];
    *blockSizeOut = size;
    masks = 1;
    for (i = 2; i < texture->width; i *= 2) {
        masks++;
    }
    maskt = 1;
    for (i = 2; i < texture->height; i *= 2) {
        maskt++;
    }
    fmt = texture->format;
    gDPPipeSync(gdl++);
    gDPSetTile(gdl++, fmt, gTextureLoadTexelSizes[texture->size], 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPSetTile(gdl++, fmt, texture->size, ((texture->width * gTextureTileLineFactors[texture->size]) + 7) >> 3, 0,
               G_TX_RENDERTILE, 0,
               G_TX_CLAMP, maskt, G_TX_NOLOD, G_TX_CLAMP, masks, G_TX_NOLOD);
    {
        Gfx *tileSize = gdl++;

        tileSize->words.w0 = _SHIFTL(G_SETTILESIZE, 24, 8);
        tileSize->words.w1 = _SHIFTL((texture->width - 1) << G_TEXTURE_IMAGE_FRAC, 12, 12) |
                             _SHIFTL((texture->height - 1) << G_TEXTURE_IMAGE_FRAC, 0, 12);
    }
    return gdl;
}
void *image_set_tile(Gfx *, TextureSource *, s32 *);

HudCommand *image_draw_blocks(HudCommand *gdl, TextureSource *source, s32 x, s32 y,
                              s32 columns, s32 rows, f32 scaleY, s32 firstBlock) {
    s32 column;
    s32 row;
    s32 width;
    s32 height;
    s32 top;
    s32 blockSize;
    s32 resource;
    s32 dsdx;
    s32 dtdy;
    s32 address;
    s32 continued;
    s32 remaining;
    f32 scaleX;

    continued = 0;
    gdl = image_set_tile((Gfx *)gdl, source, &blockSize);
    if (firstBlock < 0) {
        scaleX = 1.0f;
        firstBlock = 0;
    } else {
        scaleX = scaleY;
    }
    resource = (s32)(source->image.id + firstBlock);
    width = (u32)source->width * scaleX * gHudScaleX;
    height = (u32)source->height * scaleY * gHudScaleY;
    dtdy = 1024.0f / (scaleY * gHudScaleY);
    dsdx = 1024.0f / (scaleX * gHudScaleX);
    x = x * gHudScaleX;
    y = y * gHudScaleY;
    x -= (width * columns) >> 1;
    top = y - ((height * rows) >> 1);
    for (column = 0; column < columns; column++) {
        y = top;
        for (row = 0; row < rows; row++) {
            if (!continued) {
                address = flat_asset_load(resource, &remaining, 3, 0);
            }
            if (address != (s32)0x80000000) {
                gDPPipeSync(gdl++);
                gDPSetTextureImage(gdl++, source->format, gTextureLoadTexelSizes[source->size], 1, address);
                gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, blockSize - 1, 0);
                { HudCommand *command = gdl++; command->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(MAX((s16)(((x + width) << 2)), 0), 12, 12) | _SHIFTL(MAX((s16)(((y + height) << 2)), 0), 0, 12)); command->w1 = (_SHIFTL((0), 24, 3) | _SHIFTL(MAX((s16)((x << 2)), 0), 12, 12) | _SHIFTL(MAX((s16)((y << 2)), 0), 0, 12)); { HudCommand *command = gdl++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = (u32)((_SHIFTL(((0) - (((s16)((x << 2)) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)((x << 2)) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)((x << 2)) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((0) - ((((y << 2)) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)((y << 2)) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)((y << 2)) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); } { HudCommand *command = gdl++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = (u32)((_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); } }
            }
            y += height;
            if (remaining > 0x1000) {
                continued = 1;
                if (address != 0) {
                    address += (blockSize << source->size) >> 1;
                }
                remaining -= (blockSize << source->size) >> 1;
            } else {
                continued = 0;
                resource++;
            }
        }
        x += width;
    }
    gDPPipeSync(gdl++);
    return gdl;
}

s32 memory_alloc(s32, s32, s32, s32);
void memory_free(s32);
s32 attached_model_create(s32, s32, HudCommand ***, u8 *, void **, void **, AttachedModel **);
void matrix_identity(void *);

UiModel *ui_model_create(s32 modelId, s32 animationSet, s32 animationId, f32 animationSpeed) {
    UiModel *object;
    f32 *matrix0;
    f32 *matrix1;
    HudCommand *src;
    HudCommand *dst;
    s32 i;
    s32 j;
    s32 size;
    u32 opcode;

    object = (UiModel *)memory_alloc(0xA8, 1, 0, 1);
    if (object == NULL) {
        return NULL;
    }
    object->textureTimer = 1;
    if (attached_model_create(modelId, animationSet, &object->original, &object->count, &object->vertices,
                              &object->unk_20, &object->actor) != 0) {
        memory_free((s32)object);
        return NULL;
    }
    matrix0 = object->matrix0;
    matrix_identity(matrix0);
    matrix1 = object->matrix1;
    matrix_identity(matrix1);
    object->actor->parentMatrix[0] = matrix0;
    object->actor->parentMatrix[1] = matrix1;
    attached_model_start_animation(object->actor, 1, animationId, animationSpeed, 0.0f, 0);
    for (i = 0; i < object->count; i++) {
        size = 0;
        src = object->original[i];
        do {
            opcode = (src->w0 >> 24) & 0xFF;
            src++;
            size += 8;
        } while (opcode != 0xDF);
        object->copies[i] = (HudCommand *)memory_alloc(size, 1, 1, 1);
        if (object->copies[i] == NULL) {
            for (j = 0; j < i; j++) {
                memory_free((s32)object->copies[j]);
            }
            memory_free((s32)object);
            return NULL;
        }
    }
    for (i = 0; i < object->count; i++) {
        dst = object->copies[i];
        src = object->original[i];
        do {
            dst->w0 = src->w0;
            dst->w1 = src->w1;
            src++;
            opcode = (dst->w0 >> 24) & 0xFF;
            if (opcode == 0xEF) {
                dst->w0 &= 0xFFFEFFFF;
                dst->w1 = 0x5041C8;
            }
            if (opcode == 0xFC) {
                dst->w0 = 0;
            }
            dst++;
        } while (opcode != 0xDF);
    }
    return object;
}
void memory_set_tag(void *, s32);

/* Descriptive role: ui_release_model_resources.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void ui_release_model_resources(void *uiModel) {
    s32 displayListIndex;

    if (uiModel != 0) {
        attached_model_release(((UiModel *)uiModel)->actor);
        memory_set_tag(uiModel, 4);
        for (displayListIndex = 0; displayListIndex < ((UiModel *)uiModel)->count; displayListIndex++) {
            memory_set_tag(((UiModel *)uiModel)->copies[displayListIndex], 4);
        }
    }
}
void attached_model_build_matrices(AttachedModel *);

/* This unit's .data continues from 0x80090110 to 0x80090150 (maintainer ruling
 * 2026-12-12, one end fixed): the two display lists ui_model_draw calls around
 * the copies, the resource pointer and the sprite record that menu_draw_save_slot fills
 * and draws, plus two zero words up to the 16-byte boundary.
 * Evidence: docs/evidence/data-layout/game_unit_data.md */
Gfx gUiModelTextureOn[] = {
    gsDPPipeSync(),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

Gfx gUiModelTextureOff[] = {
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsSPEndDisplayList(),
};

Gfx *ui_model_draw(Gfx *gdl, UiModel *model,
                                f32 x, f32 y, f32 scale) {
    s32 index;
    Gfx *original;
    s32 resource;
    s32 texture;

    original = gdl;
    if (gHudScaleX != 1.0f) {
        x *= gHudScaleX;
        y *= gHudScaleY;
        scale *= gHudScaleX;
    }
    matrix_identity((u8 *)model + (gFrameBufferIndex << 6) + 0x28);
    *(f32 *)((u8 *)model + (gFrameBufferIndex << 6) + 0x58) = x;
    *(f32 *)((u8 *)model + (gFrameBufferIndex << 6) + 0x5C) = y;
    *(f32 *)((u8 *)model + (gFrameBufferIndex << 6) + 0x60) = -100.0f;
    *(f32 *)((u8 *)model + (gFrameBufferIndex << 6) + 0x28) = scale;
    *(f32 *)((u8 *)model + (gFrameBufferIndex << 6) + 0x3C) = scale;
    *(f32 *)((u8 *)model + (gFrameBufferIndex << 6) + 0x50) = scale;
    attached_model_build_matrices(model->actor);
    { Gfx *command = gdl++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)&gMatrixIdentity; }
    { Gfx *command = gdl++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)gHudProjection; }
    { Gfx *command = gdl++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)gUiModelTextureOn; }
    { Gfx *command = gdl++; command->words.w0 = 0xFC12FE25; command->words.w1 = 0xFFFFFBFD; }
    { Gfx *command = gdl++; command->words.w0 = 0xD9000000; command->words.w1 = 0; }
    { Gfx *command = gdl++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x200404; }
    { Gfx *command = gdl++; command->words.w0 = 0xFA000000; command->words.w1 = 0xFFFFFFFF; }
    { Gfx *command = gdl++; command->words.w0 = 0xFB000000; command->words.w1 = (gHudModelAlpha & 0xFF) | 0xFFFFFF00; }
    { Gfx *command = gdl++; command->words.w0 = 0xF8000000; command->words.w1 = 0xFF; }
    { Gfx *command = gdl++; command->words.w0 = 0xDB06000C; command->words.w1 = (u32)model->actor->matrices[gFrameBufferIndex]; }
    { Gfx *command = gdl++; command->words.w0 = 0xDB060004; command->words.w1 = (u32)model->vertices; }
    if (model == gPauseScoreModel) {
        if (--model->textureTimer == 0) {
            model->textureTimer = (random_u32() & 0x7F) + 15;
        }
        if (model->textureTimer < 7) resource = (s32)gPauseScoreEyesClosedId;
        else resource = (s32)gPauseScoreEyesOpenId;
        texture = flat_asset_load(resource, 0, 3, 0);
        if (texture == (s32)0x80000000) return original;
        { Gfx *command = gdl++; command->words.w0 = 0xDB060018; command->words.w1 = texture; }
        { Gfx *command = gdl++; command->words.w0 = 0xDB06001C; command->words.w1 = texture; }
    }
    for (index = 0; index < (s32)model->count; index++) {
        { Gfx *command = gdl++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)model->copies[index]; }
    }
    { Gfx *command = gdl++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)gUiModelTextureOff; }
    return gdl;
}
/* The 0x1A8 owner contains two text banks and thirty 12-byte resources. */
typedef struct {
    HudCommand *commands;
} Game215960ResourceHeader;

typedef struct {
    HudCommand *commands;
    Game215960ResourceHeader *allocation;
    void *dependencies;
} Game215960Resource;

typedef struct {
    u8 text[2][0x20];
    Game215960Resource resources[30];
} Game215960ResourceState;

typedef struct {
    s16 position[3];
    u16 flag;
    s16 texture[2];
    u8 color[4];
} Game215960Vertex;

s32 memory_alloc(s32, s32, s32, s32);
s32 asset_load_relocated(u32 *, s32, s32 *, s32, ...);
s32 display_list_load_textures(s32, s32, u32, s32, void *);
Game215960Resource *gTextEntryKeys = NULL;
TextureSource gSaveSlotImage = { { 0 }, 1, 0, 64, 22, 0, 2 };

/* Descriptive role: ui_text_entry_key_models_load.
 * Loads bank-09 entries 453..482 into thirty 12-byte resource records and
 * initializes text-entry state and model commands. Per-model load results
 * are dereferenced without a local failure check.
 * Evidence: docs/evidence/assets/naming/text_entry_model_role_names.md.
 */
void ui_text_entry_key_models_load(void) {
    s32 resourceId;
    s32 index;
    Game215960ResourceHeader *resource;
    HudCommand *command;
    s32 opcode;
    gTextEntryKeys = 0;
    gTextEntry = (u8 *)memory_alloc(0x1A8, 1, 0, 0);
    if (gTextEntry != 0) {
        gTextEntryKeys = ((Game215960ResourceState *)gTextEntry)->resources;
        for (resourceId = 0x1C5, index = 0; resourceId != 0x1E3; resourceId++, index++) {
            resource = (Game215960ResourceHeader *)asset_load_relocated(0, 1, 0, 2, 9, resourceId);
            gTextEntryKeys[index].allocation = resource;
            gTextEntryKeys[index].commands = resource->commands;
            display_list_load_textures((s32)gTextEntryKeys[index].commands, 0, 1, 0x3E,
                         &gTextEntryKeys[index].dependencies);
            command = gTextEntryKeys[index].commands;
            do {
                opcode = (command->w0 >> 24) & 0xFF;
                if (opcode == 1) {
                    command->w1 += (u32)resource;
                    {
                        Game215960Vertex *vertex = (Game215960Vertex *)(command->w1 | 0x80000000U);
                        u8 *color;
                        u8 *nextColor;

                        color = vertex->color;
                        color[0] = 0;
                        color[1] = 0;
                        color[2] = 0;
                        color[3] = 0xFF;
                        vertex++;
                        nextColor = vertex->color;
                        nextColor[0] = 0;
                        nextColor[1] = 0;
                        nextColor[2] = 0;
                        nextColor[3] = 0xFF;
                    }
                }
                if (opcode == 0xFC) {
                    command->w0 = 0xFC127E05;
                    command->w1 = 0xFFFFF3F8;
                }
                if (opcode == 0xEF) {
                    command->w0 |= 0x100000;
                    command->w1 = 0x0F0A4000;
                }
                command++;
            } while (opcode != 0xDF);
        }
        gTextEntryColumn = 0;
        gTextEntryRow = 0;
        gTextEntryKeyDepth = 0;
        gTextEntryLength = 0;
        gTextEntry[0] = 0;
        gTextEntry[0x20] = 0;
        gTextEntryRepeats = 0;
    }
}

/* Descriptive role: ui_text_entry_update_and_draw.
 * Updates selection/text, evaluates submitted text against loaded tables,
 * and submits all thirty key display lists with selected-key state.
 * Evidence: docs/evidence/assets/naming/text_entry_model_role_names.md.
 */
s32 memory_alloc(s32, s32, s32, s32);
void sound_play_with_pan(s32, s32, s32, s32, s32);
void voice_play(s32, s32, s32);
void text_measure(const void *, s32 *, s32 *, s32 *);
void matrix_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32);
void guPerspective(void *, void *, f32, f32, f32, f32, f32);
void matrix_translate_fixed(void *, f32, f32, f32);
s32 actor_find_script_command(s32, s32);
void *actor_find_by_id(u8);

HudCommand *ui_text_entry_update_and_draw(HudCommand *gdl) {
    s32 changed;
    s32 sound;
    s32 i;
    u8 *text;
    s32 selected;
    s32 j;
    s32 matrix;
    u8 *word;
    u32 mask;
    u16 perspNorm;
    u8 columns;
    s32 index;
    s32 animation;
    u8 letter;
    s32 width;
    s32 height;
    s32 descent;
    Actor *actor;

    sound = 0;
    if (gTextEntryKeys == NULL) {
        return gdl;
    }
    changed = 0;
    if (gMenuState->buttons & 1) {
        changed = 1;
        gTextEntryRow--;
    }
    if (gMenuState->buttons & 2) {
        gTextEntryRow++;
        if (gTextEntryRow == 4 && gTextEntryColumn >= 5) {
            gTextEntryColumn = 4;
        }
        changed = 1;
    }
    if (gTextEntryRow < 0) {
        gTextEntryRow = 5;
    }
    if (gTextEntryRow >= 6) {
        gTextEntryRow = 0;
    }
    if (gMenuState->buttons & 8) {
        gTextEntryColumn++;
        changed = 1;
    }
    if (gMenuState->buttons & 4) {
        gTextEntryColumn--;
        changed = 1;
    }
    if (gTextEntryRow == 4) {
        columns = 5;
    } else if (gTextEntryRow == 5) {
        columns = 1;
    } else {
        columns = 6;
    }
    if (gTextEntryColumn < 0) {
        gTextEntryColumn = columns - 1;
    }
    if (gTextEntryColumn >= columns) {
        gTextEntryColumn = 0;
    }
    if (changed) {
        sound_play_with_pan(0x62D, 0x4650, 0x40, 0, 0);
    }
    selected = gTextEntryRow * 6 + gTextEntryColumn;
    if (gTextEntryRow == 5) {
        selected--;
    }
    matrix = memory_alloc(0x80, 4, 2, 0);
    if (gControllerPads[0].button & 0x8000) {
        gTextEntryKeyDepth += 8;
    } else {
        gTextEntryKeyDepth -= 8;
    }
    if (gTextEntryKeyDepth < 0) {
        gTextEntryKeyDepth = 0;
    }
    if (gTextEntryKeyDepth >= 13) {
        gTextEntryKeyDepth = 12;
    }
    if (gMenuState->buttons & 0x10) {
        // RULE-EXCEPTION: reuse, i holds the typed letter, the scan indices and the caret x in $s4 (0x151EE3D8, 0x151EE484, 0x151EEB44); a separate x takes $s0 (score 485) and a separate letter takes $s1 (score 730), both with frame 0xD0
        i = selected + 'A';
        sound_play_with_pan(0x500, 0x7D00, 0x40, 0, 0);
        if (gTextEntryRow == 5) {
            i = ' ';
        } else if (gTextEntryRow == 4) {
            if (gTextEntryColumn == 0) {
                if (gTextEntryLength > 0) {
                    gTextEntryLength--;
                }
                gTextEntry[gTextEntryLength] = 0;
                i = 0;
            } else if (gTextEntryColumn == 1) {
                i = '.';
            } else if (gTextEntryColumn == 4) {
                /* Strings 0x90..0xA2 hold one letter column each; a code's bit stays set while its letters match. */
                mask = 0xFFC3FFFE;
                for (i = 0x90; i < 0xA3; i++) {
                    text = gMenuTexts[i];
                    index = i - 0x90;
                    if (index < gTextEntryLength) {
                        letter = gTextEntry[index];
                    } else {
                        letter = ' ';
                    }
                    for (j = 0; j < 32; j++) {
                        if (letter != text[j]) {
                            mask &= ~(1 << j);
                        }
                    }
                }
                // RULE-EXCEPTION: reuse, j holds the compared index and then the found bit in $a2 (0x151EE4D4, 0x151EE4F4); with a separate local the loop at 0x151EE4BC is unrolled four times (score 5750)
                j = -1;
                for (i = 0; i < 33; i++) {
                    if (mask & 1) {
                        j = i;
                    }
                    mask >>= 1;
                }
                if (j >= 0) {
                    s32 bit = 1 << j;

                    gCheatFlags |= bit;
                    if (bit == 0x400) {
                        gCheatFlags &= ~0x800;
                    } else if (bit == 0x800) {
                        gCheatFlags &= ~0x400;
                    }
                    animation = 0x10;
                    sound = (random_u32() & 1) + 0xC3;
                } else {
                    animation = 0x11;
                    /* Compare each typed word with strings 0xA3..0xC7. */
                    for (i = 0xA3; i < 0xC8 && sound == 0; i++) {
                        text = gTextEntry;
                        while (text != NULL && (word = gMenuTexts[i]) != NULL) {
                            j = 0;
                            while (word[j] == *text && *text != 0 && word[j] != 0) {
                                text++;
                                j++;
                            }
                            if (word[j] == 0 && (*text == ' ' || *text == 0)) {
                                text = NULL;
                                sound = (random_u32() & 1) + 0xC1;
                            } else if (*text == ' ') {
                                text++;
                            } else {
                                while (*text && *text != ' ') {
                                    text++;
                                }
                                if (!*text) {
                                    text = NULL;
                                }
                            }
                        }
                    }
                    if (sound == 0) {
                        sound = (random_u32() & 1) + 0xC5;
                        /* The previous entry is kept 0x20 bytes after the current one. */
                        i = 0;
                        while (gTextEntry[i + 0x20] && gTextEntry[i] && gTextEntry[i + 0x20] == gTextEntry[i]) {
                            i++;
                        }
                        if (!gTextEntry[i + 0x20] && !gTextEntry[i]) {
                            gTextEntryRepeats++;
                            if (gTextEntryRepeats == 1) {
                                sound = 0xC7;
                            }
                        } else {
                            gTextEntryRepeats = 0;
                        }
                    } else {
                        gTextEntryRepeats = 0;
                    }
                }
                for (i = 0; gTextEntry[i]; i++) {
                    gTextEntry[i + 0x20] = gTextEntry[i];
                }
                gTextEntry[i + 0x20] = 0;
                i = 0;
                if (sound != 0) {
                    voice_play(sound, 0x7D00, 0x40);
                }
                actor = actor_find_by_id(9);
                if (actor != NULL) {
                    actor->scriptKey = animation;
                    gActorCurrent = actor;
                    gDebugActorIndex = gActorCurrent - gActors;
                    actor->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, actor->scriptKey);
                    actor->scriptTimer = 0;
                }
                gTextEntryLength = 0;
                gTextEntry[gTextEntryLength] = 0;
            } else {
                i -= 2;
            }
        }
        if (i > 0) {
            gTextEntry[gTextEntryLength] = i;
            if (gTextEntryLength < 19) {
                gTextEntryLength++;
            }
            gTextEntry[gTextEntryLength] = 0;
        }
    }
    matrix_rotate_translate_fixed(matrix, -30.0f, -10.0f, 0.0f, -115.0f, 10.0f, -530.0f);
    matrix_translate_fixed((void *)(matrix + 0x40), 0.0f, 0.0f, -(f32)gTextEntryKeyDepth);
    guPerspective(gHudProjection, &perspNorm, 50.0f, 60.6f, 53.0f, 20000.0f, 1.0f);
    gSPPerspNormalize(gdl++, perspNorm);
    gSPMatrix(gdl++, gHudProjection, G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
    gSPClearGeometryMode(gdl++, 0xFFFFFFFF);
    gSPSetGeometryMode(gdl++, G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH);
    gSPMatrix(gdl++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    for (i = 0; i < 30; i++) {
        gDPPipeSync(gdl++);
        if (i == selected) {
            gDPSetEnvColor(gdl++, 0xFF, 0, 0xFF, gMenuPageFade);
            gSPMatrix(gdl++, matrix + 0x40, G_MTX_MODELVIEW | G_MTX_MUL | G_MTX_NOPUSH);
        } else {
            gDPSetEnvColor(gdl++, 0xFF, 0xFF, 0xFF, gMenuPageFade);
        }
        gSPDisplayList(gdl++, gTextEntryKeys[i].commands);
        if (i == selected) {
            gSPMatrix(gdl++, matrix, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        }
    }
    hud_set_primary_rgba(0xFF, 0xB1, 0x1E, gMenuPageFade);
    text_measure(gTextEntry, &width, &height, &descent);
    i = 0x4B - (width >> 1);
    if (i < 10) {
        i = 10;
    }
    hud_queue_layout_at(i, 0xB4, 0x80, gTextEntry);
    if ((gDisplayTicks & 0x1F) >= 10) {
        width = i + width + 2;
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
        hud_queue_layout_at(width, 0xB4, 0x80, "-");
    }
    return gdl;
}
u32 asset_load_path(s32 *, s32, ...);

HudCommand *menu_draw_save_slot(HudCommand *gdl, s32 slotStatus) {
    s32 texture;

    gDPPipeSync(gdl++);
    gDPSetEnvColor(gdl++, 0xFF, 0xFF, 0xFF, gMenuTravelFade);
    texture = flat_asset_load((s32)gSaveFrameCornerId, NULL, 3, 0);
    if (texture != (s32)0x80000000) {
        gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 48, 32, 0,
                             G_TX_CLAMP, G_TX_MIRROR, 6, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(gdl++, 0x2C3F, 0x504244);
        gdl = hud_draw_texture_rect(gdl, 0x190, 0x100, 0x250, 0x200, 0, 0, 0, 0x400, 0x400);
        gdl = hud_draw_texture_rect(gdl, 0x250, 0x100, 0x310, 0x200, 0, 0x5E0, 0, -0x400, 0x400);
    }
    gDPPipeSync(gdl++);
    texture = flat_asset_load((s32)gHudClockAndGraveId, NULL, 3, 0);
    if (texture != (s32)0x80000000) {
        gDPLoadTextureBlockS(gdl++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0,
                             G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gdl = hud_draw_texture_rect(gdl, 0x250, 0xBC, 0x290, 0xFC, 0, 0, 0, 0x400, 0x400);
        gdl = hud_draw_texture_rect(gdl, 0x180, 0xBC, 0x1D0, 0xFC, 0, 0x200, 0x200, 0x400, 0x400);
    }
    if (gSaveSlotImageLevel != slotStatus + 1) {
        s32 table = 0;
        u16 *entries;

        if ((u32)slotStatus < asset_load_path(&table, 1, 0x1D) >> 1) {
            entries = (u16 *)table;
            gSaveSlotImage.image.id = entries[slotStatus];
        } else {
            gSaveSlotImage.image.id = 0;
        }
        memory_free(table);
        gSaveSlotImageLevel = slotStatus + 1;
    }
    if (gSaveSlotImage.image.id != 0) {
        gDPPipeSync(gdl++);
        gdl = image_draw_blocks(gdl, &gSaveSlotImage, 0x94, 0x60, 1, 2, 1.0f, 0);
    }
    return gdl;
}

void cheat_flags_clear(void) {
    gCheatFlags = 0;
}
