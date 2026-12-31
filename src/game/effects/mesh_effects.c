#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/mesh_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

MeshModel *asset_load_relocated(u32 *, s32, s32 *, s32, ...);
void display_list_load_textures(s32, s32, s32, s32, void *);
void *memcpy(void *, const void *, u32);

void *mesh_effect_create(MeshEffectParams *params, u8 alternate, s32 dataSize, u8 eventKey, s32 group) {
    MeshEffect *result;
    MeshModel *header;
    s32 bufferBytes;
    s32 vertexBytes;
    s32 i;
    u32 sp60;
    s32 sp5C;

    header = asset_load_relocated(&sp60, 0, &sp5C, 2, params->unk_30, params->unk_34);
    // RULE-EXCEPTION: block scope, the reference loads gViewLastIndex's address (0x1513B644) before storing the call result (sw v0,0x70); without this block (kind at function scope) the store comes first (score 330). Declaring vertexBytes here instead also scores 0
    {
        // RULE-EXCEPTION: named local, the reference sets a0 to 0x38 (0x1513B658) ahead of the size multiply; the closest form without it (vertexBytes declared in the block, conditional in the call) scores 290
        s32 kind;

        vertexBytes = header->displayList - (s32)header->vertices;
        bufferBytes = vertexBytes * 2 * (gViewLastIndex + 1);
        kind = alternate ? 0x54 : 0x38;
        result = effect_create(kind, group, dataSize + bufferBytes + sizeof(MeshEffect), 2, eventKey, 1);
        if (result == NULL) {
            return NULL;
        }
        memcpy(&result->params, params, sizeof(MeshEffectParams));
        result->model = header;
        {
            // RULE-EXCEPTION: integer cursor, the reference keeps vertexBytes * 2 apart from the cursor (v1 spilled at 0x50 across the calls); a u8 * cursor scores 1264 (frame 0x70)
            u32 buffer;

            for (i = 0, buffer = (u32)(result + 1); i < gViewLastIndex + 1; i++) {
                result->vertices[0][i] = (void *)buffer;
                result->vertices[1][i] = (u8 *)buffer + vertexBytes;
                memcpy((void *)buffer, header->vertices, vertexBytes);
                memcpy(result->vertices[1][i], header->vertices, vertexBytes);
                buffer += vertexBytes * 2;
            }
        }
        result->displayList = header->displayList;
        result->verticesSize = bufferBytes;
        display_list_load_textures(result->displayList, 0, 1, 0x3E, 0);
        return result;
    }
}
typedef s32 (*MeshUpdateCallback)(void);

void mesh_effect_update(void *mesh) {
    MeshEffect *object = mesh;
    u8 finished = 0;

    if ((object->params.flags & 1) != 0) {
        object->params.timer -= gFrameTicks;
        if (object->params.timer < 0) {
            finished = 1;
        }
    }
    if ((finished == 0) && (object->params.updateCallback != -1) &&
         (gMeshEffectUpdateCallbacks[object->params.updateCallback]() == 0)) {
        finished = 1;
    }
    if (finished) {
        effect_destroy(mesh);
    }
}
typedef s32 (*MeshRenderCallback)(void *, s16);

typedef struct MeshDrawCommand {
    u32 word0;
    u32 word1;
} MeshDrawCommand;

MeshDrawCommand *mesh_effect_draw(MeshDrawCommand *gdl, MeshEffect *mesh, s16 viewport) {
    if ((mesh->params.flags & 2) && !(mesh->params.viewMask & (1 << viewport))) {
        return gdl;
    }
    if (mesh->params.renderCallback != -1 &&
         gMeshEffectDrawCallbacks[mesh->params.renderCallback](mesh, viewport) == 0) {
        return gdl;
    }
    { MeshDrawCommand *command = gdl++; command->word0 = 0xDA380003; command->word1 = (u32)mesh->matrices[gFrameBufferIndex]; }
    { MeshDrawCommand *command = gdl++; command->word0 = 0xDB060004; command->word1 = (u32)mesh->vertices[gFrameBufferIndex][viewport]; }
    { MeshDrawCommand *command = gdl++; command->word0 = 0xDE000000; command->word1 = mesh->displayList; }
    return gdl;
}
void matrix_identity_fixed(void *);

s32 mesh_effect_set_identity(MeshEffect *mesh, s16 viewport) {
    matrix_identity_fixed(mesh->matrices[gFrameBufferIndex]);
    return 1;
}
void memory_set_tag(void *arg0, s32 arg1);

void mesh_effect_free_later(void *mesh) {
    memory_set_tag(((MeshEffect *)mesh)->model, 4);
    effect_free_later(mesh);
}
void mesh_effect_free(void *mesh) {
    memory_set_tag(((MeshEffect *)mesh)->model, 4);
    effect_free(mesh);
}
typedef void (*MeshFreeCallback)(void *);

void mesh_effect_call_free_later(void *mesh) {
    gMeshEffectFreeLaterCallbacks[((MeshEffect *)mesh)->params.kind](mesh);
}

void mesh_effect_call_free(void *mesh) {
    gMeshEffectFreeCallbacks[((MeshEffect *)mesh)->params.kind](mesh);
}
void swinging_lamp_mesh_event(MeshEffect *, void *, u8);
void vehicle_mesh_event(MeshEffect *, struct EffectEvent *, u8);

void mesh_effect_event(void *mesh, void *event, u8 kind) {
    switch (((MeshEffect *)mesh)->params.kind) {
    case 1:
        swinging_lamp_mesh_event(mesh, event, kind);
        return;
    case 2:
        vehicle_mesh_event(mesh, event, kind);
        return;
    }
}
s32 mesh_effect_skip_draw(s32 mesh, s32 viewport) {
    return 0;
}
void *memcpy(void *, const void *, u32);
void *mesh_effect_create(MeshEffectParams *, u8, s32, u8, s32);

typedef struct PatchMeshState {
    f32 scrollU;
    f32 scrollV;
    f32 scrollPhase;
    f32 widthPhase;
    f32 heightPhase;
} PatchMeshState;

void *patch_mesh_create(void) {
    MeshEffect *mesh;
    MeshEffectParams params;
    PatchMeshState state;

    params.updateCallback = 2;
    params.renderCallback = 5;
    params.timer = 0x12C;
    params.unk_30 = 9;
    state.scrollU = 0.0f;
    state.scrollV = 0.0f;
    state.widthPhase = 0.0f;
    state.heightPhase = 0.0f;
    state.scrollPhase = 0.0f;
    params.flags = 0;
    params.unk_34 = 0x1AE;
    params.unk_08 = 1;
    params.unk_0C = 0x220205;
    params.unk_10 = 0x40600;
    params.unk_24 = 0;
    params.unk_25 = 0;
    params.unk_14 = 1;
    params.unk_18 = 0x36;
    params.unk_1C = 0x80;
    params.unk_20 = 0x20;
    params.kind = 3;
    mesh = mesh_effect_create(&params, 1, 0x14, 0xFF, 1);
    if (mesh != NULL) {
        if (mesh->verticesSize != 0x1180) {
            effect_destroy(mesh);
        } else {
            memcpy((u8 *)(mesh + 1) + mesh->verticesSize, &state, 0x14);
        }
    }
    return mesh;
}
typedef struct { s32 first, count; } PatchMeshRange;
typedef struct { s16 x, y, z, flag, u, v; u8 color[4]; } PatchMeshVertex;
/* Centre and vertex range of each of the nine patches.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gPatchMeshCenters[9] = {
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
static const PatchMeshRange sPatchMeshRanges[9] = {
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

s32 patch_mesh_project_texture(MeshEffect *mesh, s16 viewport) {
    PatchMeshState *state;
    Vec3f *position;
    f32 width, height, wrapX, wrapY;
    s32 i, j;

    mesh_effect_set_identity(mesh, viewport);
    state = (PatchMeshState *)((u8 *)(mesh + 1) + mesh->verticesSize);
    width = sinf(state->widthPhase) * 1.21f + 2.854f;
    height = sinf(state->heightPhase) * 1.9940001f + 8.328f;
    position = camera_get_position(viewport);
    wrapX = state->scrollU - (f32)(s32)(state->scrollU * 0.0009765625f) * 1024.0f;
    wrapY = state->scrollV - (f32)(s32)(state->scrollV * 0.0009765625f) * 1024.0f;
    for (i = 0; i < 9; i++) {
        f32 dx, dz, basisX, basisZ;

        dx = gPatchMeshCenters[i].x - position->x;
        dz = gPatchMeshCenters[i].z - position->z;
        if (dx != 0.0f || dz != 0.0f) {
            f32 inverse = 1.0f / sqrtf(dx * dx + dz * dz);
            basisX = dz * inverse;
            basisZ = -dx * inverse;
        } else {
            basisX = 1.0f;
            basisZ = 0.0f;
        }
        for (j = sPatchMeshRanges[i].first; j < sPatchMeshRanges[i].first + sPatchMeshRanges[i].count; j++) {
            PatchMeshVertex *vertex;
            f32 vx, vy, vz, deltaX, deltaY, deltaZ;

            vertex = (PatchMeshVertex *)mesh->vertices[gFrameBufferIndex][viewport] + j;
            vx = vertex->x;
            vy = vertex->y;
            vz = vertex->z;
            deltaX = vx - gPatchMeshCenters[i].x;
            deltaY = vy - gPatchMeshCenters[i].y;
            deltaZ = vz - gPatchMeshCenters[i].z;
            vertex->u = (deltaX * basisX + deltaZ * basisZ) * width - wrapX;
            vertex->v = deltaY * height - wrapY;
        }
    }
    return 1;
}

/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 patch_mesh_update(MeshEffect *mesh) {
    f32 phase;
    PatchMeshState *state;

    state = (PatchMeshState *)((u8 *)mesh + mesh->verticesSize + sizeof(MeshEffect));
    state->scrollPhase = state->scrollPhase + (0.037f * gFrameTimeStep);
    phase = math_wrap_two_pi(state->scrollPhase);
    state->scrollPhase = phase;
    state->scrollU = state->scrollU + (1.9f * gFrameTimeStep);
    state->scrollV = sinf(phase) * 77.3f;
    state->widthPhase = state->widthPhase + (0.019000001f * gFrameTimeStep);
    state->heightPhase = state->heightPhase + (0.010000001f * gFrameTimeStep);
    state->widthPhase = math_wrap_two_pi(state->widthPhase);
    state->heightPhase = math_wrap_two_pi(state->heightPhase);
    if (state->scrollU > 4096.0f) {
        do {
            state->scrollU = state->scrollU - 4096.0f;
        } while (state->scrollU > 4096.0f);
    }
    if (state->scrollU < 0.0f) {
        do {
            state->scrollU = state->scrollU + 4096.0f;
        } while (state->scrollU < 0.0f);
    }
    if (state->scrollV > 4096.0f) {
        do {
            state->scrollV = state->scrollV - 4096.0f;
        } while (state->scrollV > 4096.0f);
    }
    if (state->scrollV < 0.0f) {
        do {
            state->scrollV = state->scrollV + 4096.0f;
        } while (state->scrollV < 0.0f);
    }
    return 1;
}

s32 swinging_lamp_update_mesh(MeshEffect *);
s32 swinging_lamp_update_lit_mesh(MeshEffect *);
s32 lab_mesh_update_swing(MeshEffect *);
s32 swinging_lamp_build_matrix(MeshEffect *, s32);
s32 vehicle_mesh_project_texture(MeshEffect *, s16);
s32 swinging_lamp_project_texture(MeshEffect *, s16);
s32 lab_mesh_build_matrix(MeshEffect *, s32);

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
    (MeshUpdateCallback)swinging_lamp_update_mesh,
    (MeshUpdateCallback)swinging_lamp_update_lit_mesh,
    (MeshUpdateCallback)patch_mesh_update,
    (MeshUpdateCallback)lab_mesh_update_swing,
};
s32 (*gMeshEffectDrawCallbacks[])(void *, s16) = {
    (MeshRenderCallback)mesh_effect_set_identity,
    (MeshRenderCallback)swinging_lamp_build_matrix,
    (MeshRenderCallback)mesh_effect_skip_draw,
    (MeshRenderCallback)vehicle_mesh_project_texture,
    (MeshRenderCallback)swinging_lamp_project_texture,
    (MeshRenderCallback)patch_mesh_project_texture,
    (MeshRenderCallback)lab_mesh_build_matrix,
};
void (*gMeshEffectFreeLaterCallbacks[])(void *) = {
    (MeshFreeCallback)mesh_effect_free_later,
    (MeshFreeCallback)mesh_effect_free_later,
    (MeshFreeCallback)mesh_effect_free_later,
    (MeshFreeCallback)mesh_effect_free_later,
};
void (*gMeshEffectFreeCallbacks[])(void *) = {
    (MeshFreeCallback)mesh_effect_free,
    (MeshFreeCallback)mesh_effect_free,
    (MeshFreeCallback)mesh_effect_free,
    (MeshFreeCallback)mesh_effect_free,
};
