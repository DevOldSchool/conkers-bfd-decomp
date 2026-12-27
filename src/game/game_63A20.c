#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_63A20.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);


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

    model = D_800C3FC0[index];
    anim = gActors[index].animationId.uh;
    frame = gActors[index].animation->animationTime;
    position = (s16 *)(D_800C3FC4 + index * 6);
    if (anim == 0x3E || anim == 0x41 ||
        (anim == 0x138 && frame >= 36.0f) ||
        ((anim == 0x3D || anim == 0xD9) && frame > 21.0f)) {
        matrix_transform_point(firstTransform, -7.0f, -17.0f, -7.0f, &x, &y, &z);
        position[0] = x;
        position[1] = y;
        position[2] = z;
    } else {
        if (((anim == 0x3D || anim == 0xD9) && frame > 7.0f) ||
            anim == 0x138 || anim == 0x139) {
            blend = 1.0f;
        } else {
            blend = 0.7f;
        }
        // RULE-EXCEPTION: reuse, x/y/z hold the centre and then the final position (swc1 to 0x5C/0x58/0x54 at 0x15036738 and 0x15036850); separate centre locals score 4219 (frame 0x68)
        x = (model[2].v.ob[0] + model[3].v.ob[0]) * 0.5f;
        y = (model[2].v.ob[1] + model[3].v.ob[1]) * 0.5f;
        z = (model[2].v.ob[2] + model[3].v.ob[2]) * 0.5f;
        matrix_transform_point(secondTransform, x, y, z, &targetX, &targetY, &targetZ);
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

ActorAttachment *actor_find_attachment(Actor *, s32, s32);
void func_15036570(s32, void *, void *);
s32 lights_write_commands(s32, s32, u8, u8, void *);
struct GameC2350Owner;
s32 texture_source_load(s32, TextureSource *, s32, struct GameC2350Owner *, s32, s32, s32, s32, s32);

typedef struct Game63A20Command {
    u32 w0;
    u32 w1;
} Game63A20Command;

Game63A20Command *func_150368C4(Game63A20Command *arg0, s32 arg1, s32 arg2) {
    f32 (*transform)[4][4];
    ActorAttachment *effect;
    u8 *colors;
    s32 index;

    if (gActors[arg1].extension->availableAction != 2 &&
        gActors[arg1].extension->availableAction != 0x13) {
        return arg0;
    }
    effect = actor_find_attachment(&gActors[arg1], 8, 0);
    if (effect == NULL) {
        return arg0;
    }
    if (arg1 > 0) {
        return arg0;
    }
    colors = (u8 *)((Vtx *)effect->vertices[gFrameBufferIndex] + 0x30);
    for (index = 0; index < 5; index++) {
        D_800C3FC0[arg1][index].v.cn[0] = colors[0xC];
        D_800C3FC0[arg1][index].v.cn[1] = colors[0xD];
        D_800C3FC0[arg1][index].v.cn[2] = colors[0xE];
    }
    transform = gActors[arg1].jointMatrices;
    if (transform == NULL) {
        return arg0;
    }
    func_15036570(arg1, transform[9], transform[4]);
    { Game63A20Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_80084350; }
    arg0 = (Game63A20Command *)lights_write_commands((s32)arg0, (s32)gActors[arg1].viewLights[arg2],
                                                    gActors[arg1].lightCounts[0], gActors[arg1].lightCounts[1],
                                                    (u8 *)gActors[arg1].ambientLight + gFrameBufferIndex * 8);
    if ((gActors[arg1].drawFlags & 0xC) == 0xC) {
        { Game63A20Command *command = arg0++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    } else if ((gActors[arg1].drawFlags & 0xC) != 8 && !(effect->flags & 1)) {
        { Game63A20Command *command = arg0++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    } else if (gAmbientLightChanged != 0) {
        { Game63A20Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x20000; }
    } else {
        { Game63A20Command *command = arg0++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    }
    arg0 = (Game63A20Command *)texture_source_load((s32)arg0, &D_800903BC, 0, NULL, 0, 0, 0, 2, 3);
    { Game63A20Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)&gMatrixIdentity; }
    { Game63A20Command *command = arg0++; command->w0 = 0x01001002; command->w1 = (u32)D_800C3FC0[arg1]; }
    { Game63A20Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)transform[4]; }
    { Game63A20Command *command = arg0++; command->w0 = 0x0100400A; command->w1 = (u32)(D_800C3FC0[arg1] + 1); }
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
