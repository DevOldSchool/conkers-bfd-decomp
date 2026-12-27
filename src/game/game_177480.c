#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_177480.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct Game177480Vertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game177480Vertex;

typedef struct Game177480Owner {
    u8 pad0[0x2C];
    f32 scale;
    f32 height;
    f32 x, y, z;
    u8 pad40[0x80];
    u8 templateData[0x40];
    u8 *buffers[1];
} Game177480Owner;

void *func_15149FD0(Game177480Owner *arg0, s16 arg1) {
    Game177480Vertex *vertices;
    void *result;
    f32 offsetZ;
    f32 offsetX;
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
    offsetZ = gViewYawSin[arg1] * arg0->scale;
    offsetX = gViewYawCos[arg1] * arg0->scale;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].x = vertices[3].x = (s32)(arg0->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)arg0->y;
    vertices[0].z = vertices[3].z = (s32)(arg0->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(arg0->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(arg0->y + arg0->height);
    vertices[1].z = vertices[2].z = (s32)(arg0->z + offsetZ);
    return result;
}
f32 random_fraction();                                /* extern */

typedef struct Game177480Interpolation {
    f32 high0, low0, target0;
    f32 split1, low1, high1, target1;
    s16 timer0, timer1;
    u8 pad20[0x14];
    f32 unk_34;
    f32 high2, low2, target2;
    s16 timer2;
    s16 unk_46, unk_48;
} Game177480Interpolation;

typedef struct Game177480InterpolationOwner {
    u8 pad0[0x24];
    s32 integer;
    u8 pad28[4];
    f32 scale, height;
    u8 pad34[0xDC];
    Game177480Interpolation state;
} Game177480InterpolationOwner;

s32 func_1514A19C(Game177480InterpolationOwner *arg0) {
    Game177480Interpolation *state = &arg0->state;

    state->timer1 -= gFrameTicks;
    if (state->timer1 < 0) {
        state->timer1 = random_u32() % 6U;
        if (random_u32() & 3) {
            state->target1 = random_fraction() * (state->split1 - state->low1) + state->low1;
        } else {
            state->target1 = random_fraction() * (state->high1 - state->split1) + state->split1;
        }
    }
    arg0->height += (state->target1 - arg0->height) * 0.359f;
    state->timer0 -= gFrameTicks;
    if (state->timer0 < 0) {
        state->timer0 = random_u32() % 17U;
        state->target0 = random_fraction() * (state->high0 - state->low0) + state->low0;
    }
    arg0->scale += (state->target0 - arg0->scale) * 0.186f;
    state->timer2 -= gFrameTicks;
    if (state->timer2 < 0) {
        state->timer2 = random_u32() % 15U;
        state->target2 = random_fraction() * (state->high2 - state->low2) + state->low2;
    }
    arg0->integer += (s32)((state->target2 - arg0->integer) * 0.231f);
    return 1;
}


s32 func_1514A380(BeamEffect *arg0) {
    Game177480Interpolation *ext;
    s32 ok;

    ok = 1;
    ext = (Game177480Interpolation *)(arg0 + 1);
    if (!(arg0->unk_74 & 2)) {
        arg0->width += (ext->target0 - arg0->width) * 0.7f;
        if ((ext->target0 * 0.95f) < arg0->width) {
            arg0->unk_74 |= 2;
        } else {
            ok = 0;
        }
    }
    if (!(arg0->unk_74 & 8)) {
        arg0->height += (ext->target1 - arg0->height) * 0.7f;
        if ((ext->target1 * 0.95f) < arg0->height) {
            arg0->unk_74 |= 8;
        } else {
            ok = 0;
        }
    }
    if (ok) {
        beam_effect_set_callbacks(arg0, arg0->updateCallback, 4, arg0->expiredCallback, arg0->vertexCallback);
    }
    return 1;
}
s32 func_1514A498(BeamEffect *arg0) {
    f32 width;
    f32 height;
    f32 temp_fv1;

    height = arg0->height;
    temp_fv1 = ((Game177480Interpolation *)(arg0 + 1))->unk_34;
    width = arg0->width;
    arg0->height = (f32) (height - (height * temp_fv1));
    arg0->width = (f32) (width - (width * temp_fv1));
    if (arg0->timer < ((Game177480Interpolation *)(arg0 + 1))->unk_46) {
        arg0->alpha = (s8)(arg0->timer * ((Game177480Interpolation *)(arg0 + 1))->unk_48);
    }
    return 1;
}

typedef struct {
    f32 x, y, z;
} Vec3_1514A4EC;

typedef struct {
    u8 pad0[0x34];
    Vec3_1514A4EC pos;
    Vec3_1514A4EC prevPos;
    u8 pad4C[0x130 - 0x4C];
    f32 vel[3];
    f32 accel;
    f32 damping;
} Body_1514A4EC;

s32 func_1514A4EC(void *arg0) {
    Body_1514A4EC *body = arg0;
    f32 damping = body->damping;

    body->prevPos = body->pos;
    body->vel[0] *= damping;
    body->vel[1] += body->accel * gFrameTimeStep;
    body->vel[2] *= damping;
    body->pos.x += body->vel[0] * gFrameTimeStep;
    body->pos.y += body->vel[1] * gFrameTimeStep;
    body->pos.z += body->vel[2] * gFrameTimeStep;
    return 1;
}
typedef struct Game177480Motion {
    u8 unknown0[0x30];
    Vec3f velocity;
    f32 gravity;
    f32 drag;
} Game177480Motion;

typedef struct Game177480Beam {
    u8 unknown0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unknown4C[8];
    f32 blend;
    u8 unknown58[0xA8];
    Game177480Motion motion;
} Game177480Beam;

s32 func_1514A594(Game177480Beam *arg0) {
    Game177480Motion *motion = &arg0->motion;
    f32 dx;
    f32 dy;
    f32 dz;

    motion->velocity.x *= motion->drag;
    motion->velocity.y += motion->gravity * gFrameTimeStep;
    motion->velocity.z *= motion->drag;
    dx = motion->velocity.x * gFrameTimeStep;
    dy = motion->velocity.y * gFrameTimeStep;
    dz = motion->velocity.z * gFrameTimeStep;
    arg0->start.x += dx;
    arg0->start.y += dy;
    arg0->start.z += dz;
    arg0->end.x += dx;
    arg0->end.y += dy;
    arg0->end.z += dz;
    arg0->end.x = arg0->start.x + (arg0->end.x - arg0->start.x) * arg0->blend;
    arg0->end.y = arg0->start.y + (arg0->end.y - arg0->start.y) * arg0->blend;
    arg0->end.z = arg0->start.z + (arg0->end.z - arg0->start.z) * arg0->blend;
    return 1;
}
