#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_168A90.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

MeshModel *asset_load_relocated(u32 *, s32, s32 *, s32, ...);
void display_list_load_textures(s32, s32, s32, s32, void *);
void *memcpy(void *, const void *, u32);

void *mesh_effect_create(MeshEffectParams *arg0, u8 arg1, s32 arg2, u8 arg3, s32 group) {
    MeshEffect *result;
    MeshModel *header;
    s32 total;
    s32 itemSize;
    s32 i;
    u32 sp60;
    s32 sp5C;

    header = asset_load_relocated(&sp60, 0, &sp5C, 2, arg0->unk_30, arg0->unk_34);
    // RULE-EXCEPTION: block scope, the reference loads gViewLastIndex's address (0x1513B644) before storing the call result (sw v0,0x70); without this block (kind at function scope) the store comes first (score 330). Declaring itemSize here instead also scores 0
    {
        // RULE-EXCEPTION: named local, the reference sets a0 to 0x38 (0x1513B658) ahead of the size multiply; the closest form without it (itemSize declared in the block, conditional in the call) scores 290
        s32 kind;

        itemSize = header->displayList - (s32)header->vertices;
        total = itemSize * 2 * (gViewLastIndex + 1);
        kind = arg1 ? 0x54 : 0x38;
        result = effect_create(kind, group, arg2 + total + sizeof(MeshEffect), 2, arg3, 1);
        if (result == NULL) {
            return NULL;
        }
        memcpy(&result->params, arg0, sizeof(MeshEffectParams));
        result->model = header;
        {
            // RULE-EXCEPTION: integer cursor, the reference keeps itemSize * 2 apart from the cursor (v1 spilled at 0x50 across the calls); a u8 * cursor scores 1264 (frame 0x70)
            u32 buffer;

            for (i = 0, buffer = (u32)(result + 1); i < gViewLastIndex + 1; i++) {
                result->vertices[0][i] = (void *)buffer;
                result->vertices[1][i] = (u8 *)buffer + itemSize;
                memcpy((void *)buffer, header->vertices, itemSize);
                memcpy(result->vertices[1][i], header->vertices, itemSize);
                buffer += itemSize * 2;
            }
        }
        result->displayList = header->displayList;
        result->verticesSize = total;
        display_list_load_textures(result->displayList, 0, 1, 0x3E, 0);
        return result;
    }
}
typedef s32 (*Game168A90Callback)(void);

void mesh_effect_update(void *arg0) {
    MeshEffect *object = arg0;
    u8 ret = 0;

    if ((object->params.flags & 1) != 0) {
        object->params.timer -= gFrameTicks;
        if (object->params.timer < 0) {
            ret = 1;
        }
    }
    if ((ret == 0) && (object->params.updateCallback != -1) && (gMeshEffectUpdateCallbacks[object->params.updateCallback]() == 0)) {
        ret = 1;
    }
    if (ret) {
        effect_destroy(arg0);
    }
}
typedef s32 (*Game168A90RenderCallback)(void *, s16);

typedef struct Game168A90Command {
    u32 word0;
    u32 word1;
} Game168A90Command;

Game168A90Command *mesh_effect_draw(Game168A90Command *arg0, MeshEffect *arg1, s16 arg2) {
    if ((arg1->params.flags & 2) && !(arg1->params.viewMask & (1 << arg2))) {
        return arg0;
    }
    if (arg1->params.renderCallback != -1 && gMeshEffectDrawCallbacks[arg1->params.renderCallback](arg1, arg2) == 0) {
        return arg0;
    }
    { Game168A90Command *command = arg0++; command->word0 = 0xDA380003; command->word1 = (u32)arg1->matrices[gFrameBufferIndex]; }
    { Game168A90Command *command = arg0++; command->word0 = 0xDB060004; command->word1 = (u32)arg1->vertices[gFrameBufferIndex][arg2]; }
    { Game168A90Command *command = arg0++; command->word0 = 0xDE000000; command->word1 = arg1->displayList; }
    return arg0;
}
void matrix_identity_fixed(void *);

s32 func_1513B968(MeshEffect *arg0, s16 arg1) {
    matrix_identity_fixed(arg0->matrices[gFrameBufferIndex]);
    return 1;
}
void memory_set_tag(void *arg0, s32 arg1);

void mesh_effect_free_later(void *arg0) {
    memory_set_tag(((MeshEffect *)arg0)->model, 4);
    effect_free_later(arg0);
}
void mesh_effect_free(void *arg0) {
    memory_set_tag(((MeshEffect *)arg0)->model, 4);
    effect_free(arg0);
}
typedef void (*Func_1513BA10)(void *);

void mesh_effect_call_free_later(void *arg0) {
    gMeshEffectFreeLaterCallbacks[((MeshEffect *)arg0)->params.kind](arg0);
}

void mesh_effect_call_free(void *arg0) {
    gMeshEffectFreeCallbacks[((MeshEffect *)arg0)->params.kind](arg0);
}
void func_15109064(MeshEffect *, void *, u8);
void func_151BA468(MeshEffect *, struct EffectEvent *, u8);

void mesh_effect_event(void *arg0, void *arg1, u8 arg2) {
    switch (((MeshEffect *)arg0)->params.kind) {
    case 1:
        func_15109064(arg0, arg1, arg2);
        return;
    case 2:
        func_151BA468(arg0, arg1, arg2);
        return;
    }
}
s32 func_1513BAD4(s32 arg0, s32 arg1) {
    return 0;
}
void *memcpy(void *, const void *, u32);
void *mesh_effect_create(MeshEffectParams *, u8, s32, u8, s32);

typedef struct Game168A90Vector5 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    f32 field_10;
} Game168A90Vector5;

void *func_1513BAE8(void) {
    MeshEffect *ret;
    MeshEffectParams sp38;
    Game168A90Vector5 sp24;

    sp38.updateCallback = 2;
    sp38.renderCallback = 5;
    sp38.timer = 0x12C;
    sp38.unk_30 = 9;
    sp24.field_00 = 0.0f;
    sp24.field_04 = 0.0f;
    sp24.field_0C = 0.0f;
    sp24.field_10 = 0.0f;
    sp24.field_08 = 0.0f;
    sp38.flags = 0;
    sp38.unk_34 = 0x1AE;
    sp38.unk_08 = 1;
    sp38.unk_0C = 0x220205;
    sp38.unk_10 = 0x40600;
    sp38.unk_24 = 0;
    sp38.unk_25 = 0;
    sp38.unk_14 = 1;
    sp38.unk_18 = 0x36;
    sp38.unk_1C = 0x80;
    sp38.unk_20 = 0x20;
    sp38.kind = 3;
    ret = mesh_effect_create(&sp38, 1, 0x14, 0xFF, 1);
    if (ret != NULL) {
        if (ret->verticesSize != 0x1180) {
            effect_destroy(ret);
        } else {
            memcpy((u8 *)(ret + 1) + ret->verticesSize, &sp24, 0x14);
        }
    }
    return ret;
}
typedef struct { s32 first, count; } Game168A90Range;
typedef struct { s16 x, y, z, flag, u, v; u8 color[4]; } Game168A90Vertex;
/* Centre and vertex range of each of the nine patches.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A49C0[9] = {
    { -2098.139f, 1487.8055f, -2924.709f },
    { -4264.652f, 1487.8055f, -1274.1654f },
    { -3964.0457f, 1487.8055f, 1661.5109f },
    { -1169.4988f, 1487.8055f, 3118.5642f },
    { 1248.1896f, 1487.8055f, 3113.1545f },
    { 3550.895f, 1487.8055f, 2111.7466f },
    { 3954.7395f, 1487.8055f, -1754.5244f },
    { 2220.1824f, 1487.8055f, -2979.1628f },
    { -26.41471f, 1261.8988f, -402.8878f },
};
static const Game168A90Range D_800A4A2C[9] = {
    { 0, 12 },
    { 12, 16 },
    { 28, 16 },
    { 44, 16 },
    { 60, 16 },
    { 76, 16 },
    { 92, 16 },
    { 108, 16 },
    { 124, 16 },
};
f32 sinf(f32);
Vec3f *camera_get_position(s32);
f32 sqrtf(f32);
__pragma(1, sqrtf);

s32 func_1513BBFC(MeshEffect *owner, s16 arg1) {
    Game168A90Vector5 *state;
    Vec3f *position;
    f32 width, height, wrapX, wrapY;
    s32 i, j;

    func_1513B968(owner, arg1);
    state = (Game168A90Vector5 *)((u8 *)(owner + 1) + owner->verticesSize);
    width = sinf(state->field_0C) * 1.21f + 2.854f;
    height = sinf(state->field_10) * 1.9940001f + 8.328f;
    position = camera_get_position(arg1);
    wrapX = state->field_00 - (f32)(s32)(state->field_00 * 0.0009765625f) * 1024.0f;
    wrapY = state->field_04 - (f32)(s32)(state->field_04 * 0.0009765625f) * 1024.0f;
    for (i = 0; i < 9; i++) {
        f32 dx, dz, basisX, basisZ;

        dx = D_800A49C0[i].x - position->x;
        dz = D_800A49C0[i].z - position->z;
        if (dx != 0.0f || dz != 0.0f) {
            f32 inverse = 1.0f / sqrtf(dx * dx + dz * dz);
            basisX = dz * inverse;
            basisZ = -dx * inverse;
        } else {
            basisX = 1.0f;
            basisZ = 0.0f;
        }
        for (j = D_800A4A2C[i].first; j < D_800A4A2C[i].first + D_800A4A2C[i].count; j++) {
            Game168A90Vertex *vertex;
            f32 vx, vy, vz, deltaX, deltaY, deltaZ;

            vertex = (Game168A90Vertex *)owner->vertices[gFrameBufferIndex][arg1] + j;
            vx = vertex->x;
            vy = vertex->y;
            vz = vertex->z;
            deltaX = vx - D_800A49C0[i].x;
            deltaY = vy - D_800A49C0[i].y;
            deltaZ = vz - D_800A49C0[i].z;
            vertex->u = (deltaX * basisX + deltaZ * basisZ) * width - wrapX;
            vertex->v = deltaY * height - wrapY;
        }
    }
    return 1;
}

/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_1513BEB0(MeshEffect *arg0) {
    f32 temp_fv0;
    Game168A90Vector5 *temp_s0;

    temp_s0 = (Game168A90Vector5 *)((u8 *)arg0 + arg0->verticesSize + sizeof(MeshEffect));
    temp_s0->field_08 = temp_s0->field_08 + (0.037f * gFrameTimeStep);
    temp_fv0 = math_wrap_two_pi(temp_s0->field_08);
    temp_s0->field_08 = temp_fv0;
    temp_s0->field_00 = temp_s0->field_00 + (1.9f * gFrameTimeStep);
    temp_s0->field_04 = sinf(temp_fv0) * 77.3f;
    temp_s0->field_0C = temp_s0->field_0C + (0.019000001f * gFrameTimeStep);
    temp_s0->field_10 = temp_s0->field_10 + (0.010000001f * gFrameTimeStep);
    temp_s0->field_0C = math_wrap_two_pi(temp_s0->field_0C);
    temp_s0->field_10 = math_wrap_two_pi(temp_s0->field_10);
    if (temp_s0->field_00 > 4096.0f) {
        do {
            temp_s0->field_00 = temp_s0->field_00 - 4096.0f;
        } while (temp_s0->field_00 > 4096.0f);
    }
    if (temp_s0->field_00 < 0.0f) {
        do {
            temp_s0->field_00 = temp_s0->field_00 + 4096.0f;
        } while (temp_s0->field_00 < 0.0f);
    }
    if (temp_s0->field_04 > 4096.0f) {
        do {
            temp_s0->field_04 = temp_s0->field_04 - 4096.0f;
        } while (temp_s0->field_04 > 4096.0f);
    }
    if (temp_s0->field_04 < 0.0f) {
        do {
            temp_s0->field_04 = temp_s0->field_04 + 4096.0f;
        } while (temp_s0->field_04 < 0.0f);
    }
    return 1;
}

s32 func_15108AB4(MeshEffect *);
s32 func_15108C38(MeshEffect *);
s32 func_150F2480(MeshEffect *);
s32 func_15108D24(MeshEffect *, s32);
s32 func_151BA084(MeshEffect *, s16);
s32 func_15109120(MeshEffect *, s16);
s32 func_150F2518(MeshEffect *, s32);

/*
 * This unit's complete .data section, 0x80089BC0-0x80089C64 plus end-of-object
 * padding to 0x80089C70: two display lists that native code does not reference
 * (the records at 0x8008C004 and 0x8008C5B4, which carry this unit's
 * callbacks, point at them) and four callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gMeshEffectSetupDL[] = {
    gsDPPipeSync(),
    gsDPSetTextureFilter(G_TF_BILERP),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetTextureConvert(G_TC_FILT),
    gsDPSetColorDither(G_CD_NOISE),
    gsDPSetAlphaDither(G_AD_NOISE),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gMeshEffectEndDL[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*gMeshEffectUpdateCallbacks[])(void) = {
    (Game168A90Callback)func_15108AB4,
    (Game168A90Callback)func_15108C38,
    (Game168A90Callback)func_1513BEB0,
    (Game168A90Callback)func_150F2480,
};
s32 (*gMeshEffectDrawCallbacks[])(void *, s16) = {
    (Game168A90RenderCallback)func_1513B968,
    (Game168A90RenderCallback)func_15108D24,
    (Game168A90RenderCallback)func_1513BAD4,
    (Game168A90RenderCallback)func_151BA084,
    (Game168A90RenderCallback)func_15109120,
    (Game168A90RenderCallback)func_1513BBFC,
    (Game168A90RenderCallback)func_150F2518,
};
void (*gMeshEffectFreeLaterCallbacks[])(void *) = {
    (Func_1513BA10)mesh_effect_free_later,
    (Func_1513BA10)mesh_effect_free_later,
    (Func_1513BA10)mesh_effect_free_later,
    (Func_1513BA10)mesh_effect_free_later,
};
void (*gMeshEffectFreeCallbacks[])(void *) = {
    (Func_1513BA10)mesh_effect_free,
    (Func_1513BA10)mesh_effect_free,
    (Func_1513BA10)mesh_effect_free,
    (Func_1513BA10)mesh_effect_free,
};
