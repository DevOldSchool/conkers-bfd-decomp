#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_131620.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game131620Effect {
    u8 pad0[0x10];
    s32 field_10;
    s32 field_14;
    u16 field_18;
    u8 field_1A;
    u8 field_1B;
    u8 field_1C;
    u8 pad1D[3];
} Game131620Effect;

void func_15104170(s32 arg0, s32 arg1, s32 arg2) {
    Game131620Effect *effect;

    effect = effect_create(0x64, 0, sizeof(*effect), 0, 0xFF, 1);
    if (effect != 0) {
        effect->field_18 = 0xF;
        effect->field_1A = 0;
        effect->field_1B = 0;
        effect->field_10 = arg1;
        effect->field_14 = arg2;
        effect->field_1C = arg0;
    }
}
typedef struct Game131620Frame {
    u8 pad0[8];
    f32 value;
} Game131620Frame;
typedef struct Game131620Camera {
    u8 pad0[0x674];
    f32 targetFocusFollowFraction;
} Game131620Camera;
typedef struct Game131620Actor {
    u8 pad0[0x13F];
    u8 index13F;
    u8 pad140[0x190];
    Game131620Frame *frame2D0;
    u8 pad2D4[0x44];
    Game131620Camera *camera318;
} Game131620Actor;

void func_100176C4(void);
s32 sound_play_with_pan(s32, s32, s32, s32, s32);
void music_set_paused(s32);
void func_151D66F0(s32, s32);
void camera_enter_aim(void *, s32);

void func_151041E4(Game131620Effect *arg0) {
    Game131620Frame *animation;
    s32 trigger;
    s32 mode;
    f32 frame;

    switch (arg0->field_1A) {
    case 0:
        animation = ((Game131620Actor *)arg0->field_10)->frame2D0;
        mode = arg0->field_1C;
        trigger = 0;
        frame = animation->value;
        if (mode == 0) {
            if (frame >= 19.0f) {
                trigger = 1;
            }
        } else if (mode == 1) {
            if (gFrameTicks < arg0->field_18) {
                arg0->field_18 -= gFrameTicks;
            } else {
                trigger = 1;
            }
        }
        if (trigger != 0) {
            Game131620Actor *source = (Game131620Actor *)arg0->field_14;
            Game131620Actor *owner = (Game131620Actor *)arg0->field_10;
            arg0->field_1A = 1;
            gFrameTimeDivisor = 1;
            func_100176C4();
            sound_play_with_pan(0x5B2, 0x7FFF, 0, 0, 0);
            sound_play_with_pan(0x5B2, 0x7FFF, 127, -100, 0);
            sound_play_with_pan(0x5B2, 0x7FFF, 0, 0, 0);
            sound_play_with_pan(0x5B2, 0x7FFF, 127, -100, 0);
            func_151D66F0(210, 2);
            camera_enter_aim(owner->camera318, source->index13F);
            owner->camera318->targetFocusFollowFraction = 0.0f;
        }
        break;
    case 1: {
        s32 level = arg0->field_1B;
        level += gFrameTicksUnscaled * 10;
        if (level >= 255) {
            arg0->field_1B = 255;
            arg0->field_1A = 2;
            arg0->field_18 = 180;
        } else {
            arg0->field_1B = level;
        }
    } break;
    case 2:
        if (gFrameTicksUnscaled < arg0->field_18) {
            arg0->field_18 -= gFrameTicksUnscaled;
        } else {
            Game131620Actor *laterOwner = (Game131620Actor *)arg0->field_10;
            gFrameTimeDivisor = 0;
            music_set_paused(0);
            camera_enter_aim(laterOwner->camera318, laterOwner->index13F);
            laterOwner->camera318->targetFocusFollowFraction = 0.0f;
            arg0->field_1A = 3;
        }
        break;
    case 3: {
        s32 amount = arg0->field_1B;
        amount -= gFrameTicksUnscaled * 10;
        if (amount <= 0) {
            effect_destroy(arg0);
            func_151D66F0(0, 0);
        } else {
            func_151D66F0((amount * 210) >> 8, 2);
            arg0->field_1B = amount;
        }
    } break;
    }
}

typedef struct Game131620ScaleState {
    u8 pad0[0x1B];
    u8 scale;
} Game131620ScaleState;

s32 fade_draw_rect(s32, s32, s32, s32, s32, s32);

s32 func_1510448C(s32 arg0, Game131620ScaleState *arg1, s16 arg2) {
    Game131620ScaleState *state = arg1;

    if (arg2 != 0 || state->scale == 0) {
        return arg0;
    }
    return fade_draw_rect(arg0, (state->scale * 0x3F) >> 8, 0, 0, 0, arg2);
}

u8 player_get_matrix_physics(void) {
    if (D_800CC5EC != 0) {
        return D_800CC5EC->matrix_physics;
    }
    return 0U;
}
