#include "types.h"
#include "PR/gbi.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3FC60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct Game3FC60Scene {
    u8 pad0[0x21];
    u8 flags;
} Game3FC60Scene;

typedef struct Game3FC60Record {
    u8 pad0[0x16];
    u16 count;
    u8 pad18[0x10];
    Vtx *colors;
    u8 pad2C[0x74];
} Game3FC60Record;

typedef struct Game3FC60Group {
    s32 pad0;
    u16 *indices;
    s32 count;
} Game3FC60Group;

void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_15012C84(Vtx *, s32);
void func_15012ED8(Gfx *);
extern Game3FC60Scene *D_800B0DF0;
extern Gfx *D_800B0E00[4];
extern Vtx *D_800B0E10[4];
extern Game3FC60Group **D_800B0E30;
extern u8 *D_800B0E34;
extern u8 (***D_800BE520)[3];
extern Game3FC60Record *D_800DBEF4;

void func_150127B0(void) {
    s32 total;
    s32 i;
    s32 j;
    s32 k;
    Vtx *colors;
    Game3FC60Group *groups;

    D_800BE520 = NULL;
    if (D_800B0DF0->flags != 0) {
        total = 0;
        if (D_800B0DF0->flags & 1) {
            for (i = 0; i < 4; i++) {
                total += D_800B0E40[i];
            }
        }
        if (D_800B0DF0->flags & 2) {
            for (i = 0; i < D_800DBEF0; i++) {
                total += D_800DBEF4[i].count;
            }
        }
        D_800BE510[0] = func_10003C40(total * 3, 1, 0, 0);
        if (D_800BE510[0] == NULL) {
            D_800BE510[1] = NULL;
            return;
        }
        D_800BE528 = 0;
        D_800BE564 = 0;
        if (D_800B0DF0->flags & 1) {
            for (i = 0; i < 4; i++) {
                if (D_800B0E10[i] != NULL) {
                    D_800BE510[i] = D_800BE510[0] + D_800BE528 * 3U;
                    func_15012C84(D_800B0E10[i], D_800B0E40[i]);
                } else {
                    D_800BE510[i] = NULL;
                }
            }
        }
        if (D_800B0DF0->flags & 2) {
            D_800BE524 = func_10003C40(D_800DBEF0 * 2, 1, 0, 0);
            for (i = 0; i < D_800DBEF0; i++) {
                if (D_800DBEF4[i].count != 0) {
                    D_800BE524[i] = D_800BE528;
                    func_15012C84(D_800DBEF4[i].colors, D_800DBEF4[i].count);
                } else {
                    D_800BE524[i] = 0xFFFF;
                }
            }
        }
        if (D_800B0DF0->flags & 4) {
            D_800BE520 = func_10003C40(D_800B0E38 * 4, 1, 0, 0);
            func_100226F0(D_800BE520, D_800B0E38 * 4);
            for (i = 0; i < D_800B0E38; i++) {
                if (D_800B0E34[i] == 0) {
                    continue;
                }
                D_800BE520[i] = func_10003C40(D_800B0E34[i] * 4, 1, 0, 0);
                groups = D_800B0E30[i];
                for (j = 0; j < D_800B0E34[i]; j++) {
                    D_800BE520[i][j] = func_10003C40(groups[j].count * 3, 1, 0, 0);
                    if (i < 4) {
                        colors = D_800B0E10[i];
                    } else {
                        colors = D_800DBEF4[i - 4].colors;
                    }
                    for (k = 0; k < groups[j].count; k++) {
                        D_800BE520[i][j][k][0] = colors[groups[j].indices[k]].v.cn[0];
                        D_800BE520[i][j][k][1] = colors[groups[j].indices[k]].v.cn[1];
                        D_800BE520[i][j][k][2] = colors[groups[j].indices[k]].v.cn[2];
                    }
                }
            }
        }
        func_15012ED8(D_800B0E00[0]);
    }
}

void func_15012C84(Vtx *arg0, s32 arg1) {
    u32 i;

    for (i = 0; i < (u32)arg1; i++) {
        D_800BE510[0][D_800BE528 * 3U] = arg0[i].v.cn[0];
        D_800BE510[0][D_800BE528 * 3U + 1] = arg0[i].v.cn[1];
        D_800BE510[0][D_800BE528 * 3U + 2] = arg0[i].v.cn[2];
        D_800BE528++;
    }
}

void func_15012ED8(Gfx *arg0) {
    s32 i;
    s32 op;

    for (i = 0; (op = (s8)(arg0[i].words.w0 >> 24)) != -0x21; i++) {
        if (op == -5) {
            D_800BE550[D_800BE564] = i;
            D_800BE530[D_800BE564 * 3] = (arg0[i].words.w1 >> 24) & 0xFF;
            D_800BE530[D_800BE564 * 3 + 1] = (arg0[i].words.w1 >> 16) & 0xFF;
            D_800BE530[D_800BE564 * 3 + 2] = (arg0[i].words.w1 >> 8) & 0xFF;
            D_800BE564++;
        }
    }
}
