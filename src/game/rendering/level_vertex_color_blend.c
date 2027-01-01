#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/level_vertex_color_blend.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void level_colors_blend_groups(s32 modelIndex, s32 isObject, s32 weight, s32 group, s32 objectIndex) {
    s32 count, flags, start, limit;
    s32 index;
    s32 groupIndex, i;
    Vtx *vertices, *vertex;
    LevelColorGroup *groups;
    ColorRgb *source, *colors;
    u8 *color;
    u16 *indices;

    count = gLevelColorGroupCounts[modelIndex];
    if (count != 0) {
        flags = gSceneHeader->flags;
        if (!(flags & 4)) {
            if ((isObject == 0 && !(flags & 1)) || (isObject == 1 && !(flags & 2))) return;
        }
        start = 0;
        if (group == 0xFF) {
            limit = count;
        } else {
            start = group;
            if (group >= count) return;
            limit = group + 1;
        }
        if (isObject == 0) {
            vertices = gLevelVertices[0];
        } else {
            vertices = gPlacedObjects[objectIndex].vertices[gFrameBufferIndex];
        }
        groups = gLevelColorGroups[modelIndex];
        for (groupIndex = start; groupIndex < limit; groupIndex++) {
            indices = groups[groupIndex].indices;
            colors = groups[groupIndex].colors;
            for (i = 0; i < groups[groupIndex].count; i++) {
                index = indices[i];
                if (!(gSceneHeader->flags & 4)) {
                    /* gObjectPaletteStarts[] gives each object's first triple in the palette. */
                    if (isObject == 0) color = &gLevelVertexPalettes[0][index * 3];
                    else color = &((u8 (*)[3])gLevelVertexPalettes[0])[gObjectPaletteStarts[objectIndex]][index * 3];
                } else {
                    color = gLevelGroupPalettes[modelIndex][groupIndex][i];
                }
                source = &colors[i];
                vertex = &vertices[index];
                vertex->v.cn[0] = color[0] + (((source->red - color[0]) * weight) >> 8);
                vertex->v.cn[1] = color[1] + (((source->green - color[1]) * weight) >> 8);
                vertex->v.cn[2] = color[2] + (((source->blue - color[2]) * weight) >> 8);
            }
        }
    }
}
void level_colors_blend_groups(s32 modelIndex, s32 isObject, s32 weight, s32 group, s32 objectIndex);

void level_colors_blend(s32 weight, s32 group) {
    level_colors_blend_groups(0, 0, weight, group, 0);
}
/* Call context: placed_object_find_by_id: unique active project prototype */
/* Call context: level_colors_blend_groups: unique active project prototype */

void object_blend_vertex_colors(s32 weight, s32 group, s32 objectId) {
    PlacedObject *object;
    s32 modelIndex;

    object = placed_object_find_by_id(objectId);
    if (object != 0) {
        modelIndex = object->modelIndex & 0xFFFF7FFF;
        level_colors_blend_groups(modelIndex, 1, weight, group, object - gPlacedObjects);
    }
}
