#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_433F0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_next_compact_units.md
 */

s8 player_get_count(void);

void multiplayer_update_flag(s16 arg0, s32 arg1) {
    switch (arg1) {
        case 0x1A:
        case 0x24:
        case 0x2B:
        case 0x2D:
        case 0x30:
        case 0x33:
        case 0x34:
        case 0x3F:
            gMultiplayer = 1;
            D_800BE9E8 = player_get_count() - 1;
            break;
        default:
            gMultiplayer = 0;
            D_800BE9E8 = arg0 - 1;
            break;
    }
}

void views_set_layouts(s32 arg0, s32 arg1) {
    s32 i;
    s32 halfA;
    s32 halfB;
    s32 quarterA;
    s32 quarterB;
    s32 tripleA;
    s32 tripleB;

    for (i = 0; i < 5; i++) {
        D_800BE638[i] = arg0;
        D_800BE650[i] = arg1;
        if (i < 4) {
            if (i >= 2) {
                D_800BE638[i] >>= 1;
            }
            if (i >= 1) {
                D_800BE650[i] >>= 1;
            }
        }
    }
    halfA = arg0 >> 1;
    quarterA = arg0 >> 2;
    halfB = arg1 >> 1;
    quarterB = arg1 >> 2;
    tripleB = quarterB * 3;
    tripleA = quarterA * 3;
    gViewCenters[0][0][0] = halfA;
    gViewCenters[0][0][1] = halfB;
    gViewCenters[0][1][0] = halfA;
    gViewCenters[0][1][1] = halfB;
    gViewCenters[0][2][0] = halfA;
    gViewCenters[0][2][1] = halfB;
    gViewCenters[0][3][0] = halfA;
    gViewCenters[0][3][1] = halfB;
    gViewCenters[0][4][0] = halfA;
    gViewCenters[0][4][1] = halfB;
    gViewCenters[1][0][0] = halfA;
    gViewCenters[1][0][1] = quarterB;
    gViewCenters[1][1][0] = halfA;
    gViewCenters[1][1][1] = tripleB;
    gViewCenters[1][2][0] = halfA;
    gViewCenters[1][2][1] = halfB;
    gViewCenters[1][3][0] = 0;
    gViewCenters[1][3][1] = 0;
    gViewCenters[1][4][0] = 0;
    gViewCenters[1][4][1] = 0;
    gViewCenters[2][0][0] = quarterA;
    gViewCenters[2][0][1] = quarterB;
    gViewCenters[2][1][0] = tripleA;
    gViewCenters[2][1][1] = quarterB;
    gViewCenters[2][2][0] = halfA;
    gViewCenters[2][2][1] = tripleB;
    gViewCenters[2][3][0] = halfA;
    gViewCenters[2][3][1] = halfB;
    gViewCenters[2][4][0] = 0;
    gViewCenters[2][4][1] = 0;
    gViewCenters[3][0][0] = quarterA;
    gViewCenters[3][0][1] = quarterB;
    gViewCenters[3][1][0] = tripleA;
    gViewCenters[3][1][1] = quarterB;
    gViewCenters[3][2][0] = quarterA;
    gViewCenters[3][2][1] = tripleB;
    gViewCenters[3][3][0] = tripleA;
    gViewCenters[3][3][1] = tripleB;
    gViewCenters[3][4][0] = halfA;
    gViewCenters[3][4][1] = halfB;
}
