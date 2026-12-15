#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_2DF70.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_2DF70.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150028BC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    s32 w0;
    s32 w1;
} ConkerGfx;

extern signed char D_800D9E64;
extern s8 *D_800B0DE0;
s32 func_150027F8();

void func_15000AC0(void) {
    D_800D9E64 = 0;
}

typedef struct Game2DF70State {
    u8 unk_0[5];
    u8 color[3];
    u8 mode;
    u8 selection;
} Game2DF70State;
typedef struct Game2DF70Vertex {
    s16 position[3];
    u16 flag;
    s16 texcoord[2];
    u8 color[4];
} Game2DF70Vertex;
typedef struct Game2DF70Config {
    u8 unk_0[0x14];
    u8 unk_14;
} Game2DF70Config;

s32 func_10003C40(s32, s32, s32, s32);
s32 func_1510D0EC(s32, s32 *, s32, s32);
void func_15111858(void);
s32 func_1502B7F0(void **, s32, ...);
extern u8 D_800BE616;
extern s32 D_80082FA0;
extern s32 D_800BE9F0;
extern u8 D_80038080;
extern s32 *D_800891BC[];
extern Game2DF70Config *D_800D2E4C;
extern Game2DF70State *D_800B0DF0;
extern void *D_800DBE80;
extern Game2DF70Vertex *D_800DBE88[][2];
extern u8 D_800DBEA8[];
extern u8 D_800DBEAB;
extern u8 D_800DBEAC;
extern u8 *D_800DBEB0;

void func_15000AD0(s32 arg0) {
    s32 mode;
    s32 i;
    s32 k;
    s32 start;
    s32 end;
    s32 from[3];
    s32 to[3];
    s32 cur[3];
    u32 color;
    u32 *table;
    s32 count;

    D_800DBEA8[0] = D_800B0DF0->color[0];
    D_800DBEA8[1] = D_800B0DF0->color[1];
    D_800DBEA8[2] = D_800B0DF0->color[2];
    if (D_800BE616 != 0 && D_800B0DF0->mode == 4) {
        D_800B0DF0->mode = 2;
    }
    mode = D_800B0DF0->mode;
    if (mode == 4) {
        if (D_80082FA0 != 1) {
            count = 0x130;
        } else {
            count = 0x1C0;
        }
        for (i = 0; i <= D_80082FA0; i++) {
            D_800DBE88[i][0] = (Game2DF70Vertex *) func_10003C40(count * 32, 1, 2, 0);
            D_800DBE88[i][1] = D_800DBE88[i][0] + count;
        }
        func_1502B7F0(&D_800DBE80, 2, 0xD, D_800B0DF0->selection);
        if (D_80038080 != 0) {
            for (i = 0; i < 0x168; i++) {
                func_1510D0EC(*D_800891BC[D_800B0DF0->selection] + i, NULL, 0x3F, 0);
            }
        }
        D_800DBEB0 = (u8 *) func_10003C40((D_80082FA0 + 1) * 0x80, 1, 2, 0);
        if (D_800BE9F0 == 0x3C) {
            D_800DBEAB = 1;
        } else {
            D_800DBEAB = 0;
        }
    } else if (mode == 2) {
        D_800DBE80 = (void *) func_10003C40(0x1000, 1, 1, 0);
        table = D_800DBE80;
        switch (D_800BE9F0) {
            case 0:
            case 41:
            case 45:
            case 48:
                from[0] = 0;
                from[1] = 0;
                from[2] = 0xBF;
                end = 0xA7;
                to[0] = 0xD0;
                to[1] = 0xD5;
                to[2] = 0xFF;
                break;
            case 43:
                from[0] = 0;
                from[1] = 0;
                from[2] = 0;
                end = 0x85;
                to[0] = 0;
                to[1] = 0;
                to[2] = 0x5D;
                break;
            case 36:
                from[0] = 0;
                from[1] = 0;
                from[2] = 0;
                end = 0x7B;
                to[0] = 0;
                to[1] = 0;
                to[2] = 0x1F;
                break;
            default:
                from[0] = 0;
                from[1] = 0x67;
                from[2] = 0x38;
                end = 0x23;
                to[0] = 0xC8;
                to[1] = 0xD5;
                to[2] = 0x2E;
                break;
        }
        for (i = 0; i < end; i++) {
            for (k = 0; k < 3; k++) {
                cur[k] = ((to[k] - from[k]) * i) / end + from[k];
            }
            color = (cur[0] << 24) | (cur[1] << 16) | (cur[2] << 8);
            table[i * 4 + 3] = color;
            table[i * 4 + 2] = color;
            table[i * 4 + 1] = color;
            table[i * 4] = color;
        }
        switch (D_800BE9F0) {
            case 0:
            case 41:
            case 45:
            case 48:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xB1;
                to[0] = 0x12;
                to[1] = 0x4E;
                to[2] = 0x19;
                break;
            case 43:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0x9C;
                to[0] = 0x1C;
                to[1] = 0x15;
                to[2] = 0x93;
                break;
            case 36:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xA2;
                to[0] = 3;
                to[1] = 0x1C;
                to[2] = 0x36;
                break;
            default:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0x63;
                to[0] = 0xFF;
                to[1] = 0x3E;
                to[2] = 0x12;
                break;
        }
        for (i = start; i < end; i++) {
            for (k = 0; k < 3; k++) {
                cur[k] = ((to[k] - from[k]) * (i - start)) / (end - start) + from[k];
            }
            color = (cur[0] << 24) | (cur[1] << 16) | (cur[2] << 8);
            table[i * 4 + 3] = color;
            table[i * 4 + 2] = color;
            table[i * 4 + 1] = color;
            table[i * 4] = color;
        }
        switch (D_800BE9F0) {
            case 0:
            case 41:
            case 45:
            case 48:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xDD;
                to[0] = 0;
                to[1] = 0xC7;
                to[2] = 0;
                break;
            case 43:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xB4;
                to[0] = 0xA;
                to[1] = 0x22;
                to[2] = 0xFF;
                break;
            case 36:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xB7;
                to[0] = 0x21;
                to[1] = 0x24;
                to[2] = 0x31;
                break;
            default:
                from[0] = to[0];
                from[1] = to[1];
                from[2] = to[2];
                start = end;
                end = 0xC8;
                to[0] = 0;
                to[1] = 0;
                to[2] = 0;
                break;
        }
        for (i = start; i < end; i++) {
            for (k = 0; k < 3; k++) {
                cur[k] = ((to[k] - from[k]) * (i - start)) / (end - start) + from[k];
            }
            color = (cur[0] << 24) | (cur[1] << 16) | (cur[2] << 8);
            table[i * 4 + 3] = color;
            table[i * 4 + 2] = color;
            table[i * 4 + 1] = color;
            table[i * 4] = color;
        }
        for (i = end; i < 0x100; i++) {
            for (k = 0; k < 3; k++) {
                cur[k] = to[k];
            }
            color = (cur[0] << 24) | (cur[1] << 16) | (cur[2] << 8);
            table[i * 4 + 3] = color;
            table[i * 4 + 2] = color;
            table[i * 4 + 1] = color;
            table[i * 4] = color;
        }
        D_800DBEB0 = (u8 *) func_10003C40((D_80082FA0 + 1) * 0x80, 1, 1, 0);
        for (i = 0; i <= D_80082FA0; i++) {
            D_800DBE88[i][0] = (Game2DF70Vertex *) func_10003C40(8 * sizeof(Game2DF70Vertex), 1, 1, 0);
            D_800DBE88[i][1] = D_800DBE88[i][0] + 4;
            for (k = 0; k < 2; k++) {
                D_800DBE88[i][k][0].position[0] = -0x6D6;
                D_800DBE88[i][k][0].position[1] = 0x6D6;
                D_800DBE88[i][k][0].position[2] = -1000;
                D_800DBE88[i][k][0].flag = 0;
                D_800DBE88[i][k][0].texcoord[0] = 0x2000;
                D_800DBE88[i][k][1].position[0] = 0x6D6;
                D_800DBE88[i][k][1].position[1] = 0x6D6;
                D_800DBE88[i][k][1].position[2] = -1000;
                D_800DBE88[i][k][1].flag = 0;
                D_800DBE88[i][k][1].texcoord[0] = 0x2000;
                D_800DBE88[i][k][2].position[0] = 0x6D6;
                D_800DBE88[i][k][2].position[1] = -0x6D6;
                D_800DBE88[i][k][2].position[2] = -1000;
                D_800DBE88[i][k][2].flag = 0;
                D_800DBE88[i][k][2].texcoord[0] = 0x2000;
                D_800DBE88[i][k][3].position[0] = -0x6D6;
                D_800DBE88[i][k][3].position[1] = -0x6D6;
                D_800DBE88[i][k][3].position[2] = -1000;
                D_800DBE88[i][k][3].flag = 0;
                D_800DBE88[i][k][3].texcoord[0] = 0x2000;
            }
        }
    } else if (mode == 1) {
        func_15111858();
    }
    if (D_800D2E4C->unk_14 & 1) {
        D_800DBEAC = 1;
    } else {
        D_800DBEAC = 0;
    }
}
extern s32 D_800DBE38;
extern s16 *(*D_800DBE3C)[3];
extern s16 (*D_800DBE40)[4];
extern s16 (*D_800DBE44)[2];
extern u8 D_800DBE63;
extern u32 D_800D2C28[];
extern u8 D_800D2C68;

void func_15001460(s8 *arg0) {
    s32 i;
    s32 n;
    s32 t;
    s32 j;
    s32 k;
    s32 count;
    s32 v;
    s8 *cmd;
    u32 addr;
    s16 *verts[32];
    s32 op;
    s16 tri[4][3];
    s16 num;
    s16 min[3];
    s16 first;
    s16 max[3];

    if (arg0 == NULL) {
        return;
    }
    n = D_800DBE38;
    for (i = 0; arg0[i << 3] != -0x21; i++) {
        cmd = arg0 + (i << 3);
        count = 0;
        op = *cmd;
        if ((op >> 4) == 1) {
            tri[0][0] = (((u32 *)cmd)[1] >> 25) & 0x1F;
            tri[0][1] = (((u32 *)cmd)[1] >> 20) & 0x1F;
            tri[0][2] = (((u32 *)cmd)[1] >> 15) & 0x1F;
            tri[1][0] = (((u32 *)cmd)[1] >> 10) & 0x1F;
            tri[1][1] = (((u32 *)cmd)[1] >> 5) & 0x1F;
            tri[1][2] = ((u32 *)cmd)[1] & 0x1F;
            tri[2][0] = (((u32 *)cmd)[0] >> 10) & 0x1F;
            tri[2][1] = (((u32 *)cmd)[0] >> 5) & 0x1F;
            tri[2][2] = ((u32 *)cmd)[0] & 0x1F;
            tri[3][0] = (((u32 *)cmd)[0] >> 23) & 0x1F;
            tri[3][1] = (((u32 *)cmd)[0] >> 18) & 0x1F;
            tri[3][2] = ((((u32 *)cmd)[0] >> 13) & 0x1C) | ((((u32 *)cmd)[1] >> 30) & 3);
            count = 4;
        } else if (op == 6) {
            tri[0][0] = (((u32 *)cmd)[0] >> 17) & 0x1F;
            tri[0][1] = (((u32 *)cmd)[0] >> 9) & 0x1F;
            tri[0][2] = (((u32 *)cmd)[0] >> 1) & 0x1F;
            tri[1][0] = (((u32 *)cmd)[1] >> 17) & 0x1F;
            tri[1][1] = (((u32 *)cmd)[1] >> 9) & 0x1F;
            tri[1][2] = (((u32 *)cmd)[1] >> 1) & 0x1F;
            count = 2;
        } else if (op == 1) {
            addr = ((u32 *)cmd)[1];
            if ((addr >> 24) & 0xF) {
                addr = D_800D2C28[(addr >> 24) & 0xF] + addr - (D_800D2C68 << 24);
            }
            num = (((s32 *)cmd)[0] >> 12) & 0xFF;
            first = (((s32 *)cmd)[0] >> 1) & 0x7F;
            first -= num;
            for (v = first; v < num; v++) {
                verts[v] = (s16 *)addr;
                addr += 16;
            }
        } else if (op == 5) {
            for (k = 0; k < 3; k++) {
                tri[0][k] = ((u8 *)cmd)[k + 1] >> 1;
            }
            count = 1;
        }
        for (t = 0; t < count; t++) {
            if ((u32)verts[0] > 0x100000) {
                for (j = 0; j < 3; j++) {
                    if (D_800DBE63 == 0) {
                        min[j] = max[j] = verts[tri[t][0]][j];
                        for (k = 1; k < 3; k++) {
                            if (verts[tri[t][k]][j] < min[j]) {
                                min[j] = verts[tri[t][k]][j];
                            } else if (max[j] < verts[tri[t][k]][j]) {
                                max[j] = verts[tri[t][k]][j];
                            }
                            if (verts[tri[t][k]][j] < min[j]) {
                                min[j] = verts[tri[t][k]][j];
                            } else if (max[j] < verts[tri[t][k]][j]) {
                                max[j] = verts[tri[t][k]][j];
                            }
                        }
                    } else {
                        min[j] = -0x8000;
                        max[j] = 0x7FFF;
                    }
                }
            }
            for (j = 0; j < 3; j++) {
                D_800DBE3C[n][j] = verts[tri[t][j]];
            }
            D_800DBE40[n][0] = min[0];
            D_800DBE40[n][2] = max[0];
            D_800DBE40[n][1] = min[2];
            D_800DBE40[n][3] = max[2];
            D_800DBE44[n][0] = min[1];
            D_800DBE44[n][1] = max[1];
            n++;
        }
    }
    D_800DBE38 = n;
}
extern s32 D_800B0DE4;
extern s32 D_800BE9F0;
extern s32 D_800DBE18[];
extern s32 D_800DBE1C[3];
extern s32 D_800DBE20;
extern s32 D_800DBE24;
extern s32 D_800B0DC0[];
extern s32 D_800B0DC4;
extern s32 D_800B0DC8;
extern s32 D_80091C04[];
s32 func_10003C40(s32, s32, s32, s32);

void func_15001970(void) {
    s32 temp_v0;
    s32 sp18;
    s32 base;

    D_800B0DE4 = 0;
    D_800DBE63 = 0;
    D_800DBE18[0] = 0;
    D_800DBE1C[0] = 0;
    D_800DBE20 = 0;
    sp18 = D_80091C04[D_800BE9F0];
    D_800DBE24 = 0;
    temp_v0 = func_10003C40(sp18, 1, 0, 0);
    D_800B0DC0[0] = temp_v0;
    base = D_800B0DC0[0];
    D_800B0DC8 = sp18 + base;
    D_800B0DC4 = temp_v0;
}
extern s32 D_80000308;
extern s32 D_800B0DCC;
extern s32 D_800B0DD0;
extern s32 D_800B0DDC;
extern s16 D_800DBE30;
extern s16 D_800DBE32;
extern s16 D_800DBE34;
extern s16 D_800DBE36;
extern s32 D_80091AF0[];
void func_10023720(void);
void func_10023764(void);
s32 func_10003C40(s32, s32, s32, s32);

void func_15001A08(void) {
    s32 size;
    u32 stat;
    u32 check;

    size = D_80091AF0[D_800BE9F0];
    func_10023720();
    stat = *(volatile u32 *)0xA4600010;
    while (stat & 3) {
        stat = *(volatile u32 *)0xA4600010;
    }
    check = *(volatile u32 *)(((u32)D_80000308 | 0xB0000D24) | 0xA0000000);
    func_10023764();
    if (check != 0x98CCE31A) {
        size *= 2;
    }
    D_800B0DDC = func_10003C40(size, 1, 0, 0);
    D_800B0DE0 = (s8 *)D_800B0DDC;
    D_800B0DCC = 0;
    D_800B0DD0 = 0;
    D_800DBE30 = 0;
    D_800DBE32 = 0;
    D_800DBE34 = 0;
    D_800DBE36 = 0;
}

/* End marker for func_150AEB9C's checksum over func_15001A08. */
void func_15001B08(void) {
}
extern s32 D_800B0DCC;

s16 *func_15001B10(void) {
    s16 *temp_v0;

    D_800B0DE0 = (s8 *)(((s32)D_800B0DE0 + 3) & ~3);
    temp_v0 = (s16 *)D_800B0DE0;
    D_800B0DCC += 1;
    *(s16 *)((u8 *)temp_v0 + 0xC) = 0;
    *(s16 *)((u8 *)temp_v0 + 4) = 0;
    D_800B0DE0 += 0xE;
    return temp_v0;
}
void func_15001B5C(u8 arg0) {
    *D_800B0DE0 = arg0;
    D_800B0DE0 += 1;
}
void func_15001B8C(u16 arg0) {
    s32 value;
    u16 low;

    value = arg0 & 0xFFFF;
    *D_800B0DE0 = value >> 8;
    low = value;
    *(D_800B0DE0 + 1) = low;
    D_800B0DE0 += 2;
}
void func_1510F800();
void *func_15001DE0(s32, s32, s32, s32, s32, s16 *);
void func_15002560(void *, void *);
void func_10004074(s32);
extern s32 D_800DBE4C;
extern void *D_800DBE08[];
extern s32 D_800B0DD4;
extern u16 D_800B0DD8;

void func_15001BC8(s32 arg0, s16 *arg1, s16 *arg2) {
    s16 *sp20;
    s16 *temp_v0;
    s16 *var_a0;
    s32 var_v1;
    void *temp_v0_2;

    func_1510F800(arg0);
    D_800B0DD8 = 0xA;
    D_800B0DD4 = 0x200;
    temp_v0 = (s16 *)func_10003C40((D_800DBE4C + 1) << 1, 1, 0, 0);
    var_v1 = 0;
    temp_v0[0] = (s16)D_800DBE4C;
    if (D_800DBE4C > 0) {
        var_a0 = temp_v0;
        do {
            var_a0[1] = (s16)var_v1;
            var_v1 += 1;
            var_a0 += 1;
        } while (var_v1 < D_800DBE4C);
    }
    sp20 = temp_v0;
    temp_v0_2 = func_15001DE0(0, 0, 0x8000, 0x8000, 0, temp_v0);
    D_800DBE08[arg0] = temp_v0_2;
    func_15002560(temp_v0_2, (void *)0);
    func_10004074((s32)sp20);
    if (arg1 != (s16 *)0) {
        *arg1 = (s16)D_800B0DCC;
    }
    if (arg2 != (s16 *)0) {
        *arg2 = (s16)D_800B0DD0;
    }
}
s16 *func_15001B10(void);
void func_15002008(s32, s32, s32, s32, s16 *);

void func_15001CEC(s32 arg0) {
    s16 *sp20;
    s16 *temp_v0;
    s16 *var_a0;
    s32 var_v1;

    func_1510F800(arg0);
    temp_v0 = func_15001B10();
    D_800DBE08[arg0] = temp_v0;
    temp_v0[0] = -0x8000;
    temp_v0[1] = 0x7FFF;
    temp_v0[2] = 0;
    ((u16 *)temp_v0)[3] = 0x8000;
    temp_v0[4] = 0;
    temp_v0[5] = 0;
    temp_v0[6] = 0;
    temp_v0 = (s16 *)func_10003C40((D_800DBE4C + 1) << 1, 1, 0, 0);
    var_v1 = 0;
    temp_v0[0] = (s16)D_800DBE4C;
    if (D_800DBE4C > 0) {
        var_a0 = temp_v0;
        do {
            var_a0[1] = (s16)var_v1;
            var_v1 += 1;
            var_a0 += 1;
        } while (var_v1 < D_800DBE4C);
    }
    sp20 = temp_v0;
    func_15002008(-0x8000, 0x8000, -0x8000, 0x8000, temp_v0);
    func_10004074((s32)sp20);
}
s32 func_15002248(s32, s32, s32, s32, s32 *, s32 *, s16 *, s16 **); /* extern */

void *func_15001DE0(s32 x, s32 y, s32 w, s32 h, s32 arg4, s16 *list) {
    s32 left;
    s32 right;
    s32 top;
    s32 bottom;
    s32 count;
    s32 flags;
    s32 minCount;
    s32 minSize;
    s16 *node;
    s16 *child0;
    s16 *child1;
    s16 *child2;
    s16 *child3;
    s16 *sub;

    minCount = (u16)D_800B0DD8;
    minSize = D_800B0DD4;
    left = x - w;
    right = x + w;
    top = y - h;
    bottom = y + h;
    if (func_15002248(left, right, top, bottom, &count, &flags, list, &sub) < minCount || w < minSize) {
        node = func_15001B10();
        D_800B0DD0++;
        node[0] = count;
        node[1] = flags;
        node[3] = w;
        node[4] = x;
        node[5] = y;
        node[2] = 0;
        node[6] = 0;
        func_15002008(left, right, top, bottom, sub);
    } else {
        node = func_15001B10();
        node[0] = count;
        node[1] = flags;
        node[3] = w;
        node[4] = x;
        node[5] = y;
        node[2] = 0;
        child0 = func_15001DE0(x - (w >> 1), y - (h >> 1), (w >> 1), (h >> 1), 0, sub);
        node[6] = (u8 *)child0 - (u8 *)node;
        child1 = func_15001DE0(x - (w >> 1), y + (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child0[2] = (u8 *)child1 - (u8 *)child0;
        child2 = func_15001DE0(x + (w >> 1), y - (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child1[2] = (u8 *)child2 - (u8 *)child1;
        child3 = func_15001DE0(x + (w >> 1), y + (h >> 1), (w >> 1), (h >> 1), 0, sub);
        child2[2] = (u8 *)child3 - (u8 *)child2;
    }
    func_10004074((s32)sub);
    return node;
}

typedef struct Game76710CallArgs {
    s32 words[9];
} Game76710CallArgs;

s32 func_15049260(Game76710CallArgs);
void func_150492CC(f32, f32, f32);

void func_15002008(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s16 *arg4) {
    s32 i;
    s32 count;
    s32 index;
    s32 previous;
    s32 delta;
    s32 j;
    s16 **src;
    Vec3f tri[3];

    previous = -1;
    count = (u16)arg4[0];
    func_150492CC((f32)(arg1 - arg0), 32000.0f, (f32)(arg3 - arg2));
    for (i = 1; i <= count; i++) {
        index = (u16)arg4[i];
        src = (s16 **)((u8 *)D_800DBE3C + index * 12);
        for (j = 0; j < 3; j++) {
            if ((u32)src[j] > 0x80000000U) {
                tri[j].x = src[j][0] - (arg0 + arg1) / 2;
                tri[j].y = src[j][1];
                tri[j].z = src[j][2] - (arg2 + arg3) / 2;
            } else {
                tri[j].x = 0.0f;
                tri[j].y = 0.0f;
                tri[j].z = 0.0f;
            }
        }
        if (func_15049260(*(Game76710CallArgs *)tri) == 0) {
            delta = index - previous;
            if (previous == -1) {
                func_15001B8C(index | 0x8000);
            } else if (delta < 0x80) {
                func_15001B5C(delta);
            } else {
                func_15001B8C(index | 0x8000);
            }
            previous = index;
        }
    }
    func_15001B5C(0);
}

extern s32 D_80082FA0;

s32 func_15002248(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4, s32 *arg5, s16 *arg6, s16 **arg7) {
    s32 i;
    s32 j;
    s32 count;
    s32 total;
    s32 index;
    s16 *output;
    s32 lowMask;
    s32 highMask;
    s32 initialized;
    s32 bound;
    // RULE-EXCEPTION: frame, the reference frame is 0xC8 and keeps one named home the code never
    // touches; without this local the frame is 0xC0 (201). An unused local here also scores 0.
    s32 rejected;
    s16 **src;
    Vec3f tri[3];

    lowMask = (1 << (D_80082FA0 + 1)) - 1;
    highMask = -(1 << (D_80082FA0 + 1));
    func_150492CC((f32)(arg1 - arg0), 32000.0f, (f32)(arg3 - arg2));
    count = 0;
    total = (u16)arg6[0] + 1;
    output = (s16 *)func_10003C40(total * 2, 1, 0, 0);
    *arg7 = output;
    *arg4 = 0;
    *arg5 = 0;
    initialized = 0;
    for (i = 1; i < total; i++) {
        index = (u16)arg6[i];
        src = (s16 **)((u8 *)D_800DBE3C + index * 12);
        for (j = 0; j < 3; j++) {
            if ((u32)src[j] > 0x80000000U) {
                tri[j].x = src[j][0] - ((arg0 + arg1) >> 1);
                tri[j].y = src[j][1];
                tri[j].z = src[j][2] - ((arg2 + arg3) >> 1);
            } else {
                tri[j].x = 0.0f;
                tri[j].y = 0.0f;
                tri[j].z = 0.0f;
            }
        }
        rejected = func_15049260(*(Game76710CallArgs *)tri);
        if (rejected == 0) {
            count++;
            output[count] = index;
            if (initialized) {
                // RULE-EXCEPTION: reuse, bound holds the minimum and then the maximum; two separate
                // locals in place of bound and rejected score 70 (0x15002478 `sll $v1,$s6,2` takes
                // $v0 and the minimum moves to $a0).
                bound = (D_800DBE44[index][0] - lowMask) & highMask;
                if (bound < *arg4) {
                    *arg4 = bound;
                }
                bound = ((D_800DBE44[index][1] + lowMask) & highMask) + lowMask;
                if (*arg5 < bound) {
                    *arg5 = bound;
                }
            } else {
                initialized = 1;
                *arg4 = (D_800DBE44[index][0] - lowMask) & highMask;
                *arg5 = ((D_800DBE44[index][1] + lowMask) & highMask) + lowMask;
            }
        }
    }
    output[0] = count;
    return count;
}
void func_15002560(void *arg0, void *arg1) {
    s32 var_v0;
    u8 *temp_s0;
    u8 *var_s1;

loop_1:
    if (arg0 != 0) {
        if (*(s16 *)((u8 *)arg0 + 4) == 0) {
            var_v0 = arg1 != 0 ? (u8 *)arg1 - (u8 *)arg0 : 0;
            *(s16 *)((u8 *)arg0 + 4) = var_v0;
        }
        var_v0 = *(s16 *)((u8 *)arg0 + 0xC);
        if (var_v0 != 0) {
            var_s1 = (u8 *)arg0 + var_v0;
            if (*(s16 *)((u8 *)var_s1 + 4) != 0) {
                do {
                    temp_s0 = var_s1;
                    temp_s0 += *(s16 *)((u8 *)var_s1 + 4);
                    func_15002560(var_s1, temp_s0);
                    var_s1 = temp_s0;
                } while (*(s16 *)((u8 *)temp_s0 + 4) != 0);
            }
            arg0 = var_s1;
            goto loop_1;
        }
    }
}
extern s32 D_800BE5D0;
extern s16 D_800DBE2A;
extern s16 D_800DBE2C;
extern s16 D_800DBE28;
s32 func_1502B5C8(u32 *, s32, ...);
void func_150183D0(s16, s32, s32, s32);

void func_150025FC(void) {
    s32 temp_v0;
    s32 sp20;
    s32 sp1C;
    s32 temp_a3;

    sp20 = (s32)D_800DBE2C;
    temp_v0 = D_800DBE2A;
    D_800DBE28 = (s16)((((temp_v0 + 7) / 8) + 0xF) & 0xFFF0);
    sp1C = func_1502B5C8(0, 2, 5, D_800BE9F0 * 2);
    temp_a3 = func_1502B5C8(0, 2, 5, (D_800BE9F0 * 2) + 1);
    if (sp1C == 0) {
        D_800BE5D0 = 0;
        return;
    }
    func_150183D0(D_800DBE28, sp20, sp1C, temp_a3);
    func_10004074(temp_a3);
}
extern s32 D_800DBE38;
extern s32 D_800B0DE4;
extern s32 D_800DBE18[];
extern s32 D_800DBE1C[3];
extern s32 D_800DBE4C;

void func_150026C4(s32 arg0) {
    D_800DBE38 = 0;
    func_1510F800(arg0);
}
void func_150026E8(s32 arg0) {
    D_800DBE18[arg0] = D_800DBE38;
    D_800DBE4C = D_800DBE38;
    D_800B0DE4 += D_800DBE38;
}
void func_15002724(s32 arg0) {
    D_800DBE38 += func_150027F8(arg0);
}
extern s32 D_800DBDD8[];
extern s32 D_800DBDE8[];
extern s32 D_800DBDF8[];
extern s32 D_800DBE50;

void func_15002754(void) {
    D_800B0DC0[0] = (D_800B0DC0[0] + 3) & ~3;
    D_800DBDD8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += D_800DBE38 * 12;
    D_800DBDE8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += D_800DBE38 * 8;
    D_800DBDF8[D_800DBE50] = D_800B0DC0[0];
    D_800B0DC0[0] += D_800DBE38 * 4;
    func_1510F800(D_800DBE50);
    D_800DBE38 = 0;
}
s32 func_150027F8(ConkerGfx *arg0) {
    s32 var_v0;
    s32 ret;
    s32 i;

    if (arg0 == 0) {
        return 0;
    }

    var_v0 = 0;
    ret = 0;
    for (i = *(s8 *)arg0; i != -0x21; i = *(s8 *)&arg0[var_v0]) {
        if ((i >> 4) == 1) {
            ret += 4;
        } else if (i == 6) {
            ret += 2;
        } else if (i == 5) {
            ret += 1;
        }
        var_v0 += 1;
    }
    return ret;
}

s32 func_15002878(void) {
    s32 value;
    s32 maximum;
    s32 i;

    maximum = D_800DBE18[0];
    i = 0;
    do {
        value = D_800DBE1C[i];
        if (maximum < value) {
            maximum = value;
        }
        i++;
    } while ((void *)&D_800DBE28 != (void *)&D_800DBE1C[i]);
    return maximum;
}

typedef struct Game2DF70Batch {
    u32 vertices;
    s32 count;
    u32 matrix;
} Game2DF70Batch;

typedef struct Game2DF70Tri {
    s32 vertex[3];
} Game2DF70Tri;

extern ConkerGfx **D_800C4488[];
extern u16 D_800C5918[];
extern Game2DF70Batch *D_800C5C08[];
extern u16 D_800C5EF8[];
extern Game2DF70Tri *D_800C6070[];
extern s32 D_800D19A0[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150028BC CURRENT (32) */
s32 func_150028BC(s32 arg0) {
    s32 j;
    s32 k;
    s32 n;
    s32 m;
    s32 i;
    s32 op;
    s32 size;
    s32 count;
    s32 nBatch;
    s32 nTri;
    s32 addr;
    u32 offset;
    ConkerGfx *list;
    s32 base;
    s32 verts[32];
    u32 matrix;
    ConkerGfx *cmd;
    s32 q;
    s32 idx[3];
    Game2DF70Batch tmp;

    matrix = 0;
    if (D_800C5C08[arg0] != 0) {
        return 0;
    }
    n = 1;
    count = 0;
    for (i = 0; i < n; i++) {
        cmd = D_800C4488[arg0][i];
        for (j = 0; *(s8 *)&cmd[j] != -0x21; j++) {
            if (*(s8 *)&cmd[j] == 1) {
                count++;
            }
        }
    }
    size = count * sizeof(Game2DF70Batch);
    D_800C5C08[arg0] = (Game2DF70Batch *) func_10003C40(size, 1, 0, 2);
    if (D_800C5C08[arg0] == 0) {
        return 1;
    }
    size = D_800C5918[arg0] * sizeof(Game2DF70Tri);
    D_800C6070[arg0] = (Game2DF70Tri *) func_10003C40(size, 1, 0, 2);
    if (D_800C6070[arg0] == 0) {
        func_10004074((s32) D_800C5C08[arg0]);
        D_800C5C08[arg0] = 0;
        return 1;
    }
    nBatch = 0;
    nTri = 0;
    base = D_800D19A0[arg0];
    for (i = 0; i < n; i++) {
        list = D_800C4488[arg0][i];
        for (j = 0; *(s8 *)&list[j] != -0x21; j++) {
            cmd = &list[j];
            op = *(u8 *)cmd;
            if (op == 1) {
                s32 start;

                count = (cmd->w0 >> 12) & 0xFF;
                start = (cmd->w0 >> 1) & 0x7F;
                start -= count;
                addr = (cmd->w1 & 0xFFFFFF) - 0x38;
                offset = (u32) ((cmd->w1 - 0x38) & 0xFFFFFF) >> 4;
                for (k = 0; k < count; k++) {
                    verts[k + start] = addr + (k << 4);
                }
                if (nBatch != 0 &&
                    base + offset * 16 == D_800C5C08[arg0][nBatch - 1].vertices + D_800C5C08[arg0][nBatch - 1].count * 16 &&
                    matrix == D_800C5C08[arg0][nBatch - 1].matrix) {
                    D_800C5C08[arg0][nBatch - 1].count += count;
                } else {
                    D_800C5C08[arg0][nBatch].vertices = offset * 16 + base;
                    D_800C5C08[arg0][nBatch].matrix = matrix;
                    D_800C5C08[arg0][nBatch].count = count;
                    nBatch++;
                }
            } else if (op == 0xDA) {
                matrix = cmd->w1 & 0xFFFFFFU;
                matrix >>= 6;
            } else if (op == 5) {
                for (k = 0; k < 3; k++) {
                    addr = ((u8 *)cmd)[k + 1];
                    D_800C6070[arg0][nTri].vertex[k] = verts[addr >> 1];
                }
                nTri++;
            } else if (op == 6) {
                for (m = 0; m < 8; m += 4) {
                    for (k = 0; k < 3; k++) {
                        addr = ((u8 *)cmd)[m + k + 1];
                        D_800C6070[arg0][nTri].vertex[k] = verts[addr >> 1];
                    }
                    nTri++;
                }
            } else if ((op >> 4) == 1) {
                for (q = 0; q < 4; q++) {
                    if (q == 0) {
                        idx[0] = (cmd->w1 >> 25) & 0x1F;
                        idx[1] = (cmd->w1 >> 20) & 0x1F;
                        idx[2] = (cmd->w1 >> 15) & 0x1F;
                    } else if (q == 1) {
                        idx[0] = (cmd->w1 >> 10) & 0x1F;
                        idx[1] = (cmd->w1 >> 5) & 0x1F;
                        idx[2] = cmd->w1 & 0x1F;
                    } else if (q == 2) {
                        idx[0] = (cmd->w0 >> 10) & 0x1F;
                        idx[1] = (cmd->w0 >> 5) & 0x1F;
                        idx[2] = cmd->w0 & 0x1F;
                    } else {
                        idx[0] = (cmd->w0 >> 23) & 0x1F;
                        idx[1] = (cmd->w0 >> 18) & 0x1F;
                        idx[2] = ((cmd->w1 >> 30) & 3) | ((cmd->w0 >> 13) & 0x1C);
                    }
                    for (k = 0; k < 3; k++) {
                        D_800C6070[arg0][nTri].vertex[k] = verts[idx[k]];
                    }
                    nTri++;
                }
            }
        }
    }
    D_800C5EF8[arg0] = nBatch;
    for (j = 1;;) {
        if (j >= D_800C5EF8[arg0]) {
            break;
        }
        if (D_800C5C08[arg0][j].vertices < D_800C5C08[arg0][j - 1].vertices) {
            tmp = D_800C5C08[arg0][j];
            D_800C5C08[arg0][j] = D_800C5C08[arg0][j - 1];
            D_800C5C08[arg0][j - 1] = tmp;
            if (j >= 2) {
                j--;
            }
        } else {
            j++;
        }
    }
    return 0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150028BC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_2DF70/func_150028BC.s")

extern u8 D_800BE616;
extern f32 D_800DBE64;

void func_15002F40(s32 arg0) {
    if ((arg0 == 0x32) || (arg0 == 0x33)) {
        D_800DBE64 = 150.0f;
        return;
    }
    if (D_800BE616 != 0) {
        D_800DBE64 = 85.0f;
        return;
    }
    D_800DBE64 = 50.0f;
}

s32 func_15002FA0(s32 arg0) {
    return arg0 ^ 0xF0F0F0F0;
}

extern s32 D_8003C8E0;
extern s8 D_8008FD90;
extern Game2DF70State *D_800B0DF0;
extern u8 D_800D2F3C;
extern s32 D_800D2F40;
s32 func_1502B6BC(u32 *, s32, s32 *, s32, ...);
void func_150AD770(void);
void func_151EF040(s32, s32 *);

void func_15002FB4(s32 arg0) {
    s32 sp3C;
    s32 sp38;
    u32 sp34;
    struct {
        s32 value;
        s32 pad;
    } sp2CState;
    u8 temp_v1;

    sp3C = func_1502B6BC(&sp34, 0, &sp38, 2, 0x15, arg0);
    if ((sp38 != 0) && ((*(s32 *)((u8 *)sp3C + 4) << 8) != 0)) {
        D_800B0DF0 = *(void **)sp3C;
        if (sp34 == 0) {
            D_8003C8E0 = 0x0C000037;
            func_150AD770();
        }
        if (D_800B0DF0 == 0) {
            D_8003C8E0 = 0x0C000037;
            func_150AD770();
        }
    }
    func_151EF040(func_15002FA0(0x40F0FAAC), &sp2CState.value);
    sp2CState.value = func_15002FA0(sp2CState.value);
    if (sp2CState.value != -0x184FF0F7) {
        *((u8 *)D_800B0DF0 + 0x12) = (u8)((u32)*((u8 *)D_800B0DF0 + 0x12) >> 1);
    }
    temp_v1 = *((u8 *)D_800B0DF0 + 0x12);
    if (temp_v1 != 0) {
        D_800D2F3C = temp_v1;
        D_800D2F40 = *(s32 *)((u8 *)sp3C + 8);
    } else {
        D_800D2F3C = 0;
        D_800D2F40 = 0;
    }
    if ((D_8008FD90 >= 2) && (*((u8 *)D_800B0DF0 + 8) == 4)) {
        *((u8 *)D_800B0DF0 + 8) = 2;
    }
}

void func_1500310C(void) {
}
