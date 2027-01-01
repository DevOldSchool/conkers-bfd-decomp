#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/gun_slot_5.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

/* The slot 5 muzzle and flash end are followed by two points defining the casing ejection axis.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gGunSlot5MuzzleOffset = { 10.0f, -102.0f, 75.0f };
const Vec3f gGunSlot5FlashEndOffset = { 10.0f, -151.0f, 105.0f };
const Vec3f gGunSlot5CasingOffset = { -1.0f, -38.0f, 38.0f };
const Vec3f gGunSlot5CasingEndOffset = { -26.0f, -23.0f, 51.0f };

void matrix_transform_offsets(const f32 **, f32 **, s32, s32);

f32 random_fraction(void);
void gun_create_short_flash(void *, s32, void *, void *, void *, s32, s32);
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
void shell_casing_create(void *, void *, s32, void *, f32, s32, s32);
void actor_use_round(void *);
void *bullet_create(void *, void *, void *, void *, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

void gun_slot_5_fire(Actor *owner, s32 eventKey, s32 group) {
    Vec3f position;
    Vec3f direction;
    Vec3f pitchAxis;
    Vec3f tiltedAxis;
    Vec3f casingPosition;
    Vec3f casingDirection;
    f32 sideX;
    f32 sideZ;
    s32 matrix;

    actor_use_round(owner);
    actor_get_aim_vectors(owner, &direction, &pitchAxis, &tiltedAxis, 0.81100005f);
    if (owner->jointMatrices != NULL) {
        const f32 *sources[3];
        f32 *destinations[3];

        matrix = (s32)&owner->jointMatrices[gGunSlot5Joint];
        sources[0] = &gGunSlot5MuzzleOffset.x;
        sources[1] = &gGunSlot5CasingOffset.x;
        sources[2] = &gGunSlot5CasingEndOffset.x;
        destinations[0] = &position.x;
        destinations[1] = &casingPosition.x;
        destinations[2] = &casingDirection.x;
        matrix_transform_offsets(sources, destinations, matrix, 3);
        casingDirection.x -= casingPosition.x;
        casingDirection.y -= casingPosition.y;
        casingDirection.z -= casingPosition.z;
    } else {
        f32 x = direction.x;
        f32 z = direction.z;

        matrix = 0;
        if (0.0001f < fabsf(x) || 0.0001f < fabsf(z)) {
            f32 length = sqrtf(x * x + z * z);
            f32 inverse = 1.0f / length;

            sideZ = z * inverse;
            sideX = -x * inverse;
        } else {
            sideZ = 1.0f;
            sideX = 0.0f;
        }
        position.x = owner->x_position + 34.0f * sideX;
        position.y = owner->y_position + 49.0f;
        position.z = owner->z_position + 34.0f * sideZ;
    }
    bullet_create(&position, &direction, 0, 0, 0, 0, 300.0f, 0.0033333334f,
                   random_fraction() * 10.0f + 25.0f, random_fraction() * 200.0f + 400.0f, 50.0f,
                   (u32)random_u32() % 156U + 0x64, owner, 1, 1, 0, 0, 1, 1,
                   0, 0x35, 0.0f, 0xFF, -1, 0, ((u8 *)&eventKey)[3], group);
    if (owner->jointMatrices != NULL && (owner->hiddenViews & 0xF) != 0xF) {
        muzzle_flash_light_create(&position, ((u8 *)&eventKey)[3], group);
        shell_casing_create(&casingPosition, &casingDirection, matrix, owner, 1.0f, ((u8 *)&eventKey)[3], group);
        if (random_u32() & 1) {
            gun_create_short_flash(owner, gGunSlot5Joint, &gGunSlot5MuzzleOffset, &gGunSlot5FlashEndOffset, &position,
                          ((u8 *)&eventKey)[3], group);
        }
    }
}
void gun_smoke_get_position_5(Actor *actor, s16 attachment, Vec3f *position) {
    s32 matrix;
    const f32 *source;
    f32 *destination;

    matrix = (s32)&actor->jointMatrices[gGunSlot5Joint];
    source = &gGunSlot5MuzzleOffset.x;
    destination = &position->x;
    matrix_transform_offsets(&source, &destination, matrix, 1);
}
f32 random_fraction(void);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32,
                   u8, s32, s16, s32, s32);

void gun_create_short_flash(void *actor, s32 joint, void *startOffset, void *endOffset, void *position,
                   s32 eventKey, s32 group) {
    f32 dimensions[2];
    s32 unused;
    s32 random[2];

    dimensions[1] = (random_fraction() * 1.001f) + 0.60400003f;
    dimensions[0] = (random_fraction() * 5.9f) + 14.1f;
    random[0] = random_u32();
    random[1] = random_u32();
    muzzle_flash_create((s32)actor, (u8)joint, (s32)startOffset, (s32)endOffset, dimensions,
                  (random[0] & 3) + 6, 0xFF,
                  (random_fraction() * 270.0f) + 359.0f, (s32)position, 0xFF, 0,
                  -1, (u8)eventKey, group);
}

/*
 * This unit's complete .data section, 0x80088BA0 plus end-of-object padding to 0x80088BB0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gGunSlot5Joint = 9;
