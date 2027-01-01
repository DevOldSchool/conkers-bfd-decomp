#include "types.h"
#include <PR/gbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/vertex_slots_and_texture_rotation.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

/* A display list command that loads vertices. */
typedef struct VertexLoadCommand {
    u8 command;
    u8 range;               // count - 1, first
    u16 length;
    u8 *vertices;
} VertexLoadCommand;

void vertex_load_fill_slots(u8 *, u8 *);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void vertex_load_transform_slots(u8 *command, s32 positions) {
    s16 *slots[16];
    s32 index;
    f32 *output;

    vertex_load_fill_slots(command, (u8 *)slots);
    for (index = 0; index < 16; index++) {
        if (slots[index] != 0) {
            output = (f32 *)(positions + index * 0xC);
            matrix_transform_point(gVertexLoadMatrix, slots[index][0], slots[index][1], slots[index][2],
                          output, output + 1, output + 2);
        }
    }
}
void vertex_load_fill_slots(u8 *command, u8 *slots) {
    s16 firstSlot;
    s16 limit;
    s32 index;
    u8 *vertices;

    vertices = ((VertexLoadCommand *)command)->vertices;
    limit = ((VertexLoadCommand *)command)->range;
    firstSlot = limit & 0xF;
    limit = (limit >> 4) + 1;
    for (index = 0; index < firstSlot; index++) {
        ((u8 **)slots)[index] = 0;
    }
    for (index = firstSlot; index < limit; index++) {
        ((u8 **)slots)[index] = vertices;
        vertices += 0x10;
    }
    for (; index < 0x10; index++) {
        ((u8 **)slots)[index] = 0;
    }
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 cosf(f32);                             /* extern */

void texture_rotate_coordinates(Vtx *vertices, s16 (*coords)[2], s32 count, f32 angle, s32 width, s32 height) {
    f32 centerX;
    f32 centerY;
    f32 sine;
    f32 cosine;
    s32 i;

    sine = sinf(angle * 0.017453292f);
    cosine = cosf(angle * 0.017453292f);
    centerX = (width / 2) << 5;
    centerY = (height / 2) << 5;
    for (i = 0; i < count; i++) {
        vertices[i].v.tc[0] = ((coords[i][0] - centerX) * cosine - (coords[i][1] - centerY) * sine) + centerX;
        vertices[i].v.tc[1] = ((coords[i][0] - centerX) * sine + (coords[i][1] - centerY) * cosine) + centerY;
    }
}
void vertex_noop(void) {

}
