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

/* Emission sources; func_150E68B0 takes the row its caller names and has no bound of its own. Four rows are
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

/* The kind and scale factor of the one particle type that func_150E93DC emits: it picks the entry with
 * random % 1. */
const u8 D_800A12F0[1] = { 7 };
const f32 D_800A12F4[1] = { 0.1f };

void func_150E6E34(Vec3f *arg0);
void func_150E6ED8(Vec3f *arg0);
void func_150E6F18(Vec3f *arg0);
void func_150E6FAC(f32 *arg0, struct127 *arg1);
void func_150E70CC(f32 *arg0, f32 *arg1);
void func_150E70EC(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Game113D60Emission *arg3);
void func_150E71E4(Vec3f *, Vec3f *, Vec3f *, struct Game113D60Emission *);

/*
 * The object's .data, 0x80088A20-0x80088A88 plus end-of-object padding to 0x80088A90: the tables below, then
 * the initializers of the local arrays in func_150E7290, func_150E75A0, func_150E76D0 and func_150E8930.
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
f32 func_150ADA68(void);

void func_150E68B0(s32 arg0, s32 arg1, s32 arg2, u8 arg3) {
    const Game113D60Source *source;
    Vec3f end;
    Vec3f start;
    Vec3f delta;
    Game113D60Emission emission;
    TimedEffect *result;

    if ((arg0 != 0) && ((D_800C35EA[0] != 1) || (D_800C35E8[0] != 9))) {
        source = &D_800A1190[arg3];
        if ((func_150ADA68() < source->chance) && (source->start != -1)) {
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
                emission.rate = func_150ADA68() * 0.15f + 0.2f;
                emission.remaining = 0.0f;
                emission.position = start;
                emission.time = 0.0f;
                emission.scale = (func_150ADA68() * 100.0f + 150.0f) * 0.1f;
                emission.duration = source->duration;
                emission.durationRange = source->durationRange;
                emission.color = source->color;
                result = timer_callback_object_create_without_draw_callback(func_150ADA68() * 70.0f + 30.0f, -1, 0xF, 1, 0xB, 0x44, 0xFF, 1);
                if (result != NULL) {
                    memcpy(result + 1, &emission, 0x44);
                }
            }
        }
    }
}

f32 func_15047D60(f32);
f32 func_15144528(f32, f32, f32);
void *func_150E5FD0(Vec3f *, Vec3f *, f32, f32, f32, u8, s32, u8, u8, s16, s8);

void func_150E6B84(Game113D60Effect *arg0) {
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
            sineX = func_15047D60(phaseX);
            sineY = func_15047D60(phaseY);
            func_151436B4(emission->x + sineX * emission->amplitudeX,
                emission->y + sineY * emission->amplitudeY, 5.0f, &direction);
            randomX = func_150ADA68();
            randomY = func_150ADA68();
            randomColor = func_150ADA20();
            randomDuration = func_150ADA20();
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
        emission->phaseX = func_15144528(phaseX, period, 0.0f);
        emission->phaseY = func_15144528(phaseY, period, 0.0f);
        emission->time = time;
    }
}

void func_150E6E34(Vec3f *arg0) {
    const Game113D60Segment *segment;

    if (func_150ADA68() < 0.56322235f) {
        segment = D_80088A3C;
    } else {
        segment = D_80088A40;
    }
    {
        f32 r = func_150ADA68();

        arg0->x = (segment->end.x - segment->start.x) * r + segment->start.x;
        arg0->y = (segment->end.y - segment->start.y) * r + segment->start.y;
        arg0->z = (segment->end.z - segment->start.z) * r + segment->start.z;
    }
}
void func_1514470C(struct178 *, f32 *);

void func_150E6ED8(Vec3f *arg0) {
    func_1514470C(D_800D9A20[func_150ADA20() & 1], &arg0->x);
}
void func_150E6F18(Vec3f *arg0) {
    const Game113D60Segment *segment = D_80088A44[func_150ADA20() % 6U];
    f32 t = func_150ADA68();

    arg0->x = (segment->end.x - segment->start.x) * t + segment->start.x;
    arg0->y = (segment->end.y - segment->start.y) * t + segment->start.y;
    arg0->z = (segment->end.z - segment->start.z) * t + segment->start.z;
}
s32 func_1514ECE0();

void func_150E6FAC(f32 *arg0, struct127 *arg1) {
    AttachedEffect *model;

    if (func_1514ECE0(arg1->attachedEffects, 0x16, &model) != 0) {
        Game1890A0Effect *node;
        f32 radius;
        s16 angle;
        f32 cosine;
        f32 sine;

        radius = func_150ADA68() * 100.0f + 80.0f;
        angle = func_150ADA20() & 0xFF;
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
    arg3->amplitudeX = (f32) (func_150ADA68() * 0.09f);
    arg3->phaseX = (f32) (func_150ADA68() * 6.2831855f);
    arg3->speedX = (f32) (func_150ADA68() * 0.5f);
    temp_fv1 = arg2->x;
    temp_ft4 = arg2->z;
    arg3->y = (math_atan2(sqrtf((temp_fv1 * temp_fv1) + (temp_ft4 * temp_ft4)), arg2->y) - 1.5707964f);
    arg3->amplitudeY = (f32) (func_150ADA68() * 0.07f);
    arg3->phaseY = (f32) (func_150ADA68() * 6.2831855f);
    arg3->speedY = (f32) (func_150ADA68() * 0.5f);
}

void func_150E71E4(Vec3f *arg0, Vec3f *arg1, Vec3f *arg2, Game113D60Emission *arg3) {
    arg3->x = math_atan2(arg2->x, arg2->z);
    arg3->amplitudeX = (f32) 0.47123894f;
    arg3->phaseX = (f32) (func_150ADA68() * 6.2831855f);
    arg3->speedX = (f32) (func_150ADA68() * 0.2f);
    arg3->y = (f32) -0.5654867f;
    arg3->amplitudeY = (f32) 0.31415927f;
    arg3->phaseY = (f32) (func_150ADA68() * 6.2831855f);
    arg3->speedY = (f32) (func_150ADA68() * 0.15f);
}

typedef struct Game114740Event {
    s8 flags;
    u8 pad1;
    s16 duration;
    s8 strength, viewMask, updateCallback;
    u8 pad7;
} Game114740Event;

void func_10010F30(s32, s32, s32, s32, s32);
void func_150E75A0(void *, f32, s16, u8, u8, u8, s16, s16, s32, s32, u8, s32);
void func_150E76D0(f32, s16, u8, u8, u8, s16, s16, s32, s32, u8, s32);
void *func_15164F0C(u8, u8, void *, u8, s32);
void *func_151D8868(void *, s32, u8, s32);

void func_150E7290(s32 arg0, s32 arg1, s32 group) {
    if (func_150ADA68() < 0.0042f) {
        s32 pair[2] = { 4, 5 };
        f32 position[2];
        Game114740Event event;
        s32 choice;
        s32 flags4;
        s32 flags2;
        u32 random;
        f32 scale;

        if (func_150ADA68() < 0.75000006f) {
            position[0] = func_150ADA68() * 300.0f + -150.0f;
            position[1] = func_150ADA68() * 200.0f + -100.0f;
            scale = func_150ADA68();
            random = func_150ADA20();
            choice = func_150ADA20() & 1;
            if (choice) flags2 = 2;
            else flags2 = 0;
            if (func_150ADA20() & 1) flags4 = 4;
            else flags4 = 0;
            func_150E75A0(position, (scale * 150.0f + 200.0f) * 0.1f,
                (s16)(random % 201U + 0x1F4), (u8)(flags4 | flags2) | 9,
                (func_150ADA20() % 26U + 0x64), 0xFF, 0x40, 3,
                (s32)pair, 2, *((u8 *)&arg1 + 3), group);
        } else {
            scale = func_150ADA68();
            flags4 = func_150ADA20();
            func_150E76D0((scale * 100.0f + 150.0f) * 0.1f,
                (s16)(flags4 % 201U + 0x1F4), 9,
                (u8)(func_150ADA20() % 26U + 0x64), 0xFF, 0x40, 3,
                (s32)pair, 2, *((u8 *)&arg1 + 3), group);
        }
        func_10010F30(0x360, 0x7FFF, 0, 0, 0);
        func_15164F0C(1, *((u8 *)&arg0 + 3), 0, *((u8 *)&arg1 + 3), group);
        event.flags = 1;
        event.duration = func_150ADA20() % 26U + 0x19;
        event.viewMask = 1;
        event.strength = func_150ADA20() % 6U + 3;
        event.updateCallback = -1;
        func_151D8868(&event, 0, 0xFF, 0);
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
    s8 texture, pad11;
    s16 lifetime;
    u16 flags;
    s16 fadeTime, fadeRate;
    u8 field1A, envRed, envGreen, envBlue, envAlpha;
    u8 primRed, primGreen, primBlue, primAlpha, field23;
    s32 renderFlags, geometrySet, geometryClear, renderMode;
    s32 combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode, pad42[2], view, pad45[3];
    f32 scaleS, scaleT, offsetS, offsetT;
} Game114740Rectangle;

void func_150E75A0(void *arg0, f32 arg1, s16 lifetime, u8 arg3, u8 envAlpha,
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
    rectangle.lifetime = lifetime;
    rectangle.flags = arg3 | 0x40;
    rectangle.fadeTime = fadeTime;
    rectangle.fadeRate = fadeRate;
    rectangle.field1A = 4;
    rectangle.envRed = 0xFF;
    rectangle.envGreen = 0xE6;
    rectangle.envBlue = 0xBE;
    rectangle.envAlpha = envAlpha;
    rectangle.primRed = 0xFF;
    rectangle.primGreen = 0xFF;
    rectangle.primBlue = 0xFF;
    rectangle.primAlpha = 0xFF;
    rectangle.field23 = arg5;
    rectangle.renderFlags = 1;
    rectangle.geometrySet = 0;
    rectangle.geometryClear = 0;
    rectangle.primMode = 0;
    rectangle.envMode = 0xA;
    rectangle.renderMode = 7;
    rectangle.combineMode = 0x3C;
    rectangle.renderFlags2 = 0x80;
    rectangle.renderFlags3 = 0x20;
    func_1515548C(&rectangle, 0, arg8, arg9, 0, arg10, group);
}

typedef struct Game114B80Rectangle {
    f32 x, y, halfWidth, halfHeight;
    s8 texture, pad11;
    s16 lifetime;
    u16 flags;
    s16 fadeTime, fadeRate;
    u8 field1A, envRed, envGreen, envBlue, envAlpha;
    u8 primRed, primGreen, primBlue, primAlpha, field23;
    s32 renderFlags, geometrySet, geometryClear, renderMode;
    s32 combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode, pad42[2], view, pad45[3];
    f32 scaleS, scaleT, offsetS, offsetT;
} Game114B80Rectangle;

void func_150E76D0(f32 arg0, s16 lifetime, u8 arg2, u8 envAlpha, u8 arg4,
                   s16 fadeTime, s16 fadeRate, s32 arg7, s32 arg8, u8 arg9, s32 group) {
    s32 random;
    Game114B80Rectangle rectangle;
    u8 selector;

    random = func_150ADA20();
    selector = random & 3;
    rectangle.halfHeight = arg0;
    rectangle.halfWidth = arg0;
    rectangle.lifetime = lifetime;
    rectangle.flags = arg2 & 0xFFF9;
    rectangle.fadeTime = fadeTime;
    rectangle.fadeRate = fadeRate;
    rectangle.field1A = 5;
    rectangle.envRed = 0xFF;
    rectangle.envGreen = 0xE6;
    rectangle.envBlue = 0xBE;
    rectangle.envAlpha = envAlpha;
    rectangle.primRed = 0xFF;
    rectangle.primGreen = 0xFF;
    rectangle.primBlue = 0xFF;
    rectangle.primAlpha = 0xFF;
    rectangle.field23 = arg4;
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

        rectangle.texture = horizontal[func_150ADA20() % 3U];
        rectangle.y = func_150ADA68() * 160.0f + -80.0f;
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

        rectangle.texture = vertical[func_150ADA20() % 3U];
        rectangle.x = func_150ADA68() * 260.0f + -130.0f;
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
    func_1515548C(&rectangle, 0, arg7, arg8, 0, arg9, group);
}

typedef struct Game114B80Cue {
    s8 kind;
    u8 pad1;
    s16 duration;
    s8 field4, field5, field6;
    u8 pad7;
} Game114B80Cue;

typedef struct Game114B80CurveHeader {
    f32 rate, pending;
    s16 count, index;
} Game114B80CurveHeader;

void func_1512D748(struct108 *, s32, s32);
f32 func_15142A80(f32);
f32 func_15142AC0(f32);
f32 func_15142B04(f32);
f32 func_15142B44(f32);

/* The payload of the curve that func_150E7994 draws: one point per step. */
typedef struct Game113D60CurvePayload {
    Game114B80CurveHeader header;
    u8 unk_0C[4];
    f32 points[1][2];
} Game113D60CurvePayload;

void *func_150E7994(s16 arg0, f32 rate, u8 arg2, s32 group) {
    TimedEffect *result;
    Game114B80CurveHeader header;
    Game114B80Cue cue;
    f32 points[4][2];
    f32 w0, w1, w2, w3;
    f32 *dst;
    s16 i;
    f32 t;
    f32 step;

    if (arg0 < 2) {
        return NULL;
    }
    func_1512D748(&gCameras[D_800BE9E8], 0, 1);
    cue.kind = 1;
    cue.duration = func_150ADA20() % 11U + 0x1E;
    cue.field4 = 8;
    cue.field6 = -1;
    cue.field5 = 1;
    func_151D8868(&cue.kind, 0, 0xFF, 0);
    header.rate = rate;
    header.count = arg0;
    header.index = 0;
    header.pending = 0.0f;
    result = timer_callback_object_create_without_draw_callback(0x12C, -1, 0x10, 1, 0xC, arg0 * 8 + 0x10, arg2, group);
    if (result != NULL) {
        memcpy(result + 1, &header, 0xC);
        points[0][0] = -146.0f;
        points[0][1] = func_150ADA68() * 160.0f - 80.0f;
        points[1][0] = -50.0f;
        points[1][1] = func_150ADA68() * 160.0f - 80.0f;
        points[2][0] = 50.0f;
        points[2][1] = func_150ADA68() * 160.0f - 80.0f;
        points[3][0] = 146.0f;
        points[3][1] = func_150ADA68() * 160.0f - 80.0f;
        t = -1.0f;
        dst = ((Game113D60CurvePayload *)(result + 1))->points[0];
        for (i = 0; i < arg0; i++) {
            w2 = func_15142B04(t);
            w1 = func_15142AC0(t);
            w0 = func_15142A80(t);
            w3 = func_15142B44(t);
            dst[i * 2] = w0 * points[0][0] + w1 * points[1][0] + w2 * points[2][0] + w3 * points[3][0];
            w2 = func_15142B04(t);
            w1 = func_15142AC0(t);
            w0 = func_15142A80(t);
            w3 = func_15142B44(t);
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

void func_150E7C9C(Game114B80PointEffect *arg0) {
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
        fraction = func_150ADA68();
        flip2 = (func_150ADA20() & 1) ? 4 : 0;
        flip1 = (func_150ADA20() & 1) ? 2 : 0;
        flags = flip1 | flip2;
        func_150E75A0(point, fraction * 12.0f + 30.0f, 0x12C,
                      flags,
                      (u8)(u32)(func_150ADA68() * 25.0f + 100.0f),
                      0xFF, 1, 0xFF, 0, 0, arg0->mode, arg0->group);
        func_10010F30(0x360, 0x7FFF, (u32)(point[0] * 0.43150684f + 64.0f) & 0xFF, 0, 0);
        queue->pending -= 1.0f;
        queue->index++;
    }
    if (queue->index >= queue->count) {
        arg0->lifetime = -1;
    }
}
typedef struct GameE7FECLocals {
    s32 flags;
    s16 lifetime;
    s8 texture;
    s8 callbackSet;
    s32 frame;
    s32 frameSpeed;
    u8 color[6];
    u8 zero2;
    u8 six;
    s32 style;
    u8 pad78[6];
    s16 fadeTime;
    s16 fadeRate;
} GameE7FECLocals;

void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32,
                     f32, u8, u8, s32, s32, s32, u8, s32);

void *func_150E7FEC(f32 arg0, u8 arg1, s32 arg2, f32 *arg3, s16 arg4, u8 arg5, u8 arg6, u8 arg7, u8 arg8,
                    u8 arg9, u8 arg10, s32 group) {
    void *result;
    GameE7FECLocals local;
    s32 alphaMode;
    s32 alpha;

    local.fadeTime = 0x14;
    local.fadeRate = 0xC;
    local.texture = 0x4F;
    local.callbackSet = 0;
    local.flags = (arg4 == -1 ? 0 : 1) | 0x100 | 0x200 | (arg5 ? 0x400 : 0) | 0x1000 | 0x8000 | 0x40000;
    local.lifetime = (arg4 == -1) ? 0x12C : arg4 + 0x14;
    local.frame = 0;
    local.frameSpeed = 0;
    local.color[0] = arg1;
    local.color[1] = 0xFF;
    local.color[2] = arg7;
    local.color[3] = arg8;
    local.color[4] = arg9;
    local.color[5] = 0xFF;
    local.style = (arg6 ? 2 : 1) + 0x480000;
    local.zero2 = 0;
    local.six = 6;
    if (arg5) {
        alphaMode = 3;
        alpha = 0xFF;
    } else {
        alphaMode = 0;
        alpha = 0;
    }
    result = func_1513C650((s32)&local, 0, 0, arg2, arg3[0], arg3[1], arg3[2], arg0, arg0, func_150ADA20() & 0xFF,
                           (func_150ADA20() & 1) + ((func_150ADA20() & 1) * 2), alphaMode, alpha, 0, arg10, group);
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

typedef struct GameE81A8Event {
    s8 field0;
    s16 field2;
    s8 field4, field5, field6;
} GameE81A8Event;

void func_1514FCE8(s16 *, u8, s32);

void func_150E81A8(u8 arg0, u8 arg1, s32 group) {
    Vec3f position;
    GameE81A8Effect effect;
    GameE81A8Event event;

    if (arg0 == 4 || arg0 == 5 || arg0 == 6 || arg0 == 7) {
        position = D_800A1290[arg0];
        position.y += 200.0f;
        func_151D3FF4(&position.x, arg1, group);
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
        func_1514FCE8(&effect.field00, arg1, group);
        event.field0 = 1;
        event.field2 = ((u32)func_150ADA20() % 11U) + 0x1E;
        event.field4 = 8;
        event.field6 = -1;
        event.field5 = 1;
        func_151D8868(&event.field0, 0, 0xFF, 0);
    }
}

void func_150E83AC(void *arg0, s16 arg1, u8 arg2, s32 group) {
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
typedef struct GameE8470Descriptor {
    s32 geometrySet, geometryClear;
    s16 modes, timer;
    s32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Vec3f position;
    f32 offsetX, offsetY, offsetZ, velocityX, velocityY, velocityZ, gravity;
    s32 flags, visibility;
    s8 field60, field61, updateCallback, expiredCallback, drawCallback, callbackSet;
    u8 pad66[10];
} GameE8470Descriptor;

typedef struct GameE8470Extension {
    s8 field0, field1, field2, field3;
    f32 field4, field8;
} GameE8470Extension;

typedef struct GameE8470State {
    Vec3f position;
    f32 pending;
} GameE8470State;

void func_150E8470(TimedEffect *arg0) {
    SpriteEffect *result;
    GameE8470Descriptor packet;
    GameE8470Extension extension;
    s32 firstFlip, secondFlip;
    GameE8470State *state;

    state = (GameE8470State *)(arg0 + 1);
    state->pending += (0.099999994f + func_150ADA68() * 0.0879f) * gFrameTimeStep;
    if (state->pending > 1.0f) {
        f32 speedScale;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x73;
        packet.fadeRate = 2;
        packet.flags = 0x80DE07;
        packet.field60 = 8;
        packet.field61 = 6;
        packet.updateCallback = 0x19;
        packet.expiredCallback = -1;
        extension.field0 = 0;
        extension.field1 = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.field22 = 0x73;
        packet.red = 0x24;
        packet.green = 0x22;
        packet.blue = 0x11;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x7B;
        packet.green2 = 0x93;
        packet.blue2 = 0xAA;
        packet.intensity = 0xFF;
        packet.field24 = 1.022418f;
        packet.position = state->position;
        speedScale = 0.001f;
        packet.offsetX = 0.0f;
        packet.offsetY = 0.0f;
        packet.offsetZ = 0.0f;
        packet.velocityX = 0.0f;
        packet.velocityY = 0.0f;
        packet.velocityZ = 0.0f;
        do {
            extension.field2 = (u32)func_150ADA20() % 5U + 4;
            extension.field3 = (u32)func_150ADA20() % 5U + 4;
            extension.field4 = func_150ADA68() * 13.0f;
            extension.field8 = func_150ADA68() * 13.0f;
            packet.gravity = (func_150ADA68() * 40.0f + 68.0f) * speedScale;
            packet.flags &= ~0xC0;
            firstFlip = (func_150ADA20() & 1) ? 0x80 : 0;
            if (func_150ADA20() & 1) secondFlip = 0x40;
            else secondFlip = 0;
            packet.flags = (u32)packet.flags | (u32)(secondFlip | firstFlip);
            packet.alpha = (u32)func_150ADA20() % 156U + 0x64;
            packet.timer = (u32)func_150ADA20() % 34U + 0x8D;
            packet.halfWidth = packet.halfHeight = func_150ADA68() * 71.0f + 80.0f;
            result = func_15130280(&packet, 1, NULL, 0xC, arg0->unk_0C, arg0->link.group);
            if (result != NULL) memcpy(result + 1, &extension, 0xC);
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}

void func_15131828(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

s32 func_150E8824(s32 arg0, s32 arg1) {
    func_15131828(arg0, arg0 + 0xAC, arg0 + 0xA8, arg0 + 0xAA);
    return 1;
}

void func_150E8854(void) {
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

void func_150E8930();

void func_150E88C0(Game115D70State *arg0) {
    arg0->timer_28 -= gFrameTimeStep;
    if (arg0->timer_28 < 0.0f) {
        arg0->timer_28 = (func_150ADA68() * 337.0f) + 201.0f;
        func_150E8930(arg0);
    }
}
typedef struct Game115D70Pair {
    s32 first;
    s32 second;
} Game115D70Pair;

typedef struct Game115D70Spawn {
    s8 flags;
    u8 pad1;
    s16 duration;
    s8 strength;
    s8 viewMask;
    s8 updateCallback;
    u8 pad7;
} Game115D70Spawn;

void effect_send_event(Game115D70Pair *, s32, s32, u8);
void func_150E8A80(void);
void func_150E90DC(void);

void func_150E8930(void) {
    Game115D70Pair sp30 = { 25, 72 };
    Game115D70Spawn sp28;
    WeightedZone *active;

    effect_send_event(&sp30, 2, 0, 0x1B);
    func_15164F0C(0, D_800BE9EB, 0, 0xFF, 1);
    sp28.flags = 1;
    sp28.duration = (func_150ADA20() % 21U) + 0x14;
    sp28.viewMask = 1;
    sp28.strength = (func_150ADA20() % 6U) + 3;
    sp28.updateCallback = -1;
    func_151D8868(&sp28, 0, 0xFF, 1);
    active = D_800DCDC4;
    if (active != NULL) {
        func_150E8A80();
        active = D_800DCDC4;
    }
    if (active != NULL) {
        func_150E90DC();
    }
    func_10010F30(0x4C8, 0x7FFF, 0x40,
                   (s16)(0x200 - (func_150ADA20() & 0x400)), 0);
    func_10010F30(0x4CD, 0x5DC0, 0x40,
                   (s16)(0x200 - (func_150ADA20() & 0x400)), 0);
}

typedef struct Game115F30Packet {
    f32 field_0;
    f32 field_4;
    f32 field_8;
} Game115F30Packet;

void func_150E8A80(void) {
    u8 *temp_v0;
    Game115F30Packet packet;

    packet.field_0 = 1.2e-07f;
    packet.field_4 = 3.2e-07f;
    packet.field_8 = 0.0f;
    temp_v0 = timer_callback_object_create((s16) ((func_150ADA20() % 41U) + 0x1E), -1, 0x33, -1, 1, 0, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, &packet, 0xC);
    }
}
Vec3f *camera_get_position(s32);

void func_150E8B1C(TimedEffect *arg0) {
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

    reference = (f32 *)camera_get_position(D_800BE9E8);
    state = (f32 *)(arg0 + 1);
    state[2] += (state[0] + func_150ADA68() * state[1]) * gFrameTimeStep * D_800DCD90;
    for (; state[2] > 1.0f; state[2] -= 1.0f) {
        selection = func_150ADA68() * D_800DCD90;
        node = D_800DCDC4;
        weight = node->area;
        while (weight < selection) {
            node = node->next;
            selection -= weight;
            weight = node->area;
        }
        func_1514470C(node->zone, packet);
        dx = packet[0] - reference[0];
        dy = packet[1] - reference[1];
        dz = packet[2] - reference[2];
        distance = dx * dx + dy * dy + dz * dz;
        if (distance < 3240000.0f) {
            packet[3] = 0.31712f;
            packet[4] = 1.04651f;
            packet[5] = 0.0f;
            result = (s32)timer_callback_object_create((s16)((func_150ADA20() % 13U) + 5),
                                  -1, 0x34, -1, 1, 0, 0x18,
                                  arg0->unk_0C, arg0->link.group);
            if (result == 0) {
                continue;
            }
            memcpy(result + 0x28, packet, 0x18);
        }
    }
}
void *func_15130374(void *, u8, s32, u8, s32);

/* The spawn helper copies the entire 0x70-byte descriptor. */
typedef struct {
    s32 flags, field04;
    s16 kind, lifetime;
    s32 field0C, field10;
    u8 color[10];
    s16 field1E, field20, field22;
    f32 size, width, height;
    f32 position[3], velocity[3];
    f32 field48, field4C, field50, field54;
    u32 flags58;
    s32 field5C;
    s8 modes[4];
    u8 pad64[0xC];
} Game115F30Billboard;

void func_150E8D5C(TimedEffect *arg0) {
    f32 *state;

    state = (f32 *)(arg0 + 1);
    state[5] += (state[3] + func_150ADA68() * state[4]) * gFrameTimeStep;
    if (state[5] > 1.0f) {
        Game115F30Billboard descriptor;
        u8 *result;
        f32 spin;
        s32 flip;
        f32 yaw;
        f32 pitch;

        descriptor.color[9] = 0x16;
        descriptor.kind = 0xE01;
        descriptor.flags = 0x200005;
        descriptor.field04 = 0;
        descriptor.field0C = 0;
        descriptor.field10 = 0;
        descriptor.flags58 = 0x801E05;
        descriptor.modes[0] = 3;
        descriptor.modes[1] = 3;
        descriptor.modes[2] = 0x1A;
        descriptor.modes[3] = -1;
        descriptor.velocity[0] = 0.0f;
        descriptor.velocity[1] = 0.0f;
        descriptor.velocity[2] = 0.0f;
        descriptor.field54 = 0.0f;
        descriptor.color[3] = 0xFF;
        descriptor.color[8] = 0xFF;
        descriptor.field1E = 0x1E;
        descriptor.field20 = 8;
        descriptor.field48 = 0.0f;
        descriptor.field50 = 0.0f;
        do {
            spin = 0.9701f;
            descriptor.field22 = descriptor.lifetime = (func_150ADA20() & 0xF) + 0x28;
            descriptor.color[7] = func_150ADA20() % 119U + 100;
            descriptor.width = descriptor.height = func_150ADA68() * 59.0f + 80.0f;
            descriptor.size = (func_150ADA68() * 3727.0f + 99979.0f) * 0.00001f;
            descriptor.flags58 &= ~0xC0;
            flip = (func_150ADA20() & 1) ? 0x80 : 0;
            descriptor.flags58 |= ((func_150ADA20() & 1) ? 0x40 : 0) | flip;
            descriptor.color[4] = 0x44;
            descriptor.color[5] = 0x3C;
            descriptor.color[6] = 0x27;
            descriptor.color[0] = 0xF;
            descriptor.color[1] = 0x11;
            descriptor.color[2] = 5;
            yaw = func_150ADA68();
            pitch = func_150ADA68();
            func_151436B4(yaw * 6.2831855f, pitch * 6.2831855f, func_150ADA68() * 20.0f, descriptor.position);
            descriptor.position[0] += state[0];
            descriptor.position[1] += state[1];
            descriptor.position[2] += state[2];
            descriptor.field4C = (func_150ADA68() * 471.0f + -1242.0f) * 0.01f;
            result = func_15130374(&descriptor, 0, 4, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 0xA8, &spin, 4);
            }
            state[5] -= 1.0f;
        } while (state[5] > 1.0f);
    }
}
void func_150E90DC(void) {
    u8 *temp_v0;
    Game115F30Packet packet;

    packet.field_0 = 2e-07f;
    packet.field_4 = 1.5e-07f;
    packet.field_8 = 0.0f;
    temp_v0 = timer_callback_object_create((s16) ((func_150ADA20() % 26U) + 5), -1, 0x36, -1, 1, 0, 0xC, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 0x28, &packet, 0xC);
    }
}
typedef union {
    f32 words[15];
    s32 integers[15];
    u8 bytes[0x3C];
} Game115F30SpawnPacket;

void func_150E9178(TimedEffect *arg0) {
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

    reference = (f32 *)camera_get_position(D_800BE9E8);
    state = (f32 *)(arg0 + 1);
    state[2] += (state[0] + func_150ADA68() * state[1]) * gFrameTimeStep * D_800DCD90;
    for (; state[2] > 1.0f; state[2] -= 1.0f) {
        selection = func_150ADA68() * D_800DCD90;
        node = D_800DCDC4;
        weight = node->area;
        while (weight < selection) {
            node = node->next;
            selection -= weight;
            weight = node->area;
        }
        func_1514470C(node->zone, packet.words);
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
            result = (s32)timer_callback_object_create((s16)((func_150ADA20() % 13U) + 5),
                                  -1, 0x37, -1, 1, 0, 0x3C,
                                  arg0->unk_0C, arg0->link.group);
            if (result == 0) {
                continue;
            }
            memcpy(result + 0x28, &packet, 0x3C);
        }
    }
}

void *func_15132A4C(void *, s32, s32, s32, u8, s32);

/* The spawn helper copies the full 0x7C-byte descriptor. */
typedef struct Game115F30Particle {
    f32 field00, field04, field08, field0C;
    f32 rotation[3], scale[3], position[3], velocity[3];
    f32 rotationSpeedX, rotationSpeedY, rotationSpeedZ, gravity;
    s32 flags;
    s16 lifetime, kind;
    u8 callbackSet, pad59[3];
    s32 visibility;
    u8 channels[8];
    u8 matrixCallback, drawCallback, field6A, pad6B;
    s32 actor;
    u8 actorKey, pad71;
    s16 fadeTime, fadeRate;
    u8 pad76[6];
} Game115F30Particle;

typedef struct Game115F30Emitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[0x1B];
    f32 unk_28[6];
} Game115F30Emitter;

void func_150E93DC(Game115F30Emitter *arg0) {
    f32 *state;

    state = arg0->unk_28;
    state[5] += (state[3] + func_150ADA68() * state[4]) * gFrameTimeStep;
    if (state[5] > 1.0f) {
        Game115F30Particle particle;
        u8 *result;
        // RULE-EXCEPTION: uninitialised read, the reference passes sp+0x88 to memcpy (0x150E9484 addiu $s7,$sp,0x88; 0x150E96AC or $a1,$s7) and never stores 0x88..0xA3; zeroing it scores 2122
        f32 extra[7];
        f32 random0, random1;
        s32 index;

        particle.field00 = 0.0f;
        particle.field04 = 1.0f;
        particle.scale[0] = 1.0f;
        particle.scale[1] = 1.0f;
        particle.scale[2] = 1.0f;
        particle.flags = 0x49E8;
        particle.velocity[0] = 0.0f;
        particle.velocity[1] = 0.0f;
        particle.velocity[2] = 0.0f;
        particle.rotationSpeedY = 0.0f;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.channels[0] = 0xFF;
        particle.channels[2] = 0;
        particle.channels[3] = 0;
        particle.channels[4] = 0;
        particle.channels[5] = 0;
        particle.channels[6] = 0;
        particle.channels[7] = 0;
        particle.matrixCallback = 2;
        particle.field6A = 2;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        do {
            // RULE-EXCEPTION: % 1U, the reference keeps the zero index in a register (0x150E9534 or $s1,$zero,$zero; 0x150E9554 sll $t4,$s1,2); index = 0 after the call scores 3148
            index = func_150ADA20() % 1U;
            particle.kind = D_800A12F0[index];
            particle.field08 = particle.field0C = D_800A12F4[index] * ((func_150ADA68() * 351.0f) + 400.0f) * 0.001f;
            particle.rotation[0] = func_150ADA68() * 360.0f;
            particle.rotation[1] = func_150ADA68() * 360.0f;
            particle.rotation[2] = func_150ADA68() * 360.0f;
            particle.gravity = ((func_150ADA68() * 423.0f) + -1401.0f) * 0.001f;
            func_150ADA20();
            particle.lifetime = 100;
            particle.rotationSpeedX = ((func_150ADA68() * 27374.0f) + -13687.0f) * 0.001f;
            particle.rotationSpeedZ = ((func_150ADA68() * 27374.0f) + -13687.0f) * 0.001f;
            random0 = func_150ADA68();
            random1 = func_150ADA68();
            func_151436B4(random0 * 6.2831855f, random1 * 6.2831855f,
                          func_150ADA68() * 50.0f, particle.position);
            particle.position[0] += state[0];
            particle.position[1] += state[1];
            particle.position[2] += state[2];
            particle.channels[1] = 8;
            result = func_15132A4C(&particle, 3, 0xFF, 0x1C, arg0->unk_C, arg0->group);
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

typedef struct Game115F30Effect {
    s32 flags;
    s16 timer;
    u8 texture;
    u8 callbackSet;
    s32 frame;
    s32 frameSpeed;
    u8 alpha;
    u8 intensity;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 field16;
    u8 field17;
    s32 field18;
    u8 pad1C[6];
    s16 fadeTime;
    s16 fadeRate;
} Game115F30Effect;

s32 func_151337C0(void *);

s32 func_150E971C(Game115F30Owner *arg0) {
    s32 random;
    Game115F30Effect effect;
    f32 scale;
    f32 *timing;

    func_151337C0(arg0);
    timing = &arg0->field170;
    if (arg0->field3C < *timing) {
        if ((((s32 *)timing)[1] & 0x1F) == 0xA) {
            scale = func_150ADA68() * 20.0f + 20.0f;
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
            effect.field18 = 0x3B0003;
            effect.field16 = 0;
            effect.field17 = 7;
            effect.fadeTime = 0x14;
            effect.fadeRate = 0xC;
            random = func_150ADA20();
            func_1513C73C((s32)&effect, 0, 0, (s32)(timing + 2),
                          arg0->field38, *timing + 5.0f, arg0->field40,
                          scale, scale, random & 0xFF, 0, 0,
                          arg0->fieldC, arg0->group);
        }
        return 0;
    }
    return 1;
}
