#include "types.h"
#include "game_functions.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_156160.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct Game156160State {
    u8 pad0[0x23D];
    u8 field_23D;
} Game156160State;

typedef struct Game156160Record {
    u8 pad0[2];
    s16 field_2;
    f32 field_4;
    f32 field_8;
    u8 padC[0x18];
} Game156160Record;

extern s16 D_80089550;
extern f32 D_800A3610;
extern Game156160Record D_800DC028[];

typedef struct Game156160Actor {
    u8 unk_0[0x40];
    f32 unk_40;
    u8 unk_44[0x34];
    u8 unk_78;
    u8 unk_79[0xB];
    u16 unk_84;
    u8 unk_86[0x111];
    u8 unk_197;
    u8 unk_198;
} Game156160Actor;

typedef struct Game156160Camera {
    u8 unk_0[0x2C];
    s32 flags;
    u8 unk_30[0x16C];
    f32 unk_19C;
    f32 unk_1A0;
    f32 unk_1A4;
    f32 unk_1A8;
    u8 unk_1AC[0x90];
    u8 unk_23C;
    u8 unk_23D;
    u8 unk_23E;
    u8 unk_23F[0x65];
    Vec3f unk_2A4;
    u8 unk_2B0[0xC];
    Vec3f unk_2BC;
    Vec3f unk_2C8;
    u8 unk_2D4[0xC];
    Vec3f unk_2E0;
    Vec3f unk_2EC;
    Vec3f unk_2F8;
    Vec3f unk_304;
    u8 unk_310[0x50];
    f32 unk_360;
    f32 unk_364;
    u8 unk_368[2];
    u16 unk_36A;
    u16 *unk_36C;
    u8 unk_370[0xC];
    f32 unk_37C;
    f32 unk_380;
    u8 unk_384[8];
    f32 unk_38C;
    u8 unk_390[0xC];
    f32 unk_39C;
    f32 unk_3A0;
    f32 unk_3A4;
    f32 unk_3A8;
    u8 unk_3AC[0x24];
    Game156160Actor *unk_3D0;
    Game156160Actor *unk_3D4;
    u8 unk_3D8[0x210];
    f32 unk_5E8;
    f32 unk_5EC;
    s32 unk_5F0;
    u8 unk_5F4[4];
    s16 unk_5F8;
    u8 unk_5FA[2];
    s16 unk_5FC;
    u8 unk_5FE[0x42];
    s32 unk_640;
    s32 unk_644;
    s32 unk_648;
    u8 unk_64C[0x24];
    f32 unk_670;
    f32 unk_674;
    f32 unk_678;
    u8 unk_67C[0x50];
    s16 unk_6CC;
    u8 unk_6CE[0x2E];
    s32 unk_6FC;
    s16 unk_700;
    u8 unk_702[2];
    s32 unk_704;
    u8 unk_708[4];
    s16 unk_70C;
    s16 unk_70E;
    s16 unk_710;
    s16 unk_712;
    s16 unk_714;
    s16 unk_716;
    s32 unk_718;
    s32 unk_71C;
    f32 unk_720;
    f32 unk_724;
    f32 unk_728;
    f32 unk_72C;
    u8 unk_730[4];
    s32 unk_734;
    s32 unk_738;
    s16 unk_73C;
    u8 unk_73E[0x36];
    f32 unk_774;
    u8 unk_778[0x7C];
    s16 unk_7F4;
    u8 unk_7F6[0x2A];
    f32 unk_820;
    u8 unk_824[0x10];
    u16 unk_834;
    u8 unk_836[0x16];
    u8 unk_84C;
    u8 unk_84D[0xA0];
    u8 unk_8ED;
    u8 unk_8EE[0xB2];
} Game156160Camera;

typedef struct Game156160Point {
    s16 unk_0;
    s16 unk_2;
    s16 unk_4;
    s16 unk_6;
    s16 unk_8;
    s16 unk_A;
    u8 unk_C[0xB];
    u8 unk_17;
    s32 unk_18;
    s32 unk_1C;
    s32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
} Game156160Point;

typedef struct Game156160Shot {
    s32 mode;
    s32 unk_4;
    f32 unk_8;
    u8 unk_C[8];
    Vec3f position;
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
} Game156160Shot;

typedef struct Game156160Setting {
    f32 unk_0;
    u8 unk_4[8];
    f32 unk_C;
    s32 unk_10;
} Game156160Setting;

typedef struct Game156160Command {
    s32 type;
    union {
        s32 index;
        Game156160Point *point;
        Game156160Shot *shot;
        Game156160Setting *setting;
    } data;
} Game156160Command;

s32 func_1509BE40(s32, s32, s32, ...);
void func_1512D560(void *, s32, void *);
void *func_1512D604(u8 *);
s32 func_1512D6B0(void *);
void func_1512D6F0(void *);
void func_151C9ED4(void *);
void func_151C9BA0(u8 *, s32);
void func_15127EB8(void *);
void func_15126138(u8 *);
void func_1512E8E0(void *);
void func_150A09D0(s32);
void func_150A11C4(void *);
void func_151287E0(void *, f32 *, f32 *);
void func_151283B8(void *);
void func_15127FEC(void *, void *, void *);
f32 func_15047C00(f32);
f32 func_15047D60(f32);
f32 func_15048A70(f32, f32);
void func_1510B128(s32, f32, f32, f32, f32);
void func_1501B320(s32);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151236D0(u8 *);

/* This unit's complete .data section, 0x80089520-0x80089552 plus end-of-object
 * padding to 0x80089560. game_32740 also writes D_80089520, D_80089524,
 * D_80089534 and D_80089550, and game_C3E20 reads D_80089520.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80089520 = 0;
s32 D_80089524[] = { 0, 0, 0, 0 };
s32 D_80089534[] = { 0, 0, 0, 0 };
Vec3f D_80089544 = { 0.0f, 0.0f, -400.0f };
s16 D_80089550 = 0;
extern u16 D_800BE710[];
extern u16 **D_800BE728;
extern s32 D_800BE9E4;
extern u8 D_800BEAC0;
extern u8 D_800C35EA[];
extern f32 D_800C3648;
extern u8 D_800C3672;
extern void *D_800C3678;
extern void *D_800C367C;
extern u8 D_800CC2D0[][0x32C];
extern f32 D_800D2DB0;
extern Game156160Point *D_800D3098;
extern Game156160Camera *D_800DBFF0;
extern u8 D_800DBFF4;
extern Game156160Camera *D_800DC010;

void func_15128CB0(Game156160Camera *camera) {
    Game156160Command *command;

    camera->unk_6CC = 0;
    if (camera->unk_734 != 0 && func_1512D6B0(camera) != 0) {
        if (func_1509BE40(1, camera->unk_734, 6, 0x9000) != 0 && camera->unk_738 != 0) {
            func_1512D560(camera, 1, &D_800D3098[camera->unk_734 & 0xFFF]);
            camera->unk_700 = camera->unk_734 & 0xFFF;
        } else {
            camera->unk_734 = 0;
            camera->unk_738 = 0;
        }
    }
    if (func_1512D6B0(camera) != 0) {
        if (camera->flags & 1) {
            func_151239CC(camera, 0xC);
        }
    } else {
        while (func_1512D6B0(camera) == 0) {
            command = func_1512D604((u8 *)camera);
            switch (command->type) {
            case 5:
                camera->unk_23E = camera->unk_3D4->unk_78;
                if (camera->unk_23E == 0) {
                    func_151239CC(camera, 1);
                    camera->unk_3D4->unk_198 = 0;
                    camera->unk_3D4->unk_197 = 0;
                    camera->unk_5F8 = 1;
                    camera->unk_5FC = 2;
                    camera->unk_3D4->unk_198 = 0;
                    camera->unk_73C = 0;
                    func_15127EB8(camera);
                    D_80089524[camera->unk_23D] = 0;
                    D_80089534[camera->unk_23D] = 0;
                } else {
                    D_80089524[camera->unk_23D] = camera->unk_3D4->unk_197;
                    D_80089534[camera->unk_23D] = camera->unk_3D4->unk_198;
                }
                func_1512D6F0(camera);
                if (camera->unk_84C != 0) {
                    func_151C9ED4(camera);
                    camera->unk_84C = 0;
                }
                D_800DC010[command->data.index] = D_800DBFF0[camera->unk_23D];
                func_15123934(camera, 0x40000, 0, 0, 0xA);
                camera->unk_5F0 |= 4;
                camera->unk_3A4 = -1.0f;
                break;
            case 6:
                camera->unk_23E = camera->unk_3D4->unk_78;
                if (D_80089520 != 0) {
                    D_80089520--;
                } else if (camera->flags == 0x40000) {
                    f32 angle;

                    angle = camera->unk_3A4;
                    if (D_800D2DB0 != 999.0f) {
                        angle = D_800D2DB0;
                        D_800D2DB0 = 999.0f;
                    }
                    func_151239CC(camera, 0xA);
                    if (D_800C3672 != 0) {
                        camera->unk_820 = 999.0f;
                        camera->unk_834 = 0;
                        camera->unk_7F4 = 0;
                    }
                    if (camera->unk_834 == 0) {
                        D_800DBFF0[camera->unk_23D] = D_800DC010[command->data.index];
                        camera->unk_36C = D_800BE728[camera->unk_23D];
                        camera->unk_36A = D_800BE710[camera->unk_23D];
                        camera->unk_23E = camera->unk_3D4->unk_78;
                        camera->unk_23C = 1;
                        func_1512E8E0(camera);
                        if (D_80089534[camera->unk_23D] != 0) {
                            camera->unk_36A |= 0x10;
                            *camera->unk_36C |= 0x10;
                            angle = camera->unk_774;
                        } else if (D_80089524[camera->unk_23D] != 0) {
                            if ((camera->unk_23E == 0xC && camera->unk_3D0->unk_84 != 0x76) ||
                                camera->unk_23E == 0x1B || (*camera->unk_36C & 0x10)) {
                                camera->unk_36A |= 0x10;
                                *camera->unk_36C |= 0x10;
                                camera->unk_3D4->unk_197 = D_80089524[camera->unk_23D];
                                func_151C9BA0((u8 *)camera, camera->unk_23E);
                                angle = camera->unk_774;
                            } else {
                                camera->unk_3D4->unk_198 = 0;
                                camera->unk_73C = 0;
                                D_80089524[camera->unk_23D] = 0;
                                D_80089534[camera->unk_23D] = 0;
                                func_15127EB8(camera);
                            }
                        } else {
                            camera->unk_3D4->unk_198 = 0;
                            camera->unk_73C = 0;
                            func_15127EB8(camera);
                        }
                        func_15126138((u8 *)camera);
                        if (camera->unk_5F0 & 2) {
                            angle = camera->unk_3D0->unk_40 - 180.0f;
                        }
                        camera->unk_37C = angle;
                        camera->unk_39C = angle * 0.017453292f;
                        camera->unk_2E0 = camera->unk_2BC;
                        camera->unk_2EC = camera->unk_2F8;
                        camera->unk_2C8 = camera->unk_2BC;
                        camera->unk_304 = camera->unk_2F8;
                        func_150A09D0(D_800BE9E4);
                        func_150A11C4(D_800CC2D0[camera->unk_23D]);
                        func_1512E8E0(camera);
                        func_151287E0(camera, NULL, NULL);
                        func_151283B8(camera);
                        func_15126138((u8 *)camera);
                        camera->unk_5F0 |= 4;
                        camera->unk_670 = 0.0f;
                        camera->unk_678 = 0.0f;
                        camera->unk_8ED = 1;
                        camera->unk_23C = 1;
                        camera->unk_674 = 1.0f;
                    } else {
                        camera->unk_36C = D_800BE728[camera->unk_23D];
                        camera->unk_36A = D_800BE710[camera->unk_23D];
                        func_15127FEC(camera, D_800C367C, D_800C3678);
                        camera->unk_23C = 0;
                    }
                }
                break;
            case 8: {
                Game156160Setting *setting = command->data.setting;

                camera->unk_3A4 = setting->unk_C;
            } break;
            case 9:
                camera->unk_364 = command->data.setting->unk_0;
                break;
            case 10: {
                Game156160Setting *setting = command->data.setting;

                camera->unk_834 = setting->unk_10;
                if (setting->unk_C == 999.0f) {
                    camera->unk_820 = camera->unk_3D0->unk_40 - 180.0f;
                } else {
                    camera->unk_820 = setting->unk_C;
                }
            } break;
            case 7: {
                Game156160Shot *shot = command->data.shot;
                f32 surface;
                Vec3f offset;
                f32 angle;
                // RULE-EXCEPTION: frame/constant, the reference multiplies by 1.0 (lui/mtc1 0x3F800000, mul.s at 0x1512963C) and reserves its home; a 1.0f literal or no multiply scores 1133 (1085 with an unused scale declaration); an unused declaration with (f32)1 also scores 0
                f32 scale = 1.0f;
                f32 yaw;

                camera->unk_2F8.x = shot->position.x;
                camera->unk_2F8.y = shot->position.y;
                camera->unk_2F8.z = shot->position.z;
                if (shot->mode == 0 || shot->mode == 2) {
                    camera->unk_2A4.x = shot->unk_20;
                    camera->unk_2A4.y = shot->unk_24;
                    camera->unk_2A4.z = shot->unk_28;
                    camera->unk_19C = shot->unk_30;
                    camera->unk_1A0 = shot->unk_34;
                    camera->unk_1A4 = shot->unk_30;
                    camera->unk_1A8 = shot->unk_34;
                    camera->unk_2BC = camera->unk_2A4;
                    camera->unk_5EC = shot->unk_2C;
                    camera->unk_3A8 = 0.0f;
                    camera->unk_5E8 = 0.0f;
                    camera->unk_38C = 0.0f;
                } else {
                    offset = D_80089544;
                    while (shot->unk_20 > 180.0f) {
                        shot->unk_20 -= 360.0f;
                    }
                    while (shot->unk_24 > 180.0f) {
                        shot->unk_24 -= 360.0f;
                    }
                    while (shot->unk_28 > 180.0f) {
                        shot->unk_28 -= 360.0f;
                    }
                    camera->unk_5EC = shot->unk_20;
                    angle = shot->unk_24 * 0.017453292f;
                    offset.y = func_15047D60(angle) * -offset.z;
                    offset.z = func_15047C00(angle) * offset.z;
                    if (D_800DBFF4 != 0) {
                        camera->unk_37C = shot->unk_28;
                        camera->unk_380 = shot->unk_28;
                        camera->unk_39C = camera->unk_37C * 0.017453292f;
                        camera->unk_3A0 = camera->unk_380 * 0.017453292f;
                    } else {
                        // RULE-EXCEPTION: interchangeable dead store, the else arm loads unk_37C (lwc1 $f12,0x37C($s1) at 0x15129620) for the join; no else arm scores 660; angle or scale as the target also scores 0
                        yaw = camera->unk_37C;
                    }
                    yaw = camera->unk_37C;
                    yaw += func_15048A70(camera->unk_37C, shot->unk_28) * scale;
                    yaw *= 0.017453292f;
                    offset.x = func_15047D60(yaw) * offset.z;
                    offset.z = func_15047C00(yaw) * offset.z;
                    offset.x += shot->position.x;
                    offset.y += shot->position.y;
                    offset.z += shot->position.z;
                    camera->unk_19C = shot->unk_2C;
                    camera->unk_1A0 = shot->unk_30;
                    camera->unk_1A4 = shot->unk_2C;
                    camera->unk_1A8 = shot->unk_30;
                    camera->unk_2A4.x = offset.x;
                    camera->unk_2A4.y = offset.y;
                    camera->unk_2A4.z = offset.z;
                    camera->unk_2BC = camera->unk_2A4;
                    camera->unk_3A8 = 0.0f;
                    camera->unk_5E8 = 0.0f;
                    camera->unk_38C = 0.0f;
                }
                if (D_800C35EA[shot->unk_4] == 1) {
                    D_800C3648 = shot->unk_8;
                    func_1510B128(camera->unk_23D, camera->unk_19C, camera->unk_1A0, 1.0f, 0.0f);
                }
                if (D_800DBFF4 != 0) {
                    func_1501B320(0);
                }
                if (D_800BEAC0 == 0) {
                    func_1510E7A4((s32)&camera->unk_644, (s32)&camera->unk_648, &surface,
                                 (s32)&camera->unk_360, (s32)&camera->unk_640, 0, camera->unk_2F8.x,
                                 camera->unk_2F8.y, camera->unk_2F8.z, camera->unk_2F8.y, 0, 0, -10000.0f,
                                 camera->unk_2F8.y);
                    func_151236D0((u8 *)camera);
                }
            } break;
            case 1:
                camera->unk_6FC = command->data.point->unk_17;
                camera->unk_718 = command->data.point->unk_18;
                camera->unk_71C = command->data.point->unk_1C;
                camera->unk_704 = command->data.point->unk_20;
                camera->unk_70C = command->data.point->unk_0;
                camera->unk_70E = command->data.point->unk_2;
                camera->unk_710 = command->data.point->unk_4;
                camera->unk_712 = command->data.point->unk_6;
                camera->unk_714 = command->data.point->unk_8;
                camera->unk_716 = command->data.point->unk_A;
                camera->unk_720 = command->data.point->unk_28;
                camera->unk_724 = command->data.point->unk_24;
                camera->unk_728 = command->data.point->unk_30;
                camera->unk_72C = command->data.point->unk_2C;
                camera->unk_6CC = 1;
                break;
            default:
                break;
            }
        }
    }
}

void func_151298C0(Game156160State *arg0, s32 arg1) {
    if (D_80089550 != 0) {
        D_800DC028[arg0->field_23D].field_2 = 0;
        D_800DC028[arg0->field_23D].field_4 = -1.0f;
        D_800DC028[arg0->field_23D].field_8 = D_800A3610;
    }
}
void func_15049148(void *, f32, void *);
void func_1504917C(void *, void *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
s32 func_150A3FC4(f32, f32, s32, void *, f32 *);
void func_1510E7A4(s32, s32, f32 *, s32, s32, s32, f32, f32, f32, f32, u16, s32, f32, f32);
void func_151236D0(u8 *);
void func_1512C150(void *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15129934(u8 *actor) {
    f32 x;
    f32 direction[3];
    f32 z;
    f32 y;
    f32 distance;
    f32 surface;
    f32 dx;
    f32 dy;
    f32 dz;

    if (D_80089550 != 0 && *(s16 *)(actor + 0x73C) == 0) {
        *(f32 *)(actor + 0x27C) = *(f32 *)(actor + 0x288);
        *(f32 *)(actor + 0x280) = *(f32 *)(actor + 0x28C);
        *(f32 *)(actor + 0x284) = *(f32 *)(actor + 0x290);
        func_15048F90(actor + 0x27C, actor + 0x2BC, direction);
        func_1504917C(direction, direction);
        dx = *(f32 *)(actor + 0x2BC) - *(f32 *)(actor + 0x27C);
        dy = *(f32 *)(actor + 0x2C0) - *(f32 *)(actor + 0x280);
        dz = *(f32 *)(actor + 0x2C4) - *(f32 *)(actor + 0x284);
        distance = sqrtf(dx * dx + dy * dy + dz * dz);
        distance -= *(f32 *)(actor + 0x278);
        if (distance < 0.0f) distance = 0.0f;
        func_15049148(direction, distance, direction);
        x = direction[0] + *(f32 *)(actor + 0x27C);
        if (*(s32 *)(actor + 0x704) & 0xF) y = *(f32 *)(actor + 0x280);
        else y = direction[1] * 1.2f + *(f32 *)(actor + 0x280);
        z = direction[2] + *(f32 *)(actor + 0x284);
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x2F8) = x;
            *(f32 *)(actor + 0x304) = x;
            *(f32 *)(actor + 0x3C0) = 0;
        } else {
            func_150495B0((f32 *)(actor + 0x2F8), x, (f32 *)(actor + 0x3C0),
                         1.0f, 3.0f, *(f32 *)(actor + 0x7B4));
        }
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x2FC) = y;
            *(f32 *)(actor + 0x308) = y;
            *(f32 *)(actor + 0x3C4) = 0;
        } else {
            func_150495B0((f32 *)(actor + 0x2FC), y, (f32 *)(actor + 0x3C4),
                         1.0f, 2.0f, *(f32 *)(actor + 0x7B4));
        }
        if (actor[0x23C] != 0) {
            *(f32 *)(actor + 0x300) = z;
            *(f32 *)(actor + 0x30C) = z;
            *(f32 *)(actor + 0x3C8) = 0;
        } else {
            func_150495B0((f32 *)(actor + 0x300), z, (f32 *)(actor + 0x3C8),
                         1.0f, 3.0f, *(f32 *)(actor + 0x7B4));
        }
        func_1512C150(actor);
        if (actor[0x23C] != 0 || (*(u32 *)(actor + 0x84) & 0x400000U) != 0 ||
            func_150A3FC4(*(f32 *)(actor + 0x2F8), *(f32 *)(actor + 0x300),
                         *(s32 *)(actor + 0x644), actor + 0x648, (f32 *)(actor + 0x35C)) == 0) {
            func_1510E7A4(0, 0, &surface, (s32)(actor + 0x360), (s32)(actor + 0x640), 0,
                         *(f32 *)(actor + 0x2F8), *(f32 *)(actor + 0x2FC), *(f32 *)(actor + 0x300), *(f32 *)(actor + 0x2FC),
                         0, 0, -10000.0f, *(f32 *)(actor + 0x2FC));
            if (*(f32 *)(actor + 0x364) != -10000.0f) *(f32 *)(actor + 0x360) = *(f32 *)(actor + 0x364);
            func_151236D0(actor);
        }
        *(f32 *)(actor + 0x974) = 1.0f;
        *(f32 *)(actor + 0x964) = 1.0f;
        *(f32 *)(actor + 0x97C) = 1.0f;
        *(f32 *)(actor + 0x96C) = 1.0f;
        *(f32 *)(actor + 0x978) = 2.0f;
        *(f32 *)(actor + 0x968) = 2.0f;
        *(f32 *)(actor + 0x980) = 2.0f;
        *(f32 *)(actor + 0x970) = 2.0f;
    }
}
