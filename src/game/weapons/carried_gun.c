#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/carried_gun.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

/* Four attachment points, then six trail points for each of two variants.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gCarriedGunMuzzleOffset = { 9.574001f, -124.071396f, 91.0238f };
const Vec3f gCarriedGunShotOffset = { 9.679999f, -7.0199966f, 24.842f };
const Vec3f gCarriedGunCasingOffset = { 1.4242005f, -6.4357996f, 24.477999f };
const Vec3f gCarriedGunCasingEndOffset = { -14.875598f, -6.4357996f, 24.477999f };
const Vec3f gCarriedGunFlashOffsets[2][6] = {
    {
        { 18.3144f, -117.26579f, 118.493004f },
        { 37.2402f, -128.4044f, 100.6656f },
        { 28.5f, -142.65921f, 77.855f },
        { 0.83379984f, -145.7742f, 72.8662f },
        { -18.092197f, -134.63681f, 90.691605f },
        { -9.351802f, -120.382f, 113.504f },
    },
    {
        { 26.1992f, -119.3948f, 115.084f },
        { 37.7034f, -133.0874f, 93.1714f },
        { 21.0788f, -145.2132f, 73.766f },
        { -7.0510006f, -143.6464f, 76.2732f },
        { -18.555199f, -129.954f, 98.186005f },
        { -1.9301987f, -117.827995f, 117.5914f },
    },
};

f32 random_fraction(void);
s32 carried_gun_find_attachment(void *);
void carried_gun_get_aim(void *, void *, void *, void *);
void carried_gun_prepare_shot(u8 *, void *, f32 *, void *, void *, f32 *, s32, s32,
                  s32, s32, s32, s32, f32 *, f32 *, s32);
void carried_gun_create_flash_rays(void *, void *, u8, s32);
void shell_casing_create(void *, void *, s32, void *, f32, s32, s32);
void actor_use_round(void *);
void *bullet_create(f32 *, f32 *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, f32 *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

void actor_gun_fire_bullet(Actor *owner, s32 eventKey, s32 group) {
    f32 position[3];
    f32 shotPosition[3];
    f32 direction[3];
    f32 pitchAxis[3];
    f32 tiltedAxis[3];
    f32 casingPosition[3];
    f32 casingDirection[3];
    f32 projectedOrigin[3];
    f32 projectedDirection[3];
    f32 flashPoints[6][3];
    s32 aimOrigin;
    s32 aimDirection;
    s32 attachment;
    u8 valid;
    s32 randomWord;
    s32 kind;
    s32 directionSign;
    f32 random1;
    f32 random0;

    attachment = carried_gun_find_attachment(owner);
    if (attachment != 0) {
        actor_use_round(owner);
        carried_gun_get_aim(owner, direction, pitchAxis, tiltedAxis);
        if (owner->jointMatrices != NULL &&
            (owner->hiddenViews & 0xF) != 0xF) {
            valid = 1;
        } else {
            valid = 0;
        }
        carried_gun_prepare_shot(&valid, flashPoints, position, casingPosition, casingDirection, direction,
                     (s32)pitchAxis, (s32)tiltedAxis, (s32)projectedOrigin, (s32)projectedDirection,
                     (s32)&aimOrigin, (s32)&aimDirection, shotPosition, (f32 *)owner, attachment);
        random0 = random_fraction();
        random1 = random_fraction();
        randomWord = random_u32();
        if (gMultiplayer != 0) {
            kind = 0x35;
        } else {
            kind = 0x1A;
        }
        if (owner->id == 0x98) {
            directionSign = 1;
        } else {
            directionSign = -1;
        }
        bullet_create(shotPosition, direction, aimOrigin, aimDirection, 1, 0,
                     300.0f, 0.0033333334f, random0 * 10.0f + 25.0f,
                     random1 * 200.0f + 600.0f, 50.0f,
                     ((u32)randomWord % 156U) + 0x64, (f32 *)owner,
                     0x63, 1, 1, 1, 0, 1, 0, kind, 0.0f, 0xFF,
                     directionSign, 0, *(u8 *)((u8 *)&eventKey + 3), group);
        if (valid != 0) {
            muzzle_flash_light_create((Vec3f *)position, *(u8 *)((u8 *)&eventKey + 3), group);
            shell_casing_create(casingPosition, casingDirection,
                (s32)owner->jointMatrices[*(u8 *)(attachment + 2)], owner, 1.0f, *(u8 *)((u8 *)&eventKey + 3), group);
            carried_gun_create_flash_rays(position, flashPoints, *(u8 *)((u8 *)&eventKey + 3), group);
        }
    }
}
extern s32 actor_find_attachment(void *arg0, s32 arg1, s32 arg2);
s32 attachment_transform_points(void *, s32, s32, void **, void **, s32);

void gun_smoke_get_carried_gun_position(Actor *actor, s16 attachmentId, Vec3f *position) {
    const Vec3f *offset;
    Vec3f *output;
    s32 attachment;

    if (attachmentId == -1) {
        position->x = actor->x_position;
        position->y = actor->y_position;
        position->z = actor->z_position;
        return;
    }
    attachment = actor_find_attachment(actor, attachmentId, 0);
    if (attachment == 0) {
        position->x = actor->x_position;
        position->y = actor->y_position;
        position->z = actor->z_position;
        return;
    }
    offset = &gCarriedGunMuzzleOffset;
    output = position;
    attachment_transform_points(actor, attachment, 0, (void **)&offset, (void **)&output, 1);
}
s32 carried_gun_find_attachment(void *);
void carried_gun_get_aim(void *, void *, void *, void *);
void carried_gun_prepare_shot(u8 *, void *, f32 *, void *, void *, f32 *, s32, s32,
                    s32, s32, s32, s32, f32 *, f32 *, s32);
void carried_gun_create_flash_rays(void *, void *, u8, s32);
void shell_casing_create(void *, void *, s32, void *, f32, s32, s32);
void actor_use_round(void *);
void slow_bullet_create(f32 *, f32 *, s32, s32, u8, s32, f32, f32, f32, void *, u8, u8, u8, u8, s32, s8, s32, u8, u8, s32);

void actor_gun_fire_slow_bullet(Actor *owner, s32 eventKey, s32 group) {
    f32 position[3];
    f32 shotPosition[3];
    f32 direction[3];
    f32 pitchAxis[3];
    f32 tiltedAxis[3];
    f32 casingPosition[3];
    f32 casingDirection[3];
    f32 projectedOrigin[3];
    f32 projectedDirection[3];
    f32 flashPoints[6][3];
    s32 aimOrigin;
    s32 aimDirection;
    s32 attachment;
    u8 valid;

    attachment = carried_gun_find_attachment(owner);
    if (attachment != 0) {
        actor_use_round(owner);
        carried_gun_get_aim(owner, direction, pitchAxis, tiltedAxis);
        if (owner->jointMatrices != NULL) {
            valid = 1;
        } else {
            valid = 0;
        }
        carried_gun_prepare_shot(&valid, flashPoints, position, casingPosition, casingDirection, direction,
                        (s32)pitchAxis, (s32)tiltedAxis, (s32)projectedOrigin, (s32)projectedDirection,
                        (s32)&aimOrigin, (s32)&aimDirection, shotPosition, (f32 *)owner, attachment);
        slow_bullet_create(position, direction, aimOrigin, aimDirection, aimDirection == 0 ? 0 : 1, 0,
                        54.000004f, 0.018518517f, 300.0f, owner, 1, 1, 1, 0,
                        0x1A, 1, ((u32)random_u32() % 5U) + 0x327, 0,
                        *(u8 *)((u8 *)&eventKey + 3), group);
        if (valid != 0) {
            muzzle_flash_light_create((Vec3f *)position, *(u8 *)((u8 *)&eventKey + 3), group);
            shell_casing_create(casingPosition, casingDirection,
                            (s32)owner->jointMatrices[*(u8 *)(attachment + 2)],
                            owner, 1.0f, *(u8 *)((u8 *)&eventKey + 3), group);
            carried_gun_create_flash_rays(position, flashPoints, *(u8 *)((u8 *)&eventKey + 3), group);
        }
    }
}

s32 carried_gun_find_attachment(void *owner) {
    return actor_find_attachment(owner, 0x82, 0);
}
void actor_get_aim_vectors(Actor *, void *, void *, void *, f32);

void carried_gun_get_aim(void *owner, void *direction, void *pitchAxis, void *tiltedAxis) {
    actor_get_aim_vectors(owner, direction, pitchAxis, tiltedAxis, 0.81100005f);
}
s32 carried_gun_transform_points(Vec3f *, void *, Vec3f *, Vec3f *, void *, void *, s32);
void gun_project_view_aim(void *, void *, void *, s32, s32, s32, s32, s32, s32, void *);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

void carried_gun_prepare_shot(u8 *valid, void *flashPoints, f32 *muzzle, void *casingPosition,
                    void *casingDirection, f32 *direction, s32 pitchAxis, s32 tiltedAxis, s32 projectedOrigin,
                    s32 projectedDirection, s32 outOrigin, s32 outDirection, f32 *shotPosition,
                    f32 *shooter, s32 attachment) {
    f32 directionX;
    f32 directionZ;

    if (*valid != 0) {
        *valid = carried_gun_transform_points(flashPoints, muzzle, casingPosition, casingDirection,
                                              shotPosition, shooter, attachment);
    }
    if (*valid == 0) {
        f32 x;
        x = direction[0];
        if (0.0001f < fabsf(x) || 0.0001f < fabsf(direction[2])) {
            f32 z;
            f32 length;
            z = direction[2];
            length = 1.0f / sqrtf((x * x) + (z * z));
            directionX = z * length;
            directionZ = -x * length;
        } else {
            directionX = 1.0f;
            directionZ = 0.0f;
        }
        muzzle[0] = shooter[5] + (34.0f * directionZ);
        muzzle[1] = shooter[6] + 49.0f;
        muzzle[2] = shooter[7] + (34.0f * directionX);
        *(Vec3f *)shotPosition = *(Vec3f *)muzzle;
    }
    gun_project_view_aim(shooter, muzzle, direction, pitchAxis, tiltedAxis, projectedOrigin, projectedDirection,
                   outOrigin, outDirection, shotPosition);
}

f32 random_fraction(void);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void carried_gun_create_flash_rays(void *muzzle, void *flashPoints, u8 eventKey, s32 group) {
    u8 index;
    BeamEffectParams packet;
    s32 variant;

    packet.texture = 0x5F;
    packet.callbackSet = 5;
    packet.modes = 0x2203;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.position = *(Vec3f *)muzzle;
    packet.unk_34.x = 0.0f;
    packet.unk_34.y = 0.0f;
    packet.unk_34.z = 0.0f;
    packet.flags = 0x40CC0009;
    packet.intensity = 0xFF;
    packet.unk_46 = 0;
    packet.unk_47 = 7;
    packet.viewMask = 0xFF;
    packet.visibility = 0;
    packet.timer = (random_u32() & 3) + 3;
    for (index = 0; index < 6; index++) {
        packet.width = random_fraction() * 11.1f + 5.0f;
        packet.height = random_fraction() * 0.9990001f + 2.483f;
        packet.unk_28 = ((Vec3f *)flashPoints)[index];
        packet.alpha = ((u32)random_u32() % 156U) + 0x64;
        if (random_u32() & 1) {
            variant = 2;
        } else {
            variant = 0;
        }
        beam_effect_create_with_colors(&packet, &gBeamDefaultColors, 0, 0, 0, 0x1B,
                      variant + 1, 0, 0, 0, eventKey, group);
    }
}
s32 shot_filter_exclude_helmet_weasel(Actor *actor, s32 arg1, s32 arg2) {
    if (actor->id == 0x98) {
        return 0;
    }
    return 1;
}

typedef struct Game12C1E0Pointers {
    void *head[4];
    void *elements[6];
} Game12C1E0Pointers;

typedef struct Game12C1E0InputPointers {
    void *head[4];
    void *elements[6];
    u32 pad;
} Game12C1E0InputPointers;

s32 carried_gun_transform_points(Vec3f *flashPoints, void *muzzle, Vec3f *casingPosition, Vec3f *casingDirection,
                  void *shotPosition, void *shooter, s32 attachment) {
    u8 variant;
    const void *input[10];
    void *output[10];
    u8 index;

    variant = random_u32() & 1;
    input[0] = &gCarriedGunMuzzleOffset;
    input[1] = &gCarriedGunCasingOffset;
    input[2] = &gCarriedGunCasingEndOffset;
    input[3] = &gCarriedGunShotOffset;
    for (index = 0; index < 6; index++) {
        input[index + 4] = &gCarriedGunFlashOffsets[variant][index];
        output[index + 4] = &flashPoints[index];
    }
    output[0] = muzzle;
    output[1] = casingPosition;
    output[2] = casingDirection;
    output[3] = shotPosition;
    if (attachment_transform_points(shooter, attachment, 0, (void **)input, output, 0xA) != 0) {
        casingDirection->x -= casingPosition->x;
        casingDirection->y -= casingPosition->y;
        casingDirection->z -= casingPosition->z;
    } else {
        return 0;
    }
    return 1;
}
