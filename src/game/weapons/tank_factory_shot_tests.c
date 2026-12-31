#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/tank_factory_shot_tests.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_code_selected_segments.md
 */

/* Effect positions, then the starting points and model indices for the four fragments.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gEventExplosionPosition = { -304.75f, 304.5f, 6214.25f };
const Vec3f gEventExplosionSmokePosition = { -304.75f, 250.0f, 6214.25f };
const Vec3f gEventExplosionFragmentPositions[4] = {
    { -309.0f, 335.0f, 6247.0f },
    { -312.0f, 266.0f, 6251.0f },
    { -299.0f, 269.0f, 6178.0f },
    { -299.0f, 348.0f, 6181.0f },
};
const u8 gEventExplosionFragmentModels[4] = { 0xA8, 0xA9, 0xAA, 0xAB };

s32 tank_factory_test_shot_segment(Vec3f *, f32 *, void *);

s32 tank_factory_test_rocket_step(Vec3f *start, Vec3f *delta, void *hit) {
    f32 end[3];
    Vec3f *step = delta;

    end[0] = start->x + step->x;
    end[1] = start->y + step->y;
    end[2] = start->z + step->z;
    return tank_factory_test_shot_segment(start, end, hit);
}
void zone_set_disabled(u32, s32);
void *actor_find_by_id(u8);
s32 zone_test_cylinder_segment();
void tank_factory_explode_target(void *, u8, s32);
/* This unit's complete .data section, two id tables at 0x80088AA0-0x80088AD0.
 * 0x80088AD0 is only the loop bound of gTankFactoryBlockZones.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 gTankFactoryTargetZones[] = { 1, 2, 4, 3 };
s32 gTankFactoryBlockZones[] = { 45, 46, 47, 48, 49, 50, 51, 52 };

s32 tank_factory_test_shot_segment(Vec3f *start, f32 *end, void *hit) {
    s32 i;
    s32 zoneId;
    Actor *targetActor = actor_find_by_id(9);

    if (targetActor != 0) {
        for (i = 0; i < 4; i++) {
            zoneId = gTankFactoryTargetZones[i];
            if (zone_test_cylinder_segment(&gZones[zoneId], start, end, hit) != 0) {
                zone_set_disabled(zoneId, 1);
                targetActor->unk2E8 = i + 1;
                tank_factory_explode_target(&gZones[zoneId], 0xFF, 1);
                return 1;
            }
        }
        for (i = 0; i < 8; i++) {
            if (zone_test_cylinder_segment(&gZones[gTankFactoryBlockZones[i]], start, end, hit) != 0) {
                return 1;
            }
        }
        return 0;
    }
    if (zone_test_cylinder_segment(&gZones[76], start, end, hit) != 0) {
        gZones[76].unk_18.w = 1;
    }
    return 0;
}
f32 math_angle_difference(f32, f32);
void placed_object_rebound_x(PlacedObject *);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void placed_object_update_proximity_tilt(PlacedObject *object) {
    f32 velocity;
    f32 dx;
    f32 target;
    f32 dy;
    f32 damping;
    f32 acceleration;
    f32 dz;
    f32 angle;
    f32 before;
    PlacedObject *state;
    f32 distance, delta, magnitude;
    s32 flags;

    state = object;
    flags = state->state;
    if ((flags & 3) != 3) {
        if ((flags & 3) != 2) {
            if (state->flags & 4) {
                if (gActors[0].extension->slamLanded != 0) {
                    state->state = flags & 0xFFFC;
                    state->state |= 2;
                    state->settings.w = 0;
                    state->unk_7C.f = 0.5f;
                    state->unk_80.f = 0.3f;
                    state->unk_84.f = 0.0f;
                }
                dz = (f32)state->z - gActors[0].z_position;
                dx = (f32)state->x - gActors[0].x_position;
                dy = (f32)state->y - gActors[0].y_position;
                distance = sqrtf(dz * dz + (dx * dx + dy * dy));
                if (distance > 740.0f) {
                    distance = 740.0f;
                }
                target = distance * 0.010810811f + -40.0f;
            } else {
                target = -40.0f;
            }
            angle = state->angleX;
            damping = state->unk_7C.f;
            acceleration = state->unk_80.f;
            velocity = state->unk_84.f;
            if (angle != target || velocity != 0.0f) {
                angle += velocity * (f32)gFrameTicks;
                delta = math_angle_difference(angle, target);
                magnitude = fabsf(delta);
                if (delta > 0.0f) {
                    velocity += magnitude * acceleration;
                } else {
                    velocity -= magnitude * acceleration;
                }
                velocity *= damping;
                if (fabsf(delta) < 0.01f && fabsf(velocity) < 0.01f) {
                    velocity = 0.0f;
                    angle = target;
                } else if (angle < 0.0f) {
                    angle += 360.0f;
                } else if (angle >= 360.0f) {
                    angle -= 360.0f;
                }
                state->unk_84.f = velocity;
            }
            state->angleX = angle;
            return;
        }
        before = state->angleX;
        placed_object_rebound_x(object);
        if (before == state->angleX) {
            state->state &= 0xFFFC;
            state->state |= 3;
            state->angleX = 0.0f;
        }
    }
}
f32 random_fraction(void);
void smoke_column_create(void *, s16, u8, s32);
void *camera_shake_effect_create(u8, u8, void *, u8, s32);
void explosion_sparks_create(void *, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);

void event_create_explosion_with_fragments(void) {
    camera_shake_effect_create(2, gPlayerViewLastIndexByte, NULL, 255, 1);
    smoke_column_create((Vec3f *)&gEventExplosionSmokePosition, (s16)(random_u32() % 62U + 120), 255, 1);
    explosion_sparks_create((Vec3f *)&gEventExplosionPosition, 255, 1);
    explosion_light_create((f32 *)&gEventExplosionPosition.x, 255, 1);
    model_effect_create_expanding((Vec3f *)&gEventExplosionPosition, random_fraction() * 4.0f + 12.0f, 1.6409999f,
                 (f32)(random_u32() % 56U + 200), 0.0f, 255, 1);
    {
        ModelEffectParams packet;
        u8 fragment;

        packet.yScale = 1.0f;
        packet.xzScale = 1.0f;
        packet.groundOffset = 9.0f;
        packet.bounce = 0.43500003f;
        packet.rotation = gVectorZero;
        packet.rotationSpeed.y = 0.0f;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.flags = 0x29E9;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 255;
        packet.updateCallback = 13;
        packet.updateCallback2 = 0;
        packet.groundCallback = 12;
        packet.secondListCallback = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.impactCallback = 0;
        packet.matrixCallback = 2;
        packet.lightMode = 2;
        packet.actor = 0;
        packet.actorKey = 0;
        packet.fadeTime = 25;
        packet.fadeRate = 10;
        packet.soundHandle = 0;
        for (fragment = 0; fragment < 4; fragment++) {
            packet.position = gEventExplosionFragmentPositions[fragment];
            math_spherical_to_vector((s16)(random_u32() % 26U + 45), (s16)((random_u32() & 15) - 25),
                         random_fraction() * 30.0f + 15.0f, &packet.velocity);
            packet.rotationSpeed.x = random_fraction() * 15.108001f + -7.5540004f;
            packet.rotationSpeed.z = random_fraction() * 15.108001f + -7.5540004f;
            packet.gravity = random_fraction() * 0.61700004f + -1.621f;
            packet.timer = random_u32() % 51U + 50;
            packet.modelIndex = gEventExplosionFragmentModels[fragment];
            model_effect_create_with_params(&packet, 3, 255, 0, 0, 255, 1);
        }
    }
}

void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void tank_factory_explode_target(void *zone, u8 eventKey, s32 group) {
    Vec3f position;
    f32 random;
    f32 halfHeight;
    RumbleEffectParams rumble;
    f32 size;
    u8 index;

    position.x = ((s16 *)zone)[0];
    position.y = ((s16 *)zone)[1];
    position.z = ((s16 *)zone)[2];
    halfHeight = ((s16 *)zone)[4] * 0.5f;
    smoke_column_create(&position, (s16)((random_u32() % 101U) + 0x12C),
                  eventKey, group);
    rumble.flags = 1;
    rumble.timer = (random_u32() % 21U) + 0xF;
    rumble.strength = 0;
    rumble.updateCallback = -1;
    rumble.viewMask = 1;
    rumble_effect_create(&rumble, 0, eventKey, group);
    camera_shake_effect_create(0, 0, 0, eventKey, group);
    size = 1.6409999f;
    index = 0;
    do {
        explosion_light_create(&position, eventKey, group);
        explosion_sparks_create(&position, eventKey, group);
        random = random_fraction();
        model_effect_create_expanding(&position, random * 4.0f + 12.0f, size,
                     (f32)((random_u32() % 56U) + 0xC8), 0.0f, eventKey, group);
        index++;
        position.y += halfHeight;
    } while (index < 2);
}
