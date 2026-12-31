#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/electric_arcs.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_callback_state_groups.md
 */

typedef struct ElectricArcChildLink {
    u8 unk_0[8];
    s32 child;
} ElectricArcChildLink;

typedef struct ElectricArcChainParent {
    u8 unk_0[0x28];
    ElectricArcChildLink subobject;
} ElectricArcChainParent;

typedef struct ElectricArcParentLink {
    ElectricArcChainParent *target;
} ElectricArcParentLink;

typedef s32 (*ElectricArcUpdateCallback)(void *, u8 *);
void electric_arc_jitter_points(void *);

typedef struct ElectricArcColor {
    u8 bytes[4];
} ElectricArcColor;

typedef struct ElectricArcParams {
    s16 life;
    u8 enabled;             // bit 0: count life down
    u8 unk_3;
    Vec3f position;
    Vec3f axis0;
    Vec3f axis1;
    Vec3f contact;
    s8 updateCallback;
    u8 unk_35[3];
    s32 count;
    f32 width;
    f32 scale;
    s16 jitterBase;
    s16 jitterRange;
    ElectricArcColor color;
    u8 mode;
    u8 unk_4D[3];
} ElectricArcParams;

typedef struct ElectricArcCurvePoint {
    f32 t;
    f32 pos[3];
    f32 tangent[3];
    f32 perpendicular1[3];
    f32 perpendicular2[3];
} ElectricArcCurvePoint;

typedef struct ElectricArcInstance {
    u8 unk_0[0x10];
    ElectricArcParams beam;
    ElectricArcParentLink *holder;
    f32 step;
    s16 timer;
    u8 unk_6A[2];
    SpriteEffect *ends[2];
    u8 vertexBuffers[0x10];
    s32 vertexBytes;
} ElectricArcInstance;

void electric_arc_update_curve(ElectricArcInstance *);
void *memcpy(void *, const void *, u32);
void bzero(void *, s32);

ElectricArcInstance *electric_arc_create(ElectricArcParams *params, s32 tailBytes, u8 eventKey, s32 group) {
    s32 count;
    s32 points;
    u8 index;
    ElectricArcInstance *result;

    points = params->count + 2;
    count = params->count;
    result = effect_create(0x40, group, count * sizeof(ElectricArcCurvePoint) +
                           points * sizeof(Vec3i) + tailBytes + sizeof(ElectricArcInstance), 1, eventKey, 1);
    if (result == NULL) {
        return NULL;
    }
    memcpy(&result->beam, params, sizeof(ElectricArcParams));
    result->holder = (ElectricArcParentLink *)((u8 *)result + count * sizeof(ElectricArcCurvePoint) +
        points * sizeof(Vec3i) + sizeof(ElectricArcInstance));
    result->step = 1.0f / (f32)(params->count + 1);
    result->timer = random_u32() % (u32)(params->jitterRange + 1) + params->jitterBase;
    electric_arc_update_curve(result);
    electric_arc_jitter_points(result);
    result->ends[0] = NULL;
    result->ends[1] = NULL;
    bzero(result->vertexBuffers, 0x10);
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
        descriptor.red2 = params->color.bytes[0];
        descriptor.green2 = params->color.bytes[1];
        descriptor.blue2 = params->color.bytes[2];
        descriptor.alpha = params->color.bytes[3];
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
        descriptor.halfHeight = params->scale * 0.07692308f * 200.0f;
        descriptor.halfWidth = descriptor.halfHeight;
        for (index = 0; index < 2; index++) {
            descriptor.position = (&params->position)[index == 0 ? 0 : 3];
            flipX = random_u32() ? 0x40 : 0;
            descriptor.flags = (random_u32() ? 0x80 : 0) | flipX;
            result->ends[index] = sprite_effect_create_with_ground(&descriptor, 0, NULL, 0, eventKey, group);
        }
    }
    return (ElectricArcInstance *)result;
}

void electric_arc_update(ElectricArcInstance *arc) {
    ElectricArcUpdateCallback update;
    u8 moved;

    /* Keep field reads inline: named index/pointer locals change IDO stack layout. */
    moved = 0;
    if (arc->beam.updateCallback != -1) {
        update = gElectricArcUpdateCallbacks[arc->beam.updateCallback];
        if ((update != 0) && (update(arc, &moved) == 0)) {
            effect_destroy(arc);
        }
    }
    if (arc->beam.enabled & 1) {
        arc->beam.life = (s16)(arc->beam.life - gFrameTicks);
        if (arc->beam.life < 0) {
            effect_destroy(arc);
        }
    }
    if (moved != 0) {
        electric_arc_update_curve(arc);
    }
    arc->timer = (s16)(arc->timer - gFrameTicks);
    if (arc->timer < 0) {
        electric_arc_jitter_points(arc);
        arc->timer = (s16)(arc->beam.jitterBase + (random_u32() % (u32)(arc->beam.jitterRange + 1)));
    }
    if (arc->ends[0] != 0) {
        arc->ends[0]->position = arc->beam.position;
    }
    if (arc->ends[1] != 0) {
        arc->ends[1]->position = arc->beam.contact;
    }
}
s32 electric_arc_curve_points(s32 arc) {
    return arc + 0x88;
}
void *electric_arc_draw_points(ElectricArcInstance *arc) {
    s32 count;

    count = arc->beam.count;
    return (void *)((s32)arc + (count * 0x34) + 0x88);
}
/* Call context: electric_arc_curve_points: unique active project prototype */
/* Call context: bezier_weight_0: unique active project prototype */
/* Call context: bezier_weight_1: unique active project prototype */
/* Call context: bezier_weight_2: unique active project prototype */
/* Call context: bezier_weight_3: unique active project prototype */
/* Call context: bezier_weight_derivative_0: unique active project prototype */
/* Call context: bezier_weight_derivative_1: unique active project prototype */
/* Call context: bezier_weight_derivative_2: unique active project prototype */
/* Call context: bezier_weight_derivative_3: unique active project prototype */
f32 bezier_weight_0(f32);
f32 bezier_weight_1(f32);
f32 bezier_weight_2(f32);
f32 bezier_weight_3(f32);
f32 bezier_weight_derivative_0(f32);
f32 bezier_weight_derivative_1(f32);
f32 bezier_weight_derivative_2(f32);
f32 bezier_weight_derivative_3(f32);
s32 vector_get_perpendiculars(void *, void *, void *);

void electric_arc_update_curve(ElectricArcInstance *arc) {
    ElectricArcCurvePoint *base;
    f32 step;
    ElectricArcCurvePoint *pt;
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

    base = (ElectricArcCurvePoint *)electric_arc_curve_points((s32)arc);
    step = arc->step;
    t = step;
    for (i = 0; i < arc->beam.count; i++) {
        pt = &base[i];
        pt->t = t;
        b0 = bezier_weight_0(t);
        b1 = bezier_weight_1(t);
        b2 = bezier_weight_2(t);
        b3 = bezier_weight_3(t);
        d0 = bezier_weight_derivative_0(t);
        d1 = bezier_weight_derivative_1(t);
        d2 = bezier_weight_derivative_2(t);
        d3 = bezier_weight_derivative_3(t);
        pt->pos[0] = arc->beam.contact.x * b3 +
            (arc->beam.position.x * b0 + arc->beam.axis0.x * b1 + arc->beam.axis1.x * b2);
        pt->pos[1] = arc->beam.contact.y * b3 +
            (arc->beam.position.y * b0 + arc->beam.axis0.y * b1 + arc->beam.axis1.y * b2);
        pt->pos[2] = arc->beam.contact.z * b3 +
            (arc->beam.position.z * b0 + arc->beam.axis0.z * b1 + arc->beam.axis1.z * b2);
        pt->tangent[0] = arc->beam.contact.x * d3 +
            (arc->beam.position.x * d0 + arc->beam.axis0.x * d1 + arc->beam.axis1.x * d2);
        pt->tangent[1] = arc->beam.contact.y * d3 +
            (arc->beam.position.y * d0 + arc->beam.axis0.y * d1 + arc->beam.axis1.y * d2);
        pt->tangent[2] = arc->beam.contact.z * d3 +
            (arc->beam.position.z * d0 + arc->beam.axis0.z * d1 + arc->beam.axis1.z * d2);
        if (vector_get_perpendiculars(pt->tangent, pt->perpendicular1, pt->perpendicular2) == 0) {
            pt->perpendicular1[0] = 0.0f;
            pt->perpendicular1[1] = 0.0f;
            pt->perpendicular1[2] = 0.0f;
            pt->perpendicular2[0] = 0.0f;
            pt->perpendicular2[1] = 0.0f;
            pt->perpendicular2[2] = 0.0f;
        }
        t += step;
    }
}
f32 bezier_weight_0(f32 t) {
    f32 remaining;

    remaining = 1.0f - t;
    return remaining * remaining * remaining;
}
f32 bezier_weight_1(f32 t) {
    f32 remaining;

    remaining = 1.0f - t;
    return 3.0f * t * remaining * remaining;
}
f32 bezier_weight_2(f32 t) {
    return 3.0f * t * t * (1.0f - t);
}
f32 bezier_weight_3(f32 t) {
    return t * t * t;
}
f32 bezier_weight_derivative_0(f32 t) {
    f32 remaining;

    remaining = 1.0f - t;
    return -3.0f * remaining * remaining;
}
f32 bezier_weight_derivative_1(f32 t) {
    return ((9.0f * t * t) - (12.0f * t)) + 3.0f;
}
f32 bezier_weight_derivative_2(f32 t) {
    return (-9.0f * t * t) + (6.0f * t);
}
f32 bezier_weight_derivative_3(f32 t) {
    return 3.0f * t * t;
}
typedef struct ElectricArcJitterState {
    u8 unk_0[0x14];
    Vec3f first;
    u8 unk_20[0x18];
    Vec3f last;
    u8 unk_44[4];
    s32 count;
    f32 scale;
} ElectricArcJitterState;

void *electric_arc_draw_points(ElectricArcInstance *);
f32 random_fraction(void);

void electric_arc_jitter_points(void *arc) {
    ElectricArcCurvePoint *control;
    f32 *output;
    ElectricArcCurvePoint *curControl;
    f32 *curOutput;
    s32 i;
    u32 random;
    f32 offset2;
    f32 offset1;

    control = (ElectricArcCurvePoint *)electric_arc_curve_points((s32)arc);
    output = electric_arc_draw_points(arc);
    *(Vec3f *)output = ((ElectricArcJitterState *)arc)->first;
    ((Vec3f *)output)[((ElectricArcJitterState *)arc)->count + 1] = ((ElectricArcJitterState *)arc)->last;
    for (i = 1, curOutput = output + 3, curControl = control; i < ((ElectricArcJitterState *)arc)->count + 1; i++) {
        // RULE-EXCEPTION: block, without it the cursor increments move into the first row at 0x15106710 (addiu $s3,$s3,12 inserted); score 520
        {
            // RULE-EXCEPTION: cursor copies, the reference copies them at 0x151066BC (or $s1,$s3,$zero) and 0x151066C4 (or $s0,$s4,$zero); using curOutput/curControl directly scores 2503
            f32 *dst = curOutput;
            ElectricArcCurvePoint *src = curControl;

            random = random_u32();
            math_polar_to_xy(random & 0xFF, random_fraction() * ((ElectricArcJitterState *)arc)->scale, &offset1,
                             &offset2);
            // RULE-EXCEPTION: operand order, starting with perpendicular1 * offset1
            // loads 0x28($s0) before 0x1C($s0) at 0x151066F8 (score 54).
            // Adding pos last swaps add.s operands (score 169).
            dst[0] = src->pos[0] + (src->perpendicular2[0] * offset2 + src->perpendicular1[0] * offset1);
            dst[1] = src->pos[1] + (src->perpendicular2[1] * offset2 + src->perpendicular1[1] * offset1);
            dst[2] = src->pos[2] + (src->perpendicular2[2] * offset2 + src->perpendicular1[2] * offset1);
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

Gfx *electric_arc_draw(Gfx *gdl, ElectricArcInstance *arc, s16 view) {
    Vec3f *camera;
    ElectricArcInstance *curve = arc;
    Vtx_t *vtx;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    f32 lengthSquared;
    u8 flag;
    Vec3f *points;
    s32 i;
    Vec3f previous;

    double_buffer_get(arc->vertexBuffers, view, arc->vertexBytes, (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = camera_get_position(view);
    flag = 1;
    points = electric_arc_draw_points((ElectricArcInstance *)arc);
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[44], 0, 0, 0, 0, 0x2C, 0, 0, &flag, 3);
    gdl = render_set_env_color(gdl, arc->beam.color.bytes[0], arc->beam.color.bytes[1], arc->beam.color.bytes[2],
                               arc->beam.color.bytes[3], &flag);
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
        f32 scale = arc->beam.scale / sqrtf(lengthSquared);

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
            f32 scale = arc->beam.scale / sqrtf(lengthSquared);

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
void electric_arc_release(struct ElectricArcInstance *);
void electric_arc_chain_destroy_child(struct TimedEffect *);

typedef void (*ElectricArcReleaseCallback)(void *);
void effect_release_slots(void *);

void electric_arc_release(ElectricArcInstance *arc) {
    ElectricArcInstance *instance;
    ElectricArcReleaseCallback release;
    void *startSprite;
    void *endSprite;

    instance = arc;
    release = (ElectricArcReleaseCallback)gElectricArcReleaseCallbacks[instance->beam.mode];
    if (release != 0) {
        release(instance);
    }
    startSprite = instance->ends[0];
    if (startSprite != 0) {
        effect_destroy(startSprite);
    }
    endSprite = instance->ends[1];
    if (endSprite != 0) {
        effect_destroy(endSprite);
    }
    effect_release_slots(instance->vertexBuffers);
}
void electric_arc_free_later(void *arc) {
    electric_arc_release(arc);
    effect_free_later(arc);
}
void electric_arc_free(void *arc) {
    electric_arc_release(arc);
    effect_free(arc);
}

void electric_arc_call_event(ElectricArcInstance *arc, s32 event, u8 eventId, s32 arg3) {
    void (*callback)(void *, s32, u8, s32);

    callback = gElectricArcEventCallbacks[arc->beam.mode];
    if (callback != 0) {
        callback(arc, event, eventId, arg3);
    }
}
typedef struct ElectricArcPackedConfig {
    Vec3i values[4];
} ElectricArcPackedConfig;

typedef struct ElectricArcChainInit {
    s32 count;
    s32 index;
    s32 child;
    s32 unk_C;
    ElectricArcPackedConfig positions;
    u8 handler;
    u8 unk_41[3];
} ElectricArcChainInit;

typedef struct ElectricArcChainConfig {
    f32 scaleBase, scaleRange, width, speedBase, speedRange;
    s16 spread, jitterBase, jitterRange, lifeBase, lifeRange;
    u8 unk_1E[2];
    s32 countBase, countRange;
    u8 red, green, blue, alphaBase, alphaRange;
} ElectricArcChainConfig;
typedef struct ElectricArcChain {
    s32 count, index;
    ElectricArcInstance *child;
    Vec3f *points;
    ElectricArcChainConfig config;
} ElectricArcChain;

typedef struct ElectricArcChainEventData {
    ElectricArcChain chain;
    u8 handler;             // row of gElectricArcChainEventCallbacks
} ElectricArcChainEventData;

typedef struct ElectricArcChainEffect {
    u8 unk_0[0x28];
    ElectricArcChain chain;
} ElectricArcChainEffect;

void *memcpy(void *, const void *, u32);
void electric_arc_chain_subdivide(struct ElectricArcChainEffect *, s16, s16, f32);

typedef struct ElectricArcChainStorage {
    ElectricArcChainInit packet;
    s32 unk_44;
    Vec3i points[1];        // packet.count of them
} ElectricArcChainStorage;

// amplitude is f32: forwarded in a3 to electric_arc_chain_subdivide (mtc1 a3 at 0x1510712C);
// callers in electric_danger_zones.c and electric_ring.c pass float literals.
s32 electric_arc_chain_create(Vec3i *start, Vec3i *end,
                  s32 depth, ElectricArcPackedConfig *config, f32 amplitude,
                  u8 handler, u8 eventKey, s32 group) {
    s32 result;
    ElectricArcChainInit packet;
    ElectricArcChain *object;

    packet.count = (1 << depth) + 1;
    packet.child = 0;
    packet.index = 0;
    packet.positions = *config;
    packet.handler = handler;
    result = timer_callback_object_create(0, -1, 0x3E, -1, 0, 0x30,
                           (packet.count * 0xC) + 0x48, eventKey, group);
    if (result != 0) {
        object = &((ElectricArcChainEffect *)result)->chain;
        memcpy(object, &packet, 0x44);
        object->points = (Vec3f *)((ElectricArcChainStorage *)object)->points;
        ((Vec3i *)object->points)[0] = *start;
        ((Vec3i *)object->points)[packet.count - 1] = *end;
        electric_arc_chain_subdivide((ElectricArcChainEffect *)result, 0, (s16)(packet.count - 1), amplitude);
    }
    return result;
}

void electric_arc_chain_subdivide(ElectricArcChainEffect *effect, s16 first, s16 last, f32 amp) {
    ElectricArcChain *chain = &effect->chain;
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
    electric_arc_chain_subdivide(effect, first, middle, amp);
    electric_arc_chain_subdivide(effect, middle, last, amp);
}


typedef struct ElectricArcRayHit {
    u8 unk_0[8];
    Vec3f point;
    u8 unk_14[0x45];
    u8 hit;
    u8 unk_5A[0xA];
} ElectricArcRayHit;


ElectricArcInstance *electric_arc_create(ElectricArcParams *, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);

void electric_arc_chain_update(TimedEffect *timer) {
    ElectricArcChain *chain;
    ElectricArcParams beam;
    TimedEffect *owner;
    Vec3f direction;
    ElectricArcChainConfig *config;

    chain = (ElectricArcChain *)(timer + 1);
    if (((ElectricArcChain *)(timer + 1))->child == NULL) {
        if (chain->index >= chain->count - 1) {
            timer->timer = -1;
            timer->flags |= 1;
            return;
        }
        owner = timer;
        beam.enabled = 1;
        beam.updateCallback = -1;
        config = &chain->config;
        beam.scale = random_fraction() * config->scaleRange + config->scaleBase;
        beam.width = config->width;
        beam.jitterBase = config->jitterBase;
        beam.jitterRange = config->jitterRange;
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
        chain->child = electric_arc_create(&beam, 4, timer->eventKey, timer->link.group);
        if (chain->child != NULL) {
            memcpy(chain->child->holder, &owner, 4U);
        }
        chain->index++;
    }
}

ElectricArcParentLink *electric_arc_clear_chain_child(ElectricArcInstance *arc) {
    ElectricArcParentLink *holder;
    ElectricArcChildLink *subobject = &arc->holder->target->subobject;

    holder = arc->holder;
    subobject->child = 0;
    return holder;
}

void electric_arc_chain_destroy_child(TimedEffect *timer) {
    void **child = (void **)&((ElectricArcChain *)(timer + 1))->child;

    if (*child != 0) {
        effect_destroy((void *)*child);
    }
}
void electric_arc_chain_free_later(void *chain) {
    electric_arc_chain_destroy_child(chain);
    timed_effect_free_later(chain);
}
void electric_arc_chain_free(void *chain) {
    electric_arc_chain_destroy_child(chain);
    timed_effect_free(chain);
}
typedef void (*ElectricArcChainEventCallback)(void *, s32, u8);

void electric_arc_chain_event(TimedEffect *timer, s32 event, u8 eventId) {
    u8 *handler;

    handler = &((ElectricArcChainEventData *)(timer + 1))->handler;
    if (gElectricArcChainEventCallbacks[((ElectricArcChainEventData *)(timer + 1))->handler] != 0) {
        gElectricArcChainEventCallbacks[*handler](timer, event, eventId);
    }
}
typedef struct ElectricArcSurfaceOwner {
    Actor *owner;
    u8 ownerKey;                // the unique_id of owner
    u8 unk_5;
    s16 yaw;
    s16 pitch;
    u8 unk_A[2];
} ElectricArcSurfaceOwner;

/* Pointer-leading ABI proved by raw actor dereference and independent caller. */
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void actor_get_surface_point(Actor *, s16, s16, Vec3f *, void *);
void electric_arc_set_straight_axes(void *, void *, void *, void *);
ElectricArcInstance *electric_arc_create(ElectricArcParams *, s32, u8, s32);

ElectricArcInstance *actor_electric_arc_create(Actor *actor, s16 yaw, s16 pitch, s16 life,
                              s32 count, f32 width, f32 scale, s16 jitterBase,
                              s16 jitterRange, ElectricArcColor *color, u8 eventKey, s32 group) {
    ElectricArcSurfaceOwner owner;
    ElectricArcInstance *result;
    ElectricArcParams beam;
    ElectricArcRayHit contact;
    Vec3f origin;

    if (actor->jointMatrices == 0) {
        return 0;
    }
    owner.owner = actor;
    owner.ownerKey = actor->unique_id;
    owner.yaw = yaw;
    owner.pitch = pitch;
    beam.life = (life == -1) ? 300 : life;
    {
        s8 enabled;

        if (life == -1) {
            enabled = 0;
        } else {
            enabled = 1;
        }
        beam.enabled = enabled;
        beam.updateCallback = 0;
        beam.count = count;
        beam.width = width;
        beam.scale = scale;
        beam.jitterBase = jitterBase;
        beam.jitterRange = jitterRange;
        beam.color = *color;
        beam.mode = 2;
    }
    actor_get_surface_point(actor, yaw, pitch, &beam.position, &origin);
    shot_cast_ray(actor, beam.position.x, beam.position.y, beam.position.z,
                  beam.position.x - origin.x, beam.position.y - origin.y,
                  beam.position.z - origin.z, &contact, 0.0f, 0, 1, 1, -1, 0, 0);
    if (contact.hit == 0) {
        return 0;
    }
    beam.contact = contact.point;
    electric_arc_set_straight_axes(&beam.position, &beam.contact, &beam.axis0, &beam.axis1);
    result = electric_arc_create(&beam, 12, eventKey, group);
    if (result != 0) {
        memcpy(result->holder, &owner, sizeof(owner));
    }
    return result;
}

void effect_follow_owner_event(void *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void electric_arc_surface_event(ElectricArcInstance *arc, EffectEvent *event, u8 eventId) {
    s32 holder;

    holder = (s32)arc->holder;
    effect_follow_owner_event(event, (s32) eventId, holder, holder + 4, (s32)arc);
}
void actor_get_surface_point(Actor *, s16, s16, Vec3f *, void *);
void electric_arc_set_straight_axes(void *, void *, void *, void *);

s32 electric_arc_follow_surface(ElectricArcInstance *arc, s8 *moved) {
    ElectricArcSurfaceOwner *owner;
    Actor *actor;
    Vec3f previous;

    owner = (ElectricArcSurfaceOwner *)arc->holder;
    actor = owner->owner;
    if ((actor->interaction_state == 0) ||
        (actor->unique_id != owner->ownerKey)) {
        return 0;
    }
    *moved = 0;
    previous = arc->beam.position;
    actor_get_surface_point(actor, owner->yaw,
                   owner->pitch, &arc->beam.position, 0);
    if ((previous.x != arc->beam.position.x) ||
        (previous.y != arc->beam.position.y) ||
        (previous.z != arc->beam.position.z)) {
        *moved = 1;
        electric_arc_set_straight_axes(&arc->beam.position, &arc->beam.contact,
                      &arc->beam.axis0, &arc->beam.axis1);
    }
    return 1;
}
void math_spherical_to_vector(s16, s16, f32, void *);

void actor_get_surface_point(Actor *actor, s16 yaw, s16 pitch, Vec3f *point, void *centerOut) {
    f32 center[3];
    f32 radius;
    f32 halfHeight;

    actor_get_collision_cylinder(actor, center, &radius, &halfHeight);
    math_spherical_to_vector(yaw, pitch, radius, point);
    point->y *= actor->collisionHeightOverRadius;
    point->x += center[0];
    point->y += center[1];
    point->z += center[2];
    if (centerOut != 0) {
        *(Vec3f *)centerOut = *(Vec3f *)center;
    }
}

void electric_arc_set_straight_axes(void *startPoint, void *endPoint, void *firstControl, void *secondControl) {
    f32 *start = startPoint;
    f32 *end = endPoint;
    f32 *first = firstControl;
    f32 *second = secondControl;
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

void actor_spark_burst_create(Actor *actor, s16 yaw, s16 pitch, u8 eventKey, s32 group) {
    f32 result[3];
    f32 offsets[3];
    f32 radius;
    f32 halfHeight;

    if (actor->jointMatrices != 0) {
        actor_get_collision_cylinder(actor, offsets, &radius, &halfHeight);
        math_spherical_to_vector(yaw, pitch, radius, result);
        result[1] = actor->collisionHeightOverRadius * result[1];
        result[0] = offsets[0] + result[0];
        result[1] = offsets[1] + result[1];
        result[2] = offsets[2] + result[2];
        spark_burst_create(result, eventKey, group);
    }
}
typedef struct ElectricArcJointOwner {
    Actor *owner;
    u8 ownerKey;                // the unique_id of owner
    u8 unk_5[3];
    Vec3f offset;
    u8 joint;
    u8 unk_15[3];
} ElectricArcJointOwner;

void electric_arc_joint_position(Actor *, u8, f32 *, f32 *);

ElectricArcInstance *actor_joint_electric_arc_create(Actor *owner, u8 joint, f32 *offset,
                               s16 yaw, s16 pitch, s16 life, s32 count,
                               f32 width, f32 scale, s16 jitterBase, s16 jitterRange,
                               ElectricArcColor *color, u8 eventKey, s32 group) {
    ElectricArcJointOwner attachment;
    ElectricArcInstance *result;
    ElectricArcParams beam;
    ElectricArcRayHit contact;
    Vec3f direction;
    s8 enabled;

    if (owner->jointMatrices == 0) {
        return 0;
    }
    attachment.owner = owner;
    attachment.ownerKey = owner->unique_id;
    attachment.offset = *(Vec3f *)offset;
    attachment.joint = joint;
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
    beam.updateCallback = 1;
    beam.count = count;
    beam.width = width;
    beam.scale = scale;
    beam.jitterBase = jitterBase;
    beam.jitterRange = jitterRange;
    beam.color = *color;
    beam.mode = 3;
    electric_arc_joint_position(owner, joint, offset, &beam.position.x);
    math_spherical_to_vector(yaw, pitch, 1.0f, &direction);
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
    result = electric_arc_create(&beam, 0x18, eventKey, group);
    if (result != 0) {
        memcpy(result->holder, &attachment, sizeof(attachment));
    }
    return result;
}
void electric_arc_joint_position(Actor *, u8, f32 *, f32 *);
void electric_arc_set_straight_axes(void *, void *, void *, void *);

s32 electric_arc_follow_joint(ElectricArcInstance *arc, s8 *moved) {
    Actor *actor;
    ElectricArcJointOwner *attachment;
    Vec3f previous;

    attachment = (ElectricArcJointOwner *)arc->holder;
    actor = attachment->owner;
    if ((actor->interaction_state == 0) || (actor->unique_id != attachment->ownerKey)) {
        return 0;
    }
    if (actor->jointMatrices == 0) {
        return 0;
    }
    *moved = 0;
    previous = arc->beam.position;
    electric_arc_joint_position(actor, attachment->joint, &attachment->offset.x, &arc->beam.position.x);
    if ((previous.x != arc->beam.position.x) || (previous.y != arc->beam.position.y) ||
         (previous.z != arc->beam.position.z)) {
        *moved = 1;
        electric_arc_set_straight_axes(&arc->beam.position, &arc->beam.contact, &arc->beam.axis0, &arc->beam.axis1);
    }
    return 1;
}
/* Call context: matrix_transform_offset: unique active project prototype */
void matrix_transform_offset(const f32 *, f32 *, s32);

void electric_arc_joint_position(Actor *actor, u8 joint, f32 *offset, f32 *position) {
    matrix_transform_offset(offset, position, (s32)&actor->jointMatrices[joint]);
}
void electric_arc_joint_event(ElectricArcInstance *arc, EffectEvent *event, u8 eventId) {
    s32 holder;

    holder = (s32)arc->holder;
    effect_follow_owner_event(event, (s32) eventId, holder, holder + 4, (s32)arc);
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
    (ElectricArcUpdateCallback)electric_arc_follow_surface,
    (ElectricArcUpdateCallback)electric_arc_follow_joint,
};
void (*gElectricArcReleaseCallbacks[])(void *) = {
    NULL,
    (ElectricArcReleaseCallback)electric_arc_clear_chain_child,
    NULL,
    NULL,
};
void (*gElectricArcEventCallbacks[])(void *, s32, u8, s32) = {
    NULL,
    NULL,
    (void (*)(void *, s32, u8, s32))electric_arc_surface_event,
    (void (*)(void *, s32, u8, s32))electric_arc_joint_event,
};
void (*gElectricArcChainEventCallbacks[])(void *, s32, u8) = {
    NULL,
    (ElectricArcChainEventCallback)electric_arc_chain_destroy_on_4a,
    (ElectricArcChainEventCallback)electric_arc_chain_destroy_on_4b,
};
