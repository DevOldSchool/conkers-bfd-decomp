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
ActorAttachment *carried_gun_find_attachment(Actor *);
void carried_gun_get_aim(Actor *, Vec3f *, Vec3f *, Vec3f *);
void carried_gun_prepare_shot(u8 *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *,
                              Vec3f *, Vec3f *, Vec3f **, Vec3f **, Vec3f *, Actor *, ActorAttachment *);
void carried_gun_create_flash_rays(Vec3f *, Vec3f *, u8, s32);
void shell_casing_create(void *, Vec3f *, s32, Actor *, f32, s32, s32);
void actor_use_round(void *);
void *bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8,
                    Actor *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

void actor_gun_fire_bullet(Actor *owner, u8 eventKey, s32 group) {
    Vec3f position;
    Vec3f shotPosition;
    Vec3f direction;
    Vec3f pitchAxis;
    Vec3f tiltedAxis;
    Vec3f casingPosition;
    Vec3f casingDirection;
    Vec3f projectedOrigin;
    Vec3f projectedDirection;
    Vec3f flashPoints[6];
    Vec3f *aimOrigin;
    Vec3f *aimDirection;
    ActorAttachment *attachment;
    u8 valid;
    s32 randomWord;
    s32 kind;
    s32 directionSign;
    f32 random1;
    f32 random0;

    attachment = carried_gun_find_attachment(owner);
    if (attachment != 0) {
        actor_use_round(owner);
        carried_gun_get_aim(owner, &direction, &pitchAxis, &tiltedAxis);
        if (owner->jointMatrices != NULL &&
            (owner->hiddenViews & 0xF) != 0xF) {
            valid = 1;
        } else {
            valid = 0;
        }
        carried_gun_prepare_shot(&valid, flashPoints, &position, &casingPosition, &casingDirection, &direction,
                                  &pitchAxis, &tiltedAxis, &projectedOrigin, &projectedDirection, &aimOrigin,
                                  &aimDirection, &shotPosition, owner, attachment);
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
        bullet_create(&shotPosition, &direction, (s32)aimOrigin, aimDirection, 1, 0,
                     300.0f, 0.0033333334f, random0 * 10.0f + 25.0f,
                     random1 * 200.0f + 600.0f, 50.0f,
                     ((u32)randomWord % 156U) + 0x64, owner,
                     0x63, 1, 1, 1, 0, 1, 0, kind, 0.0f, 0xFF,
                     directionSign, 0, eventKey, group);
        if (valid != 0) {
            muzzle_flash_light_create(&position, eventKey, group);
            shell_casing_create(&casingPosition, &casingDirection, (s32)owner->jointMatrices[attachment->joint],
                                owner, 1.0f, eventKey, group);
            carried_gun_create_flash_rays(&position, flashPoints, eventKey, group);
        }
    }
}
ActorAttachment *actor_find_attachment(Actor *, s32, s32);
s32 attachment_transform_points(Actor *, ActorAttachment *, s32, const f32 **, f32 **, s32);

void gun_smoke_get_carried_gun_position(Actor *actor, s16 attachmentId, Vec3f *position) {
    const f32 *offset;
    f32 *output;
    ActorAttachment *attachment;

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
    offset = &gCarriedGunMuzzleOffset.x;
    output = &position->x;
    attachment_transform_points(actor, attachment, 0, &offset, &output, 1);
}
void slow_bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, s32, f32, f32, f32, u8 *, u8, u8, u8,
                        u8, s32, s8, s32, u8, u8, s32);

void actor_gun_fire_slow_bullet(Actor *owner, u8 eventKey, s32 group) {
    Vec3f position;
    Vec3f shotPosition;
    Vec3f direction;
    Vec3f pitchAxis;
    Vec3f tiltedAxis;
    Vec3f casingPosition;
    Vec3f casingDirection;
    Vec3f projectedOrigin;
    Vec3f projectedDirection;
    Vec3f flashPoints[6];
    Vec3f *aimOrigin;
    Vec3f *aimDirection;
    ActorAttachment *attachment;
    u8 valid;

    attachment = carried_gun_find_attachment(owner);
    if (attachment != 0) {
        actor_use_round(owner);
        carried_gun_get_aim(owner, &direction, &pitchAxis, &tiltedAxis);
        if (owner->jointMatrices != NULL) {
            valid = 1;
        } else {
            valid = 0;
        }
        carried_gun_prepare_shot(&valid, flashPoints, &position, &casingPosition, &casingDirection, &direction,
                                  &pitchAxis, &tiltedAxis, &projectedOrigin, &projectedDirection, &aimOrigin,
                                  &aimDirection, &shotPosition, owner, attachment);
        slow_bullet_create(&position, &direction, (s32)aimOrigin, aimDirection, aimDirection == 0 ? 0 : 1, 0,
                        54.000004f, 0.018518517f, 300.0f, (u8 *)owner, 1, 1, 1, 0,
                        0x1A, 1, ((u32)random_u32() % 5U) + 0x327, 0,
                        eventKey, group);
        if (valid != 0) {
            muzzle_flash_light_create(&position, eventKey, group);
            shell_casing_create(&casingPosition, &casingDirection, (s32)owner->jointMatrices[attachment->joint],
                                owner, 1.0f, eventKey, group);
            carried_gun_create_flash_rays(&position, flashPoints, eventKey, group);
        }
    }
}

ActorAttachment *carried_gun_find_attachment(Actor *owner) {
    return actor_find_attachment(owner, 0x82, 0);
}
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);

void carried_gun_get_aim(Actor *owner, Vec3f *direction, Vec3f *pitchAxis, Vec3f *tiltedAxis) {
    actor_get_aim_vectors(owner, direction, pitchAxis, tiltedAxis, 0.81100005f);
}
s32 carried_gun_transform_points(Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Actor *, ActorAttachment *);
void gun_project_view_aim(Actor *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *, Vec3f *,
                          Vec3f **, Vec3f **, Vec3f *);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

void carried_gun_prepare_shot(u8 *valid, Vec3f *flashPoints, Vec3f *muzzle, Vec3f *casingPosition,
                              Vec3f *casingDirection, Vec3f *direction, Vec3f *pitchAxis, Vec3f *tiltedAxis,
                              Vec3f *projectedOrigin, Vec3f *projectedDirection, Vec3f **outOrigin,
                              Vec3f **outDirection, Vec3f *shotPosition, Actor *shooter, ActorAttachment *attachment) {
    f32 directionX;
    f32 directionZ;

    if (*valid != 0) {
        *valid = carried_gun_transform_points(flashPoints, muzzle, casingPosition, casingDirection,
                                              shotPosition, shooter, attachment);
    }
    if (*valid == 0) {
        f32 x;
        x = direction->x;
        if (0.0001f < fabsf(x) || 0.0001f < fabsf(direction->z)) {
            f32 z;
            f32 length;
            z = direction->z;
            length = 1.0f / sqrtf((x * x) + (z * z));
            directionX = z * length;
            directionZ = -x * length;
        } else {
            directionX = 1.0f;
            directionZ = 0.0f;
        }
        muzzle->x = shooter->x_position + (34.0f * directionZ);
        muzzle->y = shooter->y_position + 49.0f;
        muzzle->z = shooter->z_position + (34.0f * directionX);
        *shotPosition = *muzzle;
    }
    gun_project_view_aim(shooter, muzzle, direction, pitchAxis, tiltedAxis, projectedOrigin, projectedDirection,
                         outOrigin, outDirection, shotPosition);
}

f32 random_fraction(void);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void carried_gun_create_flash_rays(Vec3f *muzzle, Vec3f *flashPoints, u8 eventKey, s32 group) {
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
    packet.position = *muzzle;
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
        packet.unk_28 = flashPoints[index];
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

s32 carried_gun_transform_points(Vec3f *flashPoints, Vec3f *muzzle, Vec3f *casingPosition, Vec3f *casingDirection,
                                 Vec3f *shotPosition, Actor *shooter, ActorAttachment *attachment) {
    u8 variant;
    const f32 *input[10];
    f32 *output[10];
    u8 index;

    variant = random_u32() & 1;
    input[0] = &gCarriedGunMuzzleOffset.x;
    input[1] = &gCarriedGunCasingOffset.x;
    input[2] = &gCarriedGunCasingEndOffset.x;
    input[3] = &gCarriedGunShotOffset.x;
    for (index = 0; index < 6; index++) {
        input[index + 4] = &gCarriedGunFlashOffsets[variant][index].x;
        output[index + 4] = &flashPoints[index].x;
    }
    output[0] = &muzzle->x;
    output[1] = &casingPosition->x;
    output[2] = &casingDirection->x;
    output[3] = &shotPosition->x;
    if (attachment_transform_points(shooter, attachment, 0, input, output, 10) != 0) {
        casingDirection->x -= casingPosition->x;
        casingDirection->y -= casingPosition->y;
        casingDirection->z -= casingPosition->z;
    } else {
        return 0;
    }
    return 1;
}
