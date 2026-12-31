#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/fading_beam_and_arena_particles.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct FadingBeamSize {
    f32 width;
    f32 height;
} FadingBeamSize;

typedef struct FadingBeamParams {
    Vec3f position;
    Vec3f velocity;
    f32 drag;
    f32 gravity;
    u8 color[3];
    u8 alpha;
    s32 life;
    FadingBeamSize size;
    f32 minVy;
} FadingBeamParams;

typedef struct FadingBeamInit {
    s8 texture;
    u8 callbackSet;
    s16 modes;
    s16 timer;
    u8 unk_6[2];
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    FadingBeamSize size;
    Vec3f position;
    Vec3f rotation;
    Vec3f sway;
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 unk_46;
    u8 unk_47;
    u8 unk_48[0x10];
} FadingBeamInit;

typedef struct FadingBeamMotionInit {
    Vec3f velocity;
    f32 gravity;
    f32 drag;
    f32 spinX;
    f32 spinY;
    f32 spinZ;
    u8 unk_20[4];
    f32 swayDistance;
    f32 swayGrowth;
    f32 swayYaw;
    f32 phase;
    f32 phaseSpeed;
    f32 phaseScale;
    f32 minVy;
} FadingBeamMotionInit;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);

void *fading_beam_create(FadingBeamParams *params, u8 eventKey, u8 group) {
    BeamEffect *result;
    FadingBeamInit packet;
    FadingBeamMotionInit drift;

    packet.texture = 0x57;
    packet.modes = 0x2D03;
    packet.timer = params->life;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color[0] = params->color[0];
    packet.color[1] = params->color[1];
    packet.color[2] = params->color[2];
    packet.color[3] = 0xFF;
    packet.size = params->size;
    packet.position = params->position;
    packet.rotation.x = random_fraction() * 360.0f;
    packet.rotation.y = random_fraction() * 360.0f;
    packet.rotation.z = random_fraction() * 360.0f;
    packet.flags = 0xC03E1;
    packet.sway.x = 0.0f;
    packet.sway.y = 0.0f;
    packet.sway.z = 0.0f;
    packet.alpha = params->alpha;
    packet.intensity = 0xFF;
    packet.unk_46 = 0;
    packet.unk_47 = 6;
    drift.velocity = params->velocity;
    drift.minVy = params->minVy;
    drift.drag = params->drag;
    drift.gravity = params->gravity;
    drift.spinX = (random_fraction() * 20000.0f + -10000.0f) * 0.001f;
    drift.spinY = (random_fraction() * 20000.0f + -10000.0f) * 0.001f;
    drift.spinZ = (random_fraction() * 20000.0f + -10000.0f) * 0.001f;
    drift.swayDistance = 0.0f;
    drift.swayGrowth = (random_fraction() * 206.0f + 58.0f) * 0.001f;
    drift.swayYaw = random_fraction() * 360.0f;
    drift.phase = 0.0f;
    drift.phaseSpeed = random_fraction() * 1210.0f * 0.0001f;
    drift.phaseScale = (random_fraction() * 12960.0f + 15241.0f) * 0.0001f;
    result = beam_effect_create((BeamEffectParams *)&packet, 0x13, 0x1E, 0, 0x11, 0, 0x40, eventKey, group);
    if (result != NULL) {
        memcpy((u8 *)(result + 1), &drift, 0x40);
    }
    return result;
}
typedef struct FadingBeamMotion {
    f32 vx;
    f32 vy;
    f32 vz;
    f32 gravity;
    f32 drag;
    f32 spinX;
    f32 spinY;
    f32 spinZ;
    u8 unk_20[4];
    f32 swayDistance;
    f32 swayGrowth;
    f32 swayYaw;
    f32 phase;
    f32 phaseSpeed;
    f32 phaseScale;
    f32 minVy;
} FadingBeamMotion;

typedef struct DriftingBeam {
    u8 unk_0[0x34];
    f32 x;
    f32 y;
    f32 z;
    f32 rx;
    f32 ry;
    f32 rz;
    f32 sway[3];
    u8 unk_58[0xB8];
    FadingBeamMotion drift;
} DriftingBeam;

f32 sinf(f32);

s32 fading_beam_update(DriftingBeam *beam) {
    FadingBeamMotion *drift;
    s32 i;
    f32 wave;
    f32 pitch;
    f32 period;

    drift = &beam->drift;
    beam->x += drift->vx * gFrameTimeStep;
    beam->y += drift->vy * gFrameTimeStep + 0.5f * drift->gravity * gFrameTimeStep * gFrameTimeStep;
    beam->z += drift->vz * gFrameTimeStep;
    drift->vy += drift->gravity * gFrameTimeStep;
    for (i = gFrameTicks; i != 0; i--) {
        drift->vx *= drift->drag;
        drift->vz *= drift->drag;
    }
    if (drift->vy > 0.0f) {
        for (i = gFrameTicks; i != 0; i--) {
            drift->vy *= drift->drag;
        }
    }
    if (drift->vy < drift->minVy) {
        drift->vy = drift->minVy;
    }
    if (drift->vy < 0.0f) {
        wave = sinf(drift->phase);
        pitch = drift->phaseScale * wave + 1.5707964f;
        vector_from_yaw_pitch(drift->swayYaw, pitch, drift->swayDistance, beam->sway);
        period = 6.2831855f;
        drift->swayDistance += drift->swayGrowth * gFrameTimeStep;
        drift->phase += drift->phaseSpeed * gFrameTimeStep;
        while (drift->phase > period) {
            drift->phase -= period;
        }
        while (drift->phase < 0.0f) {
            drift->phase += period;
        }
    }
    beam->rx += drift->spinX;
    beam->ry += drift->spinY;
    beam->rz += drift->spinZ;
    return 1;
}
void *memcpy(void *, const void *, u32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(void *, f32, f32, f32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct FadingBeamVertexSource {
    u8 unk_0[0x2C];
    f32 width, height, x, y, z, rx, ry, rz;
    f32 swayX, swayY, swayZ;
    u8 unk_58[0x68];
    u8 templateData[0x40];
    u8 *buffers[1];
    u8 unk_104[0x10];
    f32 velocityY;
} FadingBeamVertexSource;

typedef struct FadingBeamVertex {
    s16 x, y, z, flag;
    u8 other[8];
} FadingBeamVertex;

void *fading_beam_build_vertices(FadingBeamVertexSource *source, s16 view) {
    f32 *translation;
    FadingBeamVertex *vertices;
    void *result;
    f32 matrix[4][4];
    f32 coords[4][3];
    u8 index;

    {
        u8 fresh;

        double_buffer_get(source->buffers, view, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                memcpy(source->buffers[view], source->templateData, 0x40);
                memcpy(source->buffers[view] + 0x40, source->templateData, 0x40);
            }
        } else {
            return 0;
        }
    }
    coords[0][0] = source->width;
    coords[0][1] = source->height;
    coords[0][2] = 0.0f;
    coords[1][0] = -source->width;
    coords[1][1] = source->height;
    coords[1][2] = 0.0f;
    coords[2][0] = -source->width;
    coords[2][1] = -source->height;
    coords[2][2] = 0.0f;
    coords[3][0] = source->width;
    coords[3][1] = -source->height;
    coords[3][2] = 0.0f;
    matrix_rotate(matrix, source->rx, source->ry, source->rz);
    translation = matrix[3];
    translation[0] = source->x;
    translation[1] = source->y;
    translation[2] = source->z;
    if (source->velocityY < 0.0f) {
        translation[0] += source->swayX;
        translation[1] += source->swayY;
        translation[2] += source->swayZ;
    }
    for (index = 0; index < 4; index++) {
        f32 *point = coords[index];

        matrix_transform_point(matrix, point[0], point[1], 0.0f, &point[0], &point[1], &point[2]);
        vertices->x = (s32)point[0];
        vertices->y = (s32)point[1];
        vertices->z = (s32)point[2];
        vertices->flag = 0;
        vertices++;
    }
    return result;
}
typedef struct {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, drag;
    f32 gravityBase, gravityRange;
    s8 colorIndex;
    u8 unk_31;
    s16 lifeBase, lifeRange;
    u8 unk_36[2];
    f32 widthBase, heightBase, widthRange, heightRange, minVy;
} DinoArenaBurst;
typedef struct { f32 values[5]; } DinoArenaParticleAngles;

f32 random_fraction(void);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
void fading_beam_emit(DinoArenaBurst *, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
/* This unit's complete .data section, 0x80088870-0x80088888 plus end-of-object
 * padding to 0x80088890. level_effect_defaults and level_init_dino_arena also store gDinoArenaParticleTimer.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gDinoArenaParticleTimer = 0;
DinoArenaParticleAngles gDinoArenaParticleAngles = { { 0.19999999f, 1.3f, 2.3f, 3.3999999f, 5.4f } };

void dino_arena_emit_particles(TimedEffect *timer) {
    f32 random;
    DinoArenaBurst particle;
    DinoArenaParticleAngles angles;
    f32 *pending;
    u8 index;
    f32 angle;
    f32 yaw;
    f32 diff;

    pending = (f32 *)(timer + 1);
    *pending += 0.08f * gFrameTimeStep * ((f32 *)(timer + 1))[1];
    if (*pending > 1.0f) {
        particle.pitchBase = -23;
        particle.pitchRange = 6;
        particle.colorIndex = 0;
        particle.drag = 0.992233f;
        particle.minVy = -10.1175995f;
        do {
            angles = gDinoArenaParticleAngles;
            index = random_u32() % 5U;
            angle = random_fraction() * 0.59999996f;
            angle += angles.values[index];
            yaw = gCameras[gViewCurrent].viewYaw - 180.0f;
            while (yaw > 360.0f) {
                yaw -= 360.0f;
            }
            while (yaw < 0.0f) {
                yaw += 360.0f;
            }
            yaw *= 0.017453292f;
            diff = angle - yaw;
            if (fabsf(diff) < 0.39269912f) {
                random = random_fraction();
                particle.position.y = 1613.5835f * random + 2411.0085f + 500.0f;
                math_polar_to_xz(angle, random * (10426.68 - 8400.0) + 8400.0,
                              &particle.position.x, &particle.position.z);
                particle.countBase = 15;
                particle.countRange = 20;
                particle.yawBase = (angle + 3.1415927f - 0.15100001f) * 40.743664f;
                particle.yawRange = 12;
                particle.lifeBase = 0x226;
                particle.lifeRange = 0;
                particle.heightBase = 15.0f;
                particle.widthBase = 15.0f;
                particle.heightRange = 25.300001f;
                particle.widthRange = 25.300001f;
                particle.speedBase = 78.6f;
                particle.speedRange = 25.2f;
                particle.gravityBase = -1.108f;
                particle.gravityRange = 0.201f;
                fading_beam_emit(&particle, timer->eventKey, timer->link.group);
            }
            *pending -= 1.0f;
        } while (*pending > 1.0f);
    }
}


void dino_arena_set_particle_rate(s32 rate) {
    f32 *emission;

    if ((rate >= 0) && (rate < 0x100) && (gDinoArenaParticleTimer != 0)) {
        emission = (f32 *)(gDinoArenaParticleTimer + 0x28);
        emission[1] = (f32) rate * 0.003921569f;
    }
}
