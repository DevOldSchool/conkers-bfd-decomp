#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/upright_beam_motion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct UprightBeamVertex {
    s16 x, y, z, flag;
    u8 unk_8[8];
} UprightBeamVertex;

typedef struct UprightBeamQuad {
    u8 unk_0[0x2C];
    f32 width;
    f32 height;
    f32 x, y, z;
    u8 unk_40[0x80];
    u8 templateData[0x40];
    u8 *buffers[1];
} UprightBeamQuad;

void *beam_build_upright_quad(UprightBeamQuad *quad, s16 view) {
    UprightBeamVertex *vertices;
    void *result;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    double_buffer_get(quad->buffers, view, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(quad->buffers[view], quad->templateData, 0x40);
            memcpy(quad->buffers[view] + 0x40, quad->templateData, 0x40);
        }
    } else {
        return 0;
    }
    offsetZ = gViewYawSin[view] * quad->width;
    offsetX = gViewYawCos[view] * quad->width;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].x = vertices[3].x = (s32)(quad->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)quad->y;
    vertices[0].z = vertices[3].z = (s32)(quad->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(quad->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(quad->y + quad->height);
    vertices[1].z = vertices[2].z = (s32)(quad->z + offsetZ);
    return result;
}
f32 random_fraction();                                /* extern */

typedef struct BeamFlickerState {
    f32 maxWidth, minWidth, targetWidth;
    f32 splitHeight, minHeight, maxHeight, targetHeight;
    s16 widthTimer, heightTimer;
    u8 unk_20[0x14];
    f32 shrinkRate;
    f32 maxFrameSpeed, minFrameSpeed, targetFrameSpeed;
    s16 frameSpeedTimer;
    s16 fadeThreshold, alphaPerTick;
} BeamFlickerState;

typedef struct FlickeringBeam {
    u8 unk_0[0x24];
    s32 frameSpeed;
    u8 unk_28[4];
    f32 width, height;
    u8 unk_34[0xDC];
    BeamFlickerState state;
} FlickeringBeam;

s32 beam_flicker_size_and_frame_speed(FlickeringBeam *beam) {
    BeamFlickerState *state = &beam->state;

    state->heightTimer -= gFrameTicks;
    if (state->heightTimer < 0) {
        state->heightTimer = random_u32() % 6U;
        if (random_u32() & 3) {
            state->targetHeight = random_fraction() * (state->splitHeight - state->minHeight) + state->minHeight;
        } else {
            state->targetHeight = random_fraction() * (state->maxHeight - state->splitHeight) + state->splitHeight;
        }
    }
    beam->height += (state->targetHeight - beam->height) * 0.359f;
    state->widthTimer -= gFrameTicks;
    if (state->widthTimer < 0) {
        state->widthTimer = random_u32() % 17U;
        state->targetWidth = random_fraction() * (state->maxWidth - state->minWidth) + state->minWidth;
    }
    beam->width += (state->targetWidth - beam->width) * 0.186f;
    state->frameSpeedTimer -= gFrameTicks;
    if (state->frameSpeedTimer < 0) {
        state->frameSpeedTimer = random_u32() % 15U;
        state->targetFrameSpeed =
            random_fraction() * (state->maxFrameSpeed - state->minFrameSpeed) + state->minFrameSpeed;
    }
    beam->frameSpeed += (s32)((state->targetFrameSpeed - beam->frameSpeed) * 0.231f);
    return 1;
}


s32 beam_grow_to_flicker(BeamEffect *beam) {
    BeamFlickerState *state;
    s32 ready;

    ready = 1;
    state = (BeamFlickerState *)(beam + 1);
    if (!(beam->unk_74 & 2)) {
        beam->width += (state->targetWidth - beam->width) * 0.7f;
        if ((state->targetWidth * 0.95f) < beam->width) {
            beam->unk_74 |= 2;
        } else {
            ready = 0;
        }
    }
    if (!(beam->unk_74 & 8)) {
        beam->height += (state->targetHeight - beam->height) * 0.7f;
        if ((state->targetHeight * 0.95f) < beam->height) {
            beam->unk_74 |= 8;
        } else {
            ready = 0;
        }
    }
    if (ready) {
        beam_effect_set_callbacks(beam, beam->updateCallback, 4, beam->expiredCallback, beam->vertexCallback);
    }
    return 1;
}
s32 beam_shrink_and_fade(BeamEffect *beam) {
    f32 width;
    f32 height;
    f32 shrinkRate;

    height = beam->height;
    shrinkRate = ((BeamFlickerState *)(beam + 1))->shrinkRate;
    width = beam->width;
    beam->height = (f32) (height - (height * shrinkRate));
    beam->width = (f32) (width - (width * shrinkRate));
    if (beam->timer < ((BeamFlickerState *)(beam + 1))->fadeThreshold) {
        beam->alpha = (s8)(beam->timer * ((BeamFlickerState *)(beam + 1))->alphaPerTick);
    }
    return 1;
}

typedef struct {
    f32 x, y, z;
} BeamMotionPoint;

typedef struct {
    u8 unk_0[0x34];
    BeamMotionPoint position;
    BeamMotionPoint previousPosition;
    u8 unk_4C[0x130 - 0x4C];
    f32 velocity[3];
    f32 accelerationY;
    f32 damping;
} BeamPreviousPositionMotion;

s32 beam_move_save_previous(void *effect) {
    BeamPreviousPositionMotion *body = effect;
    f32 damping = body->damping;

    body->previousPosition = body->position;
    body->velocity[0] *= damping;
    body->velocity[1] += body->accelerationY * gFrameTimeStep;
    body->velocity[2] *= damping;
    body->position.x += body->velocity[0] * gFrameTimeStep;
    body->position.y += body->velocity[1] * gFrameTimeStep;
    body->position.z += body->velocity[2] * gFrameTimeStep;
    return 1;
}
typedef struct BeamSegmentMotion {
    u8 unk_0[0x30];
    Vec3f velocity;
    f32 gravity;
    f32 drag;
} BeamSegmentMotion;

typedef struct MovingBeamSegment {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[8];
    f32 blend;
    u8 unk_58[0xA8];
    BeamSegmentMotion motion;
} MovingBeamSegment;

s32 beam_move_blend_end(MovingBeamSegment *beam) {
    BeamSegmentMotion *motion = &beam->motion;
    f32 dx;
    f32 dy;
    f32 dz;

    motion->velocity.x *= motion->drag;
    motion->velocity.y += motion->gravity * gFrameTimeStep;
    motion->velocity.z *= motion->drag;
    dx = motion->velocity.x * gFrameTimeStep;
    dy = motion->velocity.y * gFrameTimeStep;
    dz = motion->velocity.z * gFrameTimeStep;
    beam->start.x += dx;
    beam->start.y += dy;
    beam->start.z += dz;
    beam->end.x += dx;
    beam->end.y += dy;
    beam->end.z += dz;
    beam->end.x = beam->start.x + (beam->end.x - beam->start.x) * beam->blend;
    beam->end.y = beam->start.y + (beam->end.y - beam->start.y) * beam->blend;
    beam->end.z = beam->start.z + (beam->end.z - beam->start.z) * beam->blend;
    return 1;
}
