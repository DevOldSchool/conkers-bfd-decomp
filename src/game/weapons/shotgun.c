#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/shotgun.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

typedef struct ShotgunSparkTextures {
    s32 indices[4];
} ShotgunSparkTextures;

/* Joint 9 offsets for the shotgun flash and casing, then four spark texture choices.
 * Only actor_callback_shotgun_casing in actor_animation_events uses the second pair of offsets.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gShotgunMuzzleOffset = { 10.0f, -121.0f, 81.0f };
const Vec3f gShotgunFlashEndOffset = { 10.0f, -155.0f, 99.0f };
const Vec3f gShotgunCasingOffset = { -1.0f, -38.0f, 38.0f };
const Vec3f gShotgunCasingEndOffset = { -26.0f, -23.0f, 51.0f };
const ShotgunSparkTextures gShotgunSparkTextures = { { 96, 97, 98, 99 } };

void matrix_transform_offsets(const f32 **, f32 **, s32, s32);

/* This unit's complete .data section, one byte at 0x80088BB0 plus alignment to
 * 0x80088BC0. actor_animation_events also reads it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gShotgunJoint = 9;

f32 random_fraction(void);
void shotgun_hit_from_muzzle(void *, void *, void *, void *, void *);
void shotgun_rumble(Actor *);
void actor_use_round(void *);
void shotgun_emit_muzzle_sparks(f32 *, f32 *, u8, s32);
void shotgun_apply_area_hit(Vec3f *, void *, Actor *, s32);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 shot_apply_hit(void *, void *, u32);

void shotgun_fire(Actor *actor, u8 areaHits, u8 castRay, u8 eventKey, s32 group) {
    Vec3f position, direction, pitchAxis, tiltedAxis;
    f32 motion[2];
    Vec3f end, middle, start;
    u32 scratch[25];
    void *result;
    u8 *state;
    u32 random2;
    u32 random1;

    shotgun_hit_from_muzzle(actor, &position, &direction, &pitchAxis, &tiltedAxis);
    actor_use_round(actor);
    if (actor->jointMatrices != 0 && (actor->hiddenViews & 15) != 15) {
        muzzle_flash_light_create(&position, eventKey, group);
        motion[1] = (random_fraction() * 3400.0f + 4800.0f) * 0.001f;
        motion[0] = (random_fraction() * 220.0f + 320.0f) * 0.1f;
        random1 = random_u32();
        random2 = random_u32();
        muzzle_flash_create((s32)actor, gShotgunJoint, (s32)&gShotgunMuzzleOffset, (s32)&gShotgunFlashEndOffset,
                     motion, random1 % 3U + 4, (random2 & 127) + 128,
                     random_fraction() * 450.0f + 780.0f, (s32)&position,
                     255, 0, -1, eventKey, group);
        shotgun_emit_muzzle_sparks(&position.x, &direction.x, eventKey, group);
    }
    if (areaHits != 0) {
        f32 scale = 0.08800001f;
        start.x = direction.x * scale + position.x;
        start.y = direction.y * scale + position.y;
        start.z = direction.z * scale + position.z;
        middle.x = direction.x * 0.38300002f + position.x;
        middle.y = direction.y * 0.38300002f + position.y;
        middle.z = direction.z * 0.38300002f + position.z;
        end.x = direction.x * 0.81000006f + position.x;
        end.y = direction.y * 0.81000006f + position.y;
        end.z = direction.z * 0.81000006f + position.z;
        shotgun_apply_area_hit(&start, &position, actor, 0x32);
        shotgun_apply_area_hit(&middle, &position, actor, 0x30);
        shotgun_apply_area_hit(&end, &position, actor, 0x31);
    }
    if (castRay != 0) {
        state = (u8 *)actor->extension;
        if (state != 0) result = state + 0xB0;
        else result = scratch;
        shot_cast_ray(actor, position.x, position.y, position.z,
                     direction.x * 0.001f, direction.y * 0.001f,
                     direction.z * 0.001f, result, 2000.0f,
                     0, 0, 0, -1, 0, 0);
        shot_apply_hit(actor, result, 0x10);
    }
    shotgun_rumble(actor);
}

void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);

void shotgun_apply_area_hit(Vec3f *center, void *muzzle, Actor *shooter, s32 kind) {
    s32 actorIndex;
    u16 facing;

    actorIndex = shooter - gActors;
    facing = shooter->facingAngle;
    area_attack_apply(center->x, center->y, center->z, kind | 0x60000,
                  actorIndex, facing, 0, (s32)muzzle);
}
void gun_smoke_get_shotgun_position(Actor *actor, s16 attachment, Vec3f *position) {
    const f32 *offset;
    f32 *destination;

    offset = &gShotgunMuzzleOffset.x;
    destination = &position->x;
    matrix_transform_offsets(&offset, &destination, (s32)&actor->jointMatrices[gShotgunJoint], 1);
}
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void shotgun_rumble(Actor *shooter) {
    RumbleEffectParams packet;

    if (shooter->camera != 0) {
        packet.flags = 1;
        packet.timer = (s16)((random_u32(shooter) % 11U) + 0x14);
        packet.viewMask = (s8)(1 << shooter->camera->viewIndex);
        packet.strength = (s8)((random_u32(shooter) & 1) + 7);
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
void gun_blast_hit_actors(void *, Vec3f *, Vec3f *, s32);
void gun_get_muzzle_and_aim(Actor *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32, u8);

void shotgun_hit_from_muzzle(void *shooter, void *muzzle, void *direction, void *pitchAxis, void *tiltedAxis) {
    gun_get_muzzle_and_aim(shooter, muzzle, direction, pitchAxis, tiltedAxis, gGunAimOffsets[0], *gGunAimJoints[0]);
    gun_blast_hit_actors(shooter, muzzle, muzzle, 0x8003A);
}
void actor_apply_shot_part_damage(void *, u16, u8);

void actor_impact_damage_part_4(s32 attacker, Actor *target, s32 outAction) {
    u8 actorId;

    actorId = target->id;
    if (((actorId == 0x9F) || (actorId == 0xA0)) && !(target->hiddenParts & 0x80)) {
        actor_apply_shot_part_damage(target, 4, 0);
    }
}
typedef struct ShotgunSparkPrefix {
    s32 geometrySet, geometryClear;
    s16 modes, timer;
    s32 frame, frameSpeed;
    u8 color0[4], color1[4];
    u8 intensity, texture;
    s16 fadeTime, fadeRate, unk_22;
    f32 unk_24, halfWidth, halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s32 visibility;
    u8 unk_60, unk_61;
    s8 updateCallback, expiredCallback, drawCallback;
    u8 callbackSet, viewMask;
    u8 unk_67;
} ShotgunSparkPrefix;

void math_spherical_to_vector(s16, s16, f32, void *);
void vector_to_yaw_pitch(void *, f32 *, f32 *);

void shotgun_emit_muzzle_sparks(f32 *position, f32 *direction, u8 eventKey, s32 group) {
    u32 random1;
    u32 random0;
    ShotgunSparkPrefix packet;
    s32 count;
    s16 yawBase;
    s16 pitchBase;
    Vec3f angles;
    ShotgunSparkTextures textures;

    count = (random_u32() % 9U) + 0xA;
    packet.modes = 0x2203;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color0[0] = 0xFF;
    packet.color0[1] = 0xFF;
    packet.color0[2] = 0xFF;
    packet.color0[3] = 0xFF;
    packet.color1[0] = 0xFF;
    packet.color1[1] = 0xFF;
    packet.color1[2] = 0xFF;
    packet.intensity = 0xFF;
    packet.position = *(Vec3f *)position;
    packet.offset = gVectorZero;
    packet.fadeTime = 7;
    packet.fadeRate = 0x24;
    packet.unk_22 = 1;
    packet.flags = 0x4C207;
    packet.unk_60 = 0;
    packet.unk_61 = 7;
    packet.updateCallback = -1;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.unk_24 = 1.0f;
    vector_to_yaw_pitch(direction, &angles.y, &angles.x);
    angles.x = 0.0f;
    yawBase = angles.y * 182.04445f;
    pitchBase = angles.x * 182.04445f;
    yawBase >>= 8;
    pitchBase >>= 8;
    yawBase -= 0x8A;
    pitchBase -= 0x8A;
    do {
        textures = gShotgunSparkTextures;
        packet.texture = textures.indices[random_u32() & 3];
        packet.timer = (random_u32() % 13U) + 0xA;
        packet.color1[3] = (random_u32() % 101U) + 0x9B;
        packet.halfWidth = packet.halfHeight = (random_fraction() * 155.0f) + 75.0f;
        random1 = random_u32();
        random0 = random_u32();
        math_spherical_to_vector((random1 % 21U) + yawBase, (random0 % 21U) + pitchBase,
                      (random_fraction() * 20.0f) + 20.0f, &packet.velocity);
        packet.gravity = random_fraction() * 0.62100005f + -0.657f;
        packet.flags &= ~0xC0;
        random1 = (random_u32() & 1) ? 0x80 : 0;
        random0 = (random_u32() & 1) ? 0x40 : 0;
        packet.flags |= (s32)(random0 | random1);
        sprite_effect_create_with_ground((SpriteEffectParams *)&packet, 1, NULL, 0, eventKey, group);
        count--;
    } while (count > 0);
}
