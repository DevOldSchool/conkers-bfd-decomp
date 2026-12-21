#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_AEB40.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

typedef struct GameAEB40NestedState {
    u8 pad0[0x56];
    u8 field_56;
    u8 pad57[0x2D];
    u8 unk_84;
    u8 pad85[0x115];
    u8 unk_19A;
    u8 pad19B[0xF];
    s16 field_1AA;
    u8 pad1AC;
    u8 field_1AD;
    u8 pad1AE;
    u8 unk_1AF;
    s8 unk_1B0;
    u8 pad1B1[7];
    f32 unk_1B8;
} GameAEB40NestedState;

typedef struct GameAEB40Config {
    u16 unk_00;
    u8 unk_02;
    u8 unk_03;
    u8 unk_04;
    u8 pad05;
    s16 unk_06;
    s16 unk_08;
    s16 unk_0A;
    u8 unk_0C;
    u8 unk_0D;
    u8 unk_0E;
    u8 unk_0F;
    u8 unk_10;
    u8 unk_11;
    u8 pad12;
    u8 unk_13;
    s16 unk_14;
    u8 pad16[2];
    s32 unk_18;
    u8 unk_1C;
    u8 unk_1D;
    u8 pad1E[2];
    f32 unk_20;
    f32 unk_24;
    u8 unk_28;
    u8 unk_29;
    u8 pad2A[2];
    u16 unk_2C;
    u8 unk_2E;
    u8 unk_2F;
} GameAEB40Config;

typedef struct GameAEB40Blend {
    f32 unk_00;
    f32 unk_04;
    u8 unk_08;
    u8 unk_09;
} GameAEB40Blend;

typedef struct GameAEB40State {
    s32 unk_00;
    u8 id;
    u8 unk_05;
    u8 pad06[0xE];
    f32 x, y, z;
    u8 pad20[4];
    f32 unk_24;
    u8 pad28[4];
    f32 unk_2C;
    f32 unk_30;
    f32 unk_34;
    s16 unk_38;
    u8 pad3A;
    u8 unk_3B;
    u8 pad3C[4];
    f32 field_40;
    u8 pad44[0x18];
    s32 unk_5C;
    u8 pad60[5];
    u8 unk_65;
    u8 unk_66;
    u8 pad67;
    u8 unk_68;
    u8 pad69[0xD];
    u16 unk_76;
    u16 unk_78;
    u16 unk_7A;
    u8 pad7C[0x14];
    s16 unk_90;
    s16 unk_92;
    u8 pad94[0x17];
    u8 unk_AB;
    u8 unk_AC;
    u8 padAD[5];
    s16 unk_B2;
    u8 padB4[4];
    f32 field_B8;
    u8 padBC[8];
    f32 field_C4;
    u8 padC8[0xA];
    s16 radius;
    u8 padD4[2];
    s16 height;
    u8 padD8[4];
    f32 scale, inverse;
    u8 padE4[0x14];
    u32 flags_F8;
    u8 padFC[5];
    u8 unk_101;
    u8 pad102[2];
    u8 field_104;
    u8 pad105[0x1E];
    u8 unk_123;
    u8 field_124;
    u8 field_125;
    u8 pad126;
    u8 unk_127;
    u8 unk_128;
    u8 pad129[0x16];
    u8 unk_13F;
    u8 unk_140;
    u8 pad141[3];
    struct GameAEB40Config *unk_144;
    u8 pad148[4];
    f32 field_14C;
    f32 field_150;
    f32 unk_154;
    f32 unk_158;
    u8 pad15C[0x6D];
    u8 field_1C9;
    u8 field_1CA;
    u8 pad1CB;
    f32 unk_1CC;
    u8 unk_1D0;
    u8 pad1D1[0xC];
    u8 unk_1DD[3];
    u8 unk_1E0[3];
    u8 pad1E3;
    u8 unk_1E4;
    u8 unk_1E5;
    u8 unk_1E6;
    u8 pad1E7[0x15];
    u8 unk_1FC;
    u8 pad1FD[0x12];
    u8 unk_20F[4];
    u8 pad213[0xE];
    s8 unk_221;
    u8 pad222[2];
    s16 unk_224;
    u8 pad226[0xC];
    u8 unk_232;
    u8 pad233[9];
    u8 unk_23C;
    u8 unk_23D;
    u8 unk_23E;
    u8 pad23F[7];
    u8 unk_246;
    u8 unk_247;
    u8 unk_248;
    u8 pad249[0x17];
    GameAEB40Blend *unk_260;
    u8 pad264[0xC];
    f32 unk_270;
    u8 pad274[0x14];
    u8 unk_288;
    u8 pad289[3];
    s32 unk_28C[7][2];
    u8 *field_2C4;
    u8 field_2C8;
    u8 field_2C9;
    u8 pad2CA[0x22];
    s32 field_2EC;
    u8 pad2F0[0x11];
    u8 unk_301;
    u8 pad302[2];
    void *unk_304[4];
    void *unk_314;
    u8 pad318[4];
    GameAEB40NestedState *nested_31C;
    u8 unk_320[0xC];
} GameAEB40State;

void func_100226F0(void *, s32);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 func_1508114C(GameAEB40State *, void *, void *, void *, void *, void *, f32 *, s32 *, s32 *, s32 *, void *);
s32 func_15081C20(void *arg0, void *arg1, GameAEB40State *arg2, s32 arg3, s32 arg4, f32 *arg5, f32 *arg6);
extern s32 (*D_80086C90[])(GameAEB40State *, void *, s32);
extern f32 D_8009CBE0;
extern u8 *D_800DBEF4;
extern GameAEB40State D_800CC2D0[];

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3fAEB40;

typedef struct {
    GameAEB40State *actor;
    f32 dist;
    Vec3fAEB40 hit;
    Vec3fAEB40 normal;
    Vec3fAEB40 point;
    Vec3fAEB40 start;
    Vec3fAEB40 end;
    s16 surface[9];
    u16 field_56;
    u8 field_58;
    u8 type;
    u8 field_5A;
    u8 pad5B;
    u8 *field_5C;
    s32 field_60;
} HitAEB40;

void func_15081690(GameAEB40State *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, HitAEB40 *arg7, f32 arg8, s32 arg9, s32 arg10, s32 arg11, s8 arg12, s32 arg13, s32 arg14) {
    f32 sp124;
    f32 sp120;
    f32 sp11C;
    f32 sp118;
    f32 dist;
    f32 sp110;
    s32 sp10C;
    s32 sp108;
    s32 sp104;
    s32 sp100;
    GameAEB40State *actor;
    s32 i;
    s32 best;
    s32 self;
    s32 r;
    u8 map[0x1C];
    Vec3fAEB40 hit;
    Vec3fAEB40 point;
    Vec3fAEB40 normal;
    Vec3fAEB40 start;
    Vec3fAEB40 end;
    s32 sp90;
    s32 sp8C;

    start.x = arg1;
    start.y = arg2;
    start.z = arg3;
    end.x = arg4;
    end.y = arg5;
    end.z = arg6;
    arg7->dist = -1.0f;
    arg7->actor = NULL;
    arg7->type = 0;
    arg7->start = start;
    best = -1;
    arg7->end = end;
    arg7->field_5C = NULL;
    arg7->field_60 = 0;
    if (arg8 == 0.0f) {
        arg8 = D_8009CBE0;
    }
    if (arg0 != NULL) {
        self = ((u8 *)arg0)[0x124] - 1;
    } else {
        self = -1;
    }
    func_100226F0(map, 0x19);
    for (i = 0; i < 0x19; i++) {
        actor = (GameAEB40State *)((u8 *)&D_800CC2D0 + i * 0x32C);
        if (*(s32 *)actor == 0) {
            continue;
        }
        if (((u8 *)actor)[0x65] != 0) {
            map[((u8 *)actor)[0x65] - 1] = i + 1;
        }
    }
    if (arg9 == 0 && func_150AC9C0(arg1, arg2, arg3, arg4, arg5, arg6, &sp124, arg7->surface, &sp120, &sp11C, &sp118, &dist, &sp8C, &arg7->field_60, 0.0f) != 0 && dist < arg8) {
        arg7->dist = dist;
        arg7->type = 1;
        arg7->hit.x = sp120;
        arg7->hit.y = sp11C;
        arg7->hit.z = sp118;
        arg7->point = arg7->hit;
        if (sp8C != -1) {
            arg7->field_5C = sp8C * 0xA0 + D_800DBEF4;
        } else {
            arg7->field_5C = NULL;
        }
    }
    if (arg10 != 0) {
        return;
    }
    for (i = 0; i != 0x19; i++) {
        if ((1 << i) & arg14) {
            continue;
        }
        if (self == i) {
            continue;
        }
        actor = (GameAEB40State *)((u8 *)&D_800CC2D0 + i * 0x32C);
        if (*(s32 *)actor == 0) {
            continue;
        }
        if (((u8 *)actor)[5] == 3) {
            continue;
        }
        if (actor == arg0) {
            continue;
        }
        if (!(actor->flags_F8 & 0x40)) {
            continue;
        }
        if (arg12 != -1 && D_80086C90[arg12](actor, arg0, arg13) == 0) {
            continue;
        }
        if (arg11 == 0) {
            r = func_1508114C(actor, &start, &end, &hit, &point, &normal, &dist, &sp90, &sp108, &sp10C, &sp100);
            if (r > 0 && dist < arg8 && (arg7->dist == -1.0f || dist < arg7->dist) && best != map[i]) {
                arg7->dist = dist;
                arg7->actor = actor;
                best = i + 1;
                arg7->field_58 = sp10C;
                arg7->field_56 = sp108;
                arg7->hit = hit;
                arg7->normal = normal;
                arg7->field_5A = sp90;
                arg7->point = point;
                arg7->type = 3;
            }
            if (r != -1) {
                continue;
            }
        }
        if (func_15081C20(&start, &end, actor, (s32)&hit, (s32)&point, &dist, &sp110) != 0 && dist < arg8 && (arg7->dist == -1.0f || dist < arg7->dist) && best != map[i]) {
            arg7->dist = dist;
            arg7->actor = actor;
            best = i + 1;
            arg7->hit = hit;
            arg7->point = point;
            arg7->type = 2;
        }
    }
}
s32 func_151452C4(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);
s32 func_15145128(void *, void *, f32 *, f32 *);

s32 func_15081C20(void *arg0, void *arg1, GameAEB40State *arg2,
                   s32 arg3, s32 arg4, f32 *arg5, f32 *arg6) {
    f32 world[3];

    world[0] = arg2->x;
    world[1] = arg2->y + (f32)arg2->height;
    world[2] = arg2->z;
    {
        f32 origin[3];
        f32 direction[3];
        f32 center[3];
        f32 scale = arg2->scale;
        f32 inverse = arg2->inverse;

        origin[0] = ((f32 *)arg0)[0];
        origin[1] = ((f32 *)arg0)[1] * scale;
        origin[2] = ((f32 *)arg0)[2];
        direction[0] = ((f32 *)arg1)[0];
        direction[1] = ((f32 *)arg1)[1] * scale;
        direction[2] = ((f32 *)arg1)[2];
        if (func_15145128(direction, direction, NULL, NULL) == 0) {
            return 0;
        }
        center[0] = world[0];
        center[1] = world[1] * scale;
        center[2] = world[2];
        if (func_151452C4(origin, direction, (Vec3f *)center, (f32)arg2->radius,
                           (Vec3f *)arg3, (Vec3f *)arg4, arg5, arg6) == 0) {
            return 0;
        }
        ((f32 *)arg3)[1] *= inverse;
        ((f32 *)arg4)[1] *= inverse;
        {
            f32 delta[3];

            delta[0] = ((f32 *)arg3)[0] - ((f32 *)arg0)[0];
            delta[1] = ((f32 *)arg3)[1] - ((f32 *)arg0)[1];
            delta[2] = ((f32 *)arg3)[2] - ((f32 *)arg0)[2];
            *arg5 = func_15143E64(delta);
            delta[0] = ((f32 *)arg4)[0] - ((f32 *)arg0)[0];
            delta[1] = ((f32 *)arg4)[1] - ((f32 *)arg0)[1];
            delta[2] = ((f32 *)arg4)[2] - ((f32 *)arg0)[2];
            *arg6 = func_15143E64(delta);
        }
    }
    return 1;
}
void func_1507DF10(void *, s32);
extern u8 D_800BE616;

void func_15081E0C(GameAEB40State *arg0, u16 arg1, u8 arg2) {
    if (D_800BE616 == 0) {
        if (arg0->field_1CA != 0) {
            arg0->field_1CA = 7;
        }
        if ((arg2 == 0) || (arg1 != 0xA)) {
            func_1507DF10(arg0, arg1);
        }
    }
}
void func_15104608(f32, f32, f32, s32);
void func_1506AC8C(void *, s32, s32);
void func_150D728C(void *, void *, f32 *, u8, s32);
s32 func_150EB484(Vec3f *, f32 *, void *);
void func_151D3480(void *, f32 *, void *, s32, u8, s32);
void func_15145974(void *, f32 *, f32 *);
void func_150B5C38(void *, u8, s32, void *);
void func_150B6754(u8, s32);
void func_1507DE4C(void *);
void func_15060A9C(s32, void *);
void func_15060A30(s32, void *);
void func_15138C80(void *, u8, s32);
void func_15137610(void *, void *, void *, void *, u8, s32);
void func_150D7120(void *, u8, s32);
s32 func_1505D024(void *, s32, u16, s32);
extern s32 D_800BE9F0;
extern u8 D_80099AC4[];
extern u8 D_80099AD1[];

s32 func_15081E78(GameAEB40State *arg0, HitAEB40 *arg1, u32 arg2) {
    s32 sound;
    f32 yaw;
    f32 pitch;
    u8 collide;
    GameAEB40State *actor;
    s32 effect2;
    s32 alive;
    s32 far;

    collide = 1;
    if (arg0->nested_31C != NULL) {
        arg0->nested_31C->field_1AA++;
    }
    if (arg1->type == 0) {
        return 0;
    }
    if (arg1->type == 1) {
        s32 effect;

        switch (arg2) {
        case 18:
            effect = 4;
            break;
        case 6:
            effect = 0;
            break;
        case 2:
            effect = 1;
            break;
        case 7:
            effect = 5;
            break;
        case 11:
            effect = 3;
            break;
        case 12:
            effect = 2;
            break;
        case 13:
            effect = -1;
            func_150D728C(arg1->surface, &arg1->hit, &arg1->end.x, 0xFF, 1);
            break;
        case 5:
            if (D_800BE9F0 == 0xE) {
                u8 result[12];
                Vec3f near;
                Vec3f farPoint;

                near.x = arg1->hit.x + arg1->end.x * 5.0f;
                near.y = arg1->hit.y + arg1->end.y * 5.0f;
                near.z = arg1->hit.z + arg1->end.z * 5.0f;
                farPoint.x = arg1->hit.x - arg1->end.x * 5.0f;
                farPoint.y = arg1->hit.y - arg1->end.y * 5.0f;
                farPoint.z = arg1->hit.z - arg1->end.z * 5.0f;
                func_150EB484(&near, &farPoint.x, result);
            }
        case 9:
        case 10:
            effect = -1;
            func_15104608(arg1->hit.x, arg1->hit.y, arg1->hit.z, arg0->field_124);
            func_1506AC8C(arg0, 2, 0);
            break;
        default:
            effect = 5;
            break;
        }
        if (effect != -1) {
            func_151D3480(&arg1->hit, &arg1->end.x, arg1->surface, effect & 0xFF, 0xFF, 1);
        }
        return 1;
    }
    actor = arg1->actor;
    if (arg2 == 5 || arg2 == 9 || arg2 == 10) {
        func_1506AC8C(arg0, 3, 0);
    }
    if (actor->field_1CA == 0) {
        alive = 1;
    } else {
        alive = 0;
    }
    if ((actor->field_125 != 0 || actor->field_104 != 0) && alive == 0) {
        return 2;
    }
    far = 0;
    sound = D_80099AC4[arg2];
    if (arg2 == 7 && D_800BE9F0 == 0x2B) {
        sound = 0x27;
    }
    func_15145974(&arg1->end, &yaw, &pitch);
    if (arg1->type == 2) {
        if (actor->id == 0x94) {
            collide = 0;
            func_150B5C38(&arg1->hit, 0xFF, 1, (void *)arg2);
            func_150B6754(0xFF, 1);
        }
    } else if (arg1->type == 3) {
        if (D_800BE616 == 0 && (actor->id == 0x9F || actor->id == 0xA0) && arg1->dist > 1000.0f) {
            far = 1;
        }
        if (arg1->field_58 == 10 && (actor->nested_31C == NULL || actor->nested_31C->field_1AD == 0) && far == 0) {
            if (arg2 != 2 && arg2 != 0x12 && arg2 != 0xB && arg2 != 0xC) {
                func_1507DE4C(actor);
                if (actor->nested_31C != NULL) {
                    actor->nested_31C->field_1AD = 1;
                }
                if (actor->id == 0x80 && arg1->field_5A == 0 && arg1->normal.y < arg1->hit.y - 5.5f) {
                    func_15060A9C((func_150ADA20() & 7) + 0x2E3, actor);
                }
                func_15138C80(actor, 0xFF, 1);
                sound = 0x20;
                if ((actor->id == 0x9F || actor->id == 0xA0) && actor->field_2EC != 0) {
                    sound = 0x3D;
                }
                func_15060A30(0xAA, actor);
            } else {
                func_15060A30(0x107, actor);
            }
            if (arg2 != 0xB && arg2 != 0xC && actor->field_1CA != 0) {
                actor->field_1CA = 1;
            }
        } else if (actor->id == 0x9F || actor->id == 0xA0) {
            func_15081E0C(actor, arg1->field_58, far);
        }
        switch (arg2) {
        case 2:
            effect2 = 0x2A;
            break;
        case 18:
            effect2 = 0x22;
            break;
        case 12:
            effect2 = 0x6B;
            break;
        case 11:
            effect2 = 0x6D;
            break;
        default:
            effect2 = 0;
            break;
        }
        if (effect2 != 0 && actor->field_1CA < 2) {
            GameAEB40State spawn;

            spawn.x = arg1->hit.x;
            spawn.y = arg1->hit.y;
            spawn.z = arg1->hit.z;
            spawn.field_B8 = pitch;
            spawn.field_40 = yaw + 180.0f;
            spawn.field_C4 = 0.0f;
            spawn.field_14C = actor->field_14C;
            spawn.field_150 = actor->field_150;
            func_150335C8(&spawn, actor, effect2, arg1->field_56, 1, 0);
            if (arg1->field_58 == 10) {
                sound = 0x20;
            }
        }
    }
    if (collide) {
        func_15137610(arg1->actor, &arg1->hit, &arg1->point, &arg1->end, 0xFF, 1);
    }
    if (D_80099AD1 == &D_80099AC4[arg2]) {
        func_150D7120(&arg1->hit, 0xFF, 1);
    }
    if (alive == 0) {
        func_1505D024(actor, sound | 0x80000, (yaw - 90.0f) * 182.04445f, arg0 - (GameAEB40State *)&D_800CC2D0);
    }
    return 2;
}
typedef struct GameAEB40Slot {
    u8 pad0[0x28];
    u8 id;
    u8 pad29[7];
} GameAEB40Slot;

typedef struct GameAEB40Block2138 {
    u8 unk_000[0x208];
    u16 unk_208;
} GameAEB40Block2138;

s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
s32 func_15082A44(GameAEB40Config *, s32, s32, s32, s32);
extern s8 D_8008FD8C;
extern f32 D_8009CC30, D_8009CC34, D_8009CC38, D_8009CC3C;
extern GameRenderView *D_800BE628;
extern u8 D_800BE9A0;
extern u8 *D_800D210C;
extern u16 *D_800D2110;
extern GameAEB40Block2138 D_800D2138;
extern u8 D_800D9C10[];
extern GameAEB40Config *D_800D20FC;
extern GameAEB40State D_800CC2D0[];
extern s32 D_80082FA0;

s32 func_150825C0(s32 arg0, s32 arg1) {
    f32 radius;
    s32 i;
    u8 flags;
    u8 mode;
    u8 allowed;
    u8 blocked;
    f32 dx;
    f32 dz;

    if (D_800D210C[arg0] != 0) {
        return 0;
    }
    if (D_800D20FC[arg0].unk_02 == 1) {
        return 0;
    }
    if (D_800D20FC[arg0].unk_06 == 0x7FFF) {
        return 0;
    }
    if (D_800D2110[arg0]) {
        D_800D2110[arg0] = (D_800BE9A0 >= D_800D2110[arg0]) ? 0 : D_800D2110[arg0] - D_800BE9A0;
        return 0;
    }
    flags = D_800D20FC[arg0].unk_00;
    if (arg0 >= 5) {
        mode = flags & 6;
        if (mode != 0) {
            if (mode == 2) {
                radius = D_8009CC30;
            } else if (mode == 4) {
                radius = D_8009CC34;
            } else {
                radius = D_8009CC38;
            }
            blocked = 1;
            for (i = 0; i < D_8008FD8C; i++) {
                if (((GameAEB40State *)&D_800CC2D0)[i].unk_00 == 0) {
                    continue;
                }
                if (((GameAEB40State *)&D_800CC2D0)[i].unk_127 == 0xFF) {
                    continue;
                }
                if ((1 << ((GameAEB40State *)&D_800CC2D0)[i].unk_127) & D_800D2138.unk_208) {
                    dx = ((GameAEB40State *)&D_800CC2D0)[i].x - D_800D20FC[arg0].unk_06;
                    dz = ((GameAEB40State *)&D_800CC2D0)[i].z - D_800D20FC[arg0].unk_0A;
                    // RULE-EXCEPTION: in-place update, the reference squares dx and dz in their own registers (0x150827C8 mul.s $f0,$f0,$f0); dx * dx + dz * dz scores 30
                    dx *= dx;
                    dz *= dz;
                    if (dx + dz <= radius) {
                        blocked = 0;
                        break;
                    }
                }
            }
            if (blocked) {
                return 0;
            }
        }
    }
    if (flags & 8) {
        allowed = 1;
        for (i = 0; i <= D_80082FA0; i++) {
            if (func_150A6360(&D_800BE628[i], D_800D9C10 + i * 0x40, D_800D20FC[arg0].unk_06,
                              D_800D20FC[arg0].unk_08 + 150, D_800D20FC[arg0].unk_0A, 150.0f, 150.0f,
                              D_8009CC3C) != 0) {
                allowed = 0;
            }
        }
        if (allowed == 0) {
            return 0;
        }
    }
    return func_15082A44(&D_800D20FC[arg0], arg0, 0, 0, 0);
}
s32 func_150825C0(s32, s32);

extern u8 D_800D2100;
extern u8 D_800D2101;

void func_1508295C(s32 arg0, s32 arg1, s32 arg2) {
    s32 current;
    s32 end;
    s32 start;

    if (arg2 != 0) {
        start = 0;
        end = D_800D2101;
    } else {
        start = D_800D2101;
        end = D_800D2100;
    }
    current = start;
    if (start < end) {
        do {
            func_150825C0(current, arg1);
            current++;
        } while (current != end);
    }
}

extern s32 D_800BE9F0;

void func_150829D8(GameAEB40State *arg0) {
    arg0->flags_F8 &= 0xF7FFFFFD;
    arg0->flags_F8 |= 4;
    if ((arg0->nested_31C != 0) && (arg0->nested_31C->field_56 == 0)) {
        switch (D_800BE9F0) {
            case 0:
            case 10:
            case 14:
            case 18:
            case 19:
            case 25:
            case 27:
            case 44:
            case 60:
            case 61:
            case 66:
            case 67:
            case 68:
                break;
            default:
                arg0->flags_F8 |= 2;
                break;
        }
    }
}
void func_1505F188(u8 *);
void func_15084488(u8 *, s32, s32);
void *func_10003C40(s32, s32, s32, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
s32 func_151E5F64(s32);
void func_150839B8(void *, s32, void *);
void func_150837D4(s32, s32, s32);
s32 func_150838EC(u8 *, s32, s32, f32);
s32 func_1503DA9C(u8 *, s32, s32, s32);
s32 func_15083568(s32, s32, f32, s32);
s32 func_150859AC(s16, s16);
struct GameAEB40CommandState;
void func_15083384(struct GameAEB40CommandState *, s32);
void func_150832AC(u8 *);
s32 func_15084CB0(s32);
s32 func_1514D15C(u8 *);
void func_15084C30(void *);
u8 *func_1505ED34(void);
extern s8 D_8008FE44[];
extern u8 D_800C67F0;
extern s8 D_800D2130;
extern s16 D_800D2132;
extern u8 D_80038080;
extern u8 D_800A7230[][8];
extern u8 D_800D2040[];

s32 func_15082A44(GameAEB40Config *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 model;
    s32 index;
    GameAEB40State *actor;
    s32 count;
    s32 i;
    GameAEB40Blend *alloc;
    s32 variant;
    s32 kind;
    s32 found;

    if (D_800D210C[arg1] & ~0x80) {
        return 0;
    }
    model = arg0->unk_04;
    if (arg4 != 0) {
        actor = &((GameAEB40State *)&D_800CC2D0)[arg4 - 1];
        func_1505F188((u8 *)actor);
    } else if ((arg1 != -1) && (arg1 < D_8008FD8C)) {
        actor = &((GameAEB40State *)&D_800CC2D0)[arg1];
        func_1505F188((u8 *)actor);
    } else {
        actor = (GameAEB40State *)func_1505ED34();
    }
    index = actor - (GameAEB40State *)&D_800CC2D0;
    if (index == 0x19) {
        return 0;
    }
    if (arg1 != -1) {
        if (arg0->unk_00 & 0x21) {
            D_800D210C[arg1] = index + 1;
        } else {
            D_800D210C[arg1] = index + 0x81;
        }
        actor->unk_13F = arg1;
        if (arg1 < D_8008FD8C) {
            actor->unk_127 = arg1;
        } else {
            actor->unk_127 = 0xFF;
        }
    }
    actor->unk_144 = arg0;
    func_15084488((u8 *)arg0, actor->unk_13F, arg3);
    if ((index < D_8008FD8C) || (model == 0x98) || (model == 0x28)) {
        actor->nested_31C = func_10003C40(0x1C0, 1, 0, 0);
        func_100226F0(actor->nested_31C, 0x1C0);
        actor->nested_31C->unk_1B8 = 5.0f;
    }
    actor->unk_3B = arg0->unk_28;
    actor->unk_1D0 = 2;
    actor->field_14C = arg0->unk_20;
    actor->field_150 = arg0->unk_24;
    actor->unk_154 = arg0->unk_20;
    actor->unk_158 = arg0->unk_24;
    actor->unk_00 = arg0->unk_03;
    actor->x = arg0->unk_06;
    actor->y = arg0->unk_08;
    actor->z = arg0->unk_0A;
    actor->unk_20F[3] = 0xFF;
    actor->unk_20F[0] = 0xFF;
    actor->unk_20F[1] = 0xFF;
    actor->unk_20F[2] = 0xFF;
    actor->unk_128 = 0xFF;
    actor->unk_2C = actor->x;
    actor->unk_30 = actor->y;
    actor->unk_1CC = actor->y;
    actor->unk_34 = actor->z;
    // RULE-EXCEPTION: redundant condition; the reference tests the flags three times (andi 0x6 at 0x15082D48, andi 0x4 at 0x15082D50, andi 0x2 at 0x15082D58), cf. game_215960.c
    if ((arg0->unk_00 & 6) || (arg0->unk_00 & 4) || (arg0->unk_00 & 2)) {
        func_1506160C((u8 *)actor, 4, 0, 0, 0);
    }
    actor->unk_232 = arg0->unk_0D;
    if ((arg1 < D_8008FD8C) && (D_8008FE44[arg1] == -2)) {
        actor->nested_31C->unk_84 = 1;
        actor->unk_232 = 1;
    }
    {
        s32 low;

        if (actor->unk_127 != 0xFF) {
            actor->unk_128 = func_151E5F64(actor->unk_127);
            actor->nested_31C->unk_19A = D_800D2130;
            actor->nested_31C->unk_1AF = 0x40;
            actor->nested_31C->unk_1B0 = -1;
        }
        actor->field_1CA = arg0->unk_0E & 0xF;
        actor->unk_1E5 = arg0->unk_0F;
        actor->unk_1E6 = actor->unk_1E5;
        actor->unk_221 = 1;
        actor->unk_23C = arg0->unk_1C;
        actor->unk_23D = arg0->unk_1D;
        actor->unk_76 = arg0->unk_0C << 8;
        actor->unk_7A = actor->unk_76;
        actor->unk_78 = actor->unk_76;
        actor->field_40 = (f32)(actor->unk_76 + 0x4000) * 0.005493164f;
        actor->unk_140 = arg2;
        actor->unk_24 = 6.0f;
        actor->flags_F8 = arg0->unk_18;
        if (actor->flags_F8 & 0x200000) {
            actor->unk_224 = actor->y;
        }
        if (actor->flags_F8 & 0x10000000) {
            actor->unk_38 = actor->y - 500.0f;
        }
        if (actor->flags_F8 & 0x800000) {
            D_800C67F0 = 1;
        }
        actor->unk_1E4 = arg0->unk_11;
        actor->unk_66 = arg0->unk_10;
        actor->unk_1DD[0] = 0x78;
        actor->unk_1DD[1] = 0x78;
        actor->unk_1DD[2] = 0x78;
        actor->unk_1E0[0] = 0xFF;
        actor->unk_1E0[1] = 0xFF;
        actor->unk_1E0[2] = 0xFF;
        actor->unk_23E = 4;
        actor->unk_246 = 1;
        actor->unk_247 = 0x64;
        actor->unk_248 = 0x64;
        actor->unk_1FC |= 2;
        func_150839B8(actor, model, arg0);
        low = arg0->unk_13 & 0x7F;
        actor->unk_92 = ((arg0->unk_13 & 0x80) << 8) | low;
        actor->unk_90 = arg0->unk_14;
        func_150837D4(index, model, 1);
    }
    if (model != 0xFF) {
        func_150838EC((u8 *)actor, 0, 0, 1.0f);
    } else {
        actor->unk_05 = 3;
    }
    if (actor->flags_F8 & 0x4000) {
        func_1503DA9C((u8 *)actor, actor->id, 0, 0);
    }
    if (arg0->unk_29) {
        func_15083568((s32)actor, arg0->unk_29, 1.0f, 0);
    }
    if (actor->unk_127 != 0xFF) {
        actor->field_1CA = func_150859AC(actor->unk_127, 4);
        actor->unk_B2 = D_800D2132;
        func_150829D8(actor);
        func_15083384((struct GameAEB40CommandState *)actor, func_150859AC(index, 1));
    }
    if (((actor->unk_66 & 0xC) == 8) || ((actor->unk_66 & 0xC) == 0xC)) {
        func_150832AC((u8 *)actor);
    } else {
        actor->unk_314 = 0;
    }
    actor->unk_288 = func_15084CB0(model);
    if (D_800BE616 != 0) {
        variant = func_151E5F64(actor->unk_127);
        if (variant >= 4) {
            variant = 3;
        }
        if (model == 0x3B) {
            actor->unk_68 = variant + 1;
        } else if (model == 0x77) {
            actor->unk_68 = variant + 0x10;
        }
    }
    if ((D_80038080 == 0) && (D_800BE9F0 != 0x1D) && (arg0->unk_2E == 0xFF)) {
        count = actor->field_2C9;
        if (count == 0) {
            count = 1;
        }
        for (i = 0; i < count; i++) {
            D_800D2040[actor->field_2C4[i]] = 0xFF;
        }
    }
    if (D_800BE9F0 == 0x1D) {
        actor->unk_66 &= 0xFFDF;
    }
    func_1514D15C((u8 *)actor);
    kind = func_150849A0(actor);
    found = 0;
    for (i = 0; i < 2; i++) {
        if (kind == D_800A7230[i][0]) {
            found = 1;
            break;
        }
    }
    if (found) {
        actor->unk_260 = alloc = func_10003C40(0xC, 1, 0, 2);
        if (alloc != 0) {
            alloc->unk_08 = 0;
            alloc->unk_09 = 0xFF;
            alloc->unk_00 = 0.0f;
            alloc->unk_04 = 1.0f;
        }
    }
    func_15084C30(actor);
    return index + 1;
}
void *func_1515D480(s32);                              /* extern */
extern s32 D_80082FA0;

void func_150832AC(u8 *arg0) {
    void *obj;
    s32 i;
    u8 temp;
    s32 mode;

    obj = *(void **)(arg0 + 0x144);
    if (obj != NULL) {
        temp = *(u8 *)((u8 *)obj + 0x2F);
        if (temp == 0) {
            mode = (*(u8 *)(arg0 + 0x127) == 0) ? 5 : 3;
        } else {
            mode = temp;
        }
        for (i = 0; i <= D_80082FA0; i++) {
            ((void **)(arg0 + 0x304))[i] = func_1515D480(mode);
        }
        if (((s32 *)(arg0 + 0x300))[i] != 0) {
            *(u8 *)(arg0 + 0x301) = mode;
        }
        *(void **)(arg0 + 0x314) = func_1515D440();
    }
}
typedef struct GameAEB40CommandState {
    u8 pad00[0x94];
    u32 flags;
    u8 pad98[0x284];
    u8 *nested;
} GameAEB40CommandState;
s32 func_15083568(s32, s32, f32, s32);

void func_15083384(GameAEB40CommandState *arg0, s32 arg1) {
    s32 command = -1;

    switch (arg1) {
    case 37:
    case 38:
        if (arg0->nested != 0) {
            arg0->nested[0x1B2] = 1;
        }
        break;
    case 9:
        arg0->flags |= 2;
        break;
    case 13:
        command = 0x76;
        break;
    case 14:
        command = 0x78;
        break;
    case 15:
        command = 0x77;
        arg0->flags |= 2;
        break;
    case 29:
    case 30:
    case 31:
    case 32: {
        s32 group = arg1 - 29;

        arg0->flags = 0x1E;
        if (group < 2) {
            arg0->flags &= ~0x14;
        } else {
            arg0->flags &= ~8;
        }
        if (group >> 1) {
            arg0->flags &= ~2;
        }
    }
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28: {
        s32 group = (arg1 - 17) >> 2;

        arg0->flags = 0x3E;
        switch (group) {
        case 0: arg0->flags &= ~4; break;
        case 1: arg0->flags &= ~8; break;
        case 2: arg0->flags &= ~0x10; break;
        }
        switch (arg1 - (group << 2) - 17) {
        case 1: arg0->flags &= ~2; break;
        case 2: arg0->flags &= ~0x20; break;
        case 3: arg0->flags &= ~0x22; break;
        }
    }
        break;
    }
    if (command != -1) {
        func_15083568((s32)arg0, command, 0.0f, 0);
    }
}
typedef struct {
    u8 *entries;
    u8 count;
    u8 pad5[3];
} GameAEB40EntryList;

extern GameAEB40EntryList D_80086CC4[];
s32 func_15083AC8(s32, s32, s32, s32, s32, s32, s32, s32, f32);
s32 func_15030AF4(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);

s32 func_15083568(s32 arg0, s32 arg1, f32 arg2, s32 arg3) {
    u8 *entry;
    s32 index;
    s32 result;
    u8 *entries;

    arg1 -= 1;
    result = 0;
    entries = D_80086CC4[arg1].entries;
    for (index = 0; index < D_80086CC4[arg1].count; index++) {
        entry = entries + index * 0x10;
        if (entry[3] == 0) {
            result = func_15083AC8(arg0, entry[1], entry[0], 0,
                                    entry[2], entry[4], entry[5], entry[6], arg2);
        } else {
            s32 special;

            if (entry[3] == 2) {
                special = entry[6];
            } else {
                special = -1;
            }
            result = func_15030AF4(arg0, entry[0], entry[1], entry[7],
                                   entry[4], entry[5], arg3, arg1 + 1,
                                   entry[2], entry + 8, special,
                                   entry[0xE], entry[0xF]);
        }
    }
    return result;
}

void func_150302F0(void *, s32);
u8 *func_1505F0AC(s32);
void func_15060F28(u8 *, s32);
extern GameAEB40State D_800CC2D0[];

void func_150836CC(void *arg0, s32 arg1) {
    s32 var_s1;
    u8 *temp_v0;
    GameAEB40EntryList *temp_s2;
    s32 first;

    func_150302F0(arg0, arg1);
    arg1 -= 1;
    temp_s2 = &D_80086CC4[arg1];
    first = (s32)temp_s2->entries;
    var_s1 = 0;
    if ((s32)temp_s2->count > 0) {
        arg1 = first;
        do {
            if (((u8 *)arg1)[3] == 0) {
                temp_v0 = func_1505F0AC(((u8 *)arg1)[0]);
                if ((temp_v0 != 0) &&
                    ((((s32)((u8 *)arg0 - (u8 *)&D_800CC2D0) / 812) + 1) ==
                     temp_v0[0x65])) {
                    func_15060F28(temp_v0, 0);
                }
            }
            var_s1 += 1;
            arg1 += 0x10;
        } while (var_s1 < (s32)temp_s2->count);
    }
}
extern u8 *D_800D1C90[];
extern u16 D_800C5A90[];
s32 func_1502B020(s32, s32, ...);
s32 func_15084D00(void *);

/* Semantic role: actor_assign_model.
 * Writes the mutable model byte at +4, handles model 0xFF, applies related
 * defaults, and updates the animation-model byte. A nonzero bank-0F route count
 * gates caching the resolved bank-02 ROM/archive address at +0x58; zero leaves
 * that cache unchanged.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void func_150837D4(s32 arg0, s32 arg1, s32 arg2) {
    u8 *state;

    state = (u8 *)&D_800CC2D0 + (arg0 * 0x32C);
    state[4] = arg1;
    if (arg1 == 0xFF) {
        *(s16 *)(state + 0xE4) = 0;
        *(s16 *)(state + 0xE6) = 0;
        *(s16 *)(state + 0xE8) = 0;
        *(s16 *)(state + 0xD2) = 0x46;
        *(s16 *)(state + 0xD4) = 0x46;
        *(s16 *)(state + 0xD6) = 0;
        *(s16 *)(state + 0x160) = 0;
        *(f32 *)(state + 0xC8) = 0.0f;
    } else {
        u8 *p;

        *(f32 *)(state + 0xC8) = (f32)*(s16 *)(D_800D1C90[arg1] + 6);
        func_15062BDC(state, *(f32 *)(state + 0x14C), *(f32 *)(state + 0x150));
        p = D_800D1C90[arg1];
        state[5] = p[0x12];
    }
    state[6] = func_15084D00(state);
    if (D_800C5A90[state[6]] != 0) {
        *(s32 *)(state + 0x58) = func_1502B020(0, 2, 2, state[6]);
    }
}
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_1505E650(u8 *, u16, f32, f32, f32, f32, s32);
extern u16 D_800C5A90[];
extern void *D_800D1588[];

/* arg1 is a word that func_1505E650's u16 parameter narrows (0x1508398C lhu $a1,0x2E($sp)): func_15083AC8 passes it
 * unnarrowed (0x15083D60 lw $a1,0x54($sp)). arg3 is the f32 scale func_1505E650 takes. */
s32 func_150838EC(u8 *arg0, s32 arg1, s32 arg2, f32 arg3) {
    u8 index;

    index = arg0[4];
    if (D_800D1588[index] == 0) {
        return 0;
    }
    if (D_800C5A90[index] == 0) {
        return 0;
    }
    *(void **)(arg0 + 0x2D0) = func_10003C40(0x3E0, 1, 2, 0);
    if (*(void **)(arg0 + 0x2D0) == 0) {
        return 1;
    }
    func_100226F0(*(void **)(arg0 + 0x2D0), 0x40);
    func_1505E650(arg0, arg1, arg3, 0.0f, 0.0f, 0.0f, arg2);
    return 0;
}
extern u8 *D_80086CAC[];
extern u8 *D_800D1C90[];

/* Semantic role: actor_apply_character_defaults (shared, not character-specific).
 * See docs/evidence/assets/naming/character_semantic_naming.md; keep the linked symbol stable.
 */
void func_150839B8(void *actor, s32 modelIndex, void *spawnRecord) {
    u16 spawnOverride;
    s32 value;
    u8 *defaults;

    value = modelIndex;
    if (value != 0xFF) {
        defaults = D_800D1C90[value];
        if (spawnRecord != 0) {
            spawnOverride = *(u16 *)((u8 *)spawnRecord + 0x2C);
            value = spawnOverride;
            if (spawnOverride == 0) {
                *(u16 *)((u8 *)actor + 0x10) = *(u16 *)(defaults + 0x2A);
            } else if (value == 1) {
                *(u16 *)((u8 *)actor + 0x10) = 0;
            } else {
                *(u16 *)((u8 *)actor + 0x10) = spawnOverride;
            }
            if (D_800BE9F0 == 0x1D) {
                *(u16 *)((u8 *)actor + 0x10) = 0x3E8;
            }
        } else {
            *(u16 *)((u8 *)actor + 0x10) = 0;
        }
        *(u8 *)((u8 *)actor + 0x13B) = defaults[0x39];
        *(s8 *)((u8 *)actor + 0x2CB) = *(s8 *)(defaults + 0x33);
        *(s32 *)((u8 *)actor + 0x2CC) = *(s32 *)(defaults + 0x34);
        *(u8 *)((u8 *)actor + 5) = defaults[0x12];
        *(u8 *)((u8 *)actor + 0x68) = defaults[0x3B];
        *(u8 *)((u8 *)actor + 0x69) = defaults[0x3C];
        *(s16 *)((u8 *)actor + 0x160) = *(s16 *)(defaults + 2);
        if (defaults[4] != 0) {
            *(u8 **)((u8 *)actor + 0x2C4) = D_80086CAC[defaults[5]];
            *(u8 *)((u8 *)actor + 0x2C8) = defaults[4];
        }
        *(u8 *)((u8 *)actor + 0x2C9) =
            defaults[0x38] + *(u8 *)((u8 *)actor + 0x2C8);
        if (defaults[0x29] != 0) {
            func_15036C70(actor);
        }
    }
}
s32 func_1503D660(s32, s32);
s32 func_1503D774(s32, s32);
u8 *func_1505ED34(void);
void func_150615DC(void *);
void func_150837D4(s32, s32, s32);
extern u8 D_800C35EA;
extern u8 D_800C3638;

typedef struct GameAEB40ModelDefaults {
    u8 unk_00[0xE];
    u16 unk_0E;
} GameAEB40ModelDefaults;

s32 func_15083AC8(s32 arg0, s32 arg1, s32 arg2, s32 arg3,
    s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 arg8) {
    GameAEB40State *parent;
    GameAEB40State *actor;
    s32 mode;
    s32 index;
    u32 restore;

    parent = (GameAEB40State *)arg0;
    func_1503D774(arg2, 0);
    func_1503D660(arg2, 0);
    actor = (GameAEB40State *)func_1505ED34();
    actor->unk_3B = 0xFF - (actor - (GameAEB40State *)&D_800CC2D0);
    actor->unk_AB = arg3;
    actor->unk_00 = arg4;
    func_150615DC(actor);
    actor->unk_232 = 1;
    actor->field_1CA = 1;
    actor->field_125 = 0xFF;
    actor->unk_65 = (parent - (GameAEB40State *)&D_800CC2D0) + 1;
    actor->unk_5C = arg1;
    actor->unk_123 = 1;
    actor->id = arg2;
    actor->unk_66 = parent->unk_66;
    // RULE-EXCEPTION: same-value store, the reference stores the cleared flags twice (0x15083BA0 and 0x15083BA4 sb $t0,0x66($s2)); a single `&=` scores 933, the statement written twice 565
    actor->unk_66 = (actor->unk_66 &= ~0x10);
    actor->unk_1DD[0] = parent->unk_1DD[0];
    actor->unk_1DD[1] = parent->unk_1DD[1];
    actor->unk_1DD[2] = parent->unk_1DD[1];
    actor->unk_1E0[0] = parent->unk_1E0[0];
    actor->unk_1E0[1] = parent->unk_1E0[1];
    actor->unk_1E0[2] = parent->unk_1E0[2];
    if (arg6 == 0) {
        actor->field_14C = 1.0f;
        actor->field_150 = 1.0f;
        actor->unk_154 = 1.0f;
        actor->unk_158 = 1.0f;
    } else {
        actor->field_14C = parent->field_14C;
        actor->field_150 = parent->field_150;
        actor->unk_154 = parent->unk_154;
        actor->unk_158 = parent->unk_158;
    }
    actor->unk_101 = arg6;
    actor->unk_AC = arg5;
    func_1503D774(arg2, 0);
    if (arg5 & 1) {
        actor->flags_F8 |= 0x4000;
        actor->unk_270 = actor->field_14C * (f32)((GameAEB40ModelDefaults *)D_800D1C90[arg2])->unk_0E;
    }
    mode = 0;
    if (arg5 & 2) {
        mode = 1;
    }
    for (index = 0; index <= D_80082FA0; index++) {
        actor->unk_304[index] = func_1515D480(1);
    }
    if (actor->unk_304[index - 1] != 0) {
        actor->unk_301 = 1;
    }
    actor->unk_314 = func_1515D440();
    if (D_800C35EA == 1) {
        restore = 1;
    } else {
        restore = 0;
    }
    if (restore != 0) {
        D_800C3638 = 0;
    }
    func_150839B8(actor, arg2, 0);
    func_150837D4(actor - (GameAEB40State *)&D_800CC2D0, arg2, 1);
    func_150838EC((u8 *)actor, arg7, mode, arg8);
    if (restore != 0) {
        D_800C3638 = 1;
    }
    return (s32)actor;
}
extern GameAEB40Config *D_800D20FC;
extern u8 D_800D2100;

s32 func_15083DA0(void) {
    s32 var_v0;
    s32 var_v1;
    s32 temp_v1;

    var_v1 = 1;
    var_v0 = 0;
    if ((s32) D_800D2100 > 0) {
        do {
            if (var_v1 == *(u8 *)((s32)D_800D20FC + (var_v0 * 0x30) + 0x28)) {
                var_v1 += 1;
                var_v0 = 0;
            }
            var_v0 += 1;
        } while (var_v0 < (s32) D_800D2100);
    }
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    return var_v1;
}
s32 func_15083E0C(u8 arg0) {
    s32 i;

    if (arg0 == 0) {
        return -1;
    }
    for (i = 0; i < D_800D2100; i++) {
        if (((GameAEB40Slot *)D_800D20FC)[i].id == arg0) {
            return (i + (GameAEB40Slot *)D_800D20FC) - (GameAEB40Slot *)D_800D20FC;
        }
    }
    return -1;
}
extern GameAEB40State D_800CC2D0[];
extern u8 D_800CC30B;
extern s32 D_800CC5FC;

void *func_15083E90(u8 arg0) {
    u8 *actor;
    s32 i;

    if (arg0 == 0) {
        return 0;
    }
    actor = (u8 *)&D_800CC2D0;
    for (i = 0; i < 0x1A; i++, actor += 0x32C) {
        if ((*(s32 *)actor != 0) && (arg0 == actor[0x3B])) {
            return actor;
        }
    }
    return 0;
}
/* Call context: func_15083E90: unique active project prototype */
void *func_15083E90(u8 arg0);

s32 func_15083FB0(u8 arg0) {
    void *temp_v0;

    temp_v0 = func_15083E90(arg0);
    if (temp_v0 != 0) {
        return (s32) ((u8 *)temp_v0 - (u8 *)&D_800CC2D0) / 0x32C;
    }
    return -1;
}
extern s32 *func_1505EEF4(s32 arg0);

s32 func_15084000(s32 arg0) {
    s32 *temp_v0;

    temp_v0 = func_1505EEF4(arg0);
    if (temp_v0 != 0) {
        return (s32) ((u8 *) temp_v0 - (u8 *) &D_800CC2D0) / 0x32C;
    }
    return -1;
}
void func_10004074(s32);
void func_10023A10(void *, void *, s32);
extern u16 D_800C57A0[];
extern u8 D_800CC0E8[];
extern void *D_800D19A0[];
extern u8 D_800D1F80[];

s32 func_15084044(GameAEB40State *arg0, s32 arg1) {
    GameAEB40Config *config;
    s32 mode;
    s32 size;
    s32 i;
    s16 parent;
    u8 model;
    s32 failed;

    parent = arg0->unk_65;
    if (parent != 0) {
        config = ((GameAEB40State *)&D_800CC2D0)[parent - 1].unk_144;
    } else {
        config = arg0->unk_144;
    }
    model = arg0->field_2C4[arg1];
    mode = (config != NULL) ? config->unk_10 & 3 : 0;
    if (model == 0) {
        mode = 2;
    }
    if (arg0->unk_28C[arg1][0] != 0 && arg0->unk_28C[arg1][1] != 0) {
        return 0;
    }
    if (D_800D19A0[model] == NULL) {
        return 0;
    }
    failed = 0;
    if (mode == 0) {
        arg0->unk_28C[arg1][0] = arg0->unk_28C[arg1][1] = (s32)D_800D19A0[model];
        D_800D1F80[model] += 2;
    } else if (mode == 1) {
        if (arg0->unk_28C[arg1][0] == 0 || arg0->unk_28C[arg1][0] == (s32)D_800D19A0[model]) {
            if (D_800D1F80[model] != 0) {
                size = D_800C57A0[model] * 0x10;
                arg0->unk_28C[arg1][0] = (s32)func_10003C40(size, 1, 2, 2);
                if (arg0->unk_28C[arg1][0] == 0) {
                    failed = 1;
                } else {
                    if (arg0->unk_28C[arg1][0] != 0) {
                        func_10023A10(D_800D19A0[model], (void *)arg0->unk_28C[arg1][0], size);
                    } else {
                        arg0->unk_28C[arg1][0] = (s32)D_800D19A0[model];
                    }
                }
            } else {
                arg0->unk_28C[arg1][0] = arg0->unk_28C[arg1][1] = (s32)D_800D19A0[model];
                D_800D1F80[model] += 2;
            }
        }
        arg0->unk_28C[arg1][1] = arg0->unk_28C[arg1][0];
    } else if (mode == 2) {
        for (i = 0; i < 2; i++) {
            if (arg0->unk_28C[arg1][i] == 0 || arg0->unk_28C[arg1][i] == (s32)D_800D19A0[model] ||
                (i == 1 && arg0->unk_28C[arg1][0] == arg0->unk_28C[arg1][1])) {
                if (D_800D1F80[model] != 0) {
                    size = D_800C57A0[model] * 0x10;
                    arg0->unk_28C[arg1][i] = (s32)func_10003C40(size, 1, 2, 2);
                    if (arg0->unk_28C[arg1][i] == 0) {
                        failed = 1;
                        if (i == 1) {
                            if (arg0->unk_28C[arg1][0] != (s32)D_800D19A0[model]) {
                                func_10004074(arg0->unk_28C[arg1][0]);
                            } else {
                                D_800D1F80[model] -= 1;
                            }
                            arg0->unk_28C[arg1][0] = 0;
                        }
                        break;
                    }
                    if (arg0->unk_28C[arg1][i] != 0) {
                        func_10023A10(D_800D19A0[model], (void *)arg0->unk_28C[arg1][i], size);
                    } else {
                        arg0->unk_28C[arg1][i] = (s32)D_800D19A0[model];
                    }
                } else {
                    arg0->unk_28C[arg1][i] = (s32)D_800D19A0[model];
                    D_800D1F80[model] += 1;
                }
            }
        }
    }
    return failed;
}
void func_150843AC(GameAEB40State *, s32);

void func_1508434C(GameAEB40State *arg0) {
    s32 index;
    s32 count;

    count = arg0->field_2C9;
    if (count == 0) {
        count = 1;
    }
    index = 0;
    if (count > 0) {
        do {
            func_150843AC(arg0, index);
            index += 1;
        } while (index != count);
    }
}
void func_100043B4(s32, s32);
extern void *D_800D19A0[];
extern u8 D_800D1F80[];

void func_150843AC(GameAEB40State *arg0, s32 arg1) {
    s32 i;
    s32 resource;
    u8 resource_index;

    if ((((s32 (*)[2])((u8 *)arg0 + 0x28C))[arg1][0] != 0) ||
        (((s32 (*)[2])((u8 *)arg0 + 0x28C))[arg1][1] != 0)) {
        resource_index = arg0->field_2C4[arg1];
        for (i = 0; i < 2; i++) {
            resource = ((s32 (*)[2])((u8 *)arg0 + 0x28C))[arg1][i];
            if (resource == 0) {
                continue;
            }
            if (resource != (s32)D_800D19A0[resource_index]) {
                func_100043B4(resource, 3);
            } else {
                D_800D1F80[resource_index] -= 1;
            }
            ((s32 (*)[2])((u8 *)arg0 + 0x28C))[arg1][i] = 0;
        }
    }
}
s32 func_1503D660(s32, s32);
s32 func_1503D774(s32, s32);
extern u8 *D_80086CAC[];
extern u8 *D_800D1C90[];

/* Semantic role: actor_load_representation_resources.
 * Load bank-11 defaults and bank-0F routes for the spawn model's representation
 * list. arg1 is unused here; arg2 is forwarded without assigning it a role.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void func_15084488(u8 *spawnRecord, s32 arg1, s32 arg2) {
    s32 modelCount;
    s32 modelOffset;
    u8 *defaults;
    u8 *modelEntry;
    u8 *modelIndices;
    u8 modelIndex;

    modelIndex = spawnRecord[4];
    if (modelIndex != 0xFF) {
        func_1503D774(modelIndex, arg2);
        defaults = D_800D1C90[modelIndex];
        modelIndices = spawnRecord + 4;
        modelCount = defaults[4];
        if (modelCount == 0) {
            modelCount = 1;
        } else {
            modelIndices = D_80086CAC[defaults[5]];
        }
        modelOffset = 0;
        modelEntry = modelIndices;
        modelCount += defaults[0x38];
        if (modelCount > 0) {
            do {
                func_1503D774(*modelEntry, arg2);
                func_1503D660(*modelEntry, arg2);
                modelOffset++;
                modelEntry++;
            } while (modelOffset != modelCount);
        }
    }
}
extern void *D_800C5C08[];
extern s32 D_800C6070[];
extern s32 D_800C6360[];

void func_15084558(GameAEB40State *arg0) {
    GameAEB40State *other;
    u8 *entries;
    u8 n;
    s32 self;
    s32 count;
    u8 *list;
    s32 model;
    s32 i;
    s32 j;
    s32 k;
    s32 freeShared;
    s32 freeRoute;
    s32 freeDefaults;
    s32 duplicate;
    u8 *route;
    u8 *defaults;

    model = arg0->id;
    if (model != 0xFF && D_800D19A0[model] != NULL) {
        count = arg0->field_2C9;
        list = arg0->field_2C4;
        func_1508434C(arg0);
        self = arg0 - D_800CC2D0;
        for (i = 0; i < count; i++) {
            freeShared = 1;
            freeRoute = 1;
            freeDefaults = 1;
            // RULE-EXCEPTION: compiler-deleted statement, the reference keeps the j < i counting loop with no body
            // (0x15084604..0x15084648) and one more named home (frame 0x90); without the flag the frame is 0x88
            // (score 110), without the loop the score is 3422
            duplicate = 0;
            for (j = 0; j < i; j++) {
                if (list[j] == list[i]) {
                    duplicate = 1;
                }
            }
            for (j = 0; j < 25; j++) {
                if (j != self) {
                    other = &D_800CC2D0[j];
                    if (other->unk_00 != 0 && other->id != 0xFF && other->unk_05 != 2) {
                        n = other->field_2C9;
                        entries = other->field_2C4;
                        for (k = 0; k < n; k++) {
                            if (entries[k] == list[i]) {
                                freeShared = 0;
                            }
                            if (D_800D1588[entries[k]] == D_800D1588[list[i]] && D_800D1588[entries[k]] != NULL) {
                                freeRoute = 0;
                            }
                            if (D_800D1C90[entries[k]] == D_800D1C90[list[i]] && D_800D1C90[entries[k]] != NULL) {
                                freeDefaults = 0;
                            }
                        }
                    }
                }
            }
            if (freeRoute) {
                if (D_800D1588[list[i]] != NULL) {
                    route = D_800D1588[list[i]];
                    func_100043B4((s32)(route - 0x10), 3);
                    for (k = 0; k < 187; k++) {
                        if (route == D_800D1588[k]) {
                            D_800D1588[k] = NULL;
                        }
                    }
                }
            }
            if (freeDefaults) {
                defaults = D_800D1C90[list[i]];
                if (defaults != NULL) {
                    defaults -= 0x10;
                    func_100043B4((s32)defaults, 3);
                    D_800D1C90[list[i]] = NULL;
                }
            }
            if (freeShared) {
                if (D_800D19A0[list[i]] != NULL) {
                    if (D_800C5C08[model] != NULL) {
                        func_10004074((s32)D_800C5C08[model]);
                        D_800C5C08[model] = NULL;
                        func_10004074(D_800C6070[model]);
                        D_800C6070[model] = 0;
                    }
                    if (D_800C6360[model] != 0) {
                        func_10004074(D_800C6360[model]);
                        D_800C6360[model] = 0;
                    }
                }
            }
        }
    }
}
/* Semantic role: actor_get_override_or_base_representation_model.
 * Override selector zero uses the first model, not the applied ordinal at +1C8.
 * Nonzero selectors are one-based; no sentinel or bounds normalization occurs.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
s32 func_150849A0(void *actor) {
    u8 representationOverrideSelector;

    representationOverrideSelector = *(u8 *)((u8 *)actor + 0x1C9);
    if (representationOverrideSelector != 0) {
        return *(*(u8 **)((u8 *)actor + 0x2C4) + representationOverrideSelector - 1);
    }
    return **(u8 **)((u8 *)actor + 0x2C4);
}
/* Semantic role: actor_get_override_or_last_automatic_model.
 * A nonzero override selects its one-based entry; otherwise use the last
 * automatic entry, or entry zero when the automatic count is zero.
 * Optionally output that ordinal; no sentinel or bounds normalization occurs.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
u8 func_150849CC(u8 *arg0, s32 *arg1) {
    s32 index;

    if (arg0[0x1C9]) {
        index = arg0[0x1C9] - 1;
    } else if (arg0[0x2C8]) {
        index = arg0[0x2C8] - 1;
    } else {
        index = 0;
    }
    if (arg1) {
        *arg1 = index;
    }
    return *(*(u8 **)(arg0 + 0x2C4) + index);
}
void func_10004074(s32);
void func_1510D720(s32);
extern u8 *D_800C5338[];
extern u16 D_800C5628[];
extern void *D_800C5C08[];
extern u8 D_800D2040[];

void func_15084A18(void) {
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    u8 *entry;
    GameAEB40State *actor;

    for (i = 0; i < 0xBB; i++) {
        if (D_800D2040[i] == 0xFF || D_800D2040[i] == 0) {
            continue;
        }
        if (D_800D2040[i] == 1 && D_800D19A0[i] != NULL && D_800C5C08[i] == 0) {
            for (n = 0; n < 0x19; n++) {
                actor = (GameAEB40State *)((u8 *)&D_800CC2D0 + n * 0x32C);
                if (*(s32 *)actor != 0) {
                    for (j = 0; j < actor->field_2C9; j++) {
                        for (k = 0; k < 2; k++) {
                            if (((void *(*)[2])((u8 *)actor + 0x28C))[j][k] == D_800D19A0[i]) {
                                ((void *(*)[2])((u8 *)actor + 0x28C))[j][k] = NULL;
                            }
                        }
                        if (i == actor->field_2C4[j]) {
                            func_150843AC(actor, j);
                        }
                    }
                }
            }
            entry = D_800C5338[i];
            for (k = 0; k < D_800C5628[i]; k++) {
                if (*(u32 *)(entry + k * 0xC) >= 0x10000000U) {
                    func_1510D720(*(s32 *)(entry + k * 0xC + 4));
                }
            }
            func_10004074((s32)((u8 *)D_800D19A0[i] - 0x38));
            D_800D1F80[i] = 0;
            D_800D19A0[i] = NULL;
        }
        D_800D2040[i]--;
    }
}

void func_15084C30(void *arg0) {
    struct {
        u32 pad;
        void *ptr;
    } local;
    f32 value;

    if (*(u8 *)((u8 *)arg0 + 4) == 0x94) {
        local.ptr = *(void **)((u8 *)arg0 + 0x2D0);
        value = (f32)(func_150ADA20() % (u32)(s32)*(f32 *)((u8 *)local.ptr + 0x18));
        *(f32 *)((u8 *)local.ptr + 8) = value;
    }
}
extern u8 D_800BE590;
extern u16 D_800BE598;

s32 func_15084CB0(s32 arg0) {
    s32 i;
    s32 result;

    result = 0;
    for (i = 0; i < D_800BE590; i++) {
        if (arg0 == (&D_800BE598)[i]) {
            result = i;
            break;
        }
    }
    return result;
}

typedef s32 (*GameAEB40Filter)(GameAEB40State *, void *, s32);

/* Model index lists and command entry lists in this unit's .rodata. */
extern u8 D_8009CDD0[], D_8009CDD8[], D_8009CDE0[], D_8009CDE8[], D_8009CDEC[], D_8009CDF0[];
extern u8 D_8009CE00[], D_8009CE10[], D_8009CE20[], D_8009CE30[], D_8009CE40[], D_8009CE50[];
extern u8 D_8009CE60[], D_8009CE70[], D_8009CE80[], D_8009CE90[], D_8009CEA0[], D_8009CEB0[];
extern u8 D_8009CEC0[], D_8009CED0[], D_8009CEF0[], D_8009CF10[], D_8009CF20[], D_8009CF30[];
extern u8 D_8009CF40[], D_8009CF50[], D_8009CF60[], D_8009CF70[], D_8009CF80[], D_8009CF90[];
extern u8 D_8009CFA0[], D_8009CFB0[], D_8009CFC0[], D_8009CFD0[], D_8009CFE0[], D_8009CFF0[];
extern u8 D_8009D000[], D_8009D010[], D_8009D020[], D_8009D030[], D_8009D040[], D_8009D050[];
extern u8 D_8009D060[], D_8009D070[], D_8009D080[], D_8009D090[], D_8009D0A0[], D_8009D0B0[];
extern u8 D_8009D0C0[], D_8009D0D0[], D_8009D0E0[], D_8009D0F0[], D_8009D100[], D_8009D110[];
extern u8 D_8009D120[], D_8009D130[], D_8009D140[], D_8009D150[], D_8009D160[], D_8009D170[];
extern u8 D_8009D180[], D_8009D190[], D_8009D1A0[], D_8009D1B0[], D_8009D1C0[], D_8009D1D0[];
extern u8 D_8009D1E0[], D_8009D1F0[], D_8009D200[], D_8009D210[], D_8009D220[], D_8009D230[];
extern u8 D_8009D240[], D_8009D250[], D_8009D260[], D_8009D270[], D_8009D280[], D_8009D290[];
extern u8 D_8009D2A0[], D_8009D2B0[], D_8009D2C0[], D_8009D2D0[], D_8009D2E0[], D_8009D2F0[];
extern u8 D_8009D300[], D_8009D310[], D_8009D320[], D_8009D330[], D_8009D340[], D_8009D350[];
extern u8 D_8009D360[], D_8009D370[], D_8009D380[], D_8009D390[], D_8009D3A0[], D_8009D3B0[];
extern u8 D_8009D3C0[], D_8009D3D0[], D_8009D3E0[], D_8009D3F0[], D_8009D400[], D_8009D410[];
extern u8 D_8009D420[], D_8009D430[], D_8009D440[], D_8009D450[], D_8009D470[], D_8009D480[];
extern u8 D_8009D490[], D_8009D4A0[], D_8009D4B0[], D_8009D4C0[], D_8009D4D0[], D_8009D4E0[];
extern u8 D_8009D4F0[], D_8009D500[], D_8009D510[], D_8009D520[], D_8009D530[], D_8009D540[];
extern u8 D_8009D550[], D_8009D560[], D_8009D570[], D_8009D580[], D_8009D590[], D_8009D5A0[];
extern u8 D_8009D5B0[], D_8009D5C0[], D_8009D5D0[], D_8009D5E0[], D_8009D5F0[], D_8009D600[];
extern u8 D_8009D610[], D_8009D620[], D_8009D630[], D_8009D640[], D_8009D650[], D_8009D660[];
extern u8 D_8009D670[], D_8009D680[], D_8009D690[], D_8009D6A0[], D_8009D6B0[], D_8009D6C0[];
extern u8 D_8009D6D0[], D_8009D6E0[], D_8009D6F0[], D_8009D700[], D_8009D710[], D_8009D720[];
extern u8 D_8009D730[], D_8009D740[], D_8009D750[], D_8009D760[], D_8009D770[], D_8009D780[];
extern u8 D_8009D790[], D_8009D7A0[], D_8009D7B0[], D_8009D7C0[], D_8009D7D0[], D_8009D7E0[];
extern u8 D_8009D7F0[], D_8009D800[], D_8009D810[], D_8009D820[], D_8009D830[], D_8009D840[];
extern u8 D_8009D850[], D_8009D860[], D_8009D870[], D_8009D880[], D_8009D890[], D_8009D8A0[];
extern u8 D_8009D8B0[], D_8009D8C0[], D_8009D8D0[], D_8009D8E0[], D_8009D8F0[], D_8009D900[];

/*
 * This unit's complete .data section, 0x80086C90-0x8008723C plus
 * end-of-object padding to 0x80087240, in address order. game_200930 reads
 * D_80086C90 and game_981E0 reads D_80086CAC; both keep their extern.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Hit filters func_15081690 calls by index; handlers of later units. */
s32 (*D_80086C90[])(GameAEB40State *, void *, s32) = {
    (GameAEB40Filter)func_150FC930,
    (GameAEB40Filter)func_150FF6B4,
    (GameAEB40Filter)func_151C6290,
    (GameAEB40Filter)func_151C1940,
    (GameAEB40Filter)func_150EF784,
};
/* Unreferenced by native code; two zero words. */
s32 D_80086CA4[] = { 0, 0 };
/* Model index lists, indexed by the defaults byte at +5. */
u8 *D_80086CAC[] = {
    NULL, D_8009CDD0, D_8009CDE0, D_8009CDD8, D_8009CDE8, D_8009CDEC,
};
/* Command entry lists (16-byte entries) and their counts. */
GameAEB40EntryList D_80086CC4[] = {
    { D_8009CDF0, 1 }, { D_8009CE20, 1 }, { D_8009CE30, 1 },
    { D_8009CE40, 1 }, { D_8009CE50, 1 }, { D_8009CE60, 1 },
    { D_8009CE70, 1 }, { D_8009CE80, 1 }, { D_8009CE90, 1 },
    { D_8009CEB0, 1 }, { D_8009CED0, 2 }, { D_8009CEA0, 1 },
    { D_8009CEC0, 1 }, { D_8009CEF0, 2 }, { D_8009CF10, 1 },
    { D_8009CF20, 1 }, { D_8009D260, 1 }, { D_8009CE10, 1 },
    { D_8009D270, 1 }, { D_8009D540, 1 }, { D_8009CF30, 1 },
    { D_8009CFB0, 1 }, { D_8009D570, 1 }, { D_8009D530, 1 },
    { D_8009D500, 1 }, { D_8009D2F0, 1 }, { D_8009D5C0, 1 },
    { D_8009D290, 1 }, { D_8009CF40, 1 }, { D_8009CF50, 1 },
    { D_8009D000, 1 }, { D_8009D010, 1 }, { D_8009D4D0, 1 },
    { D_8009D1D0, 1 }, { D_8009D1E0, 1 }, { D_8009CFC0, 1 },
    { D_8009D5A0, 1 }, { D_8009D5B0, 1 }, { D_8009D180, 1 },
    { D_8009D190, 1 }, { D_8009D1B0, 1 }, { D_8009D1C0, 1 },
    { D_8009D280, 1 }, { D_8009CFF0, 1 }, { D_8009D590, 1 },
    { D_8009D3B0, 1 }, { D_8009D1A0, 1 }, { D_8009D8C0, 1 },
    { D_8009D370, 1 }, { D_8009D380, 1 }, { D_8009D170, 1 },
    { D_8009D5D0, 1 }, { D_8009D020, 1 }, { D_8009D470, 1 },
    { D_8009D030, 1 }, { D_8009D450, 2 }, { D_8009D3C0, 1 },
    { D_8009D040, 1 }, { D_8009D050, 1 }, { D_8009D3E0, 1 },
    { D_8009D420, 1 }, { D_8009D400, 1 }, { D_8009D410, 1 },
    { D_8009D080, 1 }, { D_8009D070, 1 }, { D_8009D090, 1 },
    { D_8009D130, 1 }, { D_8009D1F0, 1 }, { D_8009D220, 1 },
    { D_8009D140, 1 }, { D_8009D160, 1 }, { D_8009D230, 1 },
    { D_8009D240, 1 }, { D_8009D250, 1 }, { D_8009D0F0, 1 },
    { D_8009D120, 1 }, { D_8009D0A0, 1 }, { D_8009D0C0, 1 },
    { D_8009D390, 1 }, { D_8009D0D0, 1 }, { D_8009D3D0, 1 },
    { D_8009D0E0, 1 }, { D_8009D100, 1 }, { D_8009D110, 1 },
    { D_8009D3A0, 1 }, { D_8009D4A0, 1 }, { D_8009D4B0, 1 },
    { D_8009D4E0, 1 }, { D_8009D510, 1 }, { D_8009D550, 1 },
    { D_8009D2A0, 1 }, { D_8009D520, 1 }, { D_8009D560, 1 },
    { D_8009D150, 1 }, { D_8009D5E0, 1 }, { D_8009D5F0, 1 },
    { D_8009D580, 1 }, { D_8009D600, 1 }, { D_8009D720, 1 },
    { D_8009D710, 1 }, { D_8009D200, 1 }, { D_8009D210, 1 },
    { D_8009D320, 1 }, { D_8009D300, 1 }, { D_8009D360, 1 },
    { D_8009D610, 1 }, { D_8009D620, 1 }, { D_8009D630, 1 },
    { D_8009D640, 1 }, { D_8009D8D0, 1 }, { D_8009D8E0, 1 },
    { D_8009D650, 1 }, { D_8009D6E0, 1 }, { D_8009D6F0, 1 },
    { D_8009D700, 1 }, { D_8009D310, 1 }, { D_8009D340, 1 },
    { D_8009D660, 1 }, { D_8009D670, 1 }, { D_8009D680, 1 },
    { D_8009D690, 1 }, { D_8009D6D0, 1 }, { D_8009D6A0, 1 },
    { D_8009D6C0, 1 }, { D_8009D730, 1 }, { D_8009D740, 1 },
    { D_8009D750, 1 }, { D_8009D760, 1 }, { D_8009D770, 1 },
    { D_8009D440, 1 }, { D_8009CE00, 1 }, { D_8009D8A0, 1 },
    { D_8009D780, 1 }, { D_8009D480, 1 }, { D_8009D8B0, 1 },
    { D_8009D0B0, 1 }, { D_8009D790, 1 }, { D_8009D7A0, 1 },
    { D_8009D7B0, 1 }, { D_8009CFA0, 1 }, { D_8009CF80, 1 },
    { D_8009D7D0, 1 }, { D_8009D330, 1 }, { D_8009D350, 1 },
    { D_8009CF90, 1 }, { D_8009CFE0, 1 }, { D_8009D430, 1 },
    { D_8009D7E0, 1 }, { D_8009D7F0, 1 }, { D_8009D810, 1 },
    { D_8009D830, 1 }, { D_8009D840, 1 }, { D_8009D860, 1 },
    { D_8009D870, 1 }, { D_8009D880, 1 }, { D_8009D890, 1 },
    { D_8009D850, 1 }, { D_8009D3F0, 1 }, { D_8009D490, 1 },
    { D_8009D4C0, 1 }, { D_8009D6B0, 1 }, { D_8009D800, 1 },
    { D_8009D820, 1 }, { D_8009CF60, 1 }, { D_8009CF70, 1 },
    { D_8009D4F0, 1 }, { D_8009D8F0, 1 }, { D_8009D2B0, 1 },
    { D_8009D2D0, 1 }, { D_8009D2E0, 1 }, { D_8009D2C0, 1 },
    { D_8009D060, 1 }, { D_8009D7C0, 1 }, { D_8009CFD0, 1 },
    { D_8009D900, 1 },
};
