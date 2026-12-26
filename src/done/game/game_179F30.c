#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_179F30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

/* Two effect attachment points and, between them, the two ends of a beam.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A58A0 = { 0.0f, 75.0f, 96.0f };
const Vec3f D_800A58AC = { 0.0f, 66.0f, 50.0f };
const Vec3f D_800A58B8 = { 0.0f, 66.0f, 274.0f };
const Vec3f D_800A58C4 = { 0.0f, 31.0f, 73.0f };

/* Reviewed attachment action selectors, distinct from bank-09 model IDs.
 * See docs/evidence/assets/naming/model_resource_role_names.md.
 */
enum {
    ACTION_SELECTOR_35 = 35,
    ACTION_SELECTOR_68 = 68
};

s32 func_1514CA80(struct127 *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    u8 flags = 0;

    switch (arg0->id) {
        case 94:
            *arg3 = 0x19;
            flags |= 4;
            break;
        case 154:
            *arg3 = 0x18;
            flags |= 4;
            break;
        case 16:
        case 46:
            *arg3 = 0x17;
            flags |= 4;
            break;
        case 127:
            *arg3 = 0x16;
            flags |= 4;
            break;
        case 153:
            *arg3 = 0x15;
            flags |= 4;
            break;
        case 137:
        case 186:
            *arg3 = 0x14;
            flags |= 4;
            break;
        case 173:
            *arg3 = 0x11;
            flags |= 4;
            break;
        case 134:
            *arg3 = 0x12;
            flags |= 4;
            break;
        case 82:
            *arg3 = 0x13;
            flags |= 4;
            break;
        case 95:
            *arg3 = 0x1B;
            flags |= 4;
            break;
        case 107:
            *arg3 = 0x10;
            flags |= 4;
            break;
        case 148:
            *arg3 = 0xE;
            flags |= 4;
            break;
        case 37:
            *arg3 = 0x1A;
            flags |= 4;
            break;
        case 146:
            *arg3 = 0xF;
            flags |= 4;
            break;
        case 159:
        case 160:
            *arg3 = 0xD;
            flags |= 4;
            break;
        case 147:
            *arg3 = 0xC;
            flags |= 4;
            break;
        case 141:
            *arg3 = 0xB;
            flags |= 4;
            break;
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 150:
            *arg3 = 0;
            flags |= 4;
            break;
        case 8:
            *arg3 = 2;
            flags |= 4;
            break;
        case 10:
            *arg3 = 3;
            flags |= 4;
            break;
        case 41:
        case 42:
            *arg3 = 4;
            flags |= 4;
            break;
        case 83:
            *arg3 = 5;
            flags |= 4;
            break;
        case 119:
            *arg3 = 6;
            flags |= 4;
            break;
        case 71:
            *arg3 = 7;
            flags |= 4;
            break;
        case 40:
            *arg3 = 8;
            flags |= 4;
            break;
        case 123:
            *arg3 = 9;
            flags |= 4;
            break;
        case 18:
            *arg3 = 0xA;
            flags |= 4;
            break;
    }
    switch (D_800BE9F0) {
        case LEVEL_WMP_BEACH:
            *arg2 = 0x15;
            flags |= 2;
            if (arg0->id == 0x9C || arg0->id == 0x9D) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_FRONTEND:
            *arg2 = 0x14;
            flags |= 2;
            if (arg0->unique_id == 9) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_BULL_PADDOCK:
            *arg2 = 0x10;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_POO_CABIN:
            *arg2 = 0x11;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_WARBOSS:
            *arg2 = 0xF;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_LAB:
            *arg2 = 0x12;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_POO_BOSS:
            *arg2 = 0x13;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_TANKTUNNEL:
            *arg2 = 0xE;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_LIFTTUNNEL:
            *arg2 = 0xA;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_FLAMETUNNEL:
            *arg2 = 0xB;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_MACHINEGUNNEST:
            *arg2 = 0xC;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_CANYON:
            *arg2 = 0xD;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W2_TANK_FACTORY:
            *arg2 = 7;
            flags |= 2;
            switch (arg0->unique_id) {
                case 8:
                    *arg1 = 0;
                    flags |= 1;
                    break;
                case 1:
                    *arg1 = 1;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_W2_OUTSIDE_MOLEHOLE:
            *arg2 = 6;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DOG_FISH:
            *arg2 = 5;
            flags |= 2;
            if (arg0->unique_id == 0x10) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_BARN_OUTSIDE:
            *arg2 = 3;
            flags |= 2;
            break;
        case LEVEL_W1_BRONTO_CAVERN:
            *arg2 = 0;
            flags |= 2;
            switch (arg0->unique_id) {
                case 9:
                    *arg1 = 0;
                    flags |= 1;
                    break;
                case 7:
                    *arg1 = 1;
                    flags |= 1;
                    break;
                case 14:
                case 15:
                case 23:
                case 25:
                    *arg1 = 2;
                    flags |= 1;
                    break;
                case 13:
                    *arg1 = 3;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_W2_BOILERROOM:
            *arg2 = 1;
            flags |= 2;
            switch (arg0->unique_id) {
                case 6:
                    *arg1 = 0;
                    flags |= 1;
                    break;
                case 7:
                    *arg1 = 1;
                    flags |= 1;
                    break;
                case 8:
                    *arg1 = 2;
                    flags |= 1;
                    break;
                case 9:
                    *arg1 = 3;
                    flags |= 1;
                    break;
                case 10:
                    *arg1 = 4;
                    flags |= 1;
                    break;
                case 11:
                    *arg1 = 5;
                    flags |= 1;
                    break;
                case 12:
                    *arg1 = 6;
                    flags |= 1;
                    break;
                case 13:
                    *arg1 = 7;
                    flags |= 1;
                    break;
                case 15:
                    *arg1 = 8;
                    flags |= 1;
                    break;
            }
            break;
        case LEVEL_THE_WINDMILL:
            *arg2 = 2;
            flags |= 2;
            break;
        case LEVEL_W1_BARN_ARENA:
            *arg2 = 4;
            flags |= 2;
            if (arg0->unique_id == 6) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DINO_ARENA:
            *arg2 = 8;
            flags |= 2;
            if (arg0->unique_id == 0x10) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case LEVEL_W1_DOG_FISH_NURSERY_PART1:
            *arg2 = 9;
            flags |= 2;
            if (arg0->unique_id == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
    }
    return flags;
}
void *func_15155FD4(s32);
s32 func_1514CA80(struct127 *, s32 *, s32 *, s32 *);

s32 func_1514D15C(struct127 *arg0) {
    s32 first;
    s32 second;
    s32 third;
    u8 mask;
    void *node;
    s32 result;
    s32 actorIndex;

    first = -1;
    second = -1;
    third = -1;
    if (arg0->attachedEffects != 0) {
        return 0;
    }
    actorIndex = ((s32)arg0 - (s32)D_800CC2D0) / 0x32C;
    do {
        node = func_15155FD4(actorIndex);
        if (node != 0) {
            func_1516972C(node);
        }
    } while (node != 0);
    if (actorIndex == 0 && D_800BE616 == 0) {
        func_15155780(actorIndex, 0xFF);
    }
    D_8008AA70[23](arg0);
    result = func_1514CA80(arg0, &first, &second, &third);
    mask = result;
    if (result == 0) {
        return 0;
    }
    if (mask & 4) {
        if (D_800A5ED8[third] != 0) {
            D_8008AA70[D_800A5ED8[third]](arg0);
        }
    }
    if (mask & 2) {
        if (D_800A5EC0[second] != 0) {
            D_8008AA70[D_800A5EC0[second]](arg0);
        }
    }
    if ((mask & 2) && (mask & 1)) {
        if (D_8008AA70[D_8008AB90[second][first]] != 0) {
            D_8008AA70[D_8008AB90[second][first]](arg0);
        }
    }
    return 1;
}
s32 func_1514D310(struct127 *arg0) {
    AttachedEffect *node;
    AttachedEffect *next;
    s16 sentinel;
    const s16 (**entries)[4];

    sentinel = -1;
    node = arg0->attachedEffects;
    if (node != 0) {
        entries = D_8008ABE8;
        do {
            next = node->next;

            if (sentinel != (*entries[node->kind])[1]) {
                D_8008AB58[(*entries[node->kind])[1]]((s32)node->object);
            }
            func_1516972C(node);
            node = next;
        } while (node != 0);
    }
    return 1;
}
s32 func_1514D4B8(s16, s16);

s32 func_1514D3B0(struct127 *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 result;
    AttachedEffect *node;

    result = 0;
    node = arg0->attachedEffects;
    while (node != 0) {
        if (arg1 == node->kind ||
            func_1514D4B8((*D_8008ABE8[arg1])[2], node->kind) != 0) {
            if ((*D_8008ABE8[node->kind])[0] != -1) {
                result = D_8008AB64[(*D_8008ABE8[node->kind])[0]]((s32)node->object, arg2, arg3) != 0 ? 1 : 0;
            }
        }
        node = node->next;
    }
    return result;
}
s32 func_1514D4B8(s16 arg0, s16 arg1) {
    if (arg0 == -1) {
        return 0;
    }
    if (arg0 == arg1) {
        return 1;
    }
    if (func_1514D4B8((*D_8008ABE8[arg0])[3], arg1) != 0) {
        return 1;
    }
    if (func_1514D4B8((*D_8008ABE8[arg0])[2], arg1) != 0) {
        return 1;
    }
    return 0;
}
void *func_10022EC0(void *, const void *, u32);
s32 func_150C5370(f32 *, s32);

typedef struct {
    void *sp1C;
    u8 sp20;
    s8 sp21;
    u8 pad22[2];
    f32 sp24;
    f32 sp28;
    f32 sp2C;
} Game179F30SetupHead;

typedef struct {
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 sp40;
    f32 sp44;
    f32 sp48;
    s8 sp4C;
    u8 pad4D[3];
    f32 sp50;
    s8 sp54;
    u8 pad55[3];
} Game179F30SetupTail;

void func_1514D564(struct127 *arg0) {
    Game179F30SetupTail tail;
    s32 temp_v0;
    Game179F30SetupHead head;

    head.sp1C = arg0;
    head.sp20 = arg0->unique_id;
    head.sp21 = 6;
    tail.sp4C = 1;
    head.sp24 = 0.0f;
    head.sp28 = -180.0f;
    head.sp2C = 77.0f;
    tail.sp34 = -477.0f;
    tail.sp38 = -2015.0f;
    tail.sp3C = 2244.0f;
    tail.sp40 = arg0->x_position;
    tail.sp44 = arg0->y_position;
    tail.sp48 = arg0->z_position;
    tail.sp54 = 1;
    tail.sp50 = 0.32f;
    temp_v0 = func_150C5370(&tail.sp34, 0x14);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0xC8), (void *)&head.sp1C, 0x14);
        func_1514EC1C(temp_v0, (s32)arg0, 0x15);
    }
}
/* Raw US callees establish pointer arguments and the stack byte parameters. */
s32 func_15189FF0(void *, void *, void *, u8, u8, u8, u8);
PointLight *func_1515D5F8(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);


typedef struct {
        f32 sp54;
        f32 sp58;
        f32 sp5C;
        f32 sp60;
        f32 sp64;
        f32 sp68;
        void * actor;
        s8 sp70;
        u8 sp71;
        s8 sp72;
        u8 pad_73[0x1];
        s8 sp74;
        u8 pad_75[0x1];
        s16 sp76;
        s16 sp78;
        u8 pad_7A[0x2];
        s32 sp7C;
        s32 sp80;
        u8 sp84;
        s8 sp85;
        s8 sp86;
        u8 sp87;
        u8 pad_88[0x8];
        f32 sp90;
        f32 sp94;
        f32 sp98;
        f32 sp9C;
        f32 spA0;
        f32 spA4;
        u8 pad_A8[0xC];
        s32 spB4;
        u8 pad_B8[0x1];
        u8 spB9;
        u8 pad_BA[0x12];
        f32 spCC;
        f32 spD0;
        f32 spD4;
        f32 spD8;
        f32 spDC;
        f32 spE0;
        f32 spE4;
        f32 spE8;
        f32 spEC;
        u8 pad_F0[0x24];
        f32 sp114;
        u8 pad_118[0x8];
        s8 sp120;
        s8 sp121;
        s8 sp122;
        s8 sp123;
} Game179F30D64CSetup;

void func_1514D64C(struct127 *actor) {
    s32 allocated;
    Game179F30D64CSetup setup;

    setup.sp74 = 3;
    setup.sp7C = 0;
    setup.sp80 = 0;
    setup.spB4 = 0x12012;
    setup.sp78 = 0;
    setup.spB9 = 0xFF;
    setup.sp84 = 0xFF;
    setup.sp85 = 0;
    setup.sp86 = 0;
    setup.sp87 = 0xFF;
    setup.sp76 = 0x401;
    setup.sp90 = 0.0f;
    setup.sp94 = 0.0f;
    setup.sp98 = 0.0f;
    setup.sp9C = 0.0f;
    setup.spA0 = 0.0f;
    setup.spA4 = 0.0f;
    setup.spCC = 28.0f;
    setup.spD0 = 28.0f;
    setup.spDC = 0.5f;
    setup.spE0 = 0.5f;
    setup.spD4 = 4.0f;
    setup.spD8 = 17.0f;
    setup.spE4 = 0.75f;
    setup.spE8 = 0.25f;
    setup.spEC = 0.000001f;
    setup.sp71 = actor->unique_id;
    setup.actor = actor;
    setup.sp54 = 0.0f;
    setup.sp58 = 0.0f;
    setup.sp60 = 0.0f;
    setup.sp64 = 0.0f;
    setup.sp70 = 0x2B;
    setup.sp120 = 0;
    setup.sp121 = 0;
    setup.sp122 = 0;
    setup.sp123 = 0;
    setup.sp72 = 1;
    setup.sp5C = 25.0f;
    setup.sp68 = 75.0f;
    setup.sp114 = 1.0f;
    allocated = func_15189FF0(&setup.sp74, &setup.spCC, &setup.sp54, 2, 0U, 0U, 0U);
    func_1514EC1C(allocated, (s32)actor, 9);
    setup.sp74 = 3;
    setup.sp7C = 0;
    setup.sp80 = 0;
    setup.spB4 = 0x12012;
    setup.sp78 = 0;
    setup.spB9 = 0xFF;
    setup.sp84 = 0xFF;
    setup.sp85 = 0;
    setup.sp86 = 0;
    setup.sp87 = 0xFF;
    setup.sp76 = 0x401;
    setup.spCC = 30.0f;
    setup.spD0 = 30.0f;
    setup.spD4 = 10.0f;
    setup.spDC = 0.8f;
    setup.spE0 = 0.8f;
    setup.sp90 = 0.0f;
    setup.sp94 = 0.0f;
    setup.sp98 = 0.0f;
    setup.sp9C = 0.0f;
    setup.spA0 = 0.0f;
    setup.spA4 = 0.0f;
    setup.spE4 = 0.6f;
    setup.spE8 = 0.6f;
    setup.spD8 = 16.0f;
    setup.spEC = 0.000001f;
    setup.sp71 = actor->unique_id;
    setup.actor = actor;
    setup.sp70 = 5;
    setup.sp120 = 0;
    setup.sp121 = 0;
    setup.sp122 = 0;
    setup.sp123 = 0;
    setup.sp72 = 0;
    setup.sp58 = 10.0f;
    setup.sp54 = 0.0f;
    setup.sp60 = 0.0f;
    setup.sp5C = -70.0f;
    setup.sp64 = 20.0f;
    setup.sp68 = -140.0f;
    setup.sp114 = 1.0f;
    allocated = func_15189FF0(&setup.sp74, &setup.spCC, &setup.sp54, 2, 0U, 0U, 0U);
    func_1514EC1C(allocated, (s32)actor, 0xA);
    func_15160A58(actor, 5, &setup.sp54, 2, 0x12C, 0x28, 0xFF, 0, 0, 0xFF, 0, 1, 0, 0, 0xFF, 1);
}

void func_1514D96C(s32 arg0) {

}
typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    f32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
} Game179F30LargePacket;

void *func_10022EC0(void *, const void *, u32);
u8 *func_15158BD0();

void func_1514D978(s32 actor) {
    Game179F30LargePacket packet;
    s32 object;

    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = 0;
    packet.field_C = 0;
    packet.field_10 = 12.0f;
    packet.field_14 = 0;
    packet.field_18 = 0;
    packet.field_1C = 0;
    object = (s32) func_15158BD0(actor, 1, sizeof(packet));
    if (object != 0) {
        func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
        func_1514EC1C(object, actor, 0x13);
    }
}

void func_1514D9F4(s32 actor) {
    func_1514D978(actor);
    func_1514EC1C((s32) func_151ACA60((void *) actor, 20.0f, 0), actor, 0x14);
}

typedef struct Game179F30Packet {
    s32 field_0;
    s32 field_4;
    s32 field_8;
    s32 field_C;
    u8 pad10[4];
    s32 field_14;
    s32 field_18;
} Game179F30Packet;

void func_1514DA38(s32 actor) {
    s32 object;
    Game179F30Packet packet;

    packet.field_14 = 0;
    packet.field_18 = 0;
    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = 0;
    packet.field_C = 0;
    object = (s32) func_15158BD0(actor, 1, sizeof(packet));
    if (object != 0) {
        func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
        func_1514EC1C(object, actor, 0x13);
    }
}

typedef struct Game179F30State {
    u8 pad0[0x94];
    u32 flags;
} Game179F30State;

typedef struct Game179F30SmallPacket {
    s32 field_0;
    s32 field_4;
} Game179F30SmallPacket;

void func_1514DAA4(s32 actor) {
    s32 object;

    ((Game179F30State *)actor)->flags |= 2;
    {
        Game179F30SmallPacket packet;
        packet.field_0 = 0;
        packet.field_4 = 0;
        object = (s32) func_15158BD0(actor, 1, sizeof(packet));
        if (object != 0) {
            func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
            func_1514EC1C(object, actor, 0x13);
        }
    }
}

void func_1514DB18(s32 actor) {
    s32 temp_v0;

    temp_v0 = (s32) func_15158BD0(actor, 1, 0);
    if (temp_v0 != 0) {
        func_1514EC1C(temp_v0, actor, 0x13);
    }
}
void func_1514DB58(s32 arg0) {

}
void func_1514F194();

void func_1514DB64(void *actor) {
    if (D_800BE9F0 == LEVEL_W1_DINO_ARENA) {
        func_151B2060(actor);
    }
}
void func_1514DB98(void) {
    func_1514F194();
}

void func_1514DBB8(void *actor) {
    func_15160A58(actor, 2, (Vec3f *)&D_800A58A0, 2, 0x12C, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, -1, 0, 0, 0xFF, 1);
}

void func_1514DC38(void *owner) {
    func_1500EE18(owner, 0xFF, 1);
}

void func_1514DC5C(void *arg0) {
    func_151D0F60(arg0, 0, 0xFF, 1);
}
void func_1514DC84(struct127 *arg0) {
    arg0->hiddenParts |= 2;
}
void func_1514DC98(struct127 *arg0) {
    arg0->hiddenParts |= 0x710;
}
void actor_request_attachment_actions_35_and_68(struct127 *arg0);

void *func_15083568(void *, s32, s32, s32);

/* Descriptive role: actor_request_attachment_actions_35_and_68.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void actor_request_attachment_actions_35_and_68(struct127 *parentActor) {
    parentActor->hiddenJoints = 0x6000;
    func_15083568(parentActor, ACTION_SELECTOR_35, 0x3F800000, 0);
    func_15083568(parentActor, ACTION_SELECTOR_68, 0x3F800000, 0);
}
void *func_15083568(void *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_1514DCF4(struct127 *arg0) {
    struct126 *extension;

    extension = arg0->extension;
    if (extension != 0) {
        extension->unk94 = 1;
    }
    func_15083568(arg0, 0x17, 0x3F800000, 0);
}
void func_1514DD2C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DD4C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DD6C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DD8C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DDAC(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DDCC(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DDEC(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DE0C(void *parentActor) {
    actor_request_attachment_actions_35_and_68(parentActor);
}
void func_1514DE2C(s32 arg0) {

}
void func_1514DE38(s32 arg0) {

}
void func_1514DE44(s32 arg0) {

}

void func_1514DE50(void *parentActor) {
    if (D_800D2E4C[TASK_BUNKER_PADLOCK >> 3] & (1 << (TASK_BUNKER_PADLOCK & 7))) {
        actor_request_attachment_actions_35_and_68(parentActor);
    }
}
void func_1514DE88(s32 arg0) {

}

void func_1514DE94(struct127 *actor) {
    void *effect;

    func_15160CDC(actor, 0xC, (void *)&D_800A58AC, (void *)&D_800A58B8, 0.008333f,
                  2, 0x12C, 0xFF, 0xFF, 0xFF, 0xFF, 0, 1, 1, 0xFF, 1);
    effect = func_15083568((void *)actor, 0x3C, 0x3F800000, 0);
    if (D_800BE9B4 == 0) {
        ((ActorAttachment *)effect)->unk_38 = 0x960;
    }
    effect = func_15160A58((void *)actor, 0, (Vec3f *)&D_800A58C4, 2, 0x12C,
                           0xB, 0xFF, 0xFF, 0xFF, 2, 0, -1, 0, 0,
                           0xFF, 1);
    func_1514EC1C((s32)effect, (s32)actor, 0x19);
}
/* Call context: func_15083FB0: unique active project prototype */

void func_1514DFD0(struct127 *arg0) {
    arg0->parentIndexPlusOne = (s8) (func_15083FB0(9U) + 1);
    arg0->unk101 = (u8)(arg0->unk101 | 0x34);
}

void func_1514E00C(struct127 *actor) {
    struct {
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        f32 sp3C;
        f32 sp40;
        void * sp44;
        s8 sp48;
        u8 sp49;
        s8 sp4A;
        u8 pad_4B[0x1];
        s8 sp4C;
        u8 pad_4D[0x1];
        s16 sp4E;
        s16 sp50;
        u8 pad_52[0x2];
        s32 sp54;
        s32 sp58;
        u8 sp5C;
        u8 sp5D;
        s8 sp5E;
        u8 sp5F;
        u8 pad_60[0x8];
        f32 sp68;
        f32 sp6C;
        f32 sp70;
        f32 sp74;
        f32 sp78;
        f32 sp7C;
        u8 pad_80[0xC];
        s32 sp8C;
        u8 pad_90[0x1];
        u8 sp91;
        u8 pad_92[0x12];
        f32 spA4;
        f32 spA8;
        f32 spAC;
        f32 spB0;
        f32 spB4;
        f32 spB8;
        f32 spBC;
        f32 spC0;
        f32 spC4;
        u8 pad_C8[0x24];
        f32 spEC;
        u8 pad_F0[0x8];
        s8 spF8;
        s8 spF9;
        s8 spFA;
        s8 spFB;
        u8 pad_FC[4];
    } setup;

    setup.sp4C = 3;
    setup.sp54 = 0;
    setup.sp58 = 0;
    setup.sp8C = 0x12002;
    setup.sp50 = 0;
    setup.sp91 = 0xFF;
    setup.sp5C = 0xFF;
    setup.sp5D = 0x8E;
    setup.sp5E = 0x19;
    setup.sp5F = 0xFF;
    setup.sp4E = 0x401;
    setup.sp68 = 0.0f;
    setup.sp6C = 0.0f;
    setup.sp70 = 0.0f;
    setup.sp74 = 0.0f;
    setup.sp78 = 0.0f;
    setup.sp7C = 0.0f;
    setup.spA4 = 20.0f;
    setup.spA8 = 20.0f;
    setup.spAC = 20.0f;
    setup.spB0 = 20.0f;
    setup.spB4 = 0.0f;
    setup.spB8 = 0.0f;
    setup.spBC = 0.5f;
    setup.spC0 = 0.5f;
    setup.spC4 = 1e-06f;
    setup.sp49 = actor->unique_id;
    setup.sp2C = 35.0f;
    setup.sp30 = 27.0f;
    setup.sp38 = 35.0f;
    setup.sp3C = 27.0f;
    setup.sp44 = actor;
    setup.sp48 = 6;
    setup.spF8 = 0;
    setup.spF9 = 0;
    setup.spFA = 0;
    setup.spFB = 0;
    setup.sp4A = -1;
    setup.sp34 = 59.0f;
    setup.sp40 = 559.0f;
    setup.spEC = 1.0f;
    func_1514EC1C(func_15189FF0(&setup.sp4C, &setup.spA4, &setup.sp2C, 2, 0U, 0U, 0U), (s32)actor, 6);
    func_151D74B0(actor, 5, -1, 0xFF, 1);
}

void func_1514E194(struct127 *actor) {
    struct {
        f32 sp2C;
        f32 sp30;
        f32 sp34;
        f32 sp38;
        f32 sp3C;
        f32 sp40;
        void * sp44;
        s8 sp48;
        u8 sp49;
        s8 sp4A;
        u8 pad_4B[0x1];
        s8 sp4C;
        u8 pad_4D[0x1];
        s16 sp4E;
        s16 sp50;
        u8 pad_52[0x2];
        s32 sp54;
        s32 sp58;
        u8 sp5C;
        u8 sp5D;
        s8 sp5E;
        u8 sp5F;
        u8 pad_60[0x8];
        f32 sp68;
        f32 sp6C;
        f32 sp70;
        f32 sp74;
        f32 sp78;
        f32 sp7C;
        u8 pad_80[0xC];
        s32 sp8C;
        u8 pad_90[0x1];
        u8 sp91;
        u8 pad_92[0x12];
        f32 spA4;
        f32 spA8;
        f32 spAC;
        f32 spB0;
        f32 spB4;
        f32 spB8;
        f32 spBC;
        f32 spC0;
        f32 spC4;
        u8 pad_C8[0x24];
        f32 spEC;
        u8 pad_F0[0x8];
        s8 spF8;
        s8 spF9;
        s8 spFA;
        s8 spFB;
        u8 pad_FC[4];
    } setup;

    setup.sp4C = 3;
    setup.sp54 = 0;
    setup.sp58 = 0;
    setup.sp8C = 0x12002;
    setup.sp50 = 0;
    setup.sp91 = 0xFF;
    setup.sp5C = 0xFF;
    setup.sp5D = 0x8E;
    setup.sp5E = 0x19;
    setup.sp5F = 0xFF;
    setup.sp4E = 0x401;
    setup.sp68 = 0.0f;
    setup.sp6C = 0.0f;
    setup.sp70 = 0.0f;
    setup.sp74 = 0.0f;
    setup.sp78 = 0.0f;
    setup.sp7C = 0.0f;
    setup.spA4 = 16.0f;
    setup.spA8 = 16.0f;
    setup.spAC = 16.0f;
    setup.spB0 = 16.0f;
    setup.spB4 = 0.0f;
    setup.spB8 = 0.0f;
    setup.spBC = 0.5f;
    setup.spC0 = 0.5f;
    setup.spC4 = 1e-06f;
    setup.sp49 = actor->unique_id;
    setup.sp2C = 35.0f;
    setup.sp30 = 27.0f;
    setup.sp38 = 35.0f;
    setup.sp3C = 27.0f;
    setup.sp44 = actor;
    setup.sp48 = 6;
    setup.spF8 = 0;
    setup.spF9 = 0;
    setup.spFA = 0;
    setup.spFB = 0;
    setup.sp4A = -1;
    setup.sp34 = 59.0f;
    setup.sp40 = 559.0f;
    setup.spEC = 1.0f;
    func_1514EC1C(func_15189FF0(&setup.sp4C, &setup.spA4, &setup.sp2C, 2, 0U, 0U, 0U), (s32)actor, 6);
    func_151D74B0(actor, 5, -1, 0xFF, 1);
}

void func_1514E31C(struct127 *actor) {
    struct {
        f32 sp5C;
        f32 sp60;
        f32 sp64;
        f32 sp68;
        f32 sp6C;
        f32 sp70;
        void * sp74;
        s8 sp78;
        u8 sp79;
        s8 sp7A;
        u8 pad_7B[0x1];
        s8 sp7C;
        u8 pad_7D[0x1];
        s16 sp7E;
        s16 sp80;
        u8 pad_82[0x2];
        s32 sp84;
        s32 sp88;
        u8 sp8C;
        u8 sp8D;
        s8 sp8E;
        u8 sp8F;
        u8 pad_90[0x8];
        f32 sp98;
        f32 sp9C;
        f32 spA0;
        f32 spA4;
        f32 spA8;
        f32 spAC;
        u8 pad_B0[0xC];
        s32 spBC;
        u8 pad_C0[0x1];
        u8 spC1;
        u8 pad_C2[0x12];
        f32 spD4;
        f32 spD8;
        f32 spDC;
        f32 spE0;
        f32 spE4;
        f32 spE8;
        f32 spEC;
        f32 spF0;
        f32 spF4;
        u8 pad_F8[0x24];
        f32 sp11C;
        u8 pad_120[0x8];
        s8 sp128;
        s8 sp129;
        s8 sp12A;
        s8 sp12B;
        u8 pad_12C[4];
    } setup;

    setup.sp7C = 3;
    setup.sp84 = 0;
    setup.sp88 = 0;
    setup.spBC = 0x2012;
    setup.sp80 = 0;
    setup.spC1 = 0xFF;
    setup.sp8C = 0xFF;
    setup.sp8D = 0xE6;
    setup.sp8E = 0;
    setup.sp8F = 0xFF;
    setup.sp7E = 0x401;
    setup.sp98 = 0.0f;
    setup.sp9C = 0.0f;
    setup.spA0 = 0.0f;
    setup.spA4 = 0.0f;
    setup.spA8 = 0.0f;
    setup.spAC = 0.0f;
    setup.spD4 = 45.0f;
    setup.spE0 = 45.0f;
    setup.spE4 = 0.5f;
    setup.spE8 = 0.5f;
    setup.spF0 = 0.0f;
    setup.spD8 = 55.0f;
    setup.spDC = 25.0f;
    setup.spEC = 0.9f;
    setup.spF4 = 1e-06f;
    setup.sp79 = actor->unique_id;
    setup.sp5C = 0.0f;
    setup.sp60 = 0.0f;
    setup.sp68 = 0.0f;
    setup.sp6C = 0.0f;
    setup.sp74 = actor;
    setup.sp78 = 0xC;
    setup.sp128 = 0;
    setup.sp129 = 0;
    setup.sp12A = 0;
    setup.sp12B = 0;
    setup.sp7A = 2;
    setup.sp64 = 100.0f;
    setup.sp70 = 600.0f;
    setup.sp11C = 1.0f;
    func_1514EC1C(func_15189FF0(&setup.sp7C, &setup.spD4, &setup.sp5C, 2, 3U, 0U, 0U), (s32)actor, 7);
    {
        f32 effect_position[3];

        effect_position[0] = 0.0f;
        effect_position[1] = 0.0f;
        effect_position[2] = 150.0f;
        func_15160A58(actor, 0xC, effect_position, 2, 0x12C, 0x28, 0xFF, 0xB5, 0, 0xFF, 0, 2, 0, 0, 0xFF, 1);
    }
}

void *func_1518D1C0(s32, s16, s16, u8, u8, s32, const void *);

void func_1514E508(s32 owner) {
    s32 temp_v1;

    func_1514EC1C((s32) func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, "Charactereffect 0"), owner, 0xD);
    temp_v1 = owner + 0x14;
    func_1514EC1C((s32) func_1515D5F8(-0x8000, temp_v1 >> 0x10, temp_v1 & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), owner, 0x18);
}


void *func_1518D1C0(s32, s16, s16, u8, u8, s32, const void *);

void func_1514E5B8(s32 owner) {
    s32 temp_v1;

    func_1514EC1C((s32) func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, "Charactereffect -1"), owner, 0xD);
    temp_v1 = owner + 0x14;
    func_1514EC1C((s32) func_1515D5F8(-0x8000, temp_v1 >> 0x10, temp_v1 & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), owner, 0x18);
}


void *func_1518D1C0(s32, s16, s16, u8, u8, s32, const void *);

void func_1514E668(s32 owner) {
    s32 temp_v1;

    func_1514EC1C((s32) func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, "Charactereffect 1"), owner, 0xD);
    temp_v1 = owner + 0x14;
    func_1514EC1C((s32) func_1515D5F8(-0x8000, temp_v1 >> 0x10, temp_v1 & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), owner, 0x18);
}


void *func_1518D1C0(s32, s16, s16, u8, u8, s32, const void *);

void func_1514E718(s32 owner) {
    s32 temp_v1;

    func_1514EC1C((s32) func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, "Charactereffect 2"), owner, 0xE);
    temp_v1 = owner + 0x14;
    func_1514EC1C((s32) func_1515D5F8(-0x8000, temp_v1 >> 0x10, temp_v1 & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), owner, 0x18);
}


void *func_1518D1C0(s32, s16, s16, u8, u8, s32, const void *);

void func_1514E7C8(s32 owner) {
    void *temp_v0;

    temp_v0 = func_1518D1C0(owner, 7, 0, 1, 0xFF, 1, "Charactereffect 3");
    func_1514EC1C((s32)temp_v0, owner, 0xF);
}
/* Attachment points and beam ends of the later effects.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A5934 = { 0.0f, 90.0f, 0.0f };
const Vec3f D_800A5940 = { 0.0f, 70.0f, 0.0f };
const Vec3f D_800A594C = { 0.0f, 120.0f, 0.0f };
const Vec3f D_800A5958 = { 0.0f, 112.0f, 151.0f };
const Vec3f D_800A5964 = { 0.0f, 74.0f, -161.0f };
const Vec3f D_800A5970 = { 52.0f, 0.0f, 80.0f };
const Vec3f D_800A597C = { 52.0f, 0.0f, 353.0f };
void func_1514E824(s32 arg0) {

}

void func_1514E830(void *arg0) {
    func_1516972C(arg0);
}

void func_1514E850(void *arg0) {
    func_1518E308(arg0);
    func_1516972C(arg0);
}

void func_1514E87C(void *arg0) {
    func_1515F10C(arg0);
}
s32 func_1514E89C(UpdatedEffect *arg0, s32 arg1, s32 arg2) {
    s32 flags;

    switch (arg1) {
    case 0:
        flags = arg0->flags;
        if (flags & 1) {
            arg0->flags = flags & ~1;
        } else {
            arg0->flags = flags | 1;
        }
        break;
    case 2:
        arg0->flags &= ~1;
        break;
    case 1:
        arg0->flags |= 1;
        break;
    default:
        return 0;
    }
    return 1;
}
s32 func_1514E89C(UpdatedEffect *, s32, s32);
s32 func_1514E920(s32, s32, s32);

s32 func_1514E920(s32 arg0, s32 arg1, s32 arg2) {
    s32 flags;
    s32 state;
    s32 object;

    state = arg0 + 0x110;
    switch (arg1) {
        case 0:
            flags = *(s32 *)(arg0 + 0x10);
            if (flags & 1) {
                *(s32 *)(arg0 + 0x10) = flags & ~1;
                object = *(s32 *)(state + 0x44);
                if (object != 0) {
                    *(s8 *)(object + 0x30) = 0;
                }
            } else {
                *(s32 *)(arg0 + 0x10) = flags | 1;
            }
            break;
        case 2:
            *(s32 *)(arg0 + 0x10) &= ~1;
            object = *(s32 *)(state + 0x44);
            if (object != 0) {
                *(s8 *)(object + 0x30) = 0;
            }
            break;
        case 1:
            *(s32 *)(arg0 + 0x10) |= 1;
            break;
        default:
            return func_1514E89C((void *)arg0, arg1, arg2);
    }
    return 1;
}
void func_1514E9DC(s32 arg0, s32 arg1, s32 arg2) {
    func_1514E920(arg0, arg1, arg2);
}
void func_1514E9FC(void *arg0, s32 arg1, s32 arg2) {
    func_1514E89C(arg0, arg1, arg2);
}
void func_1518E37C(void *, u8);

s32 func_1514EA1C(JointEmitterEffect *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 3:
            if (arg0->table == 2) {
                func_1518E37C(arg0, 3);
            } else {
                func_1518E37C(arg0, 2);
            }
            break;
        case 4:
            func_1518E37C(arg0, 3);
            break;
        case 5:
            func_1518E37C(arg0, 2);
            break;
        case 6:
            if (arg0->table == 2) {
                func_1518E37C(arg0, 5);
            } else {
                func_1518E37C(arg0, 2);
            }
            break;
        case 7:
            func_1518E37C(arg0, 5);
            break;
        case 8:
            func_1518E37C(arg0, 2);
            break;
        case 9:
            if (arg0->table == 2) {
                func_1518E37C(arg0, 6);
            } else {
                func_1518E37C(arg0, 2);
            }
            break;
        case 10:
            func_1518E37C(arg0, 6);
            break;
        case 11:
            func_1518E37C(arg0, 2);
            break;
        case 12:
            func_1518E37C(arg0, 2);
            break;
        default:
            return func_1514E89C((UpdatedEffect *)arg0, arg1, arg2);
    }
    return 1;
}
void func_1514EB6C(void *arg0, s32 arg1, s32 arg2) {
    func_1514E89C(arg0, arg1, arg2);
}
s32 func_1514EB8C(s32 arg0, s32 arg1, s32 arg2) {
    return 1;
}
AttachedEffect *func_1514EBA4(void *arg0, s16 arg1, s32 arg2) {
    AttachedEffect *effect;

    effect = func_15167A68(0x24, 1, arg2 + sizeof(AttachedEffect), 1, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->object = arg0;
    effect->next = 0;
    effect->previous = 0;
    effect->kind = arg1;
    return effect;
}
s32 func_1514EC1C(s32 arg0, s32 arg1, s16 arg2) {
    AttachedEffect *var_t0;
    s16 temp_v0_2;

    var_t0 = 0;
    if (arg0 != 0) {
        var_t0 = func_1514EBA4((void *)arg0, arg2, 0);
        if (var_t0 != 0) {
            var_t0->next = ((struct127 *)arg1)->attachedEffects;
            ((struct127 *)arg1)->attachedEffects = var_t0;
            var_t0->previous = 0;
            if (var_t0->next != 0) {
                var_t0->next->previous = var_t0;
            }
        } else {
            temp_v0_2 = (*D_8008ABE8[arg2])[1];
            if (temp_v0_2 != -1) {
                D_8008AB58[temp_v0_2](arg0);
            } else {
                func_1516972C((void *)arg0);
            }
        }
    }
    return (s32)var_t0;
}
s32 func_1514ECE0(void *arg0, s16 arg1, void **arg2) {
    s32 var_v1;
    AttachedEffect *var_v0;
    AttachedEffect *next;

    var_v1 = 0;
    var_v0 = arg0;
    while ((var_v0 != 0) && (var_v1 == 0)) {
        next = var_v0->next;
        if (arg1 == var_v0->kind) {
            var_v1 = 1;
        } else {
            var_v0 = next;
        }
    }
    if (arg2 != 0) {
        *arg2 = var_v0;
    }
    return var_v1;
}
s32 func_1514ED3C(void *arg0, void *arg1, void **arg2) {
    s32 var_v1;
    AttachedEffect *var_v0;
    AttachedEffect *next;

    var_v1 = 0;
    var_v0 = arg0;
    while ((var_v0 != 0) && (var_v1 == 0)) {
        next = var_v0->next;
        if (arg1 == var_v0->object) {
            var_v1 = 1;
        } else {
            var_v0 = next;
        }
    }
    if (arg2 != 0) {
        *arg2 = var_v0;
    }
    return var_v1;
}
s32 func_1514ED8C(AttachedEffect *arg0, struct127 *arg1) {
    s32 sp1C;
    AttachedEffect *temp_v0;
    AttachedEffect *temp_v0_2;

    if (arg0 == arg1->attachedEffects) {
        arg1->attachedEffects = arg0->next;
    }
    temp_v0 = arg0->next;
    if (temp_v0 != 0) {
        temp_v0->previous = arg0->previous;
    }
    temp_v0_2 = arg0->previous;
    if (temp_v0_2 != 0) {
        temp_v0_2->next = arg0->next;
    }
    sp1C = (s32)arg0->object;
    func_1516972C(arg0);
    return sp1C;
}
/* Call context: func_1514ED8C: unique active project prototype */

void func_1514EDF0(void *arg0, struct127 *arg1) {
    s32 temp_v0;
    AttachedEffect *var_s1;

    var_s1 = arg1->attachedEffects;
    {
        AttachedEffect *sp34 = 0;
        u8 loop_flag;
        do {
            temp_v0 = func_1514ED3C(var_s1, arg0, (void **)&sp34);
            loop_flag = temp_v0;
            if (temp_v0 != 0) {
                var_s1 = sp34->next;
                func_1514ED8C(sp34, arg1);
            }
        } while (loop_flag != 0);
    }
}
void *func_1515BE50(void *, s32, u8, s32);

void func_1514EE70(struct127 *arg0) {
    struct {
        void *field_0;
        u8 field_4;
        u8 field_5;
        s16 field_6;
    } sp20;
    void *temp_v0;

    sp20.field_0 = arg0;
    sp20.field_4 = arg0->unique_id;
    sp20.field_5 = 0;
    sp20.field_6 = 0x12C;
    temp_v0 = func_1515BE50(&sp20, 0, 0xFF, 1);
    func_1514EC1C((s32)temp_v0, (s32)arg0, 0x16);
}

typedef struct {
    u8 spC4;
    u8 spC5;
    s16 spC6;
    s16 spC8;
    u8 padCA[2];
    s32 spCC;
    s32 spD0;
    u8 spD4;
    u8 spD5;
    u8 spD6;
    u8 spD7;
    f32 spD8;
    f32 spDC;
    f32 spE0;
    f32 spE4;
    f32 spE8;
    f32 spEC;
    f32 spF0;
    f32 spF4;
    f32 spF8;
    f32 spFC;
    f32 sp100;
    s32 sp104;
    u8 sp108;
    u8 sp109;
    u8 sp10A;
    u8 sp10B;
    s32 sp10C;
    u8 sp110;
    u8 pad111[3];
    s32 sp114;
    s16 sp118;
    s16 sp11A;
} Game179F30EECCEmitter;

typedef struct {
    f32 sp68;
    f32 sp6C;
    f32 sp70;
    f32 sp74;
    f32 sp78;
    f32 sp7C;
    f32 sp80;
    f32 sp84;
    f32 sp88;
    u8 pad8C[0x24];
    f32 spB0;
    u8 padB4[8];
    u8 spBC;
    u8 spBD;
    u8 spBE;
    u8 spBF;
    u8 kindC0;
    u8 padC1[3];
} Game179F30EECCParticle;

typedef struct {
    Vec3f first;
    Vec3f second;
    void *owner;
    u8 mode;
    u8 ownerId;
    u8 kind;
    u8 pad1F;
} Game179F30EECCAttachment;

void func_1514EECC(struct127 *arg0) {
    LightEffect *effect;

    effect = func_15160A58(arg0, 1, (Vec3f *)&D_800A5934, 2, 0x12C, 2, 0xFF, 0, 0, 0xFF, 0, 3, 0, 0, 0xFF, 1);
    func_1514EC1C((s32)effect, (s32)arg0, 0x19);
    {
        Game179F30EECCEmitter emitter;
        Game179F30EECCParticle particle;
        Game179F30EECCAttachment attachment;

        emitter.spC4 = 0x69;
        emitter.sp104 = 0x04ED200A;
        emitter.spC8 = 0x12C;
        emitter.spCC = 0;
        emitter.spD0 = 0;
        emitter.sp109 = 0xFF;
        emitter.spD4 = 0xFF;
        emitter.spD5 = 0;
        emitter.spD6 = 0;
        emitter.spD7 = 0xFF;
        emitter.spC6 = 0x4403;
        emitter.spE0 = 0.0f;
        emitter.spE4 = 0.0f;
        emitter.spE8 = 0.0f;
        emitter.spEC = 0.0f;
        emitter.spF0 = 0.0f;
        emitter.spF4 = 0.0f;
        emitter.spC5 = 3;
        emitter.spDC = 100.0f;
        emitter.spD8 = 100.0f;
        emitter.spF8 = 1.0f;
        emitter.spFC = 1.0f;
        emitter.sp100 = 1.0f;
        emitter.sp108 = 0xFF;
        emitter.sp10A = 0;
        emitter.sp10B = 6;
        emitter.sp10C = 0;
        emitter.sp110 = 0xFF;
        emitter.sp114 = 0;
        emitter.sp118 = 1;
        emitter.sp11A = 0xFF;
        particle.sp6C = 95.0f;
        particle.sp68 = 95.0f;
        particle.sp74 = 65.0f;
        particle.sp70 = 65.0f;
        particle.sp78 = 0.15f;
        particle.sp7C = 0.15f;
        particle.sp80 = 0.7f;
        particle.sp84 = 0.4f;
        particle.sp88 = 0.000001f;
        attachment.ownerId = arg0->unique_id;
        attachment.owner = arg0;
        attachment.first = D_800A5940;
        attachment.second = D_800A594C;
        attachment.mode = 1;
        particle.spBC = 0;
        particle.spBD = 0;
        particle.spBE = 0;
        particle.spBF = 0;
        particle.spB0 = 1.0f;
        attachment.kind = 3;
        func_15189FF0(&emitter, &particle, &attachment, 2, 0U, 0U, 0U);
    }
}
void func_1514F110(void) {
    func_1514F194();
}
s32 func_1514E89C(UpdatedEffect *, s32, s32);

s32 func_1514F130(LightEffect *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xD:
            arg0->light->disabled = 0;
            break;
        case 0xE:
            arg0->light->disabled = 1;
            break;
        default:
            return func_1514E89C((void *)arg0, arg1, arg2);
    }
    return 1;
}
void func_151BB044(void *);
void func_151BC074(struct127 *);
void func_151BD2F8(void *, s32, s32);
void *func_151B9F00(struct127 *, u8, s32);

void func_1514F194(void *actor) {
    void *effect;

    func_151D0F60(actor, 1, 0xFF, 1);
    func_151D0F60(actor, 2, 0xFF, 1);
    func_151BB044(actor);
    if (D_800BE616 == 0) {
        func_151BC074(actor);
    }
    func_151BD2F8(actor, 0xFF, 1);
    func_151B9F00(actor, 0xFF, 1);
    func_15160A58(actor, 1, (Vec3f *)&D_800A5958, 2,
                   0x12C, 0xC, 0xFF, 0xFF, 0xFF, 2, 0, -1, 0, 0, 0xFF, 1);
    effect = func_15160A58(actor, 1, (Vec3f *)&D_800A5964, 2,
                            0x12C, 0xF, 0xFF, 0, 0, 0xFF, 1, -1, 0, 0, 0xFF, 1);
    if (effect != 0) {
        func_1514EC1C((s32)effect, (s32)actor, 0x19);
    }
}

void func_1514F308(struct127 *actor) {
    Vec3f sp54;
    Vec3f sp48;

    sp54 = D_800A5970;
    sp48 = D_800A597C;
    func_15160CDC(actor, 5, &sp54, &sp48, 0.023502f, 2, 0x12C, 0xFF,
        0xFF, 0xFF, 0xFF, 1, 0, 0, 0xFF, 1);
}
typedef struct Game179F30F3CCPacket {
    void *actor;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game179F30F3CCPacket;

void func_1514F3CC(struct127 *actor) {
    Game179F30F3CCPacket packet;
    TimedEffect *temp_v0;

    packet.actor = actor;
    packet.type = actor->unique_id;
    packet.value = 0.0f;
    temp_v0 = func_15149130(0x12C, -1, 0x3A, -1, 0, 0x2B, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        func_10022EC0(temp_v0 + 1, &packet, 0xC);
    }
}

void func_1514F44C(s32 owner) {
    void *temp_v0;

    temp_v0 = func_1518D1C0(owner, 5, 0, 1, 0xFF, 1, "Charactereffect frontend fire imp");
    func_1514EC1C((s32)temp_v0, owner, 0xD);
}
void func_1514F4A8(void *actor) {
    func_151D74B0(actor, 1, -1, 0xFF, 1);
}
void func_1514F4D8(void *actor) {
    func_151D74B0(actor, 2, 1, 0xFF, 1);
}
void func_1514F508(void *actor) {
    func_151D74B0(actor, 3, 0, 0xFF, 1);
}
void func_1514F538(void *actor) {
    func_151D74B0(actor, 4, -1, 0xFF, 1);
}
void func_150C4120(u8 *, s16, u8, s32);

void func_1514F568(void *owner) {
    func_150C4120(owner, -1, 0xFF, 1);
}
void func_1501175C(struct127 *, u8, s32);

void func_1514F590(void *owner) {
    func_1501175C(owner, 0xFF, 1);
    func_15011A78(owner, 0xFF, 1);
}
typedef struct Game179F30Actor {
    u8 pad0[0x3B];
    u8 type;
} Game179F30Actor;

void *func_150C0AC0(AttachedEffectPacket *, u8, s32);

void func_1514F5CC(struct127 *actor) {
    AttachedEffectPacket packet;

    packet.field_0 = 0;
    packet.actor = actor;
    packet.field_4 = 0.0f;
    packet.type = actor->unique_id;
    packet.field_10 = 0.35f;
    packet.field_14 = 0x14;
    packet.field_16 = 0x12C;
    packet.field_18 = 4;
    func_150C0AC0(&packet, 0xFF, 1);
}

typedef void (*Game179F30Action)(void *);
typedef void (*Game179F30Signal)(s32);
typedef s32 (*Game179F30Query)(s32, s32, s32);

void func_150F0938(struct127 *);
void func_15010538(struct127 *);
void func_150B0C34(void *);
void func_150F2C8C(void *);
void func_1501214C(void *);

/*
 * This unit's complete .data section, 0x8008AA70-0x8008AC58 plus end-of-object
 * padding to 0x8008AC60: a 58-entry action table (the index lists in .rodata
 * reach 57; func_1514D15C calls entry 23 directly), signal and query tables,
 * 22 pointers to index lists and 28 pointers to dispatch entries, both in
 * data/game_data_800A5E60.c. game_50D80 also reads D_8008ABE8.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_8008AA70[])(void *) = {
    NULL,
    (Game179F30Action)func_1514E00C,
    (Game179F30Action)func_1514E194,
    (Game179F30Action)func_1514E31C,
    (Game179F30Action)func_1514E5B8,
    (Game179F30Action)func_1514E668,
    (Game179F30Action)func_1514E508,
    (Game179F30Action)func_1514E718,
    (Game179F30Action)func_1514E7C8,
    (Game179F30Action)func_1514E824,
    (Game179F30Action)func_1514D9F4,
    (Game179F30Action)func_1514D96C,
    (Game179F30Action)func_1514D64C,
    (Game179F30Action)func_1514DB58,
    (Game179F30Action)func_1514DE50,
    (Game179F30Action)func_1514DFD0,
    (Game179F30Action)func_1514D564,
    (Game179F30Action)func_1514DA38,
    (Game179F30Action)func_1514DAA4,
    (Game179F30Action)func_1514DB18,
    (Game179F30Action)func_1514DB64,
    (Game179F30Action)func_1514DE88,
    (Game179F30Action)func_1514DB98,
    (Game179F30Action)func_1514EE70,
    (Game179F30Action)func_1514DD2C,
    (Game179F30Action)func_1514DD4C,
    (Game179F30Action)func_1514DD6C,
    (Game179F30Action)func_1514DD8C,
    (Game179F30Action)func_1514EECC,
    (Game179F30Action)func_1514F110,
    (Game179F30Action)func_150F0938,
    (Game179F30Action)func_1514DDAC,
    (Game179F30Action)func_1514DDCC,
    (Game179F30Action)func_1514DDEC,
    (Game179F30Action)func_1514DE38,
    (Game179F30Action)func_1514DE44,
    (Game179F30Action)func_1514F308,
    (Game179F30Action)func_1514DE0C,
    (Game179F30Action)func_1514DC84,
    (Game179F30Action)func_1514F3CC,
    (Game179F30Action)func_1514DE2C,
    (Game179F30Action)func_1514DC98,
    (Game179F30Action)func_1514DC38,
    (Game179F30Action)func_1514DBB8,
    (Game179F30Action)func_1514F44C,
    (Game179F30Action)func_15010538,
    (Game179F30Action)func_1514F4A8,
    (Game179F30Action)func_1514F4D8,
    (Game179F30Action)func_1514F508,
    (Game179F30Action)func_1514F568,
    (Game179F30Action)func_1514F590,
    func_150B0C34,
    (Game179F30Action)func_1514F5CC,
    func_150F2C8C,
    func_1501214C,
    (Game179F30Action)func_1514DC5C,
    (Game179F30Action)func_1514F538,
    (Game179F30Action)func_1514D978,
};
void (*D_8008AB58[])(s32) = {
    (Game179F30Signal)func_1514E830,
    (Game179F30Signal)func_1514E850,
    (Game179F30Signal)func_1514E87C,
};
s32 (*D_8008AB64[])(s32, s32, s32) = {
    (Game179F30Query)func_1514E89C,
    (Game179F30Query)func_1514E920,
    (Game179F30Query)func_1514E9DC,
    (Game179F30Query)func_1514E9FC,
    (Game179F30Query)func_1514EA1C,
    (Game179F30Query)func_1514EB6C,
    (Game179F30Query)func_1514F130,
    (Game179F30Query)func_1514EB8C,
    NULL,
    NULL,
    NULL,
};
const u8 *D_8008AB90[] = {
    D_800A5E64, D_800A5E68, D_800A5E74, D_800A5E60,
    D_800A5E78, D_800A5E7C, D_800A5E80, D_800A5E84,
    D_800A5E88, D_800A5E8C, D_800A5E90, D_800A5E94,
    D_800A5E98, D_800A5E9C, D_800A5EA0, D_800A5EA4,
    D_800A5EA8, D_800A5EAC, D_800A5EB0, D_800A5EB4,
    D_800A5EB8, D_800A5EBC,
};
const s16 (*D_8008ABE8[28])[4] = {
    &D_800A5FCC, &D_800A5FC4, &D_800A5FBC, &D_800A5FAC,
    &D_800A5FA4, &D_800A5FB4, &D_800A5F9C, &D_800A5F94,
    &D_800A5F2C, &D_800A5F34, &D_800A5F3C, &D_800A5F4C,
    &D_800A5F7C, &D_800A5F84, &D_800A5F8C, &D_800A5F74,
    &D_800A5F54, &D_800A5F5C, &D_800A5F44, &D_800A5F64,
    &D_800A5F6C, &D_800A5F24, &D_800A5F1C, &D_800A5F14,
    &D_800A5F0C, &D_800A5F04, &D_800A5EFC, &D_800A5EF4,
};
