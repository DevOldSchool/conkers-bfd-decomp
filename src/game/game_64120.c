#include "types.h"
#include "game_functions.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_64120.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15038620
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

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
extern f32 D_80098250;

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

typedef struct Game64120Record {
    s32 unk_00;
    u8 unk_04;
    u8 unk_05;
    u8 pad6[0xE];
    f32 unk_14;
    f32 y;
    f32 unk_1C;
    u8 unk_20[0x45];
    u8 unk_65;
    u8 unk_66[0x1E];
    u16 unk_84;
    u8 pad86[0xA1];
    u8 unk_127;
    u8 unk_128[0x13];
    u8 unk_13B;
    u8 unk_13C[0x14];
    f32 unk_150;
    u8 unk_154[0x20];
    f32 x;
    f32 z;
    u8 pad17C[0x28];
    s16 unk_1A4;
    s16 unk_1A6;
    s16 unk_1A8;
    s16 unk_1AA;
    s16 unk_1AC;
    s16 unk_1AE;
    s16 unk_1B0;
    s16 unk_1B2;
    s16 unk_1B4;
    s16 unk_1B6;
    s8 unk_1B8[3];
    u8 unk_1BB[0x19];
    Game64120Output *output;
    u8 pad1D8[0x4A];
    u8 unk_222;
    u8 unk_223;
    u8 unk_224[0x19];
    u8 unk_23D;
    u8 unk_23E[0x38];
    u8 lookMode;
    u8 unk_277;
    u16 lookState;
    s16 lookAngle[4];
    u16 lookTimer;
    s8 lookOffset[4];
    u8 unk_288[0x42];
    u8 unk_2CA;
    u8 unk_2CB[0x1D];
    s32 unk_2E8;
    u8 pad2EC[0xC];
    u16 unk_2F8;
    u8 unk_2FA;
    u8 unk_2FB;
    u8 unk_2FC[0x1C];
    struct Game64120Link *unk_318;
    struct Game64120Anim *anim;
    u8 unk_320[4];
    Game64120InitBlock *block324;
    u8 pad328[4];
} Game64120Record;

extern Game64120Record D_800CC2D0[];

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
extern u8 D_800C35EA[];
f32 D_800C3FE8[3];
extern void *D_800D154C;
extern u8 D_800C3E78;
extern u8 D_800C3FFA;

void func_15036CE8(void) {
    Game64120Record *record;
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
    block = record->block324;
    if (block != 0) {
        kind = record->unk_04;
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
            if (((Game64120Record *)D_800D154C)->unk_2F8 & 0x100) {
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
        if (D_800C3FFA == 0 && !(((Game64120Record *)D_800D154C)->unk_2F8 & 0x100)) {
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
typedef struct Game64120Entry {
    f32 unk_00;
    f32 unk_04;
    u8 unk_08[8];
    f32 unk_10;
    u8 unk_14[4];
} Game64120Entry;

extern Game64120Entry D_80098068[];
extern u8 D_800BE616;
void func_1503B708(void *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                   s32 arg5, f32 *arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10);

void func_15036F34(void) {
    Game64120Entry *e;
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
    switch (D_800CC2D0[D_800C3E78].unk_04) {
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
            switch (D_800CC2D0[D_800C3E78].unk_84) {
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
        if (D_800CC2D0[D_800C3E78].unk_2E8 == 1) {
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
    Game64120Record *record;

    if (arg8 != 0) {
        arg6[0] = arg3;
        arg6[1] = arg4;
        arg6[2] = arg5;
        return 1;
    }
    record = &D_800CC2D0[arg0];
    if (record->output == NULL) {
        return 0;
    }
    first = (f32 *)((u8 *)record->output + (arg1 << 6));
    second = (f32 *)((u8 *)record->output + (arg2 << 6));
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
extern s16 D_800C3FF4[];
extern void *D_800DBFF0;

s32 func_15037880(s32 arg0, f32 *arg1) {
    Game64120Record *temp_v0;
    f32 temp_fv0;
    f32 temp_fv1;
    s32 temp_t8;

    temp_v0 = &D_800CC2D0[arg0];
    temp_t8 = (*(u16 *)((u8 *)temp_v0 + 0x2F8)) & 7;
    if (temp_t8 == 1) {
        arg1[0] = *(f32 *)((u8 *)D_800DBFF0 + 0x2F8);
        arg1[1] = *(f32 *)((u8 *)D_800DBFF0 + 0x2FC);
        arg1[2] = *(f32 *)((u8 *)D_800DBFF0 + 0x300);
        return 1;
    }
    if (temp_t8 == 2) {
        if (temp_v0->unk_05 == 4) {
            temp_fv0 = *(f32 *)((u8 *)temp_v0 + 0x14) - (f32)D_800C3FF4[0];
            temp_fv1 = *(f32 *)((u8 *)temp_v0 + 0x1C) - (f32)D_800C3FF4[2];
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
typedef struct Game64120Inner {
    u8 unk_000[0x3E8];
    struct Game71240TransformSource *unk_3E8[3];
    u8 unk_3F4[2];
    u8 unk_3F6;
} Game64120Inner;

typedef struct Game64120Actor {
    u8 unk_00;
    u8 unk_01[0x47];
    Game64120Inner *unk_48;
} Game64120Actor;

typedef struct Game64120Model {
    u8 unk_00[5];
    u8 unk_05;
    u8 unk_06[0xE];
    Vec3f unk_14;
} Game64120Model;

typedef struct Game64120Waypoint {
    s16 x;
    s16 y;
    s16 z;
    u16 unk_06;
    u32 unk_08;
    u8 unk_0C[2];
    s16 unk_0E;
    s16 unk_10;
    s16 unk_12;
} Game64120Waypoint;

typedef struct Game64120Node {
    u8 unk_00[8];
    struct Game64120Node *next;
    u8 unk_0C[0x8C];
    Vec3f unk_98;
} Game64120Node;

/* The nodes on lists 25 and 72 keep their position at 0x38 and a flag at 0x66. */
typedef struct Game64120FlagNode {
    u8 unk_00[0x38];
    Vec3f unk_38;
    u8 unk_44[0x22];
    u16 unk_66;
} Game64120FlagNode;

void *func_150319CC(s32, void *);
s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
void func_1507E9E8(s32, s32);
void *func_15083E90(u8);
extern u8 D_800BE9C0;
extern Game64120Waypoint *D_800C6650;
extern u32 D_800C6654;
extern Game64120Node *D_800DCE50[2][0x68];
extern f32 D_800C3FD0[];

/*
 * This unit's .data section, 0x80084380-0x80084409 plus end-of-object padding to 0x80084410:
 * the 24 animation-id lists func_15039CC8 selects by group (u16 arrays in this unit's
 * .rodata, D_80098050 holds their lengths), the eight-word initializer func_150379DC copies
 * into its frame, the ring index func_150379DC keeps, and the motion offsets func_1503A678
 * selects by D_800C3FFA.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern u16 D_80097D90[], D_80097F38[], D_80097F48[], D_80097F54[], D_80097F58[], D_80097F64[];
extern u16 D_80097F74[], D_80097F8C[], D_80097F98[], D_80097FA0[], D_80097FA8[], D_80097FB4[];
extern u16 D_80097FE4[], D_80097FEC[], D_80097FF0[], D_80097FFC[], D_80098000[], D_8009800C[];
extern u16 D_80098010[], D_80098034[], D_80098038[], D_8009803C[], D_80098040[], D_80098048[];
u16 *D_80084380[] = {
    D_80097F8C, D_80097F98, D_80097FA0, D_80097FA8, D_80097FB4, D_80097FE4, D_80097FEC, D_80097FF0,
    D_80097FFC, D_80098000, D_8009800C, D_80097D90, D_80098010, D_80097F74, D_80097F64, D_80098034,
    D_80098038, D_80097F38, D_80097F48, D_80097F54, D_80097F58, D_80098040, D_8009803C, D_80098048,
};

void func_150379DC(f32 *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    static u32 sIndex = 0;
    Game64120Record *record;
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
    if (D_800CC2D0[arg3].unk_318 != NULL && D_800CC2D0[arg3].unk_318->unk_2C == 0x100 &&
        D_800CC2D0[arg3].unk_318->unk_73C != 0) {
        Vec3f lockPos;

        lockPos = D_800CC2D0[arg3].unk_318->unk_740;
        arg0[0] = lockPos.x;
        arg0[1] = lockPos.y;
        arg0[2] = lockPos.z;
        return;
    }
    if (func_15037880(arg3, arg0) != 0) {
        return;
    }
    if (arg3 == 0 && D_800CC2D0[arg3].unk_84 == 0x81) {
        Game64120Actor *actor;
        Game64120Inner *inner;
        struct Game71240TransformSource *source;
        Vec3f target;
        Game64120Model *model;

        if ((actor = func_150319CC(0x1F, record)) != NULL && (inner = actor->unk_48) != NULL &&
            inner->unk_3F6 != 0 && (source = inner->unk_3E8[D_800BE9C0]) != NULL &&
            (model = func_15083E90(actor->unk_00)) != NULL) {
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
    height = D_800CC2D0[arg3].unk_14;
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
            if (height < D_800C6650[i].unk_0E && D_800C6650[i].unk_10 < height && D_800C6650[i].unk_06 == 0) {
                radius = D_800C6650[i].unk_08;
                x = D_800C6650[i].x;
                y = D_800C6650[i].y;
                z = D_800C6650[i].z;
                // RULE-EXCEPTION: in-place update, the ROM squares dz and dy in their own registers (0x15037D74 mul.s
                // $fv0,$fv0,$fv0; 0x15037F48 likewise in the node loop); dx * dx + dz * dz + dy * dy scores 5139.
                dz = D_800CC2D0[arg3].unk_1C - z;
                dz *= dz;
                dy = D_800CC2D0[arg3].y - y;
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
                for (node = D_800DCE50[group][type]; node != NULL; node = node->next) {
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
                        dz = D_800CC2D0[arg3].unk_1C - z;
                        dz *= dz;
                        dy = D_800CC2D0[arg3].y - y;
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
    type = D_800CC2D0[ownerIndex].unk_04;
    if (type == 5 || type == 0xAD || type == 0xAE || type == 0xAF) {
        includeSameType = 0;
    }
    if (type == 0x2D) {
        excludedType = 0x2C;
    }
    if (arg9 == 0) {
        radius = D_800CC2D0[ownerIndex].unk_23D * 8;
        // RULE-EXCEPTION: in-place update, the reference squares the converted radius in its own register (0x150381B8 mul.s $ft4,$ft4,$ft4); (f32)(r * 8) * (f32)(r * 8) scores 25
        radius *= radius;
    } else {
        radius = 1600000000.0f;
    }
    for (index = 0; index != 25; index++) {
        if (D_800CC2D0[index].unk_00 == 0) {
            continue;
        }
        if (D_800CC2D0[index].unk_04 == 0xFF) {
            continue;
        }
        if (index == ownerIndex) {
            continue;
        }
        if (ownerLink == D_800CC2D0[index].unk_65) {
            continue;
        }
        if (D_800CC2D0[ownerIndex].unk_65 == index + 1) {
            continue;
        }
        if (includeSameType == 0 && type == D_800CC2D0[index].unk_04) {
            continue;
        }
        if (excludedType == D_800CC2D0[index].unk_04) {
            continue;
        }
        if ((arg8 != 0 || (D_800CC2D0[ownerIndex].unk_2F8 & 7) == 4) && D_800CC2D0[index].unk_127 == 0xFF) {
            continue;
        }
        if ((D_800CC2D0[ownerIndex].unk_2F8 & 7) == 5 && D_800CC2D0[index].unk_127 != 0xFF) {
            continue;
        }
        dx = D_800CC2D0[ownerIndex].unk_14 - D_800CC2D0[index].unk_14;
        dz = D_800CC2D0[ownerIndex].unk_1C - D_800CC2D0[index].unk_1C;
        dy = D_800CC2D0[ownerIndex].y - D_800CC2D0[index].y;
        // RULE-EXCEPTION: in-place update, the reference squares dx, dz and dy in their own registers (0x150382C8 mul.s $fv0,$fv0,$fv0); dx * dx + dz * dz + dy * dy scores 130
        dx *= dx;
        dz *= dz;
        dy *= dy;
        distance = dx + dz + dy;
        if (index == D_800CC2D0[ownerIndex].unk_222 && (D_800CC2D0[ownerIndex].unk_223 == 1 || D_800CC2D0[ownerIndex].unk_223 == 0xC)) {
            distance = 0.0f;
        }
        if ((distance < radius && distance < *bestDistance) || preferredType == D_800CC2D0[index].unk_04) {
            if (func_15037698(ownerIndex, arg1, arg2, D_800CC2D0[index].unk_1A4, D_800CC2D0[index].unk_1AA, D_800CC2D0[index].unk_1A8,
                              output, arg4, arg7, arg10) != 0) {
                *bestDistance = distance;
                found = index;
                if (preferredType == D_800CC2D0[index].unk_04) {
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
typedef struct Game64120Rate {
    f32 yawBlend;
    f32 pitchBlend;
    f32 yawStep;
    f32 pitchStep;
} Game64120Rate;


void func_10023A10(void *, void *, s32);
s32 func_15021DB8(f32 *, f32 *, f32 *, f32 *, s32, s32);
void func_15039ED0(s32, f32 *, f32 *, f32 *, f32 *, f32, f32, s32, s32);
void func_15049C40(void *, void *);
void func_15049CB8(f32 matrix[4][4], f32 *result);
void func_15049EDC(f32 *q0, f32 *q1, f32 t, f32 *out);
void func_1504A140(f32 *q, f32 m[4][4]);
void func_150A7A48(void *, void *, void *);
void func_150A8050(void *, f32, f32, f32);
extern Game64120Rate D_800981A0[];
extern u8 D_800BE9B4;
extern s32 D_800BE9E4;
extern u8 D_800BEA0C;
extern u8 D_800BEAC0;
extern f32 D_800C3FE0;
extern f32 D_800C3FE4;
extern f32 D_800C3FD0[];

extern u8 D_800C3FDC;
#if 0 /* CONKER_DEFERRED_CANDIDATE func_15038620 CURRENT (40170) */
void func_15038620(s32 arg0, s32 arg1, f32 *arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8,
                   s32 arg9, s32 arg10, s32 arg11, s32 arg12) {
    f32 (*source)[4][4];
    f32 (*target)[4][4];
    f32 result[4][4];
    f32 scale[3];
    f32 delta[3];
    s32 i;
    s32 j;
    f32 inverse;
    f32 yaw;
    f32 pitch;
    f32 roll;
    f32 rotated[4][4];
    f32 spin[4][4];
    f32 tilt[4][4];
    f32 forwardZ;
    f32 forwardY;
    f32 forwardX;
    f32 baseYaw;
    f32 basePitch;
    f32 yawOut;
    f32 pitchOut;
    f32 yawBlend;
    f32 pitchBlend;
    s32 locked;
    s32 sign;
    s32 settle;
    s32 blendMode;
    f32 blend;
    f32 yawDelta;
    f32 pitchDelta;
    f32 yawStep;
    f32 pitchStep;
    s32 centred;
    s32 hold;
    f32 lockedPitch;
    f32 lockedYaw;
    f32 offsetYaw;
    f32 offsetPitch;
    f32 speed;
    Game64120InitBlock *block;
    f32 quatA[4];
    f32 quatB[4];
    f32 quat[4];
    s32 limit;
    s16 value;
    s16 magnitude;
    u8 count;
    Game64120Record *record;
    Game64120Link *focus;
    f32 (*matrices)[4][4];

    record = &D_800CC2D0[arg3];
    block = record->block324;
    if (block == NULL) {
        return;
    }
    yaw = 0.0f;
    pitch = 0.0f;
    roll = 0.0f;
    if (D_800C3FFA == 0) {
        record->unk_2CA = 0;
    }
    locked = func_15021DB8(&yaw, &pitch, &roll, arg2, arg3, 0);
    if (locked != 0) {
        lockedYaw = yaw;
        lockedPitch = pitch;
    }
    blendMode = 0;
    D_800C3FDC = 0;
    yawOut = 0.0f;
    pitchOut = 0.0f;
    if (-99999.0f == arg2[0] && -99999.0f == arg2[1] && -99999.0f == arg2[2]) {
        centred = 1;
    } else {
        centred = 0;
    }
    if (centred != 0 && locked == 0 && block->field30[arg6] == 0) {
        block->yawSpeed[arg6] = 0.0f;
        block->pitchSpeed[arg6] = 0.0f;
        block->field33[arg6] = 10;
        block->first[arg6] = -99999.0f;
        block->second[arg6] = -99999.0f;
        block->field3A[arg6] = 0;
        block->field40[arg6] = 0;
        return;
    }
    hold = record->unk_2FB & 4;
    if (locked == 0 && hold != 0) {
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
    settle = 0;
    block->field36[arg6] = hold;
    if (block->field33[arg6] < 2) {
        count = block->field30[arg6];
        if (count > 0) {
            if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
                count = --block->field30[arg6];
            }
            if (count == 0) {
                settle = 1;
            }
        }
    }
    if (centred == 0) {
        count = block->field30[arg6];
        if (count != 0 && count < 10) {
            block->field33[arg6] = (f32) (count * -10 + 100) / 10.0f;
            block->field30[arg6] = 0;
        }
    }
    forwardY = 0.0f;
    switch (arg12) {
    case 0:
        forwardX = 0.0f;
        forwardZ = 1.0f;
        break;
    case 1:
        forwardZ = 0.0f;
        forwardX = 1.0f;
        break;
    case 2:
        forwardZ = 0.0f;
        forwardX = -1.0f;
        break;
    case 3:
        forwardX = 0.0f;
        forwardZ = 0.0f;
        forwardY = -1.0f;
        break;
    }
    matrices = (f32 (*)[4][4]) record->output;
    target = &matrices[arg1];
    (*target)[0][3] = (*target)[1][3] = (*target)[2][3] = 0.0f;
    source = &matrices[arg0];
    (*source)[0][3] = (*source)[1][3] = (*source)[2][3] = 0.0f;
    (*target)[3][3] = (*source)[3][3] = 1.0f;
    if (locked == 0) {
        delta[0] = forwardX * (*source)[0][0] + forwardY * (*source)[1][0] + (*source)[2][0] * forwardZ;
        delta[1] = forwardX * (*source)[0][1] + forwardY * (*source)[1][1] + (*source)[2][1] * forwardZ;
        delta[2] = forwardX * (*source)[0][2] + forwardY * (*source)[1][2] + (*source)[2][2] * forwardZ;
        func_15038468(&yaw, &pitch,
                      delta[0] * (*target)[0][0] + delta[1] * (*target)[0][1] + (*target)[0][2] * delta[2],
                      delta[0] * (*target)[1][0] + delta[1] * (*target)[1][1] + (*target)[1][2] * delta[2],
                      delta[0] * (*target)[2][0] + delta[1] * (*target)[2][1] + (*target)[2][2] * delta[2], arg12);
    }
    if (yaw > 180.0f) {
        yaw -= 360.0f;
    }
    if (pitch > 180.0f) {
        pitch -= 360.0f;
    }
    if (-99999.0f == block->first[arg6]) {
        block->first[arg6] = yaw;
        block->yawSpeed[arg6] = 0.0f;
        block->pitchSpeed[arg6] = 0.0f;
        block->second[arg6] = pitch;
    }
    if (D_800C3FFA == 0) {
        record->unk_2CA = (s32) (yaw * 0.7111111f);
    }
    baseYaw = yaw;
    basePitch = pitch;
    if ((settle != 0 && locked == 0) || D_800BE9B4 != 0) {
        func_15039ED0(arg4, &yaw, &pitch, &yawOut, &pitchOut, baseYaw, basePitch, arg3, arg6);
        block->yawSpeed[arg6] = 0.0f;
        block->pitchSpeed[arg6] = 0.0f;
        block->first[arg6] = yaw;
        block->field33[arg6] = 10;
        block->first[arg6] = -99999.0f;
        block->second[arg6] = -99999.0f;
    } else {
        delta[0] = arg2[0] - (*source)[3][0];
        delta[1] = arg2[1] - (*source)[3][1];
        delta[2] = arg2[2] - (*source)[3][2];
        if (centred == 0 || locked != 0) {
            if (locked == 0) {
                func_15038468(&yaw, &pitch,
                              delta[0] * (*target)[0][0] + delta[1] * (*target)[0][1] + (*target)[0][2] * delta[2],
                              delta[0] * (*target)[1][0] + delta[1] * (*target)[1][1] + (*target)[1][2] * delta[2],
                              delta[0] * (*target)[2][0] + delta[1] * (*target)[2][1] + (*target)[2][2] * delta[2],
                              arg12);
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
            focus = D_800CC2D0[D_800C3E78].unk_318;
            if (focus != NULL && focus->unk_2C == 0x100 && (yaw > 100.0f || yaw < -100.0f)) {
                delta[0] = -delta[0];
                delta[1] = 20.0f - delta[1];
                delta[2] = -delta[2];
                func_15038468(&yaw, &pitch,
                              delta[0] * (*target)[0][0] + delta[1] * (*target)[0][1] + (*target)[0][2] * delta[2],
                              delta[0] * (*target)[1][0] + delta[1] * (*target)[1][1] + (*target)[1][2] * delta[2],
                              delta[0] * (*target)[2][0] + delta[1] * (*target)[2][1] + (*target)[2][2] * delta[2],
                              arg12);
            }
            D_800C3FD0[0] = delta[0] * 100.0f + (*source)[3][0];
            D_800C3FD0[1] = delta[1] * 100.0f + (*source)[3][1];
            D_800C3FD0[2] = delta[2] * 100.0f + (*source)[3][2];
            if (arg8 == 0) {
                func_15039ED0(arg4, &yaw, &pitch, &yawOut, &pitchOut, baseYaw, basePitch, arg3, arg6);
            }
        } else {
            yaw = baseYaw;
            pitch = basePitch;
        }
        if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
            yawBlend = D_800981A0[arg5].yawBlend;
            pitchBlend = D_800981A0[arg5].pitchBlend;
            yawStep = D_800981A0[arg5].yawStep;
            pitchStep = D_800981A0[arg5].pitchStep;
            if (D_800C35EA[0] == 1) {
                pitchBlend = 1.0f;
                yawStep = 5.0f;
                pitchStep = 5.0f;
                yawBlend = 1.0f;
            }
            count = block->field33[arg6];
            if (count > 0) {
                blendMode = 2;
                blend = (f32) (10 - count) / 10.0f;
                if (hold == 0) {
                    blend = 1.0f - blend;
                }
            } else {
                count = block->field30[arg6];
                if (count != 0 && count < 10) {
                    blendMode = 1;
                    blend = (f32) (10 - count) / 10.0f;
                }
            }
            if (blendMode == 1) {
                yawBlend += (1.0f - yawBlend) * blend;
                pitchBlend += (1.0f - pitchBlend) * blend;
            }
            if (arg8 != 0) {
                if (yaw > 90.0f && block->first[arg6] < -90.0f) {
                    block->first[arg6] += 360.0f;
                } else if (yaw < -90.0f && block->first[arg6] > 90.0f) {
                    block->first[arg6] -= 360.0f;
                }
            }
            yawDelta = (yaw - block->first[arg6]) * yawBlend;
            pitchDelta = (pitch - block->second[arg6]) * pitchBlend;
            if (blendMode != 0) {
                yaw = block->first[arg6] + yawDelta;
                pitch = block->second[arg6] + pitchDelta;
            } else {
                speed = block->yawSpeed[arg6];
                if (fabsf(yawDelta) < fabsf(speed) + yawStep) {
                    block->yawSpeed[arg6] = yawDelta;
                } else {
                    sign = 1;
                    if (yawDelta < 0) {
                        sign = -1;
                    }
                    block->yawSpeed[arg6] = speed + yawStep * sign;
                }
                speed = block->pitchSpeed[arg6];
                if (fabsf(pitchDelta) < fabsf(speed) + pitchStep) {
                    block->pitchSpeed[arg6] = pitchDelta;
                } else {
                    sign = 1;
                    if (pitchDelta < 0) {
                        sign = -1;
                    }
                    block->pitchSpeed[arg6] = speed + pitchStep * sign;
                }
                yaw = block->yawSpeed[arg6] + block->first[arg6];
                pitch = block->pitchSpeed[arg6] + block->second[arg6];
            }
            if (arg8 == 0) {
                func_15039ED0(arg4, &yaw, &pitch, NULL, NULL, baseYaw, basePitch, arg3, arg6);
            }
        } else {
            yaw = block->first[arg6];
            pitch = block->second[arg6];
        }
        if (!(arg7 & 1)) {
            yaw = baseYaw;
        }
        if (!(arg7 & 2)) {
            pitch = basePitch;
        }
        if (locked != 0) {
            blendMode = 0;
            yaw = lockedYaw;
            pitch = lockedPitch;
        }
        if (D_800C3FFA == 0) {
            record->unk_2CA = (s32) (yaw * 0.7111111f);
        }
        offsetYaw = block->field3A[arg6] + yaw;
        offsetPitch = block->field40[arg6] + pitch;
        switch (arg12) {
        case 0:
            func_150A8050(spin, 0.0f, 0.0f, roll);
            func_150A8050(tilt, -offsetPitch, offsetYaw, 0.0f);
            break;
        case 1:
            func_150A8050(spin, 0.0f, 0.0f, offsetPitch);
            func_150A8050(tilt, roll, offsetYaw, 0.0f);
            break;
        case 2:
            func_150A8050(spin, 0.0f, 0.0f, -offsetPitch);
            func_150A8050(tilt, roll, offsetYaw, 0.0f);
            break;
        case 3:
            func_150A8050(spin, 0.0f, 0.0f, -offsetPitch);
            func_150A8050(tilt, -offsetYaw, roll, 0.0f);
            break;
        }
        func_150A7A48(spin, tilt, rotated);
        func_150A7A48(rotated, target, result);
        result[3][0] = (*source)[3][0];
        result[3][1] = (*source)[3][1];
        result[3][2] = (*source)[3][2];
        if (blendMode != 0) {
            func_10023A10(source, spin, 0x40);
            func_10023A10(result, tilt, 0x40);
            for (i = 0; i < 3; i++) {
                scale[i] = sqrtf((*source)[i][0] * (*source)[i][0] + (*source)[i][1] * (*source)[i][1] +
                                 (*source)[i][2] * (*source)[i][2]);
                inverse = 1.0f / scale[i];
                for (j = 0; j < 3; j++) {
                    spin[j][i] = (*source)[j][i] * inverse;
                }
                inverse = 1.0f / sqrtf(result[i][0] * result[i][0] + result[i][1] * result[i][1] +
                                       result[i][2] * result[i][2]);
                for (j = 0; j < 3; j++) {
                    tilt[j][i] = result[j][i] * inverse;
                }
            }
            func_15049CB8(tilt, quatA);
            func_15049CB8(spin, quatB);
            func_15049C40(quatA, quatB);
            func_15049EDC(quatA, quatB, blend, quat);
            func_1504A140(quat, result);
        } else {
            scale[0] = 1.0f;
            scale[1] = 1.0f;
            scale[2] = 1.0f;
        }
        if (arg9 != 0) {
            func_150A7A48(rotated, source, spin);
            func_10023A10(spin, source, 0x40);
        } else {
            func_10023A10(result, source, 0x40);
            if (blendMode != 0) {
                if (scale[0] != 1.0f) {
                    (*source)[0][0] *= scale[0];
                    (*source)[1][0] *= scale[0];
                    (*source)[2][0] *= scale[0];
                }
                if (scale[1] != 1.0f) {
                    (*source)[0][1] *= scale[1];
                    (*source)[1][1] *= scale[1];
                    (*source)[2][1] *= scale[1];
                }
                if (scale[2] != 1.0f) {
                    (*source)[0][2] *= scale[2];
                    (*source)[1][2] *= scale[2];
                    (*source)[2][2] *= scale[2];
                }
            }
        }
        block->first[arg6] = yaw;
        block->second[arg6] = pitch;
        if (D_800BEAC0 == 0 && D_800BEA0C == 0) {
            count = block->field33[arg6];
            if (count > 0) {
                block->field33[arg6] = count - 1;
            }
        }
        if (centred == 0) {
            block->field30[arg6] = 40;
        }
        limit = D_800BE9E4 * 10;
        value = block->field3A[arg6];
        magnitude = value < 0 ? -value : value;
        if (limit < magnitude) {
            sign = 1;
            if (value < 0) {
                sign = -1;
            }
            block->field3A[arg6] = value - limit * sign;
        } else {
            block->field3A[arg6] = 0;
        }
        value = block->field40[arg6];
        magnitude = value;
        if (value < 0) {
            magnitude = -value;
        }
        if (limit < magnitude) {
            sign = 1;
            if (value < 0) {
                sign = -1;
            }
            block->field40[arg6] = value - limit * sign;
        } else {
            block->field40[arg6] = 0;
        }
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15038620 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_64120/func_15038620.s")

Game64120Entry *func_15039A54(s32 arg0, s32 arg1) {
    return &D_80098068[arg1];
}
extern void * D_800CC5E8;

void func_15039A78(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 arg5, s32 arg6) {
    f32 *b;
    void *obj;

    obj = *(void **)((u8 *)&D_800CC5E8 + arg6 * 0x32C);
    b = (f32 *)func_15039A54(arg6, 0);
    if ((obj != NULL) && (*(s32 *)((u8 *)obj + 0x2C) != 0x100)) {
        if (((b[0] + b[4]) < *arg0) || (*arg0 < (b[1] - b[4]))) {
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
            *arg0 = (*arg0 < b[1]) ? b[1] : ((b[0] < *arg0) ? b[0] : *arg0);
            if (((b[2] + b[5]) < *arg1) || (*arg1 < (b[3] - b[5]))) {
                *arg1 = arg5;
            } else {
                *arg1 = (*arg1 < b[3]) ? b[3] : ((b[2] < *arg1) ? b[2] : *arg1);
            }
        }
    } else {
        *arg0 = (*arg0 < b[1]) ? b[1] : ((b[0] < *arg0) ? b[0] : *arg0);
        *arg1 = (*arg1 < b[3]) ? b[3] : ((b[2] < *arg1) ? b[2] : *arg1);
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

extern u8 D_80097E7C[];
extern u8 D_80098050[];
extern u8 D_800BE9B4;

void func_15039CC8(Game64120ControllerView *object) {
    Game64120InitBlock *block;
    s32 type;
    s32 group;
    s32 count;
    s32 index;
    u16 *animations;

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
    f32 *b;

    if (arg0 == 0) {
        func_15039A78(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
        return;
    }
    b = (f32 *)func_15039A54(arg7, arg0);
    if (((b[0] + b[4]) < *arg1) || (*arg1 < (b[1] - b[4]))) {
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
        *arg1 = (*arg1 < b[1]) ? b[1] : ((b[0] < *arg1) ? b[0] : *arg1);
        if (((b[2] + b[5]) < *arg2) || (*arg2 < (b[3] - b[5]))) {
            *arg2 = arg6;
        } else {
            *arg2 = (*arg2 < b[3]) ? b[3] : ((b[2] < *arg2) ? b[2] : *arg2);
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
typedef struct Game64120ModelDesc {
    s16 height;
    u8 unk_02[0x24];
    u8 block;
    s8 unk_27[5];
    s8 yawMin;
    s8 yawMax;
    s8 pitchMax;
    s8 pitchMin;
    s8 radius;
    u8 unk_31[9];
    u8 width;
} Game64120ModelDesc;

extern Game64120ModelDesc *D_800D1C90[];
s32 func_1503D774(s32 arg0, void *arg1);
void func_1507C3E0(void *, s16 *, s16 *, s16 *);

void func_1503A08C(Game64120Record *arg0) {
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

    if (arg0->unk_04 == 0xFF) {
        return;
    }
    if (arg0->output != NULL && D_800D1C90[arg0->unk_04] != NULL) {
        if (func_1503D774(arg0->unk_04, NULL) != 0) {
            return;
        }
        // RULE-EXCEPTION: in-place update, v takes output and then steps by block; one expression scores 365 (register-only from 0x1503A0CC sll $t6,$v0,2; 0x1503A0F8 lw $v0,0x1D4($s0) loads output into $t4)
        v = (Game64120Motion *)arg0->output;
        v += D_800D1C90[arg0->unk_04]->block;
        len = D_800D1C90[arg0->unk_04]->width * arg0->unk_150;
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
        k = D_800D1C90[arg0->unk_04]->height * arg0->unk_150;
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
        k = D_800D1C90[arg0->unk_04]->radius * arg0->unk_150;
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
        arg0->unk_1A6 = v->y + y;
        arg0->unk_1A8 = v->z + z;
        arg0->unk_1AA = v->y + by;
        arg0->unk_1AC = arg0->unk_1A4 + ax + bx;
        arg0->unk_1AE = arg0->unk_1A6 + ay + by;
        arg0->unk_1B0 = arg0->unk_1A8 + az + bz;
        arg0->unk_1B2 = arg0->unk_1A4 - ax + bx;
        arg0->unk_1B4 = arg0->unk_1A6 - ay + by;
        arg0->unk_1B6 = arg0->unk_1A8 - az + bz;
    } else {
        height = (D_800D1C90[arg0->unk_04] != NULL) ? D_800D1C90[arg0->unk_04]->height : 0;
        func_1507C3E0(arg0, &h, &u1, &u2);
        arg0->unk_1A4 = arg0->unk_14;
        arg0->unk_1A6 = arg0->y + (h * 7) / 8;
        arg0->unk_1A8 = arg0->unk_1C;
        arg0->unk_1AA = arg0->unk_1A6 + height * arg0->unk_150;
        arg0->unk_1AC = arg0->unk_1A4;
        arg0->unk_1AE = arg0->unk_1AA;
        arg0->unk_1B0 = arg0->unk_1A8;
        arg0->unk_1B2 = arg0->unk_1A4;
        arg0->unk_1B4 = arg0->unk_1AA;
        arg0->unk_1B6 = arg0->unk_1A8;
        arg0->unk_2CA = 0;
    }
}
extern u8 D_800C3E78;

void func_1503A60C(void) {
    Game64120OutputBlock *temp_v0;
    Game64120Record *temp_v1;

    temp_v0 = &D_800CC2D0[D_800C3E78].output->block;
    temp_v1 = &D_800CC2D0[D_800C3E78];
    temp_v0->x = temp_v1->x;
    temp_v0->y = D_800CC2D0[D_800C3E78].y;
    temp_v0->z = D_800CC2D0[D_800C3E78].z;
}

void func_150A7BC0(void *);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A7A48(void *, void *, void *);
void func_10023A10(void *, void *, s32);
extern u8 D_80084404[];
extern u8 D_800C3FFA;

void func_1503A678(void) {
    f32 factor;
    f32 inverse;
    f32 scale[3];
    Game64120Record *record;
    Game64120Motion *motion;
    u8 transform[0x40];
    u8 transformed[0x40];
    f32 original[3];

    // RULE-EXCEPTION: once-used record pointer for the type test; indexing D_800CC2D0[D_800C3E78] there instead shrinks the frame from 0xD8 to 0xD0 (addiu sp,sp,-0xD8 at 0x1503A678) and swaps v1/v0 from 0x1503A6B8 (scores 176)
    record = &D_800CC2D0[D_800C3E78];
    if (record->unk_04 != 0x22) {
        return;
    }
    factor = D_800CC2D0[D_800C3E78].pad1D8[0x32];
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
    motion = ((Game64120Motion *)D_800CC2D0[D_800C3E78].output) + D_80084404[D_800C3FFA];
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
extern u8 D_800C3FFA;

void func_1503A7F0(void) {
    s32 saved;

    saved = D_800C3FFA;
    D_800C3FFA = 0;
    func_15036F34();
    D_800C3FFA = saved;
    func_1503A678();
}
typedef struct Game64120Anim {
    u8 unk_00[0x78];
    u8 state;
} Game64120Anim;


s32 func_15022024(f32 *, f32 *, s32, s32);
extern f32 D_800C3FD0[];
extern u8 D_800C3FDC;
extern f32 D_800C3FE0;
extern f32 D_800C3FE4;
extern u8 D_800BE9C0;
extern s32 D_800BE9E4;

void *func_1503195C(void *, s32, s32);

#define APPROACH(cur, target, step)                         \
    {                                                       \
        delta = (target) - (cur);                           \
        if (((delta < 0) ? -delta : delta) < (step)) {      \
            (cur) = (target);                               \
        } else {                                            \
            (cur) += (step) * ((delta < 0) ? -1 : 1);       \
        }                                                   \
    }

void func_1503A830(Game64120Record *record) {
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
    Game64120ModelDesc *limits;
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

    if (record->output == NULL) {
        return;
    }
    D_800C3FE8[0] = D_800C3FD0[0];
    D_800C3FE8[1] = D_800C3FD0[1];
    D_800C3FE8[2] = D_800C3FD0[2];
    type = record->unk_04;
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
    motion = (Game64120Motion *)D_800CC2D0[record - D_800CC2D0].output + joint;
    motion->one = 1.0f;
    motion->zero2 = 0.0f;
    motion->zero1 = 0.0f;
    motion->zero0 = 0.0f;
    yaw[0] = pitch[0] = 0.0f;
    if (!record->lookTimer) {
        record->lookState = 0;
        record->lookOffset[0] = 0;
        record->lookOffset[1] = 0;
        record->lookOffset[2] = 0;
        record->lookOffset[3] = 0;
    }
    if (record->lookTimer) {
        aim = FALSE;
        if (record->lookMode == 0) {
            s32 hi;
            f32 sine;
            f32 cosine;
            s32 lo;
            f32 scale;
            f32 amount;

            record->lookAngle[0] -= record->lookOffset[0];
            record->lookAngle[2] -= record->lookOffset[1];
            record->lookAngle[1] -= record->lookOffset[2];
            record->lookAngle[3] -= record->lookOffset[3];
            lo = record->lookState & 0xFF;
            hi = record->lookState >> 8;
            lo += D_800BE9E4 * 3;
            hi -= D_800BE9E4 * 4;
            record->lookState = (hi << 8) | lo;
            if (record->lookTimer < 30) {
                scale = record->lookTimer / 30.0f;
            } else {
                scale = 1.0f;
            }
            sine = func_15048A40(lo);
            cosine = func_150489B0(lo);
            amount = 11.0f * scale;
            record->lookOffset[0] = sine * amount;
            record->lookOffset[1] = cosine * amount;
            sine = func_15048A40(hi);
            cosine = func_150489B0(hi);
            record->lookOffset[2] = sine * amount;
            record->lookOffset[3] = cosine * amount;
        } else if (record->lookMode == 1) {
            if (record->lookState == 0) {
                record->lookState = 1;
                record->lookOffset[3] += func_150ADA20() % 20;
            }
            if (record->lookTimer < 174) {
                speed = record->lookTimer / 6 + 1;
            } else {
                speed = 30;
            }
            record->lookOffset[0] = 0;
            record->lookOffset[1] += speed;
            record->lookOffset[3] += speed;
            record->lookOffset[2] = record->lookOffset[0];
            hold = TRUE;
            yaw[0] = record->lookOffset[0];
            pitch[0] = record->lookOffset[1];
            yaw[1] = record->lookOffset[2];
            pitch[1] = record->lookOffset[3];
        } else if (record->lookMode == 2) {
            Game64120Actor *linked;

            aim = TRUE;
            linked = func_1503195C(record, 0x2B, 0);
            if (linked != NULL && linked->unk_48 != NULL) {
                Mtx *matrix = (Mtx *)linked->unk_48->unk_3E8[D_800BE9C0];

                if (matrix != NULL) {
                    matrix += 2;
                    func_15043FF0((Vec3f *)D_800C3FE8, (struct Game71240TransformSource *)matrix);
                    track = FALSE;
                }
            }
        } else if (record->lookMode == 3) {
            // Always true for the u16 lookState; the ROM still compares it with -1 (0x1503AD80, beql at 0x1503AD84).
            if (record->lookState != -1) {
                Game64120Motion *target = (Game64120Motion *)record->output;

                if (target != NULL) {
                    target += record->lookState;
                    D_800C3FE8[0] = target->x;
                    D_800C3FE8[1] = target->y;
                    D_800C3FE8[2] = target->z;
                }
            }
        } else if (record->lookMode == 4) {
            if (record->unk_84 == 0x26) {
                if (record->lookState == 0) {
                    record->lookOffset[0] -= D_800BE9E4;
                    if (record->lookOffset[0] < -20) {
                        record->lookOffset[0] = -20;
                        record->lookState = 1;
                    }
                } else {
                    record->lookOffset[0] += D_800BE9E4 * 3;
                    if (record->lookOffset[0] > 20) {
                        record->lookOffset[0] = 20;
                        record->lookState = 0;
                    }
                }
                record->lookOffset[3] = 0;
                record->lookOffset[2] = record->lookOffset[0];
                record->lookOffset[1] = record->lookOffset[3];
                hold = TRUE;
            } else {
                record->lookTimer = 0;
                aim = TRUE;
            }
        } else if (record->lookMode == 5) {
            f32 yawScale = 45.0f / 127.0f;
            f32 pitchScale = 30.0f / 127.0f;

            yaw[0] = record->lookOffset[0] * yawScale;
            yaw[1] = record->lookOffset[2] * yawScale;
            pitch[0] = record->lookOffset[1] * pitchScale;
            pitch[1] = record->lookOffset[3] * pitchScale;
            clamp = FALSE;
            mirror = FALSE;
        } else if (record->lookMode == 6) {
            if (record->anim->state == 0x2A) {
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
                if (record->lookAngle[2] == 0) {
                    record->lookMode = 0;
                }
            }
            mirror = FALSE;
            pitch[1] = pitch[0];
        }
        if (record->lookTimer != 0xFFFF) {
            if (record->lookTimer >= D_800BE9E4) {
                record->lookTimer -= D_800BE9E4;
            } else {
                record->lookTimer = 0;
            }
        }
    }
    if (aim) {
        if (!(record->unk_2FB & 4) || !track) {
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
    if (record->lookTimer == 0 && func_15022024(yaw, pitch, record - D_800CC2D0, 0) != 0) {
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
    APPROACH(record->lookAngle[0], targetYawB, step);
    APPROACH(record->lookAngle[1], targetYawA, step);
    APPROACH(record->lookAngle[2], targetPitchB, step);
    APPROACH(record->lookAngle[3], targetPitchA, step);
    if (hold) {
        record->lookAngle[0] = record->lookOffset[0];
        record->lookAngle[2] = record->lookOffset[1];
        record->lookAngle[1] = record->lookOffset[2];
        record->lookAngle[3] = record->lookOffset[3];
    }
    if (record->lookTimer != 0 && record->lookMode == 0) {
        record->lookAngle[0] += record->lookOffset[0];
        record->lookAngle[2] += record->lookOffset[1];
        record->lookAngle[1] += record->lookOffset[2];
        record->lookAngle[3] += record->lookOffset[3];
    }
}
s32 func_15037880(s32, f32 *);
s32 func_150380C0(f32 *, s32, s32, s32, f32, s32, f32 *, s32, s32, s32, s32);
extern f32 D_800C3FD0[];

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
