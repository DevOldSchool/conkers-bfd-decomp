#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_90840.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_connected_controller_groups.md
 *
 * Original object compiled with a raised -Olimit: at IDO's default threshold
 * uopt leaves func_15065A5C unoptimised ("this procedure not optimized because
 * it exceeds size threshold; to optimize this procedure, use -Olimit option
 * with value >= 1362"), while the ROM code is optimised (arg0 held in $s0,
 * $s0-$s3 saved, frame 0x158). The other members are under the default and
 * compile identically. Maintainer-approved 2026-12-17; evidence in the
 * boundary document above.
 */
/* CONKER_COMPILE_WITH: -Olimit 2000 */

typedef struct Game90840Inner {
    u8 pad0[8];
    s16 field_8;
    u8 padA[3];
    u8 field_D;
    s16 field_E;
    u8 pad10[2];
    s16 field_12;
    u8 pad14[2];
    u8 field_16;
    u8 field_17;
    s16 field_18;
    u8 pad1A;
    u8 field_1B;
    u8 pad1C[7];
    s8 field_23;
    s16 field_24;
    u8 pad26[2];
    f32 field_28;
    f32 field_2C;
    u8 field_30;
    u8 field_31;
    u8 pad32[0xA];
    u8 field_3C;
    u8 pad3D[0xF];
    u16 field_4C;
    u8 field_4E;
    u8 pad4F[9];
    u8 field_58;
    u8 pad59[0x19];
    u16 field_72;
    u8 pad74;
    u8 field_75;
    u8 pad76[2];
    u8 field_78;
    u8 pad79;
    u8 field_7A;
    u8 field_7B;
    u8 field_7C;
    u8 field_7D;
    u16 field_7E;
    s16 field_80;
    s16 field_82;
    u8 field_84;
    u8 pad85[3];
    u16 field_88;
    u8 pad8A[0x90];
    u8 field_11A;
    u8 pad11B[0x11];
    u16 field_12C;
    u8 pad12E[2];
    f32 field_130;
    f32 field_134;
    f32 field_138;
    f32 field_13C;
    f32 field_140;
    f32 field_144;
    u8 pad148[0x28];
    f32 field_170;
    u8 pad174[0x23];
    u8 field_197;
    u8 field_198;
    u8 field_199;
    u8 field_19A;
    u8 field_19B;
    u16 field_19C;
    u16 field_19E;
    u8 pad1A0[2];
    u16 field_1A2;
    u16 field_1A4;
    u8 pad1A6[4];
    s16 field_1AA;
    u8 pad1AC[6];
    u8 field_1B2;
    u8 pad1B3;
    u8 field_1B4;
} Game90840Inner;

typedef struct Game90840Input {
    u16 button;
    s8 stickX;
    s8 stickY;
} Game90840Input;

typedef struct Game90840Marker {
    s16 x;
    s16 y;
    s16 z;
    u8 pad6[0xA];
    f32 field_10;
    u8 pad14[4];
    s32 field_18;
    u8 pad1C[0x18];
} Game90840Marker;

typedef struct Game90840Anim {
    u8 pad0[0x38];
    s32 field_38;
} Game90840Anim;

typedef struct Game90840Owner {
    u8 pad0[0x73C];
    s16 field_73C;
} Game90840Owner;

typedef struct Game90840Actor {
    u8 pad0[4];
    u8 field_4;
    u8 pad5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    u8 pad2C[0xF];
    u8 field_3B;
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    f32 field_48;
    u8 pad4C[0x19];
    u8 field_65;
    u8 pad66[9];
    u8 field_6F;
    u8 field_70;
    u8 pad71[5];
    u16 field_76;
    u8 pad78[2];
    u16 field_7A;
    u8 pad7C[4];
    u8 field_80;
    u8 field_81;
    u8 pad82;
    u8 field_83;
    u16 field_84;
    u8 pad86[3];
    u8 field_89;
    u8 field_8A;
    u8 pad8B[0x1E];
    u8 field_A9;
    u8 field_AA;
    u8 padAB[2];
    u8 field_AD;
    u8 padAE[0x4A];
    s32 field_F8;
    u8 padFC[7];
    u8 field_103;
    u8 field_104;
    u8 pad105[2];
    u8 field_107;
    u8 pad108[8];
    u8 field_110;
    u8 pad111[0x13];
    s8 field_124;
    u8 field_125;
    u8 pad126[2];
    u8 field_128;
    u8 pad129[0x13];
    u8 field_13C;
    u8 field_13D;
    u8 pad13E[0x2E];
    f32 field_16C;
    f32 field_170;
    u8 pad174[0x10];
    s32 field_184;
    u8 pad188[0x3C];
    s32 field_1C4;
    u8 pad1C8;
    u8 field_1C9;
    u8 field_1CA;
    u8 pad1CB;
    f32 field_1CC;
    u8 pad1D0[0x48];
    s32 field_218;
    s16 field_21C;
    u8 pad21E[4];
    u8 field_222;
    u8 pad223[0xB];
    u16 field_22E;
    u8 pad230[2];
    u8 field_232;
    u8 pad233[6];
    u8 field_239;
    u8 pad23A[0x22];
    s32 field_25C;
    u8 pad260[0x16];
    u8 field_276;
    u8 pad277;
    u16 field_278;
    u8 pad27A[8];
    s16 field_282;
    s8 field_284;
    u8 pad285[0x4B];
    struct Game90840Value *field_2D0;
    u8 pad2D4[0x10];
    s32 field_2E4;
    s32 field_2E8;
    s32 field_2EC;
    u8 pad2F0[8];
    u16 field_2F8;
    u8 pad2FA[0x1E];
    Game90840Owner *field_318;
    Game90840Inner *field_31C;
    u8 pad320[0xC];
} Game90840Actor;

typedef struct Game90840Value {
    u8 pad0[8];
    f32 field_8;
    u8 padC[0xC];
    f32 field_18;
} Game90840Value;

u16 func_1505A630(f32, f32, s32);
extern Game90840Actor D_800CC2D0[];

s16 func_15063390(Game90840Actor *arg0) {
    Game90840Actor *other = &D_800CC2D0[arg0->field_222];

    return func_1505A630(other->x - arg0->x, arg0->z - other->z, 0);
}
s32 func_15083568(void *, s32, f32, s32);
void func_1505E650(void *, s32, f32, f32, f32, f32, s32);

void func_15063404(Game90840Actor *arg0) {
    Game90840Actor *temp_v0;

    temp_v0 = &D_800CC2D0[arg0 - D_800CC2D0];
    temp_v0->field_31C->field_78 = 9;
    func_15083568(arg0, 0x1D, 1.0f, 0);
    func_15083568(arg0, 0x1E, 1.0f, 0);
    *((u8 *)arg0 + 0x8A) = 0x14;
    *((u8 *)arg0 + 0x89) = 0;
    *((u8 *)arg0 + 0x83) = 0;
    *(s16 *)((u8 *)temp_v0->field_31C + 0x24) = 0x3C;
    temp_v0->field_31C->field_11A = 2;
    func_1505E650(arg0, 0x7F, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void func_150836CC(void *, s32);

void func_150634E4(Game90840Actor *arg0) {
    Game90840Actor *temp_v0;

    temp_v0 = &D_800CC2D0[arg0 - D_800CC2D0];
    temp_v0->field_31C->field_78 = 0;
    temp_v0->field_31C->field_11A = 0;
    func_150836CC(arg0, 0x1D);
    func_150836CC(arg0, 0x1E);
    *(u8 *)((u8 *)arg0 + 0x8A) = 0;
    *(u8 *)((u8 *)arg0 + 0x89) = 0;
    *(u8 *)((u8 *)arg0 + 0x83) = 0;
}
void func_15063570(Game90840Actor *arg0) {
    Game90840Actor *actor;

    actor = &D_800CC2D0[arg0 - D_800CC2D0];
    actor->field_31C->field_78 = 0x3B;
    actor->field_31C->field_11A = 2;
    func_15083568(arg0, 0x89, 1.0f, 0);
    *((u8 *)arg0 + 0x8A) = 0x14;
    *((u8 *)arg0 + 0x89) = 0;
    *((u8 *)arg0 + 0x83) = 0;
    func_1505E650(arg0, 0x221, 1.0f, 0.0f, 0.0f, 0.0f, 0);
}

void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void func_15063628(Game90840Actor *arg0, f32 arg1) {
    Game90840Inner *inner = arg0->field_31C;

    func_15081690(arg0, inner->field_13C, inner->field_140, inner->field_144,
                  inner->field_130, inner->field_134, inner->field_138,
                  (u8 *)inner + 0xB0, arg1, 0, 0, 0, -1, 0, 0);
    func_150636A4(arg0);
}

void func_150636A4(Game90840Actor *arg0) {
    void *temp_a1;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0->field_31C + 0xB0);
    if (temp_v0 != 0) {
        temp_a1 = *(void **)((u8 *)temp_v0 + 0x31C);
        if (*(void **)((u8 *)temp_v0 + 0x31C) != 0) {
            *(s8 *)((u8 *)temp_a1 + 0x195) = 0x1E;
            *(s8 *)((u8 *)*(void **)((u8 *)temp_v0 + 0x31C) + 0x196) =
                (s8)(arg0 - D_800CC2D0);
        }
    }
}
typedef struct Game90840Requests {
    u8 pad0[0x78];
    u8 action;
    u8 pad79[0x36];
    u8 soundPending;
    u8 padB0[0xFA];
    s16 count;
    u8 pad1AC[8];
    u8 pending;
} Game90840Requests;

extern u8 D_800CC2B0;
extern u8 D_800C3E78;
extern Game90840Actor *D_800D154C;
void func_15063628(Game90840Actor *, f32);
void func_15063FA0(Game90840Actor *, s32);
void func_151D57F8(Game90840Actor *, s32);
s32 func_15081E78(Game90840Actor *, void *, u32);
s32 func_10010894(void *);
void func_10010558(u16, void *, s32, s32, s32, s32);
void func_150FFCC8(void *, void *, void *, void *, void *);
void func_150FFD84(f32 *, f32 *, u8, s32);

void func_150636F0(void) {
    Game90840Actor *actor;
    s32 index;
    s32 action;
    f32 position[3];
    f32 direction[3];
    f32 side[3];
    f32 up[3];
    Game90840Requests *requests;
    void *resource;

    D_800CC2B0 = 0;
    actor = D_800CC2D0;
    index = 0;
    do {
        if ((*(s32 *)actor != 0) && (actor->field_31C != 0) &&
            (((Game90840Requests *)actor->field_31C)->pending != 0)) {
            D_800C3E78 = index;
            D_800D154C = actor;
            requests = (Game90840Requests *)actor->field_31C;
            if (requests->pending & 1) {
                func_15063628(actor, 0.0f);
                requests = (Game90840Requests *)actor->field_31C;
            }
            if (requests->pending & 4) {
                func_151D57F8(actor, 0);
                requests = (Game90840Requests *)actor->field_31C;
            }
            if (requests->pending & 8) {
                func_151D57F8(actor, 1);
                requests = (Game90840Requests *)actor->field_31C;
            }
            if (requests->pending & 2) {
                action = requests->action & ~0x80;
                switch (action) {
                case 0x18:
                case 0x41:
                    func_15063FA0(actor, 6);
                    requests = (Game90840Requests *)actor->field_31C;
                    requests->count++;
                    resource = *(void **)((u8 *)actor + 0x318);
                    if (resource != 0) {
                        func_1512D2E4(resource, 1);
                    }
                    break;
                case 0x14:
                case 0x3F:
                    if (action == 0x14) {
                        func_15063FA0(actor, 2);
                    } else {
                        func_15063FA0(actor, 0x12);
                    }
                    requests = (Game90840Requests *)actor->field_31C;
                    requests->count++;
                    resource = *(void **)((u8 *)actor + 0x318);
                    if (resource != 0) {
                        func_1512D2E4(resource, 1);
                    }
                    break;
                case 0x24:
                    if (func_15081E78(actor, (u8 *)requests + 0xB0, 7) != 2) {
                        requests = (Game90840Requests *)actor->field_31C;
                        if (requests->soundPending != 0) {
                            requests->soundPending = 0;
                            if (func_10010894(actor) == 0) {
                                func_10010558((u16)(func_150ADA20() % 3 + 0x53B),
                                             actor, 0x7D00, 0x320, 0xBB8, 0x1E);
                            }
                        }
                    }
                    resource = *(void **)((u8 *)actor + 0x318);
                    if (resource != 0) {
                        func_1512D2E4(resource, 1);
                    }
                    break;
                case 0x3B:
                    func_15081E78(actor, (u8 *)requests + 0xB0, 0x10);
                    func_150FFCC8(actor, position, direction, side, up);
                    func_150FFD84(position, direction, 0xFF, 1);
                    break;
                case 0x23:
                    func_15081E78(actor, (u8 *)requests + 0xB0, 8);
                    resource = *(void **)((u8 *)actor + 0x318);
                    if (resource != 0) {
                        func_1512D2E4(resource, 0);
                    }
                    break;
                }
                requests = (Game90840Requests *)actor->field_31C;
            }
            requests->pending = 0;
        }
        index++;
        actor++;
    } while (index != 0x19);
}
extern s16 D_800CC2B2;

s16 func_150639BC(Game90840Actor *arg0) {
    D_800CC2B2 = (arg0->field_7A - arg0->field_31C->field_12) - func_15063390(arg0);
    if (D_800CC2B2 >= 0x3E81) {
        D_800CC2B2 = 0x3E80;
    }
    if (D_800CC2B2 < -0x3E80) {
        D_800CC2B2 = -0x3E80;
    }
    return D_800CC2B2;
}

extern s16 D_800CC264;
extern Game90840Input *D_800CC284;
extern f32 D_800CC2B4;

s32 func_15063A38(Game90840Actor *arg0, s32 arg1, s32 arg2) {
    s16 temp_v1;
    u16 temp_t0;
    u16 temp_t3;

    if (arg1 & arg2) {
        D_800CC2B2 = *(s8 *)((u8 *)D_800CC284 + 2) * 0xC8;
        if (arg0->field_31C->field_84 != 0) {
            D_800CC2B2 = func_150639BC(arg0);
        }
        D_800CC2B4 = 12.0f;
        D_800CC2B2 = arg0->field_31C->field_12 + ((s32) (D_800CC2B2 * D_800CC264) / 2000);
        temp_v1 = D_800CC2B2;
        if (temp_v1 < -0x2328) {
            temp_t0 = (arg0->field_7A - temp_v1) - 0x2328;
            arg0->field_7A = temp_t0;
            *(u16 *)((u8 *)arg0 + 0x76) = temp_t0;
            D_800CC2B2 = -0x2328;
            temp_v1 = D_800CC2B2;
        }
        if (temp_v1 >= 0x2329) {
            temp_t3 = (arg0->field_7A - temp_v1) + 0x2328;
            arg0->field_7A = temp_t3;
            *(u16 *)((u8 *)arg0 + 0x76) = temp_t3;
            D_800CC2B2 = 0x2328;
            temp_v1 = D_800CC2B2;
        }
        arg0->field_31C->field_12 = temp_v1;
        return 1;
    }
    return 0;
}
void *func_1503195C(void *, s32, s32);
void func_1506AC8C(void *, s32, void *);
void func_15143134(f32 *, f32 *, s32);

typedef struct Game90840ActionPacket {
    Game90840Actor *actor;
    f32 position[3];
    s32 actorIndex;
} Game90840ActionPacket;

void func_15063B64(Game90840Actor *arg0) {
    s32 animation;
    Game90840ActionPacket packet;
    s32 count;

    if ((*((u8 *)arg0 + 4) == 0x75) || (*((u8 *)arg0 + 4) == 0xB1)) {
        animation = 0x64;
    } else {
        animation = 0x2C;
    }
    if (func_1503195C(arg0, animation, 0) != 0) {
        if (*(s32 *)((u8 *)arg0 + 0x1D4) != 0) {
            func_15143134(0, packet.position, *(s32 *)((u8 *)arg0 + 0x1D4) + 0x100);
        } else {
            packet.position[0] = arg0->x;
            packet.position[1] = *(f32 *)((u8 *)arg0 + 0x18);
            packet.position[2] = arg0->z;
        }
        packet.actorIndex = (arg0 - D_800CC2D0) + 1;
        packet.actor = arg0;
        func_1506AC8C(arg0, 0xB, &packet);
        func_150836CC(arg0, animation);
        count = *(u8 *)((u8 *)arg0->field_31C + 0x19A);
        if (count != 0) {
            *(u8 *)((u8 *)arg0->field_31C + 0x19A) = count - 1;
        }
        ((u8 *)arg0->field_31C)[0x11A] = 0;
    }
}
Game90840Actor *func_15063C60(Game90840Actor *arg0, s32 arg1) {
    s32 index;

    for (index = 0; index < 25; index++) {
        if ((*(s32 *)&D_800CC2D0[index] != 0) &&
            (arg1 == D_800CC2D0[index].pad0[4]) &&
            (((arg0 - D_800CC2D0) + 1) == D_800CC2D0[index].pad2C[0x39])) {
            return &D_800CC2D0[index];
        }
    }
    return 0;
}
s32 func_15063E84(void *arg0, u16 arg1, u16 arg2, s32 arg3, s32 arg4) {
    if ((arg4 & 0x4000) &&
        (*(f32 *)((u8 *)arg0 + 0x28) == 0.0f) &&
        (*(f32 *)((u8 *)arg0 + 0x20) <= 0.0f)) {
        if (((*(u8 **)((u8 *)arg0 + 0x31C))[0x95] == 0) &&
            (arg1 != *(u16 *)((u8 *)arg0 + 0x84)) &&
            (((*(u8 **)((u8 *)arg0 + 0x31C))[0x11A] == 0) ||
             ((*(u8 **)((u8 *)arg0 + 0x31C))[0x11A] == 2)) &&
            ((*(u8 **)((u8 *)arg0 + 0x31C))[0x27] == 0)) {
            if ((arg3 != 0) && (*(u8 *)((u8 *)arg0 + 0x8A) != 0)) {
                return 0x3E7;
            }
            if (arg2 & 1) {
                *(u8 *)((u8 *)arg0 + 0x8A) = 0x14;
            }
            if (arg3 != 0) {
                if ((*(u8 **)((u8 *)arg0 + 0x31C))[0x11A] == 2) {
                    return 0x3E7;
                }
                (*(u8 **)((u8 *)arg0 + 0x31C))[0x11A] = 1;
            } else {
                (*(u8 **)((u8 *)arg0 + 0x31C))[0x11A] = 3;
            }
            (*(u8 **)((u8 *)arg0 + 0x31C))[0x78] = arg3;
            *(u8 *)((u8 *)arg0 + 0x89) = 0xFF;
            *(u8 *)((u8 *)arg0 + 0x83) = 0xFF;
            return arg1;
        }
    }
    return 0x3E7;
}

typedef struct {
    u8 pad0[0xB8];
    Vec3f target;
    u8 padC4[0x45];
    u8 aiming;
    u8 pad10A[0x32];
    Vec3f position;
    u8 pad148[0x24];
    f32 heading;
    f32 pitch;
} Game90840AimState;

f32 func_15047D60(f32);
f32 func_15047C00(f32);
f32 func_150484A0(f32, f32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void *func_1506C460(f32, f32, f32, f32, s32, s32, f32, f32,
                       f32 *, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_80099790;
extern f32 D_80099794;
extern f32 D_80099798;
extern f32 D_8009979C;

void func_15063FA0(Game90840Actor *arg0, s32 arg1) {
    f32 horizontal;
    f32 verticalVelocity;
    f32 unusedDirection;
    f32 magnitude;
    Vec3f position;
    f32 horizontalOffset[2];
    f32 height;
    f32 radius;
    f32 radians;
    f32 pitch;
    f32 heading;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;

    magnitude = 300.0f;
    height = 0.0f;
    radius = 0.0f;
    switch (arg1) {
    case 2:
        radius = 27.0f;
        break;
    case 3:
    case 6:
        height = -11.0f;
        magnitude = 500.0f;
        break;
    }
    radians = ((Game90840AimState *)arg0->field_31C)->heading * D_80099790;
    horizontalOffset[0] = func_15047D60(radians) * radius;
    horizontalOffset[1] = func_15047C00(radians) * radius;
    position.x = horizontalOffset[0] + ((Game90840AimState *)arg0->field_31C)->position.x;
    position.y = ((Game90840AimState *)arg0->field_31C)->position.y + height;
    position.z = horizontalOffset[1] + ((Game90840AimState *)arg0->field_31C)->position.z;
    if (((Game90840AimState *)arg0->field_31C)->aiming == 0) {
        pitch = -((Game90840AimState *)arg0->field_31C)->pitch;
        heading = ((Game90840AimState *)arg0->field_31C)->heading + 90.0f;
    } else {
        deltaX = ((Game90840AimState *)arg0->field_31C)->target.x - position.x;
        deltaY = ((Game90840AimState *)arg0->field_31C)->target.y - position.y;
        deltaZ = ((Game90840AimState *)arg0->field_31C)->target.z - position.z;
        pitch = func_150484A0(deltaY, sqrtf(deltaX * deltaX + deltaZ * deltaZ)) * D_80099794;
        heading = func_150484A0(deltaX, deltaZ) * D_80099798;
    }

    func_1505A184((u16)(s16)(pitch * D_8009979C), magnitude, 0.0f,
                  &horizontal, &verticalVelocity, &unusedDirection);
    verticalVelocity = -verticalVelocity;
    func_1506C460(heading, horizontal, verticalVelocity, 0.0f, 100, arg1,
                  0.0f, 0.5f, &position.x, 1, 1);
}
s32 func_1505DADC(void *, u16 *, u8, u8, u8);

u16 func_150641D8(void *arg0, u16 arg1, u16 arg2, u16 arg3) {
    u16 selected;
    u8 *actor = arg0;
    u16 output;

    output = 0;
    selected = arg1;
    if (func_150ADA20() & 1) {
        selected = arg2;
    }
    if ((arg1 == *(u16 *)(actor + 0x84)) || (arg2 == *(u16 *)(actor + 0x84))) {
        if (actor[0x107] < 0x28) {
            return 0x3E7;
        }
        selected = arg3;
    }
    if (arg3 == *(u16 *)(actor + 0x84)) {
        selected = 0x3E7;
    }
    if (func_1505DADC(actor, &output, 0, 0xFE, 0x40) != 0xFF) {
        *(u16 *)(actor + 0x76) = output;
    }
    *(u8 *)(actor + 0x83) = 0xFF;
    return selected;
}
extern s32 D_800CC28C;
extern s32 D_800D1580;
extern u8 D_800BE616;
extern s32 D_800BE9F0;
extern s32 D_800E9D00;

typedef struct Game90840Joint {
    u8 pad0[0x1A];
    s16 y;
    u8 pad1C[0x24];
} Game90840Joint;

void func_15074664(void);
struct127 *func_1505F0AC(s32);
void func_15060A30(s32, void *);
void func_1505A250(f32, f32, f32, f32 *, f32 *);

void func_150642AC(Game90840Actor *arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    s32 anim;
    f32 speed;
    f32 blend;
    struct127 *other;

    anim = 0;
    speed = 1.0f;
    blend = 4.0f;
    if (arg4 != 0) {
        arg1 &= ~0x4000;
        D_800CC28C &= ~0x4000;
    }
    if (arg0->field_31C->field_7B != 0) {
        switch (arg0->field_31C->field_7B) {
        case 1: {
            s32 hi = (s16)((arg0->field_2E4 >> 16) & 0xFFFF);
            s32 lo = (s16)(arg0->field_2E4 & 0xFFFF);

            arg0->field_83 = 0xFF;
            arg0->field_89 = 0xFF;
            arg0->field_84 = 0;
            arg0->field_31C->field_30 = 0xD;
            anim = 0x96;
            arg0->field_31C->field_28 = hi;
            arg0->field_31C->field_2C = lo;
            arg0->field_76 = arg0->field_2E8 & 0xFFFF;
        }
            break;
        case 2:
            speed = 0.8f;
            anim = 0xDD;
            arg0->field_89 = 0xFF;
            arg0->field_83 = 0xFF;
            break;
        case 3:
            D_800D1580 = 1;
            func_15074664();
            if (arg0->field_AD != 0 || (s32)arg0->field_28 != 0) {
                func_15083568(arg0, 0x17, 1.0f, 0);
                arg0->field_31C->field_11A = 2;
            } else {
                arg0->field_89 = 0xFF;
                arg0->field_8A = 0xFF;
                arg0->field_83 = 0xFF;
                speed = 3.0f;
                anim = 0x151;
                arg0->field_31C->field_11A = 1;
            }
            break;
        case 4:
            D_800D1580 = 0;
            func_15074664();
            if (arg0->field_AD != 0 || (s32)arg0->field_28 != 0) {
                func_150836CC(arg0, 0x17);
                arg0->field_31C->field_11A = 0;
            } else {
                arg0->field_89 = 0xFF;
                arg0->field_8A = 0xFF;
                arg0->field_83 = 0xFF;
                speed = 3.0f;
                anim = 0x14E;
                arg0->field_31C->field_11A = 3;
            }
            break;
        case 5:
            other = func_1505F0AC(0x6C);

            arg0->field_81 = 1;
            if (other->unk2E4 == 0) {
                anim = 0x38;
                arg0->field_1CC = arg0->y;
                other->unk2E4 = 100;
            }
            if (other->unk2E4 >= 100 && other->unk1D4 != NULL) {
                Game90840Joint *joint = &((Game90840Joint *)other->unk1D4)[5];

                arg0->y = joint->y + 20;
            }
            if ((arg1 & 0x8000) && other->unk2E4 == 100) {
                other->unk2E4 = 0x7A;
                other->unk2E8 = 0x7A;
                anim = 0x16;
                func_15060A30(0x38E, arg0);
            }
            break;
        case 6:
        case 8:
            if ((arg1 & 0x4000) && arg2 <= 0.0f) {
                speed = 2.0f;
                arg0->field_83 = 0xFF;
                arg0->field_89 = 0xFF;
                anim = 0x33;
            }
            break;
        case 9:
            anim = 0x22D;
            arg0->field_89 = 0xFF;
            arg0->field_83 = 0xFF;
            break;
        case 10:
            if (arg0->field_28 <= 1.0f) {
                anim = 0x19A;
                arg0->field_83 = 0xFF;
            }
            arg0->field_89 = 0xC8;
            arg0->field_8A = 0xC8;
            break;
        case 12:
            if (arg0->field_28 <= 1.0f) {
                anim = 0x2E7;
                arg0->field_83 = 0xFF;
            }
            arg0->field_89 = 0xC8;
            arg0->field_8A = 0xC8;
            break;
        case 11: {
            f32 distance;
            f32 dx = arg0->x - -1884.0f;
            f32 dz = arg0->z - 100.0f;
            f32 forward;
            f32 side;
            f32 up;

            distance = sqrtf(dx * dx + dz * dz);
            if (distance < 1000.0f) {
                s32 angle = func_1505A630(-dx, dz, 0);

                func_1505A184(angle, 20.0f, 0.0f, &forward, &side, &up);
                func_1505A250(forward, side, (1200.0f - distance) * 0.001f, &arg0->field_16C,
                              &arg0->field_170);
            }
            break;
        }
        default:
            break;
        }
        arg0->field_31C->field_7B = 0;
    }
    if (arg0->field_31C->field_198 == 0 && anim == 0 && (arg1 & 0x4000)) {
        if ((arg0->field_31C->field_4E & 0xF) != 1 && arg2 <= 0.0f && arg0->field_89 != 0xFF) {
            if (arg0->field_13C >= 100) {
                if (!(arg0->field_25C & 0x20)) {
                    anim = 0xD6;
                    speed = 1.15f;
                    if (D_800BE616 != 0) {
                        anim = 0x118;
                        speed = 1.0f;
                    }
                    if (D_800BE9F0 == 0x30) {
                        anim = 0x28D;
                    }
                    arg0->field_83 = 0xFF;
                    arg0->field_89 = 0xFF;
                }
            } else if (((arg0->field_31C->field_75 == 0 && arg0->field_31C->field_7C == 0) ||
                        arg0->field_31C->field_4E == 2) &&
                       D_800BE9F0 != 0x2D && D_800BE9F0 != 0x2B && D_800BE9F0 != 0x30 &&
                       D_800BE9F0 != 0x34) {
                anim = 0x33;
                if (arg0->field_31C->field_8 != 0) {
                    arg0->field_83 = 0xFF;
                    arg0->field_89 = 0xFF;
                    speed = 1.6f;
                } else {
                    arg0->field_83 = 0xFF;
                    if (D_800BE616 == 0) {
                        anim = 0x1DC;
                    } else if (D_800E9D00 & 0x400) {
                        anim = 0x355;
                    } else if (D_800E9D00 & 0x800) {
                        anim = 0x1DC;
                    } else {
                        anim = 0x354;
                    }
                    speed = 1.35f;
                    if (arg0->field_31C->field_84 == 0 && arg0->field_31C->field_4E == 0) {
                        arg0->field_89 = 0xFF;
                        arg0->field_20 = -4.0f;
                        // RULE-EXCEPTION: int 1 for f32 speed, reference re-materialises 1.0f at +0x684 (lui at,0x3f80; mtc1 at,$f16)
                        speed = 1;
                        anim = 0x46;
                        arg0->field_76 = arg0->field_31C->field_4C;
                    }
                    arg0->field_80 = 1;
                    blend = 0.0f;
                }
            }
        }
    }
    if (anim != 0 && anim != 0x3E7 && arg3 == 0) {
        func_1505E650(arg0, anim & 0xFFFF, speed, blend, 0.0f, 0.0f, 0);
    }
}

void func_150649A0(u32 arg0, u32 arg1) {
    Game90840Value *first = D_800CC2D0[arg1].field_2D0;
    Game90840Value *second = D_800CC2D0[arg0].field_2D0;

    if ((first != 0) && (second != 0)) {
        f32 limit = first->field_18;

        first->field_8 = second->field_8;
        if (limit <= first->field_8) {
            first->field_8 = limit - 1.0f;
        }
    }
}
void func_150649A0(u32, u32);
extern u8 D_800C3E78;

void func_15064A14(Game90840Actor *arg0) {
    u8 *actor;
    s32 animation;
    void *other;

    actor = (u8 *)(&D_800CC2D0[*((u8 *)arg0 + 0x65)] - 1);
    animation = 0xF;

    if (actor[4] == 0xC) {
        animation = 0x5A;
        if ((*(u16 *)(actor + 0x84)) == 0xC) {
            animation = 0x5B;
        } else if ((*(u16 *)(actor + 0x84)) == 0xD) {
            animation = 0x5C;
        }
    } else if (actor[4] == 0x53) {
        animation = 0x8C;
        if ((*(u16 *)(actor + 0x84)) == 0xB) {
            animation = 0xA2;
        } else if ((*(u16 *)(actor + 0x84)) == 0xD) {
            animation = 0xA3;
        }
    } else if (actor[4] == 0x21) {
        animation = 0x169;
    } else if (actor[4] == 0x8A) {
        s32 active;

        other = arg0->field_31C;
        if (other != 0 && *(u8 *)((u8 *)other + 0x1B2) != 0) {
            active = 1;
        } else {
            active = 0;
        }
        if (actor[0x232] == 4) {
            if (active != 0) {
                animation = 0x350;
            } else {
                animation = 0x1A4;
            }
        } else {
            if (active != 0) {
                animation = 0x34F;
            } else {
                animation = 0x1A1;
            }
        }
    }
    func_1505E650(arg0, animation & 0xFFFF, 1.0f, 6.0f,
                   0.0f, 0.0f, 0);
    func_150649A0(*((u8 *)arg0 + 0x65) - 1, D_800C3E78);
}
s32 func_1504C078(void);
s32 func_1504C0B8(void);
void func_1506E5FC(void);
extern u8 D_800B85A4[];
extern u8 D_800BE616;
extern s32 D_800D1580;

s32 func_15064B94(u8 *arg0, f32 arg1, f32 arg2, s32 arg3, f32 arg4) {
    s32 anim;
    f32 blend;
    f32 speed;
    u8 *inner;

    anim = 0;
    blend = 4.0f;
    inner = *(u8 **)(arg0 + 0x31C);
    speed = 1.0f;
    if (*(s16 *)(inner + 0x46) > 0) {
        anim = 0x4C;
        speed = arg1 / 24.0f;
    } else if (inner[0x4E] == 2) {
        anim = 5;
        if ((s8)inner[0x50] > 0) {
            anim = 0x54;
        }
        blend = 2.0f;
    } else if (arg0[0x13C] >= 100) {
        if (*(f32 *)(arg0 + 0x3C) < 1.0f) {
            speed = 1.0f;
            anim = func_1504C078();
        } else {
            switch (D_800B85A4[D_800D154C->field_13C * 0x32C]) {
            case 0x8C:
                arg0[0xAA] = 0x5A;
                anim = 0x1A6;
                speed = arg1 / 6.0f + 0.4f;
                if (*(f32 *)(arg0 + 0x3C) > 14.0f) {
                    anim = 0x1A7;
                    speed = arg1 / 26.0f + 0.5f;
                }
                break;
            case 0x57:
                arg0[0xAA] = 0x5A;
                anim = 0x116;
                speed = arg1 / 6.0f + 0.4f;
                if (*(f32 *)(arg0 + 0x3C) > 14.0f) {
                    anim = 0x117;
                    speed = arg1 / 26.0f + 0.5f;
                }
                break;
            case 0xA8:
            case 0xA9:
                if (*(f32 *)(arg0 + 0x3C) > 14.0f) {
                    anim = 0x1B1;
                    speed = arg1 / 22.0f + 0.4f;
                } else {
                    anim = 0x1B0;
                    speed = arg1 * 0.0625f + 0.6f;
                }
                break;
            case 0x13:
                anim = 0x14C;
                speed = arg1 / 6.0f;
                break;
            case 0x89:
                anim = 0x1FB;
                speed = arg1 / 6.0f;
                break;
            default:
                if (*(f32 *)(arg0 + 0x3C) > 14.0f) {
                    anim = 0x2E4;
                    speed = arg1 * 0.0625f + 0.5f;
                } else {
                    anim = 0xD7;
                    speed = arg1 / 6.0f + 0.4f;
                }
                break;
            }
        }
    } else if (arg3 != 0 && inner[0x78] == 0) {
        anim = arg3;
        speed = arg1 / 15.0f + 0.6f;
    } else if (2.6f < *(f32 *)(arg0 + 0x44) && (*(u16 *)(inner + 0x32) & 1)) {
        arg0[0xAA] = 0x28;
        blend = 5.0f;
        speed = *(f32 *)(arg0 + 0x44) / 15.0f + 0.5f;
        anim = func_1504C0B8();
    } else if (inner[0x78] == 0x16) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            anim = inner[0x1B2] != 0 ? 0x2C6 : 0xE8;
            arg0[0xAA] = 0x1E;
            speed = arg1 * 0.0625f + 0.6f;
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 9) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            if (D_800BE616 == 0) {
                arg0[0xAA] = 0x37;
            }
            anim = 0x7E;
            if (D_800BE616 == 0) {
                speed = arg1 * 0.0625f + 0.6f;
            } else if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                anim = 0x22C;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x38) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            anim = 0x1E1;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                anim = 0x1E2;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x39) {
        if (*(u16 *)(arg0 + 0x84) != 0x1EB) {
            if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
                anim = 0x1EC;
                if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                    anim = 0x1ED;
                    speed = arg1 / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (inner[0x78] == 0x37) {
        if (*(u16 *)(arg0 + 0x84) != 0x1F4) {
            if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
                anim = 0x1F5;
                if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                    anim = 0x1F6;
                    speed = arg1 / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (inner[0x78] == 0x3B) {
        if (*(u16 *)(arg0 + 0x84) != 0x222 && *(u16 *)(arg0 + 0x84) != 0x236) {
            if (*(f32 *)(arg0 + 0x44) >= 1.0f || (s8)inner[0x23] > 0) {
                anim = 0x223;
                arg0[0xAA] = 0x37;
                if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                    anim = 0x224;
                    speed = arg1 / 22.0f + 0.4f;
                }
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        } else {
            anim = 999;
        }
    } else if (inner[0x78] == 0x12 || inner[0x78] == 0x18 || inner[0x78] == 0x41) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x50;
            anim = 0xEC;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                anim = 0xF8;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x24) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x50;
            anim = 0x158;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                anim = 0x159;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x22) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x50;
            anim = 0x15B;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                anim = 0x15C;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x21) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x6E;
            anim = 0x123;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 15.0f) {
                anim = 0x124;
                speed = arg1 / 27.0f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x26) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x50;
            anim = 0x178;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                anim = 0x179;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x3A) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x50;
            anim = 0x1FB;
            speed = arg1 * 0.0625f + 0.6f;
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x25) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x50;
            anim = 0xD7;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x2D || inner[0x78] == 0x2E) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            anim = 0x1B0;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                anim = 0x1B1;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x23) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x50;
            anim = 0x161;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                anim = 0x162;
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x15) {
        if (*(f32 *)(arg0 + 0x44) >= 1.0f) {
            arg0[0xAA] = 0x50;
            anim = 0xED;
            speed = arg1 * 0.0625f + 0.6f;
            if (*(f32 *)(arg0 + 0x44) >= 20.0f) {
                speed = arg1 / 22.0f + 0.4f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x78] == 0x19 || inner[0x78] == 0x40) {
        if (*(f32 *)(arg0 + 0x3C) >= 1.0f) {
            anim = 0x112;
            blend = 8.0f;
            speed = arg1 * 0.125f + 0.3f;
            if (*(f32 *)(arg0 + 0x3C) >= 18.0f) {
                anim = 0x111;
                speed = arg1 / 20.0f + 0.3f;
            }
        } else {
            speed = 1.0f;
            anim = func_1504C078();
        }
    } else if (inner[0x1A] != 0 && arg2 > 1.0f) {
        anim = 0x6D;
        speed = arg1 / 6.5f + 0.3f;
        arg0[0xAA] = 0x28;
        blend = 8.0f;
    } else if (*(s16 *)(inner + 8) > 0) {
        if (arg2 < 1.0f) {
            speed = 1.0f;
            anim = func_1504C078();
        } else {
            anim = *(u16 *)(inner + 0xE);
            speed = arg1 / 6.0f + 0.3f;
            blend = 16.0f;
        }
    } else if (inner[0x17] != 0) {
        blend = 5.0f;
        if (*(u16 *)D_800CC284 & 0x2000) {
            if (*(u16 *)(arg0 + 0x84) != 0x283) {
                *(f32 *)(arg0 + 0x3C) *= 0.2f;
                D_800D1580 = 0xFF010604;
                func_1506E5FC();
                speed = 1.0f;
            }
            anim = 0x283;
            arg0[0x89] = 3;
            arg0[0x8A] = 3;
        } else {
            if (*(u16 *)(arg0 + 0x84) == 0x283) {
                D_800D1580 = 0xFF010604;
                func_1506E5FC();
            }
            if (*(f32 *)(arg0 + 0x44) >= 1.0f && arg0[0x89] == 0) {
                arg0[0xAA] = 0x2D;
                speed = *(f32 *)(arg0 + 0x3C) / 9.0f;
                anim = 0x4E;
            } else {
                speed = 1.0f;
                anim = func_1504C078();
            }
        }
    } else if ((*(u16 *)(inner + 0x32) & 2) && *(f32 *)(arg0 + 0x44) >= 1.0f) {
        inner[0x3C] = 0x1C;
        arg0[0xAA] = 0xF;
        speed = arg4 / 5.0f + 0.3f;
        blend = 8.0f;
        anim = 0x64;
        if (func_150ADA20() % 1000 >= 988) {
            anim = (func_150ADA20() & 1) + 0x65;
            speed = 0.65f;
            arg0[0x89] = 0xFF;
            arg0[0x83] = 0xFF;
        }
    }
    if (anim != 0 && anim != 999) {
        func_1505E650(arg0, anim & 0xFFFF, speed, blend, 0.0f, 0.0f, 0);
    }
    return anim;
}

s32 func_1000F568(s32, s32);
void func_10010558(u16, void *, s32, s32, s32, s32);
s32 func_10010894(void *);
s32 func_100109D0(void *);
void *func_1503195C(void *, s32, s32);
f32 func_15048A70(f32, f32);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void func_1505E650(void *, s32, f32, f32, f32, f32, s32);
void func_15060A30(s32, void *);

void func_1506E5FC(void);
void func_15071D38(void);
void func_15073FA0(void);
s32 func_1507BB28(s32, s32);
void func_15080828(s32);
void func_15080BE8(void);
s32 func_15080CF4(void);
s32 func_15083568(void *, s32, f32, s32);
Game90840Actor *func_15083E90(u8);
void func_150D8B88(void *);
void *func_150DBD70(u8);
void func_1514F568(void *);
void func_151D4668(void *);
void func_151D469C(void *, u8, s16, u8, s32);
void func_151D4D58(void *);
void func_1000FD38(void *, void *, s32);
s32 func_1000FF90(void *, s32, s32);
void func_10010630(u16, void *, s32, s32, s32);
void func_10010720(u16, void *, s32, s32, s32, s32);
s32 func_10010A3C(void *);
void func_1507E7E4(void *, u8, u8, u16, s32);
void func_1507EB4C(void *, s32);
void func_150FC438(void *, void *, u8, u8);
s32 func_151F2CDC(void);
void D_1000EC24(void);
void D_1000EFB4(void);
extern u16 D_800996A0[][4];
extern u16 D_800996C0[];
extern u16 D_800996C8[];
extern u16 D_800996D0[];
extern u16 D_800BE710[];
extern u8 D_800BE9A0;
extern u8 D_800BE9B4;
extern s32 D_800BE9E4;
extern u8 D_800C3A58;
extern s32 D_800CC280;
extern s32 D_800CC290;
extern Game90840Inner *D_800CC5EC;
extern u8 D_800D1940;
extern s32 D_800D1958;
extern u8 D_800D2E60[];
extern u8 D_800D2E68;
extern Game90840Marker *D_800D3098;
s32 func_151037DC(s32, s32, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_15065A5C(Game90840Actor *actor, s32 held, s32 pressed, f32 delay, s32 reset, s32 desired, s32 flag,
                  s32 expired, s32 special) {
    s32 anim;
    f32 speed;
    f32 blend;
    f32 frame;
    s32 clearAction;
    s32 notify;
    u8 handled;
    s32 sound;

    clearAction = 1;
    notify = 0;
    handled = 0;
    sound = 0;
    speed = 1.0f;
    blend = 4.0f;
    frame = 0.0f;
    anim = 0;
    if (actor->field_31C->field_11A == 3 || actor->field_104 != 0 || reset != 0) {
        pressed &= ~0x4000;
        D_800CC28C &= ~0x4000;
        if (reset != 0) {
            if (actor->field_104 == 0) {
                actor->field_1C4 = 0;
            }
            pressed &= ~0x2000;
            D_800CC28C &= ~0x2000;
        }
    }
    if (actor->field_20 > 0.0f) {
        delay += 50.0f;
    }
    switch (desired) {
    case 2:
    case 10:
    case 19:
    case 52: {
        u32 index;

        handled = 1;
        if (desired == 2) {
            index = 0;
        } else if (desired == 19) {
            index = 1;
        } else if (desired == 10) {
            index = 2;
        } else {
            index = 3;
        }
        if (flag != 0) {
            switch (desired) {
            case 52:
                func_150836CC(actor, 0x3D);
                actor->field_31C->field_11A = 0;
                break;
            case 10:
                func_150836CC(actor, 0x28);
                func_150836CC(actor, 0x29);
                actor->field_31C->field_11A = 0;
                break;
            }
        }
        if (desired == actor->field_31C->field_78) {
            actor->field_3C = 0.0f;
        }
        if (actor->field_AD != 0 && (desired == actor->field_31C->field_78 || actor->field_31C->field_11A != 0)) {
            actor->field_31C->field_78 = 0;
            actor->field_89 = 0;
            actor->field_83 = 0;
            if (desired == 10) {
                func_150836CC(actor, 0x28);
                func_150836CC(actor, 0x29);
                actor->field_31C->field_11A = 0;
            }
        } else if ((delay <= 0.0f && (pressed & 0x4000)) || reset != 0) {
            if (actor->field_31C->field_78 || reset != 0) {
                if (actor->field_31C->field_72 == 0 || reset != 0) {
                    actor->field_89 = 0xFF;
                    actor->field_8A = 0xFF;
                    actor->field_83 = 0xFF;
                    anim = D_800996A0[index][3];
                    actor->field_31C->field_11A = 3;
                    actor->field_31C->field_72 = 90;
                    notify = 1;
                }
            } else if (actor->field_31C->field_72 == 0) {
                if (((Game90840Owner *)actor->field_318)->field_73C != 1 &&
                    ((Game90840Owner *)actor->field_318)->field_73C != 3) {
                    actor->field_31C->field_1B = 0;
                    actor->field_31C->field_11A = 1;
                    anim = D_800996A0[index][0];
                    actor->field_83 = 0xFF;
                    actor->field_89 = 0xFF;
                    actor->field_31C->field_72 = 90;
                }
            }
            pressed &= ~0x4000;
        }
        if (actor->field_31C->field_78 != 0 && (pressed & 0x2000) && anim == 0 &&
            actor->field_84 == D_800996A0[index][1]) {
            anim = D_800996A0[index][2];
            actor->field_31C->field_1B++;
        }
        if ((actor->field_84 == D_800996A0[index][1] || actor->field_84 == D_800996A0[index][0] ||
             actor->field_84 == D_800996A0[index][2] || anim != 0) &&
            anim != D_800996A0[index][3]) {
            actor->field_31C->field_78 = desired;
            D_800CC284->button &= ~0x2000;
            notify = 1;
        } else {
            actor->field_31C->field_78 = 0;
        }
        if (D_800C3A58 != 0) {
            if (actor->field_31C->field_11A == 1 || actor->field_31C->field_11A == 2) {
                anim = D_800996A0[index][1];
                actor->field_83 = 0xFF;
                actor->field_31C->field_78 = desired;
                actor->field_31C->field_11A = 2;
                switch (desired) {
                case 10:
                    func_15083568(actor, 0x28, 1.0f, 0);
                    func_15083568(actor, 0x29, 1.0f, 0);
                    break;
                case 2:
                case 19:
                    func_15083568(actor, 8, 1.0f, 0);
                    break;
                }
            } else {
                actor->field_31C->field_11A = 0;
                actor->field_31C->field_78 = 0;
                switch (desired) {
                case 52:
                    func_150836CC(actor, 0x3D);
                    break;
                case 10:
                    func_150836CC(actor, 0x28);
                    func_150836CC(actor, 0x29);
                    break;
                case 2:
                case 19:
                    func_150836CC(actor, 8);
                    break;
                }
            }
        }
    }
        break;
    case 0x14:
    case 0x3F: {
        s32 startAnim;
        s32 stopAnim;
        s32 fireAnim;
        s32 slowAnim;
        s32 fastAnim;
        s32 object;

        if (desired == 0x14) {
            startAnim = 0x102;
            stopAnim = 0x103;
            object = 0x28;
            fireAnim = 0x12B;
            slowAnim = 0xF7;
            fastAnim = 0xC3;
        } else {
            startAnim = 0x2CA;
            stopAnim = 0x2CB;
            object = 0x2F;
            fireAnim = 0x2CE;
            slowAnim = 0x2CC;
            fastAnim = 0x2CD;
        }
        anim = 999;
        if (expired != 0 && actor->field_31C->field_78 != 0) {
            func_15083568(actor, object, 1.0f, 0);
        }
        if ((pressed & 0x4000) && delay <= 0.0f) {
            if (actor->field_31C->field_78 != 0) {
                actor->field_89 = 0xFF;
                actor->field_83 = 0xFF;
                actor->field_8A = 0xFF;
                actor->field_31C->field_11A = 3;
                speed = 2.0f;
                anim = stopAnim;
                actor->field_31C->field_78 = 0;
            } else {
                actor->field_89 = 0x10;
                actor->field_83 = 0x10;
                actor->field_8A = 0x10;
                speed = 2.0f;
                actor->field_31C->field_11A = 1;
                anim = startAnim;
                actor->field_31C->field_78 = desired;
            }
        }
        if (anim != 999) {
            speed = 2.0f;
        } else if (reset != 0 && actor->field_65 != 0) {
            func_150836CC(actor, object);
            actor->field_31C->field_11A = 0;
        } else if (desired == actor->field_31C->field_78) {
            actor->field_AA = 0x4B;
            if (flag != 0) {
                clearAction = 0;
            } else if (actor->field_31C->field_197 != 0) {
                actor->field_8A = 10;
                actor->field_89 = 0;
                if ((pressed & 0x2000) && actor->field_31C->field_72 == 0) {
                    actor->field_83 = 0xF;
                    actor->field_31C->field_1B4 |= 3;
                    D_800CC2B0 = 1;
                    anim = fireAnim;
                    frame = 6.0f;
                    actor->field_31C->field_72 = 40;
                }
            } else if ((pressed & 0x2000) && delay <= 0.0f && actor->field_89 == 0 &&
                       actor->field_31C->field_72 == 0) {
                actor->field_31C->field_72 = 40;
                if (actor->field_3C > 2.0f) {
                    anim = fastAnim;
                } else {
                    anim = slowAnim;
                }
                actor->field_89 = 0xF;
                actor->field_83 = 0xF;
                actor->field_8A = 0xF;
            }
        }
    }
        break;
    case 3:
        handled = 1;
        if (reset != 0 || flag != 0) {
            if (D_800BE9F0 != 10) {
                actor->field_31C->field_78 = 0;
                actor->field_31C->field_D = 0;
                actor->field_83 = 0;
            }
            if (flag != 0) {
                clearAction = 0;
            }
        } else if (actor->field_31C->field_16 == 0) {
            if (actor->field_31C->field_8 != 0) {
                actor->field_31C->field_8 -= D_800BE9A0;
                if (actor->field_31C->field_8 < 100) {
                    actor->field_31C->field_E = 0xAD;
                    actor->field_31C->field_16 = 200;
                    func_1507EB4C(actor, 0x2A);
                    speed = 1.3f;
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    anim = 0x2D;
                    actor->field_31C->field_78 = 0;
                }
            }
            if (actor->field_31C->field_16 == 0) {
                if (delay <= 0.0f && (pressed & 0x4000)) {
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    if (actor->field_31C->field_78 != 0) {
                        anim = 0x2D;
                        speed = 1.3f;
                        actor->field_31C->field_78 = 0;
                    } else {
                        actor->field_31C->field_78 = 3;
                        anim = 0x2E;
                        actor->field_31C->field_D = 0;
                        speed = 1.6f;
                    }
                } else if (actor->field_31C->field_78 == 3 && actor->field_89 != 0xFF) {
                    actor->field_31C->field_78 = 3;
                    anim = 0x2C;
                    if (D_800BE616 != 0) {
                        actor->field_8A = 10;
                    }
                    D_800CC2B2 = D_800CC284->stickX * 150;
                    if (actor->field_31C->field_84 != 0) {
                        actor->field_31C->field_12 = 0;
                    } else if (D_800CC2B2 < -0x1F40 && actor->field_31C->field_12 < -0x1B58) {
                        actor->field_76 = actor->field_7A = actor->field_76 + D_800CC264 * 7;
                        anim = 0xE0;
                        speed = 3.0f;
                    } else if (D_800CC2B2 > 0x1F40 && actor->field_31C->field_12 > 0x1B58) {
                        actor->field_76 = actor->field_7A = actor->field_76 - D_800CC264 * 7;
                        anim = 0xE0;
                        speed = 3.0f;
                    }
                    D_800CC2B4 = 10.0f;
                    blend = 8.0f;
                    actor->field_89 = 0x10;
                    actor->field_83 = 0x10;
                    if (actor->field_31C->field_D == 0) {
                        actor->field_31C->field_D = 1;
                        func_150D8B88(actor);
                    }
                }
            }
        }
        break;
    case 1:
    case 0x35:
        if ((pressed & 0x4000) && (delay <= 0.0f || desired == 0x35) && D_800CC5EC->field_4E != 1 &&
            actor->field_13C < 100 && actor->field_A9 == 0) {
            actor->field_81 = 1;
            actor->field_A9 = 2;
            actor->field_89 = 0x78;
            actor->field_24 = 6.0f;
            actor->field_1CC = -100000.0f;
            anim = 0x4A;
            actor->field_3C *= 0.5f;
            speed = 1.8f;
            actor->field_20 = 80.0f;
            actor->field_31C->field_31 = 0;
        }
        break;
    case 4:
        if (pressed & 0x4000) {
            actor->field_31C->field_78 = desired;
            return 0;
        }
        actor->field_31C->field_78 = 0;
        return 0;
    case 0x42:
        if (!(D_800D2E68 & 4)) {
            if (pressed & 0x4000) {
                actor->field_31C->field_78 = desired;
                return 0;
            }
            actor->field_31C->field_78 = 0;
        }
        return 0;
    case 5:
        if ((pressed & 0x4000) && delay <= 0.0f) {
            if (actor->field_84 == 0x2F) {
                anim = 999;
            } else {
                actor->field_31C->field_30 = 0x12;
                anim = 0x2F;
                if (D_800BE9F0 == 0x31) {
                    actor->field_31C->field_28 = D_800D3098[12].x;
                    actor->field_31C->field_2C = D_800D3098[12].z;
                    func_150DBD70(5);
                } else {
                    actor->field_31C->field_28 = D_800D3098[2].x;
                    actor->field_31C->field_2C = D_800D3098[2].z;
                    func_150DBD70(0);
                }
                actor->field_76 = 0xC000;
                speed = 1.05f;
                blend = 6.0f;
                actor->field_89 = 0xFF;
                actor->field_83 = 0xFF;
                sound = 0x143;
            }
        }
        break;
    case 6:
        if (actor->field_31C->field_78 == 0) {
            if ((pressed & 0x4000) && delay <= 0.0f && actor->field_31C->field_72 == 0) {
                actor->field_89 = 0xFF;
                actor->field_83 = 0xFF;
                anim = 0x44;
                actor->field_31C->field_78 = 6;
            }
        } else if (actor->field_84 != 0x44) {
            actor->field_89 = 0;
            actor->field_83 = 0;
            actor->field_31C->field_78 = 0;
        } else {
            anim = 999;
        }
        break;
    case 0x36: {
        Game90840Anim *current;

        if ((pressed & 0x4000) && delay <= 0.0f) {
            current = func_1503195C(actor, 0x3C, 0);
            if (current != NULL && current->field_38 < 300) {
                anim = 0x240;
                actor->field_89 = 0xFF;
                actor->field_8A = 0xFF;
                actor->field_83 = 0xFF;
            }
        }
    }
        break;
    case 7:
        if (actor->field_31C->field_78 == 0) {
            if ((pressed & 0x4000) && delay <= 0.0f && actor->field_31C->field_72 == 0) {
                actor->field_89 = 0xFF;
                actor->field_83 = 0xFF;
                anim = 0x45;
                actor->field_31C->field_78 = 7;
            }
        } else if (actor->field_84 != 0x45) {
            actor->field_89 = 0;
            actor->field_83 = 0;
            actor->field_31C->field_78 = 0;
        } else {
            anim = 999;
        }
        break;
    case 8: {
        Game90840Actor *other;

        other = &D_800CC2D0[actor->field_65] - 1;
        actor->field_8A = 0x14;
        if (pressed & 0xC000) {
            if (other->field_84 == 0 || other->field_22E != 0 || other->field_84 == 0xC || other->field_84 == 0xD) {
                u8 mode;

                mode = 0x10;
                D_800D154C = other;
                if (pressed & 0x4000) {
                    mode = 0xE;
                } else {
                    other->field_84 = 0;
                }
                other->field_218 = func_1507BB28(1, mode);
                other->field_21C = 0;
                D_800D154C = actor;
                other->field_22E = 0;
            }
            anim = 999;
        }
    }
        break;
    case 0x27:
        if (desired != actor->field_31C->field_78) {
            actor->field_31C->field_78 = 0x27;
            actor->field_1C9 = 6;
            actor->field_31C->field_17 = 1;
        }
        break;
    case 9: {
        s16 delta;

        if (D_800C3A58 != 0) {
            if (actor->field_31C->field_11A == 1 || actor->field_31C->field_11A == 2) {
                func_15063404(actor);
            } else {
                func_150634E4(actor);
            }
        }
        if (desired == actor->field_31C->field_78) {
            delta = D_800CC284->stickX * -100 - actor->field_31C->field_80;
            if (delta > 600) {
                delta = 600;
            }
            if (delta < -600) {
                delta = -600;
            }
            actor->field_31C->field_80 += delta;
            delta = D_800CC284->stickY * 32 - actor->field_31C->field_82 + 0x240;
            if (delta > 300) {
                delta = 300;
            }
            if (delta < -300) {
                delta = -300;
            }
            actor->field_31C->field_82 += delta;
            if ((reset != 0 && (actor->field_65 != 0 || actor->field_104 != 0 || actor->field_28 != 0.0f)) ||
                actor->field_AD != 0) {
                func_150634E4(actor);
            } else if (reset != 0) {
                speed = 1.4f;
                pressed |= 0x4000;
                anim = func_15063E84(actor, 0x7D, 1, 0, pressed);
                if (anim == 999) {
                    func_150634E4(actor);
                }
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->field_8A = 10;
                if (actor->field_31C->field_7D != 0) {
                    if ((held & 0x2000) && actor->field_48 < 0.6f) {
                        u16 previous;

                        previous = actor->field_31C->field_7E;

                        actor->field_31C->field_7E += (D_800CC264 * 4) / 3;
                        if ((previous ^ actor->field_31C->field_7E) & 0x100) {
                            D_800D1580 = 0x13;
                            if (actor->field_31C->field_7E & 0x200) {
                                D_800D1580 = 0x14;
                            }
                            func_15071D38();
                            D_800D1580 = 0xFF0306E0;
                            func_1506E5FC();
                            func_10010630((func_150ADA20() & 1) + 0x2F5, actor, 0x7D00, 500, 1000);
                            if (!(func_150ADA20() & 7)) {
                                func_10010720(0x5CD, actor, 0x5DC0, 500, 1000, 60);
                            }
                        }
                    } else {
                        u8 next = (actor->field_31C->field_7E * 2) | 1;

                        actor->field_31C->field_7E = (actor->field_31C->field_7E & 0xFF00) | next;
                    }
                } else {
                    func_15063A38(actor, held, 0x2010);
                    if (actor->field_84 != 0x11A && actor->field_84 != 0x7B) {
                        u8 smoke;

                        smoke = 0;
                        if (!(held & 0x2000) && (actor->field_31C->field_88 & 0x2000)) {
                            smoke = 1;
                        }
                        if (actor->field_31C->field_24 == 0 || (pressed & 0x8000)) {
                            anim = 0x11A;
                            if (!(pressed & 0x8000)) {
                                smoke = 1;
                            }
                            actor->field_31C->field_24 = 60;
                            actor->field_89 = 0xFF;
                            actor->field_83 = 0xFF;
                        } else if ((held & 0x2000) && actor->field_89 == 0) {
                            if (actor->field_3C != 0.0f) {
                                if (actor->field_44 >= 20.0f) {
                                    anim = 0x238;
                                    speed = actor->field_3C / 22.0f + 0.4f;
                                } else {
                                    anim = 0x20D;
                                }
                                if (!(held & 0x10)) {
                                    actor->field_31C->field_12 = 0;
                                    actor->field_31C->field_3C = 3;
                                } else {
                                    actor->field_31C->field_3C = 0;
                                }
                                if (D_800BE616 == 0) {
                                    actor->field_AA = 0x37;
                                }
                            } else {
                                anim = 0x7C;
                            }
                            actor->field_83 = 8;
                            if (actor->field_84 != 0x7C && actor->field_84 != 0x20D && actor->field_84 != 0x238) {
                                func_151D4668(actor);
                                func_1000FA64(0x2CF, actor->x, actor->y, actor->z, 0x7FFF, 1000, 500, D_1000EFB4,
                                              (s32)actor, (s32)D_800996C0, 0, 0);
                                if ((actor->field_4 == 0x3B || actor->field_4 == 0x80) && !(func_150ADA20() & 3)) {
                                    s32 voice;

                                    if (actor->field_4 == 0x3B) {
                                        voice = func_1000F568(0x543, 4);
                                    } else {
                                        voice = func_1000F568(0x57C, 6);
                                    }
                                    func_1000FA64(voice, actor->x, actor->y, actor->z, 0x7FFF, 1000, 500, D_1000EFB4, (s32)actor,
                                                  (s32)D_800996C0, 0, 0);
                                }
                            }
                        } else if (actor->field_2EC != 0 && D_800BE9F0 == 0x36) {
                            if ((pressed & 0x4000) && actor->field_2EC == 1 && actor->field_28 == 0.0f) {
                                blend = 16.0f;
                                speed = 0.7f;
                                anim = 0x20F;
                                actor->field_76 = 0;
                                if (actor->x > 0.0f) {
                                    actor->field_76 = 0x8000;
                                    anim = 0x20E;
                                }
                                actor->field_3C = 0.0f;
                                actor->field_89 = 0xFF;
                                actor->field_83 = 0xFF;
                                actor->field_81 = 1;
                            }
                        } else {
                            speed = 1.4f;
                            anim = func_15063E84(actor, 0x7D, 1, 0, pressed);
                        }
                        if (smoke != 0) {
                            func_151D4D58(actor);
                        }
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = func_15063E84(actor, 0x7B, 1, desired, pressed);
            if (anim != 999) {
                actor->field_31C->field_24 = 60;
            }
        }
    }
        break;
    case 0x38:
        if (desired == actor->field_31C->field_78) {
            if (reset != 0 && actor->field_65 != 0) {
                func_150836CC(actor, 0x7B);
                actor->field_31C->field_11A = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->field_8A = 10;
                func_15063A38(actor, held, 0x2010);
                if (actor->field_84 != 0x1DD) {
                    u8 smoke;

                    smoke = 0;
                    if (!(held & 0x2000) && (actor->field_31C->field_88 & 0x2000)) {
                        smoke = 1;
                    }
                    if (held & 0x2000) {
                        if (actor->field_3C != 0.0f) {
                            if (actor->field_44 >= 20.0f) {
                                anim = 0x254;
                                speed = actor->field_3C / 22.0f + 0.4f;
                            } else {
                                anim = 0x253;
                            }
                            if (!(held & 0x10)) {
                                actor->field_31C->field_3C = 3;
                                actor->field_31C->field_12 = 0;
                            }
                        } else {
                            anim = 0x1E0;
                        }
                        blend = 0;
                        actor->field_83 = 8;
                        if (actor->field_84 != 0x1E0 && actor->field_84 != 0x253 && actor->field_84 != 0x254) {
                            func_151D4668(actor);
                            func_1000FA64(0x2CF, actor->x, actor->y, actor->z, 0x7FFF, 1000, 500, D_1000EFB4,
                                          (s32)actor, (s32)D_800996C8, 0, 0);
                            if ((actor->field_4 == 0x3B || actor->field_4 == 0x80) && !(func_150ADA20() & 3)) {
                                s32 voice;

                                if (actor->field_4 == 0x3B) {
                                    voice = func_1000F568(0x543, 4);
                                } else {
                                    voice = func_1000F568(0x57C, 6);
                                }
                                func_1000FA64(voice, actor->x, actor->y, actor->z, 0x7FFF, 1000, 500, D_1000EFB4, (s32)actor,
                                              (s32)D_800996C8, 0, 0);
                            }
                        }
                        actor->field_31C->field_1A4 += D_800BE9E4 * 10;
                        if (actor->field_31C->field_1A2 >= 0xB0) {
                            actor->field_31C->field_1A2 = 0xAF;
                        }
                        actor->field_31C->field_1A2 += actor->field_31C->field_1A4 * D_800BE9E4;
                        if (actor->field_31C->field_1A2 > 0x1E00) {
                            actor->field_31C->field_1A2 = 0x1E00;
                        }
                    } else {
                        speed = 1.4f;
                        anim = func_15063E84(actor, 0x1DE, 1, 0, pressed);
                        actor->field_31C->field_1A2 = 0;
                        actor->field_31C->field_1A4 = 0;
                    }
                    if (smoke != 0) {
                        func_151D469C(actor, 5, 0x78, 0xFF, 1);
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = func_15063E84(actor, 0x1DD, 1, desired, pressed);
        }
        break;
    case 0x39:
        if (desired == actor->field_31C->field_78) {
            if (reset != 0 && actor->field_65 != 0) {
                func_150836CC(actor, 0x82);
                actor->field_31C->field_11A = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->field_8A = 10;
                func_15063A38(actor, held, 0x2010);
                if (actor->field_84 != 0x1EE) {
                    if (actor->field_84 == 0x21E) {
                        actor->field_89 = 0xFF;
                    }
                    if (actor->field_31C->field_24 == 0 || ((pressed & 0x8000) && actor->field_84 != 0x21E)) {
                        if (actor->field_28 == 0.0f) {
                            actor->field_31C->field_24 = 30;
                            actor->field_89 = 0xFF;
                            actor->field_83 = 0xFF;
                            anim = 0x21E;
                        }
                    } else if ((pressed & 0x2000) && actor->field_84 != 0x1EE && actor->field_84 != 0x21E) {
                        s32 voice;

                        if (actor->field_3C == 0.0f) {
                            anim = 0x1EB;
                        } else {
                            anim = 999;
                            D_800D1580 = 0x53;
                            func_15071D38();
                        }
                        func_1000FD38(func_151037DC, actor, actor->field_3B);
                        voice = (func_150ADA20() & 1) + 0x2F3;
                        func_1000FA64(voice, actor->x, actor->y, actor->z, 0x7D00, 1500, 500, func_151037DC, (s32)actor,
                                      actor->field_3B, 0, 0);
                        if (actor->field_318 != NULL) {
                            func_10010558((func_150ADA20() % 3) + 0x2EB, actor, 0x7D00, 100, 120, 30);
                        }
                    } else {
                        speed = 1.4f;
                        anim = func_15063E84(actor, 0x1EF, 1, 0, pressed);
                    }
                }
            }
        } else {
            speed = 1.4f;
            anim = func_15063E84(actor, 0x1EE, 1, desired, pressed);
            if (anim != 999) {
                actor->field_31C->field_24 = 30;
            }
        }
        break;
    case 0x37:
        if (desired == actor->field_31C->field_78) {
            if (reset != 0 && actor->field_65 != 0) {
                func_150836CC(actor, 0x85);
                actor->field_31C->field_11A = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->field_8A = 10;
                func_15063A38(actor, held, 0x2010);
                if ((pressed & 0x2000) && actor->field_84 != 0x1F7 && actor->field_31C->field_19E == 0) {
                    if (func_150ADA20() & 3) {
                        anim = 0x1F4;
                    } else {
                        anim = 0x235;
                    }
                    blend = 0;
                    actor->field_31C->field_19E = 120;
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                } else if (pressed & 0x4000) {
                    speed = 1.4f;
                    anim = func_15063E84(actor, 0x1F8, 1, 0, pressed);
                }
            }
        } else {
            speed = 1.4f;
            anim = func_15063E84(actor, 0x1F7, 1, desired, pressed);
        }
        break;
    case 0xB:
        if (actor->field_84 == 0x68) {
            if (actor->field_2D0->field_8 < 68.0f && actor->field_222 != 0) {
                D_800CC2B2 = actor->field_7A - func_15063390(actor) - 0x2000;
            }
            anim = 999;
            D_800CC2B4 = 4.0f;
        } else if ((pressed & 0x4000) && delay <= 0.0f) {
            speed = 1.2f;
            anim = 0x68;
            blend = 6.0f;
            actor->field_89 = 0xFF;
            actor->field_83 = 0xFF;
        }
        break;
    case 0xC:
    case 0x16: {
        anim = 999;
        if (reset != 0 && desired == 0x16) {
            if (desired == actor->field_31C->field_78) {
                s32 stop;

                stop = 1;
                if ((s32)actor->field_28 == 0) {
                    pressed |= 0x4000;
                    anim = func_15063E84(actor, 0x78, 1, 0, pressed);
                    if (anim != 999) {
                        stop = 0;
                    }
                }
                if (stop != 0) {
                    func_150836CC(actor, 0x24);
                    actor->field_31C->field_11A = 0;
                    actor->field_83 = 0;
                    actor->field_89 = 0;
                }
            }
        } else if (desired == actor->field_31C->field_78) {
            actor->field_8A = 10;
            if (reset != 0 && (actor->field_65 != 0 || (s32)actor->field_28 != 0)) {
                func_150836CC(actor, 0x24);
                actor->field_31C->field_11A = 0;
            } else if (flag != 0) {
                if (desired == 0x16 || (desired == 0xC && actor->field_28 == 0.0f && actor->field_1CA != 0)) {
                    clearAction = 0;
                } else {
                    func_150836CC(actor, 0x24);
                    actor->field_31C->field_11A = 0;
                }
            } else if ((pressed & 0x4000) || reset != 0) {
                pressed |= 0x4000;
                anim = func_15063E84(actor, 0x78, 1, 0, pressed);
                if (anim == 999 && reset != 0) {
                    func_150836CC(actor, 0x24);
                    actor->field_31C->field_11A = 0;
                    actor->field_83 = 0;
                }
            } else if ((pressed & 0x2000) && actor->field_84 != 0x76 && actor->field_31C->field_19E == 0) {
                if (actor->field_31C->field_1B2 != 0) {
                    anim = 0x2C7;
                } else if (desired == 0xC || D_800BE9F0 == 0x2B || D_800BE616 == 0) {
                    anim = 0x207;
                } else {
                    anim = 0x77;
                }
                blend = 0;
                actor->field_89 = 0xFF;
                actor->field_83 = 0xFF;
                if (actor->field_31C->field_197 != 0 && actor->field_318 != NULL) {
                    func_1512D2E4((struct Game159940Object *)actor->field_318, 0);
                }
                actor->field_31C->field_19E = 120;
            } else if (actor->field_31C->field_197 != 0 && actor->field_318 != NULL && actor->field_4 == 0x80 &&
                       func_10010894(actor) == 0 && !(func_150ADA20() & 0x7F)) {
                func_15060A30(func_1000F568(0x568, 4), actor);
            }
        } else {
            anim = func_15063E84(actor, 0x76, 1, desired, pressed);
        }
        if (desired == 0xC && (desired == actor->field_31C->field_78 || actor->field_31C->field_11A != 0)) {
            actor->field_3C = 0.0f;
            if ((s32)actor->field_28 != 0) {
                func_150836CC(actor, 0x24);
                actor->field_31C->field_11A = 0;
                actor->field_31C->field_78 = 0;
            }
        }
    }
        break;
    case 0x19:
    case 0x40: {
        s32 enterAnim;
        s32 holdAnim;

        if (desired == 0x19) {
            enterAnim = 0x10E;
            holdAnim = 0x110;
        } else {
            enterAnim = 0x2C2;
            holdAnim = 0x2C3;
        }
        if (flag != 0) {
            clearAction = 0;
        } else if (desired == actor->field_31C->field_78) {
            if (actor->field_31C->field_11A == 2) {
                if (pressed & 0x2000) {
                    anim = func_150641D8(actor, 0x113, 0x113, 0x119);
                    actor->field_89 = 0xFF;
                } else {
                    anim = func_15063E84(actor, holdAnim, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, enterAnim, 1, desired, pressed);
        }
    }
        break;
    case 0xE:
        actor->field_8A = 0x14;
        anim = 999;
        break;
    case 0xF:
        anim = 999;
        if (desired == actor->field_31C->field_78 && (flag != 0 || actor->field_65 != 0 || reset != 0)) {
            func_150836CC(actor, 0x3A);
            actor->field_31C->field_11A = 0;
            actor->field_89 = 0;
            actor->field_83 = 0;
        } else if ((pressed & 0x4000) && delay <= 0.0f) {
            anim = 0xB4;
            if (desired == actor->field_31C->field_78) {
                anim = 0xB6;
            }
            actor->field_89 = 0xFF;
            actor->field_83 = 0xFF;
            actor->field_31C->field_78 = desired;
        }
        if (desired == actor->field_31C->field_78) {
            actor->field_8A = 10;
            actor->field_3C = 0.0f;
        }
        break;
    case 0x10:
        speed = 1.4f;
        if (desired == actor->field_31C->field_78) {
            D_800CC2B2 = D_800CC284->stickX * 200;
            actor->field_8A = 10;
            if ((held & 0x2000) && actor->field_84 != 0xBE) {
                anim = 0xC1;
                speed = 1.0f;
            } else {
                anim = func_15063E84(actor, 0xC0, 1, 0, pressed);
            }
        } else {
            anim = func_15063E84(actor, 0xBE, 1, desired, pressed);
        }
        break;
    case 0x15:
        if (desired == actor->field_31C->field_78) {
            if (reset != 0 && actor->field_65 != 0) {
                func_150836CC(actor, 0x4B);
                actor->field_31C->field_11A = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->field_8A = 10;
                func_15063A38(actor, held, 0x2010);
                if ((held & 0x2000) && actor->field_84 != 0x168) {
                    if (actor->field_3C != 0.0f) {
                        actor->field_AA = 0x50;
                        actor->field_31C->field_3C = 3;
                        actor->field_31C->field_12 = 0;
                        anim = 0x22B;
                        speed = actor->field_3C * 0.0625f + 0.6f;
                        if (actor->field_44 >= 20.0f) {
                            speed = actor->field_3C / 22.0f + 0.4f;
                        }
                    } else {
                        anim = 0xE7;
                    }
                    actor->field_89 = 0;
                    actor->field_83 = 8;
                    if (actor->field_84 != 0xE7 && actor->field_84 != 0x22B) {
                        s32 anims[2];

                        anims[0] = 0xE7;
                        anims[1] = 0x22B;
                        actor->field_31C->field_1AA++;
                        func_1506AC8C(actor, 9, anims);
                    }
                } else {
                    anim = func_15063E84(actor, 0xE4, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0x168, 1, desired, pressed);
        }
        break;
    case 0x18:
    case 0x41: {
        s32 enterAnim;
        s32 fireAnim;

        if (desired == 0x18) {
            enterAnim = 0xFB;
            fireAnim = 0xFC;
        } else {
            enterAnim = 0x2C8;
            fireAnim = 0x2C9;
        }
        if (desired == actor->field_31C->field_78) {
            if (flag != 0) {
                clearAction = 0;
            } else if (actor->field_31C->field_197 != 0 && actor->field_31C->field_11A == 2) {
                actor->field_8A = 10;
                actor->field_89 = 0;
                actor->field_83 = 10;
                if ((D_800CC284->button & 0x2000) || (actor->field_31C->field_88 & 0x2000)) {
                    actor->field_31C->field_1B4 |= 1;
                    D_800CC2B0 = 1;
                }
                if (enterAnim != actor->field_84) {
                    if (!(D_800CC284->button & 0x2000) && (actor->field_31C->field_88 & 0x2000) &&
                        actor->field_31C->field_19E == 0) {
                        actor->field_31C->field_1B4 |= 2;
                        D_800CC2B0 = 1;
                        blend = 0;
                        actor->field_89 = 0xFF;
                        actor->field_83 = 0xFF;
                        anim = 0x10C;
                        actor->field_31C->field_19E = 60;
                    } else if (actor->field_84 != 0x10C) {
                        anim = 0x10A;
                    }
                }
            } else {
                actor->field_8A = 0x14;
                if ((pressed & 0x2000) && enterAnim != actor->field_84 && actor->field_31C->field_19E == 0) {
                    anim = fireAnim;
                    blend = 0;
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    actor->field_31C->field_19E = 60;
                } else {
                    anim = func_15063E84(actor, 0xC6, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, enterAnim, 1, desired, pressed);
        }
    }
        break;
    case 0x11:
        if (pressed & 0x4000) {
            Game90840Actor *bomb = func_15083E90(7);

            bomb->field_2E4 = 1;
        }
        break;
    case 0x25:
    case 0x2D:
    case 0x2E:
        actor->field_31C->field_78 = desired;
        actor->field_8A = 0x14;
        break;
    case 0x28:
        if (reset != 0) {
            actor->field_31C->field_78 = 0;
        } else if (delay <= 0.0f && (pressed & 0x4000)) {
            if (desired != actor->field_31C->field_78) {
                actor->field_31C->field_78 = desired;
            }
        }
        break;
    case 0x3C: {
        u16 before;
        u16 after;
        f32 spin;
        s16 diff;

        before = D_800CC280 - actor->field_7A;
        anim = 999;
        actor->field_239 = 0x2F;
        if (actor->field_13C != 0) {
            s16 previous;

            previous = actor->field_31C->field_18;
            actor->field_83 = 0xFF;
            actor->field_89 = 0xFF;
            if (actor->field_31C->field_18 >= 0) {
                actor->field_31C->field_18 -= 20;
            } else {
                actor->field_31C->field_18 += 20;
            }
            if ((previous ^ actor->field_31C->field_18) & 0x8000) {
                actor->field_31C->field_18 = 0;
            }
            if (actor->field_44 > 10.0f) {
                diff = actor->field_31C->field_4C - actor->field_31C->field_7E;
                if (diff < 0x2000 && diff > -0x2000 && (diff > 0x100 || diff < -0x100)) {
                    if (diff & 0x8000) {
                        actor->field_31C->field_18 -= 40;
                    } else {
                        actor->field_31C->field_18 += 40;
                    }
                    if (actor->field_31C->field_18 > 0x1000) {
                        actor->field_31C->field_18 = 0x1000;
                    }
                    if (actor->field_31C->field_18 < -0x1000) {
                        actor->field_31C->field_18 = -0x1000;
                    }
                }
            }
            actor->field_76 = actor->field_7A = actor->field_7A + (actor->field_31C->field_18 * D_800CC264) / 100;
            if (actor->field_31C->field_18 > 0x200 || actor->field_31C->field_18 < -0x200) {
                after = D_800CC280 - actor->field_7A;
                if (((before < 0x1000 || before > 0xF000) && after >= 0x1000 && after < 0x7000 &&
                     actor->field_31C->field_18 < 0) ||
                    (before > 0x7000 && after <= 0x7000 && actor->field_31C->field_18 > 0)) {
                    D_800D1580 = 0xFF0105B6;
                    func_1506E5FC();
                }
            }
            actor->field_31C->field_7E = actor->field_31C->field_4C;
            anim = 0x288;
            spin = fabsf(actor->field_31C->field_18);
            if (spin > 200.0f) {
                anim = 0x286;
            }
            if (spin > 2000.0f) {
                anim = 0x27E;
            }
            blend = 16.0f;
            if (D_800BE9B4 != 0) {
                blend = 0;
            }
            if (pressed & 0x4000) {
                Game90840Actor *ball;

                ball = func_15083E90(6);
                ball->field_3C = 80.0f;
                if (spin > 2000.0f) {
                    ball->field_3C = (spin + 1000.0f) / 36.0f;
                } else {
                    ball->field_3C = (spin + 2000.0f) / 80.0f;
                }
                ball->field_104 = 0;
                ball->field_13D = 0;
                ball->field_218 = 0;
                ball->field_232 = 2;
                actor->field_13C = 0;
                actor->field_83 = 0;
                actor->field_89 = 10;
            }
        } else if ((pressed & 0x4000) && delay <= 0.0f && actor->field_8A == 0) {
            if (actor->field_84 != 0x27D) {
                if (actor->field_89 == 0 || actor->field_84 < 0x27A || actor->field_84 >= 0x27E) {
                    anim = 0x27A;
                } else if (actor->field_103 != 0 || actor->field_107 != 0) {
                    anim = actor->field_84 + 1;
                }
                if (anim != 999) {
                    actor->field_107 = 0;
                    actor->field_83 = 0xFF;
                    actor->field_89 = 0xFF;
                }
            }
        }
    }
        break;
    case 0x21:
        if (reset != 0 && actor->field_65 != 0) {
            func_150836CC(actor, 0x58);
            actor->field_31C->field_11A = 0;
        } else if (flag != 0) {
            clearAction = 0;
        } else if (delay <= 0.0f) {
            if (desired == actor->field_31C->field_78) {
                if (actor->field_31C->field_11A == 2) {
                    if (pressed & 0x2000) {
                        anim = func_150641D8(actor, 0x129, 0x12A, 0x128);
                        speed = 1.3f;
                        actor->field_89 = 0xFF;
                    } else {
                        anim = func_15063E84(actor, 0x121, 1, 0, pressed);
                        speed = 1.4f;
                    }
                }
            } else {
                anim = func_15063E84(actor, 0x120, 1, desired, pressed);
                speed = 1.4f;
            }
        }
        break;
    case 0x22:
        speed = 1.4f;
        if (reset != 0 && actor->field_65 != 0) {
            func_150836CC(actor, 0x56);
            actor->field_31C->field_11A = 0;
        } else if (flag != 0) {
            clearAction = 0;
        } else if (desired == actor->field_31C->field_78 && delay <= 0.0f) {
            if (actor->field_31C->field_11A == 2) {
                if (pressed & 0x2000) {
                    anim = func_150641D8(actor, 0x15F, 0x15F, 0x15F);
                    speed = 1.3f;
                    actor->field_89 = 0xFF;
                } else {
                    anim = func_15063E84(actor, 0x15E, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0x15D, 1, desired, pressed);
        }
        break;
    case 0x24: {
        if (reset != 0) {
            if (desired == actor->field_31C->field_78) {
                s32 stop;

                stop = 1;
                if ((s32)actor->field_28 == 0 && actor->field_31C->field_11A == 2) {
                    pressed |= 0x4000;
                    anim = func_15063E84(actor, 0x155, 1, 0, pressed);
                    if (anim != 999) {
                        stop = 0;
                    }
                }
                if (stop != 0) {
                    func_150836CC(actor, 0x63);
                    actor->field_31C->field_11A = 0;
                    actor->field_83 = 0;
                    actor->field_89 = 0;
                }
            }
        } else if (desired == actor->field_31C->field_78) {
            if (reset != 0 && actor->field_65 != 0) {
                func_150836CC(actor, 0x63);
                actor->field_31C->field_11A = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else if (actor->field_31C->field_197 != 0 && actor->field_31C->field_11A == 2 && reset == 0) {
                actor->field_8A = 10;
                actor->field_89 = 0;
                actor->field_83 = 10;
                if (actor->field_31C->field_19E == 0 &&
                    ((D_800CC284->button & 0x2000) || (actor->field_31C->field_88 & 0x2000))) {
                    actor->field_31C->field_1B4 |= 1;
                    D_800CC2B0 = 1;
                }
                if (actor->field_84 != 0x152) {
                    if (!(D_800CC284->button & 0x2000) && (actor->field_31C->field_88 & 0x2000) &&
                        actor->field_84 == 0x157 && actor->field_31C->field_19E == 0) {
                        actor->field_31C->field_1B4 |= 2;
                        D_800CC2B0 = 1;
                        blend = 0;
                        actor->field_89 = 0xFF;
                        actor->field_83 = 0xFF;
                        actor->field_31C->field_19E = 120;
                        anim = 0x156;
                        if (actor->field_318 != NULL) {
                            s32 kind = actor->field_184 & 0x1F;

                            if (kind == 5 || kind == 3 || kind == 6 || kind == 9) {
                                s32 voice = (func_150ADA20() % 3) + 0x2EB;

                                func_10010558(voice, actor, 0x7D00, 100, 120, 110);
                            }
                        }
                    } else if (actor->field_84 != 0x156) {
                        anim = 0x157;
                    }
                }
            } else {
                actor->field_8A = 0x14;
                if (reset != 0) {
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    anim = 0x155;
                    if ((s32)actor->field_28 != 0) {
                        func_150836CC(actor, 0x63);
                        actor->field_31C->field_11A = 0;
                    }
                } else if ((pressed & 0x2000) && actor->field_84 != 0x152 && actor->field_31C->field_19E == 0) {
                    anim = 0x154;
                    blend = 0;
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    actor->field_31C->field_19E = 120;
                } else {
                    anim = func_15063E84(actor, 0x155, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0x152, 1, desired, pressed);
        }
    }
        break;
    case 0x3B:
        if (D_800C3A58 != 0) {
            if (desired == actor->field_31C->field_78) {
                func_15083568(actor, 0x89, 1.0f, 0);
                actor->field_31C->field_11A = 2;
            } else {
                func_150836CC(actor, 0x89);
                actor->field_31C->field_11A = 0;
            }
        }
        if ((desired == actor->field_31C->field_78 || actor->field_31C->field_11A != 0) && actor->field_AD != 0) {
            actor->field_31C->field_78 = 0;
            actor->field_89 = 0;
            actor->field_83 = 0;
            func_150836CC(actor, 0x89);
            actor->field_31C->field_11A = 0;
        } else if (desired == actor->field_31C->field_78) {
            if (reset != 0 && (actor->field_65 != 0 || actor->field_104 != 0 || actor->field_13C != 0)) {
                func_150836CC(actor, 0x89);
                actor->field_31C->field_11A = 0;
                actor->field_31C->field_78 = 0;
            } else if (reset != 0) {
                pressed |= 0x4000;
                anim = func_15063E84(actor, 0x226, 1, 0, pressed);
                if (anim == 999) {
                    func_150836CC(actor, 0x89);
                    actor->field_31C->field_11A = 0;
                    actor->field_31C->field_78 = 0;
                    actor->field_83 = 0;
                }
            } else if (flag != 0) {
                clearAction = 0;
            } else {
                actor->field_8A = 0x14;
                func_15063A38(actor, held, 0x2010);
                if (actor->field_31C->field_19E == 0 && ((D_800CC290 & 0x2000) || (actor->field_31C->field_88 & 0x2000))) {
                    if (actor->field_31C->field_198 == 2) {
                        actor->field_31C->field_1B4 |= 4;
                        D_800CC2B0 = 1;
                    } else {
                        actor->field_31C->field_1B4 |= 1;
                        D_800CC2B0 = 1;
                    }
                }
                if (reset != 0) {
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    anim = 0x226;
                    if ((s32)actor->field_28 != 0) {
                        func_150836CC(actor, 0x89);
                        actor->field_31C->field_11A = 0;
                    }
                } else if ((((D_800CC290 & 0x10) && !(D_800CC290 & 0x2000) && (actor->field_31C->field_88 & 0x2000)) ||
                            (!(D_800CC290 & 0x10) && (D_800CC28C & 0x2000))) &&
                           actor->field_84 != 0x225 && actor->field_84 != 0x222 && actor->field_84 != 0x236 &&
                           actor->field_84 != 0x227 && actor->field_84 != 0x237 && actor->field_31C->field_19E == 0) {
                    if (D_800CC284->button & 0x10) {
                        if (func_150ADA20() & 3) {
                            anim = 0x227;
                        } else {
                            anim = 0x237;
                        }
                        actor->field_31C->field_1B4 |= 2;
                        D_800CC2B0 = 1;
                    } else {
                        if (func_150ADA20() & 3) {
                            anim = 0x222;
                        } else {
                            anim = 0x236;
                        }
                    }
                    blend = 0;
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    actor->field_31C->field_19E = 60;
                } else if ((D_800CC290 & 0x10) && (D_800CC290 & 0x2000) && actor->field_84 != 0x225) {
                    actor->field_89 = 0;
                    actor->field_8A = 8;
                    actor->field_83 = 8;
                    if (actor->field_84 != 0x222 && actor->field_84 != 0x236 && actor->field_84 != 0x227 &&
                        actor->field_84 != 0x237) {
                        if (actor->field_44 >= 1.0f || actor->field_31C->field_23 > 0) {
                            anim = 0x223;
                            if (actor->field_44 >= 20.0f) {
                                anim = 0x31B;
                                speed = actor->field_3C / 22.0f + 0.4f;
                            }
                        } else {
                            anim = 0x221;
                        }
                    }
                } else {
                    anim = func_15063E84(actor, 0x226, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0x225, 1, desired, pressed);
        }
        break;
    case 0x12:
        if ((desired == actor->field_31C->field_78 || actor->field_31C->field_11A != 0) && actor->field_AD != 0) {
            actor->field_31C->field_78 = 0;
            actor->field_89 = 0;
            actor->field_83 = 0;
            actor->field_31C->field_11A = 0;
        } else if (desired == actor->field_31C->field_78) {
            actor->field_3C = 0.0f;
            if (reset != 0 && actor->field_65 != 0) {
                actor->field_31C->field_11A = 0;
            } else {
                actor->field_8A = 0x14;
                if ((D_800CC284->button & 0x2000) || (actor->field_31C->field_88 & 0x2000)) {
                    if (actor->field_31C->field_198 == 2) {
                        actor->field_31C->field_1B4 |= 8;
                        D_800CC2B0 = 1;
                    } else {
                        actor->field_31C->field_1B4 |= 1;
                        D_800CC2B0 = 1;
                    }
                }
                if (reset != 0) {
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    anim = 0xC6;
                    if ((s32)actor->field_28 != 0) {
                        actor->field_31C->field_11A = 0;
                    }
                } else if (!(D_800CC284->button & 0x2000) && (actor->field_31C->field_88 & 0x2000) &&
                           actor->field_84 != 0xC4 && actor->field_31C->field_19E == 0) {
                    anim = 0xC7;
                    blend = 0;
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    actor->field_31C->field_19E = 60;
                } else if ((D_800CC284->button & 0x2000) && actor->field_84 != 0xC4) {
                    actor->field_89 = 0;
                    actor->field_8A = 8;
                    actor->field_83 = 8;
                    if (actor->field_84 != 0xC7) {
                        anim = 0x10A;
                    }
                } else {
                    anim = func_15063E84(actor, 0xC6, 1, 0, pressed);
                }
            }
        } else {
            anim = func_15063E84(actor, 0xC4, 1, desired, pressed);
            if (anim != 999) {
                actor->field_3C = 0.0f;
            }
        }
        break;
    case 0x23:
        if (desired == actor->field_31C->field_78) {
            if (reset != 0 && actor->field_65 != 0) {
                func_150836CC(actor, 0x16);
                actor->field_31C->field_11A = 0;
            } else if (flag != 0) {
                clearAction = 0;
            } else if (actor->field_31C->field_197 != 0 && actor->field_31C->field_11A == 2) {
                actor->field_8A = 10;
                actor->field_89 = 0;
                actor->field_83 = 10;
                if (actor->field_31C->field_19E == 0 &&
                    ((D_800CC284->button & 0x2000) || (actor->field_31C->field_88 & 0x2000))) {
                    actor->field_31C->field_1B4 |= 1;
                    D_800CC2B0 = 1;
                }
                if (actor->field_84 != 0x163) {
                    if (actor->field_31C->field_199 >= 6 || ((pressed & 0x8000) && actor->field_84 != 0x26E)) {
                        if (actor->field_28 == 0.0f) {
                            actor->field_89 = 0xFF;
                            actor->field_83 = 0xFF;
                            actor->field_31C->field_19E = 180;
                            anim = 0x26E;
                            actor->field_31C->field_199 = 0;
                        }
                    } else if (!(D_800CC284->button & 0x2000) && (actor->field_31C->field_88 & 0x2000) &&
                               actor->field_84 == 0x165 && actor->field_31C->field_19E == 0) {
                        actor->field_31C->field_1B4 |= 2;
                        D_800CC2B0 = 1;
                        blend = 0;
                        actor->field_89 = 0xFF;
                        actor->field_83 = 0xFF;
                        anim = 0x167;
                        actor->field_31C->field_199++;
                        actor->field_31C->field_19E = 30;
                    } else if (actor->field_84 != 0x167) {
                        anim = 0x165;
                    }
                }
            } else {
                actor->field_8A = 0x14;
                if (actor->field_84 != 0x163 &&
                    (actor->field_31C->field_199 >= 6 || ((pressed & 0x8000) && actor->field_84 != 0x26E))) {
                    if (actor->field_28 == 0.0f) {
                        actor->field_89 = 0xFF;
                        actor->field_83 = 0xFF;
                        actor->field_31C->field_19E = 180;
                        anim = 0x26E;
                        actor->field_31C->field_199 = 0;
                    }
                } else if ((pressed & 0x2000) && actor->field_84 != 0x163 && actor->field_84 != 0x166 &&
                           actor->field_31C->field_19E == 0) {
                    blend = 0;
                    actor->field_89 = 0xFF;
                    actor->field_83 = 0xFF;
                    anim = 0x166;
                    actor->field_31C->field_199++;
                    actor->field_31C->field_19E = 30;
                } else {
                    anim = func_15063E84(actor, 0x164, 1, 0, pressed);
                    if (anim == 0x163) {
                        actor->field_31C->field_199 = 0;
                    }
                }
            }
        } else {
            anim = func_15063E84(actor, 0x163, 1, desired, pressed);
        }
        break;
    case 0x17: {
        s32 allowed;
        f32 angle;

        anim = 999;
        if ((pressed & 0x4000) && delay <= 0.0f) {
            allowed = 1;
            if (actor->field_31C->field_7A != 0) {
                angle = func_15048A70(((Game90840Marker *)((u8 *)D_800D3098 + actor->field_31C->field_7A * 0x34))->field_10, actor->field_40);
                if (((Game90840Marker *)((u8 *)D_800D3098 + actor->field_31C->field_7A * 0x34))->field_18 != 0 && (angle < -90.0f || angle > 90.0f)) {
                    allowed = 0;
                }
            }
            if (allowed != 0) {
                actor->field_89 = 0xFF;
                actor->field_83 = 0xFF;
                actor->field_31C->field_78 = 0x17;
                anim = 0x8E;
                actor->field_76 = (u32)(((Game90840Marker *)((u8 *)D_800D3098 + actor->field_31C->field_7A * 0x34))->field_10 * 182.04445f) - 0x4000;
            }
        }
    }
        break;
    case 0x1A:
        handled = 1;
        anim = 999;
        if (desired != actor->field_31C->field_78) {
            if ((pressed & 0x4000) && delay <= 0.0f) {
                actor->field_89 = 0xFF;
                actor->field_8A = 0xFF;
                actor->field_83 = 0xFF;
                actor->field_3C = 0.0f;
                anim = 0x12C;
                actor->field_31C->field_78 = desired;
                func_15080828(0);
            }
        } else if (flag != 0) {
            func_15080BE8();
            actor->field_31C->field_78 = 0;
        } else if (func_15080CF4() != 0) {
            if (D_800D1940 == 0x42) {
                actor->field_31C->field_78 = 0;
                anim = 0x358;
                D_800D2E60[D_800D1940 >> 3] |= 1 << (D_800D1940 & 7);
            } else {
                anim = 0x12E;
            }
            actor->field_89 = 0xFF;
            actor->field_83 = 0xFF;
        } else if (actor->field_84 != 0x12C && (D_800BE710[D_800C3E78] & 0x8000) &&
                   (!(D_800D1958 & 0x20) || func_151F2CDC() == 0)) {
            anim = 0x142;
        }
        break;
    case 0x2A:
        handled = 1;
        anim = 999;
        if (desired != actor->field_31C->field_78) {
            if (delay <= 0.0f && actor->field_110 == 0 && actor->field_8A == 0) {
                actor->field_89 = 0xFF;
                actor->field_8A = 0xFF;
                actor->field_83 = 0xFF;
                actor->field_3C = 0.0f;
                actor->field_31C->field_78 = desired;
                anim = 0x26F;
                actor->field_276 = 6;
                actor->field_282 = 100;
                actor->field_278 = 0;
                actor->field_284 = 0;
                func_15080828(1);
            }
        } else if (flag != 0) {
            func_15080BE8();
            actor->field_31C->field_78 = 0;
        } else if (func_15080CF4() != 0) {
            actor->field_31C->field_78 = 0;
            actor->field_89 = 0xFF;
            actor->field_83 = 0;
            func_1507EABC((struct GameAB760State *)actor);
        } else {
            s32 voices[2] = { 57, 53 };

            actor->field_282 = 100;
            if (actor->field_284 == 0) {
                actor->field_278 += D_800BE9E4;
                if ((func_150ADA20() % 120) + 180 < actor->field_278) {
                    func_1507E7E4(actor, voices[func_150ADA20() & 1], 1, (func_150ADA20() % 180) + 0x1A4, 0);
                    actor->field_278 = 0;
                    actor->field_284 = 1;
                }
            } else if (actor->field_284 != 0 && actor->field_6F == actor->field_70) {
                actor->field_284 = 0;
            }
            actor->field_89 = 10;
            actor->field_8A = 10;
            actor->field_83 = 10;
        }
        break;
    case 0x1B: {
        Game90840Actor *other;
        s32 mode;
        s32 pressAnim;
        s32 quietAnim;
        s32 kind;
        s32 boost;
        s32 next;

        other = &D_800CC2D0[actor->field_65] - 1;
        actor->field_31C->field_78 = 0x1B;
        actor->field_8A = 0x14;
        if (D_800BE616 == 0 || actor->field_65 != 0) {
            clearAction = 0;
        }
        if (actor->field_31C->field_19E == 0) {
            next = 0;
            mode = 4;
            if (other->field_4 == 0x23) {
                mode = 0xD;
                pressAnim = 0x10;
                quietAnim = 0x15;
                kind = 0xA;
                boost = 0xC;
            } else {
                pressAnim = 0xB;
                quietAnim = 0xC;
                kind = 1;
                boost = 0;
            }
            if (D_800CC284->button & 0x2000) {
                if (mode != other->field_232) {
                    func_10010A3C(other);
                    func_100109D0(other);
                }
                other->field_232 = mode;
                other->field_218 = 0;
                actor->field_31C->field_199 = 1;
                if (kind != other->field_84 || (D_800C3A58 != 0 && boost != 0)) {
                    func_150FC438(other, actor, 0, kind);
                    func_10010A3C(other);
                    if (actor->field_4 == 0x80 && !(func_150ADA20() & 3)) {
                        func_1000FA64(func_1000F568(0x57C, 6), actor->x, actor->y, actor->z, 0x7FFF, 1000, 500,
                                      D_1000EFB4, (s32)actor, (s32)D_800996D0, 0, 0);
                    }
                }
                if (D_800BE9E4 < actor->field_31C->field_24) {
                    actor->field_31C->field_24 -= D_800BE9E4;
                } else {
                    next = quietAnim;
                    func_100109D0(other);
                }
            } else if (D_800C3A58 != 0 && boost != other->field_232 && boost != 0) {
                other->field_232 = boost;
                other->field_218 = 0;
            } else if (actor->field_31C->field_199 == 1) {
                actor->field_31C->field_199 = 0;
                if (func_1000FF90(D_1000EC24, -1, -1) == -1) {
                    func_1000FA64((func_150ADA20() % 3) + 0x618, actor->x, actor->y, actor->z, 0x7D00, 500, 200,
                                  D_1000EC24, 30, 0, 0x300, 0);
                }
            }
            if (pressed & 0x4000) {
                next = pressAnim;
                func_10010A3C(other);
                func_100109D0(other);
            }
            if (next != 0) {
                actor->field_31C->field_24 = 600;
                actor->field_31C->field_19E = 150;
                func_1000FA64((func_150ADA20() % 3) + 0x618, actor->x, actor->y, actor->z, 0x7D00, 500, 200,
                              D_1000EC24, 30, 0, 0x300, 0);
                other->field_232 = next;
                other->field_218 = 0;
            }
        }
        anim = 999;
    }
        break;
    case 0x26: {
        s32 holdAnim;
        s32 fireAnim;
        s32 object;
        s32 voice;

        holdAnim = 0x176;
        if (actor->field_4 == 0x75 || actor->field_4 == 0xB1) {
            fireAnim = 0x16B;
            object = 0x64;
            voice = 0x11;
        } else {
            holdAnim = 0x175;
            fireAnim = 0x16C;
            object = 0x2C;
            voice = 0x12;
        }
        if (flag != 0) {
            if (desired == actor->field_31C->field_78 || actor->field_31C->field_19B == 4) {
                if (func_1503195C(actor, object, 0) != NULL || actor->field_31C->field_19B == 4) {
                    func_150836CC(actor, object);
                    D_800D1580 = (voice & 0xFFFF) | 0x10000;
                    func_15073FA0();
                    if (actor->field_31C->field_19A != 0) {
                        actor->field_31C->field_19A--;
                    }
                }
                actor->field_31C->field_19B = 0;
                actor->field_31C->field_11A = 0;
            }
        } else {
            func_15063A38(actor, held, 0x10);
            if (actor->field_31C->field_19B == 1) {
                if (desired != actor->field_31C->field_78) {
                    actor->field_31C->field_78 = desired;
                    actor->field_31C->field_11A = 1;
                    actor->field_89 = 0x1E;
                    actor->field_8A = 0x1E;
                    actor->field_83 = 0x1E;
                    actor->field_31C->field_19B = 2;
                    anim = holdAnim;
                    actor->field_31C->field_19C = 240;
                    actor->field_31C->field_1AA++;
                }
            } else if (actor->field_31C->field_19B == 2) {
                if (!(D_800CC290 & 4) && !(actor->field_2F8 & 0x10)) {
                    actor->field_31C->field_19B = 3;
                }
                if (D_800BE9E4 < actor->field_31C->field_19C) {
                    actor->field_31C->field_19C -= D_800BE9E4;
                } else {
                    actor->field_31C->field_19B = 0;
                    actor->field_31C->field_78 = 0;
                    actor->field_125 = 0;
                    func_15063B64(actor);
                }
            } else if (actor->field_31C->field_19B == 3 && delay <= 0.0f && holdAnim != actor->field_84) {
                actor->field_89 = 0xFF;
                actor->field_83 = 0xFF;
                actor->field_31C->field_19B = 4;
                anim = fireAnim;
                actor->field_31C->field_78 = 0;
                actor->field_31C->field_11A = 3;
                if (actor->field_31C->field_19A != 0) {
                    actor->field_31C->field_19A--;
                }
            }
        }
    }
        break;
    case 0x3A: {
        Game90840Actor *spawned;
        s32 kind;
        s16 angle;
        f32 x;
        f32 y;
        f32 z;

        if (D_800BE9F0 == 0x3F) {
            kind = 0xBA;
        } else {
            kind = 0x89;
        }
        if (flag != 0) {
            if (desired == actor->field_31C->field_78) {
                spawned = func_15063C60(actor, kind);
                if (spawned != NULL) {
                    spawned->field_65 = 0;
                    spawned->field_24 = 4.0f;
                    spawned->field_20 = 0.0f;
                    spawned->field_3C = 0.0f;
                }
                actor->field_31C->field_19B = 0;
                actor->field_31C->field_78 = 0;
                actor->field_31C->field_11A = 0;
            }
        } else {
            func_15063A38(actor, held, 0x10);
            if (actor->field_31C->field_19B == 5) {
                if (desired != actor->field_31C->field_78) {
                    if (kind == 0x89) {
                        spawned = (Game90840Actor *)func_15083568(actor, 0x86, 1.0f, 0);
                    } else {
                        spawned = (Game90840Actor *)func_15083568(actor, 0x9F, 1.0f, 0);
                    }
                    if (spawned != NULL) {
                        actor->field_31C->field_78 = desired;
                        anim = 0x1F9;
                        actor->field_31C->field_11A = 1;
                        actor->field_89 = 0x1E;
                        actor->field_8A = 0xFF;
                        actor->field_83 = 0xFF;
                        actor->field_31C->field_19B = 6;
                        spawned->field_125 = 0xFF;
                        func_15062BDC((u8 *)spawned, 1.0f, 1.0f);
                        spawned->field_2E4 = 0xF0;
                        spawned->field_2E8 = 0xF0;
                        spawned->field_124 = D_800C3E78 + 1;
                        spawned->field_F8 = 0x401807;
                        func_1505E650(spawned, 2, 0.0f, 0.0f, 0.0f, 0.0f, 0);
                        func_1514F568(spawned);
                    } else {
                        actor->field_31C->field_19B = 0;
                    }
                }
            } else if (actor->field_31C->field_19B == 6) {
                if (!(D_800CC290 & 4)) {
                    actor->field_31C->field_19B = 7;
                }
            } else if (actor->field_31C->field_19B == 7 && delay <= 0.0f && actor->field_84 != 0x1F9) {
                actor->field_89 = 0xFF;
                actor->field_83 = 0xFF;
                actor->field_31C->field_19B = 0;
                anim = 0x1FC;
                actor->field_31C->field_78 = 0;
                actor->field_31C->field_11A = 0;
                if (actor->field_31C->field_19A != 0) {
                    actor->field_31C->field_19A--;
                }
                actor->field_31C->field_1AA++;
                spawned = func_15063C60(actor, kind);
                if (spawned != NULL) {
                    f32 power = (0xF0 - spawned->field_2E4) * 210.0f / 240.0f;

                    power += 40.0f;
                    spawned->field_65 = 0;
                    if (actor->field_31C->field_198 != 0) {
                        angle = (30.0f - actor->field_31C->field_170) * 182.04445f;
                    } else {
                        angle = 0x1555;
                    }
                    func_1505A184(angle, power, 0.0f, &x, &y, &z);
                    spawned->field_20 = -y;
                    spawned->field_3C = x;
                    spawned->field_24 = 4.0f;
                    spawned->field_76 = spawned->field_7A = actor->field_7A - actor->field_31C->field_12;
                }
            }
        }
    }
        break;
    case 0x3E:
        if (actor->field_128 == 0) {
            if (actor->field_83 == 0) {
                actor->field_83 = 1;
            }
            if (actor->field_31C->field_12C >= D_800BE9E4) {
                actor->field_31C->field_12C -= D_800BE9E4;
                actor->field_AA = 0x96;
            } else {
                actor->field_AA = 0x4B;
                actor->field_31C->field_12C = 0;
            }
        }
        break;
    }
    if (reset != 0 || flag != 0) {
        actor->field_31C->field_72 = 0;
        if (flag != 0) {
            anim = 0;
            handled = 1;
            if (clearAction != 0) {
                actor->field_31C->field_78 = 0;
            }
        } else {
            actor->field_31C->field_75 = 0;
            actor->field_31C->field_78 = 0;
            if (actor->field_31C->field_11A != 3) {
                actor->field_31C->field_11A = 0;
            }
        }
    }
    if (anim != 0 && anim != 999 && special == 0) {
        func_1505E650(actor, anim & 0xFFFF, speed, blend, frame, 0.0f, 0);
    }
    if (notify != 0) {
        actor->field_31C->field_58 = 1;
    }
    if (sound != 0) {
        func_15060A30(sound, actor);
    }
    if (handled != 0) {
        return 1000;
    }
    return anim;
}
