#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_80B80.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct Game80B80State {
    u8 unk_0[0xAF];
    u8 unk_AF;
    u8 unk_B0[0x70];
    u8 unk_120;
} Game80B80State;

typedef struct Game80B80Object {
    s32 field_0;
    u8 unk_4[0x10];
    Vec3f pos;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    Vec3f prevPos;
    u8 unk_38[4];
    f32 unk_3C;
    f32 unk_40;
    u8 unk_44[0x32];
    u16 unk_76;
    u16 unk_78;
    u8 unk_7A[5];
    u8 unk_7F;
    u8 unk_80;
    u8 unk_81;
    u8 unk_82;
    u8 unk_83;
    u8 unk_84[5];
    u8 unk_89;
    u8 unk_8A[0x1E];
    u8 unk_A8;
    u8 unk_A9;
    u8 unk_AA[8];
    u16 unk_B2;
    u8 unk_B4[4];
    f32 unk_B8;
    u8 unk_BC[0x14];
    u8 unk_D0;
    u8 unk_D1[0x13];
    s16 field_E4;
    s16 field_E6;
    u8 unk_E8[0xC];
    s32 unk_F4;
    s32 unk_F8;
    u8 unk_FC[6];
    u8 unk_102;
    u8 unk_103;
    u8 unk_104;
    u8 unk_105[3];
    u8 unk_108;
    u8 unk_109[0x1B];
    u8 unk_124;
    u8 unk_125;
    u8 unk_126;
    u8 unk_127[0x59];
    f32 unk_180;
    u8 unk_184[0x46];
    u8 unk_1CA;
    u8 unk_1CB[0x56];
    s8 unk_221;
    u8 unk_222[2];
    s16 unk_224;
    u8 unk_226[0xC];
    u8 unk_232;
    u8 unk_233[0x45];
    u16 unk_278;
    u8 unk_27A[8];
    u16 unk_282;
    s8 unk_284;
    u8 unk_285[0x97];
    Game80B80State *unk_31C;
    u8 unk_320[8];
    u8 unk_328;
    u8 unk_329[3];
} Game80B80Object;

void func_150536D0(Game80B80Object *arg0) {
    arg0->field_0 = 0xD;
    arg0->field_E4 = 0;
    arg0->field_E6 = 0;
}
void func_150536E8(void *arg0) {
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) ((f32) (s16) (*(u16 *)((u8 *)arg0 + 0x7A) + 0x4000) * 0.005493164f);
}
void func_1505371C(void *arg0) {
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) ((f32) (s16) (*(u16 *)((u8 *)arg0 + 0x7A) + 0x4000) * 0.005493164f);
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_15053750(u8 *arg0) {
    f32 delta;
    f32 limit;

    delta = *(f32 *)(arg0 + 0x154) - *(f32 *)(arg0 + 0x14C);
    if (delta != 0.0f) {
        limit = *(f32 *)(arg0 + 0x15C);
        if (fabsf(delta) < limit) {
            func_15062BDC(arg0, *(f32 *)(arg0 + 0x154), *(f32 *)(arg0 + 0x150));
        } else {
            func_15062BDC(arg0, *(f32 *)(arg0 + 0x14C) + ((delta < 0.0f) ? -1 : 1) * limit, *(f32 *)(arg0 + 0x150));
        }
    }
    delta = *(f32 *)(arg0 + 0x158) - *(f32 *)(arg0 + 0x150);
    if (delta != 0.0f) {
        limit = *(f32 *)(arg0 + 0x15C);
        if (fabsf(delta) < limit) {
            func_15062BDC(arg0, *(f32 *)(arg0 + 0x14C), *(f32 *)(arg0 + 0x158));
        } else {
            func_15062BDC(arg0, *(f32 *)(arg0 + 0x14C), *(f32 *)(arg0 + 0x150) + ((delta < 0.0f) ? -1 : 1) * limit);
        }
    }
}
/* Call context: func_15060F28: unique active project prototype */
void func_15060F28(u8 *, s32);

void func_15053894(u8 *arg0) {
    if (++arg0[0x7F] >= 0x1F) {
        func_15060F28(arg0, 1);
    }
}
typedef struct Game80B80Track {
    f32 unk_0;
    u8 unk_4[0x2B];
    s8 unk_2F;
    u8 unk_30[0x54];
} Game80B80Track;

s32 func_1508855C(s32);
void func_15087350(s32, s32, f32);
void *func_150883B0(s32, s32, f32 *, s32 *);
s32 func_15104634(f32, f32, f32, f32 *);
s32 func_1505A630(f32, f32, s32);
s32 func_15059B54(void *, u16);
void func_15059C84(void *);
s32 func_100107F8(void *);
s32 func_151EF610(void);
s32 func_10010154(s32, void *, s32, s32, s32);
f32 func_150484A0(f32, f32);
s8 func_1505DDA8(void *, s32, u16, f32);
void func_1505A770(void *);
void func_15058898(void *, f32);
void func_1505B5F8(void *, f32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 func_15081E78(void *, void *, s32);
s32 func_10010894(void *);
void func_15060A30(s32, void *);
void func_15060778(s32, void *, u16, s32, s32, s32, s32);
void func_15174690(u8, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_1505C7D8(void *, s32);
void *func_15083E90(u8);
void func_1505A3A8(f32, void *, f32, f32, u8);
void func_1505D6F0(void *, s32);
void func_1506E6FC(void);
void func_150D7120(void *, u8, s32);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
void func_150D728C(void *, void *, f32 *, u8, s32);
void func_15088780(s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 D_800CC2D0;
#define GAME80B80_OBJECTS (*(Game80B80Object (*)[25])&D_800CC2D0)
extern Game80B80Track *D_800872A0;
extern u16 D_8008FDBC;
extern s32 D_800BE9E4;
extern f32 D_800D239C;
extern f32 D_800D23A0;
extern f32 D_800D23A4;
extern s8 D_800E0C20;
extern u8 D_800E0B94;
extern f32 D_800CC254;
extern f32 D_800CC258;
extern f32 D_800CC25C;
extern s32 D_800CC260;
extern s32 D_800CC268;
extern s32 D_800D1580;
extern u8 D_800C3E78;
extern u8 D_800BE616;
void func_150538CC(Game80B80Object *arg0) {
    s8 done;
    u16 elapsed;
    Game80B80Object *other;
    f32 prevY;
    s32 mode;
    s32 flags;
    s32 hit;
    s32 index;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    f32 maxDist;
    f32 blend;
    s32 dir;
    s32 tracking;
    s32 countdown;
    f32 groundY;
    s32 bit;
    s32 roll;
    f32 range;
    f32 pitch;
    f32 motion[3];
    f32 length;
    f32 inverse;
    s32 result;
    Game80B80Object *owner;
    s32 slot;
    s32 found;

    done = FALSE;
    mode = arg0->unk_278;
    hit = arg0->unk_284;
    flags = 0;

    if (mode == 2 || mode == 0x12) {
        if (arg0->unk_282 != 0) {
            countdown = arg0->unk_282;
            if (D_800BE9E4 < countdown) {
                elapsed = D_800BE9E4;
                arg0->unk_282 -= D_800BE9E4;
            } else {
                arg0->unk_282 = 0;
                arg0->unk_24 = 1.0f;
                elapsed = countdown;
            }
            // RULE-EXCEPTION: empty test, elapsed is set on both arms and never consumed; its read keeps the a0 copy above that the reference retains; without the test scores 200
            if (elapsed != 0) {
            }
        }
    }
    if (mode == 0xD || mode == 0xE) {
        index = func_1508855C((s32)arg0);
        if (index != -1) {
            if (mode == 0xD) {
                // RULE-EXCEPTION: reuse, dist carries the rate: the reference saves it in the home of dist around the call (swc1 $f16,0xCC(sp) at +0xf8); a separate local grows the frame 0xf8->0x100 (score 1962)
                dist = 0.2f;
                dir = 1;
                maxDist = 200.0f;
            } else {
                dist = 0.0f;
                dir = -1;
                maxDist = 30.0f;
            }
            func_15087350(index, 0, dist);
            arg0->unk_328 = 1;
            if (arg0->unk_221 == -1) {
                other = func_150883B0(index, dir, &blend, &tracking);
                if (arg0->unk_124 != 0 && other == &GAME80B80_OBJECTS[arg0->unk_124 - 1]) {
                    other = NULL;
                }
            } else {
                other = &GAME80B80_OBJECTS[arg0->unk_221];
            }
            if (other != NULL && (other->unk_31C->unk_120 != 0 || other->unk_125 > 0)) {
                other = NULL;
                arg0->unk_221 = -1;
            }
            if (other != NULL) {
                dx = other->pos.x - arg0->pos.x;
                dy = other->pos.y - arg0->pos.y;
                dz = other->pos.z - arg0->pos.z;
                dist = dx * dx + dz * dz;
            } else {
                tracking = (D_8008FDBC & 0x40) != 0;
                blend = 0.5f;
            }
            if (arg0->unk_81 < 10) {
                other = NULL;
            }
            if (other == NULL || dist > 1000000.0f || mode == 0xE) {
                dx = D_800D239C - arg0->pos.x;
                dy = D_800D23A0 + 100.0f - arg0->pos.y;
                dz = D_800D23A4 - arg0->pos.z;
                D_800872A0[index].unk_0 += (blend - D_800872A0[index].unk_0) * 0.125f;
                D_800872A0[index].unk_2F = tracking;
            } else {
                arg0->unk_221 = other - GAME80B80_OBJECTS;
            }
            dist = sqrtf(dx * dx + dy * dy + dz * dz);
            if (dist > 1.0f) {
                if (dist < maxDist) {
                    maxDist = dist;
                }
                dist = maxDist / dist;
                dx *= dist;
                dy *= dist;
                dz *= dist;

                arg0->unk_76 = func_1505A630(-dx, dz, 0);
            }
            arg0->pos.x += dx;
            arg0->pos.y += dy;
            arg0->pos.z += dz;
            {
                s32 surface;

                surface = func_15104634(arg0->pos.x, arg0->pos.z, arg0->pos.y + 50.0f, &groundY);
                if (surface > 0) {
                    if (arg0->pos.y < groundY + 50.0f) {
                        arg0->pos.y = groundY + 50.0f;
                    }
                }
            }
            arg0->unk_89 = 1;
            arg0->unk_103 = 1;
            arg0->unk_3C = 0.0f;
        }
        arg0->unk_B2++;
        if (arg0->unk_B2 &= 1) {
            arg0->unk_83++;
        }
        if (D_800E0C20 != 0 || D_800E0B94 != 0) {
            arg0->unk_83 = 1;
            done = TRUE;
        }
        if (arg0->unk_81 < 10) {
            arg0->unk_81++;
        }
    }
    if (arg0->unk_80 < 100) {
        if (arg0->unk_102 != 0) {
            arg0->unk_82 = 40;
        }
        arg0->unk_78 = func_1505A630(GAME80B80_OBJECTS[arg0->unk_126].pos.x - arg0->pos.x,
                              arg0->pos.z - GAME80B80_OBJECTS[arg0->unk_126].pos.z, 0);
        if (((((arg0->unk_78 - arg0->unk_76) >> 8) + arg0->unk_82) & 0xFF) < arg0->unk_82 * 2) {

            pitch = ((GAME80B80_OBJECTS[arg0->unk_126].pos.y + arg0->unk_224) - arg0->pos.y) * 0.18f;
            range = func_1505A72C(&GAME80B80_OBJECTS[arg0->unk_126], arg0);
            func_15059B54(arg0, 0x300);
            if (arg0->unk_102 != 0 && range < arg0->unk_3C * 16.0f) {
                if (pitch > 90.0f) {
                    pitch = 90.0f;
                } else if (pitch < -90.0f) {
                    pitch = -90.0f;
                }
                arg0->unk_20 += (pitch - arg0->unk_20) * 0.18f;
            }
        }
    }
    if (arg0->unk_82 >= 9) {
        arg0->unk_82--;
    }
    if (arg0->unk_103 != 0) {
        func_15059C84(arg0);
    }
    switch (mode) {
    case 2:
    case 12:
    case 18:
        if (arg0->unk_3C != 0.0f) {
            arg0->unk_B8 += 15.0f * D_800BE9E4;
            if (func_100107F8(arg0) == 0) {
                func_10010154((func_151EF610() % 2 + 0x22F) & 0xFFFF, arg0, 0x7530, 500, 1000);
            }
        }
        break;
    case 3:
    case 4:
    case 5:
    case 6:
    case 9:
    case 10:
    case 11:
    case 13:
    case 15:
    case 17:
        arg0->unk_B8 = -func_150484A0(arg0->unk_20, arg0->unk_3C) * 57.295776f;
        switch (mode) {
        case 4:
        case 5:
        case 9:
        case 10:
        case 13:
            if (arg0->unk_A8 < 30) {
                arg0->unk_A8 += D_800BE9E4;
            } else if (func_100107F8(arg0) == 0) {
                func_10010154((func_150ADA20() % 3 + 0x2EE) & 0xFFFF, arg0, 0x7530, 500, 1000);
            }
            break;
        case 3:
        case 6:
        case 11:
        case 17:
            if (func_1505DDA8(arg0, arg0->unk_124, 0x200, 15.0f) != -1 && arg0->unk_A9 == 0) {
                func_10010154(((func_150ADA20() & 3) + 0x43E) & 0xFFFF, arg0, 0x7530, 2000, 2100);
                arg0->unk_A9 = 1;
            }
            break;
        }
        break;
    }
    arg0->unk_104 = 1;
    if (arg0->unk_103 != 0) {
        func_1505A770(arg0);
    }
    D_800CC254 = arg0->pos.x;
    D_800CC258 = arg0->pos.y;
    D_800CC25C = arg0->pos.z;
    prevY = arg0->pos.y;
    func_15058898(arg0, arg0->prevPos.y);
    func_1505B5F8(arg0, arg0->unk_180);
    if (hit != 0) {
        motion[0] = arg0->pos.x - arg0->prevPos.x;
        motion[1] = arg0->pos.y - arg0->prevPos.y;
        motion[2] = arg0->pos.z - arg0->prevPos.z;
        length = motion[0] * motion[0] + motion[1] * motion[1] + motion[2] * motion[2];
        length = sqrtf(length);

        if (length != 0.0f) {
            inverse = 1.0f / length;
        } else {
            inverse = 0.0001f;
        }
        motion[0] *= inverse;
        motion[1] *= inverse;
        motion[2] *= inverse;
        func_15081690(arg0, arg0->prevPos.x, arg0->prevPos.y, arg0->prevPos.z, motion[0], motion[1], motion[2],
                      &arg0->unk_31C->unk_B0, length, 0, 0, 0, -1, 0, 0);
        result = func_15081E78(arg0, &arg0->unk_31C->unk_B0, mode);
        if (result != 0) {
            done = TRUE;
            if (result == 1 && arg0->unk_124 > 0) {
                owner = GAME80B80_OBJECTS + arg0->unk_124 - 1;

                if (owner->unk_31C != NULL && owner->unk_31C->unk_AF != 0) {
                    if (func_10010894(owner) == 0) {
                        func_15060A30(func_150ADA20() % 3 + 0x53B, owner);
                    }
                }
            }
        }
    } else {
        if (arg0->unk_103 != 0 && ((arg0->unk_F4 & 0x18000) || prevY != arg0->pos.y)) {
            if (arg0->unk_3C > 0.0f) {
                flags = 1;
                arg0->unk_3C *= 0.5f;
                if (mode == 0 && arg0->unk_3C > 20.0f && (arg0->unk_F4 & 0x10000)) {
                    roll = func_150ADA20() % 9;
                    func_15060778((roll < 2) ? roll + 0x18 : roll + 0x29, arg0, 0x7530, 0, 500, 1500, 5);
                    func_15174690(D_800C3E78, 0, 0x14, 0, 0x199, 4, 0xAA, 0xFF, 0);
                }
            }
        }
        if (arg0->unk_D0 != 0) {
            found = func_1505C7D8(arg0, D_800C3E78);
            if (found != 0) {
                D_800CC260 = found;
                arg0->unk_89 = 1;
                flags |= 8;
                arg0->unk_3C *= 0.3f;
                if (mode == 0xF) {
                    Game80B80Object *target;

                    target = func_15083E90(6);
                    if (target != NULL) {
                        if (target->unk_104 != 0) {
                            arg0->unk_F8 |= 0x01000000;
                            arg0->unk_83 = 6;

                        }
                        arg0->unk_76 = func_1505A630(target->pos.x - arg0->pos.x, arg0->pos.z - target->pos.z, 0);
                        arg0->unk_20 *= 0.4f;
                    }
                } else {
                    slot = arg0->unk_108 & 0x7F;
                    if (slot < 25) {
                        arg0->unk_76 = func_1505A630(arg0->prevPos.x - GAME80B80_OBJECTS[slot].pos.x,
                                                     GAME80B80_OBJECTS[slot].pos.z - arg0->prevPos.z, 0);
                    }
                    arg0->unk_20 = 35.0f;
                    arg0->unk_24 = 6.0f;
                }
            }
        }
        if (mode == 0xF) {
            func_1505A3A8(0.0f, arg0, 1.0f, 1.0f, 0);
            func_1505D6F0(arg0, D_800C3E78);
            if (D_800CC268 >> 1 != 0) {
                Game80B80Object *leader;

                leader = func_15083E90(6);
                bit = 1 << (leader - GAME80B80_OBJECTS);
                if (D_800CC268 & bit) {

                    D_800D1580 = 0xFF0100A7;
                    func_1506E6FC();
                    if (leader != NULL) {
                        arg0->unk_76 = func_1505A630(arg0->pos.x - leader->pos.x, leader->pos.z - arg0->pos.z, 0);
                    }
                    arg0->unk_20 = 38.0f;
                    arg0->unk_24 = 5.0f;
                    arg0->unk_3C = 40.0f;
                }
            }
        }
        if (arg0->unk_103 != 0 && arg0->unk_28 == 0.0f) {
            flags |= 2;
        }
        if (flags != 0) {
            if (mode == 0x11) {
                arg0->unk_1CA = 0;
            }
            if (D_800BE616 != 0) {
                arg0->unk_1CA = 0;
            }
        }
        arg0->unk_40 = (arg0->unk_76 + 0x4000) * 0.005493164f;
        if (arg0->unk_28 == 0.0f) {
            arg0->unk_7F++;
            if (arg0->unk_232 != 0) {
                arg0->pos.y = arg0->prevPos.y;
                done = TRUE;
            }
        }
    }
    if (arg0->unk_7F >= 31) {
        done = TRUE;
    }
    if (--arg0->unk_83 == 0) {
        done = TRUE;
    }
    if (arg0->unk_1CA == 0) {
        done = TRUE;
    }
    if (done) {
        switch (mode) {
        case 13:
            if (flags & 8) {
                func_150D7120(&arg0->pos, 0xFF, 1);
            } else {
                Vec3f offset;

                offset.x = D_800CC254 - arg0->prevPos.x;
                offset.y = D_800CC258 - arg0->prevPos.y;
                offset.z = D_800CC25C - arg0->prevPos.z;
                if (func_15145128(&offset, &offset, NULL, NULL) != 0) {
                    func_150D728C(NULL, &arg0->pos, &offset, 0xFF, 1);
                }
            }
            func_15088780((s32)arg0);
            break;
        case 14:
            func_15088780((s32)arg0);
            break;
        }
        func_15060F28(arg0, 1);
        return;
    }
    arg0->unk_103 = 1;
}
void func_150548D8(s32 arg0) {

}
s32 func_10010344(s32, void *, u32, s16, s32);
extern s8 D_8008FD8C;
extern u8 D_800CC2D0;

void func_150548E4(u8 *arg0) {
    u8 *other;
    s32 i;
    s32 sfx;

    other = &D_800CC2D0 + (arg0[0x65] - 1) * 0x32C;
    for (i = 0; i < D_8008FD8C; i++) {
        if (((arg0 - &D_800CC2D0) / 0x32C + 1 == (&D_800CC2D0)[i * 0x32C + 0x274]) && (other[0x232] == 1)) {
            *(s32 *)(other + 0x218) = 0;
            if (func_150ADA20() & 1) {
                other[0x232] = 2;
                sfx = 0x1DB;
            } else {
                other[0x232] = 3;
                sfx = 0x1DC;
            }
            func_10010344(sfx & 0xFFFF, other, 0x7D00, 0x1F4, 0x9C4);
        }
    }
}
void func_15054A0C(u8 *arg0) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x2D0);
    if ((temp_v0 != 0) && ((*(f32 *)((u8 *)temp_v0 + 0x18) - 1.0f) <= *(f32 *)((u8 *)temp_v0 + 8))) {
        func_15060F28(arg0, 0);
    }
}
void func_15054A5C(u8 *arg0, void *arg1) {
    *(s8 *)((u8 *)*(void **)((u8 *)arg1 + 0x31C) + 0x11A) = 0;
    func_151027E8(arg1);
    func_15060F28(arg0, 0);
}
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);
s32 func_15083568(u8 *, s32, f32, s32);
void func_150836CC(u8 *, s32);
void func_1507C324(void *, void *);
s32 func_151026BC(void *, s16, u8, u8, u8, s32);
void func_15188810(u8 *, s32, s32);
extern u16 **D_800BE728;

void func_15054A94(u8 *arg0) {
    u8 *anim;
    u8 *other;
    u8 *otherAnim;
    s32 motion;
    s32 attach;
    s32 action;
    s32 hold;
    s32 enter;
    u8 *state;
    s32 index;
    u8 ready;

    anim = *(u8 **)(arg0 + 0x2D0);
    if (anim == NULL || arg0[0x65] == 0) {
        return;
    }
    other = &D_800CC2D0 + (arg0[0x65] - 1) * 0x32C;
    otherAnim = *(u8 **)(other + 0x2D0);
    if (otherAnim == NULL) {
        return;
    }
    if (arg0[4] == 0x41) {
        if (*(u16 *)(other + 0x84) != 0x48 && *(u16 *)(other + 0x84) != 0x4B) {
            func_15060F28(arg0, 0);
            return;
        }
        if (*(u16 *)(arg0 + 0x84) == 0 && *(f32 *)(anim + 8) == 0.0f) {
            func_15188810(arg0, 0x64, 0);
        }
        if (*(u16 *)(arg0 + 0x84) == 0 && *(u16 *)(other + 0x84) == 0x4B) {
            func_1505E650(arg0, 1, 1.0f, 3.0f, 0.0f, 0.0f, 0);
        }
        if (*(u16 *)(arg0 + 0x84) == 1 && *(f32 *)(anim + 0x18) - 1.0f <= *(f32 *)(anim + 8)) {
            func_15060F28(arg0, 0);
        }
        return;
    }
    if (arg0[4] != 0x1D && arg0[4] != 0x6E && arg0[4] != 0x2F) {
        return;
    }
    if (arg0[0x65] == 0 || other[0x65] != 0 || other[0x1CA] == 0) {
        func_15054A5C(arg0, other);
        return;
    }
    state = *(u8 **)(other + 0x31C);
    if (state[0x78] != 0x12 && state[0x78] != 0x18 && state[0x78] != 0x41 && state[0x11A] != 3) {
        func_15054A5C(arg0, other);
        return;
    }
    if (arg0[4] == 0x1D) {
        enter = 0xC4;
        hold = 0xC7;
        action = 0x39;
    } else if (arg0[4] == 0x6E) {
        enter = 0xFB;
        hold = 0xFC;
        action = 0x51;
    } else {
        enter = 0x2C8;
        hold = 0x2C9;
        action = 0x51;
    }
    if (other[0x13C] != 0) {
        func_15054A5C(arg0, other);
        return;
    }
    if (arg0[4] == 0x1D && other[0x104] != 0) {
        func_15054A5C(arg0, other);
        return;
    }
    attach = 1;
    if (hold == *(u16 *)(other + 0x84)) {
        motion = 2;
        if (*(s32 *)(arg0 + 0x2E4) == 0) {
            if (*(f32 *)(otherAnim + 8) >= 6.0f && *(f32 *)(otherAnim + 8) < 11.0f) {
                *(s32 *)(arg0 + 0x2E4) = 1;
                func_15083568(arg0, action, 1.0f, 0);
            }
        } else if (*(f32 *)(otherAnim + 8) >= 11.0f) {
            *(s32 *)(arg0 + 0x2E4) = 0;
            func_150836CC(arg0, action);
        }
    } else {
        if (*(s32 *)(arg0 + 0x2E4) == 1) {
            *(s32 *)(arg0 + 0x2E4) = 0;
            func_150836CC(arg0, action);
        }
        if (enter == *(u16 *)(other + 0x84)) {
            motion = 0;
        } else if (*(u16 *)(other + 0x84) == 0xC6) {
            motion = 3;
        } else {
            motion = 1;
            attach = 0;
        }
    }
    func_1505E650(arg0, motion, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    if (attach) {
        func_1507C324(arg0, other);
    }
    state = *(u8 **)(other + 0x31C);
    if (state[0x78] == 0x12) {
        ready = 1;
    } else {
        ready = state[0x197];
        if (state[0x84] == 0) {
            index = (other - &D_800CC2D0) / 0x32C;
            if (index < 4 && !(*D_800BE728[index] & 0x10)) {
                ready = 0;
            }
        }
    }
    if (*(u16 *)(other + 0x84) == 0x10A && *(s16 *)(otherAnim + 0x3C) <= 0 && ready &&
        (*(u16 *)(state + 0x8A) & 0x2000)) {
        if (*(s32 *)(arg0 + 0x2E8) == 0) {
            func_151026BC(other, -1, 3, 1, 0xFF, 1);
            *(s32 *)(arg0 + 0x2E8) = 1;
        }
    } else if (*(s32 *)(arg0 + 0x2E8) == 1) {
        *(s32 *)(arg0 + 0x2E8) = 0;
        func_151027E8(other);
    }
}
void func_15052F9C(void *, f32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1505327C(u8 *, f32, f32, s32, s32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
s32 func_1505A630(f32, f32, s32);
void func_1508B20C(f32, f32, f32, f32);
s32 func_10010154(s32, void *, s32, s32, s32);
extern u8 D_800BE616, D_800C3E78;
extern s32 D_800CC268, D_800BE9E4;

typedef struct Game80B80Actor {
    u8 unk_0[4];
    u8 kind;
    u8 unk_5[0xF];
    Vec3f pos;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    Vec3f prevPos;
    u8 unk_38[0x4];
    f32 unk_3C;
    f32 unk_40;
    u8 unk_44[0x21];
    u8 unk_65;
    u8 unk_66[0x10];
    u16 unk_76;
    u8 unk_78[0x2];
    u16 yaw;
    u8 unk_7C[0x3];
    u8 unk_7F;
    u8 unk_80[0x3];
    u8 unk_83;
    u16 mode;
    u8 unk_86[0x32];
    f32 unk_B8;
    u8 unk_BC[0x14];
    u8 unk_D0;
    u8 unk_D1[0x33];
    u8 unk_104;
    u8 unk_105[0x13];
    f32 unk_118;
    u8 unk_11C[0x8];
    u8 unk_124;
    u8 unk_125[0x27];
    f32 unk_14C;
    f32 unk_150;
    u8 unk_154[0x2C];
    f32 unk_180;
    s32 unk_184;
    u8 unk_188[0x90];
    s32 unk_218;
    u8 unk_21C[0x16];
    u8 unk_232;
    u8 unk_233[0x29];
    s32 unk_25C;
    u8 unk_260[0x18];
    u16 unk_278;
    u8 unk_27A[0x6A];
    s32 unk_2E4;
    u8 unk_2E8[0x4];
    s32 unk_2EC;
    u8 unk_2F0[0x3C];
} Game80B80Actor;

void func_15054F74(Game80B80Actor *arg0) {
    s32 kind;

    kind = arg0->kind;
    if (kind == 12) {
        if (D_800C3E78 + 1 != ((Game80B80Actor *)&D_800CC2D0)[arg0->unk_124].unk_65) {
            if (arg0->unk_232 == 0x12) {
                func_15052F9C(arg0, 50.0f, 0, 4, 0, 12, 0, 8, 0, 0);
                return;
            }
            if ((D_800CC268 & 1) && (arg0->unk_25C & 0x400)) {
                arg0->unk_124 = 0;
                func_1505327C((u8 *)arg0, 39.0f, 3.0f, 0x12, 0);
            }
        }
    } else if (kind == 0x4B) {
        f32 offsetX;
        f32 offsetY;
        f32 offsetZ;
        s16 target;
        u16 yaw;
        s16 high;
        s16 low;

        func_1505A184(arg0->yaw ^ 0x8000, 500.0f, 0.0f, &offsetX, &offsetZ, &offsetY);
        high = (s16)arg0->pos.x + offsetX;
        low = (s16)arg0->pos.z + offsetZ;
        arg0->unk_2EC = (high << 16) | (u16)low;
        if (arg0->mode != 15) {
            target = func_1505A630(((Game80B80Actor *)&D_800CC2D0)->pos.x - arg0->pos.x, arg0->pos.z - ((Game80B80Actor *)&D_800CC2D0)->pos.z, 0);
        } else {
            target = arg0->yaw - 0x800;
        }
        yaw = arg0->yaw;
        // RULE-EXCEPTION: reuse, target holds the yaw delta; a separate s16 delta grows the frame 0x58->0x60 (score 191)
        target -= yaw;
        target /= 3;
        arg0->yaw = yaw + target;
        arg0->unk_14C = 2.0f;
        arg0->unk_150 = 2.0f;
        arg0->unk_40 = 90.0f;
    } else if (kind == 0x1B || kind == 0x7E) {
        if (arg0->unk_2E4 != 0) {
            if (D_800BE616 != 0) {
                func_1508B20C(arg0->pos.x, arg0->pos.y, arg0->pos.z, 900.0f);
            }
            if (D_800BE9E4 < arg0->unk_2E4) {
                if (arg0->unk_2E4 >= 120 && arg0->unk_2E4 < D_800BE9E4 + 120) {
                    func_10010154(0x3A1, arg0, 0x7D00, 500, 1000);
                }
                arg0->unk_2E4 -= D_800BE9E4;
            } else {
                arg0->unk_232 = 6;
                arg0->unk_218 = 0;
            }
        }
    }
}

void func_15055260(void *arg0, void *arg1, s32 arg2) {
    func_150335C8(arg0, arg1, 0x4D, arg2, 0, 0);
}
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void func_10010630(u16, void *, s32, s32, s32);
void func_10010A3C(s32);
void func_1503192C(void *, s32, s32, s32);
f32 func_150484A0(f32, f32);
void func_15058898(void *, f32);
void func_15059C84(void *);
void func_1505A770(void *);
void func_1505B5F8(void *, f32);
s32 func_1505C7D8(void *, s32);
void func_1506E5FC(void);
s32 func_15081574(s32, f32, f32, void **, s32, s32);
void func_1512D748(void *, s32, s32);
void func_1514AD9C(Vec3f *, s32, s32);
void func_151DCDE0(void *, u8, s32);
extern s32 D_800D1580;

void func_1505528C(Game80B80Actor *arg0) {
    f32 x;
    f32 y;
    f32 z;
    f32 oldY;
    s32 kind;
    f32 floor;
    s32 flags;
    s32 alpha;
    void *target;
    f32 dx;
    f32 dy;
    f32 dist;
    f32 position[3];

    kind = arg0->unk_278;
    flags = 0;
    floor = 0.0f;
    switch (kind) {
    case 0x1F:
        arg0->unk_B8 += arg0->unk_3C * D_800BE9E4;
        if (arg0->unk_2E4 == 1) {
            func_10010344(0x230, arg0, 0x7D00, 0x1F4, 0x9C4);
            arg0->unk_2E4 = 0;
        }
        break;
    case 0x42:
        {
            s32 hit;

            floor = 25.0f;
            if (arg0->unk_24 && (arg0->unk_20 > 0.0f || arg0->unk_28 > floor)) {
                arg0->unk_B8 = -func_150484A0(arg0->unk_20, arg0->unk_3C) * 57.295776f;
            }
            hit = func_15081574((s32)arg0, 40.0f, 10.0f, &target, 0xF, 0x53);
            if (hit != 0) {
                func_15055260(arg0, target, hit - 1);
                func_15060F28((u8 *)arg0, 1);
                return;
            }
        }
        break;
    case 0x4E:
        floor = 25.0f;
        if (arg0->unk_28 > floor) {
            arg0->unk_B8 += D_800BE9E4 * 3;
        }
        break;
    case 0x35:
        arg0->unk_B8 += D_800BE9E4 * 16;
        break;
    case 0x88:
        arg0->unk_B8 = -func_150484A0(arg0->unk_20, arg0->unk_3C) * 57.295776f;
        arg0->unk_D0 = 0x10;
        if (func_1505C7D8(arg0, D_800C3E78) != 0) {
            func_15060F28((u8 *)arg0, 1);
            return;
        }
        break;
    }
    func_15059C84(arg0);
    arg0->unk_104 = 1;
    func_1505A770(arg0);
    x = arg0->pos.x;
    y = arg0->pos.y;
    z = arg0->pos.z;
    func_15058898(arg0, arg0->prevPos.y);
    if (-10000.0f != arg0->unk_118 && arg0->pos.y <= arg0->unk_118 && arg0->unk_118 <= arg0->prevPos.y) {
        arg0->unk_3C *= 0.1f;
        arg0->unk_2E4 = 2;
        arg0->unk_24 = 0.0f;
        arg0->unk_20 = -3.0f;
    } else if (x != arg0->pos.x || y != arg0->pos.y || z != arg0->pos.z) {
        flags = 1;
        if (kind == 0x1F && arg0->unk_2E4 != 2) {
            // RULE-EXCEPTION: value-neutral cast, the reference masks the sound id (andi t3,a0,0xffff at +0x36c); without the cast scores 780
            func_10010344((u16)(func_150ADA20() % 5 + 0x3A4), arg0, 0x7D00, 0x1F4, 0x9C4);
        }
    }
    func_1505B5F8(arg0, arg0->unk_180);
    if (arg0->unk_28 <= floor) {
        arg0->unk_7F++;
        flags |= 2;
        if ((arg0->unk_184 & 0x1F) == 0xE) {
            func_1514AD9C(&arg0->pos, 0xFF, 0);
            func_15060F28((u8 *)arg0, 1);
            return;
        }
        if (kind == 0x42) {
            f32 t;

            D_800D1580 = 0xFF0100B0;
            if (arg0->unk_24) {
                func_1506E5FC();
            }
            arg0->unk_24 = 0.0f;
            // RULE-EXCEPTION: once-used copy, the reference loads pos.y (lwc1 $f2,24(s0) at +0x444) before prevPos.y; t = arg0->pos.y - arg0->prevPos.y scores 657 (555 with oldY left declared)
            oldY = arg0->pos.y;
            t = oldY - arg0->prevPos.y;
            arg0->unk_20 = 0.0f;
            arg0->unk_3C = 0.0f;
            arg0->pos.y = arg0->unk_180 + floor;
            if (t) {
                t = (arg0->pos.y - arg0->prevPos.y) / t;
            } else {
                t = 0.0f;
            }
            arg0->pos.x = arg0->prevPos.x + (arg0->pos.x - arg0->prevPos.x) * t;
            arg0->pos.z = arg0->prevPos.z + (arg0->pos.z - arg0->prevPos.z) * t;
        } else if (arg0->pos.y < arg0->unk_118) {
            arg0->unk_24 = 0.0f;
            arg0->unk_20 = 0.0f;
            arg0->unk_3C = 0.0f;
        } else if (arg0->unk_20 > 5.0f && kind == 0x1F && arg0->unk_2E4 != 2) {
            func_10010344(0x39E, arg0, 0x7D00, 0x1F4, 0x9C4);
            arg0->unk_2E4 = 2;
        }
    }
    arg0->unk_40 = (arg0->unk_76 + 0x4000) * 0.0054931640625f;
    if (flags != 0 && kind == 0x35) {
        func_10010630(0x360, arg0, 0x4E20, 0x1F4, 0x9C4);
        if (arg0->unk_118 < arg0->pos.y) {
            position[0] = arg0->pos.x;
            position[1] = arg0->pos.y + 20.0f;
            position[2] = arg0->pos.z;
            func_151DCDE0(position, 0xFF, 1);
        }
        func_15060F28((u8 *)arg0, 1);
        return;
    }
    if (--arg0->unk_83 == 0 || arg0->unk_7F >= 0x1F) {
        func_15060F28((u8 *)arg0, 1);
        return;
    }
    if (arg0->unk_83 < 10) {
        alpha = arg0->unk_83 * 0xFF / 10;
    } else if (arg0->unk_7F > 20) {
        alpha = (30 - arg0->unk_7F) * 255 / 10;
    } else {
        alpha = 0xFF;
    }
    func_1503192C(arg0, kind, alpha, 0);
    if (kind == 0x1F) {
        dx = D_800DBFF0->unk2F8 - arg0->pos.x;
        dy = D_800DBFF0->unk2FC - arg0->pos.y;
        dist = dx * dx + dy * dy + (D_800DBFF0->unk300 - arg0->pos.z) * (D_800DBFF0->unk300 - arg0->pos.z);
        if (dist < 900.0f) {
            func_1512D748(D_800DBFF0, 8, 0);
            func_10010F88(0x2E1, 0x6D60, 0, 0, 0, (s32)arg0->pos.x, (s32)arg0->pos.y, (s32)arg0->pos.z, 0x1F4, 0x3E8);
            func_10010A3C((s32)arg0);
            func_15060F28((u8 *)arg0, 1);
        }
    }
}

extern u16 D_8009919C[];

void func_15055A2C(s32 arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    s32 snd;
    s32 vol;
    vol = 1000;
    snd = 0x60D;
    if (arg4 == 1) {
        vol = 100;
    } else {
        snd = D_8009919C[func_150ADA20() % 6];
    }
    func_10010F88(snd, 0x7FBC, (s16)(func_150ADA20() % 500), 0, 0, arg1, arg2, arg3, vol, 3000);
}
/* Call context: func_1505E650: unique active project prototype */
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);

void func_15055B0C(u8 *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0) = 0x27;
    func_1505E650(arg0, (s32) *(u16 *)((u8 *)arg0 + 0x84), 0.0, 0.0f, 0.0f, 0.0f, 0);
    *(s16 *)((u8 *)arg0 + 0xE4) = 0;
    *(s16 *)((u8 *)arg0 + 0xE6) = 0;
    *(s16 *)((u8 *)arg0 + 0x21C) = (s16) arg1;
}
/* Call context: func_15060F28: unique active project prototype */
extern u8 D_800BE9A0;
extern s32 D_800BE9E4;

void func_15055B64(u8 *arg0) {
    u16 temp_v0;

    *(f32 *)((u8 *)arg0 + 0x40) = (f32) ((f32) (s16) (*(u16 *)((u8 *)arg0 + 0x7A) + 0x4000) * 0.005493164f);
    *(s32 *)((u8 *)arg0 + 0xF8) = (s32) (*(s32 *)((u8 *)arg0 + 0xF8) | 0x01000000);
    temp_v0 = *(u16 *)((u8 *)arg0 + 0x21C);
    if ((s32) D_800BE9A0 < (s32) temp_v0) {
        *(u16 *)((u8 *)arg0 + 0x21C) = (u16) (temp_v0 - D_800BE9E4);
        return;
    }
    *(u16 *)((u8 *)arg0 + 0x21C) = 0U;
    if (*(s32 *)((u8 *)arg0 + 0x1D4) == 0) {
        func_15060F28(arg0, 1);
    }
}
/* Call context: func_15060F28: unique active project prototype */
extern f32 D_800BE9A4;

void func_15055BF8(u8 *arg0) {
    *(f32 *)((u8 *)arg0 + 0x40) = (f32) ((f32) (s16) (*(u16 *)((u8 *)arg0 + 0x7A) + 0x4000) * 0.005493164f);
    *(s32 *)((u8 *)arg0 + 0xF8) = (s32) (*(s32 *)((u8 *)arg0 + 0xF8) | 0x01000000);
    *(f32 *)((u8 *)arg0 + 0x18) = (f32) (*(f32 *)((u8 *)arg0 + 0x18) - D_800BE9A4);
    if (*(f32 *)((u8 *)arg0 + 0x18) < (*(f32 *)((u8 *)arg0 + 0x180) - 100.0f)) {
        func_15060F28(arg0, 0);
    }
}
void func_1506160C(u8 *, u8, u8, u8, u8);
s32 func_1506E46C(u8 *, s32 *, s32);
void func_15060A30();
void func_1507CD64(u8 *, s32);

void func_15055C88(u8 *arg0) {
    s32 sp2C;

    sp2C = 0x2007E4;
    if (!(*(s32 *)(arg0 + 0x9C) & 0x1000) && func_1506E46C(arg0, &sp2C, 1) != 0) {
        func_15060A30(sp2C, arg0);
    }
    *(s8 *)(*(u8 **)(arg0 + 0x31C) + 0x36) = 0x64;
    func_1506160C(arg0, 2, 0, 6, 0);
    arg0[0x89] = 0xC8;
    arg0[0x83] = 0xC8;
    *(f32 *)(arg0 + 0x1CC) = 70000.0f;
    *(s32 *)arg0 = 0x29;
    *(f32 *)(arg0 + 0x24) = 0.0f;
    *(f32 *)(arg0 + 0x20) = 0.0f;
    *(f32 *)(arg0 + 0x3C) = 0.0f;
    func_1507CD64(arg0, 9);
}
void func_1506D538(void);
extern u8 D_800CC2D0;
extern u16 D_800D18A0;

void func_15055D48(u8 *arg0) {
    f32 scale;

    (*(u8 **)(arg0 + 0x31C))[0x36] += D_800BE9A0;
    if ((*(u8 **)(arg0 + 0x31C))[0x36] >= 0x8D) {
        if ((D_800D18A0 |= (1 << ((arg0 - &D_800CC2D0) / 812))) != 0) {
            arg0[0x125] = 0xFF;
            arg0[0x104] = 0xFF;
            arg0[0x89] = 0xFF;
            *(s32 *)(arg0 + 0xF8) |= 0x200;
            *(s16 *)(arg0 + 0xE4) = 0;
            *(s16 *)(arg0 + 0xE6) = 0;
            arg0[7] = 0;
            arg0[0x1CA] = 0;
            *(s32 *)arg0 = 5;
            *(f32 *)(arg0 + 0x3C) = 0.0f;
            *(f32 *)(arg0 + 0x20) = 0.0f;
            *(f32 *)(arg0 + 0x24) = 0.0f;
            return;
        }
        func_1506D538();
    }
    scale = 0.95f;
    arg0[0x1CA] = 0;
    *(f32 *)(arg0 + 0x14C) *= scale;
    *(f32 *)(arg0 + 0x150) *= scale;
    *(f32 *)(arg0 + 0x3C) *= scale;
}
