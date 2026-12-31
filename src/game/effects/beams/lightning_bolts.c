#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/lightning_bolts.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_owner_mode_cores.md
 */

void *memcpy(void *, const void *, u32);
void bzero(void *, s32);

typedef struct LightningBoltColor { u8 bytes[4]; } LightningBoltColor;
typedef struct LightningBoltDescriptor {
    s16 lifetime;
    s16 count;
    f32 intervalBase;
    f32 intervalRange;
    u8 flags;
    u8 unk_D[3];
    f32 amplitude;
    LightningBoltColor color;
    f32 width;
    s8 updateCallback;
    s8 secondaryCallback;
    u8 unk_1E[2];
    Vec3f start;
    Vec3f end;
    Vec3f axis;
    f32 length;
    f32 inverseLength;
    u8 callbackSet;
    u8 unk_4D[3];
} LightningBoltDescriptor;
typedef struct LightningBoltCurve {
    u8 unk_00[0x10];
    LightningBoltDescriptor descriptor;
    void *payload;
    f32 (*points)[6];
    f32 subdivisionTimer;
    u8 buffers[0x10];
    s32 bufferSize;
} LightningBoltCurve;

void *lightning_bolt_create(LightningBoltDescriptor *descriptor, s32 extraSize, u8 eventKey, s32 group) {
    LightningBoltCurve *result;

    result = effect_create(0x2D, group, descriptor->count * sizeof(*result->points) + extraSize + sizeof(*result),
                           1, eventKey, 1);
    if (result == NULL) {
        return NULL;
    }
    memcpy(&result->descriptor, descriptor, sizeof(result->descriptor));
    result->points = (f32 (*)[6])(result + 1);
    result->payload = &result->points[descriptor->count];
    result->subdivisionTimer = 0.0f;
    result->points[0][0] = 0.0f;
    result->points[0][1] = 0.0f;
    result->points[0][2] = 0.0f;
    result->points[descriptor->count - 1][0] = 0.0f;
    result->points[descriptor->count - 1][1] = 0.0f;
    result->points[descriptor->count - 1][2] = 1.0f;
    bzero(result->buffers, sizeof(result->buffers));
    result->bufferSize = (result->descriptor.count << 6) + 0x140;
    return result;
}

f32 random_fraction(void);
void lightning_bolt_subdivide(struct LightningBoltCurve *, s16, s16, f32, s16);
void vec3f_cross(void *, void *, void *);
typedef s32 (*LightningBoltUpdateCallback)(LightningBoltCurve *);

extern LightningBoltUpdateCallback gLightningBoltUpdateCallbacks[];
extern LightningBoltUpdateCallback gLightningBoltSecondaryCallbacks[];

void lightning_bolt_update(void *bolt) {
    LightningBoltCurve *self = bolt;
    u8 expired;
    s8 updateCallback;
    s8 secondaryCallback;

    expired = 0;
    if (self->descriptor.flags & 1) {
        self->descriptor.lifetime -= gFrameTicks;
        if (self->descriptor.lifetime < 0) {
            expired = 1;
        }
    }
    updateCallback = self->descriptor.updateCallback;
    if (updateCallback != -1 && !expired) {
        expired = gLightningBoltUpdateCallbacks[updateCallback](self) == 0;
    }
    secondaryCallback = self->descriptor.secondaryCallback;
    if (secondaryCallback != -1 && !expired) {
        expired = gLightningBoltSecondaryCallbacks[secondaryCallback](self) == 0;
    }
    if (!expired) {
        self->subdivisionTimer -= gFrameTimeStep;
        if (self->subdivisionTimer < 0.0f) {
            lightning_bolt_subdivide(self, 0, self->descriptor.count - 1, self->descriptor.amplitude, 100);
            self->subdivisionTimer = random_fraction() * self->descriptor.intervalRange + self->descriptor.intervalBase;
        }
        if (self->descriptor.flags & 2) {
            Vec3f cross;
            Vec3f axis;
            Vec3f delta;

            delta.x = self->descriptor.end.x - self->descriptor.start.x;
            delta.y = self->descriptor.end.y - self->descriptor.start.y;
            delta.z = self->descriptor.end.z - self->descriptor.start.z;
            axis = self->descriptor.axis;
            vec3f_cross(&delta, &axis, &cross);
            {
                f32 (*point)[6];
                f32 x;
                f32 y;
                f32 z;
                s32 i;

                cross.x *= self->descriptor.inverseLength;
                cross.y *= self->descriptor.inverseLength;
                cross.z *= self->descriptor.inverseLength;
                point = self->points;
                for (i = 0; i < self->descriptor.count; i++) {
                    x = (*point)[0];
                    y = (*point)[1];
                    z = (*point)[2];
                    (*point)[3] = self->descriptor.start.x + x * cross.x + y * axis.x + z * delta.x;
                    (*point)[4] = self->descriptor.start.y + x * cross.y + y * axis.y + z * delta.y;
                    (*point)[5] = self->descriptor.start.z + x * cross.z + y * axis.z + z * delta.z;
                    point++;
                }
            }
        }
    }
    if (expired) {
        effect_destroy(self);
    }
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Vec3f *camera_get_position(s32);
void segment_closest_point(void *, void *, void *, void *, f32 *);
void double_buffer_get(void *, s16, s32, void **, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

typedef struct {
    u8 unk_0[0xC];
    Vec3f pos;
} LightningBoltPoint;

typedef struct LightningBoltDrawState {
    u8 unk_0[0x12];
    s16 count;
    u8 unk_14[8];
    u8 flags;
    u8 unk_1D[7];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    f32 width;
    u8 unk_2C[0x38];
    LightningBoltPoint *points;
    u8 unk_68[4];
    u8 buffers[0x10];
    s32 bufferSize;
} LightningBoltDrawState;



Gfx *lightning_bolt_draw(Gfx *gdl, LightningBoltDrawState *bolt, s16 viewport) {
    LightningBoltDrawState *self = bolt;
    Vtx_t *vtx;
    Vec3f dir;
    Vec3f closest;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 *camera;
    f32 lenSq;
    u8 changed;
    s16 last;
    f32 scale;
    s16 i;
    f32 parameter;
    s16 j;
    Vec3f *a;
    Vec3f *b;

    if (bolt->flags & 2) {
        double_buffer_get(bolt->buffers, viewport, bolt->bufferSize, (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = (f32 *)camera_get_position(viewport);
            changed = 1;
            last = bolt->count - 1;
            j = 0;
            i = 1;
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[44], 0, 0, 0, 0, 0x2C, 0, 0, &changed, 3);
            gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
            gdl = render_set_env_color(gdl, bolt->r, bolt->g, bolt->b, bolt->a, &changed);
            gdl = render_set_combine_mode(gdl, 0x19, &changed);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &changed);
            dir.x = bolt->points[0].pos.x - bolt->points[last].pos.x;
            dir.y = bolt->points[0].pos.y - bolt->points[last].pos.y;
            dir.z = bolt->points[0].pos.z - bolt->points[last].pos.z;
            segment_closest_point(&bolt->points[last].pos, &dir, camera, &closest, &parameter);
            dx = camera[0] - closest.x;
            dy = camera[1] - closest.y;
            dz = camera[2] - closest.z;
            nx = dir.y * dz - dy * dir.z;
            ny = dir.z * dx - dz * dir.x;
            nz = dir.x * dy - dx * dir.y;
            lenSq = nx * nx + ny * ny + nz * nz;
            if (lenSq == 0.0f) {
                nx = 0.0f;
                ny = 0.0f;
                nz = 0.0f;
            } else {
                scale = bolt->width / sqrtf(lenSq);
                nx *= scale;
                ny *= scale;
                nz *= scale;
            }
            for (; i < self->count; i++, j++) {
                b = &bolt->points[i].pos;
                a = &bolt->points[j].pos;
                vtx->ob[0] = a->x + nx;
                vtx->ob[1] = a->y + ny;
                vtx->ob[2] = a->z + nz;
                vtx->tc[0] = 0;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0xFF;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = a->x - nx;
                vtx->ob[1] = a->y - ny;
                vtx->ob[2] = a->z - nz;
                vtx->tc[0] = 0x3C0;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0xFF;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = b->x - nx;
                vtx->ob[1] = b->y - ny;
                vtx->ob[2] = b->z - nz;
                vtx->tc[0] = 0x3C0;
                vtx->tc[1] = 0x3C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0xFF;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = b->x + nx;
                vtx->ob[1] = b->y + ny;
                vtx->ob[2] = b->z + nz;
                vtx->tc[0] = 0;
                vtx->tc[1] = 0x3C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = 0xFF;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 0, 2, 3, 0);
            }
        }
    }
    return gdl;
}


f32 random_fraction(void);

void lightning_bolt_subdivide(LightningBoltCurve *curve, s16 first, s16 last, f32 amp, s16 depth) {
    s16 middle;

    if (last - first < 2) {
        return;
    }
    if (depth <= 0) {
        return;
    }
    {
        f32 dx;
        f32 dy;
        f32 dz;
        f32 *a;

        {
            f32 *b;

            a = &curve->points[first][0];
            middle = first + ((last - first) >> 1);
            b = curve->points[last];
            dx = b[0] - curve->points[first][0];
            dy = b[1] - curve->points[first][1];
            dz = b[2] - curve->points[first][2];
        }
        curve->points[middle][0] = (a[0] + dx * 0.5f) + (random_fraction() * (amp + amp) + -amp);
        curve->points[middle][1] = (a[1] + dy * 0.5f) + (random_fraction() * (amp + amp) + -amp);
        curve->points[middle][2] = a[2] + dz * 0.5f;
    }
    lightning_bolt_subdivide(curve, first, middle, amp, depth - 1);
    lightning_bolt_subdivide(curve, middle, last, amp, depth - 1);
}

void lightning_bolt_release_slots(s32 bolt) {
    effect_release_slots(bolt + 0x6C, bolt);
}
typedef struct LightningBoltState {
    u8 unk_0[0x5C];
    u8 callbackSet;
} LightningBoltState;

void lightning_bolt_release_slots(s32);

void lightning_bolt_free_later(s32 bolt) {
    LightningBoltState *state = (LightningBoltState *)bolt;

    if (gLightningBoltFreeLaterCallbacks[state->callbackSet] != NULL) {
        gLightningBoltFreeLaterCallbacks[state->callbackSet](bolt);
    }
    lightning_bolt_release_slots(bolt);
    effect_free_later((void *)bolt);
}

void lightning_bolt_free(s32 bolt) {
    LightningBoltState *state = (LightningBoltState *)bolt;

    if (gLightningBoltFreeCallbacks[state->callbackSet] != NULL) {
        gLightningBoltFreeCallbacks[state->callbackSet](bolt);
    }
    lightning_bolt_release_slots(bolt);
    effect_free((void *)bolt);
}
typedef struct {
    void *owner;
    u8 actorKey;
    u8 unk_5[3];
    Vec3f jointOffset;
    u8 joint;
    u8 unk_15[3];
    Vec3f rayOriginOffset;
    u8 unk_24;
    u8 endpointFlags;
    u8 unk_26[2];
} JointLightningLink;

void *lightning_bolt_create_at_joint(u8 *actor, Vec3f *jointOffset, u8 joint, s16 lifetime,
                   f32 intervalBase, f32 intervalRange, LightningBoltColor *color, f32 width,
                   Vec3f *rayOriginOffset, u8 selector, u8 arg10, s8 secondaryCallback,
                   s32 extraSize, u8 eventKey, s32 group) {
    LightningBoltCurve *result;
    LightningBoltDescriptor descriptor;
    JointLightningLink link;
    s32 flags;

    if (actor == 0) {
        return 0;
    }
    if (selector >= 2) {
        selector = 0;
    }
    link.jointOffset = *jointOffset;
    link.joint = joint;
    link.endpointFlags = 0;
    link.owner = actor;
    link.actorKey = actor[0x3B];
    link.unk_24 = arg10;
    if (rayOriginOffset != 0) {
        link.rayOriginOffset = *rayOriginOffset;
    } else {
        link.rayOriginOffset.x = 0.0f;
        link.rayOriginOffset.y = 0.0f;
        link.rayOriginOffset.z = 0.0f;
    }
    if (lifetime == -1) {
        descriptor.lifetime = 300;
    } else {
        descriptor.lifetime = lifetime;
    }
    descriptor.count = 9;
    descriptor.intervalBase = intervalBase;
    descriptor.intervalRange = intervalRange;
    if (lifetime == -1) {
        flags = 0;
    } else {
        flags = 1;
    }
    descriptor.flags = flags;
    descriptor.amplitude = 79.75f;
    descriptor.color = *color;
    descriptor.width = width;
    // RULE-EXCEPTION: identical arms with a case 0 label, the reference tests both values (beqz $v1 at 0x151A8750, bne $v1,$at at 0x151A8758) before storing 1 on each path; without case 0 the beqz is missing (scores 400), a single store scores 3563
    switch (selector) {
    case 1:
        descriptor.updateCallback = 1;
        break;
    case 0:
    default:
        descriptor.updateCallback = 1;
        break;
    }
    descriptor.start.x = 0.0f;
    descriptor.start.y = 0.0f;
    descriptor.start.z = 0.0f;
    descriptor.end.x = 0.0f;
    descriptor.end.y = 0.0f;
    descriptor.end.z = 0.0f;
    descriptor.axis.x = 0.0f;
    descriptor.axis.y = 0.0f;
    descriptor.axis.z = 0.0f;
    descriptor.length = 0.0f;
    descriptor.secondaryCallback = secondaryCallback;
    descriptor.inverseLength = 1.0f;
    descriptor.callbackSet = 2;
    result = lightning_bolt_create(&descriptor, extraSize + 0x28, eventKey, group);
    if (result != 0) {
        memcpy(result->payload, &link, sizeof(link));
    }
    return result;
}
typedef struct JointLightningBolt {
    u8 unk_0[0x1C];
    u8 flags;
    u8 unk_1D[0x13];
    Vec3f position;
    Vec3f endpoint;
    Vec3f perpendicular;
    f32 length;
    f32 inverseLength;
    u8 unk_5C[4];
    JointLightningLink *link;
} JointLightningBolt;

s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void matrix_transform_offset(const f32 *, f32 *, s32);
s32 placed_object_allows_surface_mark(s32);
s32 vector_get_perpendiculars(void *, void *, void *);

s32 lightning_bolt_update_at_joint(JointLightningBolt *bolt) {
    JointLightningLink *data;
    Actor *owner;

    data = bolt->link;
    owner = data->owner;
    if (owner->interaction_state == 0 || owner->unique_id != data->actorKey || owner->id == 0xFF) {
        return 0;
    }
    if (owner->jointMatrices != NULL) {
        Vec3f delta;

        matrix_transform_offset(&data->jointOffset.x, &bolt->position.x, (s32)&owner->jointMatrices[data->joint]);
        if (!(data->endpointFlags & 1)) {
            s32 hit;
            f32 dx;
            f32 dy;
            f32 dz;

            dx = bolt->position.x - (owner->x_position + data->rayOriginOffset.x);
            dy = bolt->position.y - (owner->y_position + data->rayOriginOffset.y);
            dz = bolt->position.z - (owner->z_position + data->rayOriginOffset.z);
            if (collision_cast_ray(bolt->position.x, bolt->position.y, bolt->position.z, dx, dy, dz, 0, 0,
                 &bolt->endpoint.x, &bolt->endpoint.y, &bolt->endpoint.z, 0, &hit, 0, 0.0f) != 0) {
                if (placed_object_allows_surface_mark(hit) != 0) {
                    data->endpointFlags |= 1;
                } else {
                    bolt->flags &= ~2;
                    return 1;
                }
            } else {
                bolt->flags &= ~2;
                return 1;
            }
        }
        delta.x = bolt->endpoint.x - bolt->position.x;
        delta.y = bolt->endpoint.y - bolt->position.y;
        delta.z = bolt->endpoint.z - bolt->position.z;
        bolt->length = vector_length(&delta);
        if (bolt->length != 0.0f) {
            Vec3f scratch;

            bolt->inverseLength = 1.0f / bolt->length;
            vector_get_perpendiculars(&delta, &scratch, &bolt->perpendicular);
            bolt->flags |= 2;
        } else {
            bolt->flags &= ~2;
        }
    } else {
        bolt->flags &= ~2;
    }
    return 1;
}
typedef void (*LightningBoltEventCallback)(void *, s32, u8);

void lightning_bolt_call_event(LightningBoltState *bolt, s32 event, u8 kind) {
    LightningBoltEventCallback callback;
    u8 slot;

    slot = bolt->callbackSet;
    if (slot >= 3) {
        slot = 0;
    }
    callback = gLightningBoltEventCallbacks[slot];
    if (callback != 0) {
        callback(bolt, event, kind);
    }
}

void lightning_bolt_joint_event(void *bolt, void *event, u8 kind) {
    s32 first;
    s32 eventKind;
    s32 subject;
    JointLightningLink *link;

    eventKind = kind;
    link = ((JointLightningBolt *)bolt)->link;
    if (eventKind == 0) {
        subject = ((EffectEvent *)event)->subject.address;
        if ((subject == (s32)link->owner) || (link->actorKey == ((EffectEvent *)event)->unk_04.key)) {
            effect_destroy(bolt);
        }
    } else if (eventKind == 0x2D) {
        first = ((EffectEvent *)event)->subject.address;
        if (first == (s32)link->owner) {
            link->owner = ((EffectEvent *)event)->unk_04.object;
            link->actorKey = ((EffectEvent *)event)->unk_09;
            return;
        }
        if ((s32)link->owner == ((EffectEvent *)event)->unk_04.address) {
            link->owner = (void *)first;
            link->actorKey = ((EffectEvent *)event)->unk_08;
        }
    }
}

/*
 * This unit's complete .data section, 0x8008F910-0x8008F970. The two display
 * lists are referenced only by the record at 0x8008BDC8, which carries this
 * unit's callbacks; the tables use the two curve callback indices and
 * the state byte at 0x5C.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

Gfx gLightningBoltSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(0x8000, 0x8000, 0, G_TX_RENDERTILE, G_ON),
    gsSPEndDisplayList(),
};

Gfx gLightningBoltEndDL[] = {
    gsSPTexture(0, 0, 0, G_TX_RENDERTILE, G_OFF),
    gsSPEndDisplayList(),
};

LightningBoltUpdateCallback gLightningBoltUpdateCallbacks[] = {
    (s32 (*)(LightningBoltCurve *))lightning_beam_bolt_update,
    (s32 (*)(LightningBoltCurve *))lightning_bolt_update_at_joint,
};
LightningBoltUpdateCallback gLightningBoltSecondaryCallbacks[] = { NULL };
void (*gLightningBoltFreeLaterCallbacks[])(s32) = { NULL, (void (*)(s32))lightning_beam_bolt_free_later_hook, NULL };
void (*gLightningBoltFreeCallbacks[])(s32) = { NULL, (void (*)(s32))lightning_beam_bolt_free_hook, NULL };
void (*gLightningBoltEventCallbacks[])(void *, s32, u8) = {
    NULL,
    (LightningBoltEventCallback)lightning_beam_bolt_event,
    (LightningBoltEventCallback)lightning_bolt_joint_event,
};
