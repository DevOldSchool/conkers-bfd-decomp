#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_A28B0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 *
 * Every source-unit function has a C body.
 */

typedef struct GameA28B0NestedState {
    u8 unk_00[8];
    s16 unk_08;
    u8 unk_0A[0xC];
    u8 unk_16;
    u8 unk_17[0x5E];
    u8 field_75;
    u8 unk_76[2];
    u8 unk_78;
    u8 unk_79[4];
    u8 unk_7D;
} GameA28B0NestedState;

typedef struct GameA28B0State {
    s32 field_0;
    u8 modelIndex;
    u8 field_5;
    u8 pad6[0xE];
    f32 position_x;
    f32 position_y;
    f32 position_z;
    u8 pad20[8];
    f32 unk_28;
    u8 unk_2C[0x10];
    f32 unk_3C;
    u8 unk_40[4];
    f32 unk_44;
    u8 pad48[0x1D];
    u8 unk_65;
    u8 pad66[9];
    u8 field_6F;
    u8 field_70;
    u8 field_71;
    u16 field_72;
    u8 pad74[2];
    u16 field_76;
    u16 field_78;
    u16 field_7A;
    u8 pad7C[0xD];
    u8 field_89;
    u8 field_8A;
    u8 pad8B[0x1D];
    u8 field_A8;
    u8 padA9[7];
    u8 field_B0;
    u8 padB1[7];
    f32 unk_B8;
    u8 padBC[0xC];
    f32 unk_C8;
    u8 padCC[0x42];
    u8 field_10E;
    u8 pad10F[0xD5];
    u8 field_1E4;
    u8 pad1E5[0x2A];
    u8 unk_20F;
    u8 unk_210;
    u8 unk_211;
    u8 unk_212;
    u8 unk_213[3];
    s16 unk_216;
    s32 unk_218;
    s16 unk_21C;
    u8 field_21E;
    u8 pad21F[3];
    u8 field_222;
    u8 pad223[6];
    u8 field_229;
    u8 pad22A[8];
    u8 field_232;
    u8 pad233[2];
    u8 field_235;
    u8 field_236;
    u8 pad237;
    u8 field_238;
    u8 field_239;
    u8 pad23A;
    u8 field_23B;
    u8 pad23C;
    u8 field_23D;
    u8 field_23E;
    u8 pad23F[5];
    s16 unk_244;
    u8 unk_246[4];
    u8 field_24A;
    u8 pad24B[6];
    u8 field_251;
    u8 pad252[2];
    u8 field_254;
    u8 pad255[7];
    s32 unk_25C;
    u8 unk_260[0x84];
    s32 unk_2E4;
    s32 unk_2E8;
    s32 unk_2EC;
    u8 unk_2F0[0x2C];
    GameA28B0NestedState *nested_31C;
    u8 unk_320[0xC];
} GameA28B0State;

extern GameA28B0State *D_800D154C;

extern f32 D_800D1898[];
void func_15075548(void);
void func_15075650(void);
void func_150836CC(void *arg0, s32 arg1);

extern u8  D_800D1890;
extern u8  D_800D1891;
extern u8  D_800D1892;
extern u8  D_800D1893;
void func_15075400(s32 arg0) {
    u8 count;
    u8 temp;

    if (arg0 < 0xF7) {
        *(u8 **)((u8 *)D_800D154C + 0x218) = (u8 *)((u32)*(u8 **)((u8 *)D_800D154C + 0x218) + (u32)arg0 * 5U);
        return;
    }
    for (count = 0; count < 100; count++) {
        if (**(u8 **) ((u8 *) D_800D154C + 0x218) < 0xF7) {
            *(u8 **) ((u8 *) D_800D154C + 0x218) += 5;
        } else {
            temp = **(u8 **) ((u8 *) D_800D154C + 0x218);
            *(u8 **) ((u8 *) D_800D154C + 0x218) += 1;
            if (arg0 == temp) {
                *(u8 **) ((u8 *) D_800D154C + 0x218) -= 5;
                return;
            }
        }
    }
}

void func_15075498(void) {
    u32 value;

    value = D_800D1893;
    if ((value &= 0x7F) != 0x7F) {
        *(s16 *)((u8 *)D_800D154C + 0x244) = value;
    }
    *(s32 *)((u8 *)D_800D154C + 0xF4) = (s32) (*(s32 *)((u8 *)D_800D154C + 0xF4) & ~0x143E);
    if (D_800D1890 == 0xFA) {
        *(s32 *)((u8 *)D_800D154C + 0xF4) = (s32) (*(s32 *)((u8 *)D_800D154C + 0xF4) | 0x22);
    } else if (D_800D1890 == 0xFB) {
        *(s32 *)((u8 *)D_800D154C + 0xF4) = (s32) (*(s32 *)((u8 *)D_800D154C + 0xF4) | 4);
    }
    if (D_800D1893 & 0x80) {
        *(s32 *)((u8 *)D_800D154C + 0xF4) = (s32) (*(s32 *)((u8 *)D_800D154C + 0xF4) | 0x10);
    }
}
extern f32 D_8009A13C;
extern u8 D_800BE616;

void func_15075548(void) {
    D_800D154C->pad223[0] = 0;
    *(s16 *)((u8 *)D_800D154C + 0x21C) = (s16) (D_800D1890 * 0x64);
    if (D_800D1892 != 0xFF) {
        *(f32 *)((u8 *)D_800D154C + 0x44) = (f32) (u32) D_800D1892;
        if (*(f32 *)((u8 *)D_800D154C + 0x44) == 1.0f) {
            *(f32 *)((u8 *)D_800D154C + 0x44) = 0.5f;
        }
        if ((D_800BE616 != 0) && (D_800D154C->modelIndex == 0x28) && (*(u8 *)((u8 *)D_800D154C->nested_31C + 0x128) & 1)) {
            *(f32 *)((u8 *)D_800D154C + 0x44) = (f32) (*(f32 *)((u8 *)D_800D154C + 0x44) * D_8009A13C);
        }
    }
    func_15075498();
}
extern u8 *D_800D2108;


void func_15075650(void) {
    u8 count;
    u8 limit;
    u8 previous;
    u8 override;
    u8 selected;

    limit = D_800D2108[D_800D154C->pad10F[0x30]] - 1;
    override = D_800D154C->pad21F[0];
    if (override != 0) {
        limit = override;
    }
    count = limit - D_800D154C->pad21F[1];
    if (D_800D1891 == 0xFF) {
        if (D_800D154C->pad223[0] != 13) {
            D_800D154C->field_21E = D_800D154C->pad21F[1] + func_150ADA20() % count;
        }
    } else if (D_800D1891 == 0xFE) {
        if (D_800D154C->pad223[0] != 13) {
            s32 current = D_800D154C->field_21E;

            previous = current - 1;
            if (current <= D_800D154C->pad21F[1]) {
                previous = limit - 1;
            }
            selected = D_800D154C->pad21F[1] + func_150ADA20() % count;
            if (selected != previous) {
                D_800D154C->field_21E = selected;
            }
        }
    } else if (D_800D1891 == 0xFF) {
        D_800D154C->field_21E = limit - 1;
    } else {
        selected = D_800D1891;
        D_800D154C->field_21E = selected;
    }
    D_800D154C->pad223[0] = 0;
    D_800D154C->unk_21C = D_800D1890 * 100;
    if (D_800D1892 != 0xFF) {
        D_800D154C->unk_44 = D_800D1892;
        if (D_800D154C->unk_44 == 1.0f) {
            D_800D154C->unk_44 = 0.5f;
        }
    }
    if (D_800D154C->field_21E < D_800D154C->pad21F[1]) {
        D_800D154C->field_21E = D_800D154C->pad21F[1];
    }
    func_15075498();
}
typedef struct {
    u8 pad_0[8];
    s16 values[1][4];
} GameA28B0ValueGrid;

extern GameA28B0ValueGrid **D_800D2104;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15075884(void) {
    f32 x;
    f32 z;
    f32 distance;
    u8 *point;

    func_15075548();
    point = (u8 *) D_800D2104[D_800D154C->pad10F[0x30]] + D_800D154C->field_21E * 8;
    x = (f32) *(s16 *) (point + 8) - D_800D154C->position_x;
    z = (f32) *(s16 *) (point + 12) - D_800D154C->position_z;
    distance = sqrtf(x * x + z * z);
    x = (f32) (u32) D_800D1891;
    *(f32 *) ((u8 *) D_800D154C + 0x44) = 2.0f * (distance / x);
}
void func_15075938(void) {
    s32 position;
    s32 desired;
    s32 matched;

    matched = 0;
    position = D_800D154C->field_21E - (s8)D_800D154C->pad21F[2];
    if (position < 0) {
        position += D_800D2108[D_800D154C->pad10F[0x30]] - 1;
    } else if (position >= D_800D2108[D_800D154C->pad10F[0x30]] - 1) {
        position -= D_800D2108[D_800D154C->pad10F[0x30]] - 1;
    }
    desired = D_800D1891 == 0xFF ? D_800D2108[D_800D154C->pad10F[0x30]] - 2 : D_800D1891;
    if (D_800D1892 == 0) {
        if (desired == position) {
            matched = 1;
        }
    } else if (D_800D1892 == 1) {
        if (desired != position) {
            matched = 1;
        }
    } else if (D_800D1892 == 2) {
        if (desired < position) {
            matched = 1;
        }
    } else if (position < desired) {
        matched = 1;
    }
    if (matched != 0) {
        func_15075400(D_800D1890);
    }
}


void func_15075A50(void) {
    u8 temp_v0;

    temp_v0 = D_800D154C->field_21E;
    if (((D_800D1892 == 0) && (D_800D1891 == temp_v0)) || ((D_800D1892 == 1) && (D_800D1891 != temp_v0))) {
        func_15075400((s32) D_800D1890);
    }
}
f32 fabsf(f32);
#pragma intrinsic(fabsf)
void func_15075AAC(void) {
    f32 absolute_x;
    f32 x;
    f32 z;
    u8 *point;

    func_15075548();
    point = (u8 *) D_800D2104[D_800D154C->pad10F[0x30]] + D_800D1891 * 8;
    x = (f32) *(s16 *) point - D_800D154C->position_x;
    z = (f32) *(s16 *) (point + 4) - D_800D154C->position_z;
    absolute_x = fabsf(x);
    if (fabsf(z) + absolute_x < 40.0f) {
        *(s16 *) ((u8 *) D_800D154C + 0x21C) = 0;
        *(f32 *) ((u8 *) D_800D154C + 0x3C) = 0.0f;
    }
}
void func_15075B60(void) {
    func_15075548();
    D_800D154C->pad223[0] = 0xA;
}
void func_15075B8C(void) {
    func_15075650();
    D_800D154C->pad223[0] = 0xA;
}
void func_15075BB8(void) {
    func_15075548();
    *(u16 *)((u8 *)D_800D154C + 0x22C) =
        (u16) (*(u16 *)((u8 *)D_800D154C + 0x22C) | 2);
}

void func_15075BE8(void) {
    if (D_800D1893 != 0) {
        *(u16 *)((u8 *)D_800D154C + 0x22C) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x22C) | 0x80);
    }
    D_800D154C->pad233[0] = D_800D1890;
}
void func_15075C24(void) {
    if (D_800D1893 != 1) {
        *(f32 *)((u8 *)D_800D154C + 0x20) = (f32) (s16) ((D_800D1892 << 8) | D_800D1890);
    }
    if (D_800D1893 != 2) {
        *(f32 *)((u8 *)D_800D154C + 0x24) = (f32) (s8) D_800D1891;
    }
}
void func_15075CA0(void) {
    func_15075548();
    D_800D154C->pad223[0] = 1;
}
void func_15075CCC(void) {
    func_15075548();
    D_800D154C->pad223[0] = 0x10;
    D_800D154C->pad22A[7] = D_800D1891;
}
void func_15075D0C(void) {
    func_15075548();
    D_800D154C->pad223[0] = 0xF;
}
void func_15075D38(void) {
    func_15075CA0();
    D_800D154C->pad223[0] = 0xE;
}
void func_15075D64(void) {
    func_15075548();
    D_800D154C->pad223[0] = 0xC;
    D_800D154C->field_222 = 0;
}
void func_15075D9C(void) {
    func_15075548();
    D_800D154C->pad223[0] = 9;
}
void func_15075DC8(void) {
    func_15075CA0();
}
s32 func_1507BB28(s32, s32);

void func_15075DE8(void) {
    if (D_800D1891 == 0) {
        D_800D1891 = D_800D154C->field_232;
    }
    if (D_800D1893 != 0) {
        D_800D154C->field_232 = D_800D1893;
    }
    *(s32 *)((u8 *)D_800D154C + 0x218) =
        func_1507BB28(0, D_800D1891);
    *(s32 *)((u8 *)D_800D154C + 0x218) =
        *(s32 *)((u8 *)D_800D154C + 0x218) - 5;
}
void func_15075E6C(void) {
    func_15075548();
    D_800D154C->pad223[0] = 2;
}
void func_15075E98(void) {
    D_800D154C->field_235 = D_800D1890;
}

void func_15075EB4(void) {
    if ((u32) (func_150ADA20() % 100U) < (u8) D_800D1892) {
        func_15075400((s32) D_800D1890);
    }
}


void func_15075F00(void) {
    D_800D154C->pad233[1] = D_800D1890;
    D_800D154C->field_236 = D_800D1891;
    D_800D154C->pad237 = D_800D1892;
}
void func_15075F40(void) {
    func_15075548();
    D_800D154C->pad223[0] = 3;
}
void func_15075F6C(void) {
    if (D_800D1890 != 0) {
        if (D_800D1892 == 0) {
            *(f32 *)((u8 *)D_800D154C + 0x20) = (f32)(u32)D_800D1890;
        } else {
            *(f32 *)((u8 *)D_800D154C + 0x20) = (f32)-(s32)D_800D1890;
        }
    }
    if (D_800D1891 != 0) {
        *(f32 *)((u8 *)D_800D154C + 0x24) = (f32)(u32)D_800D1891;
    }
    D_800D154C->unk_2C[0xE] = D_800D1893;
}
/* Call context: func_15075548: unique active declaration in the allowed source */
void func_15075548(void);

extern f32 D_8009A140;

void func_1507602C(void) {
    f32 temp_fa0;
    f32 temp_fv1;
    f32 var_fa1;
    void *temp_v1;

    func_15075548();
    D_800D154C->field_21E = D_800D1891;
    temp_v1 = (u8 *)D_800D2104[D_800D154C->pad10F[0x30]] + (D_800D1891 * 8);
    temp_fv1 = (f32) *(s16 *)((u8 *)temp_v1 + 8) - D_800D154C->position_x;
    temp_fa0 = (f32) *(s16 *)((u8 *)temp_v1 + 0xC) - D_800D154C->position_z;
    var_fa1 = 2.0f * (sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0)) / *(f32 *)((u8 *)D_800D154C + 0x44));
    if (var_fa1 < 12.0f) {
        *(f32 *)((u8 *)D_800D154C + 0x44) *= var_fa1 * D_8009A140;
        var_fa1 = 12.0f;
    }
    *(s16 *)((u8 *)D_800D154C + 0x21C) = (s16) (u32) (var_fa1 * 100.0f);
    *(f32 *)((u8 *)D_800D154C + 0x20) = (f32) (*(f32 *)((u8 *)D_800D154C + 0x24) * var_fa1 * 0.5f);
    D_800D154C->pad223[0] = 4;
}
void func_150761C8(void) {
    func_15075650();
    D_800D154C->pad223[0] = 5;
}
void func_150761F4(void) {
    D_800D154C->pad223[0] = 6;
    *(u16 *)((u8 *)D_800D154C + 0x22C) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x22C) & 0xFFFE);
}
void func_15076220(void) {
    func_150761F4();
    *(u16 *)((u8 *)D_800D154C + 0x22C) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x22C) | 1);
}
void func_15060778(s32, GameA28B0State *, u16, s32, s32, s32, s32);

void func_15076250(void) {
    s32 id;

    id = (D_800D1890 << 8) | D_800D1891;
    func_15060778(id, D_800D154C, 0x7D00, -100, 500, 2500, D_800D1892);
}
extern void func_1000CBA8(u8);

void func_150762B0(void) {
    func_1000CBA8(D_800D1890);
}

void func_150762D4(void) {
    func_151669A0((s32)D_800D154C->position_x,
                  (s32)(D_800D154C->position_y + 100.0f),
                  (s32)D_800D154C->position_z, 0.45f, 0xFF, 0);
}
void func_15076340(void) {
    if (D_800D154C->padCC[0x3B] == 0) {
        func_15075400((s32) D_800D1890);
    }
    if (D_800D1891 != 0) {
        D_800D154C->padCC[0x3B] = 0;
    }
}
void func_15076394(void) {
    D_800D154C->field_236 = D_800D1890;
}
void func_150763B0(void) {
    if (D_800D1890 == 0x80) {
        D_800D154C->pad1E5[0] = (*(u8 **)((u8 *)D_800D154C + 0x144))[0xF];
    } else {
        D_800D154C->pad1E5[0] = D_800D1890;
    }
    D_800D154C->pad1E5[2] = 0;
    if (D_800D1892 != 0) {
        D_800D154C->pad1E5[0] += func_150ADA20() % (u8) D_800D1892;
    }
    if (D_800D1893 == 1) {
        D_800D154C->pad1E5[1] = 0;
        D_800D154C->pad1E5[3] = 0;
        return;
    }
    if (D_800D1893 == 2) {
        D_800D154C->pad1E5[1] = D_800D1891;
        D_800D154C->pad1E5[3] = 0;
        return;
    }
    if (D_800D1891 == 0) {
        D_800D154C->pad1E5[1] = D_800D154C->pad1E5[0];
        D_800D154C->pad1E5[3] = 0;
    }
}
void func_150764C8(void) {
    D_800D154C->field_238 = D_800D1890;
}
void func_150764E4(void) {
    D_800D154C->field_239 = D_800D1890;
}

void func_15076500(void) {
    *(s16 *)((u8 *)D_800D154C + 0x22E) = (s16) ((D_800D1890 << 8) | D_800D1891);
}
extern u8 D_800CC3F5[];

void func_1507652C(void) {
    if (D_800D1891 != 0) {
        D_800CC3F5[*(u8 *)((u8 *)D_800D154C + 0x124) * 0x32C] = D_800D1890;
        return;
    }
    *(u8 *)((u8 *)D_800D154C + 0x125) = D_800D1890;
}
void func_1507659C(void) {
    *(f32 *)((u8 *)D_800D154C + 0x18) = (f32) (*(f32 *)((u8 *)D_800D154C + 0x18) + (f32) (D_800D1890 * 0x64));
    if (D_800D1893 != 0) {
        *(f32 *)((u8 *)D_800D154C + 0x18) = 1800.0f;
    }
}
void func_15076600(void) {

}
void func_15076608(void) {
    D_800D154C->field_24A = D_800D1890;
}
void func_15076624(void) {
    s32 mask = (D_800D1890 << 24) | (D_800D1891 << 16) | (D_800D1892 << 8) | D_800D1893;

    *(s32 *) ((u8 *) D_800D154C + 0xF8) |= mask;
}
void func_15076678(void) {
    s32 mask = (D_800D1890 << 24) | (D_800D1891 << 16) | (D_800D1892 << 8) | D_800D1893;

    *(s32 *) ((u8 *) D_800D154C + 0xF8) &= ~mask;
}
void func_150766D0(void) {
    f32 temp_fv0;

    temp_fv0 = *(f32 *)((u8 *)D_800D154C + 0x28);
    if (((temp_fv0 > 0.0f) && (D_800D1890 == 0)) || (((f32) (D_800D1890 * 0x32) < temp_fv0) && (D_800D1890 != 0))) {
        *(s16 *)((u8 *)D_800D154C + 0x21C) = 0x63;
        *(s32 *)((u8 *)D_800D154C + 0x218) = (s32) (*(s32 *)((u8 *)D_800D154C + 0x218) - 5);
    }
}
void func_15076760(void) {

}

void func_1504715C(void *, GameA28B0State *);
void func_1514B364(f32 *, void *, u8, s32);
void func_15197A7C();
void func_15076768(void) {
    f32 pos[3];
    f32 sp20[9];

    switch (D_800D1890) {
    case 0:
        func_15197A7C(D_800D154C);
        break;
    case 1: {
        struct127 *a1 = (struct127 *)D_800D154C;
        pos[0] = a1->x_position;
        pos[1] = -390.0f;
        pos[2] = a1->z_position;
        dummy_label_222019: ;
        func_1504715C(sp20, (GameA28B0State *)a1);
        func_1514B364(pos, sp20, 0xFF, 0);
        break;
    }
    }
}
u16 func_1505A630(f32, f32, s32);
extern struct127 D_800CC2D0[];
extern u16 D_800CC34A;

void func_150767F4(void) {
    GameA28B0State *other;
    s32 angle;

    other = (GameA28B0State *) ((u8 *)&D_800CC2D0 + D_800D154C->field_222 * 0x32C);
    angle = func_1505A630(other->position_x - D_800D154C->position_x,
                        D_800D154C->position_z - other->position_z, 0);
    if (((((u16) angle >> 8) -
           (*(u16 *)((u8 *)&D_800CC34A + D_800D154C->field_222 * 0x32C) >> 8) +
          D_800D1891) & 0xFF) < D_800D1891 * 2) {
        func_15075400(D_800D1890);
    }
}
typedef struct GameA28B0ObjectSlot {
    u8 bytes[0x32C];
} GameA28B0ObjectSlot;

typedef struct GameA28B0ModelRecord {
    u8 unk_00[0x17];
    u8 unk_17;
} GameA28B0ModelRecord;

extern GameA28B0ModelRecord *D_800D1C90[];

void func_150768DC(void) {
    f32 distance;
    f32 nearest;
    struct127 *selected;
    s32 index;
    s32 current_index;
    s32 width;
    u8 direction;
    GameA28B0ModelRecord *record;

    nearest = D_800D1890 * 8;
    D_800D154C->field_A8 = 0;
    current_index = (struct127 *)D_800D154C - D_800CC2D0;
    for (index = 0; index < 25; index++) {
        if ((D_800CC2D0[index].interaction_state != 0) && (D_800CC2D0[index].health != 0) &&
            (D_800CC2D0[index].unkF8 & 0x20) && (index != current_index) &&
            ((D_800D1891 != 0) || (D_800CC2D0[index].id != D_800D154C->modelIndex))) {
            if (fabsf(D_800D154C->position_y - D_800CC2D0[index].y_position) > 50.0f) {
                continue;
            }
            distance = func_1505A72C(D_800D154C, &D_800CC2D0[index]);
            if (distance < nearest) {
                record = D_800D1C90[D_800D154C->modelIndex];
                width = record->unk_17;
                direction = func_1505A630(D_800CC2D0[index].x_position - D_800D154C->position_x,
                    D_800D154C->position_z - D_800CC2D0[index].z_position, 0) >> 8;
                if ((((D_800D154C->field_76 >> 8) + ((struct127 *)D_800D154C)->unk2CA -
                    direction + width / 2) & 0xFF) < width) {
                    D_800D154C->field_A8 = index + 0x80;
                    nearest = distance;
                }
            }
        }
    }
    if (D_800D154C->field_A8 != 0) {
        ((struct127 *)D_800D154C)->unk218 = (struct216 *)func_1507BB28(0, D_800D1893);
        ((struct127 *)D_800D154C)->unk218 -= 1;
        if (D_800D1892 != 0) {
            s32 slot = D_800D154C->field_A8 & 0x7F;

            selected = &D_800CC2D0[slot];
            selected->unk218 = NULL;
            selected->unk232 = D_800D1892;
            selected->unk222 = current_index;
        }
    }
}
void func_15076B5C(void) {
    D_800D154C->field_222 = D_800D154C->field_A8 & 0x7F;
}
void func_15076B78(void) {
    D_800D154C->field_5 = D_800D1890;
}

void func_15076B94(void) {
    s32 i;

    i = (GameA28B0ObjectSlot *)D_800D154C - ((GameA28B0ObjectSlot *)&D_800CC2D0);
    if (D_800D1891 != 0) {
        i = 25;
    }
    for (; i != 0; i--) {
        if ((D_800D1890 == ((GameA28B0ObjectSlot *)&D_800CC2D0)[i - 1].bytes[4]) && (((GameA28B0ObjectSlot *)&D_800CC2D0)[i - 1].bytes[0x1CA] != 0)) {
                func_15075548();
                D_800D154C->pad223[0] = 9;
                D_800D154C->field_222 = i - 1;
                *(s16 *)((u8 *)D_800D154C + 0x21C) = 1000;
                return;
        }
    }
}
void func_1506160C(u8 *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4);

void func_15076C7C(void) {
    func_1506160C((u8 *)D_800D154C, 1, D_800D1890, 0, 0);
}
void func_15076CB4(void) {
    D_800D154C->field_76 = D_800D154C->field_78;
}
/* Call context: func_15060F28: unique active project prototype */
void func_15060F28(u8 *, s32);

void func_15076CCC(void) {
    *(s16 *)((u8 *)D_800D154C + 0x21C) = 0x2710;
    func_15060F28((u8 *) D_800D154C, 1);
}
void func_15076D04(void) {
    *(f32 *)((u8 *)D_800D154C + 0x3C) = (f32)(u32)D_800D1890;
}

void func_15076D3C(void) {
    f32 scale = 0.01f;
    s16 x = D_800D1890 | (D_800D1891 << 8);
    s16 y = D_800D1892 | (D_800D1893 << 8);

    *(f32 *) ((u8 *) D_800D154C + 0x14C) = (f32) x * scale;
    *(f32 *) ((u8 *) D_800D154C + 0x150) = (f32) y * scale;
    *(f32 *) ((u8 *) D_800D154C + 0x154) = *(f32 *) ((u8 *) D_800D154C + 0x14C);
    *(f32 *) ((u8 *) D_800D154C + 0x158) = *(f32 *) ((u8 *) D_800D154C + 0x150);
    func_15062BDC((u8 *)D_800D154C, *(f32 *) ((u8 *) D_800D154C + 0x14C), *(f32 *) ((u8 *) D_800D154C + 0x150));
}
void func_15076DF4(void) {
    D_800D154C->field_0 = D_800D1890;
}
void func_15076E10(void) {
    D_800D154C->pad10F[0xC1] = D_800D1890;
    *(u16 *)((u8 *)D_800D154C + 0x22C) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x22C) | D_800D1891);
}
void func_15076E48(void) {
}
/* Call context: func_15075548: unique active project prototype */

void func_15076E50(void) {
    func_15075548();
    *(f32 *)((u8 *)D_800D154C + 0x20) = (f32) ((f32) (func_150ADA20() % 20U) + 55.0f);
    *(f32 *)((u8 *)D_800D154C + 0x24) = 2.0f;
    D_800D154C->field_78 = (u16) (func_150ADA20(&D_800D154C) % 65535U);
    *(f32 *)((u8 *)D_800D154C + 0x3C) = (f32) ((func_150ADA20(&D_800D154C) % 20U) + 0xF);
    *(f32 *)((u8 *)D_800D154C + 0x44) = (f32) *(f32 *)((u8 *)D_800D154C + 0x3C);
    D_800D154C->pad223[0] = 7;
}
/* Call context: func_15060F28: unique active project prototype */

void func_15076F40(void) {
    *(s16 *)((u8 *)D_800D154C + 0x21C) = 0x3E8;
    func_15060F28((u8 *) D_800D154C, 1);
}
void func_15076F78(void) {
    s32 value;

    value = *(s8 *)&D_800D1890;
    *(s16 *)((u8 *)D_800D154C + 0xCC) = value;
    value = *(s8 *)&D_800D1891;
    *(s16 *)((u8 *)D_800D154C + 0xCE) = value;
}
void func_15076FA8(void) {
    f32 *actor;

    if (D_800D1893 == 0) {
        s16 offset;

        offset = (func_150ADA20() % D_800D1890) - ((s32)D_800D1890 / 2);
        actor = (f32 *)D_800D154C;
        actor[5] += (f32)offset * 3.0f;
        offset = (func_150ADA20() % D_800D1891) - ((s32)D_800D1891 / 2);
        actor = (f32 *)D_800D154C;
        actor[7] += (f32)offset * 3.0f;
    } else {
        f32 minimum;

        actor = (f32 *)D_800D154C;
        minimum = (f32)(u32)D_800D1893;
        if (actor[0xF] < minimum) {
            actor[0xF] = minimum;
        }
    }
}
extern f32 D_800CC30C;

void func_150770E4(void) {
    if (*(f32 *)((u8 *) &D_800CC30C + (D_800D154C->field_222 * 0x32C)) < (f32)(u32)D_800D1892) {
        func_15075400((s32) D_800D1893);
    }
}
void func_15077174(void) {
    D_800D154C->field_10E = D_800D1890;
}
void func_10010630(u16, GameA28B0State *, s32, s32, s32);

void func_15077190(void) {
    s32 value;
    s32 shiftedByte;

    value = (D_800D1890 << 8) | D_800D1891;
    if (value != 0) {
        shiftedByte = D_800D1892 << 7;
        func_10010630(value, D_800D154C, shiftedByte, 0x1F4, 0x9C4);
    }
}
/* Call context: func_1502EA60: unique active project prototype */
/* Call context: func_1502EA7C: unique active project prototype */
/* Call context: func_1506160C: unique active project prototype */
void func_1502EA60(u8 *, s32);
void func_1502EA7C(u8 *, s32);

void func_150771F0(void) {
    u8 first;
    u8 second;
    u8 mode;

    if (D_800D1893 == 0) {
        first = D_800D1890;
        second = D_800D1891;
        if (D_800D1892 != 0) {
            mode = 1;
        } else {
            mode = 2;
        }
        func_1506160C((u8 *) D_800D154C, mode, first, second, 0U);
        return;
    }
    if (D_800D1892 == 0) {
        func_1502EA60((u8 *) D_800D154C, (s32) D_800D1890);
        return;
    }
    func_1502EA7C((u8 *) D_800D154C, (s32) D_800D1890);
}
void func_15077294(void) {
    switch (D_800D1891) {                           /* irregular */
    case 0:
        D_800D154C->pad10F[0xBB] = D_800D1890;
        return;
    case 1:
        D_800D154C->pad10F[0xBB] -= 1;
        return;
    }
}
void func_150772E8(void) {
    func_1503DE70(D_800D154C, (s32) D_800D1890, -1);
}
void func_15077318(void) {
    if (D_800D1890 != 0) {
        D_800D154C->padCC[0x35] |= 1;
        return;
    }
    D_800D154C->padCC[0x35] &= 0xFFFE;
}
void func_1507735C(void) {
}
void func_15077364(void) {
    if (D_800D1893 != 0) {
        D_800D1890 += func_150ADA20() % (u8) D_800D1893;
    }
    D_800D154C->unk_246[0] = D_800D1890;
    D_800D154C->unk_246[3] = 0;
    D_800D154C->unk_246[1] = D_800D1891;
    D_800D154C->unk_246[2] = D_800D1892;
}
extern s32 D_800BE9E4;

void func_15077404(void) {
    if (D_800D1893 != 0) {
        s16 var_v0;
        s16 delta;

        var_v0 = D_800D154C->unk_246[3] + ((D_800D154C->unk_246[0] & 0x1F) << 8);
        delta = (D_800D1891 << 8) + D_800D1892;
        var_v0 += delta * D_800BE9E4;
        if (var_v0 < 0) {
            var_v0 = 0;
        }
        D_800D154C->unk_246[0] = (var_v0 >> 8) | 0x80;
        D_800D154C->unk_246[3] = (u8) var_v0;
    } else {
        D_800D154C->unk_246[0] = D_800D1890;
    }
}
void func_150774B4(void) {
    u8 temp_v1;

    temp_v1 = D_800D154C->unk_211;
    if ((D_800D154C->unk_20F == temp_v1) || (temp_v1 == 0xFF)) {
        D_800D154C->unk_25C |= 0x800;
        func_15075400((s32) D_800D1890);
    }
}
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
s32 func_15086098(f32, f32, f32, s8, s8, u8 *, u8 *);
s32 func_15086364(s32, s8, s8, u8 *, u8 *);
f32 func_150ADA68(void);

/* 16-byte path node; same record as GameB3020Point in game_B3020.c. */
typedef struct GameA28B0PathNode {
    s16 x;
    s16 y;
    s16 z;
    u8 group;
    u8 unk_07;
    u8 radius;
    u8 links[5];
    u8 room;
    u8 unk_0F;
} GameA28B0PathNode;

extern GameA28B0PathNode *D_800D2350;
extern s32 D_800D2354;

/* Script command: pick the next path node for the current actor and store its position in the actor's grid. */
void func_15077508(void) {
    s32 target;
    f32 x;
    f32 y;
    f32 z;
    s8 first_flag;
    s8 second_flag;
    s32 index;
    s32 choice;
    GameA28B0PathNode *node;
    GameA28B0PathNode *previous;
    f32 random;
    f32 distance;
    f32 best;
    f32 dirX;
    f32 dirZ;

    target = 0xFF;
    if (D_800D1890 != 1) {
        if (D_800D154C->unk_20F == D_800D154C->unk_211) {
            D_800D154C->unk_216 = 0;
            D_800D154C->unk_25C |= 0x800;
            return;
        }
        if (D_800D154C->unk_211 == 0xFF) {
            D_800D154C->unk_216 = 0;
        }
    }
    D_800D154C->unk_25C &= ~0x800;
    if (D_800D2108[D_800D154C->pad10F[0x30]] - 1 > 0) {
        second_flag = 0;
        first_flag = 0;
        if (D_800D154C->unk_211 != 0xFF) {
            first_flag = 1;
        }
        if (D_800D154C->unk_212 != 0xFF) {
            second_flag = 1;
        }
        if (D_800D154C->unk_20F == 0xFF) {
            if (D_800D1890 == 1) {
                second_flag = 0;
                first_flag = 0;
                target = D_800D154C->unk_210;
            }
            if (target == 0xFF) {
                target = func_15086098(D_800D154C->position_x, D_800D154C->position_y, D_800D154C->position_z,
                    first_flag, second_flag, &D_800D154C->unk_211, &D_800D154C->unk_212);
            }
        } else if (D_800D154C->unk_20F != 0xFF) {
            if (D_800D1890 == 1) {
                choice = 0xFF;
                node = &D_800D2350[D_800D154C->unk_20F];
                // RULE-EXCEPTION: compiler-deleted body (maintainer ruling 2026-12-22, MATCH-PENDING): this direction from the
                // previous node is never read. The ROM keeps the outer test (0x15077674 lbu, 0x15077684 beq to the next
                // instruction) and skips seven temporaries ($t9 at 0x15077664, then $t7 at 0x150776A8), which fits one index
                // shift and two lh, lh, subu deltas. It shows nothing of the sqrtf, the divisions or the zero-length guard, so
                // their wording is a guess: `if (distance == 0.0f) distance = 1.0f;` and a `> 0.0f` test give the same bytes.
                // Without the body the empty test scores 5773; without the guard it scores 5388. The rules checker does not
                // flag this form.
                if (D_800D154C->unk_210 != 0xFF) {
                    previous = &D_800D2350[D_800D154C->unk_210];
                    dirX = node->x - previous->x;
                    dirZ = node->z - previous->z;
                    distance = sqrtf(dirX * dirX + dirZ * dirZ);
                    if (distance != 0.0f) {
                        dirX /= distance;
                        dirZ /= distance;
                    } else {
                        dirX = 0.0f;
                        dirZ = 0.0f;
                    }
                }
                best = 10.0f;
                for (index = 0; index < 5; index++) {
                    if (node->links[index] != 0xFF && D_800D154C->unk_210 != node->links[index]) {
                        random = func_150ADA68();
                        if (random < best) {
                            best = random;
                            choice = node->links[index];
                        }
                    }
                }
                target = choice;
                if (choice == 0xFF) {
                    D_800D154C->unk_25C |= 0x800;
                    target = D_800D154C->unk_210;
                }
            } else {
                target = func_15086364(D_800D154C->unk_20F, first_flag, second_flag, &D_800D154C->unk_211,
                    &D_800D154C->unk_212);
            }
        }
        if (target != 0xFF) {
            D_800D154C->field_21E = 0;
            if (func_15086CBC(target, &x, &y, &z) != 0) {
                D_800D154C->unk_216 = D_800D2354;
                D_800D154C->unk_210 = D_800D154C->unk_20F;
                D_800D154C->unk_20F = target;
                // RULE-EXCEPTION: bare block scope (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM keeps the node
                // index shift after the unk_20F store (0x15077798 sll) and leaves the bc1f delay slot empty (0x15077800
                // nop); without the block, function-scope locals score 700.
                {
                    f32 width = D_800D2350[target].radius * 2.0f;
                    f32 dx = x - D_800D154C->position_x;
                    f32 dz = z - D_800D154C->position_z;
                    f32 length = sqrtf(dx * dx + dz * dz);

                    if (length > 1.0f) {
                        length = func_150ADA68() * width / length;
                        x -= dz * length;
                        z += dx * length;
                    }
                }
                D_800D2104[D_800D154C->pad10F[0x30]]->values[0][0] = x;
                D_800D2104[D_800D154C->pad10F[0x30]]->values[0][1] = y;
                D_800D2104[D_800D154C->pad10F[0x30]]->values[0][2] = z;
            }
        }
    }
}
void func_150778F0(void) {
    u8 limit;
    u8 override;
    u8 minimum;

    limit = D_800D2108[D_800D154C->pad10F[0x30]] - 1;
    override = D_800D154C->pad21F[0];
    if (override != 0) {
        limit = override;
    }
    D_800D154C->field_21E += (s8) D_800D154C->pad21F[2];
    D_800D154C->field_21E += limit;
    D_800D154C->field_21E %= limit;
    minimum = D_800D154C->pad21F[1];
    if (D_800D154C->field_21E < minimum) {
        D_800D154C->field_21E = minimum;
    }
}
void func_150779A8(void) {
    func_15075650();
    D_800D154C->pad223[0] = 0xB;
}
extern u8 D_800C3E78;
extern struct127 D_800CC2D0[];

void func_150779D4(void) {
    s32 *temp_a1;
    u8 var_v0;
    f32 distance;
    f32 threshold;

    var_v0 = 0;
    if (D_800D1892 != 0) {
        var_v0 = D_800D154C->field_222;
    }
    if ((var_v0 != *(u8 *) &D_800C3E78) && ((temp_a1 = (s32 *) ((u8 *) &D_800CC2D0 + var_v0 * 0x32C), (*(s32 *)((u8 *)temp_a1 + 0) != 1)) || (*(u8 *)((u8 *)temp_a1 + 0x65) == 0)) && ((distance = func_1505A6F8(D_800D154C, temp_a1)) < (threshold = (f32) (D_800D1893 * 8)))) {
        func_15075400((s32) D_800D1890);
    }
}
void func_15077AA0(void) {
    D_800D154C->field_239 = D_800D1890;
}
void func_15077ABC(void) {
    *(u8 *)((u8 *)D_800D154C + 0x258) = (u8) D_800D1890;
    *(u8 *)((u8 *)D_800D154C + 0x257) = D_800D1891;
    D_800D154C->pad7C[0xA] = (u8) (func_150ADA20() % 255U);
}
void func_15077B14(void) {
    D_800D154C->pad24B[1] = D_800D1890;
    D_800D154C->pad24B[2] = D_800D1891;
}
void func_15060A30();

void func_15077B44(void) {
    func_15060A30((D_800D1890 << 8) + D_800D1891, D_800D154C);
}
void func_15077B80(void) {
    s32 mask;

    mask = (D_800D1890 << 8) + D_800D1891;
    D_800D154C->unk_25C |= mask;
}
struct127 *func_1505F0AC(s32);

void func_15077BB4(void) {
    void *temp_v0;

    temp_v0 = func_1505F0AC(D_800D1891);
    *(s32 *)((u8 *)temp_v0 + 0x218) = 0;
    *(u8 *)((u8 *)temp_v0 + 0x232) = (u8) D_800D1890;
}
void func_15077BE4(void) {
    s32 mask;

    mask = (D_800D1890 << 8) + D_800D1891;
    mask = ~mask;
    D_800D154C->unk_25C &= mask;
}
void func_15077C1C(void) {
    D_800D154C->field_23D = D_800D1890;
}
extern f32 D_8009A148;

void func_15077C38(void) {
    f32 distance;
    f32 best;
    s32 *entry;
    s32 i;

    best = D_8009A148;
    D_800D154C->field_222 = 0;
    for (i = 0, entry = (s32 *)D_800CC2D0; i != 25; i++, entry = (s32 *)((u8 *)entry + 0x32C)) {
        if (*entry != 0 && *(u8 *)((u8 *)entry + 0x1CA) != 0 &&
            (*(u8 *)((u8 *)entry + 0x125) == 0 || *(u8 *)((u8 *)entry + 0x125) == 0xFF) &&
            (*(u8 *)((u8 *)entry + 0x65) == 0 || D_800D1892 != 0) &&
            (D_800D1890 == *(u8 *)((u8 *)entry + 4) ||
             (D_800D1891 == *entry && *(u8 *)((u8 *)entry + 0x104) == 0))) {
            if (D_800D1893 == 0) {
                D_800D154C->field_222 = i;
                return;
            }
            distance = func_1505A72C(D_800D154C, entry);
            if (distance < best) {
                best = distance;
                D_800D154C->field_222 = i;
            }
        }
    }
}
void func_15077DA0(void) {
    D_800D154C->field_21E = D_800D1890;
}
void func_15077DBC(void) {
    if (D_800D1890 != 0xFA) {
        D_800D154C->field_21E = D_800D1890;
    }
    D_800D154C->position_x = D_800D2104[D_800D154C->pad10F[0x30]]->values[D_800D154C->field_21E][0];
    D_800D154C->position_y = D_800D2104[D_800D154C->pad10F[0x30]]->values[D_800D154C->field_21E][1];
    D_800D154C->position_z = D_800D2104[D_800D154C->pad10F[0x30]]->values[D_800D154C->field_21E][2];
}
/* Call context: func_10012718: unique active project prototype */
void func_10012718(u16, u8 *, s32, s16, s32);

void func_15077E9C(void) {
    s32 id = (D_800D1890 << 8) + D_800D1891;

    func_10012718(id, (u8 *) D_800D154C, 0x5DC0, 0x1F4, 0x9C4);
}
void func_15077EEC(void) {
    D_800D154C->field_254 = D_800D1890;
}
void func_15077F08(void) {
    *(s16 *)((u8 *)D_800D154C + 0x1EA) = (s16) ((D_800D1890 << 8) | D_800D1891);
}
void func_15077F34(void) {
    D_800D154C->pad24B[4] = D_800D1890;
    D_800D154C->pad24B[5] = D_800D1891;
}
void func_15056A00(GameA28B0State *, u8, u8);
extern u8 D_80099A3C;

void func_15077F64(void) {
    s32 pad[2];
    u8 angle;
    u8 mode;
    s16 *point;
    f32 x;
    f32 z;

    mode = D_800D1890 - 1;
    point = (s16 *)((u8 *)D_800D2104[D_800D154C->pad10F[0x30]] + D_800D154C->field_21E * 8);
    x = (f32)point[4] - D_800D154C->position_x;
    z = D_800D154C->position_z - (f32)point[6];
    D_800D154C->field_78 = func_1505A630(x, z, 0);
    angle = (D_800D154C->field_78 - D_800D154C->field_76) >> 8;
    if (angle & 0x80) {
        angle = -angle;
    }
    if ((&D_80099A3C)[mode * 10] < angle) {
        D_800D154C->pad24B[5] = D_800D1891;
        func_15056A00(D_800D154C, angle, mode);
    }
}
extern u8 D_800C3E78;
extern struct127 D_800CC2D0[];

void func_15078074(void) {
    f32 temp_fs0;
    s32 var_s0;
    s32 *var_s1;

    temp_fs0 = (f32) (D_800D1893 * 8);
    for (var_s0 = 0, var_s1 = (s32 *)D_800CC2D0; var_s0 < 0x19; var_s0++, var_s1 = (s32 *) ((u8 *) var_s1 + 0x32C)) {
        if ((*var_s1 != 0) && (var_s0 != D_800C3E78) && (func_1505A6F8(D_800D154C, var_s1) < temp_fs0)) {
            func_15075400((s32) D_800D1890);
            return;
        }
    }
}
void func_1507813C(void) {
    s32 index = D_800D154C->field_222;

    if (*(s32 *) ((u8 *) &D_800CC2D0 + index * 0x32C) == 0) {
        func_15075400((s32) D_800D1890);
    }
}
void func_150781A4(void) {
    D_800D154C->pad23F[0] = D_800D1891;
    D_800D154C->pad23F[1] = D_800D1892;
    D_800D154C->pad23F[2] = D_800D1890;
    D_800D154C->pad23F[3] = D_800D1893;
}
void func_150781F4(void) {
    f32 x;
    f32 z;
    f32 distance;
    s16 *point;
    s32 index;

    index = D_800D1891 + 1;
    point = (s16 *)((u8 *)D_800D2104[D_800D154C->pad10F[0x30]] + index * 8);
    x = (f32)point[0] - D_800D154C->position_x;
    z = (f32)point[2] - D_800D154C->position_z;
    distance = sqrtf(x * x + z * z);
    x = (f32)(D_800D1893 * 8);
    if (((D_800D1892 == 0) && (distance < x)) ||
        ((D_800D1892 != 0) && (x < distance))) {
        func_15075400(D_800D1890);
    }
}
void func_150782CC(void) {
    D_800D154C->field_23E = D_800D1890;
}
void func_150782E8(void) {
    if (((D_800D1892 == 0) && (D_800D1891 == D_800D154C->unk_2C[0xF])) || ((D_800D1892 == 1) && (D_800D1891 != D_800D154C->unk_2C[0xF]))) {
        func_15075400((s32) D_800D1890);
    }
}

void func_15078358(void) {
    s32 temp_v0;

    temp_v0 = func_15083FB0(D_800D1890);
    D_800D154C->field_222 = temp_v0;
    if (temp_v0 == -1) {
        D_800D154C->field_222 = 0;
    }
}
extern f32 D_800CC2E8;

void func_1507839C(void) {
    f32 var_fv0;
    f32 var_fv1;

    if (D_800D1892 == 0) {
        var_fv0 = func_1505A6F8(D_800D154C, (s32 *)((u8 *)&D_800CC2D0 + D_800D154C->field_222 * 0x32C));
    } else if (D_800D1892 == 1) {
        var_fv0 = func_1505A72C(D_800D154C, (s32 *)((u8 *)&D_800CC2D0 + D_800D154C->field_222 * 0x32C));
    } else {
        var_fv0 = fabsf(D_800D154C->position_y - *(f32 *)((u8 *)&D_800CC2E8 + D_800D154C->field_222 * 0x32C));
    }
    var_fv1 = (f32) (D_800D1893 * 8);
    if (D_800D1893 == 0xFF) {
        var_fv1 = (f32) (D_800D154C->field_23D * 8);
    }
    if (((D_800D1891 == 0) && (var_fv0 < var_fv1)) || ((D_800D1891 == 1) && (var_fv1 < var_fv0))) {
        func_15075400((s32) D_800D1890);
    }
}
void func_15078520(void) {
    func_15075400((s32) D_800D1890);
}
f32 func_15047D60(f32);
f32 func_150484A0(f32, f32);
f32 func_15047C00(f32);

void func_15078544(void) {
    f32 x;
    f32 y;
    f32 z;
    f32 offset_x;
    f32 offset_z;
    f32 cosine;
    f32 sine;
    f32 radians;
    u8 angle;
    s32 mode;
    s32 command;

    command = D_800D1890;
    mode = command >> 6;
    D_800D1890 = command & 0x3F;
    y = ((GameA28B0State *)((u8 *)&D_800CC2D0 + D_800D154C->field_222 * 0x32C))->position_y;
    x = ((GameA28B0State *)((u8 *)&D_800CC2D0 + D_800D154C->field_222 * 0x32C))->position_x;
    z = ((GameA28B0State *)((u8 *)&D_800CC2D0 + D_800D154C->field_222 * 0x32C))->position_z;
    offset_x = (((s8)D_800D1891 * 16) | (D_800D1893 >> 4)) * 8;
    offset_z = (((s8)D_800D1892 * 16) | (D_800D1893 & 15)) * 8;
    if (mode == 0) {
        angle = (u8)(((GameA28B0State *)((u8 *)&D_800CC2D0 + D_800D154C->field_222 * 0x32C))->field_7A >> 8) - 0x40;
        cosine = func_15048A40(angle);
        sine = func_150489B0(angle);
    } else if (mode == 1) {
        cosine = 0.0f;
        sine = 1.0f;
    } else {
        radians = func_150484A0(D_800D154C->position_x - x, D_800D154C->position_z - z);
        cosine = func_15047D60(radians);
        sine = func_15047C00(radians);
    }
    x += offset_x * sine + offset_z * cosine;
    z += offset_z * sine - offset_x * cosine;
    *(s16 *)((u8 *)D_800D2104[D_800D154C->pad10F[0x30]] + D_800D1890 * 8 + 8) = (s32)x;
    *(s16 *)((u8 *)D_800D2104[D_800D154C->pad10F[0x30]] + D_800D1890 * 8 + 10) = (s32)y;
    *(s16 *)((u8 *)D_800D2104[D_800D154C->pad10F[0x30]] + D_800D1890 * 8 + 12) = (s32)z;
}
extern u8 D_800CC5A0[];

void func_1507879C(void) {
    f32 value;
    f32 *state;

    state = *(f32 **)(D_800CC5A0 + D_800D154C->field_222 * 0x32C);
    value = state[2];
    if (((D_800D1892 == 0) && (value < (f32)(u32)D_800D1891)) ||
        ((D_800D1892 == 1) && ((f32)(u32)D_800D1891 < value))) {
        func_15075400(D_800D1890);
    }
}
void func_15078874(void) {
    D_800D154C->field_251 = D_800D1890;
}
void func_15078890(void) {
    u32 mode = D_800D1892;

    if (((mode == 0) && (D_800D1891 == *(u8 *)((u8 *)D_800D154C + 0x251))) || ((mode == 1) && (D_800D1891 != *(u8 *)((u8 *)D_800D154C + 0x251)))) {
        func_15075400((s32) D_800D1890);
    }
}
extern u8 D_800CC521;

void func_15078900(void) {
    if (D_800D1893 != 0) {
        if (D_800D154C->field_222 == 0) {
            func_15075400((s32) D_800D1890);
        }
    } else if (((D_800D1892 == 0) && (D_800D1891 == *(&D_800CC521 + (D_800D154C->field_222 * 0x32C)))) || ((D_800D1892 == 1) && (D_800D1891 != *(&D_800CC521 + (D_800D154C->field_222 * 0x32C))))) {
        func_15075400((s32) D_800D1890);
    }
}
extern u8 D_800CC5A0[];

void func_15078A08(void) {
    void *temp_a0;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)D_800D154C + 0x2D0);
    temp_a0 = *(void **)(D_800CC5A0 + (D_800D154C->field_222 * 0x32C));
    *(f32 *)((u8 *)temp_v0 + 8) = *(f32 *)((u8 *)temp_a0 + 8);
    *(f32 *)((u8 *)temp_v0 + 0xC) = *(f32 *)((u8 *)temp_a0 + 0xC);
}
extern u8 D_800BE9EC;

s32 func_15078A60(s32 arg0) {
    s32 value;

    // RULE-EXCEPTION: uninitialised read, an out-of-range D_800D1892 skips the switch (0x15078A74 beqz $at,.L15078F58) and the comparison still loads value's home (0x15078F60 lw $a2,0x24($sp)), which only the cases store; value = 0 scores 7381 and a default case 7750
    switch (D_800D1892) {
    case 0:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].unk_3C;
        break;
    case 1:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].unk_2E4;
        break;
    case 2:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].unk_2E8;
        break;
    case 3:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].unk_2EC;
        break;
    case 4:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].position_y;
        break;
    case 5:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].unk_44;
        break;
    case 6: {
        f32 dx;
        f32 dz;
        u8 heading;
        GameA28B0State *other;
        s32 difference;

        other = &((GameA28B0State *)&D_800CC2D0)[arg0];
        // RULE-EXCEPTION: in-place update, heading -= 0x40 as its own statement; (field_7A >> 8) - 0x40 in one expression scores 2420 against the 170 relocation-only baseline (0x15078AC4 mfc1 $a2 becomes $a1)
        heading = other->field_7A >> 8;
        heading -= 0x40;
        dx = other->position_x - D_800D154C->position_x;
        dz = other->position_z - D_800D154C->position_z;
        difference = ((u8)(func_150484A0(dx, dz) * 40.743664f) - heading) & 0xFF;
        value = difference;
        if (difference > 128) {
            value = 256 - difference;
        }
        break;
    }
    case 7:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].pad10F[0x2D];
        break;
    case 8:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].padCC[0x38];
        break;
    case 9: {
        GameA28B0NestedState *nested;

        nested = ((GameA28B0State *)&D_800CC2D0)[arg0].nested_31C;
        value = 0;
        if (nested->unk_08 != 0 && nested->unk_16 != 0) {
            value = 2;
        }
        break;
    }
    case 10:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].unk_28;
        break;
    case 11:
        value = ((GameA28B0State *)&D_800CC2D0)->nested_31C->unk_78;
        break;
    case 12:
        value = ((GameA28B0State *)&D_800CC2D0)->nested_31C->unk_7D;
        break;
    case 13:
        value = ((GameA28B0State *)&D_800CC2D0)->padCC[0x36];
        break;
    case 14:
        value = D_800BE9EC;
        break;
    case 15:
        value = ((GameA28B0State *)&D_800CC2D0)[D_800D154C->field_222].modelIndex;
        break;
    case 16:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].pad10F[0xBB];
        break;
    case 17:
        value = ((GameA28B0State *)&D_800CC2D0)[D_800D154C->field_222].field_232;
        break;
    case 18:
        value = ((GameA28B0State *)&D_800CC2D0)[arg0].field_89;
        break;
    }
    if (((D_800D1891 == 0) && (value == D_800D1893)) ||
        ((D_800D1891 == 1) && (value != D_800D1893)) ||
        ((D_800D1891 == 2) && (value < D_800D1893)) ||
        ((D_800D1891 == 3) && (D_800D1893 < value)) ||
        ((D_800D1891 == 4) && (D_800D1893 >= value)) ||
        ((D_800D1891 == 5) && (value >= D_800D1893))) {
        return 1;
    }
    return 0;
}
s32 func_15078A60(s32);

void func_1507900C(void) {
    if (func_15078A60(0U) != 0) {
        func_15075400((s32) D_800D1890);
    }
}
s32 func_15078A60(s32);                              /* extern */
s32 func_1507BB28(s32, s32);                         /* extern */

void func_1507903C(void) {
    if (func_15078A60(0U) != 0) {
        *(s32 *)((u8 *)D_800D154C + 0x218) = func_1507BB28(0, D_800D1890);
        *(s32 *)((u8 *)D_800D154C + 0x218) = *(s32 *)((u8 *)D_800D154C + 0x218) - 5;
    }
}

void func_15079090(void) {
    if (func_15078A60(D_800C3E78) != 0) {
        func_15075400((s32) D_800D1890);
    }
}
extern u8 D_800C3E78;
s32 func_1507BB28(s32, s32);

void func_150790C4(void) {
    if (func_15078A60(D_800C3E78) != 0) {
        *(s32 *)((u8 *)D_800D154C + 0x218) = func_1507BB28(0, D_800D1890);
        *(s32 *)((u8 *)D_800D154C + 0x218) -= 5;
    }
}
void func_1507911C(void) {
    s16 threshold;
    s16 coordinate;
    u8 index;

    threshold = (D_800D1891 << 8) | D_800D1892;
    index = D_800D1893 & 1;
    if (index) {
        index = D_800C3E78;
    }
    coordinate = (s32)((GameA28B0State *)((u8 *)&D_800CC2D0 + index * 0x32C))->position_y;
    if (D_800D1893 & 2) {
        coordinate = (s32)((GameA28B0State *)((u8 *)&D_800CC2D0 + index * 0x32C))->position_x;
    }
    if (coordinate < threshold) {
        func_15075400(D_800D1890);
    }
}
/* Semantic role: actor_script_set_representation_override.
 * Script operand D_800D1890 is stored at actor +1C9, or 0xFF if it exceeds
 * total count +2C9. Zero is stored unchanged; this handler does not apply it.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void func_150791F0(void) {
    if ((s32) *(u8 *)((u8 *)D_800D154C + 0x2C9) < (s32) D_800D1890) {
        D_800D154C->pad10F[0xBA] = 0xFF;
        return;
    }
    D_800D154C->pad10F[0xBA] = D_800D1890;
}
/* Call context: func_1505A630: unique active project prototype */
/* Call context: func_1505D024: unique active project prototype */
u16 func_1505A630(f32, f32, s32);
s32 func_1505D024();
extern s32 D_800D3098;

void func_15079228(void) {
    f32 f0;
    f32 f2;
    struct178 *temp_v0;
    s32 temp_v1;
    s32 a2;

    temp_v0 = (struct178 *)((u8 *)D_800D3098 + (((struct127 *)D_800D154C)->unk251 * sizeof(struct178)));
    f0 = temp_v0->unk0;
    f2 = temp_v0->unk4;
    temp_v1 = func_1505A630(((struct127 *)D_800D154C)->x_position - f0, f2 - ((struct127 *)D_800D154C)->z_position, 0);
    a2 = temp_v1 & 0xFFFF;
    if (temp_v1 == 0) {
        a2 = 1;
    }
    func_1505D024(D_800D154C, D_800D1890, a2, -1);
    ((struct127 *)D_800D154C)->unk218 -= 1;
    ((struct127 *)D_800D154C)->unk21C = 1;
}
void func_150792E0(void) {
    D_800D154C->field_232 = D_800D1890;
}
void func_150792FC(void) {
    *(u16 *)((u8 *)D_800D154C + 0x2F8) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x2F8) & 0xFFF8);
    *(u16 *)((u8 *)D_800D154C + 0x2F8) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x2F8) | D_800D1890);
}
void func_15079334(void) {
    u8 *temp_v1;
    u32 temp_v0;

    temp_v0 = D_800D154C->field_A8;
    if (temp_v0 != 0) {
        temp_v1 = (u8 *) &D_800CC2D0 + ((temp_v0 & 0x7F) * 0x32C);
        *(s32 *)((u8 *)temp_v1 + 0x218) = 0;
        *(u8 *)((u8 *)temp_v1 + 0x232) = (u8) D_800D1890;
    }
}
/* Raw callee sign-extends arg1 to 16 bits and returns its result in v0. */
extern s32 func_1514D3B0(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void func_15079390(void) {
    s32 temp_v0;
    s32 second;
    s32 third;

    temp_v0 = D_800D1890;
    second = D_800D1891;
    third = D_800D1892;
    func_1514D3B0(D_800D154C, temp_v0, second, third);
}
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);

void func_150793D8(void) {
    f32 offset_x;
    f32 offset_z;
    f32 offset_y;
    u32 random;
    u16 angle;
    s16 x;
    s16 z;

    x = (s32)((GameA28B0State *)&D_800CC2D0)->position_x;
    z = (s32)((GameA28B0State *)&D_800CC2D0)->position_z;
    if ((x < -1180) || (x > 1180) || (z < -1180) || (z > 1180)) {
        x = 0;
        z = 0;
    }
    random = func_150ADA20();
    angle = random;
    func_1505A184(angle, 550.0f, 0.0f, &offset_x, &offset_z, &offset_y);
    x = (s32)(x + offset_x);
    z = (s32)(z + offset_z);
    if (x < -1200) {
        x = -1200;
    }
    if (x > 1200) {
        x = 1200;
    }
    if (z < -1200) {
        z = -1200;
    }
    if (z > 1200) {
        z = 1200;
    }
    *(s16 *)((u8 *)D_800D2104[D_800D154C->pad10F[0x30]] + D_800D1890 * 8 + 8) = x;
    *(s16 *)((u8 *)D_800D2104[D_800D154C->pad10F[0x30]] + D_800D1890 * 8 + 0xC) = z;
}
extern f32 D_800CC2E8;

void func_15079570(void) {
    f32 temp_fv0;
    f32 temp_fv1;

    temp_fv0 = func_1505A6F8(D_800D154C, (s32 *) ((u8 *) &D_800CC2D0 + D_800D154C->field_222 * 0x32C));
    *(f32 *)((u8 *)D_800D154C + 0x44) = (f32) *(f32 *)((u8 *)D_800D154C + 0x3C);
    temp_fv1 = 2.0f * (temp_fv0 / *(f32 *)((u8 *)D_800D154C + 0x44));
    *(f32 *)((u8 *)D_800D154C + 0x20) = (f32) (*(f32 *)((u8 *)D_800D154C + 0x24) * temp_fv1 * 0.5f);
    *(f32 *)((u8 *)D_800D154C + 0x20) += 2.0f * ((*(f32 *) ((u8 *) &D_800CC2E8 + D_800D154C->field_222 * 0x32C) - D_800D154C->position_y) / temp_fv1);
}
typedef struct GameA28B0ResetState {
    u8 pad0[0x218];
    s32 timer;
    u8 pad21C[0x16];
    u8 mode;
    u8 pad233[7];
    s8 flag;
} GameA28B0ResetState;

void func_1507965C(void) {
    s32 index;
    GameA28B0ResetState *state;

    index = func_15083FB0(D_800D1890);
    if (index != -1) {
        state = (GameA28B0ResetState *) ((u8 *) &D_800CC2D0 + index * 0x32C);
        state->mode = D_800D1891;
        state->timer = 0;
        state->flag = 0;
    }
}
extern u8 D_800CC3D4[];

void func_150796CC(void) {
    s32 index;

    index = func_15083FB0(D_800D1890);
    if (D_800D1892 != 0) {
        if (index != -1) {
            D_800CC3F5[index * 0x32C] = D_800D1891;
        }
    } else if (index != -1 && D_800CC3D4[index * 0x32C] != 0) {
        func_15075400(D_800D1891);
    }
}
void func_15079790(void) {
    s16 x;
    s16 z;

    if (D_800D1892 != 0) {
        D_800D154C->modelIndex = 0xFF;
        return;
    }
    D_800D154C->modelIndex = 0x3A;
    x = (func_150ADA20() % 500U) - 250;
    z = (func_150ADA20() % 500U) - 250;
    D_800D154C->position_x = (f32) (*(s16 *) D_800D2104[D_800D154C->pad10F[0x30]] + x);
    D_800D154C->position_z = (f32) (*(s16 *) ((u8 *) D_800D2104[D_800D154C->pad10F[0x30]] + 4) + z);
}
/* Call context: func_15075548: unique active project prototype */
extern f32 D_800CC30C;

void func_15079880(void) {
    s32 var_v0;

    var_v0 = (s32) (*(f32 *)&D_800CC30C + (f32) (s8) D_800D1892);
    if (var_v0 < (s32) D_800D1891) {
        var_v0 = (s32) D_800D1891;
    } else if (var_v0 >= 0xFB) {
        var_v0 = 0xFA;
    }
    D_800D1892 = (u8) var_v0;
    func_15075548();
}
void func_150781F4(void);

void func_150798F8(void) {
    D_800D1891 = D_800D154C->field_21E;
    func_150781F4();
}
void func_1507E7E4(GameA28B0State *, u8, u8, s32, s32);

void func_15079928(void) {
    s32 value;

    value = (D_800D1891 << 16) + D_800D1892;
    if ((value &= 0xFFFF) == 0) {
        value = 0xFFFF;
    }
    func_1507E7E4(D_800D154C, D_800D1890, D_800D1893, value, 0);
}
/* Call context: func_1507EB4C: unique active project prototype */
void func_1507EB4C();

void func_15079988(void) {
    func_1507EB4C(D_800D154C, (s32) D_800D1890);
}
void func_150799B4(void) {
    s32 var_a0;

    var_a0 = (D_800D1890 << 8) + D_800D1891;
    if (D_800D1892 != 0) {
        var_a0 += func_150ADA20(var_a0) % (u8) D_800D1892;
    }
    func_15060A30(var_a0, D_800D154C);
}
void func_15079A28(void) {
    D_800D154C->pad252[0] = D_800D1890;
    D_800D154C->pad252[1] = D_800D1891;
}
extern s16 *D_800D2110;

void func_15079A58(void) {
    D_800D2110[D_800D154C->pad10F[0x30]] = (D_800D1890 << 8) + D_800D1891;
}

/* Call context: func_1505A630: unique active declaration in the allowed source */
u16 func_1505A630(f32, f32, s32);

s32 func_15079A98(s32 arg0) {
    u8 *temp_v0;
    u8 *temp_v1;

    temp_v0 = (u8 *)D_800D2104[D_800D154C->pad10F[0x30]];
    temp_v1 = (u8 *)&D_800CC2D0 + (arg0 * 0x32C);
    return func_1505A630((f32)*(s16 *)((u8 *)temp_v0 + 0) - *(f32 *)(temp_v1 + 0x14),
                  *(f32 *)(temp_v1 + 0x1C) - (f32)*(s16 *)((u8 *)temp_v0 + 4),
                  0);
}
extern s16 D_800CC264;

void func_15079B30(void) {
    s32 index;
    s32 *counter;

    switch (D_800D1891) {
    case 0:
    case 1:
        index = D_800C3E78;
        break;
    default:
        index = func_15083FB0(D_800D1891 - 2);
        if (index == -1) {
            return;
        }
        break;
    }
    switch (D_800D1892) {
    case 1:
        counter = &((GameA28B0State *)&D_800CC2D0)[index].unk_2E4;
        break;
    case 2:
        counter = &((GameA28B0State *)&D_800CC2D0)[index].unk_2E8;
        break;
    case 3:
        counter = &((GameA28B0State *)&D_800CC2D0)[index].unk_2EC;
        break;
    case 4:
    case 5: {
        GameA28B0State *saved_state;
        s32 saved_index;

        saved_state = D_800D154C;
        saved_index = D_800C3E78;
        D_800D154C = &((GameA28B0State *)&D_800CC2D0)[index];
        D_800C3E78 = index;
        if (D_800D154C->field_232 != D_800D1890) {
            D_800D154C->field_232 = D_800D1890;
            D_800D154C->unk_218 = func_1507BB28(0, D_800D154C->field_232);
            D_800D154C->unk_21C = 0;
        }
        D_800C3E78 = saved_index;
        D_800D154C = saved_state;
        return;
    }
    case 6:
        ((GameA28B0State *)&D_800CC2D0)[index].unk_C8 = (u32)D_800D1890;
        return;
    case 7:
        ((GameA28B0State *)&D_800CC2D0)[index].unk_B8 = 0.0f;
        return;
    case 8: {
        u16 angle;

        angle = func_15079A98(D_800D154C->field_222);
        if ((func_15079A98(D_800C3E78) - angle) & 0x8000) {
            D_800D154C->pad21F[2] = D_800D1890;
        }
        return;
    }
    case 9: {
        u16 value;

        value = (D_800D1893 << 8) | D_800D1890;
        D_800D154C->unk_244 = value;
        return;
    }
    case 10:
        D_800D154C->field_236 = D_800D154C->field_23D + (s8)D_800D1890;
        return;
    case 11:
        D_800D154C->pad22A[0] = D_800D1890;
        return;
    }
    switch (D_800D1893) {
    case 0:
        *counter = D_800D1890;
        break;
    case 1:
        *counter -= 1;
        break;
    case 2:
        *counter += D_800BE9E4;
        break;
    case 3:
        *counter += 1;
        break;
    case 4:
        *counter -= D_800BE9E4;
        break;
    case 5:
        *counter -= D_800CC264;
        break;
    case 6:
        *counter += D_800CC264;
        break;
    }
}

void func_15079F24(void) {
    *(f32 *)((u8 *)D_800D154C + 0x48) = D_800D1898[D_800D1890];
}
void func_15079F50(void) {
    D_800D154C->field_23B = D_800D1890;
}
void func_15079F6C(void) {
    unsigned tmp0 = D_800D1890;
    unsigned tmp1 = D_800D1891 & 0xFFu;

    ((struct127 *)D_800D154C)->unk224 = (tmp0 << 8) | tmp1;
    ((struct127 *)D_800D154C)->unk22B = D_800D1892;
    ((struct127 *)D_800D154C)->unk226 = D_800D1893;
}
extern f32 D_8009A1E4;

void func_15079FBC(void) {
    s16 speed;

    if ((*(u8 *)((u8 *)&D_800CC2D0 + 0x65) == 0) ||
        (*(f32 *)((u8 *)&D_800CC2D0 + 0x44) < 5.0f)) {
        D_800D154C->field_232 = D_800D1891;
        *(s32 *)((u8 *)D_800D154C + 0x218) = func_1507BB28(0, D_800D154C->field_232);
        *(s32 *)((u8 *)D_800D154C + 0x218) -= 5;
        return;
    }
    D_800D154C->field_78 = *(u16 *)((u8 *)((GameA28B0State *)&D_800CC2D0)->nested_31C + 0x4C);
    if (*(s8 *)((u8 *)((GameA28B0State *)&D_800CC2D0)->nested_31C + 0x4A) != 0) {
        speed = (s32)*(f32 *)((u8 *)&D_800CC2D0 + 0x44);
    } else {
        speed = (s32)(*(f32 *)((u8 *)&D_800CC2D0 + 0x44) * D_8009A1E4);
    }
    if (speed < 17) {
        D_800D1893++;
        D_800D1890 = 8;
    }
    D_800D1892 = speed;
    func_15075F40();
    *(s32 *)((u8 *)D_800D154C + 0xF4) |= 0x40;
}
void func_1507A100(void) {
    s32 value;

    value = ((s8)D_800D1892 << 8) | D_800D1893;
    D_800D2104[D_800D154C->pad10F[0x30]]->values[D_800D1890][D_800D1891] =
        value;
}
extern f32 D_800CC30C;

void func_1507A164(void) {
    s32 var_v0;
    s32 var_v1;

    var_v0 = (s32) (*(f32 *) &D_800CC30C + (f32) (s8) D_800D1892);
    var_v1 = D_800D1891;
    if (var_v0 < var_v1) {
        var_v0 = var_v1;
    } else {
        var_v1 = D_800D1890;
        if (var_v1 < var_v0) {
            var_v0 = var_v1;
        }
    }
    *(f32 *)((u8 *)D_800D154C + 0x44) = (f32) var_v0;
    if (*(f32 *)((u8 *)D_800D154C + 0x44) == 1.0f) {
        *(f32 *)((u8 *)D_800D154C + 0x44) = 0.5f;
    }
}
void func_1507A210(void) {
    D_800D154C->pad223[0] = 0;
    *(s16 *)((u8 *)D_800D154C + 0x21C) = (s16) (D_800D1890 * 0x64);
    *(u16 *)((u8 *)D_800D154C + 0x22C) = (u16) (*(u16 *)((u8 *)D_800D154C + 0x22C) & 0xFD);
    func_15075498();
}
void func_1507A270(void) {
    func_1503DE70(D_800D154C, (s32) D_800D1890, (s32) (s8) D_800D1891);
}
/* Call context: func_15075CA0: unique active project prototype */

void func_1507A2A4(void) {
    D_800D1893 = (func_150ADA20() % (u8) D_800D1891) + D_800D1893;
    func_15075CA0();
}
void func_1507A2F8(void) {
    s32 index;
    u32 count;
    u8 candidates[25];
    u8 *state;

    count = 0;
    for (index = 0, state = (u8 *) &D_800CC2D0; index < 25; index++) {
        if (*(s32 *) state != 0 && D_800D1890 == state[4]) {
            candidates[count++] = index;
        }
        state += 0x32C;
    }
    if (count != 0) {
        index = func_150ADA20() % count;
        D_800D154C->field_A8 = D_800D154C->field_222;
        D_800D154C->field_222 = candidates[index];
    }
}
void func_1507A3B4(void) {
    D_800D154C->field_222 = D_800D154C->field_A8;
}
void func_1507A3CC(void) {
    D_800D154C->field_229 = D_800D1890;
}

s32 func_1507A3E8(void) {
    return (((((D_800D1890 << 12) << 12) | ((D_800D1891 << 8) << 8)) | ((D_800D1892 << 4) << 4)) | (D_800D1893 & 0xFF));
}
void func_1507A428(void) {
    s32 tmp = ((((D_800D1890 << 12) << 12) | ((D_800D1891 << 8) << 8)) | ((D_800D1892 << 4) << 4)) | (D_800D1893 & 0xFF);
    ((struct127 *)D_800D154C)->unk94 = ~(tmp | 1);
}
void func_1507A47C(void)
{
  struct127 *new_var;
  s32 tmp = ((((D_800D1890 << 16) << 8) | (((((((((((D_800D1891 & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) & 0xFFFF) << 0x10)) | ((D_800D1892 << 3) << 5)) | (D_800D1893 & 0xFFu);
  new_var = (0, (struct127 *)D_800D154C);
  new_var->unk94 &= ~tmp;
}
void func_1507A4D4(void) {
    s32 tmp = ((((D_800D1890 << 12) << 12) | ((D_800D1891 << 8) << 8)) | ((D_800D1892 << 4) << 4)) | (D_800D1893 & 0xFF);
    ((struct127 *)D_800D154C)->unk94 |= tmp;
}
void func_1507A528(void) {
    s32 var_a1;
    s8 temp_v1;
    s32 var_a0;

    if (D_800D1890 == 0) {
        D_800D154C->pad21F[2] = D_800D1891;
        return;
    }
    if (D_800D1890 == 1) {
        D_800D154C->pad21F[2] = (u8) -(s8) D_800D154C->pad21F[2];
        return;
    }
    if (D_800D1890 == 2) {
        var_a0 = D_800D1892 ? D_800D1892 : D_800D2108[D_800D154C->pad10F[0x30]] - 1;
        D_800D154C->pad21F[2] = -(s8)D_800D154C->pad21F[2];
        temp_v1 = (s8) D_800D154C->pad21F[2];
        var_a1 = D_800D154C->field_21E + temp_v1;
        if (temp_v1 > 0) {
            var_a1 += D_800D1893;
        } else {
            var_a1 -= D_800D1893;
        }
        if (var_a1 >= (s32) var_a0) {
            var_a1 -= var_a0;
        } else if (var_a1 < 0) {
            var_a1 += var_a0;
        }
        D_800D154C->field_21E = (u8) var_a1;
    }
}
/* Call context: func_1505A630: unique active declaration in the allowed source */

void func_1507A620(void) {
    GameA28B0State *other;
    GameA28B0State *state;
    u16 angle;

    state = D_800D154C;
    angle = state->field_222;
    if (D_800D1891 != 0) {
        angle = state->field_78 >> 8;
    } else {
        other = (GameA28B0State *) ((u8 *)&D_800CC2D0 + angle * 0x32C);
        angle = (D_800D154C->field_7A - func_1505A630(other->position_x - state->position_x,
                           state->position_z - other->position_z, 0)) >> 8;
    }
    if (((angle - D_800D1892) & 0xFF) < ((D_800D1893 - D_800D1892) & 0xFF)) {
        func_15075400(D_800D1890);
    }
}
typedef struct GameA28B0Entry {
    u16 field_0;
    u8 pad2[4];
} GameA28B0Entry;

extern GameA28B0Entry D_800BE748[];

u16 func_1507A6FC(s32 arg0) {
    return D_800BE748[arg0].field_0;
}
void func_1507A71C(void) {
    s32 flags;
    u16 mask;

    flags = func_1507A6FC(D_800D1890);
    mask = (D_800D1891 << 8) | D_800D1892;
    if (((flags & 0xFFFF) & mask) == mask) {
        func_15075400(D_800D1893);
    }
}
extern s32 D_800BE9F0;

void func_1507A774(void) {
    u16 value;

    value = (D_800D1891 << 8) | D_800D1892;
    if (value == D_800BE9F0) {
        func_15075400((s32)D_800D1890);
    }
}
void func_1507A7C0(void) {
    D_800D154C->field_89 = D_800D1890;
}
void func_1507A7DC(void) {
    func_150836CC(D_800D154C, D_800D1890);
}
void func_1507A808(void) {
    *(u16 *)((u8 *)D_800D154C + 0x22C) = (u16) ((*(u16 *)((u8 *)D_800D154C + 0x22C) & D_800D1890) | D_800D1891);
}
void func_1507A838(void) {
    if (D_800D1891 == D_800D154C->pad10F[0xBB]) {
        func_15075400((s32) D_800D1890);
    }
}
void func_1512D748(void *arg0, s32 arg1, s32 arg2);

void func_1507A878(void) {
    func_1512D748(0, (s32) D_800D1890, (s32) D_800D1891);
}
extern u8 D_800BE616;
extern u8 D_800CC335;

void func_1507A8A8(void) {
    if ((D_800CC335 != 0) || (D_800BE616 != 0)) {
        func_15075400((s32) D_800D1890);
    }
}
extern u8 D_800CC2D4;

void func_1507A8EC(void) {
    if (D_800D1891 == *(&D_800CC2D4 + (D_800D154C->field_222 * 0x32C))) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400((s32) D_800D1890);
    }
}
void *func_15083E90(u8);

void func_1507A984(void) {
    void *temp_v0;

    if (D_800D1890 != 0) {
        temp_v0 = func_15083E90(D_800D1890);
        if (temp_v0 != 0) {
            if (D_800D1892 == 0) {
                D_800D154C->padCC[0x35] |= 4;
            }
            if (D_800D1893 != 0) {
                D_800D154C->padCC[0x35] |= 0x40;
            }
            D_800D154C->unk_65 = ((s32) ((u8 *)temp_v0 - (u8 *)&D_800CC2D0) / 812) + 1;
            *(s32 *)((u8 *)D_800D154C + 0x5C) = (s32) D_800D1891;
        }
    } else {
        D_800D154C->unk_65 = 0;
    }
}

void func_1507AA48(void) {
    u16 angle;
    s32 rotation;
    GameA28B0ValueGrid *points;

    angle = (D_800D1890 << 8) | D_800D1891;
    switch (D_800D1892) {
    case 0:
        D_800D154C->field_78 = D_800D154C->field_76 + angle;
        break;
    case 1:
        D_800D154C->field_78 = D_800D154C->field_76 - angle;
        break;
    case 2:
        D_800D154C->field_78 = angle;
        break;
    case 3:
        D_800D154C->field_76 = D_800D154C->field_78;
        D_800D154C->field_7A = D_800D154C->field_78;
    // RULE-EXCEPTION: mid-switch default, case 3 falls into it; without it case 4's f32->u16 conversion loses the hoisted 0x1507AB7C lui $at,0x4F00 and 0x1507ABA0 beql $t0,$zero (case 3 with break scores 620, default after any other case scores 620)
    default:
        break;
    case 4:
        points = D_800D2104[D_800D154C->pad10F[0x30]];
        rotation = (u16)(func_150484A0(points->values[D_800D1891][0] - points->values[D_800D1890][0], points->values[D_800D1891][2] - points->values[D_800D1890][2]) * 10430.378f) + (D_800D1893 << 8);
        D_800D154C->field_78 = rotation + 0x4000;
        break;
    case 5:
        D_800D154C->field_78 = func_150ADA20();
        break;
    case 6:
        D_800D154C->field_78 = D_800D154C->field_76;
        break;
    case 7:
        D_800D154C->field_76 = *(u16 *)((u8 *)&D_800CC34A + D_800D154C->field_222 * 0x32C) + angle;
        break;
    case 8:
        D_800D154C->field_76 = D_800D154C->field_7A;
        break;
    }
}
void func_1507ACB0(void) {
    D_800D154C->pad21F[1] = D_800D1890;
    D_800D154C->pad21F[0] = D_800D1891;
}
void func_1507ACE0(void) {
    D_800D154C->pad1E5[0] = D_800D1890;
    D_800D154C->pad1E5[1] = D_800D1890;
    D_800D154C->pad1E5[2] = D_800D1891;
    D_800D154C->pad1E5[3] = D_800D1891;
}
void func_1507AD30(void) {
    *(u8 *)((u8 *)D_800D154C + 0x255) = D_800D1890;
    *(u8 *)((u8 *)D_800D154C + 0x256) = D_800D1891;
}
void func_1507AD60(void) {
    D_800D154C->field_1E4 = D_800D1890;
}
s32 func_1507A3E8(void);
void func_1507AD7C(void) {
    s32 mask;

    mask = func_1507A3E8();
    *(s32 *)((u8 *)D_800D154C + 0xF4) |= mask;
}
void func_1507ADAC(void) {
    s32 mask;

    mask = ~func_1507A3E8();
    *(s32 *)((u8 *)D_800D154C + 0xF4) = (s32) (*(s32 *)((u8 *)D_800D154C + 0xF4) & mask);
}
void func_1507ADE0(void) {
    s32 previous;
    s32 current;
    s32 var_a1;
    s32 temp_lo;

    previous = D_800D154C->field_7A;
    current = D_800D154C->field_78;
    var_a1 = current - previous;
    if (var_a1 < 0) {
        var_a1 = -var_a1;
    }
    if (var_a1 >= 0x8001) {
        var_a1 += 0xFFFF0000;
    }
    if (var_a1 < 0) {
        var_a1 = -var_a1;
    }
    temp_lo = var_a1 / (s32) D_800D1890;
    D_800D154C->pad1E5[1] = (u8) (temp_lo >> 8);
    D_800D154C->pad1E5[3] = temp_lo & 0xFF;
}
void func_1507AE78(void) {
    D_800D154C->field_229 = D_800D1890;
}
void func_1507AE94(void) {
    *(s16 *)((u8 *)D_800D154C + 0xD2) = (s16) ((D_800D1890 << 8) | D_800D1891);
    *(s16 *)((u8 *)D_800D154C + 0xD4) = (s16) ((D_800D1892 << 8) | D_800D1893);
    *(s16 *)((u8 *)D_800D154C + 0xD2) = (s16) (s32) (*(f32 *)((u8 *)D_800D154C + 0x14C) * (f32) *(s16 *)((u8 *)D_800D154C + 0xD2));
    *(s16 *)((u8 *)D_800D154C + 0xD4) = (s16) (s32) (*(f32 *)((u8 *)D_800D154C + 0x150) * (f32) *(s16 *)((u8 *)D_800D154C + 0xD4));
}
void func_1507AF3C(void) {
    *(s16 *)((u8 *)D_800D154C + 0xD6) = (s16) ((D_800D1890 << 8) | D_800D1891);
    *(s16 *)((u8 *)D_800D154C + 0xD6) = (s16) (s32) (*(f32 *)((u8 *)D_800D154C + 0x150) * (f32) *(s16 *)((u8 *)D_800D154C + 0xD6));
}
void func_1507AF98(void) {
    *(s16 *)((u8 *)D_800D154C + 0xD8) = (s16) ((D_800D1890 << 8) | D_800D1891);
    *(s16 *)((u8 *)D_800D154C + 0xDA) = (s16) ((D_800D1892 << 8) | D_800D1893);
    *(s16 *)((u8 *)D_800D154C + 0xD8) = (s16) (s32) (*(f32 *)((u8 *)D_800D154C + 0x14C) * (f32) *(s16 *)((u8 *)D_800D154C + 0xD8));
    *(s16 *)((u8 *)D_800D154C + 0xDA) = (s16) (s32) (*(f32 *)((u8 *)D_800D154C + 0x14C) * (f32) *(s16 *)((u8 *)D_800D154C + 0xDA));
}
void func_1507B040(void) {
    D_800D154C->field_76 = D_800D154C->field_7A;
}
void *func_15072208(void *, s32);
void func_1506160C(u8 *, u8, u8, u8, u8);
s32 func_1507BB28(s32, s32);

void func_1507B058(void) {
    GameA28B0State *sp24;
    s32 sp20;

    sp24 = D_800D154C;
    sp20 = (s32) D_800C3E78;
    D_800D154C = func_15072208(D_800D154C, 0);
    D_800C3E78 = (u8) ((s32) ((u8 *) D_800D154C - (u8 *) &D_800CC2D0) / 812);
    if (D_800D154C != 0) {
        switch (D_800D1890) {
        case 0:
            func_1506160C((u8 *) D_800D154C, 1, (s32) D_800D1891, 0, 0U);
            break;
        case 1:
            D_800D154C->field_232 = D_800D1891;
        case 2:
            *(s32 *) ((u8 *) D_800D154C + 0x218) = func_1507BB28(0, D_800D1891);
            *(s16 *) ((u8 *) D_800D154C + 0x21C) = 0;
            break;
        }
    }
    D_800C3E78 = (u8) sp20;
    D_800D154C = sp24;
}
void func_1507B15C(void) {
    D_800D154C->field_8A = D_800D1890;
}
/* Call context: func_15062B1C: unique active project prototype */
/* Call context: func_15062B50: unique active project prototype */
void func_15062B1C(void *, f32);
void func_15062B50(void *, f32);

typedef struct GameA28B0ScaleState {
    u8 pad0[0xE8];
    s16 value;
    u8 padEA[0x66];
    f32 scale;
} GameA28B0ScaleState;

void func_1507B178(void) {
    s16 temp_v1;

    temp_v1 = (D_800D1891 << 8) | D_800D1890;
    if (D_800D1893 == 2) {
        ((GameA28B0ScaleState *)D_800D154C)->value = (s16) (s32) ((f32) temp_v1 * ((GameA28B0ScaleState *)D_800D154C)->scale);
        return;
    }
    if (D_800D1893 == 1) {
        func_15062B50(D_800D154C, (f32) temp_v1);
        return;
    }
    func_15062B1C(D_800D154C, (f32) temp_v1);
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */
void func_1506BAD8(s32, s32);
s32 func_1506E46C(u8 *, s32 *, s32);
extern s32 D_800D1580;
s32 func_1507A3E8(void);

void func_1507B234(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x12C, 0x708);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B280(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x12C, 0xBB8);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */
void func_1506BA4C(s32, s32);

void func_1507B2CC(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x12C, 0x708);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B318(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x12C, 0xBB8);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B364(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x2BC, 0xFA0);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B3B0(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x2BC, 0xFA0);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B3FC(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0xBB8, 0x1F40);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B448(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0xBE, 0x514);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B494(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0xBE, 0x514);
    }
}
/* Call context: func_1506BAD8: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B4E0(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 1) != 0) {
        func_1506BAD8(0x64, 0x320);
    }
}
/* Call context: func_1506BA4C: unique active project prototype */
/* Call context: func_1506E46C: unique active project prototype */

void func_1507B52C(void) {
    D_800D1580 = func_1507A3E8();
    if (func_1506E46C((u8 *) D_800D154C, &D_800D1580, 0) != 0) {
        func_1506BA4C(0x64, 0x320);
    }
}
void func_1507B578(void) {
    D_800D154C->padCC[4] = D_800D1890;
    *(f32 *)((u8 *)D_800D154C + 0x114) = (f32)(u32)D_800D1891;
}
void func_1507B5C4(void) {
    if (D_800D1891 == *(u8 *)((u8 *)D_800D154C->nested_31C + 0x75)) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400((s32)D_800D1890);
    }
}
void func_1507B630(void) {
    GameA28B0NestedState *temp_v1;

    if ((D_800D154C->field_89 == 0) && (*(f32 *)((u8 *) D_800D154C + 0x28) == 0.0f)) {
        if (*(u8 *)((u8 *) D_800D154C->nested_31C + 0x78) != 0) {
            D_800D1890 ^= 1;
        }
        if (D_800D1890 != 0) {
            temp_v1 = D_800D154C->nested_31C;
            *(u16 *)((u8 *) temp_v1 + 0x8C) = (u16) (*(u16 *)((u8 *) temp_v1 + 0x8C) | 0x4000);
            *(s8 *)((u8 *) D_800D154C->nested_31C + 0x8F) = 0;
        }
    } else {
        *(s32 *)((u8 *) D_800D154C + 0x218) = (s32) (*(s32 *)((u8 *) D_800D154C + 0x218) - 5);
    }
    *(s16 *)((u8 *) D_800D154C + 0x21C) = 0x64;
}
void func_1507B6E0(void) {
    if ((D_800D154C->field_89 != 0) || (*(f32 *)((u8 *)D_800D154C + 0x28) > 5.0f)) {
        *(s32 *)((u8 *)D_800D154C + 0x218) = (s32) (*(s32 *)((u8 *)D_800D154C + 0x218) - 5);
        *(s16 *)((u8 *)D_800D154C + 0x21C) = 0x64;
    }
}
void func_1507B734(void) {
    s32 temp_t9;

    temp_t9 = ((D_800D1890 << 8) | D_800D1891) & 0xFFFF;
    if (D_800D1893 != 0) {
        *(s16 *) ((u8 *) D_800D154C->nested_31C + 0x8C) = temp_t9;
        *(u8 *) ((u8 *) D_800D154C->nested_31C + 0x8F) = (u8) D_800D1892;
        return;
    }
    *(s16 *) ((u8 *) D_800D154C->nested_31C + 0x8A) = temp_t9;
    *(u8 *) ((u8 *) D_800D154C->nested_31C + 0x8E) = (u8) D_800D1892;
}
void func_1507B7BC(void) {
    func_15075548();
    D_800D154C->pad223[0] = 0x11;
}
void func_1507B7E8(void) {
    void *temp_v0;

    temp_v0 = (u8 *)&D_800CC2D0 + (D_800D154C->field_222 * 0x32C);
    if ((*(u8 *)((u8 *)temp_v0 + 0x104) != 0) || (*(u8 *)((u8 *)temp_v0 + 0x1CA) == 0)) {
        D_800D1891 ^= 1;
    }
    if (D_800D1891 != 0) {
        func_15075400((s32) D_800D1890);
    }
}
typedef void (*GameA28B0Callback)(s32);

extern GameA28B0Callback D_80086150[];

void func_1507B884(void) {
    GameA28B0State *saved_state;
    s32 saved_index;
    u8 selector;
    GameA28B0Callback callback;

    selector = D_800D1890;
    callback = D_80086150[selector];
    if (callback != 0) {
        saved_state = D_800D154C;
        saved_index = D_800C3E78;
        callback(selector);
        D_800D154C = saved_state;
        D_800C3E78 = saved_index;
    }
}
void func_1507B8F4(void) {
    void *temp_v0;

    if ((D_800BE616 != 0) && ((D_800D1891 != 0) || ((temp_v0 = *(void **)((u8 *)D_800D154C + 0x31C), (temp_v0 != 0)) && (*(u8 *)((u8 *)temp_v0 + 0x84) != 0)))) {
        func_15075400((s32) D_800D1890);
    }
}
void func_1507B958(void) {
    D_800D154C->field_B0 = D_800D1890;
}
void func_1507B974(void) {
    GameA28B0State *var_v1;
    s32 temp_a0;

    temp_a0 = D_800D154C->unk_65;
    var_v1 = D_800D154C;
    if (temp_a0 != 0) {
        var_v1 = (GameA28B0State *) ((temp_a0 * 0x32C - 0x32C) + (u8 *)&D_800CC2D0);
    }
    if (D_800D1891 == *(u16 *) (((u8 *)D_800D2104[var_v1->pad10F[0x30]] + (var_v1->field_21E * 8) + (D_800D1893 * 8)) + 6)) {
        D_800D1892 ^= 1;
    }
    if (D_800D1892 != 0) {
        func_15075400((s32) D_800D1890);
    }
}
void func_15060A9C();

void func_1507BA48(void) {
    u16 value;

    value = (D_800D1892 << 8) | D_800D1893;
    if (D_800D1890 != 0) {
        value += func_150ADA20() % D_800D1890;
    }
    func_15060A9C(value, D_800D154C);
}
s32 func_1507A3E8();                                /* extern */

void func_1507BAD0(void) {
    *(s32 *)((u8 *)D_800D154C + 0xFC) = func_1507A3E8();
}
void func_1507BAF8(void) {
    *(s32 *)((u8 *)D_800D154C + 0x2CC) = func_1507A3E8();
}
void func_1507BB20(void) {
}
typedef struct GameA28B0ScriptEntry {
    u8 *value;
    u8 key;
    u8 pad5[3];
} GameA28B0ScriptEntry;

extern void *D_800D1588[];
extern GameA28B0ScriptEntry D_80086A88[];
extern u8 D_8009A120[];

s32 func_1507BB28(s32 arg0, s32 arg1) {
    void *data;
    GameA28B0ScriptEntry *entries;
    s32 index;

    data = D_800D1588[D_800D154C->modelIndex];
    if (data == NULL) {
        return (s32)D_8009A120;
    }
    entries = *(GameA28B0ScriptEntry **)((u8 *)data - 0x10);
    if (entries == NULL) {
        return (s32)D_8009A120;
    }
    for (index = 0; arg1 != entries[index].key; index++) {
        if (entries[index].value == 0) {
            index = 0;
            entries = D_80086A88;
            while (arg1 != entries[index].key) {
                if (entries[index].value == 0) {
                    for (;;) {
                    }
                }
                index++;
            }
            return (s32)entries[index].value;
        }
    }
    return (s32)entries[index].value;
}

typedef struct GameA28B0ScriptState {
    u8 pad0[0xF4];
    s32 flags;
    u8 padF8[0x120];
    u8 *command;
    u16 timer;
    u8 pad21E[0x14];
    u8 script;
} GameA28B0ScriptState;

typedef void (*GameA28B0ScriptCommand)(void);
extern GameA28B0ScriptCommand D_80086730[];
extern s16 D_800CC264;

void func_1507BC14(GameA28B0ScriptState *state) {
    if ((state->timer != 0) && (state->command != 0)) {
        if (state->timer != 25500) {
            state->timer -= D_800CC264;
        }
        if ((state->timer >= 50000) || (state->timer == 0)) {
            state->timer = 0;
            if (state->flags & 0x400) {
                state->timer = 20000;
                state->flags &= ~0x400;
                state->flags |= 4;
            }
        } else {
            return;
        }
    }
    if (state->command == 0) {
        state->command = (u8 *)func_1507BB28(0, state->script);
        state->timer = 0;
    }
    while (state->timer == 0) {
        if (*state->command >= 0xF7) {
            state->command++;
        } else {
            D_800D1890 = state->command[1];
            D_800D1891 = state->command[2];
            D_800D1892 = state->command[3];
            D_800D1893 = state->command[4];
            D_80086730[*state->command]();
            state->command += 5;
        }
    }
}

void func_15077508(void);
void func_15079B30(void);

/*
 * This unit's .data from 0x80086730 (partial), in address order: the script
 * command handlers func_1507BC14 dispatches by opcode, and the default script
 * table func_1507BB28 searches.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
GameA28B0ScriptCommand D_80086730[] = {
    func_1507735C, func_15075548, func_15075BE8, func_1507A774,
    func_1507A71C, func_1507A7C0, func_15075C24, func_15075CA0,
    func_15075DE8, func_15075E6C, func_15075E98, func_15075EB4,
    func_15075F00, func_15075F40, func_1507BA48, func_15075F6C,
    func_1507602C, func_150761C8, func_1507BAD0, func_150761F4,
    func_1507AE94, func_1507A7DC, func_1507A838, func_1507A878,
    func_15076250, func_150762B0, func_1507A8A8, func_1507AA48,
    func_1507ACB0, func_1507ACE0, func_1507A620, func_1507AF3C,
    func_15076220, func_15076340, func_15077404, func_15075CCC,
    func_15075BB8, NULL, func_15075DC8, func_150762D4,
    func_1507AD30, func_1507AD60, func_1507A8EC, func_1507ADE0,
    func_15076394, func_150764C8, func_1507AE78, func_150764E4,
    func_15076500, func_150763B0, func_1507AF98, func_1507652C,
    func_1507B040, func_1507B058, func_1507659C, func_1507911C,
    func_1507B15C, func_1507B234, func_1507B280, func_1507B2CC,
    func_1507B318, func_15076600, func_1507B364, func_1507B3B0,
    func_1507B3FC, func_15076624, func_1507B178, func_15076608,
    func_1507B974, func_150766D0, func_15076760, func_15076768,
    func_1507B578, func_1507BAF8, func_150767F4, func_150768DC,
    func_15076B5C, func_15076B78, func_15075548, func_15076C7C,
    func_15076CB4, func_15076B94, func_1507AD7C, func_1507ADAC,
    func_15076CCC, func_15076D04, func_15076D3C, func_1507B7BC,
    func_15076DF4, func_1507B448, func_1507B494, func_1507B4E0,
    func_15075548, func_1507B52C, func_15075B8C, func_1507B7E8,
    func_15075548, func_1507B8F4, func_150771F0, func_150772E8,
    func_15076678, func_1507A808, func_15075650, func_15077364,
    func_150778F0, func_150779A8, func_150779D4, func_15075D64,
    func_1507BB20, func_15075AAC, func_15077190, func_15075B60,
    func_15076E10, func_15076E48, func_1507B5C4, func_1507B630,
    func_1507B6E0, func_15076E50, func_1507B734, func_15076F40,
    func_15076F78, func_15076FA8, func_15077BE4, func_150770E4,
    func_15077174, func_1507B958, func_15075D9C, func_15077294,
    func_15079570, func_1507965C, func_150796CC, func_1507735C,
    func_1507A2F8, func_1507A3B4, func_1507A528, func_1507735C,
    func_1507735C, func_1507735C, func_15077AA0, func_1507735C,
    func_15077ABC, func_15077B14, func_15077B44, func_15077C1C,
    func_15075938, func_15075884, func_15077C38, func_15075A50,
    func_15077B80, func_15077BB4, func_15077DA0, NULL,
    func_15077E9C, func_15077DBC, func_15077EEC, func_15077F08,
    func_15077F34, func_15077F64, func_15078074, func_1507813C,
    func_150781A4, func_150781F4, func_150782CC, NULL,
    func_150782E8, func_15078358, func_1507839C, func_15078520,
    func_15078544, func_1507879C, func_15078874, func_15078890,
    func_15078900, func_15078A08, func_1507900C, func_15079228,
    func_150792E0, func_150792FC, func_15079390, func_1507903C,
    func_150793D8, func_15079880, func_150798F8, func_15079928,
    func_15079988, func_15079090, func_150799B4, func_15079790,
    func_15079334, func_150791F0, func_15079A28, func_15079A58,
    func_15079B30, func_15079F24, func_15079F50, func_15079F6C,
    func_15079FBC, func_1507A100, func_1507A164, func_1507A210,
    func_150790C4, func_15075D38, func_1507A270, func_15075D0C,
    func_1507A2A4, func_1507A3CC, func_1507A428, func_1507A47C,
    func_1507A4D4, func_1507A984, func_15077508, func_150774B4,
    func_15077318, func_1507B884,
};
/* Key 1 and 0xFA both select the script D_8009A120; a NULL value ends the table. */
GameA28B0ScriptEntry D_80086A88[] = {
    { D_8009A120, 1 },
    { D_8009A120, 0xFA },
    { NULL, 0 },
};
