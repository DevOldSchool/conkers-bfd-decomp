#include "types.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_1A11B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#define ABS(x) ((x) < 0 ? -(x) : (x))
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#define TXL2WORDS(txls, b_txl) MAX(1, ((txls) * (b_txl) / 8))
#define CALC_DXT(width, b_txl) (((1 << 11) + TXL2WORDS(width, b_txl) - 1) / TXL2WORDS(width, b_txl))

typedef struct Game1A11B0Command {
    u32 w0;
    u32 w1;
} Game1A11B0Command;


Game1A11B0Command *func_1501A490(Game1A11B0Command *, s16, s32, s32, s32, s32);
Game1A11B0Command *func_1501A680(Game1A11B0Command *);
extern s32 D_8002AAE8[];
extern s16 D_80082FA6;
extern s32 D_800BE620;
extern u8 D_800BE9C0;
extern s32 D_800BE9C4;

Game1A11B0Command *func_15173D00(Game1A11B0Command *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 arg6) {
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE200001C; command->w1 = 0; }
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE3000C00; command->w1 = 0; }
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE3000A01; command->w1 = 0x200000; }
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE2001E01; command->w1 = 0; }
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE3001001; command->w1 = 0; }
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE3001801; command->w1 = 0xC0; }
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE3001A01; command->w1 = 0x30; }
    { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(1 - 1, 0, 12); command->w1 = D_800BE9C4 + arg2 * D_800BE620 * 2; } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(0, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(0, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(0, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xE6, 24, 8); command->w1 = 0; } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL(MIN((((s32)D_800BE628[arg6].width * 1) + 0 >> 0) - 1, 0x7FF), 12, 12) | _SHIFTL(CALC_DXT((s32)D_800BE628[arg6].width, 2), 0, 12); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL((((s32)D_800BE628[arg6].width * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(0, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(0, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(((s32)D_800BE628[arg6].width - 1) << 2, 12, 12) | _SHIFTL((1 - 1) << 2, 0, 12); }
    { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(4 - 1, 0, 12); command->w1 = arg4; }
    { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xED, 24, 8) | _SHIFTL((s32)((f32)(0) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(0) * 4.0f), 0, 12); command->w1 = _SHIFTL(0, 24, 2) | _SHIFTL((s32)((f32)((s32)D_800BE628[arg6].width) * 4.0f), 12, 12) | _SHIFTL((s32)((f32)(1) * 4.0f), 0, 12); }
    { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL(3 << 2, 12, 12) | _SHIFTL(1 << 2, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(0 << 2, 12, 12) | _SHIFTL(0 << 2, 0, 12); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = _SHIFTL(arg1 << 5, 16, 16) | _SHIFTL(0, 0, 16); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = _SHIFTL(4 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16); }
    { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xFD, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(1 - 1, 0, 12); command->w1 = D_8002AAE8[D_800BE9C0] + arg2 * D_800BE620 * 2; } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(0, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(0, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(0, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xE6, 24, 8); command->w1 = 0; } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF3, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->w1 = _SHIFTL(7, 24, 3) | _SHIFTL(MIN((((s32)D_800BE628[arg6].width * 1) + 0 >> 0) - 1, 0x7FF), 12, 12) | _SHIFTL(CALC_DXT((s32)D_800BE628[arg6].width, 2), 0, 12); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xE7, 24, 8); command->w1 = 0; } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF5, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL((((s32)D_800BE628[arg6].width * 2) + 7) >> 3, 9, 9) | _SHIFTL(0, 0, 9); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(0, 20, 4) | _SHIFTL(0, 18, 2) | _SHIFTL(0, 14, 4) | _SHIFTL(0, 10, 4) | _SHIFTL(0, 8, 2) | _SHIFTL(0, 4, 4) | _SHIFTL(0, 0, 4); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF2, 24, 8) | _SHIFTL(0, 12, 12) | _SHIFTL(0, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(((s32)D_800BE628[arg6].width - 1) << 2, 12, 12) | _SHIFTL((1 - 1) << 2, 0, 12); }
    { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xFF, 24, 8) | _SHIFTL(0, 21, 3) | _SHIFTL(2, 19, 2) | _SHIFTL(4 - 1, 0, 12); command->w1 = arg5; }
    { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xE4, 24, 8) | _SHIFTL(3 << 2, 12, 12) | _SHIFTL(1 << 2, 0, 12); command->w1 = _SHIFTL(0, 24, 3) | _SHIFTL(0 << 2, 12, 12) | _SHIFTL(0 << 2, 0, 12); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xE1, 24, 8); command->w1 = _SHIFTL(arg1 << 5, 16, 16) | _SHIFTL(0, 0, 16); } { Game1A11B0Command *command = arg0++; command->w0 = _SHIFTL(0xF1, 24, 8); command->w1 = _SHIFTL(4 << 10, 16, 16) | _SHIFTL(1 << 10, 0, 16); }
    arg0 = func_1501A490(func_1501A680(arg0), D_80082FA6, 0, 0, 0, 0);
    { Game1A11B0Command *command = arg0++; command->w0 = 0xE3000C00; command->w1 = 0x80000; }
    return arg0;
}

typedef struct {
    f32 field_0;
    f32 field_4;
    f32 field_8;
    u8 state;
    u8 pad_D[0x27];
    s8 field_34;
    u8 pad_35[3];
    s32 field_38;
} Game1A11B0Entry;

typedef struct {
    s32 shift;
    s32 base;
} Game1A11B0DepthEncoding;

typedef void (*Game1A11B0Callback)(Game1A11B0Entry *entry, s32 red, s32 green, s32 blue);

extern Game1A11B0DepthEncoding D_80089630[];
/* Entry 0 is null in the ROM and game_16EE20's callbacks start at D_8008A084.
 * The ROM has no direct call to func_151745F0, which sets field_34 here, so
 * the argument list rests on the call at 0x15174424 alone.
 */
extern Game1A11B0Callback D_8008A080[];
extern s32 D_800DD300[];
extern u16 D_800DD310[3][4];
extern u16 D_800DD328[3][4];
extern s32 D_800DD340;
extern Game1A11B0Entry D_800DD348[];

void func_1501A764(s16, f32, f32, f32, f32 *, f32 *, f32 *);

Game1A11B0Command *func_151742EC(Game1A11B0Command *arg0, s32 arg1) {
    f32 x;
    f32 y;
    f32 z;
    s32 i;
    Game1A11B0Entry *entry;
    Game1A11B0DepthEncoding *encoding;
    u16 packed;
    s32 depth;
    s32 sx;
    s32 sy;
    s32 r;
    s32 g;
    s32 b;
    u16 *pixel;
    u16 *colorPixel;

    if (arg1 != 0) {
        return arg0;
    }
    for (i = 0; i < 3; i++) {
        entry = &D_800DD348[i];
        if (entry->state != D_800BE9C0 + 1) {
            continue;
        }
        packed = D_800DD310[i][0];
        encoding = &D_80089630[packed >> 13];
        depth = (u32)(encoding->base + (((packed >> 2) & 0x7FF) << encoding->shift)) >> 3;
        // RULE-EXCEPTION: block, the scope of diff keeps move a1,t7 at 0x151743B4; function-scope diff scores 265
        {
            s32 diff = depth - D_800DD300[i];

            if (ABS(diff) < 300) {
                r = (D_800DD328[i][0] >> 8) & 0xF8;
                g = (D_800DD328[i][0] >> 3) & 0xF8;
                b = (D_800DD328[i][0] << 2) & 0xF8;
                D_800DD340 = D_800DD328[i][0];
                if (entry->field_34 != -1) {
                    D_8008A080[entry->field_34](entry, r, g, b);
                }
            }
        }
        entry->state = 0;
    }
    for (i = 0; i < 3; i++) {
        entry = &D_800DD348[i];
        if (entry->state == 3) {
            pixel = D_800DD310[i];
            colorPixel = D_800DD328[i];
            *pixel = 0xFFFF;
            entry->state = D_800BE9C0 + 1;
            func_1501A764(arg1, entry->field_0, entry->field_4, entry->field_8, &x, &y, &z);
            sx = x;
            sy = y;
            D_800DD300[i] = z;
            if (sx >= (s32)D_800BE628[arg1].left && sx < (s32)D_800BE628[arg1].right &&
                sy >= (s32)D_800BE628[arg1].top && sy < (s32)D_800BE628[arg1].bottom) {
                arg0 = func_15173D00(arg0, sx, sy, 1, (s32)pixel, (s32)colorPixel, arg1);
            }
        }
    }
    return arg0;
}

s32 func_151745F0(f32 arg0, f32 arg1, f32 arg2, void *arg3, s8 arg4, s32 arg5) {
    typedef struct { u32 words[9]; } Copy9;
    s32 i;
    Game1A11B0Entry *entry;
    for (i = 0; i < 3; i++) {
        entry = &D_800DD348[i];
        if (entry->state == 0) {
            entry->field_0 = arg0;
            entry->field_4 = arg1;
            entry->state = 3;
            entry->field_8 = arg2;
            entry->field_34 = arg4;
            entry->field_38 = arg5;
            if (arg3 != 0) {
                *(Copy9 *)((u8 *)entry + 0x10) = *(Copy9 *)arg3;
            }
            return 0;
        }
    }
    return 1;
}
