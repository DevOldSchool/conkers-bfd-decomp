#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_10D7B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void *func_1513BAE8(void);

/* Two points that func_150E06D8 hands to muzzle_flash_create (the first also to matrix_transform_offsets), a row for each index.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A0F70[2] = { { 17.0f, 0.0f, 90.0f }, { -17.0f, 0.0f, 90.0f } };
const Vec3f D_800A0F88[2] = { { 17.0f, 0.0f, 150.0f }, { -17.0f, 0.0f, 150.0f } };

void func_150E0300(void) {
    if (D_80088980 == 0) {
        point_light_set_group_disabled(6, 0);
        func_1513BAE8();
        D_80088980 = 1;
    }
}

void func_150E0348(Actor *arg0, u8 arg1, s32 group) {
    struct {
        s32 sp18;
        s32 sp1C;
        u8 sp20;
        u8 pad21[3];
        void *sp24;
        s8 sp28;
        u8 pad29[3];
        Vec3f sp2C;
        f32 sp38;
        f32 sp3C;
        s16 sp40;
        s8 sp42;
        s8 sp43;
        s8 sp44;
        s8 sp45;
    } packet;

    packet.sp18 = 0;
    packet.sp1C = 0;
    packet.sp20 = arg0->unique_id;
    packet.sp28 = 0;
    packet.sp24 = arg0;
    packet.sp2C = gVectorZero;
    packet.sp40 = 0x12C;
    packet.sp42 = 0x1B;
    packet.sp43 = 0xB;
    packet.sp44 = -1;
    packet.sp45 = 0;
    packet.sp38 = 10.900001f;
    packet.sp3C = 0.23121f;
    blood_drip_create(&packet, 0, arg1, group);
}
/* Call context: random_u32: unique active declaration in the allowed source */
/* Call context: random_fraction: unique active declaration in the allowed source */
/* Call context: math_spherical_to_vector: matched US definition in src/game/game_16EE20.c */
/* Call context: particle_stream_create_sprite: unique active project prototype */
f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
s32 particle_stream_create_sprite(f32 *, f32 *, f32 *, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                                  s32, s32);

void blood_drip_emit_sparks(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, BloodDripEffect *arg6) {
    f32 position[3];
    f32 direction[3];
    f32 acceleration[3];
    f32 scale;
    f32 size_random;
    u32 random_b;
    u32 random_a;
    f32 alpha_random;

    position[0] = arg0;
    position[1] = arg1;
    position[2] = arg2;
    random_a = random_u32();
    random_b = random_u32();
    alpha_random = random_fraction();
    math_spherical_to_vector((s16) (random_a & 0xFF), (s16) ((random_b % 65U) - 0x20), alpha_random * 5.87f, &direction[0]);
    scale = (random_fraction() * 0.16900001f) + 0.186f;
    acceleration[0] = 0.0f;
    acceleration[1] = 0.0f;
    acceleration[2] = 0.0f;
    direction[0] += -arg3 * gFrameTimeStepInverse * scale;
    direction[1] += -arg4 * gFrameTimeStepInverse * scale;
    direction[2] += -arg5 * gFrameTimeStepInverse * scale;
    alpha_random = random_fraction();
    size_random = random_fraction();
    random_a = random_u32();
    random_b = random_u32();
    particle_stream_create_sprite(&position[0], &acceleration[0], &direction[0], 0.986891f,
                                  (alpha_random * 0.23f) + -0.337f, (size_random * 200.0f) + 150.0f,
                                  (random_a % 26U) + 0x28, (random_b % 201U) + 0x37, 0x1E, 0x14, 0, -1, 0x34, 0x35,
                                  0x34, (s32) arg6->unk_0C, (s32) arg6->link.group);
}

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void placed_object_fade_by_camera_distance(PlacedObject *object) {
    f32 dx;
    f32 dy;
    f32 distance;
    f32 dz;
    s32 alpha;
    f32 fadeEnd = 3850.0f;

    dz = gCameras->position.z - (f32)object->z;
    dx = gCameras->position.x - (f32)object->x;
    dy = gCameras->position.y - (f32)object->y;
    distance = sqrtf((dz * dz) + ((dx * dx) + (dy * dy)));
    if (distance <= 2570.0f) {
        alpha = 0xFF;
    } else if (distance >= fadeEnd) {
        alpha = 0;
    } else {
        alpha = 255 - (distance - 2570.0f) * (1 / (fadeEnd - 2570.0f)) * 255.0f;
    }
    object->alpha = alpha;
}
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void matrix_transform_offsets(s32 *, s32 *, s32, s32);
f32 random_fraction(void);

#define RAND_RANGE(min, range) (random_fraction() * (range) + (min))

void func_150E06D8(Actor *actor, u8 arg1, u8 arg2, s32 group) {
    s32 position[3];
    f32 dimensions[3];
    s32 *source;
    s32 *target;

    if (actor->jointMatrices == NULL) {
        return;
    }
    // RULE-EXCEPTION: interchangeable, the reference loads arg1 and multiplies it by 12 again for the call (0x150E07BC); with
    // the same spelling of the address here and there the product is kept in between (score 2401)
    source = (s32 *)((u8 *)D_800A0F70 + arg1 * sizeof(Vec3f));
    target = position;
    matrix_transform_offsets((s32 *)&source, (s32 *)&target,
                  (s32)&actor->jointMatrices[D_80088988], 1);
    dimensions[1] = RAND_RANGE(2.0f, 1);
    dimensions[0] = RAND_RANGE(28.0f, 14.0f);
    muzzle_flash_create((s32)actor, D_80088988,
                   (s32)(D_800A0F70 + arg1),
                   (s32)(D_800A0F88 + arg1),
                   dimensions, (random_u32() % 3U) + 4,
                   (random_u32() % 156U) + 0x64,
                   RAND_RANGE(400.0f, 300.0f),
                   (s32)position, 0xFF, 0, -1, arg2, group);
}
