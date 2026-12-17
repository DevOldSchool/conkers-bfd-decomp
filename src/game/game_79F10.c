#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_79F10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_call_connected_beta_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1504CB98
 * - func_150511E8
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 *
 * Original object compiled with a raised uopt size limit: at the default
 * -Olimit 1000 uopt leaves the 18,000-byte func_1504CB98 unoptimised (it warns
 * "this procedure not optimized because it exceeds size threshold"), but the
 * raw body is optimised (0x1C0 frame, only $s0 and $f20 callee-saved, values
 * kept in registers across blocks). Approved 2026-12-17; evidence in the
 * boundary document above.
 */
/* CONKER_COMPILE_WITH: -Olimit 2000 */

void func_15058EA4(void *, f32, f32, f32, f32, f32, f32);

void func_1504CA60(u8 *arg0) {
    f32 horizontal;
    f32 vertical;

    horizontal = 18.0f;
    vertical = *(f32 *)(arg0 + 0x180) + 20.0f;
    *(f32 *)(arg0 + 0x1CC) = *(f32 *)(arg0 + 0x18);
    if (*(f32 *)(arg0 + 0x28) > 30.0f) {
        horizontal = 80.0f;
    }
    if (arg0[0x81] != 0) {
        horizontal = 80.0f;
        vertical -= 30.0f;
        if ((*(f32 *)(arg0 + 0x28) < 5.0f) && (*(f32 *)(arg0 + 0x20) < 0.0f)) {
            arg0[0x81] = 0;
            *(f32 *)(arg0 + 0x20) = 45.0f;
        }
    } else if (*(f32 *)(arg0 + 0x28) < 20.0f) {
        if (!(func_150ADA20() & 0x3F)) {
            *(f32 *)(arg0 + 0x20) = 25.0f;
        }
    }
    func_15058EA4(arg0, vertical, 3.8f, vertical, -3.5f, 80.0f,
                  -horizontal);
    arg0[0x80] = 1;
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_79F10/func_1504CB98.s")
typedef struct Game79F10ActorState {
    f32 unk_0;
    s32 unk_4;
    u8 pad8[0xF];
    u8 unk_17;
    u8 pad18[0xC];
    s16 unk_24;
    u8 pad26[0x18];
    s16 unk_3E;
    u8 pad40[4];
    s8 unk_44;
    u8 pad45[9];
    u8 unk_4E;
    u8 unk_4F;
    u8 pad50[0x34];
    u8 unk_84;
    u8 pad85[0x95];
    u8 unk_11A;
    u8 pad11B[5];
    u8 unk_120;
    u8 pad121[0x7A];
    u8 unk_19B;
} Game79F10ActorState;

typedef struct Game79F10Actor {
    u8 pad00[4];
    u8 kind;
    u8 pad05[0xF];
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    u8 pad24[4];
    f32 height;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    u8 pad38[4];
    f32 speed;
    u8 pad40[4];
    f32 unk_44;
    u8 pad48[0xC];
    f32 unk_54;
    u8 pad58[0x1E];
    u16 unk_76;
    u8 pad78[2];
    u16 unk_7A;
    u8 pad7C[7];
    u8 unk_83;
    u16 unk_84;
    u8 pad86[3];
    u8 state;
    u8 unk_8A;
    u8 pad8B[0x22];
    u8 unk_AD;
    u8 padAE[0xA];
    f32 pitch;
    u8 padBC[8];
    f32 roll;
    u8 padC8[0x30];
    u32 flags;
    u8 padFC[4];
    u8 unk_100;
    u8 pad101[3];
    u8 unk_104;
    u8 pad105[0xB];
    u8 unk_110;
    u8 pad111;
    u16 unk_112;
    u8 pad114[4];
    f32 unk_118;
    u8 pad11C[0x20];
    u8 unk_13C;
    u8 pad13D[0x25];
    u8 unk_162;
    u8 pad163;
    f32 tiltX;
    f32 tiltZ;
    f32 unk_16C;
    f32 unk_170;
    u8 pad174[0x10];
    u32 unk_184;
    void *surface;
    f32 position[3];
    u8 pad198[0x32];
    u8 unk_1CA;
    u8 pad1CB[0x5B];
    u8 tiltScale;
    u8 pad227[0x4D];
    u8 unk_274;
    u8 pad275[0xA7];
    Game79F10ActorState *unk_31C;
} Game79F10Actor;

void func_1510F820(void *, void *, f32 *, f32 *, f32 *, f32 *, f32 *);
f32 func_1505210C(void *, f32, f32, f32 *, f32);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf, sqrtf)
extern f32 D_800992D8, D_800992DC, D_800992E0;
extern f32 D_800992E4, D_800992E8, D_800992EC;
extern f32 D_800992F0, D_800992F4, D_800992F8, D_800992FC, D_80099300;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_150511E8 CURRENT (4619) */
void func_150511E8(Game79F10Actor *arg0) {
    f32 x;
    f32 z;
    f32 normalX;
    f32 normalZ;
    f32 length;
    f32 result;
    f32 gain;
    f32 damping;
    f32 scale;
    f32 rise;
    f32 absoluteX;
    f32 pitch;
    f32 *position;
    u32 flag;

    position = arg0->position;
    if (arg0->height <= 0.0f) {
        gain = D_800992D8;
        damping = D_800992DC;
        scale = 35.0f;
        flag = arg0->kind;
        rise = D_800992E0;
        if (flag == 0x28 || flag == 0x77) {
            gain = D_800992E4;
            damping = D_800992E8;
            scale = 7.0f;
            rise = D_800992EC;
        }
        func_1510F820(arg0->surface, position, &normalX, &normalZ,
                      &length, &x, &z);
        if (arg0->flags & 0x100000) {
            func_1510F820(arg0->surface, position, &normalX, &normalZ,
                          &length, &x, &z);
            result = func_1505210C(arg0, x, z, &pitch, 50.0f);
            pitch *= gain;
            arg0->pitch = arg0->pitch + (pitch - arg0->pitch) * damping;
            arg0->roll = arg0->roll + (result * gain - arg0->roll) * damping;
        }
        if (arg0->flags & 0x80000) {
            flag = arg0->tiltScale;
            if (flag != 0) {
                scale = (f32)flag;
            }
            absoluteX = fabsf(x);
            if (absoluteX < D_800992F0 && fabsf(z) < D_800992F0) {
                x = 0.0f;
                length = D_800992F4;
                z = 0.0f;
            } else {
                flag = 0;
                gain = fabsf(z);
                if (absoluteX > 1.0f) {
                    flag = 1;
                    if (x < 0.0f) x = -1.0f;
                    else x = 1.0f;
                }
                if (gain > 1.0f) {
                    flag = 1;
                    if (z < 0.0f) z = -1.0f;
                    else z = 1.0f;
                }
                if (flag && arg0->kind == 0x77) {
                    result = arg0->speed;
                    if (result > 15.0f) arg0->speed = result * D_800992F8;
                    if (arg0->state < 8) arg0->state = 6;
                }
                length = sqrtf(x * x + z * z) * rise + D_800992FC;
                x *= scale;
                z *= scale;
            }
            goto apply;
        }
    } else {
        x = 0.0f;
        length = D_80099300;
        z = 0.0f;
apply:
        func_1505A250(-x, -z, length, &arg0->tiltX, &arg0->tiltZ);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150511E8 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_79F10/func_150511E8.s")
s32 func_1505A630(f32, f32, s32);
// RULE-EXCEPTION: prototype, the callee definition (game_83300) takes u16 arg1 (lhu a3,78(sp) reload at 0x1505E65C), but func_15051558 passes anim un-narrowed (li a1,0xD0/0x101 then jal); a u16 prototype here scores 1520 (u16 anim too: 769)
void func_1505E650(void *, s32, f32, f32, f32, f32, s32);
void func_1506E8D8(void);
void func_15087EF0(s32, u8 *);
extern f32 D_800990C0[];
extern f32 D_800990E0[];
extern u8 D_800BE616;
extern u8 D_800BE9A0;
extern f32 D_800BE9A8;
extern u8 D_800C3E78;
extern u8 D_800CBFA8[][0x32C];
extern s32 D_800CC250;
extern u8 D_800CC27C;
extern s32 D_800D1580;

void func_15051558(Game79F10Actor *arg0, f32 arg1, f32 arg2, u16 arg3) {
    f32 x;
    f32 z;
    f32 rate;
    f32 height;
    u8 flag;

    x = 0.0f;
    flag = 0;
    rate = 0.2f;
    height = arg0->height;
    z = 0.0f;
    if (arg0->unk_AD == 0) {
        s32 prev;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 dist;
        f32 nx;
        f32 nz;
        f32 len;
        s32 angle;
        f32 speed;
        s32 kind;
        f32 bonus;
        s32 anim;
        u16 dir;
        s32 cur;

        prev = arg0->unk_162;
        nx = 0.0f;
        nz = 0.0f;
        len = 3.0f;
        if (arg0->unk_31C->unk_4E == 2) {
            func_1510F820(arg0->surface, arg0->position, &nx, &nz, &len, &x, &z);
            if (1.4f < x * x + z * z && x * x + z * z < 1000.0f) {
                arg0->unk_8A = 6;
                if (height < 80.0f && arg0->state == 0) {
                    func_15087EF0(D_800C3E78, (u8 *)arg0);
                }
            }
            if (height >= 0.0f) {
                nx = 0.0f;
                nz = 0.0f;
                x = 0.0f;
                z = 0.0f;
                len = 3.0f;
            }
        } else if ((height <= 0.0f || arg0->unk_110 != 0) && arg0->unk_31C->unk_4F == 0) {
            func_1510F820(NULL, arg0->position, &nx, &nz, &len, &x, &z);
        }
        if (arg0->unk_31C->unk_4E == 0 && arg0->unk_31C->unk_84 == 0 &&
            ((D_800CC27C == 0 && (x * x + z * z > 1.0f || ((arg0->unk_184 >> 12) & 0xF) == 4)) ||
             (D_800CC27C != 0 && arg0->unk_31C->unk_17 != 0)) &&
            ((arg0->unk_184 >> 12) & 0xF) != 3) {
            D_800CC27C = 1;
            flag = 1;
        }
        if (arg0->unk_274 != 0) {
            kind = D_800CBFA8[arg0->unk_274][0];
        } else {
            kind = -1;
        }
        if (D_800CC27C == 0) {
            nx = 0.0f;
            nz = 0.0f;
            len = 3.0f;
        }
        switch (kind) {
            case 8:
                flag = 0;
                break;
            case 0x49:
                flag = 0;
                break;
        }
        if (D_800CC27C != 0 && arg0->height < 5.0f && arg0->unk_110 != 0) {
            arg0->unk_162 = 1;
            if (arg0->state != 0xFE) {
                arg0->state = D_800BE9A0 + 1;
            }
        } else {
            arg0->unk_162 = 0;
        }
        dx = arg1 - arg0->unk_2C;
        dy = arg0->unk_18 - arg0->unk_30;
        dz = arg2 - arg0->unk_34;
        dist = 2.0f * sqrtf(dx * dx + dy * dy + dz * dz) * D_800BE9A8;
        cur = arg0->unk_162;
        if (cur != prev) {
            if (cur != 0) {
                arg0->tiltX = dx * D_800BE9A8;
                arg0->tiltZ = dz * D_800BE9A8;
                arg0->speed = 0.0f;
            } else {
                arg0->speed = dist;
                if (dist < 22.0f) {
                    arg0->speed = 22.0f;
                }
                // RULE-EXCEPTION: redundant mask, the compiler deletes the AND but its temp keeps the reference temp ring from 0x1505195C (lbu $t9,0x110($s0), not $t8); without it 745; & 0xFFFF also scores 0
                if ((arg0->unk_110 & 0xFF) == 3) {
                    arg0->unk_110 = 0;
                    if (arg0->state != 0xFE) {
                        arg0->state = 0;
                    }
                    arg0->speed = 17.9f;
                }
                arg0->unk_76 = func_1505A630(arg1 - arg0->unk_2C, arg0->unk_34 - arg2, 0);
                arg0->tiltX = 0.0f;
                arg0->tiltZ = 0.0f;
                arg0->unk_16C = 0.0f;
                arg0->unk_170 = 0.0f;
            }
        }
        if (D_800CC27C != 0 && arg0->height < 5.0f) {
            speed = 1.0f;
            arg0->unk_8A = D_800BE9A0 + 8;
            arg0->unk_112 = func_1505A630(-nx, nz, 0);
            angle = func_1505A630(arg0->unk_14 - arg0->unk_2C, arg0->unk_34 - arg0->unk_1C, 0);
            D_800CC27C = 1;
            if (arg0->unk_110 == 0) {
                len = D_800990C0[D_800CC27C];
                if ((u8)(((s32)(arg0->unk_112 - angle) >> 8) + 0x30) < 0x60) {
                    if (arg0->unk_44 > 8.0f) {
                        dir = arg3;
                    } else {
                        dir = arg0->unk_7A;
                    }
                    if (flag != 0) {
                        arg0->unk_110 = 3;
                        anim = 0x28E;
                        speed = 2.0f;
                    } else {
                        anim = 0xD0;
                        if ((u8)(((s32)(arg0->unk_112 - dir) >> 8) + 0x58) < 0xB0) {
                            arg0->unk_110 = 1;
                            anim = 0x101;
                        } else {
                            arg0->unk_110 = 2;
                        }
                    }
                    if (arg0->unk_104 == 0 && arg0->unk_13C == 0 && arg0->state != 0xFF && arg0->unk_83 < 0xFA &&
                        arg0->unk_31C->unk_11A != 1 && arg0->unk_31C->unk_11A != 3 &&
                        arg0->unk_31C->unk_120 == 0 && arg0->unk_31C->unk_19B == 0) {
                        func_1505E650(arg0, anim, speed, 6.0f, 0.0f, 0.0f, 0);
                    }
                }
            } else {
                len = D_800990E0[D_800CC27C];
            }
        }
        func_1505A250(-nx, -nz, len, &arg0->tiltX, &arg0->tiltZ);
        arg0->unk_16C += (0.0f - arg0->unk_16C) * 0.15f;
        arg0->unk_170 += (0.0f - arg0->unk_170) * 0.15f;
        if (arg0->unk_110 != 0) {
            arg0->unk_31C->unk_3E = func_1505A630(arg0->unk_14 - arg0->unk_2C, arg0->unk_34 - arg0->unk_1C, 0);
            if (arg0->unk_84 == 0x28E || arg0->unk_84 == 0x101 || arg0->unk_84 == 0xD0) {
                if (arg0->unk_31C->unk_11A != 1 && arg0->unk_31C->unk_11A != 3) {
                    arg0->unk_83 = D_800BE9A0 + 1;
                }
            }
            if (D_800CC27C == 0) {
                if (arg0->unk_110 == 2) {
                    arg0->unk_76 = arg0->unk_112;
                    arg0->unk_31C->unk_3E = arg0->unk_112;
                    if (arg0->speed < 2.0f && arg0->height == 0.0f) {
                        if (arg0->unk_104 == 0) {
                            func_1505E650(arg0, 0xA5, 1.4f, 5.0f, 0.0f, 0.0f, 0);
                            arg0->unk_83 = 0x3C;
                            arg0->state = 0x3C;
                            arg0->unk_8A = 0x1E;
                            arg0->unk_76 ^= 0x8000;
                            arg0->unk_7A = arg0->unk_76;
                            arg0->unk_100 |= 0x20;
                        }
                        arg0->unk_110 = 0;
                    }
                } else if (arg0->speed < 12.0f) {
                    arg0->unk_110 = 0;
                }
            }
        }
        if (height <= 0.0f) {
            x = func_1505210C(arg0, x, z, &z, 50.0f);
            if (arg0->unk_31C->unk_4E != 2) {
                if (arg0->unk_31C->unk_4 == 0 && arg0->unk_110 == 0 && (arg0->unk_31C->unk_4E & 0xF) != 1) {
                    x *= arg0->unk_31C->unk_0 * 0.009f + 0.2f;
                    z *= arg0->unk_31C->unk_0 * 0.014f + 0.2f;
                } else {
                    x *= 0.8f;
                    z *= 0.8f;
                    if ((arg0->unk_31C->unk_4E & 0xF) == 1) {
                        x *= 0.5f;
                        z = 0.0f;
                    }
                }
            }
        }
        if (arg0->unk_31C->unk_4E == 2) {
            s16 w;

            bonus = arg0->unk_54 * 6.0f;
            if (arg0->unk_20 < -30.0f) {
                z -= -30.0f;
            } else {
                z -= arg0->unk_20;
            }
            rate = 0.4f;
            if (arg0->unk_31C->unk_44 > 0) {
                // RULE-EXCEPTION: in-place update, the two statements consume the temps the reference shows (0x15051F0C lui $t8, 0x15051F30 andi $t2,$v0,0x4); w = (D_800CC250 & 4) - 2 shifts them (150)
                w = D_800CC250 & 4;
                w -= 2;
                w = w * (arg0->unk_31C->unk_44 << 1);
                bonus += w;
                rate = 0.25f;
            }
            if (fabsf(arg0->roll) > 70.0f && D_800BE616 == 0 && arg0->unk_1CA != 0 && arg0->unk_31C->unk_24 == 0) {
                D_800D1580 = 0xFF020146;
                func_1506E8D8();
                arg0->unk_31C->unk_24 = 1;
            }
            if (fabsf(arg0->roll) < 20.0f) {
                arg0->unk_31C->unk_24 = 0;
            }
            x += bonus;
        }
        arg0->pitch += (z - arg0->pitch) * rate;
    } else {
        f32 drop;

        drop = arg0->unk_118 - 30.0f - arg0->unk_18;
        drop += arg0->speed * 6.0f;
        if (drop > 250.0f) {
            drop = 2.5f;
        } else {
            drop *= 0.01f;
        }
        if (fabsf(arg0->pitch) < 35.0f && drop > 0.0f) {
            x += arg0->unk_54 * drop;
        }
        func_1505A250(0.0f, 0.0f, 0.3f, &arg0->tiltX, &arg0->tiltZ);
    }
    arg0->roll += (x - arg0->roll) * rate;
}
/* Call context: func_150484A0: unique active project prototype */
f32 func_150484A0(f32, f32);
f32 func_150AD780(f32);                             /* extern */
f32 func_150AD78C(f32);                             /* extern */
extern f32 D_80099330;
extern f32 D_80099334;
extern f32 D_80099338;

f32 func_1505210C(void *arg0, f32 arg1, f32 arg2, f32 *arg3, f32 arg4) {
    f32 sp34;
    f32 sp2C;
    f32 temp_fa0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 rotated_x;

    arg2 = -arg2;
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0x40) * D_80099330;
    sp2C = temp_fa0;
    sp34 = func_150AD780(temp_fa0);
    temp_fv0 = func_150AD78C(temp_fa0);
    rotated_x = (arg1 * sp34) + (arg2 * temp_fv0);
    arg2 = (-arg1 * temp_fv0) + (arg2 * sp34);
    arg1 = func_150484A0(rotated_x, 1.0f) * D_80099334;
    temp_fv1 = func_150484A0(arg2, 1.0f) * D_80099338;
    arg2 = temp_fv1;
    if (arg1 >= 180.0f) {
        arg1 -= 360.0f;
    }
    if (temp_fv1 >= 180.0f) {
        arg2 = temp_fv1 - 360.0f;
    }
    temp_fv0_2 = -arg4;
    if (arg4 < arg1) {
        arg1 = arg4;
    }
    if (arg1 < temp_fv0_2) {
        arg1 = temp_fv0_2;
    }
    if (arg4 < arg2) {
        arg2 = arg4;
    }
    if (arg2 < temp_fv0_2) {
        arg2 = temp_fv0_2;
    }
    *arg3 = arg2;
    return arg1;
}
