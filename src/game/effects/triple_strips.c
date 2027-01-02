#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/triple_strips.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_display_transition_groups.md
 */

void ground_sprites_set_touch_point(s32, s32, s32);
void matrix_scale_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void matrix_rotate_translate_fixed(s32, f32, f32, f32, f32, f32, f32);

/* Type 0xD: three spinning quads. */
typedef struct TripleStripEffect {
    EffectLink link;
    u8 eventKey;
    u8 unk_0D[3];
    Mtx matrices[3];
    u8 timer;               // goes down by 1 for each update
    u8 unk_D1;
    s16 x;
    s16 y;
    s16 z;
    f32 scale;
    u8 unk_DC[4];
} TripleStripEffect;         // size 0xE0

void triple_strip_create(s32 centerX, s32 centerY, s32 centerZ, f32 scale, u8 key, s32 group) {
    TripleStripEffect *object;
    s32 randomOffset;
    s32 i;
    f32 x;
    f32 y;
    f32 z;

    object = effect_create(0xD, group, sizeof(*object), 1, key, 1);
    if (object != NULL) {
        object->timer = 0xA;
        object->x = centerX;
        object->y = centerY;
        object->z = centerZ;
        object->scale = scale;
        randomOffset = random_u32() & 0x7F;
        x = (f32)centerX;
        y = (f32)centerY;
        z = (f32)centerZ;
        for (i = 0; i < 3; i++) {
            if (scale != 1.0f) {
                matrix_scale_rotate_translate_fixed((s32)&object->matrices[i], 0.0f, (f32)randomOffset, 0.0f,
                               scale, scale, scale, x, y, z);
            } else {
                matrix_rotate_translate_fixed((s32)&object->matrices[i], 0.0f, (f32)randomOffset, 0.0f,
                               x, y, z);
            }
            randomOffset += random_u32() & 0x3F;
            randomOffset += 0x5A;
        }
        ground_sprites_set_touch_point(centerX, centerY, centerZ);
    }
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void guMtxL2F(f32 [4][4], Mtx *);

void triple_strip_update(void *data) {
    f32 transform[4][4];
    f32 x;
    f32 y;
    f32 z;
    TripleStripEffect *object = data;
    s32 i;

    if (--object->timer == 5) {
        f32 scale = 4000.0f;
        MovingEffectParams effect;

        effect.source = gEffectTextureSources[0];
        effect.unk_04 = 0;
        effect.unk_08 = 4;
        effect.frame = 0;
        effect.vx = 0;
        effect.vz = 0;
        effect.unk_1A = 0;
        effect.callback = 5;
        effect.vy = 0;
        effect.gravity = 0;
        effect.scaleX = (s32) (object->scale * scale);
        effect.scaleY = (s32) (object->scale * scale);
        effect.lifetime = 0x200;
        effect.fade = 0;
        effect.unk_2B = 0;
        effect.red = 0xFF;
        effect.green = 0xFF;
        effect.blue = 0xFF;
        effect.alpha = 0xFF;
        effect.flags = 0;
        for (i = 0; i < 3; i++) {
            guMtxL2F(transform, &object->matrices[i]);
            matrix_transform_point(transform, -400.0f, 10.0f, 0.0f, &x, &y, &z);
            effect.step = (random_u32() & 0x7F) + 0x55;
            effect.x = (s32) x;
            effect.y = (s32) y;
            effect.z = (s32) z;
            moving_effect_create(&effect, 0, 0, -1, object->eventKey, object->link.group);
        }
        return;
    }
    if (object->timer == 0) {
        effect_destroy(object);
    }
}
typedef struct TripleStripCommand {
    u32 word0;
    u32 word1;
} TripleStripCommand;

TripleStripCommand *triple_strip_draw(TripleStripCommand *displayList,
                                     u8 *data, s32 unused) {
    TripleStripEffect *object = (TripleStripEffect *)data;
    s32 i;
    u32 vertical;

    for (i = 0; i < 3; i++) {
        gSPMatrix(displayList++, &object->matrices[i], G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
        gSPVertex(displayList++, gTripleStripVertices, 6, 0);
        vertical = 0x2800 - ((object->timer << 12) / 10);
        gSPModifyVertex(displayList++, 0, G_MWO_POINT_ST, (vertical << 16) + 0x2000);
        gSPModifyVertex(displayList++, 1, G_MWO_POINT_ST, (vertical << 16) + 0x2000);
        gSPModifyVertex(displayList++, 2, G_MWO_POINT_ST, (vertical << 16) + 0x2400);
        gSPModifyVertex(displayList++, 3, G_MWO_POINT_ST, ((vertical + 0x800) << 16) + 0x2000);
        gSPModifyVertex(displayList++, 4, G_MWO_POINT_ST, ((vertical + 0x800) << 16) + 0x2000);
        gSPModifyVertex(displayList++, 5, G_MWO_POINT_ST, ((vertical + 0x800) << 16) + 0x2400);
        gSP1Triangle(displayList++, 5, 3, 0, 0);
        gSP1Triangle(displayList++, 2, 5, 0, 0);
        gSP1Triangle(displayList++, 1, 4, 5, 0);
        gSP1Triangle(displayList++, 1, 5, 2, 0);
    }
    return displayList;
}

s32 texture_source_load();

void triple_strip_draw_setup(s32 gdl, s32 effectType, s32 group, s32 view) {
    texture_source_load(gdl, gEffectSetupTextureSource = &gTripleStripTexture, gEffectSetupTextureFrame,
                        gEffectSetupTextureOwner, 0, 0, 0,
                   gEffectSetupTextureWrapMode, 3);
}

TripleStripCommand *triple_strip_restore_identity(TripleStripCommand *gdl, s32 effectType, s32 view) {
    gSPMatrix(gdl++, &gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
    return gdl;
}

/*
 * This unit's complete .data section, 0x8008B3E0-0x8008B478 plus end-of-object padding to 0x8008B480:
 * the six vertices triple_strip_draw loads and the start display list of its entry in effect_dispatch_and_lifetime's table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Vtx gTripleStripVertices[] = {
    { { { -400, -34, -40 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { -400, -34, 40 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { -400, 34, 0 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { 0, -34, -40 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { 0, -34, 40 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
    { { { 0, 34, 0 }, 0, { 0, 0 }, { 0, 0, 0, 0 } } },
};

Gfx gTripleStripSetupDL[] = {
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
