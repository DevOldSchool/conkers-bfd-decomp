#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/zones/damage_release_and_cutscene_gun.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct DamageStageSelection {
    s32 zone;
    u8 selector;
} DamageStageSelection;


void damage_stages_finish_pair(u8 pairIndex) {
    DamageStageSelection message;

    message.zone = 0;
    message.selector = gDamageStageSelectorPairs[pairIndex].first;
    timed_effect_send_event((void *)(s32)&message, 0x42);
    message.selector = gDamageStageSelectorPairs[pairIndex].second;
    timed_effect_send_event((void *)(s32)&message, 0x42);
}
void damage_stages_before_free_noop(u8 *timer) {

}

void damage_stages_free_later(void *timer) {
    damage_stages_before_free_noop(timer);
    timed_effect_free_later(timer);
}

void damage_stages_free(void *timer) {
    damage_stages_before_free_noop(timer);
    timed_effect_free(timer);
}
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void matrix_transform_offsets(const f32 **, f32 **, s32, s32);
f32 random_fraction(void);

#define RAND_RANGE(min, range) (random_fraction() * (range) + (min))

void cutscene_create_joint_23_flash(Actor *actor, u8 eventKey, s32 group) {
    f32 position[3];
    s32 matrix;
    f32 dimensions[2];
    const f32 *source;
    f32 *target;

    if (actor->jointMatrices == 0) {
        return;
    }
    source = &gSceneFlashMuzzleOffset.x;
    target = position;
    matrix = (s32)actor->jointMatrices[gSceneFlashJoint];
    matrix_transform_offsets(&source, &target, matrix, 1);
    dimensions[1] = RAND_RANGE(2.0f, 1);
    dimensions[0] = RAND_RANGE(28.0f, 14.0f);
    muzzle_flash_create((s32)actor, gSceneFlashJoint, (s32)&gSceneFlashMuzzleOffset, (s32)&gSceneFlashEndOffset,
                   dimensions, (random_u32() % 3U) + 4,
                   (random_u32() % 156U) + 0x64,
                   RAND_RANGE(400.0f, 300.0f),
                   (s32)position, 0xFF, 0, -1, eventKey, group);
}

ActorAttachment *carried_gun_find_attachment(Actor *);
void carried_gun_create_flash_rays(Vec3f *, Vec3f *, u8, s32);
s32 carried_gun_transform_points(Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Actor *, ActorAttachment *);
void shell_casing_create(void *, Vec3f *, s32, Actor *, f32, s32, s32);

void cutscene_fire_carried_gun(Actor *owner, u8 eventKey, s32 group) {
    Vec3f flashPoints[6];
    Vec3f muzzle;
    Vec3f casingPosition;
    Vec3f casingDirection;
    Vec3f shotPosition;
    ActorAttachment *attachment;

    attachment = carried_gun_find_attachment(owner);
    if (attachment != NULL) {
        if (carried_gun_transform_points(flashPoints, &muzzle, &casingPosition, &casingDirection,
                                         &shotPosition, owner, attachment) != 0) {
            muzzle_flash_light_create(&muzzle, eventKey, group);
            shell_casing_create(&casingPosition, &casingDirection, (s32)owner->jointMatrices[attachment->joint],
                                owner, 1.0f, eventKey, group);
            carried_gun_create_flash_rays(&muzzle, flashPoints, eventKey, group);
        }
    }
}

/*
 * This unit's complete .data section, 0x80088B50 plus end-of-object padding to 0x80088B60.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gSceneFlashJoint = 23;
