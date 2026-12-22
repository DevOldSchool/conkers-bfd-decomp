#include "types.h"

/*
 * Reviewed source unit: src/game/game_B3020.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 */

typedef struct {
    s16 width;
    s16 height;
    u8 data[1];
} GameB3020Image;

GameB3020Image *func_1502B5C8(u32 *, s32, ...);
s32 func_15085BE8(void);
extern s16 D_80087290;
extern s16 D_80087294;
extern u8 *D_800D2350;

void func_15085B70(void *arg0) {
    GameB3020Image *image;

    image = func_1502B5C8(0, 2, 0x19, arg0);
    if (image == 0) {
        D_80087290 = 0;
        D_80087294 = 0;
        D_800D2350 = 0;
    } else {
        D_80087290 = image->width;
        D_80087294 = image->height;
        D_800D2350 = image->data;
    }
    func_15085BE8();
}
extern u8 D_800D2358;
extern f32 D_800D2360;
extern u8 D_800D237C[];

s32 func_15085BE8(void) {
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
    for (i = 0; i < D_80087290; i++) {
        value = *(s16 *)(D_800D2350 + i * 16 + 2);
        slot = D_800D2350[i * 16 + 6];
        if (value < minimum[slot]) {
            minimum[slot] = value;
        }
        if (maximum[slot] < value) {
            maximum[slot] = value;
        }
    }
    D_800D2358 = 0;
    for (i = 0; i < 6; i++) {
        if (minimum[i] <= maximum[i]) {
            D_800D237C[D_800D2358] = i;
            D_800D2358++;
        }
    }
    for (i = 0; i < D_800D2358 - 1; i++) {
        lo = D_800D237C[i];
        hi = D_800D237C[i + 1];
        (&D_800D2360)[i] = (maximum[lo] + minimum[hi]) * 0.5f;
        if (minimum[hi] < maximum[lo]) {
            overlap = 1;
        }
    }
    (&D_800D2360)[i] = 100000.0f;
    return overlap;
}
u8 func_15085DA8(f32 arg0) {
    s32 i;

    i = 0;
    while ((&D_800D2360)[i] <= arg0) {
        i++;
    }
    return D_800D237C[i];
}
f32 func_15086D94(f32, f32, f32, f32, f32);         /* extern */
extern s16 D_80087290;
extern u8 D_8008729C;
extern s32 D_800D2354;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
typedef struct GameB3020Point {
    s16 x;
    s16 y;
    s16 z;
    u8 group;
    u8 unk_07;
    u8 radius;
    u8 links[5];
    u8 room;
    u8 padF;
} GameB3020Point;

s32 func_15085DF8(f32 x, f32 y, f32 z, s8 room, s8 group) {
    GameB3020Point *point;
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
    if (room == 0) {
        checkSight = 1;
    }
    if (D_8008729C != 0xFF) {
        point = (GameB3020Point *)(D_800D2350 + (D_8008729C << 4));
        dx = point->x - x;
        dy = point->y - y;
        dz = point->z - z;
        if (checkSight == 0 || (checkSight != 0 && func_15086D94(x, y, z, dx, dz) < 0.0f)) {
            best = dx * dx + dy * dy + dz * dz + 10.0f;
        }
        D_8008729C = 0xFF;
    }
    found = 0xFF;
    for (i = 0; i < D_80087290; i++) {
        point = (GameB3020Point *)(D_800D2350 + (i << 4));
        if ((group == point->group || group == -1) && (room == point->room || room == -1)) {
            dx = point->x - x;
            dy = point->y - y;
            dz = point->z - z;
            dist = dx * dx + dy * dy + dz * dz;
            if (dist < best && (checkSight == 0 || (checkSight != 0 && func_15086D94(x, y, z, dx, dz) < 0.0f))) {
                best = dist;
                found = i;
            }
        }
    }
    D_800D2354 = sqrtf(best);
    return found;
}
struct178 *func_15086C70(s32);
s32 func_150A32B4(struct178 *, s32, s32, s32);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);

s32 func_15086098(f32 x, f32 y, f32 z, s8 targetCount, s8 avoidCount, u8 *targets, u8 *avoid) {
    GameB3020Point *point;
    GameB3020Point *other;
    s32 node;
    s32 result;
    struct178 *target;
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
    node = func_15085DF8(x, y, z, 0, func_15085DA8(y));
    if (targetCount > 0 && node != 0xFF) {
        target = func_15086C70(node);
        if (target != NULL && func_150A32B4(target, x, y, z) != 0) {
            result = func_15086364(node, targetCount, avoidCount, targets, avoid);
        } else {
            point = (GameB3020Point *)(D_800D2350 + (node << 4));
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
                        other = &((GameB3020Point *)D_800D2350)[link];
                        dx = other->x - point->x;
                        dz = other->z - point->z;
                        inv = 1.0f / sqrtf(dx * dx + dz * dz);
                        dx *= inv;
                        dz *= inv;
                        planeD = -(point->x * dx + point->z * dz);
                        d = x * dx + z * dz + planeD;
                        if (d > 0.0f) {
                            // RULE-EXCEPTION: reuse, dx/dz become the offset from the link line in the same registers (0x150862B8 sub.s $fv1,$fs4,$ft0; 0x150862C4 sub.s $fa0,$fs5,$ft2); separate locals score 1472
                            dx = x - (point->x + dx * d);
                            dz = z - (point->z + dz * d);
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
extern u8 D_80087298;
f32 func_15086BD0(s32, s32);

s32 func_15086364(s32 start, s8 targetCount, s8 avoidCount, u8 *targets, u8 *avoid) {
    GameB3020Point *point;
    GameB3020Point *other;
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
    D_800D2354 = 0;
    if (targetCount <= 0) {
        return 0xFF;
    }
    if (start < 0 || start >= D_80087290) {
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
    for (i = 0; i < D_80087290; i++) {
        dist[i] = 1000000;
    }
    point = (GameB3020Point *)(D_800D2350 + start * 16);
    for (i = 0; i < 5; i++) {
        if (point->links[i] != 0xFF) {
            penalty = 0;
            for (j = 0; j < avoidCount; j++) {
                if (point->links[i] != avoid[j]) {
                    continue;
                }
                penalty = 5000;
            }
            other = (GameB3020Point *)D_800D2350 + point->links[i];
            open[count] = point->links[i];
            prev[point->links[i]] = start;
            count++;
            dx = point->x - other->x;
            dy = point->y - other->y;
            dz = point->z - other->z;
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
                point = (GameB3020Point *)(D_800D2350 + cur * 16);
                for (i = 0, bestIndex = 0; i < 5; i++) {
                    link = point->links[i];
                    if (link != 0xFF && link != start) {
                        penalty = 0;
                        for (j = 0; j < avoidCount; j++) {
                            if (point->links[i] == avoid[j]) {
                                penalty = 5000;
                            }
                        }
                        other = (GameB3020Point *)(D_800D2350 + link * 16);
                        dx = point->x - other->x;
                        dy = point->y - other->y;
                        dz = point->z - other->z;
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
        visible[i] = func_15086C70(path[i]) != NULL; i++;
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
        total += func_15086BD0(path[length], path[i]);
        if (done == 0) {
            done = 1;
            if (visible[length] != 0) {
                result = path[i];
            }
        }
        length = i;
    }
    D_800D2354 = total;
    return result;
}

/*
 * This unit's .data from 0x80087290 (partial): two half-word image sizes and
 * two byte point indices, 0xFF when unset. game_C4DC0 also reads
 * D_80087298 and D_8008729C.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s16 D_80087290 = 0;
s16 D_80087294 = 0;
u8 D_80087298 = 0xFF;
u8 D_8008729C = 0xFF;
