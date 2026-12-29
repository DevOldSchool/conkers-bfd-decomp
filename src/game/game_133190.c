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
void electric_arc_jitter_points(void *);

typedef struct Game133190Color {
    u8 bytes[4];
} Game133190Color;

typedef struct Game133190Beam {
    s16 life;
    u8 enabled;             // bit 0: count life down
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
    SpriteEffect *ends[2];
    u8 cleared[0x10];
    s32 vertexBytes;
} Game133190BeamInstance;

void electric_arc_update_curve(Game133190BeamInstance *);
void *memcpy(void *, const void *, u32);
void bzero(void *, s32);

Game133190BeamInstance *electric_arc_create(Game133190Beam *arg0, s32 arg1, u8 arg2, s32 group) {
    s32 count;
    s32 points;
    u8 index;
    Game133190BeamInstance *result;

    points = arg0->count + 2;
    count = arg0->count;
    result = effect_create(0x40, group, count * sizeof(Game133190CurvePoint) + points * sizeof(Vec3i) + arg1 + sizeof(Game133190BeamInstance), 1, arg2, 1);
    if (result == NULL) {
        return NULL;
    }
    memcpy(&result->beam, arg0, sizeof(Game133190Beam));
    result->holder = (Game133190Holder *)((u8 *)result + count * sizeof(Game133190CurvePoint) + points * sizeof(Vec3i) + sizeof(Game133190BeamInstance));
    result->step = 1.0f / (f32)(arg0->count + 1);
    result->timer = random_u32() % (u32)(arg0->upper + 1) + arg0->lower;
    electric_arc_update_curve(result);
    electric_arc_jitter_points(result);
    result->ends[0] = NULL;
    result->ends[1] = NULL;
    bzero(result->cleared, 0x10);
    result->vertexBytes = (result->beam.count + 2) * 3 * sizeof(Vtx);
    {
        SpriteEffectParams descriptor;
        s16 flipX;

        descriptor.texture = 0x2B;
        descriptor.modes = 0x4404;
        descriptor.geometrySet = 0x200005;
        descriptor.geometryClear = 0;
        descriptor.timer = 0x12C;
        descriptor.frame = 0;
        descriptor.frameSpeed = 0;
        descriptor.red = 0xFF;
        descriptor.green = 0xFF;
        descriptor.blue = 0xFF;
        descriptor.colorAlpha = 0xFF;
        descriptor.red2 = arg0->color.bytes[0];
        descriptor.green2 = arg0->color.bytes[1];
        descriptor.blue2 = arg0->color.bytes[2];
        descriptor.alpha = arg0->color.bytes[3];
        descriptor.intensity = 0xFF;
        descriptor.offset = gVectorZero;
        descriptor.velocity = gVectorZero;
        descriptor.fadeTime = 1;
        descriptor.fadeRate = 0xFF;
        descriptor.resizeTime = 1;
        descriptor.flags = 0xC000;
        descriptor.primMode = 6;
        descriptor.envMode = 6;
        descriptor.updateCallback = -1;
        descriptor.expiredCallback = -1;
        descriptor.drawCallback = -1;
        descriptor.callbackSet = 0;
        descriptor.visibility = 0;
        descriptor.viewMask = 0xFF;
        descriptor.minSize = 0;
        descriptor.gravity = 0.0f;
        descriptor.resizeRate = 1.0f;
        descriptor.maxSize = 1000000.0f;
        descriptor.halfHeight = arg0->scale * 0.07692308f * 200.0f;
        descriptor.halfWidth = descriptor.halfHeight;
        for (index = 0; index < 2; index++) {
            descriptor.position = (&arg0->position)[index == 0 ? 0 : 3];
            flipX = random_u32() ? 0x40 : 0;
            descriptor.flags = (random_u32() ? 0x80 : 0) | flipX;
            result->ends[index] = sprite_effect_create_with_ground(&descriptor, 0, NULL, 0, arg2, group);
        }
    }
    return (Game133190BeamInstance *)result;
}

void electric_arc_update(Game133190BeamInstance *arg0) {
    Game133190EventCallback temp_v1;
    u8 sp2B;

    /* Keep field reads inline: named index/pointer locals change IDO stack layout. */
    sp2B = 0;
    if (arg0->beam.flag != -1) {
        temp_v1 = gElectricArcUpdateCallbacks[arg0->beam.flag];
        if ((temp_v1 != 0) && (temp_v1(arg0, &sp2B) == 0)) {
            effect_destroy(arg0);
        }
    }
    if (arg0->beam.enabled & 1) {
        arg0->beam.life = (s16)(arg0->beam.life - gFrameTicks);
        if (arg0->beam.life < 0) {
            effect_destroy(arg0);
        }
    }
    if (sp2B != 0) {
        electric_arc_update_curve(arg0);
    }
    arg0->timer = (s16)(arg0->timer - gFrameTicks);
    if (arg0->timer < 0) {
        electric_arc_jitter_points(arg0);
        arg0->timer = (s16)(arg0->beam.lower + (random_u32() % (u32)(arg0->beam.upper + 1)));
    }
    if (arg0->ends[0] != 0) {
        arg0->ends[0]->position = arg0->beam.position;
    }
    if (arg0->ends[1] != 0) {
        arg0->ends[1]->position = arg0->beam.contact;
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
/* Call context: bezier_weight_0: unique active project prototype */
/* Call context: bezier_weight_1: unique active project prototype */
/* Call context: bezier_weight_2: unique active project prototype */
/* Call context: bezier_weight_3: unique active project prototype */
/* Call context: func_15106558: unique active project prototype */
/* Call context: func_15106584: unique active project prototype */
/* Call context: func_151065BC: unique active project prototype */
/* Call context: func_151065EC: unique active project prototype */
f32 bezier_weight_0(f32);
f32 bezier_weight_1(f32);
f32 bezier_weight_2(f32);
f32 bezier_weight_3(f32);
f32 func_15106558(f32);
f32 func_15106584(f32);
f32 func_151065BC(f32);
f32 func_151065EC(f32);
s32 vector_get_perpendiculars(void *, void *, void *);

void electric_arc_update_curve(Game133190BeamInstance *arg0) {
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

    base = (Game133190CurvePoint *)func_151061E0((s32)arg0);
    step = arg0->step;
    t = step;
    for (i = 0; i < arg0->beam.count; i++) {
        pt = &base[i];
        pt->t = t;
        b0 = bezier_weight_0(t);
        b1 = bezier_weight_1(t);
        b2 = bezier_weight_2(t);
        b3 = bezier_weight_3(t);
        d0 = func_15106558(t);
        d1 = func_15106584(t);
        d2 = func_151065BC(t);
        d3 = func_151065EC(t);
        pt->pos[0] = arg0->beam.contact.x * b3 + (arg0->beam.position.x * b0 + arg0->beam.axis0.x * b1 + arg0->beam.axis1.x * b2);
        pt->pos[1] = arg0->beam.contact.y * b3 + (arg0->beam.position.y * b0 + arg0->beam.axis0.y * b1 + arg0->beam.axis1.y * b2);
        pt->pos[2] = arg0->beam.contact.z * b3 + (arg0->beam.position.z * b0 + arg0->beam.axis0.z * b1 + arg0->beam.axis1.z * b2);
        pt->v10[0] = arg0->beam.contact.x * d3 + (arg0->beam.position.x * d0 + arg0->beam.axis0.x * d1 + arg0->beam.axis1.x * d2);
        pt->v10[1] = arg0->beam.contact.y * d3 + (arg0->beam.position.y * d0 + arg0->beam.axis0.y * d1 + arg0->beam.axis1.y * d2);
        pt->v10[2] = arg0->beam.contact.z * d3 + (arg0->beam.position.z * d0 + arg0->beam.axis0.z * d1 + arg0->beam.axis1.z * d2);
        if (vector_get_perpendiculars(pt->v10, pt->v1C, pt->v28) == 0) {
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
f32 bezier_weight_0(f32 arg0) {
    f32 temp_fv1;

    temp_fv1 = 1.0f - arg0;
    return temp_fv1 * temp_fv1 * temp_fv1;
}
f32 bezier_weight_1(f32 arg0) {
    f32 temp_fv1;

    temp_fv1 = 1.0f - arg0;
    return 3.0f * arg0 * temp_fv1 * temp_fv1;
}
f32 bezier_weight_2(f32 arg0) {
    return 3.0f * arg0 * arg0 * (1.0f - arg0);
}
f32 bezier_weight_3(f32 arg0) {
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
f32 random_fraction(void);

void electric_arc_jitter_points(void *arg0) {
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

            random = random_u32();
            math_polar_to_xy(random & 0xFF, random_fraction() * ((Game133190CurveObject *)arg0)->scale, &sp50, &sp54);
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
void double_buffer_get(void *, s16, s32, void **, u8 *);
Vec3f *camera_get_position(s32);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *electric_arc_draw(Gfx *gdl, Game133190BeamInstance *arg1, s16 arg2) {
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

    double_buffer_get(arg1->cleared, arg2, arg1->vertexBytes, (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = camera_get_position(arg2);
    flag = 1;
    points = func_151061EC((Game133190BeamInstance *)arg1);
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[44], 0, 0, 0, 0, 0x2C, 0, 0, &flag, 3);
    gdl = render_set_env_color(gdl, arg1->beam.color.bytes[0], arg1->beam.color.bytes[1], arg1->beam.color.bytes[2], arg1->beam.color.bytes[3], &flag);
    gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
    gdl = render_set_combine_mode(gdl, 0x44, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[1][0] | gRenderModes[1][1], &flag);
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
void electric_arc_release(struct Game133190BeamInstance *);
void electric_arc_chain_destroy_child(struct TimedEffect *);

typedef void (*Game133190Callback)(void *);
void effect_release_slots(void *);

void electric_arc_release(Game133190BeamInstance *arg0) {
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
        effect_destroy(temp_a0);
    }
    temp_a0_2 = var_a1->ends[1];
    if (temp_a0_2 != 0) {
        effect_destroy(temp_a0_2);
    }
    effect_release_slots(var_a1->cleared);
}
void electric_arc_free_later(void *arg0) {
    electric_arc_release(arg0);
    effect_free_later(arg0);
}
void electric_arc_free(void *arg0) {
    electric_arc_release(arg0);
    effect_free(arg0);
}

void electric_arc_call_event(Game133190BeamInstance *arg0, s32 arg1, u8 arg2, s32 arg3) {
    void (*temp_v0)(void *, s32, u8, s32);

    temp_v0 = gElectricArcEventCallbacks[arg0->beam.mode];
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
    u8 handler;             // row of gElectricArcChainEventCallbacks
} Game133190HandlerPayload;

typedef struct Game133190ChainObject {
    u8 pad0[0x28];
    Game133190BeamChain chain;
} Game133190ChainObject;

void *memcpy(void *, const void *, u32);
void electric_arc_chain_subdivide(struct Game133190ChainObject *, s16, s16, f32);

typedef struct Game133190BeamPayload {
    Game133190SpawnPacket packet;
    s32 unk_44;
    Vec3i points[1];        // packet.count of them
} Game133190BeamPayload;

// arg4 is f32: forwarded in a3 to electric_arc_chain_subdivide (mtc1 a3 at 0x1510712C);
// callers in game_131F30.c and game_E35C0.c pass float literals.
s32 electric_arc_chain_create(Vec3i *arg0, Vec3i *arg1,
                  s32 arg2, Game133190FourTriples *arg3, f32 arg4,
                  u8 arg5, u8 arg6, s32 group) {
    s32 result;
    Game133190SpawnPacket packet;
    Game133190BeamChain *object;

    packet.count = (1 << arg2) + 1;
    packet.field48 = 0;
    packet.field44 = 0;
    packet.positions = *arg3;
    packet.field80 = arg5;
    result = timer_callback_object_create(0, -1, 0x3E, -1, 0, 0x30,
                           (packet.count * 0xC) + 0x48, arg6, group);
    if (result != 0) {
        object = &((Game133190ChainObject *)result)->chain;
        memcpy(object, &packet, 0x44);
        object->points = (Vec3f *)((Game133190BeamPayload *)object)->points;
        ((Vec3i *)object->points)[0] = *arg0;
        ((Vec3i *)object->points)[packet.count - 1] = *arg1;
        electric_arc_chain_subdivide((Game133190ChainObject *)result, 0, (s16)(packet.count - 1), arg4);
    }
    return result;
}

void electric_arc_chain_subdivide(Game133190ChainObject *arg0, s16 first, s16 last, f32 amp) {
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
    scale = random_fraction() * (amp + amp) + (0.5f - amp);
    chain->points[middle].x = start->x + dx * scale;
    chain->points[middle].y = start->y + dy * scale;
    chain->points[middle].z = start->z + dz * scale;
    electric_arc_chain_subdivide(arg0, first, middle, amp);
    electric_arc_chain_subdivide(arg0, middle, last, amp);
}


typedef struct Game133190Contact {
    u8 pad0[8];
    Vec3f point;
    u8 pad14[0x45];
    u8 hit;
    u8 pad5A[0xA];
} Game133190Contact;


Game133190BeamInstance *electric_arc_create(Game133190Beam *, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);

void electric_arc_chain_update(TimedEffect *arg0) {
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
        beam.scale = random_fraction() * config->scaleRange + config->scaleBase;
        beam.width = config->width;
        beam.lower = config->lower;
        beam.upper = config->upper;
        beam.position = chain->points[chain->index];
        beam.contact = chain->points[chain->index + 1];
        math_spherical_to_vector((s16)(random_u32() & 0xFF),
            (s16)(random_u32() % (u32)(config->spread + 1) - (config->spread >> 1) - 0x40),
            random_fraction() * config->speedRange + config->speedBase, &direction);
        beam.axis0.x = beam.position.x + direction.x;
        beam.axis0.y = beam.position.y + direction.y;
        beam.axis0.z = beam.position.z + direction.z;
        math_spherical_to_vector((s16)(random_u32() & 0xFF),
            (s16)(random_u32() % (u32)(config->spread + 1) - (config->spread >> 1) - 0x40),
            random_fraction() * config->speedRange + config->speedBase, &direction);
        beam.axis1.x = beam.contact.x + direction.x;
        beam.axis1.y = beam.contact.y + direction.y;
        beam.axis1.z = beam.contact.z + direction.z;
        beam.color.bytes[0] = config->red;
        beam.color.bytes[1] = config->green;
        beam.color.bytes[2] = config->blue;
        beam.life = random_u32() % (u32)(config->lifeRange + 1) + config->lifeBase;
        beam.color.bytes[3] = random_u32() % (u32)(config->alphaRange + 1) + config->alphaBase;
        beam.mode = 1;
        beam.count = random_u32() % (u32)(config->countRange + 1) + config->countBase;
        chain->child = electric_arc_create(&beam, 4, arg0->unk_0C, arg0->link.group);
        if (chain->child != NULL) {
            memcpy(chain->child->holder, &owner, 4U);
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

void electric_arc_chain_destroy_child(TimedEffect *arg0) {
    void **field_30 = (void **)&((Game133190BeamChain *)(arg0 + 1))->child;

    if (*field_30 != 0) {
        effect_destroy((void *)*field_30);
    }
}
void electric_arc_chain_free_later(void *arg0) {
    electric_arc_chain_destroy_child(arg0);
    timed_effect_free_later(arg0);
}
void electric_arc_chain_free(void *arg0) {
    electric_arc_chain_destroy_child(arg0);
    timed_effect_free(arg0);
}
typedef void (*Game133190HandlerCallback)(void *, s32, u8);

void electric_arc_chain_event(TimedEffect *arg0, s32 arg1, u8 arg2) {
    u8 *handler;

    handler = &((Game133190HandlerPayload *)(arg0 + 1))->handler;
    if (gElectricArcChainEventCallbacks[((Game133190HandlerPayload *)(arg0 + 1))->handler] != 0) {
        gElectricArcChainEventCallbacks[*handler](arg0, arg1, arg2);
    }
}
typedef struct Game133190Owner {
    Actor *owner;
    u8 kind;                // the unique_id of owner
    u8 pad5;
    s16 first;
    s16 second;
    u8 padA[2];
} Game133190Owner;

/* Pointer-leading ABI proved by raw actor dereference and independent caller. */
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void actor_get_surface_point(Actor *, s16, s16, Vec3f *, void *);
void electric_arc_set_straight_axes(void *, void *, void *, void *);
Game133190BeamInstance *electric_arc_create(Game133190Beam *, s32, u8, s32);

Game133190BeamInstance *actor_electric_arc_create(Actor *arg0, s16 arg1, s16 arg2, s16 arg3,
                              s32 arg4, f32 width, f32 scale, s16 lower,
                              s16 upper, Game133190Color *arg9, u8 arg10, s32 group) {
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
        beam.width = width;
        beam.scale = scale;
        beam.lower = lower;
        beam.upper = upper;
        beam.color = *arg9;
        beam.mode = 2;
    }
    actor_get_surface_point(arg0, arg1, arg2, &beam.position, &origin);
    shot_cast_ray(arg0, beam.position.x, beam.position.y, beam.position.z,
                  beam.position.x - origin.x, beam.position.y - origin.y,
                  beam.position.z - origin.z, &contact, 0.0f, 0, 1, 1, -1, 0, 0);
    if (contact.hit == 0) {
        return 0;
    }
    beam.contact = contact.point;
    electric_arc_set_straight_axes(&beam.position, &beam.contact, &beam.axis0, &beam.axis1);
    result = electric_arc_create(&beam, 12, arg10, group);
    if (result != 0) {
        memcpy(result->holder, &owner, sizeof(owner));
    }
    return result;
}

void effect_follow_owner_event(void *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void func_151078E4(Game133190BeamInstance *arg0, EffectEvent *arg1, u8 arg2) {
    s32 holder;

    holder = (s32)arg0->holder;
    effect_follow_owner_event(arg1, (s32) arg2, holder, holder + 4, (s32)arg0);
}
void actor_get_surface_point(Actor *, s16, s16, Vec3f *, void *);
void electric_arc_set_straight_axes(void *, void *, void *, void *);

s32 func_15107924(Game133190BeamInstance *arg0, s8 *arg1) {
    Game133190Owner *owner;
    Actor *actor;
    Vec3f previous;

    owner = (Game133190Owner *)arg0->holder;
    actor = owner->owner;
    if ((actor->interaction_state == 0) ||
        (actor->unique_id != owner->kind)) {
        return 0;
    }
    *arg1 = 0;
    previous = arg0->beam.position;
    actor_get_surface_point(actor, owner->first,
                   owner->second, &arg0->beam.position, 0);
    if ((previous.x != arg0->beam.position.x) ||
        (previous.y != arg0->beam.position.y) ||
        (previous.z != arg0->beam.position.z)) {
        *arg1 = 1;
        electric_arc_set_straight_axes(&arg0->beam.position, &arg0->beam.contact,
                      &arg0->beam.axis0, &arg0->beam.axis1);
    }
    return 1;
}
void math_spherical_to_vector(s16, s16, f32, void *);

void actor_get_surface_point(Actor *arg0, s16 arg1, s16 arg2, Vec3f *arg3, void *arg4) {
    f32 sp2C[3];
    f32 sp28;
    f32 sp24;

    actor_get_collision_cylinder(arg0, sp2C, &sp28, &sp24);
    math_spherical_to_vector(arg1, arg2, sp28, arg3);
    arg3->y *= arg0->collisionHeightOverRadius;
    arg3->x += sp2C[0];
    arg3->y += sp2C[1];
    arg3->z += sp2C[2];
    if (arg4 != 0) {
        *(Vec3f *)arg4 = *(Vec3f *)sp2C;
    }
}

void electric_arc_set_straight_axes(void *arg0, void *arg1, void *arg2, void *arg3) {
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
void math_spherical_to_vector(s16, s16, f32, void *);
void spark_burst_create(f32 *, u8, s32);

void actor_spark_burst_create(Actor *arg0, s16 arg1, s16 arg2, u8 arg3, s32 group) {
    f32 result[3];
    f32 offsets[3];
    f32 temp_1;
    f32 temp_2;

    if (arg0->jointMatrices != 0) {
        actor_get_collision_cylinder(arg0, offsets, &temp_1, &temp_2);
        math_spherical_to_vector(arg1, arg2, temp_1, result);
        result[1] = arg0->collisionHeightOverRadius * result[1];
        result[0] = offsets[0] + result[0];
        result[1] = offsets[1] + result[1];
        result[2] = offsets[2] + result[2];
        spark_burst_create(result, arg3, group);
    }
}
typedef struct Game133190Attachment {
    Actor *owner;
    u8 kind;                // the unique_id of owner
    u8 pad5[3];
    Vec3f offset;
    u8 transform;
    u8 pad15[3];
} Game133190Attachment;

void func_15107F54(Actor *, u8, f32 *, f32 *);

Game133190BeamInstance *actor_joint_electric_arc_create(Actor *owner, u8 transform, f32 *arg2,
                               s16 arg3, s16 arg4, s16 life, s32 arg6,
                               f32 width, f32 scale, s16 lower, s16 upper,
                               Game133190Color *arg11, u8 arg12, s32 group) {
    Game133190Attachment attachment;
    Game133190BeamInstance *result;
    Game133190Beam beam;
    Game133190Contact contact;
    Vec3f direction;
    s8 enabled;

    if (owner->jointMatrices == 0) {
        return 0;
    }
    attachment.owner = owner;
    attachment.kind = owner->unique_id;
    attachment.offset = *(Vec3f *)arg2;
    attachment.transform = transform;
    if (life == -1) {
        beam.life = 300;
    } else {
        beam.life = life;
    }
    if (life == -1) {
        enabled = 0;
    } else {
        enabled = 1;
    }
    beam.enabled = enabled;
    beam.flag = 1;
    beam.count = arg6;
    beam.width = width;
    beam.scale = scale;
    beam.lower = lower;
    beam.upper = upper;
    beam.color = *arg11;
    beam.mode = 3;
    func_15107F54(owner, transform, arg2, &beam.position.x);
    math_spherical_to_vector(arg3, arg4, 1.0f, &direction);
    shot_cast_ray(owner, beam.position.x, beam.position.y, beam.position.z,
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
    electric_arc_set_straight_axes(&beam.position, &beam.contact, &beam.axis0, &beam.axis1);
    result = electric_arc_create(&beam, 0x18, arg12, group);
    if (result != 0) {
        memcpy(result->holder, &attachment, sizeof(attachment));
    }
    return result;
}
void func_15107F54(Actor *, u8, f32 *, f32 *);
void electric_arc_set_straight_axes(void *, void *, void *, void *);

s32 func_15107E48(Game133190BeamInstance *arg0, s8 *arg1) {
    Actor *actor;
    Game133190Attachment *attachment;
    Vec3f previous;

    attachment = (Game133190Attachment *)arg0->holder;
    actor = attachment->owner;
    if ((actor->interaction_state == 0) || (actor->unique_id != attachment->kind)) {
        return 0;
    }
    if (actor->jointMatrices == 0) {
        return 0;
    }
    *arg1 = 0;
    previous = arg0->beam.position;
    func_15107F54(actor, attachment->transform, &attachment->offset.x, &arg0->beam.position.x);
    if ((previous.x != arg0->beam.position.x) || (previous.y != arg0->beam.position.y) || (previous.z != arg0->beam.position.z)) {
        *arg1 = 1;
        electric_arc_set_straight_axes(&arg0->beam.position, &arg0->beam.contact, &arg0->beam.axis0, &arg0->beam.axis1);
    }
    return 1;
}
/* Call context: matrix_transform_offset: unique active project prototype */
void matrix_transform_offset(const f32 *, f32 *, s32);

void func_15107F54(Actor *arg0, u8 arg1, f32 *arg2, f32 *arg3) {
    matrix_transform_offset(arg2, arg3, (s32)&arg0->jointMatrices[arg1]);
}
void func_15107F98(Game133190BeamInstance *arg0, EffectEvent *arg1, u8 arg2) {
    s32 holder;

    holder = (s32)arg0->holder;
    effect_follow_owner_event(arg1, (s32) arg2, holder, holder + 4, (s32)arg0);
}

/*
 * This unit's complete .data section, 0x80088BE0-0x80088C44 plus end-of-object
 * padding to 0x80088C50: two display lists that native code does not reference
 * (the record at 0x8008C1A8, which carries this unit's callbacks, points at
 * them) and four callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gElectricArcSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gElectricArcEndDL[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*gElectricArcUpdateCallbacks[])(void *, u8 *) = {
    (Game133190EventCallback)func_15107924,
    (Game133190EventCallback)func_15107E48,
};
void (*D_80088C18[])(void *) = {
    NULL,
    (Game133190Callback)func_15107604,
    NULL,
    NULL,
};
void (*gElectricArcEventCallbacks[])(void *, s32, u8, s32) = {
    NULL,
    NULL,
    (void (*)(void *, s32, u8, s32))func_151078E4,
    (void (*)(void *, s32, u8, s32))func_15107F98,
};
void (*gElectricArcChainEventCallbacks[])(void *, s32, u8) = {
    NULL,
    (Game133190HandlerCallback)func_150B6450,
    (Game133190HandlerCallback)func_1510550C,
};
