#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_13BB20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 *
 */

void vector_cross(f32 *, f32 *, f32 *);

s32 func_1510E670(s32 arg0) {
    s16 *(*tri)[3];
    u8 *base;
    s16 *v0;
    s16 *v1;
    s16 *v2;
    f32 edge1[3];
    f32 edge2[3];
    f32 normal[3];
    f32 normal_y;

    tri = gSurfaceCandidates[arg0].tri;
    base = gSurfaceCandidates[arg0].base;
    if (tri != NULL) {
        v0 = (s16 *)((s32)(*tri)[0] + base);
        v1 = (s16 *)((s32)(*tri)[1] + base);
        v2 = (s16 *)((s32)(*tri)[2] + base);
        edge1[0] = v1[0] - v0[0];
        edge1[1] = v1[1] - v0[1];
        edge1[2] = v1[2] - v0[2];
        edge2[0] = v2[0] - v0[0];
        edge2[1] = v2[1] - v0[1];
        edge2[2] = v2[2] - v0[2];
        vector_cross(edge1, edge2, normal);
        normal_y = normal[1];
        if (normal_y < 0.0f) {
            return 0;
        }
        return 1;
    }
    return 0;
}
void func_1510E950(s16 *(**)[3], s16 (*)[3], s16 (*)[3], f32 *, f32 *, s32 *, s16 *, f32, f32, f32, f32, s32,
                   Actor *, f32, f32, s32);

void func_1510E7A4(
    s32 arg0,
    s32 arg1,
    f32 *arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 arg6,
    f32 arg7,
    f32 arg8,
    f32 arg9,
    u16 arg10,
    s32 arg11,
    f32 arg12,
    f32 arg13
) {
    func_1510E950((s16 *(**)[3])arg0, (s16 (*)[3])arg1, NULL, arg2, (f32 *)arg3, (s32 *)arg4, (s16 *)arg5, arg6, arg7,
                  arg8, arg9, (s32)arg10, (Actor *)arg11, arg12, arg13, 0);
}
void func_1510E82C(
    s32 arg0,
    s32 arg1,
    s32 arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 arg6,
    f32 arg7,
    f32 arg8,
    f32 arg9,
    u16 arg10,
    s32 arg11
) {
    func_1510E950((s16 *(**)[3])arg0, (s16 (*)[3])arg1, NULL, (f32 *)arg2, (f32 *)arg3, (s32 *)arg4, (s16 *)arg5, arg6, arg7,
                  arg8, arg9, (s32)arg10, (Actor *)arg11, -10000.0f, 20000.0f, 0);
}
void func_1510E8BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u16 arg10, s32 arg11, f32 arg12, f32 arg13, s32 arg14) {
    func_1510E950((s16 *(**)[3])arg0, (s16 (*)[3])arg1, NULL, (f32 *)arg2, (f32 *)arg3, (s32 *)arg4, (s16 *)arg5, arg6, arg7, arg8, arg9,
                  (s32)arg10, (Actor *)arg11, -10000.0f, 20000.0f, arg14);
}
s32 func_150A6568(s16, s16, s32 *, u16, s32, s32, s32, s32);
s32 collision_find_level_surfaces(s32, s32);
s32 collision_find_placed_object_surfaces(s32, s32, s32, void *);
void placed_object_build_vertices(s32, void *, s32);
s32 collision_find_actor_surfaces(s32, s32);
void collision_select_layer(s32);

void func_1510E950(s16 *(**arg0)[3], s16 (*arg1)[3], s16 (*arg2)[3], f32 *arg3, f32 *arg4, s32 *arg5, s16 *arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, s32 arg11, Actor *arg12, f32 arg13, f32 arg14, s32 arg15) {
    s32 j;
    s32 bestIndex;
    s32 layer;
    s32 first;
    s32 x;
    s32 z;
    s32 bestLayer;
    s32 count;
    s32 total;
    s32 found;
    f32 best;
    f32 height;
    s16 *(*surface)[3];
    s32 pending;
    u8 *base;
    s32 numLayers;
    s32 flags;
    f32 ceiling;
    f32 low;
    f32 top;
    s32 platform;
    s32 defaultFlags;
    SurfaceCandidate *hit;
    s32 index;
    s16 *(*tri)[3];
    f32 gap;
    SurfaceCandidate *floorHit;
    s32 actorIndex;
    s32 fallbackIndex;
    s32 fallbackLayer;
    s32 fallback;
    s32 searchFallback;
    f32 fallbackHeight;
    f32 margin;

    total = 0;
    surface = NULL;
    flags = 0;
    pending = 0;
    if (arg0 != NULL) {
        *arg0 = NULL;
    }
    if (arg12 != NULL) {
        margin = D_800DBE64;
    } else {
        margin = 50.0f;
    }
    D_800DBE68 = arg7;
    D_800DBE6C = arg8;
    fallback = 0;
    fallbackHeight = -10000.0f; // RULE-EXCEPTION: constant local, the ROM compares it with itself (c.eq.s $fa0,$fa0 at 0x1510EE90)
    D_800DBE70 = arg9;
    *arg3 = -10000.0f;
    if (arg5 == NULL) {
        defaultFlags = 0;
        arg5 = &defaultFlags;
    }
    ceiling = 20000.0f;
    D_800DBE54 = -10000.0f;
    platform = 0;
    D_800DBE60 = 0;
    if (arg12 != NULL) {
        arg12->groundTriangleIndex = 0;
    }
    numLayers = 4; // RULE-EXCEPTION: constant local, the ROM homes the bound (sw $t1,0x108($sp) at 0x1510EA70) and reloads it for the loop test
    first = 1;
    searchFallback = 1;
    if (arg4 != NULL) {
        *arg4 = -10000.0f;
    }
    for (layer = 0; layer < numLayers; layer++) {
        if (D_80089120[layer] == 1) {
            if (layer == 3 && arg12 != NULL && (arg12->noShoveFlags & 0x200)) {
                continue;
            }
            x = arg7;
            z = arg9;
            collision_select_layer(layer);
            if (layer == 2) {
                s32 list;
                s32 floorList;
                s32 floorIndex;

                list = func_150A6568(x, z, &floorList, arg11, x, z, arg13, arg14);
                placed_object_build_vertices(list, D_800D37E0, 0);
                if (arg4 != NULL) {
                    placed_object_build_vertices(floorList, &D_800D3830, 0);
                    floorIndex = 0;
                    count = collision_find_placed_object_surfaces(x, z, floorList, &D_800D3830);
                    if (count != 0) {
                        top = -10000.0f;
                        for (j = 0; j < count; j++) {
                            height = gSurfaceCandidates[j].height * 0.00390625f;
                            if (top < height && height < ceiling) {
                                floorIndex = j;
                                top = height;
                            }
                        }
                        *arg4 = top;
                    }
                    if (*arg4 != -10000.0f && arg2 != NULL) {
                        s16 *(*floorTri)[3];
                        u8 *floorBase;
                        s16 *vertex;

                        floorHit = &gSurfaceCandidates[floorIndex];
                        floorTri = floorHit->tri;
                        floorBase = floorHit->base;
                        for (j = 0; j < 3; j++) {
                            vertex = (s16 *)((s32)(*floorTri)[j] + floorBase);
                            arg2[j][0] = vertex[0];
                            arg2[j][1] = vertex[1];
                            arg2[j][2] = vertex[2];
                        }
                    }
                }
                count = collision_find_placed_object_surfaces(x, z, list, D_800D37E0);
            } else if (layer == 3) {
                count = collision_find_actor_surfaces(x, z);
            } else {
                count = collision_find_level_surfaces(x, z);
            }
            total += count;
            if (first) {
                best = -10000.0f;
                bestIndex = -1;
                bestLayer = layer;
                first = 0;
            }
            found = 0;
            for (j = 0; j < count; j++) {
                height = gSurfaceCandidates[j].height / 256.0f;
                if (arg15 == 0 && searchFallback && *arg3 == -10000.0f && (fallbackHeight == -10000.0f || height < fallbackHeight)) {
                    if (func_1510E670(j)) {
                        fallback = 1;
                        fallbackIndex = j;
                        fallbackLayer = layer;
                    }
                }
                if (D_800DBE54 < height) {
                    D_800DBE54 = height;
                }
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
                // so its wording and position are a guess; a deleted store guarded by the same test, or the test placed after the
                // arg8 < arg10 block below, gives the same bytes. Without it 0x1510EA8C mtc1 $at,$f30 writes $f28 instead, and
                // arg10 and the 1/256 constant swap $f28 and $f30 throughout (score 1603).
                gap = height - arg10;
                if (gap < margin) {
                }
                if (arg8 < arg10) {
                    if (height < arg10 + margin && best < height) {
                        pending = 1;
                    }
                } else if (height < arg8 + margin) {
                    if (height < arg10) {
                        if (best < height) {
                            pending = 1;
                        }
                    } else if (best < arg10) {
                        pending = 1;
                    } else if (height < best) {
                        pending = 1;
                    }
                }
                if (pending) {
                    pending = 0;
                    if (func_1510E670(j)) {
                        bestLayer = layer;
                        found = 1;
                        best = height;
                        bestIndex = j;
                    }
                }
            }
            if (found || fallback) {
                if (!found && fallback) {
                    bestIndex = fallbackIndex;
                    bestLayer = fallbackLayer;
                }
                fallback = 0;
                if (arg6 != NULL) {
                    *arg6 = bestLayer;
                }
                if (bestIndex != -1) {
                    hit = &gSurfaceCandidates[bestIndex];
                    searchFallback = 0;
                    *arg3 = hit->height / 256.0f;
                    if (*arg3 < -10000.0f) {
                        *arg3 = -10000.0f;
                    }
                    surface = hit->tri;
                    base = hit->base;
                    if (layer != 3) {
                        if (arg12 != NULL && base == NULL) {
                            arg12->groundTriangleIndex = hit->tri - gCollisionTriangles;
                        }
                    } else if (arg12 != NULL) {
                        arg12->groundTriangleIndex = (s32 (*)[3])hit->tri - D_800C6070[gActors[hit->id].id];
                    }
                    if (base == NULL && arg0 != NULL) {
                        *arg0 = hit->tri;
                    }
                } else {
                    *arg3 = -10000.0f;
                    base = NULL;
                    if (arg0 != NULL) {
                        *arg0 = gCollisionTriangles;
                    }
                    surface = gCollisionTriangles;
                }
                index = surface - gCollisionTriangles;
                if (layer == 0 && arg5 != NULL) {
                    if (gCollisionSurfaceFlags != NULL) {
                        *arg5 = gCollisionSurfaceFlags[index];
                    } else {
                        *arg5 = 0;
                    }
                } else if (layer == 2 && arg5 != NULL) {
                    D_800DBE60 = gSurfaceCandidates[bestIndex].id + 1;
                    if (gPlacedObjects[D_800DBE60 - 1].materials != NULL) {
                        *arg5 = gPlacedObjects[D_800DBE60 - 1].materials[index - gPlacedObjects[D_800DBE60 - 1].firstTriangle];
                    } else {
                        *arg5 = gPlacedObjects[D_800DBE60 - 1].material;
                    }
                } else if (arg5 != NULL) {
                    *arg5 = 0;
                }
                if (layer == 3) {
                    platform = gSurfaceCandidates[bestIndex].id + 1;
                }
            }
            if (count >= 2) {
                f32 floorHeight; // RULE-EXCEPTION: frame, the reference reserves one more word above the spill at 0x90($sp); score 50 without it

                floorHeight = *arg3;
                if (floorHeight < arg8) {
                    low = arg8;
                } else {
                    low = floorHeight;
                }
                for (j = 0; j < count; j++) {
                    height = gSurfaceCandidates[j].height / 256.0f;
                    if (low < height && height < ceiling) {
                        if (func_1510E670(j)) {
                            continue;
                        }
                        ceiling = height;
                        tri = gSurfaceCandidates[j].tri;
                        index = tri - gCollisionTriangles;
                        if (layer == 0) {
                            if (gCollisionSurfaceFlags != NULL) {
                                flags = gCollisionSurfaceFlags[index];
                            } else {
                                flags = 0;
                            }
                        } else if (layer == 2) {
                            s32 group;

                            group = gSurfaceCandidates[j].id + 1;
                            if (gPlacedObjects[group - 1].materials != NULL) {
                                flags = gPlacedObjects[group - 1].materials[index - gPlacedObjects[group - 1].firstTriangle];
                            } else {
                                flags = gPlacedObjects[group - 1].material;
                            }
                        } else {
                            flags = 0;
                        }
                    }
                }
            }
        }
    }
    if (arg4 != NULL) {
        if (ceiling != 10000.0f && (flags & 0x1F) == 8) {
            *arg4 = 10000.0f;
        }
        if (*arg4 == -10000.0f && (*arg5 & 0x1F) == 8) {
            *arg4 = *arg3;
        }
    }
    if (surface != NULL && arg1 != NULL) {
        s16 *vertex;

        for (j = 0; j < 3; j++) {
            vertex = (s16 *)((s32)(*surface)[j] + base);
            arg1[j][0] = vertex[0];
            arg1[j][1] = vertex[1];
            arg1[j][2] = vertex[2];
        }
        if (arg0 != NULL) {
            *arg0 = NULL;
        }
    }
    if (arg12 != NULL) {
        arg12->unk_1A0 = D_800DBE60;
        if (D_800DBE60 != 0 && arg8 - *arg3 < 10.0f) {
            s32 mask;

            gPlacedObjects[D_800DBE60 - 1].flags |= 0x84;
            actorIndex = arg12 - gActors;
            mask = 1 << actorIndex;
            gPlacedObjectContactMasks[D_800DBE60 - 1] |= mask;
        }
        if (platform != 0 && arg8 - *arg3 < 10.0f) {
            arg12->platformIndexPlusOne = platform;
        } else {
            arg12->platformIndexPlusOne = 0;
        }
    }
    if (total == 0) {
        *arg3 = -10000.0f;
        if (arg5 != NULL) {
            *arg5 = 0;
        }
    }
    if (arg12 != NULL) {
        arg12->ceilingY = ceiling;
    }
    D_800DBE58 = ceiling;
}
s32 collision_find_placed_object_surfaces(s32, s32, s32, void *);
void placed_object_build_vertices(s32, void *, s32);
void placed_object_list_at_point(s16, s16, void *, s32);
void collision_select_layer(s32);

f32 func_1510F648(f32 arg0, f32 arg1, f32 arg2) {
    f32 result;
    s32 output;
    s32 found;

    collision_select_layer(2);
    placed_object_list_at_point((s32)arg0, (s32)arg2, &output, (s32)arg1);
    placed_object_build_vertices(output, &D_800D3830, 0);
    found = collision_find_placed_object_surfaces((s32)arg0, (s32)arg2, output, &D_800D3830);
    if (found != 0) {
        result = gSurfaceCandidates[0].height * 0.00390625f;
    } else {
        result = -10000.0f;
    }
    return result;
}

#define GAME13BB20_ABS(x) ((x) < 0 ? -(x) : (x))
s32 func_1510F720(s32 arg0, s32 arg1, s32 arg2, void **arg3) {
    s32 d;
    s32 r;
    s32 next;
    s32 count;
    SpatialNode *node;

    node = gSpatialTree;
    count = 0;
    while (node != NULL) {
        d = GAME13BB20_ABS(node->x - arg0);
        r = arg2;
        r += node->size;
        if (d < r && GAME13BB20_ABS(node->z - arg1) < r) {
            if (node->childOffset != 0) {
                next = node->childOffset;
            } else {
                *arg3++ = node;
                count++;
                next = node->siblingOffset;
            }
        } else {
            next = node->siblingOffset;
        }
        if (next != 0) {
            node = (SpatialNode *)((u8 *)node + next);
        } else {
            node = NULL;
        }
    }
    return count;
}
void func_150A49F4(s32);

void collision_select_layer(s32 arg0) {
    func_150A49F4(arg0);
}
s32 func_1510E388(s16 **, s16 (*arg1)[3], f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1510F820(void *arg0, void *arg1, f32 *arg2, f32 *arg3, s32 arg4,
                   f32 *arg5, f32 *arg6) {
    f32 sp24;
    f32 sp20;
    f32 length;

    func_1510E388(arg0, arg1, &sp24, &sp20);
    length = sqrtf((sp24 * sp24) + (sp20 * sp20));
    *arg5 = sp24;
    *arg6 = sp20;
    length *= 0.02f;
    if (length == 0.0f) {
        *arg2 = 1.0f;
        *arg3 = 0.0f;
        return;
    }
    *arg2 = sp24 / length;
    *arg3 = sp20 / length;
}
s32 func_1510F8CC(s32 arg0) {
    return arg0 & 0x1F;
}
s32 collision_find_level_surfaces(s32, s32);                        /* extern */

s32 collision_get_level_height(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 count;
    s32 best;
    s32 i;
    f32 target;
    f32 bestDiff;
    f32 diff;

    collision_select_layer(0);
    count = collision_find_level_surfaces(arg0, arg2);
    if (count == 0) {
        return -10000;
    }
    best = 0;
    target = arg1;
    bestDiff = target - gSurfaceCandidates[0].height * 0.00390625f;
    for (i = 1; i < count; i++) {
        diff = target - gSurfaceCandidates[i].height * 0.00390625f;
        if ((bestDiff >= 0.0f && diff < bestDiff && diff >= 0.0f) || (bestDiff < 0.0f && bestDiff < diff)) {
            bestDiff = diff;
            best = i;
        }
    }
    if (arg3 != NULL) {
        *arg3 = (s32)gSurfaceCandidates[best].tri;
    }
    return gSurfaceCandidates[best].height * 0.00390625f;
}

SpatialNode *spatial_tree_find_leaf(s32, s32);
s32 spatial_tree_leaf_index(SpatialNode *);
void visibility_decode_row(s32);
void func_150F33F8(s32);

void func_1510FC34(s32 arg0) {
    SpatialNode *node;
    s32 x;
    s32 z;
    s32 index;

    D_800DBDC0 = arg0;
    x = (s32)gCameras[arg0].position.x;
    z = (s32)gCameras[arg0].position.z;
    D_800DBDCC = (f32)x;
    D_800DBDD0 = (f32)z;
    node = spatial_tree_find_leaf(x, z);
    D_800DBDC8 = node;
    index = spatial_tree_leaf_index(node);
    D_800DBDC4 = index;
    if (index != D_800DBE30[arg0]) {
        D_800DBE30[arg0] = index;
        visibility_decode_row(arg0);
    }
    if (gLevel == LEVEL_W3_HAUNTED_HOUSE) {
        func_150F33F8(arg0);
    }
}
SpatialNode *spatial_tree_find_leaf(s32 arg0, s32 arg1) {
    SpatialNode *node;
    s32 off;

    node = gSpatialTree;
    while (node != NULL) {
        off = node->childOffset;
        if (off != 0) {
            if (GAME13BB20_ABS(arg0 - node->x) <= node->size &&
                GAME13BB20_ABS(arg1 - node->z) <= node->size) {
                node = (SpatialNode *)((u8 *)node + off);
                continue;
            }
            off = node->siblingOffset;
            if (off != 0) {
                node = (SpatialNode *)((u8 *)node + off);
            } else {
                node = NULL;
            }
        } else {
            if (GAME13BB20_ABS(arg0 - node->x) <= node->size &&
                GAME13BB20_ABS(arg1 - node->z) <= node->size) {
                return node;
            }
            off = node->siblingOffset;
            if (off != 0) {
                node = (SpatialNode *)((u8 *)node + off);
            } else {
                node = NULL;
            }
        }
    }
    return NULL;
}
s32 spatial_tree_leaf_index(SpatialNode *arg0) {
    s16 offset;
    s32 index;
    SpatialNode *node;

    node = gSpatialTree;
    index = 0;
    while (node != 0) {
        if (node == arg0) {
            return index;
        }
        offset = node->childOffset;
        if (offset != 0) {
            node = (SpatialNode *)((u8 *)node + offset);
        } else {
            offset = node->siblingOffset;
            node = (SpatialNode *)((u8 *)node + offset);
            if (offset != 0) {
                index++;
            } else {
                node = 0;
            }
        }
    }
    return 0;
}

/*
 * This unit's complete .data section, four flag bytes at 0x80089120 plus
 * alignment to 0x80089130. game_71820 and game_157840 also use them.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80089120[4] = { 1, 1, 1, 1 };
