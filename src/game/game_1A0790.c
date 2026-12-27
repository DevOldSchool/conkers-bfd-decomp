#include "types.h"
#include "PR/mbi.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_1A0790.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_view_controller_groups.md
 */

typedef struct Game1A0790Output {
    u8 color[4];
    u16 fogStart;
    u16 field6;
    u16 fogEnd;
    u16 fieldA;
    s16 fieldC;
    s16 fieldE;
} Game1A0790Output;

void func_151733E4(s32, s32, s32, s32, s32);
extern Game1A0790Output D_8008CC70[];

void func_151732E0(s32 level) {
    s8 fogPreset;

    if ((gSceneHeader->unk_3C == gSceneHeader->unk_40) && (gSceneHeader->unk_3C == 0)) {
        gSceneHeader->unk_40 = 0x64;
    }
    D_8008CC70[0].color[0] = gSceneHeader->fogColor[0];
    D_8008CC70[0].color[1] = gSceneHeader->fogColor[1];
    D_8008CC70[0].color[2] = gSceneHeader->fogColor[2];
    D_8008CC70[0].color[3] = gSceneHeader->fogColor[3];
    D_8008CC70[0].fogStart = gSceneHeader->fogStart;
    D_8008CC70[0].field6 = gSceneHeader->unk_3C;
    D_8008CC70[0].fogEnd = gSceneHeader->fogEnd;
    D_8008CC70[0].fieldA = gSceneHeader->unk_40;
    D_8008CC70[0].fieldC = gSceneHeader->nearPlane;
    D_8008CC70[0].fieldE = gSceneHeader->farPlane;
    if (gSceneHeader->fogPreset != -1) {
        D_800DD2E0 = 1;
        fogPreset = gSceneHeader->fogPreset;
        func_151733E4((s32)fogPreset, (s32)fogPreset, level, 0, -1);
        return;
    }
    D_800DD2E0 = 0;
    func_151733E4(0, 0, level, 0, -1);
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
        near = &out->fogStart;
        far = &out->field6;
        field8 = &out->fogEnd;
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
    *near = (D_8008CC70[arg1].fogStart - D_8008CC70[arg0].fogStart) * arg3 / 4096 + D_8008CC70[arg0].fogStart;
    *far = (D_8008CC70[arg1].field6 - D_8008CC70[arg0].field6) * arg3 / 4096 + D_8008CC70[arg0].field6;
    *field8 = (D_8008CC70[arg1].fogEnd - D_8008CC70[arg0].fogEnd) * arg3 / 4096 + D_8008CC70[arg0].fogEnd;
    *fieldA = (D_8008CC70[arg1].fieldA - D_8008CC70[arg0].fieldA) * arg3 / 4096 + D_8008CC70[arg0].fieldA;
    if (D_8008CC70[arg0].fieldC == -1) {
        from = gSceneHeader->nearPlane;
    } else {
        from = D_8008CC70[arg0].fieldC;
    }
    if (D_8008CC70[arg1].fieldC == -1) {
        to = gSceneHeader->nearPlane;
    } else {
        to = D_8008CC70[arg1].fieldC;
    }
    *fieldC = (to - from) * arg3 / 4096 + from;
    if (D_8008CC70[arg0].fieldE == -1) {
        from = gSceneHeader->farPlane;
    } else {
        from = D_8008CC70[arg0].fieldE;
    }
    if (D_8008CC70[arg1].fieldE == -1) {
        to = gSceneHeader->farPlane;
    } else {
        to = D_8008CC70[arg1].fieldE;
    }
    *fieldE = (to - from) * arg3 / 4096 + from;
}


void func_151738C4(s32 level) {
    if (gSceneHeader->fogPreset == -1) {
        if (gCameras->specialFlags & 1) {
            func_151733E4(6, 6, level, 0, -1);
            D_800DBEA8[0] = D_800DD2E4[0];
            D_800DBEA8[1] = D_800DD2E4[1];
            D_800DBEA8[2] = D_800DD2E4[2];
            return;
        }
        func_151733E4(0, 0, level, 0, -1);
        D_800DBEA8[0] = gSceneHeader->color[0];
        D_800DBEA8[1] = gSceneHeader->color[1];
        D_800DBEA8[2] = gSceneHeader->color[2];
    }
}

s8 func_15173994(s32 arg0) {
    return gSceneHeader->fogPreset;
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
