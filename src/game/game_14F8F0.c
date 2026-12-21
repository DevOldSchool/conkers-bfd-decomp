#include "types.h"
#include "game_functions.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_14F8F0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15122440
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game14F8F0Actor {
    u8 pad0[0x84];
    s32 flags;
    u8 pad88[0x54];
    s32 state;
    u8 padE0[0x15C];
    u8 locked;
    u8 pad23D[0x5B];
    s16 enabled;
    u8 pad29A[0x22];
    Vec3f first;
    f32 second[3];
    u8 pad2D4[0x24];
    Vec3f origin;
    u8 pad304[0x40];
    f32 field344;
    f32 field348;
    u8 pad34C[8];
    f32 field354;
    u8 pad358[4];
    f32 floor;
    u8 pad360[0xA];
    u16 field36A;
    u16 *field36C;
    f32 distance;
    f32 field374;
    u8 pad378[4];
    f32 field37C;
    u8 pad380[0x10];
    f32 field390;
    u8 pad394[8];
    f32 field39C;
    u8 pad3A0[0x20];
    Vec3f velocity;
    u8 pad3CC[4];
    struct127 *owner;
    u8 pad3D4[8];
    f32 yaw;
    u8 pad3E0[8];
    u8 field3E8;
    u8 pad3E9[0x1FF];
    f32 field5E8;
    f32 field5EC;
    s32 field5F0;
    u8 pad5F4[0x1C0];
    f32 field7B4;
    u8 pad7B8[0xB4];
    f32 field86C;
    u8 pad870[0x64];
    f32 field8D4;
    f32 field8D8;
    f32 field8DC;
} Game14F8F0Actor;
f32 func_15047C00(f32);
f32 func_15047D60(f32);
void func_150491EC(Vec3f *, Vec3f *, Vec3f *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
void func_1512A390(void *);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* This unit's .data section, 0x800894C0-0x800894D4 plus end-of-object padding
 * to 0x800894E0 (partial: the start is the nearest boundary).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 D_800894C0 = 0.0f;
/* Unreferenced by native code: one zero word between the pitch and the offset. */
u32 D_800894C4[1] = { 0 };
Vec3f D_800894C8 = { 0.0f, 0.0f, 0.0f };
extern f32 D_800A3480;
extern f32 D_800A3484;
extern f32 D_800A3488;
extern f32 D_800A348C;
extern f32 D_800A3490;
extern f32 D_800A3494;
extern f32 D_800A3498;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15122440 */
void func_15122440(Game14F8F0Actor *arg0) {
    Vec3f offset;
    f32 horizontal;
    f32 yaw;
    f32 pitch;
    f32 sinYaw;
    f32 cosYaw;

    offset = D_800894C8;
    yaw = (arg0->owner->unk40 + 90.0f) * D_800A3480;
    func_1512A390(arg0);
    if (!(arg0->field5F0 & 1) && arg0->owner->unk102 == 0) {
        yaw = arg0->field39C - D_800A3484;
    }
    if (arg0->field86C != D_800A3488) {
        pitch = arg0->field86C;
    } else if (arg0->owner->health == 0) {
        pitch = 0.0f;
    } else {
        pitch = (arg0->owner->unk102 ? 10.0f : 0.0f) + arg0->owner->unkB8;
    }
    if (arg0->owner->unk102) {
        pitch *= 0.5f;
    }
    pitch = (pitch < -88.0f) ? -88.0f : (pitch > 88.0f) ? 88.0f : pitch;
    if (fabsf(D_800894C0 - pitch) < 10.0f) {
        pitch = D_800894C0;
    } else {
        D_800894C0 = pitch;
    }
    pitch *= D_800A348C;
    func_15123070((struct108 *)arg0);
    if (*arg0->field36C & 0x10) {
        offset.x = 150.0f;
    } else {
        offset.x = arg0->field374;
    }
    if (arg0->owner->unk102 != 0 && arg0->field3E8 == 0 && arg0->distance < arg0->field374) {
        offset.x = arg0->distance;
    }
    horizontal = func_15047C00(pitch) * offset.x;
    offset.y = func_15047D60(pitch) * offset.x;
    offset.x = horizontal;
    // RULE-EXCEPTION: compiler-deleted, the always-true test only bounds uopt blocks: offset.y is coloured $f12 apart from the yaw argument (0x1512266C lwc1 $f14,108(sp); mul.s $f12) and the yaw store at 0x151226A0 stays out of the offset block; without it the score is 1623 (1067 with the store between the calls); a one-pass while/break loop also scores 0
    if (1) {
        sinYaw = func_15047D60(yaw);
        cosYaw = func_15047C00(yaw);
        arg0->yaw = yaw;
    }
    offset.z = -offset.x * sinYaw;
    offset.x = offset.x * cosYaw;
    offset.y = (offset.y < -200.0f) ? -200.0f : (offset.y > 200.0f) ? 200.0f : offset.y;
    offset.x += arg0->first.x;
    offset.y += arg0->first.y;
    offset.z += arg0->first.z;
    {
        f32 z;
        f32 y;
        f32 x;
        f32 speed;
        f32 rate;

        speed = 1.0f;
        x = offset.x;
        y = offset.y;
        z = offset.z;
        if (arg0->locked) {
            arg0->origin.x = x;
            arg0->origin.y = y;
            arg0->origin.z = z;
            arg0->velocity.x = 0.0f;
            arg0->velocity.y = 0.0f;
            arg0->velocity.z = 0.0f;
        } else {
            speed *= 2.0f;
            rate = D_800A3490 + D_800A3494;
            if (arg0->owner->unk102 != 0) {
                speed *= 2.0f;
                rate *= 2.0f;
            }
            func_150495B0(&arg0->origin.x, x, &arg0->velocity.x, speed, rate, arg0->field7B4);
            func_150495B0(&arg0->origin.y, y, &arg0->velocity.y, speed, rate, arg0->field7B4);
            func_150495B0(&arg0->origin.z, z, &arg0->velocity.z, speed, rate, arg0->field7B4);
        }
    }
    if (arg0->owner->unk102 == 0 && !(arg0->field36A & 0x10)) {
        if (sqrtf((arg0->origin.x - arg0->first.x) * (arg0->origin.x - arg0->first.x) + (arg0->origin.y - arg0->first.y) * (arg0->origin.y - arg0->first.y) + (arg0->origin.z - arg0->first.z) * (arg0->origin.z - arg0->first.z)) < 120.0f) {
            Vec3f dir;

            func_150491EC(&arg0->first, &arg0->origin, &dir);
            arg0->origin.x = arg0->first.x + 120.0f * dir.x;
            arg0->origin.y = arg0->first.y + 120.0f * dir.y;
            arg0->origin.z = arg0->first.z + 120.0f * dir.z;
        }
    }
    if (arg0->origin.y < arg0->floor + 30.0f) {
        arg0->origin.y = arg0->floor + 30.0f;
    }
    arg0->field5E8 += (arg0->field5EC - arg0->field5E8) * D_800A3498;
    arg0->distance = sqrtf((arg0->origin.x - arg0->first.x) * (arg0->origin.x - arg0->first.x) + (arg0->origin.z - arg0->first.z) * (arg0->origin.z - arg0->first.z));
    arg0->field348 = arg0->field344 = arg0->origin.y - arg0->field354;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15122440 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_14F8F0/func_15122440.s")

f32 func_15048A70(f32, f32);
void func_15123A54(void *);
void func_1512E140(void *);
extern f32 D_800A34A0;

void func_15122980(Game14F8F0Actor *arg0) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp34;
    f32 sp30;

    if (arg0->state != 4) {
        func_15048F90(&arg0->origin, arg0->second, sp44);
        func_15048F90(&arg0->origin, &arg0->first, sp38);
        sp34 = func_15048FC8(sp44);
        sp30 = func_15048FC8(sp38);
        if (arg0->enabled == 0) {
            arg0->field8D4 = 0.0f;
        } else if ((arg0->flags & 0x100000) ||
                   ((arg0->field390 > 180.0f) &&
                    (arg0->field390 < 270.0f))) {
            arg0->field8D4 = 0.75f;
        } else {
            arg0->field8D4 = 0.5f;
        }
        func_150495B0(&arg0->field8DC, arg0->field8D4,
                        &arg0->field8D8, 1.0f, 2.0f, arg0->field7B4);
        arg0->field37C += func_15048A70(sp34, sp30) * arg0->field8DC;
        arg0->field39C = arg0->field37C * D_800A34A0;
    }
    func_15123A54(arg0);
    func_1512E140(arg0);
    func_1512A390(arg0);
}
