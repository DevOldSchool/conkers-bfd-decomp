#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/actors/attachment_throw_sprite.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void matrix_decompose(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void guMtxL2F(void *, s32);
void *thrown_sprite_create(void *, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);

s32 attachment_throw_sprite(ActorAttachment *attachment, Actor *actor) {
    s32 kind;
    AnimationPlayback *state;
    s32 base;
    u8 flag;
    Actor *object;
    f32 *m;
    s32 offset;
    u8 transform[0x40];
    f32 out0;
    f32 out1;
    f32 out2;
    s32 extra0;
    s32 extra1;
    s32 extra2;
    f32 out3;
    f32 out4;
    f32 out5;

    state = actor->animation;
    if (state == NULL) {
        return 0;
    }
    kind = actor->animationId.uh;
    if ((kind == 0x14 && 10.0f < state->animationTime) || kind == 0x23) {
        flag = gFrameBufferIndex;
        base = (s32)attachment->matrices;
        offset = (flag == 0) << 6;
        base += offset;
        guMtxL2F(transform, base);
        m = (f32 *)transform;
        m[3] = 0.0f;
        m[7] = 0.0f;
        m[11] = 0.0f;
        m[15] = 1.0f;
        matrix_decompose(transform, (s32)&out0, (s32)&out1, (s32)&out2,
                       (s32)&out3, (s32)&out4, (s32)&out5,
                       (s32)&extra0, (s32)&extra1, (s32)&extra2);
        object = thrown_sprite_create(actor, -1, 0x4E, 0.0f, 0.0f, 0.0f, 0.0f,
                                42.8f, 49.9f, 2.9f, 0xC8);
        object->x_position = out0;
        object->y_position = out1;
        object->z_position = out2;
        object->pitch = out3;
        object->yaw = out4;
        object->roll = out5;
        // RULE-EXCEPTION: value-neutral mask (ruling of 2026-12-25), it changes nothing in a u16; without it the value is in $t6, not $t7 (mfc1 before sh 0x76)
        object->facingAngle = object->moveAngle = (s32)((object->yaw - 90.0f) * 182.04445f) & 0xFFFF;
        return 1;
    }
    return 0;
}
