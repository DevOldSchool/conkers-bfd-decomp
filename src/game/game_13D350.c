#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include "game_functions.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_13D350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15110CFC
 * - func_15111AF4
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game13D350ViewWord {
    u32 w0;
    u32 w1;
} Game13D350ViewWord;

typedef struct Game13D350ViewAngles {
    u8 pad0[0xC];
    f32 pitch;
    f32 yaw;
    f32 roll;
} Game13D350ViewAngles;

typedef struct Game13D350Command *(*Game13D350ViewDraw)(struct Game13D350Command *, f32, f32, f32, f32, f32, f32, s32);

struct Game13D350Command *func_151106A8(struct Game13D350Command *);
struct Game13D350Command *func_15110544(struct Game13D350Command *, s32, s32, s32, s32, s32, s32, u8);
s32 func_151108C4(f32, f32, f32, f32, f32);
void *func_1501A490(void *, s16, s32, s32, s32, s32);
extern u8 D_800D9B68;
extern u8 D_800D9B69;
extern u8 D_800D9B6A;
extern u8 D_800D9B6B;
extern u8 D_800D9B6C;
extern u8 D_800D9B6D;
extern u8 D_800D9B6E;
extern u8 D_800D9B6F;
extern u8 D_800D9B70;
extern u8 D_800D9B71;
extern u8 D_800D9B72;
extern u8 D_800D9B73;
extern u8 D_800D9B78;
extern u8 D_800D9B79;
extern u8 D_800D9B7A;
extern u8 D_800D9B7B;
extern u8 D_800D9B7C;
extern u8 D_800D9B7D;
extern u8 D_800D9B7E;
extern u8 D_800D9B7F;
extern u8 D_800D9B80;
extern u8 D_800D9B81;
extern u8 D_800D9B82;
extern u8 D_800D9B83;
extern u8 D_800BE635;
extern u8 D_800C35EA;
extern u8 D_800C3681;
extern u8 D_800C3682;
extern s32 D_80082FA4;
extern s16 D_80082FA6;
extern s32 D_800BE620;
extern s32 D_800BE624;
extern void *D_800DBFF0;
extern struct Game13D350Record *D_800BE628;
extern Game13D350ViewAngles D_800DCDE0[];
extern struct Game13D350State *D_800B0DF0;
extern Game13D350ViewDraw D_800891D8[];

Game13D350ViewWord *func_1510FEA0(Game13D350ViewWord *arg0, s32 arg1) {
    u8 *record;
    f32 pitch;
    f32 yaw;
    f32 roll;
    s32 visible;
    f32 x;
    f32 y;
    f32 z;

    D_800D9B68 = 0;
    D_800D9B69 = 0;
    D_800D9B6A = 0;
    D_800D9B78 = 0;
    D_800D9B79 = 0;
    D_800D9B7A = 0;
    D_800D9B6B = 0;
    D_800D9B6C = 0;
    D_800D9B6D = 0;
    D_800D9B7B = 0;
    D_800D9B7C = 0;
    D_800D9B7D = 0;
    D_800D9B6E = 0;
    D_800D9B6F = 0;
    D_800D9B70 = 0;
    D_800D9B7E = 0;
    D_800D9B7F = 0;
    D_800D9B80 = 0;
    D_800D9B71 = 0;
    D_800D9B72 = 0;
    D_800D9B73 = 0;
    D_800D9B81 = 0;
    D_800D9B82 = 0;
    D_800D9B83 = 0;
    { Game13D350ViewWord *command = arg0++; command->w0 = 0xD9FFF9FF; command->w1 = 0; }
    arg0 = (Game13D350ViewWord *)func_151106A8((struct Game13D350Command *)arg0);
    { Game13D350ViewWord *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (D_800BE635 != 0) {
        arg0 = (Game13D350ViewWord *)func_15110544((struct Game13D350Command *)arg0, 0, 0, D_800BE620, D_800BE624, 0, 0, 0);
    }
    if (D_800C35EA == 1 && D_800C3681 != 0) {
        return arg0;
    }
    pitch = 360.0f - (*(f32 *)((u8 *)D_800DBFF0 + D_80082FA4 * 0x9A0 + 0x388) + D_800DCDE0[D_80082FA4].pitch);
    while (pitch < -180.0f) {
        pitch += 360.0f;
    }
    while (pitch >= 180.0f) {
        pitch -= 360.0f;
    }
    yaw = 360.0f - (*(f32 *)((u8 *)D_800DBFF0 + D_80082FA4 * 0x9A0 + 0x380) + D_800DCDE0[D_80082FA4].yaw);
    while (yaw < 0.0f) {
        yaw += 360.0f;
    }
    while (yaw >= 360.0f) {
        yaw -= 360.0f;
    }
    roll = *(f32 *)((u8 *)D_800DBFF0 + D_80082FA4 * 0x9A0 + 0x5EC) + D_800DCDE0[D_80082FA4].roll;
    while (roll < -180.0f) {
        roll += 360.0f;
    }
    while (roll >= 180.0f) {
        roll -= 360.0f;
    }
    x = *(f32 *)((u8 *)D_800DBFF0 + D_80082FA4 * 0x9A0 + 0x2F8);
    y = *(f32 *)((u8 *)D_800DBFF0 + D_80082FA4 * 0x9A0 + 0x2FC);
    z = *(f32 *)((u8 *)D_800DBFF0 + D_80082FA4 * 0x9A0 + 0x300);
    if (D_800C3682 != 0) {
        record = (u8 *)D_800BE628 + D_80082FA4 * 0x180;
        return (Game13D350ViewWord *)func_15110544((struct Game13D350Command *)arg0,
                                                   (s32)*(f32 *)(record + 0x2C), (s32)*(f32 *)(record + 0x24),
                                                   (s32)(*(f32 *)(record + 0x30) - 1.0f),
                                                   (s32)*(f32 *)(record + 0x28), 0x16, 0x1C, 0x1B);
    }
    visible = func_151108C4(x, y, z, pitch, yaw);
    if (visible != 0) {
        arg0 = (Game13D350ViewWord *)D_800891D8[((u8 *)D_800B0DF0)[8]]((struct Game13D350Command *)arg0, x, y, z, pitch, yaw, roll, visible);
    }
    arg0 = func_1501A490(arg0, D_80082FA6, 0, 0, 0, 0);
    { Game13D350ViewWord *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x400; }
    return arg0;
}
void func_150A8050(void *, f32, f32, f32);
void func_151102CC(void *, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void func_151102CC(void *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 sp28[16];

    func_150A8050(arg0, 0.0f, arg2, 0.0f);
    func_150A8050(sp28, arg1, 0.0f, 0.0f);
    func_150A7A48(arg0, sp28, arg0);
    func_150A8050(sp28, 0.0f, 0.0f, arg3);
    func_150A7A48(arg0, sp28, arg0);
}
typedef struct Game13D350Record {
    u8 pad0[0x24];
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    u8 unk_34[0x84];
    u16 unk_B8;
    u8 unk_BA[2];
    u8 payload[0xC4];
} Game13D350Record;

extern Game13D350Record *D_800BE628;

void func_15110360(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4) {
    func_151102CC(arg1, arg2, arg3, arg4);
    func_150A7A48(arg1, D_800BE628[arg0].payload, arg1);
}
void *func_1501A490(void *, s16, s32, s32, s32, s32);
void *func_1501A6CC(void *, s32, s32, s32, s32);
typedef struct Game13D350Command {
    u32 w0;
    u32 w1;
} Game13D350Command;

Game13D350Command *func_15110544(Game13D350Command *, s32, s32, s32, s32, s32, s32, u8);
extern s32 D_80082FA0;
extern s32 D_80082FA4;
extern s32 D_800BE620;
extern s32 D_800BE624;
extern u8 D_800DBEA8[];

Game13D350Command *func_151103C8(Game13D350Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Game13D350Record *record = (Game13D350Record *)((u8 *)D_800BE628 + D_80082FA4 * 0x180);

    arg0 = func_15110544(arg0,
                         (s32)*(f32 *)((u8 *)record + 0x2C),
                         (s32)*(f32 *)((u8 *)record + 0x24),
                         (s32)(*(f32 *)((u8 *)record + 0x30) - 1.0f),
                         (s32)*(f32 *)((u8 *)record + 0x28),
                         D_800DBEA8[0], D_800DBEA8[1], D_800DBEA8[2]);
    if (D_80082FA0 != 0 && D_80082FA4 == 0) {
        { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        arg0 = func_1501A490(arg0, 0xFF, 0, 0, 0, 0);
        { Game13D350Command *command = arg0++; command->w0 = 0xF7000000; command->w1 = 0x10001; }
        arg0 = func_1501A6CC(arg0, 0, (D_800BE624 >> 1) - 6, D_800BE620, (D_800BE624 >> 1) + 6);
        if (D_80082FA0 != 1) {
            arg0 = func_1501A6CC(arg0, (D_800BE620 >> 1) - 1, 0, (D_800BE620 >> 1) + 1, D_800BE624);
        }
    }
    return arg0;
}

void *func_1501A680(void *);
void *func_1501A6CC(void *, s32, s32, s32, s32);

#define GPACK_RGBA5551(r, g, b, a) ((((r) << 8) & 0xF800) | (((g) << 3) & 0x7C0) | (((b) >> 2) & 0x3E) | ((a) & 0x1))
Game13D350Command *func_15110544(Game13D350Command *arg0, s32 arg1, s32 arg2, s32 arg3,
                                 s32 arg4, s32 arg5, s32 arg6, u8 arg7) {
    { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game13D350Command *command = arg0++; command->w0 = 0xEF302C0F; command->w1 = 4; }
    arg0 = func_1501A680(arg0);
    { Game13D350Command *command = arg0++; command->w0 = 0xF7000000; command->w1 = (GPACK_RGBA5551((u8)arg5, (u8)arg6, arg7, 1) << 16) | GPACK_RGBA5551((u8)arg5, (u8)arg6, arg7, 1); }
    return func_1501A6CC(arg0, arg1, arg2, arg3, arg4);
}
extern s32 D_800BE9F0;
extern u8 D_800DBEA8[];
extern void *D_800DBFF0;
extern s32 D_800BE620;
extern s32 D_800BE624;

s32 func_15110600(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *temp_v0;

    if ((D_800BE9F0 == 0x1B) || (D_800BE9F0 == 0x1E) ||
        ((D_800BE9F0 == 0x31) &&
         (*(u8 *)((u8 *)*(void **)((u8 *)D_800DBFF0 + 0x3D4) + 0x78) == 3))) {
        temp_v0 = D_800DBEA8;
        arg0 = (s32)func_15110544((void *)arg0, 2, 0, D_800BE620 - 2,
                                   D_800BE624, temp_v0[0], temp_v0[1], temp_v0[2]);
    }
    return arg0;
}
/* Call context: func_1501A490: unique active project prototype */
void * func_1501A490(void *, s16, s32, s32, s32, s32);
void *func_1501A680(void *);                        /* extern */
void *func_1501A6CC(void *, s32, s32, s32, s32);    /* extern */
extern s32 D_80082FA0;
extern s32 D_80082FA4;
extern s32 D_800BE620;
extern s32 D_800BE624;
extern s32 D_800BE9C4;
extern u8 D_800BEAC2;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
Game13D350Command *func_151106A8(Game13D350Command *arg0) {
    if (D_80082FA4 == 0) {
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
        { Game13D350Command *command = arg0++; command->w0 = 0xEF302C0F; command->w1 = 4; }
        { Game13D350Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFE793C; }
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(D_800BE620 - 1, 0, 12); command->w1 = D_800BE9C4; }
        { Game13D350Command *command = arg0++; command->w0 = 0xF7000000; command->w1 = 0xFFFCFFFC; }
        arg0 = func_1501A490(arg0, 0xFF, 0, 0, 0, 0);
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xF6, 24, 8) | _SHIFTL(D_800BE620 - 2, 14, 10) | _SHIFTL(D_800BE624, 2, 10); command->w1 = _SHIFTL(2, 14, 10) | _SHIFTL(0, 2, 10); }
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
        arg0 = func_1501A680(arg0);
        if (D_80082FA0 != 0) {
            { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; }
            arg0 = func_1501A490(arg0, 0xFF, 0, 0, 0, 0);
            { Game13D350Command *command = arg0++; command->w0 = 0xF7000000; command->w1 = 0x10001; }
            arg0 = func_1501A6CC(arg0, 0, (D_800BE624 >> 1) - 6, D_800BE620, (D_800BE624 >> 1) + 6);
            if (D_80082FA0 != 1) {
                arg0 = func_1501A6CC(arg0, (D_800BE620 >> 1) - 1, 0, (D_800BE620 >> 1) + 1, D_800BE624);
            }
            if (D_800BEAC2 != 0) {
                arg0 = func_1501A6CC(arg0, 0, 0, D_800BE620, D_800BE624);
            }
        }
    }
    return arg0;
}
extern u8 D_800C35E8;
s32 func_150A29C8(u32, u32);

s32 func_151108C4(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 result;

    switch (D_800BE9F0) {
    case 0x6:
    case 0x3B:
        result = arg1 * 40.0f / 1800.0f + 200.0f;
        break;
    case 0x14:
        result = arg1 * 22.0f / 1800.0f + 113.0f;
        break;
    case 0xC:
        result = arg1 * 90.0f / 1800.0f + 150.0f;
        break;
    case 0x0:
        if (arg1 < 1600.0f && arg3 > 26.0f) {
            result = 0;
        } else {
            result = arg1 * 51.0f / 1800.0f + 134.0f;
        }
        break;
    case 0x7:
        if (arg2 < -1100.0f) {
            result = 0x140;
        } else if (arg3 > 20.0f) {
            result = 0;
        } else {
            result = arg1 * 54.0f / 1800.0f + 167.0f;
        }
        break;
    case 0x41:
        result = 0x89;
        break;
    case 0x3C:
        if (arg2 < -1650.0f || (arg0 > 3495.0f && arg0 < 4578.0f && arg2 < 2960.0f)) {
            result = 0x140;
        } else {
            result = 0;
        }
        break;
    case 0xB: {
        s32 flag = 0;

        if (func_150A29C8(0, 0x18) == 1) {
            if (func_150A29C8(0, 0x2E) == 0) {
                if (arg3 > 0.0f) {
                    result = 0;
                } else {
                    flag = 1;
                }
            } else {
                result = 0;
            }
        } else {
            flag = 1;
        }
        if (flag) {
            if (arg1 < 1218.0f) {
                result = 0x1E;
            } else if (arg1 < 2000.0f) {
                result = 0xA0;
            } else {
                result = 0x140;
            }
        }
    }
        break;
    case 0x13:
        if (D_800C35EA == 1 && (D_800C35E8 == 2 || D_800C35E8 == 1)) {
            result = 0x140;
        } else if (arg1 < 1900.0f) {
            result = 0x10E;
        } else {
            result = 0x140;
        }
        break;
    case 0x1C:
        result = arg1 * 34.0f / 1800.0f + 130.0f;
        break;
    case 0xE:
        result = 0xA5;
        break;
    case 0x39:
        result = 0x54;
        break;
    case 0x2D:
        result = arg1 * 53.0f / 1800.0f + 139.0f;
        break;
    case 0x30:
        result = arg1 * 53.0f / 1800.0f + 139.0f;
        break;
    default:
        result = 0x140;
        break;
    }
    return result;
}
typedef struct Game13D350State {
    u8 pad0[5];
    u8 unk_5;
    u8 unk_6;
    u8 unk_7;
    u8 mode;
    u8 selection;
} Game13D350State;

typedef struct Game13D350Vertex {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Game13D350Vertex;

typedef struct Game13D350Tile {
    s32 image;
    s32 index;
} Game13D350Tile;

s32 func_1510D0EC(s32, s32 *, s32, s32);
s32 func_150A6210(s32, f32, f32, f32, f32, f32, f32);
extern u8 D_1673[];
extern f32 D_800A2F20;
extern u8 D_800DBEAB;
extern u8 D_800DBEAC;
extern void *D_800DBE80;
extern Game13D350State *D_800B0DF0;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15110CFC CURRENT (25218) */
Game13D350Command *func_15110CFC(Game13D350Command *gdl, Game13D350Vertex **vertexBase, s32 textureBase, s32 arg3,
                                 s32 arg4, u32 width, u32 height, u32 tileWidth, u32 tileHeight, f32 x, f32 y, f32 z,
                                 u8 axis, s32 arg13, s32 limit, s32 *vertexCount, s32 *vertexOffset,
                                 Game13D350Tile *tiles, s32 *lastTile, u8 *sizes, u8 *shifts, s16 *offsets,
                                 u8 *lines, u8 *palettes, s32 kind) {
    Game13D350Vertex *base;
    u32 row;
    u32 column;
    s32 last;
    s32 top;
    s32 u;
    s32 v;
    s32 x0;
    s32 y0;
    s32 z0;
    s32 x2;
    s32 y2;
    s32 z2;
    s32 x1;
    s32 y1;
    s32 z1;
    s32 x3;
    s32 y3;
    s32 z3;
    s32 left;
    s32 right;
    s32 image;
    s32 index;
    s32 sScale;
    s32 tScale;
    Game13D350Vertex *vtx;
    Game13D350Tile *entry;
    s32 tile;
    s32 i;
    s32 perRow;
    s32 size;
    s32 columnIndex;
    s32 rowIndex;
    f32 cx;
    f32 cy;
    f32 cz;
    s32 count;
    s32 offset;

    x *= 8.0f;
    y *= 8.0f;
    base = *vertexBase;
    count = *vertexCount;
    z *= 8.0f;
    offset = *vertexOffset;
    last = *lastTile;
    if (axis == 'x') {
        v = y;
        u = z;
    } else if (axis == 'y') {
        v = z;
        u = x;
    } else if (axis == 'z') {
        v = y;
        u = x;
    }
    rowIndex = 0;
    if (kind < 4) {
        if (limit > 0x140) {
            limit = 0x140;
        }
        limit = (s32)(limit * (height / tileHeight) + 0x13F) / 320;
    } else {
        limit = 0x7FFF;
    }
    top = v - (tileHeight * 8);
    for (row = 0; row < height; row += tileHeight) {
        columnIndex = 0;
        left = u;
        for (column = 0; column < width; column += tileWidth) {
            right = left + tileWidth * 8;
            switch (axis) {
            case 'X':
            case 'x':
                x0 = x;
                y0 = top;
                z0 = left;
                x2 = x;
                y2 = top + (tileHeight * 8);
                z2 = right;
                x1 = x;
                y1 = top;
                z1 = right;
                x3 = x;
                y3 = top + (tileHeight * 8);
                z3 = left;
                break;
            case 'Y':
            case 'y':
                x0 = left;
                y0 = y;
                z0 = top;
                x2 = right;
                y2 = y;
                z2 = top + (tileHeight * 8);
                x1 = right;
                y1 = y;
                z1 = top;
                x3 = left;
                y3 = y;
                z3 = top + (tileHeight * 8);
                break;
            case 'Z':
            case 'z':
                x0 = left;
                y0 = top;
                z0 = z;
                x2 = right;
                y2 = top + (tileHeight * 8);
                z2 = z;
                x1 = right;
                y1 = top;
                z1 = z;
                x3 = left;
                y3 = top + (tileHeight * 8);
                z3 = z;
                break;
            }
            cx = (x0 + x2) >> 1;
            cy = (y0 + y2) >> 1;
            cz = (z0 + z2) >> 1;
            if (func_150A6210(arg13, cx, cy, cz, (f32)(tileWidth * 8),
                              (f32)(tileHeight * 8), D_800A2F20) != 0 &&
                (D_800DBEAB != 0 || rowIndex < limit)) {
                perRow = height / tileHeight;
                index = columnIndex * perRow + textureBase + rowIndex;
                if (D_800DBEAC != 0 && D_800B0DF0->selection == 1 && kind == 2 && rowIndex >= 4 && rowIndex < 7 &&
                    columnIndex >= 2 && columnIndex < 4) {
                    index = (s32)&D_1673[columnIndex * 3 + rowIndex - 10];
                }
                image = func_1510D0EC(index, NULL, 3, 0);
                if (D_800DBEAB == 0 || rowIndex < limit) {
                    sScale = (s32)((tileHeight + 0.5f) * 32.0f) & 0xFFFF;
                    tScale = (s32)((tileWidth + 0.5f) * 32.0f) & 0xFFFF;
                    vtx = &base[offset + count];
                    if (axis == 'y' && (column == 0 || column == width - tileWidth)) {
                        x0 -= 3;
                        x3 -= 3;
                        x2 += 3;
                        x1 += 3;
                        z0 -= 3;
                        z2 += 3;
                        z1 -= 3;
                        z3 += 3;
                    }
                    vtx[0].ob[0] = x0;
                    vtx[0].ob[1] = y0;
                    vtx[0].tc[1] = 0x10;
                    vtx[0].tc[0] = 0x10;
                    vtx[0].flag = 0;
                    vtx[0].ob[2] = z0;
                    vtx[1].ob[0] = x1;
                    vtx[1].ob[1] = y1;
                    vtx[1].tc[1] = 0x10;
                    vtx[1].tc[0] = tScale;
                    vtx[1].flag = 0;
                    vtx[1].ob[2] = z1;
                    vtx[2].ob[0] = x2;
                    vtx[2].ob[1] = y2;
                    vtx[2].tc[1] = sScale;
                    vtx[2].tc[0] = tScale;
                    vtx[2].flag = 0;
                    vtx[2].ob[2] = z2;
                    vtx[3].ob[0] = x3;
                    vtx[3].ob[1] = y3;
                    vtx[3].tc[1] = sScale;
                    vtx[3].tc[0] = 0x10;
                    vtx[3].flag = 0;
                    vtx[3].ob[2] = z3;
                    entry = &tiles[count >> 2];
                    count += 4;
                    entry->image = image;
                    entry->index = ((u8 *)D_800DBE80)[columnIndex * perRow + rowIndex + kind * (width / tileWidth) * perRow];
                    if (count == 16) {
                        gSPVertex(gdl++, &base[offset], 16, 0);
                        for (i = 0; i != 4; i++) {
                            entry = &tiles[i];
                            tile = entry->index;
                            gDPPipeSync(gdl++);
                            gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, entry->image);
                            size = ((sizes[tile] + 0x800) >> shifts[tile]) - 1;
                            gDPLoadBlock(gdl++, G_TX_LOADTILE, 0, 0, size, 0);
                            gDPSetTextureImage(gdl++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, offsets[tile] + entry->image);
                            gDPLoadSync(gdl++);
                            gDPLoadTLUTCmd(gdl++, 6, lines[tile]);
                            if (tile != last) {
                                last = tile;
                                gSPTexture(gdl++, 0xFFFF, 0xFFFF, 0, palettes[tile], 2);
                            }
                            gSP1Triangle(gdl++, i * 4 + 2, i * 4, i * 4 + 1, 0);
                            gSP1Triangle(gdl++, i * 4 + 3, i * 4, i * 4 + 2, 0);
                        }
                        count = 0;
                        offset += 16;
                    }
                }
            }
            columnIndex++;
            left = right;
        }
        rowIndex++;
        top -= (tileHeight * 8);
    }
    *vertexCount = count;
    *vertexOffset = offset;
    *vertexBase = base;
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15110CFC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_13D350/func_15110CFC.s")

void func_10004074(s32);
void func_1510D694(s32);
void func_15111858(void);
s32 func_1502B7F0(void **, s32, ...);
extern u8 D_80038080;
extern s32 *D_800891BC[];
extern Game13D350State *D_800B0DF0;
extern void *D_800DBE80;

void func_1511172C(s32 arg0) {
    s32 i;

    if (arg0 == 1) {
        D_800B0DF0->mode = 1;
        if (D_800DBE80 != 0) {
            func_10004074((s32) D_800DBE80);
        }
        func_15111858();
        return;
    }
    if ((arg0 != D_800B0DF0->selection) && (D_800B0DF0->mode == 4)) {
        i = 0;
        if (D_80038080 != 0) {
            do {
                func_1510D694(*D_800891BC[D_800B0DF0->selection] + i);
                i++;
            } while (i != 0x168);
        }
        func_10004074((s32) D_800DBE80);
        D_800B0DF0->selection = (u8) arg0;
        func_1502B7F0(&D_800DBE80, 2, 0xD, D_800B0DF0->selection);
    }
}
/* Call context: func_10003C40: unique active project prototype */
void * func_10003C40(s32, s32, s32, s32);
f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */
extern void *D_800DBE80;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15111858(void) {
    s32 var_s1;
    struct { u16 x, y, z; u8 kind, alpha; } *var_s0;

    D_800DBE80 = func_10003C40(0xFA00, 1, 0, 0);
    var_s0 = D_800DBE80;
    for (var_s1 = 0; var_s1 < 8000; var_s1++) {
        f32 temp_fs0;
        f32 temp_fs1;
        f32 temp_fv1;
        f32 var_fa0;
        s32 temp_ft3;
        union { f32 value; u16 half[2]; } sp78;

        temp_fs1 = (f32) (func_150ADA20() % 36000U) * 0.00017453292f;
        temp_fv1 = (f32) (s32) ((func_150ADA20() % 1584400U) - 0xC1624) * 0.01f;
        if (temp_fv1 >= 0.0f) {
            var_fa0 = 89.0f - sqrtf(temp_fv1);
        } else {
            var_fa0 = sqrtf(-temp_fv1) + -89.0f;
        }
        var_fa0 *= 0.017453292f;
        temp_ft3 = (s32) (func_150AD78C(var_fa0) * 256.0f);
        sp78.value = (f32) temp_ft3;
        var_s0[var_s1].y = sp78.half[0];
        temp_fs0 = sqrtf((f32) (0x10000 - (temp_ft3 * temp_ft3)));
        sp78.value = (f32) (s32) (func_150AD78C(temp_fs1) * temp_fs0);
        var_s0[var_s1].x = sp78.half[0];
        sp78.value = (f32) (s32) (func_150AD780(temp_fs1) * temp_fs0);
        var_s0[var_s1].z = sp78.half[0];
        var_s0[var_s1].alpha = (s8) ((func_150ADA20() % 191U) + 0x40);
        var_s0[var_s1].kind = (s8) (func_150ADA20() % 5U);
    }
}
typedef struct Game13D350Panel {
    u16 unk_0;
    u16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
    s16 unk_C;
    s16 unk_E;
} Game13D350Panel;


typedef struct Game13D350TextureSlot {
    u8 *unk_0;
    s32 unk_4;
} Game13D350TextureSlot;

void func_150A7790(void *, s32);
Game13D350Command *func_15110CFC(Game13D350Command *, Game13D350Vertex **, s32, s32, s32, s32, s32, s32, s32,
                                 f32, f32, f32, u8, f32 *, s32, s32 *, s32 *, Game13D350TextureSlot *, s32 *,
                                 u8 *, u8 *, s16 *, u8 *, u8 *, s32);
extern s32 D_80082FA0;
extern s32 D_800BE9F0;
extern u8 D_800C35E8;
extern u8 D_800BE9C0;
extern s32 D_800DBEB0;
extern s32 D_80089470;
extern Game13D350Vertex *D_800DBE88[][2];
extern Game13D350Panel D_800A2DA0[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15111AF4 */
Game13D350Command *func_15111AF4(Game13D350Command *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5,
                                 f32 arg6, s32 arg7) {
    s32 i;
    s32 end;
    s32 start;
    s32 kind;
    s32 slot;
    Game13D350Panel *panel;
    s32 *textures;
    f32 sp184[16];
    f32 sp144[16];
    Game13D350Vertex *vertices;
    s32 vertexCount;
    s32 vertexBase;
    Game13D350TextureSlot slots[4];
    s32 j;
    s32 lastTile;
    f32 fov;
    u8 color[3];
    u8 sp104[2] = { 1, 4 };
    u8 sp100[2] = { 1, 2 };
    s16 spFC[2] = { 0x800, 0x400 };
    u8 spF8[2] = { 0xFF, 0x0F };
    u8 spF4[2] = { 0, 1 };

    { Game13D350Command *command = arg0++; command->w0 = 0xD7000002; command->w1 = -1; }
    arg0 = func_1501A490(arg0, D_80082FA6, 0, 0, 0, 0);
    arg0 = func_1501A680(arg0);
    if (D_80082FA0 != 1) {
        fov = 80.0f;
    } else {
        fov = 95.0f;
    }
    if (D_800BE9F0 == 0x41) {
        arg5 -= 119.0f;
        if (arg5 < 0.0f) {
            arg5 += 360.0f;
        }
    } else if (D_800BE9F0 == 0x3C ||
               (D_800BE9F0 == 0x13 && D_800C35EA == 1 && (D_800C35E8 == 2 || D_800C35E8 == 1))) {
        arg0 = func_15110544(arg0, (s32)D_800BE628[D_80082FA4].unk_2C, (s32)D_800BE628[D_80082FA4].unk_24, (s32)(D_800BE628[D_80082FA4].unk_30 - 1.0f),
                             (s32)D_800BE628[D_80082FA4].unk_28, 0, 0, 0);
    }
    color[0] = D_800B0DF0->unk_5;
    color[1] = D_800B0DF0->unk_6;
    color[2] = D_800B0DF0->unk_7;
    { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (color[0] + color[1] + color[2] == 0x2FD) {
        { Game13D350Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF279; }
    } else {
        { Game13D350Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(color[0], 24, 8) | _SHIFTL(color[1], 16, 8) | _SHIFTL(color[2], 8, 8) | _SHIFTL(0xFF, 0, 8); }
        { Game13D350Command *command = arg0++; command->w0 = 0xFC129A25; command->w1 = 0xFF37FFFF; }
    }
    { Game13D350Command *command = arg0++; command->w0 = 0xEF08AC0F; command->w1 = 0x0F0A4004; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5500000; command->w1 = 0x07000000; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5481000; command->w1 = 0x00080200; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000F407C; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5400800; command->w1 = 0x01080200; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x010F407C; }
    { Game13D350Command *command = arg0++; command->w0 = 0xF5000100; command->w1 = 0x06000000; }
    func_151102CC(sp184, arg4, arg5, arg6);
    func_150A7A48(sp184, D_800BE628[D_80082FA4].payload, sp144);
    func_150A7790(sp144, ((D_80082FA4 * 2 + D_800BE9C0) << 6) + D_800DBEB0);
    { Game13D350Command *command = arg0++; command->w0 = 0xDA380007; command->w1 = ((D_80082FA4 * 2 + D_800BE9C0) << 6) + D_800DBEB0; }
    { Game13D350Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)&D_80089470; }
    { Game13D350Command *command = arg0++; command->w0 = 0xDB0E0000; command->w1 = D_800BE628[D_80082FA4].unk_B8; }
    textures = D_800891BC[D_800B0DF0->selection];
    vertexCount = 0;
    vertexBase = 0;
    vertices = D_800DBE88[D_80082FA4][D_800BE9C0];
    lastTile = -1;
    if (arg7 < 0) {
        arg7 = 0;
    }
    end = (D_800BE9F0 == 0xC) ? 6 : 5;
    start = (D_800BE9F0 != 0x19) ? 0 : 4;
    for (i = start; i < end; i++) {
        switch (i) {
            case 0:
                if ((arg5 <= 180.0f && fov < arg5) || (180.0f < arg5 && arg5 < 360.0f - fov)) {
                    continue;
                }
                break;
            case 1:
                if (270.0f + fov < arg5 || arg5 < 270.0f - fov) {
                    continue;
                }
                break;
            case 2:
                if (180.0f + fov < arg5 || arg5 < 180.0f - fov) {
                    continue;
                }
                break;
            case 3:
                if (90.0f + fov < arg5 || arg5 < 90.0f - fov) {
                    continue;
                }
                break;
            case 4:
                if (-90.0f + fov < arg4 || arg4 < -90.0f - fov) {
                    continue;
                }
                break;
            case 5:
                if (90.0f + fov < arg4 || arg4 < 90.0f - fov || arg7 < 300) {
                    continue;
                }
                break;
        }
        panel = &D_800A2DA0[i];
        if (panel->unk_A == panel->unk_4) {
            kind = 0x78;
        } else if (panel->unk_C == panel->unk_6) {
            kind = 0x79;
        } else {
            kind = 0x7A;
        }
        slot = (i == 5) ? 0 : i;
        arg0 = func_15110CFC(arg0, &vertices, textures[slot], 0, 2, panel->unk_0, panel->unk_2, 0x3C, 0x1E,
                             panel->unk_4, panel->unk_6, panel->unk_8, kind, sp184, arg7, &vertexCount,
                             &vertexBase, slots, &lastTile, sp104, sp100, spFC, spF8, spF4, slot);
    }
    if (vertexCount != 0) {
        { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0x01, 24, 8) | _SHIFTL(vertexCount, 12, 8) | _SHIFTL(vertexCount, 1, 7); command->w1 = (u32)&vertices[vertexBase]; }
        for (j = 0; j < vertexCount; j += 4) {
            s32 tile = slots[j >> 2].unk_4;

            { Game13D350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = (u32)slots[j >> 2].unk_0; }
            { Game13D350Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = 0x077FF000; }
            { Game13D350Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = (u32)(slots[j >> 2].unk_0 + spFC[tile]); }
            { Game13D350Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = 0xF0000000; command->w1 = _SHIFTL(6, 24, 3) | _SHIFTL(spF8[tile], 14, 10); }
            if (tile != lastTile) {
                lastTile = tile;
                { Game13D350Command *command = arg0++; command->w0 = _SHIFTL(0xD7, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 11, 3) | _SHIFTL(spF4[tile], 8, 3) | _SHIFTL(1, 1, 7); command->w1 = -1; }
            }
            { Game13D350Command *command = arg0++; command->w0 = ((((j + 2) * 2) & 0xFF) << 16) | (((j * 2) & 0xFF) << 8) | (((j + 1) * 2) & 0xFF) | 0x05000000; command->w1 = 0; }
            { Game13D350Command *command = arg0++; command->w0 = ((((j + 3) * 2) & 0xFF) << 16) | (((j * 2) & 0xFF) << 8) | (((j + 2) * 2) & 0xFF) | 0x05000000; command->w1 = 0; }
        }
    }
    return arg0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15111AF4 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_13D350/func_15111AF4.s")

struct Game13D350Command *func_15111AF4(struct Game13D350Command *, f32, f32, f32, f32, f32, f32, s32);
void func_150F9AB0(void *, s32, s32, s32, f32, f32, f32);

/*
 * This unit's .data section, 0x80089130-0x800891FE plus end-of-object padding
 * to 0x80089200 (partial: the start is fixed by the pointer table, the
 * unreferenced values at 0x80089200 stay outside). game_2DF70 and game_215960
 * also read D_800891BC. The five small arrays at 0x800891EC are copied whole
 * into func_15111AF4's frame, like local initializers; they are file-scope
 * definitions until that function is matched.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80089130[7][5] = {
    { 0x17E1, 0x1829, 0x1799, 0x1871, 0x18B9 },
    { 0x1679, 0x16C1, 0x162B, 0x1709, 0x1751 },
    { 0x1CCB, 0x1D13, 0x1C83, 0x1D5B, 0x1DA3 },
    { 0x1949, 0x1991, 0x1901, 0x19D9, 0x1A21 },
    { 0x147B, 0x150B, 0x12CB, 0x159B, 0x15E3 },
    { 0x135B, 0x13A3, 0x1313, 0x13EB, 0x1433 },
    { 0x1AB1, 0x1AF9, 0x1A69, 0x1B41, 0x1B89 },
};
s32 *D_800891BC[] = {
    D_80089130[0], D_80089130[1], D_80089130[2], D_80089130[3],
    D_80089130[4], D_80089130[6], D_80089130[5],
};
Game13D350ViewDraw D_800891D8[] = {
    (Game13D350ViewDraw)func_151103C8,
    (Game13D350ViewDraw)func_150F9AB0,
    (Game13D350ViewDraw)func_150D1810,
    (Game13D350ViewDraw)func_15110600,
    func_15111AF4,
};
u8 D_800891EC[2] = { 1, 4 };
u8 D_800891F0[2] = { 1, 2 };
u8 D_800891F4[4] = { 8, 0, 4, 0 };
u8 D_800891F8[2] = { 0xFF, 0x0F };
u8 D_800891FC[2] = { 0, 1 };
