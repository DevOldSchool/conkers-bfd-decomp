#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/multiplayer_view_layouts.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

s8 player_get_count(void);

void multiplayer_update_flag(s16 viewCount, s32 level) {
    switch (level) {
        case 0x1A:
        case 0x24:
        case 0x2B:
        case 0x2D:
        case 0x30:
        case 0x33:
        case 0x34:
        case 0x3F:
            gMultiplayer = 1;
            gPlayerViewLastIndex = player_get_count() - 1;
            break;
        default:
            gMultiplayer = 0;
            gPlayerViewLastIndex = viewCount - 1;
            break;
    }
}

void views_set_layouts(s32 width, s32 height) {
    s32 i;
    s32 halfWidth;
    s32 halfHeight;
    s32 quarterWidth;
    s32 quarterHeight;
    s32 threeQuarterWidth;
    s32 threeQuarterHeight;

    for (i = 0; i < 5; i++) {
        gViewLayoutWidths[i] = width;
        gViewLayoutHeights[i] = height;
        if (i < 4) {
            if (i >= 2) {
                gViewLayoutWidths[i] >>= 1;
            }
            if (i >= 1) {
                gViewLayoutHeights[i] >>= 1;
            }
        }
    }
    halfWidth = width >> 1;
    quarterWidth = width >> 2;
    halfHeight = height >> 1;
    quarterHeight = height >> 2;
    threeQuarterHeight = quarterHeight * 3;
    threeQuarterWidth = quarterWidth * 3;
    gViewCenters[0][0][0] = halfWidth;
    gViewCenters[0][0][1] = halfHeight;
    gViewCenters[0][1][0] = halfWidth;
    gViewCenters[0][1][1] = halfHeight;
    gViewCenters[0][2][0] = halfWidth;
    gViewCenters[0][2][1] = halfHeight;
    gViewCenters[0][3][0] = halfWidth;
    gViewCenters[0][3][1] = halfHeight;
    gViewCenters[0][4][0] = halfWidth;
    gViewCenters[0][4][1] = halfHeight;
    gViewCenters[1][0][0] = halfWidth;
    gViewCenters[1][0][1] = quarterHeight;
    gViewCenters[1][1][0] = halfWidth;
    gViewCenters[1][1][1] = threeQuarterHeight;
    gViewCenters[1][2][0] = halfWidth;
    gViewCenters[1][2][1] = halfHeight;
    gViewCenters[1][3][0] = 0;
    gViewCenters[1][3][1] = 0;
    gViewCenters[1][4][0] = 0;
    gViewCenters[1][4][1] = 0;
    gViewCenters[2][0][0] = quarterWidth;
    gViewCenters[2][0][1] = quarterHeight;
    gViewCenters[2][1][0] = threeQuarterWidth;
    gViewCenters[2][1][1] = quarterHeight;
    gViewCenters[2][2][0] = halfWidth;
    gViewCenters[2][2][1] = threeQuarterHeight;
    gViewCenters[2][3][0] = halfWidth;
    gViewCenters[2][3][1] = halfHeight;
    gViewCenters[2][4][0] = 0;
    gViewCenters[2][4][1] = 0;
    gViewCenters[3][0][0] = quarterWidth;
    gViewCenters[3][0][1] = quarterHeight;
    gViewCenters[3][1][0] = threeQuarterWidth;
    gViewCenters[3][1][1] = quarterHeight;
    gViewCenters[3][2][0] = quarterWidth;
    gViewCenters[3][2][1] = threeQuarterHeight;
    gViewCenters[3][3][0] = threeQuarterWidth;
    gViewCenters[3][3][1] = threeQuarterHeight;
    gViewCenters[3][4][0] = halfWidth;
    gViewCenters[3][4][1] = halfHeight;
}
