#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_215960.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151E89A0
 * - func_151EE184
 * - func_151EF000
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef void *(*Game215960Dispatch)(void *);
typedef struct {
    u8 pad0[0x1D0];
    u8 *field_1D0;
} Game215960State;

typedef struct Game215960Command Game215960Command;
struct Game215960Command {
    u32 w0;
    u32 w1;
};

typedef s32 (*Game215960Callback)(s32, s32);

typedef struct {
    u8 pad0[0x3E0];
    f32 *matrix0;
    f32 *matrix1;
} Game1ED90CActor;

typedef struct {
    Game215960Command **original;
    Game215960Command *copies[4];
    u8 count;
    u8 flags;
    u8 pad16[6];
    void *field1C;
    void *field20;
    Game1ED90CActor *actor;
    f32 matrix0[16];
    f32 matrix1[16];
} Game1ED90CObject;

typedef struct Game215960Sprite {
    u8 *resource;
    u8 unk_4[2];
    u16 width;
    u16 height;
    u8 format;
    u8 size;
} Game215960Sprite;

typedef struct GameEADFCPowers { s32 value[7]; } GameEADFCPowers;

Game215960Command *func_151EB06C(Game215960Command *);
Game215960Command *func_151EB930(Game215960Command *);
Game215960Command *func_151EBB50(Game215960Command *);
Game215960Command *func_151EC1F0(Game215960Command *);
Game215960Command *func_151EC3E8(Game215960Command *);
Game215960Command *func_151ED09C(Game215960Command *);
s32 func_151EB96C(s32);
s32 func_151EC178(s32);

/* This unit's .data from 0x8008FFC0 (maintainer ruling 2026-12-12, one end fixed):
 * mode callback tables, a display list, the shared sprite record and the digit tables. */
Game215960Callback D_8008FFC0[13] = {
    (Game215960Callback)func_151EB06C, 0, 0, (Game215960Callback)func_151EC3E8, 0, 0,
    (Game215960Callback)func_151EB930, 0, 0, 0, 0, (Game215960Callback)func_151EBB50, 0,
};
Game215960Dispatch D_8008FFF4[13] = {
    0, (Game215960Dispatch)func_151EC178, (Game215960Dispatch)func_151EC1F0, 0,
    (Game215960Dispatch)func_151ED09C, 0, 0, 0, (Game215960Dispatch)func_151EB96C, 0, 0, 0, 0,
};
Gfx D_80090028[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetEnvColor(255, 255, 255, 255),
    gsDPSetCombineLERP(TEXEL0, 0, ENVIRONMENT, 0, ENVIRONMENT, 0, TEXEL0, 0,
                       TEXEL0, 0, ENVIRONMENT, 0, ENVIRONMENT, 0, TEXEL0, 0),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PRIM | G_RM_XLU_SURF | G_RM_XLU_SURF2),
    gsSPEndDisplayList(),
};
Game1ED90CObject *D_80090058 = NULL;
Game1ED90CObject *D_8009005C = NULL;
Game215960Sprite D_80090060 = { (u8 *)0x7BC, { 1, 0 }, 32, 32, 0, 3 };
u8 D_8009006C[4] = { 1, 8, 15, 21 };
u8 D_80090070[4] = { 0, 8, 16, 0 };
s32 D_80090074[10] = { 0x8B2, 0x890, 0x8AB, 0x8A8, 0x882, 0x881, 0x8A2, 0x8A1, 0x880, 0x88F };
GameEADFCPowers D_8009009C = { { 1, 10, 100, 1000, 10000, 100000, 1000000 } };

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#undef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#undef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

Game215960Command *func_151ED1E0(Game215960Command *);
extern s32 D_8003C8E0;
extern s32 D_80000300;
extern s8 D_8008FD90;
extern u8 D_800BE616;
extern u8 D_800BE740;
extern s8 D_800E0BD3;
extern Game215960State *D_800E0BD8;
extern u8 D_800E0B94;

void *func_151E84B0(void *arg0) {
    s32 effect = 0;
    Game215960Dispatch callback;

    D_8003C8E0 = 0x09000001;
    arg0 = func_151ED1E0(arg0);
    callback = D_8008FFF4[D_800E0B94];
    if (callback != 0) {
        arg0 = callback(arg0);
    }
    if (D_80000300 != 0) {
        if ((D_800BE616 != 0) && (D_8008FD90 >= 2)) {
            if ((D_800BE740 & 0xF) == 0) {
                if (D_800E0BD3 == 1) {
                    effect = 0x33;
                } else if (D_800E0BD3 == 2) {
                    effect = 0x16;
                }
            }
        } else if ((D_800BE740 & 1) == 0) {
            if (D_800E0BD3 == 1) {
                effect = 0x32;
            } else if (D_800E0BD3 == 2) {
                effect = 0x15;
            }
        }
    }
    if (effect != 0) {
        func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
        func_15042D94(0x94, 0xC8, 0x81, ((u8 **)D_800E0BD8)[effect]);
    }
    D_8003C8E0 = 0;
    return arg0;
}

extern s32 D_8003C8E0;
extern u8 D_800BE9C0;
extern s32 D_800BE9C8[];
extern s32 D_800BEBA4;
extern u8 D_800E0B94;
extern s16 D_800E0C78;

s32 func_151E8620(s32 arg0) {
    Game215960Callback callback;
    s32 original;
    s32 result;
    u8 mode;

    mode = D_800E0B94;
    original = arg0;
    D_8003C8E0 = 0x09000000;
    callback = D_8008FFC0[mode];
    if (callback != 0) {
        arg0 = callback(arg0, (s32) callback);
    }
    if (D_800E0B94 != 0) {
        D_80090058 = 0;
        D_800E0C78 = 0;
    }
    D_8003C8E0 = 0;
    if (D_800BEBA4 < ((arg0 - D_800BE9C8[D_800BE9C0]) >> 3)) {
        result = 1;
    } else {
        result = 0;
    }
    if (result != 0) {
        return original;
    }
    return arg0;
}
extern f32 D_8008FE1C;
extern f32 D_8008FE20;

Game215960Command *func_151E86E4(Game215960Command *arg0, s32 xl, s32 yl, s32 xh, s32 yh, s32 tile, s32 sStart, s32 tStart, s32 dsdx, s32 dtdy) {
    f32 sx;
    f32 sy;

    if (D_8008FE1C != 1.0f) {
        sx = D_8008FE1C;
        sy = D_8008FE20;
        xl *= sx;
        xh *= sx;
        yl *= sy;
        yh *= sy;
        dsdx /= sx;
        dtdy /= sy;
    }
    { Game215960Command *command = arg0++; command->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(MAX((s16)(xh), 0), 12, 12) | _SHIFTL(MAX((s16)(yh), 0), 0, 12)); command->w1 = (_SHIFTL((tile), 24, 3) | _SHIFTL(MAX((s16)(xl), 0), 12, 12) | _SHIFTL(MAX((s16)(yl), 0), 0, 12)); { Game215960Command *command = arg0++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = (u32)((_SHIFTL(((sStart) - (((s16)(xl) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)(xl) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)(xl) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((tStart) - (((yl) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)(yl) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)(yl) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); } { Game215960Command *command = arg0++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = (u32)((_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); } }
    return arg0;
}

typedef struct Game215960Link {
    u8 unk_00[0x75];
    u8 mode;
    u8 unk_76[0xB2];
    u8 flags;
} Game215960Link;

typedef struct Game215960Actor {
    u8 unk_00[0x14];
    f32 x;
    u8 unk_18[4];
    f32 z;
    u8 unk_20[0x108];
    u8 team;
    u8 unk_129[0x13];
    u8 carrying;
    u8 unk_13D[0x1A7];
    s32 holding;
    u8 unk_2E8[0x34];
    Game215960Link *link;
    u8 unk_320[0xC];
} Game215960Actor;

s32 func_150859AC(s16, s16);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_15086D48(s32);
s32 func_1510D0EC(s32, s32 *, s32, s32);
Game215960Command *func_151E86E4(Game215960Command *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
Game215960Command *func_151E966C(Game215960Command *, s32, s32, s8, u8);
Game215960Command *func_151E9D18(Game215960Command *, s32, s32);
extern s32 D_80082FA0;
extern s8 D_8008FD8C;
extern u16 D_8008FDBC;
extern u16 D_8008FDC0;
extern u8 D_800ABA90[][4];
extern f32 D_800ABAD8;
extern s32 D_800BE9AC;
extern u8 D_800CC2D0[];
extern s8 D_800E0BB0;
extern u16 D_800E0BCC;
extern u8 D_D10[];
extern u8 D_D14[];
extern u8 D_D16[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151E89A0 CURRENT (23535) */
Game215960Command *func_151E89A0(Game215960Command *arg0, s32 arg1, s32 arg2) {
    s32 texture;
    s32 x;
    s32 y;
    s32 i;
    Game215960Actor *actor;
    Game215960Link *link;
    s32 j;
    s32 spacing;
    s32 score;
    s32 divisor;
    s32 team;
    s32 started;
    s32 done;
    s32 digit;
    s32 left;
    u8 near;
    u8 flags;
    u8 *color;
    s32 resource;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 size;
    s32 row;
    s32 column;

    flags = 0;
    D_8008FDBC &= ~0x10;
    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    { Game215960Command *command = arg0++; command->w1 = 0xFFFFF3F9; command->w0 = 0xFC12FE25; }
    if (D_80082FA0 == 0) {
        y = 0x320;
    } else {
        y = 0x198;
    }
    spacing = 0x124;
    if (D_800E0BB0 > 0) {
        spacing = 0x124 / D_800E0BB0;
    }
    D_800E0BCC = 0;
    near = 0;
    team = -1;
    for (i = 0, actor = (Game215960Actor *)D_800CC2D0; i < D_8008FD8C; i++, actor++) {
        link = actor->link;
        if (actor->carrying != 0 || (link->flags & 0x20)) {
            team = actor->team;
            D_800E0BCC |= 1 << i;
        }
        if (team != -1 && (D_8008FDC0 & 0x8000)) {
            if (team == 0) {
                flags |= 2;
            } else {
                flags |= 1;
            }
            team = -1;
        }
        if (actor->team == 1 && actor->holding != 0 && (D_8008FDC0 & 0x4000)) {
            flags |= 4;
        }
        if ((link->mode & 0x7F) == 0x25) {
            func_15086CBC(func_15086D48(0x49), &dx, &dy, &dz);
            dx -= actor->x;
            dz -= actor->z;
            dz = dx * dx + dz * dz;
            if (dz < D_800ABAD8) {
                near = 1;
                D_8008FDBC |= 0x10;
            }
            D_800E0BCC |= 1 << i;
        }
    }
    texture = 0;
    if ((D_800BE9AC & 0x1F) < 11) {
        D_800E0BCC = 0;
        near = 0;
        team = -1;
        flags = 0;
    }
    if (D_8008FDC0 & 9) {
        texture = func_1510D0EC((s32)D_D14, NULL, 3, 0);
        if (texture != (s32)0x80000000) {
            { Game215960Command *command = arg0++; command->w1 = texture; command->w0 = 0xFD180000; }
            { Game215960Command *command = arg0++; command->w1 = 0x07094250; command->w0 = 0xF5180000; }
            { Game215960Command *command = arg0++; command->w1 = 0; command->w0 = 0xE6000000; }
            { Game215960Command *command = arg0++; command->w1 = 0x073FF000; command->w0 = 0xF3000000; }
            { Game215960Command *command = arg0++; command->w1 = 0; command->w0 = 0xE7000000; }
            { Game215960Command *command = arg0++; command->w0 = 0xF5181000; command->w1 = 0x00094250; }
            { Game215960Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x0007C07C; }
            { Game215960Command *command = arg0++; command->w0 = 0xEF002C3F; command->w1 = 0x00504244; }
        } else {
            texture = 0;
        }
    }
    if ((D_8008FDC0 & 8) && texture != 0) {
        x = spacing >> 1;
        for (j = 0; j < D_800E0BB0; j++) {
            started = 0;
            done = 0;
            score = func_150859AC(j, 6);
            { Game215960Command *command = arg0++; command->w1 = 0; command->w0 = 0xE7000000; }
            {
                Game215960Command *command = arg0++;

                command->w0 = 0xFB000000;
                color = D_800ABA90[j];
                command->w1 = (color[2] << 8) | (color[0] << 24) | (color[1] << 16) | (arg2 & 0xFF);
            }
            left = (x + 10) * 4;
            arg0 = func_151E86E4(arg0, (x + 3) * 4, y, left, y + 0x1C, 0, 0x1C0, 0x200, 0x400, 0x400);
            for (divisor = 10000; !done; divisor /= 10) {
                digit = score / divisor;
                if (digit != 0 || started || divisor == 1) {
                    started = 1;
                    arg0 = func_151E86E4(arg0, left, y, left + 0x14, y + 0x1C, 0, D_8009006C[digit & 3] << 5,
                                         D_80090070[digit >> 2] << 5, 0x400, 0x400);
                    left += 0x18;
                }
                score %= divisor;
                if (divisor == 1) {
                    done = 1;
                }
            }
            x += spacing;
        }
    }
    if (D_8008FDC0 & 1) {
        arg0 = func_151E966C(arg0, y, team, 0, 1);
    }
    if (near || team != -1) {
        if (D_8008FDC0 & 0x4000) {
            resource = (s32)D_D16 + 1;
        } else {
            resource = (s32)D_D16;
        }
        texture = func_1510D0EC(resource, NULL, 3, 0);
        if (texture != (s32)0x80000000) {
            { Game215960Command *command = arg0++; command->w0 = 0xFD500000; command->w1 = texture; }
            { Game215960Command *command = arg0++; command->w0 = 0xF5500000; command->w1 = 0x07098260; }
            { Game215960Command *command = arg0++; command->w1 = 0; command->w0 = 0xE6000000; }
            { Game215960Command *command = arg0++; command->w1 = 0x073FF000; command->w0 = 0xF3000000; }
            { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game215960Command *command = arg0++; command->w1 = 0x00098260; command->w0 = 0xF5400800; }
            { Game215960Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
            { Game215960Command *command = arg0++; command->w1 = texture + 0x800; command->w0 = 0xFD100000; }
            { Game215960Command *command = arg0++; command->w1 = 0; command->w0 = 0xE6000000; }
            { Game215960Command *command = arg0++; command->w1 = 0x0603C000; command->w0 = 0xF0000000; }
            { Game215960Command *command = arg0++; command->w0 = 0xEF00AC3F; command->w1 = 0x00504244; }
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = (arg2 & 0xFF) | ~0xFF; }
            if (near) {
                arg0 = func_151E86E4(arg0, 0x238, 0xC, 0x268, 0x48, 0, 0x640, 0x660, 0x400, 0x400);
            }
            if (team != -1) {
                if (D_8008FDC0 & 0x4000) {
                    arg0 = func_151E86E4(arg0, 0x220, 0xC, 0x250, 0x48, 0, 0x600, 0x540, 0x400, 0x400);
                } else {
                    row = 0;
                    if (D_8008FDC0 & 1) {
                        column = 0x1A;
                    } else {
                        column = 0x26;
                        row = 0xB;
                    }
                    arg0 = func_151E86E4(arg0, 0x238, (row + 3) * 4, 0x268, (row + 14) * 4, 0, 0x640, column << 5, 0x400,
                                         0x400);
                }
            }
        }
    }
    size = 0x20;
    if (flags != 0) {
        if (flags & 4) {
            resource = (s32)D_D10 + 1;
            size = 0x10;
        } else {
            resource = (s32)D_D10;
        }
        texture = func_1510D0EC(resource, NULL, 3, 0);
        if (texture != (s32)0x80000000) {
            { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game215960Command *command = arg0++; command->w1 = texture; command->w0 = 0xFD180000; }
            { Game215960Command *command = arg0++; command->w1 = 0x07094250; command->w0 = 0xF5180000; }
            { Game215960Command *command = arg0++; command->w1 = 0; command->w0 = 0xE6000000; }
            {
                Game215960Command *command = arg0++;

                command->w0 = 0xF3000000;
                command->w1 = ((MIN((size << 5) - 1, 0x7FF) & 0xFFF) << 12) | 0x07000000;
            }
            { Game215960Command *command = arg0++; command->w1 = 0; command->w0 = 0xE7000000; }
            { Game215960Command *command = arg0++; command->w1 = 0x00094250; command->w0 = ((((size * 2 + 7) >> 3) & 0x1FF) << 9) | 0xF5180000; }
            { Game215960Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = ((((size - 1) * 4) & 0xFFF) << 12) | 0x7C; }
            { Game215960Command *command = arg0++; command->w0 = 0xEF000C3F; command->w1 = 0x00504244; }
            { Game215960Command *command = arg0++; command->w1 = 0xFFFFFFFF; command->w0 = 0xFB000000; }
            if (flags & 1) {
                arg0 = func_151E86E4(arg0, 0xA0, y - 0x10, 0xE0, y - 0x10 + 0x40, 0, 0, 0x200, 0x400, 0x400);
            }
            if (flags & 2) {
                arg0 = func_151E86E4(arg0, 0x3B0, y - 0x10, 0x3F0, y - 0x10 + 0x40, 0, 0x200, 0x200, 0x400, 0x400);
            }
            if (flags & 4) {
                arg0 = func_151E86E4(arg0, 0x250, 0xC, 0x280, 0x48, 0, 0, 0x200, 0x400, 0x400);
            }
        }
    }
    if (D_8008FDC0 & 0x6340) {
        arg0 = func_151E9D18(arg0, y, 1);
    }
    return arg0;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151E89A0 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_215960/func_151E89A0.s")
s32 func_150859AC(s16, s16);
s32 func_1510D0EC(s32, s32 *, s32, s32);
Game215960Command *func_151E86E4(Game215960Command *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s8 D_80087268;
extern s8 D_8008FD8C;
extern u8 D_800ABA90[][4];
extern s16 D_800E0AA0[];
extern s8 D_800E0BB0;
extern s8 D_800E0C00[];
extern u8 D_D14[];
extern u8 D_D16[];

Game215960Command *func_151E966C(Game215960Command *arg0, s32 arg1, s32 arg2, s8 arg3, u8 arg4) {
    s8 hidden;
    s32 texture;
    s32 i;
    s32 j;
    s32 score;
    s32 left;
    s32 x;
    s32 spacing;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0xDC that no instruction touches; without this local (icon reusing texture) the frame is 0xF8 not 0x100 (score 270)
    s32 icon;
    u8 *color;

    hidden = 0;
    if (arg3 != 0) {
        texture = func_1510D0EC((s32)D_D14, NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return arg0;
        }
        gDPPipeSync(arg0++);
        gDPSetCombine(arg0++, 0x12FE25, 0xFFFFF3F9);
        gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(arg0++, 0x2C3F, 0x504244);
    }
    spacing = 0x124;
    if (D_800E0BB0 > 0) {
        spacing = 0x124 / D_800E0BB0;
    }
    // RULE-EXCEPTION: test form, both arg4 tests are written `if (arg4)`; `if (arg4 != 0)` scores 608
    if (arg4) {
        hidden = 0xF;
        for (i = 0; i < D_8008FD8C; i++) {
            if (func_150859AC(i, 3) != 0) {
                hidden &= ~(1 << D_800E0C00[i]);
            }
        }
    }
    x = spacing >> 1;
    for (i = 0; i < D_800E0BB0; i++) {
        if (arg4) {
            score = func_150859AC(i, 6);
            D_800E0AA0[i] = score;
        } else {
            score = D_800E0AA0[i];
        }
        if (!(hidden & (1 << i))) {
            if (i == arg2) {
                score++;
            }
            gDPPipeSync(arg0++);
            // RULE-EXCEPTION: index form, the byte offset (i << 2) keeps the colour address out of loop-invariant/strength-reduction (reference computes it after the i == arg2 test at +0x2C4); D_800ABA90[i] here scores 1315 and i * 4 scores 1375. Only loop 1 needs it: loop 2 indexes D_800ABA90[i] (the pointer form there also scores 0)
            color = (u8 *)D_800ABA90 + (i << 2);
            gDPSetEnvColor(arg0++, color[0], color[1], color[2], 0xFF);
            left = x - D_80087268 * 4;
            for (j = 0; j < D_80087268; j++) {
                if (j == score) {
                    gDPPipeSync(arg0++);
                    gDPSetEnvColor(arg0++, 0x40, 0x40, 0x40, 0x40);
                }
                // RULE-EXCEPTION: shift form, the call arguments keep << 2; left * 4 and (left + 7) * 4 score 4036 (the (x - 8) << 2 pair below as * 4 scores 936)
                arg0 = func_151E86E4(arg0, left << 2, arg1, (left + 7) << 2, arg1 + 0x1C, 0, 0x1C0, 0x200, 0x400, 0x400);
                left += 8;
            }
        }
        x += spacing;
    }
    if (hidden != 0) {
        icon = func_1510D0EC((s32)D_D16 + 1, NULL, 3, 0);
        if (icon == (s32)0x80000000) {
            return arg0;
        }
        gDPPipeSync(arg0++);
        gDPLoadTextureBlock_4bS(arg0++, icon, G_IM_FMT_CI, 64, 64, 0, G_TX_CLAMP, G_TX_CLAMP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetTextureImage(arg0++, G_IM_FMT_RGBA, G_IM_SIZ_16b, 1, icon + 0x800);
        gDPLoadSync(arg0++);
        gDPLoadTLUTCmd(arg0++, 6, 15);
        gDPSetOtherMode(arg0++, 0xAC3F, 0x504244);
        x = spacing >> 1;
        for (i = 0; i < D_800E0BB0; i++) {
            if (hidden & (1 << i)) {
                gDPPipeSync(arg0++);
                gDPSetEnvColor(arg0++, D_800ABA90[i][0], D_800ABA90[i][1], D_800ABA90[i][2], 0xFF);
                arg0 = func_151E86E4(arg0, (x - 8) << 2, arg1 - 0x18, (x + 8) << 2, arg1 + 0x28, 0, 0x600, 0x280, 0x400, 0x400);
            }
            x += spacing;
        }
    }
    gDPPipeSync(arg0++);
    return arg0;
}
typedef struct Game215960PlayerStats {
    u8 unk_0[0x1AA];
    s16 unk_1AA;
} Game215960PlayerStats;

typedef struct Game215960PlayerSlot {
    Game215960PlayerStats *stats;
    u8 unk_4[0x328];
} Game215960PlayerSlot;

typedef struct Game215960MenuPlayer {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
} Game215960MenuPlayer;

typedef struct {
    f32 amount;
    u8 pad04[4];
    f32 transition;
    f32 unk_0C;
    u8 pad10[0x10];
    u16 buttons;
    u8 pad22[0xA];
    s8 selection;
    u8 pad2D[0x11];
    s8 mode;
    u8 pad3F[1];
    s8 unk_40;
    s8 unk_41;
    s8 rules;
    u8 pad43[3];
    s16 scores[4];
    u8 pad4E[0x16];
    Game215960MenuPlayer players[4];
} Game215960Menu;

extern Game215960Menu *D_8008FDD4;
extern u16 D_8008FDC0;
extern s8 D_8008FD8C;
extern u8 D_D10[];
extern s16 D_800E0AA0[];
extern s8 D_800E0C00[];
extern u8 D_800CC2D0[];
extern u8 D_800ABAA0[], D_800ABAA4[];
s32 func_150859AC(s16, s16);
s32 func_1510D0EC(s32, s32 *, s32, s32);
Game215960Command *func_151E86E4(Game215960Command *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

Game215960Command *func_151E9D18(Game215960Command *arg0, s32 arg1, s32 arg2) {
    s32 texture;
    s32 t;
    s32 resource;
    s32 width;
    s32 red;
    s32 blue;
    s32 score;
    s32 y;
    s32 leftS;
    s32 rightS;
    s32 i;
    s32 flags;

    y = arg1 - 0x10;
    if ((D_8008FDC0 & 0x4000) || D_8008FDD4->rules == 8) {
        if (D_8008FDD4->rules == 8) {
            resource = (s32)(D_D10 + 2);
        } else {
            resource = (s32)(D_D10 + 1);
        }
        width = 16;
        leftS = 0;
        rightS = 0x200;
    } else {
        resource = (s32)D_D10;
        width = 32;
        leftS = 0x200;
        rightS = 0;
    }
    texture = func_1510D0EC(resource, NULL, 3, 0);
    if (texture == (s32)0x80000000) {
        return arg0;
    }
    gDPPipeSync(arg0++);
    gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, width, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetOtherMode(arg0++, 0xC3F, 0x504244);
    gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, 0xFF);
    t = 0;
    red = 0;
    blue = 0;
    if (arg2 != 0) {
        flags = D_8008FDC0;
        if (flags & 0x6040) {
            red = func_150859AC(0, 6);
            blue = func_150859AC(1, 6);
        } else if (flags & 0x100) {
            u8 *player = D_800CC2D0;


            for (i = 0; i < D_8008FD8C; i++) {
                score = func_150859AC(i, 3);
                if (score < 0) {
                    score = 0;
                }
                if (player[0x128] == 0) {
                    red += score;
                } else {
                    blue += score;
                }
                player += 0x32C;
            }
        } else {
            t = 0x200;
            for (i = 0; i < D_8008FD8C; i++) {
                score = D_8008FDD4->scores[i];
                if (score < 0) {
                    score = 0;
                }
                if (D_800E0C00[i] == 0) {
                    red += score;
                } else {
                    blue += score;
                }
            }
        }
        D_800E0AA0[0] = red;
        D_800E0AA0[1] = blue;
    } else {
        red = D_800E0AA0[0];
        blue = D_800E0AA0[1];
    }
    arg0 = func_151E86E4(arg0, 0x108, y, 0x148, y + 0x40, 0, leftS, t, 0x400, 0x400);
    arg0 = func_151E86E4(arg0, 0x318, y, 0x358, y + 0x40, 0, 0, t + rightS, 0x400, 0x400);
    func_1504332C(0xC0, 0xC0, 0xC0, 0xFF);
    func_15042D94(0x4F, (y >> 2) + 1, 0x80, D_800ABAA0, blue);
    func_15042D94(0xD3, (y >> 2) + 1, 0x80, D_800ABAA4, red);
    return arg0;
}
Game215960Command *func_151E966C(Game215960Command *, s32, s32, s8, u8);
extern s8 D_80087270[];
extern s8 D_8008FD7C;
extern s8 D_8008FDC8;
extern s8 D_8008FE44[];
extern u8 D_800ABAA8[], D_800ABAAC[], D_800ABAB0[], D_800ABAB8[], D_800ABABC[], D_800ABAC0[], D_800ABAC4[];
extern Game215960PlayerSlot D_800CC5EC[];
extern s8 D_800E0AC0[];
extern s16 D_800E0AD0[];
extern u8 D_843[], D_887[], D_888[];

Game215960Command *func_151EA15C(Game215960Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 texture;
    s32 i;
    s32 y;
    s32 frame;
    u8 alpha;
    s32 x;
    s32 left;
    s32 top;
    s32 base;
    s32 percent;
    s32 total;
    s32 column;
    s32 team;
    s8 showZero;
    s8 loaded;
    s8 teams;
    s8 rank;

    if (D_8008FDD4->rules == 11 || D_8008FDD4->rules == 12) {
        if (arg3 != 0) {
            return arg0;
        }
        gDPPipeSync(arg0++);
        gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, arg2);
        gDPSetCombine(arg0++, 0x12D225, 0xFFA7FFFF);
        texture = func_1510D0EC((s32)D_843, NULL, 3, 0);
        if (texture == (s32)0x80000000) {
            return arg0;
        }
        gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(arg0++, 0x2C3F, 0x504244);
        y = 0x48;
        for (i = 0; i < 4; i++) {
            if (D_8008FE44[i] >= 0) {
                frame = D_8008FE44[i] & 3;
                arg0 = func_151E86E4(arg0, 0x120, (y - 2) << 2, 0x160, (y + 0xE) << 2, 0, (frame & 1) << 9, (frame >> 1) << 9, 0x400, 0x400);
                y += 0x12;
            }
        }
        return arg0;
    }
    y = arg1;
    if (D_8008FDC0 & 1) {
        x = 0x1A;
    } else {
        x = 0x34;
    }
    if (D_800E0B94 != 0 && D_8008FDC8 != 0) {
        y = arg1 - 0x28;
    }
    alpha = arg2;
    func_1504332C(0xFF, 0xFF, 0xFF, alpha);
    if (D_800E0BD3 == 2) {
        base = 9;
        teams = 1;
    } else {
        base = 0x5E;
        teams = 0;
    }
    if (D_8008FDD4->rules == 8) {
        showZero = 0;
    } else {
        showZero = 1;
    }
    gDPPipeSync(arg0++);
    gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, arg2);
    gDPSetCombine(arg0++, 0x12D225, 0xFFA7FFFF);
    loaded = 0;
    for (i = 0; i < 4; i++) {
        if (D_8008FE44[i] >= 0 && D_80087270[i] != 10) {
            team = D_800E0C00[i];
            if (team != 0 || (team == 0 && showZero != 0)) { // RULE-EXCEPTION: redundant condition; the reference tests team twice (bnez s6 at 0x1EA4E8 and 0x1EA4F0), cf. game_50D80.c
                if (!loaded) {
                    texture = func_1510D0EC((s32)D_887, NULL, 3, 0);
                    if (texture == (s32)0x80000000) {
                        return arg0;
                    }
                    gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                    gDPSetOtherMode(arg0++, 0xC3F, 0x504244);
                    left = (x - 0x28) << 2;
                    if (D_8008FDC0 & 1) {
                        top = (y - 0x11) << 2;
                        arg0 = func_151E86E4(arg0, left + 0x1D4, top, left + 0x214, top + 0x40, 0, 0x200, 0, 0x400, 0x400);
                        left += 0x78;
                    }
                    top = (y - 0x11) << 2;
                    left += 0x1D4;
                    if (D_8008FDD4->rules == 1) {
                        left -= 0x78;
                    }
                    arg0 = func_151E86E4(arg0, left + 0x164, top, left + 0x1A4, top + 0x3C, 0, 0, 0x200, 0x400, 0x400);
                    if (D_8008FDD4->rules == 1) {
                        left += 0x78;
                    }
                    gDPPipeSync(arg0++);
                    texture = func_1510D0EC((s32)D_888, NULL, 3, 0);
                    if (texture == (s32)0x80000000) {
                        return arg0;
                    }
                    gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                    arg0 = func_151E86E4(arg0, left, top, left + 0x40, top + 0x40, 0, 0x200, 0, 0x400, 0x400);
                    left += 0x74;
                    arg0 = func_151E86E4(arg0, left, top, left + 0x40, top + 0x40, 0, 0, 0, 0x400, 0x400);
                    if (D_8008FDD4->rules != 1) {
                        left += 0x4C;
                        arg0 = func_151E86E4(arg0, left, top, left + 0x80, top + 0x40, 0, 0, 0x200, 0x400, 0x400);
                    }
                    gDPPipeSync(arg0++);
                    texture = func_1510D0EC((s32)D_843, NULL, 3, 0);
                    if (texture == (s32)0x80000000) {
                        return arg0;
                    }
                    gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                    gDPSetOtherMode(arg0++, 0x2C3F, 0x504244);
                    loaded = 1;
                }
                func_1504332C(D_800ABA90[team][0], D_800ABA90[team][1], D_800ABA90[team][2], alpha);
                percent = 0;
                frame = D_8008FE44[i] & 3;
                arg0 = func_151E86E4(arg0, (x + 8) << 2, (y - 2) << 2, (x + 0x18) << 2, (y + 0xE) << 2, 0, (frame & 1) << 9, (frame >> 1) << 9, 0x400, 0x400);
                if (arg3 != 0) {
                    total = D_800CC5EC[i].stats->unk_1AA;
                } else {
                    total = D_8008FDD4->players[i].unk_8;
                }
                if (total > 0) {
                    percent = D_8008FDD4->players[i].unk_2 * 100 / total;
                }
                if (percent >= 10000) {
                    percent = 9999;
                }
                if (D_8008FDC8 != 0) {
                    team = i;
                }
                column = x;
                rank = D_800E0AC0[team] - 1;
                if (rank < 0) {
                    rank = 0;
                }
                func_15042D94(column + 0x3C, y, 0x81, D_800ABAA8, ((u8 **)D_800E0BD8)[rank + base]);
                if (D_8008FDC0 & 1) {
                    func_15042D94(column + 0x54, y, 0x81, D_800ABAAC, D_800E0AA0[team]);
                    column = x + 0x1E;
                }
                column += 0x58;
                func_15042D94(column, y, 0x81, D_800ABAB0, percent);
                column += 0x1A;
                func_15042D94(column, y, 0x81, D_800ABAB8, D_8008FDD4->scores[i]);
                column += 0x1E;
                if (D_8008FDD4->rules != 1) {
                    if (D_80087270[i] == 9 || (i == 0 && D_8008FD7C == 9)) {
                        func_15042D94(column, y, 0x81, D_800ABABC);
                    } else {
                        func_15042D94(column, y, 0x81, D_800ABAC0, D_8008FDD4->players[i].unk_6);
                    }
                    column += 0x1E;
                }
                func_15042D94(column, y, 0x81, D_800ABAC4, D_800E0AD0[i]);
                y += 0xF;
            }
        }
    }
    if (D_8008FDC0 & 0x6340) {
        // RULE-EXCEPTION: layout, splitting the statement changes the bytes
        { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
        gDPSetCombine(arg0++, 0x12FE25, 0xFFFFF3F9);
        arg0 = func_151E9D18(arg0, 0x320, teams);
    }
    if (arg3 != 0 && (D_8008FDC0 & 1)) {
        arg0 = func_151E966C(arg0, 0x320, -1, 1, teams);
    }
    return arg0;
}
s32 func_1510D0EC(s32, s32 *, s32, s32);
Game215960Command *func_151E86E4(Game215960Command *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

Game215960Command *func_151EADFC(Game215960Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    s32 digit;
    s32 started;
    s32 texture;
    GameEADFCPowers powers;

    powers = D_8009009C;
    arg1 <<= 2; arg2 <<= 2;
    if (arg3 >= 10000000) {
        arg3 = 9999999;
    }
    started = 0;
    if (arg3 < 0) {
        arg3 = 0;
    }
    for (i = 6; i >= 0; i--) {
        digit = arg3 / powers.value[i];
        arg3 %= powers.value[i];
        if (digit > 0 || started != 0 || i == 0) {
            texture = func_1510D0EC(D_80090074[digit], NULL, 3, 0);
            started = 1;
            if (texture != (s32)0x80000000) {
                gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                arg0 = func_151E86E4(arg0, arg1, arg2, arg1 + 0x80, arg2 + 0x80, 0, 0, 0, 0x400, 0x400);
            }
            arg1 += 0x60;
        }
    }
    return arg0;
}

typedef struct Game215960Settings {
    u8 unk_00[0x19];
    u8 flags;
} Game215960Settings;

typedef struct Game215960Scene {
    u8 unk_00[8];
    u8 mode;
    u8 selection;
} Game215960Scene;

typedef struct Game215960Progress {
    u8 unk_00[0x64];
    s32 stage;
} Game215960Progress;

typedef struct Game215960View {
    u8 unk_00[4];
    f32 width;
    f32 height;
} Game215960View;

s8 func_151E564C(void);
Game215960Command *func_151E89A0(Game215960Command *, s32, s32);
void func_151EDB58(void *);
void func_1510D694(s32);
s32 func_1509BE40(s32, s32, s32, ...);
void *func_1509B570(s32);
Game215960Command *func_150900F0(Game215960Command *, s32);
void func_151EF954(void *, f32, f32, f32, f32, f32, f32, f32);
Game1ED90CObject *func_151ED90C(s32, s32, s32, f32);
Gfx *func_151EDBDC(Gfx *, Game1ED90CObject *, f32, f32, f32);
Game215960Command *func_151ED430(Game215960Command *, void *, s32, s32, s32, s32, f32, s32);
extern s16 D_8008FDCC;
extern Game215960Settings *D_800D2E4C;
extern s8 D_8008FEF0;
extern s8 D_8008FDA8;
extern u8 D_800BEAC0;
extern u8 D_800BEAC1;
extern Game215960Scene *D_800B0DF0;
extern s32 *D_800891BC[];
extern s32 D_800BE9F0;

extern u8 D_7D3[], D_7D4[], D_7F1[], D_7F2[], D_7FC[], D_80E[], D_82F[], D_830[];
extern u8 D_800C35EA;
extern s16 D_800C3C9E;
extern Game215960View *D_800BE628;
extern u8 D_800E0C38[];
extern s16 D_800E0C30;
extern f32 D_800ABADC;
extern f32 D_800ABAE0;
extern f32 D_800ABAE4;

Game215960Command *func_151EB06C(Game215960Command *arg0) {
    s32 timer;
    s32 value;
    s32 offset;
    s32 showValue;
    s32 i;
    s32 start;
    s32 id;
    s32 stage;
    s8 frames;
    s32 status;
    Game215960Progress *progress;
    s32 showTimer;
    static s8 D_800900B8 = 0;

    showTimer = (D_800D2E4C->flags & 4) != 0 || D_8008FDA8 < 0;
    if (D_800BE616 != 0 && D_800BEAC0 == 0 && D_800BEAC1 == 0) {
        if (func_151E564C() == 0 || D_8008FDD4->rules == 1) {
            arg0 = func_151E89A0(arg0, 0, 0xFF);
        }
    } else {
        D_800E0C78 = 0;
    }
    if (D_800BEAC0 == 0 || D_8008FEF0 != 0) {
        if (D_80090058 != 0) {
            func_151EDB58(D_80090058);
            func_151EDB58(D_8009005C);
            D_80090058 = 0;
        }
        D_8008FDCC = 0;
        D_800900B8 = 0;
        return arg0;
    }
    if (D_800B0DF0->mode == 4 && D_800900B8 == 0) {
        if (D_800BE9F0 == 0x13) {
            extern u8 D_1647[], D_1648[], D_1653[], D_1654[];

            id = D_800891BC[D_800B0DF0->selection][2];
            for (i = 0; i < 0x48; i++, id++) {
                if (id != (s32)D_1647 && id != (s32)D_1648 && id != (s32)(D_1648 + 1) &&
                    id != (s32)D_1653 && id != (s32)D_1654 && id != (s32)(D_1654 + 1)) {
                    func_1510D694(id);
                }
            }
            start = 0x4E;
        } else {
            start = 0;
        }
        for (i = start; i < 0x168; i++) {
            func_1510D694(D_800891BC[D_800B0DF0->selection][2] + i);
        }
    }
    // RULE-EXCEPTION: frame, the copy has its own home: the reference frame is 0x98 (0x151EB06C addiu $sp,$sp,-0x98) and testing D_800900B8 directly gives 0x90 (scores 340)
    frames = D_800900B8;
    if (frames < 5) {
        D_800900B8++;
        return arg0;
    }
    D_8008FDCC += 0x20;
    if (D_8008FDCC >= 0x100) {
        D_8008FDCC = 0xFF;
    }
    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    gDPSetEnvColor(arg0++, 255, 255, 255, D_8008FDCC);
    {
        extern u8 D_891[];

        D_80090060.resource = D_891;
    }
    func_1510D0EC((s32)D_7D3, &status, 3, 0);
    func_1510D0EC((s32)D_7D4, &status, 3, 0);
    func_1510D0EC((s32)D_7FC, &status, 3, 0);
    func_1510D0EC((s32)(D_7FC + 1), &status, 3, 0);
    func_1510D0EC((s32)D_7F1, &status, 3, 0);
    func_1510D0EC((s32)D_7F2, &status, 3, 0);
    func_1510D0EC((s32)D_82F, &status, 3, 0);
    func_1510D0EC((s32)D_830, &status, 3, 0);
    if (D_800BE616 != 0) {
        func_1510D0EC((s32)D_80E, &status, 3, 0);
        func_1510D0EC((s32)(D_80E + 1), &status, 3, 0);
    }
    if (D_800BE616 == 0) {
        value = func_150859AC(0, 6);
        if (value == 0x7D00) {
            value = 1000000;
        }
        if (func_1509BE40(0, 0x5082, 0x1A) != 0 && func_1509BE40(0, 0x5083, 0x1A) == 0) {
            progress = func_1509B570(0x83);
            if (progress != NULL) {
                stage = progress->stage;
                if (stage == 0) {
                    value = 0;
                } else if (stage < 3) {
                    value = value * stage / 3;
                }
            } else {
                value = 0;
            }
        }
        if (D_800C35EA == 1 && D_800C3C9E != -1) {
            if (D_800C3C9E == 0) {
                value = 0;
            } else {
                if (D_800C3C9E == 0x7D00) {
                    value = 1000000;
                } else {
                    value -= D_800C3C9E;
                }
            }
        }
        if (value > 0) {
            showValue = 1;
        } else {
            showValue = 0;
        }
        arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x3C, 3, 1, 1.0f, 0);
        if (D_80090058 == 0) {
            D_80090058 = func_151ED90C(0xA4, 0x17, 0, 1.0f);
            D_8009005C = func_151ED90C(0xA2, 8, 0, 1.0f);
        }
        { Game215960Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x220404; }
        gDPSetEnvColor(arg0++, 255, 255, 255, 255);
        arg0 = func_150900F0(arg0, 1);
        func_151EF954(D_800E0C38, -(D_800BE628->width * 0.5f), D_800BE628->width * 0.5f, -(D_800BE628->height * 0.5f), D_800BE628->height * 0.5f, 1.0f, D_800ABADC, 1.0f);
        D_800E0C30 = D_8008FDCC;
        if (D_80090058 != 0 && showValue != 0) {
            s32 power;

            power = 10;
            offset = -0x10;
            while (power < value) {
                power *= 10;
                offset -= 0x10;
            }
            arg0 = (Game215960Command *)func_151EDBDC((Gfx *)arg0, D_80090058, offset + -10.0f, -83.0f, D_800ABAE0);
        }
        if (D_8009005C != NULL && showTimer != 0) {
            arg0 = (Game215960Command *)func_151EDBDC((Gfx *)arg0, D_8009005C, 70.0f, 80.0f, D_800ABAE4);
        }
        { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
        gDPSetOtherMode(arg0++, 0x2C3F, 0x504244);
        if (showTimer != 0) {
            timer = func_150859AC(0, 3);
            if (timer != 0) {
                timer--;
            }
            if (timer >= 100) {
                timer = 99;
            }
            gDPSetEnvColor(arg0++, 255, 255, 255, D_8008FDCC);
            arg0 = func_151EADFC(arg0, 0xEC, 0x1E, timer);
        }
        if (showValue != 0) {
            extern u8 D_7F6[];

            gDPPipeSync(arg0++);
            gDPSetEnvColor(arg0++, 255, 255, 255, D_8008FDCC);
            D_80090060.resource = D_7F6;
            arg0 = func_151EADFC(func_151ED430(arg0, &D_80090060, offset + 0xA5, 0xAA, 1, 1, 1.0f, 0), offset + 0xAD, 0x9B, value);
        }
    } else {
        arg0 = func_151EA15C(func_151ED430(arg0, &D_80090060, 0x94, 0x12, 3, 1, 1.0f, 0), 0x85, D_8008FDCC, 1);
    }
    return arg0;
}

s32 D_800900BC[6] = { 0x88C, 0x7F3, 0x7CA, 0x7E1, 0x7DE, 0x7DB };
extern s16 D_8008FDCC;

Game215960Command *func_151EB930(Game215960Command *arg0) {
    if (D_8008FDCC != 0) {
        arg0 = func_151EA15C(arg0, 0x6A, D_8008FDCC, 0);
    }
    return arg0;
}
extern s16 D_800E0A80;
extern s32 D_800E0A90;

s32 func_151EB96C(s32 arg0) {
    s16 alpha;
    s16 index;
    s32 x;
    s32 count;
    s32 firstX;
    u8 opacity;
    s32 spacing;
    u8 *text;

    if (D_800E0A80 < 0) {
        return arg0;
    }
    if (D_800E0A90 < 0x168) {
        alpha = D_800E0A90 * 4;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    } else {
        alpha = 0x1A9 - D_800E0A90;
        alpha = alpha * 4;
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
    }
    index = D_800E0A80;
    count = 0;
    opacity = alpha;
    while (((u8 **)D_800E0BD8)[index][0] != 0x2A) {
        index++;
        count++;
    }
    if (count >= 0xE) {
        spacing = 0xB;
    } else {
        spacing = 0x11;
    }
    func_1504332C(0xFF, 0, 0, opacity);
    index = D_800E0A80;
    x = (0xD0 - count * spacing) >> 1;
    firstX = x;
    text = ((u8 **)D_800E0BD8)[index];
    while (text[0] != 0x2A) {
        func_15042D94(0x94, x, 1, text);
        func_1504332C(0xFF, 0xFF, 0xFF, opacity);
        if (x == firstX) {
            x += 0xC;
        }
        index++;
        text = ((u8 **)D_800E0BD8)[index];
        x += spacing;
    }
    return arg0;
}
void *func_1501A6CC(void *, s32, s32, s32, s32);
void func_150432BC(f32);
Game215960Command *func_151ED430(Game215960Command *, void *, s32, s32, s32, s32, f32, s32);
extern s32 D_800E0A90;
extern s32 D_800BE620;
extern s32 D_800BE624;
extern u8 D_800917F8[];
extern u8 D_800917EC[];
extern u8 D_89C[];
extern u8 D_85D[];
extern f32 D_800ABAE8;

Game215960Command *func_151EBB50(Game215960Command *arg0) {
    s32 alpha;

    alpha = 0xFF - ((D_800E0A90 - 0xF0) << 3);
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game215960Command *command = arg0++; command->w0 = 0xEF082C3F; command->w1 = 0x504340; }
    { Game215960Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFEFB7D; }
    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = 0xFF; }
    arg0 = func_1501A6CC(arg0, 0, 0, D_800BE620, D_800BE624);
    if (D_80000300 == 0) {
        return arg0;
    }
    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    if (D_800E0A90 < 0xF0) {
        f32 scale;
        alpha = 0xFF - ((D_800E0A90 - 0xB4) << 3);
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        scale = (f32)D_800E0A90 / 180.0f + 0.75f;
        if (scale > 1.5f) {
            scale = 1.5f;
        }
        func_150432BC(scale);
        func_1504332C(0xFF, 0, 0, alpha);
        func_15042D94(0x94, 0x69, 1, ((u8 **)D_800E0BD8)[0x238 / 4]);
        func_150432BC(1.0f);
    } else if (D_800E0A90 < 0x21C) {
        if (D_800E0A90 < 0x12C) {
            alpha = (D_800E0A90 - 0xF0) << 3;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        } else {
            alpha = 0xFF - ((D_800E0A90 - 0x1E0) << 3);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        }
        { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha >> 2, 0, 8); }
        arg0 = func_151ED430(arg0, D_800917F8, 0x92, 0x67, 5, 6, 1.0f, 0);
        { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        arg0 = func_151ED430(arg0, D_800917EC, 0x92, 0x1C, 2, 1, 1.0f, 0);
        func_1504332C(0xFF, 0xFF, 0xFF, alpha);
        func_15042D94(0x94, 0x9D, 1, ((u8 **)D_800E0BD8)[0x204 / 4]);
        func_15042D94(0x94, 0xAA, 1, ((u8 **)D_800E0BD8)[0x208 / 4]);
        func_15042D94(0x94, 0xBC, 1, ((u8 **)D_800E0BD8)[0x20C / 4]);
        func_150432BC(D_800ABAE8);
        func_15042D94(0x94, 0x2D, 1, ((u8 **)D_800E0BD8)[0x210 / 4]);
        func_15042D94(0x94, 0x37, 1, ((u8 **)D_800E0BD8)[0x214 / 4]);
        func_15042D94(0x94, 0x41, 1, ((u8 **)D_800E0BD8)[0x218 / 4]);
        func_15042D94(0x94, 0x4B, 1, ((u8 **)D_800E0BD8)[0x21C / 4]);
        func_15042D94(0x94, 0x55, 1, ((u8 **)D_800E0BD8)[0x220 / 4]);
        func_15042D94(0x94, 0x5F, 1, ((u8 **)D_800E0BD8)[0x224 / 4]);
        func_15042D94(0x94, 0x69, 1, ((u8 **)D_800E0BD8)[0x228 / 4]);
        func_15042D94(0x94, 0x73, 1, ((u8 **)D_800E0BD8)[0x22C / 4]);
        func_15042D94(0x94, 0x7D, 1, ((u8 **)D_800E0BD8)[0x230 / 4]);
        func_15042D94(0x94, 0x87, 1, ((u8 **)D_800E0BD8)[0x234 / 4]);
        func_150432BC(1.0f);
        { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        D_80090060.resource = D_89C;
        D_80090060.width = 0x10;
        D_80090060.height = 0x10;
        arg0 = func_151ED430(arg0, &D_80090060, 0xC7, 0xB0, 1, 1, 1.0f, 0);
        D_80090060.width = 0x20;
        D_80090060.height = 0x20;
    } else {
        if (D_800E0A90 < 0x258) {
            alpha = (D_800E0A90 - 0x21C) << 3;
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        } else {
            alpha = 0xFF - ((D_800E0A90 - 0x30C) << 3);
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
        }
        { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(alpha, 0, 8); }
        D_80090060.format = 4;
        D_80090060.size = 1;
        D_80090060.resource = D_85D;
        D_80090060.width = 0x40;
        D_80090060.height = 0x40;
        arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x69, 3, 1, 1.0f, 0);
        D_80090060.width = 0x20;
        D_80090060.height = 0x20;
        D_80090060.format = 0;
        D_80090060.size = 3;
    }
    return arg0;
}

extern s32 D_800E0A90;
extern Game215960State *D_800E0BD8;

s32 func_151EC178(s32 arg0) {
    s32 alpha;

    if (D_800E0A90 >= 0x5DD) {
        alpha = D_800E0A90 - 0x5DC;
        alpha <<= 3;
        if (alpha >= 0x100) {
            alpha = 0xFF;
        }
        func_1504332C(0xFF, 0xFF, 0xFF, alpha);
        func_15042D94(0xDC, 0x130, 1, D_800E0BD8->field_1D0);
    }
    return arg0;
}

/* Raw helper15096934 returns its incoming command pointer plus eight bytes. */
void *func_15096934(void *);
Game215960Command *func_151ED430(Game215960Command *, void *, s32, s32, s32, s32, f32, s32);
extern u8 D_800917F8[];
extern u8 D_80091804[];
extern u8 D_80091810[];
extern s32 D_800BE9F0;
extern s32 D_800E0A74;
extern u8 D_800E0B97;
extern u8 D_800E0B96;

Game215960Command *func_151EC1F0(Game215960Command *arg0) {
    s32 alpha;

    if (D_800BE9F0 == 33) return arg0;
    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    alpha = D_800E0A90;
    if (alpha >= 301) {
        alpha = 428 - alpha;
        alpha *= 2;
        if (alpha < 0) alpha = 0;
    } else {
        alpha = D_800E0A90 * 8;
        if (alpha >= 256) alpha = 255;
    }
    if (alpha != 0) {
        { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
        arg0 = func_151ED430(arg0, D_800917F8, 146, 99, 5, 6, 1.0f, 0);
    }
    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(255, 0, 8); }
    arg0 = func_151ED430(arg0, D_80091804, 146, 203, 5, 2, 1.0f, 0);
    { Game215960Command *command = arg0++; command->w0 = 0xFCFFD3FF; command->w1 = 0xFFA6FF7F; }
    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0x20, 24, 8) | _SHIFTL(0xFF, 16, 8) | _SHIFTL(0x20, 8, 8) | _SHIFTL(D_800E0B97, 0, 8); }
    arg0 = func_15096934(func_151ED430(arg0, D_80091810, 146, 203, 5, 2, 1.0f, 0));
    alpha = 490 - D_800E0A74;
    if (alpha < 0) alpha = 0;
    else {
        alpha *= 16;
        if (alpha >= 256) alpha = 255;
    }
    alpha = 255 - alpha;
    D_800E0B96 = alpha;
    return arg0;
}

typedef struct Game215960Record {
    u32 time;
    s32 score;
    s32 index;
    u8 status;
    u8 padD[3];
} Game215960Record;

extern s8 D_8008FEF8;
extern Game215960Record D_800BE3F8[];
extern s32 D_800BE9E4;
extern u8 D_800C35EA;
extern u8 D_800E0A95;
Game215960Command *func_151EC648(Game215960Command *);
Game215960Command *func_151EE184(Game215960Command *);
Game215960Command *func_151EEBE8(Game215960Command *, s32);

Game215960Command *func_151EC3E8(Game215960Command *arg0) {
    static u8 fade = 0;
    s32 alpha;

    if (D_800C35EA == 1) {
        fade = 0;
        return arg0;
    }
    alpha = fade + D_800BE9E4 * 4;
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    fade = alpha;
    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    if (D_8008FDD4->mode == 1) {
        return func_151EC648(arg0);
    }
    if (D_8008FDD4->mode == 0) {
        if (D_8008FDD4->selection == 1 && D_8008FEF8 != 0) {
            arg0 = func_151EE184(arg0);
        } else {
            alpha = (D_8008FDD4->amount - 0.5f) * 512.0f;
            if (alpha < 0) {
                alpha = -alpha;
            }
            if (alpha >= 0x100) {
                alpha = 0xFF;
            }
            if (fade < alpha) {
                alpha = fade;
            }
            if (D_8008FDD4->selection == 1) {
                alpha = (D_800E0A95 * alpha) >> 8;
                if (alpha >= 0xFE) {
                    alpha = 0xFF;
                }
            }
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0xFF, 16, 8) | _SHIFTL(0xFF, 8, 8) | _SHIFTL(alpha, 0, 8); }
            { Game215960Command *command = arg0++; command->w0 = 0xEF002C3F; command->w1 = 0x504244; }
            D_80090060.resource = (u8 *)D_800900BC[D_8008FDD4->selection];
            arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x1E, 3, 1, 1.0f, 0);
        }
        if (D_8008FDD4->transition >= 0.5f) {
            if (D_8008FDD4->selection >= 3) {
                if (D_800BE3F8[D_8008FDD4->selection - 3].index != -1) {
                    arg0 = func_151EEBE8(arg0, D_800BE3F8[D_8008FDD4->selection - 3].status);
                }
            }
        }
    }
    return arg0;
}

f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_15060F28(u8 *, s32);
s32 func_151E24F0(s32 *);
void func_151E7F60(s32, s32);
extern f32 D_8008FDE8;
extern s8 D_8008FE2C;
extern s8 D_8008FE40;
extern u8 D_800ABAC8[], D_800ABACC[], D_800ABAD0[];
extern s32 D_800BE9AC;
extern u8 D_800E0A94;
extern s8 D_800E0B90[];
extern u8 *D_800E0BA0[];
extern u8 D_800E0C88[];
extern u8 D_87B[], D_88C[];

s32 D_800900D8[8] = { 0x831, 0x884, 0x8A4, 0x80B, 0x7BC, 0x7B9, 0x822, 0x808 };
extern s32 D_800900FC[];


f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_15060F28(u8 *, s32);
s32 func_151E24F0(s32 *);
void func_151E7F60(s32, s32);
extern f32 D_8008FDE8;
extern s8 D_8008FE2C;
extern s8 D_8008FE40;
extern u8 D_800ABAC8[];
extern u8 D_800ABACC[];
extern u8 D_800ABAD0[];
extern s32 D_800BE9AC;
extern s8 D_800E0B90[];
extern u8 *D_800E0BA0[];
extern u8 D_800E0C88[];
extern u8 D_800E0A94;
extern u8 D_87B[];
extern u8 D_88C[];

Game215960Command *func_151EC648(Game215960Command *arg0) {
    static s8 D_800900F8 = 0;
    s32 alpha;
    s32 fade;
    s32 y;
    s32 width;
    s32 height;
    f32 scale;
    f32 slide;
    f32 phase;
    s8 count;
    s32 shade;
    f32 angle;
    s32 prevY;
    s32 nextY;
    s32 slot;
    s32 step;
    s32 centerY;
    s32 rows;
    s32 glow;
    s32 i;
    s32 found;

    alpha = (s32)((D_8008FDD4->amount - 0.5f) * 512.0f);
    if (alpha < 0) alpha = -alpha;
    if (alpha >= 0x100) alpha = 0xFF;
    { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (D_8008FDD4->transition == 0.0f && D_8008FDD4->unk_0C == 0.0f) {
        D_800900F8 = D_8008FDD4->selection;
    } else if (D_8008FDD4->selection == 0 && D_8008FDD4->unk_0C < 0.0f) {
        D_800900F8 = 4;
    }
    if (D_8008FDD4->selection == 0) {
        y = 0x6A;
        fade = 0xFF - (s32)(D_8008FDD4->transition * 300.0f);
    } else {
        fade = alpha;
        if (D_800900F8 == 4) {
            slide = 68.0f;
        } else {
            slide = 76.0f;
        }
        y = 0x6A - (s32)(D_8008FDD4->transition * slide);
    }
    if (D_8008FDD4->unk_40 != 3) {
        if (fade > 0 && D_800900D8[D_800900F8] != NULL) {
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(fade, 0, 8); }
            width = 2;
            if (D_800900F8 == 4) {
                scale = 0.8f;
                height = 2;
            } else {
                scale = 1.0f;
                height = 1;
                if (D_800900F8 != 0) width = 3;
            }
            D_80090060.resource = (u8 *)D_800900D8[D_800900F8];
            arg0 = func_151ED430(arg0, &D_80090060, 0x94, y, width, height, scale, 0);
        }
        fade = 0xFF - (s32)(D_8008FDD4->transition * 300.0f);
        if (fade > 0) {
            { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(fade, 0, 8); }
            D_80090060.resource = D_88C;
            arg0 = func_151ED430(arg0, &D_80090060, 0x94, 0x1E, 3, 1, 1.0f, 0);
        }
    }
    switch (D_8008FDD4->unk_40) {
    case 0:
        D_800E0C88[0] = 0;
        D_800E0C88[1] = 0xFF;
        D_800E0C88[2] = 0xFF;
        D_800E0C88[3] = 0xFF;
        if (D_8008FDD4->transition >= 0.5f && D_8008FDD4->selection == 4) {
            shade = (D_800E0A94 * D_800E0A95) >> 8;
            if (shade >= 0xFE) shade = 0xFF;
            angle = 0.62831855f;
            angle += angle + angle * D_8008FDE8;
            prevY = 0x7E - (s32)(func_15047C00(angle) * 52.0f);
            slot = D_8008FDD4->unk_41 - 4;
            if (slot < 0) slot += 5;
            for (step = 1; step != 8; step++) {
                angle -= 0.62831855f;
                nextY = 0x7E - (s32)(func_15047C00(angle) * 52.0f);
                if (prevY < nextY) {
                    rows = nextY - prevY;
                    { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
                    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(shade, 0, 8); }
                    centerY = (rows >> 1) + prevY;
                    scale = rows * 0.03125f;
                    D_80090060.resource = (u8 *)D_800900FC[slot];
                    arg0 = func_151ED430(arg0, &D_80090060, 0x53, centerY, 2, 1, scale, -1);
                    if (D_8008FDE8 == 0.0f && step == 5 && D_8008FE2C == 0) {
                        glow = (D_800BE9AC * 2) & 0x7F;
                        if (glow >= 0x40) glow = 0x7F - glow;
                        // RULE-EXCEPTION: reuse, alpha holds the pulse level here (0x151ECB78 addu/addu/addiu 0x3F before the multu); folding it into the multiply scores 10, a block local 532; reusing fade instead also scores 0 (interchangeable)
                        alpha = glow + glow + glow + 0x3F;
                        glow = (shade * alpha) >> 8;
                        if (glow >= 0x100) glow = 0xFF;
                        { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(glow, 0, 8); }
                        D_80090060.resource = (u8 *)(D_800900FC[slot] + 2);
                        arg0 = func_151ED430(arg0, &D_80090060, 0x53, centerY, 2, 1, scale, -1);
                    }
                }
                slot++;
                if (slot >= 5) slot -= 5;
                prevY = nextY;
            }
        }
        break;
    case 4: {
        s32 dir;
        s32 x;
        s32 pulse;
        s32 remaining;
        s32 index;
        s32 scores[3];

        phase = (D_800BE9AC & 0x3F) * 0.09817469f;
        pulse = (func_15047D60(phase + 0.7853975f) + 1.0f) * 127.0f;
        pulse = (D_800E0A95 * pulse) >> 8;
        if (D_8008FDD4->selection == 7) {
            x = 0x70;
            count = 2;
        } else {
            x = 0x28;
            count = 4;
        }
        remaining = func_151E24F0(scores);
        if (remaining != 0) index = 0;
        for (i = 0; i < count; i++, x += 0x48) {
            s32 j;

            found = -1;
            dir = 1;
            for (j = 0; j < D_8008FE40; j++) {
                if (i == D_8008FE44[j]) {
                    found = j;
                    j = D_8008FE40;
                    dir = -1;
                }
            }
            if (i != 0 && D_800E0BA0[0] != NULL) {
                if (D_800E0C88[i] != 0xFF) {
                    if (D_800E0BA0[i] == NULL && found != -1) {
                        func_151E7F60(i, D_800E0B90[found]);
                    }
                } else if (D_800E0BA0[i] != NULL) {
                    func_15060F28(D_800E0BA0[i], 1);
                    D_800E0BA0[i] = NULL;
                }
            }
            fade = D_800E0C88[i];
            fade += dir * (D_800BE9E4 << 3);
            if (fade >= 0x100) {
                fade = 0xFF;
            } else if (fade < 0) {
                fade = 0;
            }
            D_800E0C88[i] = fade;
            { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(D_800E0A95, 0, 8); }
            D_80090060.resource = D_89C + 2;
            arg0 = func_151ED430(arg0, &D_80090060, x, 0x8C - (s32)(fade * (1.0f / 7.0f)), 1, 1, 1.0f, 0);
            if (fade > 0) {
                { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
                { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(pulse, 0, 8); }
                arg0 = func_151ED430(arg0, &D_80090060, x, 0x8C - (s32)(fade * (1.0f / 7.0f)), 1, 1, 1.0f, 1);
            }
            if (fade > 0) {
                { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
                fade = (D_800E0A95 * fade) >> 8;
                if (fade >= 0xFE) fade = 0xFF;
                { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(fade, 0, 8); }
                D_80090060.resource = D_87B;
                arg0 = func_151ED430(arg0, &D_80090060, x, 0x82, 1, 1, 1.0f, 0);
            }
            func_1504332C(0xFF, 0xFF, 0xFF, D_800E0A95);
            func_15042D94(x, 0x41, 0x80, D_800ABAC8, i + 1);
            if (remaining != 0 && found >= 0 && D_8008FE44[found] >= 0) {
                remaining--;
                func_15042D94(x, 0xA8, 0, D_800ABACC, 0x38);
                func_15042D94(x, 0xA2, 0x81, D_800ABAD0, scores[index] + 1);
                index++;
            }
        }
    }
        break;
    case 3:
        arg0 = func_151EA15C(arg0, 0x6A, 0xFF, 0);
        break;
    }
    return arg0;
}
s32 D_800900FC[5] = { 0x7C0, 0x7C6, 0x7CF, 0x825, 0x81C };
void *func_15096934(void *);
Game215960Command *func_151ED430(Game215960Command *, void *, s32, s32, s32, s32, f32, s32);
extern u8 D_8009181C[];
extern u8 D_80091828[];
extern u8 D_800E0B97;

Game215960Command *func_151ED09C(Game215960Command *arg0) {
    s32 alpha;

    { Game215960Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090028; }
    alpha = D_800E0A90 * 4;
    if (alpha >= 256) alpha = 255;
    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(255, 24, 8) | _SHIFTL(255, 16, 8) | _SHIFTL(255, 8, 8) | _SHIFTL(alpha, 0, 8); }
    arg0 = func_151ED430(arg0, D_8009181C, 146, 108, 8, 3, 1.0f, 0);
    { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game215960Command *command = arg0++; command->w0 = 0xFCFFD3FF; command->w1 = 0xFFA6FF7F; }
    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0x80, 16, 8) | _SHIFTL(0x20, 8, 8) | _SHIFTL((D_800E0B97 * (alpha + 1)) >> 8, 0, 8); }
    return func_15096934(func_151ED430(arg0, D_80091828, 146, 108, 8, 3, 1.0f, 0));
}
void *func_1501A6CC(void *, s32, s32, s32, s32);
extern s32 D_800BE620;
extern s32 D_800BE624;
extern u8 D_800E0B96;

Game215960Command *func_151ED1E0(Game215960Command *arg0) {
    if (D_800E0B96 == 0) {
        return arg0;
    }
    { Game215960Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game215960Command *command = arg0++; command->w0 = 0xEF082C3F; command->w1 = 0x00504340; }
    { Game215960Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFEFB7D; }
    { Game215960Command *command = arg0++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0, 8, 8) | _SHIFTL(D_800E0B96, 0, 8); }
    return func_1501A6CC(arg0, 0, 0, D_800BE620, D_800BE624);
}
extern u8 D_8009DEB0[];
extern u8 D_8009DEB4[];
extern u8 D_8009DEB8[];
extern u8 D_8009DEBC[];

void *func_151ED29C(Gfx *arg0, u8 *arg1, s32 *arg2) {
    s32 masks;
    s32 maskt;
    s32 i;
    s32 fmt;
    s32 size;

    size = *(u16 *)(arg1 + 6) * *(u16 *)(arg1 + 8) + D_8009DEB0[arg1[0xB]];
    size >>= D_8009DEB4[arg1[0xB]];
    *arg2 = size;
    masks = 1;
    for (i = 2; i < *(u16 *)(arg1 + 6); i *= 2) {
        masks++;
    }
    maskt = 1;
    for (i = 2; i < *(u16 *)(arg1 + 8); i *= 2) {
        maskt++;
    }
    fmt = arg1[0xA];
    gDPPipeSync(arg0++);
    gDPSetTile(arg0++, fmt, D_8009DEBC[arg1[0xB]], 0, 0, G_TX_LOADTILE, 0, 0, 0, 0, 0, 0, 0);
    gDPSetTile(arg0++, fmt, arg1[0xB], ((*(u16 *)(arg1 + 6) * D_8009DEB8[arg1[0xB]]) + 7) >> 3, 0, G_TX_RENDERTILE, 0,
               G_TX_CLAMP, maskt, G_TX_NOLOD, G_TX_CLAMP, masks, G_TX_NOLOD);
    {
        Gfx *tileSize = arg0++;

        tileSize->words.w0 = _SHIFTL(G_SETTILESIZE, 24, 8);
        tileSize->words.w1 = _SHIFTL((*(u16 *)(arg1 + 8) - 1) << G_TEXTURE_IMAGE_FRAC, 0, 12) |
                             _SHIFTL((*(u16 *)(arg1 + 6) - 1) << G_TEXTURE_IMAGE_FRAC, 12, 12);
    }
    return arg0;
}
extern u8 D_8009DEBC[];
void *func_151ED29C(Gfx *, u8 *, s32 *);

Game215960Command *func_151ED430(Game215960Command *arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, f32 arg6, s32 arg7) {
    s32 column;
    s32 row;
    s32 width;
    s32 height;
    s32 top;
    s32 blockSize;
    s32 resource;
    s32 dsdx;
    s32 dtdy;
    s32 address;
    s32 continued;
    s32 remaining;
    f32 scale;

    continued = 0;
    arg0 = func_151ED29C((Gfx *)arg0, arg1, &blockSize);
    if (arg7 < 0) {
        scale = 1.0f;
        arg7 = 0;
    } else {
        scale = arg6;
    }
    resource = (s32)(((Game215960Sprite *)arg1)->resource + arg7);
    width = (u32)((Game215960Sprite *)arg1)->width * scale * D_8008FE1C;
    height = (u32)((Game215960Sprite *)arg1)->height * arg6 * D_8008FE20;
    dtdy = 1024.0f / (arg6 * D_8008FE20);
    dsdx = 1024.0f / (scale * D_8008FE1C);
    arg2 = arg2 * D_8008FE1C;
    arg3 = arg3 * D_8008FE20;
    arg2 -= (width * arg4) >> 1;
    top = arg3 - ((height * arg5) >> 1);
    for (column = 0; column < arg4; column++) {
        arg3 = top;
        for (row = 0; row < arg5; row++) {
            if (!continued) {
                address = func_1510D0EC(resource, &remaining, 3, 0);
            }
            if (address != (s32)0x80000000) {
                gDPPipeSync(arg0++);
                gDPSetTextureImage(arg0++, ((Game215960Sprite *)arg1)->format, D_8009DEBC[((Game215960Sprite *)arg1)->size], 1, address);
                gDPLoadBlock(arg0++, G_TX_LOADTILE, 0, 0, blockSize - 1, 0);
                { Game215960Command *command = arg0++; command->w0 = (_SHIFTL(0xE4, 24, 8) | _SHIFTL(MAX((s16)(((arg2 + width) << 2)), 0), 12, 12) | _SHIFTL(MAX((s16)(((arg3 + height) << 2)), 0), 0, 12)); command->w1 = (_SHIFTL((0), 24, 3) | _SHIFTL(MAX((s16)((arg2 << 2)), 0), 12, 12) | _SHIFTL(MAX((s16)((arg3 << 2)), 0), 0, 12)); { Game215960Command *command = arg0++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = (u32)((_SHIFTL(((0) - (((s16)((arg2 << 2)) < 0) ? (((s16)(dsdx) < 0) ? (MAX((((s16)((arg2 << 2)) * (s16)(dsdx)) >> 7), 0)) : (MIN((((s16)((arg2 << 2)) * (s16)(dsdx)) >> 7), 0))) : 0)), 16, 16) | _SHIFTL(((0) - ((((arg3 << 2)) < 0) ? (((s16)(dtdy) < 0) ? (MAX((((s16)((arg3 << 2)) * (s16)(dtdy)) >> 7), 0)) : (MIN((((s16)((arg3 << 2)) * (s16)(dtdy)) >> 7), 0))) : 0)), 0, 16))); } { Game215960Command *command = arg0++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = (u32)((_SHIFTL((dsdx), 16, 16) | _SHIFTL((dtdy), 0, 16))); } }
            }
            arg3 += height;
            if (remaining > 0x1000) {
                continued = 1;
                if (address != 0) {
                    address += (blockSize << ((Game215960Sprite *)arg1)->size) >> 1;
                }
                remaining -= (blockSize << ((Game215960Sprite *)arg1)->size) >> 1;
            } else {
                continued = 0;
                resource++;
            }
        }
        arg2 += width;
    }
    gDPPipeSync(arg0++);
    return arg0;
}

s32 func_10003C40(s32, s32, s32, s32);
void func_10004074(s32);
s32 func_1503F62C(s32, s32, Game215960Command ***, u8 *, void **, void **, Game1ED90CActor **);
void func_150A7BC0(void *);

Game1ED90CObject *func_151ED90C(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    Game1ED90CObject *object;
    f32 *matrix0;
    f32 *matrix1;
    Game215960Command *src;
    Game215960Command *dst;
    s32 i;
    s32 j;
    s32 size;
    u32 opcode;

    object = (Game1ED90CObject *)func_10003C40(0xA8, 1, 0, 1);
    if (object == NULL) {
        return NULL;
    }
    object->flags = 1;
    if (func_1503F62C(arg0, arg1, &object->original, &object->count, &object->field1C, &object->field20,
                      &object->actor) != 0) {
        func_10004074((s32)object);
        return NULL;
    }
    matrix0 = object->matrix0;
    func_150A7BC0(matrix0);
    matrix1 = object->matrix1;
    func_150A7BC0(matrix1);
    object->actor->matrix0 = matrix0;
    object->actor->matrix1 = matrix1;
    func_1503F5B8(object->actor, 1, arg2, arg3, 0.0f, 0);
    for (i = 0; i < object->count; i++) {
        size = 0;
        src = object->original[i];
        do {
            opcode = (src->w0 >> 24) & 0xFF;
            src++;
            size += 8;
        } while (opcode != 0xDF);
        object->copies[i] = (Game215960Command *)func_10003C40(size, 1, 1, 1);
        if (object->copies[i] == NULL) {
            for (j = 0; j < i; j++) {
                func_10004074((s32)object->copies[j]);
            }
            func_10004074((s32)object);
            return NULL;
        }
    }
    for (i = 0; i < object->count; i++) {
        dst = object->copies[i];
        src = object->original[i];
        do {
            dst->w0 = src->w0;
            dst->w1 = src->w1;
            src++;
            opcode = (dst->w0 >> 24) & 0xFF;
            if (opcode == 0xEF) {
                dst->w0 &= 0xFFFEFFFF;
                dst->w1 = 0x5041C8;
            }
            if (opcode == 0xFC) {
                dst->w0 = 0;
            }
            dst++;
        } while (opcode != 0xDF);
    }
    return object;
}
void func_100043B4(void *, s32);

/* Descriptive role: ui_release_model_resources.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_151EDB58(void *uiModel) {
    s32 displayListIndex;
    void *displayListCursor;

    if (uiModel != 0) {
        func_1503F7B8(*(void **)((u8 *)uiModel + 0x24));
        func_100043B4(uiModel, 4);
        displayListIndex = 0;
        displayListCursor = uiModel;
        if ((s32) *(u8 *)((u8 *)uiModel + 0x14) > 0) {
            do {
                func_100043B4(*(void **)((u8 *)displayListCursor + 4), 4);
                displayListIndex += 1;
                displayListCursor = (void *)((u8 *)displayListCursor + 4);
            } while (displayListIndex < (s32) *(u8 *)((u8 *)uiModel + 0x14));
        }
    }
}
void func_1503F4B0(void *);
extern u8 D_507[], D_508[], D_80089470[], D_800E0C38[];

/* This unit's .data continues from 0x80090110 to 0x80090140 (maintainer ruling
 * 2026-12-12, one end fixed): the two display lists func_151EDBDC calls around
 * the copies and the resource pointer and word that follow. */
Gfx D_80090110[] = {
    gsDPPipeSync(),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

Gfx D_80090128[] = {
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsSPEndDisplayList(),
};
extern s16 D_800E0C30;

Gfx *func_151EDBDC(Gfx *arg0, Game1ED90CObject *arg1,
                                f32 arg2, f32 arg3, f32 arg4) {
    s32 index;
    Gfx *original;
    s32 resource;
    s32 texture;

    original = arg0;
    if (D_8008FE1C != 1.0f) {
        arg2 *= D_8008FE1C;
        arg3 *= D_8008FE20;
        arg4 *= D_8008FE1C;
    }
    func_150A7BC0((u8 *)arg1 + (D_800BE9C0 << 6) + 0x28);
    *(f32 *)((u8 *)arg1 + (D_800BE9C0 << 6) + 0x58) = arg2;
    *(f32 *)((u8 *)arg1 + (D_800BE9C0 << 6) + 0x5C) = arg3;
    *(f32 *)((u8 *)arg1 + (D_800BE9C0 << 6) + 0x60) = -100.0f;
    *(f32 *)((u8 *)arg1 + (D_800BE9C0 << 6) + 0x28) = arg4;
    *(f32 *)((u8 *)arg1 + (D_800BE9C0 << 6) + 0x3C) = arg4;
    *(f32 *)((u8 *)arg1 + (D_800BE9C0 << 6) + 0x50) = arg4;
    func_1503F4B0(arg1->actor);
    { Gfx *command = arg0++; command->words.w0 = 0xDA380003; command->words.w1 = (u32)D_80089470; }
    { Gfx *command = arg0++; command->words.w0 = 0xDA380007; command->words.w1 = (u32)D_800E0C38; }
    { Gfx *command = arg0++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)D_80090110; }
    { Gfx *command = arg0++; command->words.w0 = 0xFC12FE25; command->words.w1 = 0xFFFFFBFD; }
    { Gfx *command = arg0++; command->words.w0 = 0xD9000000; command->words.w1 = 0; }
    { Gfx *command = arg0++; command->words.w0 = 0xD9FFFFFF; command->words.w1 = 0x200404; }
    { Gfx *command = arg0++; command->words.w0 = 0xFA000000; command->words.w1 = 0xFFFFFFFF; }
    { Gfx *command = arg0++; command->words.w0 = 0xFB000000; command->words.w1 = (D_800E0C30 & 0xFF) | 0xFFFFFF00; }
    { Gfx *command = arg0++; command->words.w0 = 0xF8000000; command->words.w1 = 0xFF; }
    { Gfx *command = arg0++; command->words.w0 = 0xDB06000C; command->words.w1 = *(u32 *)((u8 *)arg1->actor + D_800BE9C0 * 4 + 0x3E8); }
    { Gfx *command = arg0++; command->words.w0 = 0xDB060004; command->words.w1 = (u32)arg1->field1C; }
    if (arg1 == D_80090058) {
        if (--arg1->flags == 0) {
            arg1->flags = (func_150ADA20() & 0x7F) + 15;
        }
        if (arg1->flags < 7) resource = (s32)D_507;
        else resource = (s32)D_508;
        texture = func_1510D0EC(resource, 0, 3, 0);
        if (texture == (s32)0x80000000) return original;
        { Gfx *command = arg0++; command->words.w0 = 0xDB060018; command->words.w1 = texture; }
        { Gfx *command = arg0++; command->words.w0 = 0xDB06001C; command->words.w1 = texture; }
    }
    for (index = 0; index < (s32)arg1->count; index++) {
        { Gfx *command = arg0++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)arg1->copies[index]; }
    }
    { Gfx *command = arg0++; command->words.w0 = 0xDE000000; command->words.w1 = (u32)D_80090128; }
    return arg0;
}
/* The 0x1A8 owner contains two text banks and thirty 12-byte resources. */
typedef struct {
    Game215960Command *commands;
} Game215960ResourceHeader;

typedef struct {
    Game215960Command *commands;
    Game215960ResourceHeader *allocation;
    void *dependencies;
} Game215960Resource;

typedef struct {
    u8 text[2][0x20];
    Game215960Resource resources[30];
} Game215960ResourceState;

typedef struct {
    s16 position[3];
    u16 flag;
    s16 texture[2];
    u8 color[4];
} Game215960Vertex;

s32 func_10003C40(s32, s32, s32, s32);
s32 func_1502B6BC(u32 *, s32, s32 *, s32, ...);
s32 func_1510CE60(s32, s32, u32, s32, void *);
Game215960Resource *D_80090138 = NULL;
s32 D_8009013C = 0;
extern Game215960ResourceState *D_800E0C7C;
extern s8 D_800E0C80;
extern s8 D_800E0C81;
extern s8 D_800E0C82;
extern s8 D_800E0C83;
extern s8 D_800E0C84;

/* Descriptive role: ui_text_entry_key_models_load.
 * Loads bank-09 entries 453..482 into thirty 12-byte resource records and
 * initializes text-entry state and model commands. Per-model load results
 * are dereferenced without a local failure check.
 * Evidence: docs/evidence/assets/naming/text_entry_model_role_names.md.
 */
void func_151EDF4C(void) {
    s32 resourceId;
    s32 index;
    Game215960ResourceHeader *resource;
    Game215960Command *command;
    s32 opcode;
    D_80090138 = 0;
    D_800E0C7C = (Game215960ResourceState *)func_10003C40(0x1A8, 1, 0, 0);
    if (D_800E0C7C != 0) {
        D_80090138 = D_800E0C7C->resources;
        for (resourceId = 0x1C5, index = 0; resourceId != 0x1E3; resourceId++, index++) {
            resource = (Game215960ResourceHeader *)func_1502B6BC(0, 1, 0, 2, 9, resourceId);
            D_80090138[index].allocation = resource;
            D_80090138[index].commands = resource->commands;
            func_1510CE60((s32)D_80090138[index].commands, 0, 1, 0x3E,
                         &D_80090138[index].dependencies);
            command = D_80090138[index].commands;
            do {
                opcode = (command->w0 >> 24) & 0xFF;
                if (opcode == 1) {
                    command->w1 += (u32)resource;
                    {
                        Game215960Vertex *vertex = (Game215960Vertex *)(command->w1 | 0x80000000U);
                        u8 *color;
                        u8 *nextColor;

                        color = vertex->color;
                        color[0] = 0;
                        color[1] = 0;
                        color[2] = 0;
                        color[3] = 0xFF;
                        vertex++;
                        nextColor = vertex->color;
                        nextColor[0] = 0;
                        nextColor[1] = 0;
                        nextColor[2] = 0;
                        nextColor[3] = 0xFF;
                    }
                }
                if (opcode == 0xFC) {
                    command->w0 = 0xFC127E05;
                    command->w1 = 0xFFFFF3F8;
                }
                if (opcode == 0xEF) {
                    command->w0 |= 0x100000;
                    command->w1 = 0x0F0A4000;
                }
                command++;
            } while (opcode != 0xDF);
        }
        D_800E0C80 = 0;
        D_800E0C81 = 0;
        D_800E0C82 = 0;
        D_800E0C83 = 0;
        D_800E0C7C->text[0][0] = 0;
        D_800E0C7C->text[1][0] = 0;
        D_800E0C84 = 0;
    }
}

/* Descriptive role: ui_text_entry_update_and_draw.
 * Updates selection/text, evaluates submitted text against loaded tables,
 * and submits all thirty key display lists with selected-key state.
 * Evidence: docs/evidence/assets/naming/text_entry_model_role_names.md.
 */
typedef struct Game215960EntryActor {
    u8 pad0[0x218];
    s32 unk_218;
    s16 unk_21C;
    u8 pad21E[0x14];
    u8 unk_232;
} Game215960EntryActor;

s32 func_10003C40(s32, s32, s32, s32);
void func_10010F30(s32, s32, s32, s32, s32);
void func_1001263C(s32, s32, s32);
void func_150428D4(void *, s32 *, s32 *, s32 *);
void func_15043E68(s32, f32, f32, f32, f32, f32, f32);
void func_15048134(void *, void *, f32, f32, f32, f32, f32);
void func_150A7D00(void *, f32, f32, f32);
s32 func_1507BB28(s32, s32);
void *func_15083E90(u8);
extern u8 D_800ABAD4[];
extern f32 D_800ABB04, D_800ABB08;
extern u16 D_800BE748;
extern s32 D_800BE9AC;
extern s8 D_800C3E78;
extern Game215960EntryActor *D_800D154C;
extern s32 D_800E9D00;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151EE184 CURRENT (7405) */
Game215960Command *func_151EE184(Game215960Command *gfx) {
    s32 key;
    s32 sound;
    s32 changed;
    s32 columns;
    s32 index;
    s32 i;
    s32 matrix;
    s32 j;
    u32 mask;
    u16 perspective;
    s32 x;
    s32 type;
    s32 found;
    s32 width;
    s32 height;
    s32 depth;

    sound = 0;
    if (D_80090138 == NULL) {
        return gfx;
    }
    changed = 0;
    if (D_8008FDD4->buttons & 1) {
        changed = 1;
        D_800E0C81--;
    }
    if (D_8008FDD4->buttons & 2) {
        D_800E0C81++;
        changed = 1;
        if (D_800E0C81 == 4 && D_800E0C80 >= 5) {
            D_800E0C80 = 4;
        }
    }
    if (D_800E0C81 < 0) {
        D_800E0C81 = 5;
    }
    if (D_800E0C81 >= 6) {
        D_800E0C81 = 0;
    }
    if (D_8008FDD4->buttons & 8) {
        D_800E0C80++;
        changed = 1;
    }
    if (D_8008FDD4->buttons & 4) {
        D_800E0C80--;
        changed = 1;
    }
    if (D_800E0C81 == 4) {
        columns = 5;
    } else {
        columns = 6;
        if (D_800E0C81 == 5) {
            columns = 1;
        }
    }
    if (D_800E0C80 < 0) {
        D_800E0C80 = columns - 1;
    }
    if (D_800E0C80 >= columns) {
        D_800E0C80 = 0;
    }
    if (changed) {
        func_10010F30(0x62D, 0x4650, 0x40, 0, 0);
    }
    index = D_800E0C81 * 6 + D_800E0C80;
    if (D_800E0C81 == 5) {
        index--;
    }
    matrix = func_10003C40(0x80, 4, 2, 0);
    if (D_800BE748 & 0x8000) {
        D_800E0C82 += 8;
    } else {
        D_800E0C82 -= 8;
    }
    if (D_800E0C82 < 0) {
        D_800E0C82 = 0;
    }
    if (D_800E0C82 >= 13) {
        D_800E0C82 = 12;
    }
    key = index + 0x41;
    if (D_8008FDD4->buttons & 0x10) {
        func_10010F30(0x500, 0x7D00, 0x40, 0, 0);
        if (D_800E0C81 == 5) {
            key = ' ';
        } else if (D_800E0C81 == 4) {
            if (D_800E0C80 == 0) {
                if (D_800E0C83 > 0) {
                    D_800E0C83--;
                }
                key = 0;
                D_800E0C7C->text[0][D_800E0C83] = 0;
            } else if (D_800E0C80 == 1) {
                key = '.';
            } else if (D_800E0C80 == 4) {
                mask = 0xFFC3FFFE;



                for (i = 0x90; i < 0xA3; i++) {
                    u8 *code = ((u8 **)D_800E0BD8)[i];
                    u32 c = (i - 0x90 < D_800E0C83) ? D_800E0C7C->text[0][i - 0x90] : ' ';

                    j = 0;
                next_bit:
                    if (c != code[j]) {
                        mask &= ~(1 << j);
                    }
                    j++;
                    if (j < 32) {
                        goto next_bit;
                    }

                }
                found = -1;
                for (i = 0; i < 33; i++) {
                    if (mask & 1) {
                        found = i;
                    }
                    mask >>= 1;
                }
                if (found >= 0) {
                    s32 bit = 1 << found;

                    D_800E9D00 |= bit;
                    if (bit == 0x400) {
                        D_800E9D00 &= ~0x800;
                    } else if (bit == 0x800) {
                        D_800E9D00 &= ~0x400;
                    }
                    type = 0x10;
                    sound = (func_150ADA20() & 1) + 0xC3;
                } else {
                    type = 0x11;
                    for (i = 0xA3; i < 0xC8 && sound == 0; i++) {
                        u8 *text = D_800E0C7C->text[0];
                        u8 *word;

                        while (text != NULL && (word = ((u8 **)D_800E0BD8)[i]) != NULL) {
                            s32 c = *text;

                            for (j = 0; word[j] == c && c != 0 && word[j] != 0; j++) {
                                c = *++text;
                            }
                            if (word[j] == 0 && (c == ' ' || c == 0)) {
                                text = NULL;
                                sound = (func_150ADA20() & 1) + 0xC1;
                            } else if (c == ' ') {
                                text++;
                            } else {
                                while (*text != 0 && *text != ' ') {
                                    text++;
                                }
                                if (*text == 0) {
                                    text = NULL;
                                }

                            }
                        }
                    }
                    if (sound == 0) {
                        sound = (func_150ADA20() & 1) + 0xC5;
                        for (i = 0; D_800E0C7C->text[1][i] != 0 && D_800E0C7C->text[0][i] != 0 && D_800E0C7C->text[1][i] == D_800E0C7C->text[0][i]; i++) {
                        }
                        if (D_800E0C7C->text[1][i] == 0 && D_800E0C7C->text[0][i] == 0) {
                            D_800E0C84++;
                            if (D_800E0C84 == 1) {
                                sound = 0xC7;
                            }
                        } else {
                            D_800E0C84 = 0;
                        }
                    } else {
                        D_800E0C84 = 0;
                    }
                }
                for (i = 0; D_800E0C7C->text[0][i] != 0; i++) {
                    D_800E0C7C->text[1][i] = D_800E0C7C->text[0][i];
                }
                D_800E0C7C->text[1][i] = 0;
                key = 0;
                if (sound != 0) {
                    func_1001263C(sound, 0x7D00, 0x40);
                }
                {
                    Game215960EntryActor *actor = func_15083E90(9);

                    if (actor != NULL) {
                        actor->unk_232 = type;
                        D_800D154C = actor;
                        D_800C3E78 = ((u8 *)actor - D_800CC2D0) / 0x32C;
                        actor->unk_218 = func_1507BB28(0, actor->unk_232);
                        actor->unk_21C = 0;
                    }
                }
                D_800E0C83 = 0;
                D_800E0C7C->text[0][D_800E0C83] = 0;
            } else {
                key -= 2;
            }
        }
        if (key > 0) {
            D_800E0C7C->text[0][D_800E0C83] = key;
            if (D_800E0C83 < 0x13) {
                D_800E0C83++;
            }
            D_800E0C7C->text[0][D_800E0C83] = 0;
        }
    }
    func_15043E68(matrix, -30.0f, -10.0f, 0.0f, -115.0f, 10.0f, D_800ABB04);
    func_150A7D00((void *)(matrix + 0x40), 0.0f, 0.0f, -(f32)D_800E0C82);
    func_15048134(D_800E0C38, &perspective, 50.0f, 60.6f, 53.0f, D_800ABB08, 1.0f);
    { Game215960Command *command = gfx++; command->w0 = 0xDB0E0000; command->w1 = perspective; }
    { Game215960Command *command = gfx++; command->w0 = 0xDA380007; command->w1 = (u32)D_800E0C38; }
    { Game215960Command *command = gfx++; command->w0 = 0xD9000000; command->w1 = 0; }
    { Game215960Command *command = gfx++; command->w0 = 0xD9FFFFFF; command->w1 = 0x200404; }
    { Game215960Command *command = gfx++; command->w0 = 0xDA380003; command->w1 = matrix; }
    for (i = 0; i < 30; i++) {
        { Game215960Command *command = gfx++; command->w0 = 0xE7000000; command->w1 = 0; }
        if (i == index) {
            { Game215960Command *command = gfx++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 16, 8) | _SHIFTL(0xFF, 8, 8) | _SHIFTL(D_800E0A95, 0, 8); }
            { Game215960Command *command = gfx++; command->w0 = 0xDA380001; command->w1 = matrix + 0x40; }
        } else {
            { Game215960Command *command = gfx++; command->w0 = 0xFB000000; command->w1 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0xFF, 16, 8) | _SHIFTL(0xFF, 8, 8) | _SHIFTL(D_800E0A95, 0, 8); }
        }
        { Game215960Command *command = gfx++; command->w0 = 0xDE000000; command->w1 = (u32)D_80090138[i].commands; }
        if (i == index) {
            { Game215960Command *command = gfx++; command->w0 = 0xDA380003; command->w1 = matrix; }
        }
    }
    func_1504332C(0xFF, 0xB1, 0x1E, D_800E0A95);
    func_150428D4(D_800E0C7C, &width, &height, &depth);
    x = 0x4B - (width >> 1);
    if (x < 10) {
        x = 10;
    }
    func_15042D94(x, 0xB4, 0x80, D_800E0C7C->text[0]);
    if ((D_800BE9AC & 0x1F) >= 10) {
        width = x + width + 2;
        func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
        func_15042D94(width, 0xB4, 0x80, D_800ABAD4);
    }
    return gfx;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151EE184 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_215960/func_151EE184.s")
u32 func_1502B7F0(s32 *, s32, ...);
extern u8 D_7FB[], D_887[];
extern u8 D_800E0A94;
extern u8 D_800E0C85;
extern s32 D_8009013C;

Game215960Command *func_151EEBE8(Game215960Command *arg0, s32 arg1) {
    s32 texture;

    gDPPipeSync(arg0++);
    gDPSetEnvColor(arg0++, 0xFF, 0xFF, 0xFF, D_800E0A94);
    texture = func_1510D0EC((s32)D_7FB, NULL, 3, 0);
    if (texture != (s32)0x80000000) {
        gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_16b, 48, 32, 0, G_TX_CLAMP, G_TX_MIRROR, 6, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(arg0++, 0x2C3F, 0x504244);
        arg0 = func_151E86E4(arg0, 0x190, 0x100, 0x250, 0x200, 0, 0, 0, 0x400, 0x400);
        arg0 = func_151E86E4(arg0, 0x250, 0x100, 0x310, 0x200, 0, 0x5E0, 0, -0x400, 0x400);
    }
    gDPPipeSync(arg0++);
    texture = func_1510D0EC((s32)D_887, NULL, 3, 0);
    if (texture != (s32)0x80000000) {
        gDPLoadTextureBlockS(arg0++, texture, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        arg0 = func_151E86E4(arg0, 0x250, 0xBC, 0x290, 0xFC, 0, 0, 0, 0x400, 0x400);
        arg0 = func_151E86E4(arg0, 0x180, 0xBC, 0x1D0, 0xFC, 0, 0x200, 0x200, 0x400, 0x400);
    }
    if (D_800E0C85 != arg1 + 1) {
        s32 table = 0;
        u16 *entries;

        if ((u32)arg1 < func_1502B7F0(&table, 1, 0x1D) >> 1) {
            entries = (u16 *)table;
            D_8009013C = entries[arg1];
        } else {
            D_8009013C = 0;
        }
        func_10004074(table);
        D_800E0C85 = arg1 + 1;
    }
    if (D_8009013C != 0) {
        gDPPipeSync(arg0++);
        arg0 = func_151ED430(arg0, &D_8009013C, 0x94, 0x60, 1, 2, 1.0f, 0);
    }
    return arg0;
}
extern s32 D_800E9D00;

void func_151EEFF0(void) {
    D_800E9D00 = 0;
}
/* Zero padding between the last game unit and libultra piread at 0x151EF040; not a routine. */
#pragma GLOBAL_ASM("asm/nonmatchings/game_215960/func_151EF000.s")
