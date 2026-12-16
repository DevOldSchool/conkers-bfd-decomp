#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1A0E60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

typedef struct { u8 red, green, blue; } Game1A0E60Color;
typedef struct {
    u8 pad0[0xC];
    Game1A0E60Color color;
    u8 alpha;
} Game1A0E60Vertex;
typedef struct {
    Game1A0E60Color *colors;
    u16 *indices;
    s32 count;
} Game1A0E60Group;
typedef struct { u8 pad0[0x21]; u8 flags; } Game1A0E60State;
typedef struct {
    u8 pad0[0x20];
    Game1A0E60Vertex *vertices[2];
    u8 pad28[0x2C];
    u16 unk54;
    u8 pad56[0x4A];
} Game1A0E60Object; /* 0xA0 */
extern Game1A0E60State *D_800B0DF0;
extern Game1A0E60Vertex *D_800B0E10;
extern Game1A0E60Group **D_800B0E30;
extern u8 *D_800B0E34;
/* Palette of RGB byte triples; D_800BE524[] gives each object's first triple. */
extern u8 (*D_800BE510)[3];
extern Game1A0E60Color ***D_800BE520;
extern u16 *D_800BE524;
extern u8 D_800BE9C0;
extern Game1A0E60Object *D_800DBEF4;

void func_151739B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 count, flags, start, limit;
    s32 index;
    s32 groupIndex, i;
    Game1A0E60Vertex *vertices, *vertex;
    Game1A0E60Group *groups;
    Game1A0E60Color *source, *colors;
    u8 *color;
    u16 *indices;

    count = D_800B0E34[arg0];
    if (count != 0) {
        flags = D_800B0DF0->flags;
        if (!(flags & 4)) {
            if ((arg1 == 0 && !(flags & 1)) || (arg1 == 1 && !(flags & 2))) return;
        }
        start = 0;
        if (arg3 == 0xFF) {
            limit = count;
        } else {
            start = arg3;
            if (arg3 >= count) return;
            limit = arg3 + 1;
        }
        if (arg1 == 0) {
            vertices = D_800B0E10;
        } else {
            vertices = D_800DBEF4[arg4].vertices[D_800BE9C0];
        }
        groups = D_800B0E30[arg0];
        for (groupIndex = start; groupIndex < limit; groupIndex++) {
            indices = groups[groupIndex].indices;
            colors = groups[groupIndex].colors;
            for (i = 0; i < groups[groupIndex].count; i++) {
                index = indices[i];
                if (!(D_800B0DF0->flags & 4)) {
                    if (arg1 == 0) color = &D_800BE510[0][index * 3];
                    else color = &D_800BE510[D_800BE524[arg4]][index * 3];
                } else {
                    color = &D_800BE520[arg0][groupIndex][i].red;
                }
                source = &colors[i];
                vertex = &vertices[index];
                vertex->color.red = color[0] + (((source->red - color[0]) * arg2) >> 8);
                vertex->color.green = color[1] + (((source->green - color[1]) * arg2) >> 8);
                vertex->color.blue = color[2] + (((source->blue - color[2]) * arg2) >> 8);
            }
        }
    }
}
void func_151739B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_15173C60(s32 arg0, s32 arg1) {
    func_151739B0(0, 0, arg0, arg1, 0);
}
/* Call context: func_151149AC: unique active project prototype */
/* Call context: func_151739B0: unique active project prototype */
extern Game1A0E60Object *D_800DBEF4;

void func_15173C90(s32 arg0, s32 arg1, s32 arg2) {
    Game1A0E60Object *temp_v0;
    s32 temp_a0;

    temp_v0 = func_151149AC(arg2);
    if (temp_v0 != 0) {
        temp_a0 = temp_v0->unk54 & 0xFFFF7FFF;
        func_151739B0(temp_a0, 1, arg0, arg1, temp_v0 - D_800DBEF4);
    }
}
