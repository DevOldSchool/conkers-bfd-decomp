#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_64120.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150379DC
 * - func_15038620
 * - func_1503A830
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game64120InitBlock {
    f32 first[3];
    f32 second[3];
    u8 pad18[0x18];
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
    u8 unk_23E[0x8C];
    u8 unk_2CA;
    u8 unk_2CB[0x1D];
    s32 unk_2E8;
    u8 pad2EC[0xC];
    u16 unk_2F8;
    u8 unk_2FA[0x2A];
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
extern f32 D_800C3FE8[3];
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
extern f32 D_8009862C;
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
            if (D_8009862C < ((temp_fv0 * temp_fv0) + (temp_fv1 * temp_fv1))) {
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
#pragma GLOBAL_ASM("asm/nonmatchings/game_64120/func_150379DC.s")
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

extern u16 *D_80084380[];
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
                   f32 *arg4, f32 arg5, f32 arg6, s32 arg7) {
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
    s8 unk_27[9];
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
#pragma GLOBAL_ASM("asm/nonmatchings/game_64120/func_1503A830.s")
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
s32 D_800843E0[8] = { 10, 21, 22, 23, 19, 20, 25, 72 };
u32 D_80084400 = 0;
u8 D_80084404[5] = { 1, 4, 14, 18, 22 };
