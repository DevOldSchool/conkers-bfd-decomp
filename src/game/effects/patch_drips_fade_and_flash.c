#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/patch_drips_fade_and_flash.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void *patch_mesh_create(void);

/* cutscene_flash_joint_2 passes a pair to muzzle_flash_create and transforms the first point for the sprite.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gCutsceneFlashStarts[2] = { { 17.0f, 0.0f, 90.0f }, { -17.0f, 0.0f, 90.0f } };
const Vec3f gCutsceneFlashEnds[2] = { { 17.0f, 0.0f, 150.0f }, { -17.0f, 0.0f, 150.0f } };

void patch_mesh_enable_once(void) {
    if (gPatchMeshStarted == 0) {
        point_light_set_group_disabled(6, 0);
        patch_mesh_create();
        gPatchMeshStarted = 1;
    }
}

void projectile_create_drip(Actor *actor, u8 eventKey, s32 group) {
    struct {
        s32 frame0;
        s32 frame1;
        u8 actorKey;
        u8 unk_9[3];
        void *owner;
        s8 joint;
        u8 unk_11[3];
        Vec3f offset;
        f32 radius;
        f32 rate;
        s16 timer;
        s8 flags;
        s8 emitter;
        s8 updateCallback;
        s8 callbackSet;
    } packet;

    packet.frame0 = 0;
    packet.frame1 = 0;
    packet.actorKey = actor->unique_id;
    packet.joint = 0;
    packet.owner = actor;
    packet.offset = gVectorZero;
    packet.timer = 0x12C;
    packet.flags = 0x1B;
    packet.emitter = 0xB;
    packet.updateCallback = -1;
    packet.callbackSet = 0;
    packet.radius = 10.900001f;
    packet.rate = 0.23121f;
    blood_drip_create(&packet, 0, eventKey, group);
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
                                  0x34, (s32) arg6->eventKey, (s32) arg6->link.group);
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
void matrix_transform_offsets(const f32 **, f32 **, s32, s32);
f32 random_fraction(void);

#define RAND_RANGE(min, range) (random_fraction() * (range) + (min))

void cutscene_flash_joint_2(Actor *actor, u8 variant, u8 eventKey, s32 group) {
    f32 position[3];
    f32 dimensions[3];
    const f32 *source;
    f32 *target;

    if (actor->jointMatrices == NULL) {
        return;
    }
    // RULE-EXCEPTION: interchangeable, the reference loads variant and multiplies it by 12 again for the call (0x150E07BC); with
    // the same spelling of the address here and there the product is kept in between (score 2401)
    source = (const f32 *)((const u8 *)gCutsceneFlashStarts + variant * sizeof(Vec3f));
    target = position;
    matrix_transform_offsets(&source, &target,
                  (s32)&actor->jointMatrices[gCutsceneFlashJoint], 1);
    dimensions[1] = RAND_RANGE(2.0f, 1);
    dimensions[0] = RAND_RANGE(28.0f, 14.0f);
    muzzle_flash_create((s32)actor, gCutsceneFlashJoint,
                   (s32)(gCutsceneFlashStarts + variant),
                   (s32)(gCutsceneFlashEnds + variant),
                   dimensions, (random_u32() % 3U) + 4,
                   (random_u32() % 156U) + 0x64,
                   RAND_RANGE(400.0f, 300.0f),
                   (s32)position, 0xFF, 0, -1, eventKey, group);
}
