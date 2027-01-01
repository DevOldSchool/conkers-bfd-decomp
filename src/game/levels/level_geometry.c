#include "types.h"
#include "rom_range.h"
#include "game_functions.h"
#include "globals.h"
#include "activity_ids.h"

/*
 * Reviewed source unit: src/game/levels/level_geometry.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_2DF70.md
 */

typedef struct Game2DF70SceneRecord {
    SceneHeader *header;
    s32 headerSize;
    u16 *lookupIds;
} Game2DF70SceneRecord;

/* A display list command read as two signed words: model_build_vertex_batches shifts them with sra. */
typedef struct {
    s32 w0;
    s32 w1;
} ConkerGfx;

s32 display_list_count_triangles();

void level_texture_orbit_reset(void) {
    gLevelTextureOrbitCount = 0;
}

s32 memory_alloc(s32, s32, s32, s32);
s32 flat_asset_load(s32, s32 *, s32, s32);
void sky_generate_points(void);
s32 asset_load_path(void **, s32, ...);

void sky_init_level(s32 level) {
    s32 mode;
    s32 i;
    s32 k;
    s32 start;
    s32 end;
    s32 from[3];
    s32 to[3];
    s32 cur[3];
    u32 color;
    u32 *table;
    s32 count;

    gSkyFillColor[0] = gSceneHeader->color[0];
    gSkyFillColor[1] = gSceneHeader->color[1];
    gSkyFillColor[2] = gSceneHeader->color[2];
    if (gMultiplayer != 0 && gSceneHeader->mode == 4) {
        gSceneHeader->mode = 2;
    }
    mode = gSceneHeader->mode;
    if (mode == 4) {
        if (gViewLastIndex != 1) {
            count = 0x130;
        } else {
            count = 0x1C0;
        }
        for (i = 0; i <= gViewLastIndex; i++) {
            gSkyVertices[i][0] = (Vtx *) memory_alloc(count * (2 * sizeof(Vtx)), 1, 2, 0);
            gSkyVertices[i][1] = gSkyVertices[i][0] + count;
        }
        asset_load_path(&gSkyData, 2, 0xD, gSceneHeader->selection);
        if (gMemoryExpanded != 0) {
            for (i = 0; i < 0x168; i++) {
                flat_asset_load(*gSkyFaceBases[gSceneHeader->selection] + i, NULL, 0x3F, 0);
            }
        }
        gSkyMatrices = (u8 *) memory_alloc((gViewLastIndex + 1) * 0x80, 1, 2, 0);
        if (gLevel == LEVEL_W3_HAUNTED_HOUSE) {
            gSkyLoadBeyondLimit = 1;
        } else {
            gSkyLoadBeyondLimit = 0;
        }
    } else if (mode == 2) {
        gSkyData = (void *) memory_alloc(0x1000, 1, 1, 0);
        table = gSkyData;
        switch (gLevel) {
            case LEVEL_W1_BULL_PADDOCK:
            case LEVEL_W1_TRAINING:
            case LEVEL_WMP_MAIN_WAR:
            case LEVEL_WMP_BEACH_WAR:
                from[0] = 0;
                from[1] = 0;
                from[2] = 0xBF;
                end = 0xA7;
                to[0] = 0xD0;
                to[1] = 0xD5;
                to[2] = 0xFF;
                break;
            case LEVEL_WMP_BEACH:
                from[0] = 0;
                from[1] = 0;
                from[2] = 0;
                end = 0x85;
                to[0] = 0;
                to[1] = 0;
                to[2] = 0x5D;
                break;
            case LEVEL_WMP_TANK:
                from[0] = 0;
                from[1] = 0;
                from[2] = 0;
                end = 0x7B;
                to[0] = 0;
                to[1] = 0;
                to[2] = 0x1F;
                break;
            default:
                from[0] = 0;
                from[1] = 0x67;
                from[2] = 0x38;
                end = 0x23;
                to[0] = 0xC8;
                to[1] = 0xD5;
                to[2] = 0x2E;
                break;
        }
        for (i = 0; i < end; i++) {
            for (k = 0; k < 3; k++) {
                cur[k] = ((to[k] - from[k]) * i) / end + from[k];
            }
            color = (cur[0] << 24) | (cur[1] << 16) | (cur[2] << 8);
            table[i * 4 + 3] = color;
            table[i * 4 + 2] = color;
            table[i * 4 + 1] = color;
            table[i * 4] = color;
        }
        switch (gLevel) {
            case LEVEL_W1_BULL_PADDOCK:
            case LEVEL_W1_TRAINING:
            case LEVEL_WMP_MAIN_WAR:
            case LEVEL_WMP_BEACH_WAR:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xB1;
                to[0] = 0x12;
                to[1] = 0x4E;
                to[2] = 0x19;
                break;
            case LEVEL_WMP_BEACH:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0x9C;
                to[0] = 0x1C;
                to[1] = 0x15;
                to[2] = 0x93;
                break;
            case LEVEL_WMP_TANK:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xA2;
                to[0] = 3;
                to[1] = 0x1C;
                to[2] = 0x36;
                break;
            default:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0x63;
                to[0] = 0xFF;
                to[1] = 0x3E;
                to[2] = 0x12;
                break;
        }
        for (i = start; i < end; i++) {
            for (k = 0; k < 3; k++) {
                cur[k] = ((to[k] - from[k]) * (i - start)) / (end - start) + from[k];
            }
            color = (cur[0] << 24) | (cur[1] << 16) | (cur[2] << 8);
            table[i * 4 + 3] = color;
            table[i * 4 + 2] = color;
            table[i * 4 + 1] = color;
            table[i * 4] = color;
        }
        switch (gLevel) {
            case LEVEL_W1_BULL_PADDOCK:
            case LEVEL_W1_TRAINING:
            case LEVEL_WMP_MAIN_WAR:
            case LEVEL_WMP_BEACH_WAR:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xDD;
                to[0] = 0;
                to[1] = 0xC7;
                to[2] = 0;
                break;
            case LEVEL_WMP_BEACH:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xB4;
                to[0] = 0xA;
                to[1] = 0x22;
                to[2] = 0xFF;
                break;
            case LEVEL_WMP_TANK:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xB7;
                to[0] = 0x21;
                to[1] = 0x24;
                to[2] = 0x31;
                break;
            default:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xC8;
                to[0] = 0;
                to[1] = 0;
                to[2] = 0;
                break;
        }
        for (i = start; i < end; i++) {
            for (k = 0; k < 3; k++) {
                cur[k] = ((to[k] - from[k]) * (i - start)) / (end - start) + from[k];
            }
            color = (cur[0] << 24) | (cur[1] << 16) | (cur[2] << 8);
            table[i * 4 + 3] = color;
            table[i * 4 + 2] = color;
            table[i * 4 + 1] = color;
            table[i * 4] = color;
        }
        for (i = end; i < 0x100; i++) {
            for (k = 0; k < 3; k++) {
                cur[k] = to[k];
            }
            color = (cur[0] << 24) | (cur[1] << 16) | (cur[2] << 8);
            table[i * 4 + 3] = color;
            table[i * 4 + 2] = color;
            table[i * 4 + 1] = color;
            table[i * 4] = color;
        }
        gSkyMatrices = (u8 *) memory_alloc((gViewLastIndex + 1) * 0x80, 1, 1, 0);
        for (i = 0; i <= gViewLastIndex; i++) {
            gSkyVertices[i][0] = (Vtx *) memory_alloc(8 * sizeof(Vtx), 1, 1, 0);
            gSkyVertices[i][1] = gSkyVertices[i][0] + 4;
            for (k = 0; k < 2; k++) {
                gSkyVertices[i][k][0].v.ob[0] = -0x6D6;
                gSkyVertices[i][k][0].v.ob[1] = 0x6D6;
                gSkyVertices[i][k][0].v.ob[2] = -1000;
                gSkyVertices[i][k][0].v.flag = 0;
                gSkyVertices[i][k][0].v.tc[0] = 0x2000;
                gSkyVertices[i][k][1].v.ob[0] = 0x6D6;
                gSkyVertices[i][k][1].v.ob[1] = 0x6D6;
                gSkyVertices[i][k][1].v.ob[2] = -1000;
                gSkyVertices[i][k][1].v.flag = 0;
                gSkyVertices[i][k][1].v.tc[0] = 0x2000;
                gSkyVertices[i][k][2].v.ob[0] = 0x6D6;
                gSkyVertices[i][k][2].v.ob[1] = -0x6D6;
                gSkyVertices[i][k][2].v.ob[2] = -1000;
                gSkyVertices[i][k][2].v.flag = 0;
                gSkyVertices[i][k][2].v.tc[0] = 0x2000;
                gSkyVertices[i][k][3].v.ob[0] = -0x6D6;
                gSkyVertices[i][k][3].v.ob[1] = -0x6D6;
                gSkyVertices[i][k][3].v.ob[2] = -1000;
                gSkyVertices[i][k][3].v.flag = 0;
                gSkyVertices[i][k][3].v.tc[0] = 0x2000;
            }
        }
    } else if (mode == 1) {
        sky_generate_points();
    }
    if (gTaskDoneBits[TASK_HARBOUR_RETURN >> 3] & (1 << (TASK_HARBOUR_RETURN & 7))) {
        gSkyUseHarbourReturnTiles = 1;
    } else {
        gSkyUseHarbourReturnTiles = 0;
    }
}

void collision_add_display_list(s8 *commands) {
    s32 i;
    s32 triangleIndex;
    s32 t;
    s32 j;
    s32 k;
    s32 count;
    s32 v;
    s8 *cmd;
    u32 addr;
    s16 *vertices[32];
    s32 op;
    s16 tri[4][3];
    s16 vertexCount;
    s16 min[3];
    s16 firstVertex;
    s16 max[3];

    if (commands == NULL) {
        return;
    }
    triangleIndex = gCollisionCount;
    for (i = 0; commands[i << 3] != -0x21; i++) {
        cmd = commands + (i << 3);
        count = 0;
        op = *cmd;
        if ((op >> 4) == 1) {
            tri[0][0] = (((u32 *)cmd)[1] >> 25) & 0x1F;
            tri[0][1] = (((u32 *)cmd)[1] >> 20) & 0x1F;
            tri[0][2] = (((u32 *)cmd)[1] >> 15) & 0x1F;
            tri[1][0] = (((u32 *)cmd)[1] >> 10) & 0x1F;
            tri[1][1] = (((u32 *)cmd)[1] >> 5) & 0x1F;
            tri[1][2] = ((u32 *)cmd)[1] & 0x1F;
            tri[2][0] = (((u32 *)cmd)[0] >> 10) & 0x1F;
            tri[2][1] = (((u32 *)cmd)[0] >> 5) & 0x1F;
            tri[2][2] = ((u32 *)cmd)[0] & 0x1F;
            tri[3][0] = (((u32 *)cmd)[0] >> 23) & 0x1F;
            tri[3][1] = (((u32 *)cmd)[0] >> 18) & 0x1F;
            tri[3][2] = ((((u32 *)cmd)[0] >> 13) & 0x1C) | ((((u32 *)cmd)[1] >> 30) & 3);
            count = 4;
        } else if (op == 6) {
            tri[0][0] = (((u32 *)cmd)[0] >> 17) & 0x1F;
            tri[0][1] = (((u32 *)cmd)[0] >> 9) & 0x1F;
            tri[0][2] = (((u32 *)cmd)[0] >> 1) & 0x1F;
            tri[1][0] = (((u32 *)cmd)[1] >> 17) & 0x1F;
            tri[1][1] = (((u32 *)cmd)[1] >> 9) & 0x1F;
            tri[1][2] = (((u32 *)cmd)[1] >> 1) & 0x1F;
            count = 2;
        } else if (op == 1) {
            addr = ((u32 *)cmd)[1];
            if ((addr >> 24) & 0xF) {
                addr = gCollisionSegmentBases[(addr >> 24) & 0xF] + addr - (gCollisionVertexSegment << 24);
            }
            vertexCount = (((s32 *)cmd)[0] >> 12) & 0xFF;
            firstVertex = (((s32 *)cmd)[0] >> 1) & 0x7F;
            firstVertex -= vertexCount;
            for (v = firstVertex; v < vertexCount; v++) {
                vertices[v] = (s16 *)addr;
                addr += 16;
            }
        } else if (op == 5) {
            for (k = 0; k < 3; k++) {
                tri[0][k] = ((u8 *)cmd)[k + 1] >> 1;
            }
            count = 1;
        }
        for (t = 0; t < count; t++) {
            if ((u32)vertices[0] > 0x100000) {
                for (j = 0; j < 3; j++) {
                    if (gCollisionUseFullBounds == 0) {
                        min[j] = max[j] = vertices[tri[t][0]][j];
                        for (k = 1; k < 3; k++) {
                            if (vertices[tri[t][k]][j] < min[j]) {
                                min[j] = vertices[tri[t][k]][j];
                            } else if (max[j] < vertices[tri[t][k]][j]) {
                                max[j] = vertices[tri[t][k]][j];
                            }
                            if (vertices[tri[t][k]][j] < min[j]) {
                                min[j] = vertices[tri[t][k]][j];
                            } else if (max[j] < vertices[tri[t][k]][j]) {
                                max[j] = vertices[tri[t][k]][j];
                            }
                        }
                    } else {
                        min[j] = -0x8000;
                        max[j] = 0x7FFF;
                    }
                }
            }
            for (j = 0; j < 3; j++) {
                gCollisionTriangles[triangleIndex][j] = vertices[tri[t][j]];
            }
            gCollisionTriangleBounds[triangleIndex][0] = min[0];
            gCollisionTriangleBounds[triangleIndex][2] = max[0];
            gCollisionTriangleBounds[triangleIndex][1] = min[2];
            gCollisionTriangleBounds[triangleIndex][3] = max[2];
            gCollisionTriangleHeights[triangleIndex][0] = min[1];
            gCollisionTriangleHeights[triangleIndex][1] = max[1];
            triangleIndex++;
        }
    }
    gCollisionCount = triangleIndex;
}
s32 memory_alloc(s32, s32, s32, s32);

void collision_alloc_triangles(void) {
    s32 allocation;
    s32 storageSize;
    s32 base;

    gCollisionTotalTriangles = 0;
    gCollisionUseFullBounds = 0;
    gCollisionLayerCounts[0] = 0;
    gCollisionLayerCountsFromOne[0] = 0;
    gCollisionLayerCount2 = 0;
    storageSize = gLevelTriangleDataSizes[gLevel];
    gCollisionLayerCount3 = 0;
    allocation = memory_alloc(storageSize, 1, 0, 0);
    gCollisionTriangleEnd = allocation;
    base = gCollisionTriangleEnd;
    gCollisionTriangleLimit = storageSize + base;
    gCollisionTriangleData = allocation;
}
void __osPiGetAccess(void);
void __osPiRelAccess(void);
s32 memory_alloc(s32, s32, s32, s32);

void collision_tree_alloc(void) {
    s32 size;
    u32 stat;
    u32 check;

    size = gLevelCollisionTreeSizes[gLevel];
    __osPiGetAccess();
    stat = *(volatile u32 *)0xA4600010;
    while (stat & 3) {
        stat = *(volatile u32 *)0xA4600010;
    }
    check = *(volatile u32 *)(((u32)osRomBase | 0xB0000D24) | 0xA0000000);
    __osPiRelAccess();
    if (check != 0x98CCE31A) {
        size *= 2;
    }
    gCollisionTreeData = memory_alloc(size, 1, 0, 0);
    gCollisionTreeEnd = (s8 *)gCollisionTreeData;
    gCollisionTreeNodeCount = 0;
    gCollisionTreeLeafCount = 0;
    gVisibilityRowIndices[0] = 0;
    gVisibilityRowIndex1 = 0;
    gVisibilityRowIndex2 = 0;
    gVisibilityRowIndex3 = 0;
}

/* End marker for actor_create_death_drips's checksum over collision_tree_alloc. */
void collision_tree_alloc_end(void) {
}

s16 *collision_tree_add_node(void) {
    s16 *temp_v0;

    gCollisionTreeEnd = (s8 *)(((s32)gCollisionTreeEnd + 3) & ~3);
    temp_v0 = (s16 *)gCollisionTreeEnd;
    gCollisionTreeNodeCount += 1;
    temp_v0[6] = 0;
    temp_v0[2] = 0;
    gCollisionTreeEnd += 0xE;
    return temp_v0;
}
void collision_tree_write_byte(u8 arg0) {
    *gCollisionTreeEnd = arg0;
    gCollisionTreeEnd += 1;
}
void collision_tree_write_short(u16 arg0) {
    s32 value;
    u16 low;

    value = arg0 & 0xFFFF;
    *gCollisionTreeEnd = value >> 8;
    low = value;
    *(gCollisionTreeEnd + 1) = low;
    gCollisionTreeEnd += 2;
}
void collision_select_layer();
void *collision_tree_split(s32, s32, s32, s32, s32, s16 *);
void collision_tree_link(void *, void *);
void memory_free(s32);

void collision_tree_build(s32 arg0, s16 *arg1, s16 *arg2) {
    s16 *sp20;
    s16 *temp_v0;
    s16 *var_a0;
    s32 var_v1;
    void *temp_v0_2;

    collision_select_layer(arg0);
    gCollisionTreeMinTriangles = 0xA;
    gCollisionTreeMinSize = 0x200;
    temp_v0 = (s16 *)memory_alloc((gCollisionTriangleCount + 1) << 1, 1, 0, 0);
    var_v1 = 0;
    temp_v0[0] = (s16)gCollisionTriangleCount;
    if (gCollisionTriangleCount > 0) {
        var_a0 = temp_v0;
        do {
            var_a0[1] = (s16)var_v1;
            var_v1 += 1;
            var_a0 += 1;
        } while (var_v1 < gCollisionTriangleCount);
    }
    sp20 = temp_v0;
    temp_v0_2 = collision_tree_split(0, 0, 0x8000, 0x8000, 0, temp_v0);
    gCollisionTrees[arg0] = temp_v0_2;
    collision_tree_link(temp_v0_2, (void *)0);
    memory_free((s32)sp20);
    if (arg1 != (s16 *)0) {
        *arg1 = (s16)gCollisionTreeNodeCount;
    }
    if (arg2 != (s16 *)0) {
        *arg2 = (s16)gCollisionTreeLeafCount;
    }
}
s16 *collision_tree_add_node(void);
void collision_tree_write_triangles(s32, s32, s32, s32, s16 *);

void collision_tree_build_single(s32 arg0) {
    s16 *sp20;
    s16 *temp_v0;
    s16 *var_a0;
    s32 var_v1;

    collision_select_layer(arg0);
    temp_v0 = collision_tree_add_node();
    gCollisionTrees[arg0] = temp_v0;
    temp_v0[0] = -0x8000;
    temp_v0[1] = 0x7FFF;
    temp_v0[2] = 0;
    ((u16 *)temp_v0)[3] = 0x8000;
    temp_v0[4] = 0;
    temp_v0[5] = 0;
    temp_v0[6] = 0;
    temp_v0 = (s16 *)memory_alloc((gCollisionTriangleCount + 1) << 1, 1, 0, 0);
    var_v1 = 0;
    temp_v0[0] = (s16)gCollisionTriangleCount;
    if (gCollisionTriangleCount > 0) {
        var_a0 = temp_v0;
        do {
            var_a0[1] = (s16)var_v1;
            var_v1 += 1;
            var_a0 += 1;
        } while (var_v1 < gCollisionTriangleCount);
    }
    sp20 = temp_v0;
    collision_tree_write_triangles(-0x8000, 0x8000, -0x8000, 0x8000, temp_v0);
    memory_free((s32)sp20);
}
s32 collision_tree_select_triangles(s32, s32, s32, s32, s32 *, s32 *, s16 *, s16 **); /* extern */

void *collision_tree_split(s32 x, s32 y, s32 w, s32 h, s32 arg4, s16 *list) {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 count;
    s32 flags;
    s32 minCount;
    s32 minSize;
    s16 *node;
    s16 *child0;
    s16 *child1;
    s16 *child2;
    s16 *child3;
    s16 *sub;

    minCount = (u16)gCollisionTreeMinTriangles;
    minSize = gCollisionTreeMinSize;
    left = x - w;
    right = x + w;
    top = y - h;
    bottom = y + h;
    if (collision_tree_select_triangles(left, right, top, bottom, &count, &flags, list, &sub) < minCount || w < minSize) {
        node = collision_tree_add_node();
        gCollisionTreeLeafCount++;
        node[0] = count;
        node[1] = flags;
        node[3] = w;
        node[4] = x;
        node[5] = y;
        node[2] = 0;
        node[6] = 0;
        collision_tree_write_triangles(left, right, top, bottom, sub);
    } else {
        node = collision_tree_add_node();
        node[0] = count;
        node[1] = flags;
        node[3] = w;
        node[4] = x;
        node[5] = y;
        node[2] = 0;
        child0 = collision_tree_split(x - (w >> 1), y - (h >> 1), (w >> 1), (h >> 1), 0, sub);
        node[6] = (u8 *)child0 - (u8 *)node;
        child1 = collision_tree_split(x - (w >> 1), y + (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child0[2] = (u8 *)child1 - (u8 *)child0;
        child2 = collision_tree_split(x + (w >> 1), y - (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child1[2] = (u8 *)child2 - (u8 *)child1;
        child3 = collision_tree_split(x + (w >> 1), y + (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child2[2] = (u8 *)child3 - (u8 *)child2;
    }
    memory_free((s32)sub);
    return node;
}

typedef struct BoxTriangleVertices {
    s32 words[9];
} BoxTriangleVertices;

s32 collision_box_rejects_triangle(BoxTriangleVertices);
void collision_set_box_size(f32, f32, f32);

void collision_tree_write_triangles(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 *arg4) {
    s32 i;
    s32 count;
    s32 index;
    s32 previous;
    s32 delta;
    s32 j;
    s16 **src;
    Vec3f tri[3];

    previous = -1;
    count = (u16)arg4[0];
    collision_set_box_size((f32)(arg1 - arg0), 32000.0f, (f32)(arg3 - arg2));
    for (i = 1; i <= count; i++) {
        index = (u16)arg4[i];
        src = gCollisionTriangles[index];
        for (j = 0; j < 3; j++) {
            if ((u32)src[j] > 0x80000000U) {
                tri[j].x = src[j][0] - (arg0 + arg1) / 2;
                tri[j].y = src[j][1];
                tri[j].z = src[j][2] - (arg2 + arg3) / 2;
            } else {
                tri[j].x = 0.0f;
                tri[j].y = 0.0f;
                tri[j].z = 0.0f;
            }
        }
        if (collision_box_rejects_triangle(*(BoxTriangleVertices *)tri) == 0) {
            delta = index - previous;
            if (previous == -1) {
                collision_tree_write_short(index | 0x8000);
            } else if (delta < 0x80) {
                collision_tree_write_byte(delta);
            } else {
                collision_tree_write_short(index | 0x8000);
            }
            previous = index;
        }
    }
    collision_tree_write_byte(0);
}

s32 collision_tree_select_triangles(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, s32 *arg5, s16 *arg6, s16 **arg7) {
    s32 i;
    s32 j;
    s32 count;
    s32 total;
    s32 index;
    s16 *output;
    s32 lowMask;
    s32 highMask;
    s32 initialized;
    s32 bound;
    // RULE-EXCEPTION: frame, the reference frame is 0xC8 and keeps one named home the code never
    // touches; without this local the frame is 0xC0 (201). An unused local here also scores 0.
    s32 rejected;
    s16 **src;
    Vec3f tri[3];

    lowMask = (1 << (gViewLastIndex + 1)) - 1;
    highMask = -(1 << (gViewLastIndex + 1));
    collision_set_box_size((f32)(arg1 - arg0), 32000.0f, (f32)(arg3 - arg2));
    count = 0;
    total = (u16)arg6[0] + 1;
    output = (s16 *)memory_alloc(total * 2, 1, 0, 0);
    *arg7 = output;
    *arg4 = 0;
    *arg5 = 0;
    initialized = 0;
    for (i = 1; i < total; i++) {
        index = (u16)arg6[i];
        src = gCollisionTriangles[index];
        for (j = 0; j < 3; j++) {
            if ((u32)src[j] > 0x80000000U) {
                tri[j].x = src[j][0] - ((arg0 + arg1) >> 1);
                tri[j].y = src[j][1];
                tri[j].z = src[j][2] - ((arg2 + arg3) >> 1);
            } else {
                tri[j].x = 0.0f;
                tri[j].y = 0.0f;
                tri[j].z = 0.0f;
            }
        }
        rejected = collision_box_rejects_triangle(*(BoxTriangleVertices *)tri);
        if (rejected == 0) {
            count++;
            output[count] = index;
            if (initialized) {
                // RULE-EXCEPTION: reuse, bound holds the minimum and then the maximum; two separate
                // locals in place of bound and rejected score 70 (0x15002478 `sll $v1,$s6,2` takes
                // $v0 and the minimum moves to $a0).
                bound = (gCollisionTriangleHeights[index][0] - lowMask) & highMask;
                if (bound < *arg4) {
                    *arg4 = bound;
                }
                bound = ((gCollisionTriangleHeights[index][1] + lowMask) & highMask) + lowMask;
                if (*arg5 < bound) {
                    *arg5 = bound;
                }
            } else {
                initialized = 1;
                *arg4 = (gCollisionTriangleHeights[index][0] - lowMask) & highMask;
                *arg5 = ((gCollisionTriangleHeights[index][1] + lowMask) & highMask) + lowMask;
            }
        }
    }
    output[0] = count;
    return count;
}
typedef struct Game2DF70Node {
    u8 unk_00[4];
    s16 next;               // bytes to the next one, 0 for the last
    u8 unk_06[6];
    s16 child;              // bytes to the first below this one, 0 for none
} Game2DF70Node;

void collision_tree_link(void *arg0, void *arg1) {
    s32 child;
    u8 *temp_s0;
    u8 *var_s1;

loop_1:
    if (arg0 != 0) {
        if (((Game2DF70Node *)arg0)->next == 0) {
            child = arg1 != 0 ? (u8 *)arg1 - (u8 *)arg0 : 0;
            ((Game2DF70Node *)arg0)->next = child;
        }
        child = ((Game2DF70Node *)arg0)->child;
        if (child != 0) {
            var_s1 = (u8 *)arg0 + child;
            if (((Game2DF70Node *)var_s1)->next != 0) {
                do {
                    temp_s0 = var_s1;
                    temp_s0 += ((Game2DF70Node *)var_s1)->next;
                    collision_tree_link(var_s1, temp_s0);
                    var_s1 = temp_s0;
                } while (((Game2DF70Node *)temp_s0)->next != 0);
            }
            arg0 = var_s1;
            goto loop_1;
        }
    }
}
s32 asset_load(u32 *, s32, ...);
void visibility_index_rows(s16, s32, s32, s32);

void visibility_load_level(void) {
    s32 nodeCount;
    s32 rowCount;
    s32 stream;
    s32 codebook;

    rowCount = (s32)gVisibilityRowCount;
    nodeCount = gVisibilityNodeCount;
    gVisibilityRowBytes = (s16)((((nodeCount + 7) / 8) + 0xF) & 0xFFF0);
    stream = asset_load(0, 2, 5, gLevel * 2);
    codebook = asset_load(0, 2, 5, (gLevel * 2) + 1);
    if (stream == 0) {
        gVisibilityStream = 0;
        return;
    }
    visibility_index_rows(gVisibilityRowBytes, rowCount, stream, codebook);
    memory_free(codebook);
}

void collision_layer_begin(s32 layer) {
    gCollisionCount = 0;
    collision_select_layer(layer);
}
void collision_layer_end(s32 layer) {
    gCollisionLayerCounts[layer] = gCollisionCount;
    gCollisionTriangleCount = gCollisionCount;
    gCollisionTotalTriangles += gCollisionCount;
}
void collision_count_display_list(s32 commands) {
    gCollisionCount += display_list_count_triangles(commands);
}

void collision_layer_alloc(void) {
    gCollisionTriangleEnd = (gCollisionTriangleEnd + 3) & ~3;
    gCollisionLayerTriangles[gCollisionLayer] = (s16 *(*)[3])gCollisionTriangleEnd;
    gCollisionTriangleEnd += gCollisionCount * 12;
    gCollisionLayerBounds[gCollisionLayer] = gCollisionTriangleEnd;
    gCollisionTriangleEnd += gCollisionCount * 8;
    gCollisionLayerHeights[gCollisionLayer] = gCollisionTriangleEnd;
    gCollisionTriangleEnd += gCollisionCount * 4;
    collision_select_layer(gCollisionLayer);
    gCollisionCount = 0;
}
s32 display_list_count_triangles(Gfx *commands) {
    s32 commandIndex;
    s32 triangleCount;
    s32 i;

    if (commands == 0) {
        return 0;
    }

    commandIndex = 0;
    triangleCount = 0;
    for (i = *(s8 *)commands; i != -0x21; i = *(s8 *)&commands[commandIndex]) {
        if ((i >> 4) == 1) {
            triangleCount += 4;
        } else if (i == 6) {
            triangleCount += 2;
        } else if (i == 5) {
            triangleCount += 1;
        }
        commandIndex += 1;
    }
    return triangleCount;
}

s32 collision_get_max_triangles(void) {
    s32 value;
    s32 maximum;
    s32 i;

    maximum = gCollisionLayerCounts[0];
    i = 0;
    do {
        value = gCollisionLayerCountsFromOne[i];
        if (maximum < value) {
            maximum = value;
        }
        i++;
    } while ((void *)&gVisibilityRowBytes != (void *)&gCollisionLayerCountsFromOne[i]);
    return maximum;
}

s32 model_build_vertex_batches(s32 model) {
    s32 j;
    s32 k;
    s32 listCount;
    s32 m;
    s32 i;
    s32 opcode;
    ConkerGfx *cmd;
    s32 count;
    s32 batchCount;
    s32 triangleCount;
    s32 addr;
    u32 offset;
    ConkerGfx *list;
    Vtx *base;
    s32 vertexOffsets[32];
    u32 matrix;

    matrix = 0;
    if (gModelVertexBatches[model] != 0) {
        return 0;
    }
    listCount = 1;
    count = 0;
    for (i = 0; i < listCount; i++) {
        cmd = (ConkerGfx *)gModelDisplayLists[model][i];
        for (j = 0; *(s8 *)&cmd[j] != -0x21; j++) {
            if (*(s8 *)&cmd[j] == 1) {
                count++;
            }
        }
    }
    gModelVertexBatches[model] = (ModelVertexBatch *) memory_alloc(count * sizeof(ModelVertexBatch), 1, 0, 2);
    if (gModelVertexBatches[model] == 0) {
        return 1;
    }
    gModelTriangleOffsets[model] = (s32 (*)[3]) memory_alloc(gModelTriangleCounts[model] * sizeof(s32 [3]), 1, 0, 2);
    if (gModelTriangleOffsets[model] == 0) {
        memory_free((s32) gModelVertexBatches[model]);
        gModelVertexBatches[model] = 0;
        return 1;
    }
    batchCount = 0;
    triangleCount = 0;
    base = gModelVertices[model];
    for (i = 0; i < listCount; i++) {
        list = (ConkerGfx *)gModelDisplayLists[model][i];
        for (j = 0; *(s8 *)&list[j] != -0x21; j++) {
            cmd = &list[j];
            opcode = *(u8 *)cmd;
            if (opcode == 1) {
                s32 start;

                count = (cmd->w0 >> 12) & 0xFF;
                addr = cmd->w1 & 0xFFFFFF;
                start = (cmd->w0 >> 1) & 0x7F;
                start -= count;
                addr -= 0x38;
                offset = (u32) ((cmd->w1 - 0x38) & 0xFFFFFF) >> 4;
                for (k = 0; k < count; k++) {
                    vertexOffsets[k + start] = addr + (k << 4);
                }
                if (batchCount != 0 &&
                    base + offset == gModelVertexBatches[model][batchCount - 1].vertices + gModelVertexBatches[model][batchCount - 1].count &&
                    matrix == gModelVertexBatches[model][batchCount - 1].matrix) {
                    gModelVertexBatches[model][batchCount - 1].count += count;
                } else {
                    gModelVertexBatches[model][batchCount].vertices = base + offset;
                    gModelVertexBatches[model][batchCount].matrix = matrix;
                    gModelVertexBatches[model][batchCount].count = count;
                    batchCount++;
                }
            } else if (opcode == 0xDA) {
                matrix = cmd->w1 & 0xFFFFFFU;
                matrix >>= 6;
            } else if (opcode == 5) {
                for (k = 0; k < 3; k++) {
                    addr = ((u8 *)cmd)[k + 1];
                    gModelTriangleOffsets[model][triangleCount][k] = vertexOffsets[addr >> 1];
                }
                triangleCount++;
            } else if (opcode == 6) {
                for (m = 0; m < 8; m += 4) {
                    for (k = 0; k < 3; k++) {
                        addr = ((u8 *)cmd)[m + k + 1];
                        gModelTriangleOffsets[model][triangleCount][k] = vertexOffsets[addr >> 1];
                    }
                    triangleCount++;
                }
            } else if ((opcode >> 4) == 1) {
                s32 q;
                s32 idx[3];

                for (q = 0; q < 4; q++) {
                    if (q == 0) {
                        idx[0] = (cmd->w1 >> 25) & 0x1F;
                        idx[1] = (cmd->w1 >> 20) & 0x1F;
                        idx[2] = (cmd->w1 >> 15) & 0x1F;
                    } else if (q == 1) {
                        idx[0] = (cmd->w1 >> 10) & 0x1F;
                        idx[1] = (cmd->w1 >> 5) & 0x1F;
                        idx[2] = cmd->w1 & 0x1F;
                    } else if (q == 2) {
                        idx[0] = (cmd->w0 >> 10) & 0x1F;
                        idx[1] = (cmd->w0 >> 5) & 0x1F;
                        idx[2] = cmd->w0 & 0x1F;
                    } else {
                        idx[0] = (cmd->w0 >> 23) & 0x1F;
                        idx[1] = (cmd->w0 >> 18) & 0x1F;
                        idx[2] = ((cmd->w1 >> 30) & 3) | ((cmd->w0 >> 13) & 0x1C);
                    }
                    for (k = 0; k < 3; k++) {
                        gModelTriangleOffsets[model][triangleCount][k] = vertexOffsets[idx[k]];
                    }
                    triangleCount++;
                }
            }
        }
    }
    gModelVertexBatchCounts[model] = batchCount;
    for (j = 1;;) {
        if (j >= gModelVertexBatchCounts[model]) {
            break;
        }
        if (gModelVertexBatches[model][j].vertices < gModelVertexBatches[model][j - 1].vertices) {
            ModelVertexBatch tmp;

            tmp = gModelVertexBatches[model][j];
            gModelVertexBatches[model][j] = gModelVertexBatches[model][j - 1];
            gModelVertexBatches[model][j - 1] = tmp;
            if (j >= 2) {
                j--;
            }
        } else {
            j++;
        }
    }
    return 0;
}

void collision_set_actor_floor_margin(s32 level) {
    if ((level == LEVEL_W1_VOLCANO_RACE) || (level == LEVEL_WMP_VOLCANO_RACE)) {
        gCollisionActorFloorMargin = 150.0f;
        return;
    }
    if (gMultiplayer != 0) {
        gCollisionActorFloorMargin = 85.0f;
        return;
    }
    gCollisionActorFloorMargin = 50.0f;
}

s32 level_xor_pi_word(s32 word) {
    return word ^ 0xF0F0F0F0;
}

s32 asset_load_relocated(u32 *, s32, s32 *, s32, ...);
void game_raise_syscall(void);
s32 osPiReadIo(u32, u32 *);

void level_load_header(s32 level) {
    Game2DF70SceneRecord *sp3C;
    s32 sp38;
    u32 sp34;
    struct {
        u32 value;
        s32 pad;
    } sp2CState;
    u8 lookupCount;

    sp3C = (Game2DF70SceneRecord *)asset_load_relocated(&sp34, 0, &sp38, 2, 0x15, level);
    if ((sp38 != 0) && ((sp3C->headerSize << 8) != 0)) {
        gSceneHeader = sp3C->header;
        if (sp34 == 0) {
            gLastActivity = ACTIVITY_MAIN_CODE_LOCKUP | LOCKUP_EMPTY_LEVEL_INFO;
            game_raise_syscall();
        }
        if (gSceneHeader == 0) {
            gLastActivity = ACTIVITY_MAIN_CODE_LOCKUP | LOCKUP_EMPTY_LEVEL_INFO;
            game_raise_syscall();
        }
    }
    osPiReadIo(level_xor_pi_word(0x40F0FAAC), &sp2CState.value);
    sp2CState.value = level_xor_pi_word(sp2CState.value);
    if (sp2CState.value != -0x184FF0F7) {
        gSceneHeader->lookupCount = (u8)((u32)gSceneHeader->lookupCount >> 1);
    }
    lookupCount = gSceneHeader->lookupCount;
    if (lookupCount != 0) {
        gLevelTaskCount = lookupCount;
        gLevelTasks = sp3C->lookupIds;
    } else {
        gLevelTaskCount = 0;
        gLevelTasks = 0;
    }
    if ((gPlayerCount >= 2) && (gSceneHeader->mode == 4)) {
        gSceneHeader->mode = 2;
    }
}

void level_load_header_end(void) {
}
