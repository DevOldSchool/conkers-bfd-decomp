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

typedef struct GameDAFA0Swayer {
    u8 unk_0[0x20];
    f32 unk_20;
    f32 unk_24;
    f32 unk_28;
    u8 unk_2C[0x144];
    GameDAFA0Sway sway;
} GameDAFA0Swayer;

f32 sinf(f32);
f32 math_wrap_two_pi(f32);

/* Advances two phases by the frame step, wraps them and scales their sines into unk_20 and unk_28. */
s32 func_150AE2A0(GameDAFA0Swayer *arg0) {
    GameDAFA0Sway *sway;

    arg0->sway.phaseX += 0.065f * gFrameTimeStep;
    arg0->sway.phaseZ += 0.0484f * gFrameTimeStep;
    sway = &arg0->sway;
    sway->phaseX = math_wrap_two_pi(sway->phaseX);
    sway->phaseZ = math_wrap_two_pi(sway->phaseZ);
    arg0->unk_20 = sinf(sway->phaseX) * 3.0860002f;
    arg0->unk_28 = sinf(sway->phaseZ) * 5.9140005f;
    return 1;
}

s32 func_150AE35C(s32 arg0) {
    return 1;
}
void *memcpy(void *, const void *, u32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_build(void *, f32, f32, f32, f32, f32, f32, f32, f32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

/* What lies behind the beam effect that func_150AE36C draws. */
typedef struct GameAE36CPayload {
    u8 unk_00[0x50];
    ModelEffect *unk_50;    // the vertices are placed by the matrix of this model
} GameAE36CPayload;

void *func_150AE36C(BeamEffect *arg0, s16 arg1) {
    Vtx_t *vertices;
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

    double_buffer_get(arg0->vertexBuffers, arg1, 0x40, (void **)&vertices, &created);
    result = vertices;
    if (vertices != 0) {
        if (created != 0) {
            memcpy(arg0->vertexBuffers[arg1], arg0->templateVertices, 0x40);
            memcpy((Vtx_t *)arg0->vertexBuffers[arg1] + 4, arg0->templateVertices, 0x40);
        }
        offset = arg1 * 4;
    } else {
        return 0;
    }
    matrix_build(transform, ((GameAE36CPayload *)(arg0 + 1))->unk_50->xzScale,
                 ((GameAE36CPayload *)(arg0 + 1))->unk_50->yScale,
                 ((GameAE36CPayload *)(arg0 + 1))->unk_50->rotation.x,
        ((GameAE36CPayload *)(arg0 + 1))->unk_50->rotation.y, ((GameAE36CPayload *)(arg0 + 1))->unk_50->rotation.z, ((GameAE36CPayload *)(arg0 + 1))->unk_50->position.x, ((GameAE36CPayload *)(arg0 + 1))->unk_50->position.y, ((GameAE36CPayload *)(arg0 + 1))->unk_50->position.z);
    matrix_transform_point(transform, arg0->position.x,
        arg0->position.y, arg0->position.z, &x, &y, &z);
    dx = (arg0->width) * *(f32 *)((u8 *)gViewYawCos + offset);
    dz = (arg0->width) * *(f32 *)((u8 *)gViewYawSin + offset);
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].ob[0] = vertices[3].ob[0] = (s32)(x + dx);
    vertices[0].ob[1] = vertices[1].ob[1] = (s32)y;
    vertices[0].ob[2] = vertices[3].ob[2] = (s32)(z - dz);
    vertices[1].ob[0] = vertices[2].ob[0] = (s32)(x - dx);
    vertices[2].ob[1] = vertices[3].ob[1] = (s32)(arg0->height + y);
    vertices[1].ob[2] = vertices[2].ob[2] = (s32)(z + dz);
    return result;
}
