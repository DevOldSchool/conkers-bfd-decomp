#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_193E50.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_display_transition_groups.md
 */

void func_1517E05C(s32, s32, s32);
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_15043E68(s32, f32, f32, f32, f32, f32, f32);

/* Type 0xD: three spinning quads. */
typedef struct Game193E50Effect {
    EffectLink link;
    u8 unk_0C;
    u8 unk_0D[3];
    f32 matrices[3][4][4];
    u8 timer;               // goes down by 1 for each update
    u8 unk_D1;
    s16 x;
    s16 y;
    s16 z;
    f32 scale;
    u8 unk_DC[4];
} Game193E50Effect;         // size 0xE0

void func_151669A0(s32 arg0, s32 arg1, s32 arg2, f32 arg3, u8 arg4, s32 arg5) {
    u8 *object;
    u8 *cursor;
    s32 random_offset;
    s32 byte_offset;
    f32 x;
    f32 y;
    f32 z;

    object = func_15167A68(0xD, arg5, 0xE0, 1, arg4, 1);
    if (object != 0) {
        object[0xD0] = 0xA;
        *(s16 *)(object + 0xD2) = arg0;
        *(s16 *)(object + 0xD4) = arg1;
        *(s16 *)(object + 0xD6) = arg2;
        *(f32 *)(object + 0xD8) = arg3;
        random_offset = func_150ADA20() & 0x7F;
        x = (f32)arg0;
        y = (f32)arg1;
        z = (f32)arg2;
        for (byte_offset = 0, cursor = object + 0x10; byte_offset != 0xC0;
             byte_offset += 0x40, cursor += 0x40) {
            if (arg3 != 1.0f) {
                func_15043D90((s32)cursor, 0.0f, (f32)random_offset, 0.0f,
                               arg3, arg3, arg3, x, y, z);
            } else {
                func_15043E68((s32)cursor, 0.0f, (f32)random_offset, 0.0f,
                               x, y, z);
            }
            random_offset += func_150ADA20() & 0x3F;
            random_offset += 0x5A;
        }
        func_1517E05C(arg0, arg1, arg2);
    }
}
typedef struct EffectDescriptor193E50 {
    TextureSource *resource;
    s32 field04;
    s32 field08;
    s16 field0C;
    s16 field0E;
    s16 x;
    s16 y;
    s16 z;
    s16 field16;
    s16 field18;
    s16 field1A;
    u8 pad1C[3];
    u8 kind;
    s16 field20;
    s16 field22;
    s16 field24;
    s16 field26;
    s16 field28;
    u8 field2A;
    u8 field2B;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    u8 pad30[4];
    s16 field34;
} EffectDescriptor193E50;

void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_151EFEB8(void *, s32);

void func_15166B50(void *arg0) {
    f32 transform[4][4];
    f32 x;
    f32 y;
    f32 z;
    u8 *object = arg0;
    s32 i;

    if (--object[0xD0] == 5) {
        f32 scale = 4000.0f;
        EffectDescriptor193E50 effect;

        effect.resource = D_8008CA4C[0];
        effect.field04 = 0;
        effect.field08 = 4;
        effect.field0C = 0;
        effect.field16 = 0;
        effect.field18 = 0;
        effect.field1A = 0;
        effect.kind = 5;
        effect.field20 = 0;
        effect.field22 = 0;
        effect.field24 = (s32) (((Game193E50Effect *)object)->scale * scale);
        effect.field26 = (s32) (((Game193E50Effect *)object)->scale * scale);
        effect.field28 = 0x200;
        effect.field2A = 0;
        effect.field2B = 0;
        effect.red = 0xFF;
        effect.green = 0xFF;
        effect.blue = 0xFF;
        effect.alpha = 0xFF;
        effect.field34 = 0;
        for (i = 0; i < 3; i++) {
            func_151EFEB8(transform, (s32) (object + 0x10 + i * 0x40));
            func_150A7960(transform, -400.0f, 10.0f, 0.0f, &x, &y, &z);
            effect.field0E = (func_150ADA20() & 0x7F) + 0x55;
            effect.x = (s32) x;
            effect.y = (s32) y;
            effect.z = (s32) z;
            func_15167D84(&effect, 0, 0, -1, object[0xC], object[1]);
        }
        return;
    }
    if (object[0xD0] == 0) {
        func_1516972C(object);
    }
}
typedef struct DisplayCommand193E50 {
    u32 word0;
    u32 word1;
} DisplayCommand193E50;

DisplayCommand193E50 *func_15166D68(DisplayCommand193E50 *displayList,
                                     u8 *object, s32 unused) {
    s32 i;
    s32 vertical;

    for (i = 0; i < 3; i++) {
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0xDA380003; command->word1 = (u32)(object + 0x10 + i * 0x40); }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x0100600C; command->word1 = (u32)D_8008B3E0; }
        vertical = 0x2800 - ((object[0xD0] << 12) / 10);
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x02140000; command->word1 = (vertical << 16) + 0x2000; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x02140002; command->word1 = (vertical << 16) + 0x2000; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x02140004; command->word1 = (vertical << 16) + 0x2400; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x02140006; command->word1 = ((vertical + 0x800) << 16) + 0x2000; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x02140008; command->word1 = ((vertical + 0x800) << 16) + 0x2000; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x0214000A; command->word1 = ((vertical + 0x800) << 16) + 0x2400; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x050A0600; command->word1 = 0; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x05040A00; command->word1 = 0; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x0502080A; command->word1 = 0; }
        { DisplayCommand193E50 *command = displayList++; command->word0 = 0x05020A04; command->word1 = 0; }
    }
    return displayList;
}

s32 func_15094F70();

void func_15166F6C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    func_15094F70(arg0, D_800DD228 = &D_8009054C, D_800DD220, D_800DD230, 0, 0, 0,
                   D_800DD224, 3);
}

DisplayCommand193E50 *func_15166FD8(DisplayCommand193E50 *arg0, s32 arg1, s32 arg2) {
    { DisplayCommand193E50 *command = arg0++; command->word0 = 0xDA380003; command->word1 = (u32)&D_80089470; }
    return arg0;
}

/*
 * This unit's complete .data section, 0x8008B3E0-0x8008B478 plus end-of-object padding to 0x8008B480:
 * the six vertices func_15166D68 loads and the start display list of its entry in game_1944C0's table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Vtx D_8008B3E0[] = {
    { { { -400, -34, -40 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { -400, -34, 40 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { -400, 34, 0 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { 0, -34, -40 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { 0, -34, 40 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { 0, 34, 0 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
};

Gfx D_8008B440[] = {
    gsSPSetGeometryMode(G_CULL_BACK),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineLERP(0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0,
                       0, 0, 0, TEXEL0, 0, 0, 0, TEXEL0),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsDPSetOtherMode(G_AD_NOISE | G_CD_NOISE | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_ZB_CLD_SURF | G_RM_ZB_CLD_SURF2),
    gsSPEndDisplayList(),
};
