#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_12B7D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

/* Five points relative to model joint 9 (D_80088B90, D_80088B94). Only func_15071888 (game_981E0) reads the first two; func_150FE49C, func_150FE604 and func_150FE794 read the rest.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A1FB0 = { 0.0f, -28.0f, 24.0f };
const Vec3f D_800A1FBC = { 0.0f, 0.0f, 24.0f };
const Vec3f D_800A1FC8 = { 0.0f, -155.0f, 27.0f };
const Vec3f D_800A1FD4 = { 0.0f, 10.0f, 27.0f };
const Vec3f D_800A1FE0 = { 0.0f, -210.0f, 27.0f };

f32 func_150ADA68();
void func_15145740(void *, void *, void *, void *, f32);
s32 func_151C229C(Vec3f *, Vec3f *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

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
    func_15145740(owner, &locals.sp84, &locals.spA8, 0, 0.0f);
    func_150FE49C(owner, arg1, group, &locals.sp9C, &locals.sp90);
    locals.sp78 = func_150ADA68();
    locals.sp7C = func_150ADA68();
    random = func_150ADA20();
    return func_151C229C(&locals.sp90, &locals.sp84, 0, 0, 0, 0, 300.0f, 0.0033333334f,
                          (locals.sp78 * 10.0f) + 25.0f, (locals.sp7C * 200.0f) + 600.0f,
                          50.0f, (random % 56U) + 0xC8, owner,
                          1, 1, 0, 0xFF, 1, 1, 0, 0x23, 0.0f, 0xFF, -1,
                          0, arg1, group);
}

void func_15145EA4(s32 *, s32 *, s32, s32);
void func_151D3E6C(void *, Vec3f *, Vec3f *, s32);
void func_150FE604(struct127 *, Vec3f *, u8, s32);
void func_150FE7D4(struct127 *);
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
    if (((struct127 *)actor)->jointMatrices != NULL) {
        locals.source_ptr = &D_800A1FC8;
        locals.target_ptr = &D_800A1FD4;
        locals.input_ptr = &locals.input;
        locals.output_ptr = &locals.output;
        func_15145EA4((s32 *)&locals.source_ptr, (s32 *)&locals.input_ptr,
                      (s32)&((struct127 *)actor)->jointMatrices[D_80088B94], 2);
    } else {
        locals.input.x = ((struct127 *)actor)->x_position;
        locals.input.y = ((struct127 *)actor)->y_position + 70.0f;
        locals.input.z = ((struct127 *)actor)->z_position;
        locals.output = locals.input;
    }
    func_151D3E6C(actor, &locals.input, &locals.output, 0x23);
    func_151D3F14(&locals.input, arg1, group);
    func_150FE604(actor, &locals.input, arg1, group);
    func_150FE7D4(actor);
    if (arg3 != 0) {
        *arg3 = locals.input;
    }
    if (arg4 != 0) {
        *arg4 = locals.output;
    }
}
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_150FE604(struct127 *actor, Vec3f *arg1, u8 arg2, s32 group) {
    f32 values[2];
    u8 mask;
    u8 *object;
    u32 random1;
    u32 random0;

    if ((actor->jointMatrices != 0) && ((actor->hiddenViews & 0xF) != 0xF)) {
        f32 factor = 2.0f;

        values[1] = (func_150ADA68() * factor) + 3.7099998f;
        values[0] = (func_150ADA68() * 15.0f) + 35.0f;
        object = (u8 *)actor->extension;
        if ((object != 0) && (object[0x197] != 0) &&
            ((object = (u8 *)actor->camera) != 0)) {
            mask = ~(1 << object[0x23D]) & 0xFF;
        } else {
            mask = 0xFF;
        }
        random0 = func_150ADA20();
        random1 = func_150ADA20();
        func_15102B38((s32)actor, D_80088B94, (s32)&D_800A1FC8,
                       (s32)&D_800A1FE0, values,
                       (random0 % 3U) + 4, (random1 % 56U) + 0xC8,
                       (func_150ADA68() * 301.0f) + 500.0f,
                       (s32)arg1, mask, 0, -1, arg2, group);
    }
}
void func_151D3E04(void *, f32 *, f32 *, u8, f32);

void func_150FE794(s32 arg0, s32 arg1, s32 arg2) {
    func_151D3E04((void *) arg0, (f32 *) arg2, (f32 *) &D_800A1FC8, D_80088B94, 0.0f);
}
void *func_151D8868(s8 *, s32, u8, s32);

void func_150FE7D4(struct127 *arg0) {
    struct {
        s8 field_0;
        s8 pad1;
        s16 field_2;
        s8 field_4;
        s8 field_5;
        s8 field_6;
    } sp18;

    if (arg0->camera != 0) {
        sp18.field_0 = 1;
        sp18.field_2 = (s16)((func_150ADA20(arg0) % 13U) + 0x14);
        sp18.field_5 = (s8)(1 << arg0->camera->viewIndex);
        func_150ADA20(arg0);
        sp18.field_4 = 8;
        sp18.field_6 = -1;
        func_151D8868(&sp18.field_0, 0, 0xFF, 1);
    }
}
