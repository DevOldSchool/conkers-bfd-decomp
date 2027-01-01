#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/frontend_clock.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

void level_frontend_update(s32 arg0) {
    rain_update(0);
}
/* Call context: placed_object_play_sound: unique active declaration in the allowed source */
void placed_object_play_sound(s32, s32, s32, s16, s32, s32);

typedef struct FrontEndClockHands {
    u8 unk_0[0x8];
    f32 minuteAngle;
    u8 unk_C[0x3C - 0xC];
    s32 time;
    u8 unk_40[0x68 - 0x40];
    f32 minuteSpinZ;
    u8 unk_6C[0x7C - 0x6C];
    s32 chimes;
    s32 lastChimeSecond;
    s32 initialised;
    u8 unk_88[0xA8 - 0x88];
    f32 hourAngle;
    u8 unk_AC[0x108 - 0xAC];
    f32 hourSpinZ;
} FrontEndClockHands;

void placed_object_update_frontend_clock(FrontEndClockHands *clock) {
    s32 lastMinute;
    s32 minute;
    s32 seconds;
    f32 angle;
    s32 quarter;

    lastMinute = clock->time / 3600 % 60;
    if ((clock->initialised == 0) && (gStoryScore != 0)) {
        clock->initialised = 1;
        clock->time = (u32)(gStoryScore * 180) % 43200U;
        clock->time *= 60;
        lastMinute = clock->time / 3600 % 60;
    }
    if (lastMinute < 0) {
        lastMinute += 60;
    }
    clock->time += gFrameTicks;
    if (clock->time >= 0x278D00) {
        clock->time -= 0x278D00;
    }
    seconds = clock->time / 60;
    angle = (f32)(seconds / 300) * 2.5f;
    minute = seconds / 60;
    if (angle > 360.0f) {
        clock->time -= 0x278D00;
    }
    minute %= 60;
    if (minute < 0) {
        minute += 60;
    }
    if (lastMinute != minute) {
        quarter = minute / 15;
        if (lastMinute / 15 != quarter) {
            if (!(quarter & 3)) {
                clock->chimes = angle / 30.0f;
                if (clock->chimes == 0) {
                    clock->chimes = 12;
                }
            } else {
                clock->chimes = 1;
            }
            clock->lastChimeSecond = -1;
        }
    }
    if ((clock->chimes != 0) && (seconds != clock->lastChimeSecond)) {
        clock->lastChimeSecond = seconds;
        clock->chimes -= 1;
        placed_object_play_sound((s32)clock, 0x4CC, 0x7FFF, 0xC8, 0x3E8, 0xC);
    }
    clock->minuteSpinZ = 5.0f;
    clock->hourSpinZ = 5.0f;
    clock->minuteAngle = -((f32)minute * 6.0f);
    clock->hourAngle = -angle;
}

/* Call context: placed_object_play_sound: unique active project prototype */
void placed_object_play_sound(s32, s32, s32, s16, s32, s32);
f32 cosf(f32);                             /* extern */

void placed_object_update_frontend_pendulum(PlacedObject *object) {
    f32 cosineOrPhase;
    f32 angleOrPeriod;

    object->unk_80.f = (object->unk_80.f + ((3.1415927f * (f32) gFrameTicks) / 60.0f));
    cosineOrPhase = cosf(object->unk_80.f);
    angleOrPeriod = cosineOrPhase * 10.0f;
    object->spinX = object->angleX - angleOrPeriod;
    object->angleX = angleOrPeriod;
    if (object->unk_7C.w == 0) {
        if (object->unk_80.f >= 3.1415927f) {
            object->unk_7C.w = 1;
            placed_object_play_sound((s32)object, 0x4CA, 0x2EE0, 0xC8, 0x3E8, 4);
        }
    } else {
        angleOrPeriod = 6.2831855f;
        cosineOrPhase = object->unk_80.f;
        if (angleOrPeriod <= cosineOrPhase) {
            object->unk_7C.w = 0;
            object->unk_80.f = (f32) (cosineOrPhase - angleOrPeriod);
            placed_object_play_sound((s32)object, 0x4CB, 0x2EE0, 0xC8, 0x3E8, 4);
        }
    }
}
