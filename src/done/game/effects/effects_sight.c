#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/effects_sight.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_sight.md
 */

typedef struct SightTwinColor {
    f32 r;
    f32 g;
    f32 b;
    f32 a;
} SightTwinColor;

/* The two sounds of the actor a beam hits, picked by SightBeamState.field94 (func_151C899C).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800AAC30[2] = { 23, 24 };

/* A second run, after the unit's first literals in the ROM: the parameters of the five sight
 * overlays that func_151C9F38 builds. One colour for all, then per sight two colours, depth, size
 * and position, and two tables with one value for each display state (the second column when
 * D_80082FA0 == 1); D_800AAD94 holds the reciprocals of the magnitudes in D_800AAD6C.
 * func_151CB5FC reads row 3 and func_151CCF08 row 4 of the last two tables.
 */
const SightTwinColor D_800AAC80 = { 255.0f, 0.0f, 0.0f, 255.0f };
const SightTwinColor D_800AAC90[5] = {
    { 0.0f, 255.0f, 0.0f, 130.0f },
    { 0.0f, 255.0f, 0.0f, 130.0f },
    { 0.0f, 255.0f, 0.0f, 130.0f },
    { 255.0f, 255.0f, 0.0f, 90.0f },
    { 0.0f, 0.0f, 180.0f, 90.0f },
};
const SightTwinColor D_800AACE0[5] = {
    { 0.0f, 255.0f, 0.0f, 65.0f },
    { 0.0f, 255.0f, 0.0f, 65.0f },
    { 0.0f, 255.0f, 0.0f, 65.0f },
    { 255.0f, 0.0f, 0.0f, 65.0f },
    { 0.0f, 0.0f, 180.0f, 65.0f },
};
const f32 D_800AAD30[5] = { 2.0f, 2.0f, 2.0f, 1.0f, 1.0f };
const f32 D_800AAD44[5] = { 60.0f, 60.0f, 60.0f, 30.0f, 30.0f };
const f32 D_800AAD58[5] = { -90.0f, -90.0f, -90.0f, 37.0f, 37.0f };
const f32 D_800AAD6C[5][2] = {
    { -50.0f, -62.0f },
    { -38.0f, -46.5f },
    { -38.0f, -46.0f },
    { -25.0f, -31.0f },
    { -25.0f, -31.0f },
};
const f32 D_800AAD94[5][2] = {
    { 0.02f, 0.016129032f },
    { 0.02631579f, 0.021505376f },
    { 0.02631579f, 0.02173913f },
    { 0.04f, 0.032258064f },
    { 0.04f, 0.032258064f },
};

void func_150A8050(void *, f32, f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
typedef struct Sight8FCCVector { s32 words[3]; } Sight8FCCVector;
typedef struct Sight8FCCDescriptor {
    u8 texture, callbackSet;
    u16 modes;
    s16 lifetime;
    u8 pad6[2];
    s32 frame, frameSpeed;
    u8 colors[4];
    f32 width, height;
    Sight8FCCVector position, direction;
    f32 scales[3];
    u32 flags;
    u8 channels[4];
    s32 visibility;
    u8 pad4C[0xC];
} Sight8FCCDescriptor;
typedef struct SightBeamState {
    f32 field00;            // x of the point, centre + sine * radius
    f32 field04;
    f32 field08;            // centre
    f32 field0C;
    f32 field10;            // radius
    f32 field14;
    f32 field18;            // angle
    f32 field1C;
    f32 field20;            // speed of the angle
    f32 field24;
    struct178 *target;
    LightEffect *light;
    u8 unk_30[4];
    FlareBeamEffect *field34;  // made by func_151C8FCC
    FlareBeamEffect *field38;
    ModelEffect *effects0[3];
    ModelEffect *effects1[3];
    f32 field54;            // field58 changes each time this passes 1
    u8 field58;             // which of the two models of each end shows
    ParticleTriangle triangle0;
    ParticleTriangle triangle1;
    s16 field7E;            // part of the period that the beam is on
    s16 field80;
    s16 field82;
    s16 field84;
    u8 flags;
    struct178 *owner;
    SpatialNode *area0;
    SpatialNode *area1;
    u8 field94;
    f32 field98;            // angle of the alpha
    f32 field9C;
} SightBeamState;

typedef struct SightBeamEffect {
    u8 unk_0[0x110];
    SightBeamState beam;
} SightBeamEffect;

SightBeamEffect *func_151C756C(f32 *, s16 *, f32 *, s16 *, struct178 *, struct178 *,
                  u8, u8, u8, u8, s16, s16, s16, u8, u8, u8,
                  u8, u8, u8, f32, f32, u8, u8, s32);

s32 func_151C71A0(struct178 *arg0) {
    Vec3f origin;
    Vec3f end;
    Vec3f direction;
    Vec3f reverse;
    Vec3f middle;
    f32 matrix[16];
    s32 hit;
    s32 secondHit;
    s16 triangle1[9], triangle2[9];
    f32 point1[3], point2[3];
    f32 distance1, distance2;
    s32 object1, object2;

    if (arg0->disabled == 1) {
        return 1;
    }
    origin.x = arg0->x;
    origin.y = arg0->y;
    origin.z = arg0->z;
    func_150A8050(matrix, arg0->pitch, arg0->yaw, 0.0f);
    func_150A7960(matrix, 0.0f, (f32)arg0->height, 0.0f,
                  &end.x, &end.y, &end.z);
    end.x += origin.x;
    end.y += origin.y;
    end.z += origin.z;
    direction.x = end.x - origin.x;
    direction.y = end.y - origin.y;
    direction.z = end.z - origin.z;
    middle.x = direction.x * 0.5f + origin.x;
    middle.y = direction.y * 0.5f + origin.y;
    middle.z = direction.z * 0.5f + origin.z;
    reverse.x = -direction.x;
    reverse.y = -direction.y;
    reverse.z = -direction.z;
    hit = func_150AC9C0(middle.x, middle.y, middle.z,
                         reverse.x, reverse.y, reverse.z, 0,
                         triangle1, &point1[0], &point1[1], &point1[2],
                         &distance1, &object1, 0, 0.0f);
    secondHit = func_150AC9C0(middle.x, middle.y, middle.z,
                       direction.x, direction.y, direction.z, 0,
                       triangle2, &point2[0], &point2[1], &point2[2],
                       &distance2, &object2, 0, 0.0f);
    if ((hit == 0) || (secondHit == 0)) {
        return 1;
    }
    func_151C756C(point1, triangle1, point2, triangle2, arg0, arg0,
                  arg0->unk_1C.w & 0xFF,
                  (arg0->unk_1C.w & 0xFF00) >> 8,
                  (arg0->unk_1C.w & 0xFF0000) >> 16,
                  (arg0->unk_18.w & 0x01000000) >> 24,
                  arg0->unk_18.w & 0xFF,
                  (arg0->unk_18.w & 0xFF00) >> 8,
                  (arg0->unk_18.w & 0xFF0000) >> 16,
                  (arg0->unk_18.w & 0x02000000) >> 25,
                  (arg0->unk_18.w & 0x04000000) >> 26,
                  !((arg0->unk_18.w & 0x08000000) >> 27),
                  !((arg0->unk_18.w & 0x20000000) >> 29),
                  ((arg0->unk_18.w & 0x40000000) >> 30) ? 1 : 0,
                  (arg0->unk_18.w & 0x10000000) >> 28,
                  (f32)(arg0->unk_20 & 0xFF) * 0.024639944f,
                  (f32)((arg0->unk_20 & 0xFF00) >> 8) * 0.003079993f,
                  !((arg0->unk_18.w & 0x80000000) >> 31), 255, 1);
    return 1;
}


void func_1510F800(s32);
void *func_1510FD20(s32, s32);
f32 func_150ADA68(void);
void func_151C9198(ModelEffect **, Sight8FCCVector *, void *, s32, s32, u8, u8, u8, s32);
void *func_1513D4B8(void *, void *, u8, u8, u8, u8, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
s32 func_151C8FCC(s32, Sight8FCCVector *, Sight8FCCVector *, u8, u8, u8, s32, u8, u8, s32);
s32 func_151C87AC(SoundSource *, s32, s32, s32, s32, s32, s16 *);

SightBeamEffect *func_151C756C(f32 *start, s16 *triangle0, f32 *end, s16 *triangle1,
                               struct178 *owner, struct178 *target, u8 red, u8 green,
                               u8 blue, u8 light, s16 arg10, s16 arg11, s16 arg12, u8 arg13, u8 arg14,
                               u8 arg15, u8 arg16, u8 arg17, u8 arg18, f32 arg19, f32 arg20, u8 arg21,
                               u8 arg22, s32 group) {
    SightBeamEffect *effect;
    Sight8FCCDescriptor descriptor;
    SightBeamState beam;
    s32 position[3];

    func_1510F800(0);
    beam.area0 = func_1510FD20((s32)start[0], (s32)start[2]);
    beam.area1 = func_1510FD20((s32)end[0], (s32)end[2]);
    if (beam.area0 == NULL || beam.area1 == NULL) {
        return NULL;
    }
    beam.owner = owner;
    beam.flags = (arg13 ? 1 : 0) | (arg14 ? 0 : 2) | (arg15 ? 4 : 0) | (arg18 ? 8 : 0) |
                 (arg21 ? 0x10 : 0);
    if (!arg21) {
        owner->disabled = 1;
    }
    beam.field98 = arg19;
    beam.field9C = arg20;
    beam.field94 = arg17;
    beam.triangle0 = *(ParticleTriangle *)triangle0;
    beam.triangle1 = *(ParticleTriangle *)triangle1;
    beam.field7E = arg10;
    beam.field80 = arg11;
    beam.field82 = arg12;
    beam.field84 = arg10 + arg11;
    beam.field00 = beam.field08 = func_150ADA68() * 1024.0f + -2560.0f + 2048.0f;
    beam.field04 = beam.field0C = func_150ADA68() * 1024.0f + 1536.0f + 2048.0f;
    beam.field10 = func_150ADA68() * 768.0f + 768.0f;
    beam.field14 = func_150ADA68() * 768.0f + 768.0f;
    beam.field18 = func_150ADA68() * 6.2831855f;
    beam.field1C = func_150ADA68() * 6.2831855f;
    beam.field20 = (func_150ADA68() * 80.0f + 50.0f) * 0.001f;
    beam.field24 = (func_150ADA68() * 80.0f + 50.0f) * 0.001f;
    {
        f32 back[3];

        descriptor.scales[0] = end[0] - start[0];
        descriptor.scales[1] = end[1] - start[1];
        descriptor.scales[2] = end[2] - start[2];
        back[0] = -descriptor.scales[0];
        back[1] = -descriptor.scales[1];
        back[2] = -descriptor.scales[2];
        func_151C9198(beam.effects0, (Sight8FCCVector *)start, triangle0, (s32)back, (s32)beam.area0,
                      red < blue, arg15, arg22, 0);
        func_151C9198(beam.effects1, (Sight8FCCVector *)end, triangle1, (s32)descriptor.scales,
                      (s32)beam.area1, red < blue, arg15, arg22, 0);
        if (beam.effects0[0] == NULL || beam.effects0[1] == NULL || beam.effects0[2] == NULL ||
            beam.effects1[0] == NULL || beam.effects1[1] == NULL || beam.effects1[2] == NULL) {
            if (beam.effects0[0] != NULL) {
                func_1516972C(beam.effects0[0]);
            }
            if (beam.effects0[1] != NULL) {
                func_1516972C(beam.effects0[1]);
            }
            if (beam.effects0[2] != NULL) {
                func_1516972C(beam.effects0[2]);
            }
            if (beam.effects1[0] != NULL) {
                func_1516972C(beam.effects1[0]);
            }
            if (beam.effects1[1] != NULL) {
                func_1516972C(beam.effects1[1]);
            }
            if (beam.effects1[2] != NULL) {
                func_1516972C(beam.effects1[2]);
            }
            return NULL;
        }
    }
    beam.field58 = 0;
    beam.field54 = 0.0f;
    beam.target = target;
    if (light) {
        LightSettings lightDesc;

        position[0] = descriptor.scales[0] * 0.5f + start[0];
        position[1] = descriptor.scales[1] * 0.5f + start[1];
        position[2] = descriptor.scales[2] * 0.5f + start[2];
        lightDesc.flags = 2;
        lightDesc.updateCallback = 2;
        lightDesc.timer = 300;
        lightDesc.callbackSet = 0;
        beam.light = func_1516284C(&lightDesc, position, red, green, blue, 0xFF, 0, 0, 0x10,
                                   arg22, group);
    } else {
        beam.light = 0;
    }
    descriptor.texture = 0x59;
    descriptor.callbackSet = 6;
    descriptor.modes = 0x5A03;
    descriptor.lifetime = 300;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.colors[0] = red;
    descriptor.colors[1] = green;
    descriptor.colors[2] = blue;
    descriptor.colors[3] = 0xFF;
    descriptor.width = 0.0f;
    descriptor.height = 20.0f;
    descriptor.position = *(Sight8FCCVector *)start;
    descriptor.direction = *(Sight8FCCVector *)end;
    descriptor.flags = (D_800BE9F0 == LEVEL_W5_BANK ? 0 : 0x02000000) | 0x6C0000 | 0x40000000;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    effect = func_1513D4B8(&descriptor, &D_800A4AA0, 0x1A, 0, 0, 0x18, 0, 0xA0, arg22, group);
    if (effect != NULL) {
        SightBeamState *state;

        state = &effect->beam;
        func_10022EC0(state, &beam, sizeof(SightBeamState));
        {
            Vec3f direction;
            f32 length;
            f32 inverse;
            Vec3f from0;
            Vec3f to0;
            Vec3f from1;
            Vec3f to1;

            direction = *(Vec3f *)descriptor.scales;
            if (func_15145128(&direction.x, &direction.x, &length, &inverse) != 0 && arg16) {
                from0.x = direction.x * 20.0f + start[0];
                from0.y = direction.y * 20.0f + start[1];
                from0.z = direction.z * 20.0f + start[2];
                to0.x = from0.x + direction.x * 500.0f;
                to0.y = from0.y + direction.y * 500.0f;
                to0.z = from0.z + direction.z * 500.0f;
                from1.x = end[0] - direction.x * 20.0f;
                from1.y = end[1] - direction.y * 20.0f;
                from1.z = end[2] - direction.z * 20.0f;
                to1.x = from1.x - direction.x * 500.0f;
                to1.y = from1.y - direction.y * 500.0f;
                to1.z = from1.z - direction.z * 500.0f;
                state->field34 = (FlareBeamEffect *)func_151C8FCC((s32)effect, (Sight8FCCVector *)&from0,
                                               (Sight8FCCVector *)&to0, red, green, blue,
                                               (s32)beam.area0, arg15, arg22, group);
                state->field38 = (FlareBeamEffect *)func_151C8FCC((s32)effect, (Sight8FCCVector *)&from1,
                                               (Sight8FCCVector *)&to1, red, green, blue,
                                               (s32)beam.area1, arg15, arg22, group);
            } else {
                state->field34 = NULL;
                state->field38 = NULL;
            }
        }
        if (state->light != 0) {
            func_1000FA64(0x4D0, position[0], position[1], position[2], 0x1F40, 0xFA, 0x64,
                          func_151C87AC, (s32)state, 0, 8, func_150ADA20() & 0xFF);
        }
    }
    return effect;
}
void *func_10022EC0(void *, const void *, u32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
Vec3f *func_15144B34(s32);
void func_15145548(void *, void *, void *, void *, f32 *);
void func_151D5D60(void *, s16, s32, void **, u8 *);

typedef struct SightBeamVertex {
    s16 x, y, z, flag;
    s16 s, t;
    u8 color[4];
} SightBeamVertex;

void *func_151C7E98(BeamEffect *arg0, s16 arg1) {
    SightBeamVertex *vertices;
    void *result;
    Vec3f *camera;
    Vec3f delta;
    Vec3f point;
    f32 nx, ny, nz;
    f32 dx, dy, dz;
    f32 lengthSquared;
    f32 scale;
    u8 fresh;
    SightBeamState *state;

    state = (SightBeamState *)(arg0 + 1);
    if (!(state->flags & 2)) {
        return NULL;
    }
    if (state->flags & 4) {
        if (!(state->area0->flags & (1 << arg1)) && !(state->area1->flags & (1 << arg1))) {
            return NULL;
        }
    }
    func_151D5D60(arg0->vertexBuffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->vertexBuffers[arg1], arg0->templateVertices, 0x40);
            func_10022EC0((SightBeamVertex *)arg0->vertexBuffers[arg1] + 4, arg0->templateVertices, 0x40);
        }
    } else {
        return NULL;
    }
    camera = func_15144B34(arg1);
    delta.x = arg0->unk_40.x - arg0->position.x;
    delta.y = arg0->unk_40.y - arg0->position.y;
    delta.z = arg0->unk_40.z - arg0->position.z;
    func_15145548(&arg0->position, &delta, camera, &point, NULL);
    dx = point.x - camera->x;
    dy = point.y - camera->y;
    dz = point.z - camera->z;
    nx = delta.y * dz - dy * delta.z;
    ny = delta.z * dx - dz * delta.x;
    nz = delta.x * dy - dx * delta.y;
    lengthSquared = nx * nx + ny * ny + nz * nz;
    if (lengthSquared == 0.0f) {
        nx = 0.0f;
        ny = 0.0f;
        nz = 0.0f;
    } else {
        scale = arg0->height / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = (s32)(arg0->unk_40.x - nx);
    vertices->y = (s32)(arg0->unk_40.y - ny);
    vertices->z = (s32)(arg0->unk_40.z - nz);
    vertices->s = (s32)state->field00;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(arg0->position.x - nx);
    vertices->y = (s32)(arg0->position.y - ny);
    vertices->z = (s32)(arg0->position.z - nz);
    vertices->s = (s32)state->field04;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(arg0->position.x + nx);
    vertices->y = (s32)(arg0->position.y + ny);
    vertices->z = (s32)(arg0->position.z + nz);
    vertices->s = (s32)state->field04;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(arg0->unk_40.x + nx);
    vertices->y = (s32)(arg0->unk_40.y + ny);
    vertices->z = (s32)(arg0->unk_40.z + nz);
    vertices->s = (s32)state->field00;
    vertices->flag = 0;
    return result;
}
f32 func_150AD78C(f32);
f32 func_15144B68(f32);

s32 func_151C82D0(BeamEffect *arg0) {
    SightBeamState *state = (SightBeamState *)(arg0 + 1);
    s16 period;
    LightEffect *light;
    struct178 *secondary;
    ModelEffect *object;
    ModelEffect *object1;
    ModelEffect *object2;
    ModelEffect *object3;

    if (state->flags & 1) {
        period = state->field84;
        state->field82 += D_800BE9E4;
        while (state->field82 >= period) {
            state->field82 -= period;
        }
        if (state->field82 < state->field7E) {
            state->flags |= 2;
        } else {
            state->flags &= 0xFFFD;
        }
    }
    if (state->flags & 2) {
        state->field18 += state->field20 * D_800BE9A4;
        state->field1C += state->field24 * D_800BE9A4;
        state->field18 = func_15144B68(state->field18);
        state->field1C = func_15144B68(state->field1C);
        state->field00 = func_150AD78C(state->field18) * state->field10 + state->field08;
        state->field04 = func_150AD78C(state->field1C) * state->field14 + state->field0C;
        light = state->light;
        if (light != NULL) {
            light->light->disabled = 0;
        }
        secondary = state->owner;
        if (secondary != NULL && (state->flags & 0x10)) {
            secondary->disabled = 0;
        }
    } else {
        light = state->light;
        if (light != NULL) {
            light->light->disabled = 1;
        }
        secondary = state->owner;
        if (secondary != NULL) {
            secondary->disabled = 1;
        }
    }
    state->field54 += 0.080000006f * D_800BE9A4;
    while (state->field54 > 1.0f) {
        if (state->flags & 2) {
            state->field58 ^= 1;
        }
        state->field54 -= 1.0f;
    }
    if (state->field58 != 0) {
        object = state->effects0[1];
        object->flags &= 0xFFFDFFFF;
        object1 = state->effects0[2];
        object1->flags |= 0x20000;
        object2 = state->effects1[1];
        object2->flags &= 0xFFFDFFFF;
        object3 = state->effects1[2];
        object3->flags |= 0x20000;
    } else {
        object = state->effects0[1];
        object->flags |= 0x20000;
        object1 = state->effects0[2];
        object1->flags &= 0xFFFDFFFF;
        object2 = state->effects1[1];
        object2->flags |= 0x20000;
        object3 = state->effects1[2];
        object3->flags &= 0xFFFDFFFF;
    }
    if (state->flags & 8) {
        arg0->alpha = (u32)(func_150AD78C(state->field98) * 112.5f + 142.5f);
        state->field98 = func_15144B68(state->field98 + state->field9C * D_800BE9A4);
    }
    return 1;
}
void func_151403A8();

void func_151C8674(void *arg0, s32 arg1) {
    struct {
        void *owner;
        s32 value;
    } message;

    if (arg0 != 0) {
        message.owner = arg0;
        message.value = arg1;
        func_151403A8(&message.owner, 0x20, arg0);
    }
}
s32 func_151C87E0(struct127 *, BeamEffect *);
void func_151C899C(struct127 *, BeamEffect *);

void func_151C86AC(BeamEffect *arg0, EffectEvent *arg1, u8 arg2) {
    SightBeamState *state = (SightBeamState *)(arg0 + 1);

    switch (arg2) {
    case 0x20:
        if ((state->flags & 0x10) && arg1->unk_04.object == state->target &&
            func_151C87E0(arg1->subject.actor, arg0) != 0) {
            func_151C899C(arg1->subject.actor, arg0);
        }
        break;
    case 0x3A:
        if (arg1->subject.object == state->target) {
            switch (arg1->unk_04.key) {
            case 0:
                state->flags |= 2;
                break;
            case 1:
                state->flags &= 0xFFFD;
                break;
            case 2:
                func_151C899C(0, arg0);
                break;
            }
        }
        break;
    }
}
s32 func_151C87AC(SoundSource *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    SightBeamState *owner;

    owner = arg0->owner;
    if (!(owner->flags & 2)) {
        *arg6 = 0;
    }
    return 0;
}
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
s32 func_151451F0(void *, void *, Vec3f *, f32, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 func_151C87E0(struct127 *actor, BeamEffect *arg1) {
    f32 half;
    f32 radius;
    f32 sample;
    Vec3f start;
    f32 ratio;
    Vec3f clipped;
    f32 endX;
    f32 endY;
    f32 endZ;
    Vec3f direction;
    f32 length;
    Vec3f nearHit;
    Vec3f farHit;
    f32 nearT;
    f32 farT;
    s16 height;
    s16 width;
    s16 depth;

    if ((actor->id < 0xBB) && (actor->id != 0xFF)) {
        radius = actor->xz_scale * (f32)D_800D1C90[actor->id]->collisionRadius;
    } else {
        radius = 50.0f;
    }
    func_1507C3E0(actor, &height, &width, &depth);
    sample = height;
    if (sample == 0.0f) {
        return 0;
    }
    half = sample * 0.5f;
    ratio = radius / half;
    start.x = actor->x_position;
    start.y = actor->y_position + half;
    start.z = actor->z_position;
    clipped.x = arg1->position.x;
    clipped.y = ((arg1->position.y - start.y) * ratio) + start.y;
    clipped.z = arg1->position.z;
    endX = arg1->unk_40.x;
    endY = ((arg1->unk_40.y - start.y) * ratio) + start.y;
    endZ = arg1->unk_40.z;
    direction.x = endX - clipped.x;
    direction.y = endY - clipped.y;
    direction.z = endZ - clipped.z;
    {
        f32 inverse;

        if (func_15145128(&direction.x, &direction.x, &length, &inverse) == 0) {
            return 0;
        }
    }
    if (func_151451F0(&clipped, &direction, &start, radius, length,
                      &nearHit, &farHit, &nearT, &farT) != 0) {
        return 1;
    }
    return 0;
}
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_150E7FEC(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);
f32 func_150ADA68(void);
void *func_15164F0C(u8, u8, void *, u8, s32);
void *func_151D8868(s8 *, s32, u8, s32);
s32 func_1505D024(void *, s32, u16, s32);
void func_1514FBFC(ParticleSurfaceEmitter *, u8, s32);
s32 D_1000EC24(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);

void func_151C899C(struct127 *actor, BeamEffect *arg1) {
    SightBeamState *state = (SightBeamState *)(arg1 + 1);
    ParticleSurfaceEmitter burst;
    s32 position[3];
    LightSettings light;
    struct {
        s8 field0;
        s16 field2;
        s8 field4;
        s8 field5;
        s8 field6;
    } event;

    burst.spread = 491.0f;
    burst.config.speedBase = 0.0605f;
    burst.config.speedRange = 0.0523f;
    burst.config.sizeBase = 30.0f;
    burst.config.sizeRange = 83.0f;
    burst.config.streamCountBase = 5;
    burst.config.streamCountRange = 3;
    burst.config.countBase = 5;
    burst.config.countRange = 4;
    burst.config.lifeBase = 0x12;
    burst.config.lifeRange = 9;
    burst.config.alphaBase = 0x64;
    burst.config.alphaRange = 0x64;
    burst.config.fadeSteps = 0xC;
    burst.config.trackSteps = 0xF;
    burst.config.callbackIndex = 0;
    burst.config.growthBase = 211.0f;
    burst.config.growthRange = 150.0f;
    burst.config.scatterRadius = 21.0f;
    burst.config.damping = 0.698f;
    burst.config.gravityBase = -0.44500002f;
    burst.config.gravityRange = 0.441f;
    burst.config.position = arg1->position;
    burst.axis = arg1->unk_4C;
    burst.triangle = state->triangle0;
    func_1514FBFC(&burst, arg1->unk_0C, arg1->link.group);
    burst.config.position = arg1->unk_40;
    burst.axis.x = -arg1->unk_4C.x;
    burst.axis.y = -arg1->unk_4C.y;
    burst.axis.z = -arg1->unk_4C.z;
    burst.triangle = state->triangle1;
    func_1514FBFC(&burst, arg1->unk_0C, arg1->link.group);
    position[0] = arg1->position.x;
    position[1] = arg1->position.y;
    position[2] = arg1->position.z;
    light.flags = 3;
    light.updateCallback = -1;
    light.timer = (func_150ADA20() % 9) + 0x11;
    light.callbackSet = 0;
    func_151602C0(&light, position, (func_150ADA20() % 9) + 5, 0xFF, 0x59, 0, 0xFF, 0, 0,
                  arg1->unk_0C, arg1->link.group);
    position[0] = arg1->unk_40.x;
    position[1] = arg1->unk_40.y;
    position[2] = arg1->unk_40.z;
    func_151602C0(&light, position, (func_150ADA20() % 9) + 5, 0xFF, 0x59, 0, 0xFF, 0, 0,
                  arg1->unk_0C, arg1->link.group);
    func_150E7FEC((func_150ADA68() * 101.0f) + 55.0f, ((func_150ADA20() % 66) + 0xBE) & 0xFF,
                  (s32)&state->triangle0, (s32)&arg1->position, -1, 1, 1, 0, 0, 0, arg1->unk_0C, 0);
    func_150E7FEC((func_150ADA68() * 101.0f) + 55.0f, ((func_150ADA20() % 66) + 0xBE) & 0xFF,
                  (s32)&state->triangle1, (s32)&arg1->unk_40, -1, 1, 1, 0, 0, 0, arg1->unk_0C, 0);
    if (actor != NULL) {
        func_15164F0C(2, actor->camera->viewIndex, NULL, arg1->unk_0C,
                      arg1->link.group);
        event.field0 = 1;
        event.field2 = 0x28;
        event.field5 = 1;
        event.field4 = 8;
        event.field6 = -1;
        func_151D8868(&event.field0, 0, 0xFF, 0);
    }
    if (actor != NULL) {
        func_1505D024(actor, D_800AAC30[state->field94], 0, -1);
    }
    func_10010F88(0x2F5, 0x7FFF, (s16)(func_150ADA20() % 500), 0, 0, arg1->position.x,
                  arg1->position.y, arg1->position.z, 0x7D0, 0x898);
    func_1000FA64(0x2F6, arg1->unk_40.x, arg1->unk_40.y, arg1->unk_40.z,
                  0x7FFF, 0x898, 0x7D0, D_1000EC24, 5, 0, 0, func_150ADA20() % 500);
    func_1516972C(arg1);
}
void *func_10022EC0(void *, const void *, u32);
s32 func_151407D0();


typedef struct Sight8FCCParameters {
    f32 values[9];
    u8 pad24[0x24];
    f32 multiplier;
    u8 pad4C[8];
    u8 states[5];
} Sight8FCCParameters;

s32 func_151C8FCC(s32 arg0, Sight8FCCVector *arg1, Sight8FCCVector *arg2,
                  u8 arg3, u8 arg4, u8 arg5, s32 visibility, u8 arg7,
                  u8 arg8, s32 group) {
    s32 result;
    Sight8FCCParameters parameters;
    Sight8FCCDescriptor descriptor;
    s32 owner;

    descriptor.position = *arg1;
    descriptor.direction = *arg2;
    owner = arg0;
    parameters.values[0] = 30.1f;
    parameters.values[1] = 30.1f;
    parameters.values[2] = 40.0f;
    parameters.values[3] = 40.0f;
    parameters.values[6] = 1.0f;
    parameters.values[4] = 0.0f;
    parameters.values[5] = 0.0f;
    parameters.values[7] = 0.3f;
    descriptor.texture = 0x15;
    descriptor.modes = 0x3403;
    descriptor.lifetime = 0x12C;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.colors[0] = arg3;
    descriptor.colors[1] = arg4;
    descriptor.colors[2] = arg5;
    descriptor.colors[3] = 0xFF;
    descriptor.width = 0.0f;
    descriptor.height = 0.0f;
    descriptor.scales[0] = 1.0f;
    descriptor.scales[1] = 1.0f;
    descriptor.scales[2] = 1.0f;
    descriptor.flags = (arg7 ? 0x01000000 : 0) | 0x024D2006 | 0x40000000;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    descriptor.callbackSet = 3;
    parameters.states[0] = 0;
    parameters.states[1] = 0;
    parameters.states[2] = 0;
    parameters.states[3] = 0;
    parameters.multiplier = 1.0f;
    parameters.states[4] = 0;
    descriptor.visibility = visibility;
    parameters.values[8] = 0.000001f;
    result = func_151407D0(&parameters, 100, &descriptor, 0, 0, 0, 0, 1, arg8, group);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x170), &owner, 4);
    }
    return result;
}
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
s32 func_15144E80(void *, void *, void *, void *);
void func_15145974(void *, f32 *, f32 *);

/* func_1513264C copies all 0x7C bytes into the spawned effect. */
typedef struct SightSpawnDescriptor {
    f32 scale0, scale1, field08, field0C;
    f32 pitch, yaw, roll;
    f32 scale[3];
    Sight8FCCVector position;
    f32 motion[7];
    s32 flags;
    s16 lifetime, kind;
    s8 callbackSet;
    u8 pad59[3];
    s32 visibility;
    u8 channels[8];
    s8 matrixCallback, drawCallback, field6A;
    u8 pad6B;
    s32 actor;
    s8 actorKey;
    u8 pad71;
    s16 fadeTime, fadeRate;
    u8 pad76[6];
} SightSpawnDescriptor;

typedef struct SightSpawnCommand {
    s16 id;
    s8 mode;
    u8 pad3;
    s32 value;
} SightSpawnCommand;

typedef struct SightSpawnCommands {
    s8 count;
    u8 pad1[3];
    SightSpawnCommand entries[2];
} SightSpawnCommands;

void func_151C9198(ModelEffect **arg0, Sight8FCCVector *arg1,
                   void *arg2, s32 arg3, s32 visibility, u8 arg5, u8 arg6, u8 arg7, s32 group) {
    Sight8FCCVector vector0, vector1, vector2;
    SightSpawnDescriptor descriptor;
    ModelEffect *result;
    SightSpawnCommands commands;
    s32 i;

    if (func_15144E80(arg2, &vector0, &vector1, &vector2) != 0) {
        func_15145974(&vector2, &descriptor.yaw, &descriptor.pitch);
        descriptor.scale0 = 1.0f;
        descriptor.scale1 = 1.0f;
        descriptor.scale[0] = 1.0f;
        descriptor.scale[1] = 1.0f;
        descriptor.scale[2] = 1.0f;
        descriptor.field0C = 0.4f;
        descriptor.pitch += 90.0f;
        descriptor.field08 = 0.4f;
        descriptor.roll = 0.0f;
        descriptor.position = *arg1;
        descriptor.motion[0] = 0.0f;
        descriptor.motion[1] = 0.0f;
        descriptor.motion[2] = 0.0f;
        descriptor.motion[3] = 0.0f;
        descriptor.motion[4] = 0.0f;
        descriptor.motion[5] = 0.0f;
        descriptor.motion[6] = 0.0f;
        descriptor.flags = (arg6 ? 0x400 : 0) | 0x800 | 0x100 | 0x10000 | 0x4000 | 0x40000 | 0x80000;
        descriptor.lifetime = 0x12C;
        descriptor.kind = 0x36;
        descriptor.callbackSet = 0;
        descriptor.visibility = visibility;
        descriptor.channels[0] = 0xFF;
        descriptor.channels[1] = 0;
        descriptor.channels[2] = 0;
        descriptor.channels[3] = 0;
        descriptor.channels[4] = 0;
        descriptor.channels[5] = 0;
        descriptor.channels[6] = 0;
        descriptor.channels[7] = 0;
        descriptor.matrixCallback = 2;
        descriptor.field6A = 0;
        descriptor.actor = 0;
        descriptor.actorKey = 0;
        descriptor.fadeTime = 1;
        descriptor.fadeRate = 0xFF;
        descriptor.drawCallback = -1;
        result = func_15132A4C(&descriptor, 3, 0xFF, 0, arg7, group);
        arg0[0] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                func_15133760((s32)arg0[0]->matrices[i], (struct Game15F680TransformState *)arg0[0]);
            }
        }
        descriptor.drawCallback = 2;
        commands.count = 2;
        commands.entries[0].mode = 4;
        commands.entries[1].mode = 6;
        commands.entries[0].value = 0x3E;
        commands.entries[1].value = 0x3E;
        if (arg5) {
            commands.entries[0].id = 0x87;
            commands.entries[1].id = 0x88;
        } else {
            commands.entries[0].id = 0x8B;
            commands.entries[1].id = 0x8C;
        }
        descriptor.kind = 0x37;
        descriptor.matrixCallback = 0;
        result = func_15132A4C(&descriptor, 3, 0xFF, 0x14, arg7, group);
        arg0[1] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                func_15133760((s32)arg0[1]->matrices[i], (struct Game15F680TransformState *)arg0[1]);
            }
            func_10022EC0(arg0[1] + 1, &commands, 0x14);
        }
        descriptor.kind = 0x38;
        if (arg5) {
            commands.entries[0].id = 0x89;
            commands.entries[1].id = 0x8A;
        } else {
            commands.entries[0].id = 0x8D;
            commands.entries[1].id = 0x8E;
        }
        result = func_15132A4C(&descriptor, 3, 0xFF, 0x14, arg7, group);
        arg0[2] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                func_15133760((s32)arg0[2]->matrices[i], (struct Game15F680TransformState *)arg0[2]);
            }
            func_10022EC0(arg0[2] + 1, &commands, 0x14);
        }
    }
}
void sound_stop_dynamic(void *, void *, s32);

void func_151C94D4(BeamEffect *arg0) {
    SightBeamState *state = (SightBeamState *)(arg0 + 1);

    if (state->light != NULL) {
        func_1516972C(state->light);
        sound_stop_dynamic((void *)func_151C87AC, state, 0);
    }
    if (state->field34 != NULL) {
        func_1516972C(state->field34);
    }
    if (state->field38 != NULL) {
        func_1516972C(state->field38);
    }
    if (state->effects0[0] != NULL) {
        func_1516972C(state->effects0[0]);
    }
    if (state->effects0[1] != NULL) {
        func_1516972C(state->effects0[1]);
    }
    if (state->effects0[2] != NULL) {
        func_1516972C(state->effects0[2]);
    }
    if (state->effects1[0] != NULL) {
        func_1516972C(state->effects1[0]);
    }
    if (state->effects1[1] != NULL) {
        func_1516972C(state->effects1[1]);
    }
    if (state->effects1[2] != NULL) {
        func_1516972C(state->effects1[2]);
    }
    func_1513CA6C(arg0);
}

void func_151C95D8(BeamEffect *arg0) {
    SightBeamState *state = (SightBeamState *)(arg0 + 1);

    if (state->light != NULL) {
        func_1516972C(state->light);
        sound_stop_dynamic((void *)func_151C87AC, state, 0);
    }
    if (state->field34 != NULL) {
        func_1516972C(state->field34);
    }
    if (state->field38 != NULL) {
        func_1516972C(state->field38);
    }
    if (state->effects0[0] != NULL) {
        func_1516972C(state->effects0[0]);
    }
    if (state->effects0[1] != NULL) {
        func_1516972C(state->effects0[1]);
    }
    if (state->effects0[2] != NULL) {
        func_1516972C(state->effects0[2]);
    }
    if (state->effects1[0] != NULL) {
        func_1516972C(state->effects1[0]);
    }
    if (state->effects1[1] != NULL) {
        func_1516972C(state->effects1[1]);
    }
    if (state->effects1[2] != NULL) {
        func_1516972C(state->effects1[2]);
    }
    func_1513CAA0(arg0);
}
s32 func_151C96DC(FlareBeamEffect *arg0, s32 arg1) {
    SightBeamState *temp_v0;

    temp_v0 = &(*(SightBeamEffect **)(arg0 + 1))->beam;
    if (temp_v0->flags & 2) {
        return 1;
    }
    return 0;
}
void func_151C970C(s32 arg0, void *arg1) {
    struct {
        void *sp18;
        s8 sp1C;
    } sp;

    sp.sp18 = arg1;
    sp.sp1C = (s8)arg0;
    func_151403A8(&sp.sp18, 0x3A, arg1);
}

typedef struct EffectsSightTransform {
    u8 bytes[0x24];
} EffectsSightTransform;

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_150E7FEC(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);
f32 func_150ADA68(void);
s32 func_15046C80(f32 *, u16, f32, void *);
void func_1504715C(EffectsSightTransform *, struct127 *);
void func_150E83AC(void *, s16, u8, s32);
void func_15136C3C(void *, u8, u8, u8, u8, u8, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
void func_151D5514(void *, u8, s32);

void func_151C9740(struct127 *arg0, u8 arg1, s32 group) {
    Vec3f origin;
    Vec3f impact;
    u8 hit;
    u8 airborne;
    Vec3f query;
    union {
        EffectsSightTransform transform;
        f32 values[9];
    } collision;

    if (arg0 == NULL) {
        return;
    }
    origin.x = arg0->x_position;
    origin.y = arg0->y_position + 135.0f;
    origin.z = arg0->z_position;
    hit = 0;
    airborne = arg0->unk_2D8[0] != 0.0f;
    if (!airborne) {
        query.x = origin.x;
        query.y = origin.y;
        query.z = origin.z;
        func_1504715C(&collision.transform, arg0);
        if (func_15046C80(&query.x, 0, origin.y - 200.0f, &collision.transform) != 0 &&
            (collision.transform.bytes[0x1C] & 1)) {
            impact.x = query.x;
            hit = 1;
            impact.y = collision.values[0];
            impact.z = query.z;
            func_150E7FEC(func_150ADA68() * 125.0f + 204.0f,
                (func_150ADA20() % 101U + 0x9B) & 0xFF,
                (s32)&collision.values[1], (s32)&impact,
                func_150ADA20() % 302U + 0x1F4, 0, 1, 0, 0, 0, arg1, 0);
        }
    }
    func_151D5404(&origin, 506.0f, 1013.0f, 0.000987166888f, 0xF, 0x14, arg1, group);
    func_151D5334(&origin, 506.0f, 1013.0f, 0.000987166888f, 5, arg1, group);
    func_151D5514(&origin, arg1, group);
    func_151D3FF4(&origin.x, arg1, group);
    func_150E83AC(hit ? &impact.x : &origin.x, (s16)(func_150ADA20() % 62U + 0x78), arg1, group);
    func_151541B8(&origin, 2.0f * func_150ADA68() + 8.0f, 2.4641099f,
        (f32)(func_150ADA20() % 56U + 0xC8), 0.0f, arg1, group);
    if (!airborne) {
        func_15136C3C(arg0, 0, 0, 1, 0, 0, arg1, group);
    }
    func_10010F88(0x60D, 0x7D00, 0, 0, 0, (s32)origin.x,
        (s32)origin.y, (s32)origin.z, 0x1F4, 0x3E8);
    if (airborne) {
        func_151C9AC0(arg0, arg1, group);
    }
}


void func_1504715C(EffectsSightTransform *, struct127 *);
void func_151ABE40(Vec3f *, EffectsSightTransform *, s32, s32, s32);

void func_151C9AC0(struct127 *arg0, u8 arg1, s32 group) {
    Vec3f position;
    EffectsSightTransform transform;

    position.x = arg0->x_position;
    position.y = arg0->groundY + 2.0f;
    position.z = arg0->z_position;
    func_1504715C(&transform, arg0);
    func_151ABE40(&position, &transform, 2, arg1, group);
}
s32 func_151C9B30(LightEffect *arg0) {
    struct127 *actor = ((LightOwner *)(arg0 + 1))->actor;

    if (actor->expression == 0) {
        arg0->light->disabled = 0;
    } else {
        arg0->light->disabled = 1;
    }
    return 1;
}
s32 func_151C9B64(FlareBeamEffect *arg0, s8 *arg1) {
    s32 var_v0;
    s32 temp_t7;
    struct127 *target;

    var_v0 = 1;
    temp_t7 = 1;
    target = ((Game18A094Inner *)(arg0 + 1))->target;
    if (target->expression == 0) {
        *arg1 = temp_t7;
    } else {
        arg0->beam.flags = arg0->beam.flags & ~2;
        *arg1 = 0;
    }
    return var_v0;
}
void func_151CA6A0(struct108 *, u8);
void func_151CAD28(struct108 *, u8);
void func_151CCE94(struct108 *);
void func_151CCD1C(struct108 *, u8, u8, u8);
void func_151C9DE8(struct108 *, u8, s8, u8, s32);
void func_151CAB78(struct108 *, u8);
void func_151C9F38(struct108 *, u8, u8, s8, u8);
void func_151CB5FC(struct108 *, u8, u8, s8, u8);
void func_151CC524(struct108 *, u8, u8, u8, u8, u8);
void func_151CC840(struct108 *, u8, u8, u8, u8, u8);
void func_151C9ED4(void *);

void func_151C9BA0(struct108 *camera, s32 arg1) {
    s32 index;
    s32 kind;

    func_151C9ED4(camera);
    index = camera->actor->parentIndexPlusOne;
    if (index != 0) {
        kind = D_800CC2D0[index - 1].id;
        if (kind == 0x23 || kind == 0x8A) {
            arg1 = 0x1B;
        }
    }
    switch (arg1) {
    case 0x23:
        func_151C9F38(camera, 1, 1, -1, 0xFF);
        func_151CA6A0(camera, 0);
        break;
    case 0x1F:
    case 0x29:
        func_151C9F38(camera, 2, 1, -1, 0xFF);
        func_151CAD28(camera, 0);
        break;
    case 0xC:
    case 0x16:
        func_151CAD28(camera, 0);
        func_151CCE94(camera);
        break;
    case 0x1B:
        if (D_800BE9F0 == LEVEL_W1_BEE_CAVERN) {
            func_151C9DE8(camera, 1, -1, 0xFF, 1);
            break;
        }
        if (D_80082FA0 == 0) {
            func_151CC524(camera, 0xFF, 0, 0, 1, 0xFF);
            func_151CC840(camera, 0xFF, 0, 0, 1, 0xFF);
        } else {
            func_151CCD1C(camera, 0xFF, 0, 0);
        }
        func_151C9F38(camera, 3, 1, -1, 0xFF);
        func_151CB5FC(camera, 1, 1, -1, 0xFF);
        break;
    case 0x24:
        func_151C9F38(camera, 0, 1, -1, 0xFF);
        func_151CA6A0(camera, 0);
        break;
    case 0x12:
    case 0x18:
    case 0x38:
    case 0x3B:
        break;
    case 9:
    default:
        func_151CAB78(camera, 0);
        break;
    }
}
void func_150BDE90(s32, u8, s32);
void func_151CCF08(struct108 *, u8, s8, u8);

void func_151C9DE8(struct108 *camera, u8 arg1, s8 arg2, u8 arg3, s32 group) {
    func_151C9F38(camera, 4, arg1, arg2, arg3);
    func_151CC524(camera, 0, 0x32, 0xFF, arg1, arg3);
    func_151CC840(camera, 0, 0x32, 0xFF, arg1, arg3);
    func_151CCF08(camera, arg1, arg2, arg3);
    func_150BDE90((s32)camera, arg3, group);
    func_151CB5FC(camera, 2, arg1, arg2, arg3);
    if (D_800BE9F0 == LEVEL_W1_BEE_CAVERN) {
        D_8008CD00 = 1;
    }
}
void func_15160274(void *, u8);
void func_1515572C();

void func_151C9ED4(void *arg0) {
    void *sp24;

    sp24 = arg0;
    func_15160274((void *)(s32)&sp24, 0x21);
    func_1515572C((void *)(s32)&sp24, 0x21);
    func_151A561C((void *)(s32)&sp24, 0x21);
    func_151494E0((void *)(s32)&sp24, 0x21);
    D_8008CD00 = 0;
}

typedef struct SightTwinPayload {
    struct108 *owner;
    f32 value_04;
    f32 value_08;
    u8 flags;
    u8 selector;
    u8 reserved_0E[0xA];
    f32 value_18;
    f32 value_1C;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    SightTwinColor color_2C;
    SightTwinColor color_3C;
    f32 value_4C;
    f32 value_50;           // time left of the change from color_2C to color_3C, func_151CBC60
    s8 value_54;
    u8 reserved_55[3];
} SightTwinPayload;

typedef struct SightTwinSpawn {
    f32 x, y, z, halfHeight;
    u8 texture;
    u8 reserved_11;
    s16 lifetime;
    u16 flags;
    s16 fadeTime;
    s16 fadeRate;
    u8 value_1A, envRed, envGreen, envBlue;
    u8 envAlpha, primRed, primGreen, primBlue, primAlpha, value_23;
    s32 renderFlags;
    u32 geometrySet;
    s32 geometryClear, renderMode, combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode;
    u8 reserved_42[2];
    u8 view;
    u8 reserved_45[3];
    f32 scaleS, scaleT, offsetS, offsetT;
} SightTwinSpawn;


void func_151C9F38(struct108 *camera, u8 arg1, u8 arg2, s8 arg3, u8 arg4) {
    SightTwinSpawn spawn;
    ScreenEffect *object;
    SightTwinPayload payload;
    s32 flags;

    payload.color_2C = D_800AAC80;
    payload.color_3C = D_800AAC90[arg1];
    payload.value_4C = D_800AAD44[arg1] - 1.0f;
    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.value_08 = 130.0f;
    payload.owner = camera;
    flags = arg3 == -1 ? 0 : 4;
    payload.flags = flags;
    spawn.lifetime = 300;
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.value_1A = 7;
    spawn.primRed = 0xFF;
    spawn.primGreen = 0xFF;
    spawn.primBlue = 0xFF;
    spawn.primAlpha = 0xFF;
    spawn.value_23 = 0xFF;
    payload.value_54 = arg3;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 0xA;
    spawn.view = camera->viewIndex;
    spawn.x = D_800AAD58[arg1];
    spawn.z = D_800AAD30[arg1];
    spawn.y = 0.0f;
    spawn.halfHeight = D_800AAD44[arg1];
    spawn.texture = 0xFF;
    // RULE-EXCEPTION: reuse, flags holds the payload flags then the spawn flag bit, both selects build in $t0 (0x151CA02C/0x151CA030, 0x151CA0FC/0x151CA100); a separate bits local grows the frame 0xF8 -> 0x100 and scores 983 (935 with the spawn select inline plus an unused s32), reusing arg2 scores 280; no local with a value-neutral (u32) or (s32) cast on the first select also scores 0 (interchangeable cast spellings), without the cast 1980
    flags = arg2 ? 0x40 : 0;
    spawn.flags = flags | 0x10 | (1 << (camera->viewIndex + 0xB));
    spawn.renderMode = 8;
    spawn.combineMode = 0x54;
    payload.value_28 = 99999.0f;
    payload.value_18 = D_800AAD6C[arg1][D_80082FA0 == 1];
    payload.value_20 = D_800AAD94[arg1][D_80082FA0 == 1];
    payload.value_1C = 0.0f;
    payload.selector = 3;
    spawn.envRed = D_800AAC90[arg1].r;
    spawn.envGreen = D_800AAC90[arg1].g;
    spawn.envBlue = D_800AAC90[arg1].b;
    spawn.envAlpha = D_800AAC90[arg1].a;
    object = func_1515548C(&spawn, 8, 0, 0, 0x58, arg4, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    payload.selector = 0;
    spawn.z = D_800AAD30[arg1] + 2.0f;
    spawn.halfHeight = D_800AAD44[arg1] + 2.0f;
    spawn.envRed = D_800AACE0[arg1].r;
    spawn.envGreen = D_800AACE0[arg1].g;
    spawn.envBlue = D_800AACE0[arg1].b;
    spawn.envAlpha = D_800AACE0[arg1].a;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
}
/* Selects the sight corner sprite held in flag bits 1-2. */
// RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CC9DC (lbu $t7,0xF7($sp)); plain &= ~6 for corner 0 scores 390, ^=/+= macros score 1478/1893
#define SIGHT_SET_CORNER(flags, corner) ((flags) &= ~6, (flags) |= (corner) << 1)

void func_151CA6A0(struct108 *camera, u8 arg1) {
    SightTwinSpawn spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.selector = 0;
    payload.flags = 0;
    spawn.halfHeight = 25.0f;
    spawn.z = 25.0f;
    payload.owner = camera;
    payload.value_04 = 0.0f;
    payload.value_08 = 130.0f;
    if (D_80082FA0 > 0) {
        spawn.texture = 0x73;
    } else {
        spawn.texture = 0x5D;
    }
    spawn.lifetime = 300;
    spawn.flags = (1 << (camera->viewIndex + 11)) | 0x50;
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.value_1A = 7;
    spawn.envRed = 0;
    spawn.envGreen = 255;
    spawn.envBlue = 0;
    spawn.envAlpha = 130;
    spawn.primRed = 255;
    spawn.primGreen = 255;
    spawn.primBlue = 255;
    spawn.primAlpha = 255;
    spawn.value_23 = 255;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderMode = 8;
    spawn.combineMode = 0x44;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 10;
    spawn.view = camera->viewIndex;
    SIGHT_SET_CORNER(spawn.flags, 3);
    spawn.x = 25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    // RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CA8C8 (andi $t7,$v0,0xFFF9); plain &= ~6 for corner 0 scores 210, ^=/+= corner updates score 600/835
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    {
        // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x40 that no instruction touches; without this local (object reused in the loop) the frame is 0xF0 not 0xF8 (score 608); an unused declaration or a 0x5C payload also score 0, the named ring result is kept as the most natural form
        ScreenEffect *ring;
        s32 i;

        spawn.x = 0.0f;
        spawn.y = 0.0f;
        spawn.halfHeight = 3.0f;
        spawn.z = 3.0f;
        spawn.texture = 0x99;
        spawn.flags = (1 << (camera->viewIndex + 11)) | 0x50;
        spawn.renderMode = 8;
        spawn.combineMode = 0x44;
        payload.value_28 = 99999.0f;
        if (D_80082FA0 == 1) {
            payload.value_18 = -62.0f;
        } else {
            payload.value_18 = -50.0f;
        }
        payload.value_1C = 0.0f;
        if (D_80082FA0 == 1) {
            payload.value_20 = 0.016129032f;
        } else {
            payload.value_20 = 0.02f;
        }
        // RULE-EXCEPTION: loop form, i = 0 comes before the angle store (0x151CAA50 or $s0,$zero,$zero ahead of swc1 0x68); payload.value_24 = 0.0f as its own statement before the for scores 65
        for (i = 0, payload.value_24 = 0.0f; i < 12; i++) {
            ring = func_1515548C(&spawn, 7, 0, 0, 0x58, 0xFF, 1);
            if (ring != NULL) {
                func_10022EC0(ring + 1, &payload, 0x58);
            }
            payload.value_24 += 0.5235988f;
        }
    }
}

void func_151CAACC(ScreenEffect *arg0, EffectEvent *arg1, u8 arg2) {
    void (*callback)(ScreenEffect *, EffectEvent *, u8);

    if (arg2 == 0x21) {
        // RULE-EXCEPTION: block, the reference ends this arm with its own branch and a second `lbu` of selector (0x40 and 0x44 into
        // the function); without this block's local that branch goes (score 265)
        SightTwinPayload *payload = (SightTwinPayload *)(arg0 + 1);

        if (arg1->subject.object == payload->owner) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        struct127 *actor = arg1->subject.actor;

        if (actor->camera == ((SightTwinPayload *)(arg0 + 1))->owner) {
            func_1516972C(arg0);
        }
    }
    callback = D_8008FC10[((SightTwinPayload *)(arg0 + 1))->selector];
    if (callback != NULL) {
        callback(arg0, arg1, arg2);
    }
}
void *func_10022EC0(void *, const void *, u32);

void func_151CAB78(struct108 *arg0, u8 arg1) {
    struct {
        f32 x;
        f32 y;
        f32 width;
        f32 height;
        u8 type;
        u8 pad11;
        s16 angle;
        s16 flags;
        s16 count;
        s16 color;
        u8 mode;
        u8 arg1;
        u8 arg2;
        u8 arg3;
        u8 time;
        u8 color0;
        u8 color1;
        u8 color2;
        u8 color3;
        u8 color4;
        s32 field24;
        s32 field28;
        s32 field2C;
        s32 field30;
        s32 field34;
        s32 field38;
        s32 field3C;
        u8 field40;
        u8 field41;
        u8 pad42[2];
        u8 field44;
        u8 pad45[0x13];
    } spawn;
    struct {
        struct108 *owner;
        f32 zero;
        f32 scale;
        u8 bytes[2];
        u8 pad[0x4E];
    } payload;
    f32 multiplier;
    s32 mode;
    ScreenEffect *object;

    payload.owner = arg0;
    payload.zero = 0.0f;
    payload.bytes[1] = 0;
    payload.bytes[0] = 0;
    payload.scale = 130.0f;
    if (D_80082FA0 > 0) {
        multiplier = 2.0f;
    } else {
        multiplier = 1.0f;
    }
    spawn.type = 100;
    spawn.angle = 300;
    spawn.height = multiplier * 12.0f;
    spawn.width = spawn.height;
    spawn.flags = (1 << (arg0->viewIndex + 11)) | 0x50;
    spawn.count = 1;
    spawn.color = 255;
    spawn.mode = 7;
    spawn.arg1 = 255;
    spawn.arg2 = 200;
    spawn.time = 130;
    spawn.color0 = 255;
    spawn.color1 = 255;
    spawn.arg3 = 0;
    spawn.color2 = 255;
    spawn.color3 = 255;
    spawn.color4 = 255;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 8;
    spawn.field34 = 0x44;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 10;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.field44 = arg0->viewIndex;
    mode = arg1 ? 4 : 0;
    object = func_1515548C(&spawn, mode, 0, 0, 0x58, 0xFF, 1);
    if (object != 0) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
}
void *func_1515FF74(void *, s32, u8, s32);

typedef struct SightWarpEffect {
    u8 unk_00[0x18];
    u8 unk_18[0x18];
    u8 unk_30[0x480];
} SightWarpEffect;

void func_151CAD28(struct108 *camera, u8 arg1) {
    SightTwinSpawn spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.selector = 0;
    payload.flags = 0;
    spawn.halfHeight = 25.0f;
    spawn.z = 25.0f;
    payload.owner = camera;
    payload.value_04 = 0.0f;
    payload.value_08 = 130.0f;
    if (D_80082FA0 > 0) {
        spawn.texture = 0x72;
    } else {
        spawn.texture = 0x65;
    }
    spawn.lifetime = 300;
    spawn.flags = (1 << (camera->viewIndex + 11)) | 0x50;
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.value_1A = 7;
    spawn.envRed = 0;
    spawn.envGreen = 255;
    spawn.envAlpha = 130;
    spawn.primRed = 255;
    spawn.primGreen = 255;
    spawn.envBlue = 0;
    spawn.primBlue = 255;
    spawn.primAlpha = 255;
    spawn.value_23 = 255;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderMode = 8;
    spawn.combineMode = 0x44;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 10;
    spawn.view = camera->viewIndex;
    SIGHT_SET_CORNER(spawn.flags, 3);
    spawn.x = 25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    // RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CAF48 (lbu $t6,0x107($sp)); plain &= ~6 for corner 0 scores 325, ^=/+= macros score 600/960
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    if (D_800BE616 == 0) {
        struct {
            s8 type, color, flags;
            u8 unk_03;
            s16 time;
            s8 enabled;
            u8 unk_07;
        } icon;
        struct {
            struct108 *owner;
            GameRenderView *screen;
            void *pixels;
            s32 x, y;
        } warp;
        SightWarpEffect *effect;

        warp.owner = camera;
        warp.screen = &D_800BE628[camera->viewIndex];
        warp.x = (s32)(warp.screen->center_x - 12.0f);
        warp.y = (s32)(warp.screen->center_y - 12.0f) * D_800BE620;
        icon.type = 0xE;
        icon.color = -1;
        icon.flags = 1;
        icon.time = 0x12C;
        icon.enabled = 1;
        effect = func_1515FF74(&icon, 0x498, 0xFF, 1);
        if (effect != NULL) {
            warp.pixels = effect->unk_30;
            func_10022EC0(effect->unk_18, &warp, 0x14);
        }
    }
}

typedef struct SightWarpState {
    struct108 *owner;
    GameRenderView *screen;
    u16 *pixels;
    s32 rowOffset;
    s32 columnOffset;
} SightWarpState;

typedef struct SightWarpObject {
    u8 unk_00[0x18];
    SightWarpState warp;
} SightWarpObject;

f32 func_15145A0C(f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void func_151CB110(SightWarpObject *arg0, void *arg1) {
    SightWarpState *state;
    GameRenderView *screen;

    if (D_800BEAC0 != 0 || D_800BEAC1 != 0) {
        return;
    }
    if (D_800BEAC2 != 0) {
        return;
    }
    state = &arg0->warp;
    screen = state->screen;
    {
        s32 row;
        s32 destination;
        s32 source;

        row = 0;
        source = state->rowOffset + state->columnOffset;
        destination = 0;
        do {
            func_10022EC0(state->pixels + destination, (u16 *)arg1 + source, 0x30);
            row++;
            destination += 0x18;
            source += D_800BE620;
        } while (row != 0x18);
    }
    {
        f32 y;
        f32 x;
        f32 radius;
        f32 inverse;
        s32 dst[4];
        f32 blend;

        for (y = -1.0f; y < 0.0f; y += 0.083333336f) {
            radius = func_15145A0C(fabsf(y), 1.0f, 1.0f);
            if (radius) {
                dst[1] = (s32)(screen->center_y + y * 12.0f) * D_800BE620;
                dst[3] = (s32)(screen->center_y - y * 12.0f) * D_800BE620;
                inverse = 1.0f / radius;
                x = -radius;
                while (x < 0.0f) {
                    s32 src[4];
                    f32 weight;

                    blend = func_15145A0C(fabsf(x), radius, inverse) * (1.0f - (1.0f - radius * 0.6693122f));
                    dst[0] = (s32)(screen->center_x + x * 12.0f);
                    dst[2] = (s32)(screen->center_x - x * 12.0f);
                    weight = 1.0f - blend;
                    src[0] = (s32)(x * weight * 12.0f + 12.0f);
                    src[1] = (s32)(y * weight * 12.0f + 12.0f) * 0x18;
                    src[2] = (s32)(12.0f - x * weight * 12.0f);
                    src[3] = (s32)(12.0f - y * weight * 12.0f) * 0x18;
                    *((u16 *)arg1 + dst[1] + dst[0]) = *(state->pixels + src[0] + src[1]);
                    *((u16 *)arg1 + dst[1] + dst[2]) = *(state->pixels + src[2] + src[1]);
                    *((u16 *)arg1 + dst[3] + dst[2]) = *(state->pixels + src[2] + src[3]);
                    *((u16 *)arg1 + dst[3] + dst[0]) = *(state->pixels + src[0] + src[3]);
                    x += 0.083333336f;
                }
            }
        }
    }
}

typedef struct SightEffect {
    u8 pad0[0x18];
    struct108 *owner;
} SightEffect;

void func_151CB49C(SightEffect *arg0, EffectEvent *arg1, u8 arg2) {
    if (arg2 == 0x21) {
        if (arg1->subject.object == arg0->owner) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        struct127 *actor = arg1->subject.actor;

        if (actor->camera == arg0->owner) {
            func_1516972C(arg0);
        }
    }
}

void func_151CB510(ScreenEffect *arg0) {
    f32 temp_fv1;
    f32 var_fv0;
    struct108 *owner;
    SightTwinPayload *var_v0;

    owner = ((SightTwinPayload *)(arg0 + 1))->owner;
    if ((owner->controller->button & 0x2000) &&
        (var_v0 = (SightTwinPayload *)(arg0 + 1),
         (owner->unk3D4->attackDelay == 0))) {
        var_fv0 = var_v0->value_08;
    } else {
        var_fv0 = 0.0f;
        var_v0 = (SightTwinPayload *)(arg0 + 1);
    }
    temp_fv1 = var_v0->value_04;
    var_v0->value_04 += (var_fv0 - temp_fv1) * 0.4f;
    arg0->env[3] = (s8)(u32)var_v0->value_04;
}
typedef struct SightCrosshairPayload {
    struct108 *owner;
    f32 unk4;
    f32 unk8;
    u8 mode;
    u8 arg1;
    u8 side;
    u8 padF;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0x30];
    s8 unk54;
    u8 pad55[3];
} SightCrosshairPayload;

typedef struct SightCrosshairSpawn {
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 texture;
    u8 pad11;
    s16 timer;
    u16 flags;
    s16 fadeTime;
    s16 fadeRate;
    u8 mode;
    u8 envRed;
    u8 envGreen;
    u8 envBlue;
    u8 envAlpha;
    u8 primRed;
    u8 primGreen;
    u8 primBlue;
    u8 primAlpha;
    u8 color4;
    s32 renderFlags;
    s32 geometrySet;
    s32 geometryClear;
    s32 renderMode;
    s32 combineMode;
    s32 renderFlags2;
    s32 renderFlags3;
    u8 primMode;
    u8 envMode;
    u8 pad42[2];
    u8 view;
    u8 pad45[3];
    f32 scaleS;
    f32 scaleT;
    f32 offsetS;
    f32 offsetT;
} SightCrosshairSpawn;

void func_151CB5FC(struct108 *camera, u8 arg1, u8 arg2, s8 arg3, u8 arg4) {
    SightCrosshairSpawn spawn;
    ScreenEffect *object;
    SightCrosshairPayload payload;
    s32 flags;

    payload.unk4 = 255.0f;
    payload.unk8 = 255.0f;
    payload.arg1 = arg1;
    payload.owner = camera;
    if (arg3 == -1) {
        flags = 0;
    } else {
        flags = 4;
    }
    payload.mode = flags;
    payload.unk54 = arg3;
    payload.unk14 = 255.0f;
    spawn.timer = 300;
    spawn.halfWidth = 49.0f;
    payload.unk10 = 0.0f;
    spawn.halfHeight = 18.0f;
    // RULE-EXCEPTION: reuse, flags holds the payload mode and then the spawn bits so the mode lives in $v1 (0x151CB654 move $v1,$zero); a separate mode local takes $v0 and scores 15
    if (arg2) {
        flags = 0x40;
    } else {
        flags = 0;
    }
    spawn.flags = flags | 0x32 | (1 << (camera->viewIndex + 11));
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.mode = 7;
    spawn.envRed = 255;
    spawn.envGreen = 255;
    spawn.envBlue = 255;
    spawn.primRed = 255;
    spawn.primGreen = 255;
    spawn.primBlue = 255;
    spawn.primAlpha = 255;
    spawn.color4 = 255;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderMode = 7;
    spawn.combineMode = 0x22;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 7;
    spawn.view = camera->viewIndex;
    payload.side = 0;
    spawn.envAlpha = 255;
    spawn.texture = 0x7B;
    payload.unk1C = 0.0f;
    spawn.x = 88.0f;
    spawn.y = 91.0f;
    payload.unk18 = D_800AAD6C[3][D_80082FA0 == 1];
    payload.unk20 = D_800AAD94[3][D_80082FA0 == 1];
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    spawn.envAlpha = 0;
    spawn.texture = 0x7C;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    spawn.flags &= 0xFFFD;
    spawn.envAlpha = 255;
    spawn.texture = 0x7B;
    payload.side = 1;
    spawn.x = -88.0f;
    spawn.y = 91.0f;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    spawn.envAlpha = 0;
    spawn.texture = 0x7C;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
}
/* What event code 0x37 carries. */
typedef struct SightSideEvent {
    u8 side;
    u8 unk_01[3];
    struct108 *owner;
} SightSideEvent;

void func_151CB918(ScreenEffect *arg0, SightSideEvent *arg1, u8 arg2) {
    SightCrosshairPayload *payload;

    payload = (SightCrosshairPayload *)(arg0 + 1);
    if ((arg2 == 0x37) && (payload->side == arg1->side) && (payload->owner == arg1->owner)) {
        payload->unk10 = 0.0f;
        payload->mode |= 1;
        payload->unk14 = 0.0f;
    }
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_151CC1D4(ScreenEffect *);

s32 func_151CB970(ScreenEffect *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    s32 temp_t2;
    f32 temp_fv1;
    SightCrosshairPayload *temp_v1;
    f32 current;

    temp_v1 = (SightCrosshairPayload *)(arg0 + 1);
    current = func_151CC1D4(arg0);
    temp_fv1 = (1.0f - (current - temp_v1->unk18) * temp_v1->unk20) * 75.0f;
    if (temp_v1->mode & 1) {
        temp_fa0 = 91.0f + temp_fv1;
        arg0->y = (func_15047D60(temp_v1->unk10) * ((112.0f + temp_fv1) - temp_fa0)) + temp_fa0;
        temp_v1->unk10 = temp_v1->unk10 + (0.505f * D_800BE9A4);
        if (3.1415927f <= temp_v1->unk10) {
            arg0->y = temp_fa0;
            temp_v1->mode = temp_v1->mode & 0xFFFE;
        }
    } else {
        arg0->y = 91.0f + temp_fv1;
    }
    if (temp_v1->arg1 == 2) {
        arg0->y = arg0->y - 20.0f;
    }
    temp_t2 = (u32) temp_v1->unk14 & 0xFF;
    if (arg0->texture == 0x7C) {
        arg0->env[3] = (s8) (0xFF - temp_t2);
    } else {
        arg0->env[3] = temp_t2;
    }
    temp_fv0 = temp_v1->unk14;
    temp_v1->unk14 += (255.0f - temp_fv0) * 0.67600006f;
    return 1;
}
typedef struct SightEffect20 {
    u8 pad0[0x20];
    struct108 *owner;
} SightEffect20;

void func_151CBB6C(SightEffect20 *arg0, EffectEvent *arg1, u8 arg2) {
    if (arg2 == 0x21) {
        if (arg1->subject.object == arg0->owner) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        struct127 *actor = arg1->subject.actor;

        if (actor->camera == arg0->owner) {
            func_1516972C(arg0);
        }
    }
}
void func_1514373C(f32, f32, f32 *, f32 *);

f32 func_151CC1D4(ScreenEffect *);

s32 func_151CBBE0(ScreenEffect *arg0) {
    SightTwinPayload *state = (SightTwinPayload *)(arg0 + 1);
    f32 value;
    f32 offset;

    value = func_151CC1D4(arg0);
    if (value != state->value_28) {
        state->value_28 = value;
        offset = (value - state->value_18) * state->value_20 * 6.283186f;
        func_1514373C(state->value_24 + offset,
                      55.0f, &arg0->x, &arg0->y);
    }
    return 1;
}

s32 func_151CBC60(ScreenEffect *arg0) {
    SightTwinPayload *state = (SightTwinPayload *)(arg0 + 1);
    f32 value;
    f32 base;

    value = func_151CC1D4(arg0);
    if (value != state->value_28) {
        base = state->value_4C;
        state->value_28 = value;
        arg0->halfHeight = base - (value - state->value_18) * state->value_20 * base + 1.0f;
    }
    if (state->flags & 2) {
        state->value_50 -= D_800BE9A4;
        value = state->value_50;
        if (value <= 0.0f) {
            arg0->env[0] = state->color_3C.r;
            arg0->env[1] = state->color_3C.g;
            arg0->env[2] = state->color_3C.b;
            arg0->env[3] = state->color_3C.a;
            state->flags &= ~2;
        } else {
            arg0->env[0] = state->color_3C.r + (state->color_2C.r - state->color_3C.r) * (value * 0.028571429f);
            arg0->env[1] = state->color_3C.g + (state->color_2C.g - state->color_3C.g) * (state->value_50 * 0.028571429f);
            arg0->env[2] = state->color_3C.b + (state->color_2C.b - state->color_3C.b) * (state->value_50 * 0.028571429f);
            arg0->env[3] = state->color_3C.a + (state->color_2C.a - state->color_3C.a) * (state->value_50 * 0.028571429f);
        }
    }
    return 1;
}

f32 func_151CC1D4(ScreenEffect *arg0) {
    SightTwinPayload *state = (SightTwinPayload *)(arg0 + 1);
    f32 value;
    f32 lower;
    f32 upper;

    if (state->flags & 4) {
        f32 scale = D_800C3958[0][state->value_54].unk_28 * 0.01f;

        value = state->value_18 + (state->value_1C - state->value_18) * scale;
        lower = state->value_18;
    } else {
        value = (state->owner->fovOffsetX + state->owner->fovOffsetY) * 0.5f;
        lower = state->value_18;
    }
    if (value < lower) {
        value = lower;
    } else {
        upper = state->value_1C;
        if (upper < value) {
            value = upper;
        }
    }
    return value;
}
void func_151CC290(s32 arg0) {
    s32 sp1C;

    sp1C = arg0;
    func_1515572C(&sp1C, 0x46, arg0);
}
void func_151CC2BC(ScreenEffect *arg0, EffectEvent *arg1, u8 arg2) {
    SightTwinPayload *state;

    state = (SightTwinPayload *)(arg0 + 1);
    if (arg2 == 0x46) {
        if (state->owner == arg1->subject.object) {
            state->flags |= 2;
            state->value_50 = 35.0f;
            arg0->env[0] = (u8)(u32)state->color_2C.r;
            arg0->env[1] = (u8)(u32)state->color_2C.g;
            arg0->env[2] = (u8)(u32)state->color_2C.b;
            arg0->env[3] = (u8)(u32)state->color_2C.a;
        }
    }
}

void func_151CC524(struct108 *camera, u8 envRed, u8 envGreen, u8 envBlue, u8 arg4, u8 arg5) {
    SightTwinSpawn spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    spawn.offsetS = 0.0f;
    spawn.offsetT = 0.0f;
    payload.owner = camera;
    spawn.lifetime = 0x12C;
    payload.value_08 = 130.0f;
    spawn.flags = (1 << (camera->viewIndex + 0xB)) | ((arg4 ? 0x40 : 0) | 0x10 | 0x80 | 0x100 | 0x200);
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.value_1A = 7;
    spawn.envRed = envRed;
    spawn.envGreen = envGreen;
    spawn.envBlue = envBlue;
    spawn.envAlpha = 0x82;
    spawn.primRed = 0xFF;
    spawn.primGreen = 0xFF;
    spawn.primBlue = 0xFF;
    spawn.primAlpha = 0xFF;
    spawn.value_23 = 0xFF;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderMode = 8;
    spawn.combineMode = 0x44;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 0xA;
    spawn.view = camera->viewIndex;
    spawn.texture = 0x9A;
    spawn.x = 0.0f;
    spawn.scaleS = 0.2f;
    spawn.scaleT = 1.0f;
    spawn.z = 28.0f;
    spawn.halfHeight = 4.2f;
    spawn.y = -37.0f;
    object = func_1515548C(&spawn, 9, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    spawn.texture = 0x9B;
    spawn.y = 0.0f;
    spawn.scaleS = 1.0f;
    spawn.scaleT = 0.2f;
    spawn.z = 4.2f;
    spawn.halfHeight = 28.0f;
    spawn.x = -37.0f;
    object = func_1515548C(&spawn, 9, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
}
void func_15145974(void *, f32 *, f32 *);

s32 func_151CC77C(ScreenEffect *arg0) {
    struct108 *owner;
    struct126 *extension;
    struct127 *actor;
    ScreenEffect *saved_arg0;
    f32 sp24;
    f32 sp20;
    f32 scaled;

    // RULE-EXCEPTION: copy, the ROM frame is 56 bytes (addiu $sp,-56); with arg0 throughout it is 48
    saved_arg0 = arg0;
    owner = ((SightTwinPayload *)(arg0 + 1))->owner;
    actor = owner->actor;
    if (actor == NULL) {
        return 0;
    }
    extension = actor->extension;
    if (extension == NULL) {
        return 0;
    }
    func_15145974(&extension->viewDirection, &sp24, &sp20);
    if (saved_arg0->texture == 0x9A) {
        scaled = -(sp24 * 0.0027777778f * 2560.0f);
        saved_arg0->offsetS = 2.0f * scaled;
    } else {
        scaled = sp20 * 0.0027777778f * 2560.0f;
        saved_arg0->offsetT = 2.0f * scaled;
    }
    return 1;
}

void func_151CC840(struct108 *camera, u8 envRed, u8 envGreen, u8 envBlue, u8 arg4, u8 arg5) {
    SightTwinSpawn spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    payload.owner = camera;
    spawn.lifetime = 300;
    payload.value_08 = 130.0f;
    spawn.flags = ((arg4 ? 0x40 : 0) | 0x10) | (1 << (camera->viewIndex + 0xB));
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.value_1A = 7;
    spawn.envRed = envRed;
    spawn.envGreen = envGreen;
    spawn.envBlue = envBlue;
    spawn.envAlpha = 180;
    spawn.primRed = 0xFF;
    spawn.primGreen = 0xFF;
    spawn.primBlue = 0xFF;
    spawn.primAlpha = 0xFF;
    spawn.value_23 = 0xFF;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderMode = 8;
    spawn.combineMode = 0x44;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 0xA;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.view = camera->viewIndex;
    spawn.halfHeight = 12.0f;
    spawn.z = 12.0f;
    spawn.texture = 100;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    spawn.texture = 0x9D;
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.halfHeight = 7.0f;
    spawn.z = 7.0f;
    spawn.x = 55.0f;
    spawn.y = 0.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = -55.0f;
    spawn.y = 0.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    spawn.texture = 0x9C;
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = 0.0f;
    spawn.y = 55.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = 0.0f;
    spawn.y = -55.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    spawn.texture = 0x9E;
    SIGHT_SET_CORNER(spawn.flags, 3);
    spawn.halfHeight = 6.0f;
    spawn.z = 6.0f;
    spawn.x = 44.0f;
    spawn.y = 44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -44.0f;
    spawn.y = 44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -44.0f;
    spawn.y = -44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 44.0f;
    spawn.y = -44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
}
typedef struct SightEffectPayload {
    struct108 *owner;
    f32 zero;
    f32 scale;
    u8 bytes[2];
    u8 pad[0x4E];
} SightEffectPayload;

typedef struct SightEffectSpawn {
    f32 x;
    f32 y;
    f32 width;
    f32 height;
    u8 type;
    u8 pad11;
    s16 angle;
    s16 flags;
    s16 count;
    s16 color;
    u8 mode;
    u8 arg1;
    u8 arg2;
    u8 arg3;
    u8 time;
    u8 color0;
    u8 color1;
    u8 color2;
    u8 color3;
    u8 color4;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    u8 field40;
    u8 field41;
    u8 pad42[2];
    u8 field44;
    u8 pad45[3];
} SightEffectSpawn;

void *func_10022EC0(void *, const void *, u32);

void func_151CCD1C(struct108 *camera, u8 envRed, u8 envGreen, u8 envBlue) {
    SightTwinSpawn spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    payload.owner = camera;
    spawn.lifetime = 0x12C;
    payload.value_08 = 130.0f;
    spawn.flags = (1 << (camera->viewIndex + 0xB)) | 0x50;
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.value_1A = 7;
    spawn.envRed = envRed;
    spawn.envGreen = envGreen;
    spawn.envBlue = envBlue;
    spawn.envAlpha = 0xB4;
    spawn.primRed = 0xFF;
    spawn.primGreen = 0xFF;
    spawn.primBlue = 0xFF;
    spawn.primAlpha = 0xFF;
    spawn.value_23 = 0xFF;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderMode = 8;
    spawn.combineMode = 0x44;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 0xA;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.view = camera->viewIndex;
    spawn.texture = 0xB4;
    spawn.z = 65.0f;
    spawn.halfHeight = 65.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, 0xFF, 1);
    if (object != 0) {
        func_10022EC0(object + 1, &payload, 0x58);
    }
}
void *func_10022EC0(void *, const void *, u32);

void func_151CCE94(struct108 *arg0) {
    SightEffect20 *object;
    struct108 *owner;

    if (D_800BE616 != 0) {
        owner = arg0;
        object = (SightEffect20 *)func_151A4FD0(0, 0, 0, 0xFF, 0, arg0->viewIndex, 1, 4);
        if (object != NULL) {
            func_10022EC0(&object->owner, &owner, sizeof(owner));
        }
    }
}
typedef struct SightPanelColors {
    u8 values[4];
} SightPanelColors;

typedef struct SightPanelPayload {
    struct108 *owner;
    f32 unk4;
    f32 unk8;
    u8 mode;
    u8 side;
    u8 padE[0xA];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    u8 pad24[0x30];
    s8 unk54;
    u8 pad55[3];
} SightPanelPayload;

typedef struct SightPanelSpawn {
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 texture;
    u8 pad11;
    s16 timer;
    u16 flags;
    s16 fadeTime;
    s16 fadeRate;
    u8 mode;
    u8 envRed;
    u8 envGreen;
    u8 envBlue;
    u8 envAlpha;
    u8 primRed;
    u8 primGreen;
    u8 primBlue;
    u8 primAlpha;
    u8 color4;
    s32 renderFlags;
    s32 geometrySet;
    s32 geometryClear;
    s32 renderMode;
    s32 combineMode;
    s32 renderFlags2;
    s32 renderFlags3;
    u8 primMode;
    u8 envMode;
    u8 pad42[2];
    u8 view;
    u8 pad45[3];
    f32 scaleS;
    f32 scaleT;
    f32 offsetS;
    f32 offsetT;
} SightPanelSpawn;

extern SightPanelColors D_8008FC28;

/*
 * The names are the original ones. The ECTS build of func_151CCF08 (0x151B82D0) asks its tuning menu for
 * each value and gives it the text "#define WIDTH %f\n" and so on, with this file's name; the retail
 * values stand in the same places.
 */
#define WIDTH 286.0f
#define HEIGHT 32.0f
#define TOP_POSITION -90.0f
#define BOTTOM_POSITION 92.0f

void func_151CCF08(struct108 *camera, u8 arg1, s8 arg2, u8 arg3) {
    SightPanelSpawn spawn;
    ScreenEffect *object;
    SightPanelPayload payload;
    s32 mode;
    SightPanelColors colors;
    u8 side;
    u8 slot;

    payload.unk1C = 0.0f;
    payload.owner = camera;
    payload.unk4 = 0.0f;
    payload.unk18 = D_800AAD6C[4][D_80082FA0 == 1];
    payload.unk20 = D_800AAD94[4][D_80082FA0 == 1];
    payload.unk8 = 130.0f;
    // RULE-EXCEPTION: once-used copy, the reference merges both arms into $v0 and stores once (sb $v0,144(sp)); storing the select directly scores 745, an unused s32 740, through slot/side 20/417
    mode = (arg2 == -1) ? 0 : 4;
    payload.mode = mode;
    payload.unk54 = arg2;
    spawn.timer = 300;
    spawn.flags = (arg1 ? 0x40 : 0) | 0x20 | 0x10;
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.mode = 7;
    spawn.envRed = 255;
    spawn.envGreen = 255;
    spawn.envBlue = 255;
    spawn.envAlpha = 255;
    spawn.primRed = 255;
    spawn.primGreen = 255;
    spawn.primBlue = 255;
    spawn.primAlpha = 255;
    spawn.color4 = 255;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderMode = 8;
    spawn.combineMode = 0x13;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 0;
    spawn.view = camera->viewIndex;
    spawn.scaleS = 1.0f;
    spawn.scaleT = 1.0f;
    spawn.offsetS = 0.0f;
    spawn.offsetT = 0.0f;
    spawn.halfWidth = WIDTH * 0.25f * 0.5f;
    spawn.halfHeight = HEIGHT * 0.5f;
    for (side = 0; side < 2; side++) {
        colors = D_8008FC28;
        if (side) {
            spawn.y = BOTTOM_POSITION;
        } else {
            spawn.y = TOP_POSITION;
        }
        spawn.flags |= side ? 4 : 0;
        if (side) {
            payload.side = 5;
        } else {
            payload.side = 4;
        }
        for (slot = 0; slot < 4; slot++) {
            spawn.x = slot * (WIDTH * 0.25f) + WIDTH * 0.25f * 0.5f - WIDTH * 0.5f;
            spawn.texture = colors.values[slot];
            object = func_1515548C(&spawn, 0xB, 0, 0, 0x58, arg3, 1);
            if (object != NULL) {
                func_10022EC0(object + 1, &payload, 0x58);
            }
        }
    }
}
f32 func_151CC1D4(ScreenEffect *);                          /* extern */

void func_151CD224(ScreenEffect *arg0) {
    SightTwinPayload *state = (SightTwinPayload *)(arg0 + 1);
    f32 current;
    f32 offset;

    current = func_151CC1D4(arg0);
    offset = (1.0f - (current - state->value_18) * state->value_20) * 75.0f;
    if (state->selector == 5) {
        arg0->y = 92.0f + offset;
    } else if (state->selector == 4) {
        arg0->y = -92.0f - offset;
    }
}

/*
 * This unit's complete .data section, 0x8008FC10-0x8008FC2C plus end-of-object
 * padding to 0x8008FC30: the message callback table indexed by the byte at
 * 0x7D, two zero words and the panel colours.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_8008FC10[])(ScreenEffect *, EffectEvent *, u8) = {
    NULL,
    (void (*)(ScreenEffect *, EffectEvent *, u8))func_151CB918,
    (void (*)(ScreenEffect *, EffectEvent *, u8))func_151CB918,
    func_151CC2BC,
};
/* Not referenced by native code; the definition only reproduces the two zero
 * words between the callback table and the colours. */
s32 D_8008FC20[2] = { 0, 0 };
SightPanelColors D_8008FC28 = { { 0xB5, 0xB6, 0xB7, 0xB8 } };
