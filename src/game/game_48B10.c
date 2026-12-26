#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_48B10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The colour ramps of five vertex groups: the number of colour stops of each group, then the stops.
 * func_1501B660 blends two neighbouring stops of the group's ramp, which it reaches through D_80084040; groups
 * 1 and 2 share the first ramp. The length of each ramp is its group's count.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_80096920[5] = { 4, 4, 3, 3, 2 };
const ColorRgb D_80096928[4] = { { 255, 100, 0 }, { 255, 0, 0 }, { 255, 255, 255 }, { 255, 255, 255 } };
const ColorRgb D_80096934[3] = { { 255, 90, 0 }, { 255, 30, 0 }, { 255, 255, 255 } };
const ColorRgb D_80096940[3] = { { 180, 60, 0 }, { 180, 0, 0 }, { 255, 255, 255 } };
const ColorRgb D_8009694C[2] = { { 255, 255, 255 }, { 255, 0, 0 } };

typedef struct Game48B10Actor {
    u8 pad00[4];
    u8 type;
    u8 pad05[0x1C3];
    u8 buffer;
    u8 pad1C9[0xC3];
    struct Game48B10Vertex *vertices[2][2];
} Game48B10Actor;
typedef struct Game48B10Vertex {
    s16 position[3];
    u16 flags;
    s16 uv[2];
    u8 r, g, b, a;
} Game48B10Vertex;

void func_1501B660(Game48B10Actor *arg0, f32 *arg1, s32 arg2) {
    Game48B10Vertex *vertices;
    const ColorRgb *first;
    const ColorRgb *second;
    f32 value;
    f32 interval;
    f32 fraction;
    u8 sample;
    u32 r, g, b;
    u8 outR, outG, outB;
    s32 previous;
    s32 group;
    s32 i;
    u8 steps;

    vertices = arg0->vertices[arg0->buffer][gFrameBufferIndex];
    if (vertices == NULL) {
        return;
    }
    previous = -1;
    for (i = 0; i < D_800C57A0[arg0->type]; i++) {
        if (vertices[i].flags & 0x7F00) {
            group = (vertices[i].flags & 0x7F00) >> 8;
            if (group != previous) {
                if (group >= 6) {
                    continue;
                }
                previous = group;
                group--;
                steps = D_80096920[group];
                interval = 1.0f / (f32) (steps - 1);
                if (arg2 != 0) {
                    value = arg1[group];
                } else {
                    value = *arg1;
                }
                sample = value / interval;
                first = &D_80084040[group][sample];
                second = &D_80084040[group][sample + 1];
                fraction = (value - (f32) (u32) sample * interval) / interval;
                r = first->red;
                outR = (f32) (s32) (second->red - r) * fraction + (f32) r;
                g = first->green;
                outG = (f32) (s32) (second->green - g) * fraction + (f32) g;
                b = first->blue;
                outB = (f32) (s32) (second->blue - b) * fraction + (f32) b;
            }
            vertices[i].r = outR;
            vertices[i].g = outG;
            vertices[i].b = outB;
        }
    }
}

/*
 * This unit's .data section, 0x80084040-0x80084054 plus end-of-object padding to 0x80084060:
 * one colour-ramp pointer per vertex group, into this unit's .rodata after the step counts
 * at D_80096920 (groups 1 and 2 share a ramp).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const ColorRgb *D_80084040[] = { D_80096928, D_80096928, D_80096934, D_80096940, D_8009694C };
