#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_104AE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

extern s32 D_800BE9E4;
extern u16 D_800D9910;

void func_150D7630(s32 arg0) {
    if (arg0 == 0) {
        D_800D9910 += D_800BE9E4 << 6;
    }
}
s32 func_1510D0EC(s32, s32 *, s32, s32);
extern s32 D_80090230[];
extern s32 D_80090244[];

/* This unit's .data section, 0x80088900-0x80088908 plus end-of-object padding
 * to 0x80088910 (partial: the zero block at 0x800888F0 stays outside).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 *D_80088900[2] = { D_80090230, D_80090244 };

typedef struct { s32 *entries[2]; } PointerPair;
Gfx *func_150D765C(Gfx *gdl) {
    s32 temp_v0;
    s32 sp60[3];
    s32 i;
    s32 base;
    s32 var_s2;
    PointerPair table;

    var_s2 = 0;
    table = *(PointerPair *)D_80088900;
    base = D_800D9910 >> 8;
    for (i = 0; i < 6; i++) {
        if (i >= 4) {
            var_s2 = 1;
        }
        temp_v0 = func_1510D0EC(table.entries[var_s2][(base + i * 13) % 5], sp60, 3, 0);
        gSPSegment(gdl++, i + 2, temp_v0);
    }
    return gdl;
}
void func_10010154(s32, void *, s32, s32, s32);
u8 *func_1506C460(f32, f32, f32, f32, s32, s32, f32, f32, s32, s32, s32);
s32 func_1508855C(s32);
void func_150885EC(s32, s32);
extern u8 D_800C3E78;

void func_150D7790(u8 *arg0, s32 arg1) {
    s32 new_id;
    s32 old_id;
    s32 variant;
    u8 *created;

    /* Keep field reads inline: named pointer/value locals change IDO stack layout. */
    variant = 0;
    if ((*(u8 **)(arg0 + 0x31C)) != 0 && *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) <= 0) {
        return;
    }
    switch (arg1) {
    case 0x30:
    case 0x31:
        if ((*(u8 **)(arg0 + 0x31C)) != 0) {
            *(s16 *)((*(u8 **)(arg0 + 0x31C)) + 0x12C) = 0x78;
            *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) -= 1;
            func_10010154(0x628, arg0, 0x7FFF, 0x1F4, 0x3E8);
        }
        return;
    case 0x33:
        variant = 1;
    case 0x32:
        break;
    default:
        return;
    }
    created = func_1506C460(*(f32 *)(arg0 + 0x40), 310.0f, 0.0f, 0.0f,
                             ((variant * 0x1E) + 0x1E), 0xD, 0.0f, 1.0f, 0, 1, variant == 0);
    if (created != 0) {
        *(s8 *)(created + 0x124) = D_800C3E78 + 1;
    }
    if (created != 0 && ((variant * 0x1E) + 0x1E) != 0x1E) {
        *(s8 *)(created + 0x221) = -1;
        old_id = func_1508855C((s32)arg0);
        if (old_id != -1) {
            new_id = func_1508868C(created);
            if (new_id != -1) {
                func_150885EC(old_id, new_id);
            }
        }
    }
    if ((*(u8 **)(arg0 + 0x31C)) != 0) {
        *(s8 *)((*(u8 **)(arg0 + 0x31C)) + 0x1AE) -= 1;
    }
}
typedef struct Game104AE0State {
    u8 unk_0[0x4E];
    u8 unk_4E;
    u8 unk_4F;
    u8 unk_50[0x28];
    u8 unk_78;
    u8 unk_79[0xA1];
    u8 unk_11A;
} Game104AE0State;
typedef struct Game104AE0Info {
    u8 unk_0[6];
    u8 unk_6;
} Game104AE0Info;
typedef struct Game104AE0Actor {
    s32 kind;
    u8 model;
    u8 unk_5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 unk_20;
    f32 unk_24;
    f32 height;
    u8 unk_2C[0x10];
    f32 speed;
    f32 yaw;
    f32 unk_44;
    u8 unk_48[0xC];
    f32 unk_54;
    u8 unk_58[0xD];
    s8 unk_65;
    u8 unk_66[0x10];
    u16 unk_76;
    u8 unk_78[2];
    u16 unk_7A;
    u8 unk_7C[0xE];
    s8 unk_8A;
    u8 unk_8B[5];
    s16 unk_90;
    u8 unk_92[0x18];
    s8 unk_AA;
    u8 unk_AB[2];
    u8 unk_AD;
    u8 unk_AE[2];
    s8 unk_B0;
    u8 unk_B1[0xB];
    f32 unk_BC;
    f32 unk_C0;
    f32 unk_C4;
    f32 unk_C8;
    s16 unk_CC;
    u8 unk_CE[2];
    u8 unk_D0;
    u8 unk_D1[0x13];
    s16 unk_E4;
    u8 unk_E6[0x12];
    s32 unk_F8;
    u8 unk_FC[6];
    u8 unk_102;
    u8 unk_103;
    u8 unk_104;
    u8 unk_105[0x1F];
    u8 unk_124;
    u8 unk_125;
    u8 unk_126[0x16];
    u8 unk_13C;
    u8 unk_13D[0x13];
    f32 unk_150;
    u8 unk_154[0x2C];
    f32 ground;
    s32 unk_184;
    u8 unk_188[4];
    s16 unk_18C[9];
    u8 unk_19E[0x2C];
    u8 unk_1CA;
    u8 unk_1CB[0x19];
    s8 unk_1E4;
    u8 unk_1E5[0x37];
    u16 unk_21C;
    u8 unk_21E[0x14];
    u8 unk_232;
    u8 unk_233[0xE9];
    Game104AE0State *unk_31C;
    u8 unk_320[0xC];
} Game104AE0Actor;
void *func_15033E84(void *);
void func_15052490(void *, u16, f32, f32);
void func_1505327C(void *, f32, f32, s32, s32);
s32 func_150535F4(void *);
void func_15058EA4(void *, f32, f32, f32, f32, f32, f32);
void func_15059140(void *);
void func_1505A3A8(f32, void *, f32, f32, u8);
void func_1506B100(s32, f32, f32);
s32 func_15052F9C(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_1505C7D8(void *, s32);
void func_1001091C(void *, s32);
void func_100109D0(s32);
void func_10010FFC(s32, s32, s32, s32, s32, void *);
s32 func_100107F8(void *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern s32 D_800CC268;
extern u8 D_800C35EA;
extern Game104AE0Actor D_800CC2D0[];

void func_150D7928(Game104AE0Actor *actor) {
    f32 turn;
    u8 target;
    u8 type;
    f32 speed;
    Game104AE0Actor *other;
    s32 variant;
    u16 old;
    f32 minSpeed;
    f32 lift;
    s32 j;
    u16 heading;
    s16 *dst;
    f32 savedSpeed;
    s32 i;
    s16 *src;
    Game104AE0Info *info;
    s32 volume;

    target = actor->unk_124;
    speed = actor->speed;
    type = actor->model;
    variant = -1;
    if (type == 0x48) {
        info = func_15033E84(actor);
        if (info != NULL) {
            variant = info->unk_6;
        }
    }
    actor->unk_B0 = 0x19;
    if (actor->unk_E4 != 0) {
        actor->unk_90 = actor->unk_E4;
    }
    if (actor->unk_13C != 0 && D_800CC2D0[target].unk_31C->unk_4E != 0) {
        other = &D_800CC2D0[target];
        heading = other->unk_7A;
        actor->unk_E4 = 0;
        actor->ground = other->ground;
        actor->unk_184 = other->unk_184;
        dst = actor->unk_18C;
        src = other->unk_18C;
        for (j = 0; j < 9; j++) {
            dst[j] = src[j];
        }
        actor->unk_24 = 6.0f;
        turn = other->unk_54 * 0.45f;
        actor->unk_44 = other->unk_C4;
        if (type == 0x7F) {
            other->unk_125 = 0x14;
            other->unk_184 &= ~0x1F;
            other->unk_184 |= 4;
            actor->y = other->y;
            actor->x += (other->x - actor->x) * 0.5f;
            actor->z += (other->z - actor->z) * 0.5f;
            other->unk_8A = 0xA;
            if (other->unk_31C->unk_4F == 2) {
                minSpeed = other->unk_44 * 1.35f;
                if (speed < minSpeed) {
                    speed = minSpeed;
                }
                other->unk_AA = 0x46;
            }
        } else {
            actor->unk_20 = 0.0f;
        }
        old = actor->unk_21C;
        actor->unk_21C += (s16)(heading - old) / 3;
        actor->unk_7A = old;
        actor->unk_76 = old;
        actor->speed = other->speed;
        if (actor->unk_D0 != 0) {
            func_1505C7D8(actor, D_800C3E78);
        }
    } else {
        actor->unk_21C = actor->unk_7A;
        if (actor->unk_13C != 0) {
            if (D_800CC2D0[target].unk_104 != 0) {
                actor->unk_C0 = 15.0f;
                actor->unk_20 = 80.0f;
            }
            actor->unk_13C = 0;
        }
        target = D_800C3E78;
        actor->unk_65 = 0;
        actor->unk_E4 = actor->unk_90;
        func_1505A3A8(0.0f, actor, 0.0f, 0.5f, 1);
        savedSpeed = actor->speed;
        actor->unk_104 = 0x1E;
        func_15059140(actor);
        actor->speed = savedSpeed;
        turn = (actor->unk_C4 - actor->unk_44) * 0.8f;
        if (actor->unk_232 == 4) {
            if (type == 0x48) {
                D_800CC2D0[0].unk_1E4 = 1;
            }
            if (func_15052F9C(actor, 50.0f, 0x17, 4, 0, 5, 0, 0, 0, 0) != 0) {
                return;
            }
        } else {
            for (i = 0; i != 2; i++) {
                if (D_800CC2D0[i].kind == 1 && D_800CC2D0[i].unk_31C->unk_78 == 0 && D_800CC2D0[i].unk_31C->unk_11A == 0 &&
                    ((1 << i) & D_800CC268) && D_800CC2D0[i].unk_20 < 0.0f) {
                    actor->unk_124 = i;
                    lift = 39.0f;
                    if (type == 0x48) {
                        D_800CC2D0[i].unk_104 = 0;
                        lift = 0.0f;
                    }
                    func_1505327C(actor, lift, 3.0f, 4, -1);
                }
            }
        }
    }
    actor->unk_125 = 0xFF;
    actor->height = actor->y - actor->ground;
    if (type == 0x48) {
        if (variant == 0x7A) {
            f32 base = actor->ground + 180.0f;

            actor->unk_F8 |= 0x10000;
            func_15058EA4(actor, base + 10.0f, 1.2f, base, -1.1f, 4.0f, -4.0f);
            if (actor->unk_13C != 0) {
                D_800CC2D0[actor->unk_124].unk_CC = 0x1E;
            }
            actor->unk_C4 = -actor->unk_20;
            actor->yaw = actor->unk_7A * 0.005493164f;
        }
    } else {
        func_1506B100(0, 2.0f, 4.0f);
        if (actor->height > 75.0f) {
            if (actor->unk_102 < 0x1E) {
                actor->unk_102++;
            }
        } else if (actor->unk_102 < 0xA) {
            actor->unk_102 = 0;
        }
        if (actor->unk_102 >= 0xB) {
            other = &D_800CC2D0[target];
            if (other->height == 0.0f || actor->unk_AD != 0 ||
                (actor->unk_124 != 0 && other->unk_31C->unk_4F == 2)) {
                if (actor->unk_13C != 0) {
                    D_800CC2D0[actor->unk_124].unk_CC = 0;
                    D_800CC2D0[actor->unk_124].unk_31C->unk_4E = 0;
                    D_800CC2D0[actor->unk_124].unk_AD = 0;
                    D_800CC2D0[actor->unk_124].unk_24 = 4.0f;
                }
                func_100109D0((s32)actor);
                func_10010FFC(0, 0x51, 0x6D60, 0, 0, actor);
                actor->unk_1CA = 0;
            }
        }
        if (actor->unk_150 < 1.0f) {
            actor->unk_150 += 0.05f;
        }
        if (actor->height == 0.0f) {
            actor->unk_C0 = 0.0f;
            actor->unk_BC *= 0.5f;
        }
        if (actor->unk_C0 == 0.0f) {
            actor->unk_C4 = actor->unk_44 + turn;
        } else {
            actor->unk_C4 += actor->unk_C0;
            if (actor->unk_C4 < 0.0f) {
                actor->unk_C4 += 360.0f;
            } else if (actor->unk_C4 > 360.0f) {
                actor->unk_C4 -= 360.0f;
            }
        }
        if (actor->unk_13C != 0) {
            actor->unk_C8 = (s16)(fabsf(actor->unk_C4 * 0.7f) + 44.0f);
            D_800CC2D0[actor->unk_124].unk_CC = (s16)(actor->unk_C8 + 44) * actor->unk_150;
        } else {
            actor->unk_C8 = 44.0f;
        }
        if (0.2f < speed && actor->height < 10.0f && actor->unk_1CA != 0 && D_800C35EA != 1) {
            volume = 1000.0f * speed;
            if (volume > 0x4650) {
                volume = 0x4650;
            }
            if (func_100107F8(actor) == 0) {
                func_10010154(0x678, actor, volume, 0x3E8, 0x7D0);
            } else {
                func_1001091C(actor, volume);
            }
        } else {
            func_100109D0((s32)actor);
        }
        func_15052490(actor, actor->unk_76, speed, 0.55f);
    }
    func_150535F4(actor);
}
