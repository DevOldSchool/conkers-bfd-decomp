#include "types.h"
#include <PR/gbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/rendering/level_texture_orbit.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_view_command_cores.md
 */

typedef struct { s16 x, y; } LevelTextureCoord;

s32 flat_asset_load(s32, s32 *, s32, s32);

/* Find the span of vertices addressed by the selected texture's triangles. */
s32 display_list_find_texture_vertex_span(Gfx *cmd, s32 texture, Vtx **first, s32 skip) {
    Vtx *end;
    s32 size;
    s32 state;
    s32 highest;
    Vtx *vertices;
    s32 depth;
    s32 adjust;
    s32 op;
    s32 indices[12];
    s32 lowest;
    s32 length;

    flat_asset_load(texture, &size, 3, 0);
    *first = NULL;
    state = 0;
    highest = 0;
    depth = 0;
    adjust = 0;
    while (1) {
        op = *(s8 *)cmd;
        if (state == 0) {
            if (op == (s8)0xDF) {
                return 0;
            }
            if (op == (s8)0xFD && cmd->words.w1 == gFlatAssetData[texture] && skip-- <= 0) {
                state++;
            }
        } else if (state == 1) {
            /* Triangles can reuse vertices from the preceding texture. */
            s32 found;

            found = 0;
            while (op != 5 && op != 6 && (op >> 4) != 1) {
                if (op == 1) {
                    found = 1;
                    break;
                }
                cmd++;
                op = *(s8 *)cmd;
            }
            state++;
            if (!found) {
                adjust = 1;
                while (op != 1) {
                    if (op == (s8)0xFD) {
                        depth--;
                    }
                    cmd--;
                    op = *(s8 *)cmd;
                }
            }
            cmd--;
            continue;
        } else if (state == 2) {
            if (op == (s8)0xDF) {
                break;
            }
            if (op == (s8)0xFD) {
                depth++;
                if (depth > 0) {
                    break;
                }
            } else if (op == 1) {
                vertices = (Vtx *)cmd->words.w1;
                highest = 0;
                if (*first == NULL || vertices < *first) {
                    *first = vertices;
                }
            } else if (op == 5 || op == 6 || (op >> 4) == 1) {
                s32 i;
                s32 count;

                if (op == 5) {
                    count = 3;
                    indices[0] = (cmd->words.w0 >> 16) & 0xFF;
                    indices[1] = (cmd->words.w0 >> 8) & 0xFF;
                    indices[2] = cmd->words.w0 & 0xFF;
                    for (i = 0; i < count; i++) {
                        indices[i] >>= 1;
                    }
                } else if (op == 6) {
                    count = 6;
                    indices[0] = (cmd->words.w0 >> 16) & 0xFF;
                    indices[1] = (cmd->words.w0 >> 8) & 0xFF;
                    indices[2] = cmd->words.w0 & 0xFF;
                    indices[3] = (cmd->words.w1 >> 16) & 0xFF;
                    indices[4] = (cmd->words.w1 >> 8) & 0xFF;
                    indices[5] = cmd->words.w1 & 0xFF;
                    for (i = 0; i < count; i++) {
                        indices[i] >>= 1;
                    }
                } else {
                    /* Four triangles use 5-bit indices split across both words. */
                    count = 12;
                    indices[0] = (cmd->words.w1 >> 25) & 0x1F;
                    indices[1] = (cmd->words.w1 >> 20) & 0x1F;
                    indices[2] = (cmd->words.w1 >> 15) & 0x1F;
                    indices[3] = (cmd->words.w1 >> 10) & 0x1F;
                    indices[4] = (cmd->words.w1 >> 5) & 0x1F;
                    indices[5] = cmd->words.w1 & 0x1F;
                    indices[6] = (cmd->words.w0 >> 10) & 0x1F;
                    indices[7] = (cmd->words.w0 >> 5) & 0x1F;
                    indices[8] = cmd->words.w0 & 0x1F;
                    indices[9] = (cmd->words.w0 >> 23) & 0x1F;
                    indices[10] = (cmd->words.w0 >> 18) & 0x1F;
                    indices[11] = ((cmd->words.w1 >> 30) & 3) + (((cmd->words.w0 >> 15) & 7) << 2);
                }
                for (i = 0; i < count; i++) {
                    if (highest < indices[i]) {
                        highest = indices[i];
                    }
                }
                if (depth == 0 && adjust) {
                    lowest = indices[0];
                    for (i = 1; i < count; i++) {
                        if (indices[i] < lowest) {
                            lowest = indices[i];
                        }
                    }
                    adjust = 0;
                    lowest &= 0xFF;
                    *first += lowest;
                }
            }
        }
        cmd++;
    }
    end = &vertices[highest + 1];
    length = end - *first;
    return length;
}

typedef struct {
    LevelTextureCoord *primary, *secondary;
    u8 primaryCount, secondaryCount, primaryIndex, secondaryIndex;
    u8 disabled, unk_0D;
    u16 phase, rate, amplitude;
} LevelTextureOrbit;

extern LevelTextureOrbit *gLevelTextureOrbits[];
void *memory_alloc(s32, s32, s32, s32);

LevelTextureOrbit *level_texture_orbit_create(s32 texture, s32 disabled, s32 rate, s32 amplitude) {
    Vtx *vertices;
    s32 count;
    s32 i;
    LevelTextureOrbit *record;

    if ((s32)gLevelTextureOrbitCount > 0) {
        return NULL;
    }
    record = memory_alloc(0x14, 1, 0, 0);
    if (record == NULL) {
        return NULL;
    }
    gLevelTextureOrbits[gLevelTextureOrbitCount++] = record;
    record->disabled = disabled;
    record->primary = NULL;
    record->secondary = NULL;
    record->phase = 0;
    record->rate = rate;
    record->amplitude = amplitude;
    count = display_list_find_texture_vertex_span(gLevelDisplayLists[0], texture, &vertices, 0);
    if (count != 0) {
        record->primaryCount = count;
        record->primaryIndex = vertices - gLevelVertices[0];
        record->primary = memory_alloc(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            record->primary[i].x = vertices[i].v.tc[0];
            record->primary[i].y = vertices[i].v.tc[1];
        }
    }
    count = display_list_find_texture_vertex_span(gLevelSecondaryDisplayList, gDinoArenaOrbitTextureId, &vertices, 0);
    if (count != 0) {
        record->secondaryCount = count;
        record->secondaryIndex = vertices - gLevelVertices[1];
        record->secondary = memory_alloc(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            record->secondary[i].x = vertices[i].v.tc[0];
            record->secondary[i].y = vertices[i].v.tc[1];
        }
    }
    return record;
}
f32 sinf(f32);
f32 cosf(f32);

void level_texture_orbit_update(void) {
    s32 entry;
    s32 index;
    LevelTextureOrbit *record;
    Vtx *buffer;
    f32 angle;
    s16 offsetX;
    s16 offsetY;
    f32 offsetSin;
    f32 offsetCos;

    for (entry = 0; entry < gLevelTextureOrbitCount; entry++) {
        record = gLevelTextureOrbits[entry];
        if (record->disabled == 0) {
            if (record->primary != NULL) {
                record->phase += record->rate * gFrameTicks;
                // RULE-EXCEPTION: in-place update, the reference loads the base then adds the index into the same register (0x1510C960 lw $s2,0x0($s5); 0x1510C968 addu $s2,$s2,$t5; secondary 0x1510CA50/0x1510CA5C); the one-expression form scores 340
                buffer = gLevelVertices[0];
                buffer += record->primaryIndex;
                angle = record->phase * 0.0000958738f;
                offsetSin = sinf(angle);
                offsetCos = cosf(angle);
                offsetX = record->amplitude * offsetSin;
                offsetY = record->amplitude * offsetCos;
                for (index = 0; index < record->primaryCount; index++) {
                    buffer[index].v.tc[0] = record->primary[index].x + offsetX;
                    buffer[index].v.tc[1] = record->primary[index].y + offsetY;
                }
            }
            // RULE-EXCEPTION: uninitialised read, a record without primary points reuses offsetX/offsetY, which the reference loads from slots never stored on entry (0x1510C910 lh $a1,0x50($sp), 0x1510C914 lh $a0,0x52($sp)); initialising them scores 1195 (frame 0x50)
            if (record->secondary != NULL) {
                buffer = gLevelVertices[1];
                buffer += record->secondaryIndex;
                for (index = 0; index < record->secondaryCount; index++) {
                    buffer[index].v.tc[0] = record->secondary[index].x + offsetX;
                    buffer[index].v.tc[1] = record->secondary[index].y + offsetY;
                }
            }
        }
    }
}
