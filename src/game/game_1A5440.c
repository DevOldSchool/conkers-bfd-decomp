#include "types.h"
#include "game_functions.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_1A5440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15177F90
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct {
    u8 unk_00[0x18];
    s32 x;
    s32 y;
    s32 z;
    u8 unk_24[0xC];
    s16 field30;
    s16 field32;
} Game1A5440Target;

typedef struct {
    u8 unk_00[0x10];
    s32 resource;
    Game1A5440Target *target;
    s32 field18;
    s16 field1C;
    u8 unk_1E[2];
    s16 field20;
    s16 field22;
    s16 field24;
    s16 field26;
    s16 field28;
    s16 field2A;
    u8 unk_2C[4];
    s16 field30;
    s16 field32;
    u8 unk_34[7];
    u8 field3B;
    u8 unk_3C[8];
    s16 field44;
} Game1A5440Actor;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Game1A5440Vec;

extern s32 D_8008CA4C[];


#pragma GLOBAL_ASM("asm/nonmatchings/game_1A5440/func_15177F90.s")
void func_15178268(Game1A5440Actor *arg0) {
    f32 dz;
    s32 count;
    s32 step;
    s32 sine;
    s32 frame;
    s32 angle;
    s32 goal;
    s32 rate;
    s32 distance;
    s32 index;
    f32 x;
    f32 y;
    f32 z;
    s32 speed;
    Game1A5440Vec delta;
    s32 side;
    struct108 *view;
    f32 cosine2;
    f32 sine2;
    f32 scale;
    u8 heading;
    f32 dx;
    Game1A5440Target *target;
    s32 boost;

    target = arg0->target;
    angle = arg0->field2A;
    x = target->x;
    y = target->y;
    z = target->z;
    if (target->field32 > 800) {
        boost = 1;
    } else {
        boost = 0;
    }
    y += target->field30;
    {
        f32 dist;

        dx = x - target->x;
        dz = z - target->z;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist > 100.0f) {
            // RULE-EXCEPTION: reuse, dist holds the clamp ratio; the reference frame is 0x90
            // and a separate ratio local makes it 0x98 (score 454)
            dist = 100.0f / dist;
            x = dx * dist + target->x;
            z = dz * dist + target->z;
        }
    }
    delta.x = x - arg0->field20;
    delta.z = z - arg0->field24;
    count = arg0->field18 & 0xF;
    if (count == 0) {
        goal = func_150490A8(&delta);
        goal += (func_150ADA20() & 0x1F) - 15;
        if (!boost) {
            count = 10;
        } else {
            count = 2;
        }
    } else {
        count--;
        goal = (arg0->field18 >> 4) & 0xFF;
    }
    arg0->field18 = ((goal & 0xFF) << 4) | count;
    rate = arg0->field3B;
    if (boost) {
        rate *= 2;
    }
    if (angle < goal) {
        step = rate;
    } else {
        step = -rate;
    }
    distance = (goal - angle < 0) ? -(goal - angle) : goal - angle;
    if (distance >= 0x80) {
        step = -step;
    }
    angle += step;
    if (angle < 0) {
        angle += 0x100;
    } else if (angle >= 0x100) {
        angle -= 0x100;
    }
    scale = target->field32;
    sine = func_15048A40(angle) * scale;
    sine2 = func_150489B0(angle);
    arg0->field26 = sine;
    arg0->field28 = -sine2 * scale;
    arg0->field2A = angle;
    speed = (func_150ADA20() & 0x7F) + 100;
    if ((func_150ADA20() & 0x3F) + (y + 50.0f) < arg0->field22) {
        arg0->field32 = -speed;
    } else {
        arg0->field32 = speed;
    }
    if (arg0->field30 > 0x400) {
        arg0->field30 = 0x400;
    } else if (arg0->field30 < -0x400) {
        arg0->field30 = -0x400;
    }
    view = D_800DBFF0;
    heading = view->unk380 * 0.7111111f;
    cosine2 = func_15048A40(heading);
    // RULE-EXCEPTION: reuse, sine2 now holds the heading sine; the reference frame is 0x90 and a
    // separate local makes it 0x98 (score 323); reusing scale, dx or dz instead also scores 0
    sine2 = func_150489B0(heading);
    frame = arg0->field26 * sine2 - arg0->field28 * cosine2;
    if (frame >= 0) {
        arg0->field44 = 0;
    } else {
        arg0->field44 = 4;
        frame = -frame;
    }
    if (frame > 0x200) {
        index = 6;
    } else if (frame > 0x100) {
        index = 7;
    } else {
        side = arg0->field26 * cosine2 + arg0->field28 * sine2;
        if (side >= 0) {
            index = 8;
        } else {
            index = 9;
        }
    }
    arg0->resource = D_8008CA4C[index];
    arg0->field1C ^= 0x100;
}
