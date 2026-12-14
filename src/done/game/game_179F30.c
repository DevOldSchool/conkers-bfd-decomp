#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_179F30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

/* Reviewed attachment action selectors, distinct from bank-09 model IDs.
 * See docs/evidence/assets/naming/model_resource_role_names.md.
 */
enum {
    ACTION_SELECTOR_35 = 35,
    ACTION_SELECTOR_68 = 68
};

extern s32 D_800BE9F0;

typedef struct Func1514CA80Arg0 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[0x36];
    /* 0x3B */ u8 unk_3B;
} Func1514CA80Arg0;

s32 func_1514CA80(void *arg0, s32 *arg1, s32 *arg2, s32 *arg3) {
    u8 flags = 0;

    switch (((Func1514CA80Arg0 *)arg0)->unk_04) {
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
        case 43:
            *arg2 = 0x15;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_04 == 0x9C || ((Func1514CA80Arg0 *)arg0)->unk_04 == 0x9D) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 29:
            *arg2 = 0x14;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 9) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 0:
            *arg2 = 0x10;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 44:
            *arg2 = 0x11;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 35:
            *arg2 = 0xF;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 47:
            *arg2 = 0x12;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 53:
            *arg2 = 0x13;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 40:
            *arg2 = 0xE;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 27:
            *arg2 = 0xA;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 30:
            *arg2 = 0xB;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 38:
            *arg2 = 0xC;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 28:
            *arg2 = 0xD;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 14:
            *arg2 = 7;
            flags |= 2;
            switch (((Func1514CA80Arg0 *)arg0)->unk_3B) {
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
        case 4:
            *arg2 = 6;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 7:
            *arg2 = 5;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 0x10) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 12:
            *arg2 = 3;
            flags |= 2;
            break;
        case 2:
            *arg2 = 0;
            flags |= 2;
            switch (((Func1514CA80Arg0 *)arg0)->unk_3B) {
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
        case 10:
            *arg2 = 1;
            flags |= 2;
            switch (((Func1514CA80Arg0 *)arg0)->unk_3B) {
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
        case 6:
            *arg2 = 2;
            flags |= 2;
            break;
        case 16:
            *arg2 = 4;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 6) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 20:
            *arg2 = 8;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 0x10) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
        case 23:
            *arg2 = 9;
            flags |= 2;
            if (((Func1514CA80Arg0 *)arg0)->unk_3B == 1) {
                *arg1 = 0;
                flags |= 1;
            }
            break;
    }
    return flags;
}
void *func_15155FD4(s32);
s32 func_1514CA80(void *, s32 *, s32 *, s32 *);
extern void (*D_8008AACC)(void *);
extern void (*D_8008AA70[])(void *);
extern u8 *D_8008AB90[];
extern u8 D_800A5EC0[];
extern u8 D_800A5ED8[];
extern u8 D_800CC2D0[];
extern u8 D_800BE616;

typedef struct Func1514D15CArg0 {
    /* 0x000 */ u8 unk_00[0x2F4];
    /* 0x2F4 */ s32 unk_2F4;
} Func1514D15CArg0;

s32 func_1514D15C(u8 *arg0) {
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
    if (((Func1514D15CArg0 *)arg0)->unk_2F4 != 0) {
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
    D_8008AACC(arg0);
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
typedef struct {
    u8 pad_0[0x10];
    s32 field_10;
    void *next;
    u8 pad_18[4];
    s16 dispatch_index;
} Game179F30Node;

typedef struct {
    u8 pad_0[2];
    s16 dispatch_id;
} Game179F30DispatchEntry;

extern void (*D_8008AB58[])(s32);
extern Game179F30DispatchEntry *D_8008ABE8[];

typedef struct Func1514D310Arg0 {
    /* 0x000 */ u8 unk_00[0x2F4];
    /* 0x2F4 */ Game179F30Node *unk_2F4;
} Func1514D310Arg0;

s32 func_1514D310(void *arg0) {
    Game179F30Node *node;
    Game179F30Node *next;
    s16 sentinel;
    Game179F30DispatchEntry **entries;

    sentinel = -1;
    node = ((Func1514D310Arg0 *)arg0)->unk_2F4;
    if (node != 0) {
        entries = D_8008ABE8;
        do {
            next = (Game179F30Node *)node->next;

            if (sentinel != entries[node->dispatch_index]->dispatch_id) {
                D_8008AB58[entries[node->dispatch_index]->dispatch_id](node->field_10);
            }
            func_1516972C(node);
            node = next;
        } while (node != 0);
    }
    return 1;
}
s32 func_1514D4B8(s16, s16);
extern s32 (*D_8008AB64[])(s32, s32, s32);

typedef struct Func1514D3B0Arg0 {
    /* 0x000 */ u8 unk_00[0x2F4];
    /* 0x2F4 */ Game179F30Node *unk_2F4;
} Func1514D3B0Arg0;

s32 func_1514D3B0(void *arg0, s16 arg1, s32 arg2, s32 arg3) {
    s32 result;
    Game179F30Node *node;

    result = 0;
    node = ((Func1514D3B0Arg0 *)arg0)->unk_2F4;
    while (node != 0) {
        if (arg1 == node->dispatch_index ||
            func_1514D4B8(*(s16 *)((u8 *)D_8008ABE8[arg1] + 4), node->dispatch_index) != 0) {
            if (*(s16 *)D_8008ABE8[node->dispatch_index] != -1) {
                result = D_8008AB64[*(s16 *)D_8008ABE8[node->dispatch_index]](node->field_10, arg2, arg3) != 0 ? 1 : 0;
            }
        }
        node = (Game179F30Node *)node->next;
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
    if (func_1514D4B8(*(s16 *)((u8 *)D_8008ABE8[arg0] + 6), arg1) != 0) {
        return 1;
    }
    if (func_1514D4B8(*(s16 *)((u8 *)D_8008ABE8[arg0] + 4), arg1) != 0) {
        return 1;
    }
    return 0;
}
void *func_10022EC0(void *, const void *, u32);
s32 func_150C5370(f32 *, s32);
extern f32 D_800A5DE4;
extern f32 D_800A5DE8;
extern f32 D_800A5DEC;
extern f32 D_800A5DF0;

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

typedef struct Func1514D564Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ u8 unk_20[0x1B];
    /* 0x3B */ u8 unk_3B;
} Func1514D564Arg0;

void func_1514D564(u8 *arg0) {
    Game179F30SetupTail tail;
    s32 temp_v0;
    Game179F30SetupHead head;

    head.sp1C = arg0;
    head.sp20 = ((Func1514D564Arg0 *)arg0)->unk_3B;
    head.sp21 = 6;
    tail.sp4C = 1;
    head.sp24 = 0.0f;
    head.sp28 = -180.0f;
    head.sp2C = 77.0f;
    tail.sp34 = D_800A5DE4;
    tail.sp38 = D_800A5DE8;
    tail.sp3C = D_800A5DEC;
    tail.sp40 = ((Func1514D564Arg0 *)arg0)->unk_14;
    tail.sp44 = ((Func1514D564Arg0 *)arg0)->unk_18;
    tail.sp48 = ((Func1514D564Arg0 *)arg0)->unk_1C;
    tail.sp54 = 1;
    tail.sp50 = D_800A5DF0;
    temp_v0 = func_150C5370(&tail.sp34, 0x14);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0xC8), (void *)&head.sp1C, 0x14);
        func_1514EC1C(temp_v0, (s32)arg0, 0x15);
    }
}
/* Raw US callees establish pointer arguments and the stack byte parameters. */
s32 func_15189FF0(void *, void *, void *, u8, u8, u8, u8);
void *func_1515D5F8(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);
extern u8 D_800A58D0[];
extern u8 D_800A58E4[];
extern u8 D_800A58F8[];
extern u8 D_800A590C[];

struct225 *func_15160A58();

typedef struct {
        f32 sp54;
        f32 sp58;
        f32 sp5C;
        f32 sp60;
        f32 sp64;
        f32 sp68;
        void * sp6C;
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

typedef struct Func1514D64CArg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func1514D64CArg0;

void func_1514D64C(void *arg0) {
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
    setup.sp71 = ((Func1514D64CArg0 *)arg0)->unk_3B;
    setup.sp6C = arg0;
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
    func_1514EC1C(allocated, (s32)arg0, 9);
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
    setup.sp71 = ((Func1514D64CArg0 *)arg0)->unk_3B;
    setup.sp6C = arg0;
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
    func_1514EC1C(allocated, (s32)arg0, 0xA);
    func_15160A58(arg0, 5, &setup.sp54, 2, 0x12C, 0x28, 0xFF, 0, 0, 0xFF, 0, 1, 0, 0, 0xFF, 1);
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

void func_1514D978(s32 arg0) {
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
    object = (s32) func_15158BD0(arg0, 1, sizeof(packet));
    if (object != 0) {
        func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
        func_1514EC1C(object, arg0, 0x13);
    }
}

void func_1514D9F4(s32 arg0) {
    func_1514D978(arg0);
    func_1514EC1C((s32) func_151ACA60((void *) arg0, 20.0f, 0), arg0, 0x14);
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

void func_1514DA38(s32 arg0) {
    s32 object;
    Game179F30Packet packet;

    packet.field_14 = 0;
    packet.field_18 = 0;
    packet.field_0 = 0;
    packet.field_4 = 0;
    packet.field_8 = 0;
    packet.field_C = 0;
    object = (s32) func_15158BD0(arg0, 1, sizeof(packet));
    if (object != 0) {
        func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
        func_1514EC1C(object, arg0, 0x13);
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

void func_1514DAA4(s32 arg0) {
    s32 object;

    ((Game179F30State *)arg0)->flags |= 2;
    {
        Game179F30SmallPacket packet;
        packet.field_0 = 0;
        packet.field_4 = 0;
        object = (s32) func_15158BD0(arg0, 1, sizeof(packet));
        if (object != 0) {
            func_10022EC0((void *)(object + 0x58), &packet, sizeof(packet));
            func_1514EC1C(object, arg0, 0x13);
        }
    }
}

void func_1514DB18(s32 arg0) {
    s32 temp_v0;

    temp_v0 = (s32) func_15158BD0(arg0, 1, 0);
    if (temp_v0 != 0) {
        func_1514EC1C(temp_v0, arg0, 0x13);
    }
}
void func_1514DB58(s32 arg0) {

}
void func_1514F194();

void func_1514DB64(void *arg0) {
    if (D_800BE9F0 == 0x14) {
        func_151B2060(arg0);
    }
}
void func_1514DB98(void) {
    func_1514F194();
}
extern u8 D_800A58A0[];
struct225 *func_15160A58();

void func_1514DBB8(void *arg0) {
    func_15160A58(arg0, 2, D_800A58A0, 2, 0x12C, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, -1, 0, 0, 0xFF, 1);
}

void func_1514DC38(void *arg0) {
    func_1500EE18(arg0, 0xFF, 1);
}

void func_1514DC5C(void *arg0) {
    func_151D0F60(arg0, 0, 0xFF, 1);
}
typedef struct Func1514DC84Arg0 {
    /* 0x00 */ u8 unk_00[0x94];
    /* 0x94 */ u32 unk_94;
} Func1514DC84Arg0;

void func_1514DC84(u8 *arg0) {
    ((Func1514DC84Arg0 *)arg0)->unk_94 |= 2;
}
typedef struct Func1514DC98Arg0 {
    /* 0x00 */ u8 unk_00[0x94];
    /* 0x94 */ u32 unk_94;
} Func1514DC98Arg0;

void func_1514DC98(u8 *arg0) {
    ((Func1514DC98Arg0 *)arg0)->unk_94 |= 0x710;
}
void func_1514DCAC(void *arg0);

void *func_15083568(void *, s32, s32, s32);

typedef struct Func1514DCACParentActor {
    /* 0x00 */ u8 unk_00[0x9C];
    /* 0x9C */ s32 unk_9C;
} Func1514DCACParentActor;

/* Descriptive role: actor_request_attachment_actions_35_and_68.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_1514DCAC(void *parentActor) {
    ((Func1514DCACParentActor *)parentActor)->unk_9C = 0x6000;
    func_15083568(parentActor, ACTION_SELECTOR_35, 0x3F800000, 0);
    func_15083568(parentActor, ACTION_SELECTOR_68, 0x3F800000, 0);
}
void *func_15083568(void *arg0, s32 arg1, s32 arg2, s32 arg3);

typedef struct Func1514DCF4TempV0 {
    /* 0x00 */ u8 unk_00[0x94];
    /* 0x94 */ s8 unk_94;
} Func1514DCF4TempV0;

typedef struct Func1514DCF4Arg0 {
    /* 0x000 */ u8 unk_00[0x31C];
    /* 0x31C */ void *unk_31C;
} Func1514DCF4Arg0;

void func_1514DCF4(void *arg0) {
    void *temp_v0;

    temp_v0 = ((Func1514DCF4Arg0 *)arg0)->unk_31C;
    if (temp_v0 != 0) {
        ((Func1514DCF4TempV0 *)temp_v0)->unk_94 = 1;
    }
    func_15083568(arg0, 0x17, 0x3F800000, 0);
}
void func_1514DD2C(void *arg0) {
    func_1514DCAC(arg0);
}
void func_1514DD4C(void *arg0) {
    func_1514DCAC(arg0);
}
void func_1514DD6C(void *arg0) {
    func_1514DCAC(arg0);
}
void func_1514DD8C(void *arg0) {
    func_1514DCAC(arg0);
}
void func_1514DDAC(void *arg0) {
    func_1514DCAC(arg0);
}
void func_1514DDCC(void *arg0) {
    func_1514DCAC(arg0);
}
void func_1514DDEC(void *arg0) {
    func_1514DCAC(arg0);
}
void func_1514DE0C(void *arg0) {
    func_1514DCAC(arg0);
}
void func_1514DE2C(s32 arg0) {

}
void func_1514DE38(s32 arg0) {

}
void func_1514DE44(s32 arg0) {

}
extern void *D_800D2E4C;

void func_1514DE50(void *arg0) {
    if (*(u8 *)((u8 *)D_800D2E4C + 0x11) & 8) {
        func_1514DCAC(arg0);
    }
}
void func_1514DE88(s32 arg0) {

}
s32 func_15160CDC(s32, u8, void *, void *, f32, u8, s16, s32, s32, s32, s32, u8, u8, u8, u8, s32);
extern u8 D_800A58AC[];
extern u8 D_800A58B8[];
extern u8 D_800A58C4[];
extern f32 D_800A5E04;
extern u8 D_800BE9B4;

typedef struct Func1514DE94Effect {
    /* 0x00 */ u8 unk_00[0x38];
    /* 0x38 */ s32 unk_38;
} Func1514DE94Effect;

void func_1514DE94(s32 arg0) {
    void *effect;

    func_15160CDC(arg0, 0xC, D_800A58AC, D_800A58B8, D_800A5E04,
                  2, 0x12C, 0xFF, 0xFF, 0xFF, 0xFF, 0, 1, 1, 0xFF, 1);
    effect = func_15083568((void *)arg0, 0x3C, 0x3F800000, 0);
    if (D_800BE9B4 == 0) {
        ((Func1514DE94Effect *)effect)->unk_38 = 0x960;
    }
    effect = func_15160A58((void *)arg0, 0, D_800A58C4, 2, 0x12C,
                           0xB, 0xFF, 0xFF, 0xFF, 2, 0, -1, 0, 0,
                           0xFF, 1);
    func_1514EC1C((s32)effect, arg0, 0x19);
}
/* Call context: func_15083FB0: unique active project prototype */

typedef struct Func1514DFD0Arg0 {
    /* 0x000 */ u8 unk_00[0x65];
    /* 0x065 */ s8 unk_65;
    /* 0x066 */ u8 unk_66[0x9B];
    /* 0x101 */ u8 unk_101;
} Func1514DFD0Arg0;

void func_1514DFD0(void *arg0) {
    ((Func1514DFD0Arg0 *)arg0)->unk_65 = (s8) (func_15083FB0(9U) + 1);
    ((Func1514DFD0Arg0 *)arg0)->unk_101 = (u8) (((Func1514DFD0Arg0 *)arg0)->unk_101 | 0x34);
}
extern f32 D_800A5E08;
extern f32 D_800A5E0C;

typedef struct Func1514E00CArg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func1514E00CArg0;

void func_1514E00C(void *arg0) {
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
    setup.spC4 = D_800A5E08;
    setup.sp49 = ((Func1514E00CArg0 *)arg0)->unk_3B;
    setup.sp2C = 35.0f;
    setup.sp30 = 27.0f;
    setup.sp38 = 35.0f;
    setup.sp3C = 27.0f;
    setup.sp44 = arg0;
    setup.sp48 = 6;
    setup.spF8 = 0;
    setup.spF9 = 0;
    setup.spFA = 0;
    setup.spFB = 0;
    setup.sp4A = -1;
    setup.sp34 = 59.0f;
    setup.sp40 = D_800A5E0C;
    setup.spEC = 1.0f;
    func_1514EC1C(func_15189FF0(&setup.sp4C, &setup.spA4, &setup.sp2C, 2, 0U, 0U, 0U), (s32) arg0, 6);
    func_151D74B0(arg0, 5, -1, 0xFF, 1);
}

extern f32 D_800A5E10;
extern f32 D_800A5E14;

typedef struct Func1514E194Arg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func1514E194Arg0;

void func_1514E194(void *arg0) {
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
    setup.spC4 = D_800A5E10;
    setup.sp49 = ((Func1514E194Arg0 *)arg0)->unk_3B;
    setup.sp2C = 35.0f;
    setup.sp30 = 27.0f;
    setup.sp38 = 35.0f;
    setup.sp3C = 27.0f;
    setup.sp44 = arg0;
    setup.sp48 = 6;
    setup.spF8 = 0;
    setup.spF9 = 0;
    setup.spFA = 0;
    setup.spFB = 0;
    setup.sp4A = -1;
    setup.sp34 = 59.0f;
    setup.sp40 = D_800A5E14;
    setup.spEC = 1.0f;
    func_1514EC1C(func_15189FF0(&setup.sp4C, &setup.spA4, &setup.sp2C, 2, 0U, 0U, 0U), (s32) arg0, 6);
    func_151D74B0(arg0, 5, -1, 0xFF, 1);
}

extern f32 D_800A5E18;
extern f32 D_800A5E1C;

typedef struct Func1514E31CArg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func1514E31CArg0;

void func_1514E31C(void *arg0) {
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
    setup.spEC = D_800A5E18;
    setup.spF4 = D_800A5E1C;
    setup.sp79 = ((Func1514E31CArg0 *)arg0)->unk_3B;
    setup.sp5C = 0.0f;
    setup.sp60 = 0.0f;
    setup.sp68 = 0.0f;
    setup.sp6C = 0.0f;
    setup.sp74 = arg0;
    setup.sp78 = 0xC;
    setup.sp128 = 0;
    setup.sp129 = 0;
    setup.sp12A = 0;
    setup.sp12B = 0;
    setup.sp7A = 2;
    setup.sp64 = 100.0f;
    setup.sp70 = 600.0f;
    setup.sp11C = 1.0f;
    func_1514EC1C(func_15189FF0(&setup.sp7C, &setup.spD4, &setup.sp5C, 2, 3U, 0U, 0U), (s32) arg0, 7);
    {
        f32 effect_position[3];

        effect_position[0] = 0.0f;
        effect_position[1] = 0.0f;
        effect_position[2] = 150.0f;
        func_15160A58(arg0, 0xC, effect_position, 2, 0x12C, 0x28, 0xFF, 0xB5, 0, 0xFF, 0, 2, 0, 0, 0xFF, 1);
    }
}

void *func_1518D1C0(s32, s16, s16, u8, u8, s32, void *);

void func_1514E508(s32 arg0) {
    s32 temp_v1;

    func_1514EC1C((s32) func_1518D1C0(arg0, 5, 0, 1, 0xFF, 1, D_800A58D0), arg0, 0xD);
    temp_v1 = arg0 + 0x14;
    func_1514EC1C((s32) func_1515D5F8(-0x8000, temp_v1 >> 0x10, temp_v1 & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), arg0, 0x18);
}


void *func_1518D1C0(s32, s16, s16, u8, u8, s32, void *);

void func_1514E5B8(s32 arg0) {
    s32 temp_v1;

    func_1514EC1C((s32) func_1518D1C0(arg0, 5, 0, 1, 0xFF, 1, D_800A58E4), arg0, 0xD);
    temp_v1 = arg0 + 0x14;
    func_1514EC1C((s32) func_1515D5F8(-0x8000, temp_v1 >> 0x10, temp_v1 & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), arg0, 0x18);
}


void *func_1518D1C0(s32, s16, s16, u8, u8, s32, void *);

void func_1514E668(s32 arg0) {
    s32 temp_v1;

    func_1514EC1C((s32) func_1518D1C0(arg0, 5, 0, 1, 0xFF, 1, D_800A58F8), arg0, 0xD);
    temp_v1 = arg0 + 0x14;
    func_1514EC1C((s32) func_1515D5F8(-0x8000, temp_v1 >> 0x10, temp_v1 & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), arg0, 0x18);
}


void *func_1518D1C0(s32, s16, s16, u8, u8, s32, void *);

void func_1514E718(s32 arg0) {
    s32 temp_v1;

    func_1514EC1C((s32) func_1518D1C0(arg0, 5, 0, 1, 0xFF, 1, D_800A590C), arg0, 0xE);
    temp_v1 = arg0 + 0x14;
    func_1514EC1C((s32) func_1515D5F8(-0x8000, temp_v1 >> 0x10, temp_v1 & 0xFFFF, 5, 0xFF, 0xFF, 0xFF, 0xFF, 0, 0U), arg0, 0x18);
}


void *func_1518D1C0(s32, s16, s16, u8, u8, s32, void *);
extern u8 D_800A5920;

void func_1514E7C8(s32 arg0) {
    void *temp_v0;

    temp_v0 = func_1518D1C0(arg0, 7, 0, 1, 0xFF, 1, &D_800A5920);
    func_1514EC1C((s32)temp_v0, arg0, 0xF);
}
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
typedef struct Func1514E89CArg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
} Func1514E89CArg0;

s32 func_1514E89C(void *arg0, s32 arg1, s32 arg2) {
    s32 temp_v0;

    switch (arg1) {
    case 0:
        temp_v0 = ((Func1514E89CArg0 *)arg0)->unk_10;
        if (temp_v0 & 1) {
            ((Func1514E89CArg0 *)arg0)->unk_10 = temp_v0 & ~1;
        } else {
            ((Func1514E89CArg0 *)arg0)->unk_10 = temp_v0 | 1;
        }
        break;
    case 2:
        ((Func1514E89CArg0 *)arg0)->unk_10 &= ~1;
        break;
    case 1:
        ((Func1514E89CArg0 *)arg0)->unk_10 |= 1;
        break;
    default:
        return 0;
    }
    return 1;
}
s32 func_1514E89C(void *, s32, s32);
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

typedef struct Func1514EA1CArg0 {
    /* 0x00 */ u8 unk_00[0x22];
    /* 0x22 */ u8 unk_22;
} Func1514EA1CArg0;

s32 func_1514EA1C(void *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 3:
            if (((Func1514EA1CArg0 *)arg0)->unk_22 == 2) {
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
            if (((Func1514EA1CArg0 *)arg0)->unk_22 == 2) {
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
            if (((Func1514EA1CArg0 *)arg0)->unk_22 == 2) {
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
            return func_1514E89C(arg0, arg1, arg2);
    }
    return 1;
}
void func_1514EB6C(void *arg0, s32 arg1, s32 arg2) {
    func_1514E89C(arg0, arg1, arg2);
}
s32 func_1514EB8C(s32 arg0, s32 arg1, s32 arg2) {
    return 1;
}
typedef struct {
    u8 pad0[0x10];
    void *owner;
    void *field_14;
    void *field_18;
    s16 id;
    u8 pad1E[2];
} Game179F30Effect;

Game179F30Effect *func_1514EBA4(void *arg0, s16 arg1, s32 arg2) {
    Game179F30Effect *effect;

    effect = func_15167A68(0x24, 1, arg2 + sizeof(Game179F30Effect), 1, 0xFF, 1);
    if (effect == 0) {
        return 0;
    }
    effect->owner = arg0;
    effect->field_14 = 0;
    effect->field_18 = 0;
    effect->id = arg1;
    return effect;
}
typedef struct Func1514EC1CArg1 {
    /* 0x000 */ u8 unk_00[0x2F4];
    /* 0x2F4 */ Game179F30Effect *unk_2F4;
} Func1514EC1CArg1;

typedef struct Func1514EC1CVarT0Field14 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
} Func1514EC1CVarT0Field14;

s32 func_1514EC1C(s32 arg0, s32 arg1, s16 arg2) {
    Game179F30Effect *var_t0;
    s16 temp_v0_2;

    var_t0 = 0;
    if (arg0 != 0) {
        var_t0 = func_1514EBA4((void *)arg0, arg2, 0);
        if (var_t0 != 0) {
            var_t0->field_14 = ((Func1514EC1CArg1 *)arg1)->unk_2F4;
            ((Func1514EC1CArg1 *)arg1)->unk_2F4 = var_t0;
            var_t0->field_18 = 0;
            if (var_t0->field_14 != 0) {
                ((Func1514EC1CVarT0Field14 *)var_t0->field_14)->unk_18 = var_t0;
            }
        } else {
            temp_v0_2 = D_8008ABE8[arg2]->dispatch_id;
            if (temp_v0_2 != -1) {
                D_8008AB58[temp_v0_2](arg0);
            } else {
                func_1516972C((void *)arg0);
            }
        }
    }
    return (s32)var_t0;
}
typedef struct Func1514ECE0VarV0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ u8 unk_18[0x4];
    /* 0x1C */ s16 unk_1C;
} Func1514ECE0VarV0;

s32 func_1514ECE0(void *arg0, s16 arg1, void **arg2) {
    s32 var_v1;
    void *var_v0;
    void *next;

    var_v1 = 0;
    var_v0 = arg0;
    while ((var_v0 != 0) && (var_v1 == 0)) {
        next = ((Func1514ECE0VarV0 *)var_v0)->unk_14;
        if (arg1 == ((Func1514ECE0VarV0 *)var_v0)->unk_1C) {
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
typedef struct Func1514ED3CVarV0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ void *unk_10;
    /* 0x14 */ void *unk_14;
} Func1514ED3CVarV0;

s32 func_1514ED3C(void *arg0, void *arg1, void **arg2) {
    s32 var_v1;
    void *var_v0;
    void *next;

    var_v1 = 0;
    var_v0 = arg0;
    while ((var_v0 != 0) && (var_v1 == 0)) {
        next = ((Func1514ED3CVarV0 *)var_v0)->unk_14;
        if (arg1 == ((Func1514ED3CVarV0 *)var_v0)->unk_10) {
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
typedef struct Func1514ED8CArg0 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 unk_10;
    /* 0x14 */ void *unk_14;
    /* 0x18 */ void *unk_18;
} Func1514ED8CArg0;

typedef struct Func1514ED8CArg1 {
    /* 0x000 */ u8 unk_00[0x2F4];
    /* 0x2F4 */ void *unk_2F4;
} Func1514ED8CArg1;

typedef struct Func1514ED8CTempV0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
} Func1514ED8CTempV0;

typedef struct Func1514ED8CTempV02 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
} Func1514ED8CTempV02;

s32 func_1514ED8C(void *arg0, void *arg1) {
    s32 sp1C;
    void *temp_v0;
    void *temp_v0_2;

    if (arg0 == ((Func1514ED8CArg1 *)arg1)->unk_2F4) {
        ((Func1514ED8CArg1 *)arg1)->unk_2F4 = (void *) ((Func1514ED8CArg0 *)arg0)->unk_14;
    }
    temp_v0 = ((Func1514ED8CArg0 *)arg0)->unk_14;
    if (temp_v0 != 0) {
        ((Func1514ED8CTempV0 *)temp_v0)->unk_18 = (void *) ((Func1514ED8CArg0 *)arg0)->unk_18;
    }
    temp_v0_2 = ((Func1514ED8CArg0 *)arg0)->unk_18;
    if (temp_v0_2 != 0) {
        ((Func1514ED8CTempV02 *)temp_v0_2)->unk_14 = (void *) ((Func1514ED8CArg0 *)arg0)->unk_14;
    }
    sp1C = ((Func1514ED8CArg0 *)arg0)->unk_10;
    func_1516972C(arg0);
    return sp1C;
}
/* Call context: func_1514ED8C: unique active project prototype */

typedef struct Func1514EDF0Arg1 {
    /* 0x000 */ u8 unk_00[0x2F4];
    /* 0x2F4 */ void *unk_2F4;
} Func1514EDF0Arg1;

typedef struct Func1514EDF0Sp34 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
} Func1514EDF0Sp34;

void func_1514EDF0(void *arg0, void *arg1) {
    s32 temp_v0;
    void *var_s1;

    var_s1 = ((Func1514EDF0Arg1 *)arg1)->unk_2F4;
    {
        void *sp34 = 0;
        u8 loop_flag;
        do {
            temp_v0 = func_1514ED3C(var_s1, arg0, &sp34);
            loop_flag = temp_v0;
            if (temp_v0 != 0) {
                var_s1 = ((Func1514EDF0Sp34 *)sp34)->unk_14;
                func_1514ED8C(sp34, arg1);
            }
        } while (loop_flag != 0);
    }
}
void *func_1515BE50(void *, s32, u8, s32);

void func_1514EE70(u8 *arg0) {
    struct {
        void *field_0;
        u8 field_4;
        u8 field_5;
        s16 field_6;
    } sp20;
    void *temp_v0;

    sp20.field_0 = arg0;
    sp20.field_4 = arg0[0x3B];
    sp20.field_5 = 0;
    sp20.field_6 = 0x12C;
    temp_v0 = func_1515BE50(&sp20, 0, 0xFF, 1);
    func_1514EC1C((s32)temp_v0, (s32)arg0, 0x16);
}
extern Vec3i D_800A5934, D_800A5940, D_800A594C;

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
    Vec3i first;
    Vec3i second;
    void *owner;
    u8 mode;
    u8 ownerId;
    u8 kind;
    u8 pad1F;
} Game179F30EECCAttachment;

typedef struct Func1514EECCArg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func1514EECCArg0;

void func_1514EECC(void *arg0) {
    struct225 *effect;

    effect = func_15160A58(arg0, 1, &D_800A5934, 2, 0x12C, 2, 0xFF, 0, 0, 0xFF, 0, 3, 0, 0, 0xFF, 1);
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
        attachment.ownerId = ((Func1514EECCArg0 *)arg0)->unk_3B;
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
typedef struct {
    u8 pad_0[9];
    u8 field_9;
} Game179F30Mode;

typedef struct {
    u8 pad_0[0x14];
    Game179F30Mode *field_14;
} Game179F30ModeState;

s32 func_1514E89C(void *, s32, s32);

s32 func_1514F130(Game179F30ModeState *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xD:
            arg0->field_14->field_9 = 0;
            break;
        case 0xE:
            arg0->field_14->field_9 = 1;
            break;
        default:
            return func_1514E89C(arg0, arg1, arg2);
    }
    return 1;
}
void func_151BB044(void *);
void func_151BC074(s32);
void func_151BD2F8(void *, s32, s32);
void *func_151B9F00(void *, u8, s32);
extern u8 D_800A5958;
extern u8 D_800A5964;
extern u8 D_800BE616;

void func_1514F194(void *arg0) {
    void *effect;

    func_151D0F60(arg0, 1, 0xFF, 1);
    func_151D0F60(arg0, 2, 0xFF, 1);
    func_151BB044(arg0);
    if (D_800BE616 == 0) {
        func_151BC074((s32)arg0);
    }
    func_151BD2F8(arg0, 0xFF, 1);
    func_151B9F00(arg0, 0xFF, 1);
    func_15160A58(arg0, 1, &D_800A5958, 2,
                   0x12C, 0xC, 0xFF, 0xFF, 0xFF, 2, 0, -1, 0, 0, 0xFF, 1);
    effect = func_15160A58(arg0, 1, &D_800A5964, 2,
                            0x12C, 0xF, 0xFF, 0, 0, 0xFF, 1, -1, 0, 0, 0xFF, 1);
    if (effect != 0) {
        func_1514EC1C((s32)effect, (s32)arg0, 0x19);
    }
}
s32 func_15160CDC(s32, u8, void *, void *, f32, u8, s16, s32, s32, s32, s32, u8, u8, u8, u8, s32);
extern s32 D_800A5970[];
extern s32 D_800A597C[];
extern f32 D_800A5E58;

typedef struct {
    s32 first;
    s32 second;
    s32 third;
} Game179F30Vec3;

void func_1514F308(s32 arg0) {
    Game179F30Vec3 sp54;
    Game179F30Vec3 sp48;

    sp54 = *(Game179F30Vec3 *)D_800A5970;
    sp48 = *(Game179F30Vec3 *)D_800A597C;
    func_15160CDC(arg0, 5, &sp54, &sp48, D_800A5E58, 2, 0x12C, 0xFF,
        0xFF, 0xFF, 0xFF, 1, 0, 0, 0xFF, 1);
}
typedef struct Game179F30F3CCPacket {
    void *actor;
    u8 type;
    u8 pad5[3];
    f32 value;
} Game179F30F3CCPacket;

typedef struct Func1514F3CCTempV0 {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ u8 unk_28[0x4];
} Func1514F3CCTempV0;

typedef struct Func1514F3CCArg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func1514F3CCArg0;

void func_1514F3CC(void *arg0) {
    Game179F30F3CCPacket packet;
    void *temp_v0;

    packet.actor = arg0;
    packet.type = ((Func1514F3CCArg0 *)arg0)->unk_3B;
    packet.value = 0.0f;
    temp_v0 = func_15149130(0x12C, -1, 0x3A, -1, 0, 0x2B, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        func_10022EC0(((Func1514F3CCTempV0 *)temp_v0)->unk_28, &packet, 0xC);
    }
}
extern u8 D_800A5988;

void func_1514F44C(s32 arg0) {
    void *temp_v0;

    temp_v0 = func_1518D1C0(arg0, 5, 0, 1, 0xFF, 1, &D_800A5988);
    func_1514EC1C((s32)temp_v0, arg0, 0xD);
}
void func_1514F4A8(void *arg0) {
    func_151D74B0(arg0, 1, -1, 0xFF, 1);
}
void func_1514F4D8(void *arg0) {
    func_151D74B0(arg0, 2, 1, 0xFF, 1);
}
void func_1514F508(void *arg0) {
    func_151D74B0(arg0, 3, 0, 0xFF, 1);
}
void func_1514F538(void *arg0) {
    func_151D74B0(arg0, 4, -1, 0xFF, 1);
}
void func_150C4120(u8 *, s16, u8, s32);

void func_1514F568(void *arg0) {
    func_150C4120(arg0, -1, 0xFF, 1);
}
void func_1501175C(struct127 *, u8, s32);

void func_1514F590(void *arg0) {
    func_1501175C(arg0, 0xFF, 1);
    func_15011A78(arg0, 0xFF, 1);
}
typedef struct Game179F30Actor {
    u8 pad0[0x3B];
    u8 type;
} Game179F30Actor;

typedef struct Game179F30EffectPacket {
    s32 field_0;
    f32 field_4;
    Game179F30Actor *actor;
    u8 type;
    u8 padD[3];
    f32 field_10;
    s16 field_14;
    s16 field_16;
    u8 field_18;
} Game179F30EffectPacket;

extern f32 D_800A5E5C;
void *func_150C0AC0(Game179F30EffectPacket *, u8, s32);

void func_1514F5CC(Game179F30Actor *arg0) {
    Game179F30EffectPacket packet;

    packet.field_0 = 0;
    packet.actor = arg0;
    packet.field_4 = 0.0f;
    packet.type = arg0->type;
    packet.field_10 = D_800A5E5C;
    packet.field_14 = 0x14;
    packet.field_16 = 0x12C;
    packet.field_18 = 4;
    func_150C0AC0(&packet, 0xFF, 1);
}
