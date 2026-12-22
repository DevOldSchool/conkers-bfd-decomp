#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_13BB20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 *
 */

typedef struct Game13BB20Tri {
    u8 *vertex[3];
} Game13BB20Tri;

typedef struct Game13BB20Hit {
    s32 height;
    Game13BB20Tri *tri;
    s32 base;
    s32 id;
} Game13BB20Hit;

void func_150AD8B0(f32 *, f32 *, f32 *);
extern Game13BB20Hit D_800D3300[];

s32 func_1510E670(s32 arg0) {
    Game13BB20Tri *tri;
    s32 offset;
    s16 *v0;
    s16 *v1;
    s16 *v2;
    f32 edge1[3];
    f32 edge2[3];
    f32 normal[3];
    f32 normal_y;

    tri = D_800D3300[arg0].tri;
    offset = D_800D3300[arg0].base;
    if (tri != NULL) {
        v0 = (s16 *)(tri->vertex[0] + offset);
        v1 = (s16 *)(tri->vertex[1] + offset);
        v2 = (s16 *)(tri->vertex[2] + offset);
        edge1[0] = v1[0] - v0[0];
        edge1[1] = v1[1] - v0[1];
        edge1[2] = v1[2] - v0[2];
        edge2[0] = v2[0] - v0[0];
        edge2[1] = v2[1] - v0[1];
        edge2[2] = v2[2] - v0[2];
        func_150AD8B0(edge1, edge2, normal);
        normal_y = normal[1];
        if (normal_y < 0.0f) {
            return 0;
        }
        return 1;
    }
    return 0;
}
typedef struct Game13BB20Actor Game13BB20Actor;

void func_1510E950(Game13BB20Tri **, s16 (*)[3], s16 (*)[3], f32 *, f32 *, s32 *, s16 *, f32, f32, f32, f32, s32,
                   Game13BB20Actor *, f32, f32, s32);

void func_1510E7A4(
    s32 arg0,
    s32 arg1,
    f32 *arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 arg6,
    f32 arg7,
    f32 arg8,
    f32 arg9,
    u16 arg10,
    s32 arg11,
    f32 arg12,
    f32 arg13
) {
    func_1510E950((Game13BB20Tri **)arg0, (s16 (*)[3])arg1, NULL, arg2, (f32 *)arg3, (s32 *)arg4, (s16 *)arg5, arg6, arg7,
                  arg8, arg9, (s32)arg10, (Game13BB20Actor *)arg11, arg12, arg13, 0);
}
void func_1510E82C(
    s32 arg0,
    s32 arg1,
    s32 arg2,
    s32 arg3,
    s32 arg4,
    s32 arg5,
    f32 arg6,
    f32 arg7,
    f32 arg8,
    f32 arg9,
    u16 arg10,
    s32 arg11
) {
    func_1510E950((Game13BB20Tri **)arg0, (s16 (*)[3])arg1, NULL, (f32 *)arg2, (f32 *)arg3, (s32 *)arg4, (s16 *)arg5, arg6, arg7,
                  arg8, arg9, (s32)arg10, (Game13BB20Actor *)arg11, -10000.0f, 20000.0f, 0);
}
void func_1510E8BC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, u16 arg10, s32 arg11, f32 arg12, f32 arg13, s32 arg14) {
    func_1510E950((Game13BB20Tri **)arg0, (s16 (*)[3])arg1, NULL, (f32 *)arg2, (f32 *)arg3, (s32 *)arg4, (s16 *)arg5, arg6, arg7, arg8, arg9,
                  (s32)arg10, (Game13BB20Actor *)arg11, -10000.0f, 20000.0f, arg14);
}
struct Game13BB20Actor {
    u8 unk_0[4];
    u8 model;
    u8 unk_5[0xF3];
    s32 flags;
    u8 unk_FC[0x80];
    f32 ceiling;
    u8 unk_180[0x1E];
    s16 triIndex;
    u16 record;
    u8 unk_1A2[0xD2];
    u8 platform;
    u8 unk_275[0xB7];
};

typedef struct Game13BB20Record {
    u8 unk_0[0x40];
    s32 defaultFlags;
    s32 *flags;
    u8 unk_48[7];
    u8 state;
    u8 unk_50[8];
    u16 start;
    u8 unk_5A[0x46];
} Game13BB20Record;

s32 func_150A6568(s16, s16, s32 *, u16, s32, s32, s32, s32);
s32 func_150A3A70(s32, s32);
s32 func_150A43E0(s32, s32, s32, void *);
void func_150A44F0(s32, void *, s32);
s32 func_150A4FA0(s32, s32);
void func_1510F800(s32);
extern u8 D_80089120[];
extern Game13BB20Tri *D_800C6070[];
extern Game13BB20Actor D_800CC2D0[];
extern u8 D_800D37E0[];
extern u8 D_800D3830[];
extern Game13BB20Tri *D_800DBE3C;
extern f32 D_800DBE54;
extern f32 D_800DBE58;
extern s32 *D_800DBE5C;
extern u16 D_800DBE60;
extern f32 D_800DBE64;
extern f32 D_800DBE68;
extern f32 D_800DBE6C;
extern f32 D_800DBE70;
extern Game13BB20Record *D_800DBEF4;
extern s32 *D_800DBF94;

void func_1510E950(Game13BB20Tri **arg0, s16 (*arg1)[3], s16 (*arg2)[3], f32 *arg3, f32 *arg4, s32 *arg5, s16 *arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, s32 arg11, Game13BB20Actor *arg12, f32 arg13, f32 arg14, s32 arg15) {
    s32 j;
    s32 bestIndex;
    s32 layer;
    s32 first;
    s32 x;
    s32 z;
    s32 bestLayer;
    s32 count;
    s32 total;
    s32 found;
    f32 best;
    f32 height;
    Game13BB20Tri *surface;
    s32 pending;
    s32 base;
    s32 numLayers;
    s32 flags;
    f32 ceiling;
    f32 low;
    f32 top;
    s32 platform;
    s32 defaultFlags;
    Game13BB20Hit *hit;
    s32 index;
    Game13BB20Tri *tri;
    f32 gap;
    Game13BB20Hit *floorHit;
    s32 actorIndex;
    s32 fallbackIndex;
    s32 fallbackLayer;
    s32 fallback;
    s32 searchFallback;
    f32 fallbackHeight;
    f32 margin;

    total = 0;
    surface = NULL;
    flags = 0;
    pending = 0;
    if (arg0 != NULL) {
        *arg0 = NULL;
    }
    if (arg12 != NULL) {
        margin = D_800DBE64;
    } else {
        margin = 50.0f;
    }
    D_800DBE68 = arg7;
    D_800DBE6C = arg8;
    fallback = 0;
    fallbackHeight = -10000.0f; // RULE-EXCEPTION: constant local, the ROM compares it with itself (c.eq.s $fa0,$fa0 at 0x1510EE90)
    D_800DBE70 = arg9;
    *arg3 = -10000.0f;
    if (arg5 == NULL) {
        defaultFlags = 0;
        arg5 = &defaultFlags;
    }
    ceiling = 20000.0f;
    D_800DBE54 = -10000.0f;
    platform = 0;
    D_800DBE60 = 0;
    if (arg12 != NULL) {
        arg12->triIndex = 0;
    }
    numLayers = 4; // RULE-EXCEPTION: constant local, the ROM homes the bound (sw $t1,0x108($sp) at 0x1510EA70) and reloads it for the loop test
    first = 1;
    searchFallback = 1;
    if (arg4 != NULL) {
        *arg4 = -10000.0f;
    }
    for (layer = 0; layer < numLayers; layer++) {
        if (D_80089120[layer] == 1) {
            if (layer == 3 && arg12 != NULL && (arg12->flags & 0x200)) {
                continue;
            }
            x = arg7;
            z = arg9;
            func_1510F800(layer);
            if (layer == 2) {
                s32 list;
                s32 floorList;
                s32 floorIndex;

                list = func_150A6568(x, z, &floorList, arg11, x, z, arg13, arg14);
                func_150A44F0(list, D_800D37E0, 0);
                if (arg4 != NULL) {
                    func_150A44F0(floorList, &D_800D3830, 0);
                    floorIndex = 0;
                    count = func_150A43E0(x, z, floorList, &D_800D3830);
                    if (count != 0) {
                        top = -10000.0f;
                        for (j = 0; j < count; j++) {
                            height = D_800D3300[j].height * 0.00390625f;
                            if (top < height && height < ceiling) {
                                floorIndex = j;
                                top = height;
                            }
                        }
                        *arg4 = top;
                    }
                    if (*arg4 != -10000.0f && arg2 != NULL) {
                        Game13BB20Tri *floorTri;
                        s32 floorBase;
                        s16 *vertex;

                        floorHit = &D_800D3300[floorIndex];
                        floorTri = floorHit->tri;
                        floorBase = floorHit->base;
                        for (j = 0; j < 3; j++) {
                            vertex = (s16 *)(floorTri->vertex[j] + floorBase);
                            arg2[j][0] = vertex[0];
                            arg2[j][1] = vertex[1];
                            arg2[j][2] = vertex[2];
                        }
                    }
                }
                count = func_150A43E0(x, z, list, D_800D37E0);
            } else if (layer == 3) {
                count = func_150A4FA0(x, z);
            } else {
                count = func_150A3A70(x, z);
            }
            total += count;
            if (first) {
                best = -10000.0f;
                bestIndex = -1;
                bestLayer = layer;
                first = 0;
            }
            found = 0;
            for (j = 0; j < count; j++) {
                height = D_800D3300[j].height / 256.0f;
                if (arg15 == 0 && searchFallback && *arg3 == -10000.0f && (fallbackHeight == -10000.0f || height < fallbackHeight)) {
                    if (func_1510E670(j)) {
                        fallback = 1;
                        fallbackIndex = j;
                        fallbackLayer = layer;
                    }
                }
                if (D_800DBE54 < height) {
                    D_800DBE54 = height;
                }
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
                // so its wording and position are a guess; a deleted store guarded by the same test, or the test placed after the
                // arg8 < arg10 block below, gives the same bytes. Without it 0x1510EA8C mtc1 $at,$f30 writes $f28 instead, and
                // arg10 and the 1/256 constant swap $f28 and $f30 throughout (score 1603).
                gap = height - arg10;
                if (gap < margin) {
                }
                if (arg8 < arg10) {
                    if (height < arg10 + margin && best < height) {
                        pending = 1;
                    }
                } else if (height < arg8 + margin) {
                    if (height < arg10) {
                        if (best < height) {
                            pending = 1;
                        }
                    } else if (best < arg10) {
                        pending = 1;
                    } else if (height < best) {
                        pending = 1;
                    }
                }
                if (pending) {
                    pending = 0;
                    if (func_1510E670(j)) {
                        bestLayer = layer;
                        found = 1;
                        best = height;
                        bestIndex = j;
                    }
                }
            }
            if (found || fallback) {
                if (!found && fallback) {
                    bestIndex = fallbackIndex;
                    bestLayer = fallbackLayer;
                }
                fallback = 0;
                if (arg6 != NULL) {
                    *arg6 = bestLayer;
                }
                if (bestIndex != -1) {
                    hit = &D_800D3300[bestIndex];
                    searchFallback = 0;
                    *arg3 = hit->height / 256.0f;
                    if (*arg3 < -10000.0f) {
                        *arg3 = -10000.0f;
                    }
                    surface = hit->tri;
                    base = hit->base;
                    if (layer != 3) {
                        if (arg12 != NULL && base == 0) {
                            arg12->triIndex = hit->tri - D_800DBE3C;
                        }
                    } else if (arg12 != NULL) {
                        arg12->triIndex = hit->tri - D_800C6070[D_800CC2D0[hit->id].model];
                    }
                    if (base == 0 && arg0 != NULL) {
                        *arg0 = hit->tri;
                    }
                } else {
                    *arg3 = -10000.0f;
                    base = 0;
                    if (arg0 != NULL) {
                        *arg0 = D_800DBE3C;
                    }
                    surface = D_800DBE3C;
                }
                index = surface - D_800DBE3C;
                if (layer == 0 && arg5 != NULL) {
                    if (D_800DBE5C != NULL) {
                        *arg5 = D_800DBE5C[index];
                    } else {
                        *arg5 = 0;
                    }
                } else if (layer == 2 && arg5 != NULL) {
                    D_800DBE60 = D_800D3300[bestIndex].id + 1;
                    if (D_800DBEF4[D_800DBE60 - 1].flags != NULL) {
                        *arg5 = D_800DBEF4[D_800DBE60 - 1].flags[index - D_800DBEF4[D_800DBE60 - 1].start];
                    } else {
                        *arg5 = D_800DBEF4[D_800DBE60 - 1].defaultFlags;
                    }
                } else if (arg5 != NULL) {
                    *arg5 = 0;
                }
                if (layer == 3) {
                    platform = D_800D3300[bestIndex].id + 1;
                }
            }
            if (count >= 2) {
                f32 floorHeight; // RULE-EXCEPTION: frame, the reference reserves one more word above the spill at 0x90($sp); score 50 without it

                floorHeight = *arg3;
                if (floorHeight < arg8) {
                    low = arg8;
                } else {
                    low = floorHeight;
                }
                for (j = 0; j < count; j++) {
                    height = D_800D3300[j].height / 256.0f;
                    if (low < height && height < ceiling) {
                        if (func_1510E670(j)) {
                            continue;
                        }
                        ceiling = height;
                        tri = D_800D3300[j].tri;
                        index = tri - D_800DBE3C;
                        if (layer == 0) {
                            if (D_800DBE5C != NULL) {
                                flags = D_800DBE5C[index];
                            } else {
                                flags = 0;
                            }
                        } else if (layer == 2) {
                            s32 group;

                            group = D_800D3300[j].id + 1;
                            if (D_800DBEF4[group - 1].flags != NULL) {
                                flags = D_800DBEF4[group - 1].flags[index - D_800DBEF4[group - 1].start];
                            } else {
                                flags = D_800DBEF4[group - 1].defaultFlags;
                            }
                        } else {
                            flags = 0;
                        }
                    }
                }
            }
        }
    }
    if (arg4 != NULL) {
        if (ceiling != 10000.0f && (flags & 0x1F) == 8) {
            *arg4 = 10000.0f;
        }
        if (*arg4 == -10000.0f && (*arg5 & 0x1F) == 8) {
            *arg4 = *arg3;
        }
    }
    if (surface != NULL && arg1 != NULL) {
        s16 *vertex;

        for (j = 0; j < 3; j++) {
            vertex = (s16 *)(surface->vertex[j] + base);
            arg1[j][0] = vertex[0];
            arg1[j][1] = vertex[1];
            arg1[j][2] = vertex[2];
        }
        if (arg0 != NULL) {
            *arg0 = NULL;
        }
    }
    if (arg12 != NULL) {
        arg12->record = D_800DBE60;
        if (D_800DBE60 != 0 && arg8 - *arg3 < 10.0f) {
            s32 mask;

            D_800DBEF4[D_800DBE60 - 1].state |= 0x84;
            actorIndex = arg12 - D_800CC2D0;
            mask = 1 << actorIndex;
            D_800DBF94[D_800DBE60 - 1] |= mask;
        }
        if (platform != 0 && arg8 - *arg3 < 10.0f) {
            arg12->platform = platform;
        } else {
            arg12->platform = 0;
        }
    }
    if (total == 0) {
        *arg3 = -10000.0f;
        if (arg5 != NULL) {
            *arg5 = 0;
        }
    }
    if (arg12 != NULL) {
        arg12->ceiling = ceiling;
    }
    D_800DBE58 = ceiling;
}
s32 func_150A43E0(s32, s32, s32, void *);
void func_150A44F0(s32, void *, s32);
void func_150A64C8(s16, s16, void *, s32);
void func_1510F800(s32);
extern u8 D_800D3830[];

f32 func_1510F648(f32 arg0, f32 arg1, f32 arg2) {
    f32 result;
    s32 output;
    s32 found;

    func_1510F800(2);
    func_150A64C8((s32)arg0, (s32)arg2, &output, (s32)arg1);
    func_150A44F0(output, &D_800D3830, 0);
    found = func_150A43E0((s32)arg0, (s32)arg2, output, &D_800D3830);
    if (found != 0) {
        result = D_800D3300[0].height * 0.00390625f;
    } else {
        result = -10000.0f;
    }
    return result;
}
typedef struct Game13BB20Node {
    u8 pad0[4];
    s16 sibling_offset_4;
    u16 size_6;
    s16 x_8;
    s16 y_A;
    s16 child_offset_C;
} Game13BB20Node;

extern Game13BB20Node *D_800DBE48;

#define GAME13BB20_ABS(x) ((x) < 0 ? -(x) : (x))
s32 func_1510F720(s32 arg0, s32 arg1, s32 arg2, void **arg3) {
    s32 d;
    s32 r;
    s32 next;
    s32 count;
    Game13BB20Node *node;

    node = D_800DBE48;
    count = 0;
    while (node != NULL) {
        d = GAME13BB20_ABS(node->x_8 - arg0);
        r = arg2;
        r += node->size_6;
        if (d < r && GAME13BB20_ABS(node->y_A - arg1) < r) {
            if (node->child_offset_C != 0) {
                next = node->child_offset_C;
            } else {
                *arg3++ = node;
                count++;
                next = node->sibling_offset_4;
            }
        } else {
            next = node->sibling_offset_4;
        }
        if (next != 0) {
            node = (Game13BB20Node *)((u8 *)node + next);
        } else {
            node = NULL;
        }
    }
    return count;
}
void func_150A49F4(s32);

void func_1510F800(s32 arg0) {
    func_150A49F4(arg0);
}
s32 func_1510E388(s16 **, s16 (*arg1)[3], f32 *, f32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1510F820(void *arg0, void *arg1, f32 *arg2, f32 *arg3, s32 arg4,
                   f32 *arg5, f32 *arg6) {
    f32 sp24;
    f32 sp20;
    f32 length;

    func_1510E388(arg0, arg1, &sp24, &sp20);
    length = sqrtf((sp24 * sp24) + (sp20 * sp20));
    *arg5 = sp24;
    *arg6 = sp20;
    length *= 0.02f;
    if (length == 0.0f) {
        *arg2 = 1.0f;
        *arg3 = 0.0f;
        return;
    }
    *arg2 = sp24 / length;
    *arg3 = sp20 / length;
}
s32 func_1510F8CC(s32 arg0) {
    return arg0 & 0x1F;
}
s32 func_150A3A70(s32, s32);                        /* extern */

s32 func_1510F8D8(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    s32 count;
    s32 best;
    s32 i;
    f32 target;
    f32 bestDiff;
    f32 diff;

    func_1510F800(0);
    count = func_150A3A70(arg0, arg2);
    if (count == 0) {
        return -10000;
    }
    best = 0;
    target = arg1;
    bestDiff = target - D_800D3300[0].height * 0.00390625f;
    for (i = 1; i < count; i++) {
        diff = target - D_800D3300[i].height * 0.00390625f;
        if ((bestDiff >= 0.0f && diff < bestDiff && diff >= 0.0f) || (bestDiff < 0.0f && bestDiff < diff)) {
            bestDiff = diff;
            best = i;
        }
    }
    if (arg3 != NULL) {
        *arg3 = (s32)D_800D3300[best].tri;
    }
    return D_800D3300[best].height * 0.00390625f;
}

Game13BB20Node *func_1510FD20(s32, s32);
s32 func_1510FE30(Game13BB20Node *);
void func_150A6760(s32);
void func_150F33F8(s32);
extern s32 D_800BE9F0;
extern s32 D_800DBDC0;
extern s32 D_800DBDC4;
extern Game13BB20Node *D_800DBDC8;
extern f32 D_800DBDCC;
extern f32 D_800DBDD0;
extern s16 D_800DBE30[];
extern u8 *D_800DBFF0;

void func_1510FC34(s32 arg0) {
    Game13BB20Node *node;
    u8 *state;
    s32 x;
    s32 z;
    s32 index;

    D_800DBDC0 = arg0;
    x = arg0 * 0x9A0;
    state = D_800DBFF0 + x;
    x = (s32)*(f32 *)(state + 0x2F8);
    z = (s32)*(f32 *)(state + 0x300);
    D_800DBDCC = (f32)x;
    D_800DBDD0 = (f32)z;
    node = func_1510FD20(x, z);
    D_800DBDC8 = node;
    index = func_1510FE30(node);
    D_800DBDC4 = index;
    if (index != D_800DBE30[arg0]) {
        D_800DBE30[arg0] = index;
        func_150A6760(arg0);
    }
    if (D_800BE9F0 == 0x3C) {
        func_150F33F8(arg0);
    }
}
Game13BB20Node *func_1510FD20(s32 arg0, s32 arg1) {
    Game13BB20Node *node;
    s32 off;

    node = D_800DBE48;
    while (node != NULL) {
        off = node->child_offset_C;
        if (off != 0) {
            if (GAME13BB20_ABS(arg0 - node->x_8) <= node->size_6 &&
                GAME13BB20_ABS(arg1 - node->y_A) <= node->size_6) {
                node = (Game13BB20Node *)((u8 *)node + off);
                continue;
            }
            off = node->sibling_offset_4;
            if (off != 0) {
                node = (Game13BB20Node *)((u8 *)node + off);
            } else {
                node = NULL;
            }
        } else {
            if (GAME13BB20_ABS(arg0 - node->x_8) <= node->size_6 &&
                GAME13BB20_ABS(arg1 - node->y_A) <= node->size_6) {
                return node;
            }
            off = node->sibling_offset_4;
            if (off != 0) {
                node = (Game13BB20Node *)((u8 *)node + off);
            } else {
                node = NULL;
            }
        }
    }
    return NULL;
}
s32 func_1510FE30(Game13BB20Node *arg0) {
    s16 offset;
    s32 index;
    Game13BB20Node *node;

    node = D_800DBE48;
    index = 0;
    while (node != 0) {
        if (node == arg0) {
            return index;
        }
        offset = node->child_offset_C;
        if (offset != 0) {
            node = (Game13BB20Node *)((u8 *)node + offset);
        } else {
            offset = node->sibling_offset_4;
            node = (Game13BB20Node *)((u8 *)node + offset);
            if (offset != 0) {
                index++;
            } else {
                node = 0;
            }
        }
    }
    return 0;
}

/*
 * This unit's complete .data section, four flag bytes at 0x80089120 plus
 * alignment to 0x80089130. game_71820 and game_157840 also use them.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80089120[4] = { 1, 1, 1, 1 };
