#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1C1150.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

typedef struct Game1C1150Event {
    u8 pad0[4];
    u8 type;
} Game1C1150Event;

void func_1504715C(void *, void *);
void func_151C329C(f32 *, u8, s32);
void func_151DC260(f32 *, void *, u8, u8, s32);
void func_151DC484(f32 *, void *, u8, u8, s32);
u32 func_10024770(void);
extern s32 D_80043B40[];
extern f32 D_800CC2C0;
extern f32 D_800CC2C4;
extern f32 D_800CC2C8;
void func_150A11C4(void *);
s32 func_150A1DA0(void *, s32, s32);

void func_15193CA0(Game1C1150Event *arg0, u8 arg1, u8 arg2, s32 arg3) {
    f32 pos[3];
    u8 hit[0x24];
    u8 kind;

    func_1504715C(hit, arg0);
    pos[0] = D_800CC2C0;
    pos[1] = D_800CC2C4;
    pos[2] = D_800CC2C8;
    {
        u32 p;
        s32 sum;
        u32 end;

        sum = 0;
        p = (u32)func_150A11C4;
        end = (u32)func_150A1DA0;
        while (p < end) {
            sum ^= *(s32 *)p;
            p += 4;
        }
        if (sum != 0xA3C35D52) {
            // RULE-EXCEPTION: reuse, p holds the checksum cursor then the tamper target; the reference keeps both in $v1 and spills the target to p's home (0x15193D48 sw $v1,0x38($sp)); a separate dst local scores 144, reusing end or sum instead scores 86 / 58
            p = (u32)&D_80043B40[(func_10024770() & 0xFF) * 8];
            *(s32 *)p = func_10024770() & 0x3FFFF7;
        }
    }
    // RULE-EXCEPTION: redundant tests, the reference compares 0x6, 0x5 and 0x25 twice (0x15193D74/0x15193D7C, 0x15193FB4/0x15193FBC, 0x1519421C/0x15194224 beq $v1,$v0); dropping the repeats scores 710 / 685 / 615
    if (arg0->type == 0x6 || arg0->type == 0x6 || arg0->type == 0x9 || arg0->type == 0xC || arg0->type == 0xF || arg0->type == 0x10 || arg0->type == 0x12 || arg0->type == 0x17 || arg0->type == 0x1B || arg0->type == 0x1E || arg0->type == 0x28 || arg0->type == 0x29 || arg0->type == 0x2A || arg0->type == 0x2B || arg0->type == 0x2C || arg0->type == 0x2D || arg0->type == 0x2E || arg0->type == 0x30 || arg0->type == 0x34 || arg0->type == 0x38 || arg0->type == 0x3A || arg0->type == 0x41 || arg0->type == 0x42 || arg0->type == 0x4B || arg0->type == 0x46 || arg0->type == 0x47 || arg0->type == 0x49 || arg0->type == 0x4A || arg0->type == 0x4C || arg0->type == 0x4D || arg0->type == 0x4E || arg0->type == 0x4F || arg0->type == 0x51 || arg0->type == 0x52 || arg0->type == 0x55 || arg0->type == 0x56 || arg0->type == 0x5D || arg0->type == 0x60 || arg0->type == 0x61 || arg0->type == 0x62 || arg0->type == 0x63 || arg0->type == 0x66 || arg0->type == 0x67 || arg0->type == 0x6F || arg0->type == 0x70 || arg0->type == 0x73 || arg0->type == 0x77 || arg0->type == 0x7B || arg0->type == 0x7D || arg0->type == 0x7E || arg0->type == 0x7F || arg0->type == 0x82 || arg0->type == 0x83 || arg0->type == 0x84 || arg0->type == 0x89 || arg0->type == 0x8C || arg0->type == 0x8E || arg0->type == 0x8F || arg0->type == 0x91 || arg0->type == 0x94 || arg0->type == 0x9E || arg0->type == 0xA1 || arg0->type == 0xA6 || arg0->type == 0xAB || arg0->type == 0xAC || arg0->type == 0xB2 || arg0->type == 0xB4 || arg0->type == 0xB7 || arg0->type == 0xB8 || arg0->type == 0xB9) {
        func_151C329C(pos, arg2, arg3);
        return;
    }
    if (arg0->type == 0x5 || arg0->type == 0x5 || arg0->type == 0x7 || arg0->type == 0x13 || arg0->type == 0x20 || arg0->type == 0x23 || arg0->type == 0x44 || arg0->type == 0x5A || arg0->type == 0x5C || arg0->type == 0x5E || arg0->type == 0x5F || arg0->type == 0x6D || arg0->type == 0x74 || arg0->type == 0x75 || arg0->type == 0x78 || arg0->type == 0x7A || arg0->type == 0x8A || arg0->type == 0x8D || arg0->type == 0xAD || arg0->type == 0xAE || arg0->type == 0xAF || arg0->type == 0xB1) {
        kind = 1;
    } else if (arg0->type == 0x0 || arg0->type == 0x1 || arg0->type == 0x2 || arg0->type == 0x3 || arg0->type == 0x4 || arg0->type == 0x96 || arg0->type == 0x8 || arg0->type == 0xA || arg0->type == 0x11 || arg0->type == 0x14 || arg0->type == 0x16 || arg0->type == 0x1A || arg0->type == 0x21 || arg0->type == 0x22 || arg0->type == 0x26 || arg0->type == 0x27 || arg0->type == 0x31 || arg0->type == 0x36 || arg0->type == 0x3B || arg0->type == 0x3E || arg0->type == 0x50 || arg0->type == 0x53 || arg0->type == 0x54 || arg0->type == 0x58 || arg0->type == 0x5B || arg0->type == 0x64 || arg0->type == 0x69 || arg0->type == 0x71 || arg0->type == 0x6B || arg0->type == 0x72 || arg0->type == 0x76 || arg0->type == 0x79 || arg0->type == 0x80 || arg0->type == 0x86 || arg0->type == 0x87 || arg0->type == 0x88 || arg0->type == 0x90 || arg0->type == 0x97 || arg0->type == 0x98 || arg0->type == 0x9A || arg0->type == 0x9B || arg0->type == 0x9C || arg0->type == 0x9D || arg0->type == 0x9F || arg0->type == 0xA0 || arg0->type == 0xA2 || arg0->type == 0xA4 || arg0->type == 0xA5 || arg0->type == 0xA7 || arg0->type == 0xB0 || arg0->type == 0xB3 || arg0->type == 0xB5 || arg0->type == 0xB6) {
        kind = 0;
    } else if (arg0->type == 0x25 || arg0->type == 0x25 || arg0->type == 0x92 || arg0->type == 0x95) {
        kind = 2;
    } else if (arg0->type == 0x3F) {
        kind = 6;
    } else if (arg0->type == 0x93) {
        kind = 5;
    } else {
        return;
    }
    if (arg1 != 0) {
        func_151DC484(pos, hit, kind, arg2, arg3);
    } else {
        func_151DC260(pos, hit, kind, arg2, arg3);
    }
}



void func_151942B0(s32 arg0, s32 arg1, s32 arg2) {
    func_15193CA0((Game1C1150Event *)arg1, 0, 0xFF, 1);
}
void func_151942E8(s32 arg0, s32 arg1, s32 arg2) {
    func_15193CA0((Game1C1150Event *)arg1, 1, 0xFF, 1);
}

extern u8 D_800A8210;
void *func_1518D1C0(Game1C1150Event *, s16, s16, u8, u8, s32, void *);

void func_15194320(void *arg0, Game1C1150Event *arg1, s32 arg2) {
    switch (arg1->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            func_1518D1C0(arg1, 0xA, 0, 1, 0xFF, 1, &D_800A8210);
            break;
    }
}
extern u8 D_800A822C;

void func_15194394(void *arg0, Game1C1150Event *arg1, s32 arg2) {
    switch (arg1->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            func_1518D1C0(arg1, 0xC, 0, 1, 0xFF, 1, &D_800A822C);
            break;
    }
}
typedef struct Game194408Packet {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    f32 position[3];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s16 field34;
    s16 field36;
    s16 field38;
    s16 field3A;
    u8 field3C;
    u8 pad3D[3];
    f32 field40;
    s16 field44;
    s16 field46;
    s32 field48;
} Game194408Packet;

void func_1504715C(void *, void *);
void func_15153F18(s16 *, void *, s32, u8, s32);
void *func_151AE7B0(void *, f32, s16, u8, s32);

void func_15194408(s32 arg0, Game1C1150Event *arg1) {
    struct {
        u8 scratch[0x24];
        Game194408Packet packet;
    } locals;

    switch (arg1->type) {
    case 0:
        goto spawn;
    case 1:
        goto spawn;
    case 2:
        goto spawn;
    case 3:
        goto spawn;
    case 4:
        goto spawn;
    }
    return;

spawn:
    func_151AE7B0(arg1, 0.6f, 0x5A, 0xFF, 1);
    func_1504715C(locals.scratch, (s32)arg1);
    locals.packet.position[0] = *(f32 *)((u8 *)arg1 + 0x14);
    locals.packet.position[1] = *(f32 *)((u8 *)arg1 + 0x18) + 50.0f;
    locals.packet.position[2] = *(f32 *)((u8 *)arg1 + 0x1C);
    locals.packet.field14 = 6.0f;
    locals.packet.field2C = 0xC;
    locals.packet.field2E = 5;
    locals.packet.field02 = 0xFF;
    locals.packet.field04 = -0x3F;
    locals.packet.field00 = 0;
    locals.packet.field06 = 0x23;
    locals.packet.field30 = 3;
    locals.packet.field32 = 2;
    locals.packet.field34 = 0x1E;
    locals.packet.field36 = 0x1E;
    locals.packet.field38 = 0x64;
    locals.packet.field3A = 0x64;
    locals.packet.field44 = 0x10;
    locals.packet.field46 = 0xF;
    locals.packet.field48 = 0;
    locals.packet.field3C = 0;
    locals.packet.field18 = 3.0f;
    locals.packet.field1C = 0.21f;
    locals.packet.field20 = 0.406f;
    locals.packet.field24 = 13.0f;
    locals.packet.field28 = 8.0f;
    locals.packet.field40 = 0.3f;
    func_15153F18(&locals.packet.field00, &locals.packet.position,
                   (s32)locals.scratch, 0xFF, 1);
}
extern void func_150C7020(s32 arg0, s16 arg1, s32 arg2, s32 arg3);

void func_15194588(s32 arg0, s32 arg1, s32 arg2) {
    func_150C7020(arg0, 0x1F4, 0xFF, 1);
    func_15194408(arg0, (Game1C1150Event *)arg1);
}

extern u8 D_800A3FE6[];
s32 func_15134070(void *);

void func_151945CC(void *arg0, u8 *arg1, s32 arg2) {
    Vec3f position;
    s16 angle;
    Game194408Packet packet;

    angle = (*(u16 *)((u8 *)arg0 + 0x7A) >> 8) - 0x40;
    position.x = *(f32 *)(arg1 + 0x14);
    position.y = (f32)((f64)*(f32 *)(arg1 + 0x18) + 270.0);
    position.z = *(f32 *)(arg1 + 0x1C);
    {
        u8 scratch[0x24];
        s32 slot;
        s32 kind;

        func_1504715C(scratch, arg1);
        slot = func_15134070(arg1);
        if (slot != 0x63) {
            kind = D_800A3FE6[slot * 0x10];
            if (kind != 2) {
                *(Vec3f *)packet.position = position;
                packet.field14 = 6.7f;
                packet.field2C = 0xF;
                packet.field2E = 0xC;
                packet.field18 = 2.33f;
                packet.field1C = 0.68f;
                packet.field20 = 0.0f;
                packet.field24 = 4.4f;
                packet.field00 = angle - 0x40;
                packet.field02 = 0x80;
                packet.field04 = -0xA0;
                packet.field06 = 0x20;
                packet.field30 = 3;
                packet.field32 = 1;
                packet.field34 = 0x1F;
                packet.field36 = 0x13;
                packet.field38 = 0x9B;
                packet.field3A = 0x64;
                packet.field44 = 0x10;
                packet.field46 = 0xF;
                packet.field48 = 0;
                packet.field28 = 5.3f;
                packet.field40 = 0.5f;
                if (kind == 1) {
                    packet.field3C = 1;
                } else {
                    packet.field3C = 0;
                }
                func_15153F18(&packet.field00, packet.position, (s32)scratch, 0xFF, 1);
                func_151B4CD0(arg1, 0xFF, 1);
            }
        }
    }
}
void func_151B01B8(void *, void *);
void *func_151B09BC(void *, u8 *, s16, u8, s32); /* extern */
void *func_151AF270();

void func_15194794(u8 *arg0, Game1C1150Event *arg1, s8 *arg2) {
    func_151B01B8(arg0, arg1);
    func_151B09BC(arg0, (u8 *)arg1, 0x3E8, 0xFF, 0);
    switch (arg1->type) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
            func_151AF270(arg1, 0xFF, 1);
            break;
    }
}
typedef struct {
    u8 field_0;
    u8 pad1;
    s16 value;
    u8 field_4;
    u8 field_5;
    s8 field_6;
    u8 pad7;
} Game1C1150EventPacket;

extern f32 D_800A82E4;
extern f32 D_800A82E8;
extern f32 D_800A82EC;
void *func_151D8868(Game1C1150EventPacket *, s32, u8, s32);

void func_15194810(s32 arg0, Game1C1150Event *arg1, s32 arg2) {
    Vec3f position;

    switch (arg1->type) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 0x53:
        break;
    default:
        return;
    }
    position.x = *(f32 *)((u8 *)arg1 + 0x14);
    position.y = *(f32 *)((u8 *)arg1 + 0x18) + 95.0f;
    position.z = *(f32 *)((u8 *)arg1 + 0x1C);
    {
        Game194408Packet packet;
        u8 scratch[0x24];
        Game1C1150EventPacket event;

        func_1504715C(scratch, arg1);
        *(Vec3f *)packet.position = position;
        packet.field2C = 0xF;
        packet.field2E = 0xA;
        packet.field02 = 0xFF;
        packet.field04 = -0x3F;
        packet.field00 = 0;
        packet.field06 = 0x39;
        packet.field30 = 3;
        packet.field32 = 2;
        packet.field34 = 0x46;
        packet.field36 = 0x16;
        packet.field38 = 0x9B;
        packet.field3A = 0x64;
        packet.field44 = 0x10;
        packet.field46 = 0xF;
        packet.field48 = 0;
        packet.field3C = 0;
        packet.field18 = 5.0f;
        packet.field24 = 5.0f;
        packet.field14 = 10.0f;
        packet.field1C = D_800A82E4;
        packet.field20 = D_800A82E8;
        packet.field28 = D_800A82EC;
        packet.field40 = 0.5f;
        func_15153F18(&packet.field00, packet.position, (s32)scratch, 0xFF, 1);
        event.field_0 = 1;
        event.value = func_150ADA20() % 11U + 0x14;
        event.field_4 = 8;
        event.field_6 = -1;
        event.field_5 = 1;
        func_151D8868(&event, 0, 0xFF, 0);
    }
}
void func_151949E0(s32 arg0, s32 arg1, s32 arg2) {
}
typedef struct Game1C1150TimerState {
    u8 pad0[0x1A0];
    u16 timer;
} Game1C1150TimerState;

typedef struct Game1C1150ActorState {
    u8 pad0[0x127];
    u8 field_127;
    u8 pad128[0x1F4];
    Game1C1150TimerState *timer_state;
} Game1C1150ActorState;

void func_15104170(s32, s32, s32);
extern s8 D_8008FD90;
extern s32 D_800E9D00;

void func_151949F4(s32 arg0, Game1C1150ActorState *arg1, s32 arg2) {
    if ((D_8008FD90 == 1) && (arg1->field_127 == 0) &&
        (D_800E9D00 & 8) && (arg1->timer_state->timer == 0)) {
        func_15104170(arg0, (s32)arg1, arg2);
        arg1->timer_state->timer = 0x4B0;
    }
}
void func_1507DE4C(void *);
void func_151949F4(s32 arg0, Game1C1150ActorState *arg1, s32 arg2);

void func_15194A68(s32 arg0, s32 arg1, s32 arg2) {
    func_1507DE4C((void *) arg1);
    func_15138BC0(arg1, 0xFF, 1);
    func_151949F4(0, (Game1C1150ActorState *)arg0, arg1);
}
/* Call context: func_15083568: unique active project prototype */
void func_15083568(void *, s32, s32, s32);

void func_15194AB4(void *arg0) {
    s32 var_a1;
    u8 temp_v0;

    temp_v0 = *(u8 *)((u8 *)arg0 + 4);
    *(s32 *)((u8 *)arg0 + 0x9C) = (s32) (*(s32 *)((u8 *)arg0 + 0x9C) | 0xFFFE);
    var_a1 = -1;
    switch (temp_v0) {                              /* irregular */
    case 0x75:
        var_a1 = 0x73;
        break;
    case 0x80:
        var_a1 = 0x72;
        break;
    }
    if (var_a1 != -1) {
        func_15083568(arg0, var_a1, 0x3F800000, 0);
    }
}
void func_15138120(void *, s32, u8);
void func_15136C3C();

/*
 * The shared effect-profile index is used by the guarded func_15138120 call.
 * The following calls also run when the selector returns unsupported (99).
 */
void func_15194B1C(void *arg0) {
    s32 effectProfileIndex;

    effectProfileIndex = func_15134070(arg0);
    if (effectProfileIndex != 0x63) {
        func_15138120(arg0, effectProfileIndex, 0);
    }
    func_15136C3C(arg0, 1, 1, 1, 1, 1, 0xFF, 1);
    func_15194AB4(arg0);
}
void func_15194B1C(void *);

void func_15194B94(s32 arg0, void *arg1, s32 arg2) {
    if (*(u8 *)((u8 *)arg1 + 4) == 0x53) {
        func_151942B0(arg0, (s32)arg1, arg2);
        return;
    }
    func_15194B1C(arg1);
    func_151949F4(1, (Game1C1150ActorState *)arg0, (s32)arg1);
}
void func_15145A50(u8 *);
void func_1507CD64(void *, s32);
void func_15063B64(void *);
extern u8 D_800CC2D0[];

void func_15194BF0(s32 arg0, void *arg1, s8 *arg2) {
    switch (*((u8 *)arg1 + 4)) {
    case 0x16:
        func_15136C3C(arg1, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(arg1);
        /* fallthrough */
    case 0x7C:
        if (*((u8 *)arg1 + 0x65) != 0) {
            s32 index = *((u8 *)arg1 + 0x65) - 1;
            u8 *actor = D_800CC2D0 + index * 0x32C;
            actor[0x232] = 0xA;
            *(s32 *)(actor + 0x218) = 0;
            *((u8 *)arg1 + 0x65) = 0;
        }
        return;
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x11:
    case 0x14:
    case 0x3B:
    case 0x58:
    case 0x5A:
    case 0x5B:
    case 0x5F:
    case 0x74:
    case 0x75:
    case 0x7A:
    case 0x80:
    case 0x87:
    case 0x88:
    case 0x90:
    case 0x96:
    case 0x98:
    case 0x9C:
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB4:
        func_15136C3C(arg1, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(arg1);
        func_1507CD64(arg1, 6);
        if (*(void **)((u8 *)arg1 + 0x31C) != NULL && *((u8 *)*(void **)((u8 *)arg1 + 0x31C) + 0x19B) != 0) {
            func_15063B64(arg1);
        }
        break;
    }
}
/* Call context: func_15194FF4: raw o32 argument homes in asm/nonmatchings/game_1C1150/func_15194FF4.s; pointer uses in entry block; caller discards result */
void func_15194FF4(s32, s32, u8); /* CONKER_ABI_DISCARDED_RETURN */

void func_15194D80(s32 arg0, s32 arg1, s32 arg2) {
    func_15194FF4(arg0, arg1, 0);
}
/* Call context: func_15194FF4: raw o32 argument homes in asm/nonmatchings/game_1C1150/func_15194FF4.s; pointer uses in entry block; caller discards result */

void func_15194DA4(s32 arg0, s32 arg1, s32 arg2) {
    func_15194FF4(arg0, arg1, 1);
}
extern u8 D_800A8244;
extern u8 D_800BE616;
void func_1514B364(f32 *, void *, u8, s32);

void func_15194DC8(s32 arg0, s32 arg1, s32 arg2) {
    u8 sp2C[0x24];

    if (D_800BE616 != 0) {
        func_15194DA4(arg0, arg1, arg2);
    } else {
        func_1518D1C0((Game1C1150Event *)arg1, 0xB, 0, 1, 0xFF, 1, &D_800A8244);
    }
    func_1504715C(sp2C, (void *)arg1);
    func_1514B364((f32 *)((u8 *)arg1 + 0x14), sp2C, 0xFF, 1);
}
typedef struct {
    u8 pad_0[4];
    u8 field_4;
} Game1C1150Data;

void func_150B06B0(void *, s32, u8, s32);

void func_15194E54(s32 arg0, Game1C1150Data *arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = arg1->field_4;
    if ((temp_v0 == 0x3E) || (temp_v0 == 0xA6)) {
        func_150B06B0(arg1, arg0, 0xFF, 1);
    }
}
void func_15182670(u8, u8, u8, u8, s16, u8, u8, s32);
void func_15194BF0(s32, void *, s8 *);

void func_15194EA8(s32 arg0, void *arg1, s32 arg2) {
    struct {
        u32 sp2C;
        u8 pad30[7];
        s8 sp37;
    } locals;

    locals.sp37 = 0;
    if (*(void **)((u8 *)arg1 + 0x318) != 0) {
        locals.sp2C = func_150ADA20();
        func_15182670(0xFF, 0xFF, 0xFF, 0xFF,
                      (func_150ADA20() % 11U) + 0x23,
                      *(u8 *)((u8 *)*(void **)((u8 *)arg1 + 0x318) + 0x23D),
                      0xFF, 1);
    }
    func_15194BF0(arg0, arg1, &locals.sp37);
}
typedef struct Game1C1150Position {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
} Game1C1150Position;

void func_151C0098();

void func_15194F48(s32 arg0, Game1C1150Position *arg1, s32 arg2) {
    f32 position[3];

    position[0] = arg1->x;
    position[1] = arg1->y + 50.0f;
    position[2] = arg1->z;
    func_151C0098(&position[0], arg1, 1, 0xFF, 1);
    func_15136C3C(arg1, 0, 0, 1, 0, 0, 0xFF, 1);
    func_15145A50((u8 *)arg1);
    func_1507CD64((u8 *)arg1, 6);
}
void *func_10022EC0(void *, const void *, u32);
s32 func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
void func_15190518(void *);

typedef struct Game1C1150SpawnInfo {
    s32 duration;
    s32 mode;
    void *owner;
} Game1C1150SpawnInfo;

void func_15194FF4(s32 arg0, s32 arg1, u8 arg2) {
    s32 result;
    Game1C1150SpawnInfo info;
    s32 enabled;
    s32 second;
    s32 first;

    func_15190518((void *)arg1);
    switch (((Game1C1150Event *)arg1)->type) {
    case 0x0:
    case 0x1:
    case 0x2:
    case 0x3:
    case 0x4:
    case 0x11:
    case 0x14:
    case 0x16:
    case 0x3B:
    case 0x50:
    case 0x53:
    case 0x58:
    case 0x5A:
    case 0x5F:
    case 0x70:
    case 0x74:
    case 0x75:
    case 0x7A:
    case 0x80:
    case 0x87:
    case 0x88:
    case 0x90:
    case 0x96:
    case 0x98:
    case 0x99:
    case 0x9C:
    case 0x9D:
    case 0x9F:
    case 0xA0:
    case 0xB0:
    case 0xB1:
    case 0xB2:
    case 0xB4:
        if (D_800BE616 != 0) {
            info.duration = 125;
            info.mode = 5;
            if (((Game1C1150Event *)arg0)->type == 0xFF &&
                *(u8 *)(arg0 + 0x124) != 0) {
                info.owner = D_800CC2D0 + *(u8 *)(arg0 + 0x124) * 0x32C - 0x32C;
            } else {
                info.owner = (void *)arg0;
            }
            if (arg2) first = 0; else first = -1;
            if (arg2) second = 0; else second = -1;
            if (arg2) enabled = 1; else enabled = 0;
            result = func_1518F51C((void *)arg1, 0, 250, (s8)first, (s8)second,
                                  8, (u8)enabled, (arg2 ? 12 : 0), 255, 1);
            if (result != 0 && arg2) {
                u8 *state;

                func_10022EC0((void *)(result + 0x90), &info, sizeof(info));
                state = *(u8 **)(arg1 + 0x31C);
                if (state != 0) {
                    state[0x1AC] = 1;
                }
            }
        } else {
            func_1518F51C((void *)arg1, 0, 300, -1, -1, 8, 0, 0, 255, 1);
        }
        break;
    }
}

typedef struct Game1C1150Actor {
    s32 state;
    u8 id;
    u8 unk_5[0xF];
    f32 x;
    f32 y;
    f32 z;
    f32 unk_20;
    f32 unk_24;
    u8 unk_28[0x14];
    f32 unk_3C;
    f32 unk_40;
    u8 unk_44[8];
    f32 unk_4C;
    u8 unk_50[0x18];
    u8 unk_68[6];
    u8 unk_6E[8];
    u16 unk_76;
    u8 unk_78[2];
    u16 unk_7A;
    u8 unk_7C[8];
    u16 unk_84;
    u8 unk_86[0x16];
    s32 unk_9C;
    u8 unk_A0[0x18];
    f32 unk_B8;
    f32 unk_BC;
    u8 unk_C0[0x38];
    s32 unk_F8;
    u8 unk_FC[8];
    u8 unk_104;
    u8 unk_105[0x20];
    u8 unk_125;
    u8 unk_126[0x22];
    f32 unk_148;
    f32 unk_14C;
    f32 unk_150;
    u8 unk_154[0x76];
    u8 unk_1CA;
} Game1C1150Actor;

u8 *func_1505ED34(void);
s32 func_150838EC(u8 *, s32, s32, f32);
void func_150D10E4(u8 *, u8);

void func_151951E0(Game1C1150Actor *arg0) {
    Game1C1150Actor *child;

    arg0->unk_1CA = 0;
    func_1507CD64(arg0, 5);
    func_15194AB4(arg0);
    arg0->state = 0x28;
    arg0->unk_3C = -3.0f;
    arg0->unk_BC = -10.0f - (f32)(func_150ADA20() % 5U);
    arg0->unk_148 = (f32)(func_150ADA20() % 10U) - 5.0f;
    arg0->unk_20 = 0.0f;
    arg0->unk_24 = 0.0f;
    child = (Game1C1150Actor *)func_1505ED34();
    child->state = 0x28;
    child->id = arg0->id;
    child->unk_125 = 0xFF;
    child->unk_104 = 0xFF;
    child->x = arg0->x;
    child->y = arg0->y;
    child->z = arg0->z;
    child->unk_40 = arg0->unk_40;
    child->unk_76 = arg0->unk_76;
    child->unk_7A = arg0->unk_7A;
    child->unk_B8 = arg0->unk_B8;
    child->unk_14C = arg0->unk_14C;
    child->unk_150 = arg0->unk_150;
    child->unk_3C = 10.0f;
    child->unk_BC = (f32)(func_150ADA20() % 5U) + 10.0f;
    child->unk_148 = (f32)(func_150ADA20() % 10U) - 5.0f;
    child->unk_68[0] = arg0->unk_68[0];
    child->unk_68[1] = arg0->unk_68[1];
    child->unk_68[2] = arg0->unk_68[2];
    child->unk_68[3] = arg0->unk_68[3];
    child->unk_68[4] = arg0->unk_68[4];
    child->unk_68[5] = arg0->unk_68[5];
    child->unk_76 += (f32)(func_150ADA20() % 10922U) - 5461.3335f;
    child->unk_40 = (arg0->unk_76 + 0x4000) * 0.005493164f;
    child->unk_F8 = arg0->unk_F8;
    child->unk_9C |= 0x0FFF0000;
    func_150838EC((u8 *)child, arg0->unk_84, 0, arg0->unk_4C);
    func_150D10E4((u8 *)arg0, 0);
    func_150D10E4((u8 *)child, 1);
}
void func_15137610(void *, void *, void *, s32, u8, s32);
void func_1514373C(f32, f32, f32 *, f32 *);
f32 func_150ADA68(void);
extern f32 D_800A8708;

typedef struct Game1C1150BoundsLocals {
    Vec3f direction;
    Vec3f minimum;
    Vec3f maximum;
} Game1C1150BoundsLocals;

void func_15195528(void *arg0, Game1C1150Position *arg1, s32 arg2) {
    f32 angle;
    Game1C1150BoundsLocals locals;

    if (arg0 != 0) {
        angle = *(f32 *)((u8 *)arg0 + 0x40) - 90.0f;
    } else if (arg1 != 0) {
        angle = *(f32 *)((u8 *)arg1 + 0x40) - 90.0f;
    } else {
        angle = func_150ADA68() * 360.0f;
    }
    func_1514373C(angle * D_800A8708, 1.0f, &locals.direction.x, &locals.direction.z);
    locals.direction.y = 0.0f;
    locals.maximum.x = arg1->x + (locals.direction.x * 20.0f);
    locals.maximum.y = arg1->y + 50.0f;
    locals.maximum.z = arg1->z + (locals.direction.z * 20.0f);
    locals.minimum.x = arg1->x - (locals.direction.x * 20.0f);
    locals.minimum.y = arg1->y + 50.0f;
    locals.minimum.z = arg1->z - (locals.direction.z * 20.0f);
    func_15137610(arg1, &locals.maximum, &locals.minimum, (s32)&locals.direction, 0xFF, 1);
}
/* Call context: func_151B01B8: unique active project prototype */
/* Call context: func_151B09BC: unique active project prototype */
void func_151B01B8(void *, void *);
void *func_151B09BC(void *, u8 *, s16, u8, s32);

void func_15195650(u8 *arg0, s32 arg1, s32 arg2) {
    func_151B01B8(arg0, (void *) arg1);
    func_151B09BC(arg0, (u8 *)arg1, 0x3E8, 0xFF, 0);
}
void func_15195698(void *arg0, u8 *arg1, s32 arg2) {
    if ((*(u8 *)(arg1 + 0x1CA) == 0) && (*(u8 *)(arg1 + 0x127) != 0xFF)) {
        func_15136C3C(arg1, 1, 1, 1, 1, 0, 0xFF, 1);
        func_15145A50(arg1);
        func_1507CD64(arg1, 6);
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 0x47) {
        *(s8 *)((u8 *)arg0 + 0x1CA) = 0;
    }
}


void *func_151D8868(Game1C1150EventPacket *, s32, u8, s32);

void func_15195738(s32 arg0, s32 arg1, s32 arg2) {
    Game1C1150EventPacket packet;

    packet.field_0 = 1;
    packet.value = (func_150ADA20() % 11U) + 0x14;
    packet.field_4 = 8;
    packet.field_6 = -1;
    packet.field_5 = 1;
    func_151D8868(&packet, 0, 0xFF, 0);
}
