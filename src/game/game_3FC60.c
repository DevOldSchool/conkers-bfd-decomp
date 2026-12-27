#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_3FC60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
void func_15012C84(Vtx *, s32);
void func_15012ED8(Gfx *);

void func_150127B0(void) {
    s32 total;
    s32 i;
    s32 j;
    s32 k;
    Vtx *colors;
    LevelColorGroup *groups;

    D_800BE520 = NULL;
    if (gSceneHeader->flags != 0) {
        total = 0;
        if (gSceneHeader->flags & 1) {
            for (i = 0; i < 4; i++) {
                total += gLevelVertexCounts[i];
            }
        }
        if (gSceneHeader->flags & 2) {
            for (i = 0; i < gPlacedObjectCount; i++) {
                total += gPlacedObjects[i].vertexCount;
            }
        }
        D_800BE510[0] = memory_alloc(total * 3, 1, 0, 0);
        if (D_800BE510[0] == NULL) {
            D_800BE510[1] = NULL;
            return;
        }
        D_800BE528 = 0;
        D_800BE564 = 0;
        if (gSceneHeader->flags & 1) {
            for (i = 0; i < 4; i++) {
                if (gLevelVertices[i] != NULL) {
                    D_800BE510[i] = D_800BE510[0] + D_800BE528 * 3U;
                    func_15012C84(gLevelVertices[i], gLevelVertexCounts[i]);
                } else {
                    D_800BE510[i] = NULL;
                }
            }
        }
        if (gSceneHeader->flags & 2) {
            D_800BE524 = memory_alloc(gPlacedObjectCount * 2, 1, 0, 0);
            for (i = 0; i < gPlacedObjectCount; i++) {
                if (gPlacedObjects[i].vertexCount != 0) {
                    D_800BE524[i] = D_800BE528;
                    func_15012C84(gPlacedObjects[i].sourceVertices, gPlacedObjects[i].vertexCount);
                } else {
                    D_800BE524[i] = 0xFFFF;
                }
            }
        }
        if (gSceneHeader->flags & 4) {
            D_800BE520 = memory_alloc(gLevelModelCount * 4, 1, 0, 0);
            bzero(D_800BE520, gLevelModelCount * 4);
            for (i = 0; i < gLevelModelCount; i++) {
                if (gLevelColorGroupCounts[i] == 0) {
                    continue;
                }
                D_800BE520[i] = memory_alloc(gLevelColorGroupCounts[i] * 4, 1, 0, 0);
                groups = gLevelColorGroups[i];
                for (j = 0; j < gLevelColorGroupCounts[i]; j++) {
                    D_800BE520[i][j] = memory_alloc(groups[j].count * 3, 1, 0, 0);
                    if (i < 4) {
                        colors = gLevelVertices[i];
                    } else {
                        colors = gPlacedObjects[i - 4].sourceVertices;
                    }
                    for (k = 0; k < groups[j].count; k++) {
                        D_800BE520[i][j][k][0] = colors[groups[j].indices[k]].v.cn[0];
                        D_800BE520[i][j][k][1] = colors[groups[j].indices[k]].v.cn[1];
                        D_800BE520[i][j][k][2] = colors[groups[j].indices[k]].v.cn[2];
                    }
                }
            }
        }
        func_15012ED8(gLevelDisplayLists[0]);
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
