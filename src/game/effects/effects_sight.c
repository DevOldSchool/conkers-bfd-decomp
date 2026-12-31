#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"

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

/* The two hit types passed to actor_take_hit, selected by the beam's hitIndex.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gTripwireHitTypes[2] = { 23, 24 };

/* A second run, after the unit's first literals in the ROM: the parameters of the five sight
 * overlays that sight_create_zoom_bar builds. One colour for all, then per sight two colours, size
 * and position, and two tables with one value for each display state (the second column when
 * gViewLastIndex == 1); gSightInverseZoomRanges holds the reciprocals of the magnitudes in gSightMinZoomOffsets.
 * sight_create_side_sprites reads row 3 and sight_create_panels row 4 of the last two tables.
 */
const SightTwinColor gSightZoomFlashColor = { 255.0f, 0.0f, 0.0f, 255.0f };
const SightTwinColor gSightZoomBarColors[5] = {
    { 0.0f, 255.0f, 0.0f, 130.0f },
    { 0.0f, 255.0f, 0.0f, 130.0f },
    { 0.0f, 255.0f, 0.0f, 130.0f },
    { 255.0f, 255.0f, 0.0f, 90.0f },
    { 0.0f, 0.0f, 180.0f, 90.0f },
};
const SightTwinColor gSightZoomBackingColors[5] = {
    { 0.0f, 255.0f, 0.0f, 65.0f },
    { 0.0f, 255.0f, 0.0f, 65.0f },
    { 0.0f, 255.0f, 0.0f, 65.0f },
    { 255.0f, 0.0f, 0.0f, 65.0f },
    { 0.0f, 0.0f, 180.0f, 65.0f },
};
const f32 gSightZoomHalfWidths[5] = { 2.0f, 2.0f, 2.0f, 1.0f, 1.0f };
const f32 gSightZoomHalfHeights[5] = { 60.0f, 60.0f, 60.0f, 30.0f, 30.0f };
const f32 gSightZoomBarX[5] = { -90.0f, -90.0f, -90.0f, 37.0f, 37.0f };
const f32 gSightMinZoomOffsets[5][2] = {
    { -50.0f, -62.0f },
    { -38.0f, -46.5f },
    { -38.0f, -46.0f },
    { -25.0f, -31.0f },
    { -25.0f, -31.0f },
};
const f32 gSightInverseZoomRanges[5][2] = {
    { 0.02f, 0.016129032f },
    { 0.02631579f, 0.021505376f },
    { 0.02631579f, 0.02173913f },
    { 0.04f, 0.032258064f },
    { 0.04f, 0.032258064f },
};

void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
typedef struct TripwireState {
    f32 endS;                     // S of the two vertices at the end
    f32 startS;
    f32 endSCenter;
    f32 startSCenter;
    f32 endSAmplitude;
    f32 startSAmplitude;
    f32 endSPhase;
    f32 startSPhase;
    f32 endSSpeed;
    f32 startSSpeed;
    Zone *target;
    LightEffect *light;
    u8 unk_30[4];
    FlareBeamEffect *startFlare;  // made by tripwire_beam_create_flare
    FlareBeamEffect *endFlare;
    ModelEffect *startModels[3];
    ModelEffect *endModels[3];
    f32 modelPhase;               // switch models above 1 when the beam is on
    u8 alternateModel;            // which of models 55 and 56 is visible
    ParticleTriangle triangle0;
    ParticleTriangle triangle1;
    s16 onTime;                   // part of the period that the beam is on
    s16 offTime;
    s16 cycleTime;
    s16 period;
    u8 flags;
    Zone *owner;
    SpatialNode *area0;
    SpatialNode *area1;
    u8 hitIndex;
    f32 alphaPhase;
    f32 alphaSpeed;
} TripwireState;

typedef struct TripwireEffect {
    u8 unk_0[0x110];
    TripwireState beam;
} TripwireEffect;

TripwireEffect *tripwire_beam_create(f32 *, s16 *, f32 *, s16 *, Zone *, Zone *,
                  u8, u8, u8, u8, s16, s16, s16, u8, u8, u8,
                  u8, u8, u8, f32, f32, u8, u8, s32);

s32 zone_create_tripwire_beam(Zone *zone) {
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

    if (zone->disabled == 1) {
        return 1;
    }
    origin.x = zone->x;
    origin.y = zone->y;
    origin.z = zone->z;
    matrix_rotate(matrix, zone->pitch, zone->yaw, 0.0f);
    matrix_transform_point(matrix, 0.0f, (f32)zone->height, 0.0f,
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
    hit = collision_cast_ray(middle.x, middle.y, middle.z,
                         reverse.x, reverse.y, reverse.z, 0,
                         triangle1, &point1[0], &point1[1], &point1[2],
                         &distance1, &object1, 0, 0.0f);
    secondHit = collision_cast_ray(middle.x, middle.y, middle.z,
                       direction.x, direction.y, direction.z, 0,
                       triangle2, &point2[0], &point2[1], &point2[2],
                       &distance2, &object2, 0, 0.0f);
    if ((hit == 0) || (secondHit == 0)) {
        return 1;
    }
    tripwire_beam_create(point1, triangle1, point2, triangle2, zone, zone,
                  zone->unk_1C.w & 0xFF,
                  (zone->unk_1C.w & 0xFF00) >> 8,
                  (zone->unk_1C.w & 0xFF0000) >> 16,
                  (zone->unk_18.w & 0x01000000) >> 24,
                  zone->unk_18.w & 0xFF,
                  (zone->unk_18.w & 0xFF00) >> 8,
                  (zone->unk_18.w & 0xFF0000) >> 16,
                  (zone->unk_18.w & 0x02000000) >> 25,
                  (zone->unk_18.w & 0x04000000) >> 26,
                  !((zone->unk_18.w & 0x08000000) >> 27),
                  !((zone->unk_18.w & 0x20000000) >> 29),
                  ((zone->unk_18.w & 0x40000000) >> 30) ? 1 : 0,
                  (zone->unk_18.w & 0x10000000) >> 28,
                  (f32)(zone->unk_20 & 0xFF) * 0.024639944f,
                  (f32)((zone->unk_20 & 0xFF00) >> 8) * 0.003079993f,
                  !((zone->unk_18.w & 0x80000000) >> 31), 255, 1);
    return 1;
}


void collision_select_layer(s32);
void *spatial_tree_find_leaf(s32, s32);
f32 random_fraction(void);
void tripwire_beam_create_end_models(ModelEffect **, Vec3f *, void *, s32, s32, u8, u8, u8, s32);
void *beam_effect_create_with_vertex_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
s32 tripwire_beam_create_flare(s32, Vec3f *, Vec3f *, u8, u8, u8, s32, u8, u8, s32);
s32 tripwire_beam_update_sound(SoundSource *, s32, s32, s32, s32, s32, s16 *);

TripwireEffect *tripwire_beam_create(f32 *start, s16 *triangle0, f32 *end, s16 *triangle1,
                                     Zone *owner, Zone *target, u8 red, u8 green,
                                     u8 blue, u8 light, s16 onTime, s16 offTime, s16 cycleTime, u8 cycles, u8 startOff,
                                     u8 testVisibility, u8 createFlares, u8 hitIndex, u8 pulseAlpha,
                                     f32 alphaPhase, f32 alphaSpeed, u8 enableContact, u8 eventKey, s32 group) {
    TripwireEffect *effect;
    BeamEffectParams descriptor;
    TripwireState beam;
    s32 position[3];

    collision_select_layer(0);
    beam.area0 = spatial_tree_find_leaf((s32)start[0], (s32)start[2]);
    beam.area1 = spatial_tree_find_leaf((s32)end[0], (s32)end[2]);
    if (beam.area0 == NULL || beam.area1 == NULL) {
        return NULL;
    }
    beam.owner = owner;
    beam.flags = (cycles ? 1 : 0) | (startOff ? 0 : 2) | (testVisibility ? 4 : 0) | (pulseAlpha ? 8 : 0) |
                 (enableContact ? 0x10 : 0);
    if (!enableContact) {
        owner->disabled = 1;
    }
    beam.alphaPhase = alphaPhase;
    beam.alphaSpeed = alphaSpeed;
    beam.hitIndex = hitIndex;
    beam.triangle0 = *(ParticleTriangle *)triangle0;
    beam.triangle1 = *(ParticleTriangle *)triangle1;
    beam.onTime = onTime;
    beam.offTime = offTime;
    beam.cycleTime = cycleTime;
    beam.period = onTime + offTime;
    beam.endS = beam.endSCenter = random_fraction() * 1024.0f + -2560.0f + 2048.0f;
    beam.startS = beam.startSCenter = random_fraction() * 1024.0f + 1536.0f + 2048.0f;
    beam.endSAmplitude = random_fraction() * 768.0f + 768.0f;
    beam.startSAmplitude = random_fraction() * 768.0f + 768.0f;
    beam.endSPhase = random_fraction() * 6.2831855f;
    beam.startSPhase = random_fraction() * 6.2831855f;
    beam.endSSpeed = (random_fraction() * 80.0f + 50.0f) * 0.001f;
    beam.startSSpeed = (random_fraction() * 80.0f + 50.0f) * 0.001f;
    {
        f32 back[3];

        descriptor.unk_34.x = end[0] - start[0];
        descriptor.unk_34.y = end[1] - start[1];
        descriptor.unk_34.z = end[2] - start[2];
        back[0] = -descriptor.unk_34.x;
        back[1] = -descriptor.unk_34.y;
        back[2] = -descriptor.unk_34.z;
        tripwire_beam_create_end_models(beam.startModels, (Vec3f *)start, triangle0, (s32)back, (s32)beam.area0,
                      red < blue, testVisibility, eventKey, 0);
        tripwire_beam_create_end_models(beam.endModels, (Vec3f *)end, triangle1, (s32)&descriptor.unk_34.x,
                      (s32)beam.area1, red < blue, testVisibility, eventKey, 0);
        if (beam.startModels[0] == NULL || beam.startModels[1] == NULL || beam.startModels[2] == NULL ||
            beam.endModels[0] == NULL || beam.endModels[1] == NULL || beam.endModels[2] == NULL) {
            if (beam.startModels[0] != NULL) {
                effect_destroy(beam.startModels[0]);
            }
            if (beam.startModels[1] != NULL) {
                effect_destroy(beam.startModels[1]);
            }
            if (beam.startModels[2] != NULL) {
                effect_destroy(beam.startModels[2]);
            }
            if (beam.endModels[0] != NULL) {
                effect_destroy(beam.endModels[0]);
            }
            if (beam.endModels[1] != NULL) {
                effect_destroy(beam.endModels[1]);
            }
            if (beam.endModels[2] != NULL) {
                effect_destroy(beam.endModels[2]);
            }
            return NULL;
        }
    }
    beam.alternateModel = 0;
    beam.modelPhase = 0.0f;
    beam.target = target;
    if (light) {
        LightSettings lightDesc;

        position[0] = descriptor.unk_34.x * 0.5f + start[0];
        position[1] = descriptor.unk_34.y * 0.5f + start[1];
        position[2] = descriptor.unk_34.z * 0.5f + start[2];
        lightDesc.flags = 2;
        lightDesc.updateCallback = 2;
        lightDesc.timer = 300;
        lightDesc.callbackSet = 0;
        beam.light = light_effect_create_flicker_at(&lightDesc, position, red, green, blue, 0xFF, 0, 0, 0x10,
                                   eventKey, group);
    } else {
        beam.light = 0;
    }
    descriptor.texture = 0x59;
    descriptor.callbackSet = 6;
    descriptor.modes = 0x5A03;
    descriptor.timer = 300;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red = red;
    descriptor.green = green;
    descriptor.blue = blue;
    descriptor.colorAlpha = 0xFF;
    descriptor.width = 0.0f;
    descriptor.height = 20.0f;
    descriptor.position = *(Vec3f *)start;
    descriptor.unk_28 = *(Vec3f *)end;
    descriptor.flags = (gLevel == LEVEL_W5_BANK ? 0 : 0x02000000) | 0x6C0000 | 0x40000000;
    descriptor.alpha = 0xFF;
    descriptor.intensity = 0xFF;
    descriptor.unk_46 = 0;
    descriptor.unk_47 = 6;
    effect = beam_effect_create_with_vertex_colors(&descriptor, &gBeamDefaultColors, 0x1A, 0, 0, 0x18, 0, 0xA0,
        eventKey, group);
    if (effect != NULL) {
        TripwireState *state;

        state = &effect->beam;
        memcpy(state, &beam, sizeof(TripwireState));
        {
            Vec3f direction;
            f32 length;
            f32 inverse;
            Vec3f from0;
            Vec3f to0;
            Vec3f from1;
            Vec3f to1;

            direction = descriptor.unk_34;
            if (vector_normalize(&direction.x, &direction.x, &length, &inverse) != 0 && createFlares) {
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
                state->startFlare = (FlareBeamEffect *)tripwire_beam_create_flare((s32)effect, &from0,
                                               &to0, red, green, blue,
                                               (s32)beam.area0, testVisibility, eventKey, group);
                state->endFlare = (FlareBeamEffect *)tripwire_beam_create_flare((s32)effect, &from1,
                                               &to1, red, green, blue,
                                               (s32)beam.area1, testVisibility, eventKey, group);
            } else {
                state->startFlare = NULL;
                state->endFlare = NULL;
            }
        }
        if (state->light != 0) {
            sound_start_dynamic(0x4D0, position[0], position[1], position[2], 0x1F40, 0xFA, 0x64,
                          tripwire_beam_update_sound, (s32)state, 0, 8, random_u32() & 0xFF);
        }
    }
    return effect;
}
void *memcpy(void *, const void *, u32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
Vec3f *camera_get_position(s32);
void segment_closest_point(void *, void *, void *, void *, f32 *);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct TripwireVertex {
    s16 x, y, z, flag;
    s16 s, t;
    u8 color[4];
} TripwireVertex;

void *tripwire_beam_build_vertices(BeamEffect *effect, s16 view) {
    TripwireVertex *vertices;
    void *result;
    Vec3f *camera;
    Vec3f delta;
    Vec3f point;
    f32 nx, ny, nz;
    f32 dx, dy, dz;
    f32 lengthSquared;
    f32 scale;
    u8 fresh;
    TripwireState *state;

    state = (TripwireState *)(effect + 1);
    if (!(state->flags & 2)) {
        return NULL;
    }
    if (state->flags & 4) {
        if (!(state->area0->flags & (1 << view)) && !(state->area1->flags & (1 << view))) {
            return NULL;
        }
    }
    double_buffer_get(effect->vertexBuffers, view, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(effect->vertexBuffers[view], effect->templateVertices, 0x40);
            memcpy((TripwireVertex *)effect->vertexBuffers[view] + 4, effect->templateVertices, 0x40);
        }
    } else {
        return NULL;
    }
    camera = camera_get_position(view);
    delta.x = effect->unk_40.x - effect->position.x;
    delta.y = effect->unk_40.y - effect->position.y;
    delta.z = effect->unk_40.z - effect->position.z;
    segment_closest_point(&effect->position, &delta, camera, &point, NULL);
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
        scale = effect->height / sqrtf(lengthSquared);
        nx *= scale;
        ny *= scale;
        nz *= scale;
    }
    vertices->x = (s32)(effect->unk_40.x - nx);
    vertices->y = (s32)(effect->unk_40.y - ny);
    vertices->z = (s32)(effect->unk_40.z - nz);
    vertices->s = (s32)state->endS;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(effect->position.x - nx);
    vertices->y = (s32)(effect->position.y - ny);
    vertices->z = (s32)(effect->position.z - nz);
    vertices->s = (s32)state->startS;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(effect->position.x + nx);
    vertices->y = (s32)(effect->position.y + ny);
    vertices->z = (s32)(effect->position.z + nz);
    vertices->s = (s32)state->startS;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(effect->unk_40.x + nx);
    vertices->y = (s32)(effect->unk_40.y + ny);
    vertices->z = (s32)(effect->unk_40.z + nz);
    vertices->s = (s32)state->endS;
    vertices->flag = 0;
    return result;
}
f32 math_sin(f32);
f32 math_wrap_two_pi(f32);

s32 tripwire_beam_update(BeamEffect *effect) {
    TripwireState *state = (TripwireState *)(effect + 1);
    s16 period;
    LightEffect *light;
    Zone *zone;
    ModelEffect *startFirst;
    ModelEffect *startSecond;
    ModelEffect *endFirst;
    ModelEffect *endSecond;

    if (state->flags & 1) {
        period = state->period;
        state->cycleTime += gFrameTicks;
        while (state->cycleTime >= period) {
            state->cycleTime -= period;
        }
        if (state->cycleTime < state->onTime) {
            state->flags |= 2;
        } else {
            state->flags &= 0xFFFD;
        }
    }
    if (state->flags & 2) {
        state->endSPhase += state->endSSpeed * gFrameTimeStep;
        state->startSPhase += state->startSSpeed * gFrameTimeStep;
        state->endSPhase = math_wrap_two_pi(state->endSPhase);
        state->startSPhase = math_wrap_two_pi(state->startSPhase);
        state->endS = math_sin(state->endSPhase) * state->endSAmplitude + state->endSCenter;
        state->startS = math_sin(state->startSPhase) * state->startSAmplitude + state->startSCenter;
        light = state->light;
        if (light != NULL) {
            light->light->disabled = 0;
        }
        zone = state->owner;
        if (zone != NULL && (state->flags & 0x10)) {
            zone->disabled = 0;
        }
    } else {
        light = state->light;
        if (light != NULL) {
            light->light->disabled = 1;
        }
        zone = state->owner;
        if (zone != NULL) {
            zone->disabled = 1;
        }
    }
    state->modelPhase += 0.080000006f * gFrameTimeStep;
    while (state->modelPhase > 1.0f) {
        if (state->flags & 2) {
            state->alternateModel ^= 1;
        }
        state->modelPhase -= 1.0f;
    }
    if (state->alternateModel != 0) {
        startFirst = state->startModels[1];
        startFirst->flags &= 0xFFFDFFFF;
        startSecond = state->startModels[2];
        startSecond->flags |= 0x20000;
        endFirst = state->endModels[1];
        endFirst->flags &= 0xFFFDFFFF;
        endSecond = state->endModels[2];
        endSecond->flags |= 0x20000;
    } else {
        startFirst = state->startModels[1];
        startFirst->flags |= 0x20000;
        startSecond = state->startModels[2];
        startSecond->flags &= 0xFFFDFFFF;
        endFirst = state->endModels[1];
        endFirst->flags |= 0x20000;
        endSecond = state->endModels[2];
        endSecond->flags &= 0xFFFDFFFF;
    }
    if (state->flags & 8) {
        effect->alpha = (u32)(math_sin(state->alphaPhase) * 112.5f + 142.5f);
        state->alphaPhase = math_wrap_two_pi(state->alphaPhase + state->alphaSpeed * gFrameTimeStep);
    }
    return 1;
}
void beam_effect_send_event();

void tripwire_beams_check_actor(void *actor, s32 target) {
    struct {
        void *owner;
        s32 value;
    } message;

    if (actor != 0) {
        message.owner = actor;
        message.value = target;
        beam_effect_send_event(&message.owner, 0x20, actor);
    }
}
s32 tripwire_beam_hits_actor(Actor *, BeamEffect *);
void tripwire_beam_explode(Actor *, BeamEffect *);

void tripwire_beam_event(BeamEffect *effect, EffectEvent *event, u8 code) {
    TripwireState *state = (TripwireState *)(effect + 1);

    switch (code) {
    case 0x20:
        if ((state->flags & 0x10) && event->unk_04.object == state->target &&
            tripwire_beam_hits_actor(event->subject.actor, effect) != 0) {
            tripwire_beam_explode(event->subject.actor, effect);
        }
        break;
    case 0x3A:
        if (event->subject.object == state->target) {
            switch (event->unk_04.key) {
            case 0:
                state->flags |= 2;
                break;
            case 1:
                state->flags &= 0xFFFD;
                break;
            case 2:
                tripwire_beam_explode(0, effect);
                break;
            }
        }
        break;
    }
}
s32 tripwire_beam_update_sound(SoundSource *sound, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s16 *arg6) {
    TripwireState *owner;

    owner = sound->owner;
    if (!(owner->flags & 2)) {
        *arg6 = 0;
    }
    return 0;
}
void actor_get_size(void *, s16 *, s16 *, s16 *);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
s32 ray_intersect_sphere_within(void *, void *, Vec3f *, f32, f32, Vec3f *, Vec3f *, f32 *, f32 *);

s32 tripwire_beam_hits_actor(Actor *actor, BeamEffect *effect) {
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
        radius = actor->xz_scale * (f32)gModelDescriptors[actor->id]->collisionRadius;
    } else {
        radius = 50.0f;
    }
    actor_get_size(actor, &height, &width, &depth);
    sample = height;
    if (sample == 0.0f) {
        return 0;
    }
    half = sample * 0.5f;
    ratio = radius / half;
    start.x = actor->x_position;
    start.y = actor->y_position + half;
    start.z = actor->z_position;
    clipped.x = effect->position.x;
    clipped.y = ((effect->position.y - start.y) * ratio) + start.y;
    clipped.z = effect->position.z;
    endX = effect->unk_40.x;
    endY = ((effect->unk_40.y - start.y) * ratio) + start.y;
    endZ = effect->unk_40.z;
    direction.x = endX - clipped.x;
    direction.y = endY - clipped.y;
    direction.z = endZ - clipped.z;
    {
        f32 inverse;

        if (vector_normalize(&direction.x, &direction.x, &length, &inverse) == 0) {
            return 0;
        }
    }
    if (ray_intersect_sphere_within(&clipped, &direction, &start, radius, length,
                      &nearHit, &farHit, &nearT, &farT) != 0) {
        return 1;
    }
    return 0;
}
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *scorch_mark_create(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);
f32 random_fraction(void);
void *camera_shake_effect_create(u8, u8, void *, u8, s32);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);
s32 actor_take_hit(void *, s32, u16, s32);
void particle_streams_emit_from_triangle(ParticleSurfaceEmitter *, u8, s32);
s32 sound_callback_play_delayed_runtime(void *, s32, s32 *, u8 *, s16 *, s32 *, u16 *);

void tripwire_beam_explode(Actor *actor, BeamEffect *effect) {
    TripwireState *state = (TripwireState *)(effect + 1);
    ParticleSurfaceEmitter burst;
    s32 position[3];
    LightSettings light;
    RumbleEffectParams event;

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
    burst.config.position = effect->position;
    burst.axis = effect->unk_4C;
    burst.triangle = state->triangle0;
    particle_streams_emit_from_triangle(&burst, effect->eventKey, effect->link.group);
    burst.config.position = effect->unk_40;
    burst.axis.x = -effect->unk_4C.x;
    burst.axis.y = -effect->unk_4C.y;
    burst.axis.z = -effect->unk_4C.z;
    burst.triangle = state->triangle1;
    particle_streams_emit_from_triangle(&burst, effect->eventKey, effect->link.group);
    position[0] = effect->position.x;
    position[1] = effect->position.y;
    position[2] = effect->position.z;
    light.flags = 3;
    light.updateCallback = -1;
    light.timer = (random_u32() % 9) + 0x11;
    light.callbackSet = 0;
    light_effect_create(&light, position, (random_u32() % 9) + 5, 0xFF, 0x59, 0, 0xFF, 0, 0,
                  effect->eventKey, effect->link.group);
    position[0] = effect->unk_40.x;
    position[1] = effect->unk_40.y;
    position[2] = effect->unk_40.z;
    light_effect_create(&light, position, (random_u32() % 9) + 5, 0xFF, 0x59, 0, 0xFF, 0, 0,
                  effect->eventKey, effect->link.group);
    scorch_mark_create((random_fraction() * 101.0f) + 55.0f, ((random_u32() % 66) + 0xBE) & 0xFF,
                  (s32)&state->triangle0, (s32)&effect->position, -1, 1, 1, 0, 0, 0, effect->eventKey, 0);
    scorch_mark_create((random_fraction() * 101.0f) + 55.0f, ((random_u32() % 66) + 0xBE) & 0xFF,
                  (s32)&state->triangle1, (s32)&effect->unk_40, -1, 1, 1, 0, 0, 0, effect->eventKey, 0);
    if (actor != NULL) {
        camera_shake_effect_create(2, actor->camera->viewIndex, NULL, effect->eventKey,
                      effect->link.group);
        event.flags = 1;
        event.timer = 0x28;
        event.viewMask = 1;
        event.strength = 8;
        event.updateCallback = -1;
        rumble_effect_create(&event, 0, 0xFF, 0);
    }
    if (actor != NULL) {
        actor_take_hit(actor, gTripwireHitTypes[state->hitIndex], 0, -1);
    }
    sound_play(0x2F5, 0x7FFF, (s16)(random_u32() % 500), 0, 0, effect->position.x,
                  effect->position.y, effect->position.z, 0x7D0, 0x898);
    sound_start_dynamic(0x2F6, effect->unk_40.x, effect->unk_40.y, effect->unk_40.z,
                  0x7FFF, 0x898, 0x7D0, sound_callback_play_delayed_runtime, 5, 0, 0, random_u32() % 500);
    effect_destroy(effect);
}
void *memcpy(void *, const void *, u32);
s32 flare_beam_effect_create();


typedef struct TripwireFlareParams {
    f32 values[9];
    u8 unk_24[0x24];
    f32 multiplier;
    u8 unk_4C[8];
    u8 states[5];
} TripwireFlareParams;

s32 tripwire_beam_create_flare(s32 beam, Vec3f *start, Vec3f *end,
                               u8 red, u8 green, u8 blue, s32 visibility, u8 testVisibility,
                               u8 eventKey, s32 group) {
    s32 result;
    TripwireFlareParams parameters;
    BeamEffectParams descriptor;
    s32 owner;

    descriptor.position = *start;
    descriptor.unk_28 = *end;
    owner = beam;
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
    descriptor.timer = 0x12C;
    descriptor.frame = 0;
    descriptor.frameSpeed = 0;
    descriptor.red = red;
    descriptor.green = green;
    descriptor.blue = blue;
    descriptor.colorAlpha = 0xFF;
    descriptor.width = 0.0f;
    descriptor.height = 0.0f;
    descriptor.unk_34.x = 1.0f;
    descriptor.unk_34.y = 1.0f;
    descriptor.unk_34.z = 1.0f;
    descriptor.flags = (testVisibility ? 0x01000000 : 0) | 0x024D2006 | 0x40000000;
    descriptor.intensity = 0xFF;
    descriptor.alpha = 0xFF;
    descriptor.unk_46 = 0;
    descriptor.unk_47 = 6;
    descriptor.callbackSet = 3;
    parameters.states[0] = 0;
    parameters.states[1] = 0;
    parameters.states[2] = 0;
    parameters.states[3] = 0;
    parameters.multiplier = 1.0f;
    parameters.states[4] = 0;
    descriptor.visibility = (s16 *)visibility;
    parameters.values[8] = 0.000001f;
    result = flare_beam_effect_create(&parameters, 100, &descriptor, 0, 0, 0, 0, 1, eventKey, group);
    if (result != 0) {
        memcpy((void *)(result + 0x170), &owner, 4);
    }
    return result;
}
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
s32 triangle_get_normal(void *, void *, void *, void *);
void vector_to_yaw_pitch(void *, f32 *, f32 *);

typedef struct TripwireTextureBinding {
    s16 texture;
    s8 segment;
    u8 unk_3;
    s32 minUsers;
} TripwireTextureBinding;

typedef struct TripwireTextureList {
    s8 count;
    u8 unk_1[3];
    TripwireTextureBinding entries[2];
} TripwireTextureList;

void tripwire_beam_create_end_models(ModelEffect **models, Vec3f *position,
                                     void *triangle, s32 arg3, s32 visibility, u8 blueDominant, u8 testVisibility,
                                         u8 eventKey, s32 group) {
    Vec3f vector0, vector1, vector2;
    ModelEffectParams descriptor;
    ModelEffect *result;
    TripwireTextureList bindings;
    s32 i;

    if (triangle_get_normal(triangle, &vector0, &vector1, &vector2) != 0) {
        vector_to_yaw_pitch(&vector2, &descriptor.rotation.y, &descriptor.rotation.x);
        descriptor.groundOffset = 1.0f;
        descriptor.bounce = 1.0f;
        descriptor.scale.x = 1.0f;
        descriptor.scale.y = 1.0f;
        descriptor.scale.z = 1.0f;
        descriptor.yScale = 0.4f;
        descriptor.rotation.x += 90.0f;
        descriptor.xzScale = 0.4f;
        descriptor.rotation.z = 0.0f;
        descriptor.position = *position;
        descriptor.velocity.x = 0.0f;
        descriptor.velocity.y = 0.0f;
        descriptor.velocity.z = 0.0f;
        descriptor.rotationSpeed.x = 0.0f;
        descriptor.rotationSpeed.y = 0.0f;
        descriptor.rotationSpeed.z = 0.0f;
        descriptor.gravity = 0.0f;
        descriptor.flags = (testVisibility ? 0x400 : 0) | 0x800 | 0x100 | 0x10000 | 0x4000 | 0x40000 | 0x80000;
        descriptor.timer = 0x12C;
        descriptor.modelIndex = 0x36;
        descriptor.callbackSet = 0;
        descriptor.visibility = (s16 *)visibility;
        descriptor.alpha = 0xFF;
        descriptor.updateCallback = 0;
        descriptor.updateCallback2 = 0;
        descriptor.groundCallback = 0;
        descriptor.secondListCallback = 0;
        descriptor.wallCallback = 0;
        descriptor.expiredCallback = 0;
        descriptor.impactCallback = 0;
        descriptor.matrixCallback = 2;
        descriptor.lightMode = 0;
        descriptor.actor = 0;
        descriptor.actorKey = 0;
        descriptor.fadeTime = 1;
        descriptor.fadeRate = 0xFF;
        descriptor.drawCallback = -1;
        result = model_effect_create(&descriptor, 3, 0xFF, 0, eventKey, group);
        models[0] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                model_effect_build_matrix((s32)models[0]->matrices[i], (struct ModelEffectState *)models[0]);
            }
        }
        descriptor.drawCallback = 2;
        bindings.count = 2;
        bindings.entries[0].segment = 4;
        bindings.entries[1].segment = 6;
        bindings.entries[0].minUsers = 0x3E;
        bindings.entries[1].minUsers = 0x3E;
        if (blueDominant) {
            bindings.entries[0].texture = 0x87;
            bindings.entries[1].texture = 0x88;
        } else {
            bindings.entries[0].texture = 0x8B;
            bindings.entries[1].texture = 0x8C;
        }
        descriptor.modelIndex = 0x37;
        descriptor.matrixCallback = 0;
        result = model_effect_create(&descriptor, 3, 0xFF, 0x14, eventKey, group);
        models[1] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                model_effect_build_matrix((s32)models[1]->matrices[i], (struct ModelEffectState *)models[1]);
            }
            memcpy(models[1] + 1, &bindings, 0x14);
        }
        descriptor.modelIndex = 0x38;
        if (blueDominant) {
            bindings.entries[0].texture = 0x89;
            bindings.entries[1].texture = 0x8A;
        } else {
            bindings.entries[0].texture = 0x8D;
            bindings.entries[1].texture = 0x8E;
        }
        result = model_effect_create(&descriptor, 3, 0xFF, 0x14, eventKey, group);
        models[2] = result;
        if (result != 0) {
            for (i = 0; i < 2; i++) {
                model_effect_build_matrix((s32)models[2]->matrices[i], (struct ModelEffectState *)models[2]);
            }
            memcpy(models[2] + 1, &bindings, 0x14);
        }
    }
}
void sound_stop_dynamic(void *, void *, s32);

void tripwire_beam_free_later(BeamEffect *effect) {
    TripwireState *state = (TripwireState *)(effect + 1);

    if (state->light != NULL) {
        effect_destroy(state->light);
        sound_stop_dynamic((void *)tripwire_beam_update_sound, state, 0);
    }
    if (state->startFlare != NULL) {
        effect_destroy(state->startFlare);
    }
    if (state->endFlare != NULL) {
        effect_destroy(state->endFlare);
    }
    if (state->startModels[0] != NULL) {
        effect_destroy(state->startModels[0]);
    }
    if (state->startModels[1] != NULL) {
        effect_destroy(state->startModels[1]);
    }
    if (state->startModels[2] != NULL) {
        effect_destroy(state->startModels[2]);
    }
    if (state->endModels[0] != NULL) {
        effect_destroy(state->endModels[0]);
    }
    if (state->endModels[1] != NULL) {
        effect_destroy(state->endModels[1]);
    }
    if (state->endModels[2] != NULL) {
        effect_destroy(state->endModels[2]);
    }
    beam_effect_free_later(effect);
}

void tripwire_beam_free(BeamEffect *effect) {
    TripwireState *state = (TripwireState *)(effect + 1);

    if (state->light != NULL) {
        effect_destroy(state->light);
        sound_stop_dynamic((void *)tripwire_beam_update_sound, state, 0);
    }
    if (state->startFlare != NULL) {
        effect_destroy(state->startFlare);
    }
    if (state->endFlare != NULL) {
        effect_destroy(state->endFlare);
    }
    if (state->startModels[0] != NULL) {
        effect_destroy(state->startModels[0]);
    }
    if (state->startModels[1] != NULL) {
        effect_destroy(state->startModels[1]);
    }
    if (state->startModels[2] != NULL) {
        effect_destroy(state->startModels[2]);
    }
    if (state->endModels[0] != NULL) {
        effect_destroy(state->endModels[0]);
    }
    if (state->endModels[1] != NULL) {
        effect_destroy(state->endModels[1]);
    }
    if (state->endModels[2] != NULL) {
        effect_destroy(state->endModels[2]);
    }
    beam_effect_free(effect);
}
s32 sight_beam_is_on(FlareBeamEffect *flare, s32 arg1) {
    TripwireState *state;

    state = &(*(TripwireEffect **)(flare + 1))->beam;
    if (state->flags & 2) {
        return 1;
    }
    return 0;
}
void tripwire_beam_send_command(s32 command, void *zone) {
    struct {
        void *target;
        s8 command;
    } event;

    event.target = zone;
    event.command = (s8)command;
    beam_effect_send_event(&event.target, 0x3A, zone);
}

typedef struct EffectsSightTransform {
    u8 bytes[0x24];
} EffectsSightTransform;

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *scorch_mark_create(f32, s32, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);
f32 random_fraction(void);
s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(EffectsSightTransform *, Actor *);
void smoke_column_create(void *, s16, u8, s32);
void actor_burst_into_parts(void *, u8, u8, u8, u8, u8, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);
void explosion_sparks_create(void *, u8, s32);

void actor_create_explosion(Actor *arg0, u8 arg1, s32 group) {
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
        collision_get_actor_ground(&collision.transform, arg0);
        if (collision_find_ground(&query.x, 0, origin.y - 200.0f, &collision.transform) != 0 &&
            (collision.transform.bytes[0x1C] & 1)) {
            impact.x = query.x;
            hit = 1;
            impact.y = collision.values[0];
            impact.z = query.z;
            scorch_mark_create(random_fraction() * 125.0f + 204.0f,
                (random_u32() % 101U + 0x9B) & 0xFF,
                (s32)&collision.values[1], (s32)&impact,
                random_u32() % 302U + 0x1F4, 0, 1, 0, 0, 0, arg1, 0);
        }
    }
    explosion_rumble_create(&origin, 506.0f, 1013.0f, 0.000987166888f, 0xF, 0x14, arg1, group);
    explosion_shake_views(&origin, 506.0f, 1013.0f, 0.000987166888f, 5, arg1, group);
    explosion_sparks_create(&origin, arg1, group);
    explosion_light_create(&origin.x, arg1, group);
    smoke_column_create(hit ? &impact.x : &origin.x, (s16)(random_u32() % 62U + 0x78), arg1, group);
    model_effect_create_expanding(&origin, 2.0f * random_fraction() + 8.0f, 2.4641099f,
        (f32)(random_u32() % 56U + 0xC8), 0.0f, arg1, group);
    if (!airborne) {
        actor_burst_into_parts(arg0, 0, 0, 1, 0, 0, arg1, group);
    }
    sound_play(0x60D, 0x7D00, 0, 0, 0, (s32)origin.x,
        (s32)origin.y, (s32)origin.z, 0x1F4, 0x3E8);
    if (airborne) {
        actor_create_water_splash(arg0, arg1, group);
    }
}


void collision_get_actor_ground(EffectsSightTransform *, Actor *);
void surface_splash_create(Vec3f *, EffectsSightTransform *, s32, s32, s32);

void actor_create_water_splash(Actor *arg0, u8 arg1, s32 group) {
    Vec3f position;
    EffectsSightTransform transform;

    position.x = arg0->x_position;
    position.y = arg0->groundY + 2.0f;
    position.z = arg0->z_position;
    collision_get_actor_ground(&transform, arg0);
    surface_splash_create(&position, &transform, 2, arg1, group);
}
s32 light_effect_joint_test_neutral_expression(LightEffect *effect) {
    Actor *actor = ((LightOwner *)(effect + 1))->actor;

    if (actor->expression == 0) {
        effect->light->disabled = 0;
    } else {
        effect->light->disabled = 1;
    }
    return 1;
}
s32 flare_beam_test_neutral_expression(FlareBeamEffect *flare, s8 *visible) {
    s32 success;
    s32 show;
    Actor *target;

    success = 1;
    show = 1;
    target = ((JointFlareAttachment *)(flare + 1))->target;
    if (target->expression == 0) {
        *visible = show;
    } else {
        flare->beam.flags = flare->beam.flags & ~2;
        *visible = 0;
    }
    return success;
}
void sight_create_corners_5d(Camera *, u8);
void sight_create_corners_65(Camera *, u8);
void sight_create_framebuffer_effect(Camera *);
void sight_create_single_sprite(Camera *, u8, u8, u8);
void sight_create_full(Camera *, u8, s8, u8, s32);
void sight_create_dot(Camera *, u8);
void sight_create_zoom_bar(Camera *, u8, u8, s8, u8);
void sight_create_side_sprites(Camera *, u8, u8, s8, u8);
void sight_create_angle_scales(Camera *, u8, u8, u8, u8, u8);
void sight_create_crosshair(Camera *, u8, u8, u8, u8, u8);
void sight_remove(void *);

void sight_create_for_action(Camera *camera, s32 action) {
    s32 index;
    s32 kind;

    sight_remove(camera);
    index = camera->actor->parentIndexPlusOne;
    if (index != 0) {
        kind = gActors[index - 1].id;
        if (kind == 0x23 || kind == 0x8A) {
            action = 0x1B;
        }
    }
    switch (action) {
    case 0x23:
        sight_create_zoom_bar(camera, 1, 1, -1, 0xFF);
        sight_create_corners_5d(camera, 0);
        break;
    case 0x1F:
    case 0x29:
        sight_create_zoom_bar(camera, 2, 1, -1, 0xFF);
        sight_create_corners_65(camera, 0);
        break;
    case 0xC:
    case 0x16:
        sight_create_corners_65(camera, 0);
        sight_create_framebuffer_effect(camera);
        break;
    case 0x1B:
        if (gLevel == LEVEL_W1_BEE_CAVERN) {
            sight_create_full(camera, 1, -1, 0xFF, 1);
            break;
        }
        if (gViewLastIndex == 0) {
            sight_create_angle_scales(camera, 0xFF, 0, 0, 1, 0xFF);
            sight_create_crosshair(camera, 0xFF, 0, 0, 1, 0xFF);
        } else {
            sight_create_single_sprite(camera, 0xFF, 0, 0);
        }
        sight_create_zoom_bar(camera, 3, 1, -1, 0xFF);
        sight_create_side_sprites(camera, 1, 1, -1, 0xFF);
        break;
    case 0x24:
        sight_create_zoom_bar(camera, 0, 1, -1, 0xFF);
        sight_create_corners_5d(camera, 0);
        break;
    case 0x12:
    case 0x18:
    case 0x38:
    case 0x3B:
        break;
    case 9:
    default:
        sight_create_dot(camera, 0);
        break;
    }
}
void view_drops_create(s32, u8, s32);
void sight_create_panels(Camera *, u8, s8, u8);

void sight_create_full(Camera *camera, u8 hideInCutscene, s8 track, u8 eventKey, s32 group) {
    sight_create_zoom_bar(camera, 4, hideInCutscene, track, eventKey);
    sight_create_angle_scales(camera, 0, 0x32, 0xFF, hideInCutscene, eventKey);
    sight_create_crosshair(camera, 0, 0x32, 0xFF, hideInCutscene, eventKey);
    sight_create_panels(camera, hideInCutscene, track, eventKey);
    view_drops_create((s32)camera, eventKey, group);
    sight_create_side_sprites(camera, 2, hideInCutscene, track, eventKey);
    if (gLevel == LEVEL_W1_BEE_CAVERN) {
        gStoryRadarEnabled = 1;
    }
}
void color_framebuffer_send_event(void *, u8);
void screen_effect_send_event();

void sight_remove(void *camera) {
    void *owner;

    owner = camera;
    color_framebuffer_send_event((void *)(s32)&owner, 0x21);
    screen_effect_send_event((void *)(s32)&owner, 0x21);
    framebuffer_pulse_send_event((void *)(s32)&owner, 0x21);
    timed_effect_send_event((void *)(s32)&owner, 0x21);
    gStoryRadarEnabled = 0;
}

typedef struct SightTwinPayload {
    Camera *owner;
    f32 currentAlpha;
    f32 targetAlpha;
    u8 flags;
    u8 selector;
    u8 unk_E[0xA];
    f32 minZoom;
    f32 maxZoom;
    f32 inverseRange;
    f32 baseAngle;
    f32 lastZoom;
    SightTwinColor flashColor;
    SightTwinColor barColor;
    f32 heightRange;
    f32 flashTime;           // time left of the change from flashColor to barColor, sight_update_zoom_bar
    s8 track;
    u8 unk_55[3];
} SightTwinPayload;

void sight_create_zoom_bar(Camera *camera, u8 style, u8 hideInCutscene, s8 track, u8 eventKey) {
    ScreenEffectParams spawn;
    ScreenEffect *object;
    SightTwinPayload payload;
    s32 flags;

    payload.flashColor = gSightZoomFlashColor;
    payload.barColor = gSightZoomBarColors[style];
    payload.heightRange = gSightZoomHalfHeights[style] - 1.0f;
    payload.currentAlpha = 0.0f;
    payload.selector = 0;
    payload.targetAlpha = 130.0f;
    payload.owner = camera;
    flags = track == -1 ? 0 : 4;
    payload.flags = flags;
    spawn.timer = 300;
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.eventCallback = 7;
    spawn.prim[0] = 0xFF;
    spawn.prim[1] = 0xFF;
    spawn.prim[2] = 0xFF;
    spawn.prim[3] = 0xFF;
    spawn.intensity = 0xFF;
    payload.track = track;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 0xA;
    spawn.view = camera->viewIndex;
    spawn.x = gSightZoomBarX[style];
    spawn.halfWidth = gSightZoomHalfWidths[style];
    spawn.y = 0.0f;
    spawn.halfHeight = gSightZoomHalfHeights[style];
    spawn.texture = 0xFF;
    // RULE-EXCEPTION: reuse, flags holds the payload flags then the spawn flag bit, both selects build in $t0 (0x151CA02C/0x151CA030, 0x151CA0FC/0x151CA100); a separate bits local grows the frame 0xF8 -> 0x100 and scores 983 (935 with the spawn select inline plus an unused s32), reusing hideInCutscene scores 280; no local with a value-neutral (u32) or (s32) cast on the first select also scores 0 (interchangeable cast spellings), without the cast 1980
    flags = hideInCutscene ? 0x40 : 0;
    spawn.flags = flags | 0x10 | (1 << (camera->viewIndex + 0xB));
    spawn.renderMode = 8;
    spawn.combineMode = 0x54;
    payload.lastZoom = 99999.0f;
    payload.minZoom = gSightMinZoomOffsets[style][gViewLastIndex == 1];
    payload.inverseRange = gSightInverseZoomRanges[style][gViewLastIndex == 1];
    payload.maxZoom = 0.0f;
    payload.selector = 3;
    spawn.env[0] = gSightZoomBarColors[style].r;
    spawn.env[1] = gSightZoomBarColors[style].g;
    spawn.env[2] = gSightZoomBarColors[style].b;
    spawn.env[3] = gSightZoomBarColors[style].a;
    object = screen_effect_create(&spawn, 8, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    payload.selector = 0;
    spawn.halfWidth = gSightZoomHalfWidths[style] + 2.0f;
    spawn.halfHeight = gSightZoomHalfHeights[style] + 2.0f;
    spawn.env[0] = gSightZoomBackingColors[style].r;
    spawn.env[1] = gSightZoomBackingColors[style].g;
    spawn.env[2] = gSightZoomBackingColors[style].b;
    spawn.env[3] = gSightZoomBackingColors[style].a;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 0);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
}
/* Selects the sight corner sprite held in flag bits 1-2. */
// RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CC9DC (lbu $t7,0xF7($sp)); plain &= ~6 for corner 0 scores 390, ^=/+= macros score 1478/1893
#define SIGHT_SET_CORNER(flags, corner) ((flags) &= ~6, (flags) |= (corner) << 1)

void sight_create_corners_5d(Camera *camera, u8 updateAlpha) {
    ScreenEffectParams spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.selector = 0;
    payload.flags = 0;
    spawn.halfHeight = 25.0f;
    spawn.halfWidth = 25.0f;
    payload.owner = camera;
    payload.currentAlpha = 0.0f;
    payload.targetAlpha = 130.0f;
    if (gViewLastIndex > 0) {
        spawn.texture = 0x73;
    } else {
        spawn.texture = 0x5D;
    }
    spawn.timer = 300;
    spawn.flags = (1 << (camera->viewIndex + 11)) | 0x50;
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.eventCallback = 7;
    spawn.env[0] = 0;
    spawn.env[1] = 255;
    spawn.env[2] = 0;
    spawn.env[3] = 130;
    spawn.prim[0] = 255;
    spawn.prim[1] = 255;
    spawn.prim[2] = 255;
    spawn.prim[3] = 255;
    spawn.intensity = 255;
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
    object = screen_effect_create(&spawn, updateAlpha ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = screen_effect_create(&spawn, updateAlpha ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    // RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CA8C8 (andi $t7,$v0,0xFFF9); plain &= ~6 for corner 0 scores 210, ^=/+= corner updates score 600/835
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = screen_effect_create(&spawn, updateAlpha ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = screen_effect_create(&spawn, updateAlpha ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    {
        // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x40 that no instruction touches; without this local (object reused in the loop) the frame is 0xF0 not 0xF8 (score 608); an unused declaration or a 0x5C payload also score 0, the named ring result is kept as the most natural form
        ScreenEffect *ring;
        s32 i;

        spawn.x = 0.0f;
        spawn.y = 0.0f;
        spawn.halfHeight = 3.0f;
        spawn.halfWidth = 3.0f;
        spawn.texture = 0x99;
        spawn.flags = (1 << (camera->viewIndex + 11)) | 0x50;
        spawn.renderMode = 8;
        spawn.combineMode = 0x44;
        payload.lastZoom = 99999.0f;
        if (gViewLastIndex == 1) {
            payload.minZoom = -62.0f;
        } else {
            payload.minZoom = -50.0f;
        }
        payload.maxZoom = 0.0f;
        if (gViewLastIndex == 1) {
            payload.inverseRange = 0.016129032f;
        } else {
            payload.inverseRange = 0.02f;
        }
        // RULE-EXCEPTION: loop form, i = 0 comes before the angle store (0x151CAA50 or $s0,$zero,$zero ahead of swc1 0x68); payload.baseAngle = 0.0f as its own statement before the for scores 65
        for (i = 0, payload.baseAngle = 0.0f; i < 12; i++) {
            ring = screen_effect_create(&spawn, 7, 0, 0, 0x58, 0xFF, 1);
            if (ring != NULL) {
                memcpy(ring + 1, &payload, 0x58);
            }
            payload.baseAngle += 0.5235988f;
        }
    }
}

void sight_event(ScreenEffect *sprite, EffectEvent *event, u8 code) {
    void (*callback)(ScreenEffect *, EffectEvent *, u8);

    if (code == 0x21) {
        // RULE-EXCEPTION: block, the reference ends this arm with its own branch and a second `lbu` of selector (0x40 and 0x44 into
        // the function); without this block's local that branch goes (score 265)
        SightTwinPayload *payload = (SightTwinPayload *)(sprite + 1);

        if (event->subject.object == payload->owner) {
            effect_destroy(sprite);
        }
    } else if (code == 0) {
        Actor *actor = event->subject.actor;

        if (actor->camera == ((SightTwinPayload *)(sprite + 1))->owner) {
            effect_destroy(sprite);
        }
    }
    callback = gSightEventCallbacks[((SightTwinPayload *)(sprite + 1))->selector];
    if (callback != NULL) {
        callback(sprite, event, code);
    }
}
void *memcpy(void *, const void *, u32);

void sight_create_dot(Camera *camera, u8 updateAlpha) {
    ScreenEffectParams spawn;
    struct {
        Camera *owner;
        f32 currentAlpha;
        f32 targetAlpha;
        u8 flagsAndSelector[2];
        u8 unk_E[0x4E];
    } payload;
    f32 multiplier;
    s32 mode;
    ScreenEffect *object;

    payload.owner = camera;
    payload.currentAlpha = 0.0f;
    payload.flagsAndSelector[1] = 0;
    payload.flagsAndSelector[0] = 0;
    payload.targetAlpha = 130.0f;
    if (gViewLastIndex > 0) {
        multiplier = 2.0f;
    } else {
        multiplier = 1.0f;
    }
    spawn.texture = 100;
    spawn.timer = 300;
    spawn.halfHeight = multiplier * 12.0f;
    spawn.halfWidth = spawn.halfHeight;
    spawn.flags = (1 << (camera->viewIndex + 11)) | 0x50;
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.eventCallback = 7;
    spawn.env[0] = 255;
    spawn.env[1] = 200;
    spawn.env[3] = 130;
    spawn.prim[0] = 255;
    spawn.prim[1] = 255;
    spawn.env[2] = 0;
    spawn.prim[2] = 255;
    spawn.prim[3] = 255;
    spawn.intensity = 255;
    spawn.renderFlags = 0;
    spawn.geometrySet = 0x200004;
    spawn.geometryClear = 0x1F0601;
    spawn.renderMode = 8;
    spawn.combineMode = 0x44;
    spawn.renderFlags2 = 0x80;
    spawn.renderFlags3 = 0x20;
    spawn.primMode = 0;
    spawn.envMode = 10;
    spawn.x = 0.0f;
    spawn.y = 0.0f;
    spawn.view = camera->viewIndex;
    mode = updateAlpha ? 4 : 0;
    object = screen_effect_create(&spawn, mode, 0, 0, 0x58, 0xFF, 1);
    if (object != 0) {
        memcpy(object + 1, &payload, 0x58);
    }
}
void *colour_framebuffer_create(void *, s32, u8, s32);

typedef struct SightWarpEffect {
    u8 unk_00[0x18];
    u8 payload[0x18];
    u8 pixelBuffer[0x480];
} SightWarpEffect;

void sight_create_corners_65(Camera *camera, u8 updateAlpha) {
    ScreenEffectParams spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.selector = 0;
    payload.flags = 0;
    spawn.halfHeight = 25.0f;
    spawn.halfWidth = 25.0f;
    payload.owner = camera;
    payload.currentAlpha = 0.0f;
    payload.targetAlpha = 130.0f;
    if (gViewLastIndex > 0) {
        spawn.texture = 0x72;
    } else {
        spawn.texture = 0x65;
    }
    spawn.timer = 300;
    spawn.flags = (1 << (camera->viewIndex + 11)) | 0x50;
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.eventCallback = 7;
    spawn.env[0] = 0;
    spawn.env[1] = 255;
    spawn.env[3] = 130;
    spawn.prim[0] = 255;
    spawn.prim[1] = 255;
    spawn.env[2] = 0;
    spawn.prim[2] = 255;
    spawn.prim[3] = 255;
    spawn.intensity = 255;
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
    object = screen_effect_create(&spawn, updateAlpha ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -25.0f;
    spawn.y = 25.0f;
    object = screen_effect_create(&spawn, updateAlpha ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    // RULE-EXCEPTION: |= 0 from SIGHT_SET_CORNER(..., 0), the or temporary numbers 0x151CAF48 (lbu $t6,0x107($sp)); plain &= ~6 for corner 0 scores 325, ^=/+= macros score 600/960
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -25.0f;
    spawn.y = -25.0f;
    object = screen_effect_create(&spawn, updateAlpha ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 25.0f;
    spawn.y = -25.0f;
    object = screen_effect_create(&spawn, updateAlpha ? 4 : 0, 0, 0, 0x58, 0xFF, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    if (gMultiplayer == 0) {
        struct {
            s8 flags, updateCallback, applyCallback;
            u8 unk_03;
            s16 timer;
            s8 eventCallback;
            u8 unk_07;
        } filter;
        struct {
            Camera *owner;
            GameRenderView *screen;
            void *pixels;
            s32 left, topOffset;
        } warp;
        SightWarpEffect *effect;

        warp.owner = camera;
        warp.screen = &gViews[camera->viewIndex];
        warp.left = (s32)(warp.screen->centerX - 12.0f);
        warp.topOffset = (s32)(warp.screen->centerY - 12.0f) * gScreenWidth;
        filter.flags = 0xE;
        filter.updateCallback = -1;
        filter.applyCallback = 1;
        filter.timer = 0x12C;
        filter.eventCallback = 1;
        effect = colour_framebuffer_create(&filter, 0x498, 0xFF, 1);
        if (effect != NULL) {
            warp.pixels = effect->pixelBuffer;
            memcpy(effect->payload, &warp, 0x14);
        }
    }
}

typedef struct SightWarpState {
    Camera *owner;
    GameRenderView *screen;
    u16 *pixels;
    s32 left;
    s32 topOffset;
} SightWarpState;

typedef struct SightWarpObject {
    u8 unk_00[0x18];
    SightWarpState warp;
} SightWarpObject;

f32 math_quarter_circle_height(f32, f32, f32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

void sight_warp_apply(SightWarpObject *effect, void *pixels) {
    SightWarpState *state;
    GameRenderView *screen;

    if (gPaused != 0 || gPauseRequested != 0) {
        return;
    }
    if (gPauseEndFrames != 0) {
        return;
    }
    state = &effect->warp;
    screen = state->screen;
    {
        s32 row;
        s32 destination;
        s32 source;

        row = 0;
        source = state->left + state->topOffset;
        destination = 0;
        do {
            memcpy(state->pixels + destination, (u16 *)pixels + source, 0x30);
            row++;
            destination += 0x18;
            source += gScreenWidth;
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
            radius = math_quarter_circle_height(fabsf(y), 1.0f, 1.0f);
            if (radius) {
                dst[1] = (s32)(screen->centerY + y * 12.0f) * gScreenWidth;
                dst[3] = (s32)(screen->centerY - y * 12.0f) * gScreenWidth;
                inverse = 1.0f / radius;
                x = -radius;
                while (x < 0.0f) {
                    s32 src[4];
                    f32 weight;

                    blend = math_quarter_circle_height(fabsf(x), radius,
                        inverse) * (1.0f - (1.0f - radius * 0.6693122f));
                    dst[0] = (s32)(screen->centerX + x * 12.0f);
                    dst[2] = (s32)(screen->centerX - x * 12.0f);
                    weight = 1.0f - blend;
                    src[0] = (s32)(x * weight * 12.0f + 12.0f);
                    src[1] = (s32)(y * weight * 12.0f + 12.0f) * 0x18;
                    src[2] = (s32)(12.0f - x * weight * 12.0f);
                    src[3] = (s32)(12.0f - y * weight * 12.0f) * 0x18;
                    *((u16 *)pixels + dst[1] + dst[0]) = *(state->pixels + src[0] + src[1]);
                    *((u16 *)pixels + dst[1] + dst[2]) = *(state->pixels + src[2] + src[1]);
                    *((u16 *)pixels + dst[3] + dst[2]) = *(state->pixels + src[2] + src[3]);
                    *((u16 *)pixels + dst[3] + dst[0]) = *(state->pixels + src[0] + src[3]);
                    x += 0.083333336f;
                }
            }
        }
    }
}

typedef struct SightFramebufferEffect {
    u8 unk_0[0x18];
    Camera *owner;
} SightFramebufferEffect;

void sight_framebuffer_event(SightFramebufferEffect *effect, EffectEvent *event, u8 code) {
    if (code == 0x21) {
        if (event->subject.object == effect->owner) {
            effect_destroy(effect);
        }
    } else if (code == 0) {
        Actor *actor = event->subject.actor;

        if (actor->camera == effect->owner) {
            effect_destroy(effect);
        }
    }
}

void sight_update_alpha(ScreenEffect *sprite) {
    f32 previousAlpha;
    f32 targetAlpha;
    Camera *owner;
    SightTwinPayload *state;

    owner = ((SightTwinPayload *)(sprite + 1))->owner;
    if ((owner->controller->button & 0x2000) &&
        (state = (SightTwinPayload *)(sprite + 1),
         (owner->actorExtension->attackDelay == 0))) {
        targetAlpha = state->targetAlpha;
    } else {
        targetAlpha = 0.0f;
        state = (SightTwinPayload *)(sprite + 1);
    }
    previousAlpha = state->currentAlpha;
    state->currentAlpha += (targetAlpha - previousAlpha) * 0.4f;
    sprite->env[3] = (s8)(u32)state->currentAlpha;
}
typedef struct SightCrosshairPayload {
    Camera *owner;
    f32 currentAlpha;
    f32 targetAlpha;
    u8 flags;
    u8 selector;
    u8 side;
    u8 unk_F;
    f32 shotPhase;
    f32 readyAlpha;
    f32 minZoom;
    f32 maxZoom;
    f32 inverseRange;
    u8 unk_24[0x30];
    s8 track;
    u8 unk_55[3];
} SightCrosshairPayload;

void sight_create_side_sprites(Camera *camera, u8 selector, u8 hideInCutscene, s8 track, u8 eventKey) {
    ScreenEffectParams spawn;
    ScreenEffect *object;
    SightCrosshairPayload payload;
    s32 flags;

    payload.currentAlpha = 255.0f;
    payload.targetAlpha = 255.0f;
    payload.selector = selector;
    payload.owner = camera;
    if (track == -1) {
        flags = 0;
    } else {
        flags = 4;
    }
    payload.flags = flags;
    payload.track = track;
    payload.readyAlpha = 255.0f;
    spawn.timer = 300;
    spawn.halfWidth = 49.0f;
    payload.shotPhase = 0.0f;
    spawn.halfHeight = 18.0f;
    // RULE-EXCEPTION: reuse, flags holds the payload flags and then the spawn bits so the variable lives in $v1 (0x151CB654 move $v1,$zero); a separate flags local takes $v0 and scores 15
    if (hideInCutscene) {
        flags = 0x40;
    } else {
        flags = 0;
    }
    spawn.flags = flags | 0x32 | (1 << (camera->viewIndex + 11));
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.eventCallback = 7;
    spawn.env[0] = 255;
    spawn.env[1] = 255;
    spawn.env[2] = 255;
    spawn.prim[0] = 255;
    spawn.prim[1] = 255;
    spawn.prim[2] = 255;
    spawn.prim[3] = 255;
    spawn.intensity = 255;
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
    spawn.env[3] = 255;
    spawn.texture = 0x7B;
    payload.maxZoom = 0.0f;
    spawn.x = 88.0f;
    spawn.y = 91.0f;
    payload.minZoom = gSightMinZoomOffsets[3][gViewLastIndex == 1];
    payload.inverseRange = gSightInverseZoomRanges[3][gViewLastIndex == 1];
    object = screen_effect_create(&spawn, 5, 0, 0, 0x58, eventKey, 0);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    spawn.env[3] = 0;
    spawn.texture = 0x7C;
    object = screen_effect_create(&spawn, 5, 0, 0, 0x58, eventKey, 0);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    spawn.flags &= 0xFFFD;
    spawn.env[3] = 255;
    spawn.texture = 0x7B;
    payload.side = 1;
    spawn.x = -88.0f;
    spawn.y = 91.0f;
    object = screen_effect_create(&spawn, 5, 0, 0, 0x58, eventKey, 0);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    spawn.env[3] = 0;
    spawn.texture = 0x7C;
    object = screen_effect_create(&spawn, 5, 0, 0, 0x58, eventKey, 0);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
}
/* What event code 0x37 carries. */
typedef struct SightSideEvent {
    u8 side;
    u8 unk_01[3];
    Camera *owner;
} SightSideEvent;

void sight_event_shot(ScreenEffect *sprite, SightSideEvent *event, u8 code) {
    SightCrosshairPayload *payload;

    payload = (SightCrosshairPayload *)(sprite + 1);
    if ((code == 0x37) && (payload->side == event->side) && (payload->owner == event->owner)) {
        payload->shotPhase = 0.0f;
        payload->flags |= 1;
        payload->readyAlpha = 0.0f;
    }
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 sight_get_zoom(ScreenEffect *);

s32 sight_update_side_sprite(ScreenEffect *sprite) {
    f32 baseY;
    f32 previousAlpha;
    s32 alpha;
    f32 zoomOffset;
    SightCrosshairPayload *state;
    f32 current;

    state = (SightCrosshairPayload *)(sprite + 1);
    current = sight_get_zoom(sprite);
    zoomOffset = (1.0f - (current - state->minZoom) * state->inverseRange) * 75.0f;
    if (state->flags & 1) {
        baseY = 91.0f + zoomOffset;
        sprite->y = (sinf(state->shotPhase) * ((112.0f + zoomOffset) - baseY)) + baseY;
        state->shotPhase = state->shotPhase + (0.505f * gFrameTimeStep);
        if (3.1415927f <= state->shotPhase) {
            sprite->y = baseY;
            state->flags = state->flags & 0xFFFE;
        }
    } else {
        sprite->y = 91.0f + zoomOffset;
    }
    if (state->selector == 2) {
        sprite->y = sprite->y - 20.0f;
    }
    alpha = (u32) state->readyAlpha & 0xFF;
    if (sprite->texture == 0x7C) {
        sprite->env[3] = (s8) (0xFF - alpha);
    } else {
        sprite->env[3] = alpha;
    }
    previousAlpha = state->readyAlpha;
    state->readyAlpha += (255.0f - previousAlpha) * 0.67600006f;
    return 1;
}
typedef struct SightPulseEffect {
    u8 unk_0[0x20];
    Camera *owner;
} SightPulseEffect;

void sight_pulse_event(SightPulseEffect *effect, EffectEvent *event, u8 code) {
    if (code == 0x21) {
        if (event->subject.object == effect->owner) {
            effect_destroy(effect);
        }
    } else if (code == 0) {
        Actor *actor = event->subject.actor;

        if (actor->camera == effect->owner) {
            effect_destroy(effect);
        }
    }
}
void math_polar_to_xz(f32, f32, f32 *, f32 *);

f32 sight_get_zoom(ScreenEffect *);

s32 sight_update_zoom_marker(ScreenEffect *sprite) {
    SightTwinPayload *state = (SightTwinPayload *)(sprite + 1);
    f32 zoom;
    f32 angleOffset;

    zoom = sight_get_zoom(sprite);
    if (zoom != state->lastZoom) {
        state->lastZoom = zoom;
        angleOffset = (zoom - state->minZoom) * state->inverseRange * 6.283186f;
        math_polar_to_xz(state->baseAngle + angleOffset,
                      55.0f, &sprite->x, &sprite->y);
    }
    return 1;
}

s32 sight_update_zoom_bar(ScreenEffect *sprite) {
    SightTwinPayload *state = (SightTwinPayload *)(sprite + 1);
    f32 value;
    f32 heightRange;

    value = sight_get_zoom(sprite);
    if (value != state->lastZoom) {
        heightRange = state->heightRange;
        state->lastZoom = value;
        sprite->halfHeight = heightRange - (value - state->minZoom) * state->inverseRange * heightRange + 1.0f;
    }
    if (state->flags & 2) {
        state->flashTime -= gFrameTimeStep;
        value = state->flashTime;
        if (value <= 0.0f) {
            sprite->env[0] = state->barColor.r;
            sprite->env[1] = state->barColor.g;
            sprite->env[2] = state->barColor.b;
            sprite->env[3] = state->barColor.a;
            state->flags &= ~2;
        } else {
            sprite->env[0] = state->barColor.r +
                             (state->flashColor.r - state->barColor.r) * (value * 0.028571429f);
            sprite->env[1] = state->barColor.g +
                             (state->flashColor.g - state->barColor.g) * (state->flashTime * 0.028571429f);
            sprite->env[2] = state->barColor.b +
                             (state->flashColor.b - state->barColor.b) * (state->flashTime * 0.028571429f);
            sprite->env[3] = state->barColor.a +
                             (state->flashColor.a - state->barColor.a) * (state->flashTime * 0.028571429f);
        }
    }
    return 1;
}

f32 sight_get_zoom(ScreenEffect *sprite) {
    SightTwinPayload *state = (SightTwinPayload *)(sprite + 1);
    f32 value;
    f32 lower;
    f32 upper;

    if (state->flags & 4) {
        f32 scale = gCutsceneTrackStates[0][state->track].unk_28 * 0.01f;

        value = state->minZoom + (state->maxZoom - state->minZoom) * scale;
        lower = state->minZoom;
    } else {
        value = (state->owner->fovOffsetX + state->owner->fovOffsetY) * 0.5f;
        lower = state->minZoom;
    }
    if (value < lower) {
        value = lower;
    } else {
        upper = state->maxZoom;
        if (upper < value) {
            value = upper;
        }
    }
    return value;
}
void sight_flash_zoom_bar(s32 camera) {
    s32 owner;

    owner = camera;
    screen_effect_send_event(&owner, 0x46, camera);
}
void sight_zoom_bar_event(ScreenEffect *sprite, EffectEvent *event, u8 code) {
    SightTwinPayload *state;

    state = (SightTwinPayload *)(sprite + 1);
    if (code == 0x46) {
        if (state->owner == event->subject.object) {
            state->flags |= 2;
            state->flashTime = 35.0f;
            sprite->env[0] = (u8)(u32)state->flashColor.r;
            sprite->env[1] = (u8)(u32)state->flashColor.g;
            sprite->env[2] = (u8)(u32)state->flashColor.b;
            sprite->env[3] = (u8)(u32)state->flashColor.a;
        }
    }
}

void sight_create_angle_scales(Camera *camera, u8 envRed, u8 envGreen, u8 envBlue, u8 hideInCutscene, u8 eventKey) {
    ScreenEffectParams spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.currentAlpha = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    spawn.offsetS = 0.0f;
    spawn.offsetT = 0.0f;
    payload.owner = camera;
    spawn.timer = 0x12C;
    payload.targetAlpha = 130.0f;
    spawn.flags = (1 << (camera->viewIndex + 0xB)) | ((hideInCutscene ? 0x40 : 0) | 0x10 | 0x80 | 0x100 | 0x200);
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.eventCallback = 7;
    spawn.env[0] = envRed;
    spawn.env[1] = envGreen;
    spawn.env[2] = envBlue;
    spawn.env[3] = 0x82;
    spawn.prim[0] = 0xFF;
    spawn.prim[1] = 0xFF;
    spawn.prim[2] = 0xFF;
    spawn.prim[3] = 0xFF;
    spawn.intensity = 0xFF;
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
    spawn.halfWidth = 28.0f;
    spawn.halfHeight = 4.2f;
    spawn.y = -37.0f;
    object = screen_effect_create(&spawn, 9, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    spawn.texture = 0x9B;
    spawn.y = 0.0f;
    spawn.scaleS = 1.0f;
    spawn.scaleT = 0.2f;
    spawn.halfWidth = 4.2f;
    spawn.halfHeight = 28.0f;
    spawn.x = -37.0f;
    object = screen_effect_create(&spawn, 9, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
}
void vector_to_yaw_pitch(void *, f32 *, f32 *);

s32 sight_update_angle_scale(ScreenEffect *sprite) {
    Camera *owner;
    ActorExtension *extension;
    Actor *actor;
    ScreenEffect *scaleSprite;
    f32 yaw;
    f32 pitch;
    f32 scaled;

    // RULE-EXCEPTION: copy, the ROM frame is 56 bytes (addiu $sp,-56); with sprite throughout it is 48
    scaleSprite = sprite;
    owner = ((SightTwinPayload *)(sprite + 1))->owner;
    actor = owner->actor;
    if (actor == NULL) {
        return 0;
    }
    extension = actor->extension;
    if (extension == NULL) {
        return 0;
    }
    vector_to_yaw_pitch(&extension->viewDirection, &yaw, &pitch);
    if (scaleSprite->texture == 0x9A) {
        scaled = -(yaw * 0.0027777778f * 2560.0f);
        scaleSprite->offsetS = 2.0f * scaled;
    } else {
        scaled = pitch * 0.0027777778f * 2560.0f;
        scaleSprite->offsetT = 2.0f * scaled;
    }
    return 1;
}

void sight_create_crosshair(Camera *camera, u8 envRed, u8 envGreen, u8 envBlue, u8 hideInCutscene, u8 eventKey) {
    ScreenEffectParams spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.currentAlpha = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    payload.owner = camera;
    spawn.timer = 300;
    payload.targetAlpha = 130.0f;
    spawn.flags = ((hideInCutscene ? 0x40 : 0) | 0x10) | (1 << (camera->viewIndex + 0xB));
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.eventCallback = 7;
    spawn.env[0] = envRed;
    spawn.env[1] = envGreen;
    spawn.env[2] = envBlue;
    spawn.env[3] = 180;
    spawn.prim[0] = 0xFF;
    spawn.prim[1] = 0xFF;
    spawn.prim[2] = 0xFF;
    spawn.prim[3] = 0xFF;
    spawn.intensity = 0xFF;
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
    spawn.halfWidth = 12.0f;
    spawn.texture = 100;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    spawn.texture = 0x9D;
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.halfHeight = 7.0f;
    spawn.halfWidth = 7.0f;
    spawn.x = 55.0f;
    spawn.y = 0.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = -55.0f;
    spawn.y = 0.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    spawn.texture = 0x9C;
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = 0.0f;
    spawn.y = 55.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = 0.0f;
    spawn.y = -55.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    spawn.texture = 0x9E;
    SIGHT_SET_CORNER(spawn.flags, 3);
    spawn.halfHeight = 6.0f;
    spawn.halfWidth = 6.0f;
    spawn.x = 44.0f;
    spawn.y = 44.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 2);
    spawn.x = -44.0f;
    spawn.y = 44.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 0);
    spawn.x = -44.0f;
    spawn.y = -44.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
    SIGHT_SET_CORNER(spawn.flags, 1);
    spawn.x = 44.0f;
    spawn.y = -44.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, eventKey, 1);
    if (object != NULL) {
        memcpy(object + 1, &payload, 0x58);
    }
}
typedef struct SightEffectPayload {
    Camera *owner;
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

void *memcpy(void *, const void *, u32);

void sight_create_single_sprite(Camera *camera, u8 envRed, u8 envGreen, u8 envBlue) {
    ScreenEffectParams spawn;
    ScreenEffect *object;
    SightTwinPayload payload;

    payload.currentAlpha = 0.0f;
    payload.selector = 0;
    payload.flags = 0;
    payload.owner = camera;
    spawn.timer = 0x12C;
    payload.targetAlpha = 130.0f;
    spawn.flags = (1 << (camera->viewIndex + 0xB)) | 0x50;
    spawn.fadeTime = 1;
    spawn.fadeRate = 0xFF;
    spawn.eventCallback = 7;
    spawn.env[0] = envRed;
    spawn.env[1] = envGreen;
    spawn.env[2] = envBlue;
    spawn.env[3] = 0xB4;
    spawn.prim[0] = 0xFF;
    spawn.prim[1] = 0xFF;
    spawn.prim[2] = 0xFF;
    spawn.prim[3] = 0xFF;
    spawn.intensity = 0xFF;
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
    spawn.halfWidth = 65.0f;
    spawn.halfHeight = 65.0f;
    object = screen_effect_create(&spawn, 0, 0, 0, 0x58, 0xFF, 1);
    if (object != 0) {
        memcpy(object + 1, &payload, 0x58);
    }
}
void *memcpy(void *, const void *, u32);

void sight_create_framebuffer_effect(Camera *camera) {
    SightPulseEffect *object;
    Camera *owner;

    if (gMultiplayer != 0) {
        owner = camera;
        object = (SightPulseEffect *)framebuffer_pulse_create(0, 0, 0, 0xFF, 0, camera->viewIndex, 1, 4);
        if (object != NULL) {
            memcpy(&object->owner, &owner, sizeof(owner));
        }
    }
}
typedef struct SightPanelTextureList {
    u8 values[4];
} SightPanelTextureList;

typedef struct SightPanelPayload {
    Camera *owner;
    f32 currentAlpha;
    f32 targetAlpha;
    u8 flags;
    u8 selector;
    u8 unk_E[0xA];
    f32 minZoom;
    f32 maxZoom;
    f32 inverseRange;
    u8 unk_24[0x30];
    s8 track;
    u8 unk_55[3];
} SightPanelPayload;

extern SightPanelTextureList gSightPanelTextures;

/* The two rows of panels that sight_create_panels places, one at the top and one at the bottom of the screen. */
#define PANELS_PER_ROW 4
#define PANEL_WIDTH 71.5f
#define PANEL_HEIGHT 32.0f
#define PANEL_ROW_WIDTH (PANELS_PER_ROW * PANEL_WIDTH)
#define TOP_PANEL_Y -90.0f
#define BOTTOM_PANEL_Y 92.0f

void sight_create_panels(Camera *camera, u8 hideInCutscene, s8 track, u8 eventKey) {
    ScreenEffectParams spawn;
    ScreenEffect *object;
    SightPanelPayload payload;
    s32 flags;
    SightPanelTextureList textures;
    u8 side;
    u8 slot;

    payload.maxZoom = 0.0f;
    payload.owner = camera;
    payload.currentAlpha = 0.0f;
    payload.minZoom = gSightMinZoomOffsets[4][gViewLastIndex == 1];
    payload.inverseRange = gSightInverseZoomRanges[4][gViewLastIndex == 1];
    payload.targetAlpha = 130.0f;
    // RULE-EXCEPTION: once-used copy, the reference merges both arms into $v0 and stores once (sb $v0,144(sp)); storing the select directly scores 745, an unused s32 740, through slot/side 20/417
    flags = (track == -1) ? 0 : 4;
    payload.flags = flags;
    payload.track = track;
    spawn.timer = 300;
    spawn.flags = (hideInCutscene ? 0x40 : 0) | 0x20 | 0x10;
    spawn.fadeTime = 1;
    spawn.fadeRate = 255;
    spawn.eventCallback = 7;
    spawn.env[0] = 255;
    spawn.env[1] = 255;
    spawn.env[2] = 255;
    spawn.env[3] = 255;
    spawn.prim[0] = 255;
    spawn.prim[1] = 255;
    spawn.prim[2] = 255;
    spawn.prim[3] = 255;
    spawn.intensity = 255;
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
    spawn.halfWidth = PANEL_WIDTH * 0.5f;
    spawn.halfHeight = PANEL_HEIGHT * 0.5f;
    for (side = 0; side < 2; side++) {
        textures = gSightPanelTextures;
        if (side) {
            spawn.y = BOTTOM_PANEL_Y;
        } else {
            spawn.y = TOP_PANEL_Y;
        }
        spawn.flags |= side ? 4 : 0;
        if (side) {
            payload.selector = 5;
        } else {
            payload.selector = 4;
        }
        for (slot = 0; slot < PANELS_PER_ROW; slot++) {
            spawn.x = slot * PANEL_WIDTH + PANEL_WIDTH * 0.5f - PANEL_ROW_WIDTH * 0.5f;
            spawn.texture = textures.values[slot];
            object = screen_effect_create(&spawn, 0xB, 0, 0, 0x58, eventKey, 1);
            if (object != NULL) {
                memcpy(object + 1, &payload, 0x58);
            }
        }
    }
}
f32 sight_get_zoom(ScreenEffect *);                          /* extern */

void sight_update_panel(ScreenEffect *sprite) {
    SightTwinPayload *state = (SightTwinPayload *)(sprite + 1);
    f32 current;
    f32 offset;

    current = sight_get_zoom(sprite);
    offset = (1.0f - (current - state->minZoom) * state->inverseRange) * 75.0f;
    if (state->selector == 5) {
        sprite->y = 92.0f + offset;
    } else if (state->selector == 4) {
        sprite->y = -92.0f - offset;
    }
}

/*
 * This unit's complete .data section, 0x8008FC10-0x8008FC2C plus end-of-object
 * padding to 0x8008FC30: the message callback table indexed by the byte at
 * 0x7D, two zero words and the panel colours.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gSightEventCallbacks[])(ScreenEffect *, EffectEvent *, u8) = {
    NULL,
    (void (*)(ScreenEffect *, EffectEvent *, u8))sight_event_shot,
    (void (*)(ScreenEffect *, EffectEvent *, u8))sight_event_shot,
    sight_zoom_bar_event,
};
/* sight_event indexes the preceding four entries with selectors 4 and 5
 * for panels. The load at 0x151CAB54 reaches these two zero words. */
s32 gSightPanelNullEvents[2] = { 0, 0 };
SightPanelTextureList gSightPanelTextures = { { 0xB5, 0xB6, 0xB7, 0xB8 } };
