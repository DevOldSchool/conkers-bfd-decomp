#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/weapons/scattered_bullet.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

/* Ray segment ends, then two muzzle start and end points and their joints.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gScatteredShotRayStart[3] = { -40.0f, 0.0f, 57.0f };
const f32 gScatteredShotRayEnd[3] = { -40.0f, 0.0f, 160.0f };
const Vec3f gScatteredShotMuzzles[2] = {
    { 17.0f, 0.0f, 570.0f },
    { -17.0f, 0.0f, 570.0f },
};
const Vec3f gScatteredShotFlashTargets[2] = {
    { 17.0f, 0.0f, 700.0f },
    { -17.0f, 0.0f, 700.0f },
};
const u8 gScatteredShotJoints[2] = { 2, 4 };

s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *,
                  void *, f32);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
f32 random_fraction(void);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
s32 bullet_create(f32 *, f32 *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8,
                  u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

s32 actor_fire_scattered_bullet(Actor *actor, s32 side, s32 eventKey, s32 group) {
    s32 value;
    Vec3f start;
    Vec3f direction;
    Vec3f position;
    Vec3f *velocity;
    Vec3f offset;
    f32 *inputs[2];
    f32 *outputs[2];
    f32 *input;
    f32 *output;
    Vec3f hit;
    f32 scatter[2];
    LightSettings light;
    s32 lightPosition[3];
    f32 motion[2];
    f32 random2;
    u32 random;
    f32 random1;
    u32 scratch;

    if (actor == NULL) {
        return 0;
    }
    if (((u8 *)&side)[3] >= 2) {
        return 0;
    }
    if (actor->jointMatrices == NULL) {
        return 0;
    }
    inputs[0] = (f32 *)gScatteredShotRayStart;
    inputs[1] = (f32 *)gScatteredShotRayEnd;
    outputs[0] = &start.x;
    outputs[1] = &direction.x;
    matrix_transform_offsets(inputs, outputs, (s32)&actor->jointMatrices[2], 2);
    direction.x -= start.x;
    direction.y -= start.y;
    direction.z -= start.z;
    {
        u8 *bone;

        value = ((u8 *)&side)[3];
        input = (f32 *)&gScatteredShotMuzzles[value];
        output = &position.x;
        scratch = (u32)&actor->jointMatrices[gScatteredShotJoints[value]];
        bone = (u8 *)&gScatteredShotJoints[value];
        matrix_transform_offsets(&input, &output, scratch, 1);
        if (collision_cast_ray(start.x, start.y, start.z, direction.x, direction.y, direction.z, NULL,
                          NULL, &hit.x, &hit.y, &hit.z, NULL, NULL, NULL, 0.0f) != 0) {
            void math_polar_to_xy(s16, f32, f32 *, f32 *);

            random = random_u32();
            random1 = random_fraction();
            math_polar_to_xy((s16)(random & 0xFF), random1 * 80.0f, &scatter[0], &scatter[1]);
            hit.x += scatter[0];
            hit.z += scatter[1];
            velocity = &offset;
            offset.x = hit.x - position.x;
            offset.y = hit.y - position.y;
            offset.z = hit.z - position.z;
        } else {
            velocity = &direction;
        }
        random1 = random_fraction();
        random2 = random_fraction();
        random_u32();
        value = bullet_create(&position.x, &velocity->x, 0, 0, 0, 0, 130.0f, 0.0076923077f,
                              random1 * 18.0f + 29.0f, random2 * 400.0f + 262.0f, 100.0f, 255,
                              actor, 1, 1, 0, 0, 0, 1, 3, 0x1A, 0.0f, 255, -1, 0, ((u8 *)&eventKey)[3],
                              group);
        {
            LightEffect *light_effect_create(LightSettings *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

            light.flags = 3;
            light.updateCallback = -1;
            light.timer = random_u32() % 3U + 3;
            light.callbackSet = 0;
            lightPosition[0] = position.x;
            lightPosition[1] = position.y;
            lightPosition[2] = position.z;
            scratch = random_u32() % 13U + 90;
            light_effect_create(&light, lightPosition, scratch, 255, 255, 255, 255, 0, 0,
                          ((u8 *)&eventKey)[3], group);
        }
        motion[1] = (random_fraction() * 2586.0f + 1758.0f) * 0.001f;
        motion[0] = (random_fraction() * 1357.0f + 968.0f) * 0.1f;
        scratch = random_u32();
        random = random_u32();
        random1 = random_fraction();
        muzzle_flash_create((s32)actor, *bone, (s32)((u8 *)gScatteredShotMuzzles + ((u8 *)&side)[3] * 12),
                      (s32)((u8 *)gScatteredShotFlashTargets + ((u8 *)&side)[3] * 12), motion, scratch % 6U + 6,
                      random % 52U + 0xC1, random1 * 1077.0f + 4000.0f,
                      (s32)&position, 255, 0, -1, ((u8 *)&eventKey)[3], group);
    }
    return value;
}
s32 actor_is_other_active_conker_or_tank(Actor *candidate, void *excluded) {
    s32 model;

    if (candidate == excluded) {
        return 0;
    }
    if (candidate->interaction_state == 0) {
        return 0;
    }
    model = candidate->id;
    if (model == 0xFF) {
        return 0;
    }
    if ((model == 0) || (model == 1) || (model == 2) || (model == 3) ||
        (model == 4) || (model == 0x28) || (model == 0x77)) {
        return 1;
    }
    return 0;
}
void bullet_create_surface_effects(void *, f32, f32, f32, f32, u8, u8, u8);

void bullet_end_full_impact(void *bullet) {
    bullet_create_surface_effects(bullet, 1.0f, 1.0f, 1.0f, 0.0f, 0xFF, 0xFF, 0xFF);
}
