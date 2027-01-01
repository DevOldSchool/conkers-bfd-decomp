#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/ui/money_display.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

f32 camera_get_view_yaw(s32);
void matrix_rotate(void *, f32, f32, f32);

s32 animated_model_build_money_matrix(AnimatedModelEffect *effect) {
    f32 scale;

    matrix_rotate(effect->matrices[gFrameBufferIndex],
                   0.0f, camera_get_view_yaw(0) + 25.0f, 0.0f);
    scale = 0.551f;
    effect->matrices[gFrameBufferIndex][12] =
        effect->actor->x_position;
    effect->matrices[gFrameBufferIndex][13] =
        effect->actor->y_position + 120.0f;
    effect->matrices[gFrameBufferIndex][14] =
        effect->actor->z_position;
    effect->matrices[gFrameBufferIndex][0] *= scale;
    effect->matrices[gFrameBufferIndex][1] *= scale;
    effect->matrices[gFrameBufferIndex][2] *= scale;
    effect->matrices[gFrameBufferIndex][4] *= scale;
    effect->matrices[gFrameBufferIndex][5] *= scale;
    effect->matrices[gFrameBufferIndex][6] *= scale;
    effect->matrices[gFrameBufferIndex][8] *= scale;
    effect->matrices[gFrameBufferIndex][9] *= scale;
    effect->matrices[gFrameBufferIndex][10] *= scale;
    return 1;
}
void hud_set_layout_flags(u8);
void hud_attach_layout_to_object(s32, s32);

typedef struct MoneyCaptionActor {
    s32 interactionState;
    u8 unk_4[0x37];
    u8 uniqueId;
} MoneyCaptionActor;

typedef struct MoneyCaptionState {
    MoneyCaptionActor *actor;
    u8 actorKey;
    u8 unk_5[3];
    s32 amount;
    s16 fadeTime;
    s16 fadeRate;
} MoneyCaptionState;

typedef struct MoneyCaption {
    u8 unk_0[0xE];
    s16 timer;
    u8 unk_10[0x38];
    MoneyCaptionState *state;
} MoneyCaption;

// RULE-EXCEPTION: falling off the end, the reference leaves $v0 unset after jal hud_queue_layout_at_current_position (0x151D70B4); return 1 inserts li $v0,1 (scores 200)
s32 caption_draw_money(MoneyCaption *caption) {
    s16 timer;
    MoneyCaptionState *state;
    MoneyCaptionActor *actor;
    s16 alpha;

    state = caption->state;
    actor = state->actor;
    if (actor->interactionState == 0 || actor->uniqueId != state->actorKey) {
        return 0;
    }
    timer = caption->timer;
    if (timer < state->fadeTime) {
        alpha = timer * state->fadeRate;
        if (alpha < 0) {
            alpha = 0;
        }
    } else {
        alpha = 0xFF;
    }
    hud_attach_layout_to_object((s32)actor, 0x109);
    hud_set_primary_rgba(0x32, 0x7D, 0x1C, alpha);
    hud_set_layout_flags(0x81);
    hud_queue_layout_at_current_position(gMoneyCaptionFormat, state->amount);
}
void effect_follow_owner_event(void *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void caption_follow_owner_event(void *caption, EffectEvent *event, u8 code) {
    s32 state;

    state = (s32)((CaptionTextCursor *)((TimedEffect *)caption + 1))->state;
    effect_follow_owner_event(event, (s32) code, state, state + 4, (s32) caption);
}
s32 model_effect_bind_texture(s32, u16, u8, s32);

typedef struct AnimatedModelSegmentCommand {
    u32 w0;
    u32 w1;
} AnimatedModelSegmentCommand;

s32 animated_model_bind_texture_pair(AnimatedModelSegmentCommand *gdl, u8 *effect, s32 viewport, s32 sync,
                                     s8 *proceed) {
    s32 next;

    if (effect[0x43] < 0xFF) {
        { AnimatedModelSegmentCommand *command = gdl++; command->w0 = 0xDB060020; command->w1 = (u32)gModelEffectFadedRenderLists; }
    } else {
        { AnimatedModelSegmentCommand *command = gdl++; command->w0 = 0xDB060020; command->w1 = (u32)gModelEffectFullAlphaRenderLists; }
    }
    next = model_effect_bind_texture(model_effect_bind_texture((s32)gdl, 0xC3, 6, 3), 0xC3, 7, 3);
    *proceed = 1;
    return next;
}
