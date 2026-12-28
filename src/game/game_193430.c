#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_193430.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_display_transition_groups.md
 */

f32 sinf(f32);
f32 cosf(f32);
void ground_sprites_set_touch_point(s32, s32, s32);

typedef struct Game193430Vertex {
    s16 position[3];
    u16 flag;
    s16 texcoord[2];
    u8 color[4];
} Game193430Vertex;

typedef struct Game193430Quad {
    Game193430Vertex vertices[4];
} Game193430Quad;

typedef struct Game193430State {
    u8 pad_0[0x10];
    Game193430Quad quads[2];    // by gFrameBufferIndex
    s8 field_90;                // direction in the plane, 127 for 1
    s8 field_91;
    u8 field_92;                // time left, fades out below 3/4 of field_93
    u8 field_93;
    u8 field_94;
    u8 field_95;                // 0: flat, 1: upright, 2: turned by two angles
    s16 field_96;
    s16 x, y, z;
    s16 field_9E;
    u8 field_A0;
    u8 field_A1;
    u8 pad_A2[6];
} Game193430State;              // size 0xA8

/* Not read. The bytes run without a gap into this unit's literal at 0x800A6C94,
 * which is not a 16-byte address, so at least the last four are in its object;
 * for the first sixteen that is strong, not proven. One array is only a reading;
 * the last byte is no variable of its own, as the compiler puts a const scalar
 * in .data.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */
const u8 D_800A6C80[17] = {
    255, 255, 255, 255, 255, 255, 101, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255,
};

void func_15165F80(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6, u8 arg7, s32 group) {
    s32 i;
    Game193430State *effect;

    effect = effect_create(4, group, 0xA8, 1, arg7, 1);
    if (effect == 0) {
        return;
    }
    if (arg0 == -1) {
        for (i = 0; i < 2; i++) {
            effect->quads[i].vertices[0].position[1] = arg2;
            effect->quads[i].vertices[1].position[1] = arg2;
            effect->quads[i].vertices[2].position[1] = arg2;
            effect->quads[i].vertices[3].position[1] = arg2;
            effect->quads[i].vertices[0].flag = 0;
            effect->quads[i].vertices[1].flag = 0;
            effect->quads[i].vertices[2].flag = 0;
            effect->quads[i].vertices[3].flag = 0;
        }
        effect->field_95 = 0;
    } else {
        effect->field_91 = (s32)(sinf(arg0 * 0.017453292f) * 127.0f);
        effect->field_90 = (s32)(-cosf(arg0 * 0.017453292f) * 127.0f);
        effect->field_95 = 1;
    }
    for (i = 0; i < 2; i++) {
        effect->quads[i].vertices[0].texcoord[0] = 0x2000;
        effect->quads[i].vertices[0].texcoord[1] = 0x2000;
        effect->quads[i].vertices[1].texcoord[0] = 0x2800;
        effect->quads[i].vertices[1].texcoord[1] = 0x2000;
        effect->quads[i].vertices[2].texcoord[0] = 0x2800;
        effect->quads[i].vertices[2].texcoord[1] = 0x2800;
        effect->quads[i].vertices[3].texcoord[0] = 0x2000;
        effect->quads[i].vertices[3].texcoord[1] = 0x2800;
    }
    effect->y = arg2;
    effect->field_9E = 1;
    effect->field_92 = arg5;
    effect->field_93 = arg5;
    effect->x = arg1;
    effect->z = arg3;
    effect->field_96 = arg4;
    effect->field_94 = arg6;
    ground_sprites_set_touch_point(arg1, arg2, arg3);
}
void ground_sprites_set_touch_point(s32, s32, s32);

void func_15166118(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, u8 arg8, s32 group) {
    s32 i;
    Game193430State *effect;

    effect = effect_create(4, group, 0xA8, 1, arg8, 1);
    if (effect != 0) {
        effect->field_95 = 2;
        for (i = 0; i < 2; i++) {
            effect->quads[i].vertices[0].texcoord[0] = 0x2000;
            effect->quads[i].vertices[0].texcoord[1] = 0x2000;
            effect->quads[i].vertices[1].texcoord[0] = 0x2800;
            effect->quads[i].vertices[1].texcoord[1] = 0x2000;
            effect->quads[i].vertices[2].texcoord[0] = 0x2800;
            effect->quads[i].vertices[2].texcoord[1] = 0x2800;
            effect->quads[i].vertices[3].texcoord[0] = 0x2000;
            effect->quads[i].vertices[3].texcoord[1] = 0x2800;
        }
        effect->field_9E = 1;
        effect->field_92 = arg6;
        effect->field_93 = arg6;
        effect->x = arg2;
        effect->y = arg3;
        effect->z = arg4;
        effect->field_96 = arg5;
        effect->field_94 = arg7;
        effect->field_A0 = arg0;
        effect->field_A1 = arg1;
        ground_sprites_set_touch_point(arg2, arg3, arg4);
    }
}

void func_15166204(Game193430State *arg0) {
    s32 temp_v0;

    arg0->field_9E = arg0->field_9E + (arg0->field_96 * gFrameTicks);
    temp_v0 = arg0->field_92;
    temp_v0 -= gFrameTicks;
    if (temp_v0 <= 0) {
        effect_destroy(arg0);
        return;
    }
    arg0->field_92 = temp_v0;
}
Gfx *func_15166268(Gfx *gdl, Game193430State *effect, s32 arg2) {
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 size;
    s32 alpha;
    s32 limit;
    s32 half;
    s32 dx;
    s32 dz;
    s32 mode;

    if (effect->field_92 != 0) {
        x = effect->x;
        y = effect->y;
        z = effect->z;
        size = effect->field_9E;
        half = effect->field_93 >> 1;
        limit = effect->field_93 * 3 / 4;
        if (effect->field_92 < half) {
            effect->field_96 = effect->field_96 * 14 / 15;
            if (effect->field_96 <= 0) {
                effect->field_96 = 1;
            }
        }
        if (effect->field_92 < limit) {
            alpha = effect->field_92 * 255 / limit;
        } else {
            alpha = 255;
        }
        mode = effect->field_95;
        if (mode == 0) {
            effect->quads[gFrameBufferIndex].vertices[0].position[0] = x - size;
            effect->quads[gFrameBufferIndex].vertices[0].position[2] = z - size;
            effect->quads[gFrameBufferIndex].vertices[1].position[0] = x + size;
            effect->quads[gFrameBufferIndex].vertices[1].position[2] = z - size;
            effect->quads[gFrameBufferIndex].vertices[2].position[0] = x + size;
            effect->quads[gFrameBufferIndex].vertices[2].position[2] = z + size;
            effect->quads[gFrameBufferIndex].vertices[3].position[0] = x - size;
            effect->quads[gFrameBufferIndex].vertices[3].position[2] = z + size;
        } else if (mode == 1) {
            dx = effect->field_90 * size / 127;
            dz = effect->field_91 * size / 127;
            effect->quads[gFrameBufferIndex].vertices[0].position[0] = x - dx;
            effect->quads[gFrameBufferIndex].vertices[0].position[1] = y + size;
            effect->quads[gFrameBufferIndex].vertices[0].position[2] = z - dz;
            effect->quads[gFrameBufferIndex].vertices[1].position[0] = x + dx;
            effect->quads[gFrameBufferIndex].vertices[1].position[1] = y + size;
            effect->quads[gFrameBufferIndex].vertices[1].position[2] = z + dz;
            effect->quads[gFrameBufferIndex].vertices[2].position[0] = x + dx;
            effect->quads[gFrameBufferIndex].vertices[2].position[1] = y - size;
            effect->quads[gFrameBufferIndex].vertices[2].position[2] = z + dz;
            effect->quads[gFrameBufferIndex].vertices[3].position[0] = x - dx;
            effect->quads[gFrameBufferIndex].vertices[3].position[1] = y - size;
            effect->quads[gFrameBufferIndex].vertices[3].position[2] = z - dz;
        } else {
            f32 points[4][3];
            f32 sinA;
            f32 cosA;
            f32 sinB;
            f32 cosB;
            f32 py;
            f32 pz;
            f32 px;

            points[0][0] = -size;
            points[0][1] = size;
            points[0][2] = 0.0f;
            points[1][0] = size;
            points[1][1] = size;
            points[1][2] = 0.0f;
            points[2][0] = size;
            points[2][1] = -size;
            points[2][2] = 0.0f;
            points[3][0] = -size;
            points[3][1] = -size;
            points[3][2] = 0.0f;
            sinA = math_sin_byte(effect->field_A0);
            sinB = math_sin_byte(effect->field_A1);
            cosA = math_cos_byte(effect->field_A0);
            cosB = math_cos_byte(effect->field_A1);
            for (i = 0; i < 4; i++) {
                py = points[i][1];
                pz = points[i][2];
                points[i][1] = cosA * py - sinA * pz;
                pz = cosA * pz + sinA * py;
                px = points[i][0];
                points[i][0] = cosB * px - sinB * pz;
                points[i][2] = cosB * pz + sinB * px;
                effect->quads[gFrameBufferIndex].vertices[i].position[0] = points[i][0] + x;
                effect->quads[gFrameBufferIndex].vertices[i].position[1] = points[i][1] + y;
                effect->quads[gFrameBufferIndex].vertices[i].position[2] = points[i][2] + z;
            }
        }
        gDPPipeSync(gdl++);
        gDPSetPrimColor(gdl++, 0, 0, 0xFF, 0xFF, 0xFF, alpha);
        gSPVertex(gdl++, &effect->quads[gFrameBufferIndex], 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}
void *render_set_other_mode(void *, s32, s32, u8 *);
s32 texture_source_load();

void func_151668B8(void *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 changed;
    s16 offset;

    offset = D_800DCE40;
    D_800DD228 = &D_800903F4;
    D_800DCE40 = offset + 0x80;
    changed = 1;
    D_800DD220 = offset;
    if (D_800DCE40 >= 0x500) {
        D_800DCE40 = 0;
    }
    D_800DD224 = 1;
    render_set_other_mode((void *)texture_source_load(arg0, D_800DD228, D_800DD220, D_800DD230, 0, 0, 0, D_800DD224, 3),
                  gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                  gRenderModes[3][0] | gRenderModes[3][1], &changed);
}

/*
 * This unit's complete .data section, 0x8008B3A0-0x8008B3D8 plus end-of-object padding to 0x8008B3E0:
 * the start display list of func_15166268, referenced by this unit's entry in game_1944C0's table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_8008B3A0[] = {
    gsSPClearGeometryMode(G_CULL_BOTH),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineLERP(TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0,
                       TEXEL0, 0, PRIMITIVE, 0, TEXEL0, 0, PRIMITIVE, 0),
    gsDPSetAlphaCompare(G_AC_THRESHOLD),
    gsDPSetBlendColor(0, 0, 0, 1),
    gsSPEndDisplayList(),
};
