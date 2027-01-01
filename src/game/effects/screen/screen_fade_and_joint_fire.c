#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/screen/screen_fade_and_joint_fire.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */


s32 screen_effect_fade_in(ScreenEffect *effect) {
    effect_fade_in_alpha(&effect->env[3], effect->timer, *(s16 *)(effect + 1), effect->fadeTime, effect->fadeRate);
    return 1;
}

void matrix_transform_offsets(const f32 **, f32 **, s32, s32);
void shell_casing_create(void *, void *, s32, void *, f32, s32, s32);
void gun_create_short_flash(void *, s32, void *, void *, void *, s32, s32);

void cutscene_fire_joint_14(Actor *owner, s32 eventKey, s32 group) {
    Vec3f muzzle;
    Vec3f casingPosition;
    Vec3f casingDirection;
    s32 matrix;
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x74 that no instruction touches; without this local the frame is 0x98 not 0xa0 (score 280)
    Vec3f *delta = &casingDirection;
    Vec3f muzzleOffset = gSceneJoint14MuzzleOffset;
    Vec3f flashEnd = gSceneJoint14FlashEndOffset;
    Vec3f casingOffset = gSceneJoint14CasingOffset;
    Vec3f casingEnd = gSceneJoint14CasingEndOffset;

    if (owner->jointMatrices == NULL) {
        return;
    }
    {
        const f32 *inputs[3];
        f32 *outputs[3];

        inputs[0] = &muzzleOffset.x;
        inputs[1] = &casingOffset.x;
        inputs[2] = &casingEnd.x;
        outputs[0] = &muzzle.x;
        outputs[1] = &casingPosition.x;
        outputs[2] = &casingDirection.x;
        matrix = (s32)&owner->jointMatrices[14];
        matrix_transform_offsets(inputs, outputs, matrix, 3);
        delta->x -= casingPosition.x;
        delta->y -= casingPosition.y;
        delta->z -= casingPosition.z;
    }
    // RULE-EXCEPTION: eventKey uses lbu 0xA7($sp) for each call, as in the reference. (u8)eventKey scores 690
    gun_create_short_flash(owner, 0xE, &muzzleOffset, &flashEnd, &muzzle, ((u8 *)&eventKey)[3], group);
    shell_casing_create(&casingPosition, delta, matrix, owner, 1.0f, ((u8 *)&eventKey)[3], group);
}
