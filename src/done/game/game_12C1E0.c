#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_12C1E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

/* Four attachment points, then six trail points for each of two variants.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A2050 = { 9.574001f, -124.071396f, 91.0238f };
const Vec3f D_800A205C = { 9.679999f, -7.0199966f, 24.842f };
const Vec3f D_800A2068 = { 1.4242005f, -6.4357996f, 24.477999f };
const Vec3f D_800A2074 = { -14.875598f, -6.4357996f, 24.477999f };
const Vec3f D_800A2080[2][6] = {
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

f32 func_150ADA68(void);
s32 func_150FF288(void *);
void func_150FF2AC(void *, void *, void *, void *);
void func_150FF2D4(u8 *, void *, f32 *, void *, void *, f32 *, s32, s32,
                  s32, s32, s32, s32, f32 *, f32 *, s32);
void func_150FF474(void *, void *, u8, s32);
void func_151D4408(void *, void *, s32, void *, f32, s32, s32);
void func_151D5148(void *);
void *func_151C229C(f32 *, f32 *, s32, s32, u8, void *, f32, f32, f32, f32, f32, u8, f32 *, u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);

typedef struct Game12C1E0EmissionOwner {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0x6F];
    u8 flags74;
    u8 pad75[0x15F];
    u8 (*resource1D4)[0x40];
} Game12C1E0EmissionOwner;

void func_150FED30(f32 *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    f32 endpoint[3];
    f32 direction[3];
    f32 axis0[3];
    f32 axis1[3];
    f32 hit[3];
    f32 normal[3];
    f32 output0[3];
    f32 output1[3];
    f32 points[6][3];
    s32 value0;
    s32 value1;
    s32 lookup;
    u8 valid;
    s32 randomWord;
    s32 kind;
    s32 directionSign;
    f32 random1;
    f32 random0;

    lookup = func_150FF288(arg0);
    if (lookup != 0) {
        func_151D5148(arg0);
        func_150FF2AC(arg0, direction, axis0, axis1);
        if (((Game12C1E0EmissionOwner *)arg0)->resource1D4 != 0 &&
            (((Game12C1E0EmissionOwner *)arg0)->flags74 & 0xF) != 0xF) {
            valid = 1;
        } else {
            valid = 0;
        }
        func_150FF2D4(&valid, points, position, hit, normal, direction,
                     (s32)axis0, (s32)axis1, (s32)output0, (s32)output1,
                     (s32)&value0, (s32)&value1, endpoint, arg0, lookup);
        random0 = func_150ADA68();
        random1 = func_150ADA68();
        randomWord = func_150ADA20();
        if (D_800BE616 != 0) {
            kind = 0x35;
        } else {
            kind = 0x1A;
        }
        if (((Game12C1E0EmissionOwner *)arg0)->kind == 0x98) {
            directionSign = 1;
        } else {
            directionSign = -1;
        }
        func_151C229C(endpoint, direction, value0, value1, 1, 0,
                     300.0f, 0.0033333334f, random0 * 10.0f + 25.0f,
                     random1 * 200.0f + 600.0f, 50.0f,
                     ((u32)randomWord % 156U) + 0x64, arg0,
                     0x63, 1, 1, 1, 0, 1, 0, kind, 0.0f, 0xFF,
                     directionSign, 0, *(u8 *)((u8 *)&arg1 + 3), arg2);
        if (valid != 0) {
            func_151D3F14((Vec3f *)position, *(u8 *)((u8 *)&arg1 + 3), arg2);
            func_151D4408(hit, normal,
                (s32)((Game12C1E0EmissionOwner *)arg0)->resource1D4[*(u8 *)(lookup + 2)], arg0, 1.0f, *(u8 *)((u8 *)&arg1 + 3), arg2);
            func_150FF474(position, points, *(u8 *)((u8 *)&arg1 + 3), arg2);
        }
    }
}
extern s32 func_1503195C(void *arg0, s32 arg1, s32 arg2);
s32 func_1514654C(void *, s32, s32, void **, void **, s32);

void func_150FEFD0(struct127 *arg0, s16 arg1, Vec3f *arg2) {
    const Vec3f *sp34;
    Vec3f *sp30;
    s32 result;

    if (arg1 == -1) {
        arg2->x = arg0->x_position;
        arg2->y = arg0->y_position;
        arg2->z = arg0->z_position;
        return;
    }
    result = func_1503195C(arg0, arg1, 0);
    if (result == 0) {
        arg2->x = arg0->x_position;
        arg2->y = arg0->y_position;
        arg2->z = arg0->z_position;
        return;
    }
    sp34 = &D_800A2050;
    sp30 = arg2;
    func_1514654C(arg0, result, 0, (void **)&sp34, (void **)&sp30, 1);
}
s32 func_150FF288(void *);
void func_150FF2AC(void *, void *, void *, void *);
void func_150FF2D4(u8 *, void *, f32 *, void *, void *, f32 *, s32, s32,
                    s32, s32, s32, s32, f32 *, f32 *, s32);
void func_150FF474(void *, void *, u8, s32);
void func_151D4408(void *, void *, s32, void *, f32, s32, s32);
void func_151D5148(void *);
void func_150F7470(f32 *, f32 *, s32, s32, u8, s32, f32, f32, f32, void *, u8, u8, u8, u8, s32, s8, s32, u8, u8, s32);

void func_150FF084(struct127 *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    f32 endpoint[3];
    f32 direction[3];
    f32 axis0[3];
    f32 axis1[3];
    f32 hit[3];
    f32 normal[3];
    f32 output0[3];
    f32 output1[3];
    f32 points[6][3];
    s32 value0;
    s32 value1;
    s32 lookup;
    u8 valid;

    lookup = func_150FF288(arg0);
    if (lookup != 0) {
        func_151D5148(arg0);
        func_150FF2AC(arg0, direction, axis0, axis1);
        if (arg0->jointMatrices != NULL) {
            valid = 1;
        } else {
            valid = 0;
        }
        func_150FF2D4(&valid, points, position, hit, normal, direction,
                        (s32)axis0, (s32)axis1, (s32)output0, (s32)output1,
                        (s32)&value0, (s32)&value1, endpoint, (f32 *)arg0, lookup);
        func_150F7470(position, direction, value0, value1, value1 == 0 ? 0 : 1, 0,
                        54.000004f, 0.018518517f, 300.0f, arg0, 1, 1, 1, 0,
                        0x1A, 1, ((u32)func_150ADA20() % 5U) + 0x327, 0,
                        *(u8 *)((u8 *)&arg1 + 3), arg2);
        if (valid != 0) {
            func_151D3F14((Vec3f *)position, *(u8 *)((u8 *)&arg1 + 3), arg2);
            func_151D4408(hit, normal,
                            (s32)((f32 (*)[4][4])arg0->jointMatrices)[*(u8 *)(lookup + 2)],
                            arg0, 1.0f, *(u8 *)((u8 *)&arg1 + 3), arg2);
            func_150FF474(position, points, *(u8 *)((u8 *)&arg1 + 3), arg2);
        }
    }
}

s32 func_150FF288(void *arg0) {
    return func_1503195C(arg0, 0x82, 0);
}
void func_15145740(void *arg0, void *arg1, void *arg2, void *arg3, f32 arg4);

void func_150FF2AC(void *arg0, void *arg1, void *arg2, void *arg3) {
    func_15145740(arg0, arg1, arg2, arg3, 0.81100005f);
}
s32 func_150FF6E0(Vec3f *, void *, Vec3f *, Vec3f *, void *, void *, s32);
void func_151D5174(void *, void *, void *, s32, s32, s32, s32, s32, s32, void *);
f32 fabsf(f32);
f32 sqrtf(f32);
#pragma intrinsic(fabsf)
#pragma intrinsic(sqrtf)

void func_150FF2D4(u8 *arg0, void *arg1, f32 *arg2, void *arg3,
                    void *arg4, f32 *arg5, s32 arg6, s32 arg7, s32 arg8,
                    s32 arg9, s32 arg10, s32 arg11, f32 *arg12,
                    f32 *arg13, s32 arg14) {
    f32 directionX;
    f32 directionZ;

    if (*arg0 != 0) {
        *arg0 = func_150FF6E0(arg1, arg2, arg3, arg4, arg12, arg13, arg14);
    }
    if (*arg0 == 0) {
        f32 x;
        x = arg5[0];
        if (0.0001f < fabsf(x) || 0.0001f < fabsf(arg5[2])) {
            f32 z;
            f32 length;
            z = arg5[2];
            length = 1.0f / sqrtf((x * x) + (z * z));
            directionX = z * length;
            directionZ = -x * length;
        } else {
            directionX = 1.0f;
            directionZ = 0.0f;
        }
        arg2[0] = arg13[5] + (34.0f * directionZ);
        arg2[1] = arg13[6] + 49.0f;
        arg2[2] = arg13[7] + (34.0f * directionX);
        *(Vec3f *)arg12 = *(Vec3f *)arg2;
    }
    func_151D5174(arg13, arg2, arg5, arg6, arg7, arg8, arg9,
                   arg10, arg11, arg12);
}

typedef struct Game12C1E0Particle {
    u8 kind, mode;
    u16 resource;
    s16 duration;
    u8 pad6[2];
    s32 field8, fieldC;
    u8 red, green, blue, alpha;
    f32 size, magnitude;
    Vec3i position, direction;
    f32 zeroX, zeroY, zeroZ;
    u32 flags;
    u8 brightness, field45, field46, field47;
    s32 field48;
    u8 field4C;
    u8 tail[0xB];
} Game12C1E0Particle;

f32 func_150ADA68(void);
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void func_150FF474(void *arg0, void *arg1, u8 arg2, s32 arg3) {
    u8 index;
    Game12C1E0Particle packet;
    s32 variant;

    packet.kind = 0x5F;
    packet.mode = 5;
    packet.resource = 0x2203;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.alpha = 0xFF;
    packet.position = *(Vec3i *)arg0;
    packet.zeroX = 0.0f;
    packet.zeroY = 0.0f;
    packet.zeroZ = 0.0f;
    packet.flags = 0x40CC0009;
    packet.field45 = 0xFF;
    packet.field46 = 0;
    packet.field47 = 7;
    packet.field4C = 0xFF;
    packet.field48 = 0;
    packet.duration = (func_150ADA20() & 3) + 3;
    for (index = 0; index < 6; index++) {
        packet.size = func_150ADA68() * 11.1f + 5.0f;
        packet.magnitude = func_150ADA68() * 0.9990001f + 2.483f;
        packet.direction = ((Vec3i *)arg1)[index];
        packet.brightness = ((u32)func_150ADA20() % 156U) + 0x64;
        if (func_150ADA20() & 1) {
            variant = 2;
        } else {
            variant = 0;
        }
        func_1513D2F0(&packet, &D_800A4AA0, 0, 0, 0, 0x1B,
                      variant + 1, 0, 0, 0, arg2, arg3);
    }
}
s32 func_150FF6B4(struct127 *arg0, s32 arg1, s32 arg2) {
    if (arg0->id == 0x98) {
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

s32 func_150FF6E0(Vec3f *arg0, void *arg1, Vec3f *arg2, Vec3f *arg3,
                  void *arg4, void *arg5, s32 arg6) {
    u8 variant;
    const void *input[10];
    void *output[10];
    u8 index;

    variant = func_150ADA20() & 1;
    input[0] = &D_800A2050;
    input[1] = &D_800A2068;
    input[2] = &D_800A2074;
    input[3] = &D_800A205C;
    for (index = 0; index < 6; index++) {
        input[index + 4] = &D_800A2080[variant][index];
        output[index + 4] = &arg0[index];
    }
    output[0] = arg1;
    output[1] = arg2;
    output[2] = arg3;
    output[3] = arg4;
    if (func_1514654C(arg5, arg6, 0, (void **)input, output, 0xA) != 0) {
        arg3->x -= arg2->x;
        arg3->y -= arg2->y;
        arg3->z -= arg2->z;
    } else {
        return 0;
    }
    return 1;
}
