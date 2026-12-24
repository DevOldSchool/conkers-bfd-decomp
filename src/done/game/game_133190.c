#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_133190.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

typedef struct Game133190Subobject {
    u8 pad0[8];
    s32 field_8;
} Game133190Subobject;

typedef struct Game133190Target {
    u8 pad0[0x28];
    Game133190Subobject subobject;
} Game133190Target;

typedef struct Game133190Holder {
    Game133190Target *target;
} Game133190Holder;

typedef s32 (*Game133190EventCallback)(void *, u8 *);
void func_15106214(s32);
void func_15106610(void *);

typedef struct Game133190Color {
    u8 bytes[4];
} Game133190Color;

typedef struct Game133190Beam {
    s16 life;
    s8 enabled;
    u8 pad3;
    Vec3f position;
    Vec3f axis0;
    Vec3f axis1;
    Vec3f contact;
    s8 flag;
    u8 pad35[3];
    s32 count;
    f32 width;
    f32 scale;
    s16 lower;
    s16 upper;
    Game133190Color color;
    u8 mode;
    u8 pad4D[3];
} Game133190Beam;

typedef struct Game133190CurvePoint {
    f32 t;
    f32 pos[3];
    f32 v10[3];
    f32 v1C[3];
    f32 v28[3];
} Game133190CurvePoint;

typedef struct Game133190BeamInstance {
    u8 unk_0[0x10];
    Game133190Beam beam;
    Game133190Holder *holder;
    f32 step;
    s16 timer;
    u8 pad6A[2];
    void *ends[2];
    u8 cleared[0x10];
    s32 vertexBytes;
} Game133190BeamInstance;

typedef struct Game133190EndpointDescriptor {
    u32 flags;
    s32 field04;
    u16 options;
    s16 lifetime;
    s32 callback0, callback1;
    u8 primary[4], secondary[4];
    u8 channel, kind;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    Vec3f position, axis0, axis1;
    f32 field54;
    u32 flips;
    s32 field5C;
    u8 mode0, mode1;
    s8 field62, field63, field64;
    u8 field65, field66, pad67;
    s16 field68;
    u8 pad6A[2];
    f32 field6C;
} Game133190EndpointDescriptor;

void *func_10022EC0(void *, const void *, u32);
void func_100226F0(void *, s32);

Game133190BeamInstance *func_15105CE0(Game133190Beam *arg0, s32 arg1, u8 arg2, s32 arg3) {
    s32 count;
    s32 points;
    u8 index;
    Game133190BeamInstance *result;

    points = arg0->count + 2;
    count = arg0->count;
    result = func_15167A68(0x40, arg3, count * sizeof(Game133190CurvePoint) + points * sizeof(Vec3i) + arg1 + sizeof(Game133190BeamInstance), 1, arg2, 1);
    if (result == NULL) {
        return NULL;
    }
    func_10022EC0(&result->beam, arg0, sizeof(Game133190Beam));
    result->holder = (Game133190Holder *)((u8 *)result + count * sizeof(Game133190CurvePoint) + points * sizeof(Vec3i) + sizeof(Game133190BeamInstance));
    result->step = 1.0f / (f32)(arg0->count + 1);
    result->timer = func_150ADA20() % (u32)(arg0->upper + 1) + arg0->lower;
    func_15106214((s32)result);
    func_15106610(result);
    result->ends[0] = NULL;
    result->ends[1] = NULL;
    func_100226F0(result->cleared, 0x10);
    result->vertexBytes = (result->beam.count + 2) * 3 * sizeof(Vtx);
    {
        Game133190EndpointDescriptor descriptor;
        s16 flipX;

        descriptor.kind = 0x2B;
        descriptor.options = 0x4404;
        descriptor.flags = 0x200005;
        descriptor.field04 = 0;
        descriptor.lifetime = 0x12C;
        descriptor.callback0 = 0;
        descriptor.callback1 = 0;
        descriptor.primary[0] = 0xFF;
        descriptor.primary[1] = 0xFF;
        descriptor.primary[2] = 0xFF;
        descriptor.primary[3] = 0xFF;
        descriptor.secondary[0] = arg0->color.bytes[0];
        descriptor.secondary[1] = arg0->color.bytes[1];
        descriptor.secondary[2] = arg0->color.bytes[2];
        descriptor.secondary[3] = arg0->color.bytes[3];
        descriptor.channel = 0xFF;
        descriptor.axis0 = D_800A5480;
        descriptor.axis1 = D_800A5480;
        descriptor.field1E = 1;
        descriptor.field20 = 0xFF;
        descriptor.field22 = 1;
        descriptor.flips = 0xC000;
        descriptor.mode0 = 6;
        descriptor.mode1 = 6;
        descriptor.field62 = -1;
        descriptor.field63 = -1;
        descriptor.field64 = -1;
        descriptor.field65 = 0;
        descriptor.field5C = 0;
        descriptor.field66 = 0xFF;
        descriptor.field68 = 0;
        descriptor.field54 = 0.0f;
        descriptor.scale = 1.0f;
        descriptor.field6C = 1000000.0f;
        descriptor.height = arg0->scale * 0.07692308f * 200.0f;
        descriptor.width = descriptor.height;
        for (index = 0; index < 2; index++) {
            descriptor.position = (&arg0->position)[index == 0 ? 0 : 3];
            flipX = func_150ADA20() ? 0x40 : 0;
            descriptor.flips = (func_150ADA20() ? 0x80 : 0) | flipX;
            result->ends[index] = func_15130280(&descriptor, 0, NULL, 0, arg2, arg3);
        }
    }
    return (Game133190BeamInstance *)result;
}

void func_1510608C(void *arg0) {
    Game133190EventCallback temp_v1;
    u8 sp2B;

    /* Keep field reads inline: named index/pointer locals change IDO stack layout. */
    sp2B = 0;
    if (*(s8 *)((u8 *)arg0 + 0x44) != -1) {
        temp_v1 = D_80088C10[*(s8 *)((u8 *)arg0 + 0x44)];
        if ((temp_v1 != 0) && (temp_v1(arg0, &sp2B) == 0)) {
            func_1516972C(arg0);
        }
    }
    if (*(u8 *)((u8 *)arg0 + 0x12) & 1) {
        *(s16 *)((u8 *)arg0 + 0x10) = (s16)(*(s16 *)((u8 *)arg0 + 0x10) - D_800BE9E4);
        if (*(s16 *)((u8 *)arg0 + 0x10) < 0) {
            func_1516972C(arg0);
        }
    }
    if (sp2B != 0) {
        func_15106214((s32)arg0);
    }
    *(s16 *)((u8 *)arg0 + 0x68) = (s16)(*(s16 *)((u8 *)arg0 + 0x68) - D_800BE9E4);
    if (*(s16 *)((u8 *)arg0 + 0x68) < 0) {
        func_15106610(arg0);
        *(s16 *)((u8 *)arg0 + 0x68) = (s16)(*(s16 *)((u8 *)arg0 + 0x54) + (func_150ADA20() % (u32)(*(s16 *)((u8 *)arg0 + 0x56) + 1)));
    }
    if (*(void **)((u8 *)arg0 + 0x6C) != 0) {
        *(Vec3i *)((u8 *)*(void **)((u8 *)arg0 + 0x6C) + 0x40) = *(Vec3i *)((u8 *)arg0 + 0x14);
    }
    if (*(void **)((u8 *)arg0 + 0x70) != 0) {
        *(Vec3i *)((u8 *)*(void **)((u8 *)arg0 + 0x70) + 0x40) = *(Vec3i *)((u8 *)arg0 + 0x38);
    }
}
s32 func_151061E0(s32 arg0) {
    return arg0 + 0x88;
}
void *func_151061EC(Game133190BeamInstance *arg0) {
    s32 temp_v1;

    temp_v1 = arg0->beam.count;
    return (void *)((s32)arg0 + (temp_v1 * 0x34) + 0x88);
}
/* Call context: func_151061E0: unique active project prototype */
/* Call context: func_151064B4: unique active project prototype */
/* Call context: func_151064DC: unique active project prototype */
/* Call context: func_15106510: unique active project prototype */
/* Call context: func_15106540: unique active project prototype */
/* Call context: func_15106558: unique active project prototype */
/* Call context: func_15106584: unique active project prototype */
/* Call context: func_151065BC: unique active project prototype */
/* Call context: func_151065EC: unique active project prototype */
f32 func_151064B4(f32);
f32 func_151064DC(f32);
f32 func_15106510(f32);
f32 func_15106540(f32);
f32 func_15106558(f32);
f32 func_15106584(f32);
f32 func_151065BC(f32);
f32 func_151065EC(f32);
s32 func_15146078(void *, void *, void *);

void func_15106214(s32 arg0) {
    Game133190CurvePoint *base;
    f32 step;
    Game133190CurvePoint *pt;
    s32 i;
    f32 t;
    f32 b0;
    f32 b1;
    f32 b2;
    f32 b3;
    f32 d0;
    f32 d1;
    f32 d2;
    f32 d3;

    base = (Game133190CurvePoint *)func_151061E0(arg0);
    step = *(f32 *)((u8 *)arg0 + 0x64);
    t = step;
    for (i = 0; i < *(s32 *)((u8 *)arg0 + 0x48); i++) {
        pt = &base[i];
        pt->t = t;
        b0 = func_151064B4(t);
        b1 = func_151064DC(t);
        b2 = func_15106510(t);
        b3 = func_15106540(t);
        d0 = func_15106558(t);
        d1 = func_15106584(t);
        d2 = func_151065BC(t);
        d3 = func_151065EC(t);
        pt->pos[0] = *(f32 *)((u8 *)arg0 + 0x14) * b0 + *(f32 *)((u8 *)arg0 + 0x20) * b1 + *(f32 *)((u8 *)arg0 + 0x2C) * b2 + *(f32 *)((u8 *)arg0 + 0x38) * b3;
        pt->pos[1] = *(f32 *)((u8 *)arg0 + 0x18) * b0 + *(f32 *)((u8 *)arg0 + 0x24) * b1 + *(f32 *)((u8 *)arg0 + 0x30) * b2 + *(f32 *)((u8 *)arg0 + 0x3C) * b3;
        pt->pos[2] = *(f32 *)((u8 *)arg0 + 0x1C) * b0 + *(f32 *)((u8 *)arg0 + 0x28) * b1 + *(f32 *)((u8 *)arg0 + 0x34) * b2 + *(f32 *)((u8 *)arg0 + 0x40) * b3;
        pt->v10[0] = *(f32 *)((u8 *)arg0 + 0x14) * d0 + *(f32 *)((u8 *)arg0 + 0x20) * d1 + *(f32 *)((u8 *)arg0 + 0x2C) * d2 + *(f32 *)((u8 *)arg0 + 0x38) * d3;
        pt->v10[1] = *(f32 *)((u8 *)arg0 + 0x18) * d0 + *(f32 *)((u8 *)arg0 + 0x24) * d1 + *(f32 *)((u8 *)arg0 + 0x30) * d2 + *(f32 *)((u8 *)arg0 + 0x3C) * d3;
        pt->v10[2] = *(f32 *)((u8 *)arg0 + 0x1C) * d0 + *(f32 *)((u8 *)arg0 + 0x28) * d1 + *(f32 *)((u8 *)arg0 + 0x34) * d2 + *(f32 *)((u8 *)arg0 + 0x40) * d3;
        if (func_15146078(pt->v10, pt->v1C, pt->v28) == 0) {
            pt->v1C[0] = 0.0f;
            pt->v1C[1] = 0.0f;
            pt->v1C[2] = 0.0f;
            pt->v28[0] = 0.0f;
            pt->v28[1] = 0.0f;
            pt->v28[2] = 0.0f;
        }
        t += step;
    }
}
f32 func_151064B4(f32 arg0) {
    f32 temp_fv1;

    temp_fv1 = 1.0f - arg0;
    return temp_fv1 * temp_fv1 * temp_fv1;
}
f32 func_151064DC(f32 arg0) {
    f32 temp_fv1;

    temp_fv1 = 1.0f - arg0;
    return 3.0f * arg0 * temp_fv1 * temp_fv1;
}
f32 func_15106510(f32 arg0) {
    return 3.0f * arg0 * arg0 * (1.0f - arg0);
}
f32 func_15106540(f32 arg0) {
    return arg0 * arg0 * arg0;
}
f32 func_15106558(f32 arg0) {
    f32 temp_fv1;

    temp_fv1 = 1.0f - arg0;
    return -3.0f * temp_fv1 * temp_fv1;
}
f32 func_15106584(f32 arg0) {
    return ((9.0f * arg0 * arg0) - (12.0f * arg0)) + 3.0f;
}
f32 func_151065BC(f32 arg0) {
    return (-9.0f * arg0 * arg0) + (6.0f * arg0);
}
f32 func_151065EC(f32 arg0) {
    return 3.0f * arg0 * arg0;
}
typedef struct Game133190CurveObject {
    u8 pad0[0x14];
    Vec3f first;
    u8 pad20[0x18];
    Vec3f last;
    u8 pad44[4];
    s32 count;
    f32 scale;
} Game133190CurveObject;

void *func_151061EC(Game133190BeamInstance *);
f32 func_150ADA68(void);

void func_15106610(void *arg0) {
    Game133190CurvePoint *control;
    f32 *output;
    Game133190CurvePoint *curControl;
    f32 *curOutput;
    s32 i;
    u32 random;
    f32 sp54;
    f32 sp50;

    control = (Game133190CurvePoint *)func_151061E0((s32)arg0);
    output = func_151061EC(arg0);
    *(Vec3f *)output = ((Game133190CurveObject *)arg0)->first;
    ((Vec3f *)output)[((Game133190CurveObject *)arg0)->count + 1] = ((Game133190CurveObject *)arg0)->last;
    for (i = 1, curOutput = output + 3, curControl = control; i < ((Game133190CurveObject *)arg0)->count + 1; i++) {
        // RULE-EXCEPTION: block, without it the cursor increments move into the first row at 0x15106710 (addiu $s3,$s3,12 inserted); score 520
        {
            // RULE-EXCEPTION: cursor copies, the reference copies them at 0x151066BC (or $s1,$s3,$zero) and 0x151066C4 (or $s0,$s4,$zero); using curOutput/curControl directly scores 2503
            f32 *dst = curOutput;
            Game133190CurvePoint *src = curControl;

            random = func_150ADA20();
            func_15143874(random & 0xFF, func_150ADA68() * ((Game133190CurveObject *)arg0)->scale, &sp50, &sp54);
            // RULE-EXCEPTION: operand order, v1C * sp50 first loads 0x28($s0) before 0x1C($s0) at 0x151066F8 (score 54); sum + pos swaps add.s operands (score 169)
            dst[0] = src->pos[0] + (src->v28[0] * sp54 + src->v1C[0] * sp50);
            dst[1] = src->pos[1] + (src->v28[1] * sp54 + src->v1C[1] * sp50);
            dst[2] = src->pos[2] + (src->v28[2] * sp54 + src->v1C[2] * sp50);
        }
        curOutput += 3;
        curControl++;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_151D5D60(void *, s16, s32, void **, u8 *);
Vec3f *func_15144B34(s32);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);

Gfx *func_151067B8(Gfx *gdl, Game133190BeamInstance *arg1, s16 arg2) {
    Vec3f *camera;
    Game133190BeamInstance *curve = arg1;
    Vtx_t *vtx;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    f32 lengthSquared;
    u8 flag;
    Vec3f *points;
    s32 i;
    Vec3f previous;

    func_151D5D60(arg1->cleared, arg2, arg1->vertexBytes, (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = func_15144B34(arg2);
    flag = 1;
    points = func_151061EC((Game133190BeamInstance *)arg1);
    gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[44], 0, 0, 0, 0, 0x2C, 0, 0, &flag, 3);
    gdl = func_15142C10(gdl, arg1->beam.color.bytes[0], arg1->beam.color.bytes[1], arg1->beam.color.bytes[2], arg1->beam.color.bytes[3], &flag);
    gdl = func_15142B7C(gdl, 0x200005, 0x1F0600);
    gdl = func_1513F4E4(gdl, 0x44, &flag);
    gdl = func_15142FBC(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[1][0] | D_800A4AC8[1][1], &flag);
    delta.x = points[1].x - points[0].x;
    delta.y = points[1].y - points[0].y;
    delta.z = points[1].z - points[0].z;
    toCamera.x = points[0].x - camera->x;
    toCamera.y = points[0].y - camera->y;
    toCamera.z = points[0].z - camera->z;
    normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
    normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
    normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared > 0.0001f) {
        f32 scale = arg1->beam.scale / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    vtx->ob[0] = points[0].x + normal.x;
    vtx->ob[1] = points[0].y + normal.y;
    vtx->ob[2] = points[0].z + normal.z;
    vtx->tc[0] = 0;
    vtx->tc[1] = 0;
    vtx++;
    vtx->ob[0] = points[0].x;
    vtx->ob[1] = points[0].y;
    vtx->ob[2] = points[0].z;
    vtx->tc[0] = 0x200;
    vtx->tc[1] = 0;
    vtx++;
    vtx->ob[0] = points[0].x - normal.x;
    vtx->ob[1] = points[0].y - normal.y;
    vtx->ob[2] = points[0].z - normal.z;
    vtx->tc[0] = 0x400;
    vtx->tc[1] = 0;
    vtx++;
    previous = points[0];
    for (i = 1; i < curve->beam.count + 2; i++) {
        Vec3f *point = &points[i];

        delta.x = previous.x - point->x;
        delta.y = previous.y - point->y;
        delta.z = previous.z - point->z;
        toCamera.x = point->x - camera->x;
        toCamera.y = point->y - camera->y;
        toCamera.z = point->z - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared > 0.0001f) {
            f32 scale = arg1->beam.scale / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        vtx->ob[0] = point->x - normal.x;
        vtx->ob[1] = point->y - normal.y;
        vtx->ob[2] = point->z - normal.z;
        vtx->tc[0] = 0;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = point->x;
        vtx->ob[1] = point->y;
        vtx->ob[2] = point->z;
        vtx->tc[0] = 0x200;
        vtx->tc[1] = 0;
        vtx++;
        vtx->ob[0] = point->x + normal.x;
        vtx->ob[1] = point->y + normal.y;
        vtx->ob[2] = point->z + normal.z;
        vtx->tc[0] = 0x400;
        vtx->tc[1] = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 6, 6, 0);
        gSP1Triangle(gdl++, 0, 1, 3, 0);
        gSP1Triangle(gdl++, 1, 4, 3, 0);
        gSP1Triangle(gdl++, 1, 2, 5, 0);
        gSP1Triangle(gdl++, 1, 5, 4, 0);
        previous = *point;
    }
    return gdl;
}
void func_15106E78(struct Game133190BeamInstance *);
void func_1510761C(struct TimedEffect *);

typedef void (*Game133190Callback)(void *);
void func_151D5E30(void *);

void func_15106E78(Game133190BeamInstance *arg0) {
    Game133190BeamInstance *var_a1;
    Game133190Callback temp_v0;
    void *temp_a0;
    void *temp_a0_2;

    var_a1 = arg0;
    temp_v0 = (Game133190Callback)D_80088C18[var_a1->beam.mode];
    if (temp_v0 != 0) {
        temp_v0(var_a1);
    }
    temp_a0 = var_a1->ends[0];
    if (temp_a0 != 0) {
        func_1516972C(temp_a0);
    }
    temp_a0_2 = var_a1->ends[1];
    if (temp_a0_2 != 0) {
        func_1516972C(temp_a0_2);
    }
    func_151D5E30(var_a1->cleared);
}
void func_15106EF8(void *arg0) {
    func_15106E78(arg0);
    func_15169804(arg0);
}
void func_15106F24(void *arg0) {
    func_15106E78(arg0);
    func_15169824(arg0);
}

void func_15106F50(Game133190BeamInstance *arg0, s32 arg1, u8 arg2, s32 arg3) {
    void (*temp_v0)(void *, s32, u8, s32);

    temp_v0 = D_80088C28[arg0->beam.mode];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2, arg3);
    }
}
typedef struct Game133190FourTriples {
    Vec3i values[4];
} Game133190FourTriples;

typedef struct Game133190SpawnPacket {
    s32 count;
    s32 field44;
    s32 field48;
    s32 pad4C;
    Game133190FourTriples positions;
    u8 field80;
    u8 pad81[3];
} Game133190SpawnPacket;

typedef struct Game133190BeamConfig {
    f32 scaleBase, scaleRange, width, speedBase, speedRange;
    s16 spread, lower, upper, lifeBase, lifeRange;
    u8 pad1E[2];
    s32 countBase, countRange;
    u8 red, green, blue, alphaBase, alphaRange;
} Game133190BeamConfig;
typedef struct Game133190BeamChain {
    s32 count, index;
    Game133190BeamInstance *child;
    Vec3f *points;
    Game133190BeamConfig config;
} Game133190BeamChain;

typedef struct Game133190HandlerPayload {
    Game133190BeamChain chain;
    u8 handler;             // row of D_80088C38
} Game133190HandlerPayload;

typedef struct Game133190ChainObject {
    u8 pad0[0x28];
    Game133190BeamChain chain;
} Game133190ChainObject;

void *func_10022EC0(void *, const void *, u32);
void func_151070F8(struct Game133190ChainObject *, s16, s16, f32);

typedef struct Game133190BeamPayload {
    Game133190SpawnPacket packet;
    s32 unk_44;
    Vec3i points[1];        // packet.count of them
} Game133190BeamPayload;

// arg4 is f32: forwarded in a3 to func_151070F8 (mtc1 a3 at 0x1510712C);
// callers in game_131F30.c and game_E35C0.c pass float literals.
s32 func_15106F98(Vec3i *arg0, Vec3i *arg1,
                  s32 arg2, Game133190FourTriples *arg3, f32 arg4,
                  u8 arg5, u8 arg6, s32 arg7) {
    s32 result;
    Game133190SpawnPacket packet;
    Game133190BeamChain *object;

    packet.count = (1 << arg2) + 1;
    packet.field48 = 0;
    packet.field44 = 0;
    packet.positions = *arg3;
    packet.field80 = arg5;
    result = func_15149130(0, -1, 0x3E, -1, 0, 0x30,
                           (packet.count * 0xC) + 0x48, arg6, arg7);
    if (result != 0) {
        object = &((Game133190ChainObject *)result)->chain;
        func_10022EC0(object, &packet, 0x44);
        object->points = (Vec3f *)((Game133190BeamPayload *)object)->points;
        ((Vec3i *)object->points)[0] = *arg0;
        ((Vec3i *)object->points)[packet.count - 1] = *arg1;
        func_151070F8((Game133190ChainObject *)result, 0, (s16)(packet.count - 1), arg4);
    }
    return result;
}

void func_151070F8(Game133190ChainObject *arg0, s16 first, s16 last, f32 amp) {
    Game133190BeamChain *chain = &arg0->chain;
    s16 middle;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 scale;
    Vec3f *start;

    if (last - first < 2) {
        return;
    }
    start = &chain->points[first];
    middle = first + ((last - first) >> 1);
    dx = chain->points[last].x - chain->points[first].x;
    dy = chain->points[last].y - chain->points[first].y;
    dz = chain->points[last].z - chain->points[first].z;
    scale = func_150ADA68() * (amp + amp) + (0.5f - amp);
    chain->points[middle].x = start->x + dx * scale;
    chain->points[middle].y = start->y + dy * scale;
    chain->points[middle].z = start->z + dz * scale;
    func_151070F8(arg0, first, middle, amp);
    func_151070F8(arg0, middle, last, amp);
}


typedef struct Game133190Contact {
    u8 pad0[8];
    Vec3f point;
    u8 pad14[0x45];
    u8 hit;
    u8 pad5A[0xA];
} Game133190Contact;


Game133190BeamInstance *func_15105CE0(Game133190Beam *, s32, u8, s32);
void func_15143794(s16, s16, f32, void *);

void func_151072BC(TimedEffect *arg0) {
    Game133190BeamChain *chain;
    Game133190Beam beam;
    TimedEffect *owner;
    Vec3f direction;
    Game133190BeamConfig *config;

    chain = (Game133190BeamChain *)(arg0 + 1);
    if (((Game133190BeamChain *)(arg0 + 1))->child == NULL) {
        if (chain->index >= chain->count - 1) {
            arg0->timer = -1;
            arg0->flags |= 1;
            return;
        }
        owner = arg0;
        beam.enabled = 1;
        beam.flag = -1;
        config = &chain->config;
        beam.scale = func_150ADA68() * config->scaleRange + config->scaleBase;
        beam.width = config->width;
        beam.lower = config->lower;
        beam.upper = config->upper;
        beam.position = chain->points[chain->index];
        beam.contact = chain->points[chain->index + 1];
        func_15143794((s16)(func_150ADA20() & 0xFF),
            (s16)(func_150ADA20() % (u32)(config->spread + 1) - (config->spread >> 1) - 0x40),
            func_150ADA68() * config->speedRange + config->speedBase, &direction);
        beam.axis0.x = beam.position.x + direction.x;
        beam.axis0.y = beam.position.y + direction.y;
        beam.axis0.z = beam.position.z + direction.z;
        func_15143794((s16)(func_150ADA20() & 0xFF),
            (s16)(func_150ADA20() % (u32)(config->spread + 1) - (config->spread >> 1) - 0x40),
            func_150ADA68() * config->speedRange + config->speedBase, &direction);
        beam.axis1.x = beam.contact.x + direction.x;
        beam.axis1.y = beam.contact.y + direction.y;
        beam.axis1.z = beam.contact.z + direction.z;
        beam.color.bytes[0] = config->red;
        beam.color.bytes[1] = config->green;
        beam.color.bytes[2] = config->blue;
        beam.life = func_150ADA20() % (u32)(config->lifeRange + 1) + config->lifeBase;
        beam.color.bytes[3] = func_150ADA20() % (u32)(config->alphaRange + 1) + config->alphaBase;
        beam.mode = 1;
        beam.count = func_150ADA20() % (u32)(config->countRange + 1) + config->countBase;
        chain->child = func_15105CE0(&beam, 4, arg0->unk_0C, arg0->link.group);
        if (chain->child != NULL) {
            func_10022EC0(chain->child->holder, &owner, 4U);
        }
        chain->index++;
    }
}

Game133190Holder *func_15107604(Game133190BeamInstance *arg0) {
    Game133190Holder *holder;
    Game133190Subobject *subobject = &arg0->holder->target->subobject;

    holder = arg0->holder;
    subobject->field_8 = 0;
    return holder;
}

void func_1510761C(TimedEffect *arg0) {
    void **field_30 = (void **)&((Game133190BeamChain *)(arg0 + 1))->child;

    if (*field_30 != 0) {
        func_1516972C((void *)*field_30);
    }
}
void func_1510764C(void *arg0) {
    func_1510761C(arg0);
    func_1514933C(arg0);
}
void func_15107678(void *arg0) {
    func_1510761C(arg0);
    func_15149368(arg0);
}
typedef void (*Game133190HandlerCallback)(void *, s32, u8);

void func_151076A4(TimedEffect *arg0, s32 arg1, u8 arg2) {
    u8 *handler;

    handler = &((Game133190HandlerPayload *)(arg0 + 1))->handler;
    if (D_80088C38[((Game133190HandlerPayload *)(arg0 + 1))->handler] != 0) {
        D_80088C38[*handler](arg0, arg1, arg2);
    }
}
typedef struct Game133190Owner {
    void *owner;
    u8 kind;
    u8 pad5;
    s16 first;
    s16 second;
    u8 padA[2];
} Game133190Owner;

/* Pointer-leading ABI proved by raw actor dereference and independent caller. */
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_15107A20(struct127 *, s16, s16, Vec3f *, void *);
void func_15107AE0(void *, void *, void *, void *);
Game133190BeamInstance *func_15105CE0(Game133190Beam *, s32, u8, s32);

Game133190BeamInstance *func_15107700(struct127 *arg0, s16 arg1, s16 arg2, s16 arg3,
                              s32 arg4, f32 arg5, f32 arg6, s16 arg7,
                              s16 arg8, Game133190Color *arg9, u8 arg10, s32 arg11) {
    Game133190Owner owner;
    Game133190BeamInstance *result;
    Game133190Beam beam;
    Game133190Contact contact;
    Vec3f origin;

    if (arg0->jointMatrices == 0) {
        return 0;
    }
    owner.owner = arg0;
    owner.kind = arg0->unique_id;
    owner.first = arg1;
    owner.second = arg2;
    beam.life = (arg3 == -1) ? 300 : arg3;
    {
        s8 enabled;

        if (arg3 == -1) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        beam.enabled = enabled;
        beam.flag = 0;
        beam.count = arg4;
        beam.width = arg5;
        beam.scale = arg6;
        beam.lower = arg7;
        beam.upper = arg8;
        beam.color = *arg9;
        beam.mode = 2;
    }
    func_15107A20(arg0, arg1, arg2, &beam.position, &origin);
    func_15081690(arg0, beam.position.x, beam.position.y, beam.position.z,
                  beam.position.x - origin.x, beam.position.y - origin.y,
                  beam.position.z - origin.z, &contact, 0.0f, 0, 1, 1, -1, 0, 0);
    if (contact.hit == 0) {
        return 0;
    }
    beam.contact = contact.point;
    func_15107AE0(&beam.position, &beam.contact, &beam.axis0, &beam.axis1);
    result = func_15105CE0(&beam, 12, arg10, arg11);
    if (result != 0) {
        func_10022EC0(result->holder, &owner, sizeof(owner));
    }
    return result;
}

void func_15169850(void *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_151078E4(Game133190BeamInstance *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_a2;

    temp_a2 = (s32)arg0->holder;
    func_15169850(arg1, (s32) arg2, temp_a2, temp_a2 + 4, (s32)arg0);
}
void func_15107A20(struct127 *, s16, s16, Vec3f *, void *);
void func_15107AE0(void *, void *, void *, void *);

s32 func_15107924(void *arg0, s8 *arg1) {
    typedef struct { f32 x; f32 y; f32 z; } Vector;
    void *temp_v0;
    void *temp_t6;
    Vector sp2C;

    temp_v0 = *(void **)((u8 *)arg0 + 0x60);
    temp_t6 = *(void **)temp_v0;
    if ((*(s32 *)temp_t6 == 0) ||
        (*(u8 *)((u8 *)temp_v0 + 4) !=
         *(u8 *)((u8 *)temp_t6 + 0x3B))) {
        return 0;
    }
    *arg1 = 0;
    sp2C = *(Vector *)((u8 *)arg0 + 0x14);
    func_15107A20(temp_t6, *(s16 *)((u8 *)temp_v0 + 6),
                   *(s16 *)((u8 *)temp_v0 + 8), (Vec3f *)((u8 *)arg0 + 0x14), 0);
    if ((sp2C.x != *(f32 *)((u8 *)arg0 + 0x14)) ||
        (sp2C.y != *(f32 *)((u8 *)arg0 + 0x18)) ||
        (sp2C.z != *(f32 *)((u8 *)arg0 + 0x1C))) {
        *arg1 = 1;
        func_15107AE0((u8 *)arg0 + 0x14, (u8 *)arg0 + 0x38,
                      (u8 *)arg0 + 0x20, (u8 *)arg0 + 0x2C);
    }
    return 1;
}
void func_15143794(s16, s16, f32, void *);

void func_15107A20(struct127 *arg0, s16 arg1, s16 arg2, Vec3f *arg3, void *arg4) {
    f32 sp2C[3];
    f32 sp28;
    f32 sp24;

    func_1515C244(arg0, sp2C, &sp28, &sp24);
    func_15143794(arg1, arg2, sp28, arg3);
    arg3->y *= arg0->collisionHeightOverRadius;
    arg3->x += sp2C[0];
    arg3->y += sp2C[1];
    arg3->z += sp2C[2];
    if (arg4 != 0) {
        *(Vec3f *)arg4 = *(Vec3f *)sp2C;
    }
}

void func_15107AE0(void *arg0, void *arg1, void *arg2, void *arg3) {
    f32 *start = arg0;
    f32 *end = arg1;
    f32 *first = arg2;
    f32 *second = arg3;
    f32 dx;
    f32 dy;
    f32 dz;

    dx = end[0] - start[0];
    dy = end[1] - start[1];
    dz = end[2] - start[2];
    first[0] = start[0] + dx * 0.333f;
    first[1] = start[1] + dy * 0.333f;
    first[2] = start[2] + dz * 0.333f;
    second[0] = start[0] + dx * 0.6667f;
    second[1] = start[1] + dy * 0.6667f;
    second[2] = start[2] + dz * 0.6667f;
}
void func_15143794(s16, s16, f32, void *);
void func_151C329C(f32 *, u8, s32);

void func_15107B78(struct127 *arg0, s16 arg1, s16 arg2, u8 arg3, s32 arg4) {
    f32 result[3];
    f32 offsets[3];
    f32 temp_1;
    f32 temp_2;

    if (arg0->jointMatrices != 0) {
        func_1515C244(arg0, offsets, &temp_1, &temp_2);
        func_15143794(arg1, arg2, temp_1, result);
        result[1] = arg0->collisionHeightOverRadius * result[1];
        result[0] = offsets[0] + result[0];
        result[1] = offsets[1] + result[1];
        result[2] = offsets[2] + result[2];
        func_151C329C(result, arg3, arg4);
    }
}
typedef struct Game133190Attachment {
    void *owner;
    u8 kind;
    u8 pad5[3];
    Vec3f offset;
    u8 transform;
    u8 pad15[3];
} Game133190Attachment;

void func_15107F54(struct127 *, u8, f32 *, f32 *);

Game133190BeamInstance *func_15107C1C(struct127 *arg0, u8 arg1, f32 *arg2,
                               s16 arg3, s16 arg4, s16 arg5, s32 arg6,
                               f32 arg7, f32 arg8, s16 arg9, s16 arg10,
                               Game133190Color *arg11, u8 arg12, s32 arg13) {
    Game133190Attachment attachment;
    Game133190BeamInstance *result;
    Game133190Beam beam;
    Game133190Contact contact;
    Vec3f direction;
    s8 enabled;

    if (arg0->jointMatrices == 0) {
        return 0;
    }
    attachment.owner = arg0;
    attachment.kind = arg0->unique_id;
    attachment.offset = *(Vec3f *)arg2;
    attachment.transform = arg1;
    if (arg5 == -1) {
        beam.life = 300;
    } else {
        beam.life = arg5;
    }
    if (arg5 == -1) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    beam.enabled = enabled;
    beam.flag = 1;
    beam.count = arg6;
    beam.width = arg7;
    beam.scale = arg8;
    beam.lower = arg9;
    beam.upper = arg10;
    beam.color = *arg11;
    beam.mode = 3;
    func_15107F54(arg0, arg1, arg2, &beam.position.x);
    func_15143794(arg3, arg4, 1.0f, &direction);
    func_15081690(arg0, beam.position.x, beam.position.y, beam.position.z,
                  direction.x, direction.y, direction.z,
                  &contact, 300.0f, 0, 1, 1, -1, 0, 0);
    if (contact.hit == 0) {
        beam.contact.x = beam.position.x;
        beam.contact.x += direction.x * 300.0f;
        beam.contact.y = beam.position.y;
        beam.contact.y += direction.y * 300.0f;
        beam.contact.z = beam.position.z;
        beam.contact.z += direction.z * 300.0f;
    } else {
        beam.contact = contact.point;
    }
    func_15107AE0(&beam.position, &beam.contact, &beam.axis0, &beam.axis1);
    result = func_15105CE0(&beam, 0x18, arg12, arg13);
    if (result != 0) {
        func_10022EC0(result->holder, &attachment, sizeof(attachment));
    }
    return result;
}
void func_15107F54(struct127 *, u8, f32 *, f32 *);
void func_15107AE0(void *, void *, void *, void *);

s32 func_15107E48(u8 *arg0, s8 *arg1) {
    u8 *temp_s1;
    u8 *temp_v0;
    f32 sp24[3];

    temp_v0 = (void *)(*(void **)((u8 *)arg0 + 0x60));
    temp_s1 = (void *)(*(void **)((u8 *)temp_v0 + 0));
    if ((*(s32 *)((u8 *)temp_s1 + 0) == 0) || (*(u8 *)((u8 *)temp_v0 + 4) != *(u8 *)((u8 *)temp_s1 + 0x3B))) {
        return 0;
    }
    if (*(s32 *)((u8 *)temp_s1 + 0x1D4) == 0) {
        return 0;
    }
    *arg1 = 0;
    *(Vec3f *)sp24 = *(Vec3f *)(arg0 + 0x14);
    func_15107F54((struct127 *)temp_s1, *(u8 *)((u8 *)temp_v0 + 0x14), (f32 *) (temp_v0 + 8), (f32 *)(arg0 + 0x14));
    if ((sp24[0] != *(f32 *)((u8 *)arg0 + 0x14)) || (sp24[1] != *(f32 *)((u8 *)arg0 + 0x18)) || (sp24[2] != *(f32 *)((u8 *)arg0 + 0x1C))) {
        *arg1 = 1;
        func_15107AE0((f32 *)(arg0 + 0x14), arg0 + 0x38, arg0 + 0x20, arg0 + 0x2C);
    }
    return 1;
}
/* Call context: func_15143134: unique active project prototype */
void func_15143134(const f32 *, f32 *, s32);

void func_15107F54(struct127 *arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    func_15143134(arg2, arg3, (s32)((f32 (*)[4][4])arg0->jointMatrices)[arg1]);
}
void func_15107F98(Game133190BeamInstance *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_a2;

    temp_a2 = (s32)arg0->holder;
    func_15169850(arg1, (s32) arg2, temp_a2, temp_a2 + 4, (s32)arg0);
}

/*
 * This unit's complete .data section, 0x80088BE0-0x80088C44 plus end-of-object
 * padding to 0x80088C50: two display lists that native code does not reference
 * (the record at 0x8008C1A8, which carries this unit's callbacks, points at
 * them) and four callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_80088BE0[] = {
    gsDPPipeSync(),
    gsSPMatrix(&D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx D_80088C00[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*D_80088C10[])(void *, u8 *) = {
    (Game133190EventCallback)func_15107924,
    (Game133190EventCallback)func_15107E48,
};
void (*D_80088C18[])(void *) = {
    NULL,
    (Game133190Callback)func_15107604,
    NULL,
    NULL,
};
void (*D_80088C28[])(void *, s32, u8, s32) = {
    NULL,
    NULL,
    (void (*)(void *, s32, u8, s32))func_151078E4,
    (void (*)(void *, s32, u8, s32))func_15107F98,
};
void (*D_80088C38[])(void *, s32, u8) = {
    NULL,
    (Game133190HandlerCallback)func_150B6450,
    (Game133190HandlerCallback)func_1510550C,
};
