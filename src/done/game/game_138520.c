#include "types.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_138520.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_view_command_cores.md
 */

void func_151EF954(void *, f32, f32, f32, f32, f32, f32, f32);


void func_1510B070(s32 arg0) {
    D_800D9B20 = (f32)D_800DD2F2;
    D_800D9B1C = (f32)D_800DD2F4;
    D_800D3670 = 100.0f - D_800D9B1C;
    func_151EF954(&D_800D9B28, -D_800BE628->field0C, D_800BE628->field0C,
                  -D_800BE628->field10, D_800BE628->field10, 1.0f, 10000.0f, 1.0f);
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_1510B5F8(s32, void *, f32, f32, f32, f32, f32);

void func_1510B128(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    f32 field_of_view;
    f32 depth;
    u16 *normalization;

    D_800BE628[arg0].value_x =
        D_800BE628[arg0].scale_x + arg1 + D_800C3648;
    D_800BE628[arg0].value_y =
        D_800BE628[arg0].scale_y + arg2 + D_800C3648;
    {
        f32 angle;
        f32 cosine;
        f32 projection;

        angle = D_800BE628[arg0].value_x * 0.008726646f;
        cosine = func_15047C00(angle);
        projection = (cosine * D_800BE628[arg0].field0C) / func_15047D60(angle);
        D_800BE628[arg0].zoomedSpriteScaleX = D_800BE628[arg0].spriteScaleX * projection *
                                                D_800BE628[arg0].tangentPerPixelX * arg3;
        angle = D_800BE628[arg0].value_y * 0.008726646f;
        cosine = func_15047C00(angle);
        projection = (cosine * D_800BE628[arg0].field10) / func_15047D60(angle);
        D_800BE628[arg0].zoomedSpriteScaleY = D_800BE628[arg0].spriteScaleY * projection *
                                                D_800BE628[arg0].tangentPerPixelY * arg3;
    }
    if (D_800C364C != 0.0f) {
        field_of_view = D_800C364C;
    } else if (arg4 != 0.0f) {
        field_of_view = arg4;
    } else {
        field_of_view = D_800D9B20;
    }
    if (D_800C3650 != 0.0f) {
        depth = D_800C3650;
    } else {
        depth = D_800D9B1C;
    }
    normalization = &D_800BE628[arg0].normalization;
    func_1510B5F8(arg0, normalization,
                  D_800BE628[arg0].value_y,
                  D_800BE628[arg0].value_x,
                  field_of_view, depth, arg3);
}
void func_1510B128(s32, f32, f32, f32, f32);

void func_1510B32C(s32 arg0, f32 arg1, f32 arg2, f32 arg3) {
    void *temp_v0;

    func_1510B128(arg0, arg1, arg2, arg3, 0.0f);
    temp_v0 = (void *)((u8 *)D_800D9AC0 + (arg0 * 0xC));
    *(f32 *)((u8 *)temp_v0 + 0) = arg3;
    *(f32 *)((u8 *)temp_v0 + 4) = arg1;
    *(f32 *)((u8 *)temp_v0 + 8) = arg2;
    D_800D9AF0 = 1;
}
void func_1510B3B0(void) {
    s32 i;

    for (i = 0; i <= D_80082FA0; i++) {
        if (D_800D9AC0[i * 3] != -1.0f) {
            func_1510B128(i, D_800D9AC0[i * 3 + 1], D_800D9AC0[i * 3 + 2], D_800D9AC0[i * 3], 0.0f);
            D_800D9AC0[i * 3] = -1.0f;
        }
    }
    D_800D9AF0 = 0;
}
void func_1510B5F8(s32, void *, f32, f32, f32, f32, f32);

void func_1510B458(s32 arg0, f32 arg1, f32 arg2) {
    u8 *temp_v0;

    if (arg1 == 0.0f) {
        arg1 = D_800D9B20;
    }
    if (arg2 == 0.0f) {
        arg2 = D_800D9B1C;
    }
    func_1510B5F8(arg0, &D_800BE628[arg0].normalization, D_800BE628[arg0].value_y,
        D_800BE628[arg0].value_x, arg1, arg2, D_800BE628[arg0].field84);
    temp_v0 = (u8 *)D_800D9AF8 + arg0 * 8;
    *(f32 *)(temp_v0 + 0) = arg1;
    *(f32 *)(temp_v0 + 4) = arg2;
    D_800D9B18 = 1;
}
void func_1510B51C(void) {
    f32 *entry;
    s32 index;

    for (index = 0; index <= D_80082FA0; index++) {
        entry = &D_800D9AF8[index * 2];
        if (entry[0] != -1.0f) {
            func_1510B5F8(index, &D_800BE628[index].normalization,
                          D_800BE628[index].value_y,
                          D_800BE628[index].value_x,
                          entry[0], entry[1], D_800BE628[index].field84);
            entry[0] = -1.0f;
        }
    }
    D_800D9B18 = 0;
}
void func_150A7790(void *, s32);
void func_15047F00(void *, void *, f32, f32, f32, f32, f32);

void func_1510B5F8(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6) {
    func_15047F00(D_800BE628[arg0].matrix, arg1, arg2, arg3, arg4, arg5, arg6);
    func_150A7790(D_800BE628[arg0].matrix,
                  (s32)&D_800BE628[arg0].matrices[D_800BE9C0]);
}
