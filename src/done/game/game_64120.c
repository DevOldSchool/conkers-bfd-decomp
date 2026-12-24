#include "types.h"
#include "game_functions.h"
#include <PR/gbi.h>
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_64120.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 */

/* One row of look-at limits, in degrees. func_15039A78 and func_15039ED0 read all six words as floats. */
typedef struct Game64120Entry {
    f32 unk_00; /* largest yaw */
    f32 unk_04; /* smallest yaw */
    f32 unk_08; /* largest pitch */
    f32 unk_0C; /* smallest pitch */
    f32 unk_10; /* yaw margin: past unk_00 + unk_10 or unk_04 - unk_10 the old angles are kept */
    f32 unk_14; /* pitch margin, used in the same way */
} Game64120Entry;

typedef struct Game64120Rate {
    f32 yawBlend;
    f32 pitchBlend;
    f32 yawStep;
    f32 pitchStep;
} Game64120Rate;

/* The look-at (head turning) tables. func_15039CC8 takes a model type's group from D_80097E7C (group
 * number + 1, 0 for none) and looks for the model's animation in that group's list: D_80084380 points
 * to the 24 lists and D_80098050 gives their lengths. D_80098068 holds the yaw and pitch limits that
 * func_15036F34 and func_15039A54 select by row, D_800981A0 the turn rates of func_15038620.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 D_80097D90[117] = {
    22, 235, 13, 415, 14, 8, 240, 48, 114, 239, 88, 241,
    242, 89, 245, 20, 19, 7, 62, 61, 65, 37, 44, 169,
    36, 173, 46, 45, 105, 47, 369, 371, 372, 378, 370, 246,
    17, 38, 41, 124, 85, 86, 87, 73, 71, 53, 58, 63,
    93, 94, 95, 96, 97, 99, 130, 135, 136, 137, 138, 103,
    115, 134, 154, 155, 175, 148, 118, 119, 120, 189, 196, 197,
    198, 199, 190, 191, 192, 193, 180, 181, 182, 217, 250, 283,
    284, 285, 300, 301, 322, 302, 266, 62, 58, 394, 395, 441,
    442, 443, 444, 459, 460, 526, 527, 602, 603, 598, 607, 461,
    462, 463, 464, 623, 624, 625, 626, 627, 628,
};
const u8 D_80097E7C[187] = {
    12, 12, 12, 12, 12, 0, 0, 0, 0, 0, 0, 2,
    1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 6, 18, 2, 0,
    0, 0, 0, 0, 0, 13, 0, 0, 0, 0, 0, 0,
    0, 21, 0, 0, 14, 0, 4, 0, 0, 0, 7, 12,
    0, 0, 0, 0, 0, 0, 0, 0, 8, 0, 0, 0,
    0, 0, 0, 9, 0, 0, 0, 0, 10, 0, 0, 5,
    11, 0, 0, 0, 23, 0, 16, 17, 0, 0, 22, 16,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    15, 0, 0, 0, 0, 0, 0, 0, 16, 12, 0, 0,
    0, 19, 16, 0, 0, 0, 0, 0, 12, 0, 0, 0,
    0, 0, 0, 0, 12, 0, 0, 20, 6, 16, 0, 0,
    12, 0, 0, 6, 0, 0, 12, 24, 0, 0, 10, 10,
    12, 12, 0, 12, 12, 0, 0, 0, 0, 5, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 12, 12, 12, 2, 12,
    0, 0, 0, 0, 0, 0, 0,
};
const u16 D_80097F38[7] = { 4, 5, 6, 7, 9, 10, 11 };
const u16 D_80097F48[5] = { 1, 3, 4, 5, 6 };
const u16 D_80097F54[1] = { 1 };
const u16 D_80097F58[6] = { 0, 1, 2, 3, 4, 5 };
const u16 D_80097F64[7] = { 0, 1, 2, 3, 4, 5, 6 };
const u16 D_80097F74[11] = { 1, 5, 6, 7, 8, 9, 10, 11, 12, 13, 2 };
const u16 D_80097F8C[6] = { 1, 2, 5, 6, 8, 9 };
const u16 D_80097F98[3] = { 2, 3, 5 };
const u16 D_80097FA0[4] = { 0, 2, 5, 34 };
const u16 D_80097FA8[6] = { 2, 3, 6, 7, 8, 9 };
const u16 D_80097FB4[24] = { 2, 3, 6, 7, 8, 9, 12, 14, 17, 18, 19, 25, 11, 13, 16, 21, 29, 28, 34, 31, 4, 5, 13, 16 };
const u16 D_80097FE4[4] = { 0, 3, 4, 5 };
const u16 D_80097FEC[1] = { 21 };
const u16 D_80097FF0[6] = { 0, 6, 9, 10, 11, 24 };
const u16 D_80097FFC[1] = { 15 };
const u16 D_80098000[6] = { 13, 14, 16, 22, 18, 30 };
const u16 D_8009800C[1] = { 15 };
const u16 D_80098010[18] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 18, 19 };
const u16 D_80098034[1] = { 37 };
const u16 D_80098038[2] = { 8, 9 };
const u16 D_8009803C[2] = { 59, 60 };
const u16 D_80098040[4] = { 11, 19, 21, 20 };
const u16 D_80098048[4] = { 26, 0, 0, 0 };
const u8 D_80098050[24] = { 6, 3, 4, 6, 24, 4, 1, 6, 1, 6, 1, 117, 18, 10, 7, 1, 2, 7, 5, 1, 6, 4, 2, 4 };
const Game64120Entry D_80098068[13] = {
    { 70.0f, -70.0f, 47.0f, -47.0f, 30.0f, 43.0f },
    { 68.0f, -80.0f, 47.0f, -47.0f, 30.0f, 43.0f },
    { 70.0f, -70.0f, 30.0f, -10.0f, 20.0f, 60.0f },
    { 400.0f, -400.0f, 400.0f, -400.0f, 0.0f, 0.0f },
    { 120.0f, -120.0f, 90.0f, -40.0f, 50.0f, 30.0f },
    { 70.0f, -70.0f, 150.0f, -40.0f, 50.0f, 30.0f },
    { 90.0f, -90.0f, 80.0f, -80.0f, 30.0f, 30.0f },
    { 60.0f, -60.0f, 90.0f, -40.0f, 80.0f, 30.0f },
    { 70.0f, -70.0f, 40.0f, -40.0f, 20.0f, 30.0f },
    { 70.0f, -70.0f, 90.0f, -90.0f, 0.0f, 0.0f },
    { 90.0f, -90.0f, 90.0f, -90.0f, 0.0f, 0.0f },
    { 180.0f, -180.0f, 90.0f, -90.0f, 0.0f, 0.0f },
    { 35.0f, -35.0f, 90.0f, -90.0f, 45.0f, 45.0f },
};
const Game64120Rate D_800981A0[11] = {
    { 0.1f, 0.1f, 0.6f, 0.6f },
    { 0.4f, 0.4f, 1.5f, 1.5f },
    { 0.35f, 0.35f, 0.5f, 0.5f },
    { 0.35f, 0.35f, 0.5f, 0.5f },
    { 0.8f, 0.8f, 0.3f, 0.3f },
    { 0.7f, 0.7f, 2.0f, 2.0f },
    { 0.008f, 0.008f, 0.6f, 0.6f },
    { 0.08f, 0.08f, 0.6f, 0.6f },
    { 1.0f, 1.0f, 360.0f, 360.0f },
    { 0.08f, 0.08f, 0.6f, 0.6f },
    { 0.0f, 0.0f, 0.0f, 0.0f },
};

typedef struct Game64120InitBlock {
    f32 first[3];
    f32 second[3];
    f32 yawSpeed[3];
    f32 pitchSpeed[3];
    u8 field30[3];
    u8 field33[3];
    u8 field36[3];
    u8 pad39;
    s16 field3A[3];
    s16 field40[3];
    u8 pad46[2];
} Game64120InitBlock;

typedef struct Game64120InitState {
    u8 pad0[0x324];
    Game64120InitBlock *block;
} Game64120InitState;

void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);

typedef struct Game64120OutputBlock {
    u8 pad0[0x30];
    f32 x;
    f32 y;
    f32 z;
} Game64120OutputBlock;

typedef struct Game64120Output {
    u8 pad0[0x40];
    Game64120OutputBlock block;
} Game64120Output;

typedef struct Game64120Link {
    u8 unk_00[0x2C];
    s32 unk_2C;
    u8 unk_30[0x18];
    u8 *views;
    u8 unk_4C[0x6F0];
    s16 unk_73C;
    u8 unk_73E[2];
    Vec3f unk_740;
} Game64120Link;

void func_15036C70(Game64120InitState *arg0) {
    f32 value;
    s32 offset;
    Game64120InitBlock *block;

    block = func_10003C40(sizeof(*block), 1, 0, 0);
    arg0->block = block;
    func_100226F0(block, sizeof(*block));
    value = D_80098250;
    offset = 0;
    do {
        *(f32 *)((u8 *)arg0->block + offset) = value;
        *(f32 *)((u8 *)arg0->block + offset + 0xC) = value;
        offset += 4;
    } while (offset != 0xC);
}
void func_150379DC(f32 *, s32, s32, s32, f32, s32, s32);
void func_15038620(s32, s32, f32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 D_800C3FE8[3];

void func_15036CE8(void) {
    struct127 *record;
    s32 first;
    Game64120InitBlock *block;
    f32 value;
    s32 kind;
    s32 alpha;
    f32 range;
    s32 last;
    u32 id;
    u8 mode;

    alpha = 0xFF;
    range = 90.0f;
    id = D_800C3E78;
    record = &D_800CC2D0[id];
    block = record->lookJoints;
    if (block != 0) {
        kind = record->id;
        switch (kind) {
        case 0x3B:
        case 0x75:
        case 0x80:
        case 0x88:
        case 0x90:
        case 0x96:
        case 0x98:
        case 0x9C:
        case 0x9D:
        case 0x9F:
        case 0xA0:
        case 0xB0:
        case 0xB1:
        case 0xB2:
        case 0xB4:
            if (D_800C3FFA == 0) {
                D_800C3FFA = 1;
                return;
            }
            break;
        }
        if (D_800C35EA[0] == 1 && D_800C3FFA == 0) {
            D_800C3FFA = 1;
            return;
        }
        first = 0;
        last = 1;
        if (D_800C3FFA == 0) {
            mode = 7;
            last = 0;
            first = 1;
            if (D_800D154C->unk2F8 & 0x100) {
                block->field3A[0] = 0x2D;
                block->field40[0] = 0x40;
            } else {
                value = -99999.0f;
                if (value == block->first[0]) {
                    D_800C3FFA = 1;
                    return;
                }
            }
        } else {
            mode = 0xC;
            // RULE-EXCEPTION: compiler-deleted, dead store; value is not read on this path, but the constant fill for the stores below then follows the mode load (0x15036E38 addiu $v1,$zero,0xC between lui $at and 0x15036E3C lwc1 $fv0); without it the fill precedes it (score 200)
            value = -99999.0f;
        }
        if (D_800C3FFA == 0 && !(D_800D154C->unk2F8 & 0x100)) {
            D_800C3FE8[0] = -99999.0f;
            D_800C3FE8[1] = -99999.0f;
            D_800C3FE8[2] = -99999.0f;
        } else {
            func_150379DC(D_800C3FE8, mode, 0, D_800C3E78, range, alpha, 0);
        }
        func_15038620(mode, 0, D_800C3FE8, D_800C3E78, first, 0,
                       D_800C3FFA, 3, 0, 0, 0, last, 0);
        D_800C3FFA++;
    }
}
void func_1503B708(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                   s32 arg5, f32 *arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10);

void func_15036F34(void) {
    const Game64120Entry *e;
    s32 modeA;
    s32 speed;
    s32 entry;
    s32 style;
    s32 modeB;
    f32 range;
    f32 yOffset;
    s32 smooth;
    s32 alpha;
    s32 lock;
    s32 snap;
    s32 track;
    s32 force;
    s32 reset;
    s32 hold;
    s32 blend;

    alpha = 0x100;
    hold = 1;
    speed = 1;
    entry = 2;
    style = 3;
    force = 0;
    smooth = 0;
    lock = 0;
    snap = 0;
    track = 0;
    blend = 0;
    yOffset = 0.0f;
    reset = 0;
    range = 1600000000.0f;
    switch (D_800CC2D0[D_800C3E78].id) {
    case 0x82:
        modeA = 0xC;
        modeB = 1;
        break;
    case 0xA2:
        modeA = 4;
        modeB = 3;
        break;
    case 0xA4:
        modeA = 4;
        modeB = 3;
        break;
    case 0x5E:
        modeA = 4;
        modeB = 3;
        break;
    case 0x97:
        modeA = 4;
        modeB = 3;
        break;
    case 0x31:
        modeA = 5;
        modeB = 4;
        break;
    case 0x8B:
        modeA = 0x21;
        modeB = 0x20;
        break;
    case 0x87:
    case 0xB5:
        modeA = 4;
        modeB = 3;
        break;
    case 0x86:
        if (D_800C3FFA == 0) {
            modeA = 4;
            modeB = 3;
            speed = 10;
        } else {
            modeA = 5;
            modeB = 4;
        }
        break;
    case 0x99:
        if (D_800C3FFA == 0) {
            modeA = 4;
            modeB = 3;
            speed = 10;
        } else {
            modeA = 5;
            modeB = 4;
        }
        break;
    case 0x11:
        if (D_800C3FFA == 0) {
            modeA = 4;
            modeB = 3;
            speed = 10;
        } else {
            modeA = 5;
            modeB = 4;
        }
        break;
    case 0x14:
        if (D_800C3FFA == 0) {
            modeA = 4;
            modeB = 3;
            speed = 10;
        } else {
            modeA = 5;
            modeB = 4;
        }
        break;
    case 0x79:
        modeA = 0x1B;
        modeB = 0x1A;
        break;
    case 0x21:
        modeA = 0x19;
        modeB = 0x18;
        break;
    case 0x7B:
        if (D_800C3FFA == 0) {
            modeA = 3;
            modeB = 2;
        } else {
            yOffset = -165.0f;
            entry = 10;
            speed = 7;
            switch (D_800CC2D0[D_800C3E78].animationId.uh) {
            case 7:
            case 9:
                lock = 1;
                break;
            case 0x14:
                alpha = 0x7E;
                yOffset = 0.0f;
                speed = 9;
                entry = 11;
                break;
            default:
                reset = 1;
            }
            if (D_800C3FFA == 1) {
                modeA = 0x16;
                modeB = 0x16;
                blend = 2;
                force = 1;
            } else {
                modeA = 0x1A;
                modeB = 0x1A;
                blend = 1;
            }
        }
        track = 1;
        break;
    case 0x7C:
        modeA = 1;
        modeB = 0;
        lock = 1;
        blend = 3;
        break;
    case 0x6C:
        modeA = 0x11;
        modeB = 0x10;
        break;
    case 0x34:
        modeA = 4;
        modeB = 3;
        break;
    case 0x76:
        modeA = 4;
        modeB = 3;
        break;
    case 0x69:
        modeA = 4;
        modeB = 3;
        break;
    case 0x8A:
        if (D_800BE616 != 0) {
            return;
        }
        modeA = 4;
        modeB = 0;
        if (D_800CC2D0[D_800C3E78].unk2E8 == 1) {
            return;
        }
        yOffset = -100.0f;
        style = 2;
        entry = 0xC;
        break;
    case 0x5A:
    case 0x5F:
    case 0x74:
    case 0x7A:
    case 0x8D:
        modeA = 3;
        modeB = 2;
        break;
    case 0x58:
        modeA = 4;
        modeB = 3;
        break;
    case 0x5B:
        modeA = 4;
        modeB = 3;
        break;
    case 0x54:
        modeA = 0x1D;
        modeB = 0x1C;
        lock = 1;
        break;
    case 0x29:
        modeA = 2;
        modeB = 1;
        break;
    case 0x4B:
        if (D_800C3FFA == 0) {
            modeA = 0x2B;
            modeB = 4;
            speed = 6;
            hold = 0;
        } else {
            modeA = 0x2C;
            modeB = 4;
        }
        lock = 1;
        track = 1;
        break;
    case 0x50:
    case 0x9A:
    case 0x9B:
        modeA = 0xD;
        modeB = 2;
        break;
    case 0x4A:
        modeA = 1;
        modeB = 0;
        style = 1;
        smooth = 1;
        break;
    case 0x47:
        modeA = 1;
        modeB = 0;
        style = 1;
        smooth = 1;
        break;
    case 0x44:
        modeA = 3;
        modeB = 3;
        break;
    case 0x28:
        if (D_800C3FFA == 0) {
            modeA = 2;
            modeB = 0;
            style = 1;
            smooth = 1;
            speed = 4;
            snap = 1;
        } else {
            modeA = 3;
            modeB = 2;
            style = 2;
            smooth = 1;
            speed = 4;
            snap = 1;
        }
        break;
    case 0x2B:
        modeA = 1;
        modeB = 0;
        entry = 3;
        speed = 3;
        style = 1;
        smooth = 1;
        lock = 1;
        break;
    case 0x3A:
    case 0x3D:
        modeA = 5;
        modeB = 4;
        entry = 5;
        break;
    case 0x53:
    case 0xA5:
        modeA = 5;
        modeB = 0;
        entry = 7;
        break;
    case 0x36:
        modeA = 4;
        modeB = 3;
        entry = 4;
        break;
    case 0x2D:
        modeA = 5;
        modeB = 4;
        lock = 1;
        break;
    case 0x0C:
    case 0x16:
    case 0x22:
    case 0xB3:
        modeA = 4;
        modeB = 3;
        break;
    case 0x7D:
        modeA = 4;
        modeB = 3;
        break;
    case 0x20:
    case 0x8C:
    case 0x93:
        modeA = 2;
        modeB = 1;
        break;
    case 0x05:
    case 0xAD:
    case 0xAE:
    case 0xAF:
        if (D_800C3FFA == 0) {
            modeA = 1;
            modeB = 0;
            speed = 2;
            hold = 0;
        } else {
            modeA = 0x10;
            modeB = 1;
        }
        break;
    case 0x12:
        style = 2;
        entry = 8;
        track = 1;
        if (D_800C3FFA == 0) {
            modeA = 1;
            modeB = 0;
        } else if (D_800C3FFA == 1) {
            modeA = 3;
            modeB = 0;
        } else {
            modeA = 5;
            modeB = 0;
        }
        lock = 1;
        break;
    default:
        return;
    }
    if (reset) {
        D_800C3FE8[0] = -99999.0f;
        D_800C3FE8[1] = -99999.0f;
        D_800C3FE8[2] = -99999.0f;
    } else if (D_800C3FFA == 0 || force) {
        e = &D_80098068[entry - 1];
        func_1503B708(D_800C3FE8, modeA, modeB, D_800C3E78, e->unk_10 + e->unk_00,
                      alpha, &range, smooth, lock, track, blend);
        D_800C3FE8[1] += yOffset;
    }
    func_15038620(modeA, modeB, D_800C3FE8, D_800C3E78, entry, speed, D_800C3FFA, style, smooth,
                  snap, 0, hold, blend);
    D_800C3FFA++;
}
void func_15038468(f32 *, f32 *, f32, f32, f32, s32);

s32 func_15037698(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, f32 *arg6, f32 arg7, s32 arg8, s32 arg9) {
    f32 *first;
    f32 *second;
    f32 delta[3];
    f32 basis[3];
    f32 x;
    f32 y;
    f32 z;
    f32 angle;
    f32 elevation;
    struct127 *record;

    if (arg8 != 0) {
        arg6[0] = arg3;
        arg6[1] = arg4;
        arg6[2] = arg5;
        return 1;
    }
    record = &D_800CC2D0[arg0];
    if (record->jointMatrices == NULL) {
        return 0;
    }
    first = (f32 *)((u8 *)record->jointMatrices + (arg1 << 6));
    second = (f32 *)((u8 *)record->jointMatrices + (arg2 << 6));
    first[3] = second[3] = second[7] = second[11] = 0.0f;
    first[7] = first[11] = 0.0f;
    first[15] = second[15] = 1.0f;
    basis[0] = first[4];
    basis[1] = first[5];
    basis[2] = first[6];
    delta[0] = arg3 - first[12];
    delta[1] = arg4 - first[13];
    delta[2] = arg5 - first[14];
    x = delta[0] * second[0] + delta[1] * second[1] + delta[2] * second[2];
    y = delta[0] * second[4] + delta[1] * second[5] + delta[2] * second[6];
    z = delta[0] * second[8] + delta[1] * second[9] + delta[2] * second[10];
    func_15038468(&angle, &elevation, x, y, z, arg9);
    if (angle < arg7 && -arg7 < angle) {
        arg6[0] = arg3;
        arg6[1] = arg4;
        arg6[2] = arg5;
        return 1;
    }
    return 0;
}

s32 func_15037880(s32 arg0, f32 *arg1) {
    struct127 *temp_v0;
    f32 temp_fv0;
    f32 temp_fv1;
    s32 temp_t8;

    temp_v0 = &D_800CC2D0[arg0];
    temp_t8 = temp_v0->unk2F8 & 7;
    if (temp_t8 == 1) {
        arg1[0] = D_800DBFF0->position.x;
        arg1[1] = D_800DBFF0->position.y;
        arg1[2] = D_800DBFF0->position.z;
        return 1;
    }
    if (temp_t8 == 2) {
        if (temp_v0->unk5 == 4) {
            temp_fv0 = temp_v0->x_position - (f32)D_800C3FF4[0];
            temp_fv1 = temp_v0->z_position - (f32)D_800C3FF4[2];
            if (62500.0f < ((temp_fv0 * temp_fv0) + (temp_fv1 * temp_fv1))) {
                return 1;
            }
        }
        arg1[0] = (f32)D_800C3FF4[0];
        arg1[1] = (f32)D_800C3FF4[1];
        arg1[2] = (f32)D_800C3FF4[2];
        return 1;
    }
    if (temp_t8 == 3) {
        return 1;
    }
    return 0;
}
typedef struct Game64120Model {
    u8 unk_00[5];
    u8 unk_05;
    u8 unk_06[0xE];
    Vec3f unk_14;
} Game64120Model;

typedef struct Game64120Node {
    EffectLink link;
    u8 unk_0C[0x8C];
    Vec3f unk_98;
} Game64120Node;

/* The nodes on lists 25 and 72 keep their position at 0x38 and a flag at 0x66. */
typedef struct Game64120FlagNode {
    EffectLink link;
    u8 unk_0C[0x2C];
    Vec3f unk_38;
    u8 unk_44[0x22];
    u16 unk_66;
} Game64120FlagNode;

ActorAttachment *func_150319CC(s32, struct127 *);
s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
void func_1507E9E8(s32, s32);
void *func_15083E90(u8);

/*
 * This unit's .data section, 0x80084380-0x80084409 plus end-of-object padding to 0x80084410:
 * the 24 animation-id lists func_15039CC8 selects by group (u16 arrays in this unit's
 * .rodata, D_80098050 holds their lengths), the eight-word initializer func_150379DC copies
 * into its frame, the ring index func_150379DC keeps, and the motion offsets func_1503A678
 * selects by D_800C3FFA.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
const u16 *D_80084380[] = {
    D_80097F8C, D_80097F98, D_80097FA0, D_80097FA8, D_80097FB4, D_80097FE4, D_80097FEC, D_80097FF0,
    D_80097FFC, D_80098000, D_8009800C, D_80097D90, D_80098010, D_80097F74, D_80097F64, D_80098034,
    D_80098038, D_80097F38, D_80097F48, D_80097F54, D_80097F58, D_80098040, D_8009803C, D_80098048,
};

void func_150379DC(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    static u32 sIndex = 0;
    struct127 *record;
    s32 result;
    s16 height;
    s32 state;
    u32 i;
    f32 radius;
    f32 dist;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 x;
    u32 bestIndex;
    f32 best;
    f32 y;
    f32 z;

    arg0[0] = -99999.0f;
    arg0[1] = -99999.0f;
    arg0[2] = -99999.0f;
    D_800C3FD0[0] = -99999.0f;
    D_800C3FD0[1] = -99999.0f;
    D_800C3FD0[2] = -99999.0f;
    if (D_800C35EA[0] == 1 || D_800C35EA[1] == 1) {
        return;
    }
    record = &D_800CC2D0[arg3];
    if (D_800CC2D0[arg3].camera != NULL && D_800CC2D0[arg3].camera->movementMode == 0x100 &&
        D_800CC2D0[arg3].camera->unk73C != 0) {
        Vec3f lockPos;

        lockPos = ((struct Game64120Link *)D_800CC2D0[arg3].camera)->unk_740;
        arg0[0] = lockPos.x;
        arg0[1] = lockPos.y;
        arg0[2] = lockPos.z;
        return;
    }
    if (func_15037880(arg3, arg0) != 0) {
        return;
    }
    if (arg3 == 0 && D_800CC2D0[arg3].animationId.uh == 0x81) {
        ActorAttachment *actor;
        AttachedModel *inner;
        struct Game71240TransformSource *source;
        Vec3f target;
        Game64120Model *model;

        if ((actor = func_150319CC(0x1F, record)) != NULL && (inner = actor->model) != NULL &&
            inner->matricesReady != 0 && (source = (struct Game71240TransformSource *)inner->matrices[D_800BE9C0]) != NULL &&
            (model = func_15083E90(actor->actorId)) != NULL) {
            if (model->unk_05 == 5) {
                target.x = model->unk_14.x;
                target.y = model->unk_14.y;
                target.z = model->unk_14.z;
            } else {
                func_15043FF0(&target, source);
            }
            if (func_15037698(arg3, arg1, arg2, target.x, target.y, target.z, arg0, arg4, 0, arg6) != 0) {
                return;
            }
        }
    }
    height = D_800CC2D0[arg3].x_position;
    state = 0;
    best = 1600000000.0f;
    result = func_150380C0(arg0, arg1, arg2, arg3, arg4, arg5, &best, 0, 0, 0, arg6);
    if (result != 0 && best != 1600000000.0f) {
        state = 1;
    }
    if (sIndex >= D_800C6654) {
        sIndex = 0;
    }
    if (D_800C6654 != 0) {
        i = sIndex;
        bestIndex = -1;
        do {
            if (height < D_800C6650[i].maxX && D_800C6650[i].minX < height && D_800C6650[i].flags == 0) {
                radius = D_800C6650[i].radiusSquared;
                x = D_800C6650[i].x;
                y = D_800C6650[i].y;
                z = D_800C6650[i].z;
                // RULE-EXCEPTION: in-place update, the ROM squares dz and dy in their own registers (0x15037D74 mul.s
                // $fv0,$fv0,$fv0; 0x15037F48 likewise in the node loop); dx * dx + dz * dz + dy * dy scores 5139.
                dz = D_800CC2D0[arg3].z_position - z;
                dz *= dz;
                dy = D_800CC2D0[arg3].y_position - y;
                dy *= dy;
                dx = height - x;
                dist = dx * dx + dz + dy;
                if (dist < radius && dist < best &&
                    func_15037698(arg3, arg1, arg2, x, y + 50.0f, z, arg0, arg4, 0, arg6) != 0) {
                    bestIndex = i;
                    best = dist;
                }
            }
            i++;
            if (i == D_800C6654) {
                i = 0;
            }
        } while (i != sIndex);
        if (bestIndex != -1) {
            sIndex = bestIndex;
            state = 2;
        }
    }
    {
        f32 point[3];
        f32 range;
        s32 types[8] = { 10, 21, 22, 23, 19, 20, 25, 72 };
        s32 group;
        s32 slot;
        Game64120Node *node;
        s32 found;
        s32 type;

        for (group = 0; group < 2; group++) {
            for (slot = 0; slot < 8; slot++) {
                type = types[slot];
                for (node = (Game64120Node *)D_800DCE50[group][type]; node != NULL; node = (Game64120Node *)node->link.next) {
                    if (type == 25 || type == 72) {
                        // RULE-EXCEPTION: frame, the ROM has a declaring block with a one-word local here (move $v0,$zero
                        // stays above the bnez at 0x15037ED0, and 0x15037EFC is b with a nop in its delay slot). Casting
                        // node instead gives frame 0x148 (score 795); other one-word locals give the same bytes.
                        Game64120FlagNode *flagNode = (Game64120FlagNode *)node;

                        if (flagNode->unk_66 == 0) {
                            range = 250000.0f;
                            found = 1;
                            point[0] = flagNode->unk_38.x;
                            point[1] = flagNode->unk_38.y;
                            point[2] = flagNode->unk_38.z;
                        } else {
                            found = 0;
                        }
                    } else {
                        range = 250000.0f;
                        found = 1;
                        point[0] = node->unk_98.x;
                        point[1] = node->unk_98.y;
                        point[2] = node->unk_98.z;
                    }
                    if (found != 0) {
                        z = point[2];
                        y = point[1];
                        x = point[0];
                        dz = D_800CC2D0[arg3].z_position - z;
                        dz *= dz;
                        dy = D_800CC2D0[arg3].y_position - y;
                        dy *= dy;
                        dx = height - x;
                        dist = dx * dx + dz + dy;
                        if (dist < range && dist < best &&
                            func_15037698(arg3, arg1, arg2, x, y, z, arg0, arg4, 0, arg6) != 0) {
                            state = 3;
                            best = dist;
                        }
                    }
                }
            }
        }
    }
    if (state == 1) {
        func_1507E9E8((s32)record, result - 1);
    } else if (state == 2) {
        if (D_800C6650[bestIndex].unk_12 != 0) {
            func_1507E9E8((s32)record, D_800C6650[bestIndex].unk_12 - 1);
        }
    } else if (state == 3) {
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here, so its wording and position are a guess; any other test the compiler deletes after the state 2 arm
        // gives the same bytes. Without it 0x15038074, a branch to the next instruction, disappears (score 430).
    }
}
s32 func_15037698(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);

s32 func_150380C0(f32 *output, s32 arg1, s32 arg2, s32 ownerIndex, f32 arg4,
                   s32 preferredType, f32 *bestDistance, s32 arg7,
                   s32 arg8, s32 arg9, s32 arg10) {
    s32 index;
    f32 distance;
    f32 dx;
    f32 dz;
    f32 dy;
    s32 found;
    f32 radius;
    s32 type;
    s32 ownerLink;
    s32 includeSameType;
    s32 excludedType;

    found = -1;
    includeSameType = 1;
    excludedType = -1;
    if (D_800C35EA[0] == 1 || D_800C35EA[1] == 1) {
        output[0] = -99999.0f;
        output[1] = -99999.0f;
        output[2] = -99999.0f;
        return 0;
    }
    // RULE-EXCEPTION: once-used hoisted value, the reference computes ownerIndex + 1 before the loop and keeps it in its own home (0x1503815C addiu $t8,$s1,0x1; 0x15038168 sw $t8,0x5C($sp); 0x15038214 lw $t7,0x5C($sp)); comparing with ownerIndex + 1 in the loop scores 2113 with frame 0x78, an unused declaration in its place 1900
    ownerLink = ownerIndex + 1;
    type = D_800CC2D0[ownerIndex].id;
    if (type == 5 || type == 0xAD || type == 0xAE || type == 0xAF) {
        includeSameType = 0;
    }
    if (type == 0x2D) {
        excludedType = 0x2C;
    }
    if (arg9 == 0) {
        radius = D_800CC2D0[ownerIndex].sightRange * 8;
        // RULE-EXCEPTION: in-place update, the reference squares the converted radius in its own register (0x150381B8 mul.s $ft4,$ft4,$ft4); (f32)(r * 8) * (f32)(r * 8) scores 25
        radius *= radius;
    } else {
        radius = 1600000000.0f;
    }
    for (index = 0; index != 25; index++) {
        if (D_800CC2D0[index].interaction_state == 0) {
            continue;
        }
        if (D_800CC2D0[index].id == 0xFF) {
            continue;
        }
        if (index == ownerIndex) {
            continue;
        }
        if (ownerLink == D_800CC2D0[index].parentIndexPlusOne) {
            continue;
        }
        if (D_800CC2D0[ownerIndex].parentIndexPlusOne == index + 1) {
            continue;
        }
        if (includeSameType == 0 && type == D_800CC2D0[index].id) {
            continue;
        }
        if (excludedType == D_800CC2D0[index].id) {
            continue;
        }
        if ((arg8 != 0 || (D_800CC2D0[ownerIndex].unk2F8 & 7) == 4) && D_800CC2D0[index].playerIndex == 0xFF) {
            continue;
        }
        if ((D_800CC2D0[ownerIndex].unk2F8 & 7) == 5 && D_800CC2D0[index].playerIndex != 0xFF) {
            continue;
        }
        dx = D_800CC2D0[ownerIndex].x_position - D_800CC2D0[index].x_position;
        dz = D_800CC2D0[ownerIndex].z_position - D_800CC2D0[index].z_position;
        dy = D_800CC2D0[ownerIndex].y_position - D_800CC2D0[index].y_position;
        // RULE-EXCEPTION: in-place update, the reference squares dx, dz and dy in their own registers (0x150382C8 mul.s $fv0,$fv0,$fv0); dx * dx + dz * dz + dy * dy scores 130
        dx *= dx;
        dz *= dz;
        dy *= dy;
        distance = dx + dz + dy;
        if (index == D_800CC2D0[ownerIndex].unk222 && (D_800CC2D0[ownerIndex].unk223 == 1 || D_800CC2D0[ownerIndex].unk223 == 0xC)) {
            distance = 0.0f;
        }
        if ((distance < radius && distance < *bestDistance) || preferredType == D_800CC2D0[index].id) {
            if (func_15037698(ownerIndex, arg1, arg2, D_800CC2D0[index].unk_1A4, D_800CC2D0[index].unk_1AA, D_800CC2D0[index].unk_1A8,
                              output, arg4, arg7, arg10) != 0) {
                *bestDistance = distance;
                found = index;
                if (preferredType == D_800CC2D0[index].id) {
                    break;
                }
            }
        }
    }
    if (found != -1) {
        return D_800CC2D0[found].unk_13B + 1;
    }
    output[0] = -99999.0f;
    output[1] = -99999.0f;
    output[2] = -99999.0f;
    return 0;
}
/* Call context: func_150484A0: unique active project prototype */
f32 func_150484A0(f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15038468(f32 *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, s32 arg5) {
    f32 var_fv0;
    f32 factor;

    switch (arg5) {                                 /* irregular */
    case 0:
        *arg0 = func_150484A0(arg2, arg4);
        var_fv0 = func_150484A0(arg3, sqrtf((arg2 * arg2) + (arg4 * arg4)));
        *arg1 = var_fv0;
        break;
    case 1:
        *arg0 = func_150484A0(-arg4, arg2);
        var_fv0 = func_150484A0(arg3, sqrtf((arg2 * arg2) + (arg4 * arg4)));
        *arg1 = var_fv0;
        break;
    case 2:
        *arg0 = func_150484A0(arg4, -arg2);
        var_fv0 = func_150484A0(arg3, sqrtf((arg2 * arg2) + (arg4 * arg4)));
        *arg1 = var_fv0;
        break;
    case 3:
        *arg0 = func_150484A0(arg4, -arg3);
        var_fv0 = func_150484A0(-arg2, sqrtf((arg3 * arg3) + (arg4 * arg4)));
        *arg1 = var_fv0;
        break;
    }
    factor = 57.295776f;
    *arg0 *= factor;
    *arg1 *= factor;
    var_fv0 = *arg0;
    if (var_fv0 > 180.0f) {
        *arg0 = var_fv0 - 360.0f;
    }
    var_fv0 = *arg1;
    if (var_fv0 > 180.0f) {
        *arg1 = var_fv0 - 360.0f;
    }
}


void func_10023A10(void *, void *, s32);
s32 func_15021DB8(f32 *, f32 *, f32 *, f32 *, s32, s32);
void func_15039ED0(s32, f32 *, f32 *, f32 *, f32 *, f32, f32, s32, s32);
void func_15049C40(void *, void *);
void func_15049CB8(f32 matrix[4][4], f32 *result);
void func_15049EDC(f32 *q0, f32 *q1, f32 t, f32 *out);
void func_1504A140(f32 *q, f32 m[4][4]);
void func_150A7A48(void *, void *, void *);
void func_150A8050(void *, f32, f32, f32);

f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_15038620(s32 arg0, s32 arg1, f32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6,
                   s32 arg7, s32 arg8, s32 arg9, s32 arg10, s32 arg11, s32 arg12) {
    f32 (*m0)[4];
    f32 (*m1)[4];
    f32 result[4][4];
    f32 scale[3];
    f32 dir[3];
    f32 x;
    f32 y;
    f32 z;
    f32 yaw;
    f32 pitch;
    f32 roll;
    f32 rotB[4][4];
    f32 rotA[4][4];
    f32 rotC[4][4];
    f32 up[3];
    f32 origYaw;
    f32 origPitch;
    f32 clampYaw;
    f32 clampPitch;
    s32 step;
    Game64120Link *target;
    s32 found;
    struct127 *record;
    s32 fade;
    s32 blendMode;
    f32 factor;
    f32 rateX;
    f32 rateY;
    f32 limitX;
    f32 limitY;
    s32 unset;
    s32 flag;
    f32 foundAngles[2];
    f32 totalYaw;
    f32 totalPitch;
    // RULE-EXCEPTION: frame-only pointer local (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM frame of 0x268 holds one more
    // local word that no instruction touches, so its name and type are a guess and another used one-word local also fits;
    // without it the frame is 0x260 (score 2301).
    const Game64120Rate *rate;
    Game64120InitBlock *block;
    f32 quatB[4];
    f32 quatA[4];
    f32 quatC[4];

    record = &D_800CC2D0[arg3];
    block = record->lookJoints;
    if (block == NULL) {
        return;
    }
    yaw = 0.0f;
    pitch = 0.0f;
    roll = 0.0f;
    if (D_800C3FFA == 0) {
        record->lookYaw = 0;
    }
    found = func_15021DB8(&yaw, &pitch, &roll, arg2, arg3, 0);
    if (found) {
        foundAngles[0] = yaw;
        foundAngles[1] = pitch;
    }
    blendMode = 0;
    D_800C3FDC = 0;
    // RULE-EXCEPTION: integer zeros for floats (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM makes a separate zero for each of
    // these (0x150386E0 and 0x150386E4 mtc1 $zero) although $f18 already holds 0.0f; with 0.0f the score is 3825.
    clampPitch = 0;
    clampYaw = 0;
    if (arg2[0] == -99999.0f && arg2[1] == -99999.0f && arg2[2] == -99999.0f) {
        unset = 1;
    } else {
        unset = 0;
    }
    if (unset && !found && block->field30[arg6] == 0) {
        block->yawSpeed[arg6] = 0.0f;
        block->pitchSpeed[arg6] = 0.0f;
        block->field33[arg6] = 10;
        block->first[arg6] = -99999.0f;
        block->second[arg6] = -99999.0f;
        block->field3A[arg6] = 0;
        block->field40[arg6] = 0;
        return;
    }
    flag = record->unk2FB & 4;
    if (!found && flag) {
        if (block->field36[arg6] == 0) {
            block->field33[arg6] = 10;
        }
        if (block->field33[arg6] == 0) {
            block->yawSpeed[arg6] = 0.0f;
            block->pitchSpeed[arg6] = 0.0f;
            block->first[arg6] = -99999.0f;
            block->second[arg6] = -99999.0f;
            block->field3A[arg6] = 0;
            block->field40[arg6] = 0;
            return;
        }
    }
    fade = 0;
    block->field36[arg6] = flag;
    if (block->field33[arg6] < 2) {
        if (block->field30[arg6] > 0) {
            if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
                block->field30[arg6]--;
            }
            if (block->field30[arg6] == 0) {
                fade = 1;
            }
        }
    }
    if (!unset && block->field30[arg6] && block->field30[arg6] < 10) {
        block->field33[arg6] = (10 - block->field30[arg6]) * 10 / 10.0f;
        block->field30[arg6] = 0;
    }
    up[1] = 0.0f;
    switch (arg12) {
    case 0:
        up[0] = 0.0f;
        up[2] = 1.0f;
        break;
    case 1:
        up[2] = 0.0f;
        up[0] = 1.0f;
        break;
    case 2:
        up[2] = 0.0f;
        up[0] = -1.0f;
        break;
    case 3:
        up[0] = 0.0f;
        up[2] = 0.0f;
        up[1] = -1.0f;
        break;
    }
    m0 = ((f32 (*)[4][4])record->jointMatrices)[arg0];
    m1 = ((f32 (*)[4][4])record->jointMatrices)[arg1];
    m1[0][3] = m1[1][3] = m1[2][3] = 0.0f;
    m0[0][3] = m0[1][3] = m0[2][3] = 0.0f;
    m1[3][3] = 1.0f;
    m0[3][3] = 1.0f;
    if (!found) {
        dir[0] = up[0] * m0[0][0] + up[1] * m0[1][0] + up[2] * m0[2][0];
        dir[1] = up[0] * m0[0][1] + up[1] * m0[1][1] + up[2] * m0[2][1];
        dir[2] = up[0] * m0[0][2] + up[1] * m0[1][2] + up[2] * m0[2][2];
        x = dir[0] * m1[0][0] + dir[1] * m1[0][1] + dir[2] * m1[0][2];
        y = dir[0] * m1[1][0] + dir[1] * m1[1][1] + dir[2] * m1[1][2];
        z = dir[0] * m1[2][0] + dir[1] * m1[2][1] + dir[2] * m1[2][2];
        func_15038468(&yaw, &pitch, x, y, z, arg12);
    }
    if (yaw > 180.0f) {
        yaw -= 360.0f;
    }
    if (pitch > 180.0f) {
        pitch -= 360.0f;
    }
    if (block->first[arg6] == -99999.0f) {
        block->first[arg6] = yaw;
        block->second[arg6] = pitch;
        block->yawSpeed[arg6] = 0.0f;
        block->pitchSpeed[arg6] = 0.0f;
    }
    if (D_800C3FFA == 0) {
        record->lookYaw = (s32)(yaw * 0.7111111f);
    }
    origYaw = yaw;
    origPitch = pitch;
    if ((fade && !found) || D_800BE9B4 != 0) {
        func_15039ED0(arg4, &yaw, &pitch, &clampYaw, &clampPitch, origYaw, origPitch, arg3, arg6);
        block->yawSpeed[arg6] = 0.0f;
        block->pitchSpeed[arg6] = 0.0f;
        // RULE-EXCEPTION: compiler-deleted dead store (maintainer ruling 2026-12-22, MATCH-PENDING): second[arg6] = pitch is overwritten
        // below and leaves nothing in the ROM; the ROM does keep the equally dead first[arg6] = yaw at 0x15038CF8, which
        // 0x15038D04 overwrites. Without the second[] store the first[] store disappears too (score 9317).
        block->first[arg6] = yaw;
        block->second[arg6] = pitch;
        block->field33[arg6] = 10;
        block->first[arg6] = -99999.0f;
        block->second[arg6] = -99999.0f;
        return;
    }
    dir[0] = arg2[0] - m0[3][0];
    dir[1] = arg2[1] - m0[3][1];
    dir[2] = arg2[2] - m0[3][2];
    if (!unset || found) {
        if (!found) {
            x = dir[0] * m1[0][0] + dir[1] * m1[0][1] + dir[2] * m1[0][2];
            y = dir[0] * m1[1][0] + dir[1] * m1[1][1] + dir[2] * m1[1][2];
            z = dir[0] * m1[2][0] + dir[1] * m1[2][1] + dir[2] * m1[2][2];
            func_15038468(&yaw, &pitch, x, y, z, arg12);
            if (yaw > 0.0f) {
                yaw -= arg10;
            } else if (yaw < 0.0f) {
                yaw += arg10;
            }
        } else {
            D_800C3FDC = 1;
            D_800C3FE0 = yaw;
            D_800C3FE4 = pitch;
        }
        target = (struct Game64120Link *)D_800CC2D0[D_800C3E78].camera;
        if (target != NULL && target->unk_2C == 0x100 && (yaw > 100.0f || yaw < -100.0f)) {
            dir[0] = -dir[0];
            dir[1] = 20.0f - dir[1];
            dir[2] = -dir[2];
            x = dir[0] * m1[0][0] + dir[1] * m1[0][1] + dir[2] * m1[0][2];
            y = dir[0] * m1[1][0] + dir[1] * m1[1][1] + dir[2] * m1[1][2];
            z = dir[0] * m1[2][0] + dir[1] * m1[2][1] + dir[2] * m1[2][2];
            func_15038468(&yaw, &pitch, x, y, z, arg12);
        }
        D_800C3FD0[0] = m0[3][0] + dir[0] * 100.0f;
        D_800C3FD0[1] = m0[3][1] + dir[1] * 100.0f;
        D_800C3FD0[2] = m0[3][2] + dir[2] * 100.0f;
        if (arg8 == 0) {
            func_15039ED0(arg4, &yaw, &pitch, &clampYaw, &clampPitch, origYaw, origPitch, arg3, arg6);
        }
    } else {
        yaw = origYaw;
        pitch = origPitch;
    }
    if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
        f32 deltaYaw;
        f32 deltaPitch;

        rate = &D_800981A0[arg5];
        rateX = rate->yawBlend;
        rateY = rate->pitchBlend;
        limitX = rate->yawStep;
        limitY = rate->pitchStep;
        if (D_800C35EA[0] == 1) {
            rateY = rateX = 1.0f;
            limitY = limitX = 5.0f;
        }
        if (block->field33[arg6] > 0) {
            blendMode = 2;
            factor = 10 - block->field33[arg6];
            factor /= 10.0f;
            if (!flag) {
                factor = 1.0f - factor;
            }
        } else if (block->field30[arg6] && block->field30[arg6] < 10) {
            blendMode = 1;
            factor = 10 - block->field30[arg6];
            factor /= 10.0f;
        } else {
            // RULE-EXCEPTION: compiler-deleted same-value store (maintainer ruling 2026-12-22, MATCH-PENDING): blendMode is already 0 here
            // and the ROM shows no store; without this arm the score is 5347.
            blendMode = 0;
        }
        if (blendMode == 1) {
            rateX += (1.0f - rateX) * factor;
            rateY += (1.0f - rateY) * factor;
        }
        if (arg8 != 0) {
            if (yaw > 90.0f && block->first[arg6] < -90.0f) {
                block->first[arg6] += 360.0f;
            } else if (yaw < -90.0f && block->first[arg6] > 90.0f) {
                block->first[arg6] -= 360.0f;
            }
        }
        deltaYaw = (yaw - block->first[arg6]) * rateX;
        deltaPitch = (pitch - block->second[arg6]) * rateY;
        if (blendMode) {
            yaw = block->first[arg6] + deltaYaw;
            pitch = block->second[arg6] + deltaPitch;
        } else {
            if (fabsf(deltaYaw) < fabsf(block->yawSpeed[arg6]) + limitX) {
                block->yawSpeed[arg6] = deltaYaw;
            } else {
                block->yawSpeed[arg6] += limitX * (deltaYaw < 0 ? -1 : 1);
            }
            if (fabsf(deltaPitch) < fabsf(block->pitchSpeed[arg6]) + limitY) {
                block->pitchSpeed[arg6] = deltaPitch;
            } else {
                block->pitchSpeed[arg6] += limitY * (deltaPitch < 0 ? -1 : 1);
            }
            yaw = block->first[arg6] + block->yawSpeed[arg6];
            pitch = block->second[arg6] + block->pitchSpeed[arg6];
        }
        if (arg8 == 0) {
            func_15039ED0(arg4, &yaw, &pitch, NULL, NULL, origYaw, origPitch, arg3, arg6);
        }
    } else {
        yaw = block->first[arg6];
        pitch = block->second[arg6];
    }
    if (!(arg7 & 1)) {
        yaw = origYaw;
    }
    if (!(arg7 & 2)) {
        pitch = origPitch;
    }
    if (found) {
        blendMode = 0;
        yaw = foundAngles[0];
        pitch = foundAngles[1];
    }
    if (D_800C3FFA == 0) {
        record->lookYaw = (s32)(yaw * 0.7111111f);
    }
    totalYaw = block->field3A[arg6] + yaw;
    totalPitch = block->field40[arg6] + pitch;
    switch (arg12) {
    case 0:
        func_150A8050(rotA, 0.0f, 0.0f, roll);
        func_150A8050(rotC, -totalPitch, totalYaw, 0.0f);
        break;
    case 2:
        func_150A8050(rotA, 0.0f, 0.0f, -totalPitch);
        func_150A8050(rotC, roll, totalYaw, 0.0f);
        break;
    case 1:
        func_150A8050(rotA, 0.0f, 0.0f, totalPitch);
        func_150A8050(rotC, roll, totalYaw, 0.0f);
        break;
    case 3:
        func_150A8050(rotA, 0.0f, 0.0f, -totalPitch);
        func_150A8050(rotC, -totalYaw, roll, 0.0f);
        break;
    }
    func_150A7A48(rotA, rotC, rotB);
    func_150A7A48(rotB, m1, result);
    result[3][0] = m0[3][0];
    result[3][1] = m0[3][1];
    result[3][2] = m0[3][2];
    if (blendMode) {
        s32 i;
        s32 j;
        f32 inv;

        func_10023A10(m0, rotA, 0x40);
        func_10023A10(result, rotC, 0x40);
        for (i = 0; i < 3; i++) {
            scale[i] = sqrtf(m0[i][0] * m0[i][0] + m0[i][1] * m0[i][1] + m0[i][2] * m0[i][2]);
            inv = 1.0f / scale[i];
            for (j = 0; j < 3; j++) {
                rotA[j][i] = m0[j][i] * inv;
            }
            inv = 1.0f / sqrtf(result[i][0] * result[i][0] + result[i][1] * result[i][1] +
                               result[i][2] * result[i][2]);
            for (j = 0; j < 3; j++) {
                rotC[j][i] = result[j][i] * inv;
            }
        }
        func_15049CB8(rotC, quatB);
        func_15049CB8(rotA, quatA);
        func_15049C40(quatB, quatA);
        func_15049EDC(quatB, quatA, factor, quatC);
        func_1504A140(quatC, result);
    } else {
        scale[0] = 1.0f;
        scale[1] = 1.0f;
        scale[2] = 1.0f;
    }
    if (arg9 != 0) {
        func_150A7A48(rotB, m0, rotA);
        func_10023A10(rotA, m0, 0x40);
    } else {
        func_10023A10(result, m0, 0x40);
        if (blendMode) {
            if (scale[0] != 1.0f) {
                m0[0][0] *= scale[0];
                m0[1][0] *= scale[0];
                m0[2][0] *= scale[0];
            }
            if (scale[1] != 1.0f) {
                m0[0][1] *= scale[1];
                m0[1][1] *= scale[1];
                m0[2][1] *= scale[1];
            }
            if (scale[2] != 1.0f) {
                m0[0][2] *= scale[2];
                m0[1][2] *= scale[2];
                m0[2][2] *= scale[2];
            }
        }
    }
    block->first[arg6] = yaw;
    block->second[arg6] = pitch;
    if (D_800BEAC0 == 0 && D_800BEA0C == 0 && block->field33[arg6] > 0) {
        block->field33[arg6]--;
    }
    if (!unset) {
        block->field30[arg6] = 40;
    }
    step = D_800BE9E4 * 10;
    if (step < (block->field3A[arg6] < 0 ? -block->field3A[arg6] : block->field3A[arg6])) {
        block->field3A[arg6] -= step * (block->field3A[arg6] < 0 ? -1 : 1);
    } else {
        block->field3A[arg6] = 0;
    }
    if (step < (block->field40[arg6] < 0 ? -block->field40[arg6] : block->field40[arg6])) {
        block->field40[arg6] -= step * (block->field40[arg6] < 0 ? -1 : 1);
    } else {
        block->field40[arg6] = 0;
    }
}

const Game64120Entry *func_15039A54(s32 arg0, s32 arg1) {
    return &D_80098068[arg1];
}

void func_15039A78(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 arg5, s32 arg6) {
    const Game64120Entry *b;
    struct108 *obj;

    obj = *(struct108 **)((u8 *)&D_800CC5E8 + arg6 * 0x32C);
    b = func_15039A54(arg6, 0);
    if ((obj != NULL) && (obj->movementMode != 0x100)) {
        if (((b->unk_00 + b->unk_10) < *arg0) || (*arg0 < (b->unk_04 - b->unk_10))) {
            *arg0 = arg4;
            *arg1 = arg5;
            if (arg2 != NULL) {
                *arg2 = *arg0;
                *arg3 = *arg1;
            }
        } else {
            if (arg2 != NULL) {
                *arg2 = *arg0;
                *arg3 = *arg1;
            }
            *arg0 = (*arg0 < b->unk_04) ? b->unk_04 : ((b->unk_00 < *arg0) ? b->unk_00 : *arg0);
            if (((b->unk_08 + b->unk_14) < *arg1) || (*arg1 < (b->unk_0C - b->unk_14))) {
                *arg1 = arg5;
            } else {
                *arg1 = (*arg1 < b->unk_0C) ? b->unk_0C : ((b->unk_08 < *arg1) ? b->unk_08 : *arg1);
            }
        }
    } else {
        *arg0 = (*arg0 < b->unk_04) ? b->unk_04 : ((b->unk_00 < *arg0) ? b->unk_00 : *arg0);
        *arg1 = (*arg1 < b->unk_0C) ? b->unk_0C : ((b->unk_08 < *arg1) ? b->unk_08 : *arg1);
    }
}
typedef struct Game64120ControllerView {
    s32 kind;
    u8 type;
    u8 pad05[0x37];
    f32 field3C;
    u8 pad40[0x44];
    u16 animation;
    u8 pad86[0x27];
    u8 fieldAD;
    u8 padAE[0x11C];
    u8 field1CA;
    u8 pad1CB[0x130];
    u8 flags2FB;
    u8 pad2FC[0x20];
    u8 *extra31C;
    u8 pad320[4];
    Game64120InitBlock *block324;
} Game64120ControllerView;

void func_15039CC8(Game64120ControllerView *object) {
    Game64120InitBlock *block;
    s32 type;
    s32 group;
    s32 count;
    s32 index;
    const u16 *animations;

    block = object->block324;
    if (block != 0) {
        type = object->type;
        if (((type == 0x53) && (object->animation == 0x15)) ||
            (D_800BE9B4 != 0)) {
            for (index = 0; index < 3; index++) {
                block->field30[index] = 0x28;
                block->field33[index] = 0;
                block->field36[index] = 4;
            }
        }
        group = D_80097E7C[type];
        if (group != 0) {
            group--;
            animations = D_80084380[group];
            count = D_80098050[group];
            for (index = 0; index < count; index++) {
                if (object->animation == animations[index]) {
                    object->flags2FB |= 4;
                    return;
                }
            }
            if (object->kind == 1) {
                if ((object->field1CA == 0) ||
                    ((object->fieldAD != 0) && (object->field3C < 5.0f)) ||
                    (object->extra31C[0x197] != 0) ||
                    (object->field3C > 20.0f)) {
                    object->flags2FB |= 4;
                }
            } else if (object->field1CA == 0) {
                object->flags2FB |= 4;
            }
        }
    }
}
void func_15039A78(f32 *, f32 *, f32 *, f32 *, f32, f32, s32);

void func_15039ED0(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3,
                   f32 *arg4, f32 arg5, f32 arg6, s32 arg7, s32 arg8) {
    const Game64120Entry *b;

    if (arg0 == 0) {
        func_15039A78(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        return;
    }
    b = func_15039A54(arg7, arg0);
    if (((b->unk_00 + b->unk_10) < *arg1) || (*arg1 < (b->unk_04 - b->unk_10))) {
        *arg1 = arg5;
        *arg2 = arg6;
        if (arg3 != NULL) {
            *arg3 = *arg1;
            *arg4 = *arg2;
        }
    } else {
        if (arg3 != NULL) {
            *arg3 = *arg1;
            *arg4 = *arg2;
        }
        *arg1 = (*arg1 < b->unk_04) ? b->unk_04 : ((b->unk_00 < *arg1) ? b->unk_00 : *arg1);
        if (((b->unk_08 + b->unk_14) < *arg2) || (*arg2 < (b->unk_0C - b->unk_14))) {
            *arg2 = arg6;
        } else {
            *arg2 = (*arg2 < b->unk_0C) ? b->unk_0C : ((b->unk_08 < *arg2) ? b->unk_08 : *arg2);
        }
    }
}
typedef struct Game64120Motion {
    f32 a[3];
    f32 zero0;
    f32 b[3];
    f32 zero1;
    f32 c[3];
    f32 zero2;
    f32 x;
    f32 y;
    f32 z;
    f32 one;
} Game64120Motion;

s32 func_1503D774(s32 arg0, void *arg1);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);

void func_1503A08C(struct127 *arg0) {
    f32 inv;
    Game64120Motion *v;
    f32 x;
    f32 y;
    f32 z;
    f32 m;
    f32 ax;
    f32 ay;
    f32 az;
    f32 len;
    f32 bx;
    f32 by;
    f32 bz;
    f32 k;
    s16 h;
    s16 u1;
    s16 u2;
    s32 height;

    if (arg0->id == 0xFF) {
        return;
    }
    if (arg0->jointMatrices != NULL && D_800D1C90[arg0->id] != NULL) {
        if (func_1503D774(arg0->id, NULL) != 0) {
            return;
        }
        // RULE-EXCEPTION: in-place update, v takes jointMatrices and then steps by block; one expression scores 365 (register-only from 0x1503A0CC sll $t6,$v0,2; 0x1503A0F8 lw $v0,0x1D4($s0) loads jointMatrices into $t4)
        v = (Game64120Motion *)arg0->jointMatrices;
        v += D_800D1C90[arg0->id]->boxMatrix;
        len = D_800D1C90[arg0->id]->boxHalfWidth * arg0->y_scale;
        if (len) {
            x = v->a[0];
            y = v->a[1];
            z = v->a[2];
            // RULE-EXCEPTION: in-place update, m holds the squared length and the reference tests it before the square root (0x1503A17C c.eq.s $ft2,$ft5; 0x1503A18C sqrt.s $fv1,$ft5); sqrtf of the sum directly scores 2635
            m = x * x + y * y + z * z;
            if (m) {
                m = sqrtf(m);
            }
            // RULE-EXCEPTION: reuse, m turns from the length into the scale factor in its own register here and in the blocks below (0x1503A180 mov.s $fv1,$ft5; 0x1503A1A0 div.s $fv1,$ft1,$fv1); a separate factor local scores 2106 with frame 0x78, holding the factor in k scores 1055
            if (m) {
                m = len / m;
            }
            ax = x * m;
            ay = y * m;
            az = z * m;
        } else {
            ax = ay = az = 0.0f;
        }
        k = D_800D1C90[arg0->id]->boxHeight * arg0->y_scale;
        if (k) {
            // RULE-EXCEPTION: reuse, x/y/z hold each axis vector in turn; separate components for this vector grow the frame to 0x80 (addiu sp,sp,-0x70 at 0x1503A08C) and score 1235
            x = v->b[0];
            y = v->b[1];
            z = v->b[2];
            m = sqrtf(x * x + y * y + z * z);
            if (m) {
                m = k / m;
            }
            bx = x * m;
            by = y * m;
            bz = z * m;
        } else {
            bx = by = bz = 0.0f;
        }
        // RULE-EXCEPTION: reuse and in-place update, x/y/z hold the third vector and then the scaled offset added below; separate components score 1578 and separate offset locals 9059, both with frame 0x80
        x = v->c[0];
        y = v->c[1];
        z = v->c[2];
        // RULE-EXCEPTION: reuse, k holds the radius length after the height length; a separate local grows the frame to 0x78 (addiu sp,sp,-0x70 at 0x1503A08C) and scores 261, holding it in len scores 1350 and in inv 1500
        k = D_800D1C90[arg0->id]->boxFront * arg0->y_scale;
        if (k) {
            m = sqrtf(x * x + y * y + z * z);
            if (m) {
                m = k / m;
            }
            x *= m;
            y *= m;
            z *= m;
            inv = 127.0f / k;
            arg0->unk_1B8[0] = x * inv;
            arg0->unk_1B8[1] = y * inv;
            arg0->unk_1B8[2] = z * inv;
        } else {
            m = sqrtf(x * x + y * y + z * z);
            if (m) {
                m = 127.0f / m;
            }
            arg0->unk_1B8[0] = x * m;
            arg0->unk_1B8[1] = y * m;
            arg0->unk_1B8[2] = z * m;
            x = y = z = 0.0f;
        }
        arg0->unk_1A4 = v->x + x;
        arg0->unk1A6 = v->y + y;
        arg0->unk_1A8 = v->z + z;
        arg0->unk_1AA = v->y + by;
        arg0->unk_1AC = arg0->unk_1A4 + ax + bx;
        arg0->unk_1AE = arg0->unk1A6 + ay + by;
        arg0->unk_1B0 = arg0->unk_1A8 + az + bz;
        arg0->unk_1B2 = arg0->unk_1A4 - ax + bx;
        arg0->unk_1B4 = arg0->unk1A6 - ay + by;
        arg0->unk_1B6 = arg0->unk_1A8 - az + bz;
    } else {
        height = (D_800D1C90[arg0->id] != NULL) ? D_800D1C90[arg0->id]->boxHeight : 0;
        func_1507C3E0(arg0, &h, &u1, &u2);
        arg0->unk_1A4 = arg0->x_position;
        arg0->unk1A6 = arg0->y_position + (h * 7) / 8;
        arg0->unk_1A8 = arg0->z_position;
        arg0->unk_1AA = arg0->unk1A6 + height * arg0->y_scale;
        arg0->unk_1AC = arg0->unk_1A4;
        arg0->unk_1AE = arg0->unk_1AA;
        arg0->unk_1B0 = arg0->unk_1A8;
        arg0->unk_1B2 = arg0->unk_1A4;
        arg0->unk_1B4 = arg0->unk_1AA;
        arg0->unk_1B6 = arg0->unk_1A8;
        arg0->lookYaw = 0;
    }
}

void func_1503A60C(void) {
    Game64120OutputBlock *temp_v0;
    struct127 *temp_v1;

    temp_v0 = &((Game64120Output *)D_800CC2D0[D_800C3E78].jointMatrices)->block;
    temp_v1 = &D_800CC2D0[D_800C3E78];
    temp_v0->x = temp_v1->unk_174;
    temp_v0->y = D_800CC2D0[D_800C3E78].y_position;
    temp_v0->z = D_800CC2D0[D_800C3E78].unk_178;
}

void func_150A7BC0(void *);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void func_10023A10(void *, void *, s32);

void func_1503A678(void) {
    f32 factor;
    f32 inverse;
    f32 scale[3];
    struct127 *record;
    Game64120Motion *motion;
    u8 transform[0x40];
    u8 transformed[0x40];
    f32 original[3];

    // RULE-EXCEPTION: once-used record pointer for the type test; indexing D_800CC2D0[D_800C3E78] there instead shrinks the frame from 0xD8 to 0xD0 (addiu sp,sp,-0xD8 at 0x1503A678) and swaps v1/v0 from 0x1503A6B8 (scores 176)
    record = &D_800CC2D0[D_800C3E78];
    if (record->id != 0x22) {
        return;
    }
    factor = D_800CC2D0[D_800C3E78].unk_20A;
    factor *= 0.015625f;
    factor += 1.0f;
    if (D_800C3FFA == 0) {
        scale[0] = factor;
        scale[1] = 1.0f;
        scale[2] = factor;
    } else {
        inverse = 1.0f / factor;
        scale[0] = inverse;
        scale[1] = 1.0f;
        scale[2] = inverse;
    }
    motion = ((Game64120Motion *)D_800CC2D0[D_800C3E78].jointMatrices) + D_80084404[D_800C3FFA];
    motion->one = 1.0f;
    motion->zero0 = 0.0f;
    motion->zero1 = 0.0f;
    motion->zero2 = 0.0f;
    original[0] = motion->x;
    original[1] = motion->y;
    original[2] = motion->z;
    func_150A7BC0(transform);
    func_150A7CB0(transform, scale[0], scale[1], scale[2]);
    func_150A7A48(motion, transform, transformed);
    func_10023A10(transformed, motion, 0x40);
    motion->x = original[0];
    motion->y = original[1];
    motion->z = original[2];
    D_800C3FFA++;
}

void func_1503A7F0(void) {
    s32 saved;

    saved = D_800C3FFA;
    D_800C3FFA = 0;
    func_15036F34();
    D_800C3FFA = saved;
    func_1503A678();
}


s32 func_15022024(f32 *, f32 *, s32, s32);

ActorAttachment *func_1503195C(struct127 *, s32, s32);

#define APPROACH(cur, target, step)                         \
    {                                                       \
        delta = (target) - (cur);                           \
        if (((delta < 0) ? -delta : delta) < (step)) {      \
            (cur) = (target);                               \
        } else {                                            \
            (cur) += (step) * ((delta < 0) ? -1 : 1);       \
        }                                                   \
    }

void func_1503A830(struct127 *record) {
    s32 type;
    s32 joint;
    s32 mode;
    s32 findTarget;
    Game64120Motion *motion;
    f32 diff[3];
    f32 yaw[2];
    f32 pitch[2];
    f32 yawA;
    f32 yawB;
    f32 pitchA;
    f32 pitchB;
    ModelDescriptor *limits;
    s32 targetPitchB;
    f32 localX;
    f32 localY;
    f32 localZ;
    s32 step;
    s32 speed;
    s32 delta;
    s32 mirror;
    s32 clamp;
    s32 hold;
    s32 targetPitchA;
    s32 aim;
    s32 track;
    s32 targetYawB;
    s32 targetYawA;

    if (record->jointMatrices == NULL) {
        return;
    }
    D_800C3FE8[0] = D_800C3FD0[0];
    D_800C3FE8[1] = D_800C3FD0[1];
    D_800C3FE8[2] = D_800C3FD0[2];
    type = record->id;
    step = 8;
    mode = 0x100;
    findTarget = TRUE;
    mirror = TRUE;
    clamp = TRUE;
    hold = FALSE;
    aim = TRUE;
    track = TRUE;
    switch (type) {
    case 0x9A:
        joint = 13;
        break;
    case 0x92:
        joint = 3;
        break;
    case 0x52:
        joint = 0;
        break;
    case 0x15:
        joint = 3;
        break;
    case 0x54:
        joint = 29;
        break;
    case 0x45:
        joint = 3;
        break;
    case 0x18:
    case 0x1E:
        joint = 2;
        if (type == 0x1E) {
            mode = 0x22;
        }
        break;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x82:
    case 0x96:
        joint = 12;
        findTarget = FALSE;
        break;
    default:
        return;
    }
    if (findTarget) {
        func_150379DC(D_800C3FE8, joint, joint, record - D_800CC2D0, 90.0f, mode, 0);
    }
    motion = (Game64120Motion *)D_800CC2D0[record - D_800CC2D0].jointMatrices + joint;
    motion->one = 1.0f;
    motion->zero2 = 0.0f;
    motion->zero1 = 0.0f;
    motion->zero0 = 0.0f;
    yaw[0] = pitch[0] = 0.0f;
    if (!record->unk282) {
        record->unk278 = 0;
        record->unk284 = 0;
        record->unk285 = 0;
        record->unk286 = 0;
        record->unk287 = 0;
    }
    if (record->unk282) {
        aim = FALSE;
        if (record->tileMotion == 0) {
            s32 hi;
            f32 sine;
            f32 cosine;
            s32 lo;
            f32 scale;
            f32 amount;

            record->tileOffsets[0] -= record->unk284;
            record->tileOffsets[2] -= record->unk285;
            record->tileOffsets[1] -= record->unk286;
            record->tileOffsets[3] -= record->unk287;
            lo = record->unk278 & 0xFF;
            hi = record->unk278 >> 8;
            lo += D_800BE9E4 * 3;
            hi -= D_800BE9E4 * 4;
            record->unk278 = (hi << 8) | lo;
            if (record->unk282 < 30) {
                scale = record->unk282 / 30.0f;
            } else {
                scale = 1.0f;
            }
            sine = func_15048A40(lo);
            cosine = func_150489B0(lo);
            amount = 11.0f * scale;
            record->unk284 = sine * amount;
            record->unk285 = cosine * amount;
            sine = func_15048A40(hi);
            cosine = func_150489B0(hi);
            record->unk286 = sine * amount;
            record->unk287 = cosine * amount;
        } else if (record->tileMotion == 1) {
            if (record->unk278 == 0) {
                record->unk278 = 1;
                record->unk287 += func_150ADA20() % 20;
            }
            if (record->unk282 < 174) {
                speed = record->unk282 / 6 + 1;
            } else {
                speed = 30;
            }
            record->unk284 = 0;
            record->unk285 += speed;
            record->unk287 += speed;
            record->unk286 = record->unk284;
            hold = TRUE;
            yaw[0] = record->unk284;
            pitch[0] = record->unk285;
            yaw[1] = record->unk286;
            pitch[1] = record->unk287;
        } else if (record->tileMotion == 2) {
            ActorAttachment *linked;

            aim = TRUE;
            linked = func_1503195C(record, 0x2B, 0);
            if (linked != NULL && linked->model != NULL) {
                Mtx *matrix = (Mtx *)linked->model->matrices[D_800BE9C0];

                if (matrix != NULL) {
                    matrix += 2;
                    func_15043FF0((Vec3f *)D_800C3FE8, (struct Game71240TransformSource *)matrix);
                    track = FALSE;
                }
            }
        } else if (record->tileMotion == 3) {
            // Always true for the u16 unk278; the ROM still compares it with -1 (0x1503AD80, beql at 0x1503AD84).
            if (record->unk278 != -1) {
                Game64120Motion *target = (Game64120Motion *)record->jointMatrices;

                if (target != NULL) {
                    target += record->unk278;
                    D_800C3FE8[0] = target->x;
                    D_800C3FE8[1] = target->y;
                    D_800C3FE8[2] = target->z;
                }
            }
        } else if (record->tileMotion == 4) {
            if (record->animationId.uh == 0x26) {
                if (record->unk278 == 0) {
                    record->unk284 -= D_800BE9E4;
                    if (record->unk284 < -20) {
                        record->unk284 = -20;
                        record->unk278 = 1;
                    }
                } else {
                    record->unk284 += D_800BE9E4 * 3;
                    if (record->unk284 > 20) {
                        record->unk284 = 20;
                        record->unk278 = 0;
                    }
                }
                record->unk287 = 0;
                record->unk286 = record->unk284;
                record->unk285 = record->unk287;
                hold = TRUE;
            } else {
                record->unk282 = 0;
                aim = TRUE;
            }
        } else if (record->tileMotion == 5) {
            f32 yawScale = 45.0f / 127.0f;
            f32 pitchScale = 30.0f / 127.0f;

            yaw[0] = record->unk284 * yawScale;
            yaw[1] = record->unk286 * yawScale;
            pitch[0] = record->unk285 * pitchScale;
            pitch[1] = record->unk287 * pitchScale;
            clamp = FALSE;
            mirror = FALSE;
        } else if (record->tileMotion == 6) {
            if (record->extension->currentAction == 0x2A) {
                pitch[0] = 30.0f;
                yaw[0] = -6.0f;
                yaw[1] = 6.0f;
            } else {
                // RULE-EXCEPTION: interchangeable, integer 0 for the float stores. The ROM keeps one zero in $f0 for these
                // three stores (0x1503AF60) and separate temporaries for the earlier 0.0f stores (0x1503AA2C-0x1503AA3C);
                // with 0.0f here the function scores 8047.
                yaw[0] = 0;
                yaw[1] = 0;
                pitch[0] = 0;
                if (record->tileOffsets[2] == 0) {
                    record->tileMotion = 0;
                }
            }
            mirror = FALSE;
            pitch[1] = pitch[0];
        }
        if (record->unk282 != 0xFFFF) {
            if (record->unk282 >= D_800BE9E4) {
                record->unk282 -= D_800BE9E4;
            } else {
                record->unk282 = 0;
            }
        }
    }
    if (aim) {
        if (!(record->unk2FB & 4) || !track) {
            if (D_800C3FE8[0] != -99999.0f || D_800C3FE8[1] != -99999.0f ||
                D_800C3FE8[2] != -99999.0f) {
                if (D_800C3FDC != 0) {
                    D_800C3FDC = 0;
                    yaw[0] = D_800C3FE0;
                    pitch[0] = D_800C3FE4;
                } else {
                    diff[0] = D_800C3FE8[0] - motion->x;
                    diff[1] = D_800C3FE8[1] - motion->y;
                    diff[2] = D_800C3FE8[2] - motion->z;
                    localX = diff[0] * motion->a[0] + diff[1] * motion->a[1] + diff[2] * motion->a[2];
                    localY = diff[0] * motion->b[0] + diff[1] * motion->b[1] + diff[2] * motion->b[2];
                    localZ = diff[0] * motion->c[0] + diff[1] * motion->c[1] + diff[2] * motion->c[2];
                    yaw[0] = func_150484A0(localX, localZ);
                    pitch[0] = func_150484A0(localY, sqrtf(localX * localX + localZ * localZ));
                    yaw[0] *= 57.295776f;
                    pitch[0] *= 57.295776f;
                    if (yaw[0] > 180.0f) {
                        yaw[0] -= 360.0f;
                    }
                    if (pitch[0] > 180.0f) {
                        pitch[0] -= 360.0f;
                    }
                }
            } else {
                step = 4;
            }
        } else {
            yaw[0] = pitch[0] = 0.0f;
        }
    }
    if (record->unk282 == 0 && func_15022024(yaw, pitch, record - D_800CC2D0, 0) != 0) {
        clamp = TRUE;
        mirror = FALSE;
        hold = FALSE;
        step = 8;
    }
    if (clamp) {
        yaw[0] = (yaw[0] < -45.0f) ? -45.0f : ((yaw[0] > 45.0f) ? 45.0f : yaw[0]);
        pitch[0] = (pitch[0] < -15.0f) ? -15.0f : ((pitch[0] > 30.0f) ? 30.0f : pitch[0]);
        yaw[1] = (yaw[1] < -45.0f) ? -45.0f : ((yaw[1] > 45.0f) ? 45.0f : yaw[1]);
        pitch[1] = (pitch[1] < -15.0f) ? -15.0f : ((pitch[1] > 30.0f) ? 30.0f : pitch[1]);
    }
    if (mirror) {
        pitch[1] = pitch[0];
        yaw[1] = yaw[0];
    }
    limits = D_800D1C90[type];
    if (limits == NULL) {
        return;
    }
    if (yaw[0] >= 0.0f) {
        yawA = limits->yawMax * yaw[0] / 45.0f;
    } else {
        yawA = limits->yawMin * yaw[0] / -45.0f;
    }
    if (yaw[1] >= 0.0f) {
        yawB = limits->yawMin * yaw[1] / 45.0f;
    } else {
        yawB = limits->yawMax * yaw[1] / -45.0f;
    }
    yawB = -yawB;
    if (pitch[0] >= 0.0f) {
        pitchA = limits->pitchMax * pitch[0] / 30.0f;
    } else {
        pitchA = limits->pitchMin * pitch[0] / -15.0f;
    }
    if (pitch[1] >= 0.0f) {
        pitchB = limits->pitchMax * pitch[1] / 30.0f;
    } else {
        pitchB = limits->pitchMin * pitch[1] / -15.0f;
    }
    targetYawB = yawB;
    targetYawA = yawA;
    targetPitchB = pitchB;
    targetPitchA = pitchA;
    APPROACH(record->tileOffsets[0], targetYawB, step);
    APPROACH(record->tileOffsets[1], targetYawA, step);
    APPROACH(record->tileOffsets[2], targetPitchB, step);
    APPROACH(record->tileOffsets[3], targetPitchA, step);
    if (hold) {
        record->tileOffsets[0] = record->unk284;
        record->tileOffsets[2] = record->unk285;
        record->tileOffsets[1] = record->unk286;
        record->tileOffsets[3] = record->unk287;
    }
    if (record->unk282 != 0 && record->tileMotion == 0) {
        record->tileOffsets[0] += record->unk284;
        record->tileOffsets[2] += record->unk285;
        record->tileOffsets[1] += record->unk286;
        record->tileOffsets[3] += record->unk287;
    }
}
s32 func_15037880(s32, f32 *);
s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);

void func_1503B708(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                   s32 arg5, f32 *arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    f32 *scratch;
    f32 value;

    scratch = D_800C3FD0;
    value = -99999.0f;
    *(f32 *)((u8 *)arg0 + 0) = value;
    *(f32 *)((u8 *)arg0 + 4) = value;
    *(f32 *)((u8 *)arg0 + 8) = value;
    scratch[0] = value;
    scratch[1] = value;
    scratch[2] = value;
    if (func_15037880(arg3, arg0) == 0) {
        func_150380C0(arg0, arg1, arg2, arg3, arg4, arg5, arg6, arg7,
                      arg8, arg9, arg10);
    }
}

u8 D_80084404[5] = { 1, 4, 14, 18, 22 };
