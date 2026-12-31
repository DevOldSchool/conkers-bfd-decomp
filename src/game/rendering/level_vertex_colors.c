#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/level_vertex_colors.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
void level_colors_append_vertices(Vtx *, s32);
void level_colors_scan_environment(Gfx *);

void level_colors_init(void) {
    s32 total;
    s32 i;
    s32 j;
    s32 k;
    Vtx *colors;
    LevelColorGroup *groups;

    gLevelGroupPalettes = NULL;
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
        gLevelVertexPalettes[0] = memory_alloc(total * 3, 1, 0, 0);
        if (gLevelVertexPalettes[0] == NULL) {
            gLevelVertexPalettes[1] = NULL;
            return;
        }
        gPaletteVertexCount = 0;
        gLevelEnvColorCount = 0;
        if (gSceneHeader->flags & 1) {
            for (i = 0; i < 4; i++) {
                if (gLevelVertices[i] != NULL) {
                    gLevelVertexPalettes[i] = gLevelVertexPalettes[0] + gPaletteVertexCount * 3U;
                    level_colors_append_vertices(gLevelVertices[i], gLevelVertexCounts[i]);
                } else {
                    gLevelVertexPalettes[i] = NULL;
                }
            }
        }
        if (gSceneHeader->flags & 2) {
            gObjectPaletteStarts = memory_alloc(gPlacedObjectCount * 2, 1, 0, 0);
            for (i = 0; i < gPlacedObjectCount; i++) {
                if (gPlacedObjects[i].vertexCount != 0) {
                    gObjectPaletteStarts[i] = gPaletteVertexCount;
                    level_colors_append_vertices(gPlacedObjects[i].sourceVertices, gPlacedObjects[i].vertexCount);
                } else {
                    gObjectPaletteStarts[i] = 0xFFFF;
                }
            }
        }
        if (gSceneHeader->flags & 4) {
            gLevelGroupPalettes = memory_alloc(gLevelModelCount * 4, 1, 0, 0);
            bzero(gLevelGroupPalettes, gLevelModelCount * 4);
            for (i = 0; i < gLevelModelCount; i++) {
                if (gLevelColorGroupCounts[i] == 0) {
                    continue;
                }
                gLevelGroupPalettes[i] = memory_alloc(gLevelColorGroupCounts[i] * 4, 1, 0, 0);
                groups = gLevelColorGroups[i];
                for (j = 0; j < gLevelColorGroupCounts[i]; j++) {
                    gLevelGroupPalettes[i][j] = memory_alloc(groups[j].count * 3, 1, 0, 0);
                    if (i < 4) {
                        colors = gLevelVertices[i];
                    } else {
                        colors = gPlacedObjects[i - 4].sourceVertices;
                    }
                    for (k = 0; k < groups[j].count; k++) {
                        gLevelGroupPalettes[i][j][k][0] = colors[groups[j].indices[k]].v.cn[0];
                        gLevelGroupPalettes[i][j][k][1] = colors[groups[j].indices[k]].v.cn[1];
                        gLevelGroupPalettes[i][j][k][2] = colors[groups[j].indices[k]].v.cn[2];
                    }
                }
            }
        }
        level_colors_scan_environment(gLevelDisplayLists[0]);
    }
}

void level_colors_append_vertices(Vtx *vertices, s32 count) {
    u32 i;

    for (i = 0; i < (u32)count; i++) {
        gLevelVertexPalettes[0][gPaletteVertexCount * 3U] = vertices[i].v.cn[0];
        gLevelVertexPalettes[0][gPaletteVertexCount * 3U + 1] = vertices[i].v.cn[1];
        gLevelVertexPalettes[0][gPaletteVertexCount * 3U + 2] = vertices[i].v.cn[2];
        gPaletteVertexCount++;
    }
}

void level_colors_scan_environment(Gfx *commands) {
    s32 i;
    s32 op;

    for (i = 0; (op = (s8)(commands[i].words.w0 >> 24)) != -0x21; i++) {
        if (op == -5) {
            gLevelEnvColorIndices[gLevelEnvColorCount] = i;
            gLevelEnvColors[gLevelEnvColorCount * 3] = (commands[i].words.w1 >> 24) & 0xFF;
            gLevelEnvColors[gLevelEnvColorCount * 3 + 1] = (commands[i].words.w1 >> 16) & 0xFF;
            gLevelEnvColors[gLevelEnvColorCount * 3 + 2] = (commands[i].words.w1 >> 8) & 0xFF;
            gLevelEnvColorCount++;
        }
    }
}
