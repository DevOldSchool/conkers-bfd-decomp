#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/camera/impact_camera_effect.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct ImpactCameraEffect {
    u8 unk_0[0x10];
    s32 owner;
    s32 source;
    u16 timer;
    u8 phase;
    u8 fadeLevel;
    u8 triggerMode;
    u8 unk_1D[3];
} ImpactCameraEffect;

void impact_camera_effect_create(s32 triggerMode, s32 owner, s32 source) {
    ImpactCameraEffect *effect;

    effect = effect_create(0x64, 0, sizeof(*effect), 0, 0xFF, 1);
    if (effect != 0) {
        effect->timer = 0xF;
        effect->phase = 0;
        effect->fadeLevel = 0;
        effect->owner = owner;
        effect->source = source;
        effect->triggerMode = triggerMode;
    }
}
typedef struct ImpactCameraAnimation {
    u8 unk_0[8];
    f32 frame;
} ImpactCameraAnimation;
typedef struct ImpactCameraView {
    u8 unk_0[0x674];
    f32 targetFocusFollowFraction;
} ImpactCameraView;
typedef struct ImpactCameraActor {
    u8 unk_0[0x13F];
    u8 index;
    u8 unk_140[0x190];
    ImpactCameraAnimation *animation;
    u8 unk_2D4[0x44];
    ImpactCameraView *camera;
} ImpactCameraActor;

void func_100176C4(void);
s32 sound_play_with_pan(s32, s32, s32, s32, s32);
void music_set_paused(s32);
void motion_trail_set(s32, s32);
void camera_enter_aim(void *, s32);

void impact_camera_effect_update(ImpactCameraEffect *effect) {
    ImpactCameraAnimation *animation;
    s32 trigger;
    s32 mode;
    f32 frame;

    switch (effect->phase) {
    case 0:
        animation = ((ImpactCameraActor *)effect->owner)->animation;
        mode = effect->triggerMode;
        trigger = 0;
        frame = animation->frame;
        if (mode == 0) {
            if (frame >= 19.0f) {
                trigger = 1;
            }
        } else if (mode == 1) {
            if (gFrameTicks < effect->timer) {
                effect->timer -= gFrameTicks;
            } else {
                trigger = 1;
            }
        }
        if (trigger != 0) {
            ImpactCameraActor *source = (ImpactCameraActor *)effect->source;
            ImpactCameraActor *owner = (ImpactCameraActor *)effect->owner;
            effect->phase = 1;
            gFrameTimeDivisor = 1;
            func_100176C4();
            sound_play_with_pan(0x5B2, 0x7FFF, 0, 0, 0);
            sound_play_with_pan(0x5B2, 0x7FFF, 127, -100, 0);
            sound_play_with_pan(0x5B2, 0x7FFF, 0, 0, 0);
            sound_play_with_pan(0x5B2, 0x7FFF, 127, -100, 0);
            motion_trail_set(210, 2);
            camera_enter_aim(owner->camera, source->index);
            owner->camera->targetFocusFollowFraction = 0.0f;
        }
        break;
    case 1: {
        s32 level = effect->fadeLevel;
        level += gFrameTicksUnscaled * 10;
        if (level >= 255) {
            effect->fadeLevel = 255;
            effect->phase = 2;
            effect->timer = 180;
        } else {
            effect->fadeLevel = level;
        }
    } break;
    case 2:
        if (gFrameTicksUnscaled < effect->timer) {
            effect->timer -= gFrameTicksUnscaled;
        } else {
            ImpactCameraActor *laterOwner = (ImpactCameraActor *)effect->owner;
            gFrameTimeDivisor = 0;
            music_set_paused(0);
            camera_enter_aim(laterOwner->camera, laterOwner->index);
            laterOwner->camera->targetFocusFollowFraction = 0.0f;
            effect->phase = 3;
        }
        break;
    case 3: {
        s32 amount = effect->fadeLevel;
        amount -= gFrameTicksUnscaled * 10;
        if (amount <= 0) {
            effect_destroy(effect);
            motion_trail_set(0, 0);
        } else {
            motion_trail_set((amount * 210) >> 8, 2);
            effect->fadeLevel = amount;
        }
    } break;
    }
}

typedef struct ImpactCameraFade {
    u8 unk_0[0x1B];
    u8 fadeLevel;
} ImpactCameraFade;

s32 fade_draw_rect(s32, s32, s32, s32, s32, s32);

s32 impact_camera_effect_draw(s32 gdl, ImpactCameraFade *data, s16 view) {
    ImpactCameraFade *state = data;

    if (view != 0 || state->fadeLevel == 0) {
        return gdl;
    }
    return fade_draw_rect(gdl, (state->fadeLevel * 0x3F) >> 8, 0, 0, 0, view);
}

u8 player_get_matrix_physics(void) {
    if (gFirstActorExtension != 0) {
        return gFirstActorExtension->matrix_physics;
    }
    return 0U;
}
