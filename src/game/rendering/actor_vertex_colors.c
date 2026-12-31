#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/actor_vertex_colors.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The colour ramps of five vertex groups: the number of colour stops of each group, then the stops.
 * actor_apply_vertex_color_ramps blends two neighbouring stops of the group's ramp, which it reaches through gVertexColorRamps; groups
 * 1 and 2 share the first ramp. The length of each ramp is its group's count.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gVertexColorRampLengths[5] = { 4, 4, 3, 3, 2 };
const ColorRgb gVertexColorRamp1And2[4] = { { 255, 100, 0 }, { 255, 0, 0 }, { 255, 255, 255 }, { 255, 255, 255 } };
const ColorRgb gVertexColorRamp3[3] = { { 255, 90, 0 }, { 255, 30, 0 }, { 255, 255, 255 } };
const ColorRgb gVertexColorRamp4[3] = { { 180, 60, 0 }, { 180, 0, 0 }, { 255, 255, 255 } };
const ColorRgb gVertexColorRamp5[2] = { { 255, 255, 255 }, { 255, 0, 0 } };

typedef struct VertexColorActor {
    u8 unk_0[4];
    u8 model;
    u8 unk_5[0x1C3];
    u8 representationIndex;
    u8 unk_1C9[0xC3];
    struct VertexColorSample *representationVertices[2][2];
} VertexColorActor;
typedef struct VertexColorSample {
    s16 position[3];
    u16 flags;
    s16 uv[2];
    u8 r, g, b, a;
} VertexColorSample;

void actor_apply_vertex_color_ramps(VertexColorActor *actor, f32 *weights, s32 perGroup) {
    VertexColorSample *vertices;
    const ColorRgb *first;
    const ColorRgb *second;
    f32 value;
    f32 interval;
    f32 fraction;
    u8 sampleIndex;
    u32 r, g, b;
    u8 outR, outG, outB;
    s32 previousGroup;
    s32 group;
    s32 i;
    u8 length;

    vertices = actor->representationVertices[actor->representationIndex][gFrameBufferIndex];
    if (vertices == NULL) {
        return;
    }
    previousGroup = -1;
    for (i = 0; i < gModelVertexCounts[actor->model]; i++) {
        if (vertices[i].flags & 0x7F00) {
            group = (vertices[i].flags & 0x7F00) >> 8;
            if (group != previousGroup) {
                if (group >= 6) {
                    continue;
                }
                previousGroup = group;
                group--;
                length = gVertexColorRampLengths[group];
                interval = 1.0f / (f32) (length - 1);
                if (perGroup != 0) {
                    value = weights[group];
                } else {
                    value = *weights;
                }
                sampleIndex = value / interval;
                first = &gVertexColorRamps[group][sampleIndex];
                second = &gVertexColorRamps[group][sampleIndex + 1];
                fraction = (value - (f32) (u32) sampleIndex * interval) / interval;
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
 * at gVertexColorRampLengths (groups 1 and 2 share a ramp).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const ColorRgb *gVertexColorRamps[] = { gVertexColorRamp1And2, gVertexColorRamp1And2, gVertexColorRamp3,
    gVertexColorRamp4, gVertexColorRamp5 };
