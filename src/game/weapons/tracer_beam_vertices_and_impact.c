#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/tracer_beam_vertices_and_impact.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

typedef struct TracerBeamImpactState {
    u8 flags;
    u8 unk_1[3];
    f32 target[3];
    u8 unk_10[4];
    u8 triangleData[0x14];
    f32 initialSign;
    s8 callback;
} TracerBeamImpactState;

typedef struct TracerBeamMotion {
    u8 unk_0[0x34];
    f32 position[3];
    f32 direction[3];
    u8 unk_4C[4];
    f32 speedScale;
    u8 unk_54[0xBC];
    TracerBeamImpactState state;
} TracerBeamMotion;

f32 vec3f_dot(void *, void *);

s8 tracer_beam_update(TracerBeamMotion *beam) {
    s8 keep;

    keep = 1;
    {
        TracerBeamImpactState *state = &beam->state;
        f32 sign;
        f32 delta[3];

        if (state->flags & 1) {
            delta[0] = state->target[0] - beam->position[0];
            delta[1] = state->target[1] - beam->position[1];
            delta[2] = state->target[2] - beam->position[2];
            sign = (vec3f_dot(delta, state->target) < 0.0f) ? -1.0f : 1.0f;
            if (sign != state->initialSign) {
                keep = (state->callback != -1) ? gTracerImpactCallbacks[state->callback](beam) : 0;
            }
        }
    }
    {
        f32 stepX = beam->direction[0] * beam->speedScale;
        f32 stepY = beam->direction[1] * beam->speedScale;
        f32 stepZ = beam->direction[2] * beam->speedScale;

        beam->position[0] += stepX * gFrameTimeStep;
        beam->position[1] += stepY * gFrameTimeStep;
        beam->position[2] += stepZ * gFrameTimeStep;
    }
    return keep;
}
typedef struct TracerStripVertex {
    s16 x, y, z, flag;
    u8 unk_8[7];
    u8 alpha;
} TracerStripVertex;

typedef struct TracerBeamStrip {
    u8 unk_0[0x2C];
    f32 halfWidth;
    f32 length;
    Vec3f position;
    Vec3f direction;
    u8 unk_4C[0x10];
    u8 alpha;
    u8 unk_5D[0x63];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
} TracerBeamStrip;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *tracer_beam_build_vertices(TracerBeamStrip *beam, s16 view) {
    Vec3f start;
    Vec3f end;
    f32 dx, dy, dz;
    f32 midX, midY, midZ;
    f32 viewX, viewY, viewZ;
    f32 sideX, sideY, sideZ;
    f32 lengthSquared;
    f32 scale;
    Vec3f *eye;
    TracerStripVertex *vertices;
    void *result;
    u8 fresh;
    f32 length;

    double_buffer_get(beam->buffers, view, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(beam->buffers[view], beam->vertexTemplate, 0x40);
            memcpy(beam->buffers[view] + 0x40, beam->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    eye = &gCameras[view].position;
    length = beam->length;
    start = beam->position;
    end.x = beam->position.x - beam->direction.x * length;
    end.y = beam->position.y - beam->direction.y * length;
    end.z = beam->position.z - beam->direction.z * length;
    dx = end.x - start.x;
    dy = end.y - start.y;
    dz = end.z - start.z;
    midX = dx * 0.5f + start.x;
    midY = dy * 0.5f + start.y;
    midZ = dz * 0.5f + start.z;
    viewX = midX - eye->x;
    viewY = midY - eye->y;
    viewZ = midZ - eye->z;
    sideX = dy * viewZ - viewY * dz;
    sideY = dz * viewX - viewZ * dx;
    sideZ = dx * viewY - viewX * dy;
    lengthSquared = sideX * sideX + sideY * sideY + sideZ * sideZ;
    if (lengthSquared == 0.0f) {
        sideX = 0.0f;
        sideY = 0.0f;
        sideZ = 0.0f;
    } else {
        scale = beam->halfWidth / sqrtf(lengthSquared);
        // RULE-EXCEPTION: in-place update, sideX/Y/Z hold the cross product and then the scaled offset (0x150E65BC mul.s $fa0,$ft1,$fv1 scales into the offset register the zero path also sets); separate offset locals score 385 with a 0xa8 frame, reusing view or dx/dy/dz instead scores 2058 / 3946
        sideX *= scale;
        sideY *= scale;
        sideZ *= scale;
    }
    vertices->x = start.x - sideX;
    vertices->y = start.y - sideY;
    vertices->z = start.z - sideZ;
    vertices->alpha = beam->alpha;
    vertices->flag = 0;
    vertices++;
    vertices->x = end.x - sideX;
    vertices->y = end.y - sideY;
    vertices->z = end.z - sideZ;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->x = end.x + sideX;
    vertices->y = end.y + sideY;
    vertices->z = end.z + sideZ;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->x = start.x + sideX;
    vertices->y = start.y + sideY;
    vertices->z = start.z + sideZ;
    vertices->alpha = beam->alpha;
    vertices->flag = 0;
    return result;
}
s32 tracer_beam_fade(BeamEffect *beam) {
    s16 timer;
    s32 alphaLimit;

    timer = beam->timer;
    if (timer < 8) {
        alphaLimit = timer << 5;
        if (alphaLimit < (s32)beam->alpha) {
            beam->alpha = (u8) alphaLimit;
        }
    }
    return 1;
}

typedef struct TracerMarkDescriptor {
    QuadEffectParams params;
    u8 unk_28[8];
} TracerMarkDescriptor;

s32 tracer_beam_create_impact_mark(BeamEffect *beam) {
    TracerMarkDescriptor descriptor;
    TracerBeamImpactState *impact;

    descriptor.params.texture = 0x3A;
    descriptor.params.flags = 1;
    descriptor.params.timer = 0x64;
    descriptor.params.frame = 0;
    descriptor.params.frameSpeed = 0;
    descriptor.params.alpha = 0xFF;
    descriptor.params.intensity = 0xFF;
    descriptor.params.red = 0;
    descriptor.params.green = 0;
    descriptor.params.blue = 0;
    descriptor.params.colorAlpha = 0xFF;
    descriptor.params.unk_18 = 0x130001;
    impact = (TracerBeamImpactState *)(beam + 1);
    quad_effect_create_on_triangle(&descriptor.params, 0, 0, (s32)impact->triangleData,
                  impact->target[0], impact->target[1],
                  impact->target[2], 50.0f, 50.0f,
                  random_u32() & 0xFF, 0, 0, beam->eventKey, beam->link.group);
    return 0;
}

/*
 * This unit's complete .data section, 0x80088A10-0x80088A14 plus end-of-object padding to 0x80088A20.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gTracerImpactCallbacks[])(void *) = { (s32 (*)(void *))tracer_beam_create_impact_mark };
