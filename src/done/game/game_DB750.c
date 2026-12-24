#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DB750.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_exception_entry_family.md
 */

typedef struct {
    u8 unk_0[8];
    f32 phaseX;
    f32 phaseZ;
} GameDAFA0Sway;

typedef struct {
    u8 unk_0[0x20];
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    u8 unk_2C[0x144];
    GameDAFA0Sway sway;
} GameDAFA0Swayer;

f32 func_15047D60(f32);
f32 func_15144B68(f32);

/* Advances two phases by the frame step, wraps them and scales their sines into unk_20 and unk_28. */
s32 func_150AE2A0(GameDAFA0Swayer *arg0) {
    GameDAFA0Sway *sway;

    arg0->sway.phaseX += 0.065f * D_800BE9A4;
    arg0->sway.phaseZ += 0.0484f * D_800BE9A4;
    sway = &arg0->sway;
    sway->phaseX = func_15144B68(sway->phaseX);
    sway->phaseZ = func_15144B68(sway->phaseZ);
    arg0->unk_20 = func_15047D60(sway->phaseX) * 3.0860002f;
    arg0->unk_28 = func_15047D60(sway->phaseZ) * 5.9140005f;
    return 1;
}

s32 func_150AE35C(s32 arg0) {
    return 1;
}
typedef struct {
    s16 position[3];
    u16 flag;
    s16 s, t;
    u8 color[4];
} GameAE36CVertex;

void *func_10022EC0(void *, const void *, u32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_15142914(void *, f32, f32, f32, f32, f32, f32, f32, f32);
void func_151D5D60(void *, s16, s32, void **, u8 *);

/* What lies behind the beam effect that func_150AE36C draws. */
typedef struct GameAE36CPayload {
    u8 unk_00[0x50];
    ModelEffect *unk_50;    // the vertices are placed by the matrix of this model
} GameAE36CPayload;

void *func_150AE36C(BeamEffect *arg0, s16 arg1) {
    GameAE36CVertex *vertices;
    void *result;
    f32 dx;
    f32 dz;
    f32 z;
    f32 y;
    f32 x;
    f32 unused;
    s32 offset;
    f32 transform[4][4];
    u8 created;

    func_151D5D60(arg0->vertexBuffers, arg1, 0x40, (void **)&vertices, &created);
    result = vertices;
    if (vertices != 0) {
        if (created != 0) {
            func_10022EC0(arg0->vertexBuffers[arg1], arg0->templateVertices, 0x40);
            func_10022EC0((GameAE36CVertex *)arg0->vertexBuffers[arg1] + 4, arg0->templateVertices, 0x40);
        }
        offset = arg1 * 4;
    } else {
        return 0;
    }
    func_15142914(transform, ((GameAE36CPayload *)(arg0 + 1))->unk_50->unk_18, ((GameAE36CPayload *)(arg0 + 1))->unk_50->unk_1C, ((GameAE36CPayload *)(arg0 + 1))->unk_50->rotation.x,
        ((GameAE36CPayload *)(arg0 + 1))->unk_50->rotation.y, ((GameAE36CPayload *)(arg0 + 1))->unk_50->rotation.z, ((GameAE36CPayload *)(arg0 + 1))->unk_50->position.x, ((GameAE36CPayload *)(arg0 + 1))->unk_50->position.y, ((GameAE36CPayload *)(arg0 + 1))->unk_50->position.z);
    func_150A7960(transform, arg0->position.x,
        arg0->position.y, arg0->position.z, &x, &y, &z);
    dx = (arg0->width) * *(f32 *)((u8 *)D_800DD1E8 + offset);
    dz = (arg0->width) * *(f32 *)((u8 *)D_800DD1D8 + offset);
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].position[0] = vertices[3].position[0] = (s32)(x + dx);
    vertices[0].position[1] = vertices[1].position[1] = (s32)y;
    vertices[0].position[2] = vertices[3].position[2] = (s32)(z - dz);
    vertices[1].position[0] = vertices[2].position[0] = (s32)(x - dx);
    vertices[2].position[1] = vertices[3].position[1] = (s32)(arg0->height + y);
    vertices[1].position[2] = vertices[2].position[2] = (s32)(z + dz);
    return result;
}
