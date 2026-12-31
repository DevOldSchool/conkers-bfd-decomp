#include "types.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/model_sway_and_beam_billboard.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_exception_entry_family.md
 */

typedef struct {
    u8 unk_0[8];
    f32 phaseX;
    f32 phaseZ;
} ModelSwayPhases;

typedef struct SwayingModelEffect {
    u8 unk_0[0x20];
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    u8 unk_2C[0x144];
    ModelSwayPhases sway;
} SwayingModelEffect;

f32 sinf(f32);
f32 math_wrap_two_pi(f32);

/* Advances two phases by the frame step, wraps them and scales their sines into rotationX and rotationZ. */
s32 model_effect_sway_rotation_xz(SwayingModelEffect *model) {
    ModelSwayPhases *sway;

    model->sway.phaseX += 0.065f * gFrameTimeStep;
    model->sway.phaseZ += 0.0484f * gFrameTimeStep;
    sway = &model->sway;
    sway->phaseX = math_wrap_two_pi(sway->phaseX);
    sway->phaseZ = math_wrap_two_pi(sway->phaseZ);
    model->rotationX = sinf(sway->phaseX) * 3.0860002f;
    model->rotationZ = sinf(sway->phaseZ) * 5.9140005f;
    return 1;
}

s32 beam_effect_update_keep_alive(s32 beam) {
    return 1;
}
void *memcpy(void *, const void *, u32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_build(void *, f32, f32, f32, f32, f32, f32, f32, f32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

/* What lies behind the beam effect that beam_effect_build_model_billboard draws. */
typedef struct ModelBillboardLink {
    u8 unk_00[0x50];
    ModelEffect *model;    // the vertices are placed by the matrix of this model
} ModelBillboardLink;

void *beam_effect_build_model_billboard(BeamEffect *beam, s16 viewIndex) {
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

    double_buffer_get(beam->vertexBuffers, viewIndex, 0x40, (void **)&vertices, &created);
    result = vertices;
    if (vertices != 0) {
        if (created != 0) {
            memcpy(beam->vertexBuffers[viewIndex], beam->templateVertices, 0x40);
            memcpy((Vtx_t *)beam->vertexBuffers[viewIndex] + 4, beam->templateVertices, 0x40);
        }
        offset = viewIndex * 4;
    } else {
        return 0;
    }
    matrix_build(transform, ((ModelBillboardLink *)(beam + 1))->model->xzScale,
                 ((ModelBillboardLink *)(beam + 1))->model->yScale,
                 ((ModelBillboardLink *)(beam + 1))->model->rotation.x,
        ((ModelBillboardLink *)(beam + 1))->model->rotation.y,
         ((ModelBillboardLink *)(beam + 1))->model->rotation.z,
         ((ModelBillboardLink *)(beam + 1))->model->position.x,
         ((ModelBillboardLink *)(beam + 1))->model->position.y,
         ((ModelBillboardLink *)(beam + 1))->model->position.z);
    matrix_transform_point(transform, beam->position.x,
        beam->position.y, beam->position.z, &x, &y, &z);
    dx = (beam->width) * *(f32 *)((u8 *)gViewYawCos + offset);
    dz = (beam->width) * *(f32 *)((u8 *)gViewYawSin + offset);
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].ob[0] = vertices[3].ob[0] = (s32)(x + dx);
    vertices[0].ob[1] = vertices[1].ob[1] = (s32)y;
    vertices[0].ob[2] = vertices[3].ob[2] = (s32)(z - dz);
    vertices[1].ob[0] = vertices[2].ob[0] = (s32)(x - dx);
    vertices[2].ob[1] = vertices[3].ob[1] = (s32)(beam->height + y);
    vertices[1].ob[2] = vertices[2].ob[2] = (s32)(z + dz);
    return result;
}
