#include "types.h"
#include "game_functions.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_15BD90.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

typedef struct Game15BD90Node {
    s16 x;
    s16 y;
    s16 z;
    u8 unk6[3];
    u8 links[5];
    u8 unkE[2];
} Game15BD90Node;

typedef struct Game15BD90Point {
    s16 x;
    s16 y;
    s16 z;
    u8 unk6[0x12];
} Game15BD90Point;

typedef struct Game15BD90State {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA[6];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
} Game15BD90State;

typedef struct Game15BD90Command {
    u32 type;
    s16 unk4;
    s16 unk6;
    u32 unk8;
    u8 unkC[4];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u8 unk16[6];
    u32 unk1C;
    u32 unk20;
    u8 unk24[0x10];
    s16 unk34;
    s16 unk36;
} Game15BD90Command;

typedef struct Game15BD90Actor {
    u8 pad0[0x2C];
    s32 mode;
    u8 pad30[0x54];
    s32 flags;
    u8 pad88[0xAC];
    s32 field134;
    u8 pad138[0x58];
    f32 field190;
    u8 unk194[0x20];
    s16 unk1B4;
    u8 unk1B6[0xE];
    s16 unk1C4;
    u8 unk1C6[0x1A];
    s16 unk1E0;
    u8 unk1E2[0xE];
    s16 unk1F0;
    u8 unk1F2[0x4A];
    u8 unk23C;
    u8 unk23D;
    u8 unk23E[0x34];
    s16 unk272;
    s16 unk274;
    u8 unk276[2];
    f32 unk278;
    Vec3f unk27C;
    Vec3f unk288;
    u8 unk294[0x10];
    Vec3f unk2A4;
    u8 unk2B0[0x48];
    Vec3f unk2F8;
    u8 unk304[0x44];
    f32 unk348;
    f32 unk34C;
    u8 unk350[0x1C];
    u16 *unk36C;
    f32 unk370;
    f32 unk374;
    u8 unk378[4];
    f32 unk37C;
    u8 unk380[4];
    f32 unk384;
    u8 unk388[0x14];
    f32 unk39C;
    u8 unk3A0[0x30];
    struct CameraCameraTarget *target;
    struct127 *unk3D4;
    u8 unk3D8[0x204];
    f32 unk5DC;
    u8 unk5E0[0x10];
    s32 unk5F0;
    u8 unk5F4[0x20];
    Vec3f *unk614;
    Vec3f unk618;
    u8 unk624[4];
    s32 unk628;
    f32 unk62C;
    u8 unk630[0x40];
    f32 unk670;
    u8 unk674[0x54];
    s32 unk6C8;
    Game15BD90State state;
    Game15BD90Command command;
    s32 unk734;
    s32 unk738;
    s16 unk73C;
    u8 unk73E[0x76];
    f32 unk7B4;
    u8 unk7B8[0x138];
    f32 unk8F0;
    f32 unk8F4;
    f32 unk8F8;
    f32 unk8FC;
    f32 unk900;
    f32 unk904;
    f32 unk908;
    f32 unk90C;
    f32 unk910;
    f32 unk914;
    f32 unk918;
    f32 unk91C;
    u16 unk920;
    u8 unk922[2];
    f32 unk924;
    f32 unk928;
    u8 unk92C;
    u8 unk92D[0x1B];
    s8 unk948;
} Game15BD90Actor;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_15048F20(void *, void *, void *);
void func_15049148(void *, f32, void *);
void func_150491EC(void *, void *, void *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
struct127 *func_1505EEF4(s32);
s32 func_15083E0C(u8);
s32 func_15085DF8(f32, f32, f32, s8, s8);
f32 func_150AD780(f32);
f32 func_150AD78C(f32);
f32 func_150AD900(void *, void *);
void func_15124C38(void *, f32 *);
void func_151254F4(void *, s32);
void func_15125594(void *);
void func_151287E0(void *, f32 *, f32 *);
void func_1512DD50(u8 *);
void func_1512E140(void *);
void func_1512FE00(Game15BD90Actor *arg0, s32 arg1);
extern struct127 D_800CC2D0[];
extern Game15BD90Node *D_800D2350;
extern Game15BD90Point *D_800DC020;
extern Game15BD90Point *D_800DC024;

void func_1512E8E0(Game15BD90Actor *arg0) {
    Game15BD90Command *command;
    Game15BD90State *state;
    s32 id;

    if (arg0->mode & 0x100) {
        return;
    }
    if (arg0->unk73C != 0) {
        return;
    }
    func_151239CC(arg0, 0xD);
    command = &arg0->command;
    state = &arg0->state;
    if (arg0->mode & 0x40000) {
        return;
    }
    if (state->unk2 != command->unk4) {
        arg0->unk92C = 0;
        state->unk2 = command->unk4;
        state->unk6 = 0;
        func_151239CC(arg0, 0xC);
        func_151239CC(arg0, 0xD);
        func_151239CC(arg0, 2);
        func_151239CC(arg0, 7);
    }
    if (command->type != 4 && arg0->unk3D4->unk120 != 0 && arg0->unk92C == 0) {
        state->unk6 = 1;
    }
    if (state->unk6 != 0) {
        func_151239CC(arg0, 0xC);
    }
    if (arg0->state.unk0 != 0 && state->unk6 == 0 && state->unk8 == 0) {
        state->unk4 = command->type;
        if (command->type != 10) {
            func_1512FE00(arg0, command->unk8);
        }
        if (command->type == 4) {
            arg0->unk272 = -1;
            arg0->unk6C8 = 1;
            arg0->unk1C4 = arg0->unk1B4;
            arg0->unk1F0 = arg0->unk1E0;
            return;
        }
        if (command->type == 7) {
            s32 i;
            f32 bestDist;
            Vec3f offset;
            Vec3f edge;
            Vec3f projection;
            Vec3f pos;
            Vec3f other;
            // RULE-EXCEPTION: uninitialised read of best, asm stores 0x7C($sp) only at 0x1512EC08 (sw $at, 0x0($t2)) inside the if; read at 0x1512EEE8 (lwc1 $ft3, 0x7C($sp))
            Vec3f best;
            Vec3f point;
            f32 dist;
            Game15BD90Node *node;
            s32 index;

            index = func_15085DF8(arg0->unk2F8.x, arg0->unk2F8.y, arg0->unk2F8.z, 7, 0);
            node = &D_800D2350[index];
            bestDist = 1e14f;
            if (arg0->mode & 0x100) {
                return;
            }
            pos.x = node->x;
            pos.y = node->y;
            pos.z = node->z;
            func_15048F90(&pos, &arg0->unk2F8, &offset);
            for (i = 0; i < 5; i++) {
                u8 next = node->links[i];

                if (next != 0xFF) {
                    other.x = D_800D2350[next].x;
                    other.y = D_800D2350[next].y;
                    other.z = D_800D2350[next].z;
                    func_150491EC(&pos, &other, &edge);
                    func_15049148(&edge, func_150AD900(&edge, &offset), &projection);
                    func_15048F20(&pos, &projection, &point);
                    dist = (arg0->unk2F8.x - point.x) * (arg0->unk2F8.x - point.x) +
                           (arg0->unk2F8.y - point.y) * (arg0->unk2F8.y - point.y) +
                           (arg0->unk2F8.z - point.z) * (arg0->unk2F8.z - point.z);
                    if (dist < bestDist) {
                        bestDist = dist;
                        best = point;
                    }
                }
            }
            if (func_15123934(arg0, arg0->mode, 0, arg0->field134, 0xC) != 0) {
                arg0->unk6C8 = 1;
                arg0->flags &= 0x7FFFFFF9;
                arg0->unk920 = command->unk8;
                arg0->unk924 = command->unk1C;
                arg0->unk928 = command->unk20;
                if (arg0->unk920 & 1) {
                    arg0->flags |= 4;
                }
                if (arg0->unk920 & 2) {
                    arg0->flags |= 2;
                }
                if (arg0->unk920 & 7) {
                    arg0->flags |= 0x20000;
                }
                arg0->unk92C = 1;
            }
            if (arg0->unk920 & 0x20) {
                arg0->flags |= 8;
            } else {
                arg0->flags &= ~8;
            }
            arg0->unk910 = 1.5f;
            arg0->unk914 = 2.5f;
            if ((arg0->unk920 & 2) && (*arg0->unk36C & 7)) {
                arg0->flags |= 8;
                arg0->unk910 *= 0.25f;
                arg0->unk914 *= 0.25f;
            } else if (arg0->unk920 & 0x40) {
                if (((struct127 *)arg0->target)->xz_velocity > 30.0f) {
                    arg0->unk910 *= 7.0f;
                    arg0->unk914 *= 7.0f;
                } else {
                    arg0->unk910 *= 4.0f;
                    arg0->unk914 *= 4.0f;
                }
                arg0->flags |= 0x20000;
            }
            if (arg0->unk23C) {
                arg0->unk918 = 0.0f;
                arg0->unk908 = arg0->unk910;
                arg0->unk91C = 0.0f;
                arg0->unk90C = arg0->unk914;
            } else {
                func_150495B0(&arg0->unk908, arg0->unk910, &arg0->unk918, 1.5f, 2.0f, arg0->unk7B4);
                func_150495B0(&arg0->unk90C, arg0->unk914, &arg0->unk91C, 1.5f, 2.0f, arg0->unk7B4);
            }
            if (!(arg0->unk920 & 0x10)) {
                if (arg0->unk23C) {
                    arg0->unk8F4 = 0.0f;
                    arg0->unk904 = 0.0f;
                    arg0->unk2F8.x = best.x;
                    arg0->unk2F8.z = best.z;
                } else {
                    func_150495B0(&arg0->unk2F8.x, best.x, &arg0->unk8F4, arg0->unk908, arg0->unk90C, arg0->unk7B4);
                    func_150495B0(&arg0->unk2F8.z, best.z, &arg0->unk904, arg0->unk908, arg0->unk90C, arg0->unk7B4);
                }
            }
            if (!(arg0->unk920 & 8)) {
                if (arg0->unk23C) {
                    arg0->unk2F8.y = best.y;
                    arg0->unk8FC = 0.0f;
                } else {
                    func_150495B0(&arg0->unk2F8.y, best.y, &arg0->unk8FC, arg0->unk908, arg0->unk90C, arg0->unk7B4);
                }
            }
            func_15125594(arg0);
            arg0->unk924 = command->unk1C;
            arg0->unk928 = command->unk20;
            arg0->unk374 = arg0->unk924;
            arg0->unk348 = arg0->unk928;
            if (arg0->unk920 & 4) {
                arg0->unk734 = command->unk4 | 0x4000;
                arg0->unk738 = 1;
            }
            return;
        }
        if (command->type == 5) {
            if (func_15123934(arg0, 0x40, 0, 0, 0xC) != 0) {
                arg0->flags &= ~0xE;
                arg0->flags |= 0x200;
                arg0->unk27C = arg0->unk2F8;
            }
            if (command->unk8 == 5 || command->unk8 == 0x11) {
                if (arg0->unk272 != command->unk1C) {

                    arg0->unk272 = command->unk1C;
                    D_800DC024 = D_800DC020;
                    D_800DC024 = &D_800DC024[arg0->unk272];
                    arg0->unk278 = command->unk20;
                    arg0->unk288.x = D_800DC024->x;
                    arg0->unk288.y = D_800DC024->y;
                    arg0->unk288.z = D_800DC024->z;
                    arg0->unk5F0 |= 4;
                    arg0->unk2F8.x = arg0->unk288.x;
                    arg0->unk2F8.y = arg0->unk288.y;
                    arg0->unk2F8.z = arg0->unk288.z;
                    arg0->unk27C.x = arg0->unk288.x;
                    arg0->unk27C.y = arg0->unk288.y;
                    arg0->unk27C.z = arg0->unk288.z;
                    func_15128774((struct CameraCameraTargetState *)arg0, arg0->target);
                    arg0->unk23C = 1;
                }
            } else {
                arg0->unk272 = command->unk1C;
                D_800DC024 = D_800DC020;
                D_800DC024 = &D_800DC024[arg0->unk272];
                arg0->unk288.x = D_800DC024->x;
                arg0->unk288.y = D_800DC024->y;
                arg0->unk288.z = D_800DC024->z;
                arg0->unk278 = command->unk20;
            }
            arg0->unk274 = command->unk8;
            arg0->unk6C8 = 1;
            return;
        }
        if (command->type == 0xB) {
            state->unk24 = command->unk1C;
            state->unk28 = command->unk20;
            state->unk2C = command->unk8;
            return;
        }
        if (command->type == 0xA || command->type == 0xE) {
            struct127 *target;
            f32 dist;

            id = func_15083E0C(command->unk1C);
            target = func_1505EEF4(id);
            if (target == NULL) {
                return;
            }
            if (func_15123934(arg0, 0x400, 0, arg0->field134, 2) != 0) {
                if (command->type == 0xE) {
                    func_151254F4(arg0, target - D_800CC2D0);
                }
                arg0->flags &= ~8;
                arg0->unk628 = 0;
                arg0->unk614 = &arg0->unk618;
                arg0->unk6C8 = 1;
                arg0->unk62C = 0.0f;
                arg0->unk5DC = 0.0f;
                dist = sqrtf((arg0->unk2F8.x - target->x_position) * (arg0->unk2F8.x - target->x_position) +
                             (arg0->unk2F8.z - target->z_position) * (arg0->unk2F8.z - target->z_position));
                arg0->unk618.x = -func_15047D60(arg0->unk37C * 0.017453292f) * dist + arg0->unk2A4.x;
                arg0->unk618.y = arg0->unk2A4.y;
                arg0->unk618.z = -func_15047C00(arg0->unk37C * 0.017453292f) * dist + arg0->unk2A4.z;
                arg0->unk384 = arg0->unk37C;
            }
            if (command->type == 0xE) {
                arg0->unk618.x = D_800CC2D0[arg0->unk23D].x_position;
                arg0->unk618.y = D_800CC2D0[arg0->unk23D].y_position;
                arg0->unk618.z = D_800CC2D0[arg0->unk23D].z_position;
            } else if (arg0->unk23C) {
                arg0->unk618.x = target->x_position;
                arg0->unk618.y = target->y_position;
                arg0->unk618.z = target->z_position;
            } else {
                arg0->unk618.x += (target->x_position - arg0->unk618.x) * 0.04f;
                arg0->unk618.y += (target->y_position - arg0->unk618.y) * 0.04f;
                arg0->unk618.z += (target->z_position - arg0->unk618.z) * 0.04f;
            }
            if (command->unk8 != 0) {
                arg0->unk374 = command->unk20;
            }
            if (command->unk8 != 0) {
                f32 height;

                height = (f32)command->unk8 - (arg0->unk2A4.y - arg0->unk618.y);
                arg0->unk34C = height;
                command->unk34 = command->unk8;
            }
            return;
        }
        if (command->type == 0xF) {
            if (func_15123934(arg0, 0x800000, 0, arg0->field134, 2) != 0) {
                arg0->field134 = 0;
                arg0->flags |= 0x200;
                arg0->flags &= ~8;
                func_1512DD50((u8 *)arg0);
            }
            return;
        }
        if (command->type == 3) {
            if (func_15123934(arg0, 0x400, 0, arg0->field134, 2) != 0) {
                arg0->unk628 = 0;
                arg0->flags |= 8;
                arg0->unk614 = &arg0->unk618;

                arg0->unk62C = 0.0f;
                arg0->unk5DC = 0.0f;
                arg0->unk374 = command->unk1C;
                arg0->unk34C = command->unk20;
                command->unk34 = command->unk20;
                arg0->unk6C8 = 1;
            }
            arg0->unk618.x = command->unk10;
            arg0->unk618.y = command->unk12;
            arg0->unk618.z = command->unk14;
            arg0->unk374 = command->unk1C;
            return;
        }
        if (command->type == 2) {
            f32 step;

            if (func_15123934(arg0, 0x2000, 0, arg0->field134, 2) != 0) {
                arg0->unk374 = command->unk1C;
                arg0->unk34C = command->unk20;
                command->unk34 = command->unk20;
            }
            arg0->unk6C8 = 1;
            func_1512E140(arg0);
            arg0->unk370 = sqrtf((arg0->unk2F8.x - arg0->unk2A4.x) * (arg0->unk2F8.x - arg0->unk2A4.x) +
                                 (arg0->unk2F8.z - arg0->unk2A4.z) * (arg0->unk2F8.z - arg0->unk2A4.z));
            if (arg0->unk370 < arg0->unk374) {
                step = arg0->unk374 - arg0->unk370;
                arg0->unk2F8.x += step * state->unk14 * func_150AD78C(arg0->unk39C);
                arg0->unk2F8.z += step * state->unk14 * func_150AD780(arg0->unk39C);
                state->unk14 += 0.005f;
                state->unk14 = (state->unk14 > 0.04f) ? 0.04f : state->unk14;
            }
            func_151287E0(arg0, NULL, NULL);
            return;
        }
        if (command->type == 1 || command->type == 0) {
            f32 dist;
            f32 step;

            dist = sqrtf((arg0->unk2F8.x - command->unk10) * (arg0->unk2F8.x - command->unk10) +
                         (arg0->unk2F8.z - command->unk14) * (arg0->unk2F8.z - command->unk14));
            if (arg0->unk6C8 == 0 || command->type == 0) {
                if (func_15123934(arg0, arg0->mode, 0, arg0->field134, 2) != 0) {
                    arg0->unk6C8 = 1;
                    arg0->unk374 = command->unk1C;
                    arg0->unk34C = command->unk20;
                    command->unk34 = command->unk20;
                    arg0->flags &= ~4;
                    if (command->type == 0) {
                        arg0->unk734 = command->unk4 | 0x4000;
                        arg0->unk738 = 1;

                    }
                }
            }
            arg0->unk374 = command->unk1C;
            arg0->unk34C = arg0->unk348 = command->unk20;
            command->unk34 = command->unk20;
            if (dist < arg0->unk374 && command->type == 1) {
                step = arg0->unk374 - dist;
                arg0->unk2F8.x += step * state->unk14 * func_150AD78C(arg0->unk39C);
                arg0->unk2F8.z += step * state->unk14 * func_150AD780(arg0->unk39C);
                state->unk14 += 0.0025f;
                state->unk14 = (state->unk14 > 0.04f) ? 0.04f : state->unk14;
            }
            if (command->type == 1) {
                state->unk18 += (command->unk10 - state->unk18) * 0.04f;
                state->unk20 += (command->unk14 - state->unk20) * 0.04f;
                arg0->unk2A4.x += (state->unk18 - arg0->unk2A4.x) * 0.5f;
                arg0->unk2A4.z += (state->unk20 - arg0->unk2A4.z) * 0.5f;
            }
            if (command->type != 0) {
                func_1512E140(arg0);
                func_15124C38(arg0, NULL);
                state->unk10 = 0.0f;
            }
            return;
        }
        if (command->type == 0xD) {
            func_15123934(arg0, arg0->mode, 0, arg0->field134, 2);
            return;
        }
    }
    state->unk24 = 0.0f;
    state->unk28 = 0.0f;
    state->unk2C = 0.0f;
    if (arg0->state.unk0 == 0) {
        state->unk6 = 0;
    }
    if (arg0->unk6C8 == 1 && state->unk4 == 1) {
        state->unk18 = arg0->unk2A4.x + (state->unk18 - arg0->unk2A4.x) * 0.5f;
        state->unk20 = arg0->unk2A4.z + (state->unk20 - arg0->unk2A4.z) * 0.5f;
        state->unk14 = 0.0f;

    }
    if (arg0->mode == 0x40) {
        arg0->unk272 = -1;
        func_151239CC(arg0, 0xC);
    }
    if (arg0->unk6C8 == 1) {
        if (state->unk4 == 0) {
            state->unk18 = arg0->unk2A4.x;
            state->unk20 = arg0->unk2A4.z;
        }
        if (state->unk4 == 0xE) {
            arg0->unk670 = 0.01f;
            func_151254F4(arg0, arg0->unk23D);
        }
    }
    if (arg0->unk23C) {
        state->unk18 = arg0->unk2A4.x;
        state->unk20 = arg0->unk2A4.z;
        state->unk10 = 1.0f;
    } else {
        state->unk18 += (arg0->unk2A4.x - state->unk18) * state->unk10;
        state->unk20 += (arg0->unk2A4.z - state->unk20) * state->unk10;
    }
    arg0->unk2A4.x = state->unk18;
    arg0->unk2A4.z = state->unk20;
    state->unk10 += 0.015f;
    state->unk10 = (state->unk10 > 1.0f) ? 1.0f : state->unk10;
    if (state->unk10 != 1.0f && state->unk4 == 1) {
        state->unk8 = 1;
    } else {
        state->unk8 = 0;
    }
    if (arg0->unk6C8 == 1) {
        arg0->unk272 = -1;
        arg0->unk614 = NULL;
        arg0->unk6C8 = 0;
        command->unk34 = 0;
        command->type = 0xD;
        arg0->unk8F0 = 0.0f;
        arg0->unk8F4 = 0.0f;
        arg0->unk8F8 = 0.0f;
        arg0->unk8FC = 0.0f;
        arg0->unk900 = 0.0f;
        arg0->unk904 = 0.0f;
        arg0->unk910 = 0.0f;
        arg0->unk908 = 0.0f;
        arg0->unk918 = 0.0f;
        arg0->unk914 = 0.0f;
        arg0->unk90C = 0.0f;
        arg0->unk91C = 0.0f;
        arg0->unk920 = 0;
        arg0->unk92C = 0;
        arg0->unk948 = 0;
        arg0->unk384 = arg0->unk37C;
        arg0->unk924 = 0;
        arg0->unk928 = 0;
        func_151239CC(arg0, 1);
        func_151239CC(arg0, 0xC);
        func_151239CC(arg0, 0xD);
        func_151239CC(arg0, 2);
        func_151239CC(arg0, 7);
    }
}

void func_1512FE00(Game15BD90Actor *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        func_15123934(arg0, arg0->mode, 0, 0, 7);
        break;
    case 2:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags &= ~8;
        break;
    case 3:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x10000000;
        break;
    case 8:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x80;
        break;
    case 9:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags &= ~8;
        arg0->flags |= 0x80;
        break;
    case 11:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x4000;
        break;
    case 12:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x8000;
        break;
    case 13:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x20000;
        break;
    case 16:
        func_15123934(arg0, 8, 0, arg0->field134, 7);
        break;
    case 14:
        func_15123934(arg0, 2, 0, arg0->field134, 7);
        break;
    case 18:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x100000;
        break;
    case 19:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x400000;
        break;
    case 21:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->field190 = 0.0f;
        break;
    case 22:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x800;
        arg0->field190 = -30.0f;
        break;
    case 25:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x40;
        break;
    case 23:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x01000000;
        break;
    case 24:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x80000000;
        break;
    case 26:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x10;
        break;
    case 27:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x20;
        break;
    case 28:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x10;
        arg0->flags &= ~8;
        break;
    case 29:
        func_15123934(arg0, arg0->mode, 0, arg0->field134, 7);
        arg0->flags |= 0x01000010;
        arg0->flags &= ~8;
        break;
    case 30:
        func_15128774((struct CameraCameraTargetState *)arg0, arg0->target);
        break;
    }
}
