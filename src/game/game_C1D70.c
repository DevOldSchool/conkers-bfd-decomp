#include "types.h"
#include <PR/gbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_C1D70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 */

/* A display list command that loads vertices. */
typedef struct GameC1D70Load {
    u8 command;
    u8 range;               // count - 1, first
    u16 length;
    u8 *vertices;
} GameC1D70Load;

void func_1509499C(u8 *, u8 *);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void func_150948C0(u8 *arg0, s32 arg1) {
    s16 *items[16];
    s32 index;
    f32 *output;

    func_1509499C(arg0, (u8 *)items);
    for (index = 0; index < 16; index++) {
        if (items[index] != 0) {
            output = (f32 *)(arg1 + index * 0xC);
            matrix_transform_point(D_800D2C20, items[index][0], items[index][1], items[index][2],
                          output, output + 1, output + 2);
        }
    }
}
void func_1509499C(u8 *arg0, u8 *arg1) {
    s16 temp_a2;
    s16 range;
    s32 var_a3;
    u8 *vertices;

    vertices = ((GameC1D70Load *)arg0)->vertices;
    range = ((GameC1D70Load *)arg0)->range;
    temp_a2 = range & 0xF;
    range = (range >> 4) + 1;
    for (var_a3 = 0; var_a3 < temp_a2; var_a3++) {
        ((u8 **)arg1)[var_a3] = 0;
    }
    for (var_a3 = temp_a2; var_a3 < range; var_a3++) {
        ((u8 **)arg1)[var_a3] = vertices;
        vertices += 0x10;
    }
    for (; var_a3 < 0x10; var_a3++) {
        ((u8 **)arg1)[var_a3] = 0;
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
void func_15094E98(void) {

}
