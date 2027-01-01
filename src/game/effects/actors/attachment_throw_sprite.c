#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/actors/attachment_throw_sprite.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

void guMtxL2F(f32 [4][4], Mtx *);
void *thrown_sprite_create(void *, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32);

s32 attachment_throw_sprite(ActorAttachment *attachment, Actor *actor) {
    s32 kind;
    AnimationPlayback *state;
    Mtx *matrices;
    u8 frame;
    Actor *object;
    f32 (*matrix)[4];
    s32 previousFrame;
    f32 transform[4][4];
    f32 out0;
    f32 out1;
    f32 out2;
    f32 extra0;
    f32 extra1;
    f32 extra2;
    f32 out3;
    f32 out4;
    f32 out5;

    state = actor->animation;
    if (state == NULL) {
        return 0;
    }
    kind = actor->animationId.uh;
    if ((kind == 0x14 && 10.0f < state->animationTime) || kind == 0x23) {
        frame = gFrameBufferIndex;
        matrices = (Mtx *)attachment->matrices;
        previousFrame = frame == 0;
        matrices += previousFrame;
        guMtxL2F(transform, matrices);
        // RULE-EXCEPTION: local alias, writing transform directly shrinks the US frame at 0x150C8730 from 0xC0 to 0xB8 (score 121).
        matrix = transform;
        matrix[0][3] = 0.0f;
        matrix[1][3] = 0.0f;
        matrix[2][3] = 0.0f;
        matrix[3][3] = 1.0f;
        matrix_decompose(transform, &out0, &out1, &out2,
                       &out3, &out4, &out5,
                       &extra0, &extra1, &extra2);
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
