#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_40490.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

extern s32 D_800BE570;
extern u8 D_800BE574;
extern u8 D_800BE575;

typedef s32 (*Game40490SimpleCallback)(u8 *);

extern Game40490SimpleCallback D_80082EA0[];
extern Game40490SimpleCallback D_80082ECC[];
extern Game40490SimpleCallback D_80082F40[];

void func_15012FE0(void) {
    D_800BE570 = 0;
    D_800BE574 = 0;
    D_800BE575 = 0;
}
typedef void (*Game40490DispatchCallback)(u8 *, void *);
extern Game40490DispatchCallback D_80082E30[];
extern u32 D_800D3094;
extern u8 *D_800D3098;
extern f32 D_800DCD90;
extern void *D_800DCDC4;

void func_15013000(void) {
    D_800DCDC4 = 0;
    D_800DCD90 = 0.0f;
    {
        u32 i;
        s32 offset;

        for (i = 0, offset = 0; i < D_800D3094; i++, offset += 0x34) {
            u8 *base = D_800D3098;
            s32 index = *(u8 *)((s32)base + offset + 0x15);
            Game40490DispatchCallback callback = D_80082E30[(index >> 2) & 0xFF];

            if (callback != 0) {
                callback(offset + base, callback);
            }
        }
    }
}
typedef struct Game40490Marker {
    s16 position[3];
    s16 width;
    s16 height;
    u8 unk_0A[2];
    f32 yaw;
    f32 pitch;
    u8 unk_14[2];
    u8 flags;
    u8 unk_17;
    u32 color;
    s32 index;
    u32 settings;
    u8 unk_24[0x10];
} Game40490Marker;

typedef struct Game40490SceneDescriptor {
    u8 kind;
    u8 mode;
    s16 texture;
    s16 lifetime;
    u8 unk_06[2];
    s32 field08;
    s32 field0C;
    u8 color[4];
    f32 sizes[2];
    f32 position[3];
    f32 target[3];
    f32 scales[3];
    s32 flags;
    u8 channels[4];
    s32 region;
    u8 unk_4C[0xC];
} Game40490SceneDescriptor;

typedef struct Game40490SceneParameters {
    f32 values[9];
    s32 handles[8];
    s32 count;
    f32 scale;
    s16 angles[4];
    u8 colors[4];
    u8 mode;
} Game40490SceneParameters;

typedef struct Game40490SceneExtra {
    f32 values[4];
} Game40490SceneExtra;

typedef struct Game40490Anchor {
    u8 unk_00[0x10];
    s16 position[3];
} Game40490Anchor;

typedef struct Game40490ObjectExtra {
    f32 offset;
    f32 speed;
    Game40490Anchor *object;
    f32 position[3];
} Game40490ObjectExtra;

void *func_10022EC0(void *, const void *, u32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(f32 *, f32, f32, f32);
void func_1510F800(s32);
s32 func_1510FD20();
s32 func_151407D0(void *, u32, Game40490SceneDescriptor *, u8, u8, u8, u8, s8, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)
/*
 * This unit's .data section, 0x80082E30-0x80082F78 plus end-of-object padding to 0x80082F80:
 * the object-type dispatch table func_15013000 indexes by the type byte, the six-byte
 * initializer IDO emits for func_150130B4's local objectIds array (0x80082E98, so the table
 * is defined ahead of that function), and the sub-type callback tables of
 * func_1501370C, func_1501396C, func_15013C38 (six entries, bounds-checked),
 * func_15013FC4 and func_15015300 (two entries, bounds-checked).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
struct Game40490CallbackState;
struct Game40490Struct134;
s32 func_1501370C(u8 *);
s32 func_1501396C(u8 *);
s32 func_15014144(void *);
s32 func_150142EC(struct Game40490CallbackState *);
s32 func_150144B8(u8 *);
s32 func_1501474C(void *);
s32 func_15014B60(u8 *);
s32 func_15014F6C(struct Game40490Struct134 *);
s32 func_150130B4(Game40490Marker *arg0);
Game40490DispatchCallback D_80082E30[] = {
    NULL, NULL, NULL, (Game40490DispatchCallback)func_1501396C, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, (Game40490DispatchCallback)func_1501370C, NULL, NULL, NULL, NULL,
    (Game40490DispatchCallback)func_150130B4, (Game40490DispatchCallback)func_15014144,
    (Game40490DispatchCallback)func_150142EC, (Game40490DispatchCallback)func_150144B8,
    (Game40490DispatchCallback)func_1501474C, (Game40490DispatchCallback)func_15014B60,
    (Game40490DispatchCallback)func_15014F6C, NULL, NULL,
};
s32 func_150130B4(Game40490Marker *arg0) {
    Game40490SceneParameters parameters;
    Game40490SceneDescriptor descriptor;
    s32 index;
    s32 type;
    u8 hasRegion;
    static const s32 kinds[5] = { 3, 0x15, 0x68, 0x69, 0x7E };
    static const s32 textures[5] = { 0x3400, 0x3400, 0x2200, 0x3400, 0x3400 };
    static const s32 regionModes[8] = { 2, 3, 4, 5, 6, 7, 8, 9 };

    arg0->flags |= 4;
    hasRegion = (arg0->settings >> 24) & 0xFF;
    index = arg0->index;
    {
        f32 matrix[4][4];

        descriptor.position[0] = arg0->position[0];
        descriptor.position[1] = arg0->position[1];
        descriptor.position[2] = arg0->position[2];
        func_150A8050((f32 *)matrix, arg0->yaw, arg0->pitch, 0.0f);
        func_150A7960(matrix, 0.0f, 0.0f, -500.0f,
                      &descriptor.target[0], &descriptor.target[1], &descriptor.target[2]);
        descriptor.target[0] += descriptor.position[0];
        descriptor.target[1] += descriptor.position[1];
        descriptor.target[2] += descriptor.position[2];
    }
    parameters.values[1] = arg0->width;
    parameters.values[0] = parameters.values[1];
    parameters.values[3] = arg0->height;
    parameters.values[2] = parameters.values[3];
    parameters.values[6] = ((arg0->settings >> 8) & 0xFF) * 0.003921569f;
    parameters.values[7] = (arg0->settings & 0xFF) * 0.003921569f;
    type = (arg0->color >> 24) & 0xFF;
    descriptor.kind = kinds[type];
    descriptor.texture = textures[type] + 3;
    descriptor.lifetime = 0x12C;
    descriptor.field08 = 0;
    descriptor.field0C = 0;
    descriptor.color[0] = arg0->color & 0xFF;
    descriptor.color[1] = (arg0->color >> 8) & 0xFF;
    descriptor.color[2] = (arg0->color >> 16) & 0xFF;
    descriptor.color[3] = 0xFF;
    descriptor.sizes[0] = 0.0f;
    descriptor.sizes[1] = 0.0f;
    descriptor.scales[0] = 1.0f;
    descriptor.scales[1] = 1.0f;
    descriptor.scales[2] = 1.0f;
    descriptor.channels[1] = 0xFF;
    descriptor.channels[0] = 0xFF;
    descriptor.channels[2] = 0;
    descriptor.channels[3] = 6;
    descriptor.mode = 3;
    parameters.colors[0] = 0;
    parameters.colors[1] = 0;
    parameters.colors[2] = 0;
    parameters.colors[3] = 0;
    parameters.scale = 1.0f;
    parameters.values[4] = 0.41f;
    parameters.values[5] = 0.2f;
    parameters.values[8] = 0.000001f;
    if (hasRegion != 0) {
        func_1510F800(0);
        descriptor.region = func_1510FD20((s32)descriptor.position[0], (s32)descriptor.position[2]);
    } else {
        descriptor.region = 0;
        // RULE-EXCEPTION: dead store, the reference performs it (sb zero,211(sp) at +0x2AC); without it the score is 390
        hasRegion = 0;
    }
    parameters.mode = 0;
    descriptor.flags = (((arg0->settings >> 16) & 0xFF) ? 0x10 : 0) | ((hasRegion ? 0x1000000 : 0) | 0x2006) | 0x40000 | 0x80000 | 0x10000 | 0x400000;
    switch (index) {
    case 8: {
        Game40490SceneExtra extra;
        s32 result;

        extra.values[0] = 0.975f;
        extra.values[1] = 0.325f;
        extra.values[2] = 0.0f;
        extra.values[3] = 0.0596f;
        result = func_151407D0(&parameters, 0x70, &descriptor, 0, 0x29, 0, 0, -1, 0xFF, 1);
        if (result != 0) {
            func_10022EC0((void *)(result + 0x170), &extra, 0x10);
        }
        break;
    }
    case 1:
    case 2:
    case 3:
    case 4: {
        // RULE-EXCEPTION: frame, the reference reserves a home that no instruction touches for this call result and the
        // one in cases 9-12; without both locals the frame is 0x188 not 0x190 (score 678), with one of them 43
        s32 result;

        parameters.mode = regionModes[index - 1];
        result = func_151407D0(&parameters, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    case 9:
    case 10:
    case 11:
    case 12: {
        // RULE-EXCEPTION: frame, see the call result in cases 1-4
        s32 result;

        parameters.mode = regionModes[index - 5];
        result = func_151407D0(&parameters, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    case 5:
    case 6:
    case 7: {
        const s32 modes[3] = { 0xC, 0xD, 0xE };

        parameters.mode = modes[index - 5];
        func_151407D0(&parameters, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18: {
        s32 result;
        Game40490ObjectExtra extra;
        u8 objectIds[6] = { 2, 3, 4, 5, 6, 7 };

        extra.object = func_151149AC(objectIds[index - 13]);
        if (extra.object == NULL) {
            return 1;
        }
        extra.offset = -80.0f;
        extra.speed = fabsf(-0.0125f);
        extra.position[0] = extra.object->position[0];
        extra.position[1] = extra.object->position[1];
        extra.position[2] = extra.object->position[2];
        parameters.mode = 0;
        result = func_151407D0(&parameters, 0x78, &descriptor, 0x25, 0, 0, 0, -1, 0xFF, 1);
        if (result != 0) {
            func_10022EC0((void *)(result + 0x170), &extra, 0x18);
        }
        break;
    }
    case 19:
        parameters.mode = 0x11;
        descriptor.flags &= ~2;
        func_151407D0(&parameters, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    default:
        func_151407D0(&parameters, 0x60, &descriptor, 0, 0, 0, 0, -1, 0xFF, 1);
        break;
    }
    return 1;
}
s32 func_1501370C(u8 *arg0) {
    Game40490SimpleCallback callback;
    s32 index;

    index = arg0[0x17];
    callback = D_80082EA0[index];
    if (callback != 0) {
        callback(arg0);
    }
    return 1;
}
s32 func_1501374C(u8 *arg0) {
    arg0[0x16] |= 4;
    func_1515D088(arg0);
    return 1;
}
void *func_10022EC0(void *, const void *, u32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(f32 *, f32, f32, f32);
extern u8 D_1000EF40[];
extern f32 D_80096640;
extern f32 D_80096644;

typedef struct Game40490BeamPacket {
    f32 position[3];
    f32 direction[3];
    f32 height;
    f32 width;
    f32 rotation[2];
    f32 zero;
    f32 field2C;
    f32 field30;
} Game40490BeamPacket;

s32 func_15013778(u8 *arg0) {
    s32 result;
    Game40490BeamPacket packet;
    f32 matrix[4][4];

    if (*(s16 *)(arg0 + 8) != 0) {
        f32 inverse;
        s16 height;

        packet.height = 2.0f * (f32)*(s16 *)(arg0 + 8);
        inverse = 1.0f / packet.height;
        packet.width = (f32)*(s16 *)(arg0 + 6);
        packet.rotation[0] = *(f32 *)(arg0 + 0xC);
        packet.rotation[1] = *(f32 *)(arg0 + 0x10);
        packet.zero = 0.0f;
        packet.field2C = D_80096640;
        packet.field30 = D_80096644;
        packet.position[0] = (f32)*(s16 *)(arg0 + 0);
        packet.position[1] = (f32)*(s16 *)(arg0 + 2);
        packet.position[2] = (f32)*(s16 *)(arg0 + 4);
        func_150A8050((f32 *)matrix, *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), 0.0f);
        func_150A7960(matrix, 0.0f, packet.height, 0.0f,
                      &packet.direction[0], &packet.direction[1], &packet.direction[2]);
        packet.direction[0] *= inverse;
        packet.direction[1] *= inverse;
        packet.direction[2] *= inverse;
        result = (s32)func_15149130(0x12C, -1, 0x19, -1, 0, 0x17, 0x34, 0xFF, 0);
        if (result != 0) {
            func_10022EC0((void *)(result + 0x28), &packet, 0x34);
        }
        height = *(s16 *)(arg0 + 8);
        func_1000FA64(0x67C, *(s16 *)(arg0 + 0),
                      (s16)(*(s16 *)(arg0 + 2) + height), *(s16 *)(arg0 + 4),
                      0x2EE0, height * 2, height / 2, D_1000EF40, 0, 0, 8, 0);
    }
    return 1;
}
s32 func_1501396C(u8 *arg0) {
    Game40490SimpleCallback callback;
    s32 index;

    index = arg0[0x17];
    callback = D_80082ECC[index];
    if (callback != 0) {
        callback(arg0);
    }
    return 1;
}
typedef struct Game40490EmitterTemplate {
    f32 scale;
    f32 values4[4];
    s16 angles[2];
    f32 values18[2];
    f32 values20[4];
    u8 color[3];
    u8 hasSound;
    u8 hasRegion;
    u8 pad35[3];
} Game40490EmitterTemplate;

typedef struct Game40490EmitterPacket {
    u8 *object;
    f32 radiusSq;
    f32 scale;
    f32 zeroC;
    f32 range;
    f32 values14[4];
    s16 angles[2];
    f32 values28[2];
    f32 values30[4];
    u8 color[3];
    u8 pad43;
    s16 sound;
    u8 pad46[2];
    f32 constant48;
    u8 pad4C[0x14];
    s32 zero60;
    s8 zero64;
    s8 zero65;
    u8 pad66[2];
    s32 zero68;
    s32 region;
} Game40490EmitterPacket;

extern Game40490EmitterTemplate D_80095FA0[];
extern f32 D_80096648;
extern f32 D_8009664C;
void func_1510F800(s32);
s32 func_1510FD20();

s32 func_150139AC(u8 *arg0) {
    Game40490EmitterPacket packet;
    Game40490EmitterTemplate *template;
    s32 index;

    index = *(s32 *)(arg0 + 0x18);
    arg0[0x16] |= 4;
    packet.object = arg0;
    packet.zeroC = 0.0f;
    switch (arg0[0x15] & 3) {
    default:
        packet.radiusSq = 1.0f;
        packet.range = 1000.0f;
        break;
    case 2:
        packet.radiusSq = (f32)(*(s16 *)(arg0 + 0xA) * *(s16 *)(arg0 + 6)) * 4.0f;
        packet.range = (f32)(*(s16 *)(arg0 + 8) + *(s16 *)(arg0 + 2));
        break;
    case 0:
    case 1:
        packet.radiusSq = (f32)(*(s16 *)(arg0 + 6) * *(s16 *)(arg0 + 6)) * D_80096648;
        packet.range = (f32)(*(s16 *)(arg0 + 8) + *(s16 *)(arg0 + 2));
        break;
    }
    template = &D_80095FA0[index];
    packet.values14[0] = template->values4[0];
    packet.values14[1] = template->values4[1];
    packet.values14[2] = template->values4[2];
    packet.values14[3] = template->values4[3];
    packet.values28[0] = template->values18[0];
    packet.values28[1] = template->values18[1];
    packet.zero60 = 0;
    packet.zero64 = 0;
    packet.zero65 = 0;
    packet.zero68 = 0;
    packet.angles[0] = template->angles[0];
    packet.angles[1] = template->angles[1];
    packet.values30[0] = template->values20[0];
    packet.values30[1] = template->values20[1];
    packet.values30[2] = template->values20[2];
    packet.values30[3] = template->values20[3];
    packet.scale = template->scale;
    packet.color[0] = template->color[0];
    packet.color[1] = template->color[1];
    packet.color[2] = template->color[2];
    packet.constant48 = D_8009664C;
    if (template->hasRegion != 0) {
        func_1510F800(0);
        packet.region = func_1510FD20(*(s16 *)(arg0 + 0), *(s16 *)(arg0 + 4));
    } else {
        packet.region = 0;
    }
    if (template->hasSound != 0) {
        packet.sound = func_1000FA64(0x4D, *(s16 *)(arg0 + 0), *(s16 *)(arg0 + 2), *(s16 *)(arg0 + 4),
                                     0x5DC0, 0x3E8, 0x12C, NULL, 0, 0, 0, 0);
    } else {
        packet.sound = 0;
    }
    template = func_151491F4(0x12C, -1, 6, 0, 0xA, 0x70, 0xFF, 0);
    if (template != NULL) {
        func_10022EC0((u8 *)template + 0x28, &packet, 0x70);
    }
    return 1;
}
typedef struct Game40490CallbackState {
    s16 x;
    s16 unk_02;
    s16 z;
    u8 unk_06[0x10];
    u8 flags;
    u8 pad17;
    s32 callback_index;
    u32 callback_value;
} Game40490CallbackState;

typedef void (*Game40490Callback)(Game40490CallbackState *, f32);

extern Game40490Callback D_80082F28[];
extern f32 D_80096650;
extern s32 D_800BE9F0;
extern u8 D_800C35E8;
extern u8 D_800C35EA;
extern u8 *D_800D2E4C;

s32 func_15013C38(Game40490CallbackState *state) {
    Game40490Callback callback;
    f32 callback_value;
    s32 index;

    index = state->callback_index;
    state->flags |= 4;
    if ((D_800D2E4C[0x11] & 4) && (D_800BE9F0 == 0x13)) {
        return 1;
    }
    if ((D_800C35EA == 1) &&
        ((D_800C35E8 == 0xF) || (D_800C35E8 == 0x10) || (D_800C35E8 == 0x11))) {
        return 1;
    }
    if (index >= 6) {
        return 1;
    }
    callback = D_80082F28[index];
    if (callback != 0) {
        callback_value = D_80096650 * (f32)state->callback_value;
        callback(state, callback_value);
    }
    return 1;
}
typedef struct Game40490DispatchState {
    s16 value_x;
    s16 value_y;
    s16 value_z;
    u8 pad6[0xA];
    s32 callback_arg;
    u8 pad14[2];
    u8 flags;
    u8 pad17;
    s32 callback_result;
    u8 pad1C[3];
    u8 callback_index;
} Game40490DispatchState;

extern s32 func_151BE850(f32 *arg0, s32 arg1, s32 arg2, u8 arg3, u8 arg4, s32 arg5, s32 arg6);

s32 func_15013D38(Game40490DispatchState *arg0) {
    f32 position[3];
    s32 temp_v0;

    arg0->flags |= 4;
    position[0] = (f32)arg0->value_x;
    position[1] = (f32)arg0->value_y;
    position[2] = (f32)arg0->value_z;
    temp_v0 = arg0->callback_result;
    func_151BE850(&position[0], arg0->callback_arg, (temp_v0 != 0 ? temp_v0 : 1) & 0xFF, arg0->callback_index, 1, 0xFF, 1);
    return 1;
}
void *func_15149550(f32 *, u8, u8, s32, u8, s32);
extern f32 D_80096654;
extern f32 D_80096658;
extern f32 D_8009665C;
extern f32 D_80096660;
extern f32 D_80096664;
extern f32 D_80096668;
extern f32 D_8009666C;
extern f32 D_80096670;
extern f32 D_80096674;
extern f32 D_80096678;

s32 func_15013DE8(u8 *arg0) {
    struct {
        f32 position[3];
        f32 offsets[5];
        s16 first;
        s16 second;
        s16 angle;
        u8 bytes56[4];
        s16 short5A;
        u8 bytes5C[4];
        s32 field60;
        u8 field64;
        u8 pad65[3];
        f32 zero;
        f32 value6C;
        f32 value70;
        f32 value74;
    } packet;
    f32 scaledX;
    f32 scaledY;
    s32 mode;

    arg0[0x16] |= 4;
    scaledX = (f32)*(s16 *)(arg0 + 6) * D_80096654;
    scaledY = (f32)*(s16 *)(arg0 + 8) * D_80096658;
    packet.first = 0x6231; packet.second = 0x1A4D;
    packet.bytes56[0] = 0;
    packet.bytes56[1] = 0;
    packet.bytes56[2] = 0;
    packet.bytes56[3] = 0xFF;
    packet.short5A = 0;
    packet.bytes5C[1] = 0xFF;
    packet.field60 = 0;
    packet.bytes5C[2] = 0;
    packet.bytes5C[3] = 0;
    packet.field64 = 0;
    packet.value6C = D_8009665C;
    packet.position[0] = (f32)*(s16 *)(arg0 + 0);
    packet.position[1] = (f32)*(s16 *)(arg0 + 2);
    packet.position[2] = (f32)*(s16 *)(arg0 + 4);
    packet.angle = 300;
    packet.zero = 0.0f;
    packet.value70 = D_80096660;
    packet.value74 = D_80096664;
    packet.bytes5C[0] = (func_150ADA20() % 56U) + 200;
    packet.offsets[0] = D_80096668 * scaledX; packet.offsets[2] = D_8009666C * scaledX;
    packet.offsets[1] = D_80096670 * scaledY; packet.offsets[3] = D_80096674 * scaledY; packet.offsets[4] = D_80096678 * scaledY;
    mode = *(s32 *)(arg0 + 0x18) ? 2 : 1;
    func_15149550(packet.position, 10, 1, mode & 0xFF, 0xFF, 1);
    return 1;
}
s32 func_151CD2C0(s32 arg0, u8 arg1, s32 arg2);

s32 func_15013F9C(s32 arg0) {
    func_151CD2C0(arg0, 0xFF, 1);
    return 1;
}
s32 func_15013FC4(u8 *arg0) {
    Game40490SimpleCallback callback;
    s32 index;

    index = arg0[0x1B];
    callback = D_80082F40[index];
    if (callback != 0) {
        callback(arg0);
    }
    return 1;
}
extern void *D_800E0900[];

s32 func_15014004(void *arg0) {
    s32 index;

    index = *(s32 *)((u8 *)arg0 + 0x1C);
    if (index < 0) {
        return 1;
    }
    if (index >= 6) {
        return 1;
    }
    D_800E0900[index] = arg0;
    return 1;
}
extern void *D_800D9A20;
extern void *D_800D9A24;

s32 func_15014040(void *arg0) {
    s32 temp_v0;

    temp_v0 = *(s32 *)((u8 *)arg0 + 0x18);
    *(u8 *)((u8 *)arg0 + 0x16) = (u8) (*(u8 *)((u8 *)arg0 + 0x16) | 4);
    if (temp_v0 == 0) {
        D_800D9A20 = arg0;
    } else if (temp_v0 == 1) {
        D_800D9A24 = arg0;
    }
    return 1;
}
extern s8 D_800D987C;

s32 func_1501407C(s32 arg0) {
    D_800D987C = 0;
    return 1;
}
f32 func_15144598();
extern void func_1510F800(s32 arg0);
void *func_10022EC0(void *, const void *, u32);

typedef struct Game4049014094Packet {
    void *owner;
    f32 value;
    f32 zero;
    s32 region;
    u8 unk_10[0x1C];
    s8 flag;
    u8 unk_2D[7];
} Game4049014094Packet;

s32 func_15014094(Game40490CallbackState *arg0) {
    Game4049014094Packet packet;
    u8 *temp_v0;

    arg0->flags |= 4;
    packet.owner = arg0;
    packet.value = func_15144598(arg0);
    packet.zero = 0.0f;
    func_1510F800(0);
    packet.region = func_1510FD20(arg0->x, arg0->z);
    packet.flag = 0;
    temp_v0 = func_15149130(0x12C, -1, 0x21, -1, 0, 0, 0x34, 0xFF, 1);
    if (temp_v0 != NULL) {
        func_10022EC0(temp_v0 + 0x28, &packet, 0x34);
    }
    // RULE-EXCEPTION: falling off the end, the reference never sets $v0 on the path from beqz $v0 at 0x1501411C to jr $ra; the visible trace is the s32 return copy or $v1,$v0 at 0x15014120 (register-level, tier B), and sibling callbacks return s32; the void form scores 205
}
void func_151A9390(s32, u8, void *, s32, f32, f32, s16, u8, s32);
extern f32 D_8009667C;

s32 func_15014144(void *arg0) {
    s32 flags;
    s32 bit0;
    s32 bit1;
    s32 bit2;
    s32 bit3;
    s32 bit4;

    flags = *(s32 *)((u8 *)arg0 + 0x18);
    bit3 = (flags & 8) ? 8 : 0;
    bit2 = (flags & 4) ? 4 : 0;
    bit1 = (flags & 2) ? 0 : 2;
    bit0 = (flags & 1) ? 1 : 0;
    bit4 = (flags & 0x10) ? 0x10 : 0;
    func_151A9390((bit4 | bit0 | bit1 | bit2 | bit3) & 0xFF,
                  *(u8 *)((u8 *)arg0 + 0x1F), arg0, 0,
                  D_8009667C, 100.0f, -1, 0xFF, 1);
    return 1;
}
typedef struct Game4049014210Packet {
    f32 value;
    void *owner;
    u8 active;
    u8 pad9[3];
} Game4049014210Packet;

s32 func_15014220(void *arg0) {
    Game4049014210Packet packet;
    u8 *temp_v0;

    *(u8 *)((u8 *)arg0 + 0x16) = (u8)(*(u8 *)((u8 *)arg0 + 0x16) | 4);
    packet.active = 1;
    packet.owner = arg0;
    packet.value = 0.0f;
    temp_v0 = func_15149130(0x12C, -1, 0x26, -1, 0, 0x24, 0xC, 0xFF, 0);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0x28), &packet, 0xC);
    }
    return 1;
}
extern void *D_800D9AA0[];

s32 func_150142AC(void *arg0) {
    s32 temp_v1;

    temp_v1 = *(u8 *)((u8 *)arg0 + 0x1B);
    *(u8 *)((u8 *)arg0 + 0x16) |= 4;
    if ((temp_v1 < 0) || (temp_v1 >= 3)) {
        return 1;
    }
    D_800D9AA0[temp_v1] = arg0;
    return 1;
}
typedef struct Game40490ScaledPacket {
    void *owner;
    f32 scaledX;
    f32 scaledY;
    f32 x;
    f32 y;
    f32 zero;
} Game40490ScaledPacket;

extern s32 D_80082FA0;
extern f32 D_80096680;
extern f32 D_80096684;

s32 func_150142EC(Game40490CallbackState *arg0) {
    Game40490ScaledPacket packet;
    f32 factor;
    f32 low0;
    f32 high0;
    f32 low1;
    f32 high1;
    u32 first;

    arg0->flags |= 4;
    if (D_80082FA0 >= 2) {
        return 1;
    }
    if ((D_800D2E4C[0x11] & 4) && (D_800BE9F0 == 0x13)) {
        return 1;
    }
    low0 = (f32)(arg0->callback_value & 0xFFFF) * D_80096680;
    high0 = (f32)((arg0->callback_value >> 16) & 0xFFFF) * D_80096680;
    first = *(u32 *)((u8 *)arg0 + 0x20);
    low1 = (f32)(first & 0xFFFF) * D_80096680;
    high1 = (f32)((first >> 16) & 0xFFFF) * D_80096680;
    factor = func_1514462C(arg0);
    packet.owner = arg0;
    packet.scaledX = low0 * factor * D_80096684;
    packet.scaledY = high0 * factor * D_80096684;
    packet.x = low1;
    packet.y = high1;
    packet.zero = 0.0f;
    first = (u32)func_15149130(0x12C, -1, 0x29, -1, 0, 0, 0x18, 0xFF, 0);
    if (first != 0) {
        func_10022EC0((void *)(first + 0x28), &packet, 0x18);
    }
    return 1;
}
typedef struct Game40490144B8Packet {
    void *owner;
    s32 choice;
    s32 low;
    s32 range;
    s16 countX, countY;
    f32 sizeX, sizeY;
    f32 angleX, angleY;
    f32 arc, factor;
    f32 steps, inverse, height;
} Game40490144B8Packet;

f32 func_150484A0(f32, f32);
void func_15145974(void *, f32 *, f32 *);

s32 func_150144B8(u8 *arg0) {
    Game40490144B8Packet packet;
    register u32 value;
    struct { f32 direction[3]; f32 matrix[16]; } scratch;

    arg0[0x16] |= 4;
    if (D_80082FA0 >= 2) {
        return 1;
    }
    func_150A8050(scratch.matrix, *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), 0.0f);
    func_150A7960(scratch.matrix, 0.0f, 100.0f, 0.0f, &scratch.direction[0], &scratch.direction[1], &scratch.direction[2]);
    func_15145974(scratch.direction, &packet.angleX, &packet.angleY);
    packet.angleX *= 0.017453292f;
    packet.angleY *= 0.017453292f;
    packet.low = *(u32 *)(arg0 + 0x18) & 0xFFU;
    packet.range = (*(u32 *)(arg0 + 0x18) >> 8) & 0xFFU;
    value = func_150ADA20();
    packet.owner = arg0;
    packet.choice = value % (u32)(packet.range + 1) + packet.low;
    packet.countX = (*(u32 *)(arg0 + 0x18) >> 16) & 0xFFU;
    packet.countY = (*(u32 *)(arg0 + 0x18) >> 24) & 0xFFU;
    packet.sizeX = (f32)(*(u32 *)(arg0 + 0x1C) & 0xFFU) * 0.015625f;
    packet.sizeY = (f32)((*(u32 *)(arg0 + 0x1C) >> 8) & 0xFFU) * 0.015625f;
    packet.steps = (f32)((*(u32 *)(arg0 + 0x1C) >> 24) & 0xFFU);
    packet.inverse = 1.0f / packet.steps;
    packet.height = (f32)*(s16 *)(arg0 + 8) * packet.inverse;
    packet.arc = func_150484A0((f32)*(s16 *)(arg0 + 6), (f32)*(s16 *)(arg0 + 8));
    packet.factor = (f32)((*(u32 *)(arg0 + 0x1C) >> 16) & 0xFFU) * 0.00390625f * 0.7853982f;
    value = (u32)func_15149130(0x12C, -1, 0x2A, -1, 0, 0, 0x38, 0xFF, 0);
    if (value != 0) {
        func_10022EC0((void *)((u32)value + 0x28U), &packet, 0x38);
    }
    return 1;
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);

typedef struct Game40490PlanePoint {
    f32 x;
    f32 z;
} Game40490PlanePoint;

typedef struct Game40490PlanePacket {
    Game40490PlanePoint start;
    Game40490PlanePoint end;
    f32 edge[4];
    f32 top;
    f32 bottom;
    f32 scaleX;
    f32 scaleZ;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    s8 bytes[4];
} Game40490PlanePacket;

s32 func_1501474C(void *arg) {
    Game40490PlanePacket packet;
    void *result;
    Game40490PlanePoint corners[4];
    f32 s;
    f32 c;
    f32 z;
    u8 *arg0;
    f32 x;

    arg0 = arg;
    arg0[0x16] |= 4;
    x = *(s16 *)arg0;
    z = *(s16 *)(arg0 + 4);
    s = func_15047D60(*(f32 *)(arg0 + 0x10) * 0.017453292f);
    c = func_15047C00(*(f32 *)(arg0 + 0x10) * 0.017453292f);
    corners[0].x = *(s16 *)(arg0 + 0xA) * s + (*(s16 *)(arg0 + 6) * c + x);
    corners[0].z = *(s16 *)(arg0 + 0xA) * c + z - *(s16 *)(arg0 + 6) * s;
    corners[1].x = -*(s16 *)(arg0 + 0xA) * s + (*(s16 *)(arg0 + 6) * c + x);
    corners[1].z = -*(s16 *)(arg0 + 0xA) * c + z - *(s16 *)(arg0 + 6) * s;
    corners[2].x = -*(s16 *)(arg0 + 0xA) * s + (-*(s16 *)(arg0 + 6) * c + x);
    corners[2].z = -*(s16 *)(arg0 + 0xA) * c + z - -*(s16 *)(arg0 + 6) * s;
    corners[3].x = *(s16 *)(arg0 + 0xA) * s + (-*(s16 *)(arg0 + 6) * c + x);
    corners[3].z = *(s16 *)(arg0 + 0xA) * c + z - -*(s16 *)(arg0 + 6) * s;
    packet.start = corners[1];
    packet.end = corners[2];
    packet.edge[0] = corners[0].x - corners[1].x;
    packet.edge[1] = corners[0].z - corners[1].z;
    packet.edge[2] = corners[3].x - corners[2].x;
    packet.edge[3] = corners[3].z - corners[2].z;
    packet.top = *(s16 *)(arg0 + 8) + *(s16 *)(arg0 + 2);
    packet.bottom = *(s16 *)(arg0 + 2);
    packet.scaleX = (f32)(*(u32 *)(arg0 + 0x1C) & 0xFF) * 0.00390625f * 0.5f;
    packet.scaleZ = (f32)((*(u32 *)(arg0 + 0x1C) >> 8) & 0xFF) * 0.00390625f * 0.5f;
    packet.unk30 = 0.0f;
    packet.unk34 = (f32)((*(u32 *)(arg0 + 0x1C) >> 16) & 0xFF) * 0.00390625f * 250.0f;
    packet.unk38 = (f32)((*(u32 *)(arg0 + 0x1C) >> 24) & 0xFF) * 0.00390625f * 250.0f;
    packet.bytes[0] = *(u32 *)(arg0 + 0x18) & 0xFF;
    packet.bytes[1] = (*(u32 *)(arg0 + 0x18) >> 8) & 0xFF;
    packet.bytes[2] = (*(u32 *)(arg0 + 0x18) >> 16) & 0xFF;
    packet.bytes[3] = (*(u32 *)(arg0 + 0x18) >> 24) & 0xFF;
    result = func_15149130(0x12C, -1, 0x2C, -1, 0, 0, 0x40, 0xFF, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x40);
    }
    return 1;
}
u32 func_10024770(void);
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 D_800A0938[][3];

typedef struct Game40490LightDescriptor {
    s8 kind;
    s8 mode;
    s16 lifetime;
    u8 field4;
} Game40490LightDescriptor;

typedef struct Game4049014B60Packet {
    f32 position[3];
    f32 angle[3];
    f32 scale[3];
    void *lights[6];
    f32 rate;
    void *owner;
    s8 active;
} Game4049014B60Packet;

s32 func_15014B60(u8 *arg0) {
    Game4049014B60Packet packet;
    void *result;
    s32 i;
    s32 lightPosition[3];

    arg0[0x16] |= 4;
    packet.active = 1;
    packet.owner = arg0;
    packet.position[0] = *(s16 *)(arg0 + 0);
    packet.position[1] = *(s16 *)(arg0 + 2);
    packet.position[2] = *(s16 *)(arg0 + 4);
    packet.angle[0] = (f32)((func_10024770() * func_150ADA20()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.angle[1] = (f32)((func_10024770() * func_150ADA20()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.angle[2] = (f32)((func_10024770() * func_150ADA20()) & 0xFFFF) * 0.000015259022f * 360.0f;
    packet.scale[0] = (f32)(*(u32 *)(arg0 + 0x18) & 0xFFFF) * 0.15258789f * 0.001f;
    packet.scale[1] = (f32)((*(u32 *)(arg0 + 0x18) >> 16) & 0xFFFF) * 0.15258789f * 0.001f;
    packet.scale[2] = (f32)(*(u32 *)(arg0 + 0x1C) & 0xFFFF) * 0.15258789f * 0.001f;
    packet.rate = (f32)((*(u32 *)(arg0 + 0x1C) >> 16) & 0xFFFF) * 0.45776367f * 0.000001f;
    lightPosition[0] = *(s16 *)(arg0 + 0);
    lightPosition[1] = *(s16 *)(arg0 + 2);
    lightPosition[2] = *(s16 *)(arg0 + 4);
    for (i = 0; i < 6; i++) {
        Game40490LightDescriptor light;

        light.kind = 2;
        light.mode = -1;
        light.lifetime = 0x12C;
        light.field4 = 0;
        packet.lights[i] = (void *)func_151602C0((u8 *)&light, lightPosition, 5,
                                                 (D_800BE9F0 == 0x40) ? 0xFF : D_800A0938[i][0],
                                                 (D_800BE9F0 == 0x40) ? 0 : D_800A0938[i][1],
                                                 (D_800BE9F0 == 0x40) ? 0 : D_800A0938[i][2], 0xFF, 0, 0, 0xFF, 0);
    }
    result = func_15149130(0x12C, -1, 0x2E, -1, 0, 0x29, 0x48, 0xFF, 0);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x28, &packet, 0x48);
    } else {
        for (i = 0; i < 6; i++) {
            if (packet.lights[i] != NULL) {
                func_1516972C(packet.lights[i]);
            }
        }
    }
    return 1;
}
typedef struct {
    void *object;
    s32 rangeStart;
    s32 rangeSize;
    s32 value;
    f32 matrix[12];
    f32 position[3];
    u8 pad4C[4];
    s8 enabled;
    s8 type;
    u8 pad52[2];
} Game40490ParticlePacket;

void func_150A8050(f32 *, f32, f32, f32);

typedef struct struct260 { u8 bytes[0x24]; } struct260;

typedef struct Game40490Struct134 {
    s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; u16 unkA; s32 unkC; s32 unk10; u16 unk14; u8 unk16; u8 unk17; s32 unk18; s32 unk1C; s32 unk20; s32 unk24;
} struct134;

s32 func_15014F6C(struct134 *arg0) {
    typedef struct {
        struct134 *unk0;
        s32 unk4;
        s32 unk8;
        s32 unkC;
        f32 mtx[4][4];
        u8 unk50;
        u8 unk51;
        u8 pad52[2];
    } Pack;
    Pack p;
    struct260 *v0;
    s32 v;

    arg0->unk16 |= 4;
    p.unk51 = arg0->unk20;
    v = 0;
    if (arg0->unk1C & 1) {
        v = 1;
    } else {
        v = 0;
    }
    p.unk50 = v;
    p.unk0 = arg0;
    p.unk4 = arg0->unk18 & 0xFFFF;
    p.unk8 = ((u32) arg0->unk18 >> 16) & 0xFFFF;
    p.unkC = (func_150ADA20() % (u32) (p.unk8 + 1)) + p.unk4;
    func_150A8050((f32 *)p.mtx, *(f32 *) &arg0->unkC, *(f32 *) &arg0->unk10, 0.0f);
    p.mtx[3][0] = (f32) arg0->unk0;
    p.mtx[3][1] = (f32) (s16) arg0->unk2;
    p.mtx[3][2] = (f32) arg0->unk4;
    v0 = func_15149130(0x12C, -1, 0x31, -1, 0, 0x2A, 0x54, 0xFF, 0);
    if (v0 != 0) {
        func_10022EC0((u8 *) v0 + 0x28, &p, 0x54);
    }
    return 1;
}
void func_1515F25C();

s32 func_150150A4(s32 arg0) {
    void *temp_v0;

    temp_v0 = func_1515F1B0(arg0);
    if (temp_v0 == 0) {
        return 1;
    }
    func_1515F25C(&D_800DCDC4, temp_v0);
    *&D_800DCD90 += *(f32 *)((u8 *)temp_v0 + 8);
    return 1;
}
void *func_10022EC0(void *, const void *, u32);
void func_1510F800(s32);

typedef struct Game40490SpawnPacket {
    void *object;
    s8 value4;
    u8 pad5[3];
    s32 value8;
    s8 valueC;
    u8 padD[3];
    s32 value10;
} Game40490SpawnPacket;

s32 func_15015104(u8 *arg0) {
    Game40490SpawnPacket packet;
    u8 *result;
    s32 present;
    s32 flag1;
    s32 flag2;

    arg0[0x14] = 1;
    packet.object = arg0;
    packet.value4 = *(s32 *)(arg0 + 0x1C);
    func_1510F800(0);
    packet.value8 = func_1510FD20(*(s16 *)arg0, *(s16 *)(arg0 + 4), arg0);
    present = *(s32 *)(arg0 + 0x20);
    if (present != 0) {
        flag1 = 1;
    } else {
        flag1 = 0;
    }
    if (present != 0) {
        flag2 = 2;
    } else {
        flag2 = 0;
    }
    packet.valueC = flag2 | flag1;
    packet.value10 = 0;
    result = func_15149130(0x12C, -1, -1, -1, 0, 0x2C, 0x14, 0xFF,
                           0);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &packet, 0x14);
    }
    return 1;
}
extern f32 D_800966B4;

typedef struct Game40490LargeSpawnPacket {
    void *object;
    f32 zero4;
    s16 minusOne8;
    u8 padA[2];
    f32 coordinates[5];
    f32 constant20;
    u8 pad24[0x14];
    s32 zero38;
    u8 zero3C;
    u8 zero3D;
    u8 pad3E[2];
    s32 zero40;
    s32 value44;
} Game40490LargeSpawnPacket;

s32 func_150151D4(u8 *arg0) {
    Game40490LargeSpawnPacket packet;
    u8 *result;

    arg0[0x16] |= 4;
    arg0[0x14] = 1;
    packet.object = arg0;
    packet.minusOne8 = -1;
    packet.zero4 = 0.0f;
    packet.coordinates[0] = (f32)*(s16 *)(arg0 + 0);
    packet.coordinates[1] = (f32)*(s16 *)(arg0 + 2);
    packet.coordinates[2] = (f32)*(s16 *)(arg0 + 4);
    packet.coordinates[3] = (f32)*(s16 *)(arg0 + 6);
    packet.coordinates[4] = (f32)*(s16 *)(arg0 + 8);
    packet.zero40 = 0;
    packet.zero3D = 0;
    packet.zero3C = 0;
    packet.zero38 = 0;
    packet.constant20 = D_800966B4;
    func_1510F800(0);
    packet.value44 = func_1510FD20(*(s16 *)(arg0 + 0), *(s16 *)(arg0 + 4), arg0);
    result = func_15149130(0x12C, -1, 0x3C, -1, 0, 0x2D, 0x48, 0xFF, 0);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &packet, sizeof(packet));
    }
    return 1;
}
typedef struct {
    u8 pad_0[0x1C];
    s32 field_1C;
} Game40490State;

extern void (*D_80082F70[])(void);

s32 func_15015300(Game40490State *arg0) {
    void (*temp_v1)(void);
    s32 temp_v0;

    temp_v0 = arg0->field_1C;
    if ((temp_v0 < 0) || (temp_v0 >= 2)) {
        return 1;
    }
    temp_v1 = D_80082F70[temp_v0];
    if (temp_v1 != 0) {
        temp_v1();
    }
    return 1;
}
typedef struct Game15354Packet {
    void *owner;
    s16 index;
    f32 elapsed;
    Vec3f corners[4];
    Vec3f edges[4];
    s32 region;
    s32 zero;
} Game15354Packet;

void func_15015354(void *arg0) {
    Game15354Packet packet;
    s32 result;
    Vec3f origin;
    Vec3f corners[4];
    f32 matrix[16];
    u8 index;

    packet.owner = arg0;
    packet.index = -1;
    packet.elapsed = 0.0f;
    *((u8 *)arg0 + 0x14) = 1;
    origin.x = *(s16 *)arg0;
    origin.y = *(s16 *)((u8 *)arg0 + 2);
    origin.z = *(s16 *)((u8 *)arg0 + 4);
    corners[0].x = *(s16 *)((u8 *)arg0 + 6);
    corners[0].y = 0.0f;
    corners[0].z = *(s16 *)((u8 *)arg0 + 0xA);
    corners[1].x = *(s16 *)((u8 *)arg0 + 6);
    corners[1].y = 0.0f;
    corners[1].z = -*(s16 *)((u8 *)arg0 + 0xA);
    corners[2].x = -*(s16 *)((u8 *)arg0 + 6);
    corners[2].y = 0.0f;
    corners[2].z = -*(s16 *)((u8 *)arg0 + 0xA);
    corners[3].x = -*(s16 *)((u8 *)arg0 + 6);
    corners[3].y = 0.0f;
    corners[3].z = *(s16 *)((u8 *)arg0 + 0xA);
    func_150A8050(matrix, *(f32 *)((u8 *)arg0 + 0xC), *(f32 *)((u8 *)arg0 + 0x10), 0.0f);
    index = 0;
    matrix[12] = origin.x;
    matrix[13] = origin.y;
    matrix[14] = origin.z;
    do {
        func_150A7960(matrix, corners[index].x, corners[index].y, corners[index].z,
                     &packet.corners[index].x, &packet.corners[index].y, &packet.corners[index].z);
        index++;
    } while (index < 4);
    packet.edges[0].x = packet.corners[1].x - packet.corners[0].x;
    packet.edges[0].y = packet.corners[1].y - packet.corners[0].y;
    packet.edges[0].z = packet.corners[1].z - packet.corners[0].z;
    packet.edges[1].x = packet.corners[2].x - packet.corners[1].x;
    packet.edges[1].y = packet.corners[2].y - packet.corners[1].y;
    packet.edges[1].z = packet.corners[2].z - packet.corners[1].z;
    packet.edges[2].x = packet.corners[3].x - packet.corners[2].x;
    packet.edges[2].y = packet.corners[3].y - packet.corners[2].y;
    packet.edges[2].z = packet.corners[3].z - packet.corners[2].z;
    packet.edges[3].x = packet.corners[0].x - packet.corners[3].x;
    packet.edges[3].y = packet.corners[0].y - packet.corners[3].y;
    packet.edges[3].z = packet.corners[0].z - packet.corners[3].z;
    func_1510F800(0);
    packet.region = func_1510FD20(*(s16 *)arg0, *(s16 *)((u8 *)arg0 + 4));
    packet.zero = 0;
    result = func_15149130(300, -1, 0x3D, -1, 0, 0x2E, sizeof(packet), 0xFF, 0);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x28), &packet, sizeof(packet));
    }
}


s32 func_15015644(void *arg0, void *arg1) {
    struct { void *owner; f32 value; s32 index; s8 flag; } packet;
    u8 *temp_v0;

    *(u8 *)((u8 *)arg0 + 0x16) |= 4;
    *(u8 *)((u8 *)arg0 + 0x14) = 1;
    packet.owner = arg0;
    packet.value = func_15144598(arg0, arg1);
    func_1510F800(0);
    packet.index = func_1510FD20(*(s16 *)((u8 *)arg0 + 0), *(s16 *)((u8 *)arg0 + 4), arg0);
    packet.flag = 0;
    temp_v0 = func_15149130(0x12C, -1, 0x44, -1, 0, 0x2F, 0x10, 0xFF, 0);
    if (temp_v0 != 0) {
        func_10022EC0((void *)(temp_v0 + 0x28), &packet, 0x10);
    }
    return 1;
}

typedef struct Game40490BoundsRequest {
    u8 index;
    u8 pad1[3];
    Vec3f upper;
    Vec3f lower;
    f32 height;
    u8 flag;
    u8 pad21[3];
} Game40490BoundsRequest;

void func_151ACBD4(Game40490BoundsRequest *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_150156F4(u8 *arg0) {
    Vec3f points[2];
    f32 matrix[4][4];
    Game40490BoundsRequest request;

    if (D_800BE9F0 == 0xB) {
        if (*(u32 *)(arg0 + 0x18) < 6U) {
            return 1;
        }
    } else if (D_800BE9F0 == 0x2C) {
        if (*(u32 *)(arg0 + 0x18) < 7U) {
            return 1;
        }
    } else if (D_800BE9F0 == 0x26) {
        if (*(u32 *)(arg0 + 0x18) < 2U) {
            return 1;
        }
    }
    func_150A8050(&matrix[0][0], *(f32 *)(arg0 + 0xC), *(f32 *)(arg0 + 0x10), 0.0f);
    matrix[3][0] = (f32)*(s16 *)(arg0 + 0);
    matrix[3][1] = (f32)*(s16 *)(arg0 + 2);
    matrix[3][2] = (f32)*(s16 *)(arg0 + 4);
    func_150A7960(matrix, 0.0f, (f32)*(s16 *)(arg0 + 8), 0.0f,
                  &points[1].x, &points[1].y, &points[1].z);
    points[0].x = (f32)*(s16 *)(arg0 + 0);
    points[0].y = (f32)*(s16 *)(arg0 + 2);
    points[0].z = (f32)*(s16 *)(arg0 + 4);
    request.index = *(u32 *)(arg0 + 0x18);
    request.upper = points[points[0].y < points[1].y];
    request.lower = points[points[1].y < points[0].y];
    request.flag = 0;
    request.height = fabsf(points[1].y - points[0].y);
    func_151ACBD4(&request, 0);
    return 1;
}

Game40490SimpleCallback D_80082EA0[] = {
    NULL, NULL, NULL, NULL, NULL, func_1501374C, func_15013778, NULL,
    (Game40490SimpleCallback)func_151C71A0, func_15013FC4, (Game40490SimpleCallback)func_15013F9C,
};
Game40490SimpleCallback D_80082ECC[] = {
    NULL, NULL, NULL, func_150139AC, (Game40490SimpleCallback)func_151A9060, func_150156F4,
    func_150151D4, NULL, (Game40490SimpleCallback)func_15013C38,
    (Game40490SimpleCallback)func_150150A4, (Game40490SimpleCallback)func_150106D0, NULL, NULL,
    (Game40490SimpleCallback)func_15013D38, func_15013DE8, NULL,
    (Game40490SimpleCallback)func_15014040, (Game40490SimpleCallback)func_15014094,
    (Game40490SimpleCallback)func_15014220, (Game40490SimpleCallback)func_150142AC,
    (Game40490SimpleCallback)func_15015644, NULL, (Game40490SimpleCallback)func_15008BF0,
};
Game40490Callback D_80082F28[] = {
    (Game40490Callback)func_1500C2F0, (Game40490Callback)func_1500C8D0,
    (Game40490Callback)func_1500CE4C, (Game40490Callback)func_1500D3AC,
    (Game40490Callback)func_1500D8C8, (Game40490Callback)func_1500DE88,
};
Game40490SimpleCallback D_80082F40[] = {
    (Game40490SimpleCallback)func_15014004, NULL, NULL, (Game40490SimpleCallback)func_1501407C,
    func_15015104, (Game40490SimpleCallback)func_15015300, NULL, NULL,
    (Game40490SimpleCallback)func_15015300, (Game40490SimpleCallback)func_15011D60, NULL, NULL,
};
void (*D_80082F70[])(void) = { (void (*)(void))func_15015354, (void (*)(void))func_1500EE94 };
