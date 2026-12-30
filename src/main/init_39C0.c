#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_39C0.c
 * Boundary evidence: docs/evidence/boundaries/main/main_system_wrapper_boundaries.md
 */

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
s32 memory_alloc(s32, s32, s32, s32);
void framebuffer_fill(s32, s32, s32);
void osViSetMode(VideoMode *);
void osViSwapBuffer(void *);
void views_set_layouts_main(s32, s32);
VideoMode gVideoModeNtsc = {
    0, 0x3116, 0x124, 0x03E52239, 0x20D, 0xC15, 0x0C150C15, 0x008C02D5, 0x200, 0,
    { { 0x248, 0x400, 0x003D01E8, 0x000E0204, 2 }, { 0x248, 0x400, 0x003D01E8, 0x000E0204, 2 } },
};
VideoMode gVideoModeMpal = {
    0x1C, 0x3116, 0x124, 0x04651E39, 0x20D, 0x00040C11, 0x0C190C1A, 0x008C02D5, 0x200, 0,
    { { 0x248, 0x400, 0x003D01E8, 0x000E0204, 2 }, { 0x248, 0x400, 0x003D01E8, 0x000E0204, 2 } },
};

void video_init(void) {
    gScreenWidth = 0x124;
    gScreenHeight = 0xD8;
    gScreenScaleX = (f32)gScreenWidth / 292.0f;
    gScreenScaleY = (f32)gScreenHeight / 216.0f;
    gDepthBuffer = (u16 *)memory_alloc(gScreenWidth * gScreenHeight * 2, 0xFF, 3, 0);
    framebuffer_fill(0, 0, 0);
    views_set_layouts_main(gScreenWidth, gScreenHeight);
    osViSetMode(osTvType == 2 ? &gVideoModeMpal : &gVideoModeNtsc);
    osViSwapBuffer(gFrameBuffers[gFrameBufferIndex ^ 1]);
}

void framebuffer_fill(s32 red, s32 green, s32 blue) {
    u16 *pixels;
    u16 *second;
    u32 byteCount;
    s32 count;
    s32 i;
    u32 color;

    byteCount = (u32)gScreenWidth * (u32)gScreenHeight * 2;
    pixels = gFrameBuffers[0];
    if (pixels != 0) {
        color = (((u32)red << 8) & 0xF800) | (((u32)green << 3) & 0x7C0) | ((blue >> 2) & 0x3E) | 1;
        count = (s32)byteCount >> 1;
        second = pixels;
        for (i = 0; i < count; i++) {
            pixels = &(*(u16 (*)[])second)[i + 1];
            pixels[-1] = color;
        }
        second = gFrameBuffers[1];
        for (i = 0; i < count; i++) {
            second[i] = color;
        }
    }
}
