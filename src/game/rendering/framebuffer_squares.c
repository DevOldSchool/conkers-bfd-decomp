#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/framebuffer_squares.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void framebuffer_noop(s32 arg0) {

}

void framebuffer_draw_solid_square(s32 xOffset) {
    s32 current;
    s32 x;
    s32 y;
    u16 *buffer;

    current = gFrameBufferIndex;
    buffer = gFrameBuffers[current == 0];
    for (y = 0; y != 8; y++) {
        for (x = 0; x != 8; x++) {
            buffer[xOffset + x + gScreenWidth * (y + 0xE1) + 0xC8] = 0xF800;
            buffer = gFrameBuffers[gFrameBufferIndex];
            buffer[xOffset + x + gScreenWidth * (y + 0xE1) + 0xC8] = 0xF800;
            buffer = gDepthBuffer;
            buffer[xOffset + x + gScreenWidth * (y + 0xE1) + 0xC8] = 0;
        }
    }
}

void framebuffer_draw_outlined_square(s32 xOffset) {
    s32 x;
    s32 y;
    u16 *otherBuffer;
    u16 *currentBuffer;
    u16 *depth;

    otherBuffer = gFrameBuffers[!gFrameBufferIndex];
    currentBuffer = gFrameBuffers[gFrameBufferIndex];
    depth = gDepthBuffer;
    y = 0;
    for (x = 0; x < 8; x++) {
        s32 index = xOffset + x + gScreenWidth * (y + 0xE1) + 0xC8;

        otherBuffer[index] = 0xF800;
        currentBuffer[index] = 0xF800;
        depth[index] = 0;
    }
    for (y = 1; y < 7; y++) {
        for (x = 0; x < 14; x += 7) {
            s32 index = xOffset + x + gScreenWidth * (y + 0xE1) + 0xC8;

            otherBuffer[index] = 0xF800;
            currentBuffer[index] = 0xF800;
            depth[index] = 0;
        }
    }
    for (y = 1; y < 7; y++) {
        for (x = 1; x < 7; x++) {
            s32 index = xOffset + x + gScreenWidth * (y + 0xE1) + 0xC8;

            otherBuffer[index] = 0;
            currentBuffer[index] = 0;
            depth[index] = 0;
        }
    }
    for (x = 0; x < 8; x++) {
        s32 index = xOffset + x + gScreenWidth * (y + 0xE1) + 0xC8;

        otherBuffer[index] = 0xF800;
        currentBuffer[index] = 0xF800;
        depth[index] = 0;
    }
}
void delay_spin_fixed_count(void) {
    s32 value = 0;
    s32 step = 4;

    do {
        value += step;
    } while (value != 0x18000000);
}
