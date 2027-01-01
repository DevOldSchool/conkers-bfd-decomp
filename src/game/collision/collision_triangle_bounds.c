#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/collision/collision_triangle_bounds.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_compact_multi_function_units.md
 */

typedef struct BoxTriangleVertices {
    s32 words[9];
} BoxTriangleVertices;

s32 collision_box_rejects_triangle_by_value(BoxTriangleVertices);

s32 collision_box_rejects_triangle(BoxTriangleVertices vertices) {
    return collision_box_rejects_triangle_by_value(vertices);
}







void collision_set_box_size(f32 width, f32 height, f32 depth) {
    gCollisionBoxWidth = width;
    gCollisionBoxHeight = height;
    gCollisionBoxDepth = depth;
    gCollisionBoxHalfWidth = width / (1.0f + 1.0f);
    gCollisionBoxHalfHeight = height / (1.0f + 1.0f);
    gCollisionBoxHalfDepth = depth / (1.0f + 1.0f);
    if (width == 0.0f) {
        width = 0.001f;
    }
    gCollisionBoxHeightOverWidth = height / width;
    gCollisionBoxDepthOverWidth = depth / width;
}

void collision_compute_triangle_plane(BoxTriangleVertices vertices) {
    f32 x0;
    f32 y0;
    f32 dx1;
    f32 dy1;
    f32 dz1;
    f32 dx2;
    f32 dy2;
    f32 dz2;
    f32 nx;

    dx1 = *(f32 *)&vertices.words[0] - *(f32 *)&vertices.words[3];
    x0 = *(f32 *)&vertices.words[0];
    dy1 = *(f32 *)&vertices.words[1] - *(f32 *)&vertices.words[4];
    y0 = *(f32 *)&vertices.words[1];
    dz1 = *(f32 *)&vertices.words[2] - *(f32 *)&vertices.words[5];
    dx2 = *(f32 *)&vertices.words[0] - *(f32 *)&vertices.words[6];
    dy2 = *(f32 *)&vertices.words[1] - *(f32 *)&vertices.words[7];
    dz2 = *(f32 *)&vertices.words[2] - *(f32 *)&vertices.words[8];
    nx = (dy1 * dz2) - (dz1 * dy2);
    gTrianglePlaneX = nx;
    gTrianglePlaneY = (-dx1 * dz2) + (dz1 * dx2);
    gTrianglePlaneZ = (dx1 * dy2) - (dy1 * dx2);
    gTrianglePlaneDot = (*(f32 *)&vertices.words[2] * ((dx1 * dy2) - (dy1 * dx2))) +
        ((nx * x0) + (((-dx1 * dz2) + (dz1 * dx2)) * y0));
}
