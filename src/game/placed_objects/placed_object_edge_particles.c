#include "types.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_edge_particles.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

void placed_object_scatter_on_rectangle(PlacedObject *, f32, f32, f32, f32, f32, s32, s32, s32, s32, f32, u8, s32);

void placed_object_emit_edge_particles(PlacedObject *object, u8 eventKey, s32 group) {
    switch (object->objectId) { /* irregular */
    case 0xEB:
        placed_object_scatter_on_rectangle(object, 400.0f, 500.0f, 0.0f, -1270.0f, 0.0f, 2, 5, 0x14, 0x14, 1.0f,
                                           eventKey, group);
        return;
    case 0xF6:
        placed_object_scatter_on_rectangle(object, 200.0f, 400.0f, -1800.0f, -1000.0f, -1200.0f, 2, 5, 4, 0xA, 1.0f,
                                           eventKey, group);
        return;
    case 0xF8:
        placed_object_scatter_on_rectangle(object, 100.0f, 160.0f, -2500.0f, -650.0f, 0.0f, 2, 5, 4, 4, 0.5f,
                                           eventKey, group);
        return;
    case 0xF9:
        placed_object_scatter_on_rectangle(object, 200.0f, 100.0f, 100.0f, -300.0f, 0.0f, 1, 5, 4, 4, 1.0f,
                                           eventKey, group);
        return;
    }
}
void particle_sprite_scatter_on_square(f32 (*)[3], f32, f32, s32, f32, s32, s32, s32, u8, s32);

void placed_object_scatter_on_rectangle(PlacedObject *object, f32 halfWidth, f32 halfDepth, f32 offsetX, f32 offsetY,
                   f32 offsetZ, s32 paletteIndex, s32 arg7, s32 xEdgeCount, s32 zEdgeCount,
                   f32 scale, u8 eventKey, s32 group) {
    f32 vertices[4][3];
    f32 x;
    f32 y;
    f32 z;

    x = object->x + offsetX;
    y = object->y + offsetY;
    z = object->z + offsetZ;
    vertices[0][0] = halfWidth + x;
    vertices[0][1] = y;
    vertices[0][2] = halfDepth + z;
    vertices[1][0] = x - halfWidth;
    vertices[1][1] = y;
    vertices[1][2] = halfDepth + z;
    vertices[2][0] = x - halfWidth;
    vertices[2][1] = y;
    vertices[2][2] = z - halfDepth;
    vertices[3][0] = halfWidth + x;
    vertices[3][1] = y;
    vertices[3][2] = z - halfDepth;
    particle_sprite_scatter_on_square(vertices, x, z, arg7, scale, paletteIndex, xEdgeCount, zEdgeCount, eventKey,
                                      group);
}
