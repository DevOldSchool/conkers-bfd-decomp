#include "types.h"

/*
 * Reviewed source unit: src/game/zones/zone_cylinder_intersection.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

s32 zone_intersect_cylinder_segment(Zone *arg0, f32 *arg1, f32 *arg2, f32 *arg3);

s32 zone_test_cylinder_segment(Zone *zone, f32 *from, f32 *to, f32 *hit) {
    s32 miss;

    if (zone->disabled == 1) {
        return 0;
    }
    miss = 0;
    if (!(zone->kindAndShape & 3)) {
        return zone_intersect_cylinder_segment(zone, from, to, hit);
    }
    return miss;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* Call context: math_cos: unique active project prototype */
/* Call context: math_sin: unique active project prototype */
f32 math_cos(f32);
f32 math_sin(f32);


s32 zone_intersect_cylinder_segment(Zone *zone, f32 *from, f32 *to, f32 *hit) {
    s32 i;
    f32 t;
    f32 heightEnter;
    f32 heightExit;
    f32 points[2][3];
    f32 s;
    f32 c;
    f32 angle;
    f32 dx, dy, dz;
    f32 dir[3];
    f32 start[3];
    f32 discriminant;
    f32 b;
    f32 a;
    f32 root;
    f32 radiusEnter;
    f32 radiusExit;
    f32 inverseTwoA;

    dx = from[0] - zone->x;
    dy = from[1] - zone->y;
    dz = from[2] - zone->z;
    for (i = 0; i < 2; i++) {
        c = zone->cosYaw;
        s = zone->sinYaw;
        points[i][0] = dx * c - dz * s;
        dz = dz * c + dx * s;
        c = zone->cosPitch;
        s = zone->sinPitch;
        points[i][2] = dz * c - dy * s;
        points[i][1] = dy * c + dz * s;
        if (i == 0) {
            dx = to[0] - zone->x;
            dy = to[1] - zone->y;
            dz = to[2] - zone->z;
        }
    }
    start[0] = points[0][0];
    start[1] = points[0][1];
    start[2] = points[0][2];
    dir[0] = points[1][0] - points[0][0];
    dir[1] = points[1][1] - points[0][1];
    dir[2] = points[1][2] - points[0][2];
    if (dir[1] != 0.0f) {
        f32 inverse = 1.0f / dir[1];

        heightEnter = -start[1] * inverse;
        heightExit = (zone->height - start[1]) * inverse;
        if (heightExit < heightEnter) {
            t = heightEnter;
            heightEnter = heightExit;
            heightExit = t;
        }
        if (heightExit < 0.0f || heightEnter > 1.0f) {
            return 0;
        }
        if (heightEnter < 0.0f) {
            heightEnter = 0.0f;
        }
        if (heightExit > 1.0f) {
            heightExit = 1.0f;
        }
    } else {
        if (start[1] < 0.0f || zone->height < start[1]) {
            return 0;
        }
        heightExit = 1.0f;
        heightEnter = 0.0f;
    }
    a = dir[0] * dir[0] + dir[2] * dir[2];
    if (a == 0.0f) {
        return 0;
    }
    b = 2.0f * (dir[0] * start[0] + dir[2] * start[2]);
    discriminant = b * b -
                   ((start[0] * start[0] + start[2] * start[2]) - zone->halfWidth * zone->halfWidth) * (4.0f * a);
    if (discriminant < 0.0f) {
        return 0;
    }
    root = sqrtf(discriminant);
    inverseTwoA = 0.5f / a;
    radiusEnter = (-b + root) * inverseTwoA;
    radiusExit = (-b - root) * inverseTwoA;
    if (radiusExit < radiusEnter) {
        t = radiusEnter;
        radiusEnter = radiusExit;
        radiusExit = t;
    }
    if (radiusExit < 0.0f || radiusEnter > 1.0f) {
        return 0;
    }
    if (radiusEnter < 0.0f) {
        radiusEnter = 0.0f;
    }
    if (radiusExit > 1.0f) {
        radiusExit = 1.0f;
    }
    if (radiusExit < heightEnter || heightExit < radiusEnter) {
        return 0;
    }
    {
        f32 param;
        f32 hz, hy, hx;

        if (radiusEnter < heightEnter) {
            param = heightEnter;
        } else {
            param = radiusEnter;
        }
        hx = start[0] + dir[0] * param;
        hy = start[1] + dir[1] * param;
        hz = start[2] + dir[2] * param;
        angle = -(zone->pitch * 0.017453292f);
        s = math_sin(angle);
        c = math_cos(angle);
        hit[2] = hz * c - hy * s;
        hit[1] = hy * c + hz * s;
        angle = -(zone->yaw * 0.017453292f);
        s = math_sin(angle);
        c = math_cos(angle);
        hit[0] = hx * c - hit[2] * s;
        hit[2] = hit[2] * c + hx * s;
        hit[0] += zone->x;
        hit[1] += zone->y;
        hit[2] += zone->z;
    }
    return 1;
}
