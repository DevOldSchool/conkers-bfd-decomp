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
    f32 matrices[3][4][4];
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
    u8 *cursor;
    s32 randomOffset;
    s32 byteOffset;
    f32 x;
    f32 y;
    f32 z;

    object = effect_create(0xD, group, 0xE0, 1, key, 1);
    if (object != 0) {
        object->timer = 0xA;
        object->x = centerX;
        object->y = centerY;
        object->z = centerZ;
        object->scale = scale;
        randomOffset = random_u32() & 0x7F;
        x = (f32)centerX;
        y = (f32)centerY;
        z = (f32)centerZ;
        for (byteOffset = 0, cursor = (u8 *)object->matrices[0][0]; byteOffset != 0xC0;
             byteOffset += 0x40, cursor += 0x40) {
            if (scale != 1.0f) {
                matrix_scale_rotate_translate_fixed((s32)cursor, 0.0f, (f32)randomOffset, 0.0f,
                               scale, scale, scale, x, y, z);
            } else {
                matrix_rotate_translate_fixed((s32)cursor, 0.0f, (f32)randomOffset, 0.0f,
                               x, y, z);
            }
            randomOffset += random_u32() & 0x3F;
            randomOffset += 0x5A;
        }
        ground_sprites_set_touch_point(centerX, centerY, centerZ);
    }
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void guMtxL2F(void *, s32);

void triple_strip_update(void *data) {
    f32 transform[4][4];
    f32 x;
    f32 y;
    f32 z;
    u8 *object = data;
    s32 i;

    if (--object[0xD0] == 5) {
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
        effect.scaleX = (s32) (((TripleStripEffect *)object)->scale * scale);
        effect.scaleY = (s32) (((TripleStripEffect *)object)->scale * scale);
        effect.lifetime = 0x200;
        effect.fade = 0;
        effect.unk_2B = 0;
        effect.red = 0xFF;
        effect.green = 0xFF;
        effect.blue = 0xFF;
        effect.alpha = 0xFF;
        effect.flags = 0;
        for (i = 0; i < 3; i++) {
            guMtxL2F(transform, (s32) (object + 0x10 + i * 0x40));
            matrix_transform_point(transform, -400.0f, 10.0f, 0.0f, &x, &y, &z);
            effect.step = (random_u32() & 0x7F) + 0x55;
            effect.x = (s32) x;
            effect.y = (s32) y;
            effect.z = (s32) z;
            moving_effect_create(&effect, 0, 0, -1, object[0xC], object[1]);
        }
        return;
    }
    if (object[0xD0] == 0) {
        effect_destroy(object);
    }
}
typedef struct TripleStripCommand {
    u32 word0;
    u32 word1;
} TripleStripCommand;

TripleStripCommand *triple_strip_draw(TripleStripCommand *displayList,
                                     u8 *object, s32 unused) {
    s32 i;
    s32 vertical;

    for (i = 0; i < 3; i++) {
        { TripleStripCommand *command = displayList++; command->word0 = 0xDA380003; command->word1 = (u32)(object + 0x10 + i * 0x40); }
        { TripleStripCommand *command = displayList++; command->word0 = 0x0100600C; command->word1 = (u32)gTripleStripVertices; }
        vertical = 0x2800 - ((object[0xD0] << 12) / 10);
        { TripleStripCommand *command = displayList++; command->word0 = 0x02140000; command->word1 = (vertical << 16) + 0x2000; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x02140002; command->word1 = (vertical << 16) + 0x2000; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x02140004; command->word1 = (vertical << 16) + 0x2400; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x02140006; command->word1 = ((vertical + 0x800) << 16) + 0x2000; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x02140008; command->word1 = ((vertical + 0x800) << 16) + 0x2000; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x0214000A; command->word1 = ((vertical + 0x800) << 16) + 0x2400; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x050A0600; command->word1 = 0; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x05040A00; command->word1 = 0; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x0502080A; command->word1 = 0; }
        { TripleStripCommand *command = displayList++; command->word0 = 0x05020A04; command->word1 = 0; }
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
    { TripleStripCommand *command = gdl++; command->word0 = 0xDA380003; command->word1 = (u32)&gMatrixIdentity; }
    return gdl;
}

/*
 * This unit's complete .data section, 0x8008B3E0-0x8008B478 plus end-of-object padding to 0x8008B480:
 * the six vertices triple_strip_draw loads and the start display list of its entry in game_1944C0's table.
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
