#include "types.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_139410.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_view_command_cores.md
 */

typedef struct { s16 x, y; } Game139410Point;
typedef struct {
    u8 pad0[8];
    s16 x, y;
    u8 padC[4];
} Game139410Vertex;

s32 func_1510D0EC(s32, s32 *, s32, s32);
extern s32 D_800B0E58[];

/* Find the span of vertices addressed by the selected texture's triangles. */
s32 func_1510BF60(Gfx *cmd, s32 texture, Game139410Vertex **first, s32 skip) {
    Game139410Vertex *end;
    s32 size;
    s32 state;
    s32 highest;
    Game139410Vertex *vertices;
    s32 depth;
    s32 adjust;
    s32 op;
    s32 indices[12];
    s32 lowest;
    s32 length;

    func_1510D0EC(texture, &size, 3, 0);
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
            if (op == (s8)0xFD && cmd->words.w1 == D_800B0E58[texture] && skip-- <= 0) {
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
                vertices = (Game139410Vertex *)cmd->words.w1;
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
    Game139410Point *primary, *secondary;
    u8 primaryCount, secondaryCount, primaryIndex, secondaryIndex;
    u8 disabled, padD;
    u16 phase, rate, amplitude;
} Game139410Record;
typedef struct {
    Game139410Vertex *primary, *secondary;
} Game139410Buffers;

extern Game139410Record *D_800D9E60[];
extern u8 D_800D9E64;
extern Game139410Buffers D_800B0E10;
extern s32 D_800BE9E4;
void *func_10003C40(s32, s32, s32, s32);
extern Gfx *D_800B0E00;
extern Gfx *D_800B0E04;
extern s32 D_800917B8;

Game139410Record *func_1510C4AC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Game139410Vertex *vertices;
    s32 count;
    s32 i;
    Game139410Record *record;

    if ((s32)D_800D9E64 > 0) {
        return NULL;
    }
    record = func_10003C40(0x14, 1, 0, 0);
    if (record == NULL) {
        return NULL;
    }
    D_800D9E60[D_800D9E64++] = record;
    record->disabled = arg1;
    record->primary = NULL;
    record->secondary = NULL;
    record->phase = 0;
    record->rate = arg2;
    record->amplitude = arg3;
    count = func_1510BF60(D_800B0E00, arg0, &vertices, 0);
    if (count != 0) {
        record->primaryCount = count;
        record->primaryIndex = vertices - D_800B0E10.primary;
        record->primary = func_10003C40(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            record->primary[i].x = vertices[i].x;
            record->primary[i].y = vertices[i].y;
        }
    }
    count = func_1510BF60(D_800B0E04, D_800917B8, &vertices, 0);
    if (count != 0) {
        record->secondaryCount = count;
        record->secondaryIndex = vertices - D_800B0E10.secondary;
        record->secondary = func_10003C40(count * 4, 1, 0, 0);
        for (i = 0; i < count; i++) {
            record->secondary[i].x = vertices[i].x;
            record->secondary[i].y = vertices[i].y;
        }
    }
    return record;
}
f32 func_15047D60(f32);
f32 func_15047C00(f32);

void func_1510C8A8(void) {
    s32 entry;
    s32 index;
    Game139410Record *record;
    Game139410Vertex *buffer;
    f32 angle;
    s16 offsetX;
    s16 offsetY;
    f32 cosine;
    f32 sine;

    for (entry = 0; entry < D_800D9E64; entry++) {
        record = D_800D9E60[entry];
        if (record->disabled == 0) {
            if (record->primary != NULL) {
                record->phase += record->rate * D_800BE9E4;
                // RULE-EXCEPTION: in-place update, the reference loads the base then adds the index into the same register (0x1510C960 lw $s2,0x0($s5); 0x1510C968 addu $s2,$s2,$t5; secondary 0x1510CA50/0x1510CA5C); the one-expression form scores 340
                buffer = D_800B0E10.primary;
                buffer += record->primaryIndex;
                angle = record->phase * 0.0000958738f;
                cosine = func_15047D60(angle);
                sine = func_15047C00(angle);
                offsetX = record->amplitude * cosine;
                offsetY = record->amplitude * sine;
                for (index = 0; index < record->primaryCount; index++) {
                    buffer[index].x = record->primary[index].x + offsetX;
                    buffer[index].y = record->primary[index].y + offsetY;
                }
            }
            // RULE-EXCEPTION: uninitialised read, a record without primary points reuses offsetX/offsetY, which the reference loads from slots never stored on entry (0x1510C910 lh $a1,0x50($sp), 0x1510C914 lh $a0,0x52($sp)); initialising them scores 1195 (frame 0x50)
            if (record->secondary != NULL) {
                buffer = D_800B0E10.secondary;
                buffer += record->secondaryIndex;
                for (index = 0; index < record->secondaryCount; index++) {
                    buffer[index].x = record->secondary[index].x + offsetX;
                    buffer[index].y = record->secondary[index].y + offsetY;
                }
            }
        }
    }
}
