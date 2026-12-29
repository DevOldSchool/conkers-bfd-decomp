#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_113D60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_actor_classification_emitter.md
 */

typedef struct Game113D60Emission {
    f32 x, y, amplitudeX, amplitudeY;
    f32 phaseX, phaseY, speedX, speedY;
    f32 time, rate, remaining;
    Vec3f position;
    f32 scale;
    s16 duration, durationRange;
    u8 color;
} Game113D60Emission;
typedef struct Game113D60Effect {
    u8 pad0, kind;
    u8 pad2[0xA];
    u8 owner;
    u8 padD[0x1B];
    Game113D60Emission emission;
} Game113D60Effect;

typedef struct Game113D60Source {
    f32 chance;
    s8 start;
    s8 end;
    s8 motion;
    s16 duration;
    s16 durationRange;
    u8 color;
} Game113D60Source;

typedef void (*Game113D60MotionCallback)(Vec3f *, Vec3f *, Vec3f *, Game113D60Emission *);

typedef struct Game113D60Segment {
    Vec3f start;
    Vec3f end;
} Game113D60Segment;

/*
 * The object's const tables, 0x800A1190-0x800A12F8, in ROM order; its float literals follow them to 0x800A13E8.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */

/* Emission sources; zone_fire_tracer takes the row its caller names and has no bound of its own. Four rows are
 * what stands before the first line segment; their start, end and motion numbers stay inside the three
 * callback tables. */
const Game113D60Source D_800A1190[4] = {
    { 1.0f, -1, -1, -1, 300, 0, 0 },
    { 0.1f, 0, 0, 0, 120, 60, 0 },
    { 0.1f, 1, 0, 0, 80, 40, 1 },
    { 0.6f, 2, 1, 1, 100, 40, 0 },
};

/* Line segments on which func_150E6E34 (the first two) and func_150E6F18 (the other six) pick a start point.
 * The code reaches each segment only through its pointer in D_80088A3C, D_80088A40 or D_80088A44, so each is
 * written as an object of its own; the bytes would be the same for one array of eight. */
const Game113D60Segment D_800A11D0 = { { -2214.0f, 1150.0f, 4079.0f }, { -1230.0f, 1150.0f, 3722.0f } };
const Game113D60Segment D_800A11E8 = { { 261.0f, 1000.0f, 3971.0f }, { 1053.0f, 1000.0f, 4149.0f } };
const Game113D60Segment D_800A1200 = { { -5626.0f, 194.0f, 4084.0f }, { -6566.0f, 207.0f, 5929.0f } };
const Game113D60Segment D_800A1218 = { { -6566.0f, 207.0f, 5929.0f }, { -6830.0f, -231.0f, 8012.0f } };
const Game113D60Segment D_800A1230 = { { -6830.0f, -231.0f, 8012.0f }, { -6615.0f, -781.0f, 9425.0f } };
const Game113D60Segment D_800A1248 = { { 4176.0f, 214.0f, 4711.0f }, { 3843.0f, 240.0f, 6531.0f } };
const Game113D60Segment D_800A1260 = { { 3843.0f, 240.0f, 6531.0f }, { 3730.0f, -266.0f, 8330.0f } };
const Game113D60Segment D_800A1278 = { { 3730.0f, -266.0f, 8330.0f }, { 3603.0f, -866.0f, 9595.0f } };

/* Effect positions; func_150E81A8 reads rows 4 to 7 (it checks arg0 for those four values), so rows 0 to 3 are
 * not read. */
const Vec3f D_800A1290[8] = {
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
const u8 D_800A12F0[1] = { 7 };
const f32 D_800A12F4[1] = { 0.1f };

void func_150E6E34(Vec3f *arg0);
void func_150E6ED8(Vec3f *arg0);
void func_150E6F18(Vec3f *arg0);
void func_150E6FAC(f32 *arg0, Actor *arg1);
void func_150E70CC(f32 *arg0, f32 *arg1);
void func_150E70EC(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Game113D60Emission *arg3);
void func_150E71E4(Vec3f *, Vec3f *, Vec3f *, struct Game113D60Emission *);

/*
 * The object's .data, 0x80088A20-0x80088A88 plus end-of-object padding to 0x80088A90: the tables below, then
 * the initializers of the local arrays in func_150E7290, screen_impact_mark_create, func_150E76D0 and distant_blast_create.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */

/* Start point, end point and motion callbacks, chosen by the start, end and motion members of a source. */
void (*D_80088A20[3])(Vec3f *) = { func_150E6E34, func_150E6ED8, func_150E6F18 };
void (*D_80088A2C[2])(Vec3f *, s32) = {
    (void (*)(Vec3f *, s32))func_150E6FAC,
    (void (*)(Vec3f *, s32))func_150E70CC,
};
Game113D60MotionCallback D_80088A34[2] = {
    (Game113D60MotionCallback)func_150E70EC,
    (Game113D60MotionCallback)func_150E71E4,
};
const Game113D60Segment *D_80088A3C = &D_800A11D0;
const Game113D60Segment *D_80088A40 = &D_800A11E8;
const Game113D60Segment *D_80088A44[6] = {
    &D_800A1200, &D_800A1218, &D_800A1230, &D_800A1248, &D_800A1260, &D_800A1278,
};

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

void zone_fire_tracer(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    const Game113D60Source *source;
    Vec3f end;
    Vec3f start;
    Vec3f delta;
    Game113D60Emission emission;
    TimedEffect *result;

    if ((arg0 != 0) && ((gCutsceneState[0] != 1) || (gCutsceneIndex[0] != 9))) {
        source = &D_800A1190[arg3];
        if ((random_fraction() < source->chance) && (source->start != -1)) {
            if (source->end != -1) {
                D_80088A2C[source->end](&end, arg0);
            } else {
                end.x = 0.0f;
                end.y = 0.0f;
                end.z = 0.0f;
            }
            if (source->start != -1) {
                D_80088A20[source->start](&start);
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
                    D_80088A34[source->motion](&start, &end, &delta, &emission);
                } else {
                    emission.x = 0.0f;
                    emission.amplitudeX = 0.0f;
                    emission.phaseX = 0.0f;
                    emission.y = 0.0f;
                    emission.amplitudeY = 0.0f;
                    emission.phaseY = 0.0f;
                }
                emission.rate = random_fraction() * 0.15f + 0.2f;
                emission.remaining = 0.0f;
                emission.position = start;
                emission.time = 0.0f;
                emission.scale = (random_fraction() * 100.0f + 150.0f) * 0.1f;
                emission.duration = source->duration;
                emission.durationRange = source->durationRange;
                emission.color = source->color;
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
void *func_150E5FD0(Vec3f *, Vec3f *, f32, f32, f32, u8, s32, u8, u8, s16, s8);

void tracer_stream_update(Game113D60Effect *arg0) {
    Game113D60Emission *emission;
    f32 inverse;
    f32 time;
    f32 timeStep;
    f32 phaseStepX;
    f32 phaseStepY;
    f32 speedX;
    f32 speedY;
    f32 factor;
    f32 period;
    Vec3f direction;
    f32 phaseX;
    f32 phaseY;
    f32 sineX;
    f32 sineY;
    f32 randomX;
    f32 randomY;
    u32 randomDuration;
    s32 randomColor;

    emission = &arg0->emission;
    arg0->emission.remaining += arg0->emission.rate * gFrameTimeStep;
    if (arg0->emission.remaining > 1.0f) {
        inverse = 1.0f / emission->remaining;
        factor = 0.1f;
        time = emission->time + gFrameTimeStep;
        timeStep = time * inverse;
        speedX = emission->speedX * gFrameTimeStep;
        speedY = emission->speedY * gFrameTimeStep;
        phaseX = emission->phaseX;
        phaseY = emission->phaseY;
        phaseStepX = speedX * inverse;
        phaseStepY = speedY * inverse;
        do {
            sineX = sinf(phaseX);
            sineY = sinf(phaseY);
            vector_from_yaw_pitch(emission->x + sineX * emission->amplitudeX,
                emission->y + sineY * emission->amplitudeY, 5.0f, &direction);
            randomX = random_fraction();
            randomY = random_fraction();
            randomColor = random_u32();
            randomDuration = random_u32();
            func_150E5FD0(&emission->position, &direction, emission->scale,
                (randomX * 300.0f + 100.0f) * factor,
                (randomY * 700.0f + 300.0f) * factor,
                arg0->owner, arg0->kind, emission->color,
                (u32)randomColor % 86U + 0xAA,
                randomDuration % (u32)(emission->durationRange + 1) + emission->duration, -1);
            phaseX += phaseStepX;
            phaseY += phaseStepY;
            time -= timeStep;
            emission->remaining -= 1.0f;
        } while (emission->remaining > 1.0f);
        period = 6.2831855f;
        emission->phaseX = math_wrap_range(phaseX, period, 0.0f);
        emission->phaseY = math_wrap_range(phaseY, period, 0.0f);
        emission->time = time;
    }
}

void func_150E6E34(Vec3f *arg0) {
    const Game113D60Segment *segment;

    if (random_fraction() < 0.56322235f) {
        segment = D_80088A3C;
    } else {
        segment = D_80088A40;
    }
    {
        f32 r = random_fraction();

        arg0->x = (segment->end.x - segment->start.x) * r + segment->start.x;
        arg0->y = (segment->end.y - segment->start.y) * r + segment->start.y;
        arg0->z = (segment->end.z - segment->start.z) * r + segment->start.z;
    }
}
void zone_random_point(Zone *, f32 *);

void func_150E6ED8(Vec3f *arg0) {
    zone_random_point(D_800D9A20[random_u32() & 1], &arg0->x);
}
void func_150E6F18(Vec3f *arg0) {
    const Game113D60Segment *segment = D_80088A44[random_u32() % 6U];
    f32 t = random_fraction();

    arg0->x = (segment->end.x - segment->start.x) * t + segment->start.x;
    arg0->y = (segment->end.y - segment->start.y) * t + segment->start.y;
    arg0->z = (segment->end.z - segment->start.z) * t + segment->start.z;
}
s32 attached_effect_find();

void func_150E6FAC(f32 *arg0, Actor *arg1) {
    AttachedEffect *model;

    if (attached_effect_find(arg1->attachedEffects, 0x16, &model) != 0) {
        ActorVelocityEffect *node;
        f32 radius;
        s16 angle;
        f32 cosine;
        f32 sine;

        radius = random_fraction() * 100.0f + 80.0f;
        angle = random_u32() & 0xFF;
        cosine = effect_cos_byte(angle - 0x40);
        sine = effect_cos_byte(angle);
        node = model->object;
        arg0[0] = arg1->x_position + node->backwards.x * -80.0f + cosine * radius;
        arg0[1] = arg1->y_position + node->backwards.y * -80.0f + 100.0f;
        arg0[2] = arg1->z_position + node->backwards.z * -80.0f + sine * radius;
    } else {
        arg0[0] = arg1->x_position;
        arg0[1] = arg1->y_position;
        arg0[2] = arg1->z_position;
    }
}
void func_150E70CC(f32 *arg0, f32 *arg1) {
    arg0[0] = arg1[5];
    arg0[1] = arg1[6];
    arg0[2] = arg1[7];
}
/* Call context: math_atan2: unique active project prototype */
f32 math_atan2(f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_150E70EC(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Game113D60Emission *arg3) {
    f32 temp_ft4;
    f32 temp_fv1;

    arg3->x = math_atan2(arg2->x, arg2->z);
    arg3->amplitudeX = (f32) (random_fraction() * 0.09f);
    arg3->phaseX = (f32) (random_fraction() * 6.2831855f);
    arg3->speedX = (f32) (random_fraction() * 0.5f);
    temp_fv1 = arg2->x;
    temp_ft4 = arg2->z;
    arg3->y = (math_atan2(sqrtf((temp_fv1 * temp_fv1) + (temp_ft4 * temp_ft4)), arg2->y) - 1.5707964f);
    arg3->amplitudeY = (f32) (random_fraction() * 0.07f);
    arg3->phaseY = (f32) (random_fraction() * 6.2831855f);
    arg3->speedY = (f32) (random_fraction() * 0.5f);
}

void func_150E71E4(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Game113D60Emission *arg3) {
    arg3->x = math_atan2(arg2->x, arg2->z);
    arg3->amplitudeX = (f32) 0.47123894f;
    arg3->phaseX = (f32) (random_fraction() * 6.2831855f);
    arg3->speedX = (f32) (random_fraction() * 0.2f);
    arg3->y = (f32) -0.5654867f;
    arg3->amplitudeY = (f32) 0.31415927f;
    arg3->phaseY = (f32) (random_fraction() * 6.2831855f);
    arg3->speedY = (f32) (random_fraction() * 0.15f);
}

void sound_play_with_pan(s32, s32, s32, s32, s32);
void screen_impact_mark_create(void *, f32, s16, u8, u8, u8, s16, s16, s32, s32, u8, s32);
void func_150E76D0(f32, s16, u8, u8, u8, s16, s16, s32, s32, u8, s32);
void *camera_shake_effect_create(u8, u8, void *, u8, s32);
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);

void func_150E7290(s32 arg0, s32 arg1, s32 group) {
    if (random_fraction() < 0.0042f) {
        s32 pair[2] = { 4, 5 };
        f32 position[2];
        Game205C90EffectParams event;
        s32 choice;
        s32 flags4;
        s32 flags2;
        u32 random;
        f32 scale;

        if (random_fraction() < 0.75000006f) {
            position[0] = random_fraction() * 300.0f + -150.0f;
            position[1] = random_fraction() * 200.0f + -100.0f;
            scale = random_fraction();
            random = random_u32();
            choice = random_u32() & 1;
            if (choice) flags2 = 2;
            else flags2 = 0;
            if (random_u32() & 1) flags4 = 4;
            else flags4 = 0;
            screen_impact_mark_create(position, (scale * 150.0f + 200.0f) * 0.1f,
                (s16)(random % 201U + 0x1F4), (u8)(flags4 | flags2) | 9,
                (random_u32() % 26U + 0x64), 0xFF, 0x40, 3,
                (s32)pair, 2, *((u8 *)&arg1 + 3), group);
        } else {
            scale = random_fraction();
            flags4 = random_u32();
            func_150E76D0((scale * 100.0f + 150.0f) * 0.1f,
                (s16)(flags4 % 201U + 0x1F4), 9,
                (u8)(random_u32() % 26U + 0x64), 0xFF, 0x40, 3,
                (s32)pair, 2, *((u8 *)&arg1 + 3), group);
        }
        sound_play_with_pan(0x360, 0x7FFF, 0, 0, 0);
        camera_shake_effect_create(1, *((u8 *)&arg0 + 3), 0, *((u8 *)&arg1 + 3), group);
        event.flags = 1;
        event.timer = random_u32() % 26U + 0x19;
        event.viewMask = 1;
        event.strength = random_u32() % 6U + 3;
        event.updateCallback = -1;
        rumble_effect_create(&event, 0, 0xFF, 0);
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

typedef struct Game114740Position {
    f32 x, y;
} Game114740Position;

typedef struct Game114740Rectangle {
    Game114740Position position;
    f32 halfWidth, halfHeight;
    s8 texture, unk_11;
    s16 timer;
    u16 flags;
    s16 fadeTime, fadeRate;
    u8 eventCallback, envRed, envGreen, envBlue, envAlpha;
    u8 primRed, primGreen, primBlue, primAlpha, unk_23;
    s32 renderFlags, geometrySet, geometryClear, renderMode;
    s32 combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode, unk_42[2], view, unk_45[3];
    f32 scaleS, scaleT, offsetS, offsetT;
} Game114740Rectangle;

void screen_impact_mark_create(void *arg0, f32 arg1, s16 lifetime, u8 arg3, u8 envAlpha,
                   u8 arg5, s16 fadeTime, s16 fadeRate, s32 arg8, s32 arg9,
                   u8 arg10, s32 group) {
    Game114740Position *position;
    Game114740Rectangle rectangle;
    u8 kinds[1] = { 0x44 };

    position = arg0;
    rectangle.position = *position;
    rectangle.halfWidth = arg1;
    rectangle.halfHeight = arg1;
    rectangle.texture = kinds[0];
    rectangle.timer = lifetime;
    rectangle.flags = arg3 | 0x40;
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
    rectangle.unk_23 = arg5;
    rectangle.renderFlags = 1;
    rectangle.geometrySet = 0;
    rectangle.geometryClear = 0;
    rectangle.primMode = 0;
    rectangle.envMode = 0xA;
    rectangle.renderMode = 7;
    rectangle.combineMode = 0x3C;
    rectangle.renderFlags2 = 0x80;
    rectangle.renderFlags3 = 0x20;
    screen_effect_create(&rectangle, 0, arg8, arg9, 0, arg10, group);
}

void func_150E76D0(f32 arg0, s16 lifetime, u8 arg2, u8 envAlpha, u8 arg4,
                   s16 fadeTime, s16 fadeRate, s32 arg7, s32 arg8, u8 arg9, s32 group) {
    s32 random;
    ScreenEffectParams rectangle;
    u8 selector;

    random = random_u32();
    selector = random & 3;
    rectangle.halfHeight = arg0;
    rectangle.halfWidth = arg0;
    rectangle.timer = lifetime;
    rectangle.flags = arg2 & 0xFFF9;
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
    rectangle.intensity = arg4;
    rectangle.renderFlags = 1;
    rectangle.geometrySet = 0;
    rectangle.geometryClear = 0;
    rectangle.primMode = 0;
    rectangle.envMode = 0xA;
    rectangle.renderMode = 7;
    rectangle.combineMode = 0x3C;
    rectangle.renderFlags2 = 0x80;
    rectangle.renderFlags3 = 0x20;
    switch (selector) {
    case 0:
    case 1: {
        s32 horizontal[3] = { 0x48, 0x49, 0x4A };

        rectangle.texture = horizontal[random_u32() % 3U];
        rectangle.y = random_fraction() * 160.0f + -80.0f;
        switch (selector) {
        case 0:
            rectangle.flags |= 2;
            rectangle.x = 145.0f - arg0;
            break;
        case 1:
            rectangle.x = arg0 - 145.0f;
            break;
        }
    } break;
    case 2:
    case 3: {
        s32 vertical[3] = { 0x45, 0x46, 0x47 };

        rectangle.texture = vertical[random_u32() % 3U];
        rectangle.x = random_fraction() * 260.0f + -130.0f;
        switch (selector) {
        case 2:
            rectangle.flags |= 4;
            rectangle.y = 110.0f - arg0;
            break;
        case 3:
            rectangle.y = arg0 - 110.0f;
            break;
        }
    } break;
    }
    screen_effect_create(&rectangle, 0, arg7, arg8, 0, arg9, group);
}

typedef struct Game114B80CurveHeader {
    f32 rate, pending;
    s16 count, index;
} Game114B80CurveHeader;

void camera_shake(Camera *, s32, s32);
f32 cubic_weight_0(f32);
f32 cubic_weight_1(f32);
f32 cubic_weight_2(f32);
f32 cubic_weight_3(f32);

/* The payload of the curve that screen_impact_marks_create draws: one point per step. */
typedef struct Game113D60CurvePayload {
    Game114B80CurveHeader header;
    u8 unk_0C[4];
    f32 points[1][2];
} Game113D60CurvePayload;

void *screen_impact_marks_create(s16 arg0, f32 rate, u8 arg2, s32 group) {
    TimedEffect *result;
    Game114B80CurveHeader header;
    Game205C90EffectParams cue;
    f32 points[4][2];
    f32 w0, w1, w2, w3;
    f32 *dst;
    s16 i;
    f32 t;
    f32 step;

    if (arg0 < 2) {
        return NULL;
    }
    camera_shake(&gCameras[gPlayerViewLastIndex], 0, 1);
    cue.flags = 1;
    cue.timer = random_u32() % 11U + 0x1E;
    cue.strength = 8;
    cue.updateCallback = -1;
    cue.viewMask = 1;
    rumble_effect_create(&cue, 0, 0xFF, 0);
    header.rate = rate;
    header.count = arg0;
    header.index = 0;
    header.pending = 0.0f;
    result = timer_callback_object_create_without_draw_callback(0x12C, -1, 0x10, 1, 0xC, arg0 * 8 + 0x10, arg2, group);
    if (result != NULL) {
        memcpy(result + 1, &header, 0xC);
        points[0][0] = -146.0f;
        points[0][1] = random_fraction() * 160.0f - 80.0f;
        points[1][0] = -50.0f;
        points[1][1] = random_fraction() * 160.0f - 80.0f;
        points[2][0] = 50.0f;
        points[2][1] = random_fraction() * 160.0f - 80.0f;
        points[3][0] = 146.0f;
        points[3][1] = random_fraction() * 160.0f - 80.0f;
        t = -1.0f;
        dst = ((Game113D60CurvePayload *)(result + 1))->points[0];
        for (i = 0; i < arg0; i++) {
            w2 = cubic_weight_2(t);
            w1 = cubic_weight_1(t);
            w0 = cubic_weight_0(t);
            w3 = cubic_weight_3(t);
            dst[i * 2] = w0 * points[0][0] + w1 * points[1][0] + w2 * points[2][0] + w3 * points[3][0];
            w2 = cubic_weight_2(t);
            w1 = cubic_weight_1(t);
            w0 = cubic_weight_0(t);
            w3 = cubic_weight_3(t);
            dst[i * 2 + 1] = w0 * points[0][1] + w1 * points[1][1] + w2 * points[2][1] + w3 * points[3][1];
            step = 3.0f / (f32)(arg0 - 1);
            t += step;
        }
    }
    return result;
}
typedef struct Game114B80PointQueue {
    f32 rate, pending;
    s16 count, index;
    u8 padC[4];
    f32 points[2];
} Game114B80PointQueue;

typedef struct Game114B80PointEffect {
    u8 pad0, group;
    u8 pad2[0xA];
    u8 mode;
    u8 padD;
    s16 lifetime;
    u8 pad10[0x18];
    Game114B80PointQueue queue;
} Game114B80PointEffect;

void screen_impact_marks_update(Game114B80PointEffect *arg0) {
    u8 flags;
    f32 fraction;
    f32 point[2];
    s32 flip1;
    s32 flip2;
    Game114B80PointQueue *queue;

    queue = &arg0->queue;
    arg0->queue.pending += arg0->queue.rate * gFrameTimeStep;
    while ((queue->pending > 1.0f) && (queue->index != queue->count)) {
        point[0] = queue->points[queue->index * 2];
        point[1] = queue->points[queue->index * 2 + 1];
        fraction = random_fraction();
        flip2 = (random_u32() & 1) ? 4 : 0;
        flip1 = (random_u32() & 1) ? 2 : 0;
        flags = flip1 | flip2;
        screen_impact_mark_create(point, fraction * 12.0f + 30.0f, 0x12C,
                      flags,
                      (u8)(u32)(random_fraction() * 25.0f + 100.0f),
                      0xFF, 1, 0xFF, 0, 0, arg0->mode, arg0->group);
        sound_play_with_pan(0x360, 0x7FFF, (u32)(point[0] * 0.43150684f + 64.0f) & 0xFF, 0, 0);
        queue->pending -= 1.0f;
        queue->index++;
    }
    if (queue->index >= queue->count) {
        arg0->lifetime = -1;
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

typedef struct GameE81A8Effect {
    s16 field00, field02, field04, field06;
    s32 field08, field0C;
    Vec3f position;
    f32 field1C, field20, field24, field28, field2C, field30;
    s32 field34, field38;
    f32 field3C, field40, field44, field48;
    s16 field4C, field4E, field50, field52, field54, field56;
    s8 field58;
} GameE81A8Effect;

void particle_spread_create(s16 *, u8, s32);

void func_150E81A8(u8 arg0, u8 arg1, s32 group) {
    Vec3f position;
    GameE81A8Effect effect;
    Game205C90EffectParams event;

    if (arg0 == 4 || arg0 == 5 || arg0 == 6 || arg0 == 7) {
        position = D_800A1290[arg0];
        position.y += 200.0f;
        explosion_light_create(&position.x, arg1, group);
        effect.field00 = 0;
        effect.field02 = 0xFF;
        effect.field04 = -0x40;
        effect.field06 = 0x4D;
        effect.field08 = 0xA;
        effect.field0C = 5;
        effect.position = position;
        effect.field1C = 252.0f;
        effect.field20 = 117.0f;
        effect.field24 = 308.0f;
        effect.field28 = 256.0f;
        effect.field34 = 4;
        effect.field38 = 7;
        effect.field4C = 0x19;
        effect.field4E = 0xF;
        effect.field50 = 0x64;
        effect.field52 = 0x64;
        effect.field54 = 0xC;
        effect.field56 = 0x14;
        effect.field58 = 0;
        effect.field2C = 699.0f;
        effect.field30 = 511.0f;
        effect.field3C = 27.0f;
        effect.field40 = 0.78200006f;
        effect.field44 = -0.93000007f;
        effect.field48 = 0.73f;
        particle_spread_create(&effect.field00, arg1, group);
        event.flags = 1;
        event.timer = ((u32)random_u32() % 11U) + 0x1E;
        event.strength = 8;
        event.updateCallback = -1;
        event.viewMask = 1;
        rumble_effect_create(&event, 0, 0xFF, 0);
    }
}

void smoke_column_create(void *arg0, s16 arg1, u8 arg2, s32 group) {
    struct {
        Vec3f header;
        f32 value;
    } packet;
    u8 *temp_v0;

    packet.header = *(Vec3f *)arg0;
    packet.value = 0.0f;
    temp_v0 = timer_callback_object_create(arg1 == -1 ? 0x12C : arg1, -1, 0x28, -1, arg1 == -1 ? 0 : 1, 0, 0x10,
        (s32)arg2, group);
    if (temp_v0 == 0) {
        return;
    }
    memcpy(temp_v0 + 0x28, &packet, 0x10);
}
typedef struct GameE8470Extension {
    s8 field0, field1, field2, field3;
    f32 field4, field8;
} GameE8470Extension;

typedef struct GameE8470State {
    Vec3f position;
    f32 pending;
} GameE8470State;

void smoke_column_update(TimedEffect *arg0) {
    SpriteEffect *result;
    SpriteEffectParams packet;
    GameE8470Extension extension;
    s32 firstFlip, secondFlip;
    GameE8470State *state;

    state = (GameE8470State *)(arg0 + 1);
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
        extension.field0 = 0;
        extension.field1 = 0;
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
            extension.field2 = (u32)random_u32() % 5U + 4;
            extension.field3 = (u32)random_u32() % 5U + 4;
            extension.field4 = random_fraction() * 13.0f;
            extension.field8 = random_fraction() * 13.0f;
            packet.gravity = (random_fraction() * 40.0f + 68.0f) * speedScale;
            packet.flags &= ~0xC0;
            firstFlip = (random_u32() & 1) ? 0x80 : 0;
            if (random_u32() & 1) secondFlip = 0x40;
            else secondFlip = 0;
            packet.flags = (u32)packet.flags | (u32)(secondFlip | firstFlip);
            packet.alpha = (u32)random_u32() % 156U + 0x64;
            packet.timer = (u32)random_u32() % 34U + 0x8D;
            packet.halfWidth = packet.halfHeight = random_fraction() * 71.0f + 80.0f;
            result = sprite_effect_create_with_ground(&packet, 1, NULL, 0xC, arg0->unk_0C, arg0->link.group);
            if (result != NULL) memcpy(result + 1, &extension, 0xC);
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}

void sprite_apply_horizontal_sway(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_150E8824(s32 arg0, s32 arg1) {
    sprite_apply_horizontal_sway(arg0, arg0 + 0xAC, arg0 + 0xA8, arg0 + 0xAA);
    return 1;
}

void distant_blast_timer_create(void) {
    u8 *object;
    f32 value;

    value = 10.0f;
    object = timer_callback_object_create(0x12C, -1, 0x35, -1, 0, 0, 4, 0xFF, 1);
    if (object != 0) {
        memcpy(object + 0x28, &value, 4);
    }
}

typedef struct Game115D70State {
    u8 pad0[0x28];
    f32 timer_28;
} Game115D70State;

void distant_blast_create();

void distant_blast_timer_update(Game115D70State *arg0) {
    arg0->timer_28 -= gFrameTimeStep;
    if (arg0->timer_28 < 0.0f) {
        arg0->timer_28 = (random_fraction() * 337.0f) + 201.0f;
        distant_blast_create(arg0);
    }
}
typedef struct Game115D70Pair {
    s32 first;
    s32 second;
} Game115D70Pair;

void effect_send_event(Game115D70Pair *, s32, s32, u8);
void distant_blast_dust_create(void);
void distant_blast_debris_create(void);

void distant_blast_create(void) {
    Game115D70Pair sp30 = { 25, 72 };
    Game205C90EffectParams sp28;
    WeightedZone *active;

    effect_send_event(&sp30, 2, 0, 0x1B);
    camera_shake_effect_create(0, gPlayerViewLastIndexByte, 0, 0xFF, 1);
    sp28.flags = 1;
    sp28.timer = (random_u32() % 21U) + 0x14;
    sp28.viewMask = 1;
    sp28.strength = (random_u32() % 6U) + 3;
    sp28.updateCallback = -1;
    rumble_effect_create(&sp28, 0, 0xFF, 1);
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

typedef struct Game115F30Packet {
    f32 field_0;
    f32 field_4;
    f32 field_8;
} Game115F30Packet;

void distant_blast_dust_create(void) {
    u8 *temp_v0;
    Game115F30Packet packet;

    packet.field_0 = 1.2e-07f;
    packet.field_4 = 3.2e-07f;
    packet.field_8 = 0.0f;
    temp_v0 = timer_callback_object_create((s16) ((random_u32() % 41U) + 0x1E), -1, 0x33, -1, 1, 0, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, &packet, 0xC);
    }
}
Vec3f *camera_get_position(s32);

void distant_blast_dust_update(TimedEffect *arg0) {
    f32 *state;
    f32 *reference;
    WeightedZone *node;
    s32 result;
    f32 packet[6];
    f32 dx;
    f32 dy;
    f32 dz;
    f32 selection;
    f32 weight;
    f32 distance;

    reference = (f32 *)camera_get_position(gPlayerViewLastIndex);
    state = (f32 *)(arg0 + 1);
    state[2] += (state[0] + random_fraction() * state[1]) * gFrameTimeStep * gWeightedZoneArea;
    for (; state[2] > 1.0f; state[2] -= 1.0f) {
        selection = random_fraction() * gWeightedZoneArea;
        node = gWeightedZones;
        weight = node->area;
        while (weight < selection) {
            node = node->next;
            selection -= weight;
            weight = node->area;
        }
        zone_random_point(node->zone, packet);
        dx = packet[0] - reference[0];
        dy = packet[1] - reference[1];
        dz = packet[2] - reference[2];
        distance = dx * dx + dy * dy + dz * dz;
        if (distance < 3240000.0f) {
            packet[3] = 0.31712f;
            packet[4] = 1.04651f;
            packet[5] = 0.0f;
            result = (s32)timer_callback_object_create((s16)((random_u32() % 13U) + 5),
                                  -1, 0x34, -1, 1, 0, 0x18,
                                  arg0->unk_0C, arg0->link.group);
            if (result == 0) {
                continue;
            }
            memcpy(result + 0x28, packet, 0x18);
        }
    }
}
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void distant_blast_dust_source_update(TimedEffect *arg0) {
    f32 *state;

    state = (f32 *)(arg0 + 1);
    state[5] += (state[3] + random_fraction() * state[4]) * gFrameTimeStep;
    if (state[5] > 1.0f) {
        SpriteEffectParams descriptor;
        u8 *result;
        f32 spin;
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
            spin = 0.9701f;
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
            descriptor.position.x += state[0];
            descriptor.position.y += state[1];
            descriptor.position.z += state[2];
            descriptor.velocity.y = (random_fraction() * 471.0f + -1242.0f) * 0.01f;
            result = sprite_effect_create(&descriptor, 0, 4, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 0xA8, &spin, 4);
            }
            state[5] -= 1.0f;
        } while (state[5] > 1.0f);
    }
}
void distant_blast_debris_create(void) {
    u8 *temp_v0;
    Game115F30Packet packet;

    packet.field_0 = 2e-07f;
    packet.field_4 = 1.5e-07f;
    packet.field_8 = 0.0f;
    temp_v0 = timer_callback_object_create((s16) ((random_u32() % 26U) + 5), -1, 0x36, -1, 1, 0, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, &packet, 0xC);
    }
}
typedef union {
    f32 words[15];
    s32 integers[15];
    u8 bytes[0x3C];
} Game115F30SpawnPacket;

void distant_blast_debris_update(TimedEffect *arg0) {
    f32 *state;
    f32 *reference;
    WeightedZone *node;
    s32 result;
    Game115F30SpawnPacket packet;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 selection;
    f32 weight;

    reference = (f32 *)camera_get_position(gPlayerViewLastIndex);
    state = (f32 *)(arg0 + 1);
    state[2] += (state[0] + random_fraction() * state[1]) * gFrameTimeStep * gWeightedZoneArea;
    for (; state[2] > 1.0f; state[2] -= 1.0f) {
        selection = random_fraction() * gWeightedZoneArea;
        node = gWeightedZones;
        weight = node->area;
        while (weight < selection) {
            node = node->next;
            selection -= weight;
            weight = node->area;
        }
        zone_random_point(node->zone, packet.words);
        dx = packet.words[0] - reference[0];
        dy = packet.words[1] - reference[1];
        dz = packet.words[2] - reference[2];
        if (dx * dx + dy * dy + dz * dz < 1960000.0f) {
            packet.words[3] = 0.19324f;
            packet.words[4] = 0.31401f;
            packet.words[5] = 0.0f;
            packet.words[6] = 99999.9f;
            packet.integers[12] = 0;
            packet.bytes[0x34] = 0;
            packet.bytes[0x35] = 0;
            packet.integers[14] = 0;
            result = (s32)timer_callback_object_create((s16)((random_u32() % 13U) + 5),
                                  -1, 0x37, -1, 1, 0, 0x3C,
                                  arg0->unk_0C, arg0->link.group);
            if (result == 0) {
                continue;
            }
            memcpy(result + 0x28, &packet, 0x3C);
        }
    }
}

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

typedef struct Game115F30Emitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[0x1B];
    f32 unk_28[6];
} Game115F30Emitter;

void distant_blast_debris_source_update(Game115F30Emitter *arg0) {
    f32 *state;

    state = arg0->unk_28;
    state[5] += (state[3] + random_fraction() * state[4]) * gFrameTimeStep;
    if (state[5] > 1.0f) {
        ModelEffectParams particle;
        u8 *result;
        // RULE-EXCEPTION: uninitialised read, the reference passes sp+0x88 to memcpy (0x150E9484 addiu $s7,$sp,0x88; 0x150E96AC or $a1,$s7) and never stores 0x88..0xA3; zeroing it scores 2122
        f32 extra[7];
        f32 random0, random1;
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
            particle.modelIndex = D_800A12F0[index];
            particle.xzScale = particle.yScale = D_800A12F4[index] * ((random_fraction() * 351.0f) + 400.0f) * 0.001f;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.gravity = ((random_fraction() * 423.0f) + -1401.0f) * 0.001f;
            random_u32();
            particle.timer = 100;
            particle.rotationSpeed.x = ((random_fraction() * 27374.0f) + -13687.0f) * 0.001f;
            particle.rotationSpeed.z = ((random_fraction() * 27374.0f) + -13687.0f) * 0.001f;
            random0 = random_fraction();
            random1 = random_fraction();
            vector_from_yaw_pitch(random0 * 6.2831855f, random1 * 6.2831855f,
                          random_fraction() * 50.0f, &particle.position.x);
            particle.position.x += state[0];
            particle.position.y += state[1];
            particle.position.z += state[2];
            particle.updateCallback = 8;
            result = model_effect_create(&particle, 3, 0xFF, 0x1C, arg0->unk_C, arg0->group);
            if (result != NULL) {
                memcpy(result + 0x170, extra, 0x1C);
            }
            state[5] -= 1.0f;
        } while (state[5] > 1.0f);
    }
}
typedef struct Game115F30Owner {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x2B];
    f32 field38;
    f32 field3C;
    f32 field40;
    u8 pad44[0x12C];
    f32 field170;
    s32 field174;
    u8 field178;
} Game115F30Owner;

s32 model_effect_move(void *);

s32 func_150E971C(Game115F30Owner *arg0) {
    s32 random;
    QuadEffectParams effect;
    f32 scale;
    f32 *timing;

    model_effect_move(arg0);
    timing = &arg0->field170;
    if (arg0->field3C < *timing) {
        if ((((s32 *)timing)[1] & 0x1F) == 0xA) {
            scale = random_fraction() * 20.0f + 20.0f;
            effect.texture = 0xB;
            effect.flags = 0x9701;
            effect.timer = 100;
            effect.callbackSet = 0;
            effect.frame = 0;
            effect.frameSpeed = 0;
            effect.alpha = 0xFF;
            effect.intensity = 0xFF;
            effect.red = 0xFF;
            effect.green = 0xFF;
            effect.blue = 0xFF;
            effect.colorAlpha = 0xFF;
            effect.unk_18 = 0x3B0003;
            effect.unk_16 = 0;
            effect.unk_17 = 7;
            effect.fadeTime = 0x14;
            effect.fadeRate = 0xC;
            random = random_u32();
            quad_effect_create_on_triangle(&effect, 0, 0, (s32)(timing + 2),
                          arg0->field38, *timing + 5.0f, arg0->field40,
                          scale, scale, random & 0xFF, 0, 0,
                          arg0->fieldC, arg0->group);
        }
        return 0;
    }
    return 1;
}
