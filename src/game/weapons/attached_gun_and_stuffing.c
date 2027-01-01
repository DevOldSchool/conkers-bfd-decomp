#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/attached_gun_and_stuffing.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

/* Three points relative to the weapon attachment (attachment kind 0x46). attached_gun_fire has
 * attachment_transform_points transform the first and the third; attached_gun_muzzle_flash_create hands the first and the second to
 * muzzle_flash_create; cutscene_events transforms the first.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gAttachedGunMuzzle = { -113.8288f, -14.082394f, 14.5422f };
const Vec3f gAttachedGunFlashEnd = { -124.648605f, -14.082394f, 14.5422f };
const Vec3f gAttachedGunBulletEnd = { 7.3199987f, -14.082394f, 4.5422006f };

typedef struct AttachedGunOutputs {
    void *points[2];
} AttachedGunOutputs;

typedef struct AttachedGunPoints {
    const Vec3f *points[2];
} AttachedGunPoints;

void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 attachment_transform_points(void *, s32, s32, const Vec3f **, void **, s32);
void *actor_find_attachment(void *, s32, s32);
void muzzle_flash_small_light_create(Vec3f *, u8, s32);
void attached_gun_muzzle_flash_create(s32, s32, s16, u8, s32);
s32 bullet_create(f32 *, f32 *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
f32 random_fraction(void);

void attached_gun_fire(Actor *owner, u8 eventKey, s32 group) {
    Vec3f position;
    Vec3f endpoint;
    Vec3f direction;
    Vec3f side;
    void *model;
    AttachedGunPoints inputs;
    AttachedGunOutputs outputs;
    s32 mode;
    s32 alpha;
    u32 random;
    f32 random2;
    f32 random1;

    if (owner != 0) {
        actor_get_aim_vectors(owner, &direction, &side, 0, 0.0f);
        direction.x *= 0.001f;
        direction.y *= 0.001f;
        direction.z *= 0.001f;
        if (owner->jointMatrices != 0) {
            inputs.points[0] = &gAttachedGunMuzzle;
            inputs.points[1] = &gAttachedGunBulletEnd;
            outputs.points[0] = &position;
            outputs.points[1] = &endpoint;
            model = actor_find_attachment(owner, 0x46, 0);
            if (model == 0) {
                return;
            }
            if (attachment_transform_points(owner, (s32)model, 0, inputs.points, outputs.points, 2) == 0) {
                return;
            }
            muzzle_flash_small_light_create(&position, eventKey, group);
            if (random_u32() & 1) {
                attached_gun_muzzle_flash_create((s32)owner, (s32)&position, 0x46, eventKey, group);
            }
        } else {
            position.x = owner->x_position;
            position.y = owner->y_position + 106.0f;
            position.z = owner->z_position;
            endpoint.x = direction.x * -82.0f + position.x;
            endpoint.y = direction.y * -82.0f + position.y;
            endpoint.z = direction.z * -82.0f + position.z;
            position.x -= direction.x * -120.0f;
            position.y -= direction.y * -120.0f;
            position.z -= direction.z * -120.0f;
        }
        random1 = random_fraction();
        random2 = random_fraction();
        random = random_u32();
        if (owner->jointMatrices != 0) {
            alpha = 0xFF;
        } else {
            alpha = 0x80;
        }
        if (gMultiplayer != 0) {
            mode = -1;
        } else {
            mode = 2;
        }
        bullet_create((f32 *)&position, 0, (s32)&endpoint, (s32)&direction, 1, 0,
                      300.0f, 0.0033333334f, random1 * 10.0f + 25.0f,
                      random2 * 150.0f + 400.0f, 80.0f, random % 56U + 0xC8,
                      owner, 1, 1, 0, alpha, 0, 1, 0, 0x1A, 0.0f,
                      0xFF, mode, 0, eventKey, group);
    }
}
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
f32 random_fraction(void);

void attached_gun_muzzle_flash_create(s32 actor, s32 spritePosition, s16 part, u8 eventKey, s32 group) {
    f32 scale[2];
    f32 randomAngle;
    u32 random[2];

    scale[1] = ((random_fraction() * 1001.0f) + 604.0f) * 0.01f;
    scale[0] = ((random_fraction() * 59.0f) + 141.0f) * 0.1f;
    random[0] = random_u32();
    random[1] = random_u32();
    randomAngle = random_fraction();
    muzzle_flash_create(actor, 0, (s32)&gAttachedGunMuzzle, (s32)&gAttachedGunFlashEnd,
                  scale, (random[0] & 3) + 6, 0xFF, (randomAngle * 270.0f) + 359.0f,
                  spritePosition, 0xFF, 0, part, eventKey, group);
}

void muzzle_flash_small_light_create(Vec3f *arg0, u8 arg1, s32 group) {
    LightSettings descriptor;
    s32 position[3];

    descriptor.flags = 3;
    descriptor.updateCallback = -1;
    descriptor.timer = (random_u32() % 3U) + 3;
    descriptor.callbackSet = 0;
    position[0] = (s32)arg0->x;
    position[1] = (s32)arg0->y;
    position[2] = (s32)arg0->z;
    light_effect_create(&descriptor, position,
                  (random_u32(arg0) & 1) + 6,
                  0xFF, 0xE8, 0xAB, 0xFF, 0, 0, arg1, group);
}
s32 blood_get_hit_axes(void *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, s32, s32, s32);
void liquid_hit_sprite_create(void *, f32, u8, s16, u8, u8, s32);
void *liquid_trail_create(void *, Vec3f *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, s32, f32, u8, f32,
                   f32, u8, s32, u8, u8, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
void *memcpy(void *, const void *, u32);

void stuffing_create_hit(s32 arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, s32 group) {
    u8 handle[0xC];
    Vec3f origin;
    Vec3f forward;
    Vec3f right;
    Vec3f up;
    f32 dist;

    if (blood_get_hit_axes(handle, &origin, &forward, &right, &up, arg0, arg1, arg2) == 0) {
        return;
    }
    liquid_hit_sprite_create(handle, random_fraction() * 24.0f + 168.0f, random_u32() % 101U + 0x9B,
                  (random_u32() & 7) + 0xF, 1, arg6, group);
    if (arg4 != 0) {
        /* These stand in the block, not above it: with them the compiler writes the unread 0.1f
         * at 0x800AAAD8. Evidence: docs/evidence/data-layout/game_rodata_literal_sub_pools.md */
        f32 sinv;
        f32 cosv;
        Vec3f offset;
        s16 i;

        i = random_u32() % 3U + 5;
        while (i != 0) {
            dist = (random_fraction() * 33.0f + 60.0f) * 0.1f;
            math_polar_to_xy(random_u32() & 0xFF, dist, &cosv, &sinv);
            offset.x = right.x * cosv + up.x * sinv;
            offset.y = right.y * cosv + up.y * sinv;
            offset.z = right.z * cosv + up.z * sinv;
            liquid_trail_create(handle, &offset, random_fraction() * 0.162f + 0.193f, random_u32() % 9U + 0x12,
                          random_u32() % 156U + 100, random_fraction() * 4.0f + 4.0f, 3, random_u32() % 1U, 1.0f, 1.0f, 1, 1, 0,
                          0x10, 0xF, 0, arg6, group);
            i--;
        }
    }
    if (arg3 != 0) {
        s32 j;
        Vec3f velocity;

        for (j = random_u32() % 6U + 5; j != 0; j--) {
            dist = (random_fraction() * 150.0f + 200.0f) * 0.1f;
            velocity.x = forward.x * dist;
            velocity.y = forward.y * dist;
            velocity.z = forward.z * dist;
            liquid_drop_create(&origin.x, &velocity.x, 1, random_fraction() * 0.68200004f + -0.41200003f, random_u32() % 11U + 5,
                          random_u32() % 156U + 100, random_fraction() * 60.0f + 80.0f, 0, 1.0f, 1.0f,
                          1, 0, 1, 0, arg6, group);
        }
    }
    if (arg5 != 0) {
        s32 k;
        SpriteEffectParams packet;
        f32 value;
        SpriteEffect *result;
        s32 bits;

        k = random_u32() % 7U + 3;
        value = 0.950865f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x14;
        packet.fadeRate = 0xC;
        packet.flags = 0x80D207;
        packet.primMode = 8;
        packet.envMode = 6;
        packet.updateCallback = 0x10;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.resizeTime = 1;
        packet.resizeRate = 1.0f;
        packet.red = 0xE2;
        packet.green = 0xB2;
        packet.blue = 0x60;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x39;
        packet.green2 = 0xF;
        packet.blue2 = 0;
        packet.intensity = 0xFF;
        packet.position = origin;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        for (; k > 0; k--) {
            math_spherical_to_vector(random_u32() & 0xFF, -(random_u32() & 0x3F), random_fraction() * 7.0f + 2.0f, &packet.velocity);
            packet.gravity = (random_fraction() * 117.0f + -197.0f) * 0.001f;
            packet.flags &= ~0xC0;
            bits = ((random_u32() & 1) ? 0x80 : 0) | ((random_u32() & 1) ? 0x40 : 0);
            packet.flags |= bits;
            packet.alpha = random_u32() % 66U + 0xBE;
            packet.timer = random_u32() % 45U + 0x2C;
            packet.halfWidth = packet.halfHeight = random_fraction() * 122.0f + 77.0f;
            result = sprite_effect_create_with_ground(&packet, 1, NULL, 4, arg6, group);
            if (result != NULL) {
                memcpy(result + 1, &value, 4U);
            }
        }
    }
}
void blood_spray_get_drop(void *, void *, void *, void *, f32, void *, void *, void *,
                   void *, f32 *, s16 *, s8 *, f32 *);

void blood_spray_emit_drop_kind_1(void *arg0, void *arg1, void *arg2, void *arg3, f32 arg4,
                   u8 *arg5) {
    f32 position[3];
    f32 direction[3];
    f32 vector[3];
    f32 value;
    s16 count;
    s8 alpha;
    f32 scale;

    blood_spray_get_drop(arg0, arg1, arg2, arg3, arg4, arg5, position, direction,
                  vector, &value, &count, &alpha, &scale);
    liquid_drop_create(position, vector, 1, value, count, (u8)alpha, scale, 0,
                  1.0f, 1.0f, 1, 0, 1, 0, arg5[0xC], arg5[1]);
}

void *memcpy(void *, const void *, u32);

s32 stuffing_sprite_create(Vec3f *position, Vec3f *velocity,
                   f32 gravity, f32 damping, u8 alpha, s16 lifetime,
                   f32 size, u8 testLanding, s32 ground, u8 eventKey, s32 group) {
    SpriteEffectParams packet;
    f32 dampingCopy;
    s32 result;
    SpriteLandingParams landing;
    s32 flipY;
    s32 timed;
    s32 flipX;

    dampingCopy = damping;
    packet.texture = 0x6C;
    packet.modes = 0x5103;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.fadeTime = 0x14;
    packet.fadeRate = 0xC;
    flipX = (random_u32() & 1) ? 0x40 : 0;
    timed = (lifetime == -1) ? 0 : 1;
    flipY = (random_u32() & 1) ? 0x80 : 0;
    packet.flags = flipY | timed | 2 | 4 | flipX | 0x8000 | 0x4000 | 0x200 | 0x800000;
    packet.primMode = 8;
    packet.envMode = 6;
    if (testLanding != 0) {
        packet.updateCallback = 0x1D;
    } else {
        packet.updateCallback = 0xA;
    }
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.resizeTime = 1;
    packet.callbackSet = 0;
    landing.flags = 1;
    landing.callback = 0;
    packet.red = 0xE2;
    packet.green = 0xB2;
    packet.blue = 0x60;
    packet.colorAlpha = 0xFF;
    packet.red2 = 0x39;
    packet.green2 = 0xF;
    packet.blue2 = 0;
    packet.intensity = 0xFF;
    packet.resizeRate = 1.0f;
    landing.speed = 0.703f;
    packet.position = *position;
    packet.offset.x = 0.0f;
    packet.offset.y = 0.0f;
    packet.offset.z = 0.0f;
    packet.velocity = *velocity;
    packet.gravity = gravity;
    packet.alpha = alpha;
    if (lifetime == -1) {
        packet.timer = 0x12C;
    } else {
        packet.timer = lifetime;
    }
    packet.halfHeight = size;
    packet.halfWidth = size;
    result = sprite_effect_create_with_ground(&packet, 1, ground, 0x10, eventKey, group);
    if (result != 0) {
        memcpy(&((SpriteFallPayload *)((SpriteEffect *)result + 1))->damping, &dampingCopy, 4U);
        memcpy(&((SpriteFallPayload *)((SpriteEffect *)result + 1))->landing, &landing, 8U);
    }
    return result;
}

typedef struct {
    s16 countBase;
    s16 countRange;
    s32 position;
    s16 unk_08;
    s16 pitchBase;
    s16 unk_0C;
    s16 pitchRange;
    f32 speedBase;
    f32 speedRange;
    f32 gravityBase;
    f32 gravityRange;
    f32 damping;
    u8 alphaBase;
    s8 alphaRange;
    s16 lifeBase;
    s16 lifeRange;
    u8 unk_2A[2];
    f32 sizeBase;
    f32 sizeRange;
    f32 landingChance;
    s32 ground;
} StuffingBurstParams;

void stuffing_emit_sprites(s16 *, u8, s32);

void stuffing_create_burst(s32 position, s32 ground, u8 eventKey, s32 group) {
    StuffingBurstParams packet;

    packet.speedBase = 5.0f;
    packet.countBase = 0xA;
    packet.speedRange = 7.0f;
    packet.countRange = 4;
    packet.position = position;
    packet.unk_08 = 0;
    packet.unk_0C = 0xFF;
    packet.pitchBase = -0x18;
    packet.pitchRange = 0x19;
    packet.alphaBase = 0xBE;
    packet.alphaRange = 0x41;
    packet.lifeBase = 0xC8;
    packet.lifeRange = 0x96;
    packet.gravityBase = -0.208f;
    packet.gravityRange = 0.085f;
    packet.damping = 0.970632f;
    packet.sizeBase = 96.0f;
    packet.sizeRange = 109.0f;
    packet.landingChance = 1.0f;
    packet.ground = ground;
    stuffing_emit_sprites(&packet.countBase, eventKey, group);
}
