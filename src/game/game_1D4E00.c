#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1D4E00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_owner_mode_cores.md
 */

void *memcpy(void *, const void *, u32);
void bzero(void *, s32);

typedef struct Game1D4E00Colour { u8 bytes[4]; } Game1D4E00Colour;
typedef struct Game1D4E00Descriptor {
    s16 lifetime;
    s16 count;
    f32 field04;
    f32 field08;
    u8 timed;
    u8 pad0D[3];
    f32 field10;
    Game1D4E00Colour colour;
    f32 field18;
    s8 mode;
    s8 type;
    u8 pad1E[2];
    Vec3f start;
    Vec3f end;
    Vec3f axis;
    f32 field44;
    f32 field48;
    u8 field4C;
    u8 pad4D[3];
} Game1D4E00Descriptor;
typedef struct Game1D4E00Curve {
    u8 unk_00[0x10];
    Game1D4E00Descriptor descriptor;
    void *unk_60;
    f32 (*points)[6];
    f32 unk_68;
    u8 unk_6C[0x10];
    s32 unk_7C;
} Game1D4E00Curve;

void *lightning_bolt_create(Game1D4E00Descriptor *arg0, s32 arg1, u8 arg2, s32 group) {
    Game1D4E00Curve *result;

    result = effect_create(0x2D, group, arg0->count * sizeof(*result->points) + arg1 + sizeof(*result), 1, arg2, 1);
    if (result == NULL) {
        return NULL;
    }
    memcpy(&result->descriptor, arg0, sizeof(result->descriptor));
    result->points = (f32 (*)[6])(result + 1);
    result->unk_60 = &result->points[arg0->count];
    result->unk_68 = 0.0f;
    result->points[0][0] = 0.0f;
    result->points[0][1] = 0.0f;
    result->points[0][2] = 0.0f;
    result->points[arg0->count - 1][0] = 0.0f;
    result->points[arg0->count - 1][1] = 0.0f;
    result->points[arg0->count - 1][2] = 1.0f;
    bzero(result->unk_6C, sizeof(result->unk_6C));
    result->unk_7C = (result->descriptor.count << 6) + 0x140;
    return result;
}

f32 random_fraction(void);
void lightning_bolt_subdivide(struct Game1D4E00Curve *, s16, s16, f32, s16);
void vec3f_cross(void *, void *, void *);
typedef s32 (*Game1D4E00CurveCallback)(Game1D4E00Curve *);

extern Game1D4E00CurveCallback gLightningBoltUpdateCallbacks[];
extern Game1D4E00CurveCallback D_8008F948[];

void lightning_bolt_update(void *arg0) {
    Game1D4E00Curve *self = arg0;
    u8 expired;
    s8 mode;
    s8 type;

    expired = 0;
    if (self->descriptor.timed & 1) {
        self->descriptor.lifetime -= gFrameTicks;
        if (self->descriptor.lifetime < 0) {
            expired = 1;
        }
    }
    mode = self->descriptor.mode;
    if (mode != -1 && !expired) {
        expired = gLightningBoltUpdateCallbacks[mode](self) == 0;
    }
    type = self->descriptor.type;
    if (type != -1 && !expired) {
        expired = D_8008F948[type](self) == 0;
    }
    if (!expired) {
        self->unk_68 -= gFrameTimeStep;
        if (self->unk_68 < 0.0f) {
            lightning_bolt_subdivide(self, 0, self->descriptor.count - 1, self->descriptor.field10, 100);
            self->unk_68 = random_fraction() * self->descriptor.field08 + self->descriptor.field04;
        }
        if (self->descriptor.timed & 2) {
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

                cross.x *= self->descriptor.field48;
                cross.y *= self->descriptor.field48;
                cross.z *= self->descriptor.field48;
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
    u8 pad0[0xC];
    Vec3f pos;
} Game1D4E00Point;

typedef struct Game1D4E00Bolt {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[8];
    u8 flags;
    u8 pad1D[7];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    f32 width;
    u8 pad2C[0x38];
    Game1D4E00Point *points;
    u8 pad68[4];
    u8 buffers[0x10];
    s32 size;
} Game1D4E00Bolt;



Gfx *lightning_bolt_draw(Gfx *gdl, Game1D4E00Bolt *arg1, s16 arg2) {
    Game1D4E00Bolt *self = arg1;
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

    if (arg1->flags & 2) {
        double_buffer_get(arg1->buffers, arg2, arg1->size, (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = (f32 *)camera_get_position(arg2);
            changed = 1;
            last = arg1->count - 1;
            j = 0;
            i = 1;
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[44], 0, 0, 0, 0, 0x2C, 0, 0, &changed, 3);
            gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
            gdl = render_set_env_color(gdl, arg1->r, arg1->g, arg1->b, arg1->a, &changed);
            gdl = render_set_combine_mode(gdl, 0x19, &changed);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &changed);
            dir.x = arg1->points[0].pos.x - arg1->points[last].pos.x;
            dir.y = arg1->points[0].pos.y - arg1->points[last].pos.y;
            dir.z = arg1->points[0].pos.z - arg1->points[last].pos.z;
            segment_closest_point(&arg1->points[last].pos, &dir, camera, &closest, &parameter);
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
                scale = arg1->width / sqrtf(lenSq);
                nx *= scale;
                ny *= scale;
                nz *= scale;
            }
            for (; i < self->count; i++, j++) {
                b = &arg1->points[i].pos;
                a = &arg1->points[j].pos;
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

void lightning_bolt_subdivide(Game1D4E00Curve *arg0, s16 first, s16 last, f32 amp, s16 depth) {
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

            a = &arg0->points[first][0];
            middle = first + ((last - first) >> 1);
            b = arg0->points[last];
            dx = b[0] - arg0->points[first][0];
            dy = b[1] - arg0->points[first][1];
            dz = b[2] - arg0->points[first][2];
        }
        arg0->points[middle][0] = (a[0] + dx * 0.5f) + (random_fraction() * (amp + amp) + -amp);
        arg0->points[middle][1] = (a[1] + dy * 0.5f) + (random_fraction() * (amp + amp) + -amp);
        arg0->points[middle][2] = a[2] + dz * 0.5f;
    }
    lightning_bolt_subdivide(arg0, first, middle, amp, depth - 1);
    lightning_bolt_subdivide(arg0, middle, last, amp, depth - 1);
}

void lightning_bolt_release_slots(s32 arg0) {
    effect_release_slots(arg0 + 0x6C, arg0);
}
typedef struct Game1D4E00State {
    u8 pad_0[0x5C];
    u8 field_5C;
} Game1D4E00State;

void lightning_bolt_release_slots(s32);

void lightning_bolt_free_later(s32 arg0) {
    Game1D4E00State *state = (Game1D4E00State *)arg0;

    if (gLightningBoltFreeLaterCallbacks[state->field_5C] != NULL) {
        gLightningBoltFreeLaterCallbacks[state->field_5C](arg0);
    }
    lightning_bolt_release_slots(arg0);
    effect_free_later((void *)arg0);
}

void lightning_bolt_free(s32 arg0) {
    Game1D4E00State *state = (Game1D4E00State *)arg0;

    if (gLightningBoltFreeCallbacks[state->field_5C] != NULL) {
        gLightningBoltFreeCallbacks[state->field_5C](arg0);
    }
    lightning_bolt_release_slots(arg0);
    effect_free((void *)arg0);
}
typedef struct {
    void *owner;
    u8 generation;
    u8 pad05[3];
    Vec3f position;
    u8 style;
    u8 pad15[3];
    Vec3f offset;
    u8 flag24;
    u8 flag25;
    u8 pad26[2];
} Game1D4E00OwnerData;

void *func_151A8624(u8 *arg0, Vec3f *arg1, u8 style, s16 lifetime,
                   f32 arg4, f32 arg5, Game1D4E00Colour *arg6, f32 arg7,
                   Vec3f *arg8, u8 arg9, u8 arg10, s8 arg11,
                   s32 arg12, u8 arg13, s32 group) {
    Game1D4E00Curve *result;
    Game1D4E00Descriptor descriptor;
    Game1D4E00OwnerData owner;
    s32 timed;

    if (arg0 == 0) {
        return 0;
    }
    if (arg9 >= 2) {
        arg9 = 0;
    }
    owner.position = *arg1;
    owner.style = style;
    owner.flag25 = 0;
    owner.owner = arg0;
    owner.generation = arg0[0x3B];
    owner.flag24 = arg10;
    if (arg8 != 0) {
        owner.offset = *arg8;
    } else {
        owner.offset.x = 0.0f;
        owner.offset.y = 0.0f;
        owner.offset.z = 0.0f;
    }
    if (lifetime == -1) {
        descriptor.lifetime = 300;
    } else {
        descriptor.lifetime = lifetime;
    }
    descriptor.count = 9;
    descriptor.field04 = arg4;
    descriptor.field08 = arg5;
    if (lifetime == -1) {
        timed = 0;
    } else {
        timed = 1;
    }
    descriptor.timed = timed;
    descriptor.field10 = 79.75f;
    descriptor.colour = *arg6;
    descriptor.field18 = arg7;
    // RULE-EXCEPTION: identical arms with a case 0 label, the reference tests both values (beqz $v1 at 0x151A8750, bne $v1,$at at 0x151A8758) before storing 1 on each path; without case 0 the beqz is missing (scores 400), a single store scores 3563
    switch (arg9) {
    case 1:
        descriptor.mode = 1;
        break;
    case 0:
    default:
        descriptor.mode = 1;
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
    descriptor.field44 = 0.0f;
    descriptor.type = arg11;
    descriptor.field48 = 1.0f;
    descriptor.field4C = 2;
    result = lightning_bolt_create(&descriptor, arg12 + 0x28, arg13, group);
    if (result != 0) {
        memcpy(result->unk_60, &owner, sizeof(owner));
    }
    return result;
}
typedef struct Game1D4E00Beam {
    u8 pad0[0x1C];
    u8 flags;
    u8 pad1D[0x13];
    Vec3f position;
    Vec3f endpoint;
    Vec3f perpendicular;
    f32 length;
    f32 inverse_length;
    u8 pad5C[4];
    Game1D4E00OwnerData *owner_data;
} Game1D4E00Beam;

s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void matrix_transform_offset(const f32 *, f32 *, s32);
s32 placed_object_allows_surface_mark(s32);
s32 vector_get_perpendiculars(void *, void *, void *);

s32 func_151A87F8(Game1D4E00Beam *arg0) {
    Game1D4E00OwnerData *data;
    Actor *owner;

    data = arg0->owner_data;
    owner = data->owner;
    if (owner->interaction_state == 0 || owner->unique_id != data->generation || owner->id == 0xFF) {
        return 0;
    }
    if (owner->jointMatrices != NULL) {
        Vec3f delta;

        matrix_transform_offset(&data->position.x, &arg0->position.x, (s32)&owner->jointMatrices[data->style]);
        if (!(data->flag25 & 1)) {
            s32 hit;
            f32 dx;
            f32 dy;
            f32 dz;

            dx = arg0->position.x - (owner->x_position + data->offset.x);
            dy = arg0->position.y - (owner->y_position + data->offset.y);
            dz = arg0->position.z - (owner->z_position + data->offset.z);
            if (collision_cast_ray(arg0->position.x, arg0->position.y, arg0->position.z, dx, dy, dz, 0, 0, &arg0->endpoint.x, &arg0->endpoint.y, &arg0->endpoint.z, 0, &hit, 0, 0.0f) != 0) {
                if (placed_object_allows_surface_mark(hit) != 0) {
                    data->flag25 |= 1;
                } else {
                    arg0->flags &= ~2;
                    return 1;
                }
            } else {
                arg0->flags &= ~2;
                return 1;
            }
        }
        delta.x = arg0->endpoint.x - arg0->position.x;
        delta.y = arg0->endpoint.y - arg0->position.y;
        delta.z = arg0->endpoint.z - arg0->position.z;
        arg0->length = vector_length(&delta);
        if (arg0->length != 0.0f) {
            Vec3f scratch;

            arg0->inverse_length = 1.0f / arg0->length;
            vector_get_perpendiculars(&delta, &scratch, &arg0->perpendicular);
            arg0->flags |= 2;
        } else {
            arg0->flags &= ~2;
        }
    } else {
        arg0->flags &= ~2;
    }
    return 1;
}
typedef void (*Game1D4E00Callback)(void *, s32, u8);

void lightning_bolt_call_event(Game1D4E00State *arg0, s32 arg1, u8 arg2) {
    Game1D4E00Callback temp_v1;
    u8 var_v0;

    var_v0 = arg0->field_5C;
    if (var_v0 >= 3) {
        var_v0 = 0;
    }
    temp_v1 = gLightningBoltEventCallbacks[var_v0];
    if (temp_v1 != 0) {
        temp_v1(arg0, arg1, arg2);
    }
}

void func_151A8A78(void *arg0, void *arg1, u8 arg2) {
    s32 temp_a0;
    s32 temp_t6;
    s32 current_id;
    Game1D4E00OwnerData *temp_v0;

    temp_t6 = arg2;
    temp_v0 = ((Game1D4E00Beam *)arg0)->owner_data;
    if (temp_t6 == 0) {
        current_id = ((EffectEvent *)arg1)->subject.address;
        if ((current_id == (s32)temp_v0->owner) || (temp_v0->generation == ((EffectEvent *)arg1)->unk_04.key)) {
            effect_destroy(arg0);
        }
    } else if (temp_t6 == 0x2D) {
        temp_a0 = ((EffectEvent *)arg1)->subject.address;
        if (temp_a0 == (s32)temp_v0->owner) {
            temp_v0->owner = ((EffectEvent *)arg1)->unk_04.object;
            temp_v0->generation = ((EffectEvent *)arg1)->unk_09;
            return;
        }
        if ((s32)temp_v0->owner == ((EffectEvent *)arg1)->unk_04.address) {
            temp_v0->owner = (void *)temp_a0;
            temp_v0->generation = ((EffectEvent *)arg1)->unk_08;
        }
    }
}

/*
 * This unit's complete .data section, 0x8008F910-0x8008F970. The two display
 * lists are referenced only by the record at 0x8008BDC8, which carries this
 * unit's callbacks; the tables are indexed by the curve mode and type and by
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

Game1D4E00CurveCallback gLightningBoltUpdateCallbacks[] = {
    (s32 (*)(Game1D4E00Curve *))lightning_beam_bolt_update,
    (s32 (*)(Game1D4E00Curve *))func_151A87F8,
};
Game1D4E00CurveCallback D_8008F948[] = { NULL };
void (*gLightningBoltFreeLaterCallbacks[])(s32) = { NULL, (void (*)(s32))lightning_beam_bolt_free_later_hook, NULL };
void (*gLightningBoltFreeCallbacks[])(s32) = { NULL, (void (*)(s32))lightning_beam_bolt_free_hook, NULL };
void (*gLightningBoltEventCallbacks[])(void *, s32, u8) = {
    NULL,
    (Game1D4E00Callback)lightning_beam_bolt_event,
    (Game1D4E00Callback)func_151A8A78,
};
