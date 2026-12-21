#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_104AE0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 *
 * TODO: Implement these source-unit functions:
 * - func_150D7928
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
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
    u8 pad0[0x4E];
    u8 unk_4E;
    u8 unk_4F;
    u8 pad50[0x28];
    u8 unk_78;
    u8 pad79[0xA1];
    u8 unk_11A;
} Game104AE0State;
typedef struct Game104AE0Actor {
    s32 kind;
    u8 model;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 unk_20;
    f32 unk_24;
    f32 height;
    u8 pad2C[0x10];
    f32 speed;
    f32 yaw;
    f32 unk_44;
    u8 pad48[0xC];
    f32 unk_54;
    u8 pad58[0xD];
    s8 unk_65;
    u8 pad66[0x10];
    u16 unk_76;
    u8 pad78[2];
    u16 unk_7A;
    u8 pad7C[0xE];
    s8 unk_8A;
    u8 pad8B[5];
    s16 unk_90;
    u8 pad92[0x18];
    s8 unk_AA;
    u8 padAB[2];
    u8 unk_AD;
    u8 padAE[2];
    s8 unk_B0;
    u8 padB1[0xB];
    f32 unk_BC;
    f32 unk_C0;
    f32 unk_C4;
    f32 unk_C8;
    s16 unk_CC;
    u8 padCE[2];
    u8 unk_D0;
    u8 padD1[0x13];
    s16 unk_E4;
    u8 padE6[0x12];
    s32 unk_F8;
    u8 padFC[6];
    u8 unk_102;
    u8 pad103;
    u8 unk_104;
    u8 pad105[0x1F];
    u8 unk_124;
    u8 unk_125;
    u8 pad126[0x16];
    u8 unk_13C;
    u8 pad13D[0x13];
    f32 unk_150;
    u8 pad154[0x2C];
    f32 ground;
    s32 unk_184;
    u8 pad188[4];
    s16 unk_18C[9];
    u8 pad19E[0x2C];
    u8 unk_1CA;
    u8 pad1CB[0x51];
    u16 unk_21C;
    u8 pad21E[0x14];
    u8 unk_232;
    u8 pad233[0xE9];
    Game104AE0State *unk_31C;
    u8 pad320[0xC];
} Game104AE0Actor;
u8 *func_15033E84(void *);
void func_15052490(void *, u16, f32, f32);
void func_1505327C(void *, f32, f32, s32, s32);
s32 func_150535F4(void *);
void func_15058EA4(void *, f32, f32, f32, f32, f32, f32);
void func_15059140(void *);
void func_1505A3A8(f32, void *, f32, f32, u8);
void func_1506B100(s32, f32, f32);
s32 func_15052F9C(s32, void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_1505C7D8(void *, s32);
void func_1001091C(void *, s32);
void func_100109D0(s32);
void func_10010FFC(s32, s32, s32, s32, s32, void *);
s32 func_100107F8(f32, void *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
extern s32 D_800CC268;
extern s8 D_800CC4B4;
extern u8 D_800C35EA;
extern u8 D_800CC2D0[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150D7928 CURRENT (4070) */
void func_150D7928(Game104AE0Actor *actor) {
    f32 turn;
    u8 target;
    f32 speed;
    u8 *path;
    s32 variant;
    f32 base;
    f32 lift;
    f32 width;
    s32 count;
    s16 *dst;
    s16 *src;
    f32 saved;
    s32 i;
    u16 angle;
    u16 old;
    s32 volume;
    s32 kind;
    Game104AE0Actor *other;

    target = actor->unk_124;
    speed = actor->speed;
    kind = actor->model;
    variant = -1;
    if (kind == 0x48) {
        path = func_15033E84(actor);
        if (path != NULL) {
            variant = path[6];
        }
    }
    actor->unk_B0 = 0x19;
    if (actor->unk_E4 != 0) {
        actor->unk_90 = actor->unk_E4;
    }
    if (actor->unk_13C != 0 && ((Game104AE0Actor *)D_800CC2D0 + target)->unk_31C->unk_4E != 0) {
        other = (Game104AE0Actor *)D_800CC2D0 + target;
        angle = other->unk_7A;
        actor->unk_E4 = 0;
        actor->ground = other->ground;
        actor->unk_184 = other->unk_184;
        dst = actor->unk_18C;
        src = other->unk_18C;
        for (i = 0; i < 9; i++) {
            dst[i] = src[i];
        }
        actor->unk_24 = 6.0f;
        turn = other->unk_54 * 0.45f;
        actor->unk_44 = other->unk_C4;
        if (kind == 0x7F) {
            other->unk_184 &= ~0x1F;
            other->unk_125 = 0x14;
            other->unk_184 |= 4;
            actor->y = other->y;
            actor->x += (other->x - actor->x) * 0.5f;
            actor->z += (other->z - actor->z) * 0.5f;
            other->unk_8A = 0xA;
            if (other->unk_31C->unk_4F == 2) {
                if (speed < other->unk_44 * 1.35f) {
                    speed = other->unk_44 * 1.35f;
                }
                other->unk_AA = 0x46;
            }
        } else {
            actor->unk_20 = 0.0f;
        }
        old = actor->unk_21C;
        actor->unk_21C = old + (s16)(angle - old) / 3;
        actor->unk_7A = old;
        actor->unk_76 = old;
        actor->speed = other->speed;
        if (actor->unk_D0 != 0) {
            func_1505C7D8(actor, D_800C3E78);
        }
    } else {
        actor->unk_21C = actor->unk_7A;
        if (actor->unk_13C != 0) {
            if (((Game104AE0Actor *)D_800CC2D0)[target].unk_104 != 0) {
                actor->unk_C0 = 15.0f;
                actor->unk_20 = 80.0f;
            }
            actor->unk_13C = 0;
        }
        target = D_800C3E78;
        actor->unk_65 = 0;
        actor->unk_E4 = actor->unk_90;
        func_1505A3A8(0.0f, actor, 0.0f, 0.5f, 1);
        saved = actor->speed;
        actor->unk_104 = 0x1E;
        func_15059140(actor);
        actor->speed = saved;
        turn = (actor->unk_C4 - actor->unk_44) * 0.8f;
        if (actor->unk_232 == 4) {
            if (kind == 0x48) {
                D_800CC4B4 = 1;
            }
            if (func_15052F9C(0, actor, 50.0f, 0x17, 4, 0, 5, 0, 0, 0, 0) != 0) {
                return;
            }
        } else {
            for (i = 0; i != 2; i++) {
                other = &((Game104AE0Actor *)D_800CC2D0)[i];
                if (other->kind == 1 && other->unk_31C->unk_78 == 0 && other->unk_31C->unk_11A == 0 &&
                    ((1 << i) & D_800CC268) && other->unk_20 < 0.0f) {
                    actor->unk_124 = i;
                    lift = 39.0f;
                    if (kind == 0x48) {
                        other->unk_104 = 0;
                        lift = 0.0f;
                    }
                    func_1505327C(actor, lift, 3.0f, 4, -1);
                }
            }
        }
    }
    base = actor->ground;
    actor->unk_125 = 0xFF;
    actor->height = actor->y - base;
    if (kind == 0x48) {
        if (variant == 0x7A) {
            actor->unk_F8 |= 0x10000;
            base += 180.0f;
            func_15058EA4(actor, base + 10.0f, 1.2f, base, -1.1f, 4.0f, -4.0f);
            if (actor->unk_13C != 0) {
                ((Game104AE0Actor *)D_800CC2D0)[actor->unk_124].unk_CC = 0x1E;
            }
            actor->unk_C4 = -actor->unk_20;
            angle = actor->unk_7A;
            actor->yaw = angle * 0.005493164f;
        }
    } else {
        func_1506B100(0, 2.0f, 4.0f);
        if (actor->height > 75.0f) {
            count = actor->unk_102;
            if (count < 0x1E) {
                actor->unk_102++;
                count = actor->unk_102;
            }
        } else {
            count = actor->unk_102;
            if (count < 0xA) {
                actor->unk_102 = 0;
                count = actor->unk_102;
            }
        }
        if (count >= 0xB &&
            (((Game104AE0Actor *)D_800CC2D0)[target].unk_20 == 0.0f || actor->unk_AD != 0 ||
             (actor->unk_124 != 0 && ((Game104AE0Actor *)D_800CC2D0)[target].unk_31C->unk_4F == 2))) {
            if (actor->unk_13C != 0) {
                ((Game104AE0Actor *)D_800CC2D0)[actor->unk_124].unk_CC = 0;
                ((Game104AE0Actor *)D_800CC2D0)[actor->unk_124].unk_31C->unk_4E = 0;
                ((Game104AE0Actor *)D_800CC2D0)[actor->unk_124].unk_AD = 0;
                ((Game104AE0Actor *)D_800CC2D0)[actor->unk_124].unk_24 = 4.0f;
            }
            func_100109D0((s32)actor);
            func_10010FFC(0, 0x51, 0x6D60, 0, 0, actor);
            actor->unk_1CA = 0;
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
            if (actor->unk_C4 < 0) {
                actor->unk_C4 += 360.0f;
            } else if (actor->unk_C4 > 360.0f) {
                actor->unk_C4 -= 360.0f;
            }
        }
        if (actor->unk_13C != 0) {
            width = (s16)(fabsf(actor->unk_C4 * 0.7f) + 44.0f);
            actor->unk_C8 = width;
            ((Game104AE0Actor *)D_800CC2D0)[actor->unk_124].unk_CC = (s16)(width + 44.0f) * actor->unk_150;
        } else {
            actor->unk_C8 = 44.0f;
        }
        if (0.2f < speed && actor->height < 10.0f && actor->unk_1CA != 0 && D_800C35EA != 1) {
            volume = speed * 1000.0f;
            if (volume > 0x4650) {
                volume = 0x4650;
            }
            if (func_100107F8(0.0f, actor) == 0) {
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
#endif /* CONKER_DEFERRED_CANDIDATE func_150D7928 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_104AE0/func_150D7928.s")
