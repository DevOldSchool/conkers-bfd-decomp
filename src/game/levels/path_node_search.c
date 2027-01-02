#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/path_node_search.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 */

typedef struct {
    s16 nodeCount;
    s16 headerHalfword;
    PathNode nodes[1];
} PathNodeImage;

PathNodeImage *asset_load(u32 *, s32, ...);
s32 path_nodes_build_height_groups(void);

void path_nodes_load(void *level) {
    PathNodeImage *image;

    image = asset_load(0, 2, 0x19, level);
    if (image == 0) {
        gPathNodeCount = 0;
        gPathNodeHeaderHalfword = 0;
        gPathNodes = 0;
    } else {
        gPathNodeCount = image->nodeCount;
        gPathNodeHeaderHalfword = image->headerHalfword;
        gPathNodes = image->nodes;
    }
    path_nodes_build_height_groups();
}

s32 path_nodes_build_height_groups(void) {
    s32 overlap;
    s32 i;
    s32 slot;
    f32 value;
    s32 lo;
    s32 hi;
    f32 minimum[6];
    f32 maximum[6];

    overlap = 0;
    for (i = 0; i < 6; i++) {
        minimum[i] = 10000.0f;
        maximum[i] = -10000.0f;
    }
    for (i = 0; i < gPathNodeCount; i++) {
        value = gPathNodes[i].pos[1];
        slot = gPathNodes[i].group;
        if (value < minimum[slot]) {
            minimum[slot] = value;
        }
        if (maximum[slot] < value) {
            maximum[slot] = value;
        }
    }
    gPathHeightGroupCount = 0;
    for (i = 0; i < 6; i++) {
        if (minimum[i] <= maximum[i]) {
            gPathHeightGroups[gPathHeightGroupCount] = i;
            gPathHeightGroupCount++;
        }
    }
    for (i = 0; i < gPathHeightGroupCount - 1; i++) {
        lo = gPathHeightGroups[i];
        hi = gPathHeightGroups[i + 1];
        (&gPathHeightLimits)[i] = (maximum[lo] + minimum[hi]) * 0.5f;
        if (minimum[hi] < maximum[lo]) {
            overlap = 1;
        }
    }
    (&gPathHeightLimits)[i] = 100000.0f;
    return overlap;
}
u8 path_nodes_group_at_height(f32 y) {
    s32 band;

    band = 0;
    while ((&gPathHeightLimits)[band] <= y) {
        band++;
    }
    return gPathHeightGroups[band];
}
f32 path_links_find_crossing(f32, f32, f32, f32, f32);         /* extern */

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 path_nodes_find_nearest(f32 x, f32 y, f32 z, s8 type, s8 group) {
    PathNode *point;
    f32 best;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 checkSight;
    s32 i;
    s32 found;

    checkSight = 0;
    best = 100000000.0f;
    if (type == 0) {
        checkSight = 1;
    }
    if (gPathNodeSearchHint != 0xFF) {
        point = &gPathNodes[gPathNodeSearchHint];
        dx = point->pos[0] - x;
        dy = point->pos[1] - y;
        dz = point->pos[2] - z;
        if (checkSight == 0 || (checkSight != 0 && path_links_find_crossing(x, y, z, dx, dz) < 0.0f)) {
            best = dx * dx + dy * dy + dz * dz + 10.0f;
        }
        gPathNodeSearchHint = 0xFF;
    }
    found = 0xFF;
    for (i = 0; i < gPathNodeCount; i++) {
        point = &gPathNodes[i];
        if ((group == point->group || group == -1) && (type == point->type || type == -1)) {
            dx = point->pos[0] - x;
            dy = point->pos[1] - y;
            dz = point->pos[2] - z;
            dist = dx * dx + dy * dy + dz * dz;
            if (dist < best && (checkSight == 0 || (checkSight != 0 && path_links_find_crossing(x, y, z, dx, dz) < 0.0f))) {
                best = dist;
                found = i;
            }
        }
    }
    gPathSearchDistance = sqrtf(best);
    return found;
}
Zone *path_node_find_zone(s32);
s32 zone_contains_point(Zone *, s32, s32, s32);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);

s32 func_15086098(f32 x, f32 y, f32 z, s8 targetCount, s8 avoidCount, u8 *targets, u8 *avoid) {
    PathNode *point;
    PathNode *other;
    s32 node;
    s32 result;
    Zone *target;
    s32 best;
    s32 i;
    s32 link;
    f32 bestDist;
    f32 radius;
    f32 dx;
    f32 dz;
    f32 inv;
    f32 d;
    f32 dist;
    f32 planeD;
    s32 chosen;
    // RULE-EXCEPTION: constant local, 0x150862E8 (slti $at,$a2,5) keeps the signed test; "i = 0" lets uopt turn it into a bne against 5 (score 980); other locals holding 0 also score 0
    s32 firstLink = 0;

    result = 0xFF;
    node = path_nodes_find_nearest(x, y, z, 0, path_nodes_group_at_height(y));
    if (targetCount > 0 && node != 0xFF) {
        target = path_node_find_zone(node);
        if (target != NULL && zone_contains_point(target, x, y, z) != 0) {
            result = func_15086364(node, targetCount, avoidCount, targets, avoid);
        } else {
            point = &gPathNodes[node];
            radius = point->radius * 2.0f;
            if (100000000.0f < radius * radius) {
                result = func_15086364(node, targetCount, avoidCount, targets, avoid);
            } else {
                best = 0xFF;
                bestDist = 100000000.0f;
                i = firstLink;
                do {
                    link = point->links[i];
                    if (link != 0xFF) {
                        other = gPathNodes;
                        other += link;
                        dx = other->pos[0] - point->pos[0];
                        dz = other->pos[2] - point->pos[2];
                        inv = 1.0f / sqrtf(dx * dx + dz * dz);
                        dx *= inv;
                        dz *= inv;
                        planeD = -(point->pos[2] * dz + point->pos[0] * dx);
                        d = x * dx + z * dz + planeD;
                        if (d > 0.0f) {
                            // RULE-EXCEPTION: reuse, dx/dz become the offset from the link line in the same registers (0x150862B8 sub.s $fv1,$fs4,$ft0; 0x150862C4 sub.s $fa0,$fs5,$ft2); separate locals score 1472
                            dx = x - (point->pos[0] + dx * d);
                            dz = z - (point->pos[2] + dz * d);
                            dist = dx * dx + dz * dz;
                            if (dist < bestDist) {
                                best = link;
                                bestDist = dist;
                            }
                        }
                    }
                    i++;
                } while (i < 5);
                if (best != 0xFF) {
                    chosen = func_15086364(node, targetCount, avoidCount, targets, avoid);
                    if (chosen == best) {
                        result = chosen;
                    }
                }
            }
        }
    }
    if (result != 0xFF) {
        node = result;
    }
    return node;
}
f32 path_nodes_get_distance(s32, s32);

s32 func_15086364(s32 start, s8 targetCount, s8 avoidCount, u8 *targets, u8 *avoid) {
    PathNode *point;
    PathNode *other;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 i;
    s32 j;
    s32 found;
    s32 count;
    s32 best;
    s32 bestIndex;
    f32 total;
    s32 penalty;
    s32 cur;
    s32 curDist;
    s32 link;
    s32 newDist;
    s32 slot;
    s32 length;
    s32 done;
    s32 result;
    s32 dist[200];
    u8 open[200];
    u8 prev[200];
    u8 path[64];
    u8 visible[64];

    D_80087298 = 0xFF;
    gPathSearchDistance = 0;
    if (targetCount <= 0) {
        return 0xFF;
    }
    if (start < 0 || start >= gPathNodeCount) {
        return 0xFF;
    }
    found = 1;
    for (j = 0; j < targetCount; j++) {
        if (start == targets[j]) {
            found = 0;
        }
    }
    count = 0;
    if (found == 0) {
        D_80087298 = start;
        return start;
    }
    for (i = 0; i < gPathNodeCount; i++) {
        dist[i] = 1000000;
    }
    point = &gPathNodes[start];
    for (i = 0; i < 5; i++) {
        if (point->links[i] != 0xFF) {
            penalty = 0;
            for (j = 0; j < avoidCount; j++) {
                if (point->links[i] != avoid[j]) {
                    continue;
                }
                penalty = 5000;
            }
            other = gPathNodes + point->links[i];
            open[count] = point->links[i];
            prev[point->links[i]] = start;
            count++;
            dx = point->pos[0] - other->pos[0];
            dy = point->pos[1] - other->pos[1];
            dz = point->pos[2] - other->pos[2];
            dist[point->links[i]] = (s16)sqrtf(dx * dx + dy * dy + dz * dz) + penalty;
        }
    }
    length = 0;
    do {
        best = 1000000;
        bestIndex = 0xFF;
        for (link = 0; link < count; link++) {
            if (open[link] != 0xFF && dist[open[link]] < best) {
                best = dist[open[link]];
                bestIndex = link;
            }
        }
        if (bestIndex != 0xFF) {
            if (bestIndex == count - 1) {
                count--;
            }
            found = 0;
            i = open[bestIndex];
            open[bestIndex] = 0xFF;
            for (j = 0; j < targetCount; j++) {
                if (i == targets[j]) {
                    found = 1;
                }
            }
            if (found) {
                D_80087298 = i;
                link = i;
                while (link != start) {
                    path[length++] = link;
                    link = prev[link];
                }
                path[length++] = link;
                bestIndex = 0xFF;
            } else {
                curDist = dist[i];
                cur = i;
                point = &gPathNodes[cur];
                for (i = 0, bestIndex = 0; i < 5; i++) {
                    link = point->links[i];
                    if (link != 0xFF && link != start) {
                        penalty = 0;
                        for (j = 0; j < avoidCount; j++) {
                            if (point->links[i] == avoid[j]) {
                                penalty = 5000;
                            }
                        }
                        other = &gPathNodes[link];
                        dx = point->pos[0] - other->pos[0];
                        dy = point->pos[1] - other->pos[1];
                        dz = point->pos[2] - other->pos[2];
                        newDist = (s32)sqrtf(dx * dx + dy * dy + dz * dz) + curDist + penalty;
                        if (newDist < dist[link]) {
                            slot = 0xFF;
                            for (; bestIndex < count; bestIndex++) {
                                if (slot == 0xFF && open[bestIndex] == 0xFF) {
                                    slot = bestIndex;
                                }
                                if (link == open[bestIndex]) {
                                    dist[link] = newDist;
                                    prev[link] = cur;
                                    bestIndex = count + 10;
                                }
                            }
                            if (bestIndex == count) {
                                prev[link] = cur;
                                dist[link] = newDist;
                                if (slot == 0xFF) {
                                    slot = count++;
                                }
                                open[slot] = link;
                            }
                            bestIndex = 0;
                        }
                    }
                }
            }
        }
    } while (bestIndex != 0xFF);
    if (length < 2) {
        return 0xFF;
    }
    length -= 2;
    result = path[length];
    i = 0;
    while (i <= length + 1) {
        visible[i] = path_node_find_zone(path[i]) != NULL; i++;
    }
    total = 0.0f;
    done = 0;
    if (visible[length] != 0 && (visible[length + 1] == 0 || (length > 0 && visible[length - 1] == 0))) {
        done = 1;
    }
    while (length > 0) {
        i = length - 1;
        if (visible[length - 1] != 0) {
            while (i >= 0 && visible[i] != 0) {
                i--;
            }
            i++;
        }
        total += path_nodes_get_distance(path[length], path[i]);
        if (done == 0) {
            done = 1;
            if (visible[length] != 0) {
                result = path[i];
            }
        }
        length = i;
    }
    gPathSearchDistance = total;
    return result;
}

/*
 * This unit's .data from 0x80087290 (partial): two header halfwords and
 * two byte point indices, 0xFF when unset. event_actor also reads
 * D_80087298 and gPathNodeSearchHint.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s16 gPathNodeCount = 0;
s16 gPathNodeHeaderHalfword = 0;
u8 D_80087298 = 0xFF;
u8 gPathNodeSearchHint = 0xFF;
