#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_204310.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

f32 camera_get_view_yaw(s32);
void matrix_rotate(void *, f32, f32, f32);

s32 func_151D6E60(AnimatedModelEffect *arg0) {
    f32 scale;

    matrix_rotate(arg0->matrices[gFrameBufferIndex],
                   0.0f, camera_get_view_yaw(0) + 25.0f, 0.0f);
    scale = 0.551f;
    arg0->matrices[gFrameBufferIndex][12] =
        arg0->actor->x_position;
    arg0->matrices[gFrameBufferIndex][13] =
        arg0->actor->y_position + 120.0f;
    arg0->matrices[gFrameBufferIndex][14] =
        arg0->actor->z_position;
    arg0->matrices[gFrameBufferIndex][0] *= scale;
    arg0->matrices[gFrameBufferIndex][1] *= scale;
    arg0->matrices[gFrameBufferIndex][2] *= scale;
    arg0->matrices[gFrameBufferIndex][4] *= scale;
    arg0->matrices[gFrameBufferIndex][5] *= scale;
    arg0->matrices[gFrameBufferIndex][6] *= scale;
    arg0->matrices[gFrameBufferIndex][8] *= scale;
    arg0->matrices[gFrameBufferIndex][9] *= scale;
    arg0->matrices[gFrameBufferIndex][10] *= scale;
    return 1;
}
void hud_set_layout_flags(u8);
void hud_attach_layout_to_object(s32, s32);

typedef struct Game204310Object {
    s32 interactionState;
    u8 id[0x37];
    u8 uniqueId;
} Game204310Object;

typedef struct Game204310Entry {
    Game204310Object *object;
    u8 unk_04;
    u8 unk_05[3];
    s32 unk_08;
    s16 unk_0C;
    s16 unk_0E;
} Game204310Entry;

typedef struct Game204310Actor {
    u8 unk_00[0xE];
    s16 unk_0E;
    u8 unk_10[0x38];
    Game204310Entry *unk_48;
} Game204310Actor;

// RULE-EXCEPTION: falling off the end, the reference leaves $v0 unset after jal hud_queue_layout_at_current_position (0x151D70B4); return 1 inserts li $v0,1 (scores 200)
s32 func_151D7000(Game204310Actor *arg0) {
    s16 limit;
    Game204310Entry *entry;
    Game204310Object *object;
    s16 value;

    entry = arg0->unk_48;
    object = entry->object;
    if (object->interactionState == 0 || object->uniqueId != entry->unk_04) {
        return 0;
    }
    limit = arg0->unk_0E;
    if (limit < entry->unk_0C) {
        value = limit * entry->unk_0E;
        if (value < 0) {
            value = 0;
        }
    } else {
        value = 0xFF;
    }
    hud_attach_layout_to_object((s32)object, 0x109);
    hud_set_primary_rgba(0x32, 0x7D, 0x1C, value);
    hud_set_layout_flags(0x81);
    hud_queue_layout_at_current_position(D_800AB254, entry->unk_08);
}
void effect_follow_owner_event(void *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4);

void caption_follow_owner_event(void *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_a2;

    temp_a2 = (s32)((GameFD1D0TextCursor *)((TimedEffect *)arg0 + 1))->state;
    effect_follow_owner_event(arg1, (s32) arg2, temp_a2, temp_a2 + 4, (s32) arg0);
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
