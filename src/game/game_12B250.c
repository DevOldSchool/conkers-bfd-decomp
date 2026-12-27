#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12B250.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

/* Three points relative to model joint 9 (D_80088B80): func_150FDF38 reads the first and third, func_150FE0B8 the first and second, func_150FE248 the first.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A1F70 = { 7.0f, -136.0f, 45.0f };
const Vec3f D_800A1F7C = { 7.0f, -169.0f, 51.0f };
const Vec3f D_800A1F88 = { 7.0f, 40.0f, 13.0f };

void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);
f32 random_fraction(void);
s32 bullet_create(Vec3f *, Vec3f *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

s32 func_150FDDA0(void *owner, u8 arg1, s32 group) {
    u32 random;
    struct {
        f32 sp7C;
        f32 sp80;
        s32 pad84[2];
        Vec3f sp8C;
        Vec3f sp98;
        Vec3f spA4;
        Vec3f spB0;
    } locals;

    if (owner == 0) {
        return 0;
    }
    actor_get_aim_vectors(owner, &locals.sp98, &locals.spB0, 0, 0.0f);
    func_150FDF38(owner, arg1, group, &locals.spA4, &locals.sp8C);
    locals.sp7C = random_fraction();
    locals.sp80 = random_fraction();
    random = random_u32();
    return bullet_create(&locals.sp8C, 0, (s32)&locals.sp8C, (s32)&locals.sp98,
                          0, 0, 300.0f, 0.0033333334f,
                          (locals.sp7C * 10.0f) + 25.0f,
                          (locals.sp80 * 201.0f) + 601.0f, 50.0f,
                          (random % 56U) + 0xC8, owner, 1, 1, 0, 0xFF,
                          1, 1, 0, gLevel == LEVEL_WMP_BEACH ? 0x27 : 0x1A,
                          0.0f, 0xFF, -1, 0, arg1, group);
}

void matrix_transform_offsets(s32 *, s32 *, s32, s32);
void gun_blast_hit_actors(void *, Vec3f *, Vec3f *, s32);
void func_150FE0B8(Actor *, Vec3f *, u8, s32);
void func_150FE288(Actor *);
/* This unit's .data section, one byte at 0x80088B80 plus alignment to
 * 0x80088B90 (partial: the start is the nearest boundary).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80088B80 = 9;

void func_150FDF38(void *actor, u8 arg1, s32 group,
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
        locals.source_ptr = &D_800A1F70;
        locals.target_ptr = &D_800A1F88;
        locals.input_ptr = &locals.input;
        locals.output_ptr = &locals.output;
        matrix_transform_offsets((s32 *)&locals.source_ptr, (s32 *)&locals.input_ptr,
                      (s32)&((Actor *)actor)->jointMatrices[D_80088B80], 2);
    } else {
        locals.input.x = ((Actor *)actor)->x_position;
        locals.input.y = ((Actor *)actor)->y_position + 56.0f;
        locals.input.z = ((Actor *)actor)->z_position;
        locals.output = locals.input;
    }
    gun_blast_hit_actors(actor, &locals.input, &locals.output,
                   gLevel == LEVEL_WMP_BEACH ? 0x28 : 0x1E);
    muzzle_flash_light_create(&locals.input, arg1, group);
    func_150FE0B8(actor, &locals.input, arg1, group);
    func_150FE288(actor);
    if (arg3 != 0) {
        *arg3 = locals.input;
    }
    if (arg4 != 0) {
        *arg4 = locals.output;
    }
}
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_150FE0B8(Actor *actor, Vec3f *arg1, u8 arg2, s32 group) {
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
        muzzle_flash_create((s32)actor, D_80088B80, (s32)&D_800A1F70,
                       (s32)&D_800A1F7C, values,
                       (random0 % 5U) + 6, (random1 % 101U) + 0x9B,
                       (random_fraction() * 199.0f) + 501.0f,
                       (s32)arg1, mask, 0, -1, arg2, group);
    }
}
void func_151D3E04(void *, f32 *, f32 *, u8, f32);

void func_150FE248(s32 arg0, s32 arg1, s32 arg2) {
    func_151D3E04((void *) arg0, (f32 *) arg2, (f32 *) &D_800A1F70, D_80088B80, 0.0f);
}
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);

void func_150FE288(Actor *arg0) {
    Game205C90EffectParams packet;

    if (arg0->camera != 0) {
        packet.flags = 1;
        packet.timer = (random_u32(arg0) % 9U) + 0xF;
        packet.viewMask = 1 << arg0->camera->viewIndex;
        packet.strength = (random_u32(arg0) & 3) + 3;
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
