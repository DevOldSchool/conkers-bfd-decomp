#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12B7D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

/* Five points relative to model joint 9 (D_80088B90, D_80088B94). Only actor_callback_small_casing (game_981E0) reads the first two; func_150FE49C, func_150FE604 and func_150FE794 read the rest.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A1FB0 = { 0.0f, -28.0f, 24.0f };
const Vec3f D_800A1FBC = { 0.0f, 0.0f, 24.0f };
const Vec3f D_800A1FC8 = { 0.0f, -155.0f, 27.0f };
const Vec3f D_800A1FD4 = { 0.0f, 10.0f, 27.0f };
const Vec3f D_800A1FE0 = { 0.0f, -210.0f, 27.0f };

f32 random_fraction();
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 bullet_create(Vec3f *, Vec3f *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

s32 func_150FE320(void *owner, u8 arg1, s32 group) {
    u32 random;
    struct {
        f32 sp78;
        f32 sp7C;
        s32 unused80;
        Vec3f sp84;
        Vec3f sp90;
        Vec3f sp9C;
        Vec3f spA8;
    } locals;

    if (owner == 0) {
        return 0;
    }
    actor_get_aim_vectors(owner, &locals.sp84, &locals.spA8, 0, 0.0f);
    func_150FE49C(owner, arg1, group, &locals.sp9C, &locals.sp90);
    locals.sp78 = random_fraction();
    locals.sp7C = random_fraction();
    random = random_u32();
    return bullet_create(&locals.sp90, &locals.sp84, 0, 0, 0, 0, 300.0f, 0.0033333334f,
                          (locals.sp78 * 10.0f) + 25.0f, (locals.sp7C * 200.0f) + 600.0f,
                          50.0f, (random % 56U) + 0xC8, owner,
                          1, 1, 0, 0xFF, 1, 1, 0, 0x23, 0.0f, 0xFF, -1,
                          0, arg1, group);
}

void matrix_transform_offsets(s32 *, s32 *, s32, s32);
void gun_blast_hit_actors(void *, Vec3f *, Vec3f *, s32);
void func_150FE604(Actor *, Vec3f *, u8, s32);
void func_150FE7D4(Actor *);
/* This unit's complete .data section, 0x80088B90-0x80088B95 plus end-of-object
 * padding to 0x80088BA0. game_981E0 also reads D_80088B90.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80088B90 = 9;
u8 D_80088B94 = 9;

void func_150FE49C(void *actor, u8 arg1, s32 group,
                   Vec3f *arg3, Vec3f *arg4) {
    struct {
        Vec3f *input_ptr;
        Vec3f *output_ptr;
        void *source_ptr;
        void *target_ptr;
        Vec3f output;
        Vec3f input;
    } locals;

    if (actor == 0) {
        return;
    }
    if (((Actor *)actor)->jointMatrices != NULL) {
        locals.source_ptr = &D_800A1FC8;
        locals.target_ptr = &D_800A1FD4;
        locals.input_ptr = &locals.input;
        locals.output_ptr = &locals.output;
        matrix_transform_offsets((s32 *)&locals.source_ptr, (s32 *)&locals.input_ptr,
                      (s32)&((Actor *)actor)->jointMatrices[D_80088B94], 2);
    } else {
        locals.input.x = ((Actor *)actor)->x_position;
        locals.input.y = ((Actor *)actor)->y_position + 70.0f;
        locals.input.z = ((Actor *)actor)->z_position;
        locals.output = locals.input;
    }
    gun_blast_hit_actors(actor, &locals.input, &locals.output, 0x23);
    muzzle_flash_light_create(&locals.input, arg1, group);
    func_150FE604(actor, &locals.input, arg1, group);
    func_150FE7D4(actor);
    if (arg3 != 0) {
        *arg3 = locals.input;
    }
    if (arg4 != 0) {
        *arg4 = locals.output;
    }
}
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_150FE604(Actor *actor, Vec3f *arg1, u8 arg2, s32 group) {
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
        muzzle_flash_create((s32)actor, D_80088B94, (s32)&D_800A1FC8,
                       (s32)&D_800A1FE0, values,
                       (random0 % 3U) + 4, (random1 % 56U) + 0xC8,
                       (random_fraction() * 301.0f) + 500.0f,
                       (s32)arg1, mask, 0, -1, arg2, group);
    }
}
void func_151D3E04(void *, f32 *, f32 *, u8, f32);

void func_150FE794(s32 arg0, s32 arg1, s32 arg2) {
    func_151D3E04((void *) arg0, (f32 *) arg2, (f32 *) &D_800A1FC8, D_80088B94, 0.0f);
}
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);

void func_150FE7D4(Actor *arg0) {
    Game205C90EffectParams packet;

    if (arg0->camera != 0) {
        packet.flags = 1;
        packet.timer = (s16)((random_u32(arg0) % 13U) + 0x14);
        packet.viewMask = (s8)(1 << arg0->camera->viewIndex);
        random_u32(arg0);
        packet.strength = 8;
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
