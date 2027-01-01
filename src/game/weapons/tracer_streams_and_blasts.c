#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/tracer_streams_and_blasts.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_actor_classification_emitter.md
 */

typedef struct TracerEmission {
    f32 yaw, pitch, yawSpread, pitchSpread;
    f32 yawPhase, pitchPhase, yawSpeed, pitchSpeed;
    f32 time, rate, remaining;
    Vec3f position;
    f32 scale;
    s16 duration, durationRange;
    u8 testSurface;
} TracerEmission;
typedef struct TracerStreamEffect {
    u8 type, group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    TracerEmission emission;
} TracerStreamEffect;

typedef struct TracerSource {
    f32 chance;
    s8 start;
    s8 end;
    s8 motion;
    s16 duration;
    s16 durationRange;
    u8 testSurface;
} TracerSource;

typedef void (*TracerAimCallback)(Vec3f *, Vec3f *, Vec3f *, TracerEmission *);

typedef struct TracerSegment {
    Vec3f start;
    Vec3f end;
} TracerSegment;

/*
 * The object's const tables, 0x800A1190-0x800A12F8, in ROM order; its float literals follow them to 0x800A13E8.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */

/* Emission sources; zone_fire_tracer takes the row its caller names and has no bound of its own. Four rows are
 * what stands before the first line segment; their start, end and motion numbers stay inside the three
 * callback tables. */
const TracerSource gTracerSources[4] = {
    { 1.0f, -1, -1, -1, 300, 0, 0 },
    { 0.1f, 0, 0, 0, 120, 60, 0 },
    { 0.1f, 1, 0, 0, 80, 40, 1 },
    { 0.6f, 2, 1, 1, 100, 40, 0 },
};

/* Line segments on which tracer_start_on_weighted_line (the first two) and
 * tracer_start_on_path_segment (the other six) pick a start point.
 * The code reaches each segment only through its pointer in gTracerFirstLine, gTracerSecondLine or
 * gTracerPathSegments, so each is written as an object of its own; the bytes would be
 * the same for one array of eight. */
const TracerSegment gTracerLineAtY1150 = { { -2214.0f, 1150.0f, 4079.0f }, { -1230.0f, 1150.0f, 3722.0f } };
const TracerSegment gTracerLineAtY1000 = { { 261.0f, 1000.0f, 3971.0f }, { 1053.0f, 1000.0f, 4149.0f } };
const TracerSegment gTracerNegativeXPathStart = { { -5626.0f, 194.0f, 4084.0f }, { -6566.0f, 207.0f, 5929.0f } };
const TracerSegment gTracerNegativeXPathMiddle = { { -6566.0f, 207.0f, 5929.0f }, { -6830.0f, -231.0f, 8012.0f } };
const TracerSegment gTracerNegativeXPathEnd = { { -6830.0f, -231.0f, 8012.0f }, { -6615.0f, -781.0f, 9425.0f } };
const TracerSegment gTracerPositiveXPathStart = { { 4176.0f, 214.0f, 4711.0f }, { 3843.0f, 240.0f, 6531.0f } };
const TracerSegment gTracerPositiveXPathMiddle = { { 3843.0f, 240.0f, 6531.0f }, { 3730.0f, -266.0f, 8330.0f } };
const TracerSegment gTracerPositiveXPathEnd = { { 3730.0f, -266.0f, 8330.0f }, { 3603.0f, -866.0f, 9595.0f } };

/* Effect positions; event_create_indexed_explosion reads rows 4 to 7 (it checks index for those four
 * values), so rows 0 to 3 are not read. */
const Vec3f gEventExplosionPositions[8] = {
    { -780.895f, -32.0f, 2153.627f },
    { -172.0f, -32.0f, 942.0f },
    { -852.0f, -32.0f, -638.0f },
    { -242.0f, -32.0f, -4208.0f },
    { -7.0f, -798.0f, 7530.0f },
    { -2207.0f, -480.0f, 7286.0f },
    { -1488.0f, -454.0f, 5528.0f },
    { 610.0f, -452.0f, 5605.0f },
};

/* The kind and scale factor of the one particle type that distant_blast_debris_source_update emits: it picks the entry with
 * random % 1. */
const u8 gBlastDebrisModelIds[1] = { 7 };
const f32 gBlastDebrisScales[1] = { 0.1f };

void tracer_start_on_weighted_line(Vec3f *start);
void tracer_start_in_zone(Vec3f *start);
void tracer_start_on_path_segment(Vec3f *start);
void tracer_target_near_actor(f32 *target, Actor *actor);
void tracer_target_actor_position(f32 *target, f32 *actor);
void tracer_aim_at_target(Vec3f *start, Vec3f *end, Vec3f *delta, TracerEmission *emission);
void tracer_aim_fixed_pitch(Vec3f *, Vec3f *, Vec3f *, struct TracerEmission *);

/*
 * The object's .data, 0x80088A20-0x80088A88 plus end-of-object padding to 0x80088A90: the tables below, then
 * the initializers of the local arrays in zone_try_screen_impact, screen_impact_mark_create,
 * screen_impact_mark_create_at_edge and distant_blast_create.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

/* Start point, end point and motion callbacks, chosen by the start, end and motion members of a source. */
void (*gTracerStartCallbacks[3])(Vec3f *) = {
    tracer_start_on_weighted_line, tracer_start_in_zone, tracer_start_on_path_segment
};
void (*gTracerTargetCallbacks[2])(Vec3f *, s32) = {
    (void (*)(Vec3f *, s32))tracer_target_near_actor,
    (void (*)(Vec3f *, s32))tracer_target_actor_position,
};
TracerAimCallback gTracerAimCallbacks[2] = {
    (TracerAimCallback)tracer_aim_at_target,
    (TracerAimCallback)tracer_aim_fixed_pitch,
};
const TracerSegment *gTracerFirstLine = &gTracerLineAtY1150;
const TracerSegment *gTracerSecondLine = &gTracerLineAtY1000;
const TracerSegment *gTracerPathSegments[6] = {
    &gTracerNegativeXPathStart, &gTracerNegativeXPathMiddle, &gTracerNegativeXPathEnd,
    &gTracerPositiveXPathStart, &gTracerPositiveXPathMiddle, &gTracerPositiveXPathEnd,
};

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

void zone_fire_tracer(s32 actor, s32 slot, s32 event, u8 sourceIndex) {
    const TracerSource *source;
    Vec3f end;
    Vec3f start;
    Vec3f delta;
    TracerEmission emission;
    TimedEffect *result;

    if ((actor != 0) && ((gCutsceneState[0] != 1) || (gCutsceneIndex[0] != 9))) {
        source = &gTracerSources[sourceIndex];
        if ((random_fraction() < source->chance) && (source->start != -1)) {
            if (source->end != -1) {
                gTracerTargetCallbacks[source->end](&end, actor);
            } else {
                end.x = 0.0f;
                end.y = 0.0f;
                end.z = 0.0f;
            }
            if (source->start != -1) {
                gTracerStartCallbacks[source->start](&start);
            } else {
                start.x = 0.0f;
                start.y = 0.0f;
                start.z = 0.0f;
            }
            delta.x = end.x - start.x;
            delta.y = end.y - start.y;
            delta.z = end.z - start.z;
            if ((delta.x != 0) || (delta.z != 0)) {
                if (source->motion != -1) {
                    gTracerAimCallbacks[source->motion](&start, &end, &delta, &emission);
                } else {
                    emission.yaw = 0.0f;
                    emission.yawSpread = 0.0f;
                    emission.yawPhase = 0.0f;
                    emission.pitch = 0.0f;
                    emission.pitchSpread = 0.0f;
                    emission.pitchPhase = 0.0f;
                }
                emission.rate = random_fraction() * 0.15f + 0.2f;
                emission.remaining = 0.0f;
                emission.position = start;
                emission.time = 0.0f;
                emission.scale = (random_fraction() * 100.0f + 150.0f) * 0.1f;
                emission.duration = source->duration;
                emission.durationRange = source->durationRange;
                emission.testSurface = source->testSurface;
                result = timer_callback_object_create_without_draw_callback(random_fraction() * 70.0f + 30.0f, -1, 0xF, 1, 0xB, 0x44, 0xFF, 1);
                if (result != NULL) {
                    memcpy(result + 1, &emission, 0x44);
                }
            }
        }
    }
}

f32 sinf(f32);
f32 math_wrap_range(f32, f32, f32);
void *tracer_beam_create(Vec3f *, Vec3f *, f32, f32, f32, u8, s32, u8, u8, s16, s8);

void tracer_stream_update(TracerStreamEffect *effect) {
    TracerEmission *emission;
    f32 inverse;
    f32 time;
    f32 timeStep;
    f32 yawPhaseStep;
    f32 pitchPhaseStep;
    f32 yawSpeed;
    f32 pitchSpeed;
    f32 factor;
    f32 period;
    Vec3f direction;
    f32 yawPhase;
    f32 pitchPhase;
    f32 yawSine;
    f32 pitchSine;
    f32 widthRoll;
    f32 heightRoll;
    u32 durationRoll;
    s32 alphaRoll;

    emission = &effect->emission;
    effect->emission.remaining += effect->emission.rate * gFrameTimeStep;
    if (effect->emission.remaining > 1.0f) {
        inverse = 1.0f / emission->remaining;
        factor = 0.1f;
        time = emission->time + gFrameTimeStep;
        timeStep = time * inverse;
        yawSpeed = emission->yawSpeed * gFrameTimeStep;
        pitchSpeed = emission->pitchSpeed * gFrameTimeStep;
        yawPhase = emission->yawPhase;
        pitchPhase = emission->pitchPhase;
        yawPhaseStep = yawSpeed * inverse;
        pitchPhaseStep = pitchSpeed * inverse;
        do {
            yawSine = sinf(yawPhase);
            pitchSine = sinf(pitchPhase);
            vector_from_yaw_pitch(emission->yaw + yawSine * emission->yawSpread,
                emission->pitch + pitchSine * emission->pitchSpread, 5.0f, &direction);
            widthRoll = random_fraction();
            heightRoll = random_fraction();
            alphaRoll = random_u32();
            durationRoll = random_u32();
            tracer_beam_create(&emission->position, &direction, emission->scale,
                (widthRoll * 300.0f + 100.0f) * factor,
                (heightRoll * 700.0f + 300.0f) * factor,
                effect->eventKey, effect->group, emission->testSurface,
                (u32)alphaRoll % 86U + 0xAA,
                durationRoll % (u32)(emission->durationRange + 1) + emission->duration, -1);
            yawPhase += yawPhaseStep;
            pitchPhase += pitchPhaseStep;
            time -= timeStep;
            emission->remaining -= 1.0f;
        } while (emission->remaining > 1.0f);
        period = 6.2831855f;
        emission->yawPhase = math_wrap_range(yawPhase, period, 0.0f);
        emission->pitchPhase = math_wrap_range(pitchPhase, period, 0.0f);
        emission->time = time;
    }
}

void tracer_start_on_weighted_line(Vec3f *start) {
    const TracerSegment *segment;

    if (random_fraction() < 0.56322235f) {
        segment = gTracerFirstLine;
    } else {
        segment = gTracerSecondLine;
    }
    {
        f32 fraction = random_fraction();

        start->x = (segment->end.x - segment->start.x) * fraction + segment->start.x;
        start->y = (segment->end.y - segment->start.y) * fraction + segment->start.y;
        start->z = (segment->end.z - segment->start.z) * fraction + segment->start.z;
    }
}
void zone_random_point(Zone *, f32 *);

void tracer_start_in_zone(Vec3f *start) {
    zone_random_point(gTracerOriginZones[random_u32() & 1], &start->x);
}
void tracer_start_on_path_segment(Vec3f *start) {
    const TracerSegment *segment = gTracerPathSegments[random_u32() % 6U];
    f32 fraction = random_fraction();

    start->x = (segment->end.x - segment->start.x) * fraction + segment->start.x;
    start->y = (segment->end.y - segment->start.y) * fraction + segment->start.y;
    start->z = (segment->end.z - segment->start.z) * fraction + segment->start.z;
}
s32 attached_effect_find();

void tracer_target_near_actor(f32 *target, Actor *actor) {
    AttachedEffect *attachment;

    if (attached_effect_find(actor->attachedEffects, 0x16, &attachment) != 0) {
        ActorVelocityEffect *velocity;
        f32 radius;
        s16 angle;
        f32 cosine;
        f32 sine;

        radius = random_fraction() * 100.0f + 80.0f;
        angle = random_u32() & 0xFF;
        cosine = effect_cos_byte(angle - 0x40);
        sine = effect_cos_byte(angle);
        velocity = attachment->object;
        target[0] = actor->x_position + velocity->backwards.x * -80.0f + cosine * radius;
        target[1] = actor->y_position + velocity->backwards.y * -80.0f + 100.0f;
        target[2] = actor->z_position + velocity->backwards.z * -80.0f + sine * radius;
    } else {
        target[0] = actor->x_position;
        target[1] = actor->y_position;
        target[2] = actor->z_position;
    }
}
void tracer_target_actor_position(f32 *target, f32 *actor) {
    target[0] = actor[5];
    target[1] = actor[6];
    target[2] = actor[7];
}
/* Call context: math_atan2: unique active project prototype */
f32 math_atan2(f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void tracer_aim_at_target(Vec3f *start, Vec3f *end, Vec3f *delta, TracerEmission *emission) {
    f32 dz;
    f32 dx;

    emission->yaw = math_atan2(delta->x, delta->z);
    emission->yawSpread = (f32) (random_fraction() * 0.09f);
    emission->yawPhase = (f32) (random_fraction() * 6.2831855f);
    emission->yawSpeed = (f32) (random_fraction() * 0.5f);
    dx = delta->x;
    dz = delta->z;
    emission->pitch = (math_atan2(sqrtf((dx * dx) + (dz * dz)), delta->y) - 1.5707964f);
    emission->pitchSpread = (f32) (random_fraction() * 0.07f);
    emission->pitchPhase = (f32) (random_fraction() * 6.2831855f);
    emission->pitchSpeed = (f32) (random_fraction() * 0.5f);
}

void tracer_aim_fixed_pitch(Vec3f *start, Vec3f *end, Vec3f *delta, TracerEmission *emission) {
    emission->yaw = math_atan2(delta->x, delta->z);
    emission->yawSpread = (f32) 0.47123894f;
    emission->yawPhase = (f32) (random_fraction() * 6.2831855f);
    emission->yawSpeed = (f32) (random_fraction() * 0.2f);
    emission->pitch = (f32) -0.5654867f;
    emission->pitchSpread = (f32) 0.31415927f;
    emission->pitchPhase = (f32) (random_fraction() * 6.2831855f);
    emission->pitchSpeed = (f32) (random_fraction() * 0.15f);
}

void sound_play_with_pan(s32, s32, s32, s32, s32);
void screen_impact_mark_create(void *, f32, s16, u8, u8, u8, s16, s16, s32, s32, u8, s32);
void screen_impact_mark_create_at_edge(f32, s16, u8, u8, u8, s16, s16, s32, s32, u8, s32);
void *camera_shake_effect_create(u8, u8, void *, u8, s32);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void zone_try_screen_impact(s32 slot, s32 eventKey, s32 group) {
    if (random_fraction() < 0.0042f) {
        s32 overlapEvents[2] = { 4, 5 };
        f32 position[2];
        RumbleEffectParams rumble;
        s32 flipS;
        s32 flipOrDuration;
        s32 sFlag;
        u32 durationRoll;
        f32 sizeRoll;

        if (random_fraction() < 0.75000006f) {
            position[0] = random_fraction() * 300.0f + -150.0f;
            position[1] = random_fraction() * 200.0f + -100.0f;
            sizeRoll = random_fraction();
            durationRoll = random_u32();
            flipS = random_u32() & 1;
            if (flipS) sFlag = 2;
            else sFlag = 0;
            if (random_u32() & 1) flipOrDuration = 4;
            else flipOrDuration = 0;
            screen_impact_mark_create(position, (sizeRoll * 150.0f + 200.0f) * 0.1f,
                (s16)(durationRoll % 201U + 0x1F4), (u8)(flipOrDuration | sFlag) | 9,
                (random_u32() % 26U + 0x64), 0xFF, 0x40, 3,
                (s32)overlapEvents, 2, *((u8 *)&eventKey + 3), group);
        } else {
            sizeRoll = random_fraction();
            flipOrDuration = random_u32();
            screen_impact_mark_create_at_edge((sizeRoll * 100.0f + 150.0f) * 0.1f,
                (s16)(flipOrDuration % 201U + 0x1F4), 9,
                (u8)(random_u32() % 26U + 0x64), 0xFF, 0x40, 3,
                (s32)overlapEvents, 2, *((u8 *)&eventKey + 3), group);
        }
        sound_play_with_pan(0x360, 0x7FFF, 0, 0, 0);
        camera_shake_effect_create(1, *((u8 *)&slot + 3), 0, *((u8 *)&eventKey + 3), group);
        rumble.flags = 1;
        rumble.timer = random_u32() % 26U + 0x19;
        rumble.viewMask = 1;
        rumble.strength = random_u32() % 6U + 3;
        rumble.updateCallback = -1;
        rumble_effect_create(&rumble, 0, 0xFF, 0);
    }
}
typedef struct {
    u8 sp28;
    u8 pad29[3];
    s32 source[2];
    f32 sp34;
    f32 sp38;
    u8 sp3C;
    u8 pad3D;
    s16 sp3E;
    s16 sp40;
    s16 sp42;
    s16 sp44;
    u8 sp46;
    u8 sp47;
    u8 sp48;
    u8 sp49;
    u8 sp4A;
    u8 sp4B;
    u8 sp4C;
    u8 sp4D;
    u8 sp4E;
    u8 sp4F;
    s32 sp50;
    s32 sp54;
    s32 sp58;
    s32 sp5C;
    s32 sp60;
    s32 sp64;
    s32 sp68;
    u8 sp6C;
    u8 sp6D;
    u8 pad6E[0x1A];
} Game114740Local;

typedef struct ScreenImpactPosition {
    f32 x, y;
} ScreenImpactPosition;

typedef struct ScreenImpactRectangle {
    ScreenImpactPosition position;
    f32 halfWidth, halfHeight;
    s8 texture, unk_11;
    s16 timer;
    u16 flags;
    s16 fadeTime, fadeRate;
    u8 eventCallback, envRed, envGreen, envBlue, envAlpha;
    u8 primRed, primGreen, primBlue, primAlpha, intensity;
    s32 renderFlags, geometrySet, geometryClear, renderMode;
    s32 combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode, unk_42[2], view, unk_45[3];
    f32 scaleS, scaleT, offsetS, offsetT;
} ScreenImpactRectangle;

void screen_impact_mark_create(void *point, f32 halfSize, s16 lifetime, u8 flags, u8 envAlpha,
                   u8 intensity, s16 fadeTime, s16 fadeRate, s32 overlapEvents, s32 overlapCount,
                   u8 eventKey, s32 group) {
    ScreenImpactPosition *position;
    ScreenImpactRectangle rectangle;
    u8 textures[1] = { 0x44 };

    position = point;
    rectangle.position = *position;
    rectangle.halfWidth = halfSize;
    rectangle.halfHeight = halfSize;
    rectangle.texture = textures[0];
    rectangle.timer = lifetime;
    rectangle.flags = flags | 0x40;
    rectangle.fadeTime = fadeTime;
    rectangle.fadeRate = fadeRate;
    rectangle.eventCallback = 4;
    rectangle.envRed = 0xFF;
    rectangle.envGreen = 0xE6;
    rectangle.envBlue = 0xBE;
    rectangle.envAlpha = envAlpha;
    rectangle.primRed = 0xFF;
    rectangle.primGreen = 0xFF;
    rectangle.primBlue = 0xFF;
    rectangle.primAlpha = 0xFF;
    rectangle.intensity = intensity;
    rectangle.renderFlags = 1;
    rectangle.geometrySet = 0;
    rectangle.geometryClear = 0;
    rectangle.primMode = 0;
    rectangle.envMode = 0xA;
    rectangle.renderMode = 7;
    rectangle.combineMode = 0x3C;
    rectangle.renderFlags2 = 0x80;
    rectangle.renderFlags3 = 0x20;
    screen_effect_create(&rectangle, 0, overlapEvents, overlapCount, 0, eventKey, group);
}

void screen_impact_mark_create_at_edge(f32 halfSize, s16 lifetime, u8 flags, u8 envAlpha, u8 intensity,
                   s16 fadeTime, s16 fadeRate, s32 overlapEvents, s32 overlapCount, u8 eventKey, s32 group) {
    s32 edgeRoll;
    ScreenEffectParams rectangle;
    u8 edge;

    edgeRoll = random_u32();
    edge = edgeRoll & 3;
    rectangle.halfHeight = halfSize;
    rectangle.halfWidth = halfSize;
    rectangle.timer = lifetime;
    rectangle.flags = flags & 0xFFF9;
    rectangle.fadeTime = fadeTime;
    rectangle.fadeRate = fadeRate;
    rectangle.eventCallback = 5;
    rectangle.env[0] = 0xFF;
    rectangle.env[1] = 0xE6;
    rectangle.env[2] = 0xBE;
    rectangle.env[3] = envAlpha;
    rectangle.prim[0] = 0xFF;
    rectangle.prim[1] = 0xFF;
    rectangle.prim[2] = 0xFF;
    rectangle.prim[3] = 0xFF;
    rectangle.intensity = intensity;
    rectangle.renderFlags = 1;
    rectangle.geometrySet = 0;
    rectangle.geometryClear = 0;
    rectangle.primMode = 0;
    rectangle.envMode = 0xA;
    rectangle.renderMode = 7;
    rectangle.combineMode = 0x3C;
    rectangle.renderFlags2 = 0x80;
    rectangle.renderFlags3 = 0x20;
    switch (edge) {
    case 0:
    case 1: {
        s32 sideTextures[3] = { 0x48, 0x49, 0x4A };

        rectangle.texture = sideTextures[random_u32() % 3U];
        rectangle.y = random_fraction() * 160.0f + -80.0f;
        switch (edge) {
        case 0:
            rectangle.flags |= 2;
            rectangle.x = 145.0f - halfSize;
            break;
        case 1:
            rectangle.x = halfSize - 145.0f;
            break;
        }
    } break;
    case 2:
    case 3: {
        s32 topBottomTextures[3] = { 0x45, 0x46, 0x47 };

        rectangle.texture = topBottomTextures[random_u32() % 3U];
        rectangle.x = random_fraction() * 260.0f + -130.0f;
        switch (edge) {
        case 2:
            rectangle.flags |= 4;
            rectangle.y = 110.0f - halfSize;
            break;
        case 3:
            rectangle.y = halfSize - 110.0f;
            break;
        }
    } break;
    }
    screen_effect_create(&rectangle, 0, overlapEvents, overlapCount, 0, eventKey, group);
}

typedef struct ScreenImpactCurveHeader {
    f32 rate, pending;
    s16 count, index;
} ScreenImpactCurveHeader;

void camera_shake(Camera *, s32, s32);
f32 cubic_weight_0(f32);
f32 cubic_weight_1(f32);
f32 cubic_weight_2(f32);
f32 cubic_weight_3(f32);

/* The payload of the curve that screen_impact_marks_create draws: one point per step. */
typedef struct ScreenImpactCurve {
    ScreenImpactCurveHeader header;
    u8 unk_0C[4];
    f32 points[1][2];
} ScreenImpactCurve;

void *screen_impact_marks_create(s16 markCount, f32 rate, u8 eventKey, s32 group) {
    TimedEffect *result;
    ScreenImpactCurveHeader header;
    RumbleEffectParams rumble;
    f32 control[4][2];
    f32 w0, w1, w2, w3;
    f32 *samples;
    s16 i;
    f32 t;
    f32 step;

    if (markCount < 2) {
        return NULL;
    }
    camera_shake(&gCameras[gPlayerViewLastIndex], 0, 1);
    rumble.flags = 1;
    rumble.timer = random_u32() % 11U + 0x1E;
    rumble.strength = 8;
    rumble.updateCallback = -1;
    rumble.viewMask = 1;
    rumble_effect_create(&rumble, 0, 0xFF, 0);
    header.rate = rate;
    header.count = markCount;
    header.index = 0;
    header.pending = 0.0f;
    result = timer_callback_object_create_without_draw_callback(0x12C, -1, 0x10, 1, 0xC, markCount * 8 + 0x10,
        eventKey, group);
    if (result != NULL) {
        memcpy(result + 1, &header, 0xC);
        control[0][0] = -146.0f;
        control[0][1] = random_fraction() * 160.0f - 80.0f;
        control[1][0] = -50.0f;
        control[1][1] = random_fraction() * 160.0f - 80.0f;
        control[2][0] = 50.0f;
        control[2][1] = random_fraction() * 160.0f - 80.0f;
        control[3][0] = 146.0f;
        control[3][1] = random_fraction() * 160.0f - 80.0f;
        t = -1.0f;
        samples = ((ScreenImpactCurve *)(result + 1))->points[0];
        for (i = 0; i < markCount; i++) {
            w2 = cubic_weight_2(t);
            w1 = cubic_weight_1(t);
            w0 = cubic_weight_0(t);
            w3 = cubic_weight_3(t);
            samples[i * 2] = w0 * control[0][0] + w1 * control[1][0] + w2 * control[2][0] + w3 * control[3][0];
            w2 = cubic_weight_2(t);
            w1 = cubic_weight_1(t);
            w0 = cubic_weight_0(t);
            w3 = cubic_weight_3(t);
            samples[i * 2 + 1] = w0 * control[0][1] + w1 * control[1][1] + w2 * control[2][1] + w3 * control[3][1];
            step = 3.0f / (f32)(markCount - 1);
            t += step;
        }
    }
    return result;
}
typedef struct ScreenImpactQueue {
    f32 rate, pending;
    s16 count, index;
    u8 unk_C[4];
    f32 points[2];
} ScreenImpactQueue;

typedef struct ScreenImpactSequence {
    u8 type, group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D;
    s16 timer;
    u8 unk_10[0x18];
    ScreenImpactQueue queue;
} ScreenImpactSequence;

void screen_impact_marks_update(ScreenImpactSequence *effect) {
    u8 flags;
    f32 sizeRoll;
    f32 point[2];
    s32 flipS;
    s32 flipT;
    ScreenImpactQueue *queue;

    queue = &effect->queue;
    effect->queue.pending += effect->queue.rate * gFrameTimeStep;
    while ((queue->pending > 1.0f) && (queue->index != queue->count)) {
        point[0] = queue->points[queue->index * 2];
        point[1] = queue->points[queue->index * 2 + 1];
        sizeRoll = random_fraction();
        flipT = (random_u32() & 1) ? 4 : 0;
        flipS = (random_u32() & 1) ? 2 : 0;
        flags = flipS | flipT;
        screen_impact_mark_create(point, sizeRoll * 12.0f + 30.0f, 0x12C,
                      flags,
                      (u8)(u32)(random_fraction() * 25.0f + 100.0f),
                      0xFF, 1, 0xFF, 0, 0, effect->eventKey, effect->group);
        sound_play_with_pan(0x360, 0x7FFF, (u32)(point[0] * 0.43150684f + 64.0f) & 0xFF, 0, 0);
        queue->pending -= 1.0f;
        queue->index++;
    }
    if (queue->index >= queue->count) {
        effect->timer = -1;
    }
}
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32,
                     f32, u8, u8, s32, s32, s32, u8, s32);

void *scorch_mark_create(f32 arg0, u8 arg1, s32 arg2, f32 *arg3, s16 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8,
                    u8 arg9, u8 arg10, s32 group) {
    void *result;
    QuadEffectParams local;
    s32 alphaMode;
    s32 alpha;

    local.fadeTime = 0x14;
    local.fadeRate = 0xC;
    local.texture = 0x4F;
    local.callbackSet = 0;
    local.flags = (arg4 == -1 ? 0 : 1) | 0x100 | 0x200 | (arg5 ? 0x400 : 0) | 0x1000 | 0x8000 | 0x40000;
    local.timer = (arg4 == -1) ? 0x12C : arg4 + 0x14;
    local.frame = 0;
    local.frameSpeed = 0;
    local.alpha = arg1;
    local.intensity = 0xFF;
    local.red = arg7;
    local.green = arg8;
    local.blue = arg9;
    local.colorAlpha = 0xFF;
    local.unk_18 = (arg6 ? 2 : 1) + 0x480000;
    local.unk_16 = 0;
    local.unk_17 = 6;
    if (arg5) {
        alphaMode = 3;
        alpha = 0xFF;
    } else {
        alphaMode = 0;
        alpha = 0;
    }
    result = quad_effect_create_on_triangle_with_lights(&local, 0, 0, arg2, arg3[0], arg3[1], arg3[2], arg0, arg0, random_u32() & 0xFF,
                           (random_u32() & 1) + ((random_u32() & 1) * 2), alphaMode, alpha, 0, arg10, group);
    return result;
}

typedef struct EventExplosionSpread {
    s16 yawBase, yawRange, pitchBase, pitchRange;
    s32 streamCountBase, streamCountRange;
    Vec3f position;
    f32 speedBase, speedRange, sizeBase, sizeRange, growthBase, growthRange;
    s32 countBase, countRange;
    f32 scatterRadius, damping, gravityBase, gravityRange;
    s16 lifeBase, lifeRange, alphaBase, alphaRange, fadeSteps, trackSteps;
    s8 callbackIndex;
} EventExplosionSpread;

void particle_spread_create(s16 *, u8, s32);

void event_create_indexed_explosion(u8 index, u8 eventKey, s32 group) {
    Vec3f position;
    EventExplosionSpread spread;
    RumbleEffectParams rumble;

    if (index == 4 || index == 5 || index == 6 || index == 7) {
        position = gEventExplosionPositions[index];
        position.y += 200.0f;
        explosion_light_create(&position.x, eventKey, group);
        spread.yawBase = 0;
        spread.yawRange = 0xFF;
        spread.pitchBase = -0x40;
        spread.pitchRange = 0x4D;
        spread.streamCountBase = 0xA;
        spread.streamCountRange = 5;
        spread.position = position;
        spread.speedBase = 252.0f;
        spread.speedRange = 117.0f;
        spread.sizeBase = 308.0f;
        spread.sizeRange = 256.0f;
        spread.countBase = 4;
        spread.countRange = 7;
        spread.lifeBase = 0x19;
        spread.lifeRange = 0xF;
        spread.alphaBase = 0x64;
        spread.alphaRange = 0x64;
        spread.fadeSteps = 0xC;
        spread.trackSteps = 0x14;
        spread.callbackIndex = 0;
        spread.growthBase = 699.0f;
        spread.growthRange = 511.0f;
        spread.scatterRadius = 27.0f;
        spread.damping = 0.78200006f;
        spread.gravityBase = -0.93000007f;
        spread.gravityRange = 0.73f;
        particle_spread_create(&spread.yawBase, eventKey, group);
        rumble.flags = 1;
        rumble.timer = ((u32)random_u32() % 11U) + 0x1E;
        rumble.strength = 8;
        rumble.updateCallback = -1;
        rumble.viewMask = 1;
        rumble_effect_create(&rumble, 0, 0xFF, 0);
    }
}

void smoke_column_create(void *position, s16 lifetime, u8 eventKey, s32 group) {
    struct {
        Vec3f position;
        f32 pending;
    } packet;
    u8 *timer;

    packet.position = *(Vec3f *)position;
    packet.pending = 0.0f;
    timer = timer_callback_object_create(lifetime == -1 ? 0x12C : lifetime, -1, 0x28, -1,
                                         lifetime == -1 ? 0 : 1, 0, 0x10, (s32)eventKey, group);
    if (timer == 0) {
        return;
    }
    memcpy(timer + 0x28, &packet, 0x10);
}

/* Smoke carries only the first 12 bytes of SpriteSway, with no damping factor. */
typedef struct SmokeColumnSway {
    u8 phase[2];
    u8 phaseStep[2];
    f32 amplitude[2];
} SmokeColumnSway;

typedef struct SmokeColumnState {
    Vec3f position;
    f32 pending;
} SmokeColumnState;

void smoke_column_update(TimedEffect *timer) {
    SpriteEffect *result;
    SpriteEffectParams packet;
    SmokeColumnSway sway;
    s32 firstFlip, secondFlip;
    SmokeColumnState *state;

    state = (SmokeColumnState *)(timer + 1);
    state->pending += (0.099999994f + random_fraction() * 0.0879f) * gFrameTimeStep;
    if (state->pending > 1.0f) {
        f32 speedScale;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x73;
        packet.fadeRate = 2;
        packet.flags = 0x80DE07;
        packet.primMode = 8;
        packet.envMode = 6;
        packet.updateCallback = 0x19;
        packet.expiredCallback = -1;
        sway.phase[0] = 0;
        sway.phase[1] = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.resizeTime = 0x73;
        packet.red = 0x24;
        packet.green = 0x22;
        packet.blue = 0x11;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x7B;
        packet.green2 = 0x93;
        packet.blue2 = 0xAA;
        packet.intensity = 0xFF;
        packet.resizeRate = 1.022418f;
        packet.position = state->position;
        speedScale = 0.001f;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        packet.velocity.x = 0.0f;
        packet.velocity.y = 0.0f;
        packet.velocity.z = 0.0f;
        do {
            sway.phaseStep[0] = (u32)random_u32() % 5U + 4;
            sway.phaseStep[1] = (u32)random_u32() % 5U + 4;
            sway.amplitude[0] = random_fraction() * 13.0f;
            sway.amplitude[1] = random_fraction() * 13.0f;
            packet.gravity = (random_fraction() * 40.0f + 68.0f) * speedScale;
            packet.flags &= ~0xC0;
            firstFlip = (random_u32() & 1) ? 0x80 : 0;
            if (random_u32() & 1) secondFlip = 0x40;
            else secondFlip = 0;
            packet.flags = (u32)packet.flags | (u32)(secondFlip | firstFlip);
            packet.alpha = (u32)random_u32() % 156U + 0x64;
            packet.timer = (u32)random_u32() % 34U + 0x8D;
            packet.halfWidth = packet.halfHeight = random_fraction() * 71.0f + 80.0f;
            result = sprite_effect_create_with_ground(&packet, 1, NULL, sizeof(sway), timer->eventKey, timer->link.group);
            if (result != NULL) memcpy(result + 1, &sway, sizeof(sway));
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}

void sprite_apply_horizontal_sway(void *, void *, u8 *, u8 *);

s32 smoke_column_sprite_sway(SpriteEffect *sprite, Vec3f *previousPosition) {
    SmokeColumnSway *motion = (SmokeColumnSway *)(sprite + 1);

    sprite_apply_horizontal_sway(sprite, motion->amplitude, motion->phase, motion->phaseStep);
    return 1;
}

void distant_blast_timer_create(void) {
    u8 *timer;
    f32 delay;

    delay = 10.0f;
    timer = timer_callback_object_create(0x12C, -1, 0x35, -1, 0, 0, 4, 0xFF, 1);
    if (timer != 0) {
        memcpy(timer + 0x28, &delay, 4);
    }
}

typedef struct DistantBlastTimer {
    u8 unk_0[0x28];
    f32 delay;
} DistantBlastTimer;

void distant_blast_create();

void distant_blast_timer_update(DistantBlastTimer *timer) {
    timer->delay -= gFrameTimeStep;
    if (timer->delay < 0.0f) {
        timer->delay = (random_fraction() * 337.0f) + 201.0f;
        distant_blast_create(timer);
    }
}
typedef struct BlastModelTypes {
    s32 first;
    s32 second;
} BlastModelTypes;

void effect_send_event(BlastModelTypes *, s32, s32, u8);
void distant_blast_dust_create(void);
void distant_blast_debris_create(void);

void distant_blast_create(void) {
    BlastModelTypes modelTypes = { 25, 72 };
    RumbleEffectParams rumble;
    WeightedZone *active;

    effect_send_event(&modelTypes, 2, 0, 0x1B);
    camera_shake_effect_create(0, gPlayerViewLastIndexByte, 0, 0xFF, 1);
    rumble.flags = 1;
    rumble.timer = (random_u32() % 21U) + 0x14;
    rumble.viewMask = 1;
    rumble.strength = (random_u32() % 6U) + 3;
    rumble.updateCallback = -1;
    rumble_effect_create(&rumble, 0, 0xFF, 1);
    active = gWeightedZones;
    if (active != NULL) {
        distant_blast_dust_create();
        active = gWeightedZones;
    }
    if (active != NULL) {
        distant_blast_debris_create();
    }
    sound_play_with_pan(0x4C8, 0x7FFF, 0x40,
                   (s16)(0x200 - (random_u32() & 0x400)), 0);
    sound_play_with_pan(0x4CD, 0x5DC0, 0x40,
                   (s16)(0x200 - (random_u32() & 0x400)), 0);
}

typedef struct BlastSourceRates {
    f32 baseRate;
    f32 rateRange;
    f32 pending;
} BlastSourceRates;

void distant_blast_dust_create(void) {
    u8 *timer;
    BlastSourceRates rates;

    rates.baseRate = 1.2e-07f;
    rates.rateRange = 3.2e-07f;
    rates.pending = 0.0f;
    timer = timer_callback_object_create((s16) ((random_u32() % 41U) + 0x1E), -1, 0x33, -1, 1, 0, 0xC, 0xFF, 1);
    if (timer != 0) {
        memcpy(timer + 0x28, &rates, 0xC);
    }
}
Vec3f *camera_get_position(s32);

void distant_blast_dust_update(TimedEffect *timer) {
    f32 *rates;
    f32 *cameraPosition;
    WeightedZone *node;
    s32 sourceTimer;
    f32 source[6];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 selection;
    f32 weight;
    f32 distanceSquared;

    cameraPosition = (f32 *)camera_get_position(gPlayerViewLastIndex);
    rates = (f32 *)(timer + 1);
    rates[2] += (rates[0] + random_fraction() * rates[1]) * gFrameTimeStep * gWeightedZoneArea;
    for (; rates[2] > 1.0f; rates[2] -= 1.0f) {
        selection = random_fraction() * gWeightedZoneArea;
        node = gWeightedZones;
        weight = node->area;
        while (weight < selection) {
            node = node->next;
            selection -= weight;
            weight = node->area;
        }
        zone_random_point(node->zone, source);
        dx = source[0] - cameraPosition[0];
        dy = source[1] - cameraPosition[1];
        dz = source[2] - cameraPosition[2];
        distanceSquared = dx * dx + dy * dy + dz * dz;
        if (distanceSquared < 3240000.0f) {
            source[3] = 0.31712f;
            source[4] = 1.04651f;
            source[5] = 0.0f;
            sourceTimer = (s32)timer_callback_object_create((s16)((random_u32() % 13U) + 5),
                                  -1, 0x34, -1, 1, 0, 0x18,
                                  timer->eventKey, timer->link.group);
            if (sourceTimer == 0) {
                continue;
            }
            memcpy(sourceTimer + 0x28, source, 0x18);
        }
    }
}
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void distant_blast_dust_source_update(TimedEffect *timer) {
    f32 *source;

    source = (f32 *)(timer + 1);
    source[5] += (source[3] + random_fraction() * source[4]) * gFrameTimeStep;
    if (source[5] > 1.0f) {
        SpriteEffectParams descriptor;
        u8 *sprite;
        f32 verticalDamping;
        s32 flip;
        f32 yaw;
        f32 pitch;

        descriptor.texture = 0x16;
        descriptor.modes = 0xE01;
        descriptor.geometrySet = 0x200005;
        descriptor.geometryClear = 0;
        descriptor.frame = 0;
        descriptor.frameSpeed = 0;
        descriptor.flags = 0x801E05;
        descriptor.primMode = 3;
        descriptor.envMode = 3;
        descriptor.updateCallback = 0x1A;
        descriptor.expiredCallback = -1;
        descriptor.offset.x = 0.0f;
        descriptor.offset.y = 0.0f;
        descriptor.offset.z = 0.0f;
        descriptor.gravity = 0.0f;
        descriptor.colorAlpha = 0xFF;
        descriptor.intensity = 0xFF;
        descriptor.fadeTime = 0x1E;
        descriptor.fadeRate = 8;
        descriptor.velocity.x = 0.0f;
        descriptor.velocity.z = 0.0f;
        do {
            verticalDamping = 0.9701f;
            descriptor.resizeTime = descriptor.timer = (random_u32() & 0xF) + 0x28;
            descriptor.alpha = random_u32() % 119U + 100;
            descriptor.halfWidth = descriptor.halfHeight = random_fraction() * 59.0f + 80.0f;
            descriptor.resizeRate = (random_fraction() * 3727.0f + 99979.0f) * 0.00001f;
            descriptor.flags &= ~0xC0;
            flip = (random_u32() & 1) ? 0x80 : 0;
            descriptor.flags |= ((random_u32() & 1) ? 0x40 : 0) | flip;
            descriptor.red2 = 0x44;
            descriptor.green2 = 0x3C;
            descriptor.blue2 = 0x27;
            descriptor.red = 0xF;
            descriptor.green = 0x11;
            descriptor.blue = 5;
            yaw = random_fraction();
            pitch = random_fraction();
            vector_from_yaw_pitch(yaw * 6.2831855f, pitch * 6.2831855f, random_fraction() * 20.0f, &descriptor.position.x);
            descriptor.position.x += source[0];
            descriptor.position.y += source[1];
            descriptor.position.z += source[2];
            descriptor.velocity.y = (random_fraction() * 471.0f + -1242.0f) * 0.01f;
            sprite = sprite_effect_create(&descriptor, 0, 4, timer->eventKey, timer->link.group);
            if (sprite != NULL) {
                memcpy(sprite + 0xA8, &verticalDamping, 4);
            }
            source[5] -= 1.0f;
        } while (source[5] > 1.0f);
    }
}
void distant_blast_debris_create(void) {
    u8 *timer;
    BlastSourceRates rates;

    rates.baseRate = 2e-07f;
    rates.rateRange = 1.5e-07f;
    rates.pending = 0.0f;
    timer = timer_callback_object_create((s16) ((random_u32() % 26U) + 5), -1, 0x36, -1, 1, 0, 0xC, 0xFF, 1);
    if (timer != 0) {
        memcpy(timer + 0x28, &rates, 0xC);
    }
}
typedef union {
    f32 words[15];
    s32 integers[15];
    u8 bytes[0x3C];
} BlastDebrisSourcePacket;

void distant_blast_debris_update(TimedEffect *timer) {
    f32 *rates;
    f32 *cameraPosition;
    WeightedZone *node;
    s32 sourceTimer;
    BlastDebrisSourcePacket source;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 selection;
    f32 weight;

    cameraPosition = (f32 *)camera_get_position(gPlayerViewLastIndex);
    rates = (f32 *)(timer + 1);
    rates[2] += (rates[0] + random_fraction() * rates[1]) * gFrameTimeStep * gWeightedZoneArea;
    for (; rates[2] > 1.0f; rates[2] -= 1.0f) {
        selection = random_fraction() * gWeightedZoneArea;
        node = gWeightedZones;
        weight = node->area;
        while (weight < selection) {
            node = node->next;
            selection -= weight;
            weight = node->area;
        }
        zone_random_point(node->zone, source.words);
        dx = source.words[0] - cameraPosition[0];
        dy = source.words[1] - cameraPosition[1];
        dz = source.words[2] - cameraPosition[2];
        if (dx * dx + dy * dy + dz * dz < 1960000.0f) {
            source.words[3] = 0.19324f;
            source.words[4] = 0.31401f;
            source.words[5] = 0.0f;
            source.words[6] = 99999.9f;
            source.integers[12] = 0;
            source.bytes[0x34] = 0;
            source.bytes[0x35] = 0;
            source.integers[14] = 0;
            sourceTimer = (s32)timer_callback_object_create((s16)((random_u32() % 13U) + 5),
                                  -1, 0x37, -1, 1, 0, 0x3C,
                                  timer->eventKey, timer->link.group);
            if (sourceTimer == 0) {
                continue;
            }
            memcpy(sourceTimer + 0x28, &source, 0x3C);
        }
    }
}

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

typedef struct BlastDebrisSource {
    u8 type;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    f32 source[6];
} BlastDebrisSource;

void distant_blast_debris_source_update(BlastDebrisSource *timer) {
    f32 *source;

    source = timer->source;
    source[5] += (source[3] + random_fraction() * source[4]) * gFrameTimeStep;
    if (source[5] > 1.0f) {
        ModelEffectParams particle;
        u8 *model;
        // RULE-EXCEPTION: uninitialised read, the reference passes sp+0x88 to memcpy (0x150E9484 addiu $s7,$sp,0x88; 0x150E96AC or $a1,$s7) and never stores 0x88..0xA3; zeroing it scores 2122
        f32 extra[7];
        f32 yawRoll, pitchRoll;
        s32 index;

        particle.groundOffset = 0.0f;
        particle.bounce = 1.0f;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x49E8;
        particle.velocity.x = 0.0f;
        particle.velocity.y = 0.0f;
        particle.velocity.z = 0.0f;
        particle.rotationSpeed.y = 0.0f;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback2 = 0;
        particle.groundCallback = 0;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 2;
        particle.lightMode = 2;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        do {
            // RULE-EXCEPTION: % 1U, the reference keeps the zero index in a register (0x150E9534 or $s1,$zero,$zero; 0x150E9554 sll $t4,$s1,2); index = 0 after the call scores 3148
            index = random_u32() % 1U;
            particle.modelIndex = gBlastDebrisModelIds[index];
            particle.xzScale = particle.yScale =
                gBlastDebrisScales[index] * ((random_fraction() * 351.0f) + 400.0f) * 0.001f;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.gravity = ((random_fraction() * 423.0f) + -1401.0f) * 0.001f;
            random_u32();
            particle.timer = 100;
            particle.rotationSpeed.x = ((random_fraction() * 27374.0f) + -13687.0f) * 0.001f;
            particle.rotationSpeed.z = ((random_fraction() * 27374.0f) + -13687.0f) * 0.001f;
            yawRoll = random_fraction();
            pitchRoll = random_fraction();
            vector_from_yaw_pitch(yawRoll * 6.2831855f, pitchRoll * 6.2831855f,
                          random_fraction() * 50.0f, &particle.position.x);
            particle.position.x += source[0];
            particle.position.y += source[1];
            particle.position.z += source[2];
            particle.updateCallback = 8;
            model = model_effect_create(&particle, 3, 0xFF, 0x1C, timer->eventKey, timer->group);
            if (model != NULL) {
                memcpy(model + 0x170, extra, 0x1C);
            }
            source[5] -= 1.0f;
        } while (source[5] > 1.0f);
    }
}
typedef struct HeightMarkModel {
    u8 type;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x2B];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_44[0x12C];
    f32 markHeight;
    s32 markSelector;
    u8 triangleData;
} HeightMarkModel;

s32 model_effect_move(void *);

s32 model_effect_move_and_test_mark_height(HeightMarkModel *model) {
    s32 angleRoll;
    QuadEffectParams mark;
    f32 size;
    f32 *markHeight;

    model_effect_move(model);
    markHeight = &model->markHeight;
    if (model->y < *markHeight) {
        if ((((s32 *)markHeight)[1] & 0x1F) == 0xA) {
            size = random_fraction() * 20.0f + 20.0f;
            mark.texture = 0xB;
            mark.flags = 0x9701;
            mark.timer = 100;
            mark.callbackSet = 0;
            mark.frame = 0;
            mark.frameSpeed = 0;
            mark.alpha = 0xFF;
            mark.intensity = 0xFF;
            mark.red = 0xFF;
            mark.green = 0xFF;
            mark.blue = 0xFF;
            mark.colorAlpha = 0xFF;
            mark.unk_18 = 0x3B0003;
            mark.unk_16 = 0;
            mark.unk_17 = 7;
            mark.fadeTime = 0x14;
            mark.fadeRate = 0xC;
            angleRoll = random_u32();
            quad_effect_create_on_triangle(&mark, 0, 0, (s32)(markHeight + 2),
                          model->x, *markHeight + 5.0f, model->z,
                          size, size, angleRoll & 0xFF, 0, 0,
                          model->eventKey, model->group);
        }
        return 0;
    }
    return 1;
}
