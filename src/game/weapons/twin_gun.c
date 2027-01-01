#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/twin_gun.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_anchor_owner_cores.md
 */

/* Matrix offset and attachment points of the left and right side. No code
 * reads gTwinGunMirroredPointPairs.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gTwinGunJointOffsets[2] = { 576, 256 };
const Vec3f gTwinGunMuzzleOffsets[2] = {
    { 3.0f, -117.0f, 27.0f },
    { -4.0f, -117.0f, 27.0f },
};
const Vec3f gTwinGunAimOffsets[2] = {
    { 3.0f, -200.0f, 27.0f },
    { -4.0f, -200.0f, 27.0f },
};
const Vec3f gTwinGunCasingOffsets[2] = {
    { -6.0f, -38.0f, 32.0f },
    { 6.0f, -38.0f, 32.0f },
};
const Vec3f gTwinGunEjectionOffsets[2] = {
    { -31.0f, -38.0f, 56.0f },
    { 31.0f, -38.0f, 57.0f },
};
const Vec3f gTwinGunShotStartOffsets[2] = {
    { 3.0f, 11.0f, 27.0f },
    { -4.0f, 11.0f, 27.0f },
};
const Vec3f gTwinGunMirroredPointPairs[10] = {
    { 37.780003f, -50.954f, 33.052002f },
    { -37.780003f, -50.954f, 33.052002f },
    { 37.780003f, -80.0f, 33.052002f },
    { -37.780003f, -80.0f, 33.052002f },
    { 45.1012f, 20.005f, 36.368f },
    { -45.1012f, 20.005f, 36.368f },
    { 85.101204f, 20.005f, 36.368f },
    { -85.101204f, 20.005f, 36.368f },
    { 37.780003f, 44.479797f, 33.052002f },
    { -37.780003f, 44.479797f, 33.052002f },
};

f32 random_fraction(void);
s32 actor_animation_is_blending(void *);
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 attachment_transform_points(void *, void *, s32, f32 **, f32 **, s32);
void matrix_transform_offsets(f32 **, f32 **, s32, s32);
void twin_gun_muzzle_flash_create(s32, u8, s32, s16, u8, s32);
void shell_casing_create(void *, void *, s32, void *, f32, s32, s32);
void actor_use_round(void *);
void gun_project_view_aim(Actor *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *,
                          Vec3f **, Vec3f **, Vec3f *);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);
void *bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *,
                    u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void *twin_gun_fire(Actor *owner, u8 hand, u8 aimFromGun, void *attachment, s16 part, u8 eventKey, s32 group) {
    Vec3f muzzle;
    Vec3f direction;
    Vec3f start;
    Vec3f projectedOrigin;
    Vec3f projectedDirection;
    Vec3f pitchAxis;
    Vec3f casingPosition;
    Vec3f ejection;
    s32 jointMatrix;
    s32 jointMatrices;
    Vec3f *aimOrigin;
    Vec3f *aimDirection;
    Vec3f tiltedAxis;

    if (owner == NULL) {
        return NULL;
    }
    if (hand >= 2) {
        return NULL;
    }
    if (actor_animation_is_blending(owner) != 0) {
        return NULL;
    }
    actor_use_round(owner);
    if (!aimFromGun) {
        actor_get_aim_vectors(owner, &direction, &pitchAxis, &tiltedAxis, 0.81100005f);
    }
    jointMatrices = (s32)owner->jointMatrices;
    if (jointMatrices != 0) {
        Vec3f *inputs[5];
        Vec3f *outputs[5];

        jointMatrix = gTwinGunJointOffsets[hand] + jointMatrices;
        outputs[0] = &muzzle;
        outputs[1] = &casingPosition;
        outputs[2] = &ejection;
        outputs[3] = &start;
        outputs[4] = &direction;
        inputs[0] = (Vec3f *)&gTwinGunMuzzleOffsets[hand];
        inputs[1] = (Vec3f *)&gTwinGunCasingOffsets[hand];
        inputs[2] = (Vec3f *)&gTwinGunEjectionOffsets[hand];
        inputs[3] = (Vec3f *)&gTwinGunShotStartOffsets[hand];
        inputs[4] = (Vec3f *)gTwinGunAimOffsets + hand;
        if (attachment != NULL) {
            if (attachment_transform_points(owner, attachment, 0, (f32 **)inputs, (f32 **)outputs,
                 aimFromGun ? 5 : 4) == 0) {
                return NULL;
            }
        } else {
            matrix_transform_offsets((f32 **)inputs, (f32 **)outputs, jointMatrix, aimFromGun ? 5 : 4);
        }
        ejection.x -= casingPosition.x;
        ejection.y -= casingPosition.y;
        ejection.z -= casingPosition.z;
        if (aimFromGun) {
            direction.x -= muzzle.x;
            direction.y -= muzzle.y;
            direction.z -= muzzle.z;
        }
    } else {
        f32 scale;
        f32 sinv;
        f32 cosv;

        if (aimFromGun) {
            return NULL;
        }
        if ((fabsf(direction.x) > 0.0001f) || (fabsf(direction.z) > 0.0001f)) {
            f32 inv = 1.0f / sqrtf((direction.x * direction.x) + (direction.z * direction.z));

            cosv = direction.z * inv;
            sinv = -direction.x * inv;
        } else {
            cosv = 1.0f;
            sinv = 0.0f;
        }
        if (hand) {
            scale = 34.0f;
        } else {
            scale = -34.0f;
        }
        muzzle.x = owner->x_position + (scale * sinv);
        muzzle.y = owner->y_position + 49.0f;
        muzzle.z = owner->z_position + (scale * cosv);
        start = muzzle;
    }
    gun_project_view_aim(owner, &muzzle, &direction, &pitchAxis, &tiltedAxis, &projectedOrigin, &projectedDirection,
                         &aimOrigin, &aimDirection, &start);
    if (owner->camera != NULL) {
        RumbleEffectParams packet;

        packet.flags = 1;
        packet.timer = (random_u32() % 11U) + 11;
        packet.viewMask = 1 << owner->camera->viewIndex;
        packet.strength = (random_u32() % 1U) + 8;
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
    if ((owner->jointMatrices != NULL) && ((owner->hiddenViews & 0xF) != 0xF)) {
        s32 mask;
        u32 i;

        if (aimFromGun || ((gViewLastIndex < 2) && (random_u32() & 1))) {
            muzzle_flash_light_create(&muzzle, eventKey, group);
        }
        if ((aimFromGun || (gViewLastIndex < 2)) && (random_u32() & 1)) {
            shell_casing_create(&casingPosition, &ejection, jointMatrix, owner, 1.0f, eventKey, group);
        }
        mask = 1;
        for (i = gEffectViewShift; i > 0; i--) {
            mask |= 1 << i;
        }
        if (aimFromGun || ((random_u32() & mask) == 0)) {
            twin_gun_muzzle_flash_create((s32)owner, hand, (s32)&muzzle, part, eventKey, group);
        }
    }
    return bullet_create(&start, &direction, (s32)aimOrigin, aimDirection, 1, 0, 300.0f, 0.0033333334f,
                         (random_fraction() * 10.0f) + 25.0f, (random_fraction() * 150.0f) + 400.0f, 50.0f,
                         (random_u32() % 156U) + 100, (u8 *)owner, aimFromGun ? 0 : 1, aimFromGun ? 0 : 1,
                         aimFromGun ? 0 : 1, 8, aimFromGun ? 0 : 1, 1, 0, 0x1A, 0.0f, 0xFF, -1, 0,
                         eventKey, group);
}
void twin_gun_get_muzzle_position();

void gun_smoke_get_left_hand_position(Actor *actor, s32 arg1, s32 outPosition) {
    twin_gun_get_muzzle_position(actor, outPosition, 0, outPosition);
}
void gun_smoke_get_right_hand_position(Actor *actor, s32 arg1, s32 outPosition) {
    twin_gun_get_muzzle_position(actor, outPosition, 1, outPosition);
}
void matrix_transform_offset(const f32 *, f32 *, s32);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void twin_gun_get_muzzle_position(actor, outPosition, hand)
Actor *actor;
s32 outPosition;
u8 hand;
{
    s32 matrixAddress;

    matrixAddress = (s32)actor->jointMatrices + gTwinGunJointOffsets[hand];
    matrix_transform_offset((f32 *)((u8 *)gTwinGunMuzzleOffsets + (hand * 0xC)), (f32 *)outPosition,
                   matrixAddress);
}

typedef struct TwinGunShotPath {
    u8 unk_0[8];
    Vec3f hit;
    u8 unk_14[0x18];
    Vec3f start;
    u8 unk_38[0x21];
    u8 type;
    u8 unk_5A[0xA];
} TwinGunShotPath;

void slow_bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, s32, f32, f32, f32, u8 *, u8, u8, u8, u8, s32, s8, s32, u8, u8, s32);
s32 attached_effect_find(void *, s16, void **);

typedef struct TwinGunPathState {
    u8 unk_00[0x10];
    TwinGunShotPath path;
    u8 active;
} TwinGunPathState;

typedef struct TwinGunPathObject {
    u8 unk_00[0x28];
    TwinGunPathState state;
} TwinGunPathObject;

typedef struct TwinGunPathEntry {
    u8 unk_00[0x10];
    TwinGunPathObject *object;
} TwinGunPathEntry;


void twin_gun_fire_slow_bullet(Actor *owner, u8 hand, u8 eventKey, s32 group) {
    Vec3f muzzle;
    Vec3f casingPosition;
    Vec3f ejection;
    s32 jointMatrix;

    if (owner == NULL) {
        goto end;
    }
    if (hand >= 2) {
        goto end;
    }
    if (actor_animation_is_blending(owner) != 0) {
        goto end;
    }
    actor_use_round(owner);
    {
        Vec3f *inputs[3];
        Vec3f *outputs[3];
        s32 jointMatrices;

        jointMatrices = (s32)owner->jointMatrices;
        if (jointMatrices == 0) {
            goto end;
        }
        jointMatrix = gTwinGunJointOffsets[hand] + jointMatrices;
        inputs[0] = (Vec3f *)&gTwinGunMuzzleOffsets[hand];
        inputs[1] = (Vec3f *)&gTwinGunCasingOffsets[hand];
        inputs[2] = (Vec3f *)&gTwinGunEjectionOffsets[hand];
        outputs[0] = &muzzle;
        outputs[1] = &casingPosition;
        outputs[2] = &ejection;
        matrix_transform_offsets((f32 **)inputs, (f32 **)outputs, jointMatrix, 3);
        ejection.x -= casingPosition.x;
        ejection.y -= casingPosition.y;
        ejection.z -= casingPosition.z;
    }
    muzzle_flash_light_create(&muzzle, eventKey, group);
    shell_casing_create(&casingPosition, &ejection, jointMatrix, owner, 1.0f, eventKey, group);
    twin_gun_muzzle_flash_create((s32)owner, hand, (s32)&muzzle, -1, eventKey, group);
    {
        Vec3f pathStart;
        TwinGunPathEntry *entry;
        TwinGunPathState *state;
        TwinGunShotPath *savedPath;

        if (attached_effect_find(owner->attachedEffects, 0x1B, (void **)&entry) == 0) {
            goto end;
        }
        if (!(entry->object->state.active & 1)) {
            goto end;
        }
        state = &entry->object->state;
        savedPath = &state->path;
        if (savedPath->type == 0) {
            goto end;
        }
        if (savedPath->type >= 2) {
            f32 deltaX = savedPath->hit.x - muzzle.x;
            f32 deltaY = savedPath->hit.y - muzzle.y;
            f32 deltaZ = savedPath->hit.z - muzzle.z;

            pathStart.x = deltaX * 1.1f + muzzle.x;
            pathStart.y = deltaY * 1.1f + muzzle.y;
            pathStart.z = deltaZ * 1.1f + muzzle.z;
        } else {
            pathStart = savedPath->hit;
        }
        {
            TwinGunShotPath pathCopy;

            pathCopy = *savedPath;
            pathCopy.start = pathStart;
            slow_bullet_create(&muzzle, NULL, 0, 0, 0, (s32)&pathCopy,
                           54.000004f, 0.018518517f, 500.0f, (u8 *)owner,
                           0, (savedPath->type >= 2) ? 0 : 1, 1, 0, 0x1A, -1, 0, 1, eventKey, group);
        }
    }
end:
    return;
}

void twin_gun_muzzle_flash_create(s32 actor, u8 hand, s32 muzzle, s16 part, u8 eventKey,
                   s32 group) {
    f32 values[2];
    f32 angle;
    u32 random1;
    u32 random0;

    values[1] = (random_fraction() * 1.001f) + 0.60400003f;
    values[0] = (random_fraction() * 5.9f) + 14.1f;
    random0 = random_u32();
    /* Range form shared with the other muzzle_flash_create callers; here lo == hi == 0xFF. */
    random1 = random_u32();
    angle = random_fraction();
    muzzle_flash_create(actor, (u32)gTwinGunJointOffsets[hand] >> 6,
                  (s32)((u8 *)gTwinGunMuzzleOffsets + hand * 0xC), (s32)((u8 *)gTwinGunAimOffsets + hand * 0xC),
                   values,
                  (random0 % 4U) + 6,
                  (random1 % 1U) + 0xFF, (angle * 270.0f) + 359.0f,
                  muzzle, 0xFF, 0, part, eventKey, group);
}
