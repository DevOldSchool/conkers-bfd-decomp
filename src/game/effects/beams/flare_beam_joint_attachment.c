#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/flare_beam_joint_attachment.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_preserved_helper_groups.md
 */

void *memcpy(void *, const void *, u32);
s32 flare_beam_effect_create(void *, u32, BeamEffectParams *, u8, u8, u8, u8, s8, u8, s32);

s32 flare_beam_create_on_joint(BeamEffectParams *params, void *shape, void *attachment, u8 updateCallback,
                               u8 updateCallback2, u8 expiredCallback, u8 flips) {
    s32 result;

    ((FlareBeamState *)shape)->callbackSet = 0xB;
    result = flare_beam_effect_create(shape, 0x80, params, updateCallback, updateCallback2, expiredCallback, flips,
                                      -1, 0xFF, 1);
    if (result != 0) {
        FlareBeamEffect *destination = (FlareBeamEffect *)result + 1;

        memcpy(destination, attachment, 0x20);
    } else {
        return 0;
    }
    return result;
}
typedef s32 (*JointFlareTest)(void *, u8 *);
void *actor_find_by_id(u8);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

s32 flare_beam_update_on_joint(FlareBeamEffect *flare) {
    JointFlareAttachment *attachment = (JointFlareAttachment *)(flare + 1);

    if (attachment->target == NULL) {
        if ((attachment->target = actor_find_by_id(attachment->actorKey)) == NULL) {
            return 0;
        }
    }
    if (attachment->target->interaction_state != 0 && attachment->target->unique_id == attachment->actorKey) {
        if (attachment->visibilityTest != -1) {
            u8 visible;

            if (gFlareBeamVisibilityTests[attachment->visibilityTest](flare, &visible) != 0) {
                if (visible == 0) {
                    return 1;
                }
            } else {
                return 0;
            }
        }
        if (attachment->target->jointMatrices != NULL) {
            f32 (*matrix)[4] = attachment->target->jointMatrices[attachment->jointIndex];

            matrix_transform_point(matrix, attachment->startOffset[0], attachment->startOffset[1],
                                   attachment->startOffset[2],
                          &flare->beam.position.x, &flare->beam.position.y, &flare->beam.position.z);
            matrix_transform_point(matrix, attachment->endOffset[0], attachment->endOffset[1],
                                   attachment->endOffset[2],
                          &flare->beam.unk_40.x, &flare->beam.unk_40.y, &flare->beam.unk_40.z);
            flare->beam.flags |= 2;
            flare->beam.flags &= ~4;
        } else {
            flare->beam.flags &= ~2;
        }
    } else {
        return 0;
    }
    return 1;
}

s32 flare_beam_test_texture_index(FlareBeamEffect *flare, s8 *visible) {
    s32 mode;
    FlareBeamState *shape = &flare->flare;
    f32 tint;

    mode = ((JointFlareAttachment *)(flare + 1))->target->textureIndex[0] - 0xF;
    switch (mode) {
    default:
        tint = 0.6f;
        shape->nearTint = tint;
        shape->farTint = tint;
        flare->beam.blue = 0;
        flare->beam.green = 0;
        flare->beam.red = 0xFF;
        *(u8 *)visible = 1;
        break;
    case 0:
        flare->beam.flags &= ~2;
        *(u8 *)visible = 0;
        break;
    case 1:
        tint = 0.3f;
        shape->nearTint = tint;
        shape->farTint = tint;
        flare->beam.red = 0x80;
        flare->beam.green = 0;
        flare->beam.blue = 0;
        *(u8 *)visible = 1;
        break;
    case 2:
        tint = 0.6f;
        shape->nearTint = tint;
        shape->farTint = tint;
        flare->beam.red = 0xFF;
        flare->beam.green = 0;
        flare->beam.blue = 0;
        *(u8 *)visible = 1;
        break;
    }
    return 1;
}
s32 flare_beam_test_blink(FlareBeamEffect *flare, s8 *visible) {
    s32 success;
    u8 show;

    show = 1;
    success = 1;
    if (((JointFlareAttachment *)(flare + 1))->target->blinkControl[0] != 0) {
        flare->beam.flags = flare->beam.flags & ~2;
        *visible = 0;
    } else {
        *visible = show;
    }
    return success;
}
s32 flare_beam_test_expression(FlareBeamEffect *flare, s8 *visible) {
    s32 success;
    s32 show;

    success = 1;
    show = 1;
    if (((JointFlareAttachment *)(flare + 1))->target->expression == 0) {
        flare->beam.flags = flare->beam.flags & ~2;
        *visible = 0;
    } else {
        *visible = show;
    }
    return success;
}
void flare_beam_joint_event(FlareBeamEffect *flare, EffectEvent *event, u8 code) {
    Actor *first;
    JointFlareAttachment *attachment;

    attachment = (JointFlareAttachment *)(flare + 1);
    if (code == 0x2D) {
        first = event->subject.actor;
        if (first == attachment->target) {
            attachment->target = event->unk_04.actor;
            attachment->actorKey = event->unk_09;
            return;
        }
        if (attachment->target == event->unk_04.actor) {
            attachment->target = first;
            attachment->actorKey = event->unk_08;
        }
    }
}

/*
 * This unit's complete .data section, 0x8008D5A0-0x8008D5B0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gFlareBeamVisibilityTests[])(void *, u8 *) = {
    (JointFlareTest)flare_beam_test_texture_index,
    (JointFlareTest)flare_beam_test_blink,
    (JointFlareTest)flare_beam_test_expression,
    (JointFlareTest)flare_beam_test_neutral_expression,
};
