#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/gun_slot_2.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

/* The small casing callback in actor_animation_events uses the first two offsets.
 * The slot 2 blast, flash and smoke paths use the remaining three.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gSmallCasingOffset = { 0.0f, -28.0f, 24.0f };
const Vec3f gSmallCasingEndOffset = { 0.0f, 0.0f, 24.0f };
const Vec3f gGunSlot2MuzzleOffset = { 0.0f, -155.0f, 27.0f };
const Vec3f gGunSlot2ShotOffset = { 0.0f, 10.0f, 27.0f };
const Vec3f gGunSlot2FlashEndOffset = { 0.0f, -210.0f, 27.0f };

f32 random_fraction();
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 bullet_create(Vec3f *, Vec3f *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

s32 gun_slot_2_fire(void *owner, u8 eventKey, s32 group) {
    u32 random;
    struct {
        f32 widthRoll;
        f32 sizeRoll;
        s32 unk_8;
        Vec3f direction;
        Vec3f shotPosition;
        Vec3f muzzle;
        Vec3f pitchAxis;
    } locals;

    if (owner == 0) {
        return 0;
    }
    actor_get_aim_vectors(owner, &locals.direction, &locals.pitchAxis, 0, 0.0f);
    gun_slot_2_blast(owner, eventKey, group, &locals.muzzle, &locals.shotPosition);
    locals.widthRoll = random_fraction();
    locals.sizeRoll = random_fraction();
    random = random_u32();
    return bullet_create(&locals.shotPosition, &locals.direction, 0, 0, 0, 0, 300.0f, 0.0033333334f,
                          (locals.widthRoll * 10.0f) + 25.0f, (locals.sizeRoll * 200.0f) + 600.0f,
                          50.0f, (random % 56U) + 0xC8, owner,
                          1, 1, 0, 0xFF, 1, 1, 0, 0x23, 0.0f, 0xFF, -1,
                          0, eventKey, group);
}

void matrix_transform_offsets(s32 *, s32 *, s32, s32);
void gun_blast_hit_actors(void *, Vec3f *, Vec3f *, s32);
void gun_slot_2_create_flash(Actor *, Vec3f *, u8, s32);
void gun_slot_2_rumble(Actor *);
/* This unit's complete .data section, 0x80088B90-0x80088B95 plus end-of-object
 * padding to 0x80088BA0. actor_animation_events also reads gSmallCasingJoint.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gSmallCasingJoint = 9;
u8 gGunSlot2Joint = 9;

void gun_slot_2_blast(void *actor, u8 eventKey, s32 group,
                   Vec3f *muzzleOut, Vec3f *shotOut) {
    struct {
        Vec3f *muzzleOutPtr;
        Vec3f *shotOutPtr;
        void *muzzleOffset;
        void *shotOffset;
        Vec3f shotPosition;
        Vec3f muzzle;
    } locals;

    if (actor == 0) {
        return;
    }
    if (((Actor *)actor)->jointMatrices != NULL) {
        locals.muzzleOffset = &gGunSlot2MuzzleOffset;
        locals.shotOffset = &gGunSlot2ShotOffset;
        locals.muzzleOutPtr = &locals.muzzle;
        locals.shotOutPtr = &locals.shotPosition;
        matrix_transform_offsets((s32 *)&locals.muzzleOffset, (s32 *)&locals.muzzleOutPtr,
                      (s32)&((Actor *)actor)->jointMatrices[gGunSlot2Joint], 2);
    } else {
        locals.muzzle.x = ((Actor *)actor)->x_position;
        locals.muzzle.y = ((Actor *)actor)->y_position + 70.0f;
        locals.muzzle.z = ((Actor *)actor)->z_position;
        locals.shotPosition = locals.muzzle;
    }
    gun_blast_hit_actors(actor, &locals.muzzle, &locals.shotPosition, 0x23);
    muzzle_flash_light_create(&locals.muzzle, eventKey, group);
    gun_slot_2_create_flash(actor, &locals.muzzle, eventKey, group);
    gun_slot_2_rumble(actor);
    if (muzzleOut != 0) {
        *muzzleOut = locals.muzzle;
    }
    if (shotOut != 0) {
        *shotOut = locals.shotPosition;
    }
}
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void gun_slot_2_create_flash(Actor *actor, Vec3f *muzzle, u8 eventKey, s32 group) {
    f32 values[2];
    u8 mask;
    u8 *object;
    u32 random1;
    u32 random0;

    if ((actor->jointMatrices != 0) && ((actor->hiddenViews & 0xF) != 0xF)) {
        f32 factor = 2.0f;

        values[1] = (random_fraction() * factor) + 3.7099998f;
        values[0] = (random_fraction() * 15.0f) + 35.0f;
        object = (u8 *)actor->extension;
        if ((object != 0) && (object[0x197] != 0) &&
            ((object = (u8 *)actor->camera) != 0)) {
            mask = ~(1 << object[0x23D]) & 0xFF;
        } else {
            mask = 0xFF;
        }
        random0 = random_u32();
        random1 = random_u32();
        muzzle_flash_create((s32)actor, gGunSlot2Joint, (s32)&gGunSlot2MuzzleOffset,
                       (s32)&gGunSlot2FlashEndOffset, values,
                       (random0 % 3U) + 4, (random1 % 56U) + 0xC8,
                       (random_fraction() * 301.0f) + 500.0f,
                       (s32)muzzle, mask, 0, -1, eventKey, group);
    }
}
void gun_get_joint_position(void *, f32 *, f32 *, u8, f32);

void gun_smoke_get_position_2(s32 actor, s32 attachment, s32 position) {
    gun_get_joint_position((void *) actor, (f32 *) position, (f32 *) &gGunSlot2MuzzleOffset, gGunSlot2Joint, 0.0f);
}
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void gun_slot_2_rumble(Actor *shooter) {
    RumbleEffectParams packet;

    if (shooter->camera != 0) {
        packet.flags = 1;
        packet.timer = (s16)((random_u32(shooter) % 13U) + 0x14);
        packet.viewMask = (s8)(1 << shooter->camera->viewIndex);
        random_u32(shooter);
        packet.strength = 8;
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
