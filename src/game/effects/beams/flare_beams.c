#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/flare_beams.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_state_callback_helper_groups.md
 */

typedef struct FlareBeamDrawState {
    EffectLink link;
    u8 unk_C[0x1F];
    u8 colorAlpha;
    u8 unk_2C[8];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0xC];
    s32 flags;
    u8 alpha;
    u8 unk_5D[0x63];
    Vtx quad[4];
    Vtx *buffers[4];
    FlareBeamState inner;
} FlareBeamDrawState;

/* Not read: a copy of the default corner colours gBeamDefaultColors. It runs without a
 * gap into this unit's first literal at 0x800A51F8, which is not a 16-byte
 * address, so both are in one object.
 * Evidence: docs/evidence/data-layout/game_unread_data.md
 */
const s16 gFlareBeamUnusedColors[4][5] = {
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
};

void *memcpy(void *, const void *, u32);
void *beam_effect_create();

s32 flare_beam_effect_create(void *shape, u32 dataSize, BeamEffectParams *params,
    u8 updateCallback, u8 updateCallback2, u8 expiredCallback, u8 flips, s8 visibleCallback, u8 eventKey, s32 group) {
    s32 result;
    s32 unused;
    FlareBeamState *inner;

    params->callbackSet = 3;
    params->flags |= 0x40400000;
    result = (s32) beam_effect_create(params, updateCallback, updateCallback2, expiredCallback, 1, flips, dataSize,
              eventKey, group);
    inner = (FlareBeamState *)(result + 0x110);
    if (result != 0) {
        memcpy(inner, shape, dataSize);
        inner->visibleCallback = visibleCallback;
        inner->flareNode = 0;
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

Vtx *flare_beam_build_vertices(FlareBeamDrawState *beam, s16 view) {
    Vtx *vtx;
    Vtx *result;
    FlareBeamState *inner;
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

    inner = &beam->inner;
    if (inner->visibleCallback != -1 && gFlareBeamVisibleCallbacks[inner->visibleCallback](beam, view) == 0) {
        return NULL;
    }
    inner->y[view] = -1;
    inner->x[view] = -1;
    if (beam->flags & 2) {
        visible = view_project_point(&beam->start.x, screen, &depth, &unusedDepth, &scale, view);
        if (visible == 0 || screen[0] < gViews[view].left || gViews[view].right < screen[0] ||
            screen[1] < gViews[view].top || gViews[view].bottom < screen[1]) {
            return NULL;
        }
        target = camera_get_position(view);
        /* The block starts after target is stored: the ROM stores it (sw at 0x151409EC) before it forms
         * &fresh (addiu at 0x151409F0); with fresh declared at function scope the two instructions swap. */
        {
            u8 fresh;

            double_buffer_get((void **)beam->buffers, view, sizeof(beam->quad), (void **)&vtx, &fresh);
            result = vtx;
            if (vtx != NULL) {
                if (fresh) {
                    memcpy(beam->buffers[view], beam->quad, sizeof(beam->quad));
                    memcpy(beam->buffers[view] + 4, beam->quad, sizeof(beam->quad));
                }
            } else {
                return NULL;
            }
        }
        if (!(beam->flags & 4)) {
            f32 dz;
            f32 dy;
            f32 dx;
            f32 lengthSq;
            f32 factor;

            dx = beam->end.x - beam->start.x;
            dy = beam->end.y - beam->start.y;
            dz = beam->end.z - beam->start.z;
            lengthSq = dx * dx + dy * dy + dz * dz;
            if (lengthSq == 0.0f) {
                beam->end.z = beam->start.z + 500.0f;
            } else {
                factor = 500.0f / sqrtf(lengthSq);
                beam->end.x = beam->start.x + dx * factor;
                beam->end.y = beam->start.y + dy * factor;
                beam->end.z = beam->start.z + dz * factor;
            }
            beam->flags |= 4;
        }
        toTarget.x = target->x - beam->start.x;
        toTarget.y = target->y - beam->start.y;
        toTarget.z = target->z - beam->start.z;
        dirX = beam->end.x - beam->start.x;
        dirY = beam->end.y - beam->start.y;
        dirZ = beam->end.z - beam->start.z;
        dot = dirX * toTarget.x + dirY * toTarget.y + dirZ * toTarget.z;
        if (dot < 0.0f) {
            dot = 0.0f;
        }
        if (dot == 0.0f && !(beam->flags & 0x10000)) {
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

                packed = inner->packedDepth[view];
                entry = &gDepthEncodings[packed >> 13];
                limit = (u32)(entry->base + (((packed >> 2) & 0x7FF) << entry->shift)) >> 3;
                ok = 1;
                if (beam->flags & 0x10) {
                    if (visible) {
                        inner->x[view] = screen[0];
                        inner->y[view] = screen[1];
                        z = (depth * scale * gViews[view].viewports[gFrameBufferIndex].vp.vscale[2] +
                             gViews[view].viewports[gFrameBufferIndex].vp.vtrans[2]) * 32.0f;
                    } else {
                        inner->x[view] = -1;
                        inner->y[view] = -1;
                        ok = 0;
                    }
                    delta = z - limit;
                    if (delta >= 0x1F) {
                        ok = 0;
                    }
                    if (ok) {
                        s16 step = 0xFF - inner->alpha[view];

                        inner->alpha[view] += step >> 3;
                    } else {
                        inner->alpha[view] -= inner->alpha[view] >> 3;
                    }
                } else {
                    inner->alpha[view] = 0xFF;
                }
                horiz = sqrtf(toTarget.x * toTarget.x + toTarget.z * toTarget.z);
                invDist = 1.0f / dist;
                invHoriz = 1.0f / horiz;
                invBoth = invHoriz * invDist;
                dot *= fade * invDist * 0.002f;
                offset = inner->farOffset + (inner->nearOffset - inner->farOffset) * dot;
                cx = beam->start.x + offset * toTarget.x;
                centerY = beam->start.y + offset * toTarget.y;
                cz = beam->start.z + offset * toTarget.z;
                width = (inner->farWidth + (inner->nearWidth - inner->farWidth) * dot) * inner->size;
                height = (inner->farHeight + (inner->nearHeight - inner->farHeight) * dot) * inner->size;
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
                tint = (inner->farTint + (inner->nearTint - inner->farTint) * dot) * 255.0f;
                beam->alpha = (inner->alpha[view] * tint) >> 8;
                if (inner->flareNode != NULL) {
                    inner->flareNode->intensity = (beam->alpha * beam->colorAlpha) >> 8;
                }
                return result;
            }
        }
    }
    return NULL;
}
void flare_beam_free_later(void *beam) {
    beam_effect_free_later(beam);
}
void flare_beam_free(void *beam) {
    beam_effect_free(beam);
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
    FlareBeamDrawState *current;
    s32 group;
    u8 object_index;
    FlareBeamDrawState *object;
    s32 flags;
    u8 index;
    FlareBeamState *inner;

    for (group = 0; group < 2; group++) {
        for (object_index = 0; object_index < 4; object_index++) {
            object = (FlareBeamDrawState *)gEffectLists[group][gBeamEffectTypes[object_index]];
            while (object != 0) {
                flags = object->flags;
                if (flags & 0x2000) {
                    object->inner.packedDepth[3] = 0;
                    object->inner.packedDepth[2] = 0;
                    // RULE-EXCEPTION: pointer copy, the reference keeps &object->inner in $a3 (addiu at 0x15141360) and the gScreenWidth value in $a2 (lw at 0x15141380); taking the last two stores and inner straight from object swaps the two registers (65; 10 is the relocation-only baseline, gEffectWalkDepth = gEffectLists + 0x340)
                    current = object;
                    current->inner.packedDepth[1] = 0;
                    current->inner.packedDepth[0] = 0;
                    if (flags & 0x10) {
                        index = 0;
                        inner = &current->inner;
                        while (index <= gViewLastIndex) {
                            if (inner->x[index] >= 0 && inner->x[index] < gScreenWidth &&
                                inner->y[index] >= 0 && inner->y[index] < gScreenHeight) {
                                inner->packedDepth[index] =
                                    gDepthBuffer[inner->x[index] + inner->y[index] * gScreenWidth];
                            } else {
                                inner->packedDepth[index] = 0x7FFF;
                            }
                            index++;
                        }
                    }
                }
                object = (FlareBeamDrawState *)object->link.next;
            }
        }
    }
}
void flare_beam_update_linked_position(void *beam) {
    typedef struct {
        u8 unk_0[0x44];
        Vec3f *position;
    } FlareBeamNodeLink;
    typedef struct {
        u8 unk_0[0x34];
        f32 x;
        f32 y;
        f32 z;
        u8 unk_40[0xD0];
        FlareBeamNodeLink link;
    } FlareBeamLinkedEffect;
    FlareBeamLinkedEffect *effect = beam;
    FlareBeamNodeLink *link;

    if (effect->link.position != 0) {
    def_:
        link = &effect->link;
    use:
        link->position->x = effect->x;
        link->position->y = effect->y;
        link->position->z = effect->z;
    }
}
f32 random_fraction();                                /* extern */

s32 flare_beam_flicker_size(FlareBeamEffect *beam) {
    struct FlareBeamFlicker { f32 base, low, high, target, timer, period, rate; };
    FlareBeamState *out = &beam->flare;
    struct FlareBeamFlicker *range = (struct FlareBeamFlicker *)(beam + 1);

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

s32 flare_beam_pulse_size(FlareBeamEffect *beam) {
    typedef struct {
        f32 base;
        f32 scale;
        f32 phase;
        f32 phaseStep;
    } FlareBeamPulse;
    void *sp18;
    FlareBeamPulse *pulse;
    f32 factor;

    pulse = (FlareBeamPulse *)(beam + 1);
    factor = sinf(pulse->phase);
    beam->flare.size =
        pulse->base + pulse->scale * factor;
    pulse->phase = pulse->phase + pulse->phaseStep * gFrameTimeStep;
    sp18 = pulse;
    pulse->phase = math_wrap_two_pi(pulse->phase);
    return 1;
}
s32 flare_beam_cycle_size(void *beam) {
    typedef struct {
        f32 holdSize, baseSize, sizeDelta, phase, riseStart, holdStart, fallStart, period, rampRate;
    } FlareBeamSizeCycle;
    typedef struct {
        u8 unk_0[0x158];
        f32 size;
        u8 unk_15C[0x14];
        FlareBeamSizeCycle cycle;
    } FlareBeamCycleEffect;
    FlareBeamCycleEffect *effect = beam;
    FlareBeamSizeCycle *cycle = &effect->cycle;
    f32 fall;
    if (cycle->phase < cycle->riseStart) {
        effect->size = cycle->baseSize;
    } else if (cycle->phase < cycle->holdStart) {
        f32 rise;
        rise = (cycle->phase - cycle->riseStart) * cycle->rampRate;
        effect->size = cycle->baseSize + (cycle->sizeDelta * rise);
    } else if (cycle->phase < cycle->fallStart) {
        effect->size = cycle->holdSize;
    } else {
        fall = 1.0f - ((cycle->phase - cycle->fallStart) * cycle->rampRate);
        effect->size = cycle->baseSize + (cycle->sizeDelta * fall);

    }
    cycle->phase = cycle->phase + gFrameTimeStep;

    while (cycle->period < cycle->phase) {
        cycle->phase = cycle->phase - cycle->period;
    }
    return 1;
}
typedef void (*FlareBeamEventCallback)(u8 *, u8 *, u8);

void flare_beam_call_event(FlareBeamEffect *beam, u8 *event, u8 code) {
    u8 *selector;
    FlareBeamState *state;

    selector = &beam->flare.callbackSet;
    if (gFlareBeamEventCallbacks[*selector] != 0) {
        gFlareBeamEventCallbacks[*selector]((u8 *)beam, event, code);
    }
    state = &beam->flare;
    if ((code == 0x22) || (code == 0x24) || (code == 0x25)) {
        if (state->callbackSet == ((EffectEvent *)event)->subject.key) {
            switch (code) {
                case 0x22:
                    effect_destroy(beam);
                    return;
                case 0x24:
                    state->visibleCallback = -1;
                    return;
                case 0x25:
                    state->visibleCallback = 2;
                    break;
            }
        }
    }
}
typedef struct {
    s32 firstType;
    s32 secondType;
} FlareBeamTypePair;

void effect_send_event(s32 *, s32, u8 *, u8);
extern FlareBeamTypePair gFlareBeamEventTypes;

void flare_beams_send_event(u8 callbackSet, u8 code) {
    u8 payload[1];
    /* Keep a real two-element array: casting a pair to s32 * does not make
     * its scalar members an array for the callee's indexed ID reads. */
    union { FlareBeamTypePair pair; s32 ids[2]; } message;

    message.pair = gFlareBeamEventTypes;
    payload[0] = callbackSet;
    effect_send_event(message.ids, 2, payload, code);
}
s32 flare_beam_hide_in_all_views(s32 beam, s32 view) {
    return 0;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(void *, f32, f32, f32);

void flare_beam_set_direction(FlareBeamEffect *flare, Vec3f *origin, f32 offset, f32 directionScale, f32 angleX,
                              f32 angleZ) {
    f32 dx, dy, dz;
    f32 matrix[4][4];

    matrix_rotate(matrix, angleX, 0.0f, angleZ);
    matrix[3][0] = origin->x;
    matrix[3][1] = origin->y;
    matrix[3][2] = origin->z;
    matrix_transform_point(matrix, 0.0f, offset, 0.0f, &flare->beam.position.x, &flare->beam.position.y,
                           &flare->beam.position.z);
    dx = (flare->beam.position.x - origin->x) * directionScale;
    dy = (flare->beam.position.y - origin->y) * directionScale;
    dz = (flare->beam.position.z - origin->z) * directionScale;
    flare->beam.unk_40.x = flare->beam.position.x + (dx * 500.0f);
    flare->beam.unk_40.y = flare->beam.position.y + (dy * 500.0f);
    flare->beam.unk_40.z = flare->beam.position.z + (dz * 500.0f);
}
void flare_beam_set_direction(FlareBeamEffect *, Vec3f *, f32, f32, f32, f32);

s32 flare_beam_update_from_object(FlareBeamEffect *flare) {
    PlacedObject *object;

    object = ((SwingAttachment *)(flare + 1))->object;
    flare_beam_set_direction(flare,
                  &((SwingAttachment *)(flare + 1))->position,
                  ((SwingAttachment *)(flare + 1))->offset,
                  ((SwingAttachment *)(flare + 1))->scale,
                  object->angleX,
                  object->angleZ);
    return 1;
}

typedef s32 (*FlareBeamVisibleCallback)(void *, s16);

s32 actor_beam_flare_visible(void *, s16);
s32 sight_beam_is_on(void *, s32);
void actor_beam_flare_free_later(u8 *);
void lightning_beam_flare_free_later(void *);
void twin_jet_glow_free_later(void *);
void flare_beam_set_16_free_later(void *);
void actor_beam_flare_free(u8 *);
void lightning_beam_flare_free(void *);
void twin_jet_glow_free(void *);
void flare_beam_set_16_free(void *);
void lightning_beam_flare_event(void *, u8 *, u8);
void flare_beam_joint_event(u8 *, u8 *, u8);
void flare_beam_first_stage_event(BeamEffect *, u8 *, u8);
void flare_beam_second_stage_event(BeamEffect *, u8 *, u8);
void flare_beam_third_stage_event(BeamEffect *, u8 *, u8);
void jet_glow_event(s32, s32, u8);
void flare_beam_switch_event(BeamEffect *, s32, u8);

/*
 * This unit's complete .data section, 0x80089F90-0x8008A07C plus end-of-object
 * padding to 0x8008A080: the visibility, release and event callback tables and one
 * message id pair.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gFlareBeamVisibleCallbacks[])(void *, s16) = {
    (FlareBeamVisibleCallback)actor_beam_flare_visible,
    (FlareBeamVisibleCallback)sight_beam_is_on,
    (FlareBeamVisibleCallback)flare_beam_hide_in_all_views,
};
FlareBeamReleaseCallback gFlareBeamFreeLaterCallbacks[] = {
    (FlareBeamReleaseCallback)flare_beam_free_later,
    (FlareBeamReleaseCallback)actor_beam_flare_free_later,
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
    (FlareBeamReleaseCallback)flare_beam_set_16_free_later,
    (FlareBeamReleaseCallback)flare_beam_free_later,
};
FlareBeamReleaseCallback gFlareBeamFreeCallbacks[] = {
    (FlareBeamReleaseCallback)flare_beam_free,
    (FlareBeamReleaseCallback)actor_beam_flare_free,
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
    (FlareBeamReleaseCallback)flare_beam_set_16_free,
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
    (FlareBeamEventCallback)lightning_beam_flare_event,
    (FlareBeamEventCallback)flare_beam_joint_event,
    (FlareBeamEventCallback)flare_beam_first_stage_event,
    (FlareBeamEventCallback)flare_beam_second_stage_event,
    (FlareBeamEventCallback)flare_beam_third_stage_event,
    (FlareBeamEventCallback)jet_glow_event,
    (FlareBeamEventCallback)jet_glow_event,
    (FlareBeamEventCallback)flare_beam_switch_event,
};
FlareBeamTypePair gFlareBeamEventTypes = { 0x1C, 0x56 };
