#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/effects/effects_sight.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_sight.md
 */

typedef struct Sight71Parameters {
    s16 position[3];
    u8 pad06[2];
    s16 length;
    u8 pad0A[2];
    f32 rotationX, rotationY;
    u8 disabled;
    u8 pad15[3];
    u32 flags, colors, widths;
} Sight71Parameters;

void func_150A8050(void *, f32, f32, f32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
typedef struct Sight8FCCVector { s32 words[3]; } Sight8FCCVector;
typedef struct Sight8FCCDescriptor {
    u8 kind, mode;
    u16 flags;
    s16 lifetime;
    u8 pad6[2];
    s32 callback0, callback1;
    u8 colors[4];
    f32 field14, field18;
    Sight8FCCVector position, direction;
    f32 scales[3];
    u32 options;
    u8 channels[4];
    s32 parameter;
    u8 pad4C[0xC];
} Sight8FCCDescriptor;
typedef struct SightBeamTriangle {
    s16 values[9];
} SightBeamTriangle;

typedef struct SightBeamState {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    Sight71Parameters *target;
    s32 light;
    u8 unk_30[4];
    s32 field34;
    s32 field38;
    struct SightSpawnedEffect *effects0[3];
    struct SightSpawnedEffect *effects1[3];
    f32 field54;
    u8 field58;
    SightBeamTriangle triangle0;
    SightBeamTriangle triangle1;
    s16 field7E;
    s16 field80;
    s16 field82;
    s16 field84;
    u8 flags;
    Sight71Parameters *owner;
    void *area0;
    void *area1;
    u8 field94;
    f32 field98;
    f32 field9C;
} SightBeamState;

typedef struct SightBeamEffect {
    u8 unk_0[0x110];
    SightBeamState beam;
} SightBeamEffect;

SightBeamEffect *func_151C756C(f32 *, s16 *, f32 *, s16 *, Sight71Parameters *, Sight71Parameters *,
                  u8, u8, u8, u8, s16, s16, s16, u8, u8, u8,
                  u8, u8, u8, f32, f32, u8, u8, s32);
extern f32 D_800AAC38, D_800AAC3C;

s32 func_151C71A0(Sight71Parameters *arg0) {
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
    origin.x = arg0->position[0];
    origin.y = arg0->position[1];
    origin.z = arg0->position[2];
    func_150A8050(matrix, arg0->rotationX, arg0->rotationY, 0.0f);
    func_150A7960(matrix, 0.0f, (f32)arg0->length, 0.0f,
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
                  arg0->colors & 0xFF,
                  (arg0->colors & 0xFF00) >> 8,
                  (arg0->colors & 0xFF0000) >> 16,
                  (arg0->flags & 0x01000000) >> 24,
                  arg0->flags & 0xFF,
                  (arg0->flags & 0xFF00) >> 8,
                  (arg0->flags & 0xFF0000) >> 16,
                  (arg0->flags & 0x02000000) >> 25,
                  (arg0->flags & 0x04000000) >> 26,
                  !((arg0->flags & 0x08000000) >> 27),
                  !((arg0->flags & 0x20000000) >> 29),
                  ((arg0->flags & 0x40000000) >> 30) ? 1 : 0,
                  (arg0->flags & 0x10000000) >> 28,
                  (f32)(arg0->widths & 0xFF) * D_800AAC38,
                  (f32)((arg0->widths & 0xFF00) >> 8) * D_800AAC3C,
                  !((arg0->flags & 0x80000000) >> 31), 255, 1);
    return 1;
}


typedef struct SightBeamLight {
    u8 field0;
    u8 field1;
    s16 field2;
    u8 field4;
} SightBeamLight;

void func_1510F800(s32);
void *func_1510FD20(s32, s32);
f32 func_150ADA68(void);
void func_151C9198(struct SightSpawnedEffect **, Sight8FCCVector *, void *, s32, s32, u8, u8, u8, s32);
s32 func_1516284C(u8 *, s32 *, s32, s32, s32, u8, u8, s32, u8, u8, s32);
void *func_1513D4B8(s32, s32, u8, u8, u8, u8, u8, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
s32 func_151C8FCC(s32, Sight8FCCVector *, Sight8FCCVector *, u8, u8, u8, s32, u8, u8, s32);
s32 func_151C87AC(void *, s32, s32, s32, s32, s32, s16 *);
extern s32 D_800BE9F0;
extern u8 D_800A4AA0;

SightBeamEffect *func_151C756C(f32 *start, s16 *triangle0, f32 *end, s16 *triangle1,
                               Sight71Parameters *owner, Sight71Parameters *target, u8 red, u8 green,
                               u8 blue, u8 light, s16 arg10, s16 arg11, s16 arg12, u8 arg13, u8 arg14,
                               u8 arg15, u8 arg16, u8 arg17, u8 arg18, f32 arg19, f32 arg20, u8 arg21,
                               u8 arg22, s32 arg23) {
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
    beam.triangle0 = *(SightBeamTriangle *)triangle0;
    beam.triangle1 = *(SightBeamTriangle *)triangle1;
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
        SightBeamLight lightDesc;

        position[0] = descriptor.scales[0] * 0.5f + start[0];
        position[1] = descriptor.scales[1] * 0.5f + start[1];
        position[2] = descriptor.scales[2] * 0.5f + start[2];
        lightDesc.field0 = 2;
        lightDesc.field1 = 2;
        lightDesc.field2 = 300;
        lightDesc.field4 = 0;
        beam.light = func_1516284C((u8 *)&lightDesc, position, red, green, blue, 0xFF, 0, 0, 0x10,
                                   arg22, arg23);
    } else {
        beam.light = 0;
    }
    descriptor.kind = 0x59;
    descriptor.mode = 6;
    descriptor.flags = 0x5A03;
    descriptor.lifetime = 300;
    descriptor.callback0 = 0;
    descriptor.callback1 = 0;
    descriptor.colors[0] = red;
    descriptor.colors[1] = green;
    descriptor.colors[2] = blue;
    descriptor.colors[3] = 0xFF;
    descriptor.field14 = 0.0f;
    descriptor.field18 = 20.0f;
    descriptor.position = *(Sight8FCCVector *)start;
    descriptor.direction = *(Sight8FCCVector *)end;
    descriptor.options = (D_800BE9F0 == 0x36 ? 0 : 0x02000000) | 0x6C0000 | 0x40000000;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    effect = func_1513D4B8((s32)&descriptor, (s32)&D_800A4AA0, 0x1A, 0, 0, 0x18, 0, 0xA0, arg22, arg23);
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
                state->field34 = func_151C8FCC((s32)effect, (Sight8FCCVector *)&from0,
                                               (Sight8FCCVector *)&to0, red, green, blue,
                                               (s32)beam.area0, arg15, arg22, arg23);
                state->field38 = func_151C8FCC((s32)effect, (Sight8FCCVector *)&from1,
                                               (Sight8FCCVector *)&to1, red, green, blue,
                                               (s32)beam.area1, arg15, arg22, arg23);
            } else {
                state->field34 = 0;
                state->field38 = 0;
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
s32 func_15144B34(s32);
void func_15145548(void *, void *, void *, void *, f32 *);
void func_151D5D60(void *, s16, s32, void **, u8 *);

typedef struct SightBeamVertex {
    s16 x, y, z, flag;
    s16 s, t;
    u8 color[4];
} SightBeamVertex;

typedef struct SightBeamLink {
    u8 pad0[2];
    s16 mask;
} SightBeamLink;

typedef struct SightBeamTexture {
    f32 s, t;
    u8 pad8[0x7E];
    u8 flags;
    u8 pad87[5];
    SightBeamLink *first;
    SightBeamLink *second;
} SightBeamTexture;

typedef struct Func151C7E98Arg0 {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ f32 unk_30;
    /* 0x034 */ f32 unk_34;
    /* 0x038 */ f32 unk_38;
    /* 0x03C */ f32 unk_3C;
    /* 0x040 */ f32 unk_40;
    /* 0x044 */ f32 unk_44;
    /* 0x048 */ f32 unk_48;
    /* 0x04C */ u8 unk_4C[0x74];
    /* 0x0C0 */ u8 unk_C0[0x40];
    /* 0x100 */ u8 unk_100[0x10];
    /* 0x110 */ SightBeamTexture unk_110;
} Func151C7E98Arg0;

void *func_151C7E98(void *arg0, s16 arg1) {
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
    SightBeamTexture *texture;

    texture = &((Func151C7E98Arg0 *)arg0)->unk_110;
    if (!(*((u8 *)arg0 + 0x196) & 2)) {
        return NULL;
    }
    if (texture->flags & 4) {
        if (!(texture->first->mask & (1 << arg1)) && !(texture->second->mask & (1 << arg1))) {
            return NULL;
        }
    }
    func_151D5D60(((Func151C7E98Arg0 *)arg0)->unk_100, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(*(u8 **)((u8 *)arg0 + arg1 * 4 + 0x100), ((Func151C7E98Arg0 *)arg0)->unk_C0, 0x40);
            func_10022EC0(*(u8 **)((u8 *)arg0 + arg1 * 4 + 0x100) + 0x40, ((Func151C7E98Arg0 *)arg0)->unk_C0, 0x40);
        }
    } else {
        return NULL;
    }
    camera = (Vec3f *)func_15144B34(arg1);
    delta.x = ((Func151C7E98Arg0 *)arg0)->unk_40 - ((Func151C7E98Arg0 *)arg0)->unk_34;
    delta.y = ((Func151C7E98Arg0 *)arg0)->unk_44 - ((Func151C7E98Arg0 *)arg0)->unk_38;
    delta.z = ((Func151C7E98Arg0 *)arg0)->unk_48 - ((Func151C7E98Arg0 *)arg0)->unk_3C;
    func_15145548((u8 *)&((Func151C7E98Arg0 *)arg0)->unk_34, &delta, camera, &point, NULL);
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
        scale = ((Func151C7E98Arg0 *)arg0)->unk_30 / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = (s32)(((Func151C7E98Arg0 *)arg0)->unk_40 - nx);
    vertices->y = (s32)(((Func151C7E98Arg0 *)arg0)->unk_44 - ny);
    vertices->z = (s32)(((Func151C7E98Arg0 *)arg0)->unk_48 - nz);
    vertices->s = (s32)texture->s;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(((Func151C7E98Arg0 *)arg0)->unk_34 - nx);
    vertices->y = (s32)(((Func151C7E98Arg0 *)arg0)->unk_38 - ny);
    vertices->z = (s32)(((Func151C7E98Arg0 *)arg0)->unk_3C - nz);
    vertices->s = (s32)texture->t;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(((Func151C7E98Arg0 *)arg0)->unk_34 + nx);
    vertices->y = (s32)(((Func151C7E98Arg0 *)arg0)->unk_38 + ny);
    vertices->z = (s32)(((Func151C7E98Arg0 *)arg0)->unk_3C + nz);
    vertices->s = (s32)texture->t;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(((Func151C7E98Arg0 *)arg0)->unk_40 + nx);
    vertices->y = (s32)(((Func151C7E98Arg0 *)arg0)->unk_44 + ny);
    vertices->z = (s32)(((Func151C7E98Arg0 *)arg0)->unk_48 + nz);
    vertices->s = (s32)texture->s;
    vertices->flag = 0;
    return result;
}
typedef struct SightOscillation {
    f32 x, y, centerX, centerY, radiusX, radiusY;
    f32 angleX, angleY, speedX, speedY;
    u8 pad28[4];
    void *animation;
    u8 pad30[0x10];
    void *objects[5];
    f32 phase;
    u8 alternate;
    u8 pad59[0x25];
    s16 activeTime;
    u8 pad80[2];
    s16 timer, period;
    u8 flags;
    u8 pad87;
    void *secondary;
    u8 pad8C[0xC];
    f32 brightnessAngle, brightnessSpeed;
} SightOscillation;

f32 func_150AD78C(f32);
f32 func_15144B68(f32);
extern f32 D_800BE9A4, D_800AAC50, D_800AAC54;
extern s32 D_800BE9E4;

typedef struct Func151C82D0Object {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ u8 unk_18[0x48];
    /* 0x60 */ u32 unk_60;
} Func151C82D0Object;

typedef struct Func151C82D0Arg0 {
    /* 0x000 */ u8 unk_00[0x5C];
    /* 0x05C */ u8 unk_5C;
    /* 0x05D */ u8 unk_5D[0xB3];
    /* 0x110 */ SightOscillation unk_110;
} Func151C82D0Arg0;

typedef struct Func151C82D0Object1 {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ u32 unk_60;
} Func151C82D0Object1;

typedef struct Func151C82D0Object2 {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ u32 unk_60;
} Func151C82D0Object2;

typedef struct Func151C82D0Object3 {
    /* 0x00 */ u8 unk_00[0x60];
    /* 0x60 */ u32 unk_60;
} Func151C82D0Object3;

typedef struct Func151C82D0ObjectUnk14 {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
} Func151C82D0ObjectUnk14;

s32 func_151C82D0(void *arg0) {
    SightOscillation *state = &((Func151C82D0Arg0 *)arg0)->unk_110;
    s16 period;
    void *object;
    void *object1;
    void *object2;
    void *object3;

    if (state->flags & 1) {
        period = state->period;
        state->timer += D_800BE9E4;
        while (state->timer >= period) {
            state->timer -= period;
        }
        if (state->timer < state->activeTime) {
            state->flags |= 2;
        } else {
            state->flags &= 0xFFFD;
        }
    }
    if (state->flags & 2) {
        state->angleX += state->speedX * D_800BE9A4;
        state->angleY += state->speedY * D_800BE9A4;
        state->angleX = func_15144B68(state->angleX);
        state->angleY = func_15144B68(state->angleY);
        state->x = func_150AD78C(state->angleX) * state->radiusX + state->centerX;
        state->y = func_150AD78C(state->angleY) * state->radiusY + state->centerY;
        object = state->animation;
        if (object != NULL) {
            ((Func151C82D0ObjectUnk14 *)((Func151C82D0Object *)object)->unk_14)->unk_09 = 0;
        }
        object = state->secondary;
        if (object != NULL && (state->flags & 0x10)) {
            *(u8 *)&((Func151C82D0Object *)object)->unk_14 = 0;
        }
    } else {
        object = state->animation;
        if (object != NULL) {
            ((Func151C82D0ObjectUnk14 *)((Func151C82D0Object *)object)->unk_14)->unk_09 = 1;
        }
        object = state->secondary;
        if (object != NULL) {
            *(u8 *)&((Func151C82D0Object *)object)->unk_14 = 1;
        }
    }
    state->phase += D_800AAC50 * D_800BE9A4;
    while (state->phase > 1.0f) {
        if (state->flags & 2) {
            state->alternate ^= 1;
        }
        state->phase -= 1.0f;
    }
    if (state->alternate != 0) {
        object = state->objects[0];
        ((Func151C82D0Object *)object)->unk_60 &= 0xFFFDFFFF;
        object1 = state->objects[1];
        ((Func151C82D0Object1 *)object1)->unk_60 |= 0x20000;
        object2 = state->objects[3];
        ((Func151C82D0Object2 *)object2)->unk_60 &= 0xFFFDFFFF;
        object3 = state->objects[4];
        ((Func151C82D0Object3 *)object3)->unk_60 |= 0x20000;
    } else {
        object = state->objects[0];
        ((Func151C82D0Object *)object)->unk_60 |= 0x20000;
        object1 = state->objects[1];
        ((Func151C82D0Object1 *)object1)->unk_60 &= 0xFFFDFFFF;
        object2 = state->objects[3];
        ((Func151C82D0Object2 *)object2)->unk_60 |= 0x20000;
        object3 = state->objects[4];
        ((Func151C82D0Object3 *)object3)->unk_60 &= 0xFFFDFFFF;
    }
    if (state->flags & 8) {
        ((Func151C82D0Arg0 *)arg0)->unk_5C = (u32)(func_150AD78C(state->brightnessAngle) * 112.5f + D_800AAC54);
        state->brightnessAngle = func_15144B68(state->brightnessAngle + state->brightnessSpeed * D_800BE9A4);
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
s32 func_151C87E0(u8 *, void *);
void func_151C899C();

void func_151C86AC(void *arg0, void *arg1, u8 arg2) {
    u8 *state = (u8 *)arg0 + 0x110;

    switch (arg2) {
    case 0x20:
        if ((state[0x86] & 0x10) && *(s32 *)(state + 0x28) == *(s32 *)((u8 *)arg1 + 4) &&
            func_151C87E0(*(u8 **)arg1, arg0) != 0) {
            func_151C899C(*(s32 *)arg1, arg0);
        }
        break;
    case 0x3A:
        if (*(s32 *)(state + 0x28) == *(s32 *)arg1) {
            switch (*((u8 *)arg1 + 4)) {
            case 0:
                state[0x86] |= 2;
                break;
            case 1:
                state[0x86] &= 0xFFFD;
                break;
            case 2:
                func_151C899C(0, arg0);
                break;
            }
        }
        break;
    }
}
typedef struct Func151C87ACTempV0 {
    /* 0x00 */ u8 unk_00[0x86];
    /* 0x86 */ u8 unk_86;
} Func151C87ACTempV0;

typedef struct Func151C87ACArg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
} Func151C87ACArg0;

s32 func_151C87AC(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    void *temp_v0;

    temp_v0 = ((Func151C87ACArg0 *)arg0)->unk_18;
    if (!(((Func151C87ACTempV0 *)temp_v0)->unk_86 & 2)) {
        *arg6 = 0;
    }
    return 0;
}
extern u8 *D_800D1C90[];
void func_1507C3E0(void *, s16 *, s16 *, s16 *);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
s32 func_151451F0(void *, void *, Vec3f *, f32, f32, Vec3f *, Vec3f *, f32 *, f32 *);

typedef struct Func151C87E0Arg0 {
    /* 0x000 */ u8 unk_00[0x4];
    /* 0x004 */ u8 unk_04;
    /* 0x005 */ u8 unk_05[0xF];
    /* 0x014 */ f32 unk_14;
    /* 0x018 */ f32 unk_18;
    /* 0x01C */ f32 unk_1C;
    /* 0x020 */ u8 unk_20[0x12C];
    /* 0x14C */ f32 unk_14C;
} Func151C87E0Arg0;

typedef struct Func151C87E0Arg1 {
    /* 0x00 */ u8 unk_00[0x34];
    /* 0x34 */ f32 unk_34;
    /* 0x38 */ f32 unk_38;
    /* 0x3C */ f32 unk_3C;
    /* 0x40 */ f32 unk_40;
    /* 0x44 */ f32 unk_44;
    /* 0x48 */ f32 unk_48;
} Func151C87E0Arg1;

s32 func_151C87E0(u8 *arg0, void *arg1) {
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

    if ((((Func151C87E0Arg0 *)arg0)->unk_04 < 0xBB) && (((Func151C87E0Arg0 *)arg0)->unk_04 != 0xFF)) {
        radius = ((Func151C87E0Arg0 *)arg0)->unk_14C * (f32)*(s16 *)(D_800D1C90[((Func151C87E0Arg0 *)arg0)->unk_04] + 0x1A);
    } else {
        radius = 50.0f;
    }
    func_1507C3E0(arg0, &height, &width, &depth);
    sample = height;
    if (sample == 0.0f) {
        return 0;
    }
    half = sample * 0.5f;
    ratio = radius / half;
    start.x = ((Func151C87E0Arg0 *)arg0)->unk_14;
    start.y = ((Func151C87E0Arg0 *)arg0)->unk_18 + half;
    start.z = ((Func151C87E0Arg0 *)arg0)->unk_1C;
    clipped.x = ((Func151C87E0Arg1 *)arg1)->unk_34;
    clipped.y = ((((Func151C87E0Arg1 *)arg1)->unk_38 - start.y) * ratio) + start.y;
    clipped.z = ((Func151C87E0Arg1 *)arg1)->unk_3C;
    endX = ((Func151C87E0Arg1 *)arg1)->unk_40;
    endY = ((((Func151C87E0Arg1 *)arg1)->unk_44 - start.y) * ratio) + start.y;
    endZ = ((Func151C87E0Arg1 *)arg1)->unk_48;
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
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_1514FBFC(void *, u8, s32);
extern s32 D_800AAC30[];
extern u8 D_1000EC24[];

typedef struct SightBurstTriangle {
    s16 values[9];
} SightBurstTriangle;

typedef struct Func151C899CState {
    /* 0x00 */ u8 unk_00[0x5A];
    /* 0x5A */ SightBurstTriangle unk_5A;
    /* 0x6C */ SightBurstTriangle unk_6C;
    /* 0x7E */ u8 unk_7E[0x16];
    /* 0x94 */ u8 unk_94;
} Func151C899CState;

typedef struct Func151C899CArg1 {
    /* 0x000 */ u8 unk_00[0x1];
    /* 0x001 */ u8 unk_01;
    /* 0x002 */ u8 unk_02[0xA];
    /* 0x00C */ u8 unk_0C;
    /* 0x00D */ u8 unk_0D[0x27];
    /* 0x034 */ Vec3f unk_34;
    /* 0x040 */ Vec3f unk_40;
    /* 0x04C */ Vec3f unk_4C;
    /* 0x058 */ u8 unk_58[0xB8];
    /* 0x110 */ u8 unk_110[0x4];
} Func151C899CArg1;

typedef struct Func151C899CArg0 {
    /* 0x000 */ u8 unk_00[0x318];
    /* 0x318 */ u8 *unk_318;
} Func151C899CArg0;

typedef struct Func151C899CArg0Unk318 {
    /* 0x000 */ u8 unk_00[0x23D];
    /* 0x23D */ u8 unk_23D;
} Func151C899CArg0Unk318;

void func_151C899C(void *arg0, void *arg1) {
    typedef struct {
        s32 field00, field04;
        Vec3f position;
        f32 field14, field18, field1C, field20, field24, field28;
        s32 field2C, field30;
        f32 field34, field38, field3C, field40;
        s16 fields44[6];
        s8 field50;
    } Config;
    u8 *state = ((Func151C899CArg1 *)arg1)->unk_110;
    struct {
        Vec3f velocity;
        SightBurstTriangle triangle;
        f32 scale;
        Config config;
    } burst;
    s32 position[3];
    struct {
        u8 kind;
        s8 field1;
        s16 field2;
        s8 field4;
    } light;
    struct {
        s8 field0;
        s16 field2;
        s8 field4;
        s8 field5;
        s8 field6;
    } event;

    burst.scale = 491.0f;
    burst.config.field14 = 0.0605f;
    burst.config.field18 = 0.0523f;
    burst.config.field1C = 30.0f;
    burst.config.field20 = 83.0f;
    burst.config.field00 = 5;
    burst.config.field04 = 3;
    burst.config.field2C = 5;
    burst.config.field30 = 4;
    burst.config.fields44[0] = 0x12;
    burst.config.fields44[1] = 9;
    burst.config.fields44[2] = 0x64;
    burst.config.fields44[3] = 0x64;
    burst.config.fields44[4] = 0xC;
    burst.config.fields44[5] = 0xF;
    burst.config.field50 = 0;
    burst.config.field24 = 211.0f;
    burst.config.field28 = 150.0f;
    burst.config.field34 = 21.0f;
    burst.config.field38 = 0.698f;
    burst.config.field3C = -0.44500002f;
    burst.config.field40 = 0.441f;
    burst.config.position = ((Func151C899CArg1 *)arg1)->unk_34;
    burst.velocity = ((Func151C899CArg1 *)arg1)->unk_4C;
    burst.triangle = ((Func151C899CState *)state)->unk_5A;
    func_1514FBFC(&burst, ((Func151C899CArg1 *)arg1)->unk_0C, ((Func151C899CArg1 *)arg1)->unk_01);
    burst.config.position = ((Func151C899CArg1 *)arg1)->unk_40;
    burst.velocity.x = -*(f32 *)((u8 *)arg1 + 0x4C);
    burst.velocity.y = -*(f32 *)((u8 *)arg1 + 0x50);
    burst.velocity.z = -*(f32 *)((u8 *)arg1 + 0x54);
    burst.triangle = ((Func151C899CState *)state)->unk_6C;
    func_1514FBFC(&burst, ((Func151C899CArg1 *)arg1)->unk_0C, ((Func151C899CArg1 *)arg1)->unk_01);
    position[0] = *(f32 *)((u8 *)arg1 + 0x34);
    position[1] = *(f32 *)((u8 *)arg1 + 0x38);
    position[2] = *(f32 *)((u8 *)arg1 + 0x3C);
    light.kind = 3;
    light.field1 = -1;
    light.field2 = (func_150ADA20() % 9) + 0x11;
    light.field4 = 0;
    func_151602C0((u8 *)&light, position, (func_150ADA20() % 9) + 5, 0xFF, 0x59, 0, 0xFF, 0, 0,
                  ((Func151C899CArg1 *)arg1)->unk_0C, ((Func151C899CArg1 *)arg1)->unk_01);
    position[0] = *(f32 *)((u8 *)arg1 + 0x40);
    position[1] = *(f32 *)((u8 *)arg1 + 0x44);
    position[2] = *(f32 *)((u8 *)arg1 + 0x48);
    func_151602C0((u8 *)&light, position, (func_150ADA20() % 9) + 5, 0xFF, 0x59, 0, 0xFF, 0, 0,
                  ((Func151C899CArg1 *)arg1)->unk_0C, ((Func151C899CArg1 *)arg1)->unk_01);
    func_150E7FEC((func_150ADA68() * 101.0f) + 55.0f, ((func_150ADA20() % 66) + 0xBE) & 0xFF,
                  (s32)(state + 0x5A), (s32)((u8 *)&((Func151C899CArg1 *)arg1)->unk_34), -1, 1, 1, 0, 0, 0, ((Func151C899CArg1 *)arg1)->unk_0C, 0);
    func_150E7FEC((func_150ADA68() * 101.0f) + 55.0f, ((func_150ADA20() % 66) + 0xBE) & 0xFF,
                  (s32)(state + 0x6C), (s32)((u8 *)&((Func151C899CArg1 *)arg1)->unk_40), -1, 1, 1, 0, 0, 0, ((Func151C899CArg1 *)arg1)->unk_0C, 0);
    if (arg0 != NULL) {
        func_15164F0C(2, ((Func151C899CArg0Unk318 *)((Func151C899CArg0 *)arg0)->unk_318)->unk_23D, NULL, ((Func151C899CArg1 *)arg1)->unk_0C,
                      ((Func151C899CArg1 *)arg1)->unk_01);
        event.field0 = 1;
        event.field2 = 0x28;
        event.field5 = 1;
        event.field4 = 8;
        event.field6 = -1;
        func_151D8868(&event.field0, 0, 0xFF, 0);
    }
    if (arg0 != NULL) {
        func_1505D024(arg0, D_800AAC30[((Func151C899CState *)state)->unk_94], 0, -1);
    }
    func_10010F88(0x2F5, 0x7FFF, (s16)(func_150ADA20() % 500), 0, 0, *(f32 *)((u8 *)arg1 + 0x34),
                  *(f32 *)((u8 *)arg1 + 0x38), *(f32 *)((u8 *)arg1 + 0x3C), 0x7D0, 0x898);
    func_1000FA64(0x2F6, *(f32 *)((u8 *)arg1 + 0x40), *(f32 *)((u8 *)arg1 + 0x44), *(f32 *)((u8 *)arg1 + 0x48),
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
                  u8 arg3, u8 arg4, u8 arg5, s32 arg6, u8 arg7,
                  u8 arg8, s32 arg9) {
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
    descriptor.kind = 0x15;
    descriptor.flags = 0x3403;
    descriptor.lifetime = 0x12C;
    descriptor.callback0 = 0;
    descriptor.callback1 = 0;
    descriptor.colors[0] = arg3;
    descriptor.colors[1] = arg4;
    descriptor.colors[2] = arg5;
    descriptor.colors[3] = 0xFF;
    descriptor.field14 = 0.0f;
    descriptor.field18 = 0.0f;
    descriptor.scales[0] = 1.0f;
    descriptor.scales[1] = 1.0f;
    descriptor.scales[2] = 1.0f;
    descriptor.options = (arg7 ? 0x01000000 : 0) | 0x024D2006 | 0x40000000;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    descriptor.mode = 3;
    parameters.states[0] = 0;
    parameters.states[1] = 0;
    parameters.states[2] = 0;
    parameters.states[3] = 0;
    parameters.multiplier = 1.0f;
    parameters.states[4] = 0;
    descriptor.parameter = arg6;
    parameters.values[8] = 0.000001f;
    result = func_151407D0(&parameters, 100, &descriptor, 0, 0, 0, 0, 1, arg8, arg9);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x170), &owner, 4);
    }
    return result;
}
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
s32 func_15144E80(void *, void *, void *, void *);
void func_15145974(void *, f32 *, f32 *);
extern f32 D_800AAC7C;

/* func_1513264C copies all 0x7C bytes into the spawned effect. */
typedef struct SightSpawnDescriptor {
    f32 scale0, scale1, field08, field0C;
    f32 pitch, yaw, roll;
    f32 scale[3];
    Sight8FCCVector position;
    f32 motion[7];
    s32 flags;
    s16 lifetime, kind;
    s8 field58;
    u8 pad59[3];
    s32 owner;
    u8 channels[8];
    s8 field68, field69, field6A;
    u8 pad6B;
    s32 field6C;
    s8 field70;
    u8 pad71;
    s16 field72, field74;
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

typedef struct SightSpawnedEffect {
    u8 pad0[0x90];
    u8 unk_90[2][0x40];
    u8 pad110[0x60];
    u8 unk_170[0x14];
} SightSpawnedEffect;

void func_151C9198(SightSpawnedEffect **arg0, Sight8FCCVector *arg1,
                   void *arg2, s32 arg3, s32 arg4, u8 arg5, u8 arg6, u8 arg7, s32 arg8) {
    Sight8FCCVector vector0, vector1, vector2;
    SightSpawnDescriptor descriptor;
    SightSpawnedEffect *result;
    SightSpawnCommands commands;
    s32 i;

    if (func_15144E80(arg2, &vector0, &vector1, &vector2) != 0) {
        func_15145974(&vector2, &descriptor.yaw, &descriptor.pitch);
        descriptor.scale0 = 1.0f;
        descriptor.scale1 = 1.0f;
        descriptor.scale[0] = 1.0f;
        descriptor.scale[1] = 1.0f;
        descriptor.scale[2] = 1.0f;
        descriptor.field0C = D_800AAC7C;
        descriptor.pitch += 90.0f;
        descriptor.field08 = D_800AAC7C;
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
        descriptor.field58 = 0;
        descriptor.owner = arg4;
        descriptor.channels[0] = 0xFF;
        descriptor.channels[1] = 0;
        descriptor.channels[2] = 0;
        descriptor.channels[3] = 0;
        descriptor.channels[4] = 0;
        descriptor.channels[5] = 0;
        descriptor.channels[6] = 0;
        descriptor.channels[7] = 0;
        descriptor.field68 = 2;
        descriptor.field6A = 0;
        descriptor.field6C = 0;
        descriptor.field70 = 0;
        descriptor.field72 = 1;
        descriptor.field74 = 0xFF;
        descriptor.field69 = -1;
        result = func_15132A4C(&descriptor, 3, 0xFF, 0, arg7, arg8);
        arg0[0] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                func_15133760((s32)arg0[0]->unk_90[i], (struct Game15F680TransformState *)arg0[0]);
            }
        }
        descriptor.field69 = 2;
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
        descriptor.field68 = 0;
        result = func_15132A4C(&descriptor, 3, 0xFF, 0x14, arg7, arg8);
        arg0[1] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                func_15133760((s32)arg0[1]->unk_90[i], (struct Game15F680TransformState *)arg0[1]);
            }
            func_10022EC0(arg0[1]->unk_170, &commands, 0x14);
        }
        descriptor.kind = 0x38;
        if (arg5) {
            commands.entries[0].id = 0x89;
            commands.entries[1].id = 0x8A;
        } else {
            commands.entries[0].id = 0x8D;
            commands.entries[1].id = 0x8E;
        }
        result = func_15132A4C(&descriptor, 3, 0xFF, 0x14, arg7, arg8);
        arg0[2] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                func_15133760((s32)arg0[2]->unk_90[i], (struct Game15F680TransformState *)arg0[2]);
            }
            func_10022EC0(arg0[2]->unk_170, &commands, 0x14);
        }
    }
}
void func_1000FD38(void *, void *, s32);

typedef struct Func151C94D4Arg0 {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ u8 unk_110[0x4];
} Func151C94D4Arg0;

typedef struct Func151C94D4State {
    /* 0x00 */ u8 unk_00[0x2C];
    /* 0x2C */ void *unk_2C;
    /* 0x30 */ u8 unk_30[0x4];
    /* 0x34 */ void *unk_34;
    /* 0x38 */ void *unk_38;
    /* 0x3C */ void *unk_3C;
    /* 0x40 */ void *unk_40;
    /* 0x44 */ void *unk_44;
    /* 0x48 */ void *unk_48;
    /* 0x4C */ void *unk_4C;
    /* 0x50 */ void *unk_50;
} Func151C94D4State;

void func_151C94D4(void *arg0) {
    u8 *state = ((Func151C94D4Arg0 *)arg0)->unk_110;

    if (*(s32 *)&((Func151C94D4State *)state)->unk_2C != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_2C);
        func_1000FD38((void *)func_151C87AC, state, 0);
    }
    if (((Func151C94D4State *)state)->unk_34 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_34);
    }
    if (((Func151C94D4State *)state)->unk_38 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_38);
    }
    if (((Func151C94D4State *)state)->unk_3C != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_3C);
    }
    if (((Func151C94D4State *)state)->unk_40 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_40);
    }
    if (((Func151C94D4State *)state)->unk_44 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_44);
    }
    if (((Func151C94D4State *)state)->unk_48 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_48);
    }
    if (((Func151C94D4State *)state)->unk_4C != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_4C);
    }
    if (((Func151C94D4State *)state)->unk_50 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_50);
    }
    func_1513CA6C((void *)arg0);
}

typedef struct Func151C95D8Arg0 {
    /* 0x000 */ u8 unk_00[0x110];
    /* 0x110 */ u8 unk_110[0x4];
} Func151C95D8Arg0;

void func_151C95D8(void *arg0) {
    u8 *state = ((Func151C95D8Arg0 *)arg0)->unk_110;

    if (*(s32 *)&((Func151C94D4State *)state)->unk_2C != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_2C);
        func_1000FD38((void *)func_151C87AC, state, 0);
    }
    if (((Func151C94D4State *)state)->unk_34 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_34);
    }
    if (((Func151C94D4State *)state)->unk_38 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_38);
    }
    if (((Func151C94D4State *)state)->unk_3C != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_3C);
    }
    if (((Func151C94D4State *)state)->unk_40 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_40);
    }
    if (((Func151C94D4State *)state)->unk_44 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_44);
    }
    if (((Func151C94D4State *)state)->unk_48 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_48);
    }
    if (((Func151C94D4State *)state)->unk_4C != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_4C);
    }
    if (((Func151C94D4State *)state)->unk_50 != 0) {
        func_1516972C(((Func151C94D4State *)state)->unk_50);
    }
    func_1513CAA0((void *)arg0);
}
typedef struct Func151C96DCArg0 {
    /* 0x000 */ u8 unk_00[0x170];
    /* 0x170 */ s32 unk_170;
} Func151C96DCArg0;

s32 func_151C96DC(void *arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = ((Func151C96DCArg0 *)arg0)->unk_170;
    temp_v0 += 0x110;
    if (*(u8 *)(temp_v0 + 0x86) & 2) {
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

typedef struct EffectsSightActor {
    u8 pad0[0x14];
    f32 x;
    u8 pad18[4];
    f32 z;
    u8 pad20[0x160];
    f32 y;
} EffectsSightActor;

s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_150E7FEC(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);
f32 func_150ADA68(void);
s32 func_15046C80(f32 *, u16, f32, void *);
void func_1504715C(EffectsSightTransform *, EffectsSightActor *);
void func_150E83AC(void *, s16, u8, s32);
void func_15136C3C(void *, u8, u8, u8, u8, u8, u8, s32);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);
void func_151D5334(void *, f32, f32, f32, u8, u8, s32);
void func_151D5514(void *, u8, s32);

void func_151C9740(EffectsSightActor *arg0, u8 arg1, s32 arg2) {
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
    origin.x = arg0->x;
    origin.y = *(f32 *)((u8 *)arg0 + 0x18) + 135.0f;
    origin.z = arg0->z;
    hit = 0;
    airborne = *(f32 *)((u8 *)arg0 + 0x2D8) != 0.0f;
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
    func_151D5404(&origin, 506.0f, 1013.0f, 0.000987166888f, 0xF, 0x14, arg1, arg2);
    func_151D5334(&origin, 506.0f, 1013.0f, 0.000987166888f, 5, arg1, arg2);
    func_151D5514(&origin, arg1, arg2);
    func_151D3FF4(&origin.x, arg1, arg2);
    func_150E83AC(hit ? &impact.x : &origin.x, (s16)(func_150ADA20() % 62U + 0x78), arg1, arg2);
    func_151541B8(&origin, 2.0f * func_150ADA68() + 8.0f, 2.4641099f,
        (f32)(func_150ADA20() % 56U + 0xC8), 0.0f, arg1, arg2);
    if (!airborne) {
        func_15136C3C(arg0, 0, 0, 1, 0, 0, arg1, arg2);
    }
    func_10010F88(0x60D, 0x7D00, 0, 0, 0, (s32)origin.x,
        (s32)origin.y, (s32)origin.z, 0x1F4, 0x3E8);
    if (airborne) {
        func_151C9AC0(arg0, arg1, arg2);
    }
}


void func_1504715C(EffectsSightTransform *, EffectsSightActor *);
void func_151ABE40(Vec3f *, EffectsSightTransform *, s32, s32, s32);

void func_151C9AC0(EffectsSightActor *arg0, u8 arg1, s32 arg2) {
    Vec3f position;
    EffectsSightTransform transform;

    position.x = arg0->x;
    position.y = arg0->y + 2.0f;
    position.z = arg0->z;
    func_1504715C(&transform, arg0);
    func_151ABE40(&position, &transform, 2, arg1, arg2);
}
typedef struct Func151C9B30TempV0 {
    /* 0x00 */ u8 unk_00[0x6F];
    /* 0x6F */ u8 unk_6F;
} Func151C9B30TempV0;

typedef struct Func151C9B30Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ void *unk_18;
} Func151C9B30Arg0;

typedef struct Func151C9B30Arg0Unk14 {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ u8 unk_09;
} Func151C9B30Arg0Unk14;

s32 func_151C9B30(void *arg0) {
    void *temp_v0 = ((Func151C9B30Arg0 *)arg0)->unk_18;

    if (((Func151C9B30TempV0 *)temp_v0)->unk_6F == 0) {
        ((Func151C9B30Arg0Unk14 *)((Func151C9B30Arg0 *)arg0)->unk_14)->unk_09 = 0;
    } else {
        ((Func151C9B30Arg0Unk14 *)((Func151C9B30Arg0 *)arg0)->unk_14)->unk_09 = 1;
    }
    return 1;
}
typedef struct Func151C9B64TempV0 {
    /* 0x00 */ u8 unk_00[0x6F];
    /* 0x6F */ u8 unk_6F;
} Func151C9B64TempV0;

typedef struct Func151C9B64Arg0 {
    /* 0x000 */ u8 unk_00[0x58];
    /* 0x058 */ s32 unk_58;
    /* 0x05C */ u8 unk_5C[0x12C];
    /* 0x188 */ void *unk_188;
} Func151C9B64Arg0;

s32 func_151C9B64(void *arg0, s8 *arg1) {
    s32 var_v0;
    s32 temp_t7;
    void *temp_v0;

    var_v0 = 1;
    temp_t7 = 1;
    temp_v0 = ((Func151C9B64Arg0 *)arg0)->unk_188;
    if (((Func151C9B64TempV0 *)temp_v0)->unk_6F == 0) {
        *arg1 = temp_t7;
    } else {
        ((Func151C9B64Arg0 *)arg0)->unk_58 = ((Func151C9B64Arg0 *)arg0)->unk_58 & ~2;
        *arg1 = 0;
    }
    return var_v0;
}
struct SightSpawnOwner;
void func_151CA6A0(u8 *, u8);
void func_151CAD28(u8 *, u8);
void func_151CCE94(struct SightSpawnOwner *);
void func_151CCD1C(void *, u8, u8, u8);
void func_151C9DE8(s32, u8, s8, u8, s32);
void func_151CAB78(u8 *, u8);
extern u8 D_800CBFA8[];
extern s32 D_80082FA0;
extern s32 D_800BE9F0;
void func_151C9F38(s32, u8, u8, s8, u8);
void func_151CB5FC(s32, u8, u8, s8, u8);
void func_151CC524(s32, u8, u8, u8, u8, u8);
void func_151CC840(s32, u8, u8, u8, u8, u8);
void func_151C9ED4(void *);

typedef struct Func151C9BA0Arg0 {
    /* 0x000 */ u8 unk_00[0x3D0];
    /* 0x3D0 */ u8 *unk_3D0;
} Func151C9BA0Arg0;

void func_151C9BA0(u8 *arg0, s32 arg1) {
    s32 index;
    s32 kind;

    func_151C9ED4(arg0);
    index = ((Func151C9BA0Arg0 *)arg0)->unk_3D0[0x65];
    if (index != 0) {
        kind = D_800CBFA8[index * 0x32C];
        if (kind == 0x23 || kind == 0x8A) {
            arg1 = 0x1B;
        }
    }
    switch (arg1) {
    case 0x23:
        func_151C9F38((s32)arg0, 1, 1, -1, 0xFF);
        func_151CA6A0(arg0, 0);
        break;
    case 0x1F:
    case 0x29:
        func_151C9F38((s32)arg0, 2, 1, -1, 0xFF);
        func_151CAD28(arg0, 0);
        break;
    case 0xC:
    case 0x16:
        func_151CAD28(arg0, 0);
        func_151CCE94((struct SightSpawnOwner *)arg0);
        break;
    case 0x1B:
        if (D_800BE9F0 == 0x27) {
            func_151C9DE8((s32)arg0, 1, -1, 0xFF, 1);
            break;
        }
        if (D_80082FA0 == 0) {
            func_151CC524((s32)arg0, 0xFF, 0, 0, 1, 0xFF);
            func_151CC840((s32)arg0, 0xFF, 0, 0, 1, 0xFF);
        } else {
            func_151CCD1C(arg0, 0xFF, 0, 0);
        }
        func_151C9F38((s32)arg0, 3, 1, -1, 0xFF);
        func_151CB5FC((s32)arg0, 1, 1, -1, 0xFF);
        break;
    case 0x24:
        func_151C9F38((s32)arg0, 0, 1, -1, 0xFF);
        func_151CA6A0(arg0, 0);
        break;
    case 0x12:
    case 0x18:
    case 0x38:
    case 0x3B:
        break;
    case 9:
    default:
        func_151CAB78(arg0, 0);
        break;
    }
}
void func_150BDE90(s32, u8, s32);
void func_151CCF08(s32, u8, s8, u8);
extern u8 D_8008CD00;

void func_151C9DE8(s32 arg0, u8 arg1, s8 arg2, u8 arg3, s32 arg4) {
    func_151C9F38(arg0, 4, arg1, arg2, arg3);
    func_151CC524(arg0, 0, 0x32, 0xFF, arg1, arg3);
    func_151CC840(arg0, 0, 0x32, 0xFF, arg1, arg3);
    func_151CCF08(arg0, arg1, arg2, arg3);
    func_150BDE90(arg0, arg3, arg4);
    func_151CB5FC(arg0, 2, arg1, arg2, arg3);
    if (D_800BE9F0 == 0x27) {
        D_8008CD00 = 1;
    }
}
void func_15160274(void *, u8);
void func_1515572C();
extern u8 D_8008CD00;

void func_151C9ED4(void *arg0) {
    void *sp24;

    sp24 = arg0;
    func_15160274((void *)(s32)&sp24, 0x21);
    func_1515572C((void *)(s32)&sp24, 0x21);
    func_151A561C((void *)(s32)&sp24, 0x21);
    func_151494E0((void *)(s32)&sp24, 0x21);
    D_8008CD00 = 0;
}
typedef struct SightTwinColor {
    f32 r, g, b, a;
} SightTwinColor;

typedef struct SightTwinPayload {
    u8 *owner;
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
    u8 reserved_50[4];
    s8 value_54;
    u8 reserved_55[3];
} SightTwinPayload;

typedef struct SightTwinSpawn {
    f32 x, y, z, value_0C;
    u8 kind;
    u8 reserved_11;
    s16 lifetime;
    u16 flags;
    s16 value_16;
    s16 value_18;
    u8 value_1A, red, green, blue;
    u8 value_1E, value_1F, value_20, value_21, value_22, value_23;
    s32 value_24;
    u32 value_28;
    s32 value_2C, value_30, value_34, value_38, value_3C;
    u8 value_40, value_41;
    u8 reserved_42[2];
    u8 value_44;
    u8 reserved_45[3];
    f32 value_48, value_4C, value_50, value_54;
} SightTwinSpawn;

typedef struct SightTwinObject {
    u8 unk_00[0x70];
    SightTwinPayload payload;
} SightTwinObject;

typedef struct SightSpawnOwner {
    u8 pad0[0x23D];
    u8 type;
} SightSpawnOwner;

extern SightTwinColor D_800AAC80;
extern SightTwinColor D_800AAC90[];
extern SightTwinColor D_800AACE0[];
extern f32 D_800AAD30[];
extern f32 D_800AAD44[];
extern f32 D_800AAD58[];
extern f32 D_800AAD6C[][2];
extern f32 D_800AAD94[][2];
extern f32 D_800AAE88;

void func_151C9F38(s32 arg0, u8 arg1, u8 arg2, s8 arg3, u8 arg4) {
    SightTwinSpawn spawn;
    SightTwinObject *object;
    SightTwinPayload payload;
    s32 flags;

    payload.color_2C = D_800AAC80;
    payload.color_3C = D_800AAC90[arg1];
    payload.value_4C = D_800AAD44[arg1] - 1.0f;
    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.value_08 = 130.0f;
    payload.owner = (u8 *)arg0;
    flags = arg3 == -1 ? 0 : 4;
    payload.flags = flags;
    spawn.lifetime = 300;
    spawn.value_16 = 1;
    spawn.value_18 = 0xFF;
    spawn.value_1A = 7;
    spawn.value_1F = 0xFF;
    spawn.value_20 = 0xFF;
    spawn.value_21 = 0xFF;
    spawn.value_22 = 0xFF;
    spawn.value_23 = 0xFF;
    payload.value_54 = arg3;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 0xA;
    spawn.value_44 = ((SightSpawnOwner *)arg0)->type;
    spawn.x = D_800AAD58[arg1];
    spawn.z = D_800AAD30[arg1];
    spawn.y = 0.0f;
    spawn.value_0C = D_800AAD44[arg1];
    spawn.kind = 0xFF;
    // RULE-EXCEPTION: reuse, flags holds the payload flags then the spawn flag bit, both selects build in $t0 (0x151CA02C/0x151CA030, 0x151CA0FC/0x151CA100); a separate bits local grows the frame 0xF8 -> 0x100 and scores 983 (935 with the spawn select inline plus an unused s32), reusing arg2 scores 280; no local with a value-neutral (u32) or (s32) cast on the first select also scores 0 (interchangeable cast spellings), without the cast 1980
    flags = arg2 ? 0x40 : 0;
    spawn.flags = flags | 0x10 | (1 << (((SightSpawnOwner *)arg0)->type + 0xB));
    spawn.value_30 = 8;
    spawn.value_34 = 0x54;
    payload.value_28 = D_800AAE88;
    payload.value_18 = D_800AAD6C[arg1][D_80082FA0 == 1];
    payload.value_20 = D_800AAD94[arg1][D_80082FA0 == 1];
    payload.value_1C = 0.0f;
    payload.selector = 3;
    spawn.red = D_800AAC90[arg1].r;
    spawn.green = D_800AAC90[arg1].g;
    spawn.blue = D_800AAC90[arg1].b;
    spawn.value_1E = D_800AAC90[arg1].a;
    object = func_1515548C(&spawn, 8, 0, 0, 0x58, arg4, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    payload.selector = 0;
    spawn.z = D_800AAD30[arg1] + 2.0f;
    spawn.value_0C = D_800AAD44[arg1] + 2.0f;
    spawn.red = D_800AACE0[arg1].r;
    spawn.green = D_800AACE0[arg1].g;
    spawn.blue = D_800AACE0[arg1].b;
    spawn.value_1E = D_800AACE0[arg1].a;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
}
/* Selects the sight corner sprite held in flag bits 1-2. */
// RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CC9DC (lbu $t7,0xF7($sp)); plain &= ~6 for corner 0 scores 390, ^=/+= macros score 1478/1893
#define SIGHT_SET_CORNER(flags, corner) ((flags) &= ~6, (flags) |= (corner) << 1)

void func_151CA6A0(u8 *arg0, u8 arg1) {
    SightTwinSpawn spawn;
    SightTwinObject *object;
    SightTwinPayload payload;

    payload.selector = 0;
    payload.flags = 0;
    spawn.value_0C = 25.0f;
    spawn.z = 25.0f;
    payload.owner = arg0;
    payload.value_04 = 0.0f;
    payload.value_08 = 130.0f;
    if (D_80082FA0 > 0) {
        spawn.kind = 0x73;
    } else {
        spawn.kind = 0x5D;
    }
    spawn.lifetime = 300;
    spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
    spawn.value_16 = 1;
    spawn.value_18 = 255;
    spawn.value_1A = 7;
    spawn.red = 0;
    spawn.green = 255;
    spawn.blue = 0;
    spawn.value_1E = 130;
    spawn.value_1F = 255;
    spawn.value_20 = 255;
    spawn.value_21 = 255;
    spawn.value_22 = 255;
    spawn.value_23 = 255;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 10;
    spawn.value_44 = arg0[0x23D];
    SIGHT_SET_CORNER(spawn.flags, 3);
    spawn.x = 25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    // RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CA8C8 (andi $t7,$v0,0xFFF9); plain &= ~6 for corner 0 scores 210, ^=/+= corner updates score 600/835
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    {
        // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x40 that no instruction touches; without this local (object reused in the loop) the frame is 0xF0 not 0xF8 (score 608); an unused declaration or a 0x5C payload also score 0, the named ring result is kept as the most natural form
        SightTwinObject *ring;
        s32 i;

        spawn.x = 0.0f;
        spawn.y = 0.0f;
        spawn.value_0C = 3.0f;
        spawn.z = 3.0f;
        spawn.kind = 0x99;
        spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
        spawn.value_30 = 8;
        spawn.value_34 = 0x44;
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
                func_10022EC0(&ring->payload, &payload, 0x58);
            }
            payload.value_24 += 0.5235988f;
        }
    }
}
extern void (*D_8008FC10[])(void *, void **, u8);

void func_151CAACC(void *arg0, void **arg1, volatile u8 arg2) {
    s32 type;
    void *other;
    void (*callback)(void *, void **, u8);

    type = arg2;
    if (type == 0x21) {
        if (*(void **)((u8 *)arg0 + 0x70) == *arg1) {
            void *owner = arg0;

            func_1516972C(owner);
        }
    } else if (type == 0) {
        other = *arg1;
        if (*(void **)((u8 *)arg0 + 0x70) == *(void **)((u8 *)other + 0x318)) {
            func_1516972C(arg0);
        }
    }
    callback = D_8008FC10[*(u8 *)((u8 *)arg0 + 0x7D)];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}
void *func_10022EC0(void *, const void *, u32);

typedef struct Func151CAB78Object {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ u8 unk_70[0x4];
} Func151CAB78Object;

void func_151CAB78(u8 *arg0, u8 arg1) {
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
        u8 *owner;
        f32 zero;
        f32 scale;
        u8 bytes[2];
        u8 pad[0x4E];
    } payload;
    f32 multiplier;
    s32 mode;
    void *object;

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
    spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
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
    spawn.field44 = arg0[0x23D];
    mode = arg1 ? 4 : 0;
    object = func_1515548C(&spawn, mode, 0, 0, 0x58, 0xFF, 1);
    if (object != 0) {
        func_10022EC0(((Func151CAB78Object *)object)->unk_70, &payload, 0x58);
    }
}
void *func_1515FF74(void *, s32, u8, s32);
extern s32 D_800BE620;
extern u8 D_800BE616;

typedef struct SightWarpEffect {
    u8 unk_00[0x18];
    u8 unk_18[0x18];
    u8 unk_30[0x480];
} SightWarpEffect;

void func_151CAD28(u8 *arg0, u8 arg1) {
    SightTwinSpawn spawn;
    SightTwinObject *object;
    SightTwinPayload payload;

    payload.selector = 0;
    payload.flags = 0;
    spawn.value_0C = 25.0f;
    spawn.z = 25.0f;
    payload.owner = arg0;
    payload.value_04 = 0.0f;
    payload.value_08 = 130.0f;
    if (D_80082FA0 > 0) {
        spawn.kind = 0x72;
    } else {
        spawn.kind = 0x65;
    }
    spawn.lifetime = 300;
    spawn.flags = (1 << (arg0[0x23D] + 11)) | 0x50;
    spawn.value_16 = 1;
    spawn.value_18 = 255;
    spawn.value_1A = 7;
    spawn.red = 0;
    spawn.green = 255;
    spawn.value_1E = 130;
    spawn.value_1F = 255;
    spawn.value_20 = 255;
    spawn.blue = 0;
    spawn.value_21 = 255;
    spawn.value_22 = 255;
    spawn.value_23 = 255;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 10;
    spawn.value_44 = arg0[0x23D];
    SIGHT_SET_CORNER(spawn.flags, 3);
    spawn.x = 25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    // RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CAF48 (lbu $t6,0x107($sp)); plain &= ~6 for corner 0 scores 325, ^=/+= macros score 600/960
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = func_1515548C(&spawn, arg1 ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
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
            u8 *owner;
            GameRenderView *screen;
            void *pixels;
            s32 x, y;
        } warp;
        SightWarpEffect *effect;

        warp.owner = arg0;
        warp.screen = &D_800BE628[arg0[0x23D]];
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
    u8 *owner;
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
extern s32 D_800BE620;
extern u8 D_800BEAC0, D_800BEAC1, D_800BEAC2;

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

typedef struct SightActor {
    u8 pad0[0x318];
    void *field_318;
} SightActor;

typedef struct SightEffect {
    u8 pad0[0x18];
    SightActor *owner;
} SightEffect;

typedef struct SightMessage {
    SightActor *actor;
} SightMessage;

void func_151CB49C(SightEffect *arg0, SightMessage *arg1, u8 arg2) {
    if (arg2 == 0x21) {
        if (arg1->actor == arg0->owner) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        SightActor *actor = arg1->actor;

        if (actor->field_318 == arg0->owner) {
            func_1516972C(arg0);
        }
    }
}
extern f32 D_800AAEA8;

typedef struct Func151CB510Arg0 {
    /* 0x00 */ u8 unk_00[0x2E];
    /* 0x2E */ s8 unk_2E;
    /* 0x2F */ u8 unk_2F[0x41];
    /* 0x70 */ void *unk_70;
} Func151CB510Arg0;

typedef struct Func151CB510VarV0 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} Func151CB510VarV0;

typedef struct Func151CB510TempV0 {
    /* 0x000 */ u8 unk_00[0x36C];
    /* 0x36C */ u16 *unk_36C;
    /* 0x370 */ u8 unk_370[0x64];
    /* 0x3D4 */ u8 *unk_3D4;
} Func151CB510TempV0;

typedef struct Func151CB510TempV0Unk3D4 {
    /* 0x000 */ u8 unk_00[0x19E];
    /* 0x19E */ u16 unk_19E;
} Func151CB510TempV0Unk3D4;

void func_151CB510(void *arg0) {
    f32 temp_fv1;
    f32 var_fv0;
    void *temp_v0;
    u8 *var_v0;

    temp_v0 = ((Func151CB510Arg0 *)arg0)->unk_70;
    if ((*((Func151CB510TempV0 *)temp_v0)->unk_36C & 0x2000) &&
        (var_v0 = (u8 *)&((Func151CB510Arg0 *)arg0)->unk_70,
         (((Func151CB510TempV0Unk3D4 *)((Func151CB510TempV0 *)temp_v0)->unk_3D4)->unk_19E == 0))) {
        var_fv0 = ((Func151CB510VarV0 *)var_v0)->unk_08;
    } else {
        var_fv0 = 0.0f;
        var_v0 = (u8 *)&((Func151CB510Arg0 *)arg0)->unk_70;
    }
    temp_fv1 = ((Func151CB510VarV0 *)var_v0)->unk_04;
    ((Func151CB510VarV0 *)var_v0)->unk_04 += (var_fv0 - temp_fv1) * D_800AAEA8;
    ((Func151CB510Arg0 *)arg0)->unk_2E = (s8)(u32)((Func151CB510VarV0 *)var_v0)->unk_04;
}
typedef struct SightCrosshairPayload {
    u8 *owner;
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
    f32 width;
    f32 height;
    u8 type;
    u8 pad11;
    s16 angle;
    u16 flags;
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
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
} SightCrosshairSpawn;

extern f32 D_800AAD84[];
extern f32 D_800AADAC[];

typedef struct SightCrosshairObject {
    u8 unk_00[0x70];
    SightCrosshairPayload payload;
} SightCrosshairObject;

void func_151CB5FC(s32 arg0, u8 arg1, u8 arg2, s8 arg3, u8 arg4) {
    SightCrosshairSpawn spawn;
    SightCrosshairObject *object;
    SightCrosshairPayload payload;
    s32 flags;

    payload.unk4 = 255.0f;
    payload.unk8 = 255.0f;
    payload.arg1 = arg1;
    payload.owner = (u8 *)arg0;
    if (arg3 == -1) {
        flags = 0;
    } else {
        flags = 4;
    }
    payload.mode = flags;
    payload.unk54 = arg3;
    payload.unk14 = 255.0f;
    spawn.angle = 300;
    spawn.width = 49.0f;
    payload.unk10 = 0.0f;
    spawn.height = 18.0f;
    // RULE-EXCEPTION: reuse, flags holds the payload mode and then the spawn bits so the mode lives in $v1 (0x151CB654 move $v1,$zero); a separate mode local takes $v0 and scores 15
    if (arg2) {
        flags = 0x40;
    } else {
        flags = 0;
    }
    spawn.flags = flags | 0x32 | (1 << (((struct127 *)arg0)->unk23D + 11));
    spawn.count = 1;
    spawn.color = 255;
    spawn.mode = 7;
    spawn.arg1 = 255;
    spawn.arg2 = 255;
    spawn.arg3 = 255;
    spawn.color0 = 255;
    spawn.color1 = 255;
    spawn.color2 = 255;
    spawn.color3 = 255;
    spawn.color4 = 255;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 7;
    spawn.field34 = 0x22;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 7;
    spawn.field44 = ((struct127 *)arg0)->unk23D;
    payload.side = 0;
    spawn.time = 255;
    spawn.type = 0x7B;
    payload.unk1C = 0.0f;
    spawn.x = 88.0f;
    spawn.y = 91.0f;
    payload.unk18 = D_800AAD84[D_80082FA0 == 1];
    payload.unk20 = D_800AADAC[D_80082FA0 == 1];
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    spawn.time = 0;
    spawn.type = 0x7C;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    spawn.flags &= 0xFFFD;
    spawn.time = 255;
    spawn.type = 0x7B;
    payload.side = 1;
    spawn.x = -88.0f;
    spawn.y = 91.0f;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    spawn.time = 0;
    spawn.type = 0x7C;
    object = func_1515548C(&spawn, 5, 0, 0, 0x58, arg4, 0);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
}
void func_151CB918(u8 *arg0, u8 *arg1, u8 arg2) {
    u8 *temp_v0;

    temp_v0 = (void *)(arg0 + 0x70);
    if ((arg2 == 0x37) && (*(u8 *)((u8 *)arg1 + 0) == *(u8 *)((u8 *)temp_v0 + 0xE)) && (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)temp_v0)) {
        *(f32 *)((u8 *)temp_v0 + 0x10) = 0.0f;
        *(u8 *)((u8 *)temp_v0 + 0xC) = (u8) (*(u8 *)((u8 *)temp_v0 + 0xC) | 1);
        *(f32 *)((u8 *)temp_v0 + 0x14) = 0.0f;
    }
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
extern f32 D_800AAEAC;
extern f32 D_800AAEB0;
extern f32 D_800AAEB4;
extern f32 D_800BE9A4;
f32 func_151CC1D4(void *);

s32 func_151CB970(u8 *arg0) {
    f32 temp_fa0;
    f32 temp_fv0;
    s32 temp_t2;
    f32 temp_fv1;
    u8 *temp_v1;

    temp_v1 = (void *)(arg0 + 0x70);
    temp_fv1 = (1.0f - (*(f32 *)((u8 *)temp_v1 + 0x20) * (func_151CC1D4(arg0) - *(f32 *)((u8 *)temp_v1 + 0x18)))) * 75.0f;
    if (*(u8 *)((u8 *)temp_v1 + 0xC) & 1) {
        temp_fa0 = 91.0f + temp_fv1;
        *(f32 *)((u8 *)arg0 + 0x14) = (f32) ((func_15047D60(*(f32 *)((u8 *)temp_v1 + 0x10)) * ((112.0f + temp_fv1) - temp_fa0)) + temp_fa0);
        *(f32 *)((u8 *)temp_v1 + 0x10) = (f32) (*(f32 *)((u8 *)temp_v1 + 0x10) + (D_800AAEAC * D_800BE9A4));
        if (D_800AAEB0 <= *(f32 *)((u8 *)temp_v1 + 0x10)) {
            *(f32 *)((u8 *)arg0 + 0x14) = temp_fa0;
            *(u8 *)((u8 *)temp_v1 + 0xC) = (u8) (*(u8 *)((u8 *)temp_v1 + 0xC) & 0xFFFE);
        }
    } else {
        *(f32 *)((u8 *)arg0 + 0x14) = (f32) (91.0f + temp_fv1);
    }
    if (*(u8 *)((u8 *)temp_v1 + 0xD) == 2) {
        *(f32 *)((u8 *)arg0 + 0x14) = (f32) (*(f32 *)((u8 *)arg0 + 0x14) - 20.0f);
    }
    temp_t2 = (u32) *(f32 *)((u8 *)temp_v1 + 0x14) & 0xFF;
    if (*(u8 *)((u8 *)arg0 + 0x20) == 0x7C) {
        *(s8 *)((u8 *)arg0 + 0x2E) = (s8) (0xFF - temp_t2);
    } else {
        *(s8 *)((u8 *)arg0 + 0x2E) = temp_t2;
    }
    temp_fv0 = *(f32 *)((u8 *)temp_v1 + 0x14);
    *(f32 *)((u8 *)temp_v1 + 0x14) += (255.0f - temp_fv0) * D_800AAEB4;
    return 1;
}
typedef struct SightEffect20 {
    u8 pad0[0x20];
    SightActor *owner;
} SightEffect20;

void func_151CBB6C(SightEffect20 *arg0, SightMessage *arg1, u8 arg2) {
    if (arg2 == 0x21) {
        if (arg1->actor == arg0->owner) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        SightActor *actor = arg1->actor;

        if (actor->field_318 == arg0->owner) {
            func_1516972C(arg0);
        }
    }
}
void func_1514373C(f32, f32, f32 *, f32 *);
extern f32 D_800AAEB8;

f32 func_151CC1D4(void *);

s32 func_151CBBE0(u8 *arg0) {
    u8 *state = arg0 + 0x70;
    f32 value;
    f32 offset;

    value = func_151CC1D4(arg0);
    if (value != *(f32 *)(state + 0x28)) {
        *(f32 *)(state + 0x28) = value;
        offset = *(f32 *)(state + 0x20) * (value - *(f32 *)(state + 0x18)) * D_800AAEB8;
        func_1514373C(*(f32 *)(state + 0x24) + offset,
                      55.0f, (f32 *)(arg0 + 0x10), (f32 *)(arg0 + 0x14));
    }
    return 1;
}

s32 func_151CBC60(u8 *arg0) {
    u8 *state = arg0 + 0x70;
    f32 value;
    f32 base;

    value = func_151CC1D4(arg0);
    if (value != *(f32 *)(state + 0x28)) {
        base = *(f32 *)(state + 0x4C);
        *(f32 *)(state + 0x28) = value;
        *(f32 *)(arg0 + 0x1C) = base - *(f32 *)(state + 0x20) * (value - *(f32 *)(state + 0x18)) * base + 1.0f;
    }
    if (*(state + 0xC) & 2) {
        *(f32 *)(state + 0x50) -= D_800BE9A4;
        value = *(f32 *)(state + 0x50);
        if (value <= 0.0f) {
            arg0[0x2B] = *(f32 *)(state + 0x3C);
            arg0[0x2C] = *(f32 *)(state + 0x40);
            arg0[0x2D] = *(f32 *)(state + 0x44);
            arg0[0x2E] = *(f32 *)(state + 0x48);
            *(state + 0xC) &= ~2;
        } else {
            arg0[0x2B] = (*(f32 *)(state + 0x2C) - *(f32 *)(state + 0x3C)) * (value * 0.028571429f) + *(f32 *)(state + 0x3C);
            arg0[0x2C] = (*(f32 *)(state + 0x30) - *(f32 *)(state + 0x40)) * (*(f32 *)(state + 0x50) * 0.028571429f) + *(f32 *)(state + 0x40);
            arg0[0x2D] = (*(f32 *)(state + 0x34) - *(f32 *)(state + 0x44)) * (*(f32 *)(state + 0x50) * 0.028571429f) + *(f32 *)(state + 0x44);
            arg0[0x2E] = (*(f32 *)(state + 0x38) - *(f32 *)(state + 0x48)) * (*(f32 *)(state + 0x50) * 0.028571429f) + *(f32 *)(state + 0x48);
        }
    }
    return 1;
}

extern s32 D_800C3958;

typedef struct {
    u8 *object;
    u8 pad4[8];
    u8 flags;
    u8 padD[0xB];
    f32 lower;
    f32 upper;
    u8 pad20[0x34];
    s8 index;
} EffectsSightState1D4;

typedef struct Func151CC1D4Arg0 {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ EffectsSightState1D4 unk_70;
} Func151CC1D4Arg0;

f32 func_151CC1D4(void *arg0) {
    EffectsSightState1D4 *state = &((Func151CC1D4Arg0 *)arg0)->unk_70;
    f32 value;
    f32 lower;
    f32 upper;

    if (state->flags & 4) {
        f32 scale = *(f32 *)((u8 *)D_800C3958 + state->index * 0x44 + 0x28) * 0.01f;

        value = state->lower + (state->upper - state->lower) * scale;
        lower = state->lower;
    } else {
        value = (*(f32 *)(state->object + 0x1A0) + *(f32 *)(state->object + 0x19C)) * 0.5f;
        lower = state->lower;
    }
    if (value < lower) {
        value = lower;
    } else {
        upper = state->upper;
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
typedef struct SightFlashPayload {
    s32 owner_word;
    u8 pad04[8];
    u8 flags;
    u8 selector;
    u8 pad0E[0x1E];
    f32 red;
    f32 green;
    f32 blue;
    f32 alpha;
    u8 pad3C[0x14];
    f32 timer;
} SightFlashPayload;

typedef struct Func151CC2BCArg0 {
    /* 0x00 */ u8 unk_00[0x2B];
    /* 0x2B */ u8 unk_2B;
    /* 0x2C */ u8 unk_2C;
    /* 0x2D */ u8 unk_2D;
    /* 0x2E */ u8 unk_2E;
    /* 0x2F */ u8 unk_2F[0x41];
    /* 0x70 */ SightFlashPayload unk_70;
} Func151CC2BCArg0;

void func_151CC2BC(void *arg0, void **arg1, u8 arg2) {
    SightFlashPayload *state;

    state = &((Func151CC2BCArg0 *)arg0)->unk_70;
    if (arg2 == 0x46) {
        if (*(s32 *)arg1 == (*state).owner_word) {
            state->flags |= 2;
            state->timer = 35.0f;
            ((Func151CC2BCArg0 *)arg0)->unk_2B = (u8)(u32)state->red;
            ((Func151CC2BCArg0 *)arg0)->unk_2C = (u8)(u32)state->green;
            ((Func151CC2BCArg0 *)arg0)->unk_2D = (u8)(u32)state->blue;
            ((Func151CC2BCArg0 *)arg0)->unk_2E = (u8)(u32)state->alpha;
        }
    }
}

void func_151CC524(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    SightTwinSpawn spawn;
    SightTwinObject *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    spawn.value_50 = 0.0f;
    spawn.value_54 = 0.0f;
    payload.owner = (u8 *)arg0;
    spawn.lifetime = 0x12C;
    payload.value_08 = 130.0f;
    spawn.flags = (1 << (((SightSpawnOwner *)arg0)->type + 0xB)) | ((arg4 ? 0x40 : 0) | 0x10 | 0x80 | 0x100 | 0x200);
    spawn.value_16 = 1;
    spawn.value_18 = 0xFF;
    spawn.value_1A = 7;
    spawn.red = arg1;
    spawn.green = arg2;
    spawn.blue = arg3;
    spawn.value_1E = 0x82;
    spawn.value_1F = 0xFF;
    spawn.value_20 = 0xFF;
    spawn.value_21 = 0xFF;
    spawn.value_22 = 0xFF;
    spawn.value_23 = 0xFF;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 0xA;
    spawn.value_44 = ((SightSpawnOwner *)arg0)->type;
    spawn.kind = 0x9A;
    spawn.x = 0.0f;
    spawn.value_48 = 0.2f;
    spawn.value_4C = 1.0f;
    spawn.z = 28.0f;
    spawn.value_0C = 4.2f;
    spawn.y = -37.0f;
    object = func_1515548C(&spawn, 9, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    spawn.kind = 0x9B;
    spawn.y = 0.0f;
    spawn.value_48 = 1.0f;
    spawn.value_4C = 0.2f;
    spawn.z = 4.2f;
    spawn.value_0C = 28.0f;
    spawn.x = -37.0f;
    object = func_1515548C(&spawn, 9, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
}
void func_15145974(void *, f32 *, f32 *);
extern f32 D_800AAED4;
extern f32 D_800AAED8;

typedef struct Func151CC77CTempA3 {
    /* 0x000 */ u8 unk_00[0x3D0];
    /* 0x3D0 */ u8 *unk_3D0;
} Func151CC77CTempA3;

typedef struct Func151CC77CTempV1 {
    /* 0x000 */ u8 unk_00[0x31C];
    /* 0x31C */ u8 *unk_31C;
} Func151CC77CTempV1;

typedef struct Func151CC77CSavedArg0 {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21[0x3F];
    /* 0x60 */ f32 unk_60;
    /* 0x64 */ f32 unk_64;
} Func151CC77CSavedArg0;

typedef struct Func151CC77CArg0 {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ u8 *unk_70;
} Func151CC77CArg0;

s32 func_151CC77C(void *arg0) {
    u8 *temp_a3;
    u8 *temp_v0;
    u8 *temp_v1;
    void *saved_arg0;
    f32 sp24;
    f32 sp20;
    f32 scaled;

    saved_arg0 = arg0;
    temp_a3 = ((Func151CC77CArg0 *)arg0)->unk_70;
    temp_v1 = ((Func151CC77CTempA3 *)temp_a3)->unk_3D0;
    if (temp_v1 == 0) {
        return 0;
    }
    temp_v0 = ((Func151CC77CTempV1 *)temp_v1)->unk_31C;
    if (temp_v0 == 0) {
        return 0;
    }
    func_15145974(temp_v0 + 0x130, &sp24, &sp20);
    if (((Func151CC77CSavedArg0 *)saved_arg0)->unk_20 == 0x9A) {
        scaled = -(sp24 * D_800AAED4 * 2560.0f);
        ((Func151CC77CSavedArg0 *)saved_arg0)->unk_60 = 2.0f * scaled;
    } else {
        scaled = sp20 * D_800AAED8 * 2560.0f;
        ((Func151CC77CSavedArg0 *)saved_arg0)->unk_64 = 2.0f * scaled;
    }
    return 1;
}

void func_151CC840(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5) {
    SightTwinSpawn spawn;
    SightTwinObject *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    payload.owner = (u8 *)arg0;
    spawn.lifetime = 300;
    payload.value_08 = 130.0f;
    spawn.flags = ((arg4 ? 0x40 : 0) | 0x10) | (1 << (((SightSpawnOwner *)arg0)->type + 0xB));
    spawn.value_16 = 1;
    spawn.value_18 = 0xFF;
    spawn.value_1A = 7;
    spawn.red = arg1;
    spawn.green = arg2;
    spawn.blue = arg3;
    spawn.value_1E = 180;
    spawn.value_1F = 0xFF;
    spawn.value_20 = 0xFF;
    spawn.value_21 = 0xFF;
    spawn.value_22 = 0xFF;
    spawn.value_23 = 0xFF;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 0xA;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.value_44 = ((SightSpawnOwner *)arg0)->type;
    spawn.value_0C = 12.0f;
    spawn.z = 12.0f;
    spawn.kind = 100;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    spawn.kind = 0x9D;
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.value_0C = 7.0f;
    spawn.z = 7.0f;
    spawn.x = 55.0f;
    spawn.y = 0.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = -55.0f;
    spawn.y = 0.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    spawn.kind = 0x9C;
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = 0.0f;
    spawn.y = 55.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = 0.0f;
    spawn.y = -55.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    spawn.kind = 0x9E;
    SIGHT_SET_CORNER(spawn.flags, 3);
    spawn.value_0C = 6.0f;
    spawn.z = 6.0f;
    spawn.x = 44.0f;
    spawn.y = 44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -44.0f;
    spawn.y = 44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -44.0f;
    spawn.y = -44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 44.0f;
    spawn.y = -44.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, arg5, 1);
    if (object != NULL) {
        func_10022EC0(&object->payload, &payload, 0x58);
    }
}
typedef struct SightEffectPayload {
    void *owner;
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

typedef struct Func151CCD1CObject {
    /* 0x00 */ u8 unk_00[0x70];
    /* 0x70 */ u8 unk_70[0x4];
} Func151CCD1CObject;

typedef struct Func151CCD1CArg0 {
    /* 0x000 */ u8 unk_00[0x23D];
    /* 0x23D */ u8 unk_23D;
} Func151CCD1CArg0;

void func_151CCD1C(void *arg0, u8 arg1, u8 arg2, u8 arg3) {
    SightTwinSpawn spawn;
    void *object;
    SightTwinPayload payload;

    payload.value_04 = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    payload.owner = (u8 *)arg0;
    spawn.lifetime = 0x12C;
    payload.value_08 = 130.0f;
    spawn.flags = (1 << (((Func151CCD1CArg0 *)arg0)->unk_23D + 0xB)) | 0x50;
    spawn.value_16 = 1;
    spawn.value_18 = 0xFF;
    spawn.value_1A = 7;
    spawn.red = arg1;
    spawn.green = arg2;
    spawn.blue = arg3;
    spawn.value_1E = 0xB4;
    spawn.value_1F = 0xFF;
    spawn.value_20 = 0xFF;
    spawn.value_21 = 0xFF;
    spawn.value_22 = 0xFF;
    spawn.value_23 = 0xFF;
    spawn.value_24 = 0;
    spawn.value_28 = 0x200004;
    spawn.value_2C = 0x1F0601;
    spawn.value_30 = 8;
    spawn.value_34 = 0x44;
    spawn.value_38 = 0x80;
    spawn.value_3C = 0x20;
    spawn.value_40 = 0;
    spawn.value_41 = 0xA;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.value_44 = ((Func151CCD1CArg0 *)arg0)->unk_23D;
    spawn.kind = 0xB4;
    spawn.z = 65.0f;
    spawn.value_0C = 65.0f;
    object = func_1515548C(&spawn, 0, 0, 0, 0x58, 0xFF, 1);
    if (object != 0) {
        func_10022EC0(((Func151CCD1CObject *)object)->unk_70, &payload, 0x58);
    }
}
extern u8 D_800BE616;
void *func_10022EC0(void *, const void *, u32);

typedef struct Func151CCE94Object {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20[0x4];
} Func151CCE94Object;

void func_151CCE94(SightSpawnOwner *arg0) {
    void *object;
    SightSpawnOwner *owner;

    if (D_800BE616 != 0) {
        owner = arg0;
        object = func_151A4FD0(0, 0, 0, 0xFF, 0, arg0->type, 1, 4);
        if (object != 0) {
            func_10022EC0(((Func151CCE94Object *)object)->unk_20, &owner, sizeof(owner));
        }
    }
}
typedef struct SightPanelColors {
    u8 values[4];
} SightPanelColors;

typedef struct SightPanelPayload {
    u8 *owner;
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
    f32 width;
    f32 height;
    u8 type;
    u8 pad11;
    s16 angle;
    u16 flags;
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
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
} SightPanelSpawn;

typedef struct SightPanelObject {
    u8 unk_00[0x70];
    SightPanelPayload payload;
} SightPanelObject;

extern SightPanelColors D_8008FC28;
extern f32 D_800AAD8C[];
extern f32 D_800AADB4[];

void func_151CCF08(s32 arg0, u8 arg1, s8 arg2, u8 arg3) {
    SightPanelSpawn spawn;
    SightPanelObject *object;
    SightPanelPayload payload;
    s32 mode;
    SightPanelColors colors;
    u8 side;
    u8 slot;

    payload.unk1C = 0.0f;
    payload.owner = (u8 *)arg0;
    payload.unk4 = 0.0f;
    payload.unk18 = D_800AAD8C[D_80082FA0 == 1];
    payload.unk20 = D_800AADB4[D_80082FA0 == 1];
    payload.unk8 = 130.0f;
    // RULE-EXCEPTION: once-used copy, the reference merges both arms into $v0 and stores once (sb $v0,144(sp)); storing the select directly scores 745, an unused s32 740, through slot/side 20/417
    mode = (arg2 == -1) ? 0 : 4;
    payload.mode = mode;
    payload.unk54 = arg2;
    spawn.angle = 300;
    spawn.flags = (arg1 ? 0x40 : 0) | 0x20 | 0x10;
    spawn.count = 1;
    spawn.color = 255;
    spawn.mode = 7;
    spawn.arg1 = 255;
    spawn.arg2 = 255;
    spawn.arg3 = 255;
    spawn.time = 255;
    spawn.color0 = 255;
    spawn.color1 = 255;
    spawn.color2 = 255;
    spawn.color3 = 255;
    spawn.color4 = 255;
    spawn.field24 = 0;
    spawn.field28 = 0x200004;
    spawn.field2C = 0x1F0601;
    spawn.field30 = 8;
    spawn.field34 = 0x13;
    spawn.field38 = 0x80;
    spawn.field3C = 0x20;
    spawn.field40 = 0;
    spawn.field41 = 0;
    spawn.field44 = ((SightSpawnOwner *)arg0)->type;
    spawn.field48 = 1.0f;
    spawn.field4C = 1.0f;
    spawn.field50 = 0.0f;
    spawn.field54 = 0.0f;
    spawn.width = 35.75f;
    spawn.height = 16.0f;
    for (side = 0; side < 2; side++) {
        colors = D_8008FC28;
        if (side) {
            spawn.y = 92.0f;
        } else {
            spawn.y = -90.0f;
        }
        spawn.flags |= side ? 4 : 0;
        if (side) {
            payload.side = 5;
        } else {
            payload.side = 4;
        }
        for (slot = 0; slot < 4; slot++) {
            spawn.x = slot * 71.5f + 35.75f - 143.0f;
            spawn.type = colors.values[slot];
            object = func_1515548C(&spawn, 0xB, 0, 0, 0x58, arg3, 1);
            if (object != NULL) {
                func_10022EC0(&object->payload, &payload, 0x58);
            }
        }
    }
}
f32 func_151CC1D4(void *);                          /* extern */

typedef struct SightUpdateFields {
    u8 pad0[0xD];
    u8 mode;
    u8 padE[0xA];
    f32 start;
    u8 pad1C[4];
    f32 scale;
} SightUpdateFields;

typedef struct Func151CD224Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ u8 unk_18[0x58];
    /* 0x70 */ SightUpdateFields unk_70;
} Func151CD224Arg0;

void func_151CD224(u8 *arg0) {
    SightUpdateFields *state = &((Func151CD224Arg0 *)arg0)->unk_70;
    f32 current;
    f32 offset;

    current = func_151CC1D4(arg0);
    offset = (1.0f - (current - state->start) * state->scale) * 75.0f;
    if (state->mode == 5) {
        ((Func151CD224Arg0 *)arg0)->unk_14 = 92.0f + offset;
    } else if (state->mode == 4) {
        ((Func151CD224Arg0 *)arg0)->unk_14 = -92.0f - offset;
    }
}
