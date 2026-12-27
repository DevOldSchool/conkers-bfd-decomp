#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12BD10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

/* Four points relative to the model joint in D_80088BA0 (9): the start and end of a beam, and an origin with a second point whose difference gives a direction.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A2000 = { 10.0f, -102.0f, 75.0f };
const Vec3f D_800A200C = { 10.0f, -151.0f, 105.0f };
const Vec3f D_800A2018 = { -1.0f, -38.0f, 38.0f };
const Vec3f D_800A2024 = { -26.0f, -23.0f, 51.0f };

void matrix_transform_offsets(s32 *, s32 *, s32, s32);

f32 random_fraction(void);
void func_150FEC28(void *, s32, void *, void *, void *, s32, s32);
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
void shell_casing_create(void *, void *, s32, void *, f32, s32, s32);
void actor_use_round(void *);
void *bullet_create(void *, void *, void *, void *, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

void func_150FE860(Actor *owner, s32 arg1, s32 group) {
    Vec3f position;
    Vec3f direction;
    Vec3f right;
    Vec3f up;
    Vec3f origin;
    Vec3f delta;
    f32 sideX;
    f32 sideZ;
    s32 matrix;

    actor_use_round(owner);
    actor_get_aim_vectors(owner, &direction, &right, &up, 0.81100005f);
    if (owner->jointMatrices != NULL) {
        s32 sources[3];
        s32 destinations[3];

        matrix = (s32)&owner->jointMatrices[D_80088BA0];
        sources[0] = (s32)&D_800A2000;
        sources[1] = (s32)&D_800A2018;
        sources[2] = (s32)&D_800A2024;
        destinations[0] = (s32)&position;
        destinations[1] = (s32)&origin;
        destinations[2] = (s32)&delta;
        matrix_transform_offsets(sources, destinations, matrix, 3);
        delta.x -= origin.x;
        delta.y -= origin.y;
        delta.z -= origin.z;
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
                   0, 0x35, 0.0f, 0xFF, -1, 0, ((u8 *)&arg1)[3], group);
    if (owner->jointMatrices != NULL && (owner->hiddenViews & 0xF) != 0xF) {
        muzzle_flash_light_create(&position, ((u8 *)&arg1)[3], group);
        shell_casing_create(&origin, &delta, matrix, owner, 1.0f, ((u8 *)&arg1)[3], group);
        if (random_u32() & 1) {
            func_150FEC28(owner, D_80088BA0, &D_800A2000, &D_800A200C, &position,
                          ((u8 *)&arg1)[3], group);
        }
    }
}
void func_150FEBC8(Actor *arg0, s32 arg1, s32 arg2) {
    s32 matrix;
    s32 source;
    s32 destination;

    matrix = (s32)&arg0->jointMatrices[D_80088BA0];
    source = (s32) &D_800A2000;
    destination = arg2;
    matrix_transform_offsets(&source, &destination, matrix, 1);
}
f32 random_fraction(void);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32,
                   u8, s32, s16, s32, s32);

void func_150FEC28(void *actor, s32 arg1, void *arg2, void *arg3, void *arg4,
                   s32 arg5, s32 group) {
    f32 speed[2];
    s32 unused;
    s32 random[2];

    speed[1] = (random_fraction() * 1.001f) + 0.60400003f;
    speed[0] = (random_fraction() * 5.9f) + 14.1f;
    random[0] = random_u32();
    random[1] = random_u32();
    muzzle_flash_create((s32)actor, (u8)arg1, (s32)arg2, (s32)arg3, speed,
                  (random[0] & 3) + 6, 0xFF,
                  (random_fraction() * 270.0f) + 359.0f, (s32)arg4, 0xFF, 0,
                  -1, (u8)arg5, group);
}

/*
 * This unit's complete .data section, 0x80088BA0 plus end-of-object padding to 0x80088BB0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80088BA0 = 9;
