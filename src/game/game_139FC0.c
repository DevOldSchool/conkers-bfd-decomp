#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_139FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_segments_continued.md
 */

typedef struct Game139FC0LevelEntry {
    u8 pad0[0x5F0];
    s32 flags5F0;
    u8 pad5F4[0x3AC];
} Game139FC0LevelEntry;
extern Game139FC0LevelEntry *D_800DBFF0;
extern s32 D_800BE9E4;
extern u16 D_800D9E70[][3];
extern u8 D_800D9E88[][3], D_800D9E98[][3], D_800D9EA8[][3], D_800D9EB4[], D_800D9EB8[][3];
extern u8 D_800D9B68[][3], D_800D9B78[][3];

void func_1510CB10(s32 arg0) {
    s32 index;
    s32 step;
    s32 value;
    s32 target;
    s32 enabled;
    s32 magnitude;
    f32 wave;
    s32 adjustment;

    if (D_800DBFF0[arg0].flags5F0 & 1) {
        enabled = D_800D9EB8[arg0][0];
        step = D_800BE9E4 * 2;
        for (index = 0; index < 3; index++) {
            value = D_800D9EA8[arg0][index];
            if (enabled != 0) {
                target = D_800D9EB8[arg0][index];
            } else {
                target = D_800D9EB4[index];
            }
            if (target - value != 0) {
                if (target - value < 0) {
                    magnitude = -(target - value);
                } else {
                    magnitude = target - value;
                }
                if (magnitude < step) {
                    value = target;
                } else if (target - value < 0) {
                    value -= step;
                } else {
                    value += step;
                }
                D_800D9EA8[arg0][index] = value;
            }
            wave = D_800D9E98[arg0][index] * func_150489B0(D_800D9E70[arg0][index] >> 4);
            adjustment = (s32)wave + value - 127;
            if (adjustment >= 0) {
                D_800D9B68[arg0][index] += adjustment;
            } else {
                D_800D9B78[arg0][index] -= adjustment;
            }
            if (D_800D9B68[arg0][index] >= 128) {
                D_800D9B68[arg0][index] = 127;
            }
            if (D_800D9B78[arg0][index] >= 128) {
                D_800D9B78[arg0][index] = 127;
            }
            D_800D9E70[arg0][index] += D_800D9E88[arg0][index];
            D_800D9E70[arg0][index] &= 0xFFF;
        }
        D_800D9EB8[arg0][0] = 0;
    }
}



typedef struct Game139FC0Command {
    u32 w0;
    u32 w1;
} Game139FC0Command;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
Game139FC0Command *func_1510CDB8(Game139FC0Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    { Game139FC0Command *command = arg0++; command->w0 = _SHIFTL(0xFA, 24, 8) | _SHIFTL(0xF2, 8, 8) | _SHIFTL(0, 0, 8); command->w1 = _SHIFTL(D_800D9B68[arg3][0], 24, 8) | _SHIFTL(D_800D9B68[arg3][1], 16, 8) | _SHIFTL(D_800D9B68[arg3][2], 8, 8) | _SHIFTL(arg1, 0, 8); }
    { Game139FC0Command *command = arg0++; command->w0 = _SHIFTL(0xFB, 24, 8); command->w1 = _SHIFTL(D_800D9B78[arg3][0], 24, 8) | _SHIFTL(D_800D9B78[arg3][1], 16, 8) | _SHIFTL(D_800D9B78[arg3][2], 8, 8) | _SHIFTL(arg2, 0, 8); }
    return arg0;
}
void *func_10003C40(s32, s32, s32, s32);
s32 func_1510D0EC(s32, s32 *, s32, s32);

typedef struct Game139FC0Resource {
    s8 type;
    u8 pad1[3];
    s32 value;
} Game139FC0Resource;

s32 func_1510CE60(Game139FC0Resource *arg0, s32 arg1, s32 arg2, s32 arg3, s16 **arg4) {
    s32 resource;
    s32 index;
    s32 size;
    s32 flags;
    s32 kind;
    s32 failure;
    s32 address;
    u8 *byte;
    s32 count;
    s16 *list;
    s32 mask;
    s32 id;
    s32 bit;
    u8 bitmap[971];

    failure = 0;
    if (arg4 != NULL) {
        for (index = 0; index < 971; index++) {
            bitmap[index] = 0;
        }
        count = 0;
    }
    for (index = 0; (arg0 + index)->type != -0x21; index++) {
        switch ((arg0 + index)->type) {
        case -3:
            resource = (arg0 + index)->value;
            if (arg1 != 0 && (resource & 0xFF000000)) {
                continue;
            }
            if ((u32)(resource & 0xFF000000) < 0x06000000) {
                flags = resource >> 22;
                kind = resource & 0x0F000000;
                resource &= 0xF03FFFFF;
                if (kind == 0) {
                    address = func_1510D0EC(resource, &size, arg3, arg2);
                    (arg0 + index)->value = address;
                    if (arg4 != NULL) {
                        bit = 1 << (resource & 7);
                        if (!(bitmap[resource >> 3] & bit)) {
                            bitmap[resource >> 3] |= bit;
                            count++;
                        }
                    }
                } else {
                    flags = 0;
                }
                if (address == (s32)0x80000000) {
                    failure = 1;
                }
                if (flags != 0) {
                    if (flags & 1) {
                        (arg0 + index)->value += size - 0x200;
                    } else if (flags & 2) {
                        (arg0 + index)->value += size - 0x20;
                    }
                    (arg0 + index)->value |= (flags & 0x3C) << 22;
                }
            }
            break;
        default:
            break;
        }
    }
    if (arg4 != NULL) {
        list = func_10003C40((count + 1) << 1, 1, 0, 2);
        *arg4 = list;
        if (list != NULL) {
            *list = count;
            list++;
            mask = 1;
            index = 0;
            id = 0;
            if (count != 0) {
                byte = bitmap;
                do {
                    if (*byte & mask) {
                        list[index] = id;
                        index++;
                    }
                    if (mask != 0x80) {
                        mask <<= 1;
                    } else {
                        mask = 1;
                        byte++;
                    }
                    id++;
                } while (index != count);
            }
        }
    }
    return failure == 0;
}
void func_10004074(s32);
void func_10004514(s32, s32, s32, s32);
void func_10006240(s32, void *, s32);
u8 *func_1510D374(s32);
u8 *func_10003C6C(s32, s32, s32, s32, s32);
extern u8 D_80091D20;
extern u16 D_800B87A0[];
extern u8 D_800D9F68[];
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 D_800D9F58, D_800D9F5C, D_8003809C;
extern u8 D_800DBDBA;

s32 func_1510D0EC(s32 arg0, s32 *arg1, s32 arg2, s32 arg3) {
    s32 resourceSize;
    s32 romAddress;
    u8 *output;
    s32 odd;
    u8 *buffer;
    s32 decoderState;

    if (arg0 < D_800D9F58) {
        D_800D9F58 = arg0;
    }
    if (D_800D9F5C < arg0) {
        D_800D9F5C = arg0;
    }
    if (arg0 >= 0x1E52 || arg0 < 0) {
        return 0x80000000;
    }
    resourceSize = ((u16 *)&D_80091D20)[arg0];
    if (resourceSize == 0) {
        D_800B0E58[arg0] = 0x80000000;
    } else if (D_800B0E58[arg0] == -1) {
        D_800DBDBA = 5;
        decoderState = D_8003809C;
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test here,
        // so its condition and position are a guess (other deleted tests also match); without it resourceSize is in $v0 instead
        // of $v1 at 0x1510D15C-0x1510D170 and 0x1510D1DC (score 35).
        if (decoderState == 0) {
        }
        if (arg2 == 0x3F) {
            arg2 = 0x3E;
        }
        romAddress = (s32)func_1510D374(arg0);
        if (romAddress & 1) {
            romAddress--;
            odd = 1;
        } else {
            odd = 0;
        }
        if ((resourceSize + odd) & 1) {
            resourceSize++;
        }
        buffer = func_10003C6C((resourceSize + odd + 15) & ~15, 1, 2, 1, 2);
        if (buffer == NULL) {
            return 0x80000000;
        }
        func_10004514(romAddress, (s32)buffer, (resourceSize + odd + 15) & ~15, 1);
        // RULE-EXCEPTION: reuse (maintainer ruling 2026-12-22, MATCH-PENDING), resourceSize holds the unpacked size after the
        // packed size, here and in the *arg1 block below; the reload at 0x1510D1E4 (lw $a0) needs it. Separate locals for both
        // uses score 283 (frame 0x58); passing D_800B87A0[arg0] directly here scores 468.
        resourceSize = D_800B87A0[arg0];
        output = func_10003C6C(resourceSize, 1, 1, 0, 2);
        if (output == NULL) {
            func_10004074((s32)buffer);
            return 0x80000000;
        }
        func_10006240((s32)(buffer + odd), output, D_8003809C);
        func_10004074((s32)buffer);
        // RULE-EXCEPTION: pointer read through its address, output is stored at 0x1510D2A0 and reloaded at 0x1510D2C0 and
        // 0x1510D2D4; (s32)output scores 400
        D_800B0E58[arg0] = *(s32 *)&output;
        D_800D9F68[arg0] = 0;
    }
    if (arg1 != NULL) {
        // RULE-EXCEPTION: reuse, resourceSize holds the unpacked size again (lhu $a0 at 0x1510D30C); a direct
        // *arg1 = D_800B87A0[arg0] scores 115, a separate local 268 (frame 0x58).
        resourceSize = D_800B87A0[arg0];
        *arg1 = resourceSize;
    }
    if (D_800BC448[arg0] < arg2) {
        D_800BC448[arg0] = arg2;
    }
    if (arg3 != 0) {
        if (D_800D9F68[arg0] < 0xFF) {
            D_800D9F68[arg0]++;
        }
    }
    return D_800B0E58[arg0];
}
extern u8 D_1A37E0;
extern u8 D_80091D20;

/* Descriptive role: flat_asset_rom_address.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
u8 *func_1510D374(s32 resourceIndex) {
    u8 *romAddress;
    s32 sizeIndex;

    romAddress = &D_1A37E0;
    sizeIndex = 0;
    while (sizeIndex < resourceIndex) {
        romAddress += ((u16 *)&D_80091D20)[sizeIndex];
        sizeIndex++;
    }
    return romAddress;
}
void func_10004074(s32);
void func_10006240(s32, void *, s32);
void func_150AD770(void);
extern s32 D_8003809C, D_8003C8E0;
extern s32 D_800B0E58[];
extern s8 D_800BC448[];
extern s32 D_800D9F58, D_800D9F5C, D_800DBDBC;
extern u8 D_800D9F60, D_800DBDBA;

void func_1510D404(void) {
    s32 end;
    s32 start;
    s32 index;

    if (D_800D9F5C != -1 && (D_800DBDBA || D_800D9F60 == 0)) {
        if (D_800DBDBA) {
            D_800DBDBA--;
        }
        start = D_800D9F58;
        end = D_800D9F5C;
        D_800D9F58 = 0xFFFF;
        D_800D9F5C = -1;
        if (start < 0 || end >= 0x1E53) {
            D_8003C8E0 = 0x0C000046;
            func_150AD770();
        }
        D_800DBDBC = -1;
        for (index = start; index <= end; index++) {
            if (D_800BC448[index] != 0) {
                if (D_800BC448[index] < 4) {
                    D_800BC448[index]--;
                    if (D_800BC448[index] == 0) {
                        D_800DBDBC = index;
                        func_10004074(D_800B0E58[index]);
                        D_800B0E58[index] = -1;
                    } else {
                        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): start holds the old low
                        // bound, then a copy of the current high bound that only the deleted test below reads. The ROM frame is
                        // 0x60 (0x1510D404), one local smaller than with a separate copy, and D_800D9F5C is loaded at 0x1510D534
                        // above the low bound compare. It does not show which local was shared; a separate local scores 81
                        // (frame 0x68), and no copy scores 103.
                        start = D_800D9F5C;
                        if (index < D_800D9F58) {
                            D_800D9F58 = index;
                        }
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no
                        // test here, so its wording and position are a guess; without it -1 is not kept in $s6 (0x1510D414), end + 1
                        // is not spilled to 0x40($sp) (0x1510D4E4) and the frame shrinks to 0x40 (score 2304).
                        if (start == -1) {
                        }
                        if (D_800D9F5C < index) {
                            D_800D9F5C = index;
                        }
                    }
                } else if (D_800BC448[index] & 0x40) {
                    s32 buffer;
                    s32 offset;

                    buffer = ((s32 *)D_800B0E58[index])[0];
                    offset = ((s32 *)D_800B0E58[index])[1];
                    func_10006240(buffer + offset, (void *)D_800B0E58[index], D_8003809C);
                    func_10004074(buffer);
                    D_800BC448[index] &= ~0x40;
                    if (index < D_800D9F58) {
                        D_800D9F58 = index;
                    }
                    if (D_800D9F5C < index) {
                        D_800D9F5C = index;
                    }
                }
            }
        }
        D_800DBDBC = -2;
    }
}
extern s8 D_800BC448[];

/* Descriptive role: flat_asset_update_nonzero_state.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_1510D608(s32 resourceIndex, s32 stateBits) {
    s8 *resourceState;
    s8 previousState;

    resourceState = &D_800BC448[resourceIndex];
    previousState = *resourceState;
    if (previousState != 0) {
        *resourceState = (previousState & 0x40) | stateBits;
    }
}
