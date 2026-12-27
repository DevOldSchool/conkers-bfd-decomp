#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FA360.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_extended.md
 */

typedef struct GameFA360Range {
    f32 low;
    f32 high;
} GameFA360Range;

typedef struct GameFA360Emitter {
    Vec3f position;
    Vec3f velocity;
    f32 drag;
    f32 gravity;
    u8 color[3];
    u8 alpha;
    s32 life;
    GameFA360Range range;
    f32 minVy;
} GameFA360Emitter;

typedef struct GameFA360Packet {
    s8 texture;
    u8 callbackSet;
    s16 modes;
    s16 timer;
    u8 pad6[2];
    s32 frame;
    s32 frameSpeed;
    u8 color[4];
    GameFA360Range range;
    Vec3f position;
    Vec3f unk_28;
    Vec3f unk_34;
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 unk_46;
    u8 unk_47;
    u8 pad48[0x10];
} GameFA360Packet;

typedef struct GameFA360DriftInit {
    Vec3f velocity;
    f32 gravity;
    f32 drag;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    u8 pad20[4];
    f32 swayAngle;
    f32 swaySpeed;
    f32 swayRadius;
    f32 phase;
    f32 phaseSpeed;
    f32 phaseScale;
    f32 minVy;
} GameFA360DriftInit;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);

void *func_150CCEB0(GameFA360Emitter *arg0, u8 arg1, u8 group) {
    BeamEffect *result;
    GameFA360Packet packet;
    GameFA360DriftInit drift;

    packet.texture = 0x57;
    packet.modes = 0x2D03;
    packet.timer = arg0->life;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color[0] = arg0->color[0];
    packet.color[1] = arg0->color[1];
    packet.color[2] = arg0->color[2];
    packet.color[3] = 0xFF;
    packet.range = arg0->range;
    packet.position = arg0->position;
    packet.unk_28.x = random_fraction() * 360.0f;
    packet.unk_28.y = random_fraction() * 360.0f;
    packet.unk_28.z = random_fraction() * 360.0f;
    packet.flags = 0xC03E1;
    packet.unk_34.x = 0.0f;
    packet.unk_34.y = 0.0f;
    packet.unk_34.z = 0.0f;
    packet.alpha = arg0->alpha;
    packet.intensity = 0xFF;
    packet.unk_46 = 0;
    packet.unk_47 = 6;
    drift.velocity = arg0->velocity;
    drift.minVy = arg0->minVy;
    drift.drag = arg0->drag;
    drift.gravity = arg0->gravity;
    drift.offsetX = (random_fraction() * 20000.0f + -10000.0f) * 0.001f;
    drift.offsetY = (random_fraction() * 20000.0f + -10000.0f) * 0.001f;
    drift.offsetZ = (random_fraction() * 20000.0f + -10000.0f) * 0.001f;
    drift.swayAngle = 0.0f;
    drift.swaySpeed = (random_fraction() * 206.0f + 58.0f) * 0.001f;
    drift.swayRadius = random_fraction() * 360.0f;
    drift.phase = 0.0f;
    drift.phaseSpeed = random_fraction() * 1210.0f * 0.0001f;
    drift.phaseScale = (random_fraction() * 12960.0f + 15241.0f) * 0.0001f;
    result = beam_effect_create((BeamEffectParams *)&packet, 0x13, 0x1E, 0, 0x11, 0, 0x40, arg1, group);
    if (result != NULL) {
        memcpy((u8 *)(result + 1), &drift, 0x40);
    }
    return result;
}
typedef struct GameFA360Drift {
    f32 vx;
    f32 vy;
    f32 vz;
    f32 gravity;
    f32 drag;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    u8 pad20[4];
    f32 swayAngle;
    f32 swaySpeed;
    f32 swayRadius;
    f32 phase;
    f32 phaseSpeed;
    f32 phaseScale;
    f32 minVy;
} GameFA360Drift;

typedef struct GameFA360Drifter {
    u8 pad0[0x34];
    f32 x;
    f32 y;
    f32 z;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 sway[3];
    u8 pad58[0xB8];
    GameFA360Drift drift;
} GameFA360Drifter;

f32 sinf(f32);

s32 func_150CD17C(GameFA360Drifter *arg0) {
    GameFA360Drift *drift;
    s32 i;
    f32 wave;
    f32 angle;
    f32 period;

    drift = &arg0->drift;
    arg0->x += drift->vx * gFrameTimeStep;
    arg0->y += drift->vy * gFrameTimeStep + 0.5f * drift->gravity * gFrameTimeStep * gFrameTimeStep;
    arg0->z += drift->vz * gFrameTimeStep;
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
        angle = drift->phaseScale * wave + 1.5707964f;
        vector_from_yaw_pitch(drift->swayRadius, angle, drift->swayAngle, arg0->sway);
        period = 6.2831855f;
        drift->swayAngle += drift->swaySpeed * gFrameTimeStep;
        drift->phase += drift->phaseSpeed * gFrameTimeStep;
        while (drift->phase > period) {
            drift->phase -= period;
        }
        while (drift->phase < 0.0f) {
            drift->phase += period;
        }
    }
    arg0->offsetX += drift->offsetX;
    arg0->offsetY += drift->offsetY;
    arg0->offsetZ += drift->offsetZ;
    return 1;
}
void *memcpy(void *, const void *, u32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(void *, f32, f32, f32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct GameFA360Billboard {
    u8 unk_0[0x2C];
    f32 width, height, x, y, z, rx, ry, rz;
    f32 offsetX, offsetY, offsetZ;
    u8 unk_58[0x68];
    u8 templateData[0x40];
    u8 *buffers[1];
    u8 unk_104[0x10];
    f32 timer;
} GameFA360Billboard;

typedef struct GameFA360Vertex {
    s16 x, y, z, flag;
    u8 other[8];
} GameFA360Vertex;

void *func_150CD59C(GameFA360Billboard *arg0, s16 arg1) {
    f32 *translation;
    GameFA360Vertex *vertices;
    void *result;
    f32 matrix[4][4];
    f32 coords[4][3];
    u8 index;

    {
        u8 fresh;

        double_buffer_get(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                memcpy(arg0->buffers[arg1], arg0->templateData, 0x40);
                memcpy(arg0->buffers[arg1] + 0x40, arg0->templateData, 0x40);
            }
        } else {
            return 0;
        }
    }
    coords[0][0] = arg0->width;
    coords[0][1] = arg0->height;
    coords[0][2] = 0.0f;
    coords[1][0] = -arg0->width;
    coords[1][1] = arg0->height;
    coords[1][2] = 0.0f;
    coords[2][0] = -arg0->width;
    coords[2][1] = -arg0->height;
    coords[2][2] = 0.0f;
    coords[3][0] = arg0->width;
    coords[3][1] = -arg0->height;
    coords[3][2] = 0.0f;
    matrix_rotate(matrix, arg0->rx, arg0->ry, arg0->rz);
    translation = matrix[3];
    translation[0] = arg0->x;
    translation[1] = arg0->y;
    translation[2] = arg0->z;
    if (arg0->timer < 0.0f) {
        translation[0] += arg0->offsetX;
        translation[1] += arg0->offsetY;
        translation[2] += arg0->offsetZ;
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
    s16 angleBase, angleRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, field24;
    f32 scaleBase, scaleRange;
    s8 colorIndex;
    u8 pad31;
    s16 lifeBase, lifeRange;
    u8 pad36[2];
    f32 field38, field3C, field40, field44, field48;
} GameFA360Particle;
typedef struct { f32 values[5]; } GameFA360Angles;

f32 random_fraction(void);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
void fading_beam_emit(GameFA360Particle *, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
/* This unit's complete .data section, 0x80088870-0x80088888 plus end-of-object
 * padding to 0x80088890. game_3BA70 and game_3D2E0 also store D_80088870.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80088870 = 0;
GameFA360Angles D_80088874 = { { 0.19999999f, 1.3f, 2.3f, 3.3999999f, 5.4f } };

void func_150CD7F8(TimedEffect *arg0) {
    f32 random;
    GameFA360Particle particle;
    GameFA360Angles angles;
    f32 *pending;
    u8 index;
    f32 angle;
    f32 yaw;
    f32 diff;

    pending = (f32 *)(arg0 + 1);
    *pending += 0.08f * gFrameTimeStep * ((f32 *)(arg0 + 1))[1];
    if (*pending > 1.0f) {
        particle.pitchBase = -23;
        particle.pitchRange = 6;
        particle.colorIndex = 0;
        particle.field24 = 0.992233f;
        particle.field48 = -10.1175995f;
        do {
            angles = D_80088874;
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
                particle.angleBase = (angle + 3.1415927f - 0.15100001f) * 40.743664f;
                particle.angleRange = 12;
                particle.lifeBase = 0x226;
                particle.lifeRange = 0;
                particle.field3C = 15.0f;
                particle.field38 = 15.0f;
                particle.field44 = 25.300001f;
                particle.field40 = 25.300001f;
                particle.speedBase = 78.6f;
                particle.speedRange = 25.2f;
                particle.scaleBase = -1.108f;
                particle.scaleRange = 0.201f;
                fading_beam_emit(&particle, arg0->unk_0C, arg0->link.group);
            }
            *pending -= 1.0f;
        } while (*pending > 1.0f);
    }
}


void func_150CDB6C(s32 arg0) {
    f32 *value;

    if ((arg0 >= 0) && (arg0 < 0x100) && (D_80088870 != 0)) {
        value = (f32 *)(D_80088870 + 0x28);
        value[1] = (f32) arg0 * 0.003921569f;
    }
}
