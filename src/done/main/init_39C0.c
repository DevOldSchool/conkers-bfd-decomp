#include "types.h"

/*
 * Reviewed source unit: src/main/init_39C0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

extern u16 *D_8002AAE8[2];
extern s32 D_800BE620;
extern s32 D_800BE624;

typedef struct VideoMode {
    u8 type;
    u32 ctrl;
    u32 width;
    u32 burst;
    u32 vSync;
    u32 hSync;
    u32 leap;
    u32 hStart;
    u32 xScale;
    u32 vCurrent;
    struct {
        u32 origin;
        u32 yScale;
        u32 vStart;
        u32 vBurst;
        u32 vIntr;
    } fields[2];
} VideoMode;
s32 func_80003C40(s32, s32, s32, s32);
void func_80003ACC(s32, s32, s32);
void func_800247C0(VideoMode *);
void func_80024830(void *);
void func_85015FBC(s32, s32);
extern s32 D_80000300;
VideoMode D_8002AB90 = {
    0, 0x3116, 0x124, 0x03E52239, 0x20D, 0xC15, 0x0C150C15, 0x008C02D5, 0x200, 0,
    { { 0x248, 0x400, 0x003D01E8, 0x000E0204, 2 }, { 0x248, 0x400, 0x003D01E8, 0x000E0204, 2 } },
};
VideoMode D_8002ABE0 = {
    0x1C, 0x3116, 0x124, 0x04651E39, 0x20D, 0x00040C11, 0x0C190C1A, 0x008C02D5, 0x200, 0,
    { { 0x248, 0x400, 0x003D01E8, 0x000E0204, 2 }, { 0x248, 0x400, 0x003D01E8, 0x000E0204, 2 } },
};
extern f32 D_800380A0;
extern f32 D_800380A4;
extern u8 D_800BE9C0;
extern u16 *D_800BE9C4;

void func_800039C0(void) {
    D_800BE620 = 0x124;
    D_800BE624 = 0xD8;
    D_800380A0 = (f32)D_800BE620 / 292.0f;
    D_800380A4 = (f32)D_800BE624 / 216.0f;
    D_800BE9C4 = (u16 *)func_80003C40(D_800BE620 * D_800BE624 * 2, 0xFF, 3, 0);
    func_80003ACC(0, 0, 0);
    func_85015FBC(D_800BE620, D_800BE624);
    func_800247C0(D_80000300 == 2 ? &D_8002ABE0 : &D_8002AB90);
    func_80024830(D_8002AAE8[D_800BE9C0 ^ 1]);
}

void func_80003ACC(s32 red, s32 green, s32 blue) {
    u16 *pixels;
    u16 *second;
    u32 byteCount;
    s32 count;
    s32 i;
    u32 color;

    byteCount = (u32)D_800BE620 * (u32)D_800BE624 * 2;
    pixels = D_8002AAE8[0];
    if (pixels != 0) {
        color = (((u32)red << 8) & 0xF800) | (((u32)green << 3) & 0x7C0) | ((blue >> 2) & 0x3E) | 1;
        count = (s32)byteCount >> 1;
        second = pixels;
        for (i = 0; i < count; i++) {
            pixels = &(*(u16 (*)[])second)[i + 1];
            pixels[-1] = color;
        }
        second = D_8002AAE8[1];
        for (i = 0; i < count; i++) {
            second[i] = color;
        }
    }
}
