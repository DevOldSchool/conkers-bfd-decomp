#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_981E0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1506E46C
 * - func_15072B44
 * - func_1507490C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct {
    f32 time;
    u8 pad4[3];
    u8 id;
    s32 parameter;
} Game6AD30Event;

typedef struct {
    u8 pad0[8];
    f32 time;
    u8 padC[0x1C];
    s32 token;
} Game6AD30State;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 pad6[0xAE];
    f32 previousTime;
    u8 padB8[0x80];
    u8 index;
    u8 pad139[0x8B];
    Game6AD30Event *events;
    u8 pad1C8[0x108];
    Game6AD30State *state;
} Game6AD30Actor;

typedef void Game6AD30Callback(void);
extern Game6AD30Callback *D_800863FC[];
extern u8 D_80099A30[];
extern u8 D_800C35EA, D_800C365E;
extern s32 D_800D1580, D_800D1880;
extern f32 D_800D1874, D_800D1878;

f32 func_1506AD30(Game6AD30Actor *arg0, f32 arg1, u8 arg2) {
    s32 token;
    u8 id;

    if (arg0->kind == 4) {
        return 0.0f;
    }
    D_800D1878 = 0.0f;
    if (arg1 < arg0->previousTime) {
        arg0->index = 0;
    }
    D_800D1880 = 1;
    while (arg0->events != 0 && arg0->events[arg0->index].time <= arg1 && D_800D1880 != 0) {
        if (arg0->events[arg0->index].time < 900.0f) {
            D_800D1580 = arg0->events[arg0->index].parameter;
            D_800D1874 = *(f32 *)&D_800D1580;
            token = arg0->state->token;
            if (D_800C35EA == 0 || D_800C365E != 0) {
                id = arg0->events[arg0->index].id;
                if (arg2) {
                    s32 i;
                    for (i = 0; arg2; i++) {
                        if (D_80099A30[i] == 0) {
                            id = 0;
                        }
                        if (id == D_80099A30[i]) {
                            break;
                        }
                    }
                }
                if (id != 0) {
                    D_800863FC[id]();
                }
            }
            if (token != arg0->state->token) {
                arg1 = arg0->state->time;
            } else {
                arg0->index++;
            }
        }
    }
    return D_800D1878;
}

/* Call context: func_1505E650: unique active project prototype */
void func_1505E650(u8 *, s32, f32, f32, f32, f32, s32);
extern u8 * D_800D154C;
void func_15060A9C();
extern f32 D_80099D50;
extern f32 D_80099C3C;
void func_1506B634(s32 arg0);

void func_1506AF74(void) {
    s32 var_v1;

    var_v1 = *(u8 *)((u8 *)D_800D154C + 0x100);
    if (var_v1 & 8) {
        *(u8 *)((u8 *)D_800D154C + 0x100) = (u8) (var_v1 | 4);
        var_v1 = *(u8 *)((u8 *)D_800D154C + 0x100);
    }
    *(u8 *)((u8 *)D_800D154C + 0x100) = (u8) (var_v1 & 0xF7);
    func_1505E650(D_800D154C, 0x38, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
extern u8 *D_800D154C;
extern s32 D_800CC2D0;
void func_1507D4F8(s32 arg0);
extern void func_1505E650(u8 *arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);

void func_1506AFE0(void) {
    func_1505E650(D_800D154C, 0x48, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
/* Call context: func_1505E650: unique active project prototype */

void func_1506B020(void) {
    *(s8 *)((u8 *)D_800D154C + 0x1CB) = 1;
    func_1505E650(D_800D154C, 0x39, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
void func_1506B070(void) {

}
/* Call context: func_1506B100: unique active project prototype */
void func_1506B100(s32, f32, f32);
extern f32 D_80099C34;

void func_1506B078(void) {
    f32 temp_fv0;
    f32 var_fv0;

    temp_fv0 = (*(f32 *)((u8 *)D_800D154C + 0x18) - (*(f32 *)((u8 *)D_800D154C + 0x118) - 150.0f)) * D_80099C34;
    if (temp_fv0 < 0.0f) {
        temp_fv0 = 1.0f;
    } else {
        temp_fv0 += 1.0f;
    }
    func_1506B100(0xD1, temp_fv0, 4.0f);
}
void func_1506B100(s32 arg0, f32 arg1, f32 arg2) {
    func_1505E650(D_800D154C, (s32)(u16)arg0, arg1, arg2, 0.0f, 0.0f, 0);
}
/* Call context: func_1505E650: unique active project prototype */

void func_1506B14C(void) {
    func_1505E650(D_800D154C, (*(u16 *)((u8 *)D_800D154C + 0x84) + 1) & 0xFFFF, *(f32 *)((u8 *)D_800D154C + 0x4C), 3.0f, 0.0f, 0.0f, 0);
}
/* Call context: func_1505E650: unique active project prototype */

void func_1506B198(void) {
    func_1505E650(D_800D154C, (*(u16 *)((u8 *)D_800D154C + 0x84) + 1) & 0xFFFF, *(f32 *)((u8 *)D_800D154C + 0x4C), 3.0f, 0.0f, 0.0f, 1);
}
void func_1506B1E8(void) {
    func_1505E650(D_800D154C, 0x3C, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void func_1506B228(void) {
    func_1505E650(D_800D154C, 0x54, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
/* Call context: func_1505E650: unique active project prototype */

void func_1506B268(void) {
    *(s8 *)((u8 *)D_800D154C + 0x83) = 0;
    *(s8 *)((u8 *)D_800D154C + 0x89) = 0;
    func_1505E650(D_800D154C, 0xF, 1.0f, 6.0f, 0.0f, 0.0f, 0);
}
typedef struct Game981E0Rider {
    u8 unk_0[0x2C];
    s32 unk_2C;
    u8 unk_30[0x750];
    f32 unk_780;
} Game981E0Rider;

typedef struct Game981E0ActorRecord {
    s32 field_0;
    u8 unk_4;
    u8 field_5;
    u8 pad6[0xE];
    f32 field_14;
    f32 field_18;
    f32 field_1C;
    f32 field_20;
    f32 field_24;
    u8 pad28[0x13];
    u8 field_3B;
    f32 field_3C;
    u8 pad40[0x25];
    u8 field_65;
    u8 field_66;
    u8 pad67[0x9];
    u8 field_70;
    u8 pad71[0x3];
    u8 unk_74;
    u8 pad75;
    s16 field_76;
    u8 pad78[0x2];
    u16 field_7A;
    u8 pad7C[0x7];
    u8 field_83;
    u8 pad84[0x44];
    f32 field_C8;
    u8 padCC[0xA];
    s16 unk_D6;
    u8 unk_D8[0x4];
    f32 field_DC;
    f32 field_E0;
    s16 field_E4;
    s16 field_E6;
    u8 padE8[0x4];
    f32 field_EC;
    f32 field_F0;
    u8 padF4[0x4];
    s32 field_F8;
    u8 padFC[0x29];
    u8 field_125;
    u8 pad126[0x12];
    u8 field_138;
    u8 pad139[0x13];
    f32 field_14C;
    f32 field_150;
    u8 pad154[0x78];
    f32 field_1CC;
    u8 pad1D0[0x1];
    s8 unk_1D1;
    u8 unk_1D2[0x2];
    f32 (*field_1D4)[4][4];
    u8 pad1D8[0x25];
    u8 field_1FD;
    u8 pad1FE[0x1A];
    s32 field_218;
    s16 field_21C;
    u8 pad21E[0x14];
    u8 field_232;
    u8 pad233[0x11];
    s16 field_244;
    u8 pad246[0x2E];
    u8 field_274;
    u8 pad275[0x3];
    s16 field_278;
    u8 pad27A[0x56];
    struct197 *field_2D0;
    u8 pad2D4[0x2D];
    u8 field_301;
    u8 pad302[0x2];
    void *field_304[4];
    void *field_314;
    struct Game981E0Rider *unk_318;
    struct Game981E0NestedState *unk_31C;
    u8 unk_320[0xC];
} Game981E0ActorRecord;

void *func_150721E8(void *);

void func_1506B2BC(void) {
    Game981E0ActorRecord *temp_v0;
    Game981E0ActorRecord *base;
    s32 index;

    temp_v0 = func_150721E8(D_800D154C);
    if (temp_v0 != 0) {
        base = (Game981E0ActorRecord *)&D_800CC2D0;
        index = (temp_v0 - base) + 1;
        if (index == base->field_274) {
            ((Game981E0ActorRecord *)D_800D154C)->field_218 = 0;
            ((Game981E0ActorRecord *)D_800D154C)->field_232 = 4;
        }
    }
}
void func_1506B328(void) {
    func_1505E650(D_800D154C, 0x3E, 1.0f, 5.0f, 0.0f, 0.0f, 0);
}
void func_1506B368(void) {

}
void func_1506B370(void) {
    func_1507D4F8((D_800D154C - (u8 *)&D_800CC2D0) / 0x32C);
    return;
}
void func_1506B3B0(void) {
}
/* Call context: func_1505A630: unique active declaration in the allowed source */
s32 func_1505A630(f32, f32, s32);
extern u8 D_80099A3C;
extern u8 D_80099A3E;
extern u8 D_80099A43;

void func_1506B3B8(void) {
    s32 heading;
    s16 diff;
    u8 index;
    u8 angle;

    index = 0;
    heading = func_1505A630(((Game981E0ActorRecord *)&D_800CC2D0)->field_14 - ((Game981E0ActorRecord *)D_800D154C)->field_14, ((Game981E0ActorRecord *)D_800D154C)->field_1C - ((Game981E0ActorRecord *)&D_800CC2D0)->field_1C, 0);
    diff = ((Game981E0ActorRecord *)D_800D154C)->field_7A + (((Game981E0ActorRecord *)D_800D154C)->field_1FD << 8) - heading;
    angle = diff >> 8;
    if (angle & 0x80) {
        angle = -angle;
    }
    if (angle < D_80099A3C) {
        index = 1;
    } else {
        if (D_80099A43 < angle) {
            index = 5;
        } else if (D_80099A3E < angle) {
            index = 2;
        }
        if (diff < 0) {
            index += 4;
        } else {
            index += 3;
        }
    }
    ((Game981E0ActorRecord *)D_800D154C)->field_138 = 0;
    ((Game981E0ActorRecord *)D_800D154C)->field_244 = D_80099A30[index + 12];
    ((Game981E0ActorRecord *)D_800D154C)->field_21C = 20000;
}

void func_1506B4EC(void) {
    func_1506B3B8();
}
extern s32 D_800D1580;
void func_15141A7C(u8 *arg0, s32 arg1);
void func_1507C8E0();
void func_1507F640(void);
void func_1512D748(void *arg0, s32 arg1, s32 arg2);

void func_1506B50C(void) {
    *(s16 *)(D_800D154C + 0x21C) = 0;
}
void func_1507CD64(void *, s32);

void func_1506B520(void) {
    f32 var_a2;
    f32 var_a3;
    s32 var_v0;
    void *temp_v0;

    var_a2 = 1.5f;
    var_a3 = 3.0f;
    if (*(u8 *)((u8 *)D_800D154C + 0x1CA) != 0) {
        temp_v0 = *(void **)((u8 *)D_800D154C + 0x31C);
        if ((temp_v0 != 0) && (*(u8 *)((u8 *)temp_v0 + 0x78) == 0x25)) {
            var_v0 = 0x1AB;
        } else {
            var_v0 = 0xF0;
        }
        func_1505E650(D_800D154C, var_v0 & 0xFFFF, var_a2, var_a3, 0.0f, 0.0f, 0);
        return;
    }
    func_1507CD64(D_800D154C, 1);
}
void func_1506B5A4(void) {
}
void func_1506B5AC(void) {
}
void func_1506B5B4(void) {
    D_800D154C[0x1CB] = 1;
}
void func_1506B5CC(void) {
    D_800D154C[0x1CB] = 1;
}
void func_1506160C(u8 *, u8, u8, u8, u8);

void func_1506B5E4(void) {
    func_1506160C(D_800D154C, 2, 7, 8, 0U);
    *(f32 *)(D_800D154C + 0x4C) = 0.0f;
    *(f32 *)(*(u8 **)(D_800D154C + 0x2D0) + 0x10) = 0.0f;
}
void func_1506E8D8(void);
extern s32 D_800BE9F0;
extern u8 D_80099AB4[];
extern u8 D_80099ABC[];
extern f32 D_80099C38;

void func_1506B634(s32 arg0) {
    u8 var_a0;
    u32 temp_hi;
    u8 *temp_a1;

    temp_hi = (u32)func_150ADA20() % (u8)arg0;
    var_a0 = temp_hi;
    temp_a1 = *(u8 **)(D_800D154C + 0x31C);
    if (temp_a1[0x16] != 0) {
        if ((D_800BE9F0 == 0x29) && ((temp_hi & 0xFF) == 7)) {
            var_a0 = 0;
        }
        *(s16 *)(temp_a1 + 0xE) = D_80099ABC[var_a0];
    } else {
        *(s16 *)(temp_a1 + 0xE) = D_80099AB4[temp_hi & 0xFF];
    }
    if (*(u16 *)(*(u8 **)(D_800D154C + 0x31C) + 0xE) == 0xA7) {
        D_800D1580 = 0xFF020144;
        *(s8 *)(*(u8 **)(D_800D154C + 0x31C) + 0xC) =
            (func_150ADA20() % 3U) + 2;
        func_1506E8D8();
        *(f32 *)(D_800D154C + 0x3C) *= D_80099C38;
    }
}
void func_1506B740(void) {
    u8 var_a1;
    s32 temp_a0;
    u8 *temp_v0;

    /* Redundant after u8 conversion, but keeps IDO's move/ANDI/move sequence. */
    var_a1 = func_150ADA20() & 0xFFFF;
    /* Keep this expression shape: a named 0x118 local reverses the FP compare
     * operands in IDO. */
    if (((*(f32 *)((u8 *)D_800D154C + 0x118)) != D_80099C3C) &&
        (*(f32 *)((u8 *)D_800D154C + 0x18) < (*(f32 *)((u8 *)D_800D154C + 0x118)))) {
        *(s16 *)(*(u8 **)((u8 *)D_800D154C + 0x31C) + 0xE) = 0x2D0;
        return;
    }
    if (*(u16 *)((u8 *)D_800D154C + 0x84) == 0xA7) {
        temp_v0 = *(u8 **)((u8 *)D_800D154C + 0x31C);
        var_a1 = 0xFF;
        temp_a0 = temp_v0[0xC];
        if (temp_a0 == 0) {
            var_a1 = 0;
        } else {
            temp_v0[0xC] = temp_a0 - 1;
        }
    }
    if (var_a1 < 0x80) {
        func_1506B634(8);
    }
}
void func_1506B634(s32 arg0);

void func_1506B7F4(void) {
    D_800D154C[0x89] = 0;
    D_800D154C[0x83] = 0;
    func_1506B634(2);
}
void func_1506B82C(void) {
    *(u8 *)(D_800D154C + 0x89) = 0;
    *(u8 *)(D_800D154C + 0x83) = 0;
    func_1507F640();
}
void func_1506B100(s32 arg0, f32 arg1, f32 arg2);

void func_1506B860(void) {
    func_1506B100(0xB5, 0.63f, 5.0f);
}
void func_1506B88C(void) {
    func_1506B100(0xB6, 1.0f, 4.0f);
}
void func_1506B8B4(void) {
    *(u8 *)(*(u8 **)(D_800D154C + 0x31C) + 0x78) = 0;
    *(u8 *)(D_800D154C + 0x89) = 0;
    *(u8 *)(D_800D154C + 0x83) = 0;
    func_1507F640();
}
void func_1506B8F4(void) {
    func_1506B100(0xDE, 0.75f, 4.0f);
}
void func_1506B91C(void) {
    func_1506B100(0xBF, 1.0f, 4.0f);
}
/* Call context: func_1506B100: unique active project prototype */

void func_1506B944(void) {
    *(s8 *)((u8 *)D_800D154C + 0x89) = 0;
    *(s8 *)((u8 *)D_800D154C + 0x83) = 0;
    func_1506B100(0xC5, 1.0f, 4.0f);
}
void func_1506B984(void) {
    func_1506B100(0xAF, 1.0f, 4.0f);
}
void func_1506B9AC(void) {
    *(s16 *)(D_800D154C + 0x244) = 0;
}
extern u16 D_800BE720[];
extern u8 D_800C3E78;
extern u8 D_800D1940;
extern u8 D_800D2E60[];

void func_1506B9C0(void) {
    u16 *temp_v0;
    u8 *temp_v1;
    u8 *temp_a0;
    s32 temp_d1940;

    temp_v0 = &D_800BE720[D_800C3E78];
    *temp_v0 |= 0x4000;
    temp_a0 = *(u8 **)((u8 *)D_800D154C + 0x31C);
    if (temp_a0 != 0) {
        *(s8 *)((u8 *)temp_a0 + 0x78) = 0;
        temp_v1 = D_800D2E60;
        temp_d1940 = D_800D1940;
        temp_v1 += temp_d1940 >> 3;
        *temp_v1 |= 1 << (temp_d1940 & 7);
    }
    func_1507F640();
}
void func_10010154(s32, u8 *, u32, s32, s32);
void func_100109D0(s32);

void func_1506BA4C(s32 arg0, s32 arg1) {
    if (D_800D1580 == 0) {
        func_100109D0((s32) D_800D154C);
        return;
    }
    if (*(s32 *)((u8 *)D_800D154C + 0x318) == 0) {
        func_10010154(D_800D1580 & 0xFFFF, D_800D154C, 0x6D60, (s32) (s16) arg0, arg1);
        return;
    }
    func_10010154(D_800D1580 & 0xFFFF, D_800D154C, 0x5DC0, 0x1F4, 0x9C4);
}
void func_10010A3C(s32);
s32 func_10010344(s32, u8 *, u32, s16, s32);

void func_1506BAD8(s32 arg0, s32 arg1) {
    if (D_800D1580 == 0) {
        func_10010A3C((s32) D_800D154C);
        return;
    }
    if (*(s32 *)((u8 *)D_800D154C + 0x318) == 0) {
        func_10010344(D_800D1580 & 0xFFFF, D_800D154C, 0x6D60U, (s16) arg0, arg1);
        return;
    }
    func_10010344(D_800D1580 & 0xFFFF, D_800D154C, 0x5DC0U, 0x1F4, 0x9C4);
}
extern u16 D_800D1582;
extern void func_10012718(u16 arg0, u8 *arg1, s32 arg2, s16 arg3, s32 arg4);
void func_1506BB64(s32 arg0, s32 arg1) {
    func_10012718(D_800D1582, D_800D154C, 0x6D60, (s16) arg0, arg1);
}
/* Call context: func_10010154: unique active project prototype */
void func_10010154(s32, u8 *, u32, s32, s32);
void func_1506BBA8(s32, s32);

void func_1506BBA8(s32 arg0, s32 arg1) {
    u8 *sp24;

    sp24 = D_800D154C;
    if (*(s32 *)(sp24 + 0x318) == 0) {
        func_10010154((s32) D_800D1582, sp24, 0x36B0, (s32) (s16) arg0, arg1);
        return;
    }
    func_10010154((s32) D_800D1582, sp24, 0x2EE0, 0x1F4, 0x9C4);
}
/* Call context: func_10010344: unique active project prototype */
s32 func_10010344(s32, u8 *, u32, s16, s32);
extern u16 D_800D1582;

void func_1506BC24(s32 arg0, s32 arg1) {
    u8 *sp24;

    sp24 = D_800D154C;
    if (*(s32 *)(sp24 + 0x318) == 0) {
        func_10010344((s32) D_800D1582, sp24, 0x36B0U, (s16) arg0, arg1);
        return;
    }
    func_10010344((s32) D_800D1582, sp24, 0x2EE0U, 0x1F4, 0x9C4);
}
void func_1506BCA0(void) {
    *(f32 *)((u8 *)D_800D154C + 0x20) = (f32) D_800D1580;
}
s32 func_151EF610(u8 **);                           /* extern */

void func_1506BCC8(void) {
    f32 temp_fv0_2;
    u8 *temp_v1;

    temp_v1 = D_800D154C;
    if (*(s32 *)((u8 *)temp_v1 + 0) == 0x16) {
        if (*(f32 *)((u8 *)temp_v1 + 0x180) == *(f32 *)((u8 *)temp_v1 + 0x18)) {
            *(f32 *)((u8 *)D_800D154C + 0x20) = (f32) ((func_151EF610(&D_800D154C) % 8) + D_800D1580);
            temp_v1 = D_800D154C;
            if (0.0f != *(f32 *)(temp_v1 + 0x3C)) {
                *(f32 *)(temp_v1 + 0x20) *= *(f32 *)(temp_v1 + 0x3C) / 40.0f;
            } else {
                *(f32 *)(temp_v1 + 0x20) = 0.0f;
            }
        }
    } else {
        temp_fv0_2 = *(f32 *)((u8 *)temp_v1 + 0x18) - *(f32 *)((u8 *)temp_v1 + 0x180);
        if ((temp_fv0_2 > -5.0f) && (temp_fv0_2 < 5.0f)) {
            *(f32 *)(temp_v1 + 0x20) = (f32) D_800D1580;
        }
    }
}
extern f32 D_80099C40;

void func_1506BDE8(void) {
    if (*(f32 *)((u8 *)D_800D154C + 0x18) < D_80099C40) {
        *(f32 *)((u8 *)D_800D154C + 0x20) = (f32) D_800D1580;
    }
}
void func_1506BE2C(void) {
    *(f32 *)((u8 *)D_800D154C + 0x24) = (f32) D_800D1580;
}
extern f32 D_80099C44;

void func_1506BE54(void) {
    *(f32 *)((u8 *)D_800D154C + 0x24) = (f32) ((f32) D_800D1580 * D_80099C44);
}
void func_1506BE84(void) {
    D_800D154C[0x89] = 0;
}
void func_1506BE98(void) {
    *(f32 *)((u8 *)D_800D154C + 0xC0) = (f32) D_800D1580;
}
void func_1506BEC0(void) {
    D_800D154C[0x89] = (s8)D_800D1580;
}
void func_1506BEDC(void) {
    *(s8 *)((u8 *)D_800D154C + 0xD0) = (s8) D_800D1580;
    *(f32 *)((u8 *)D_800D154C + 0x114) = (f32) ((s32) D_800D1580 >> 8);
}
extern void func_1506BF5C(void);

void func_1506BF1C(void) {
    if (*(f32 *)(D_800D154C + 0x118) <= *(f32 *)(D_800D154C + 0x18)) {
        func_1506BF5C();
    }
}
s32 func_1000F568(s32, s32);
extern s32 D_800D187C;
extern s32 D_80082FA0;
void func_10010630(u16, void *, u32, s32, s32);
s32 func_10011EB8(s32, u16 *, s32);
s32 func_1001147C(u16);
s32 func_1510F8CC(s32);
extern u8 *D_80086CAC[], *D_800D1C90[];
extern f32 D_80099C48;

typedef struct Game981E0SoundDef {
    u8 unk_0[4];
    u8 unk_4;
    u8 unk_5;
} Game981E0SoundDef;

#define SOUND_ACTOR ((struct127 *)D_800D154C)

/* Quietest fraction of the full volume, reached at zero speed. */
#define SOUND_MIN_SCALE 0.5f

void func_1506BF5C(void) {
    s32 sound;
    s32 type;
    u16 volume;
    f32 speed;
    f32 limit;
    u32 requestedKind;
    s32 material;
    s32 kind;
    Game981E0SoundDef *definition;

    sound = D_800D1580 & 0x7FF;
    type = SOUND_ACTOR->id;
    definition = (Game981E0SoundDef *)D_800D1C90[type];
    requestedKind = (u32)D_800D1580 >> 24;
    kind = (definition->unk_4 != 0) ? *D_80086CAC[definition->unk_5] : type;
    D_800D187C = 0;
    switch (D_800D1580 & 0xC000) {
    case 0x4000:
        if (kind != requestedKind) {
            return;
        }
        break;
    case 0x8000:
        if (kind == requestedKind) {
            return;
        }
        break;
    }
    if (D_800D1580 & 0x10000) {
        D_800D187C = D_800D1580 + 1;
        return;
    }
    volume = 32000;
    switch (D_800D1580 & 0x3800) {
    case 0x2000:
        if (D_80082FA0 >= 2) {
            return;
        }
        material = func_1510F8CC(SOUND_ACTOR->unk184);
        if (material == 12 && SOUND_ACTOR->unkCC > -17.0f) {
            sound = func_1000F568(156, 2);
        } else if (D_80099C48 != SOUND_ACTOR->unk118 && SOUND_ACTOR->y_position <= SOUND_ACTOR->unk118) {
            sound = func_10011EB8(8, NULL, sound);
            material = 8;
        } else {
            sound = func_10011EB8(material, &volume, sound);
        }
        if (sound == 0) {
            return;
        }
        if (SOUND_ACTOR->unk31C != NULL) {
            speed = *(f32 *)SOUND_ACTOR->unk31C;
        } else {
            speed = SOUND_ACTOR->y_velocity;
        }
        if (material == 12) {
            limit = 10.0f;
        } else {
            limit = 30.0f;
        }
        if (limit < speed) {
            speed = limit;
        }
        if (speed < 0.0f) {
            speed = 0.0f;
        }
        // RULE-EXCEPTION: in-place update, speed holds the scale factor (mul.s $fv0,$fv0,$ft1 at 0x1506C1B4 and add.s $fv0,$fv0,$ft0 at 0x1506C1C8 write its register); one expression scores 130, a factor local 301
        // RULE-EXCEPTION: constant spelling, the reference materialises 0.5 twice (mtc1 $at,$ft5 at 0x1506C18C, mtc1 $at,$ft0 at 0x1506C1BC); 0.5f in both places shares one register and scores 2195
        speed *= (1.0f - SOUND_MIN_SCALE) / limit;
        speed += SOUND_MIN_SCALE;
        volume = volume * speed;
        if (material == 8) {
            func_10010630((u16)sound, D_800D154C, volume, 500, 2500);
            return;
        }
        /* fallthrough */
    case 0:
        func_10010154((u16)sound, D_800D154C, volume, 500, 2500);
        return;
    case 0x1000:
        func_10010344((u16)sound, D_800D154C, 32000, 500, 2500);
        return;
    case 0x3800:
        if (func_1001147C(SOUND_ACTOR->unk8E) != sound) {
            func_10010154((u16)sound, D_800D154C, volume, 500, 2500);
            return;
        }
        break;
    case 0x3000:
        func_10010630((u16)sound, D_800D154C, 32000, 500, 2500);
        break;
    }
}


void func_1506C32C(void) {
    s32 selector;
    s32 values[4];

    if (D_800D187C != 0) {
        D_800D187C--;
        values[0] = D_800D187C & 0x7FF;
        values[1] = D_800D1580 & 0x7FF;
        values[2] = (D_800D1580 >> 11) & 0x7FF;
        values[3] = (D_800D1580 >> 22) & 0x7FF;
        if (values[3] != 0) {
            selector = 4;
        } else if (values[2] != 0) {
            selector = 3;
        } else {
            selector = (values[1] != 0) ? 2 : 0;
        }
        if (selector != 0) {
            selector = func_1000F568(values[0], selector) - values[0];
        }
        if (values[selector] != 0) {
            D_800D187C &= 0xFFFEF800;
            D_800D1580 = values[selector] | D_800D187C;
            func_1506BF5C();
        }
    }
}
void func_1506C418(void) {
    func_10010A3C((s32) D_800D154C);
}
void func_1506C43C(void) {
    func_100109D0((s32) D_800D154C);
}
typedef struct Game981E0SpawnActor {
    /* 0x000 */ s32 state;
    /* 0x004 */ u8 unk_4;
    /* 0x005 */ u8 unk_5;
    /* 0x006 */ u8 unk_6[0xE];
    /* 0x014 */ f32 x;
    /* 0x018 */ f32 y;
    /* 0x01C */ f32 z;
    /* 0x020 */ f32 unk_20;
    /* 0x024 */ f32 unk_24;
    /* 0x028 */ f32 unk_28;
    /* 0x02C */ u8 unk_2C[0xF];
    /* 0x03B */ u8 unk_3B;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ u8 unk_44[0x22];
    /* 0x066 */ u8 unk_66;
    /* 0x067 */ u8 unk_67[0xF];
    /* 0x076 */ u16 unk_76;
    /* 0x078 */ u8 unk_78[2];
    /* 0x07A */ u16 unk_7A;
    /* 0x07C */ u8 unk_7C[3];
    /* 0x07F */ u8 unk_7F;
    /* 0x080 */ u8 unk_80;
    /* 0x081 */ u8 unk_81;
    /* 0x082 */ u8 unk_82;
    /* 0x083 */ u8 unk_83;
    /* 0x084 */ u8 unk_84[0x34];
    /* 0x0B8 */ f32 unk_B8;
    /* 0x0BC */ u8 unk_BC[0x14];
    /* 0x0D0 */ u8 unk_D0;
    /* 0x0D1 */ u8 unk_D1[0xB];
    /* 0x0DC */ f32 unk_DC;
    /* 0x0E0 */ f32 unk_E0;
    /* 0x0E4 */ s16 unk_E4;
    /* 0x0E6 */ s16 unk_E6;
    /* 0x0E8 */ u8 unk_E8[4];
    /* 0x0EC */ f32 unk_EC;
    /* 0x0F0 */ f32 unk_F0;
    /* 0x0F4 */ u8 unk_F4[4];
    /* 0x0F8 */ s32 unk_F8;
    /* 0x0FC */ u8 unk_FC[7];
    /* 0x103 */ u8 unk_103;
    /* 0x104 */ u8 unk_104[0x10];
    /* 0x114 */ f32 unk_114;
    /* 0x118 */ u8 unk_118[0xA];
    /* 0x122 */ u8 unk_122;
    /* 0x123 */ u8 unk_123;
    /* 0x124 */ u8 unk_124;
    /* 0x125 */ u8 unk_125;
    /* 0x126 */ u8 unk_126;
    /* 0x127 */ u8 unk_127[0xF];
    /* 0x136 */ u8 unk_136;
    /* 0x137 */ u8 unk_137[0x15];
    /* 0x14C */ f32 unk_14C;
    /* 0x150 */ f32 unk_150;
    /* 0x154 */ u8 unk_154[0xC];
    /* 0x160 */ s16 unk_160;
    /* 0x162 */ u8 unk_162[0x68];
    /* 0x1CA */ u8 unk_1CA;
    /* 0x1CB */ u8 unk_1CB[9];
    /* 0x1D4 */ f32 (*bones)[4][4];
    /* 0x1D8 */ u8 unk_1D8[0x4A];
    /* 0x222 */ u8 unk_222;
    /* 0x223 */ u8 unk_223[0xF];
    /* 0x232 */ u8 unk_232;
    /* 0x233 */ u8 unk_233[0x45];
    /* 0x278 */ s16 unk_278;
    /* 0x27A */ u8 unk_27A[8];
    /* 0x282 */ s16 unk_282;
    /* 0x284 */ u8 unk_284;
    /* 0x285 */ u8 unk_285[0x7B];
    /* 0x300 */ u8 unk_300;
    /* 0x301 */ u8 unk_301;
    /* 0x302 */ u8 unk_302[2];
    /* 0x304 */ void *resources[4];
    /* 0x314 */ void *unk_314;
    /* 0x318 */ u8 unk_318[4];
    /* 0x31C */ void *unk_31C;
    /* 0x320 */ u8 unk_320[0xC];
} Game981E0SpawnActor;

typedef struct Game981E0SpawnOffset {
    s16 x;
    s16 y;
    s16 z;
    s16 bone;
} Game981E0SpawnOffset;

void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
u8 *func_1505ED34(void);
void func_15060F28(u8 *, s32);
void func_151EFEB8(void *, s32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void *func_1515D480(s32);
s32 func_15083568(void *, s32, f32, s32);
s32 func_1505DADC(void *, u16 *, u8, u8, u8);
f32 func_150484A0(f32, f32);
void *func_10003C40(s32, s32, s32, s32);
void func_100226F0(void *, s32);
void func_1506AC8C(void *, s32, s32);
u8 *func_15158BD0(void *, u8, s32);
void func_10010154(s32, u8 *, u32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s32 D_80082FA0;
extern Game981E0SpawnOffset D_80099AD8[];
extern u8 D_80099AC4[];
extern u8 D_800BE616;
extern u8 D_800C3E78;
extern u8 D_800C3E90;

void *func_1506C460(f32 arg0, f32 arg1, f32 arg2, f32 arg3, u8 arg4, s32 arg5, f32 arg6, f32 arg7, f32 *arg8, s32 arg9, s32 arg10)
{
    Game981E0SpawnActor *actor;
    u16 direction;
    s16 angle;
    s32 slot;
    s32 animation;
    s32 count;
    s32 i;
    f32 (*bones)[4][4];
    f32 x;
    f32 y;
    f32 z;
    f32 matrix[4][4];
    s32 index;
    unsigned int found;
    Game981E0SpawnActor *target;
    f32 targetY;
    f32 time;
    f32 destX;
    f32 destY;
    f32 destZ;
    f32 horizontal;
    f32 height;
    Vec3f delta;
    f32 offsetX;
    f32 offsetZ;
    f32 offsetY;
    Game981E0SpawnActor *leader;
    s32 heading;
    f32 pitch;
    f32 unusedOut;
    s32 spread;
    count = 0;
    for (i = 0; i < 25; i++)
    {
        if (((Game981E0SpawnActor *) (&D_800CC2D0))[i].state == 4)
        {
            count++;
        }
    }

    if (count >= 5)
    {
        actor = (Game981E0SpawnActor *) func_1505EEB0(4, &slot);
        func_15060F28((u8 *) actor, 0);
    }
    else
    {
        actor = (Game981E0SpawnActor *) func_1505ED34();
        index = actor - ((Game981E0SpawnActor *) (&D_800CC2D0));
        if ((((u32) index) >= 25) && (count > 0))
        {
            actor = (Game981E0SpawnActor *) func_1505EEB0(4, &slot);
            func_15060F28((u8 *) actor, 0);
        }
    }
    actor->unk_136 = 0xB;
    actor->state = 4;
    actor->unk_1CA = 1;
    actor->unk_7A = ((Game981E0SpawnActor *) D_800D154C)->unk_7A;
    if (arg8 != 0)
    {
        actor->x = arg8[0];
        actor->y = arg8[1];
        actor->z = arg8[2];
    }
    else
        if (((Game981E0SpawnActor *) D_800D154C)->bones == 0)
    {
        actor->x = ((Game981E0SpawnActor *) D_800D154C)->x;
        actor->y = ((Game981E0SpawnActor *) D_800D154C)->y + 50.0f;
        actor->z = ((Game981E0SpawnActor *) D_800D154C)->z;
    }
    else
    {
        bones = ((Game981E0SpawnActor *) D_800D154C)->bones;
        if (D_800C3E90 != 0)
        {
            func_151EFEB8(matrix, (s32) (bones + D_80099AD8[arg5].bone));
            bones = &matrix;
        }
        else
        {
            bones = bones + D_80099AD8[arg5].bone;
        }
        func_150A7960(bones, D_80099AD8[arg5].x, D_80099AD8[arg5].y, D_80099AD8[arg5].z, &x, &y, &z);
        actor->x = x;
        actor->y = y;
        actor->z = z;
    }
    if ((arg6 != 0.0f) && (actor->y < (((Game981E0SpawnActor *) D_800D154C)->y + arg6)))
    {
        actor->y = ((Game981E0SpawnActor *) D_800D154C)->y + arg6;
    }
    actor->unk_160 = 0x6E;
    actor->unk_3B = 0xFF - (actor - ((Game981E0SpawnActor *) (&D_800CC2D0)));
    if ((arg5 == 0) || (arg5 == 1))
    {
        actor->unk_5 = 2;
        actor->unk_103 = 1;
    }
    else
    {
        actor->unk_5 = 5;
        for (i = 0; i <= D_80082FA0; i++)
        {
            actor->resources[i] = func_1515D480(1);
        }

        if (actor->resources[i - 1] != 0)
        {
            actor->unk_301 = 1;
        }
        actor->unk_314 = func_1515D440();
        switch (arg5)
        {
            case 2:
                animation = 0x2A;
                actor->unk_103 = 1;
                actor->unk_B8 = 260.0f;
                break;

            case 18:
                animation = 0x22;
                actor->unk_103 = 1;
                actor->unk_B8 = 260.0f;
                break;

            case 11:
                animation = 0x6D;
                break;

            case 12:
                animation = 0x6B;
                break;

            case 3:
                animation = 0x39;
                break;

            case 6:
                animation = 0x51;
                break;

            case 15:
                animation = 0x93;
                break;

            case 17:
                animation = 0x39;
                break;

            default:
                animation = 0x50;
                break;

        }

        func_15083568(actor, animation, 1.0f, 0);
    }
    angle = ((s16) (arg0 * 182.04445f)) - 0x4000;
    if ((((((D_800BE616 != 0) && (!(arg9 & 1))) && (arg5 != 5)) && (arg5 != 9)) && (arg5 != 10)) && (arg5 != 4))
    {
        heading = func_1505A630(arg1, arg2, 0);
        direction = heading;
        found = func_1505DADC(actor, &direction, heading >> 8, 0xFF, 0x14);
        index = found & 0xFF;
        if (found != 0xFF)
        {
            target = &((Game981E0SpawnActor *) (&D_800CC2D0))[index];
            targetY = target->y;
            time = func_1505A6F8(D_800D154C, target) / arg1;
            angle = direction;
            if ((arg5 == 2) || (arg5 == 18))
            {
                targetY -= 30.0f;
            }
            arg2 = (targetY - ((Game981E0SpawnActor *) D_800D154C)->y) / time;
            arg3 = 0.0f;
        }
    }
    if (arg9 & 2)
    {
        angle = func_1505A630(((Game981E0SpawnActor *) (&D_800CC2D0))->x - actor->x, actor->z - ((Game981E0SpawnActor *) (&D_800CC2D0))->z, 0);
    }
    if (arg9 & 4)
    {
        arg2 = ((((Game981E0SpawnActor *) (&D_800CC2D0))->y + 60.0f) - actor->y) / (func_1505A6F8(actor, &D_800CC2D0) / arg1);
    }
    if (arg9 & 8)
    {
        spread = (u16)(func_150ADA20() % 4608);
        angle = (angle + spread) - 0x900;
    }
    if (arg9 & 0x10)
    {
        leader = &((Game981E0SpawnActor *) (&D_800CC2D0))[((Game981E0SpawnActor *) D_800D154C)->unk_222];
        func_1505A184(leader->unk_76, leader->unk_3C * 4.0f, 0.0f, &offsetX, &offsetZ, &offsetY);
        destX = leader->x + offsetX;
        destZ = leader->z + offsetZ;
        destY = (leader->y + 30.0f) + (leader->unk_20 * 4.0f);
        delta.z = destX - actor->x;
        height = destY - actor->y;
        delta.x = destZ - actor->z;
        horizontal = sqrtf((delta.z * delta.z) + (delta.x * delta.x));
        pitch = func_150484A0(height, horizontal) * 10430.378f;
        angle = func_1505A630(delta.z, -delta.x, 0);
        func_1505A184((s16) pitch, arg1, 0.0f, &arg1, &arg2, &unusedOut);
        arg2 = -arg2;
    }
    actor->unk_7A = angle;
    actor->unk_76 = angle;
    actor->unk_40 = ((s16) ((u16) angle + 0x4000)) * 0.005493164f;
    actor->unk_24 = arg3;
    actor->unk_20 = arg2;
    actor->unk_3C = arg1;
    actor->unk_83 = arg4;
    actor->unk_81 = 0;
    actor->unk_7F = 0;
    actor->unk_80 = 0xFF;
    if (arg9 & 0x20)
    {
        actor->unk_126 = (actor->unk_80 = ((Game981E0SpawnActor *) D_800D154C)->unk_222);
    }
    actor->unk_82 = 0x26;
    if (arg10 == 0)
    {
        actor->unk_D0 = D_80099AC4[arg5] + 1;
    }
    actor->unk_28 = 100.0f;
    actor->unk_114 = 255.0f;
    actor->unk_E4 = 5;
    actor->unk_E6 = 5;
    actor->unk_EC = 1.0f;
    actor->unk_F0 = 1.0f;
    actor->unk_DC = 1.0f;
    actor->unk_E0 = 1.0f;
    actor->unk_124 = D_800C3E78 + 1;
    actor->unk_122 = 0x11;
    actor->unk_232 = 0;
    actor->unk_125 = 0xFF;
    actor->unk_F8 = 0x100E;
    if (arg10 != 0)
    {
        actor->unk_F8 |= 0x8000;
        actor->unk_31C = func_10003C40(0x1C0, 1, 0, 0);
        func_100226F0(actor->unk_31C, 0x1C0);
        actor->unk_103 = 1;
    }
    actor->unk_14C = arg7;
    actor->unk_150 = arg7;
    actor->unk_66 = ((Game981E0SpawnActor *) D_800D154C)->unk_66 & 0xC;
    actor->unk_278 = arg5;
    actor->unk_284 = arg10;
    if ((arg5 == 2) || (arg5 == 18))
    {
        actor->unk_282 = 0x3C;
    }
    switch (arg5)
    {
        case 1:
            func_1506AC8C(actor, 1, 0);
            func_1514EC1C((s32) func_15158BD0(actor, 1, 0), (s32) actor, 0x13);
            break;

        case 15:
            func_1506AC8C(actor, 0xD, 0);
            break;

        case 13:
            func_10010154(0x237, (u8 *) actor, 0x7530, 0x1F4, 0x7D0);

        case 5:

        case 9:

        case 10:
            func_1506AC8C(actor, 0xC, 0);
            break;

        case 0:
            func_1506AC8C(actor, 8, 0);
            func_1514EC1C((s32) func_15158BD0(actor, 1, 0), (s32) actor, 0x13);
            break;

    }

    return actor;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
f32 func_150484A0(f32, f32);
void func_15145974(void *, f32 *, f32 *);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
void *func_1506C460(f32, f32, f32, f32, u8, s32, f32, f32, f32 *, s32, s32);
extern void *D_800CC5EC;

typedef struct Game981E0Camera {
    u8 unk_0[0xDC];
    Vec3f unk_DC;
    u8 unk_E8[0x4];
} Game981E0Camera;

void func_1506CE6C(void) {
    f32 tilt;
    s32 mode;
    f32 rotX;
    f32 rotY;
    f32 dist;
    f32 speed;
    f32 outX;
    f32 outY;
    f32 scale;
    f32 outZ;
    s32 bone;
    f32 px;
    f32 py;
    f32 pz;
    f32 yaw;
    f32 pitch;
    f32 (*bones)[4][4];
    s32 flag;
    s32 extra;
    Vec3f *target;
    Vec3f pos;
    f32 angle;

    extra = 0;
    speed = 0.0f;
    rotX = 45.0f;
    dist = 323.0f;
    scale = 0.5f;
    rotY = (((Game981E0ActorRecord *)D_800D154C)->field_7A + 0x4000) * 0.0054931640625f;
    mode = D_800D1580;
    bone = -1;
    flag = 0;
    target = NULL;
    if (mode == 5 || mode == 9 || mode == 10) {
        bone = 3;
    }
    if (bone != -1) {
        if (((Game981E0ActorRecord *)D_800D154C)->field_1D4 != NULL) {
            bones = ((Game981E0ActorRecord *)D_800D154C)->field_1D4;
            func_150A7960(bones[bone], 0.0f, 0.0f, 1.0f, &px, &py, &pz);
            px -= bones[bone][3][0];
            py -= bones[bone][3][1];
            pz -= bones[bone][3][2];
            yaw = func_150484A0(px, pz);
            tilt = sqrtf(px * px + pz * pz);
            pitch = func_150484A0(py, tilt) * 57.295776f;
            yaw *= 57.295776f;
            angle = pitch;
            if (yaw > 180.0f) {
                yaw -= 360.0f;
            }
            if (pitch > 180.0f) {
                angle = pitch - 360.0f;
            }
            rotY = yaw;
            rotX = angle;
        }
    } else {
        if (((Game981E0ActorRecord *)D_800D154C)->unk_318 != NULL && ((Game981E0ActorRecord *)D_800D154C)->unk_318->unk_2C == 0x100) {
            rotX = ((Game981E0ActorRecord *)D_800D154C)->unk_318->unk_780;
            if (rotX < 0.0f) {
                rotX = rotX * -0.5f + rotX * -0.2333f + 7.0f;
            } else {
                rotX = rotX * -0.5f + (60.0f - rotX) * 0.133f;
            }
            rotX *= 1.40625f;
        } else {
            rotX = -((Game981E0ActorRecord *)D_800D154C)->unk_1D1;
        }
    }
    switch (mode) {
    case 2:
    case 11:
    case 12:
    case 18:
        flag = 1;
        break;
    case 15:
        // RULE-EXCEPTION: in-place update, the second rotX store/load keeps rotX in $f12 across the switch (lwc1 $f12,0x94($sp) at 0x1506D0F4 and the case stores); rotX = rotX * 2.2f + 7.0f scores 2942
        rotX *= 2.2f;
        rotX += 7.0f;
        speed = 3.3f;
        break;
    case 1:
        speed = 2.4f;
        break;
    case 3:
        dist = 500.0f;
        func_15145974(((Game981E0Camera *)D_800CC5EC)->unk_E8, &rotY, &rotX);
        pos.x = ((Game981E0Camera *)D_800CC5EC)->unk_DC.x;
        pos.y = ((Game981E0Camera *)D_800CC5EC)->unk_DC.y;
        pos.z = ((Game981E0Camera *)D_800CC5EC)->unk_DC.z;
        flag = 1;
        target = &pos;
        rotX = -rotX;
        break;
    case 6:
        flag = 1;
        rotX = 0.0f;
        dist = 500.0f;
        break;
    case 17:
        extra = 0x30;
        rotX = 0.0f;
        dist = 150.0f;
        break;
    case 4:
        dist = 250.0f;
        break;
    case 5:
    case 9:
    case 10:
        speed = 5.0f;
        dist = 593.0f;
        scale = 1.5f;
        flag = 1;
        break;
    }
    // RULE-EXCEPTION: value-neutral cast, the (u16) before the mask takes one more ugen temp so the call temps match (mfc1 $t6 / andi $a0,$t6 at 0x1506D274); without it every later temp is one behind and scores 60, (s16) or (u32) also 60
    func_1505A184((u16)(s32)(rotX * 182.04445f) & 0xFFFF, dist, 0.0f, &outX, &outY, &outZ);
    outY = -outY;
    func_1506C460(rotY, outX, outY, speed, 100, mode, 0.0f, scale, &target->x, extra, flag);
}

s32 func_15083E0C(u8);
void *func_1505EEF4(s32);
void func_151A3390(u8 *, u8);
extern f32 D_80099D44;
extern s32 D_800D2104;

void func_1506D2E8(void) {
    u8 *actor;
    f32 x;
    f32 z;
    f32 y;
    s32 heading;
    s32 actor_id;
    f32 offset;

    actor_id = D_800D1580 & 0xFF;
    actor = func_1505EEF4(func_15083E0C(actor_id));
    if (actor != 0) {
        offset = 0.0f;
        func_151A3390(actor, 0xFF);
        if (D_800D1580 & 0xFF00) {
            offset = *(f32 *)(*(u8 **)(D_800D154C + 0x318) + 0x780) - 15.0f;
        }
        heading = *(u16 *)(D_800D154C + 0x7A);
        *(u16 *)(actor + 0x78) = heading;
        *(u16 *)(actor + 0x7A) = heading;
        *(u16 *)(actor + 0x76) = heading;
        func_1505A184(heading, 5000.0f, offset, &x, &z, &y);
        *(s16 *)(*(u8 **)(D_800D2104 + actor[0x13F] * 4) + 8) = (s32)(*(f32 *)(D_800D154C + 0x14) + x);
        *(s16 *)(*(u8 **)(D_800D2104 + actor[0x13F] * 4) + 0xC) = (s32)(*(f32 *)(D_800D154C + 0x1C) + z);
        *(s16 *)(*(u8 **)(D_800D2104 + actor[0x13F] * 4) + 0xA) = (s32)(*(f32 *)(D_800D154C + 0x18) + y);
        actor[0x65] = 0;
        *(s32 *)(actor + 0x218) = 0;
        if (D_800D1580 & 0xFF00) {
            *(f32 *)(actor + 0x18) = *(f32 *)(D_800D154C + 0x18) + 70.0f;
            actor[0x232] = 4;
            *(f32 *)(actor + 0x14C) = 0.25f;
            *(f32 *)(actor + 0x150) = 0.25f;
            return;
        }
        actor[0x232] = 2;
        *(f32 *)(actor + 0x3C) = -15.0f;
        *(f32 *)(actor + 0x20) = 34.0f;
        *(f32 *)(actor + 0x24) = D_80099D44;
        *(f32 *)(actor + 0x14C) = 0.5f;
        *(f32 *)(actor + 0x150) = 0.5f;
    }
}
void func_1506D4EC(void) {
}
void func_1506D4F4(void) {
    func_1505E650(D_800D154C, *(u16 *)(D_800D154C + 0x84),
                   0.01f, 0.0f, 0.0f, 0.0f, 0);
}
extern u8 D_800C35EA;
extern u8 D_800C3E78;

void func_1506D538(void) {
    if (D_800C35EA != 1) {
        func_1507D4F8(D_800C3E78);
    }
}
void func_1506D570(void) {
    D_800D154C[0x6E] = 0;
}
void func_1507E7E4(u8 *, u8, u8, u16, s32);
extern f32 D_80099D48;

void func_1506D584(void) {
    f32 scale;
    u16 packed;
    u8 channel1;
    u8 channel2;

    if (((Game981E0ActorRecord *)D_800D154C)->field_70 != 0x2A) {
        channel1 = D_800D1580 >> 24;
        channel2 = (D_800D1580 >> 16) & 0xFF;
        packed = D_800D1580 & 0xFFFF;
        scale = ((Game981E0ActorRecord *)D_800D154C)->field_2D0->unk10;
        if (scale == 0.0f) {
            scale = D_80099D48;
        }
        if (packed != 0xFFFF) {
            packed = packed / scale;
        }
        func_1507E7E4(D_800D154C, channel1, channel2, packed, 0);
    }
}
extern f32 D_80099D4C;
void func_1506D6B4(void)
{
  f32 temp_f0;
  unsigned short var_v0;
  struct127 *v0;
  struct127 *new_var;
  new_var = (struct127 *)D_800D154C;
  v0 = new_var;
  temp_f0 = v0->unk118;
  if (v0->unk118 == D_80099D4C)
  {
    return;
  }
  if (temp_f0 < ((f32) v0->unk1A6))
  {
    return;
  }
  if (((s32) v0->health) >= 2)
  {
    var_v0 = 0x2C;
  }
  else
  {
    var_v0 = 0x29;
  }
  *(&D_800D1580) = ((var_v0 << 10) << 14) | ((*(&D_800D1580)) & 0xFFFF);
  func_1506D584();
}
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);

void func_1506D74C(void) {
    f32 sp34;
    f32 sp30;
    f32 sp2C;

    if (D_800D154C[0xAD] == 0) {
        *(f32 *)(D_800D154C + 0x24) = 5.0f;
        *(f32 *)(D_800D154C + 0x20) = 0.0f;
    }
    *(f32 *)(D_800D154C + 0x18) += 70.0f;
    D_800D154C[0x137] = 0;
    D_800D154C[0x89] = 0;
    func_1505A184(*(u16 *)(D_800D154C + 0x76), (f32)D_800D1580, 0.0f,
                    &sp34, &sp30, &sp2C);
    func_1505E650(D_800D154C, 0xF, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    *(f32 *)(D_800D154C + 0x14) += sp34;
    *(f32 *)(D_800D154C + 0x1C) += sp30;
    D_800D154C[0x100] |= 2;
    *(f32 *)(D_800D154C + 0x28) = 0.0f;
    D_800D154C[0x83] = 0x14;
    (*(u8 **)(D_800D154C + 0x31C))[0x44] = 0xC;
    (*(u8 **)(D_800D154C + 0x31C))[0x54] = 0xA;
}
void func_1506D898(void) {
    *(f32 *)(D_800D154C + 0x18) = (f32) (*(f32 *)(D_800D154C + 0x18) - 80.0f);
    func_1505E650(D_800D154C, 0x297, 1.0f, 0.0f, 0.0f, 0.0f, 0);
    *(u8 *)(D_800D154C + 0x100) = (u8) (*(u8 *)(D_800D154C + 0x100) & 0xFFDF);
    *(u8 *)(D_800D154C + 0x83) = 0;
    *(u8 *)(D_800D154C + 0x89) = 0;
    *(u8 *)(*(u8 **)(D_800D154C + 0x31C) + 0x97) = 0;
    *(u8 *)(*(u8 **)(D_800D154C + 0x31C) + 0x44) = 0xC;
}
void func_1506D934(void) {
    D_800D154C[0x103] = (s8)D_800D1580;
}
void func_1506D950(void) {
}
extern u8 D_800CC37B;
extern u8 D_800CC3D1;
extern u8 D_800CC335;
extern s32 D_800CC5FC;
extern s32 D_800D121C;

void func_1506D958(void) {
    s32 id = D_800D1580 & 0xFF;
    s32 flag = (D_800D1580 >> 8) & 0xFF;
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((*(s32 *)((u8 (*)[0x32C])&D_800CC2D0)[i] != 0) && (id == ((u8 (*)[0x32C])&D_800CC2D0)[i][0xAB]) && ((D_800C3E78 + 1) == ((u8 (*)[0x32C])&D_800CC2D0)[i][0x65])) {
            ((u8 (*)[0x32C])&D_800CC2D0)[i][0x101] &= ~1;
            ((u8 (*)[0x32C])&D_800CC2D0)[i][0x101] |= flag;
            return;
        }
    }
}
void func_1506DA78(void) {
    D_800D154C[0x125] = (s8)D_800D1580;
}
/* Call context: func_15174690: unique active project prototype */
void func_15174690(u8, s32, s32, s32, s32, s32, s32, s32, s32);

void func_1506DA94(void) {
    if ((D_800D1580 != 0) && (*(f32 *)((u8 *)D_800D154C + 0x44) > 20.0f) && (*(f32 *)((u8 *)D_800D154C + 0x3C) > 20.0f)) {
        *(s8 *)((u8 *)D_800D154C + 0x83) = 0;
    }
    func_15174690(D_800C3E78, 0, 0x18, 0, 0x199, 4, 0xAA, 0xFF, 0);
}
void func_15076760(void);
extern s8 D_800D1890;

void func_1506DB30(void) {
    D_800D1890 = (s8) D_800D1580;
    func_15076760();
}
void func_1506DB5C(void) {
    *(f32 *)((u8 *)D_800D154C + 0x3C) = (f32) D_800D1580;
}
void func_1506DB84(void) {
    D_800D154C[0x239] = (s8)D_800D1580;
}
void func_1506DBA0(void) {
    /* Redundant for byte stores, but both masks preserve IDO's register allocation. */
    *(s8 *)((u8 *)D_800D154C + 0x1E5) = (s8) (D_800D1580 & 0xFFFF);
    *(s8 *)((u8 *)D_800D154C + 0x1E6) = (s8) (((s32) D_800D1580 >> 8) & 0xFF);
}
void func_15054A5C(u8 *, void *);
void *func_15072208(void *, s32);

void func_1506DBD4(void) {
    void *temp_v0;

    temp_v0 = func_15072208(D_800D154C, 0);
    if (temp_v0 != 0) {
        func_15054A5C(temp_v0, D_800D154C);
    }
}
void func_1506DC10(void) {
    struct127 *temp_a1 = (struct127 *)D_800D154C;
    s32 a0;
    s32 temp_v1;

    if (((temp_a1->unk118 - 60.0f) < temp_a1->y_position) || (D_80099D50 == temp_a1->unk118)) {
        temp_v1 = func_150ADA20() & 3;
        if (temp_v1 >= 2) {
            a0 = temp_v1 + 0x612;
        } else {
            a0 = temp_v1 + 0x8F;
        }
        temp_a1 = (struct127 *)D_800D154C;
    } else {
        a0 = 9;
    }
    func_15060A9C(a0, temp_a1);
}
void func_1506DCA4(void) {
    *(s32 *)(D_800D154C + 0x2E8) = D_800D1580;
}
void func_1506DCC0(void) {
    *(s32 *)(D_800D154C + 0x2EC) = D_800D1580;
}
void func_1506DCDC(void) {
    D_800D154C[0x1CA] = (s8)D_800D1580;
}
void func_1506DCF8(void) {
}
void func_1506DD00(void) {
    if (D_800D1580 == 0) {
        *(s32 *)(D_800D154C + 0xF8) = *(s32 *)(*(u8 **)(D_800D154C + 0x144) + 0x18);
        return;
    }
    *(s32 *)(D_800D154C + 0xF8) |= D_800D1580;
}
void func_1506DD44(void) {
    *(s32 *)((u8 *)D_800D154C + 0xF8) = (s32) (*(s32 *)((u8 *)D_800D154C + 0xF8) & ~D_800D1580);
}
void func_1506DD6C(void) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)D_800D154C + 0x31C);
    if (temp_v0 != 0) {
        *(s8 *)((u8 *)temp_v0 + 0x7D) = (s8) (D_800D1580 & 0x7F);
    }
    if (D_800D1580 == 0) {
        *(u16 *)((u8 *)D_800D154C + 0x76) = (u16) *(u16 *)((u8 *)D_800D154C + 0x7A);
    }
}
void func_1506DDB8(void) {
}
extern s32 D_800BE9F0;
extern u8 D_800C3E78;
extern s32 func_15178E50(s32 arg0);
void func_1516EED4(s32 arg0, s32 arg1, u8 arg2, s32 arg3);

void func_1506DDC0(void) {
    if (func_15178E50(D_800BE9F0) != 0) {
        func_1516EED4(D_800C3E78, D_800D1580, 0xFF, 0);
    }
}
void func_15174690(u8, s32, s32, s32, s32, s32, s32, s32, s32);

void func_1506DE04(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        func_15174690(D_800C3E78, 0xA, 0x12, 0xC, 0x199, 4, 0xAA, 0xFF, 0);
    }
}
void func_1516F1C0(s32, s32, u8, s32);
void func_1516F2F8(u8, s32, s32, s32, u8, s32);
void func_151875E0(f32, f32, f32, s32, s32, s32, f32, f32);
void func_150AFDB0(void);
void func_150AFE64(s32);
void func_1506E0EC(void);
void func_1506E2CC(void);

void func_1506DE84(void) {
    switch (D_800D1580) {
    case 0:
        if (*(f32 *)(D_800D154C + 0x28) == 0.0f) {
            func_151875E0(*(f32 *)(D_800D154C + 0x14),
                          *(f32 *)(D_800D154C + 0x18),
                          *(f32 *)(D_800D154C + 0x1C),
                          30, 30, 7, 0.1f, 0.1f);
        }
        return;
    case 1:
        if ((u32)(func_150ADA20() & 0xFF) < 0x40U) {
            func_151875E0(*(f32 *)(D_800D154C + 0x14),
                          *(f32 *)(D_800D154C + 0x18),
                          *(f32 *)(D_800D154C + 0x1C),
                          10, 20, 7, 0.03f, 0.02f);
            D_800D1580 = 0x106;
            func_1506BA4C(0x12C, 0x708);
        }
        return;
    case 2:
        func_1516F1C0(D_800C3E78, 0x10, 0xFF, 0);
        return;
    case 3:
        func_1516F1C0(D_800C3E78, 0x28, 0xFF, 0);
        return;
    case 4:
        func_1516F1C0(D_800C3E78, 0x28, 0xFF, 0);
        return;
    case 5:
        func_1516F2F8(D_800C3E78, 30, 20, 2, 0xFF, 0);
        return;
    case 6:
        func_1516F2F8(D_800C3E78, 18, 12, 2, 0xFF, 0);
        return;
    case 7:
        func_1516F2F8(D_800C3E78, 60, 120, 2, 0xFF, 0);
        return;
    case 8:
        func_1506E0EC();
        return;
    case 9:
        func_150AFE64(0);
        return;
    case 10:
        func_150AFE64(1);
        return;
    case 11:
        func_1506E2CC();
        return;
    case 12:
        func_1516F2F8(D_800C3E78, 18, 12, 0, 0xFF, 0);
        return;
    case 13:
        func_150AFDB0();
        break;
    }
}

void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151700D8(f32 *, f32, f32, s32, f32, s32, s32, s32, s32, s32);
void func_151875E0(f32, f32, f32, s32, s32, s32, f32, f32);

void func_1506E0EC(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 height;
    f32 width;
    f32 depth;
    s32 i;
    f32 vertices[4][3];
    f32 pos_x;
    f32 pos_z;

    if (*(void **)(D_800D154C + 0x1D4) != 0) {
        width = 270.0f;
        depth = width;
        x = width;
        z = depth;
        height = *(f32 *)(D_800D154C + 0x180);
        for (i = 0; i < 4; i++) {
            y = 0.0f;
            func_150A7960(*(void **)(D_800D154C + 0x1D4), x, 0.0f, z, &x, &y, &z);
            vertices[i][0] = x;
            vertices[i][1] = height;
            vertices[i][2] = z;
            func_151875E0(x, y, z, 0x1E, 0x14, 7, 0.13f, 0.1f);
            if (i == 0) {
                z = depth;
                x = -width;
            } else if (i == 1) {
                x = -width;
                z = -depth;
            } else if (i == 2) {
                x = width;
                z = -depth;
            }
        }
        pos_x = *(f32 *)(D_800D154C + 0x14);
        pos_z = *(f32 *)(D_800D154C + 0x1C);
        func_151700D8(vertices[0], pos_x, pos_z, 4, *(f32 *)(D_800D154C + 0x14C), 0, 4, 4, 0xFF, 0);
    }
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151700D8(f32 *, f32, f32, s32, f32, s32, s32, s32, s32, s32);

void func_1506E2CC(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 height;
    f32 width;
    f32 depth;
    s32 i;
    f32 vertices[4][3];
    f32 pos_x;
    f32 pos_z;

    if (*(void **)(D_800D154C + 0x1D4) != 0) {
        width = 100.0f;
        depth = width;
        height = *(f32 *)(D_800D154C + 0x180);
        x = width;
        z = depth;
        for (i = 0; i < 4; i++) {
            y = 0.0f;
            func_150A7960(*(void **)(D_800D154C + 0x1D4), x, 0.0f, z, &x, &y, &z);
            vertices[i][0] = x;
            vertices[i][1] = height;
            vertices[i][2] = z;
            if (i == 0) {
                z = depth;
                x = -width;
            } else if (i == 1) {
                x = -width;
                z = -depth;
            } else if (i == 2) {
                x = width;
                z = -depth;
            }
        }
        pos_x = *(f32 *)(D_800D154C + 0x14);
        pos_z = *(f32 *)(D_800D154C + 0x1C);
        func_151700D8(vertices[0], pos_x, pos_z, 5, *(f32 *)(D_800D154C + 0x14C) * 0.5f, 0, 4, 4, 0xFF, 0);
    }
}
s32 func_10010894(s32);
s32 func_100107F8(u8 *, s32 *);
s32 func_151F2CDC(u8 *, s32 *);
extern u8 *D_800BE5A8[];

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1506E46C CURRENT (3639) */
s32 func_1506E46C(u8 *arg0, s32 *arg1, s32 arg2) {
    s32 sp28;
    u32 sp18;
    s32 temp_t4;
    s32 temp_t8;
    s32 temp_t9;
    s32 temp_v0;
    s32 var_a3;
    u32 temp_v1;
    u32 temp_v1_2;

    var_a3 = *arg1;
    temp_v1 = var_a3 & 0x7FFF;
    if (var_a3 & 0x200000) {
        switch (arg2) {
        case 0:
            sp18 = temp_v1;
            sp28 = var_a3;
            if (func_100107F8(arg0, arg1) != 0) {
                return 0;
            }
            goto block_11;
        case 1:
            sp18 = temp_v1;
            sp28 = var_a3;
            if (func_10010894((s32)arg0) != 0) {
                return 0;
            }
            goto block_11;
        case 2:
            sp18 = temp_v1;
            sp28 = var_a3;
            if (func_151F2CDC(arg0, arg1) == 1) {
                return 0;
            }
            goto block_11;
        }
    }
block_11:
        if (temp_v1 >= 0x7D0U) {
            temp_t4 = var_a3 & 0xFF200000;
            temp_v0 = *(s32 *)(D_800BE5A8[arg0[0x288]] + (temp_v1 * 4) - 0x1F40);
            if (temp_v0 == 0) {
                return 0;
            }
            if (temp_t4 != 0) {
                var_a3 = temp_t4 | (temp_v0 & 0xFFFFFF);
            } else {
                var_a3 = temp_t4 | temp_v0;
            }
            goto block_17;
        }
block_17:
        temp_v1_2 = (u32)var_a3 >> 16;
        if (temp_v1_2 != 0) {
            sp18 = temp_v1_2;
            sp28 = var_a3;
            temp_t8 = temp_v1_2 & 0x1F;
            if ((u32)((u32)var_a3 >> 24) >= (u32)(func_150ADA20() & 0xFF)) {
                temp_t9 = var_a3 & 0x7FFF;
                var_a3 = temp_t9;
                if (temp_t8 != 0) {
                    var_a3 = func_1000F568(temp_t9, temp_t8);
                }
                goto block_22;
            }
            return 0;
        }
block_22:
        *arg1 = var_a3;
        return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1506E46C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_981E0/func_1506E46C.s")
extern void func_1506BA4C(s32 arg0, s32 arg1);
extern s32 func_1506E46C(u8 *arg0, s32 *arg1, s32 arg2);

void func_1506E5FC(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x12C, 0x708);
    }
}
void func_1506E63C(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x64, 0x320);
    }
}
void func_1506E67C(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0xBE, 0x514);
    }
}
void func_1506E6BC(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x12C, 0xBB8);
    }
}
void func_1506E6FC(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x2BC, 0xFA0);
    }
}
void func_1506E73C(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0xBB8, 0x1F40);
    }
}
extern void func_1506BBA8(s32 arg0, s32 arg1);

void func_1506E77C(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BBA8(0x12C, 0x708);
    }
}
void func_1506E7BC(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BBA8(0x12C, 0xBB8);
    }
}
/* Call context: func_1506E5FC: unique active project prototype */

void func_1506E7FC(void) {
    if ((*(f32 *)((u8 *)D_800D154C + 0x28) == 0.0f) && (*(u8 *)((u8 *)D_800D154C + 0x107) == 0)) {
        func_1506E5FC();
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */
s32 func_1000F4D8(u16);                             /* extern */

void func_1506E848(void) {
    if ((func_1506E46C(D_800D154C, &D_800D1580, 0) != 0) && (func_1000F4D8(D_800D1582) == 0)) {
        func_1506BA4C(0x50, 0x320);
    }
}
extern void func_1506BB64(s32 arg0, s32 arg1);

void func_1506E898(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 2) != 0) {
        func_1506BB64(0x12C, 0x708);
    }
}
extern void func_1506BAD8(s32 arg0, s32 arg1);

void func_1506E8D8(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x12C, 0x708);
    }
}
void func_1506E918(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x64, 0x320);
    }
}
void func_1506E958(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0xBE, 0x514);
    }
}
void func_1506E998(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x12C, 0xBB8);
    }
}
void func_1506E9D8(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x2BC, 0xFA0);
    }
}
void func_1506EA18(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0xBB8, 0x1F40);
    }
}
extern void func_1506BC24(s32 arg0, s32 arg1);

void func_1506EA58(void) {
    if (func_1506E46C(D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BC24(0x12C, 0xBB8);
    }
}
u32 func_1505E7CC(s32, void *);
void func_1505E874(u8, void *);

void func_1506EA98(void) {
    u8 index;
    u8 *actor;
    u8 *player;

    player = D_800D154C;
    index = player[0x13C] - 0x64;
    if (player[0x13C] == 0) {
        return;
    }
    actor = (u8 *)&D_800CC2D0 + index * 0x32C;
    if ((s32) *(u8 *)(actor + 0x13D) >= 0x64) {
        *(u8 *)(actor + 0x13D) = 0;
        *(f32 *)(actor + 0x3C) = 18.0f;
        *(f32 *)(actor + 0x20) = 40.0f;
        *(f32 *)(actor + 0x24) = 6.0f;
        *(u16 *)(actor + 0x76) = *(u16 *)(player + 0x7A);
        *(u8 *)(actor + 0x65) = 0;
        if (*(u8 *)(actor + 4) == 0x20) {
            *(f32 *)(actor + 0x20) = 0.0f;
            *(s32 *)(actor + 0xF8) |= 0x200;
            *(f32 *)(actor + 0x24) = 0.0f;
            *(f32 *)(actor + 0x3C) = 0.0f;
        }
        *(u8 *)(actor + 0x104) = 0xFE;
        *(u8 *)(actor + 0x105) = 0;
        *(u8 *)(actor + 0x106) = func_1505E7CC(0xC, actor);
        *(u16 *)(actor + 0x84) = 0xFFFF;
        *(f32 *)(actor + 0x1CC) = 1000000.0f;
        func_1505E874(index, actor);
        *(s32 *)(actor + 0x25C) |= 0x40;
    }
    player = D_800D154C;
    player[0x13C] = 0;
}

void func_1506EBC0(void) {
    u8 index;

    index = D_800D154C[0x13C] - 0x64;
    if (D_800D154C[0x13C] == 0) {
        return;
    }
    if ((s32) *(u8 *)((u8 *)&D_800CC2D0 + index * 0x32C + 0x13D) >= 0x64) {
        *(s8 *)((u8 *)&D_800CC2D0 + index * 0x32C + 0x65) = 0;
        *(u8 *)((u8 *)&D_800CC2D0 + index * 0x32C + 0x13D) = 0U;
        *(f32 *)((u8 *)&D_800CC2D0 + index * 0x32C + 0x3C) = 0.0f;
        *(f32 *)((u8 *)&D_800CC2D0 + index * 0x32C + 0x20) = 0.0f;
        *(f32 *)((u8 *)&D_800CC2D0 + index * 0x32C + 0x24) = 6.0f;
        *(f32 *)((u8 *)&D_800CC2D0 + index * 0x32C + 0x1CC) = 1000000.0f;
    }
    D_800D154C[0x13C] = 0U;
}
extern f32 D_800CC2E8;
extern f32 D_800D1878;
extern s32 D_800D1880;

void func_1506EC50(void) {
    if ((0.2f < *(f32 *)((u8 *)D_800D154C + 0x28)) && (!(D_800D1580 & 0x8000) || (D_800CC2E8 < *(f32 *)((u8 *)D_800D154C + 0x18)))) {
        D_800D1878 = (f32) (D_800D1580 & 0xFF);
        D_800D1880 = 0;
        *(u8 *)((u8 *)D_800D154C + 0x138) = (u8) (*(u8 *)((u8 *)D_800D154C + 0x138) - 1);
    }
}
typedef struct Game981E0Flags {
    u8 pad0[4];
    u16 flags;
} Game981E0Flags;

void func_1506ECD0(void) {
    Game981E0Flags *entry = *(Game981E0Flags **)(D_800D154C + 0x2D0);

    entry->flags |= 0x8000;
}
void func_1506ECF0(void) {
    D_800D154C[0x3A] = (s8)D_800D1580;
}
void func_1506ED0C(void) {
    D_800D154C[0x83] = (s8) D_800D1580;
    D_800D154C[0x100] = (s8) (D_800D154C[0x100] | 0x10);
    (*(u8 **)(D_800D154C + 0x31C))[0x31] = 1;
}
void func_1506ED4C(void) {
    D_800D154C[0x100] = (s8)D_800D1580;
}
void func_1506ED68(void) {
    D_800D154C[0xA9] = 5;
    (*(u8 **)(D_800D154C + 0x31C))[0x31] = 0;
}
void func_1506ED90(void) {
    *(s16 *)(D_800D154C + 0x21C) = (s16)D_800D1580;
}
void func_1506EDAC(void) {
    *(s32 *)(D_800D154C + 0xF4) = D_800D1580;
}
void func_1506EDC8(void) {
    *(s32 *)((u8 *)D_800D154C + 0xF4) = (s32) (*(s32 *)((u8 *)D_800D154C + 0xF4) & ~D_800D1580);
}
void func_1506EDF0(void) {
    *(s32 *)(D_800D154C + 0xF4) |= D_800D1580;
}
void func_1506EE14(void) {
    *(s32 *)(D_800D154C + 0x25C) |= D_800D1580;
}
void func_1506EE38(void) {
    *(s32 *)((u8 *)D_800D154C + 0x25C) = (s32) (*(s32 *)((u8 *)D_800D154C + 0x25C) & ~D_800D1580);
}
void func_15188810(u8 *arg0, s32 arg1, s32 arg2);
void func_15188A9C(s32 arg0);

void func_1506EE60(void) {
    if (D_800D1580 != 0) {
        func_15188810(D_800D154C, D_800D1580 & 0xFFFF, (s32)D_800D1580 >> 0x10);
        return;
    }
    func_15188A9C((s32)D_800D154C);
}
/* Call context: func_151898C0: unique active project prototype */
void func_151898C0(s32, s32);

void func_1506EEAC(void) {
    func_151898C0((s32) D_800D154C, D_800D1580);
}
void func_1506EED8(void) {
    D_800D154C[0x24E] = (s8)D_800D1580;
}
void func_1506EEF4(void) {
    *(s8 *)((u8 *)D_800D154C + 0x276) = (s8) (((s32) D_800D1580 >> 0x10) & 0xFF);
    *(s16 *)((u8 *)D_800D154C + 0x278) = (s16) (((s32) D_800D1580 >> 0x18) & 0xFF);
    *(s16 *)((u8 *)D_800D154C + 0x282) = (s16) (D_800D1580 & 0xFFFF);
    *(s8 *)((u8 *)D_800D154C + 0x284) = 0;
    *(s8 *)((u8 *)D_800D154C + 0x285) = 0;
    *(s8 *)((u8 *)D_800D154C + 0x286) = 0;
    *(s8 *)((u8 *)D_800D154C + 0x287) = 0;
}
void func_1506EF5C(void) {
    s32 index;
    s16 first;
    s16 second;

    index = (D_800D1580 >> 16) & 0xFF;
    first = (D_800D1580 >> 8) & 0xFF;
    second = D_800D1580 & 0xFF;
    *(u16 *)(D_800D154C + 0x282) = 0xFFFF;
    D_800D154C[0x276] = 5;
    index *= 2;
    D_800D154C[index + 0x284] = first;
    D_800D154C[index + 0x285] = second;
}
void func_1506EFB4(void) {
    *(s16 *)(D_800D154C + 0x282) = 0;
}
s32 func_150BB760(u8 *);

void func_1506EFC8(s32 arg0) {
    if (D_800D154C[4] != 0x8C) {
        func_150BB760(D_800D154C);
    }
}
s32 func_150BCBBC(u8 *arg0);

void func_1506F004(s32 arg0) {
    func_150BCBBC(D_800D154C);
}

void func_1506F02C(s32 arg0) {
    func_150BA4C0(D_800D154C, 0xFF, 0);
}
s32 func_151925C4(u8 *, s16, u8, s32);

void func_1506F05C(s32 arg0) {
    func_151925C4(D_800D154C, 0x32, 0xFF, 1);
}
void func_1506F090(s32 arg0) {
    func_151925C4(D_800D154C, -1, 0xFF, 1);
}
void func_150C1260(u8 *arg0, u8 arg1);

void func_1506F0C4(s32 arg0) {
    func_150C1260(D_800D154C, 0);
}
void func_1506F0F0(s32 arg0) {
    func_150C1260(D_800D154C, 1);
}
void func_150BABE0(u8 *arg0, u8 arg1, u8 arg2);

void func_1506F11C(s32 arg0) {
    func_150BABE0(D_800D154C, 0, 0xFF);
}
void func_1506F14C(s32 arg0) {
    func_150BABE0(D_800D154C, 1, 0xFF);
}
void func_150AEEB0(u8 *arg0, u8 arg1);

void func_1506F17C(s32 arg0) {
    func_150AEEB0(D_800D154C, 0xFF);
}
/* The provider copies descriptor ranges [0x04,0x50), [0x58,0x9C),
 * [0x9C,0xE0), and [0xE0,0x11C), including the final two halfwords.
 * The internal opaque gaps preserve the copied object representation. */
typedef struct Game981E0FlameDescriptor {
    s32 field_000; /* +0x000 */
    u8 * field_004; /* +0x004 */
    u8 field_008; /* +0x008 */
    u8 field_009; /* +0x009 */
    u8 opaque_00A[0x2];
    f32 field_00C; /* +0x00C */
    f32 field_010; /* +0x010 */
    f32 field_014; /* +0x014 */
    f32 field_018; /* +0x018 */
    f32 field_01C; /* +0x01C */
    f32 field_020; /* +0x020 */
    f32 field_024; /* +0x024 */
    f32 field_028; /* +0x028 */
    f32 field_02C; /* +0x02C */
    f32 field_030; /* +0x030 */
    f32 field_034; /* +0x034 */
    s8 field_038; /* +0x038 */
    s8 field_039; /* +0x039 */
    s8 field_03A; /* +0x03A */
    u8 field_03B; /* +0x03B */
    u8 field_03C; /* +0x03C */
    u8 field_03D; /* +0x03D */
    u8 field_03E; /* +0x03E */
    u8 opaque_03F[0x1];
    f32 field_040; /* +0x040 */
    f32 field_044; /* +0x044 */
    f32 field_048; /* +0x048 */
    s8 field_04C; /* +0x04C */
    u8 opaque_04D[0x3];
    u8 field_050; /* +0x050 */
    u8 field_051; /* +0x051 */
    u8 field_052; /* +0x052 */
    u8 field_053; /* +0x053 */
    u8 field_054; /* +0x054 */
    u8 opaque_055[0x3];
    f32 field_058; /* +0x058 */
    f32 field_05C; /* +0x05C */
    s16 field_060; /* +0x060 */
    s16 field_062; /* +0x062 */
    f32 field_064; /* +0x064 */
    f32 field_068; /* +0x068 */
    f32 field_06C; /* +0x06C */
    f32 field_070; /* +0x070 */
    f32 field_074; /* +0x074 */
    f32 field_078; /* +0x078 */
    f32 field_07C; /* +0x07C */
    f32 field_080; /* +0x080 */
    f32 field_084; /* +0x084 */
    f32 field_088; /* +0x088 */
    s16 field_08C; /* +0x08C */
    s16 field_08E; /* +0x08E */
    f32 field_090; /* +0x090 */
    u8 field_094; /* +0x094 */
    u8 field_095; /* +0x095 */
    u8 opaque_096[0x2];
    f32 field_098; /* +0x098 */
    f32 field_09C; /* +0x09C */
    f32 field_0A0; /* +0x0A0 */
    f32 field_0A4; /* +0x0A4 */
    f32 field_0A8; /* +0x0A8 */
    f32 field_0AC; /* +0x0AC */
    s32 field_0B0; /* +0x0B0 */
    s32 field_0B4; /* +0x0B4 */
    s16 field_0B8; /* +0x0B8 */
    s16 field_0BA; /* +0x0BA */
    f32 field_0BC; /* +0x0BC */
    f32 field_0C0; /* +0x0C0 */
    f32 field_0C4; /* +0x0C4 */
    f32 field_0C8; /* +0x0C8 */
    f32 field_0CC; /* +0x0CC */
    f32 field_0D0; /* +0x0D0 */
    f32 field_0D4; /* +0x0D4 */
    s16 field_0D8; /* +0x0D8 */
    s16 field_0DA; /* +0x0DA */
    s16 field_0DC; /* +0x0DC */
    s16 field_0DE; /* +0x0DE */
    f32 field_0E0; /* +0x0E0 */
    f32 field_0E4; /* +0x0E4 */
    f32 field_0E8; /* +0x0E8 */
    f32 field_0EC; /* +0x0EC */
    f32 field_0F0; /* +0x0F0 */
    s16 field_0F4; /* +0x0F4 */
    s16 field_0F6; /* +0x0F6 */
    s16 field_0F8; /* +0x0F8 */
    s16 field_0FA; /* +0x0FA */
    f32 field_0FC; /* +0x0FC */
    f32 field_100; /* +0x100 */
    f32 field_104; /* +0x104 */
    f32 field_108; /* +0x108 */
    f32 field_10C; /* +0x10C */
    f32 field_110; /* +0x110 */
    f32 field_114; /* +0x114 */
    s16 field_118; /* +0x118 */
    s16 field_11A; /* +0x11A */
} Game981E0FlameDescriptor;

void *func_151994B8(s32, Game981E0FlameDescriptor *, u8, s32);

void func_1506F1A8(s32 arg0) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = D_800D154C;
    descriptor.field_008 = D_800D154C[0x3B];
    descriptor.field_009 = 12;
    descriptor.field_00C = 0.0f;
    descriptor.field_010 = 0.0f;
    descriptor.field_014 = 80.0f;
    descriptor.field_018 = 0.0f;
    descriptor.field_01C = 0.0f;
    descriptor.field_020 = 102.0f;
    descriptor.field_024 = 0.122299999f;
    descriptor.field_028 = 0.600000024f;
    descriptor.field_02C = 1200.0f;
    descriptor.field_040 = 0.656000018f;
    descriptor.field_030 = 26.0f;
    descriptor.field_034 = 4.80000019f;
    descriptor.field_03E = 200;
    descriptor.field_038 = -1;
    descriptor.field_039 = 2;
    descriptor.field_03A = -1;
    descriptor.field_03B = 0;
    descriptor.field_03C = 0;
    descriptor.field_03D = 0;
    descriptor.field_044 = -187.0f;
    descriptor.field_048 = 4.63999987f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 15;
    descriptor.field_054 = 1;
    descriptor.field_050 = 60;
    descriptor.field_051 = 255;
    descriptor.field_052 = 235;
    descriptor.field_053 = 82;
    descriptor.field_058 = 0.00502000004f;
    descriptor.field_05C = 0.00300000003f;
    descriptor.field_060 = 30;
    descriptor.field_062 = 15;
    descriptor.field_064 = 0.606000006f;
    descriptor.field_06C = 0.418000013f;
    descriptor.field_068 = 0.239000008f;
    descriptor.field_070 = 0.205000013f;
    descriptor.field_074 = 1.17700005f;
    descriptor.field_078 = 0.572000027f;
    descriptor.field_07C = 0.819000065f;
    descriptor.field_080 = 0.846000016f;
    descriptor.field_084 = 0.940859973f;
    descriptor.field_088 = 0.942411005f;
    descriptor.field_08C = 12;
    descriptor.field_08E = 21;
    descriptor.field_090 = 0.39200002f;
    descriptor.field_094 = 80;
    descriptor.field_095 = 120;
    descriptor.field_098 = 0.00800000038f;
    descriptor.field_09C = 0.0f;
    descriptor.field_0A0 = 5.0f;
    descriptor.field_0A4 = 100.0f;
    descriptor.field_0A8 = 0.249000013f;
    descriptor.field_0AC = 0.352000028f;
    descriptor.field_0B0 = 4;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 30;
    descriptor.field_0BA = 17;
    descriptor.field_0BC = 14.0f;
    descriptor.field_0C0 = 9.0f;
    descriptor.field_0C4 = 0.5f;
    descriptor.field_0C8 = 0.5f;
    descriptor.field_0CC = 25.0f;
    descriptor.field_0D0 = 0.440000027f;
    descriptor.field_0D4 = 0.451000035f;
    descriptor.field_0D8 = 80;
    descriptor.field_0DA = 120;
    descriptor.field_0DC = 16;
    descriptor.field_0DE = 15;
    descriptor.field_0E0 = 0.0f;
    descriptor.field_0E4 = 5.0f;
    descriptor.field_0E8 = 100.0f;
    descriptor.field_0EC = 0.309000015f;
    descriptor.field_0F0 = 0.312000006f;
    descriptor.field_0F4 = 40;
    descriptor.field_0F6 = 15;
    descriptor.field_0F8 = 80;
    descriptor.field_0FA = 80;
    descriptor.field_0FC = 402.0f;
    descriptor.field_100 = 303.0f;
    descriptor.field_104 = 0.101000004f;
    descriptor.field_108 = 0.198000014f;
    descriptor.field_10C = 45.0f;
    descriptor.field_110 = -0.655000031f;
    descriptor.field_114 = 0.308000028f;
    descriptor.field_118 = 20;
    descriptor.field_11A = 12;
    func_151994B8(0, &descriptor, 0xFF, 0);
}
void func_15197A7C();

void func_1506F524(s32 arg0) {
    func_15197A7C(D_800D154C);
}
void func_1506F54C(s32 arg0) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = D_800D154C;
    descriptor.field_008 = D_800D154C[0x3B];
    descriptor.field_009 = 13;
    descriptor.field_00C = 22.0f;
    descriptor.field_010 = 22.0f;
    descriptor.field_014 = 165.0f;
    descriptor.field_018 = 22.0f;
    descriptor.field_01C = 22.0f;
    descriptor.field_020 = 193.0f;
    descriptor.field_024 = 1.13800001f;
    descriptor.field_028 = 0.795000017f;
    descriptor.field_02C = 370.0f;
    descriptor.field_040 = 0.61500001f;
    descriptor.field_030 = 17.8000011f;
    descriptor.field_034 = 4.9000001f;
    descriptor.field_03E = 159;
    descriptor.field_038 = 0;
    descriptor.field_039 = -1;
    descriptor.field_03A = 0;
    descriptor.field_03B = 0;
    descriptor.field_03C = 0;
    descriptor.field_03D = 0;
    descriptor.field_044 = -191.0f;
    descriptor.field_048 = 7.8499999f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 15;
    descriptor.field_054 = 1;
    descriptor.field_050 = 60;
    descriptor.field_051 = 255;
    descriptor.field_052 = 235;
    descriptor.field_053 = 82;
    descriptor.field_058 = 0.00289999996f;
    descriptor.field_05C = 0.00234999997f;
    descriptor.field_060 = 35;
    descriptor.field_062 = 10;
    descriptor.field_064 = 0.802000046f;
    descriptor.field_06C = 0.367000014f;
    descriptor.field_068 = 0.589000046f;
    descriptor.field_070 = 0.307000011f;
    descriptor.field_074 = 0.614000022f;
    descriptor.field_078 = 0.299000025f;
    descriptor.field_07C = 0.0f;
    descriptor.field_080 = 0.738000035f;
    descriptor.field_084 = 0.962646008f;
    descriptor.field_088 = 0.961867988f;
    descriptor.field_08C = 15;
    descriptor.field_08E = 17;
    descriptor.field_090 = 0.369000018f;
    descriptor.field_094 = 80;
    descriptor.field_095 = 80;
    descriptor.field_098 = 0.0240000002f;
    descriptor.field_09C = 22.0f;
    descriptor.field_0A0 = 58.0f;
    descriptor.field_0A4 = 212.0f;
    descriptor.field_0A8 = 0.200000003f;
    descriptor.field_0AC = 0.105000004f;
    descriptor.field_0B0 = 3;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 25;
    descriptor.field_0BA = 10;
    descriptor.field_0BC = 6.0f;
    descriptor.field_0C0 = 10.0f;
    descriptor.field_0C4 = 0.300000012f;
    descriptor.field_0C8 = 0.200000003f;
    descriptor.field_0CC = 37.0f;
    descriptor.field_0D0 = 0.751000047f;
    descriptor.field_0D4 = 0.322000027f;
    descriptor.field_0D8 = 80;
    descriptor.field_0DA = 80;
    descriptor.field_0DC = 15;
    descriptor.field_0DE = 17;
    descriptor.field_0E0 = 22.0f;
    descriptor.field_0E4 = 130.0f;
    descriptor.field_0E8 = 306.0f;
    descriptor.field_0EC = 0.208000004f;
    descriptor.field_0F0 = 0.193000004f;
    descriptor.field_0F4 = 35;
    descriptor.field_0F6 = 15;
    descriptor.field_0F8 = 80;
    descriptor.field_0FA = 100;
    descriptor.field_0FC = 198.0f;
    descriptor.field_100 = 102.0f;
    descriptor.field_104 = 0.0400000028f;
    descriptor.field_108 = 0.0400000028f;
    descriptor.field_10C = 89.0f;
    descriptor.field_110 = -0.495000035f;
    descriptor.field_114 = 0.443000019f;
    descriptor.field_118 = 15;
    descriptor.field_11A = 17;
    func_151994B8(0, &descriptor, 0xFF, 0);
}
/* Call context: func_1519EF70: unique active project prototype */
void func_1519EF70(s32, s32, s32);

void func_1506F8C0(s32 arg0) {
    func_1519EF70((s32) D_800D154C, 0, 0);
}
f32 func_150ADA68(void);
extern f32 D_80099E98;

void func_1506F8F0(s32 arg0) {
    register f32 random;

    random = func_150ADA68();
    arg0 = (s32)D_800D154C;
    func_150E2EA4(arg0, *(u8 *)(arg0 + 0x3B), 0x14, -1, 482.0f,
                  -127.0f, -45.0f, D_80099E98, -211.0f, -114.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}
void func_1506F9C0(s32 arg0) {
    register f32 random;

    random = func_150ADA68();
    arg0 = (s32)D_800D154C;
    func_150E2EA4(arg0, *(u8 *)(arg0 + 0x3B), 0x14, -1, 241.0f,
                  -127.0f, -45.0f, 418.0f, -211.0f, -114.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}
extern f32 D_80099E9C;

void func_1506FA90(s32 arg0) {
    register f32 random;

    random = func_150ADA68();
    arg0 = (s32)D_800D154C;
    func_150E2EA4(arg0, *(u8 *)(arg0 + 0x3B), 0x1A, -1, -181.0f,
                  -218.0f, -1.0f, D_80099E9C, -584.0f, -2.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  0, 0.0f);
}
u8 func_151044F4(void);
void func_151C6A28(u8 *, u8, u8, s32);
void *func_151C62D0(u8 *, s32, u8, s32, s16, u8, s32);

void func_1506FB60(s32 arg0) {
    if (func_151044F4() != 0) {
        func_151C6A28(D_800D154C, arg0 - 0x13, 0xFF, 0);
        return;
    }
    func_151C62D0(D_800D154C, (arg0 - 0x13) & 0xFF, 0, 0, -1, 0xFF, 0);
}
void func_151A0A10(u8 *, s16, u8, s32);

void func_1506FBE8(s32 arg0) {
    func_151A0A10(D_800D154C, 0x46, 0xFF, 0);
}
void func_1506FC1C(s32 arg0) {
    func_151A0A10(D_800D154C, 0x28, 0xFF, 0);
}
void func_1506FC50(s32 arg0) {
    func_1519E688();
}
void func_1519E6BC(u8 *arg0);

void func_1506FC74(s32 arg0) {
    func_1519E6BC(D_800D154C);
}
void func_150B3AB0();

void func_1506FC9C(s32 arg0) {
    func_150B3AB0(D_800D154C, 0xFF);
}
void *func_15196438(void *arg0, s32 arg1, u8 arg2, s32 arg3);

void func_1506FCC8(s32 arg0) {
    func_15196438(D_800D154C, 6, 0xFF, 0);
}
void func_1506FCFC(s32 arg0) {
    func_15196438(D_800D154C, 5, 0xFF, 0);
}
f32 func_150ADA68(void);
extern f32 D_80099EA0;

void func_1506FD30(s32 arg0) {
    register f32 random;

    random = func_150ADA68();
    func_150E2EA4((s32)D_800D154C, *(u8 *)((s32)D_800D154C + 0x3B), 1, -1,
                  0.0f, 0, D_80099EA0, 0.0f, 0, 414.0f,
                  3, 3, 5, 20.0f, (random * 10.0f) + 40.0f,
                  1, 50.0f);
}
void func_151AABC4(u8 *arg0, s32 arg1);

void func_1506FDF0(s32 arg0) {
    func_151AABC4(D_800D154C, 0);
}
void func_1506FE1C(s32 arg0) {
    func_151AABC4(D_800D154C, 1);
}

void func_1506FE48(s32 arg0) {
    func_151AABC4(D_800D154C, 0);
}
/* Call context: func_151AABC4: unique active project prototype */

void func_1506FE74(s32 arg0) {
    func_151AABC4(D_800D154C, 1);
}
/* Call context: func_151AABC4: unique active project prototype */

void func_1506FEA0(s32 arg0) {
    func_151AABC4(D_800D154C, 2);
}
/* Call context: func_151AABC4: unique active project prototype */

void func_1506FECC(s32 arg0) {
    func_151AABC4(D_800D154C, 3);
}
/* Call context: func_151AB920: unique active project prototype */
void func_151AB920(s32, s32);

void func_1506FEF8(s32 arg0) {
    func_151AB920((s32) D_800D154C, 0);
}
/* Call context: func_151AB920: unique active project prototype */

void func_1506FF24(s32 arg0) {
    func_151AB920((s32) D_800D154C, 1);
}

void func_1506FF50(s32 arg0) {
    func_151AB930(D_800D154C);
}
void func_150CBF80(void *arg0, u8 arg1, s32 arg2, u8 arg3);

void func_1506FF78(s32 arg0) {
    func_150CBF80(D_800D154C, 0, 1, 0xFF);
}
void func_1506FFAC(s32 arg0) {
    func_150CBF80(D_800D154C, 1, 1, 0xFF);
}
void func_1506FFE0(s32 arg0) {
    func_150CBF80(D_800D154C, 2, 1, 0xFF);
}
void func_150CA150(u8 *arg0);

void func_15070014(s32 arg0) {
    func_150CA150(D_800D154C);
}
void func_151B01B8(void *, void *);
void *func_151B09BC(void *, u8 *, s16, u8, s32);

void func_1507003C(s32 arg0) {
    func_151B01B8(D_800D154C, 0);
    func_151B09BC(D_800D154C, 0, 0x3E8, 0xFF, 0);
}
void func_151AECA0(u8 *arg0, s32 arg1, s32 arg2);

void func_15070084(s32 arg0) {
    func_151AECA0(D_800D154C, 0xFF, 1);
}
void func_151B03B8(u8 *arg0, s32 arg1, s32 arg2);

void func_150700B4(s32 arg0) {
    func_151B03B8(D_800D154C, 0xFF, 1);
}
void func_15193660(u8 *arg0, u8 arg1, s32 arg2);

void func_150700E4(s32 arg0) {
    func_15193660(D_800D154C, 0xFF, 1);
}

void func_15070114(s32 arg0) {
    func_151937F4(D_800D154C, 0xFF, 1);
}
extern s32 D_800BE9F0;
void func_151C0698(u8 *, s32, s32 *, u8, u8, s32);
void func_15070144(s32 arg0) {
    struct { s32 flags; u8 *owner; s32 zero8; s32 zeroC; } packet;
    s32 var_v0;
    u8 *owner;

    owner = D_800D154C;
    packet.flags = 1;
    packet.zero8 = 0;
    packet.zeroC = 0;
    packet.owner = owner;
    if (D_800BE9F0 == 0x2B) {
        var_v0 = 3;
    } else {
        var_v0 = 0;
    }
    func_151C0698(owner, 0, &packet.flags, var_v0, 0xFF, 1);
    func_151C1FB8(D_800D154C);
}
void func_151C5280(void *arg0, u8 arg1, s32 arg2);

void func_150701C4(s32 arg0) {
    func_151C5280(D_800D154C, 0xFF, 1);
}
void func_151C9740(u8 *arg0, u8 arg1, s32 arg2);

void func_150701F4(s32 arg0) {
    func_151C9740(D_800D154C, 0xFF, 1);
}
typedef struct {
    u8 type;
    s8 neg_one;
    s16 lifetime;
    s8 zero;
} Game981E0Descriptor;

s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void func_15070224(s32 arg0) {
    Game981E0Descriptor descriptor;
    s32 position[3];

    descriptor.type = 3;
    descriptor.neg_one = -1;
    descriptor.lifetime = (func_150ADA20() % 5U) + 4;
    descriptor.zero = 0;
    position[0] = (s32)*(f32 *)(D_800D154C + 0x14);
    position[1] = (s32)*(f32 *)(D_800D154C + 0x18);
    position[2] = (s32)*(f32 *)(D_800D154C + 0x1C);
    func_151602C0((u8 *)&descriptor, position,
                  (func_150ADA20() % 3U) + 4,
                  0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 1);
}
typedef struct Game981E0CopiedVector {
    f32 values[3];
} Game981E0CopiedVector;

s32 *func_1507515C(s32);
void func_1506CE6C(void);
void func_15145EA4(s32 *, s32 *, s32, s32);
void func_151C1860(void *, u8, s32);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
extern Game981E0CopiedVector D_80099B70, D_80099B7C;
extern f32 D_80099EA4, D_80099EA8;
extern s8 D_800E0BCE[];
extern u8 D_800BE616;

typedef struct Game981E0NestedState {
    u8 pad0[0x12];
    s16 unk_12;
    u8 unk_14[0x10];
    s16 unk_24;
    u8 unk_26[0xF4];
    s8 field_11A;
    u8 unk_11B[0xD];
    u8 unk_128;
    u8 unk_129[0x3];
    u16 unk_12C;
    u8 unk_12E[0x69];
    u8 unk_197;
} Game981E0NestedState;

void func_15070300(s32 arg0) {
    u8 active;
    Game981E0ActorRecord *owner;
    u8 mode;
    Game981E0ActorRecord *partner;
    Game981E0ActorRecord *self;
    struct { s32 flags; Game981E0ActorRecord *owner; Game981E0ActorRecord *partner; u8 *source; } request;
    Game981E0CopiedVector input;
    Game981E0CopiedVector second;
    f32 ranges[2];
    f32 transformed[3];
    f32 *inputPointer;
    f32 *outputPointer;
    s32 index;
    u32 secondRandom;
    u32 firstRandom;

    self = (Game981E0ActorRecord *)D_800D154C;
    partner = NULL;
    if (self->unk_4 == 0x77) {
        s32 partnerIndex;

        mode = 1;
        owner = self;
        index = (u8)(owner - (Game981E0ActorRecord *)&D_800CC2D0);
        // RULE-EXCEPTION: compiler-deleted re-assignment, the dead re-fetch of self stops uopt forwarding owner = self into the
        // owner->unk_31C test, so the reference reloads owner from its home (0x15070394 lw t0,168(sp)); without it 720 (+1 t-reg cascade)
        self = (Game981E0ActorRecord *)D_800D154C;
        if (index < 2 && (partnerIndex = D_800E0BCE[index]) != 0) {
            active = 1;
            partner = &((Game981E0ActorRecord *)&D_800CC2D0)[partnerIndex];
        } else if (owner->unk_31C->unk_197 != 0) {
            active = 1;
        } else {
            active = 0;
        }
    } else if (self->unk_4 == 0x28) {
        owner = (Game981E0ActorRecord *)func_1507515C((s32)self);
        mode = 0;
        if (owner->unk_31C->unk_197 != 0) {
            active = 1;
        } else {
            active = 0;
        }
    } else {
        return;
    }
    func_151C1FB8(owner);
    if (partner != NULL) {
        func_151C1FB8(partner);
    }
    if (D_800BE616 != 0) {
        self = (Game981E0ActorRecord *)D_800D154C;
        if (self->unk_31C->unk_128 & 0x10) {
            D_800D1580 = 10;
            mode = 2;
            self->unk_31C->unk_12C--;
        } else {
            D_800D1580 = 9;
        }
    } else {
        D_800D1580 = 5;
    }
    if (active != 0) {
        request.flags = 3;
        request.owner = owner;
        request.partner = partner;
        request.source = D_800D154C;
        func_151C0698((u8 *)owner, (s32)partner, &request.flags, mode, 0xFF, 1);
    } else {
        func_1506CE6C();
    }
    self = (Game981E0ActorRecord *)D_800D154C;
    if (self->field_1D4 != NULL && (self->unk_74 & 0xF) != 0xF) {
        input = D_80099B70;
        second = D_80099B7C;
        ranges[0] = func_150ADA68() * 30.0f + 40.0f;
        ranges[1] = func_150ADA68() * D_80099EA4 + D_80099EA8;
        inputPointer = input.values;
        outputPointer = transformed;
        func_15145EA4((s32 *)&inputPointer, (s32 *)&outputPointer,
                      (s32)((Game981E0ActorRecord *)D_800D154C)->field_1D4 + 0x100, 1);
        firstRandom = func_150ADA20();
        secondRandom = func_150ADA20();
        func_15102B38((s32)D_800D154C, 4, (s32)&input, (s32)&second,
                      ranges, firstRandom % 5U + 5, secondRandom % 56U + 200,
                      func_150ADA68() * 510.0f + 1296.0f,
                      (s32)transformed, 0xFF, 0, -1, 0xFF, 1);
        func_151C1860(transformed, 0xFF, 1);
    }
}

void func_150EEE00(u8 *arg0, s32 arg1, s32 arg2);

void func_15070690(s32 arg0) {
    func_150EEE00(D_800D154C, (arg0 - 0x3E) & 0xFF, arg0);
}
void func_150EEF40(u8 *arg0, s32 arg1, s32 arg2);

void func_150706C4(s32 arg0) {
    func_150EEF40(D_800D154C, (arg0 - 0x3E) & 0xFF, arg0);
}
typedef struct {
    u8 pad_0[0x94];
    s32 flags_94;
} Game981E0ActionState;

void *func_150F03F8(Game981E0ActionState *, s32, s32, s32);

void func_150706F8(s32 arg0) {
    s32 var_v0;
    Game981E0ActionState *temp_a0;

    temp_a0 = (Game981E0ActionState *)D_800D154C;
    var_v0 = temp_a0->flags_94;
    if (!(var_v0 & 0x10)) {
        func_150F03F8(temp_a0, 0, 0xFF, 1);
        temp_a0 = (Game981E0ActionState *)D_800D154C;
        var_v0 = temp_a0->flags_94;
    }
    if (!(var_v0 & 8)) {
        func_150F03F8(temp_a0, 1, 0xFF, 1);
    }
}
s32 func_150EBEC0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3);

void func_15070760(s32 arg0) {
    func_150EBEC0(D_800D154C, 0, 0xFF, 1);
}
void func_15070794(s32 arg0) {
    func_150EBEC0(D_800D154C, 1, 0xFF, 1);
}

void func_150707C8(s32 arg0) {
    func_150FDDA0(D_800D154C, 0xFF, 1);
}

void func_150707F8(s32 arg0) {
    func_150FDF38(D_800D154C, 0xFF, 1, 0, 0);
}

void func_15070830(s32 arg0) {
    func_150FE320(D_800D154C, 0xFF, 1);
}

void func_15070860(s32 arg0) {
    func_150FE49C(D_800D154C, 0xFF, 1, 0, 0);
}

void func_15070898(s32 arg0) {
    Game981E0FlameDescriptor descriptor;

    descriptor.field_004 = D_800D154C;
    descriptor.field_008 = D_800D154C[0x3B];
    descriptor.field_009 = 9;
    descriptor.field_00C = -4.73400116f;
    descriptor.field_010 = -111.957596f;
    descriptor.field_014 = 33.4733963f;
    descriptor.field_018 = -8.83799744f;
    descriptor.field_01C = -159.75f;
    descriptor.field_020 = 33.4733963f;
    descriptor.field_024 = 0.277999997f;
    descriptor.field_028 = 0.828000069f;
    descriptor.field_02C = 312.0f;
    descriptor.field_040 = 0.324999988f;
    descriptor.field_030 = 7.0999999f;
    descriptor.field_034 = 5.0f;
    descriptor.field_03E = 0xB4;
    descriptor.field_038 = -1;
    descriptor.field_039 = 1;
    descriptor.field_03A = -1;
    *(s8 *)&descriptor.field_03B = -1;
    *(s8 *)&descriptor.field_03C = -1;
    *(s8 *)&descriptor.field_03D = -1;
    descriptor.field_044 = -232.0f;
    descriptor.field_048 = 9.06999969f;
    descriptor.field_04C = -1;
    descriptor.field_000 = 0xF;
    descriptor.field_054 = 0x11;
    descriptor.field_050 = 0x3C;
    descriptor.field_051 = 0xFF;
    descriptor.field_052 = 0xEB;
    descriptor.field_053 = 0x52;
    descriptor.field_058 = 0.00688999984f;
    descriptor.field_05C = 0.0103799999f;
    descriptor.field_060 = 0x19;
    descriptor.field_062 = 0xA;
    descriptor.field_064 = 0.367000014f;
    descriptor.field_06C = 0.256000012f;
    descriptor.field_068 = 0.350000024f;
    descriptor.field_070 = 0.205000013f;
    descriptor.field_074 = 0.776000023f;
    descriptor.field_078 = 0.811000049f;
    descriptor.field_07C = 0.125f;
    descriptor.field_080 = 1.31100011f;
    descriptor.field_084 = 0.935118973f;
    descriptor.field_088 = 0.943452001f;
    descriptor.field_08C = 0xC;
    descriptor.field_08E = 0x15;
    descriptor.field_090 = 0.307000011f;
    descriptor.field_094 = 0x50;
    descriptor.field_095 = 0x50;
    descriptor.field_098 = 0.00200000009f;
    descriptor.field_09C = -8.83799744f;
    descriptor.field_0A0 = -159.75f;
    descriptor.field_0A4 = 33.4733963f;
    descriptor.field_0A8 = 0.300000012f;
    descriptor.field_0AC = 0.401000023f;
    descriptor.field_0B0 = 4;
    descriptor.field_0B4 = 2;
    descriptor.field_0B8 = 0x1A;
    descriptor.field_0BA = 0x10;
    descriptor.field_0BC = 6.0f;
    descriptor.field_0C0 = 5;
    descriptor.field_0C4 = 0.300000012f;
    descriptor.field_0C8 = 0.300000012f;
    descriptor.field_0CC = 50.0f;
    descriptor.field_0D0 = 0.0f;
    descriptor.field_0D4 = 0.712000012f;
    descriptor.field_0D8 = 0x50;
    descriptor.field_0DA = 0x78;
    descriptor.field_0DC = 0xF;
    descriptor.field_0DE = 0x11;
    descriptor.field_0E0 = -8.83799744f;
    descriptor.field_0E4 = -159.75f;
    descriptor.field_0E8 = 33.4733963f;
    descriptor.field_0EC = 0.204000011f;
    descriptor.field_0F0 = 0.504000008f;
    descriptor.field_0F4 = 0x1E;
    descriptor.field_0F6 = 0xF;
    descriptor.field_0F8 = 0x50;
    descriptor.field_0FA = 0x50;
    descriptor.field_0FC = 140.0f;
    descriptor.field_100 = 182.0f;
    descriptor.field_104 = 0.160000011f;
    descriptor.field_108 = 0.113000005f;
    descriptor.field_10C = 42.0f;
    descriptor.field_110 = -0.518000007f;
    descriptor.field_114 = 0.376000017f;
    descriptor.field_118 = 0xA;
    descriptor.field_11A = 0x19;
    func_151994B8(0, &descriptor, 0xFF, 0);
}
void func_15199834();

void func_15070C18(s32 arg0) {
    func_15199834(D_800D154C);
}
void func_15070C40(u8 arg0);

void func_15103E40(struct127 *, struct127 *, struct17 *, u8, s32, s32, s32);

void func_15070C40(u8 arg0) {
    struct17 tmp;
    struct127 *a1 = (struct127 *)D_800D154C;

    tmp.unk0 = a1->x_position;
    tmp.unk4 = a1->y_position;
    tmp.unk8 = a1->z_position;
    func_15103E40(
        a1->unk124 ? &((struct127 *)&D_800CC2D0)[a1->unk124 - 1] : a1,
        a1, &tmp, arg0, 0, 0xFF, 0);
}
void func_15070CDC(s32 arg0) {
    func_15070C40(1);
}
void func_15070D00(s32 arg0) {
    func_15070C40(0);
}

extern Game981E0CopiedVector D_80099B88;
extern Game981E0CopiedVector D_80099B94;
extern f32 D_80099F2C;
void func_15143134(f32 *, f32 *, s32);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_15070D24(s32 arg0) {
    Game981E0CopiedVector input;
    Game981E0CopiedVector second;
    f32 ranges[2];
    f32 transformed[3];
    Game981E0Descriptor descriptor;
    s32 position[3];

    input = D_80099B88;
    second = D_80099B94;
    if ((*(s32 *)(D_800D154C + 0x1D4) != 0) &&
        ((D_800D154C[0x74] & 0xF) != 0xF)) {
        ranges[0] = func_150ADA68() * 101.0f + 151.0f;
        ranges[1] = func_150ADA68() * 4.0f + 4.0f;
        func_15143134(input.values, transformed,
                      *(s32 *)(D_800D154C + 0x1D4) + 0x40);
        func_15102B38((s32)D_800D154C, 1, (s32)&input, (s32)&second,
                      ranges, func_150ADA20() % 6U + 5,
                      func_150ADA20() % 156U + 100,
                      func_150ADA68() * 2496.0f + D_80099F2C,
                      (s32)transformed, 0xFF, 0, -1, 0xFF, 0);
        descriptor.type = 3;
        descriptor.neg_one = -1;
        descriptor.lifetime = func_150ADA20() % 6U + 10;
        descriptor.zero = 0;
        position[0] = (s32)transformed[0];
        position[1] = (s32)transformed[1];
        position[2] = (s32)transformed[2];
        func_151602C0((u8 *)&descriptor, position,
                      func_150ADA20() % 201U + 55,
                      0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0);
    }
}
void func_15070F60(s32 arg0);

extern Game981E0CopiedVector D_80099BA0, D_80099BAC;
void func_151D5334(f32 *, f32, f32, f32, u8, u8, s32);

void func_15070F60(s32 arg0) {
    Game981E0CopiedVector input;
    Game981E0CopiedVector second;
    f32 ranges[2];
    Vec3f transformed;
    Game981E0Descriptor descriptor;
    s32 position[3];

    input = D_80099BA0;
    second = D_80099BAC;
    if ((*(s32 *)(D_800D154C + 0x1D4) != 0) &&
        ((D_800D154C[0x74] & 0xF) != 0xF)) {
        ranges[0] = func_150ADA68() * 180.0f + 150.0f;
        ranges[1] = 2.0f * func_150ADA68() + 2.5f;
        func_15143134(input.values, (f32 *)&transformed,
                      *(s32 *)(D_800D154C + 0x1D4) + ((((u8 *)&arg0)[3] != 0 ? 1 : 2) << 6));
        func_15102B38((s32)D_800D154C, ((u8 *)&arg0)[3] != 0 ? 1 : 2,
                      (s32)&input, (s32)&second, ranges,
                      func_150ADA20() % 5U + 5,
                      func_150ADA20() % 156U + 100,
                      func_150ADA68() * 4000.0f + 4000.0f,
                      (s32)&transformed, 0xFF, 0, -1, 0xFF, 0);
        descriptor.type = 3;
        descriptor.neg_one = -1;
        descriptor.lifetime = func_150ADA20() % 5U + 3;
        descriptor.zero = 0;
        position[0] = (s32)transformed.x;
        position[1] = (s32)transformed.y;
        position[2] = (s32)transformed.z;
        func_151602C0((u8 *)&descriptor, position,
                      func_150ADA20() % 201U + 55,
                      0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0xFF, 0);
        func_151D5404(&transformed, 506.0f, 1013.0f,
                      0.0009871669f, 0xF, 0x14, 0xFF, 0);
        func_151D5334((f32 *)&transformed, 506.0f, 1013.0f,
                      0.0009871669f, 5, 0xFF, 0);
    }
}
void func_15071230(s32 arg0) {
    func_15070F60(0);
}
void func_15071254(s32 arg0) {
    func_15070F60(1);
}
struct Game128D70Actor;
void func_150FC438(struct Game128D70Actor *arg0, struct Game128D70Actor *arg1, u8 arg2, u8 arg3);

void func_15071278(s32 arg0) {
    func_150FC438((struct Game128D70Actor *)D_800D154C, 0, 1, D_800D154C[0x85]);
}
void func_150FE860(u8 *, s32, s32);
void *func_151D8868(s8 *, s32, u8, s32);

void func_150712AC(s32 arg0) {
    struct {
        s8 field_0;
        s8 pad1;
        s16 field_2;
        s8 field_4;
        s8 field_5;
        s8 field_6;
    } packet;

    func_150FE860(D_800D154C, 0xFF, 1);
    if (*(void **)((u8 *)D_800D154C + 0x318) != 0) {
        packet.field_0 = 1;
        packet.field_2 = (s16) ((func_150ADA20() % 7U) + 0xA);
        packet.field_5 = (s8) (1 << *(u8 *)((u8 *)*(void **)((u8 *)D_800D154C + 0x318) + 0x23D));
        packet.field_4 = (s8) ((func_150ADA20() % 7U) + 2);
        packet.field_6 = -1;
        func_151D8868(&packet.field_0, 0, 0xFF, 1);
    }
}
u8 func_151044F4(void);
void func_150FED30(u8 *, s32, s32);
void func_150FF084(u8 *, s32, s32);

void func_15071360(s32 arg0) {
    struct {
        s8 field_0;
        s8 pad1;
        s16 field_2;
        s8 field_4;
        s8 field_5;
        s8 field_6;
    } packet;

    if (func_151044F4() != 0) {
        func_150FF084(D_800D154C, 0xFF, 1);
    } else {
        func_150FED30(D_800D154C, 0xFF, 1);
    }
    if (*(void **)((u8 *)D_800D154C + 0x318) != 0) {
        packet.field_0 = 1;
        packet.field_2 = (s16)((func_150ADA20() % 5U) + 0xF);
        packet.field_5 = (s8)(1 << *(u8 *)((u8 *)*(void **)((u8 *)D_800D154C + 0x318) + 0x23D));
        packet.field_4 = (s8)((func_150ADA20() & 3) + 3);
        packet.field_6 = -1;
        func_151D8868(&packet.field_0, 0, 0xFF, 1);
    }
}
void func_150FF840(u8 *, u8, u8, u8, s32);

void func_15071434(s32 arg0) {
    func_150FF840(D_800D154C, 1, 0, 0xFF, 1);
}
void func_15071470(s32 arg0) {
    func_150FF840(D_800D154C, 0, 0, 0xFF, 1);
}
void func_150714AC(s32 arg0) {
    func_150FF840(D_800D154C, 0, 1, 0xFF, 1);
}
void func_151D5714(void *, void *, void *, u8, f32, u8, s32);
extern u8 D_80088BB0;
extern u8 D_800A2148;
extern u8 D_800A2154;

void func_150714E8(s32 arg0) {
    func_151D5714(D_800D154C, &D_800A2148, &D_800A2154, D_80088BB0, 1.0f, 0xFF, 1);
}
extern void func_151D4668(void *arg0);
void func_151D469C(u8 *, u8, s16, u8, s32);

void func_15071544(s32 arg0) {
    func_151D4668(D_800D154C);
    func_151D469C(D_800D154C, 4, 0x78, 0xFF, 1);
}
void func_1507158C(s32 arg0) {
    func_151D4668(D_800D154C);
    func_151D469C(D_800D154C, 2, 0x78, 0xFF, 1);
}
void func_150715D4(s32 arg0) {
    func_151D4668(D_800D154C);
    func_151D469C(D_800D154C, 3, 0x78, 0xFF, 1);
}
void func_1507161C(s32 arg0) {

}

void func_15071628(s32 arg0) {
    func_151D0058(D_800D154C, arg0 - 0x55, 0xFF, 1);
}

void func_15071668(s32 arg0) {
    func_151D0024(D_800D154C);
}
void func_150B60E0(void *, f32 *);
void func_150B5C38();

void func_15071690(s32 arg0) {
    f32 sp1C[3];

    if ((*(s32 *)((u8 *)D_800D154C + 0x1D4) != 0) && ((*(u8 *)((u8 *)D_800D154C + 0x74) & 0xF) != 0xF)) {
        func_150B60E0(D_800D154C, &sp1C[0]);
        func_150B5C38(&sp1C[0], 0xFF, 1);
    }
}

typedef struct {
    u8 pad0[0x14];
    Vec3f position;
} Game981E0PositionSource;


void func_150716EC(s32 arg0) {
    Vec3f position;
    Game981E0PositionSource *source;

    source = (Game981E0PositionSource *)D_800D154C;
    position.x = source->position.x;
    position.y = source->position.y;
    position.z = source->position.z;
    func_151D5404(&position, 1502.0f, 3000.0f, 0.00033333333f, 0xC, 0xF, 0xFF, 0);
}
void *func_15083E90(u8);
void func_150F0BEC(void *);
void func_150F10D4(void *);

void func_15071764(s32 arg0) {
    void *object;

    object = func_15083E90(0x12);
    if (object != 0) {
        func_150F0BEC(object);
        func_150F10D4(object);
        func_15161E24(object, 1, 2, 0x12C, 0x46, 0xFF, 0x82, 0, 0xFF, 1);
    }
}

void func_150717E0(s32 arg0) {
    struct {
        struct127 *ptr;
        u8 id;
        u8 pad[3];
    } sp20;
    void *temp_v0 = func_15083E90(0x12);
    if (temp_v0 != 0) {
        sp20.ptr = temp_v0;
        sp20.id = ((struct127 *)temp_v0)->unique_id;
        /* Both callees take pointers, but the integer address (s32)&sp20 is
         * what IDO saves once and reloads for the second call; a plain &sp20
         * is recomputed per call (CURRENT 300). */
        func_15131D4C((void *)(s32)&sp20, 0x43);
        func_151494E0((void *)(s32)&sp20, 0x43);
    }
}
void func_150F9BB0(u8 *arg0, u8 arg1, s32 arg2);

void func_15071830(s32 arg0) {
    func_150F9BB0(D_800D154C, 0xFF, 1);
}
void func_1519072C(u8 *arg0);

void func_15071860(s32 arg0) {
    func_1519072C(D_800D154C);
}
extern u8 D_80088B90;
extern f32 D_80099F30;
extern u8 D_800A1FB0;
extern u8 D_800A1FBC;

void func_15071888(s32 arg0) {
    func_151D5714(D_800D154C, &D_800A1FB0, &D_800A1FBC, D_80088B90, D_80099F30, 0xFF, 1);
}
void func_15143134(f32 *, f32 *, s32);
void func_151C329C(f32 *, u8, s32);
extern s32 D_80099BB8;
extern f32 D_800A5480[];

void func_150718E4(s32 arg0) {
    struct {
        s32 seed;
        f32 vector[3];
    } packet;

    packet.seed = D_80099BB8;
    if ((*(s32 *)(D_800D154C + 0x1D4) != 0) ||
        ((*(u8 *)(D_800D154C + 0x74) & 0xF) == 0xF)) {
        func_15143134(&D_800A5480[0], packet.vector,
                      *(s32 *)(D_800D154C + 0x1D4) +
                      (((u8 *)&packet.seed)[func_150ADA20() & 3] << 6));
        packet.vector[1] = *(f32 *)(D_800D154C + 0x180) + 20.0f;
        func_151C329C(packet.vector, 0xFF, 1);
    }
}
void func_150FA520(u8 *arg0, u8 arg1, u8 arg2, s32 arg3);

void func_15071998(s32 arg0) {
    func_150FA520(D_800D154C, 0, 0xFF, 1);
}
void func_150719CC(s32 arg0) {
    func_150FA520(D_800D154C, 1, 0xFF, 1);
}
void func_15071A00(s32 arg0) {
    func_150FA520(D_800D154C, 2, 0xFF, 1);
}
void func_151D09A8(u8 *arg0, u8 arg1, s32 arg2);

void func_15071A34(s32 arg0) {
    func_151D09A8(D_800D154C, 0xFF, 1);
}
void func_1504715C(void *, void *);
void func_15143134(f32 *, f32 *, s32);
void func_151DC484(f32 *, void *, u8, u8, s32);
extern f32 D_80099BBC;

void func_15071A64(s32 arg0) {
    struct {
        u8 packet[0x24];
        f32 result;
        u8 pad[8];
    } locals;

    if (!(func_150ADA20() & 1) &&
        (*(s32 *)((u8 *)D_800D154C + 0x1D4) != 0) &&
        ((*(u8 *)((u8 *)D_800D154C + 0x74) & 0xF) != 0xF) &&
        (*(u8 *)((u8 *)&D_800CC2D0 + 0x104) != 0) &&
        (*(u8 *)((u8 *)&D_800CC2D0 + 0x1CA) > 0)) {
        func_1504715C(locals.packet, D_800D154C);
        func_15143134(&D_80099BBC, &locals.result,
                      *(s32 *)((u8 *)D_800D154C + 0x1D4) + 0x3C0);
        func_151DC484(&locals.result, locals.packet, 0, 0xFF, 1);
    }
}
typedef struct Game981E0EffectPoint {
    f32 values[3];
} Game981E0EffectPoint;

typedef struct Game981E0SmokeConfig {
    s32 kind;
    s32 count;
    Game981E0EffectPoint position;
    s16 zero14;
    s16 alpha;
    s16 minimum;
    s16 maximum;
    f32 size0;
    f32 size1;
    f32 range0;
    f32 range1;
    s16 lifetime;
    s16 rate;
    f32 value0;
    f32 value1;
    f32 value2;
} Game981E0SmokeConfig;

void func_151DC260(f32 *, void *, u8, u8, s32);
void func_15152190(void *, void *, void *, u32, f32, u8, u8, s32);
extern f32 D_80099BC8[3][3];
extern u8 D_80099BEC[];
extern u8 D_80099C04[];
extern f32 D_80099F34;
extern f32 D_80099F38;
extern f32 D_80099F3C;
extern f32 D_80099F40;
extern f32 D_80099F44;

void func_15071B18(s32 arg0) {
    Game981E0EffectPoint point;
    u8 collision[0x24];

    if ((*(s32 *)(D_800D154C + 0x1D4) != 0) &&
        ((D_800D154C[0x74] & 0xF) != 0xF)) {
        func_15143134(D_80099BC8[func_150ADA20() % 3U], point.values,
                      *(s32 *)(D_800D154C + 0x1D4) + 0x1C0);
        func_1504715C(collision, D_800D154C);
        if (func_150ADA20() & 1) {
            if (func_150ADA20() & 1) {
                func_151DC260(point.values, collision, 0, 0xFF, 1);
            } else {
                func_151DC484(point.values, collision, 0, 0xFF, 1);
            }
        }
        if (func_150ADA20() & 1) {
            Game981E0SmokeConfig config;

            config.kind = 8;
            config.count = 5;
            config.position = point;
            config.zero14 = 0;
            config.alpha = 0xFF;
            config.minimum = -0x40;
            config.maximum = 0x3C;
            config.size0 = 10.0f;
            config.size1 = 10.0f;
            config.lifetime = 0x19;
            config.rate = 0x14;
            config.range0 = D_80099F34;
            config.range1 = D_80099F38;
            config.value0 = D_80099F3C;
            config.value1 = D_80099F40;
            config.value2 = D_80099F44;
            func_15152190(&config, D_80099BEC, D_80099C04,
                          6, 25.0f, 0, 0xFF, 1);
        }
    }
}

void func_15071D08(s32 arg0) {
    func_150F2230(D_800D154C, 0xFF, 1);
}
extern void (*D_80086150[])(s32);

void func_15071D38(void) {
    void (*temp_v0)(s32);

    temp_v0 = D_80086150[D_800D1580];
    if (temp_v0 != 0) {
        temp_v0(D_800D1580);
    }
}
/* Call context: func_15071D38: unique active project prototype */
/* Call context: func_150721E8: unique active project prototype */
void * func_150721E8(void *);

void func_15071D78(void) {
    u8 *actor;
    u8 *saved;

    actor = func_150721E8(D_800D154C);
    if (actor != 0) {
        saved = D_800D154C;
        D_800D154C = actor;
        func_15071D38();
        D_800D154C = saved;
    }
}
void func_15071DC8(void) {
    func_15141A7C(D_800D154C, D_800D1580);
}
void func_15071DF4(void) {
    func_15192800(D_800D154C, D_800D1580);
}
void func_15071E20(void) {
    D_800D154C[0x247] = (s8)D_800D1580;
}
void func_15071E3C(void) {
    D_800D154C[0x248] = (s8)D_800D1580;
}
/* Call context: func_1505E650: unique active project prototype */

void func_15071E58(void) {
    D_800D1878 = (f32) (D_800D1580 & 0xFF);
    *(u16 *)((u8 *)D_800D154C + 0x244) = (u16) (((s32) D_800D1580 >> 8) & 0xFF);
    func_1505E650(D_800D154C, (s32) *(u16 *)((u8 *)D_800D154C + 0x244), 1.2f, 3.0f, D_800D1878, 0.0f, 0);
}
void func_15071ED4(void) {
    func_1505E650(D_800D154C, 0x59, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void func_15071F14(void) {
    func_1505E650(D_800D154C, 0x24, 1.0f, 3.0f, 0.0f, 0.0f, 0);
}
void func_15071F54(void) {
    func_1507C8E0(D_800D154C, D_800D1580);
}
extern u8 D_800C35EA;

void func_15071F80(void) {
    if (D_800C35EA == 1) {
        *(u8 *)((u8 *)D_800D154C + 0x138) = (u8) (*(u8 *)((u8 *)D_800D154C + 0x138) + 1);
    }
}
void func_15071FB0(void) {
    if (*(f32 *)((u8 *)D_800D154C + 0x28) == 0.0f) {
        *(s16 *)((u8 *)D_800D154C + 0x10C) = 0;
    }
}
/* Call context: func_1505E650: unique active project prototype */
extern f32 D_80099F48;
extern f32 D_800CC2F0;
extern f32 D_800CC2F4;
extern f32 D_800CC30C;
extern u16 D_800CC346;
extern s8 D_800CC351;
extern f32 D_800CC49C;
extern u8 D_800CC544;
extern void *D_800CC5E8;

void func_15071FDC(void) {
    Game981E0ActorRecord *base;
    Game981E0ActorRecord *entry;
    s32 found;
    s32 mode;
    s32 visible;
    s32 i;

    visible = 1;
    mode = 0x194;
    base = (Game981E0ActorRecord *)&D_800CC2D0;
    if (D_800D1580 == 0) {
        found = -1;
        entry = base;
        for (i = 0; i < 0x19; i++) {
            if (entry->field_65 == (D_800C3E78 + 1)) {
                found = i;
                break;
            }
            entry++;
        }
        if ((found + 1) != base->field_274) {
            return;
        }
        base->field_76 = *(u16 *)(D_800D154C + 0x76) + 0x8000;
        base->field_1CC = D_80099F48;
    } else {
        if (*(s32 *)(D_800D154C + 0x2E8) >= 0x71) {
            mode = 0x2E5;
            *(f32 *)(D_800D154C + 0x2E0) = 0.0f;
        } else {
            mode = 0x32;
            base->field_76 = *(u16 *)(D_800D154C + 0x76);
            if (*(u8 *)(D_800D154C + 0x251) != 0) {
                base->field_1CC = D_800CC2E8 + 800.0f;
            }
            visible = 0;
        }
        *(s32 *)(D_800D154C + 0x2E4) = 0x32;
    }
    *(f32 *)((u8 *)base + 0x20) = *(f32 *)(D_800D154C + 0x2D8);
    *(f32 *)((u8 *)base + 0x24) = *(f32 *)(D_800D154C + 0x2DC);
    *(f32 *)((u8 *)base + 0x3C) = *(f32 *)(D_800D154C + 0x2E0);
    *((u8 *)base + 0x81) = 1;
    func_1505E650((u8 *)base, mode & 0xFFFF, 1.0f, 2.0f, 6.0f, 0.0f, 0);
    *(s8 *)((u8 *)D_800CC5EC + 0x31) = visible;
    if (*(u8 **)((u8 *)base + 0x318) != 0) {
        *(s32 *)(*(u8 **)((u8 *)base + 0x318) + 0x5F0) |= 0x400;
    }
}
extern void func_1506160C(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);

void func_150721A4(void) {
    s32 red;
    s32 green;
    s32 blue;

    blue = D_800D1580 & 0xFF;
    green = (D_800D1580 >> 8) & 0xFF;
    red = (D_800D1580 >> 16) & 0xFF;
    func_1506160C(D_800D154C, red, blue, green, 0);
}
void *func_15072208(void *arg0, s32 arg1);

void *func_150721E8(void *arg0) {
    return func_15072208(arg0, 0);
}
extern u8 D_800CC335;
extern s32 D_800CC5FC;
extern s32 D_800D121C;

void *func_15072208(void *arg0, s32 arg1) {
    s32 id;
    s32 count;
    s32 i;

    id = (((u8 *)arg0 - (u8 *)&D_800CC2D0) / 0x32C) + 1;
    count = 0;
    for (i = 0; i < 25; i++) {
        if (id == ((u8 (*)[0x32C])&D_800CC2D0)[i][0x65]) {
            if (count == arg1) {
                return ((u8 (*)[0x32C])&D_800CC2D0)[i];
            }
            count++;
        }
    }
    return NULL;
}
void func_150722F0(void) {
    u8 *actor;
    s32 hi;
    s32 lo;

    actor = func_150721E8(D_800D154C);
    if (actor != 0) {
        hi = D_800D1580 >> 8;
        lo = D_800D1580 & 0xFF;
        func_1506160C(actor, 2, hi, lo, 0);
    }
}
void func_1507233C(void) {
    *(s32 *)(D_800D154C + 0x94) = ~(D_800D1580 | 1);
}
void func_15072360(void) {
    *(s32 *)((u8 *)D_800D154C + 0x94) = (s32) (*(s32 *)((u8 *)D_800D154C + 0x94) & ~D_800D1580);
}
void func_15072388(void) {
    *(s32 *)(D_800D154C + 0x94) |= D_800D1580;
}
/* Call context: func_15060F28: unique active project prototype */
/* Call context: func_15083E90: unique active project prototype */
void func_15060F28(u8 *, s32);
void * func_15083E90(u8);
extern u8 D_800D1583;

void func_150723AC(void) {
    u8 *temp_v0;

    temp_v0 = func_15083E90(D_800D1583);
    if (temp_v0 != 0) {
        func_15060F28(temp_v0, 0);
    }
}
/* Call context: func_15060F28: unique active project prototype */
/* Call context: func_15083E90: unique active project prototype */

void func_150723E0(void) {
    u8 *temp_v0;

    temp_v0 = func_15083E90(D_800D1583);
    if ((temp_v0 != 0) && (*(u8 *)((u8 *)temp_v0 + 0x65) != 0)) {
        func_15060F28(temp_v0, 0);
    }
}
typedef struct {
    u8 pad0[2];
    u8 field2;
    u8 pad3[0x2D];
} Game72420Entry;

typedef struct Game981E0ActorState {
    u8 unk_0[0x12];
    s16 unk_12;
    u8 unk_14[0x64];
    s8 unk_78;
    u8 unk_79[0xF7];
    f32 unk_170;
    u8 unk_174[0x24];
    u8 unk_198;
    u8 unk_199[2];
    s8 unk_19B;
    u16 unk_19C;
} Game981E0ActorState;

typedef struct {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0xF];
    f32 x, y, z;
    f32 unk_20;
    f32 unk_24;
    u8 pad28[0x13];
    u8 unk_3B;
    f32 unk_3C;
    u8 pad40[0x1C];
    s32 parameter;
    u8 pad60[5];
    u8 parent;
    u8 pad66[0x10];
    u16 unk_76;
    u8 pad78[2];
    u16 unk_7A;
    u8 pad7C[0x12];
    s16 unk_8E;
    u8 pad90[4];
    s32 flags;
    u8 pad98[0x69];
    u8 mode;
    u8 pad102[0x22];
    u8 owner;
    u8 unk_125;
    u8 pad126[0x19];
    u8 unk_13F;
    u8 pad140[0x8A];
    u8 unk_1CA;
    u8 pad1CB;
    f32 unk_1CC;
    u8 pad1D0[4];
    s32 unk_1D4;
    u8 pad1D8[0x4A];
    u8 child;
    u8 pad223[0xF];
    u8 value;
    u8 pad233[0xB1];
    s32 unk_2E4;
    u8 pad2E8[0x34];
    Game981E0ActorState *unk_31C;
    u8 pad320[0xC];
} Game72420Actor;


void func_1505F188(u8 *);
s32 func_15082A44(Game72420Entry *, s32, s32, s32, s32);
extern Game72420Entry *D_800D20FC;
extern u8 *D_800D210C;
extern u8 D_800BE616;

void func_15072420(void) {
    u8 *object;
    s32 value;
    s32 parameter;
    s32 index;
    s32 result;
    s32 enabled;
    Game72420Actor *actor;

    parameter = (D_800D1580 >> 8) & 0x7F;
    enabled = (D_800D1580 >> 15) & 1;
    value = (D_800D1580 >> 16) & 0xFF;
    result = func_15083E0C(D_800D1580);
    if (result != -1) {
        D_800D210C[result] = 0;
        index = result;
        if (!(value & 0x80)) {
            index = result;
            object = func_1505EEF4(result);
            if (object != 0) {
                func_15060F28(object, 0);
                func_1505F188(object);
            }
        }
        D_800D20FC[index].field2 = 0;
        result = func_15082A44(&D_800D20FC[index], index, 0, 0, 0);
        if (result != 0) {
            actor = (Game72420Actor *)&D_800CC2D0 + result - 1;
            if (actor != 0) {
                actor->parent = ((Game72420Actor *)D_800D154C - (Game72420Actor *)&D_800CC2D0) + 1;
                actor->parameter = parameter;
                if (enabled != 0) {
                    actor->mode = 0;
                } else {
                    actor->mode = 4;
                }
                actor->value = value & 0x7F;
                actor->owner = D_800C3E78 + 1;
                actor->x = ((Game72420Actor *)D_800D154C)->x;
                actor->y = ((Game72420Actor *)D_800D154C)->y;
                actor->z = ((Game72420Actor *)D_800D154C)->z;
                if (D_800BE616 != 0 && ((Game72420Actor *)D_800D154C)->kind == 0x53) {
                    ((Game72420Actor *)D_800D154C)->child = actor - (Game72420Actor *)&D_800CC2D0;
                }
                if (D_800BE9F0 == 0x3F && actor->kind == 0x16) {
                    actor->flags |= 2;
                }
            }
        }
    }
}
struct Game1E3050Data;
void func_151B5BA0(struct Game1E3050Data *, struct Game1E3050Data *);
extern u8 D_800BE616;

void func_1507266C(void) {
    typedef struct {
        u8 bytes[0x32C];
    } ActorSlot;
    s32 high_value;
    u8 value;
    u8 *actor;
    ActorSlot *slots;

    slots = (ActorSlot *)&D_800CC2D0;
    if ((D_800BE616 == 0) && (*(u8 *)((u8 *)D_800D154C + 0x222) == 0)) {
        return;
    }
    value = D_800D1580;
    high_value = D_800D1580 >> 16;
    actor = slots[*(u8 *)((u8 *)D_800D154C + 0x222)].bytes;
    actor[0x65] = D_800C3E78 + 1;
    *(s32 *)(actor + 0x5C) = high_value;
    actor[0x101] = 4;
    actor[0x104] = 0;
    actor[0x125] = 0xFF;
    *(s32 *)(actor + 0x218) = 0;
    *(s16 *)(actor + 0xE4) = 0;
    *(s16 *)(actor + 0xE6) = 0;
    actor[0x232] = value;
    *(f32 *)(actor + 0xEC) = 1.0f;
    *(f32 *)(actor + 0xF0) = 1.0f;
    *(f32 *)(actor + 0xDC) = 1.0f;
    *(f32 *)(actor + 0xE0) = 1.0f;
    func_151B5BA0((struct Game1E3050Data *) slots[D_800C3E78].bytes, (struct Game1E3050Data *) actor);
}
void func_15072740(void);

void func_15072740(void) {
    s32 value = D_800D1580 >> 16;
    u8 *record = (u8 *)&D_800CC2D0 + D_800D154C[0x222] * 0x32C;

    record[0x65] = D_800C3E78 + 1;
    *(s32 *)(record + 0x5C) = value;
    record[0x101] = 4;
}
extern f32 D_80099F4C;

void func_150727AC(void) {
    *(f32 *)(D_800D154C + 0x4C) = (f32) D_800D1580 * D_80099F4C;
    *(f32 *)(*(u8 **)(D_800D154C + 0x2D0) + 0x10) = *(f32 *)(D_800D154C + 0x4C);
}

void func_150727F0(void) {
    s32 i;

    for (i = 0; i < 25; i++) {
        if ((*(s32 *)((u8 (*)[0x32C])&D_800CC2D0)[i] != 0) && ((D_800C3E78 + 1) == ((u8 (*)[0x32C])&D_800CC2D0)[i][0x65])) {
            ((s32 *)((u8 (*)[0x32C])&D_800CC2D0)[i])[0x218 / 4] = 0;
            ((u8 (*)[0x32C])&D_800CC2D0)[i][0x232] = D_800D1580;
        }
    }
}
void func_15060F28(u8 *arg0, s32 arg1);

void func_15072918(void) {
    func_15060F28(D_800D154C, 0);
}
void func_15072940(void) {
    func_15060F28(D_800D154C, 1);
}
/* Call context: func_1505E650: unique active project prototype */

void func_15072968(void) {
    func_1505E650(D_800D154C, 0x2C, 1.5f, 12.0f, 0.0f, 0.0f, 0);
    *(s8 *)((u8 *)D_800D154C + 0x89) = 0x19;
}
void func_150729B4(void) {
    *(s32 *)(D_800D154C + 0x2E4) = D_800D1580;
}
void func_1507EB4C();

void func_150729D0(void) {
    *(s16 *)(*(u8 **)(D_800D154C + 0x31C) + 8) = 1;
    func_1507EB4C(D_800D154C, 0x15);
    func_1506B82C();
}
void func_15072A14(void) {
    *(s16 *)(*(u8 **)(D_800D154C + 0x31C) + 0x66) = 0;
    func_1507F640();
}
void func_15072A40(void) {
    *(s8 *)((u8 *)(*(void **)(D_800D154C + 0x31C)) + 0x19B) = 0;
    *(s8 *)((u8 *)(*(void **)(D_800D154C + 0x31C)) + 0x78) = 0;
    func_1507F640();
}
typedef struct {
    u8 pad0[0x1A9];
    u8 counter;
} Game981E0CounterState;

typedef struct {
    u8 pad0[0x31C];
    Game981E0CounterState *counter_state;
} Game981E0CounterOwner;

void func_15072A7C(void) {
    Game981E0CounterState *counter_state;

    counter_state = ((Game981E0CounterOwner *)D_800D154C)->counter_state;
    if (counter_state != 0) {
        counter_state->counter++;
        if ((u32)(func_150ADA20() & 7) <
            ((Game981E0CounterOwner *)D_800D154C)->counter_state->counter) {
            func_1505E650(D_800D154C, 0x18A, 1.0f, 4.0f, 0.0f, 0.0f, 0);
        }
    }
}

/* Call context: func_1505E650: unique active project prototype */

void func_15072AF8(void) {
    func_1505E650(D_800D154C, (*(u16 *)((u8 *)D_800D154C + 0x84) + 1) & 0xFFFF, 1.0f, 6.0f, 0.0f, 0.0f, 0);
}
#if 0 /* CONKER_DEFERRED_CANDIDATE func_15072B44 CURRENT (120) */
void func_15072B44(void) {
    s32 model;
    s32 next;

    next = -1;
    model = *(u16 *)(D_800D154C + 0x84);
    switch (model) {
    case 0x26F:
    case 0x270:
    case 0x271:
    case 0x272:
    case 0x273:
        next = model + 1;
        break;
    case 0x274:
        next = 0x26F;
        break;
    case 0x1D6:
        next = 0x1D7;
        break;
    case 0x1D7:
        next = 0x1D8;
        break;
    case 0x175:
        next = 0x177;
        break;
    case 0x176:
        next = 0x177;
        break;
    case 0x35:
        next = 0x3A;
        break;
    case 0x3F:
        next = 0x3A;
        break;
    case 0x1CD:
        next = 0x1CE;
        break;
    case 0x1CF:
        next = 0x1CE;
        break;
    case 0xFD:
        next = 0xFE;
        break;
    case 0x10A:
        next = 0x10A;
        break;
    case 0x12C:
        next = 0x12D;
        break;
    case 0x142:
        next = 0x12D;
        break;
    case 0x138:
        next = 0x3E;
        break;
    case 0x10C:
        if ((*(u8 **)(D_800D154C + 0x31C))[0x197] != 0) {
            next = 0x10A;
        } else {
            func_1507F640();
        }
        break;
    case 0x156:
        if ((*(u8 **)(D_800D154C + 0x31C))[0x197] != 0) {
            next = 0x157;
        } else {
            func_1507F640();
        }
        break;
    case 0x167:
        if ((*(u8 **)(D_800D154C + 0x31C))[0x197] != 0) {
            next = 0x165;
        } else {
            func_1507F640();
        }
        break;
    default:
        if (model == 0xBE || (model == 0xC1 &&
            !(*(s32 *)(*(u8 **)(D_800D154C + 0x31C) + 0x38) & 0x2000))) {
            next = 0xBF;
        }
        break;
    }
    if (next != -1) {
        func_1505E650(D_800D154C, next & 0xFFFF, 1.0f, 4.0f, 0.0f, 0.0f, 0);
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15072B44 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_981E0/func_15072B44.s")
void func_15072DA0(void) {
    *(u16 *)((u8 *)D_800D154C + 0x2F8) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x2F8) & 0xFFF8);
    *(u16 *)((u8 *)D_800D154C + 0x2F8) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x2F8) | D_800D1580);
}
/* Call context: func_15083568: unique active project prototype */
s32 func_15083568(void *, s32, f32, s32);

void func_15072DD8(void) {
    void *temp_v0;

    func_15083568(D_800D154C, D_800D1580, 1.0f, 0);
    temp_v0 = *(void **)((u8 *)D_800D154C + 0x31C);
    if ((temp_v0 != 0) && (*(u8 *)((u8 *)temp_v0 + 0x11A) == 1)) {
        *(u8 *)((u8 *)temp_v0 + 0x11A) = 2U;
    }
}
extern void func_150836CC(u8 *arg0, s32 arg1);

void func_15072E38(void) {
    u8 *temp_v0;

    func_150836CC(D_800D154C, D_800D1580);
    temp_v0 = *(u8 **)(D_800D154C + 0x31C);
    if (temp_v0 != 0) {
        temp_v0[0x11A] = 0;
    }
}
void func_15072E7C(void) {
    *(s16 *)(D_800D154C + 0x10C) = (s16)D_800D1580;
}
extern f32 D_800D1874;

void func_15072E98(void) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)D_800D154C + 0x2D0);
    *(f32 *)((u8 *)temp_v0 + 0x10) = (f32) (*(f32 *)((u8 *)temp_v0 + 0x10) * D_800D1874);
}
void func_15072EC0(void) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)((u8 *)D_800D154C + 0x2D0);
    if (*(f32 *)(temp_v0 + 0x10) < D_800D1874) {
        *(s16 *)((u8 *)D_800D154C + 0x10C) = 0;
    }
}
void func_15072EF4(void) {
    D_800D154C[0x104] = (s8)D_800D1580;
}
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
s32 func_150E1570(u8 *, f32, f32, f32, f32, f32, f32, s32, s32);
extern f32 D_8009A094;

void func_15072F10(void) {
    f32 x;
    f32 z;
    f32 y;
    s16 angle;

    angle = ((Game981E0ActorRecord *)D_800D154C)->unk_1D1 * 200;
    ((Game981E0ActorRecord *)D_800D154C)->unk_31C->unk_24--;
    func_1505A184(((Game981E0ActorRecord *)D_800D154C)->field_7A -
                      ((Game981E0ActorRecord *)D_800D154C)->unk_31C->unk_12,
                  2000.0f, angle * 0.005493164f, &x, &z, &y);
    x = x * D_8009A094 + ((Game981E0ActorRecord *)D_800D154C)->field_14;
    z = z * D_8009A094 + ((Game981E0ActorRecord *)D_800D154C)->field_1C;
    y = y * D_8009A094 + ((Game981E0ActorRecord *)D_800D154C)->field_18;
    func_150E1570(D_800D154C, ((Game981E0ActorRecord *)D_800D154C)->field_14,
                  ((Game981E0ActorRecord *)D_800D154C)->field_18 +
                      ((Game981E0ActorRecord *)D_800D154C)->unk_D6,
                  ((Game981E0ActorRecord *)D_800D154C)->field_1C, x, y, z, D_800C3E78, 0x12);
}
void func_1507304C(void) {
}
void func_15073054(void) {
    *(s16 *)(D_800D154C + 0x22E) = (s16)D_800D1580;
}

void func_15073070(void) {
}
void func_15073078(void) {
    func_1512D748(0, D_800D1580, 1);
}
void func_150730A4(void) {
    *(s8 *)((u8 *)D_800D154C + 0x1FF) = 3;
    *(s8 *)((u8 *)D_800D154C + 0x200) = (s8) D_800D1580;
}
void func_150730D0(void) {
    if (D_800D1580 == 1) {
        *(u16 *)((u8 *)D_800D154C + 0x2F8) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x2F8) | 0x100);
        return;
    }
    *(u16 *)((u8 *)D_800D154C + 0x2F8) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x2F8) & 0xFEFF);
}
u8 *func_1505ED34(void);
void func_151EFEB8(void *, s32);
void *func_1515D480(s32);
u8 *func_15158BD0(void *, u8, s32);
extern f32 D_8009A098;
extern u8 D_800C3E90;

u8 *func_15073118(u8 *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4,
                  f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9, s32 arg10) {
    Game981E0ActorRecord *actor;
    f32 matrix[4][4];
    f32 (*transform)[4];
    f32 x, y, z;
    s32 i;
    u16 angle;
    u32 index;

    actor = (Game981E0ActorRecord *)func_1505ED34();
    actor->field_24 = arg9;
    actor->field_20 = arg8;
    actor->field_3C = arg7;
    actor->field_83 = arg10;
    if (((Game981E0ActorRecord *)arg0)->field_1D4 != NULL && arg1 != -1) {
        transform = ((Game981E0ActorRecord *)arg0)->field_1D4[arg1];
        if (D_800C3E90 != 0) {
            func_151EFEB8(matrix, (s32)transform);
            transform = matrix;
        }
        func_150A7960(transform, arg3, arg4, arg5, &x, &y, &z);
    } else {
        x = ((Game981E0ActorRecord *)arg0)->field_14;
        y = ((Game981E0ActorRecord *)arg0)->field_18;
        z = ((Game981E0ActorRecord *)arg0)->field_1C;
    }
    actor->field_14 = x;
    actor->field_18 = y;
    actor->field_1C = z;
    angle = ((Game981E0ActorRecord *)arg0)->field_7A + arg6 * D_8009A098;
    actor->field_7A = angle;
    actor->field_76 = angle;
    actor->field_0 = 0x21;
    actor->field_125 = 0xFF;
    actor->field_F8 = 2;
    if (arg2 != 0x42) {
        actor->field_F8 = 0x100E;
    }
    actor->field_66 = ((Game981E0ActorRecord *)arg0)->field_66 & 0xC;
    actor->field_E4 = 10;
    actor->field_E6 = 10;
    actor->field_EC = 1.0f;
    actor->field_F0 = 1.0f;
    actor->field_DC = 1.0f;
    actor->field_E0 = 1.0f;
    actor->field_14C = 0.5f;
    actor->field_150 = 0.5f;
    if (arg2 == 0x1F) {
        actor->field_C8 = 10.0f;
    }
    actor->field_278 = arg2;
    actor->field_5 = 5;
    index = actor - (Game981E0ActorRecord *)&D_800CC2D0;
    actor->field_3B = 0xFF - index;
    func_15083568(actor, arg2, 1.0f, 0);
    for (i = 0; i <= D_80082FA0; i++) {
        actor->field_304[i] = func_1515D480(1);
    }
    if (actor->field_304[i - 1] != NULL) {
        actor->field_301 = 1;
    }
    actor->field_314 = func_1515D440();
    func_1514EC1C((s32)func_15158BD0(actor, 1, 0), (s32)actor, 0x13);
    return (u8 *)actor;
}
s32 func_15037698(s32, s32, s32, f32, f32, f32, f32 *, f32, s32, s32);
f32 func_150484A0(f32, f32);
u8 *func_15073118(u8 *, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern f32 D_8009A09C;
extern f32 D_8009A0A0;
extern f32 D_8009A0A4;
extern f32 D_8009A0A8;
extern f32 D_8009A0AC;
extern f32 D_8009A0B0;
extern f32 D_8009A0B4;
extern f32 D_8009A0B8;
extern f32 D_8009A0BC;
extern f32 D_8009A0C0;
extern f32 D_8009A0C4;
extern f32 D_8009A0C8;
extern f32 D_8009A0CC;
extern f32 D_8009A0D0;
extern f32 D_8009A0D4;

void func_1507342C(void) {
    u8 *obj;
    s32 rot;
    f32 y;
    f32 x;
    f32 unk84[7];

    if (D_800D1580 == 0) {
        f32 dist;
        u8 *target;
        s32 hit;
        f32 dx;
        f32 dy;
        f32 dz;
        f32 angle;
        f32 unk48;

        hit = 0;
        target = *(u8 **)(D_800D154C + 0x318);
        if (func_15037698((D_800D154C - (u8 *)&D_800CC2D0) / 0x32C, 0x17, 0x17,
                          *(f32 *)(target + 0x2F8), *(f32 *)(target + 0x2FC), *(f32 *)(target + 0x300),
                          &dist, 30.0f, 0, 0) != 0 &&
            func_150ADA20() % 1000 < 200) {
            hit = 1;
        }
        obj = func_15073118(D_800D154C, 0x17, 0x1F, 0.0f, 0.0f, 16.0f, 0.0f, D_8009A09C, D_8009A0A0, D_8009A0A4, 100);
        *(s32 *)(obj + 0xF8) |= 0x01000000;
        if (hit != 0) {
            dx = *(f32 *)(target + 0x2F8) - *(f32 *)(obj + 0x14);
            dy = *(f32 *)(target + 0x2FC) - *(f32 *)(obj + 0x18);
            dz = *(f32 *)(target + 0x300) - *(f32 *)(obj + 0x1C);
            angle = func_150484A0(dx, dz) * D_8009A0A8;
            unk48 = angle;
            if (angle > 180.0f) {
                unk48 = angle - 360.0f;
            }
            angle = *(f32 *)(obj + 0x3C) * dy / sqrtf(dx * dx + dz * dz);
            *(f32 *)(obj + 0x20) = angle;
            *(f32 *)(obj + 0x24) = 0.0f;
            *(s32 *)(obj + 0x2E4) = 1;
            rot = (s16)(unk48 * D_8009A0AC) - 0x4000;
            *(s16 *)(obj + 0x7A) = rot;
            *(s16 *)(obj + 0x76) = rot;
        } else {
            *(s32 *)(obj + 0x2E4) = 0;
        }
    } else if (D_800D1580 == 1) {
        f32 t;
        f32 spread;

        spread = *(s32 *)(D_800D154C + 0x2E4) * D_8009A0B0;
        t = (s32)(func_150ADA20() % 40 - 20) * spread;
        y = D_8009A0B4 + t;
        t = (s32)(func_150ADA20() % 40 - 20) * spread;
        x = D_8009A0B8 + t;
        func_15073118(D_800D154C, 0xE, 0x42, 0.0f, 0.0f, 16.0f, (s32)(func_150ADA20() % 40 - 20) * spread, x, y, D_8009A0BC, 100);
    } else if (D_800D1580 == 2) {
        obj = func_15073118(D_800D154C, 9, 0x35, 0.0f, D_8009A0C0, 0.0f, 180.0f, D_8009A0C4, D_8009A0C8, 3.5f, 100);
        *(f32 *)(obj + 0xB8) = 180.0f;
        *(s32 *)(obj + 0xF8) |= 0x01000000;
    } else if (D_800D1580 == 3) {
        f32 t;

        t = (s32)(func_150ADA20() % 40 - 20) * 10.0f;
        y = D_8009A0CC + t;
        t = (s32)(func_150ADA20() % 40 - 20) * 10.0f;
        x = D_8009A0D0 + t;
        func_15073118(D_800D154C, 0xE, 0x88, 0.0f, 0.0f, 16.0f, (s32)(func_150ADA20() % 40 - 20) * 10.0f, x, y, D_8009A0D4, 100);
    }
}
/* Call context: func_1505E650: unique active project prototype */

void func_150738E8(void) {
    void *temp_v0_2;
    u8 index;

    index = *(u8 *)((u8 *)D_800D154C + 0x13C) - 0x64;
    if (*(u8 *)((u8 *)D_800D154C + 0x13C) != 0) {
        *(u8 *)((u8 *)D_800D154C + 0x13C) = 0U;
        temp_v0_2 = (index * 0x32C) + (u8 *)&D_800CC2D0;
        *(s32 *)((u8 *)temp_v0_2 + 0xF8) = 0x8200;
        *(s8 *)((u8 *)temp_v0_2 + 0x13D) = 0;
        *(u16 *)((u8 *)temp_v0_2 + 0x76) = *(u16 *)(D_800D154C + 0x7A);
        *(s8 *)((u8 *)temp_v0_2 + 0x65) = 0;
        *(s8 *)((u8 *)temp_v0_2 + 0x232) = 6;
        *(s32 *)((u8 *)temp_v0_2 + 0x218) = 0;
        *(s8 *)((u8 *)temp_v0_2 + 0x104) = 0;
        *(u16 *)((u8 *)temp_v0_2 + 0x7A) = 0xE000;
        func_1505E650(D_800D154C, 0x97, 1.0f, 5.0f, 0.0f, 0.0f, 0);
    }
}
void func_150739A4(void) {
    D_800D154C[0x64] = (s8)D_800D1580;
}
extern u8 D_800BE9A0;
extern f32 D_800D1878;
extern s32 D_800D1880;

void func_150739C0(void) {
    *(s8 *)((u8 *)D_800D154C + 0x64) = (s8) (*(s8 *)((u8 *)D_800D154C + 0x64) - D_800BE9A0);
    if (*(s8 *)((u8 *)D_800D154C + 0x64) >= 0) {
        D_800D1880 = 0;
        *(u8 *)((u8 *)D_800D154C + 0x138) = (u8) (*(u8 *)((u8 *)D_800D154C + 0x138) - 1);
        D_800D1878 = (f32) D_800D1580;
    }
}
void func_15073A28(void) {
    *(f32 *)((u8 *)D_800D154C + 0x44) = (f32) D_800D1580;
}
/* Call context: func_1505D024: unique active project prototype */
s32 func_1505D024(void *, s32, u16, s32);
extern f32 D_8009A0D8;

void func_15073A50(void) {
    u8 *parent;
    s32 flags;
    s32 index;

    parent = D_800D154C;
    index = parent[0x124];
    if (((Game981E0ActorRecord *)&D_800CC2D0 + index)->field_65 != 0) {
        flags = D_800D1580;
        parent[0x13C] = 0;
        ((Game981E0ActorRecord *)&D_800CC2D0 + index)->field_125 = 0;
        func_1505D024((Game981E0ActorRecord *)&D_800CC2D0 + index, D_800D1580 & 0xFF00FF, 0, D_800C3E78);
        ((Game981E0ActorRecord *)&D_800CC2D0 + index)->field_1CC = D_8009A0D8;
        if (flags & 0x40000000) {
            ((Game981E0ActorRecord *)&D_800CC2D0 + index)->field_1CC = *(f32 *)(D_800D154C + 0x18);
        }
        ((Game981E0ActorRecord *)&D_800CC2D0 + index)->field_125 = 0x14;
        ((Game981E0ActorRecord *)&D_800CC2D0 + index)->field_76 = *(u16 *)(D_800D154C + 0x7A) + flags;
    }
}
void func_15073B38(void) {
    f32 a;
    f32 b;
    struct127 **p = (struct127 **)&D_800D154C;
    a = (f32)(D_800D1580 & 0xFFFF);
    (*p)->unk31C->unkA8 = a;
    b = (f32)((D_800D1580 >> 0x10) & 0xFF);
    (*p)->unk31C->unkAC = (u8)((u32)b);
    (*p)->unk31C->unkAD = (char)((u8)(D_800D1580 >> 0x18));
}
void func_15073C28(void) {
    func_1507F640();
}
void func_15073C48(void) {
}
void func_15073C50(void) {
    *(s16 *)((u8 *)D_800D154C + 0x224) = (s16) (s32) (*(f32 *)((u8 *) &D_800CC2E8 + (*(u8 *)((u8 *)D_800D154C + 0x222) * 0x32C)) + (f32) D_800D1580);
}
/* Call context: func_1505F0AC: unique active project prototype */
struct127 *func_1505F0AC(s32);

void func_15073CB8(void) {
    void *temp_v0;

    temp_v0 = func_1505F0AC(0x53U);
    if ((temp_v0 != 0) && (*(u16 *)((u8 *)temp_v0 + 0x244) == 0x1F)) {
        *(s16 *)((u8 *)temp_v0 + 0x21C) = 0;
    }
}
/* Call context: func_15062B1C: unique active project prototype */
void func_15062B1C(void *, f32);

void func_15073CF4(void) {
    func_15062B1C(D_800D154C, (f32) D_800D1580);
}
/* Call context: func_15062B50: unique active project prototype */
void func_15062B50(void *, f32);

void func_15073D34(void) {
    func_15062B50(D_800D154C, (f32) D_800D1580);
}
void *func_15083E90(u8);                            /* extern */
extern u8 D_800D1583;

void func_15073D74(void) {
    void *temp_v0;

    temp_v0 = func_15083E90(D_800D1583);
    if (temp_v0 != 0) {
        *(s8 *)((u8 *)temp_v0 + 0x65) = 0;
    }
}
/* Call context: func_1506C460: unique active project prototype */
void *func_1506C460(f32, f32, f32, f32, u8, s32, f32, f32, f32 *, s32, s32);

void func_15073DA4(void) {
    s32 var_v0;

    if (D_800D1580 != 0) {
        var_v0 = 0x12;
    } else {
        var_v0 = 2;
    }
    func_1506C460(*(f32 *)((u8 *)D_800D154C + 0x40), 150.0f, 0.0f, 0.0f, 0x64, var_v0, 60.0f, 0.5f, 0, 0, 1);
}
typedef struct {
    u8 pad0[0x40];
    f32 field_40;
} Game981E0Field40Source;

void *func_1506C460(f32, f32, f32, f32, u8, s32, f32, f32, f32 *, s32, s32);

void func_15073E2C(void) {
    func_1506C460(((Game981E0Field40Source *)D_800D154C)->field_40, 80.0f, 0.0f, 0.0f, 0x64, 0xB, 40.0f, 0.5f, 0, 0xE, 1);
}
void func_15073EA4(void) {
    func_1506C460(((Game981E0Field40Source *)D_800D154C)->field_40, 60.0f, 0.0f, 0.0f, 0x64, 0xC, 40.0f, 0.5f, 0, 0xE, 1);
}
void *func_1503195C(u8 *arg0, s32 arg1, s32 arg2);

void func_15073F1C(void) {
    void *temp_v0;

    temp_v0 = func_1503195C(D_800D154C, 0x3C, 0);
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)temp_v0 + 0x38) = 0x960;
    }
}
void func_15073F54(void) {
}
void func_15073F5C(void) {
    D_800D154C[0x2CB] = (s8)D_800D1580;
}
void func_15073F78(void) {
    *(u8 *)((u8 *)D_800D154C + 0x10B) = (u8) (*(u8 *)((u8 *)D_800D154C + 0x10B) & ~D_800D1580);
}
typedef struct GameSpatialPoint {
    s16 x, y, z;
    u16 unk_6;
} GameSpatialPoint;

typedef struct Game981E0Animation {
    u8 unk_0[0x3C];
    s32 unk_3C;
} Game981E0Animation;

extern f32 D_8009A0E0;
extern f32 D_8009A0E4;
s32 func_15033BDC(void *, s32, s32 *, s32, s32, s32, s16 *);
s32 D_1000EE70(void *, s32, s32 *, s32, s32, s32 *, s32);
void func_100100E0(void *, void *, void *, void *, void *, s32);
void func_150F16DC(void *, u8, u8, u8, s32);
void func_1506AC8C(void *, s32, s32);

extern f32 D_800CC2E4;
extern f32 D_800CC2EC;
#define ACTOR ((Game72420Actor *)D_800D154C)
#define ACTORS ((Game72420Actor *)&D_800CC2D0)
#define PATH_POINTS(o) (((GameSpatialPoint **)D_800D2104)[(o)->unk_13F])

void func_15073FA0(void) {
    s32 state;
    s32 index;
    s32 useDefault;
    s32 mode;
    f32 height;
    s16 yaw;
    s16 offset;
    s32 bone;
    Game72420Actor *obj;
    Game72420Actor *actor;
    f32 sp60;
    f32 sp5C;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    s32 angle;
    Game981E0Animation *model;

    mode = D_800D1580 & 0xFFFF;
    index = func_15083E0C(mode);
    if (index == -1) {
        return;
    }
    state = 1;
    D_800D210C[index] = 0;
    index = func_15082A44(&D_800D20FC[index], index, 0, 0, 0);
    if (index == 0) {
        return;
    }
    index--;
    obj = &ACTORS[index];
    obj->owner = D_800C3E78 + 1;
    obj->unk_3B = D_800C3E78 + 0x96;
    actor = ACTOR;
    height = 40.0f;
    useDefault = 1;
    if (actor->unk_1D4 != 0) {
        useDefault = 0;
        switch (actor->kind) {
        case 0x75:
        case 0x80:
            bone = 4;
            break;
        case 0x5A:
            bone = 0x13;
            break;
        case 0x7B:
            if (mode == 0x10) {
                bone = (D_800D1580 >> 16) & 0xFF;
            } else {
                useDefault = 1;
            }
            break;
        default:
            useDefault = 1;
            break;
        }
        if (useDefault == 0) {
            {
                s32 transform = actor->unk_1D4 + (bone << 6);

                func_15143134(NULL, &obj->x, transform);
            }
            actor = ACTOR;
        }
    }
    if (useDefault != 0) {
        obj->x = actor->x;
        obj->y = actor->y + 100.0f;
        obj->z = actor->z;
    }
    if (D_800BE616 != 0) {
        s32 flag;

        obj->unk_2E4 = actor->unk_31C->unk_19C;
        state = 5;
        actor->unk_31C->unk_19B = 0;
        ACTOR->unk_31C->unk_78 = 0;
        flag = (D_800D1580 >> 16) & 1;
        obj->unk_24 = 4.0f;
        actor = ACTOR;
        height = (0xF0 - actor->unk_31C->unk_19C) * 60.0f / 240.0f;
        height += 40.0f;
        if (flag) {
            height = 0.0f;
        }
        if (actor->unk_31C->unk_198 != 0) {
            {
                // RULE-EXCEPTION: block-scope extern, this declaration opens a -g3 block that ends after the
                // obj->unk_20 store; without the block the $f0 reload and the lui after the call swap (60), and a
                // block-scoped local carrying the boundary grows the frame from 0x88 to 0x90
                extern f32 D_8009A0DC;

                func_1505A184((s16)((45.0f - actor->unk_31C->unk_170) * D_8009A0DC), height * 4, 0.0f, &sp60, &sp5C, &sp58);
                obj->unk_20 = -sp5C;
            }
            actor = ACTOR;
        } else {
            obj->unk_20 = 50.0f;
        }
        if (actor->kind == 0x75) {
            model = func_1503195C((u8 *)actor, 0x64, 0);
        } else {
            model = func_1503195C((u8 *)actor, 0x2C, 0);
        }
        if (model != NULL) {
            obj->unk_8E = model->unk_3C;
            func_100100E0(func_15033BDC, model, D_800D154C, D_1000EE70, obj, obj->unk_3B);
        }
        actor = ACTOR;
    }
    yaw = actor->unk_7A;
    if (actor->unk_31C != NULL) {
        yaw -= actor->unk_31C->unk_12;
    }
    obj->unk_7A = yaw;
    obj->unk_76 = yaw;
    obj->unk_3C = height;
    obj->unk_1CC = obj->y;
    if (actor->kind == 0x4A) {
        state = 5;
        obj->unk_3C = 0.0f;
        func_151A3390((u8 *)obj, 0xFF);
        PATH_POINTS(obj)[1].x = D_800CC2E4;
        PATH_POINTS(obj)[1].z = D_800CC2EC;
    } else if (actor->kind == 0x7B) {
        if (mode == 0x10) {
            state = 7;
            PATH_POINTS(obj)[1].x = D_800CC2E4;
            PATH_POINTS(obj)[1].y = 0x3D4;
            PATH_POINTS(obj)[1].z = D_800CC2EC;
            obj->unk_3B = 0xFF - index;
            func_1506AC8C(obj, 0xC, 0);
            {
                s32 random = func_150ADA20();

                func_150F16DC(D_800D154C, random & 1, func_150ADA20() & 3, 0xFF, 1);
            }
        } else if (mode == 0xA) {
            state = 0xE;
            obj->y = actor->y;
        } else {
            state = 4;
            obj->unk_3B = 0x12;
            obj->y = 1040.0f;
            obj->unk_3C = 0.0f;
        }
    } else if (actor->kind == 0x9A) {
        angle = (func_150ADA20() & 0xFFF) - 0x800;
        offset = func_150ADA20() % 800U;
        state = 7;
        func_1505A184(ACTOR->unk_76 + angle, 30.0f - offset * D_8009A0E0, 0.0f, &sp54, &sp50, &sp4C);
        obj->x -= sp54;
        obj->z -= sp50;
        actor = ACTOR;
        obj->unk_3C = actor->unk_3C * D_8009A0E4 + 6.0f;
        obj->unk_20 = actor->unk_20;
        obj->unk_125 = 0xFF;
        obj->y = actor->y - 40.0f;
        obj->child = actor->child;
    }
    obj->value = state;
    obj->unk_1CA |= 0x80;
}
void func_15074644(void) {
    (*(Game981E0NestedState **)(D_800D154C + 0x31C))->field_11A = (s8)D_800D1580;
}
typedef struct Game981E0FlagState {
    u8 pad0[0x94];
    u8 field_94;
} Game981E0FlagState;

void func_10011FDC(s32);

void func_15074664(void) {
    Game981E0FlagState *state;

    state = *(Game981E0FlagState **)((u8 *)D_800D154C + 0x31C);
    if (state != 0) {
        if (D_800D1580 == 1) {
            func_10011FDC(5);
            state = *(Game981E0FlagState **)((u8 *)D_800D154C + 0x31C);
        } else if (state->field_94 == 1) {
            func_10011FDC(0);
            state = *(Game981E0FlagState **)((u8 *)D_800D154C + 0x31C);
        }
        state->field_94 = (u8) D_800D1580;
    }
}
void func_1517F488(s32, s32, s32, s32, s32, s32);

void func_150746F0(void)
{
  struct108 *temp_v0;
  struct126 *temp_a1;
  struct127 *var_a0;
  u8 temp_v1;
  struct127 *new_var;
  var_a0 = 0;
  if (D_800BE616 != 0)
  {
    var_a0 = (struct127 *)D_800D154C;
  }
  else
  {
    new_var = (struct127 *)&D_800CC2D0;
    if (((struct127 *)D_800D154C)->unk13C != 0)
    {
      var_a0 = new_var;
    }
  }
  if (var_a0 != 0)
  {
    ;
    if (D_800D1580 >= ((s32) var_a0->health))
    {
      var_a0->health = 0;
      ((struct127 *)D_800D154C)->health = 0;
      if (var_a0->interaction_state == 1)
      {
        var_a0->immune = 0xFF;
        func_1507CD64(var_a0, 6);
      }
    }
    else
    {
      temp_a1 = var_a0->unk31C;
      var_a0->health = var_a0->health - D_800D1580;
      if (temp_a1 != 0)
      {
        temp_v0 = var_a0->camera;
        if ((temp_v0 != 0) && (temp_a1->unk197 != 0))
        {
          func_1517F488(0xFF, 0, 0, 0xB4, 0x14, (s32) temp_v0->unk23D);
        }
      }
    }
  }
}
void func_150747E4(void) {
    s32 v0 = ((struct127 *)D_800D154C)->unk65;
    s32 v1 = v0;
    if (v0 != 0) {
        struct127 *a0;
        v1--;
        a0 = &((struct127 *)&D_800CC2D0)[v1];
        a0->unk232 = D_800D1580;
        a0->unk218 = 0;
    }
}
void func_15074840(void) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)D_800D154C + 0x31C);
    if (temp_v0 != 0) {
        *(s16 *)((u8 *)temp_v0 + 0x1AA) = (s16) (*(s16 *)((u8 *)temp_v0 + 0x1AA) + D_800D1580);
    }
}
void func_15074870(void) {
    D_800D154C[0x24F] = (s8)D_800D1580;
}
void func_1507488C(void) {
    u8 index;
    u8 mask;
    u8 enabled;

    index = D_800D1580 >> 0x10;
    mask = D_800D1580 >> 8;
    enabled = D_800D1580 & 1;
    if (((s32 *)(D_800D154C + 0x2E4))[index] & mask) {
        enabled ^= 1;
    }
    if (enabled != 0) {
        *(u8 *)(D_800D154C + 0x138) += (u8)(D_800D1580 >> 0x18);
    }
}
extern s8 D_800CC3D7;

void func_150748F4(void) {
    D_800CC3D7 = (s8)D_800D1580;
}
void func_1507490C(void) {
    u8 kind;
    u8 index;
    u8 *actor;

    kind = *(u8 *)((u8 *)D_800D154C + 0x13C);
    index = *(u8 *)((u8 *)D_800D154C + 0x13C) - 100;
    actor = (u8 *)&D_800CC2D0 + index * 0x32C;
    if (kind != 0) {
        if (actor[0x13D] >= 100) {
            actor[0x232] = D_800D1580;
            *(s32 *)(actor + 0x218) = 0;
            actor[0x104] = 0;
        }
    }
}
extern s8 D_8008FD8C;

void func_15074980(void) {
    f32 range;
    s32 i;
    void *state;

    range = (f32)(D_800D1580 * 8);
    for (i = 0; i < D_8008FD8C; i++) {
        if (func_1505A72C(D_800D154C, (u8 *)&D_800CC2D0 + i * 0x32C) < range) {
            state = *(void **)((u8 *)&D_800CC2D0 + i * 0x32C + 0x31C);
            if (state != 0) {
                *(s8 *)((u8 *)state + 0x4B) = 0x14;
            }
        }
    }
}
void func_15074A44(void) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)D_800D154C + 0x31C);
    if (temp_v0 != 0) {
        *(s8 *)((u8 *)temp_v0 + 0x26) = (s8) D_800D1580;
    }
}
void func_15074A6C(void) {
    if (*(u8 *)((u8 *)D_800D154C + 0x13C) == 0) {
        *(u8 *)((u8 *)D_800D154C + 0x138) = (u8) (*(u8 *)((u8 *)D_800D154C + 0x138) + 1);
    }
}
extern f32 D_8009A0E8;
extern f32 D_8009A0EC;
extern f32 D_8009A0F0;
extern f32 D_8009A0F4;
extern f32 D_8009A0F8;
extern f32 D_8009A0FC;

void func_15074A94(void) {
    f32 temp_f0;
    f32 temp_f14;
    f32 var_f2;
    f32 *new_var = &D_8009A0F4;

    temp_f0 = func_1505A72C((struct127 *)&D_800CC2D0, D_800D154C);
    if (((struct127 *)D_800D154C)->unk148 < D_8009A0E8) {
        ((struct127 *)D_800D154C)->unk148 = ((struct127 *)D_800D154C)->unk154;
    }
    if (temp_f0 < 200.0f) {
        var_f2 = D_8009A0EC;
    } else {
        temp_f14 = ((struct127 *)D_800D154C)->unk148;
        if (D_8009A0F0 < temp_f0) {
            var_f2 = temp_f14;
        } else {
            f32 temp_f12;
            temp_f12 = temp_f14 - *new_var;
            var_f2 = *new_var;
            var_f2 = var_f2 + (((temp_f0 - 200.0f) / D_8009A0F8) * temp_f12);
            temp_f14 = ((struct127 *)D_800D154C)->unk148;
        }
    }
    ((struct127 *)D_800D154C)->unk158 = var_f2;
    ((struct127 *)D_800D154C)->unk154 = ((struct127 *)D_800D154C)->unk158;
    ((struct127 *)D_800D154C)->unk15C = D_8009A0FC;
}
extern f32 D_8009A100;
extern f32 D_800D1878;
extern s32 D_800D1880;

void func_15074B7C(void) {
    D_800D1880 = 0;
    D_800D1878 = (f32) D_800D1580;
    if (D_800D1580 == 0) {
        D_800D1878 = D_8009A100;
        *(u8 *)((u8 *)D_800D154C + 0x1FC) = (u8) (*(u8 *)((u8 *)D_800D154C + 0x1FC) | 4);
        *(s8 *)((u8 *)D_800D154C + 0x138) = 0;
    }
}
void func_15074BD8(s32 arg0, s32 arg1, s32 arg2) {
}
void func_15074BEC(s32 arg0, s32 arg1, s32 arg2) {
}
typedef struct Game981E0SightActor {
    u8 pad0[0x239];
    u8 field_239;
} Game981E0SightActor;

void func_1504715C(void *, void *);
void func_150C04C0(void *, s32, s32, u8, u8, s32);
extern f32 D_800CC2C0;
extern f32 D_800CC2C4;
extern f32 D_800CC2C8;

void func_15074C00(s32 arg0, Game981E0SightActor *arg1, s32 arg2) {
    f32 sp44[3];
    u8 sp20[0x24];

    if ((arg1->field_239 & 0x7F) == 5) {
        func_1504715C(sp20, arg1);
        sp44[0] = D_800CC2C0;
        sp44[1] = D_800CC2C4;
        sp44[2] = D_800CC2C8;
        func_150C04C0(sp44, (s32) sp20, 0x16, 1, 0xFF, 0);
    }
}
typedef struct Game981E0BeamActor {
    u8 pad0[0x14];
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    u8 pad24[0x18];
    f32 field3C;
    u8 pad40[0x36];
    u16 field76;
    u8 pad78[0x152];
    u8 field1CA;
    u8 pad1CB[0xAD];
    u16 field278;
} Game981E0BeamActor;

typedef struct Game981E0BeamEvent {
    s32 kind;
    u8 pad4[0x1C6];
    u8 field1CA;
} Game981E0BeamEvent;

f32 func_150484A0(f32, f32);
void func_15166118(s32, s32, s32, s32, s32, s32, s32, s32, u8, s32);
extern f32 D_8009A104;

void func_15074C80(Game981E0BeamActor *arg0, Game981E0BeamEvent *arg1, s32 arg2) {
    s32 effect;

    if (arg0->field278 == 0x11) {
        func_151942E8((s32)arg0, (s32)arg1, arg2);
    }
    if ((arg0->field278 == 2) || (arg0->field278 == 0x12) || (arg0->field278 == 3) || (arg0->field278 == 6)) {
        if (arg1->field1CA == 0) {
            if (arg0->field278 == 2) {
                effect = 0x2A;
            } else if (arg0->field278 == 0x12) {
                effect = 0x2F;
            } else if (arg0->field278 == 3) {
                effect = 0x39;
            } else {
                effect = 0x51;
            }
            func_150335C8(arg0, arg1, effect, 0xC, 1, 0);
        }
        arg0->field1CA = 0;
    }
    if (arg1->kind == 0x19) {
        func_15166118((s32)(256.0f - (func_150484A0(arg0->field20, arg0->field3C) * D_8009A104)), 0xC0 - ((s32)arg0->field76 >> 8), (s32)arg0->field14, (s32)arg0->field18, (s32)arg0->field1C, 0x10, 0x14, 0, 0xFF, 0);
    }
}
void func_15074DEC(u8 *arg0, s32 arg1, s32 arg2) {
    *(s32 *)(arg0 + 0x2E8) = 1;
}
void func_1516FE1C(s32, s32, u8, s32);
void *func_1518D1C0(void *, s16, s16, u8, u8, s32, void *);
extern u8 D_80099C1C;

void func_15074E04(s32 arg0, void *arg1, s32 arg2) {
    func_1516FE1C(((u8 *)arg1 - (u8 *)&D_800CC2D0) / 0x32C, 0xB4, 0xFF, 0);
    func_1518D1C0(arg1, 0xB, 0, 1, 0xFF, 0, &D_80099C1C);
}

typedef struct Game981E0EventObject {
    s32 kind;
    u8 pad4[0x121];
    u8 field125;
} Game981E0EventObject;

void func_15194794();

void func_15074E80(Game981E0EventObject *arg0, Game981E0EventObject *arg1, s32 arg2) {
    s8 sp1F = 0;

    func_15194794(arg0, arg1, &sp1F);
    if (arg1->kind == 1) {
        arg0->field125 = 0xFF;
        arg1->field125 = 0xC8;
        D_800D1580 = 0x60000;
        func_15072740();
    }
}

void func_15074EE8(u8 *arg0, u8 *arg1, s32 arg2) {
    if (*(s32 *)arg1 == 1) {
        arg0[0x125] = 0xFF;
        arg1[0x125] = 0xC8;
        D_800D1580 = 0x70000;
        func_15072740();
    }
}
void func_15074F30(u8 *arg0, u8 *arg1, s32 arg2) {
    arg0[0x232] = arg1[0x109];
    *(s32 *)(arg0 + 0x218) = 0;
}
/* Call context: func_1505A630: unique active project prototype */
/* Call context: func_15194408: unique active project prototype */
s32 func_1505A630(f32, f32, s32);
void func_15194408(s32, s32);
extern f32 D_8009A108;
extern f32 D_8009A10C;
extern f32 D_8009A110;
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15074F48(void *arg0, void *arg1, s32 arg2) {
    f32 temp_fa0;
    f32 temp_fa1;

    temp_fa0 = D_8009A108 - *(f32 *)((u8 *)arg0 + 0x14);
    temp_fa1 = *(f32 *)((u8 *)arg0 + 0x1C) - D_8009A10C;
    *(s16 *)((u8 *)arg1 + 0x76) = func_1505A630(temp_fa0, temp_fa1, 0);
    *(f32 *)((u8 *)arg1 + 0x3C) = (f32) (sqrtf((temp_fa0 * temp_fa0) + (temp_fa1 * temp_fa1)) * D_8009A110);
    func_15194408((s32) arg0, (s32) arg1);
}
/* Call context: func_15072740: unique active project prototype */

void func_15074FD4(void *arg0, void *arg1, s32 arg2) {
    if (*(s32 *)((u8 *)arg1 + 0) == 1) {
        *(u8 *)((u8 *)arg0 + 0x125) = 0xFF;
        *(u8 *)((u8 *)arg1 + 0x125) = 0xC8;
        D_800D1580 = 0x60000;
        if (*(u8 *)((u8 *)arg0 + 4) == 0x8E) {
            D_800D1580 = 0x140000;
        }
        func_15072740();
    }
    func_151942B0((s32) arg0, (s32) arg1, arg2);
}
void func_15075050(void *arg0, s32 arg1, s32 arg2) {
    *(f32 *)((u8 *)arg0 + 0xB8) = 5.0f;
    if (*(f32 *)((u8 *)arg0 + 0x3C) > 0.0f) {
        *(f32 *)((u8 *)arg0 + 0xB8) = -5.0f;
    }
    *(f32 *)((u8 *)arg0 + 0x24) = 5.0f;
    *(f32 *)((u8 *)arg0 + 0x20) = 12.0f;
}
void func_150750A4(f32 *arg0, s32 arg1, s32 arg2) {
    arg0[9] = 5.0f;
}
/* Call context: func_15145A50: unique active project prototype */
void func_15145A50(u8 *);

void func_150750C4(Game981E0EventObject *arg0, Game981E0EventObject *arg1, s8 *arg2) {
    if ((arg1->pad4[0] == 0x88) && ((s32) arg0->pad4[0x103] < 0x37)) {
        *(u8 *)((u8 *)arg0 + 0x138) = (u8) (*(u8 *)((u8 *)arg0 + 0x138) + 3);
    }
    func_15194794(arg0, arg1, arg2);
    if (arg1->pad4[0] != 0x53) {
        func_15145A50((u8 *) arg1);
        *(s8 *)((u8 *)arg1 + 0x1CA) = 0;
        func_1507CD64(arg1, 8);
        *arg2 = 0x27;
    }
}
extern u8 D_800CC2D4;
extern u8 D_800CC335;
extern s32 D_800CC5FC;

s32 *func_1507515C(s32 arg0) {
    u8 *p;
    s32 i;

    p = (u8 *)&D_800CC2D0;
    for (i = 0; i < 26; i++, p += 0x32C) {
        if ((*(s32 *)p != 0) && (p[4] != 0xFF) && ((((arg0 - (s32)&D_800CC2D0) / 0x32C) + 1) == p[0x65])) {
            return (s32 *)p;
        }
    }
    return NULL;
}

void func_15072B44(void);

typedef void (*Game981E0ActionHandler)(void *, void *, u8 *);

/*
 * This unit's complete .data section, 0x80086150-0x80086728 plus
 * end-of-object padding to 0x80086730, in address order. game_A28B0 reads
 * D_80086150 and game_83300 reads D_8008630C and D_80086694; both keep
 * their extern.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Event handlers taking the event parameter, indexed by D_800D1580. */
void (*D_80086150[])(s32) = {
    func_1506EFC8, func_1506F004, NULL, func_1506F02C,
    func_1506F05C, NULL, func_1506F0C4, func_1506F0F0,
    func_1506F17C, func_1506F1A8, func_1506F524, func_1506F8C0,
    func_1506F54C, func_15070C18, NULL, func_1506F8F0,
    func_1506F9C0, func_1506FA90, NULL, func_1506FB60,
    func_1506FB60, NULL, NULL, func_1506FBE8,
    func_1506FC50, func_1506FC1C, NULL, func_1506F11C,
    func_1506F14C, func_1506FC9C, NULL, func_1506F524,
    func_1506FD30, func_1506FCFC, func_1506FC74, func_1506FDF0,
    func_1506FE1C, func_1506FE48, func_1506FE74, func_1506FEA0,
    func_1506FECC, func_1506FEF8, func_1506FF24, func_1506FF50,
    func_1506FF78, func_1506FFAC, func_1506FFE0, func_15070014,
    func_1507003C, func_150700B4, func_15070084, func_1506FCC8,
    func_1506F524, func_150700E4, func_15070114, func_15070144,
    func_150701C4, NULL, NULL, func_150701F4,
    func_15070224, func_15070300, func_15070690, func_15070690,
    func_150706C4, func_150706C4, func_150706F8, func_15070760,
    func_15070794, func_150707C8, func_150707F8, func_15070830,
    func_15070860, func_15070898, func_15070CDC, func_15070D00,
    func_15070D24, func_15071230, func_15071254, NULL,
    NULL, func_15071278, func_150712AC, func_15071360,
    func_15071434, func_15071628, func_15071628, func_15071668,
    func_15071544, func_1507158C, func_150715D4, func_1507161C,
    func_15071470, func_150714AC, func_150714E8, func_15071690,
    func_150716EC, func_15071764, func_150717E0, func_15071830,
    func_15071860, func_15071888, func_150718E4, func_15071998,
    func_150719CC, func_15071A00, func_15071A34, func_15071A64,
    func_1506F090, func_15071B18, func_15071D08,
};
/* Handlers game_83300 stores by event id. */
void (*D_8008630C[])(void) = {
    func_1506D950, func_1507F640, func_1506AF74, func_1506AFE0,
    func_1506B020, func_1506B070, func_1506B078, func_1506D950,
    func_1506B14C, func_1506B198, func_1506B1E8, func_1506B228,
    func_1506B268, func_1506B328, func_1506B2BC, func_1506B368,
    func_15072AF8, func_1506B370, NULL, func_1506B5A4,
    func_1506B5AC, func_1506B5B4, func_1506B5CC, NULL,
    func_1506B5E4, func_1506D950, func_1506D950, func_1506D950,
    NULL, func_1506B3B0, NULL, func_1506B3B8,
    func_1506B50C, func_1506B520, func_15071ED4, func_15071F14,
    func_1506B740, func_1506B82C, func_1506B7F4, func_15072918,
    func_15072968, func_150729D0, func_15072B44, func_15072A14,
    func_1506B860, func_1506B88C, func_1506B8B4, func_1506B91C,
    func_1506B984, func_15073C28, func_15073C48, func_1506B944,
    func_1506B8F4, func_15073F54, func_1506B9AC, func_1506B9C0,
    func_15072A40, func_15072A7C, func_15072940, func_1506D898,
};
/* Event handlers, indexed by event id (func_1506AD30). */
Game6AD30Callback *D_800863FC[] = {
    func_1506D950, func_1506BCA0, func_1506BCC8, func_1506BE2C,
    func_1506BE84, func_1506BE98, func_1506BEC0, func_1506BEDC,
    func_1506BF1C, func_1506BF5C, func_1506C32C, func_1506CE6C,
    func_1506D584, func_1506D570, func_1506EF5C, func_1506D950,
    func_1506D4EC, func_1506EFB4, func_1506D4F4, func_1506D538,
    func_15074870, func_1506D950, func_1506D74C, func_1506BE54,
    func_1507490C, func_1506EBC0, func_1506D934, func_1506D950,
    func_15155F3C, func_1506D958, func_150748F4, func_1506DA78,
    func_1506DA94, func_15074980, func_1506DB30, func_15074A44,
    func_1506DB5C, func_1506DCC0, func_1506DB84, func_1506DBA0,
    func_1506DC10, func_1506DBD4, func_15073D34, func_1506DCA4,
    func_1506DCDC, func_1506DCF8, func_15074A6C, func_15074A94,
    func_1506DD00, func_1506DD6C, func_1506DDB8, func_1506DDC0,
    func_1506DE04, func_1506E5FC, func_1506EA98, func_1506EA18,
    func_1506E73C, func_15074B7C, NULL, NULL,
    func_1506EC50, func_1506ECD0, NULL, func_1506ECF0,
    NULL, NULL, func_1506ED0C, NULL,
    func_1506ED4C, func_1506ED68, func_1506ED90, func_1506B4EC,
    func_1506EDAC, func_1506EE14, func_1506EE38, func_1506EDC8,
    func_1506E7FC, func_1506E77C, func_1506DE84, func_1506EE60,
    func_1506E63C, func_1506EED8, func_1506E8D8, func_1506E918,
    func_1506EA58, func_1506EDF0, func_15071E20, func_15071E3C,
    func_15071E58, func_15071F80, func_15071D38, func_1506EEF4,
    func_15071F54, func_15071FB0, func_15071FDC, func_150722F0,
    func_1507266C, func_15071DC8, func_15071DF4, func_150727AC,
    func_150727F0, func_15071D78, func_1506D6B4, func_150729B4,
    func_15072DA0, func_15072DD8, func_15072E38, func_1506C418,
    func_1506C43C, func_1506E848, func_1506E6BC, func_1506E7BC,
    func_150721A4, func_15072E7C, func_15072E98, func_15072EC0,
    func_15072EF4, func_15072F10, func_1506BDE8, func_1506D2E8,
    func_1507304C, func_15073054, func_15072420, func_1507233C,
    func_15072360, func_15072388, func_150723AC, func_150723E0,
    func_15073078, func_150730A4, func_1507342C, func_150730D0,
    func_150738E8, func_150739A4, func_150739C0, func_15073A28,
    func_15073A50, func_1506EEAC, func_15073B38, func_15073C50,
    func_15072740, func_1506E998, func_15073CB8, func_1506E9D8,
    func_1506E6FC, func_1506E67C, func_1506E958, func_15073CF4,
    func_15073D74, func_15073DA4, func_1506B82C, func_15073F5C,
    func_1506DD44, func_15073F78, func_1506E898, func_15073FA0,
    func_150746F0, func_15074644, func_15074664, func_150747E4,
    func_15074840, func_1507488C, func_15073E2C, func_15073EA4,
    func_15073F1C,
};
/* Unreferenced by native code. */
u32 D_80086690[] = { 0x0FA10CDF };
/* Action handlers game_83300 calls by handler index. */
void (*D_80086694[])(void *, void *, u8 *) = {
    (Game981E0ActionHandler)func_15074BD8,
    (Game981E0ActionHandler)func_15074BEC,
    (Game981E0ActionHandler)func_15194320,
    (Game981E0ActionHandler)func_15074C00,
    (Game981E0ActionHandler)func_15074C80,
    (Game981E0ActionHandler)func_15194394,
    (Game981E0ActionHandler)func_15074DEC,
    (Game981E0ActionHandler)func_15074E04,
    (Game981E0ActionHandler)func_15194588,
    (Game981E0ActionHandler)func_15074E80,
    (Game981E0ActionHandler)func_151945CC,
    (Game981E0ActionHandler)func_15194810,
    (Game981E0ActionHandler)func_15074EE8,
    (Game981E0ActionHandler)func_15074F30,
    (Game981E0ActionHandler)func_15074F48,
    (Game981E0ActionHandler)func_15074FD4,
    (Game981E0ActionHandler)func_151949E0,
    (Game981E0ActionHandler)func_15075050,
    (Game981E0ActionHandler)func_15194BF0,
    (Game981E0ActionHandler)func_15194DA4,
    (Game981E0ActionHandler)func_15194A68,
    (Game981E0ActionHandler)func_15194E54,
    (Game981E0ActionHandler)func_15194B94,
    (Game981E0ActionHandler)func_15194EA8,
    (Game981E0ActionHandler)func_15194F48,
    (Game981E0ActionHandler)func_150F85A0,
    (Game981E0ActionHandler)func_15194D80,
    (Game981E0ActionHandler)func_15195528,
    (Game981E0ActionHandler)func_151942B0,
    (Game981E0ActionHandler)func_150750A4,
    (Game981E0ActionHandler)func_150750C4,
    (Game981E0ActionHandler)func_150FFD2C,
    (Game981E0ActionHandler)func_15195650,
    (Game981E0ActionHandler)func_151942E8,
    (Game981E0ActionHandler)func_15195698,
    (Game981E0ActionHandler)func_15194DC8,
    (Game981E0ActionHandler)func_15195738,
};
