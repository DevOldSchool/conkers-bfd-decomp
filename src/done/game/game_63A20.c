#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_63A20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
extern f32 D_80097D80;
extern u8 D_800C3FC0[];
extern u8 D_800C3FC4[];
extern u8 D_800CC2D0[];

typedef struct Game368C4State {
    u8 pad0[0x66];
    u8 mode;
    u8 pad67[0x1D];
    u16 unk_84;
    u8 unk_86[0x14E];
    u8 *transforms;
    u8 pad1D8[0xF8];
    struct197 *unk_2D0;
    u8 unk_2D4[0x2D];
    u8 lighting0, lighting1;
    u8 pad303;
    s32 lights[4];
    u8 *lightData;
    u8 pad318[4];
    u8 *model;
} Game368C4State;

#define GAME63A20_STATE(index) ((Game368C4State *)(D_800CC2D0 + (index) * 0x32C))

void func_15036570(s32 index, void *firstTransform, void *secondTransform) {
    f32 x;
    f32 y;
    f32 z;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    Vtx *model;
    f32 frame;
    s16 *position;
    s32 anim;
    // RULE-EXCEPTION: reuse, delta holds each axis difference in turn (sub.s $fv0 at 0x150367E4/0x1503680C/0x15036830, frame 0x60); no local scores 779 (frame 0x58), per-axis locals 2136 (frame 0x68)
    f32 delta;
    f32 blend;

    model = *(Vtx **)(D_800C3FC0 + index * 4);
    anim = GAME63A20_STATE(index)->unk_84;
    frame = GAME63A20_STATE(index)->unk_2D0->unk8;
    position = (s16 *)(D_800C3FC4 + index * 6);
    if (anim == 0x3E || anim == 0x41 ||
        (anim == 0x138 && frame >= 36.0f) ||
        ((anim == 0x3D || anim == 0xD9) && frame > 21.0f)) {
        func_150A7960(firstTransform, -7.0f, -17.0f, -7.0f, &x, &y, &z);
        position[0] = x;
        position[1] = y;
        position[2] = z;
    } else {
        if (((anim == 0x3D || anim == 0xD9) && frame > 7.0f) ||
            anim == 0x138 || anim == 0x139) {
            blend = 1.0f;
        } else {
            blend = D_80097D80;
        }
        // RULE-EXCEPTION: reuse, x/y/z hold the centre and then the final position (swc1 to 0x5C/0x58/0x54 at 0x15036738 and 0x15036850); separate centre locals score 4219 (frame 0x68)
        x = (model[2].v.ob[0] + model[3].v.ob[0]) * 0.5f;
        y = (model[2].v.ob[1] + model[3].v.ob[1]) * 0.5f;
        z = (model[2].v.ob[2] + model[3].v.ob[2]) * 0.5f;
        func_150A7960(secondTransform, x, y, z, &targetX, &targetY, &targetZ);
        delta = targetX - position[0];
        position[0] += delta * blend;
        delta = targetY - position[1];
        position[1] += delta * blend;
        delta = targetZ - position[2];
        position[2] += delta * blend;
        x = position[0];
        y = position[1];
        z = position[2];
    }
    model[0].v.ob[0] = x;
    model[0].v.ob[1] = y;
    model[0].v.ob[2] = z;
}

void *func_1503195C(void *, s32, s32);
void func_15036570(s32, void *, void *);
s32 func_1515E544(s32, s32, u8, u8, void *);
struct GameC2350Input;
struct GameC2350Owner;
s32 func_15094F70(s32, struct GameC2350Input *, s32, struct GameC2350Owner *, s32, s32, s32, s32, s32);
extern Gfx D_80084350[];
extern u8 D_80089470[], D_800903BC[];
extern u8 D_800BE9C0;
extern s32 D_800DCD7C;

typedef struct Game63A20Command {
    u32 w0;
    u32 w1;
} Game63A20Command;

Game63A20Command *func_150368C4(Game63A20Command *arg0, s32 arg1, s32 arg2) {
    u8 *transform;
    u8 *effect;
    u8 *colors;
    s32 index;

    if (GAME63A20_STATE(arg1)->model[0x75] != 2 &&
        GAME63A20_STATE(arg1)->model[0x75] != 0x13) {
        return arg0;
    }
    effect = func_1503195C(GAME63A20_STATE(arg1), 8, 0);
    if (effect == NULL) {
        return arg0;
    }
    if (arg1 > 0) {
        return arg0;
    }
    colors = *(u8 **)(effect + 0x28 + D_800BE9C0 * 4) + 0x300;
    for (index = 0; index < 5; index++) {
        (*(u8 **)(D_800C3FC0 + arg1 * 4))[index * 0x10 + 0xC] = colors[0xC];
        (*(u8 **)(D_800C3FC0 + arg1 * 4))[index * 0x10 + 0xD] = colors[0xD];
        (*(u8 **)(D_800C3FC0 + arg1 * 4))[index * 0x10 + 0xE] = colors[0xE];
    }
    transform = GAME63A20_STATE(arg1)->transforms;
    if (transform == NULL) {
        return arg0;
    }
    func_15036570(arg1, transform + 0x240, transform + 0x100);
    { Game63A20Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80084350; }
    arg0 = (Game63A20Command *)func_1515E544((s32)arg0, GAME63A20_STATE(arg1)->lights[arg2],
                                                    GAME63A20_STATE(arg1)->lighting0, GAME63A20_STATE(arg1)->lighting1,
                                                    GAME63A20_STATE(arg1)->lightData + D_800BE9C0 * 8);
    if ((GAME63A20_STATE(arg1)->mode & 0xC) == 0xC) {
        { Game63A20Command *command = arg0++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    } else if ((GAME63A20_STATE(arg1)->mode & 0xC) != 8 && !(effect[4] & 1)) {
        { Game63A20Command *command = arg0++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    } else if (D_800DCD7C != 0) {
        { Game63A20Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x20000; }
    } else {
        { Game63A20Command *command = arg0++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    }
    arg0 = (Game63A20Command *)func_15094F70((s32)arg0, (struct GameC2350Input *)D_800903BC, 0, NULL, 0, 0, 0, 2, 3);
    { Game63A20Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)D_80089470; }
    { Game63A20Command *command = arg0++; command->w0 = 0x01001002; command->w1 = (u32)*(u8 **)(D_800C3FC0 + arg1 * 4); }
    { Game63A20Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)(transform + 0x100); }
    { Game63A20Command *command = arg0++; command->w0 = 0x0100400A; command->w1 = (u32)(*(u8 **)(D_800C3FC0 + arg1 * 4) + 0x10); }
    { Game63A20Command *command = arg0++; command->w0 = 0x05000204; command->w1 = 0; }
    { Game63A20Command *command = arg0++; command->w0 = 0x05000608; command->w1 = 0; }
    return arg0;
}

/*
 * This unit's .data section from 0x80084350: the display list func_150368C4 calls
 * before drawing (texture on, z-buffered opaque, shade-modulated texture).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_80084350[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_LOD),
    gsDPSetCombineMode(G_CC_MODULATERGB, G_CC_MODULATERGB),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_ZB_OPA_SURF | G_RM_ZB_OPA_SURF2),
    gsSPEndDisplayList(),
};
