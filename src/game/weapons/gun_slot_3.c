#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/gun_slot_3.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

/* The slot 3 blast uses the muzzle and shot points on joint 9. The flash has its own end offset.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gGunSlot3MuzzleOffset = { 7.0f, -136.0f, 45.0f };
const Vec3f gGunSlot3FlashEndOffset = { 7.0f, -169.0f, 51.0f };
const Vec3f gGunSlot3ShotOffset = { 7.0f, 40.0f, 13.0f };

void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
f32 random_fraction(void);
s32 bullet_create(Vec3f *, Vec3f *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

s32 gun_slot_3_fire(void *owner, u8 eventKey, s32 group) {
    u32 random;
    struct {
        f32 widthRoll;
        f32 sizeRoll;
        s32 unk_8[2];
        Vec3f shotPosition;
        Vec3f direction;
        Vec3f muzzle;
        Vec3f pitchAxis;
    } locals;

    if (owner == 0) {
        return 0;
    }
    actor_get_aim_vectors(owner, &locals.direction, &locals.pitchAxis, 0, 0.0f);
    gun_slot_3_blast(owner, eventKey, group, &locals.muzzle, &locals.shotPosition);
    locals.widthRoll = random_fraction();
    locals.sizeRoll = random_fraction();
    random = random_u32();
    return bullet_create(&locals.shotPosition, 0, (s32)&locals.shotPosition, (s32)&locals.direction,
                          0, 0, 300.0f, 0.0033333334f,
                          (locals.widthRoll * 10.0f) + 25.0f,
                          (locals.sizeRoll * 201.0f) + 601.0f, 50.0f,
                          (random % 56U) + 0xC8, owner, 1, 1, 0, 0xFF,
                          1, 1, 0, gLevel == LEVEL_WMP_BEACH ? 0x27 : 0x1A,
                          0.0f, 0xFF, -1, 0, eventKey, group);
}

void matrix_transform_offsets(const f32 **, f32 **, s32, s32);
void gun_blast_hit_actors(void *, Vec3f *, Vec3f *, s32);
void gun_slot_3_create_flash(Actor *, Vec3f *, u8, s32);
void gun_slot_3_rumble(Actor *);
/* This unit's .data section, one byte at 0x80088B80 plus alignment to
 * 0x80088B90 (partial: the start is the nearest boundary).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gGunSlot3Joint = 9;

void gun_slot_3_blast(void *actor, u8 eventKey, s32 group,
                   Vec3f *muzzleOut, Vec3f *shotOut) {
    Vec3f muzzle;
    Vec3f shotPosition;
    const f32 *offsets[2];
    f32 *positions[2];

    if (actor == 0) {
        return;
    }
    if (((Actor *)actor)->jointMatrices != NULL) {
        offsets[0] = &gGunSlot3MuzzleOffset.x;
        offsets[1] = &gGunSlot3ShotOffset.x;
        positions[0] = &muzzle.x;
        positions[1] = &shotPosition.x;
        matrix_transform_offsets(offsets, positions, (s32)&((Actor *)actor)->jointMatrices[gGunSlot3Joint], 2);
    } else {
        muzzle.x = ((Actor *)actor)->x_position;
        muzzle.y = ((Actor *)actor)->y_position + 56.0f;
        muzzle.z = ((Actor *)actor)->z_position;
        shotPosition = muzzle;
    }
    gun_blast_hit_actors(actor, &muzzle, &shotPosition,
                   gLevel == LEVEL_WMP_BEACH ? 0x28 : 0x1E);
    muzzle_flash_light_create(&muzzle, eventKey, group);
    gun_slot_3_create_flash(actor, &muzzle, eventKey, group);
    gun_slot_3_rumble(actor);
    if (muzzleOut != 0) {
        *muzzleOut = muzzle;
    }
    if (shotOut != 0) {
        *shotOut = shotPosition;
    }
}
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void gun_slot_3_create_flash(Actor *actor, Vec3f *muzzle, u8 eventKey, s32 group) {
    f32 values[2];
    u8 mask;
    u8 *object;
    u32 random1;
    u32 random0;

    if ((actor->jointMatrices != 0) && ((actor->hiddenViews & 0xF) != 0xF)) {
        values[1] = (random_fraction() * 1.5f) + 2.0f;
        values[0] = (random_fraction() * 10.1f) + 2.06f;
        object = (u8 *)actor->extension;
        if ((object != 0) && (object[0x197] != 0) &&
            ((object = (u8 *)actor->camera) != 0)) {
            mask = ~(1 << object[0x23D]) & 0xFF;
        } else {
            mask = 0xFF;
        }
        random0 = random_u32();
        random1 = random_u32();
        muzzle_flash_create((s32)actor, gGunSlot3Joint, (s32)&gGunSlot3MuzzleOffset,
                       (s32)&gGunSlot3FlashEndOffset, values,
                       (random0 % 5U) + 6, (random1 % 101U) + 0x9B,
                       (random_fraction() * 199.0f) + 501.0f,
                       (s32)muzzle, mask, 0, -1, eventKey, group);
    }
}
void gun_get_joint_position(void *, f32 *, f32 *, u8, f32);

void gun_smoke_get_position_3(s32 actor, s32 attachment, s32 position) {
    gun_get_joint_position((void *) actor, (f32 *) position, (f32 *) &gGunSlot3MuzzleOffset, gGunSlot3Joint, 0.0f);
}
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);

void gun_slot_3_rumble(Actor *shooter) {
    RumbleEffectParams packet;

    if (shooter->camera != 0) {
        packet.flags = 1;
        packet.timer = (random_u32(shooter) % 9U) + 0xF;
        packet.viewMask = 1 << shooter->camera->viewIndex;
        packet.strength = (random_u32(shooter) & 3) + 3;
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
