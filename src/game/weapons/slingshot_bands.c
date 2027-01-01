#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/weapons/slingshot_bands.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parser_actor_state_groups.md
 */

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);


void slingshot_update_band_anchor(s32 index, void *firstTransform, void *secondTransform) {
    f32 x;
    f32 y;
    f32 z;
    f32 targetX;
    f32 targetY;
    f32 targetZ;
    Vtx *vertices;
    f32 frame;
    s16 *position;
    s32 animationId;
    // RULE-EXCEPTION: reuse, delta holds each axis difference in turn (sub.s $fv0 at 0x150367E4/0x1503680C/0x15036830, frame 0x60); no local scores 779 (frame 0x58), per-axis locals 2136 (frame 0x68)
    f32 delta;
    f32 blend;

    vertices = gSlingshotBandVertexSets[index];
    animationId = gActors[index].animationId.uh;
    frame = gActors[index].animation->animationTime;
    position = (s16 *)(gSlingshotBandAnchorPositions + index * 6);
    if (animationId == 0x3E || animationId == 0x41 ||
        (animationId == 0x138 && frame >= 36.0f) ||
        ((animationId == 0x3D || animationId == 0xD9) && frame > 21.0f)) {
        matrix_transform_point(firstTransform, -7.0f, -17.0f, -7.0f, &x, &y, &z);
        position[0] = x;
        position[1] = y;
        position[2] = z;
    } else {
        if (((animationId == 0x3D || animationId == 0xD9) && frame > 7.0f) ||
            animationId == 0x138 || animationId == 0x139) {
            blend = 1.0f;
        } else {
            blend = 0.7f;
        }
        // RULE-EXCEPTION: reuse, x/y/z hold the centre and then the final position (swc1 to 0x5C/0x58/0x54 at 0x15036738 and 0x15036850); separate centre locals score 4219 (frame 0x68)
        x = (vertices[2].v.ob[0] + vertices[3].v.ob[0]) * 0.5f;
        y = (vertices[2].v.ob[1] + vertices[3].v.ob[1]) * 0.5f;
        z = (vertices[2].v.ob[2] + vertices[3].v.ob[2]) * 0.5f;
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
    vertices[0].v.ob[0] = x;
    vertices[0].v.ob[1] = y;
    vertices[0].v.ob[2] = z;
}

ActorAttachment *actor_find_attachment(Actor *, s32, s32);
void slingshot_update_band_anchor(s32, void *, void *);
struct Game18A8F0LightOutput;
Gfx *lights_write_commands(Gfx *, const struct Game18A8F0LightOutput *, u8, u8, const Ambient *);
struct SpriteDrawState;
s32 texture_source_load(s32, TextureSource *, s32, struct SpriteDrawState *, s32, s32, s32, s32, s32);

typedef struct SlingshotBandCommand {
    u32 w0;
    u32 w1;
} SlingshotBandCommand;

SlingshotBandCommand *slingshot_draw_bands(SlingshotBandCommand *gdl, s32 actorIndex, s32 view) {
    f32 (*matrices)[4][4];
    ActorAttachment *attachment;
    u8 *vertexColorSource;
    s32 vertex;

    if (gActors[actorIndex].extension->availableAction != 2 &&
        gActors[actorIndex].extension->availableAction != 0x13) {
        return gdl;
    }
    attachment = actor_find_attachment(&gActors[actorIndex], 8, 0);
    if (attachment == NULL) {
        return gdl;
    }
    if (actorIndex > 0) {
        return gdl;
    }
    vertexColorSource = (u8 *)((Vtx *)attachment->vertices[gFrameBufferIndex] + 0x30);
    for (vertex = 0; vertex < 5; vertex++) {
        gSlingshotBandVertexSets[actorIndex][vertex].v.cn[0] = vertexColorSource[0xC];
        gSlingshotBandVertexSets[actorIndex][vertex].v.cn[1] = vertexColorSource[0xD];
        gSlingshotBandVertexSets[actorIndex][vertex].v.cn[2] = vertexColorSource[0xE];
    }
    matrices = gActors[actorIndex].jointMatrices;
    if (matrices == NULL) {
        return gdl;
    }
    slingshot_update_band_anchor(actorIndex, matrices[9], matrices[4]);
    { SlingshotBandCommand *command = gdl++; command->w0 = 0xDE000000; command->w1 = (u32)gSlingshotBandSetupDL; }
    gdl = (SlingshotBandCommand *)lights_write_commands((Gfx *)gdl, gActors[actorIndex].viewLights[view],
        gActors[actorIndex].lightCounts[0], gActors[actorIndex].lightCounts[1],
        (Ambient *)gActors[actorIndex].ambientLight + gFrameBufferIndex);
    if ((gActors[actorIndex].drawFlags & 0xC) == 0xC) {
        { SlingshotBandCommand *command = gdl++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    } else if ((gActors[actorIndex].drawFlags & 0xC) != 8 && !(attachment->flags & 1)) {
        { SlingshotBandCommand *command = gdl++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    } else if (gAmbientLightChanged != 0) {
        { SlingshotBandCommand *command = gdl++; command->w0 = 0xD9FFFFFF; command->w1 = 0x20000; }
    } else {
        { SlingshotBandCommand *command = gdl++; command->w0 = 0xD9FDFFFF; command->w1 = 0; }
    }
    gdl = (SlingshotBandCommand *)texture_source_load((s32)gdl, &gSlingshotBandTexture, 0, NULL, 0, 0, 0, 2, 3);
    { SlingshotBandCommand *command = gdl++; command->w0 = 0xDA380003; command->w1 = (u32)&gMatrixIdentity; }
    { SlingshotBandCommand *command = gdl++; command->w0 = 0x01001002; command->w1 = (u32)gSlingshotBandVertexSets[actorIndex]; }
    { SlingshotBandCommand *command = gdl++; command->w0 = 0xDA380003; command->w1 = (u32)matrices[4]; }
    { SlingshotBandCommand *command = gdl++; command->w0 = 0x0100400A; command->w1 = (u32)(gSlingshotBandVertexSets[actorIndex] + 1); }
    { SlingshotBandCommand *command = gdl++; command->w0 = 0x05000204; command->w1 = 0; }
    { SlingshotBandCommand *command = gdl++; command->w0 = 0x05000608; command->w1 = 0; }
    return gdl;
}

/*
 * This unit's .data section from 0x80084350: the display list slingshot_draw_bands calls
 * before drawing (texture on, z-buffered opaque, shade-modulated texture).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gSlingshotBandSetupDL[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsSPClearGeometryMode(G_CULL_BOTH | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_LOD),
    gsDPSetCombineMode(G_CC_MODULATERGB, G_CC_MODULATERGB),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_ZB_OPA_SURF | G_RM_ZB_OPA_SURF2),
    gsSPEndDisplayList(),
};
