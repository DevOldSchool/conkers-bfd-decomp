#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/collision/ground_queries_and_spatial_tree.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 *
 */

void vector_cross(f32 *, f32 *, f32 *);

s32 collision_candidate_has_nonnegative_normal_y(s32 candidateIndex) {
    s16 *(*tri)[3];
    u8 *base;
    s16 *v0;
    s16 *v1;
    s16 *v2;
    f32 edge1[3];
    f32 edge2[3];
    f32 normal[3];
    f32 normalY;

    tri = gSurfaceCandidates[candidateIndex].tri;
    base = gSurfaceCandidates[candidateIndex].base;
    if (tri != NULL) {
        v0 = (s16 *)((u32)(*tri)[0] + (u32)base);
        v1 = (s16 *)((u32)(*tri)[1] + (u32)base);
        v2 = (s16 *)((u32)(*tri)[2] + (u32)base);
        edge1[0] = v1[0] - v0[0];
        edge1[1] = v1[1] - v0[1];
        edge1[2] = v1[2] - v0[2];
        edge2[0] = v2[0] - v0[0];
        edge2[1] = v2[1] - v0[1];
        edge2[2] = v2[2] - v0[2];
        vector_cross(edge1, edge2, normal);
        normalY = normal[1];
        if (normalY < 0.0f) {
            return 0;
        }
        return 1;
    }
    return 0;
}
void collision_query_surfaces(s16 *(**)[3], s16 (*)[3], s16 (*)[3], f32 *, f32 *, s32 *, s16 *, f32, f32, f32, f32, s32,
                   Actor *, f32, f32, s32);

void collision_query_ground_in_range(
    s32 outTriangle,
    s32 groundVertices,
    f32 *groundY,
    s32 waterY,
    s32 material,
    s32 outLayer,
    f32 queryX,
    f32 queryY,
    f32 queryZ,
    f32 referenceY,
    u16 skipObjectPlusOne,
    s32 actor,
    f32 minY,
    f32 maxY
) {
    collision_query_surfaces((s16 *(**)[3])outTriangle, (s16 (*)[3])groundVertices, NULL, groundY, (f32 *)waterY,
                             (s32 *)material, (s16 *)outLayer, queryX, queryY,
                  queryZ, referenceY, (s32)skipObjectPlusOne, (Actor *)actor, minY, maxY, 0);
}
void collision_query_ground_default(
    s32 outTriangle,
    s32 groundVertices,
    s32 groundY,
    s32 waterY,
    s32 material,
    s32 outLayer,
    f32 queryX,
    f32 queryY,
    f32 queryZ,
    f32 referenceY,
    u16 skipObjectPlusOne,
    s32 actor
) {
    collision_query_surfaces((s16 *(**)[3])outTriangle, (s16 (*)[3])groundVertices, NULL, (f32 *)groundY,
                             (f32 *)waterY, (s32 *)material, (s16 *)outLayer, queryX, queryY,
                  queryZ, referenceY, (s32)skipObjectPlusOne, (Actor *)actor, -10000.0f, 20000.0f, 0);
}
void collision_query_ground_with_fallback_mode(void *outTriangle, s16 (*groundVertices)[3], f32 *groundY,
                                               f32 *waterY, s32 *material, s16 *outLayer,
                   f32 queryX, f32 queryY, f32 queryZ, f32 referenceY, u16 skipObjectPlusOne, Actor *actor,
                       f32 arg12, f32 arg13, s32 skipFallback) {
    collision_query_surfaces(outTriangle, groundVertices, NULL, groundY, waterY, material, outLayer, queryX,
                             queryY, queryZ, referenceY,
                  skipObjectPlusOne, actor, -10000.0f, 20000.0f, skipFallback);
}
s32 func_150A6568(s16, s16, s32 *, u16, s32, s32, s32, s32);
s32 collision_find_level_surfaces(s32, s32);
s32 collision_find_placed_object_surfaces(s32, s32, s32, void *);
void placed_object_build_vertices(s32, void *, s32);
s32 collision_find_actor_surfaces(s32, s32);
void collision_select_layer(s32);

void collision_query_surfaces(s16 *(**outTriangle)[3], s16 (*groundVertices)[3], s16 (*waterVertices)[3],
                              f32 *outGroundY, f32 *outWaterY, s32 *outMaterial, s16 *outLayer, f32 queryX,
                              f32 queryY, f32 queryZ, f32 referenceY, s32 skipObjectPlusOne, Actor *actor,
                              f32 minY, f32 maxY, s32 skipFallback) {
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
    if (outTriangle != NULL) {
        *outTriangle = NULL;
    }
    if (actor != NULL) {
        margin = gCollisionActorFloorMargin;
    } else {
        margin = 50.0f;
    }
    gCollisionQueryX = queryX;
    gCollisionQueryY = queryY;
    fallback = 0;
    fallbackHeight = -10000.0f; // RULE-EXCEPTION: constant local, the ROM compares it with itself (c.eq.s $fa0,$fa0 at 0x1510EE90)
    gCollisionQueryZ = queryZ;
    *outGroundY = -10000.0f;
    if (outMaterial == NULL) {
        defaultFlags = 0;
        outMaterial = &defaultFlags;
    }
    ceiling = 20000.0f;
    gCollisionHighestCandidateY = -10000.0f;
    platform = 0;
    gCollisionGroundObjectIndexPlusOne = 0;
    if (actor != NULL) {
        actor->groundTriangleIndex = 0;
    }
    numLayers = 4; // RULE-EXCEPTION: constant local, the ROM homes the bound (sw $t1,0x108($sp) at 0x1510EA70) and reloads it for the loop test
    first = 1;
    searchFallback = 1;
    if (outWaterY != NULL) {
        *outWaterY = -10000.0f;
    }
    for (layer = 0; layer < numLayers; layer++) {
        if (gCollisionLayerEnabled[layer] == 1) {
            if (layer == 3 && actor != NULL && (actor->noShoveFlags & 0x200)) {
                continue;
            }
            x = queryX;
            z = queryZ;
            collision_select_layer(layer);
            if (layer == 2) {
                s32 list;
                s32 floorList;
                s32 floorIndex;

                list = func_150A6568(x, z, &floorList, skipObjectPlusOne, x, z, minY, maxY);
                placed_object_build_vertices(list, gCollisionFirstObjectList, 0);
                if (outWaterY != NULL) {
                    placed_object_build_vertices(floorList, &gCollisionSecondObjectList, 0);
                    floorIndex = 0;
                    count = collision_find_placed_object_surfaces(x, z, floorList, &gCollisionSecondObjectList);
                    if (count != 0) {
                        top = -10000.0f;
                        for (j = 0; j < count; j++) {
                            height = gSurfaceCandidates[j].height * 0.00390625f;
                            if (top < height && height < ceiling) {
                                floorIndex = j;
                                top = height;
                            }
                        }
                        *outWaterY = top;
                    }
                    if (*outWaterY != -10000.0f && waterVertices != NULL) {
                        s16 *(*floorTri)[3];
                        u8 *floorBase;
                        s16 *vertex;

                        floorHit = &gSurfaceCandidates[floorIndex];
                        floorTri = floorHit->tri;
                        floorBase = floorHit->base;
                        for (j = 0; j < 3; j++) {
                            vertex = (s16 *)((u32)(*floorTri)[j] + (u32)floorBase);
                            waterVertices[j][0] = vertex[0];
                            waterVertices[j][1] = vertex[1];
                            waterVertices[j][2] = vertex[2];
                        }
                    }
                }
                count = collision_find_placed_object_surfaces(x, z, list, gCollisionFirstObjectList);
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
                if (skipFallback == 0 && searchFallback && *outGroundY == -10000.0f &&
                    (fallbackHeight == -10000.0f || height < fallbackHeight)) {
                    if (collision_candidate_has_nonnegative_normal_y(j)) {
                        fallback = 1;
                        fallbackIndex = j;
                        fallbackLayer = layer;
                    }
                }
                if (gCollisionHighestCandidateY < height) {
                    gCollisionHighestCandidateY = height;
                }
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
                // so its wording and position are a guess; a deleted store guarded by the same test, or the test placed after the
                // queryY < referenceY block below, gives the same bytes. Without it 0x1510EA8C mtc1 $at,$f30 writes $f28 instead, and
                // referenceY and the 1/256 constant swap $f28 and $f30 throughout (score 1603).
                gap = height - referenceY;
                if (gap < margin) {
                }
                if (queryY < referenceY) {
                    if (height < referenceY + margin && best < height) {
                        pending = 1;
                    }
                } else if (height < queryY + margin) {
                    if (height < referenceY) {
                        if (best < height) {
                            pending = 1;
                        }
                    } else if (best < referenceY) {
                        pending = 1;
                    } else if (height < best) {
                        pending = 1;
                    }
                }
                if (pending) {
                    pending = 0;
                    if (collision_candidate_has_nonnegative_normal_y(j)) {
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
                if (outLayer != NULL) {
                    *outLayer = bestLayer;
                }
                if (bestIndex != -1) {
                    hit = &gSurfaceCandidates[bestIndex];
                    searchFallback = 0;
                    *outGroundY = hit->height / 256.0f;
                    if (*outGroundY < -10000.0f) {
                        *outGroundY = -10000.0f;
                    }
                    surface = hit->tri;
                    base = hit->base;
                    if (layer != 3) {
                        if (actor != NULL && base == NULL) {
                            actor->groundTriangleIndex = hit->tri - gCollisionTriangles;
                        }
                    } else if (actor != NULL) {
                        actor->groundTriangleIndex = (s32 (*)[3])hit->tri - gModelTriangleOffsets[gActors[hit->id].id];
                    }
                    if (base == NULL && outTriangle != NULL) {
                        *outTriangle = hit->tri;
                    }
                } else {
                    *outGroundY = -10000.0f;
                    base = NULL;
                    if (outTriangle != NULL) {
                        *outTriangle = gCollisionTriangles;
                    }
                    surface = gCollisionTriangles;
                }
                index = surface - gCollisionTriangles;
                if (layer == 0 && outMaterial != NULL) {
                    if (gCollisionSurfaceFlags != NULL) {
                        *outMaterial = gCollisionSurfaceFlags[index];
                    } else {
                        *outMaterial = 0;
                    }
                } else if (layer == 2 && outMaterial != NULL) {
                    gCollisionGroundObjectIndexPlusOne = gSurfaceCandidates[bestIndex].id + 1;
                    if (gPlacedObjects[gCollisionGroundObjectIndexPlusOne - 1].materials != NULL) {
                        *outMaterial = gPlacedObjects[gCollisionGroundObjectIndexPlusOne - 1].materials[index -
                            gPlacedObjects[gCollisionGroundObjectIndexPlusOne - 1].firstTriangle];
                    } else {
                        *outMaterial = gPlacedObjects[gCollisionGroundObjectIndexPlusOne - 1].material;
                    }
                } else if (outMaterial != NULL) {
                    *outMaterial = 0;
                }
                if (layer == 3) {
                    platform = gSurfaceCandidates[bestIndex].id + 1;
                }
            }
            if (count >= 2) {
                f32 floorHeight; // RULE-EXCEPTION: frame, the reference reserves one more word above the spill at 0x90($sp); score 50 without it

                floorHeight = *outGroundY;
                if (floorHeight < queryY) {
                    low = queryY;
                } else {
                    low = floorHeight;
                }
                for (j = 0; j < count; j++) {
                    height = gSurfaceCandidates[j].height / 256.0f;
                    if (low < height && height < ceiling) {
                        if (collision_candidate_has_nonnegative_normal_y(j)) {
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
    if (outWaterY != NULL) {
        if (ceiling != 10000.0f && (flags & 0x1F) == 8) {
            *outWaterY = 10000.0f;
        }
        if (*outWaterY == -10000.0f && (*outMaterial & 0x1F) == 8) {
            *outWaterY = *outGroundY;
        }
    }
    if (surface != NULL && groundVertices != NULL) {
        s16 *vertex;

        for (j = 0; j < 3; j++) {
            vertex = (s16 *)((u32)(*surface)[j] + (u32)base);
            groundVertices[j][0] = vertex[0];
            groundVertices[j][1] = vertex[1];
            groundVertices[j][2] = vertex[2];
        }
        if (outTriangle != NULL) {
            *outTriangle = NULL;
        }
    }
    if (actor != NULL) {
        actor->groundObjectIndexPlusOne = gCollisionGroundObjectIndexPlusOne;
        if (gCollisionGroundObjectIndexPlusOne != 0 && queryY - *outGroundY < 10.0f) {
            s32 mask;

            gPlacedObjects[gCollisionGroundObjectIndexPlusOne - 1].flags |= 0x84;
            actorIndex = actor - gActors;
            mask = 1 << actorIndex;
            gPlacedObjectContactMasks[gCollisionGroundObjectIndexPlusOne - 1] |= mask;
        }
        if (platform != 0 && queryY - *outGroundY < 10.0f) {
            actor->platformIndexPlusOne = platform;
        } else {
            actor->platformIndexPlusOne = 0;
        }
    }
    if (total == 0) {
        *outGroundY = -10000.0f;
        if (outMaterial != NULL) {
            *outMaterial = 0;
        }
    }
    if (actor != NULL) {
        actor->ceilingY = ceiling;
    }
    gCollisionCeilingY = ceiling;
}
s32 collision_find_placed_object_surfaces(s32, s32, s32, void *);
void placed_object_build_vertices(s32, void *, s32);
void func_150A64C8(s16, s16, void *, s32);
void collision_select_layer(s32);

f32 collision_get_placed_object_height(f32 x, f32 y, f32 z) {
    f32 result;
    s32 output;
    s32 found;

    collision_select_layer(2);
    func_150A64C8((s32)x, (s32)z, &output, (s32)y);
    placed_object_build_vertices(output, &gCollisionSecondObjectList, 0);
    found = collision_find_placed_object_surfaces((s32)x, (s32)z, output, &gCollisionSecondObjectList);
    if (found != 0) {
        result = gSurfaceCandidates[0].height * 0.00390625f;
    } else {
        result = -10000.0f;
    }
    return result;
}

#define GAME13BB20_ABS(x) ((x) < 0 ? -(x) : (x))
s32 collision_collect_overlapping_leaves(s32 x, s32 z, s32 radius, void **leaves) {
    s32 d;
    s32 r;
    s32 next;
    s32 count;
    SpatialNode *node;

    node = gSpatialTree;
    count = 0;
    while (node != NULL) {
        d = GAME13BB20_ABS(node->x - x);
        r = radius;
        r += node->size;
        if (d < r && GAME13BB20_ABS(node->z - z) < r) {
            if (node->childOffset != 0) {
                next = node->childOffset;
            } else {
                *leaves++ = node;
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
s32 collision_triangle_slopes(s16 **, s16 (*arg1)[3], f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void collision_get_slope_direction(void *vertices, void *coordinates, f32 *directionX, f32 *directionZ, s32 arg4,
                   f32 *outSlopeX, f32 *outSlopeZ) {
    f32 slopeX;
    f32 slopeZ;
    f32 length;

    collision_triangle_slopes(vertices, coordinates, &slopeX, &slopeZ);
    length = sqrtf((slopeX * slopeX) + (slopeZ * slopeZ));
    *outSlopeX = slopeX;
    *outSlopeZ = slopeZ;
    length *= 0.02f;
    if (length == 0.0f) {
        *directionX = 1.0f;
        *directionZ = 0.0f;
        return;
    }
    *directionX = slopeX / length;
    *directionZ = slopeZ / length;
}
s32 material_get_kind(s32 arg0) {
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
void haunted_house_update_leaf_visibility(s32);

void view_update_leaf(s32 view) {
    SpatialNode *node;
    s32 x;
    s32 z;
    s32 index;

    gViewLeafCameraIndex = view;
    x = (s32)gCameras[view].position.x;
    z = (s32)gCameras[view].position.z;
    gViewLeafX = (f32)x;
    gViewLeafZ = (f32)z;
    node = spatial_tree_find_leaf(x, z);
    gViewLeaf = node;
    index = spatial_tree_leaf_index(node);
    gViewLeafIndex = index;
    if (index != gVisibilityRowIndices[view]) {
        gVisibilityRowIndices[view] = index;
        visibility_decode_row(view);
    }
    if (gLevel == LEVEL_W3_HAUNTED_HOUSE) {
        haunted_house_update_leaf_visibility(view);
    }
}
SpatialNode *spatial_tree_find_leaf(s32 x, s32 z) {
    SpatialNode *node;
    s32 off;

    node = gSpatialTree;
    while (node != NULL) {
        off = node->childOffset;
        if (off != 0) {
            if (GAME13BB20_ABS(x - node->x) <= node->size &&
                GAME13BB20_ABS(z - node->z) <= node->size) {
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
            if (GAME13BB20_ABS(x - node->x) <= node->size &&
                GAME13BB20_ABS(z - node->z) <= node->size) {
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
u8 gCollisionLayerEnabled[4] = { 1, 1, 1, 1 };
