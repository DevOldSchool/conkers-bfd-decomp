#include "types.h"
#include "PR/mbi.h"

/*
 * Reviewed source unit: src/game/game_1A0790.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

typedef struct Game1A0790Output {
    u8 color[4];
    u16 field4;
    u16 field6;
    u16 field8;
    u16 fieldA;
    s16 fieldC;
    s16 fieldE;
} Game1A0790Output;

typedef struct Game1A0790Scene {
    u16 unk_0;
    u16 unk_2;
    u8 unk_4;
    u8 unk_5[3];
    u8 unk_8[0x32];
    s16 unk_3A;
    s16 unk_3C;
    s16 unk_3E;
    s16 unk_40;
    u8 unk_42[4];
    s8 unk_46;
} Game1A0790Scene;

void func_151733E4(s32, s32, s32, s32, s32);
extern Game1A0790Scene *D_800B0DF0;
extern Game1A0790Output D_8008CC70[];
extern s8 D_800DD2E0;

void func_151732E0(s32 arg0) {
    s8 temp_a0;

    if ((D_800B0DF0->unk_3C == D_800B0DF0->unk_40) && (D_800B0DF0->unk_3C == 0)) {
        D_800B0DF0->unk_40 = 0x64;
    }
    D_8008CC70[0].color[0] = D_800B0DF0->unk_42[0];
    D_8008CC70[0].color[1] = D_800B0DF0->unk_42[1];
    D_8008CC70[0].color[2] = D_800B0DF0->unk_42[2];
    D_8008CC70[0].color[3] = D_800B0DF0->unk_42[3];
    D_8008CC70[0].field4 = D_800B0DF0->unk_3A;
    D_8008CC70[0].field6 = D_800B0DF0->unk_3C;
    D_8008CC70[0].field8 = D_800B0DF0->unk_3E;
    D_8008CC70[0].fieldA = D_800B0DF0->unk_40;
    D_8008CC70[0].fieldC = D_800B0DF0->unk_2;
    D_8008CC70[0].fieldE = D_800B0DF0->unk_0;
    if (D_800B0DF0->unk_46 != -1) {
        D_800DD2E0 = 1;
        temp_a0 = D_800B0DF0->unk_46;
        func_151733E4((s32)temp_a0, (s32)temp_a0, arg0, 0, -1);
        return;
    }
    D_800DD2E0 = 0;
    func_151733E4(0, 0, arg0, 0, -1);
}

// RULE-EXCEPTION: unreachable tail after the return (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test,
// branch or second return here, so the tail and its test are invented. The only trace is 0x151733DC jr $ra with
// `or $v0,$a0,$zero` in its delay slot, which at -g3 was reproduced only by forms whose final return is unreachable.
// Other forms (a return inside the `if`, a dead switch or loop, a constant test) also score 0; plain `return arg0;`
// scores 60.
Gfx *func_151733D8(Gfx *arg0, s32 arg1) {
    return arg0;
    if (arg1) {
    }
    return arg0;
}

s8 func_15173994(s32);
extern u8 D_800DD2E4[];
extern u16 D_800DD2E8;
extern u16 D_800DD2EA;
extern u16 D_800DD2EC;
extern u16 D_800DD2EE;
extern s16 D_800DD2F0;
extern s16 D_800DD2F2;
extern s16 D_800DD2F4;

void func_151733E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i = 0;
    s32 *index;
    Game1A0790Output *out;
    s16 from;
    s32 j;
    s16 to;
    u16 *near;
    u16 *far;
    u16 *field8;
    u16 *fieldA;
    s16 *fieldC;
    s16 *fieldE;
    s32 start;
    s32 end;

    D_800DD2F0 = arg3;
    if (arg4 == -1) {
        out = (Game1A0790Output *)D_800DD2E4;
        near = &D_800DD2EC;
        far = &D_800DD2EE;
        field8 = &D_800DD2E8;
        fieldA = &D_800DD2EA;
        fieldC = &D_800DD2F2;
        fieldE = &D_800DD2F4;
    } else {
        out = &D_8008CC70[arg4];
        near = &out->field4;
        far = &out->field6;
        field8 = &out->field8;
        fieldA = &out->fieldA;
        fieldC = &out->fieldC;
        fieldE = &out->fieldE;
    }
    while (i < 2) {
        if (i == 0) {
            index = &arg0;
        } else {
            index = &arg1;
        }
        switch (*index) {
        case 0x7C:
            *index = 1;
            break;
        case 0x7D:
            *index = 2;
            break;
        case 0x7E:
            *index = func_15173994(arg2);
            break;
        case 0x7F:
            *index = 2;
            break;
        }
        i++;
    }
    for (j = 0; j < 4; j++) {
        start = D_8008CC70[arg0].color[j];
        end = D_8008CC70[arg1].color[j];
        out->color[j] = (end - start) * arg3 / 4096 + start;
    }
    *near = (D_8008CC70[arg1].field4 - D_8008CC70[arg0].field4) * arg3 / 4096 + D_8008CC70[arg0].field4;
    *far = (D_8008CC70[arg1].field6 - D_8008CC70[arg0].field6) * arg3 / 4096 + D_8008CC70[arg0].field6;
    *field8 = (D_8008CC70[arg1].field8 - D_8008CC70[arg0].field8) * arg3 / 4096 + D_8008CC70[arg0].field8;
    *fieldA = (D_8008CC70[arg1].fieldA - D_8008CC70[arg0].fieldA) * arg3 / 4096 + D_8008CC70[arg0].fieldA;
    if (D_8008CC70[arg0].fieldC == -1) {
        from = D_800B0DF0->unk_2;
    } else {
        from = D_8008CC70[arg0].fieldC;
    }
    if (D_8008CC70[arg1].fieldC == -1) {
        to = D_800B0DF0->unk_2;
    } else {
        to = D_8008CC70[arg1].fieldC;
    }
    *fieldC = (to - from) * arg3 / 4096 + from;
    if (D_8008CC70[arg0].fieldE == -1) {
        from = D_800B0DF0->unk_0;
    } else {
        from = D_8008CC70[arg0].fieldE;
    }
    if (D_8008CC70[arg1].fieldE == -1) {
        to = D_800B0DF0->unk_0;
    } else {
        to = D_8008CC70[arg1].fieldE;
    }
    *fieldE = (to - from) * arg3 / 4096 + from;
}

extern void *D_800DBFF0;
extern u8 D_800DBEA8[];
extern u8 D_800DD2E4[];

void func_151738C4(s32 arg0) {
    if (D_800B0DF0->unk_46 == -1) {
        if (*(s32 *)((u8 *)D_800DBFF0 + 0x5F0) & 1) {
            func_151733E4(6, 6, arg0, 0, -1);
            D_800DBEA8[0] = D_800DD2E4[0];
            D_800DBEA8[1] = D_800DD2E4[1];
            D_800DBEA8[2] = D_800DD2E4[2];
            return;
        }
        func_151733E4(0, 0, arg0, 0, -1);
        D_800DBEA8[0] = D_800B0DF0->unk_5[0];
        D_800DBEA8[1] = D_800B0DF0->unk_5[1];
        D_800DBEA8[2] = D_800B0DF0->unk_5[2];
    }
}

s8 func_15173994(s32 arg0) {
    return D_800B0DF0->unk_46;
}

/*
 * This unit's complete .data section, 0x8008CC70-0x8008CD00: the nine output
 * settings func_151733E4 interpolates between (entry 0 is the live copy
 * func_151732E0 fills from the scene).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game1A0790Output D_8008CC70[] = {
    { { 0, 0, 0, 0 }, 0, 0, 0, 0, 0, 0 },
    { { 8, 7, 37, 0 }, 821, 943, 1041, 948, 100, 17602 },
    { { 255, 52, 0, 0 }, 935, 943, 1075, 948, 100, 17602 },
    { { 0, 0, 0, 0 }, 1200, 3943, 20300, 30948, 100, 17602 },
    { { 0, 0, 0, 0 }, 0, 943, 0, 948, 0, 0 },
    { { 0, 0, 0, 0 }, 0, 943, 0, 948, 0, 0 },
    { { 13, 40, 3, 0 }, 952, 956, 1000, 993, 100, 6962 },
    { { 119, 158, 255, 0 }, 976, 943, 1024, 948, 100, 10738 },
    { { 225, 231, 255, 0 }, 886, 943, 1070, 948, 100, 9816 },
};
