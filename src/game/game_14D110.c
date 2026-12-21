#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_14D110.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15120158
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game14D110Model {
    u8 pad0[0x1A2];
    u16 unk_1A2;
} Game14D110Model;

typedef struct Game14D110Pad {
    u16 buttons;
    s8 stickX;
    s8 stickY;
} Game14D110Pad;

typedef struct {
    u8 pad0[0x40];
    f32 angle;
    u8 pad44[0x36];
    u16 unk_7A;
    u8 pad7C[0x104];
    f32 unk_180;
    u8 pad184[0x198];
    struct Game14D110Model *model;
} Game14D110Target;

typedef struct {
    u8 pad0[0x12];
    s16 unk_12;
    u8 pad14[0x11C];
    Vec3f unk_130;
    Vec3f unk_13C;
    Vec3f unk_148;
    u8 pad154[0x18];
    f32 unk_16C;
    f32 unk_170;
    u8 pad174[0x24];
    s8 unk_198;
} Game14D110Player;

typedef struct {
    Vec3f eye;
    f32 unk_0C;
    f32 unk_10;
    f32 unk_14;
    f32 unk_18;
    f32 unk_1C;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 field2C;
    f32 unk_30;
    f32 angle;
    f32 unk_38;
    f32 unk_3C;
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    u8 field4C;
    u8 unk_4D;
    s8 unk_4E;
    u8 pad4F;
    f32 unk_50;
    f32 unk_54;
    f32 unk_58;
    f32 unk_5C;
    f32 unk_60;
    s32 unk_64;
} Game14D110State;

typedef struct {
    u8 pad0[0x34];
    s32 unk_34;
    u8 pad38[0x4C];
    s32 unk_84;
    u8 pad88[0xAC];
    s32 unk_134;
    u8 pad138[4];
    s32 unk_13C;
    u8 pad140[0x4C];
    f32 unk_18C;
    f32 unk_190;
    f32 unk_194;
    f32 unk_198;
    u8 pad19C[0xA0];
    u8 unk_23C;
    u8 unk_23D;
    u8 unk_23E;
    u8 pad23F[0x7D];
    Vec3f unk_2BC;
    u8 pad2C8[0x30];
    Vec3f unk_2F8;
    Vec3f unk_304;
    u8 pad310[0x34];
    f32 unk_344;
    f32 unk_348;
    u8 pad34C[8];
    f32 unk_354;
    u8 pad358[4];
    f32 unk_35C;
    f32 unk_360;
    u8 pad364[8];
    struct Game14D110Pad *pad;
    f32 unk_370;
    f32 unk_374;
    u8 pad378[4];
    f32 unk_37C;
    u8 pad380[0x1C];
    f32 unk_39C;
    u8 pad3A0[0x30];
    Game14D110Target *unk_3D0;
    Game14D110Player *unk_3D4;
    u8 pad3D8[0x10];
    u8 unk_3E8;
    u8 pad3E9[0x207];
    s32 unk_5F0;
    u8 pad5F4[0xC];
    u8 unk_600;
    u8 pad601[3];
    f32 unk_604;
    u8 pad608[0x134];
    s16 unk_73C;
    u8 pad73E[2];
    Game14D110State turn;
    u8 pad7A8[0xC];
    f32 unk_7B4;
    u8 pad7B8[0x18];
    f32 unk_7D0;
    f32 unk_7D4;
    u8 pad7D8[0x72];
    s16 unk_84A;
    u8 unk_84C;
    u8 pad84D[0x67];
    f32 unk_8B4;
    u8 pad8B8[0x74];
    u8 unk_92C;
} Game14D110Camera;

#define CAMERA_KIND_IS_SPECIAL(kind) \
    ((kind) == 9 || (kind) == 0x38 || (kind) == 0x39 || (kind) == 0x37 || (kind) == 0x3B || \
     (kind) == 0x15 || (kind) == 0x26 || (kind) == 0x3A)

void func_15048758(f32 *);
void func_151216F8(void *);
void func_151C9BA0(u8 *, s32);
extern f32 D_800A3380;
extern f32 D_800A3384;
extern f32 D_800A3388;
extern u8 D_800D1940;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_1511FC60(Game14D110Camera *arg0) {
    Game14D110State *turn = &arg0->turn;
    s32 kind;

    kind = arg0->unk_23E;
    arg0->unk_84A = 0x3C;
    // RULE-EXCEPTION: two spellings, the reference tests the loaded unk_23E ($v0) and keeps kind as its copy ($a1, move at 0x1511FC84); kind here scores 355 / 885
    if ((arg0->unk_5F0 & 2) || arg0->unk_23E == 9 || arg0->unk_23E == 0x38 || arg0->unk_23E == 0x39 ||
        arg0->unk_23E == 0x37 || arg0->unk_23E == 0x3B) {
        // RULE-EXCEPTION: dead store, the reference stores 0 and then 1 (0x1511FCB8 sb $zero,0x4D($v1) before 0x1511FCC4 sb $t9,0x4D($v1)); without the if/else the 0x5F0/0x23E test chain at 0x1511FC6C-0x1511FCAC disappears (5380)
        turn->unk_4D = 0;
    } else {
        turn->unk_4D = 1;
    }
    turn->unk_4D = 1;
    arg0->unk_84C = 0;
    if (arg0->unk_34 == 0x40) {
        turn->angle = arg0->unk_37C;
    } else if (turn->unk_4D != 0) {
        if (CAMERA_KIND_IS_SPECIAL(arg0->unk_23E)) {
            turn->angle = (f32)((arg0->unk_3D0->unk_7A - arg0->unk_3D4->unk_12) + 0xC000) * 0.005493164f;
        } else if (D_800D1940 == 0x42 && kind == 0x1A) {
            turn->angle = arg0->unk_3D0->angle;
        } else {
            turn->angle = arg0->unk_3D0->angle - 180.0f;
        }
    } else {
        turn->angle = arg0->unk_37C;
        arg0->unk_84 &= ~0x280;
    }
    if (CAMERA_KIND_IS_SPECIAL(kind)) {
        turn->unk_38 = 0.0f;
        turn->unk_3C = 0.0f;
        func_151C9BA0((u8 *)arg0, kind);
        arg0->unk_84C = 1;
    } else if (kind == 2 || kind == 0x13) {
        turn->unk_38 = 0.0f;
        turn->unk_3C = 0.0f;
    } else if (kind != 0x1C) {
        if (kind == 0x34) {
            turn->unk_38 = 0.0f;
            turn->unk_3C = 0.0f;
        } else if (kind == 0xF) {
            turn->unk_38 = 27.0f;
            turn->unk_3C = 27.0f;
            turn->angle = arg0->unk_3D0->angle + 225.0f;
        } else {
            turn->unk_38 = 0.0f;
            turn->unk_3C = 0.0f;
        }
    }
    func_151216F8(arg0);
    func_15048758(&turn->angle);
    if (turn->field4C != 0) {
        turn->unk_38 = turn->unk_50;
        turn->unk_3C = turn->unk_50;
        turn->unk_44 = turn->unk_58;
        turn->angle += turn->unk_54;
    }
    turn->unk_20 = arg0->unk_37C;
    turn->field2C = arg0->unk_134;
    if (arg0->unk_92C != 0) {
        turn->unk_24 = sqrtf((arg0->unk_2BC.x - arg0->unk_2F8.x) * (arg0->unk_2BC.x - arg0->unk_2F8.x) +
                             (arg0->unk_2BC.z - arg0->unk_2F8.z) * (arg0->unk_2BC.z - arg0->unk_2F8.z));
        turn->unk_28 = arg0->unk_344;
        turn->unk_30 = arg0->unk_354;
    } else {
        turn->unk_24 = arg0->unk_374;
        turn->unk_28 = arg0->unk_348;
        turn->unk_30 = arg0->unk_354;
    }
    arg0->unk_35C = arg0->unk_2BC.y;
    arg0->unk_354 = arg0->unk_2BC.y;
    turn->unk_44 = 110.0f;
    arg0->unk_348 = 30.0f;
    arg0->unk_3D4->unk_16C = turn->angle;
    if (kind == 0 || kind == 0xC || CAMERA_KIND_IS_SPECIAL(kind)) {
        arg0->unk_348 += 30.0f;
    }
    turn->unk_64 = 0;
    arg0->unk_73C = 1;
    if (arg0->unk_23C != 0) {
        turn->angle = arg0->unk_3D0->angle - 180.0f;
        arg0->unk_37C = turn->angle;
        arg0->unk_39C = arg0->unk_37C * D_800A3380;
        arg0->unk_194 = arg0->unk_198;
        arg0->unk_18C = arg0->unk_190;
    }
    if (turn->unk_44 < arg0->unk_370) {
        turn->unk_48 = turn->unk_44 * D_800A3384;
        turn->unk_4E = -1;
    } else {
        turn->unk_48 = turn->unk_44 * D_800A3388;
        turn->unk_4E = 1;
    }
    if (kind == 0xA || kind == 2 || kind == 0x12 || kind == 3 || kind == 0x34) {
        turn->unk_48 = arg0->unk_374;
        turn->unk_4E = -1;
    }
    arg0->unk_84 &= ~0x280;
    arg0->unk_374 = turn->unk_44;
}

void func_15048758(f32 *);
f32 func_15048A70(f32, f32);
void func_150491EC(void *, void *, void *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_15049688(f32 *, f32, f32 *, f32, f32, f32);
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151218C4(void *);
void func_15123A54(void *);
void func_15125594(void *);
void func_1512E140(void *);
void func_151C9ED4(void *);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
extern u8 D_800BE616;
extern s32 D_800BE9E4;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15120158 CURRENT (19616) */
void func_15120158(Game14D110Camera *arg0) {
    Game14D110State *turn = &arg0->turn;
    f32 floor;
    f32 distance;
    s32 kind;
    s32 aim;
    s32 state;
    s32 reach;
    s32 outside;
    f32 cosine;
    f32 lift;
    f32 offset;
    f32 rate;
    f32 limit;
    f32 delta;
    s32 mask;
    f32 sideZ;
    f32 pitch;
    f32 sideX;
    f32 radius;

    kind = arg0->unk_23E;
    aim = D_800D1940 == 0x42 && kind == 0x1A;
    func_1510E7A4(0, 0, &floor, (s32)&arg0->unk_360, 0, 0, arg0->unk_2F8.x, arg0->unk_2F8.y, arg0->unk_2F8.z,
                  arg0->unk_2F8.y, 0, 0, -10000.0f, arg0->unk_2F8.y);
    arg0->unk_3D4->unk_198 = arg0->unk_73C;
    arg0->unk_370 = sqrtf((arg0->unk_2F8.x - arg0->unk_2BC.x) * (arg0->unk_2F8.x - arg0->unk_2BC.x) +
                          (arg0->unk_2F8.z - arg0->unk_2BC.z) * (arg0->unk_2F8.z - arg0->unk_2BC.z));
    if (arg0->unk_23C != 0) {
        turn->unk_30 = floor;

    }
    if (kind != 0x2A && arg0->unk_73C != 3) {
        if (kind == 0xD) {
            arg0->unk_190 = 100.0f;
        } else if (kind == 3) {
            turn->unk_38 = 15.0f;
            arg0->unk_198 = 0.0f;
            turn->unk_44 = 350.0f;
            if (arg0->unk_600 != 0) {
                turn->unk_3C *= arg0->unk_604 * 0.0028571428f;
                if (turn->unk_3C < 0.0f) {
                    turn->unk_3C = 0.0f;
                } else {
                    turn->unk_3C = turn->unk_3C;
                }
            }
        } else if (aim) {
            arg0->unk_190 = 18.0f;
            arg0->unk_198 = 60.0f;
            turn->unk_44 = 250.0f;
            turn->angle = arg0->unk_3D0->angle;
        } else if (kind == 0x1A) {
            arg0->unk_190 = 35.0f;
            arg0->unk_198 = 100.0f;
            turn->unk_44 = 250.0f;
        } else {
            arg0->unk_190 = 20.0f;
            arg0->unk_198 = 0.0f;
            func_151216F8(arg0);
        }
    }
    arg0->unk_354 = arg0->unk_35C = arg0->unk_2BC.y;
    func_1506160C((u8 *)arg0->unk_3D0, 2, 0xFF, 0x20, arg0->unk_23D);
    distance = turn->unk_44;
    state = arg0->unk_73C;
    switch (state) {
    case 1:
        if (arg0->unk_84A != 0) {
            arg0->unk_84A -= D_800BE9E4;
            if (arg0->unk_84A <= 0) {
                arg0->unk_3D4->unk_198 = 1;
                arg0->unk_73C = 2;
                turn->angle = arg0->unk_37C;
                return;
            }
        }
        arg0->unk_134 = 1;
        reach = func_15047C00(turn->unk_3C * 0.017453292f) * distance;
        cosine = func_15047D60(turn->unk_3C * 0.017453292f);
        arg0->unk_374 = reach;
        arg0->unk_348 = (s32)(cosine * distance);
        if (arg0->unk_23C != 0) {
            if (aim) {
                turn->angle = arg0->unk_3D0->angle;
            } else {
                turn->angle = arg0->unk_3D0->angle - 180.0f;
            }
            arg0->unk_37C = turn->angle;
            arg0->unk_194 = arg0->unk_198;
            arg0->unk_18C = arg0->unk_190;
            arg0->unk_39C = arg0->unk_37C * 0.017453292f;
        }
        if (turn->unk_4D != 0) {
            if (fabsf(func_15048A70(arg0->unk_37C, turn->angle)) < 0.01f) {
            }
        } else {
            arg0->unk_3D4->unk_198 = 1;
            arg0->unk_73C = 2;
            break;
        }
        if (turn->unk_4E == -1) {
            outside = 0;
            if (arg0->unk_370 < turn->unk_48) {
                outside = 1;
            }
        } else {
            outside = 0;
            if (turn->unk_48 < arg0->unk_370) {
                outside = 1;
            }
        }
        if (outside || turn->field4C != 0) {
            if (arg0->unk_600 != 0) {
                func_15049688(&arg0->unk_37C, turn->angle, &turn->unk_18, 10.0f, 18.0f, arg0->unk_7B4);
            } else {
                func_15049688(&arg0->unk_37C, turn->angle, &turn->unk_18, 5.0f, 9.0f, arg0->unk_7B4);
            }
            func_150495B0(&arg0->unk_194, arg0->unk_198, &arg0->unk_7D0, 5.0f, 9.0f, arg0->unk_7B4);
            func_150495B0(&arg0->unk_18C, arg0->unk_190, &arg0->unk_7D4, 5.0f, 9.0f, arg0->unk_7B4);
            arg0->unk_39C = arg0->unk_37C * 0.017453292f;
        }
        break;
    case 2:
        if (kind != 0) {
            rate = 0.0128f;
        } else {
            rate = 0.025f;
        }
        if (arg0->unk_23C != 0) {
            if (aim) {
                turn->angle = arg0->unk_3D0->angle;
            } else {
                turn->angle = arg0->unk_3D0->angle - 180.0f;
            }
            arg0->unk_37C = turn->angle;
            arg0->unk_194 = arg0->unk_198;
            arg0->unk_18C = arg0->unk_190;
            arg0->unk_39C = arg0->unk_37C * 0.017453292f;
        }
        if (CAMERA_KIND_IS_SPECIAL(kind)) {
            if (arg0->unk_84C == 0) {
                func_151C9BA0((u8 *)arg0, kind);
                arg0->unk_84C = 1;
            }
        } else if (arg0->unk_84C != 0) {
            func_151C9ED4(arg0);
            arg0->unk_84C = 0;
        }
        if (kind != 0xD) {
            if (turn->unk_4D == 0) {
                if (arg0->unk_3E8 != 0) {
                    turn->unk_64 = 0;
                } else {
                    if (turn->unk_64 == 0) {
                        s32 dir;

                        if (arg0->pad->stickX > 0) {
                            dir = 1;
                        } else if (arg0->pad->stickX < 0) {
                            dir = 2;
                        } else {
                            dir = 0;
                        }
                        turn->unk_64 |= dir;
                    }
                    arg0->unk_2F8 = arg0->unk_304;
                    mask = turn->unk_64;
                    if (mask & 1) {
                        if (arg0->pad->stickX > 0) {
                            arg0->pad->stickX = 0;
                        }
                    } else if (mask & 2) {
                        if (arg0->pad->stickX < 0) {
                            arg0->pad->stickX = 0;
                        }
                    }
                }
            }
            if (CAMERA_KIND_IS_SPECIAL(kind)) {
                turn->angle = (f32)((arg0->unk_3D0->unk_7A - arg0->unk_3D4->unk_12) + 0xC000) * 0.005493164f;
            } else if (aim) {
                turn->angle = arg0->unk_3D0->angle;
            } else if (kind != 0xF) {
                if (arg0->unk_5F0 & 2) {
                    turn->angle = (((f32)arg0->unk_3D0->unk_7A - arg0->unk_3D4->unk_12 * 0.35f) + 49152.0f) * 0.005493164f;
                } else {
                    if (kind == 0x34) {
                        turn->angle -= arg0->pad->stickX * rate * D_800BE9E4;
                    }
                    turn->angle -= arg0->pad->stickX * rate * D_800BE9E4;
                }
            }
            if (kind != 3 && kind != 0x1A && !aim && kind != 0xF) {
                turn->unk_38 += arg0->pad->stickY * rate * D_800BE9E4;
            }
            if (kind == 0x38) {
                if (arg0->pad->buttons & 0x2000) {
                    offset = arg0->unk_8B4 - (arg0->unk_3D0->model->unk_1A2 >> 8) * 1.0986328f;
                } else {
                    offset = 0.0f;
                }
                turn->unk_38 += offset;
                arg0->unk_8B4 = (arg0->unk_3D0->model->unk_1A2 >> 8) * 1.0986328f;
            }
            func_15048758(&turn->angle);
            if (kind == 0x34) {
                limit = -5.0f;
                pitch = turn->unk_38;
                if (pitch < -5.0f) {
                } else if (pitch > 15.0f) {
                    limit = 15.0f;
                } else {
                    limit = pitch;
                }
            } else if (kind == 0x12) {
                limit = -40.0f;
                pitch = turn->unk_38;
                if (pitch < -40.0f) {
                } else if (pitch > 15.0f) {
                    limit = 15.0f;
                } else {
                    limit = pitch;
                }
            } else if (kind == 2 || kind == 0xA || kind == 0x13) {
                limit = -37.0f;
                pitch = turn->unk_38;
                if (pitch < -37.0f) {
                } else if (pitch > 30.0f) {
                    limit = 30.0f;
                } else {
                    limit = pitch;
                }
            } else {
                limit = -45.0f;
                pitch = turn->unk_38;
                if (pitch < -45.0f) {
                } else if (pitch > 80.0f) {
                    limit = 80.0f;
                } else {
                    limit = pitch;
                }
            }
            turn->unk_38 = limit;
            if (D_800BE616 == 0 && CAMERA_KIND_IS_SPECIAL(kind)) {
                if (turn->unk_38 < -20.0f) {
                    turn->unk_38 = -20.0f;
                } else {
                    turn->unk_38 = turn->unk_38;
                }
            }
            if (arg0->unk_23C != 0) {
                arg0->unk_37C = turn->angle;
                turn->unk_3C = turn->unk_38;
                arg0->unk_194 = arg0->unk_198;
                arg0->unk_18C = arg0->unk_190;
            } else if (kind != 0 || aim) {
                func_15049688(&arg0->unk_37C, turn->angle, &turn->unk_18, 3.91f, 8.21f, arg0->unk_7B4);
                func_15049688(&turn->unk_3C, turn->unk_38, &turn->unk_1C, 3.91f, 8.21f, arg0->unk_7B4);
                func_150495B0(&arg0->unk_194, arg0->unk_198, &arg0->unk_7D0, 3.91f, 8.21f, arg0->unk_7B4);
                func_150495B0(&arg0->unk_18C, arg0->unk_190, &arg0->unk_7D4, 3.91f, 8.21f, arg0->unk_7B4);
            } else {
                func_15049688(&arg0->unk_37C, turn->angle, &turn->unk_18, 4.3f, 7.3f, arg0->unk_7B4);
                func_15049688(&turn->unk_3C, turn->unk_38, &turn->unk_1C, 4.3f, 7.3f, arg0->unk_7B4);
            }
        }
        arg0->unk_3D4->unk_16C = arg0->unk_37C;
        arg0->unk_3D4->unk_170 = turn->unk_3C;
        arg0->unk_3D4->unk_148 = arg0->unk_2BC;
        arg0->unk_3D4->unk_13C = arg0->unk_2F8;
        while (arg0->unk_3D4->unk_170 > 180.0f) {
            arg0->unk_3D4->unk_170 -= 360.0f;
        }
        while (arg0->unk_3D4->unk_170 < -180.0f) {
            arg0->unk_3D4->unk_170 += 360.0f;
        }
        lift = func_15047C00(turn->unk_3C * 0.017453292f) * distance;
        cosine = func_15047D60(turn->unk_3C * 0.017453292f);
        arg0->unk_374 = lift;
        arg0->unk_348 = cosine * distance;
        turn->eye.x = func_15047D60(arg0->unk_37C * 0.017453292f + 3.1415927f) * distance + arg0->unk_2BC.x;
        turn->eye.y = func_15047D60(turn->unk_3C * 0.017453292f + 3.1415927f) * distance + arg0->unk_2BC.y;
        turn->eye.z = func_15047C00(arg0->unk_37C * 0.017453292f + 3.1415927f) * distance + arg0->unk_2BC.z;
        if (turn->unk_3C >= 180.0f) {
            turn->unk_40 = turn->unk_3C - 360.0f;
        } else {
            turn->unk_40 = turn->unk_3C;
        }
        func_151218C4(arg0);
        break;
    case 3:
        delta = fabsf(func_15048A70(arg0->unk_37C, turn->unk_20));
        arg0->unk_134 = arg0->unk_13C;
        if (arg0->unk_84A != 0) {
            arg0->unk_84A -= D_800BE9E4;
            if (arg0->unk_84A <= 0) {
                arg0->unk_3D4->unk_198 = 0;
                arg0->unk_73C = 0;
                return;
            }
        }
        if ((arg0->unk_84 & 0x200000) || CAMERA_KIND_IS_SPECIAL(arg0->unk_23E)) {
            turn->unk_4D = 0;
        }
        if (turn->unk_4D == 0 || delta < 45.0f) {
            arg0->unk_374 = turn->unk_24;
            arg0->unk_348 = turn->unk_28;
            if ((arg0->unk_5F0 & 0x40) || arg0->unk_360 != 0.0f) {
                arg0->unk_354 = arg0->unk_35C = turn->unk_30;
            } else {
                arg0->unk_354 = arg0->unk_35C = arg0->unk_3D0->unk_180;
            }
        }
        if (turn->unk_4D == 0 || delta < 0.05f) {
            arg0->unk_3D4->unk_198 = 0;
            arg0->unk_73C = 0;
        } else {
            func_15049688(&arg0->unk_37C, turn->unk_20, &turn->unk_18, 5.0f, 9.0f, arg0->unk_7B4);
        }
    }
    arg0->unk_39C = arg0->unk_37C * 0.017453292f;
    if ((kind == 2 || kind == 0x13 || kind == 0x12 || kind == 0xA || kind == 0x34) && kind != 0xD) {
        if (arg0->unk_5F0 & 2) {
            radius = turn->angle * -3.0f;
        } else {
            radius = -35.0f;
        }
        sideX = func_15047D60(arg0->unk_39C - 1.5707964f) * radius;
        sideZ = func_15047C00(arg0->unk_39C - 1.5707964f) * radius;
        if (arg0->unk_23C != 0) {
            turn->unk_0C = sideX;
            turn->unk_14 = sideZ;
            turn->unk_5C = 0.0f;
        } else {
            func_150495B0(&turn->unk_0C, sideX, &turn->unk_5C, 4.0f, 9.0f, arg0->unk_7B4);
            func_150495B0(&turn->unk_14, sideZ, &turn->unk_60, 4.0f, 9.0f, arg0->unk_7B4);
        }
    } else {
        func_150495B0(&turn->unk_0C, 0.0f, &turn->unk_5C, 4.0f, 9.0f, arg0->unk_7B4);
        func_150495B0(&turn->unk_14, 0.0f, &turn->unk_60, 4.0f, 9.0f, arg0->unk_7B4);
    }
    arg0->unk_3D4->unk_148.x += turn->unk_0C;
    arg0->unk_3D4->unk_148.z += turn->unk_14;
    arg0->unk_3D4->unk_13C.x += turn->unk_0C;
    arg0->unk_3D4->unk_13C.z += turn->unk_14;
    func_150491EC(&arg0->unk_3D4->unk_13C, &arg0->unk_3D4->unk_148, &arg0->unk_3D4->unk_130);
    func_15123A54(arg0);
    func_1512E140(arg0);
    func_15125594(arg0);
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15120158 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_14D110/func_15120158.s")

typedef struct {
    u8 pad0[0x78];
    u8 kind;
    u8 pad79[0x9B];
    s16 height;
    u8 pad116[0x1A];
    Vec3f direction, origin, destination;
    u8 pad154[0x18];
    f32 pitch, yaw;
    u8 pad174[0x24];
    u8 active;
} Game14D110Aim;

typedef struct {
    u8 pad0[0x14];
    Vec3f position;
    u8 pad20[0x10];
    f32 groundY;
    u8 pad34[0xC];
    f32 angle;
    u8 pad44[0x2D8];
    Game14D110Aim *aim;
} Game14D110Actor;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
extern f32 D_800A3408, D_800A340C, D_800A3410, D_800A3414, D_800A3418;

void func_15121490(Game14D110Actor *arg0, u16 *arg1) {
    Game14D110Aim *aim;
    s32 kind;
    Vec3f destination;
    Vec3f origin;
    f32 angle;
    Vec3f direction;
    f32 intermediate;

    arg0->aim->active = 0;
    if (*arg1 & 0x10) {
        kind = arg0->aim->kind;
        if (kind == 9 || kind == 0x38 || kind == 0x39 || kind == 0x37 ||
            kind == 0x3B || kind == 0x15 || kind == 0x26 || kind == 0x3A) {
            aim = arg0->aim;
            angle = (arg0->angle - 90.0f) * D_800A3408;
            destination.x = arg0->position.x;
            destination.y = arg0->position.y + (f32)aim->height * 0.75f;
            destination.z = arg0->position.z;
            origin = destination;
            destination.x = func_15047D60(angle) * 100.0f + origin.x;
            destination.y = origin.y;
            destination.z = func_15047C00(angle) * 100.0f + origin.z;
            origin.y += arg0->position.y - arg0->groundY;
            aim->origin = origin;
            aim->destination = destination;
            aim->active = 1;
            direction.x = 1.0f;
            intermediate = func_15047C00(aim->yaw * D_800A340C) * direction.x;
            direction.y = func_15047D60(aim->yaw * D_800A3410) * direction.x;
            direction.x = intermediate;
            intermediate = func_15047C00(aim->pitch * D_800A3414) * direction.x;
            direction.z = func_15047D60(aim->pitch * D_800A3418) * direction.x;
            direction.x = intermediate;
            aim->direction = direction;
        }
    }
}
extern s32 D_800BE9F0;

void func_151216F8(void *arg0) {
    s32 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 0x23E);
    if (temp_v0 != 0) {
        if (temp_v0 == 0x34) {
            *(f32 *)((u8 *)arg0 + 0x190) = 80.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 350.0f;
            return;
        }
        if ((temp_v0 == 0x3B) && ((D_800BE9F0 == 0x41) || (D_800BE9F0 == 0x3C))) {
            *(f32 *)((u8 *)arg0 + 0x190) = -12.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = -28.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 106.0f;
            return;
        }
        if ((temp_v0 == 2) || (temp_v0 == 0xA) || (temp_v0 == 0x13)) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(s32 *)((u8 *)arg0 + 0x84) = (s32) (*(s32 *)((u8 *)arg0 + 0x84) | 0x80);
            *(f32 *)((u8 *)arg0 + 0x784) = 135.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if ((temp_v0 == 0x12) && (D_800BE9F0 == 0x3C)) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 180.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0xF) {
            *(f32 *)((u8 *)arg0 + 0x190) = 10.0f;
            *(f32 *)((u8 *)arg0 + 0x784) = 480.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0x38) {
            *(f32 *)((u8 *)arg0 + 0x784) = 110.0f;
            *(f32 *)((u8 *)arg0 + 0x190) = 5.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        if (temp_v0 == 0x15) {
            *(f32 *)((u8 *)arg0 + 0x784) = 110.0f;
            *(f32 *)((u8 *)arg0 + 0x190) = 25.0f;
            *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
            return;
        }
        *(f32 *)((u8 *)arg0 + 0x190) = 5.0f;
        *(f32 *)((u8 *)arg0 + 0x784) = 75.0f;
        *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
        return;
    }
    *(f32 *)((u8 *)arg0 + 0x784) = 90.0f;
    *(f32 *)((u8 *)arg0 + 0x190) = 25.0f;
    *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
}
void func_1506160C(u8 *, u8, u8, u8, u8);
void func_151C9ED4(void *);

void func_151218C4(void *arg0) {
    Game14D110State *temp_v0 = (Game14D110State *)((u8 *)arg0 + 0x740);

    if (**(u16 **)((u8 *)arg0 + 0x36C) & 0x10) {
        return;
    }
    if (*(s32 *)((u8 *)arg0 + 0x34) == 0x40) {
        if (*(s32 *)((u8 *)arg0 + 0x6FC) == 0xF) {
            *(f32 *)((u8 *)arg0 + 0x898) = 0.0f;
            *(f32 *)((u8 *)arg0 + 0x89C) = 0.0f;
        }
        *(s8 *)(*(u8 **)((u8 *)arg0 + 0x3D4) + 0x198) = 0;
        *(s16 *)((u8 *)arg0 + 0x73C) = 0;
        *(s16 *)((u8 *)arg0 + 0x84A) = 0x3C;
    } else {
        *(s16 *)((u8 *)arg0 + 0x84A) = 0x3C;
        *(s16 *)((u8 *)arg0 + 0x73C) = 3;
    }
    *(f32 *)((u8 *)arg0 + 0x374) = 200.0f;
    *(f32 *)((u8 *)arg0 + 0x348) = 100.0f;
    *(s32 *)((u8 *)arg0 + 0x134) = (s32)temp_v0->field2C;
    temp_v0->field4C = 0;
    *(f32 *)((u8 *)arg0 + 0x190) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x99C) = 0.0f;
    *(f32 *)((u8 *)arg0 + 0x198) = 0.0f;
    func_1506160C(*(u8 **)((u8 *)arg0 + 0x3D0), 2, 0xFF, 0x20,
                  *(u8 *)((u8 *)arg0 + 0x23D));
    if (*(u8 *)((u8 *)arg0 + 0x84C) != 0) {
        func_151C9ED4(arg0);
        *(u8 *)((u8 *)arg0 + 0x84C) = 0;
    }
}
