#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12BD10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

/* Four points relative to the model joint in D_80088BA0 (9): the start and end of a beam, and an origin with a second point whose difference gives a direction.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A2000 = { 10.0f, -102.0f, 75.0f };
const Vec3f D_800A200C = { 10.0f, -151.0f, 105.0f };
const Vec3f D_800A2018 = { -1.0f, -38.0f, 38.0f };
const Vec3f D_800A2024 = { -26.0f, -23.0f, 51.0f };

typedef struct Game12BD10State {
    u8 pad0[0x1D4];
    s32 field1D4;
} Game12BD10State;

void func_15145EA4(s32 *, s32 *, s32, s32);

f32 func_150ADA68(void);
void func_150FEC28(void *, s32, void *, void *, void *, s32, s32);
void func_15145740(void *, void *, void *, void *, f32);
void func_151D4408(void *, void *, s32, void *, f32, s32, s32);
void func_151D5148(void *);
void *func_151C229C(void *, void *, void *, void *, u8, void *, f32, f32, f32, f32, f32, u8, void *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

void func_150FE860(Game12BD10State *arg0, s32 arg1, s32 arg2) {
    Vec3f position;
    Vec3f direction;
    Vec3f right;
    Vec3f up;
    Vec3f origin;
    Vec3f delta;
    f32 sideX;
    f32 sideZ;
    s32 matrix;

    func_151D5148(arg0);
    func_15145740(arg0, &direction, &right, &up, 0.81100005f);
    if (arg0->field1D4 != 0) {
        s32 sources[3];
        s32 destinations[3];

        matrix = (s32)((u8 *)arg0->field1D4 + (D_80088BA0 << 6));
        sources[0] = (s32)&D_800A2000;
        sources[1] = (s32)&D_800A2018;
        sources[2] = (s32)&D_800A2024;
        destinations[0] = (s32)&position;
        destinations[1] = (s32)&origin;
        destinations[2] = (s32)&delta;
        func_15145EA4(sources, destinations, matrix, 3);
        delta.x -= origin.x;
        delta.y -= origin.y;
        delta.z -= origin.z;
    } else {
        f32 x = direction.x;
        f32 z = direction.z;

        matrix = 0;
        if (0.0001f < fabsf(x) || 0.0001f < fabsf(z)) {
            f32 length = sqrtf(x * x + z * z);
            f32 inverse = 1.0f / length;

            sideZ = z * inverse;
            sideX = -x * inverse;
        } else {
            sideZ = 1.0f;
            sideX = 0.0f;
        }
        position.x = *(f32 *)((u8 *)arg0 + 0x14) + 34.0f * sideX;
        position.y = *(f32 *)((u8 *)arg0 + 0x18) + 49.0f;
        position.z = *(f32 *)((u8 *)arg0 + 0x1C) + 34.0f * sideZ;
    }
    func_151C229C(&position, &direction, 0, 0, 0, 0, 300.0f, 0.0033333334f,
                   func_150ADA68() * 10.0f + 25.0f, func_150ADA68() * 200.0f + 400.0f, 50.0f,
                   (u32)func_150ADA20() % 156U + 0x64, arg0, 1, 1, 0, 0, 1, 1,
                   0, 0x35, 0.0f, 0xFF, -1, 0, ((u8 *)&arg1)[3], arg2);
    if (arg0->field1D4 != 0 && (*((u8 *)arg0 + 0x74) & 0xF) != 0xF) {
        func_151D3F14(&position, ((u8 *)&arg1)[3], arg2);
        func_151D4408(&origin, &delta, matrix, arg0, 1.0f, ((u8 *)&arg1)[3], arg2);
        if (func_150ADA20() & 1) {
            func_150FEC28(arg0, D_80088BA0, &D_800A2000, &D_800A200C, &position,
                          ((u8 *)&arg1)[3], arg2);
        }
    }
}
void func_150FEBC8(Game12BD10State *arg0, s32 arg1, s32 arg2) {
    s32 matrix;
    s32 source;
    s32 destination;

    matrix = arg0->field1D4 + (D_80088BA0 << 6);
    source = (s32) &D_800A2000;
    destination = arg2;
    func_15145EA4(&source, &destination, matrix, 1);
}
f32 func_150ADA68(void);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32,
                   u8, s32, s16, s32, s32);

void func_150FEC28(void *arg0, s32 arg1, void *arg2, void *arg3, void *arg4,
                   s32 arg5, s32 arg6) {
    f32 speed[2];
    s32 unused;
    s32 random[2];

    speed[1] = (func_150ADA68() * 1.001f) + 0.60400003f;
    speed[0] = (func_150ADA68() * 5.9f) + 14.1f;
    random[0] = func_150ADA20();
    random[1] = func_150ADA20();
    func_15102B38((s32)arg0, (u8)arg1, (s32)arg2, (s32)arg3, speed,
                  (random[0] & 3) + 6, 0xFF,
                  (func_150ADA68() * 270.0f) + 359.0f, (s32)arg4, 0xFF, 0,
                  -1, (u8)arg5, arg6);
}

/*
 * This unit's complete .data section, 0x80088BA0 plus end-of-object padding to 0x80088BB0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80088BA0 = 9;
