#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_16DC80.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

typedef struct Game16DC80Object {
    EffectLink link;
    u8 padC[0x1F];
    u8 unk2B;
    u8 pad2C[8];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0xC];
    s32 flags;
    u8 unk5C;
    u8 pad5D[0x63];
    Vtx quad[4];
    Vtx *buffers[4];
    Game16DC80Inner inner;
} Game16DC80Object;

/* Not read: a copy of the default corner colours gBeamDefaultColors. It runs without a
 * gap into this unit's first literal at 0x800A51F8, which is not a 16-byte
 * address, so both are in one object.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */
const s16 D_800A51D0[4][5] = {
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
};

void *memcpy(void *, const void *, u32);
void *beam_effect_create();

s32 flare_beam_effect_create(void *arg0, u32 arg1, BeamEffectParams *arg2,
    u8 arg3, u8 arg4, u8 arg5, u8 arg6, s8 arg7, u8 arg8, s32 group) {
    s32 result;
    s32 unused;
    Game16DC80Inner *inner;

    arg2->callbackSet = 3;
    arg2->flags |= 0x40400000;
    result = (s32) beam_effect_create(arg2, arg3, arg4, arg5, 1, arg6, arg1, arg8, group);
    inner = (Game16DC80Inner *)(result + 0x110);
    if (result != 0) {
        memcpy(inner, arg0, arg1);
        inner->field59 = arg7;
        inner->field_44 = 0;
copy_done:
        ;
    } else {
        return 0;
    }
    if (result) {
        gFlareBeamCount = gFlareBeamCount + 1;
    }
    return result;
}
Vec3f *camera_get_position(s32);
s32 view_project_point(f32 *, f32 *, f32 *, f32 *, f32 *, u8);
void double_buffer_get(void **, s16, s32, void **, u8 *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

Vtx *flare_beam_build_vertices(Game16DC80Object *arg0, s16 arg1) {
    Vtx *vtx;
    Vtx *result;
    Game16DC80Inner *inner;
    Vec3f toTarget;
    f32 dirZ;
    f32 dirX;
    f32 dirY;
    f32 cx;
    f32 centerY;
    f32 cz;
    Vec3f *target;
    f32 dot;
    f32 dist;
    f32 width;
    f32 height;
    f32 horiz;
    f32 fade;
    f32 invDist;
    f32 offset;
    f32 lean;
    f32 upX;
    f32 sideX;
    f32 upY;
    f32 upZ;
    f32 sideZ;
    f32 invHoriz;
    f32 invBoth;
    f32 scaleX;
    f32 screen[2];
    f32 depth;
    f32 unusedDepth;
    f32 scale;
    s32 visible;

    inner = &arg0->inner;
    if (inner->field59 != -1 && gFlareBeamVisibleCallbacks[inner->field59](arg0, arg1) == 0) {
        return NULL;
    }
    inner->y[arg1] = -1;
    inner->x[arg1] = -1;
    if (arg0->flags & 2) {
        visible = view_project_point(&arg0->start.x, screen, &depth, &unusedDepth, &scale, arg1);
        if (visible == 0 || screen[0] < gViews[arg1].left || gViews[arg1].right < screen[0] ||
            screen[1] < gViews[arg1].top || gViews[arg1].bottom < screen[1]) {
            return NULL;
        }
        target = camera_get_position(arg1);
        /* The block starts after target is stored: the ROM stores it (sw at 0x151409EC) before it forms
         * &fresh (addiu at 0x151409F0); with fresh declared at function scope the two instructions swap. */
        {
            u8 fresh;

            double_buffer_get((void **)arg0->buffers, arg1, sizeof(arg0->quad), (void **)&vtx, &fresh);
            result = vtx;
            if (vtx != NULL) {
                if (fresh) {
                    memcpy(arg0->buffers[arg1], arg0->quad, sizeof(arg0->quad));
                    memcpy(arg0->buffers[arg1] + 4, arg0->quad, sizeof(arg0->quad));
                }
            } else {
                return NULL;
            }
        }
        if (!(arg0->flags & 4)) {
            f32 dz;
            f32 dy;
            f32 dx;
            f32 lengthSq;
            f32 factor;

            dx = arg0->end.x - arg0->start.x;
            dy = arg0->end.y - arg0->start.y;
            dz = arg0->end.z - arg0->start.z;
            lengthSq = dx * dx + dy * dy + dz * dz;
            if (lengthSq == 0.0f) {
                arg0->end.z = arg0->start.z + 500.0f;
            } else {
                factor = 500.0f / sqrtf(lengthSq);
                arg0->end.x = arg0->start.x + dx * factor;
                arg0->end.y = arg0->start.y + dy * factor;
                arg0->end.z = arg0->start.z + dz * factor;
            }
            arg0->flags |= 4;
        }
        toTarget.x = target->x - arg0->start.x;
        toTarget.y = target->y - arg0->start.y;
        toTarget.z = target->z - arg0->start.z;
        dirX = arg0->end.x - arg0->start.x;
        dirY = arg0->end.y - arg0->start.y;
        dirZ = arg0->end.z - arg0->start.z;
        dot = dirX * toTarget.x + dirY * toTarget.y + dirZ * toTarget.z;
        if (dot < 0.0f) {
            dot = 0.0f;
        }
        if (dot == 0.0f && !(arg0->flags & 0x10000)) {
            return NULL;
        }
        if (0.0001f < fabsf(toTarget.x) || 0.0001f < fabsf(toTarget.z)) {
            dist = sqrtf(toTarget.x * toTarget.x + toTarget.y * toTarget.y + toTarget.z * toTarget.z);
            fade = 1.0f - inner->falloff * dist;
            if (fade > 0.0f) {
                DepthEncoding *entry;
                u32 limit;
                s32 ok;
                s32 delta;
                s16 z;
                u16 packed;
                s16 tint;

                packed = inner->value[arg1];
                entry = &gDepthEncodings[packed >> 13];
                limit = (u32)(entry->base + (((packed >> 2) & 0x7FF) << entry->shift)) >> 3;
                ok = 1;
                if (arg0->flags & 0x10) {
                    if (visible) {
                        inner->x[arg1] = screen[0];
                        inner->y[arg1] = screen[1];
                        z = (depth * scale * gViews[arg1].viewports[gFrameBufferIndex].vp.vscale[2] +
                             gViews[arg1].viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f;
                    } else {
                        inner->x[arg1] = -1;
                        inner->y[arg1] = -1;
                        ok = 0;
                    }
                    delta = z - limit;
                    if (delta >= 0x1F) {
                        ok = 0;
                    }
                    if (ok) {
                        s16 step = 0xFF - inner->alpha[arg1];

                        inner->alpha[arg1] += step >> 3;
                    } else {
                        inner->alpha[arg1] -= inner->alpha[arg1] >> 3;
                    }
                } else {
                    inner->alpha[arg1] = 0xFF;
                }
                horiz = sqrtf(toTarget.x * toTarget.x + toTarget.z * toTarget.z);
                invDist = 1.0f / dist;
                invHoriz = 1.0f / horiz;
                invBoth = invHoriz * invDist;
                dot *= fade * invDist * 0.002f;
                offset = inner->offset_far + (inner->offset_near - inner->offset_far) * dot;
                cx = arg0->start.x + offset * toTarget.x;
                centerY = arg0->start.y + offset * toTarget.y;
                cz = arg0->start.z + offset * toTarget.z;
                width = (inner->width_far + (inner->width_near - inner->width_far) * dot) * inner->size;
                height = (inner->height_far + (inner->height_near - inner->height_far) * dot) * inner->size;
                scaleX = width * invHoriz;
                lean = height * invBoth;
                upX = -toTarget.x * toTarget.y * lean;
                upZ = -toTarget.z * toTarget.y * lean;
                upY = height * horiz * invDist;
                sideX = -toTarget.z * scaleX;
                sideZ = -toTarget.x * scaleX;
                vtx->v.ob[0] = upX + sideX + cx;
                vtx->v.ob[1] = upY + centerY;
                vtx->v.ob[2] = upZ - sideZ + cz;
                vtx->v.flag = 0;
                vtx++;
                vtx->v.ob[0] = upX - sideX + cx;
                vtx->v.ob[1] = upY + centerY;
                vtx->v.ob[2] = upZ + sideZ + cz;
                vtx->v.flag = 0;
                vtx++;
                vtx->v.ob[0] = -upX - sideX + cx;
                vtx->v.ob[1] = centerY - upY;
                vtx->v.ob[2] = -upZ + sideZ + cz;
                vtx->v.flag = 0;
                vtx++;
                vtx->v.ob[0] = -upX + sideX + cx;
                vtx->v.ob[1] = centerY - upY;
                vtx->v.ob[2] = -upZ - sideZ + cz;
                vtx->v.flag = 0;
                tint = (inner->tint_far + (inner->tint_near - inner->tint_far) * dot) * 255.0f;
                arg0->unk5C = (inner->alpha[arg1] * tint) >> 8;
                if (inner->field_44 != NULL) {
                    inner->field_44->intensity = (arg0->unk5C * arg0->unk2B) >> 8;
                }
                return result;
            }
        }
    }
    return NULL;
}
void flare_beam_free_later(void *arg0) {
    beam_effect_free_later(arg0);
}
void flare_beam_free(void *arg0) {
    beam_effect_free(arg0);
}
typedef struct FlareBeamReleaseState {
    u8 unk_0[0x154];
    void *flareNode;
    u8 unk_158[0x10];
    u8 callbackSet;
} FlareBeamReleaseState;

void flare_free(FlareNode *);
typedef void (*FlareBeamReleaseCallback)(FlareBeamReleaseState *);
extern FlareBeamReleaseCallback gFlareBeamFreeLaterCallbacks[];

void flare_beam_call_free_later(FlareBeamReleaseState *beam) {
    void **attached = &beam->flareNode;

    if (beam->flareNode != 0) {
        flare_free(*attached);
    }
    gFlareBeamCount -= 1;
    gFlareBeamFreeLaterCallbacks[beam->callbackSet](beam);
}
extern FlareBeamReleaseCallback gFlareBeamFreeCallbacks[];

void flare_beam_call_free(FlareBeamReleaseState *beam) {
    void **attached = &beam->flareNode;

    if (beam->flareNode != 0) {
        flare_free(*attached);
    }
    gFlareBeamCount -= 1;
    gFlareBeamFreeCallbacks[beam->callbackSet](beam);
}

void flare_beams_sample_depth(void) {
    Game16DC80Object *current;
    s32 group;
    u8 object_index;
    Game16DC80Object *object;
    s32 flags;
    u8 index;
    Game16DC80Inner *inner;

    for (group = 0; group < 2; group++) {
        for (object_index = 0; object_index < 4; object_index++) {
            object = (Game16DC80Object *)gEffectLists[group][gBeamEffectTypes[object_index]];
            while (object != 0) {
                flags = object->flags;
                if (flags & 0x2000) {
                    object->inner.value[3] = 0;
                    object->inner.value[2] = 0;
                    // RULE-EXCEPTION: pointer copy, the reference keeps &object->inner in $a3 (addiu at 0x15141360) and the gScreenWidth value in $a2 (lw at 0x15141380); taking the last two stores and inner straight from object swaps the two registers (65; 10 is the relocation-only baseline, gEffectWalkDepth = gEffectLists + 0x340)
                    current = object;
                    current->inner.value[1] = 0;
                    current->inner.value[0] = 0;
                    if (flags & 0x10) {
                        index = 0;
                        inner = &current->inner;
                        while (index <= gViewLastIndex) {
                            if (inner->x[index] >= 0 && inner->x[index] < gScreenWidth &&
                                inner->y[index] >= 0 && inner->y[index] < gScreenHeight) {
                                inner->value[index] = gDepthBuffer[inner->x[index] + inner->y[index] * gScreenWidth];
                            } else {
                                inner->value[index] = 0x7FFF;
                            }
                            index++;
                        }
                    }
                }
                object = (Game16DC80Object *)object->link.next;
            }
        }
    }
}
void flare_beam_update_linked_position(void *arg0) {
    typedef struct {
        u8 pad[0x44];
        Vec3f *unk44;
    } Game16DC80PositionLink;
    typedef struct {
        u8 pad0[0x34];
        f32 unk34;
        f32 unk38;
        f32 unk3C;
        u8 pad40[0xD0];
        Game16DC80PositionLink unk110;
    } Game16DC80LinkedEffect;
    Game16DC80LinkedEffect *a = arg0;
    Game16DC80PositionLink *m;

    if (a->unk110.unk44 != 0) {
    def_:
        m = &a->unk110;
    use:
        m->unk44->x = a->unk34;
        m->unk44->y = a->unk38;
        m->unk44->z = a->unk3C;
    }
}
f32 random_fraction();                                /* extern */

s32 flare_beam_flicker_size(FlareBeamEffect *arg0) {
    struct Game16DC80Drift { f32 base, low, high, target, timer, period, rate; };
    Game16DC80Inner *out = &arg0->flare;
    struct Game16DC80Drift *range = (struct Game16DC80Drift *)(arg0 + 1);

    range->timer -= gFrameTimeStep;
    if (range->timer < 0.0f) {
        range->timer = random_fraction() * range->period;
        if (random_u32() & 3) {
            range->target = random_fraction() * (range->base - range->low) + range->low;
        } else {
            range->target = random_fraction() * (range->high - range->base) + range->base;
        }
    }
    out->size = out->size + (range->target - out->size) * range->rate;
    return 1;
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 flare_beam_pulse_size(FlareBeamEffect *arg0) {
    typedef struct {
        f32 base;
        f32 scale;
        f32 value;
        f32 velocity;
    } Game16DC80Oscillation;
    void *sp18;
    Game16DC80Oscillation *temp_v1;
    f32 factor;

    temp_v1 = (Game16DC80Oscillation *)(arg0 + 1);
    factor = sinf(temp_v1->value);
    arg0->flare.size =
        temp_v1->base + temp_v1->scale * factor;
    temp_v1->value = temp_v1->value + temp_v1->velocity * gFrameTimeStep;
    sp18 = temp_v1;
    temp_v1->value = math_wrap_two_pi(temp_v1->value);
    return 1;
}
s32 flare_beam_cycle_size(void *arg0) {
    typedef struct {
        f32 unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C, unk20;
    } Game16DC80Cycle;
    typedef struct {
        u8 pad[0x158];
        f32 unk158;
        u8 pad15C[0x14];
        Game16DC80Cycle unk170;
    } Game16DC80CycleEffect;
    Game16DC80CycleEffect *a = arg0;
    Game16DC80Cycle *m = &a->unk170;
    f32 d;
    if (m->unkC < m->unk10) {
        a->unk158 = m->unk4;
    } else if (m->unkC < m->unk14) {
        f32 s;
        s = (m->unkC - m->unk10) * m->unk20;
        a->unk158 = m->unk4 + (m->unk8 * s);
    } else if (m->unkC < m->unk18) {
        a->unk158 = m->unk0;
    } else {
        d = 1.0f - ((m->unkC - m->unk18) * m->unk20);
        a->unk158 = m->unk4 + (m->unk8 * d);

    }
    m->unkC = m->unkC + gFrameTimeStep;

    while (m->unk1C < m->unkC) {
        m->unkC = m->unkC - m->unk1C;
    }
    return 1;
}
typedef void (*Game16DC80Callback)(u8 *, u8 *, u8);

void flare_beam_call_event(FlareBeamEffect *arg0, u8 *arg1, u8 arg2) {
    u8 *selector;
    Game16DC80Inner *state;

    selector = &arg0->flare.callbackSet;
    if (gFlareBeamEventCallbacks[*selector] != 0) {
        gFlareBeamEventCallbacks[*selector]((u8 *)arg0, arg1, arg2);
    }
    state = &arg0->flare;
    if ((arg2 == 0x22) || (arg2 == 0x24) || (arg2 == 0x25)) {
        if (state->callbackSet == ((EffectEvent *)arg1)->subject.key) {
            switch (arg2) {
                case 0x22:
                    effect_destroy(arg0);
                    return;
                case 0x24:
                    state->field59 = -1;
                    return;
                case 0x25:
                    state->field59 = 2;
                    break;
            }
        }
    }
}
typedef struct {
    s32 field_0;
    s32 field_4;
} Game16DC80Pair;

void effect_send_event(s32 *, s32, u8 *, u8);
extern Game16DC80Pair D_8008A074;

void flare_beams_send_event(u8 arg0, u8 arg1) {
    u8 payload[1];
    /* Keep a real two-element array: casting a pair to s32 * does not make
     * its scalar members an array for the callee's indexed ID reads. */
    union { Game16DC80Pair pair; s32 ids[2]; } message;

    message.pair = D_8008A074;
    payload[0] = arg0;
    effect_send_event(message.ids, 2, payload, arg1);
}
s32 func_15141818(s32 arg0, s32 arg1) {
    return 0;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(void *, f32, f32, f32);

void flare_beam_set_direction(FlareBeamEffect *arg0, Vec3f *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 dx, dy, dz;
    f32 matrix[4][4];

    matrix_rotate(matrix, arg4, 0.0f, arg5);
    matrix[3][0] = arg1->x;
    matrix[3][1] = arg1->y;
    matrix[3][2] = arg1->z;
    matrix_transform_point(matrix, 0.0f, arg2, 0.0f, &arg0->beam.position.x, &arg0->beam.position.y, &arg0->beam.position.z);
    dx = (arg0->beam.position.x - arg1->x) * arg3;
    dy = (arg0->beam.position.y - arg1->y) * arg3;
    dz = (arg0->beam.position.z - arg1->z) * arg3;
    arg0->beam.unk_40.x = arg0->beam.position.x + (dx * 500.0f);
    arg0->beam.unk_40.y = arg0->beam.position.y + (dy * 500.0f);
    arg0->beam.unk_40.z = arg0->beam.position.z + (dz * 500.0f);
}
void flare_beam_set_direction(FlareBeamEffect *, Vec3f *, f32, f32, f32, f32);

s32 func_15141928(FlareBeamEffect *arg0) {
    PlacedObject *temp_v0;

    temp_v0 = ((Game16DC80Reach *)(arg0 + 1))->object;
    flare_beam_set_direction(arg0,
                  &((Game16DC80Reach *)(arg0 + 1))->position,
                  ((Game16DC80Reach *)(arg0 + 1))->unk_00,
                  ((Game16DC80Reach *)(arg0 + 1))->unk_04,
                  temp_v0->angleX,
                  temp_v0->angleZ);
    return 1;
}

typedef s32 (*Game16DC80Spawn)(void *, s16);

s32 func_151028AC(void *, s16);
s32 sight_beam_is_on(void *, s32);
void func_151012D8(u8 *);
void lightning_beam_flare_free_later(void *);
void twin_jet_glow_free_later(void *);
void func_150F6484(void *);
void func_15101300(u8 *);
void lightning_beam_flare_free(void *);
void twin_jet_glow_free(void *);
void func_150F64B0(void *);
void lightning_beam_flare_event(void *, u8 *, u8);
void func_1518A360(u8 *, u8 *, u8);
void func_150D7420(BeamEffect *, u8 *, u8);
void func_150D74DC(BeamEffect *, u8 *, u8);
void func_150D758C(BeamEffect *, u8 *, u8);
void jet_glow_event(s32, s32, u8);
void func_150FADC8(BeamEffect *, s32, u8);

/*
 * This unit's complete .data section, 0x80089F90-0x8008A07C plus end-of-object
 * padding to 0x8008A080: the spawn, release and event callback tables and one
 * message id pair.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gFlareBeamVisibleCallbacks[])(void *, s16) = {
    (Game16DC80Spawn)func_151028AC,
    (Game16DC80Spawn)sight_beam_is_on,
    (Game16DC80Spawn)func_15141818,
};
FlareBeamReleaseCallback gFlareBeamFreeLaterCallbacks[] = {
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)func_151012D8,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)lightning_beam_flare_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)twin_jet_glow_free_later,
    (FlareBeamReleaseCallback)func_150F6484,
    (FlareBeamReleaseCallback)flare_beam_free_later,
};
FlareBeamReleaseCallback gFlareBeamFreeCallbacks[] = {
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)func_15101300,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)lightning_beam_flare_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)twin_jet_glow_free,
    (FlareBeamReleaseCallback)func_150F64B0,
    (FlareBeamReleaseCallback)flare_beam_free,
};
void (*gFlareBeamEventCallbacks[])(u8 *, u8 *, u8) = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (Game16DC80Callback)lightning_beam_flare_event,
    (Game16DC80Callback)func_1518A360,
    (Game16DC80Callback)func_150D7420,
    (Game16DC80Callback)func_150D74DC,
    (Game16DC80Callback)func_150D758C,
    (Game16DC80Callback)jet_glow_event,
    (Game16DC80Callback)jet_glow_event,
    (Game16DC80Callback)func_150FADC8,
};
Game16DC80Pair D_8008A074 = { 0x1C, 0x56 };
