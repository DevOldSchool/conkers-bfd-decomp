#include "types.h"
#include "game_functions.h"
#include "globals.h"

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

void func_15145740(void *, void *, void *, void *, f32);
f32 func_150ADA68(void);
s32 func_151C229C(Vec3f *, Vec3f *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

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
    func_15145740(owner, &locals.sp98, &locals.spB0, 0, 0.0f);
    func_150FDF38(owner, arg1, group, &locals.spA4, &locals.sp8C);
    locals.sp7C = func_150ADA68();
    locals.sp80 = func_150ADA68();
    random = func_150ADA20();
    return func_151C229C(&locals.sp8C, 0, (s32)&locals.sp8C, (s32)&locals.sp98,
                          0, 0, 300.0f, 0.0033333334f,
                          (locals.sp7C * 10.0f) + 25.0f,
                          (locals.sp80 * 201.0f) + 601.0f, 50.0f,
                          (random % 56U) + 0xC8, owner, 1, 1, 0, 0xFF,
                          1, 1, 0, D_800BE9F0 == LEVEL_WMP_BEACH ? 0x27 : 0x1A,
                          0.0f, 0xFF, -1, 0, arg1, group);
}

void func_15145EA4(s32 *, s32 *, s32, s32);
void func_151D3E6C(void *, Vec3f *, Vec3f *, s32);
void func_150FE0B8(struct127 *, Vec3f *, u8, s32);
void func_150FE288(struct127 *);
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
    if (((struct127 *)actor)->jointMatrices != NULL) {
        locals.source_ptr = &D_800A1F70;
        locals.target_ptr = &D_800A1F88;
        locals.input_ptr = &locals.input;
        locals.output_ptr = &locals.output;
        func_15145EA4((s32 *)&locals.source_ptr, (s32 *)&locals.input_ptr,
                      (s32)&((struct127 *)actor)->jointMatrices[D_80088B80], 2);
    } else {
        locals.input.x = ((struct127 *)actor)->x_position;
        locals.input.y = ((struct127 *)actor)->y_position + 56.0f;
        locals.input.z = ((struct127 *)actor)->z_position;
        locals.output = locals.input;
    }
    func_151D3E6C(actor, &locals.input, &locals.output,
                   D_800BE9F0 == LEVEL_WMP_BEACH ? 0x28 : 0x1E);
    func_151D3F14(&locals.input, arg1, group);
    func_150FE0B8(actor, &locals.input, arg1, group);
    func_150FE288(actor);
    if (arg3 != 0) {
        *arg3 = locals.input;
    }
    if (arg4 != 0) {
        *arg4 = locals.output;
    }
}
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_150FE0B8(struct127 *actor, Vec3f *arg1, u8 arg2, s32 group) {
    f32 values[2];
    u8 mask;
    u8 *object;
    u32 random1;
    u32 random0;

    if ((actor->jointMatrices != 0) && ((actor->hiddenViews & 0xF) != 0xF)) {
        values[1] = (func_150ADA68() * 1.5f) + 2.0f;
        values[0] = (func_150ADA68() * 10.1f) + 2.06f;
        object = (u8 *)actor->extension;
        if ((object != 0) && (object[0x197] != 0) &&
            ((object = (u8 *)actor->camera) != 0)) {
            mask = ~(1 << object[0x23D]) & 0xFF;
        } else {
            mask = 0xFF;
        }
        random0 = func_150ADA20();
        random1 = func_150ADA20();
        func_15102B38((s32)actor, D_80088B80, (s32)&D_800A1F70,
                       (s32)&D_800A1F7C, values,
                       (random0 % 5U) + 6, (random1 % 101U) + 0x9B,
                       (func_150ADA68() * 199.0f) + 501.0f,
                       (s32)arg1, mask, 0, -1, arg2, group);
    }
}
void func_151D3E04(void *, f32 *, f32 *, u8, f32);

void func_150FE248(s32 arg0, s32 arg1, s32 arg2) {
    func_151D3E04((void *) arg0, (f32 *) arg2, (f32 *) &D_800A1F70, D_80088B80, 0.0f);
}
typedef struct {
    s8 field_0;
    s8 pad1;
    s16 field_2;
    s8 field_4;
    s8 field_5;
    s8 field_6;
} Game12B250EventPacket;

void *func_151D8868(s8 *, s32, u8, s32);

void func_150FE288(struct127 *arg0) {
    Game12B250EventPacket packet;

    if (arg0->camera != 0) {
        packet.field_0 = 1;
        packet.field_2 = (func_150ADA20(arg0) % 9U) + 0xF;
        packet.field_5 = 1 << arg0->camera->viewIndex;
        packet.field_4 = (func_150ADA20(arg0) & 3) + 3;
        packet.field_6 = -1;
        func_151D8868(&packet.field_0, 0, 0xFF, 1);
    }
}
