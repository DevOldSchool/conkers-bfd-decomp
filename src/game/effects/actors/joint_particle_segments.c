#include "types.h"
#include "game_vec.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/joint_particle_segments.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

typedef struct JointParticleVertex {
    s16 x, y, z, flag;
    u8 other[8];
} JointParticleVertex;

typedef struct ReleasedParticleMotion {
    u8 unk_0[0x30];
    Vec3f velocity;
    f32 gravity;
    f32 drag;
    f32 shrink;
    s16 fadeThreshold;
    s16 alphaPerTick;
    f32 endpointBlend;
} ReleasedParticleMotion;

typedef struct JointParticleSegment {
    u8 unk_0[0x2C];
    f32 width;
    f32 progress;
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
    u8 unk_104[0xC];
    ReleasedParticleMotion motion;
} JointParticleSegment;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *joint_particle_build_segment_vertices(JointParticleSegment *beam, s16 view) {
    JointParticleVertex *vertices;
    void *result;
    f32 progress;
    Vec3f tip;
    f32 dx, dy, dz;
    f32 vx, vy, vz;
    f32 nx, ny, nz;
    f32 lengthSquared;
    u8 fresh;
    Vec3f *eye;
    f32 scale;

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
    progress = beam->progress;
    dx = beam->end.x - beam->start.x;
    dy = beam->end.y - beam->start.y;
    dz = beam->end.z - beam->start.z;
    tip.x = beam->start.x + dx * progress;
    tip.y = beam->start.y + dy * progress;
    tip.z = beam->start.z + dz * progress;
    eye = &gCameras[view].position;
    dx = tip.x - beam->start.x;
    dy = tip.y - beam->start.y;
    dz = tip.z - beam->start.z;
    vx = beam->start.x - eye->x;
    vy = beam->start.y - eye->y;
    vz = beam->start.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = beam->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = beam->start.x + nx;
    vertices->y = beam->start.y + ny;
    vertices->z = beam->start.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = beam->start.x - nx;
    vertices->y = beam->start.y - ny;
    vertices->z = beam->start.z - nz;
    vertices->flag = 0;
    vertices++;
    dx = -dx;
    dy = -dy;
    dz = -dz;
    vx = tip.x - eye->x;
    vy = tip.y - eye->y;
    vz = tip.z - eye->z;
    nx = dy * vz - vy * dz;
    ny = dz * vx - vz * dx;
    nz = dx * vy - vx * dy;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = beam->width / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = tip.x + nx;
    vertices->y = tip.y + ny;
    vertices->z = tip.z + nz;
    vertices->flag = 0;
    vertices++;
    vertices->x = tip.x - nx;
    vertices->y = tip.y - ny;
    vertices->z = tip.z - nz;
    vertices->flag = 0;
    return result;
}

s32 joint_particle_move_and_blend_endpoints(JointParticleSegment *beam) {
    ReleasedParticleMotion *motion = &beam->motion;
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
    beam->end.x = beam->start.x + (beam->end.x - beam->start.x) * motion->endpointBlend;
    beam->end.y = beam->start.y + (beam->end.y - beam->start.y) * motion->endpointBlend;
    beam->end.z = beam->start.z + (beam->end.z - beam->start.z) * motion->endpointBlend;
    return 1;
}

s32 joint_particle_move_endpoints(BeamEffect *beam) {
    // RULE-EXCEPTION: copy, the ROM keeps &gFrameTimeStep in $v1 and loads the return value early (li $v0,1); with beam it is $v0
    BeamEffect *base = beam;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 drag;

    drag = ((ReleasedParticleMotion *)(base + 1))->drag;
    ((ReleasedParticleMotion *)(base + 1))->velocity.x = (((ReleasedParticleMotion *)(base + 1))->velocity.x * drag);
    ((ReleasedParticleMotion *)(base + 1))->velocity.y =
        (((ReleasedParticleMotion *)(base + 1))->velocity.y +
         (((ReleasedParticleMotion *)(base + 1))->gravity * gFrameTimeStep));
    ((ReleasedParticleMotion *)(base + 1))->velocity.z = (((ReleasedParticleMotion *)(base + 1))->velocity.z * drag);
    dx = ((ReleasedParticleMotion *)(base + 1))->velocity.x * gFrameTimeStep;
    dy = ((ReleasedParticleMotion *)(base + 1))->velocity.y * gFrameTimeStep;
    dz = ((ReleasedParticleMotion *)(base + 1))->velocity.z * gFrameTimeStep;
    base->position.x = base->position.x + dx;
    base->position.y = base->position.y + dy;
    base->position.z = base->position.z + dz;
    base->unk_40.x = base->unk_40.x + dx;
    base->unk_40.y = base->unk_40.y + dy;
    base->unk_40.z = base->unk_40.z + dz;
    return 1;
}
s32 joint_particle_scale_and_fade(BeamEffect *beam) {
    f32 width;
    f32 height;
    f32 shrink;

    height = beam->height;
    shrink = ((ReleasedParticleMotion *)(beam + 1))->shrink;
    width = beam->width;
    beam->height = (f32) (height - (height * shrink));
    beam->width = (f32) (width - (width * shrink));
    if (beam->timer < ((ReleasedParticleMotion *)(beam + 1))->fadeThreshold) {
        beam->alpha = (s8)(beam->timer * ((ReleasedParticleMotion *)(beam + 1))->alphaPerTick);
    }
    return 1;
}
s32 joint_particle_scale_height_and_fade(BeamEffect *beam) {
    f32 height;

    height = beam->height;
    beam->height = (height - beam->height * ((ReleasedParticleMotion *)(beam + 1))->shrink);
    if (beam->timer < ((ReleasedParticleMotion *)(beam + 1))->fadeThreshold) {
        beam->alpha = (s8)(beam->timer * ((ReleasedParticleMotion *)(beam + 1))->alphaPerTick);
    }
    return 1;
}
