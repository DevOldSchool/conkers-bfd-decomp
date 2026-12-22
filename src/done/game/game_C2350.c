#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_C2350.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

void func_150A7A48(void *, void *, void *);
void func_151EFEB8(void *, s32);
extern u8 D_800BE9C0;
extern s32 D_800BE628;
extern u8 *D_800DC2A0[];
extern u8 D_800D2CA8[];

void func_15094EA0(s32 arg0) {
    u8 sp58[0x40];
    u8 sp18[0x40];

    func_151EFEB8(sp58, (s32)(D_800DC2A0[D_800BE9C0] + (arg0 << 6)));
    func_151EFEB8(sp18, (s32)((u8 *)D_800BE628 + (arg0 * 0x180) + (D_800BE9C0 << 6) + 0x100));
    func_150A7A48(sp58, sp18, D_800D2CA8 + arg0 * 0x40);
}
extern Gfx D_800873D0[];
extern u32 D_800D2CA0;

typedef struct GameC2350Command {
    u32 w0;
    u32 w1;
} GameC2350Command;

GameC2350Command *func_15094F40(GameC2350Command *arg0) {
    { GameC2350Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_800873D0; }
    D_800D2CA0 = 0;
    return arg0;
}
struct GameC2350Input;
struct GameC2350Output;
struct GameC2350Owner;

void func_15095060(struct GameC2350Input *, s32, struct GameC2350Owner *);
s32 func_150950D4(Gfx *, struct GameC2350Output *, s32, s32, s32, s32, s32, s32, s32, s32);
extern struct GameC2350Output D_800D2C90;

s32 func_15094F70(s32 arg0, struct GameC2350Input *arg1, s32 arg2, struct GameC2350Owner *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    func_15095060(arg1, arg2, arg3);
    return func_150950D4((Gfx *)arg0, &D_800D2C90, arg4, arg5, 0, arg6, arg7, 0x100, 0x100, arg8);
}
s32 func_15094FE8(s32 arg0, struct GameC2350Input *arg1, s32 arg2, struct GameC2350Owner *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    func_15095060(arg1, arg2, arg3);
    return func_150950D4((Gfx *)arg0, &D_800D2C90, arg4, arg5, 0, arg6, arg7, arg8, arg9, arg10);
}

typedef struct GameC2350Input {
    u32 data;
    u8 field_4;
    u8 pad5;
    u16 field_6;
    u16 field_8;
    u8 field_A;
    u8 field_B;
} GameC2350Input;

typedef struct GameC2350Output {
    u32 data;
    u16 field_4;
    u16 field_6;
    u8 field_8;
    u8 field_9;
    u8 field_A;
} GameC2350Output;

typedef struct GameC2350Owner {
    u8 pad0[0xA];
    u8 field_A;
    u8 field_B;
    u8 field_C;
    u8 field_D;
    u8 padE[2];
    GameC2350Output *field_10;
} GameC2350Owner;

extern struct GameC2350Output D_800D2C90;

void func_15095060(GameC2350Input *arg0, s32 arg1, GameC2350Owner *arg2) {
    u32 data;

    if (arg2 != 0) {
        arg2->field_10 = &D_800D2C90;
    }
    data = arg0->data;
    if (data < 0x10000000U) {
        D_800D2C90.data = data;
    } else {
        D_800D2C90.data = ((u32 *)data)[arg1 >> 8];
    }
    D_800D2C90.field_4 = arg0->field_6;
    D_800D2C90.field_6 = arg0->field_8;
    D_800D2C90.field_8 = arg0->field_A;
    D_800D2C90.field_9 = arg0->field_B;
    D_800D2C90.field_A = arg0->field_4;
}
#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#undef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
/* Call context: func_1510D0EC: unique active project prototype */
s32 func_1510D0EC(s32, s32 *, s32, s32);
extern u8 D_8009DEB0[];
extern u8 D_8009DEB4[];
extern u8 D_8009DEB8[];
extern u8 D_8009DEBC[];
extern u32 D_800D2C9C;

s32 func_150950D4(Gfx *arg0, GameC2350Output *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 width;
    s32 size;
    s32 masks;
    s32 maskt;
    s32 i;
    s32 fmt;

    if (arg1->field_A == 0) {
        arg4 = 0;
    }
    size = D_8009DEB0[arg1->field_9] + arg1->field_4 * arg1->field_6;
    if (arg1->field_8 == 5) {
        size += (arg1->field_4 * arg1->field_6) / 4;
    }
    size >>= D_8009DEB4[arg1->field_9];
    D_800D2CA0 = arg1->data;
    if (D_800D2CA0 < 0x10000000U) {
        D_800D2CA0 = func_1510D0EC(D_800D2CA0, NULL, arg9, 0);
    }
    if (D_800D2CA0 != 0x80000000) {
        D_800D2CA0 += (size + size) * arg4;
    }
    if (arg1->field_9 == 0) {
        width = arg1->field_4 >> 1;
    } else {
        width = arg1->field_4;
    }
    masks = 1;
    for (i = 2; i < arg1->field_4; i *= 2) {
        masks++;
    }
    maskt = 1;
    for (i = 2; i < arg1->field_6; i *= 2) {
        maskt++;
    }
    if (arg1->field_8 != 5) {
        fmt = arg1->field_8;
    } else {
        fmt = 0;
    }
    gDPPipeSync(arg0++);
    gDPSetTextureImage(arg0++, fmt, D_8009DEBC[arg1->field_9], 1, D_800D2CA0);
    gDPSetTile(arg0++, fmt, D_8009DEBC[arg1->field_9], 0, arg2, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPLoadBlock(arg0++, G_TX_LOADTILE, 0, 0, size - 1, 0);
    gDPSetTile(arg0++, fmt, arg1->field_9, ((D_8009DEB8[arg1->field_9] * width) + 7) >> 3, arg2, arg3, 0, arg6, maskt, 0, arg6, masks, 0);
    gDPSetTileSize(arg0++, arg3, (arg7 << 2) + arg5, arg8 << 2, ((arg1->field_4 + arg7 - 1) << 2) + arg5, (arg1->field_6 + arg8 - 1) << 2);
    if (arg1->field_8 == 5) {
        gDPSetTile(arg0++, G_IM_FMT_I, G_IM_SIZ_4b, ((D_8009DEB8[G_IM_SIZ_4b] * (width >> 1)) + 7) >> 3, arg2 + (width * arg1->field_6) / 4, arg3 + 1, 0, arg6, maskt, 0, arg6, masks, 0);
        gDPSetTileSize(arg0++, arg3 + 1, (arg7 << 2) + arg5, arg8, ((arg1->field_4 + arg7 - 1) << 2) + arg5, (arg1->field_6 + arg8 - 1) << 2);
    }
    if (arg1->field_8 == 2) {
        s32 bits;
        s32 count;

        if (arg1->field_9 == 0) {
            bits = 4;
            count = 0xF;
        } else {
            bits = 8;
            count = 0xFF;
        }
        gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, D_800D2CA0 + (arg1->field_4 * arg1->field_6 * bits) / 8);
        gDPLoadSync(arg0++);
        gDPLoadTLUTCmd(arg0++, G_TX_LOADTILE - 1, count);
        D_800D2C9C = 0x8000;
    } else {
        D_800D2C9C = 0;
    }
    return (s32)arg0;
}
void func_150A7A00(void *, f32, f32, f32, f32 *, f32 *, f32 *, f32 *);
extern s32 D_80082FA4;
extern f32 D_800D9B20;

s32 func_1509563C(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4,
                  f32 *arg5, f32 *arg6, f32 arg7) {
    u8 *temp_v1;
    f32 x;
    f32 y;

    func_150A7A00((void *)((u32)D_800D2CA8 + ((u32)D_80082FA4 << 6)), arg0, arg1, arg2,
                  arg3, arg4, arg5, arg6);
    arg1 = *arg6;
    if ((arg7 <= arg1) || (arg1 <= D_800D9B20)) {
        return 0;
    }
    arg0 = 1.0f / arg1;
    x = *arg3;
    y = *arg4;
    temp_v1 = (u8 *)((u32)D_800BE628 + (u32)D_80082FA4 * 0x180U);
    x = (*(f32 *)(temp_v1 + 0xC) + 5.0f) * x * arg0;
    y = (*(f32 *)(temp_v1 + 0x10) + 5.0f) * y * arg0;
    x += *(f32 *)(temp_v1 + 0x34);
    y = *(f32 *)(temp_v1 + 0x38) - y;
    *arg3 = x;
    *arg4 = y;
    return 1;
}
s32 func_1509563C(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32);
s32 func_15095A90(s32, void *, f32, f32, f32, s32, s32, s32, s32);

typedef struct GameC2350Viewport {
    s16 scale[4];
    s16 translate[4];
} GameC2350Viewport;

typedef struct GameC2350Record {
    u8 pad0[0x40];
    GameC2350Viewport viewports[12];
    u8 matrices[2][0x40];
} GameC2350Record;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
GameC2350Command *func_15095760(GameC2350Command *arg0, s16 *input) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;

    if (func_1509563C((f32)input[0], (f32)input[1], (f32)input[2],
                      &sp44, &sp40, &sp3C, &sp38, 4000.0f) == 0) {
        return arg0;
    }
    { GameC2350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { GameC2350Command *command = arg0++; command->w0 = _SHIFTL(0xEE, 24, 8); command->w1 = _SHIFTL((s32)((sp3C / sp38 * ((GameC2350Record *)D_800BE628)[D_80082FA4].viewports[D_800BE9C0].scale[2] + ((GameC2350Record *)D_800BE628)[D_80082FA4].viewports[D_800BE9C0].translate[2]) * 32.0f), 16, 16) | _SHIFTL(0, 0, 16); }
    return (GameC2350Command *)func_15095A90((s32)arg0, input, sp44, sp40, sp38, 1, 0, 0, 0);
}
s32 func_1509563C(f32, f32, f32, f32 *, f32 *, f32 *, f32 *, f32); /* extern */
void func_15095B08(void *, f32, f32, f32, s32, s32 *);

GameC2350Command *func_150958B0(GameC2350Command *arg0, s16 *arg1, s32 *arg2) {
    f32 sp44;
    f32 sp40;
    f32 sp3C;
    f32 sp38;

    if (func_1509563C((f32)arg1[0], (f32)arg1[1], (f32)arg1[2], &sp44, &sp40, &sp3C, &sp38, 4000.0f) == 0) {
        *arg2 = 0;
        return arg0;
    }
    func_15095B08(arg1, sp44, sp40, sp38, 1, arg2);
    if (*arg2 != 0) {
        { GameC2350Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { GameC2350Command *command = arg0++; command->w0 = _SHIFTL(0xEE, 24, 8); command->w1 = _SHIFTL(sp3C / sp38 * 16352.0f + 16352.0f, 16, 16) | _SHIFTL(0, 0, 16); }
    }
    return arg0;
}
s32 func_15095A48(s32 arg0, void *arg1, f32 arg2, f32 arg3) {
    return func_15095A90(arg0, arg1, arg2, arg3, 4096.0f, 0, 0, 0, 0);
}
s32 func_15095D34(Gfx *, GameC2350Owner *, s32, s32, s32);

s32 func_15095A90(s32 arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    s32 sp24;

    func_15095B08(arg1, arg2, arg3, arg4, arg5, &sp24);
    if (sp24 != 0) {
        arg0 = func_15095D34((Gfx *)arg0, arg1, arg6, arg7, arg8);
    }
    return arg0;
}
extern f32 D_800380A0;
extern f32 D_800380A4;
extern s32 D_80082FA4;
extern s32 D_800BE628;
extern f32 D_800D2C70;
extern f32 D_800D2C74;
extern f32 D_800D2C78;
extern f32 D_800D2C7C;
extern f32 D_800D2C80;
extern f32 D_800D2C84;
extern f32 D_800D2C88;

void func_15095B08(void *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 *arg5) {
    f32 scaleX;
    f32 scaleY;
    f32 inv;
    f32 w;
    f32 h;
    u8 *vp;
    GameC2350Output *tex;

    *arg5 = 0;
    if (*(s16 *)((u8 *)arg0 + 6) != 0 && *(s16 *)((u8 *)arg0 + 8) != 0) {
        scaleX = *(s16 *)((u8 *)arg0 + 6);
        scaleY = *(s16 *)((u8 *)arg0 + 8);
    } else {
        return;
    }
    scaleX *= D_800380A0;
    scaleY *= D_800380A4;
    if (arg4 != 0) {
        vp = (u8 *)D_800BE628 + (D_80082FA4 * 0x180);
        scaleX *= *(f32 *)(vp + 0x1C);
        scaleY *= *(f32 *)(vp + 0x20);
    } else {
        vp = (u8 *)D_800BE628 + (D_80082FA4 * 0x180);
        scaleX *= *(f32 *)(vp + 0x14);
        scaleY *= *(f32 *)(vp + 0x18);
    }
    tex = *(GameC2350Output **)((u8 *)arg0 + 0x10);
    inv = 1.0f / arg3;
    w = (u32)tex->field_4 * scaleX * inv;
    h = (u32)tex->field_6 * scaleY * inv;
    arg1 -= w * 0.5f;
    arg2 -= h * 0.5f;
    if (*(f32 *)(vp + 0x2C) <= arg1 + w && arg1 < *(f32 *)(vp + 0x30) && *(f32 *)(vp + 0x24) <= arg2 + h && arg2 < *(f32 *)(vp + 0x28)) {
        *arg5 = 1;
    }
    D_800D2C70 = scaleX;
    D_800D2C74 = scaleY;
    D_800D2C78 = arg1;
    D_800D2C7C = arg2;
    D_800D2C80 = arg3;
    D_800D2C84 = w;
    D_800D2C88 = h;
}
void func_15095D0C(s32 arg0, void *arg1) {
    func_15095D34((Gfx *)arg0, arg1, 0, 0, 0);
}
extern u8 D_800D2DA8;
extern u8 D_800D2DA9;
extern u8 D_800D2DAA;
extern u8 D_800D2DAB;
extern u8 D_800BE9A0;

s32 func_15095D34(Gfx *arg0, GameC2350Owner *arg1, s32 arg2, s32 arg3, s32 arg4) {
    f32 x;
    f32 y;
    f32 scale;
    f32 width;
    f32 height;
    s32 w;
    s32 h;
    s32 xi;
    s32 yi;
    s32 dsdx;
    s32 dtdy;
    s32 s;
    s32 t;
    s32 toff;

    w = D_800D2C70;
    h = D_800D2C74;
    x = D_800D2C78;
    y = D_800D2C7C;
    scale = D_800D2C80;
    if (arg3 != 0) {
        D_800D2C84 -= (D_800D2C70 + D_800D2C70) / D_800D2C80;
        D_800D2C88 -= (D_800D2C74 + D_800D2C74) / D_800D2C80;
        x += D_800D2C70 / D_800D2C80;
        y += D_800D2C74 / D_800D2C80;
    }
    width = D_800D2C84;
    height = D_800D2C88;
    if (width < 2.0f) {
        width = 2.0f;
    }
    xi = x;
    yi = y;
    dsdx = ((s32)scale << 10) / w;
    dtdy = ((s32)scale << 10) / h;
    if (D_800D2DAB == 0) {
        gDPSetPrimColor(arg0++, 1, 0, D_800D2DA8, D_800D2DA9, D_800D2DAA, arg1->field_A);
    }
    s = (s32)((32.0f - (x - (s32)x) * 32) * scale / w) + arg2 + 0x2000;
    toff = (s32)((32.0f - (y - (s32)y) * 32) * scale / h);
    t = toff + arg3 + 0x2000;
    if (arg1->field_D != 0) {
        s32 flip = arg1->field_D;

        if (flip & 1) {
            s = (arg1->field_10->field_4 + 0xFF) << 5;
            dsdx = -dsdx & 0xFFFF;
        }
        if (flip & 2) {
            t = ((arg1->field_10->field_6 + 0xFF) << 5) - toff;
            dtdy = -dtdy & 0xFFFF;
        }
    }
    gSPScisTextureRectangle(arg0++, xi * 4, yi * 4, ((s32)(arg4 + width - 1.0f) + xi) * 4,
                            ((s32)(height - 1.0f) + yi) * 4, 0, s, t, dsdx, dtdy);
    if (arg1->field_10->field_A != 0) {
        s32 delta = arg1->field_B * D_800BE9A0;

        if (arg1->field_10->field_A & 0x80) {
            if (arg1->field_C & 0x80) {
                arg1->field_C -= delta;
                if (!(arg1->field_C & 0x80)) {
                    arg1->field_C = (arg1->field_C + delta) & 0x7F;
                }
            } else {
                arg1->field_C += delta;
                if (arg1->field_C >= (arg1->field_10->field_A & 0x7F) * 8) {
                    arg1->field_C = (arg1->field_C - delta) | 0x80;
                }
            }
        } else {
            arg1->field_C += delta;
            if (arg1->field_C >= arg1->field_10->field_A * 8) {
                arg1->field_C -= arg1->field_10->field_A * 8;
            }
        }
    }
    return (s32)arg0;
}
/*
 * Draws a width x height image as nx * ny texture-sized tiles, one scissored
 * texture rectangle per tile. flags: 1 = tiles carry a one-texel border,
 * 2 = mirror s, 4 = mirror t.
 */
Gfx *func_1509629C(Gfx *gdl, GameC2350Input *arg1, f32 scaleX, f32 scaleY, f32 x, f32 y, s32 width, s32 height,
                   s32 flags, s32 arg9, s32 arg10, s32 arg11) {
    s32 curW;
    s32 curH;
    s32 tileW;
    s32 lastH;
    s32 tileH;
    f32 cx;
    s32 i;
    s32 j;
    s32 s;
    s32 t;
    s32 tBase;
    s32 xl;
    s32 yl;
    s32 dsdx;
    s32 dtdy;
    s32 nx;
    s32 ny;
    s32 xw;
    s32 yw;
    s32 sBase;
    f32 y2;
    f32 hgt;
    f32 cy;
    f32 x2;
    s32 border;
    s32 sOff;
    f32 wid;
    GameC2350Input tex;

    curW = arg1->field_6;
    curH = arg1->field_8;
    border = flags & 1;
    if (border) {
        curW -= 2;
        curH -= 2;
    }
    tileW = curW;
    tileH = curH;
    if (flags & 2) {
        dsdx = (s32)(-4194304.0f / scaleX) & 0xFFFF;
        sBase = (arg1->field_6 + 0xFF) << 5;
    } else {
        dsdx = 4194304.0f / scaleX;
        sBase = 0x2000;
    }
    if (flags & 4) {
        dtdy = (s32)(-4194304.0f / scaleY) & 0xFFFF;
        tBase = (arg1->field_8 + 0xFF) << 5;
    } else {
        dtdy = 4194304.0f / scaleY;
        tBase = 0x2000;
    }
    nx = (width + curW - 1) / curW;
    ny = (height + curH - 1) / curH;
    tex.data = arg1->data;
    tex.data += arg11 * nx * ny;
    x -= (width * scaleX) / 8192;
    y -= (height * scaleY) / 8192;
    tex.field_6 = arg1->field_6;
    tex.field_A = arg1->field_A;
    tex.field_B = arg1->field_B;
    tex.field_4 = 1;
    lastH = height - (ny - 1) * curH;
    cx = x;
    for (i = 0; i < nx; i++) {
        if (i == nx - 1) {
            curW = width - (nx - 1) * tileW;
            tex.field_6 = curW;
            if (border) {
                tex.field_6 += 2;
            }
        }
        // RULE-EXCEPTION: same-role reuse, curH is the tile height, then the height of the column's first row; the reference frame is 0x158, a separate row local makes it 0x160 (score 10085)
        curH = lastH;
        hgt = (curH * scaleY) / 4096;
        tex.field_8 = curH;
        cy = y;
        wid = (curW * scaleX) / 4096;
        x2 = cx + wid;
        xl = (s32)cx;
        xw = (s32)x2 - xl;
        s = sBase;
        if (border) {
            sOff = 32.0f - (cx - (s32)cx) * 32 * (4096 / scaleX);
            s += sOff;
        }
        s += arg9;
        // RULE-EXCEPTION: goto, the skip adds a uopt block, so dsdx gets $t5 (0x15096340 mfc1) and the nx quotient $a1 (0x150963DC mflo); the plain if scores 592; the ROM's own test is 0x150965D8 beqz $t2
        if (!border) {
            goto drawRows;
        }
        tex.field_8 += 2;
    drawRows:
        for (j = 0; j < ny; j++) {
            y2 = cy + hgt;
            t = tBase;
            if (border) {
                t += (s32)(32.0f - (cy - (s32)cy) * 32 * (4096 / scaleY));
            }
            yl = (s32)cy;
            gdl = (Gfx *)func_15094F70((s32)gdl, &tex, 0, NULL, 0, 0, 0, 2, 3);
            tex.data++;
            yw = (s32)y2 - yl;
            gSPScisTextureRectangle(gdl++, xl << 2, yl << 2, (xl + xw + arg10) << 2, (yl + yw) << 2, 0, s, t, dsdx, dtdy);
            if (j == 0) {
                tex.field_8 = arg1->field_8;
                hgt = (tileH * scaleY) / 4096;
            }
            cy = y2;
        }
        cx = x2;
    }
    return gdl;
}
extern Gfx D_80087408[];

GameC2350Command *func_15096934(GameC2350Command *arg0) {
    { GameC2350Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80087408; }
    D_800D2DAB = 0;
    return arg0;
}

/*
 * This unit's .data from 0x800873D0 (partial): the display lists
 * func_15094F40 and func_15096934 call. game_58F80 and game_6EA90 also call
 * both.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_800873D0[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineLERP(0, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0,
                       0, 0, 0, TEXEL0, PRIMITIVE, 0, TEXEL0, 0),
    gsDPSetBlendColor(0, 0, 0, 32),
    gsSPClearGeometryMode(G_FOG | G_LOD),
    gsDPSetOtherMode(G_AD_PATTERN | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PRIM | G_RM_AA_ZB_TEX_EDGE | G_RM_AA_ZB_TEX_EDGE2),
    gsSPEndDisplayList(),
};
Gfx D_80087408[] = {
    gsSPEndDisplayList(),
};
