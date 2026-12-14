#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/effects/light.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_light.md
 */

typedef struct GameLightDescriptor {
    s8 field0;
    s8 field1;
    s16 field2;
    u8 field4;
} GameLightDescriptor;

void *func_1516037C(GameLightDescriptor *, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800A6AE4;
extern f32 D_800A6AE8;
extern f32 D_800A6AEC;
f32 func_150ADA68();
extern f32 D_800A6AD8;
extern f32 D_800A6ADC;
extern f32 D_800A6AE0;

void func_15163CF8(s32 arg0, s32 arg1);
void func_1516944C(s32 arg0, s8 *arg1, u8 arg2);

typedef struct LightEntry {
    s32 unk0;
    u8 unk4;
} LightEntry;

typedef struct LightCallData {
    u8 value;
    u8 pad1[3];
    s32 arg2;
} LightCallData;

void *func_1515D5F8(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

typedef struct Func151602C0Result {
    /* 0x00 */ u8 unk_00[0xE];
    /* 0x0E */ u8 unk_0E;
} Func151602C0Result;

s32 func_151602C0(u8 *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 arg10) {
    void *result;
    void *allocated;

    result = 0;
    allocated = func_1515D5F8(arg1[0], arg1[1], arg1[2], arg2, arg3, arg4,
                              arg5, (u8)arg6, (u8)arg7, 0);
    if (allocated != 0) {
        result = func_1516037C((GameLightDescriptor *)arg0, (s32)allocated,
                               arg8, (u8)arg9, arg10);
        if (result != 0) {
            ((Func151602C0Result *)result)->unk_0E |= 2;
        } else {
            func_1515F10C(allocated);
        }
    }
    return (s32)result;
}
typedef struct Func1516037CTempV0 {
    /* 0x00 */ u8 unk_00[0xE];
    /* 0x0E */ u8 unk_0E[0x2];
} Func1516037CTempV0;

typedef struct Func1516037CSp24 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ s32 unk_14;
} Func1516037CSp24;

void *func_1516037C(GameLightDescriptor *arg0, s32 arg1, s32 arg2, u8 arg3, s32 arg4) {
    void *temp_v0;
    void *sp24;

    temp_v0 = func_15167A68(0x35, arg4, arg2 + 0x18, 1, arg3, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    sp24 = temp_v0;
    func_10022EC0(((Func1516037CTempV0 *)temp_v0)->unk_0E, arg0, 6);
    ((Func1516037CSp24 *)sp24)->unk_14 = arg1;
    return (void *)sp24;
}
typedef s32 (*LightCallback)(void *);

extern LightCallback D_8008B0F0[];
extern s32 D_800BE9E4;

typedef struct Func151603FCPtr {
    /* 0x00 */ u8 unk_00[0xE];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ s8 unk_0F;
    /* 0x10 */ s16 unk_10;
} Func151603FCPtr;

void func_151603FC(void *arg0) {
    u8 *ptr = arg0;
    u8 ret = 0;

    if ((((Func151603FCPtr *)ptr)->unk_0E & 1) != 0) {
        ((Func151603FCPtr *)ptr)->unk_10 -= D_800BE9E4;
        if (((Func151603FCPtr *)ptr)->unk_10 < 0) {
            ret = 1;
        }
    }
    if ((ret == 0) && (((Func151603FCPtr *)ptr)->unk_0F != -1) && (D_8008B0F0[((Func151603FCPtr *)ptr)->unk_0F](arg0) == 0)) {
        ret = 1;
    }
    if (ret) {
        func_1516972C(arg0);
    }
}
extern void (*D_8008B150[])(void *);
void func_151618BC(u16, s16, u8, s32, void *, s16, s16);

typedef struct Func151604A0Object {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 *unk_14;
} Func151604A0Object;

typedef struct Func151604A0ObjectUnk14 {
    /* 0x00 */ u8 unk_00[0xE];
    /* 0x0E */ s16 unk_0E;
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
} Func151604A0ObjectUnk14;

void func_151604A0(void *arg0, u8 *arg1, u8 arg2) {
    u8 *object = arg0;
    void (*callback)(void *);
    Vec3f position;

    switch (arg2) {
    case 0x17:
    case 0x18:
    case 0x1C:
    case 0x1F:
    case 0x22:
        if (*arg1 != object[0x12]) {
            return;
        }
        switch (arg2) {
        case 0:
            break;
        case 0x17:
            ((Func151604A0Object *)object)->unk_14[9] = 0;
            break;
        case 0x18:
            ((Func151604A0Object *)object)->unk_14[9] = 1;
            break;
        case 0x1C:
            position.x = (f32)((Func151604A0ObjectUnk14 *)((void *)((Func151604A0Object *)object)->unk_14))->unk_0E;
            position.y = (f32)((Func151604A0ObjectUnk14 *)((void *)((Func151604A0Object *)object)->unk_14))->unk_10;
            position.z = (f32)((Func151604A0ObjectUnk14 *)((void *)((Func151604A0Object *)object)->unk_14))->unk_12;
            func_151618BC(0x3E80, 0, 0, 0, &position, 0x1F4, 0x3E8);
            return;
        case 0x1F:
            object[0xF] = 0xB;
            ((Func151604A0Object *)object)->unk_14[9] = 0;
            break;
        case 0x22:
            func_1516972C(arg0);
            return;
        }
        break;
    default:
        callback = D_8008B150[object[0x12]];
        if (callback != 0) {
            callback(arg0);
        }
        break;
    }
}
extern u8 D_800A6690;
extern u8 D_800A6698;

typedef struct Func15160600Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
} Func15160600Arg0;

typedef struct Func15160600Arg0Unk14 {
    /* 0x00 */ u8 unk_00[0x2F];
    /* 0x2F */ s8 unk_2F;
} Func15160600Arg0Unk14;

s32 func_15160600(void *arg0) {
    ((Func15160600Arg0Unk14 *)((Func15160600Arg0 *)arg0)->unk_14)->unk_2F =
        func_151422DC(0, &D_800A6690, 0, 0xFF, 0xFF, &D_800A6698, 0x23F);
    return 1;
}
s32 func_1516065C(s32 arg0) {
    func_15163CF8(arg0 + 0x18, arg0);
    return 1;
}
void func_15163DEC(s32, s32);
s32 func_15160684(s32 arg0) {
    func_15163DEC(arg0, arg0 + 0x18);
    return 1;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(void *, f32, f32, f32);
extern f32 D_800A66B4[];

typedef struct Func151606A8Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ void *unk_18;
} Func151606A8Arg0;

typedef struct Func151606A8TempV0 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} Func151606A8TempV0;

s32 func_151606A8(void *arg0) {
    void **source;
    void *temp_v0;
    struct {
        f32 output[3];
        f32 matrix[16];
    } locals;

    source = &((Func151606A8Arg0 *)arg0)->unk_18;
    temp_v0 = *source;
    func_150A8050(locals.matrix, *(f32 *)temp_v0,
                  ((Func151606A8TempV0 *)temp_v0)->unk_04,
                  ((Func151606A8TempV0 *)temp_v0)->unk_08);
    locals.matrix[12] = (f32)*(s16 *)((u8 *)*source + 0x10);
    locals.matrix[13] = (f32)*(s16 *)((u8 *)*source + 0x12);
    locals.matrix[14] = (f32)*(s16 *)((u8 *)*source + 0x14);
    func_150A7960(locals.matrix, D_800A66B4[0], D_800A66B4[1],
                  D_800A66B4[2], &locals.output[0], &locals.output[1],
                  &locals.output[2]);
    ((Func151604A0ObjectUnk14 *)((Func151606A8Arg0 *)arg0)->unk_14)->unk_0E =
        (s16)(s32)locals.output[0];
    ((Func151604A0ObjectUnk14 *)((Func151606A8Arg0 *)arg0)->unk_14)->unk_10 =
        (s16)(s32)locals.output[1];
    ((Func151604A0ObjectUnk14 *)((Func151606A8Arg0 *)arg0)->unk_14)->unk_12 =
        (s16)(s32)locals.output[2];
    return 1;
}
void func_15160954(f32 *, f32 *, f32 *, f32 *, void *);
extern f32 D_800BE9A4;
extern f32 D_800A6AD4;

typedef struct Func151607A4Actor {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ u8 unk_1C[0xC];
    /* 0x28 */ s16 unk_28;
} Func151607A4Actor;

typedef struct Func151607A4Motion {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s16 unk_10;
} Func151607A4Motion;

typedef struct Func151607A4ActorUnk14 {
    /* 0x00 */ u8 unk_00[0x2F];
    /* 0x2F */ s8 unk_2F;
} Func151607A4ActorUnk14;

s32 func_151607A4(void *arg0) {
    u8 *actor = arg0;
    f32 *motion = &((Func151607A4Actor *)actor)->unk_18;
    f32 limit;

    if (((Func151607A4Actor *)actor)->unk_28 != 0) {
        limit = motion[3];
        if (limit < 0.0f) {
            motion[1] += motion[2] * D_800BE9A4;
            if (motion[0] < motion[1]) {
                motion[1] = motion[0];
                ((Func151607A4Motion *)motion)->unk_10 -= 1;
                if (((Func151607A4Motion *)motion)->unk_10 != 0) {
                    func_15160954(&motion[1], motion, &motion[2], &motion[3], arg0);
                }
            }
        } else {
            motion[3] = limit - D_800BE9A4;
        }
    } else if (func_150ADA68() < D_800A6AD4) {
        ((Func151607A4Motion *)motion)->unk_10 = (func_150ADA20() % 5U) + 1;
        func_15160954(&motion[1], motion, &motion[2], &motion[3], arg0);
    }
    ((Func151607A4ActorUnk14 *)((Func151607A4Actor *)actor)->unk_14)->unk_2F = (s8)(u32)motion[1];
    return 1;
}
typedef struct {
    u8 pad0[0xE];
    s16 x;
    s16 y;
    s16 z;
} Light60954Position;

typedef struct {
    u8 pad0[0x14];
    Light60954Position *position;
    u8 pad18[0x12];
    u8 active;
} Light60954State;

void func_15160954(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3,
                   void *arg4) {
    Light60954State *state;
    f32 position[3];
    f32 rand;

    state = arg4;
    *arg0 = 0.0f;
    rand = func_150ADA68();
    *arg2 = *arg1 / ((rand * 12.0f) + 8.0f);
    rand = func_150ADA68();
    *arg3 = (rand * 28.0f) + 1.0f;
    position[0] = (f32) state->position->x;
    position[1] = (f32) state->position->y;
    position[2] = (f32) state->position->z;
    if (state->active != 0) {
        func_151618BC(0x61A8U, 0, 0U, 0, position, 0x1F4, 0x5DC);
    }
}
typedef struct LightHeader2 { s32 unk0; s32 unk4; s32 unk8; } Header2;
typedef struct LightHeader { s8 unk0; s8 unk1; s16 unk2; s8 unk4; u8 pad5; } Header;

struct225 *func_15160A58(struct127 *arg0, u8 arg1, void *arg2, u8 arg3, s16 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s8 argB, s32 argC, u8 argD, u8 argE, s32 argF) {
    typedef struct {
        f32 unk0, unk4, unk8;
    } Vec;
    typedef struct {
        void *unk0;
        u8 unk4;
        u8 unk5;
        u8 pad6[2];
        Vec unk8;
        s8 unk14;
        u8 unk15;
    } Copy;
    typedef struct {
        Header2 h2;
        Copy tmp;
        Header h;
    } Stk;
    struct225 *v0;
    Stk s;

    if (arg0 == 0) {
        return 0;
    }

    s.h.unk0 = arg3;
    s.h.unk1 = 5;
    s.h.unk2 = arg4;
    s.h.unk4 = 0x10;

    s.tmp.unk0 = arg0;
    s.tmp.unk4 = arg0->unique_id;
    s.tmp.unk5 = arg1;
    s.tmp.unk8 = *(Vec *) arg2;
    s.h2.unk0 = 0;
    s.h2.unk4 = 0;
    s.h2.unk8 = 0;
    s.tmp.unk14 = argB;
    s.tmp.unk15 = argD;
    v0 = (struct225 *)func_151602C0((u8 *)&s.h, (s32 *)&s.h2, arg5, arg6, arg7, arg8, 0xFF, 0, argC + sizeof(s.tmp), argE, argF);
    if (v0 != 0) {
        func_10022EC0(&v0->unk18, &s.tmp, sizeof(s.tmp));
    }
    return v0;
}
void func_15143134(f32 *, f32 *, s32);
extern u8 (*D_8008B1F8[])(void *);

u8 func_15160B74(void *arg0) {
    u8 result;
    s8 selector;
    u8 *slot;
    u8 *entity;

    entity = *(u8 **)((u8 *)arg0 + 0x18);
    result = 1;
    slot = (u8 *)arg0 + 0x18;
    if (*(s32 *)entity == 0) {
        return 0;
    }
    if (slot[4] != entity[0x3B]) {
        return 0;
    }
    if (*(s32 *)(entity + 0x1D4) != 0 && (entity[0x74] & 0xF) != 0xF) {
        f32 transformed[3];

        func_15143134((f32 *)(slot + 8), transformed,
                       (slot[5] << 6) + *(s32 *)(entity + 0x1D4));
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = (s16)(s32)transformed[0];
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = (s16)(s32)transformed[1];
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = (s16)(s32)transformed[2];
    } else {
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) =
            (s16)(s32)*(f32 *)(entity + 0x14);
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) =
            (s16)(s32)*(f32 *)(entity + 0x18);
        *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) =
            (s16)(s32)*(f32 *)(entity + 0x1C);
    }
    selector = *(s8 *)(slot + 0x14);
    if (selector != -1) {
        result = D_8008B1F8[selector](arg0);
    }
    return result;
}
typedef struct LightVector3Words {
    s32 values[3];
} LightVector3Words;

typedef struct Light60CDCPayload {
    void *object;
    u8 object_value;
    u8 arg1;
    u8 pad6[2];
    LightVector3Words vector;
    LightVector3Words other_vector;
    f32 scale;
    u8 flags;
    u8 arg12;
    u8 pad26[2];
} Light60CDCPayload;

s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct Func15160CDCResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15160CDCResult;

typedef struct Func15160CDCArg0 {
    /* 0x00 */ u8 unk_00[0x3B];
    /* 0x3B */ u8 unk_3B;
} Func15160CDCArg0;

s32 func_15160CDC(void *arg0, u8 arg1, void *arg2, void *arg3, f32 arg4,
                  u8 arg5, s16 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, u8 arg11, u8 arg12, u8 arg13, u8 arg14,
                  s32 arg15) {
    s32 result;
    GameLightDescriptor descriptor;
    Light60CDCPayload payload;
    s32 position[3];

    if (arg0 == 0) {
        return 0;
    }
    descriptor.field0 = arg5;
    descriptor.field1 = 6;
    descriptor.field2 = arg6;
    descriptor.field4 = 0x11;
    payload.object = arg0;
    payload.object_value = ((Func15160CDCArg0 *)arg0)->unk_3B;
    payload.arg1 = arg1;
    payload.vector = *(LightVector3Words *)arg2;
    payload.other_vector = *(LightVector3Words *)arg3;
    payload.scale = arg4;
    payload.flags = (arg11 ? 1 : 0) | (arg13 ? 2 : 0);
    payload.arg12 = arg12;
    position[0] = 0;
    position[1] = 0;
    position[2] = 0;
    result = func_151602C0((u8 *)&descriptor, position, arg7, arg8, arg9,
                           arg10, 0xFF, 0, 0x28, arg14, arg15);
    if (result != 0) {
        func_10022EC0(((Func15160CDCResult *)result)->unk_18, &payload, 0x28);
    }
    return result;
}
typedef struct LightRayHit {
    struct127 *object;
    f32 scale;
    Vec3f position;
    u8 pad14[0x45];
    u8 count;
    u8 pad5A[0xA];
} LightRayHit;

typedef struct Light60E30Output {
    u8 pad0[9];
    u8 hidden;
    u8 padA[4];
    s16 x;
    s16 y;
    s16 z;
    u8 pad14[0x1B];
    u8 alpha;
} Light60E30Output;

typedef struct Light60E30Object {
    u8 pad0[0x14];
    Light60E30Output *output;
    Light60CDCPayload payload;
} Light60E30Object;

void func_15145EA4(f32 **, f32 **, s32, s32);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

s32 func_15160E30(Light60E30Object *arg0) {
    u8 count;
    struct127 *entity;
    Light60CDCPayload *payload;

    entity = arg0->payload.object;
    payload = &arg0->payload;
    if (entity->interaction_state == 0) {
        return 0;
    }
    if (entity->unique_id != payload->object_value) {
        return 0;
    }
    if (entity->unk1D4 != NULL && (payload->flags & 1) && (entity->unk74 & 0xF) != 0xF) {
        Vec3f second;
        Vec3f first;
        LightRayHit hit;

        {
            f32 *inputs[2];
            f32 *outputs[2];

            inputs[0] = (f32 *)&payload->vector;
            inputs[1] = (f32 *)&payload->other_vector;
            outputs[0] = &second.x;
            outputs[1] = &first.x;
            func_15145EA4(inputs, outputs, (s32)entity->unk1D4 + (payload->arg1 << 6), 2);
        }
        first.x -= second.x;
        first.y -= second.y;
        first.z -= second.z;
        {
            f32 length;
            f32 inverse;

            if (func_15145128(&first.x, &first.x, &length, &inverse) == 0) {
                arg0->output->x = entity->x_position;
                arg0->output->y = entity->y_position;
                arg0->output->z = entity->z_position;
                arg0->output->alpha = 0;
                arg0->output->hidden = 1;
                return 1;
            }
        }
        func_15081690(entity, second.x, second.y, second.z, first.x, first.y, first.z, &hit, 0.0f, 0, 0, 1, -1, 0, 0);
        count = hit.count;
        if (count == 0) {
            arg0->output->x = entity->x_position;
            arg0->output->y = entity->y_position;
            arg0->output->z = entity->z_position;
            arg0->output->alpha = 0;
            arg0->output->hidden = 1;
            return 1;
        }
        if ((payload->flags & 2) && count >= 2) {
            struct127 *object = hit.object;

            if (object->id == 0x9E) {
                object->unk2E4 = 1;
            }
        }
        arg0->output->x = hit.position.x;
        arg0->output->y = hit.position.y;
        arg0->output->z = hit.position.z;
        {
            f32 alpha = payload->scale * hit.scale;

            if (alpha > 255.0f) {
                alpha = 255.0f;
            }
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            arg0->output->alpha = alpha;
        }
        arg0->output->hidden = 0;
    } else {
        arg0->output->x = entity->x_position;
        arg0->output->y = entity->y_position;
        arg0->output->z = entity->z_position;
        arg0->output->alpha = 0;
        arg0->output->hidden = 1;
    }
    return 1;
}

s32 func_15161238(LightEntry *arg0, LightEntry *arg1) {
    if (arg0->unk0 == 0) {
        return 0;
    }
    if (arg0->unk4 == 0xFF) {
        return 0;
    }
    if (arg0 == arg1) {
        return 0;
    }
    return 1;
}

typedef struct Func1516127CResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func1516127CResult;

void *func_1516127C(s32 arg0, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[4];

    values[0] = 50.0f;
    values[1] = 40.0f;
    values[2] = func_150ADA68() * D_800A6AD8;
    descriptor.field0 = 0;
    descriptor.field1 = 1;
    descriptor.field2 = 0x12C;
    descriptor.field4 = 5;
    values[3] = D_800A6ADC;
    result = func_1516037C(&descriptor, arg0, 0x10, arg1, arg2);
    if (result != 0) {
        func_10022EC0(((Func1516127CResult *)result)->unk_18, values, 0x10);
    }
    return result;
}
typedef struct Func15161334Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15161334Result;

void *func_15161334(s32 arg0, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[8];

    values[1] = 1.0f;
    values[3] = 1.0f;
    descriptor.field0 = 0;
    descriptor.field1 = 2;
    descriptor.field2 = 0x12C;
    descriptor.field4 = 6;
    values[0] = 20.0f;
    values[2] = 50.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = D_800A6AE0;
    values[7] = 127.0f;
    result = func_1516037C(&descriptor, arg0, 0x20, arg1, arg2);
    if (result != 0) {
        func_10022EC0(((Func15161334Result *)result)->unk_18, values, 0x20);
    }
    return result;
}
typedef struct Func15161408Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15161408Result;

void *func_15161408(s32 arg0, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    void *sp20;

    sp20 = func_151149AC(0xF9U);
    descriptor.field0 = 0;
    descriptor.field1 = 3;
    descriptor.field2 = 0x12C;
    descriptor.field4 = 8;
    result = func_1516037C(&descriptor, arg0, 4, arg1, arg2);
    if (result != 0) {
        func_10022EC0(((Func15161408Result *)result)->unk_18, &sp20, 4);
    }
    return result;
}
typedef struct Func15161494Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15161494Result;

void *func_15161494(s32 arg0, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[4];

    descriptor.field0 = 0;
    descriptor.field1 = 1;
    descriptor.field2 = 0x12C;
    descriptor.field4 = 5;
    values[0] = 127.0f;
    values[1] = 100.0f;
    values[2] = 0.0f;
    values[3] = D_800A6AE4;
    result = func_1516037C(&descriptor, arg0, 0x10, arg1, arg2);
    if (result != 0) {
        func_10022EC0(((Func15161494Result *)result)->unk_18, values, 0x10);
    }
    return result;
}
typedef struct Func15161540Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15161540Result;

void *func_15161540(s32 arg0, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[4];

    values[0] = 28.0f;
    values[1] = 27.0f;
    values[2] = func_150ADA68() * D_800A6AE8;
    descriptor.field0 = 0;
    descriptor.field1 = 1;
    descriptor.field2 = 0x12C;
    descriptor.field4 = 5;
    values[3] = D_800A6AEC;
    result = func_1516037C(&descriptor, arg0, 0x10, arg1, arg2);
    if (result != 0) {
        func_10022EC0(((Func15161540Result *)result)->unk_18, values, 0x10);
    }
    return result;
}
extern f32 D_800A66C0[];

typedef struct Func151615F8Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func151615F8Result;

void *func_151615F8(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4,
                    s32 arg5) {
    void *result;
    GameLightDescriptor descriptor;
    struct {
        f32 value0;
        f32 value1;
        f32 value2;
        f32 value3;
        s16 field10;
        u8 selector;
        u8 pad;
    } payload;
    f32 value;

    if ((s32)arg2 < 0) {
        return 0;
    }
    if ((s32)arg2 >= 9) {
        return 0;
    }
    value = D_800A66C0[arg2];
    payload.field10 = 0;
    descriptor.field0 = 0;
    payload.selector = arg1;
    descriptor.field1 = 4;
    descriptor.field2 = 0x12C;
    descriptor.field4 = arg3;
    payload.value1 = value;
    payload.value2 = 0.0f;
    payload.value3 = 0.0f;
    payload.value0 = value;
    result = func_1516037C(&descriptor, arg0, 0x14, arg4, arg5);
    if (result != 0) {
        func_10022EC0(((Func151615F8Result *)result)->unk_18, &payload, 0x14);
    }
    return result;
}

void func_151616D0(u8 arg0, u8 arg1, s32 arg2) {
    LightCallData data;

    data.value = arg0;
    data.arg2 = arg2;
    func_1516944C(0x35, (s8 *)&data, arg1);
}

typedef struct Func15161714Arg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
} Func15161714Arg0;

void func_15161714(void *arg0) {
    func_1514EDF0(arg0, ((Func15161714Arg0 *)arg0)->unk_18);
    func_151617C4(arg0);
}
typedef struct Func15161740Arg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
} Func15161740Arg0;

void func_15161740(void *arg0) {
    func_1514EDF0(arg0, ((Func15161740Arg0 *)arg0)->unk_18);
    func_151617E4(arg0);
}
typedef struct Func1516176CArg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
} Func1516176CArg0;

void func_1516176C(void *arg0) {
    func_1514EDF0(arg0, ((Func1516176CArg0 *)arg0)->unk_18);
    func_151617C4(arg0);
}
typedef struct Func15161798Arg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ void *unk_18;
} Func15161798Arg0;

void func_15161798(void *arg0) {
    func_1514EDF0(arg0, ((Func15161798Arg0 *)arg0)->unk_18);
    func_151617E4(arg0);
}
void func_151617C4(void *arg0) {
    func_15169804(arg0);
}
void func_151617E4(void *arg0) {
    func_15169824(arg0);
}
extern void (*D_8008B208[])(void *);

typedef struct Func15161804TempA1 {
    /* 0x00 */ u8 unk_00[0xE];
    /* 0x0E */ u8 unk_0E;
    /* 0x0F */ u8 unk_0F[0x3];
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13[0x1];
    /* 0x14 */ void *unk_14;
} Func15161804TempA1;

void func_15161804(void *arg0) {
    void *temp_a1;

    temp_a1 = arg0;
    if (((Func15161804TempA1 *)temp_a1)->unk_0E & 2) {
        func_1515F10C(((Func15161804TempA1 *)temp_a1)->unk_14);
    }
    D_8008B208[((Func15161804TempA1 *)temp_a1)->unk_12](temp_a1);
}
extern void (*D_8008B2B0[])(void *);

void func_15161860(void *arg0) {
    if (((Func15161804TempA1 *)arg0)->unk_0E & 2) {
        func_1515F10C(((Func15161804TempA1 *)arg0)->unk_14);
    }
    D_8008B2B0[((Func15161804TempA1 *)arg0)->unk_12](arg0);
}
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct GameLightSoundIds {
    s32 values[10];
} GameLightSoundIds;

extern GameLightSoundIds D_800A66E4;

typedef struct Func151618BCArg4 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
} Func151618BCArg4;

void func_151618BC(u16 arg0, s16 arg1, u8 arg2, s32 arg3,
                   void *arg4, s16 arg5, s16 arg6) {
    GameLightSoundIds sp38;

    sp38 = D_800A66E4;
    func_10010F88(sp38.values[func_150ADA20() % 10U], arg0, arg1, arg2,
                   arg3, (s32)((Func151618BCArg4 *)arg4)->unk_00,
                   (s32)((Func151618BCArg4 *)arg4)->unk_04,
                   (s32)((Func151618BCArg4 *)arg4)->unk_08, arg5, arg6);
}
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_151619A0(s32 arg0, s16 arg1, u8 arg2, s32 arg3) {
    s32 result;
    GameLightDescriptor descriptor;
    s32 payload;
    s32 position[3];

    payload = arg0;
    descriptor.field0 = 3;
    descriptor.field1 = 9;
    descriptor.field2 = arg1;
    descriptor.field4 = 0x14;
    position[0] = 0;
    position[1] = 0;
    position[2] = 0;
    result = func_151602C0((u8 *)&descriptor, position, 0xFF, 0xFF, 0xFF, 0xFF,
                           0xFF, 0, 4, arg2, arg3);
    if (result != 0) {
        func_10022EC0((void *)(result + 0x18), &payload, 4);
    }
    return result;
}
extern u8 D_800C35EA;
extern u8 *D_800C3958[];

typedef struct Func15161A68Object {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ s32 unk_18;
} Func15161A68Object;

s32 func_15161A68(void *arg0) {
    u8 *object = arg0;

    if (D_800C35EA == 1) {
        f32 *light;
        f32 red;
        f32 green;
        f32 blue;
        f32 alpha;
        f32 value;

        light = (f32 *)(((Func15161A68Object *)object)->unk_18 * 0x44 + D_800C3958[0]);
        ((Func151604A0ObjectUnk14 *)((Func15161A68Object *)object)->unk_14)->unk_0E = light[0];
        ((Func151604A0ObjectUnk14 *)((Func15161A68Object *)object)->unk_14)->unk_10 = light[1];
        ((Func151604A0ObjectUnk14 *)((Func15161A68Object *)object)->unk_14)->unk_12 = light[2];
        red = light[9];
        value = (red < 0.0f) ? 0.0f : (red > 255.0f) ? 255.0f : red;
        light[9] = value;
        ((Func15161A68Object *)object)->unk_14[5] = value;
        green = light[10];
        value = (green < 0.0f) ? 0.0f : (green > 255.0f) ? 255.0f : green;
        light[10] = value;
        ((Func15161A68Object *)object)->unk_14[6] = value;
        blue = light[11];
        value = (blue < 0.0f) ? 0.0f : (blue > 255.0f) ? 255.0f : blue;
        light[11] = value;
        ((Func15161A68Object *)object)->unk_14[7] = value;
        alpha = light[6];
        value = (alpha < 0.0f) ? 0.0f : (alpha > 255.0f) ? 255.0f : alpha;
        light[6] = value;
        ((Func15161A68Object *)object)->unk_14[0x2F] = value;
    }
    return 1;
}
typedef struct LightEffectActor {
    u8 pad0[0x14];
    f32 position[3];
    u8 pad20[0x1B];
    u8 field3B;
} LightEffectActor;

s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct Func15161E24Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15161E24Result;

s32 func_15161E24(LightEffectActor *arg0, u8 arg1, u8 arg2, s16 arg3,
                 s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9) {
    s32 result;
    GameLightDescriptor descriptor;
    struct {
        LightEffectActor *actor;
        u8 field4;
        u8 field5;
        u8 pad6[2];
    } payload;
    s32 position[3];

    if (arg0 == 0) {
        return 0;
    }
    descriptor.field0 = (u8)arg2;
    descriptor.field1 = 0xA;
    descriptor.field2 = (s16)arg3;
    descriptor.field4 = 0x15;
    payload.actor = arg0;
    payload.field4 = arg0->field3B;
    payload.field5 = (u8)arg1;
    position[0] = (s32)arg0->position[0];
    position[1] = (s32)arg0->position[1];
    position[2] = (s32)arg0->position[2];
    result = func_151602C0((u8 *)&descriptor, position, arg4, arg5, arg6, arg7,
                          0xFF, 0, 8, (u8)arg8, arg9);
    if (result != 0) {
        func_10022EC0(((Func15161E24Result *)result)->unk_18, &payload, 8);
    }
    return result;
}
s32 func_15163F50();
void func_15161F2C(s32 arg0) {
    func_15163F50(arg0, arg0 + 0x18);
}
extern void (*D_8008B358[])(void *, void *, u8);

typedef struct LightLink {
    s32 id;
    u8 value;
    u8 kind;
} LightLink;

typedef struct LightLinkSwap {
    s32 oldId;
    s32 newId;
    u8 oldValue;
    u8 newValue;
} LightLinkSwap;

typedef struct LightLinkObject {
    u8 pad0[0x18];
    LightLink link;
} LightLinkObject;

void func_15161F4C(LightLinkObject *arg0, void *arg1, u8 arg2) {
    void (*callback)(void *, void *, u8);
    LightLink *link = &arg0->link;

    if (arg2 == 0) {
        LightLink *other = arg1;

        // RULE-EXCEPTION: operand order, 0x15161F70 lw $t7,0x0($v0) loads the link id before the event id; link-first order swaps t7/t8 and scores 20
        if (other->id == link->id || other->value == link->value) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0x2D) {
        LightLinkSwap *swap = arg1;

        if (link->id == swap->oldId) {
            link->id = swap->newId;
            link->value = swap->newValue;
        } else if (link->id == swap->newId) {
            link->id = swap->oldId;
            link->value = swap->oldValue;
        }
    }
    callback = D_8008B358[arg0->link.kind];
    if (callback != 0) {
        callback(arg0, arg1, arg2);
    }
}

extern f32 D_800A6AF0;

typedef struct Func15162034Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15162034Result;

void *func_15162034(s32 arg0, u8 arg1, s32 arg2) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[8];

    values[1] = 15.0f;
    values[0] = 22.0f;
    descriptor.field0 = 0;
    descriptor.field1 = 2;
    descriptor.field2 = 0x12C;
    descriptor.field4 = 6;
    values[2] = 45.0f;
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = D_800A6AF0;
    values[7] = 127.0f;
    result = func_1516037C(&descriptor, arg0, 0x20, arg1, arg2);
    if (result != 0) {
        func_10022EC0(((Func15162034Result *)result)->unk_18, values, 0x20);
    }
    return result;
}
extern f32 D_800A6AF4;

typedef struct Func15162110TempV0 {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ u8 unk_28[0x4];
} Func15162110TempV0;

void func_15162110(s32 arg0) {
    u8 *temp_v0;
    struct {
        f32 values[8];
    } payload;

    payload.values[1] = 15.0f;
    payload.values[2] = 0.0f;
    payload.values[4] = 15.0f;
    payload.values[5] = 0.0f;
    payload.values[6] = 0.0f;
    payload.values[0] = 42.5f;
    payload.values[3] = 37.5f;
    payload.values[7] = D_800A6AF4;
    temp_v0 = func_15149130(0x12C, -1, 0x1E, -1, 0, 0, 0x20, 0xFF, 1);
    if (temp_v0 != 0) {
        func_10022EC0(((Func15162110TempV0 *)temp_v0)->unk_28, payload.values, 0x20);
    }
}
f32 func_15047D60(f32);
f32 func_15144B68(f32);
void func_1515D4D4(s32, s32, s32, u8);

typedef struct Light235 { f32 unk0, unk4, unk8, unkC, unk10, unk14, unk18, unk1C; } struct235;

typedef struct Func151621B8Arg0 {
    /* 0x00 */ u8 unk_00[0x28];
    /* 0x28 */ struct235 unk_28;
} Func151621B8Arg0;

void func_151621B8(void *arg0) {
    struct235 *v1 = &((Func151621B8Arg0 *)arg0)->unk_28;
    f32 s;

    s = func_15047D60(v1->unk18);
    func_1515D4D4((u8)(v1->unk0 + (s * v1->unkC)), (u8)(v1->unk4 + (s * v1->unk10)),
                  (u8)(v1->unk8 + (s * v1->unk14)), 0);
    v1->unk18 += v1->unk1C * D_800BE9A4;
    v1->unk18 = func_15144B68(v1->unk18);
}
extern s32 D_800A670C[];
extern s32 D_800A6730[];
extern f32 D_800A6754[];

typedef struct Func151623F4Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func151623F4Result;

void *func_151623F4(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s8 arg4,
                    s16 arg5, u8 arg6, s32 arg7) {
    typedef struct { s32 x; s32 y; s32 z; } Triple;
    struct { Triple first; Triple second; f32 zero; f32 scale; } values;
    GameLightDescriptor descriptor;
    void *result;

    if (arg1 >= 3) {
        return 0;
    }
    values.first = ((Triple *)D_800A670C)[arg1];
    values.second = ((Triple *)D_800A6730)[arg1];
    values.zero = 0.0f;
    values.scale = D_800A6754[arg1];
    descriptor.field0 = arg3;
    descriptor.field1 = arg4;
    descriptor.field2 = arg5;
    descriptor.field4 = arg2;
    result = func_1516037C(&descriptor, arg0, 0x20, arg6, arg7);
    if (result != 0) {
        func_10022EC0(((Func151623F4Result *)result)->unk_18, &values, 0x20);
    }
    return result;
}
f32 func_15047D60(f32);
f32 func_15144B68(f32);

typedef struct Light225Output { u8 pad0[5]; u8 unk5; u8 unk6; u8 unk7; } Light225Output;
typedef struct Light237 { f32 unk0[5]; Light225Output *unk14; struct235 unk18; } struct237;

s32 func_15162510(struct237 *arg0) {
    struct235 *v1 = &arg0->unk18;
    f32 s;
    s = func_15047D60(arg0->unk18.unk18);
    arg0->unk14->unk5 = v1->unk0 + (s * v1->unkC);
    arg0->unk14->unk6 = v1->unk4 + (s * v1->unk10);
    arg0->unk14->unk7 = v1->unk8 + (s * v1->unk14);
    v1->unk18 += v1->unk1C * D_800BE9A4;
    v1->unk18 = func_15144B68(v1->unk18);
    return 1;
}
extern f32 D_800A6760[];
extern f32 D_800A67C0[];
extern f32 D_800A6820[];
extern f32 D_800A6AF8;

typedef struct Func15162740Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15162740Result;

void *func_15162740(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4,
                    s8 arg5, u8 arg6, s32 arg7) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[8];

    if (arg1 >= 0x18) {
        return 0;
    }
    values[0] = D_800A67C0[arg1];
    values[1] = D_800A6760[arg1];
    values[2] = D_800A6820[arg1];
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = D_800A6AF8;
    values[7] = 127.0f;
    descriptor.field0 = arg3;
    descriptor.field1 = arg5;
    descriptor.field2 = arg4;
    descriptor.field4 = arg2;
    result = func_1516037C(&descriptor, arg0, 0x20, arg6,
                           arg7);
    if (result != 0) {
        func_10022EC0(((Func15162740Result *)result)->unk_18, values, 0x20);
    }
    return result;
}
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern f32 D_800A6AFC;

typedef struct Func1516284CResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func1516284CResult;

s32 func_1516284C(u8 *arg0, s32 *arg1, s32 arg2, s32 arg3, s32 arg4,
                   u8 arg5, u8 arg6, s32 arg7, u8 arg8, u8 arg9,
                   s32 arg10) {
    s32 result;
    f32 values[8];

    if ((s32)arg8 >= 0x18) {
        return 0;
    }
    values[0] = D_800A67C0[arg8];
    values[1] = D_800A6760[arg8];
    values[2] = D_800A6820[arg8];
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = D_800A6AFC;
    values[7] = 127.0f;
    result = func_151602C0(arg0, arg1, 0, arg2, arg3, arg4,
                            (s32)arg5, (s32)arg6, arg7 + 0x20,
                            (s32)arg9, arg10);
    if (result != 0) {
        func_10022EC0(((Func1516284CResult *)result)->unk_18, values, 0x20);
    }
    return result;
}
extern f32 D_800A6880[];
extern f32 D_800A6894[];
extern f32 D_800A68A8[];
extern f32 D_800A68BC[];
extern f32 D_800A68D0[];
extern f32 D_800A68E4[];

typedef struct Light6295CPayload {
    f32 values[9];
    s8 phase;
    s8 color[4];
} Light6295CPayload;

typedef struct Light6295CObject {
    u8 unk_0[0x18];
    Light6295CPayload payload;
} Light6295CObject;

void *func_1516295C(s32 arg0, u8 arg1, u8 arg2, u8 arg3, s16 arg4,
                   s8 arg5, s8 arg6, s8 arg7, s8 arg8, s8 arg9,
                   s32 arg10, u8 arg11, s32 arg12) {
    Light6295CObject *result;
    GameLightDescriptor descriptor;
    Light6295CPayload payload;

    if (arg1 >= 5) {
        return 0;
    }
    payload.color[0] = arg6;
    payload.color[1] = arg7;
    payload.color[2] = arg8;
    payload.color[3] = arg9;
    payload.values[0] = D_800A6880[arg1];
    payload.values[1] = D_800A6894[arg1];
    payload.values[2] = D_800A6880[arg1] - D_800A6894[arg1];
    payload.values[3] = D_800A68A8[arg1];
    payload.values[4] = D_800A68BC[arg1];
    payload.values[5] = D_800A68BC[arg1] + D_800A68D0[arg1];
    payload.values[6] = D_800A68BC[arg1] + D_800A68D0[arg1] + D_800A68E4[arg1];
    payload.values[7] = D_800A68BC[arg1] + D_800A68D0[arg1] + D_800A68E4[arg1] + D_800A68D0[arg1];
    // RULE-EXCEPTION: mixed spelling, the reference compares against the D_800A68BC load still in $f0 (c.lt.s at 0x151629FC) and reloads only values[3]; payload.values[4] scores 1194, a local grows the frame (1457)
    if (payload.values[3] < D_800A68BC[arg1]) {
        payload.phase = 0;
    } else if (payload.values[3] < payload.values[5]) {
        payload.phase = 1;
    } else if (payload.values[3] < payload.values[6]) {
        payload.phase = 2;
    } else if (payload.values[3] < payload.values[7]) {
        payload.phase = 3;
    } else {
        payload.phase = 4;
    }
    descriptor.field0 = arg3;
    descriptor.field1 = arg5;
    descriptor.field2 = arg4;
    descriptor.field4 = arg2;
    payload.values[8] = 1.0f / D_800A68D0[arg1];
    result = func_1516037C(&descriptor, arg0, arg10 + 0x30, arg11, arg12);
    if (result != 0) {
        func_10022EC0(&result->payload, &payload, 0x30);
    }
    return result;
}
extern void (*D_8008B364[])(void *);

typedef struct Func15162B28Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ Light6295CPayload unk_18;
} Func15162B28Arg0;

s32 func_15162B28(u8 *arg0) {
    u8 previous;
    s32 index;
    Light6295CPayload *state;

    previous = arg0[0x3C];
    state = &((Func15162B28Arg0 *)arg0)->unk_18;
    if (state->values[3] < state->values[4]) {
        ((Func15162B28Arg0 *)arg0)->unk_14[0x2F] = (u32)state->values[1];
        state->phase = 0;
    } else if (state->values[3] < state->values[5]) {
        f32 level = state->values[8] * (state->values[3] - state->values[4]);
        ((Func15162B28Arg0 *)arg0)->unk_14[0x2F] = (u32)(state->values[2] * level + state->values[1]);
        state->phase = 1;
    } else if (state->values[3] < state->values[6]) {
        ((Func15162B28Arg0 *)arg0)->unk_14[0x2F] = (u32)state->values[0];
        state->phase = 2;
    } else {
        f32 level = 1.0f - state->values[8] * (state->values[3] - state->values[6]);
        ((Func15162B28Arg0 *)arg0)->unk_14[0x2F] = (u32)(state->values[2] * level + state->values[1]);
        state->phase = 3;
    }
    if (previous != (u8)state->phase) {
        switch ((u8)state->phase) {
        default: index = -1; break;
        case 0: index = state->color[0]; break;
        case 1: index = state->color[1]; break;
        case 2: index = state->color[2]; break;
        case 3: index = state->color[3]; break;
        }
        if (index != -1) {
            D_8008B364[index](arg0);
        }
    }
    state->values[3] += D_800BE9A4;
    while (state->values[7] < state->values[3]) {
        state->values[3] -= state->values[7];
    }
    return 1;
}
void func_151403A8(void *, u8);

typedef struct Func15162EF8Arg0 {
    /* 0x00 */ u8 unk_00[0x12];
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13[0x35];
    /* 0x48 */ u8 unk_48;
} Func15162EF8Arg0;

typedef struct Func15162EF8TempV0 {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ s32 unk_7C;
} Func15162EF8TempV0;

void func_15162EF8(void *arg0) {
    s8 sp1C[12];
    u8 *temp_v0;

    temp_v0 = func_151149AC(((Func15162EF8Arg0 *)arg0)->unk_48);
    if (temp_v0 != 0) {
        ((Func15162EF8TempV0 *)temp_v0)->unk_7C |= 1;
    }
    sp1C[0] = ((Func15162EF8Arg0 *)arg0)->unk_12 - 0x15;
    func_151403A8(sp1C, 0x24);
}
typedef struct Func15162F50Arg0 {
    /* 0x00 */ u8 unk_00[0x12];
    /* 0x12 */ u8 unk_12;
    /* 0x13 */ u8 unk_13[0x35];
    /* 0x48 */ u8 unk_48;
} Func15162F50Arg0;

typedef struct Func15162F50TempV0 {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ s32 unk_7C;
} Func15162F50TempV0;

void func_15162F50(void *arg0) {
    s8 sp1C[12];
    u8 *temp_v0;

    temp_v0 = func_151149AC(((Func15162F50Arg0 *)arg0)->unk_48);
    if (temp_v0 != 0) {
        ((Func15162F50TempV0 *)temp_v0)->unk_7C &= ~1;
    }
    sp1C[0] = ((Func15162F50Arg0 *)arg0)->unk_12 - 0x15;
    func_151403A8(sp1C, 0x25);
}
extern f32 D_800A68F8[];
extern f32 D_800A6904[];
extern f32 D_800A6910[];
extern s32 D_800A691C[];
extern s32 D_800A6928[];
extern f32 D_800A6934[];
extern f32 D_800A6940[];
extern f32 D_800A694C[];
extern f32 D_800A6958[];

typedef struct Light62FACPayload {
    f32 field_0;
    f32 field_4;
    f32 field_8;
    f32 field_C;
    f32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2C;
    f32 field_30;
} Light62FACPayload;

typedef struct Func15162FACResult {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15162FACResult;

void *func_15162FAC(s32 arg0, u8 arg1, u8 arg2, u8 arg3,
                    s16 arg4, s8 arg5, u8 arg6, s32 arg7) {
    void *result;
    GameLightDescriptor descriptor;
    Light62FACPayload payload;

    if (arg1 >= 3) {
        return 0;
    }
    payload.field_0 = 0.0f;
    payload.field_4 = D_800A68F8[arg1];
    payload.field_8 = 0.0f;
    payload.field_C = D_800A6904[arg1];
    payload.field_10 = D_800A6910[arg1];
    payload.field_14 = 0;
    payload.field_18 = D_800A691C[arg1];
    payload.field_1C = D_800A6928[arg1];
    payload.field_20 = 0.0f;
    payload.field_24 = D_800A6934[arg1];
    payload.field_28 = D_800A6940[arg1];
    payload.field_2C = D_800A694C[arg1];
    payload.field_30 = D_800A6958[arg1];
    descriptor.field0 = arg3;
    descriptor.field1 = arg5;
    descriptor.field2 = arg4;
    descriptor.field4 = arg2;
    result = func_1516037C(&descriptor, arg0, 0x34,
                           arg6, arg7);
    if (result != 0) {
        func_10022EC0(((Func15162FACResult *)result)->unk_18, &payload, 0x34);
    }
    return result;
}
// The callee is func_8000E770 (src/main/init_B1B0.c), defined with two
// pointer arguments; func_151630F4 passes a null a0 and a1 (0x15163368/0x15163370).
s32 func_1000E770(s32 *, s32 *);
s32 func_151EF610(void);

typedef struct Light62FACObject {
    u8 unk_0[0x14];
    Light60E30Output *output;
    Light62FACPayload payload;
} Light62FACObject;

s32 func_151630F4(Light62FACObject *arg0) {
    Light62FACPayload *state;
    Light60E30Output *light;
    s32 sound[2];

    light = arg0->output;
    state = &arg0->payload;
    if (light->hidden == 1) {
        return 1;
    }
    light->alpha = (u32)state->field_0;
    {
        s32 ticks;

        for (ticks = D_800BE9E4; ticks != 0; ticks--) {
            state->field_0 -= state->field_0 * state->field_4;
        }
    }
    if (state->field_14 > 0) {
        state->field_20 -= D_800BE9A4;
        if (state->field_20 < 0.0f) {
            state->field_0 = func_150ADA68() * state->field_30 + state->field_2C;
            state->field_20 = func_150ADA68() * state->field_28 + state->field_24;
            {
                // RULE-EXCEPTION: compiler-deleted, the dead initialiser makes volume take $a2 and pitch $a3 (0x1516335C/0x15163358); without it the two swap (score 30)
                s32 volume = 0;
                s32 pitch;

                pitch = func_151EF610() % 1200 + state->field_14 * 800 - 2400;
                volume = 60 - state->field_14 * 10;
                // RULE-EXCEPTION: write-only store, the reference stores volume and pitch to sp+0x20/0x24 (0x15163360/0x15163364) and never reads them; without the stores the frame is 0x20 (score 3690)
                sound[0] = volume;
                sound[1] = pitch;
                func_1000E770(0, 0);
            }
            state->field_14--;
        }
    } else {
        state->field_8 -= D_800BE9A4;
        if (state->field_8 < 0.0f) {
            state->field_14 = func_150ADA20() % (u32)(state->field_1C + 1) + state->field_18;
            state->field_20 = 0.0f;
            state->field_8 = func_150ADA68() * state->field_10 + state->field_C;
        }
    }
    return 1;
}
typedef struct Func15163414Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15163414Result;

s32 func_15163414(u8 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s8 arg4,
                  u8 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, u8 arg10,
                  u8 arg11, s32 arg12, u8 arg13, s32 arg14) {
    s32 result;
    struct {
        f32 *field_0;
        f32 *field_4;
        f32 *field_8;
        s8 field_C;
        u8 field_D;
    } payload;
    s32 position[3];

    payload.field_0 = arg1;
    payload.field_4 = arg2;
    payload.field_8 = arg3;
    payload.field_C = arg4;
    payload.field_D = arg5;
    position[0] = (s32)*arg1;
    position[1] = (s32)*arg2;
    position[2] = (s32)*arg3;
    result = func_151602C0(arg0, position, (s32)arg6, (s32)arg7,
                            (s32)arg8, (s32)arg9, (s32)arg10, (s32)arg11,
                            arg12 + 0x10, (s32)arg13, arg14);
    if (result != 0) {
        func_10022EC0(((Func15163414Result *)result)->unk_18, &payload, 0x10);
    }
    return result;
}
typedef s32 (*LightUpdateCallback)(void *);

extern LightUpdateCallback D_8008B36C[];

typedef struct Func15163504Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ f32 *unk_18;
    /* 0x1C */ f32 *unk_1C;
    /* 0x20 */ f32 *unk_20;
    /* 0x24 */ s8 unk_24;
} Func15163504Arg0;

s32 func_15163504(void *arg0) {
    s32 result;
    s8 *handler;

    result = 1;
    handler = (s8 *)&((Func15163504Arg0 *)arg0)->unk_24;
    ((Func151604A0ObjectUnk14 *)((Func15163504Arg0 *)arg0)->unk_14)->unk_0E = (s16)(s32)*((Func15163504Arg0 *)arg0)->unk_18;
    ((Func151604A0ObjectUnk14 *)((Func15163504Arg0 *)arg0)->unk_14)->unk_10 = (s16)(s32)*((Func15163504Arg0 *)arg0)->unk_1C;
    ((Func151604A0ObjectUnk14 *)((Func15163504Arg0 *)arg0)->unk_14)->unk_12 = (s16)(s32)*((Func15163504Arg0 *)arg0)->unk_20;
    if (((Func15163504Arg0 *)arg0)->unk_24 != -1) {
        return D_8008B36C[*handler](arg0);
    }
    return result;
}
extern void (*D_8008B370[])(void *, void *, u8);

typedef struct Func151635A8Arg0 {
    /* 0x00 */ u8 unk_00[0x25];
    /* 0x25 */ u8 unk_25;
} Func151635A8Arg0;

void func_151635A8(void *arg0, void *arg1, u8 arg2) {
    u8 *handler;

    handler = (u8 *)&((Func151635A8Arg0 *)arg0)->unk_25;
    if (D_8008B370[((Func151635A8Arg0 *)arg0)->unk_25] != 0) {
        D_8008B370[*handler](arg0, arg1, arg2);
    }
}
extern f32 D_800A6964[];
extern f32 D_800A699C[];
extern f32 D_800A69D4[];
extern f32 D_800A6B00;

typedef struct Func15163604Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15163604Result;

void *func_15163604(s32 arg0, u8 arg1, u8 arg2, s16 arg3, u8 arg4,
                    s32 arg5, u8 arg6, s32 arg7) {
    void *result;
    GameLightDescriptor descriptor;
    f32 values[4];

    if (arg1 < 0) {
        return 0;
    }
    if (arg1 >= 0xE) {
        return 0;
    }
    values[0] = D_800A6964[arg1];
    values[1] = D_800A699C[arg1];
    values[2] = func_150ADA68() * D_800A6B00;
    values[3] = D_800A69D4[arg1];
    descriptor.field0 = arg4;
    descriptor.field1 = 1;
    descriptor.field2 = arg3;
    descriptor.field4 = arg2;
    result = func_1516037C(&descriptor, arg0, 0x10, arg6, arg7);
    if (result != 0) {
        func_10022EC0(((Func15163604Result *)result)->unk_18, values, 0x10);
    }
    return result;
}
f32 func_15047D60(f32);
f32 func_15144B68(f32);
extern f32 D_800BE9A4;
extern f32 D_800A6B04;

typedef struct Func15163704Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 *unk_14;
    /* 0x18 */ f32 unk_18;
} Func15163704Arg0;

s32 func_15163704(void *arg0) {
    f32 *state = &((Func15163704Arg0 *)arg0)->unk_18;
    f32 value;
    f32 angle;

    value = func_15047D60(state[2]);
    ((Func15163704Arg0 *)arg0)->unk_14[0x2F] = (u32)(state[1] * value + state[0]);
    state[2] += state[3] * D_800BE9A4;
    angle = func_15144B68(state[2]);
    state[2] = angle;
    if (D_800A6B04 < angle) {
        return 0;
    }
    return 1;
}
void func_1516381C(s32 arg0, u8 arg1, u8 arg2, s32 arg3) {
    GameLightDescriptor sp20;

    sp20.field0 = 0;
    sp20.field1 = -1;
    sp20.field2 = 0x12C;
    sp20.field4 = arg1;
    func_1516037C(&sp20, arg0, 0, arg2, arg3);
}
void *func_1516387C(s32 arg0, u8 arg1, s8 arg2, s16 arg3, u8 arg4,
                    s32 arg5, u8 arg6, s32 arg7) {
    GameLightDescriptor sp20;

    sp20.field0 = arg1;
    sp20.field1 = arg2;
    sp20.field2 = arg3;
    sp20.field4 = arg4;
    return func_1516037C(&sp20, arg0, arg5, arg6, arg7);
}
void func_15187FC0(s32, void *);
void func_15188010(s32, f32 *);

s32 func_151638E0(struct225 *arg0) {
    struct227 *temp_v1;
    f32 sp20[3];
    f32 sp1C;

    temp_v1 = (struct227 *)&arg0->unk18;
    func_15187FC0((s32)*(struct227 **)&arg0->unk18, sp20);
    func_15188010((s32)*(struct227 **)temp_v1, &sp1C);
    arg0->unk14->unk2F = temp_v1->unk4 + (temp_v1->unk8 * sp1C);
    return 1;
}
typedef struct Func151639D0Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 *unk_14;
} Func151639D0Arg0;

typedef struct Func151639D0Arg0Unk14 {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ s8 unk_09;
} Func151639D0Arg0Unk14;

void func_151639D0(void *arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x27) {
        ((Func151639D0Arg0Unk14 *)((Func151639D0Arg0 *)arg0)->unk_14)->unk_09 = 1;
        return;
    }
    if (arg2 == 0x28) {
        ((Func151639D0Arg0Unk14 *)((Func151639D0Arg0 *)arg0)->unk_14)->unk_09 = 0;
    }
}
typedef struct Func15163A18Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 *unk_14;
} Func15163A18Arg0;

typedef struct Func15163A18Arg0Unk14 {
    /* 0x00 */ u8 unk_00[0x9];
    /* 0x09 */ s8 unk_09;
} Func15163A18Arg0Unk14;

void func_15163A18(void *arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x27) {
        ((Func15163A18Arg0Unk14 *)((Func15163A18Arg0 *)arg0)->unk_14)->unk_09 = 0;
        return;
    }
    if (arg2 == 0x28) {
        ((Func15163A18Arg0Unk14 *)((Func15163A18Arg0 *)arg0)->unk_14)->unk_09 = 1;
    }
}
extern f32 D_800A697C, D_800A69B4, D_800A69EC, D_800A6B08;

typedef struct Func15163A60Sp48 {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s16 unk_10;
    /* 0x12 */ s16 unk_12;
    /* 0x14 */ s16 unk_14;
} Func15163A60Sp48;

s32 func_15163A60(u8 arg0, u8 arg1, s32 arg2) {
    s32 sp64;
    struct { u8 kind; s8 flags; s16 time; s8 mode; } sp5C;
    f32 values[4];
    s32 sp48;
    s32 position[3];

    sp48 = (s32)func_151149AC(arg0);
    if (sp48 == 0) {
        return 0;
    }
    values[0] = D_800A697C;
    values[1] = D_800A69B4;
    values[2] = func_150ADA68() * D_800A6B08;
    values[3] = D_800A69EC;
    position[0] = ((Func15163A60Sp48 *)sp48)->unk_10;
    position[1] = ((Func15163A60Sp48 *)sp48)->unk_12;
    position[2] = ((Func15163A60Sp48 *)sp48)->unk_14;
    sp5C.kind = 2;
    sp5C.flags = 0x11;
    sp5C.time = 0x12C;
    sp5C.mode = 5;
    sp64 = func_151602C0((u8 *)&sp5C, position, (s32)D_800A697C, 0, 0xFF, 0, 0xFF, 0, 0x14, arg1, arg2);
    if (sp64 != 0) {
        func_10022EC0((void *)(sp64 + 0x18), values, 0x10);
        func_10022EC0((void *)(sp64 + 0x28), &sp48, 4);
    }
    return sp64;
}
typedef struct {
    u8 pad_0[0x6E];
    u8 field_6E;
} LightStateData;

typedef struct {
    u8 pad_0[0x28];
    LightStateData *field_28;
} LightState;

s32 func_1516065C(s32);

s32 func_15163B98(s32 arg0) {
    LightStateData *data;

    if (func_1516065C(arg0) == 0) {
        return 0;
    }
    data = ((LightState *)arg0)->field_28;
    if (data->field_6E == 1) {
        return 0;
    }
    return 1;
}
extern u8 D_800A6A0C;
extern f32 D_800A6B0C;

s32 func_15163BE8(void *arg0, u8 arg1, s32 arg2) {
    s32 var_v1;
    f32 values[4];

    values[0] = D_800A697C;
    values[1] = D_800A69B4;
    values[2] = func_150ADA68() * D_800A6B0C;
    values[3] = D_800A69EC;
    var_v1 = (s32)func_15160A58(arg0, 1, &D_800A6A0C, 2, 0x12C, 0x64, 0, 0xFF, 0, 0xFF, 0, 0, 0x10, 1, arg1, arg2);
    if (var_v1 != 0) {
        func_10022EC0((void *)(var_v1 + 0x30), values, 0x10);
    }
    return var_v1;
}
s32 func_15163CD0(s32 arg0) {
    func_15163CF8(arg0 + 0x30, arg0);
    return 1;
}
typedef struct LightMotionState {
    f32 base;
    f32 scale;
    f32 value;
    f32 velocity;
} LightMotionState;

typedef struct LightMotionOwner {
    u8 pad0[0x14];
    u8 *data;
} LightMotionOwner;

f32 func_15047D60(f32);
f32 func_15144B68(f32);
extern f32 D_800BE9A4;

void func_15163CF8(s32 arg0, s32 arg1) {
    LightMotionState *state;
    LightMotionOwner *owner;
    f32 factor;

    state = (LightMotionState *)arg0;
    owner = (LightMotionOwner *)arg1;
    factor = func_15047D60(state->value);
    owner->data[0x2F] =
        (s8)(u32)(state->base + (state->scale * factor));
    state->value += state->velocity * D_800BE9A4;
    state->value = func_15144B68(state->value);
}
typedef struct Light63DECState {
    f32 endpoint0;
    f32 endpoint1;
    f32 endpoint2;
    f32 target;
    f32 timer;
    f32 duration;
    f32 weight;
    f32 value;
} Light63DECState;

typedef struct Func15163DECArg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
} Func15163DECArg0;

typedef struct Func15163DECArg0Unk14 {
    /* 0x00 */ u8 unk_00[0x2F];
    /* 0x2F */ s8 unk_2F;
} Func15163DECArg0Unk14;

void func_15163DEC(s32 arg0, s32 arg1) {
    Light63DECState *state = (Light63DECState *)arg1;
    f32 current;

    state->timer -= D_800BE9A4;
    if (state->timer < 0.0f) {
        state->timer = func_150ADA68() * state->duration;
        if (func_150ADA20() & 3) {
            state->target = func_150ADA68() *
                (state->endpoint0 - state->endpoint1) + state->endpoint1;
        } else {
            state->target = func_150ADA68() *
                (state->endpoint2 - state->endpoint0) + state->endpoint0;
        }
    }
    state->value += (state->target - state->value) * state->weight;
    ((Func15163DECArg0Unk14 *)((Func15163DECArg0 *)arg0)->unk_14)->unk_2F =
        (s8)(u32)*(f32 *)&state->value;
}
s32 func_15163F50(void *arg0, void *arg1) {
    void *temp_v1;

    temp_v1 = *(void **)arg1;
    if (*(s32 *)temp_v1 == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)temp_v1 + 4) == 0xFF) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg1 + 4) != *(u8 *)((u8 *)temp_v1 + 0x3B)) {
        return 0;
    }
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0xE) = (s16) *(f32 *)((u8 *)temp_v1 + 0x14);
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x10) = (s16) *(f32 *)((u8 *)temp_v1 + 0x18);
    *(s16 *)(*(u8 **)((u8 *)arg0 + 0x14) + 0x12) = (s16) *(f32 *)((u8 *)temp_v1 + 0x1C);
    return 1;
}
extern void (*D_8008B374[])(void *, void *, u8);

typedef struct {
    s32 owner;
    u8 type;
} LightOwnerLink;

typedef struct {
    u8 pad0[0x18];
    LightOwnerLink link;
} LightOwnerState;

typedef struct Func15163FECTempV0 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04;
} Func15163FECTempV0;

typedef struct Func15163FECDst {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04;
} Func15163FECDst;

typedef struct Func15163FECArg1 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ u8 unk_08;
    /* 0x09 */ u8 unk_09;
} Func15163FECArg1;

void func_15163FEC(void *arg0, void *arg1, u8 arg2) {
    void (*callback)(void *, void *, u8);
    s32 temp_t6;
    u8 *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (u8 *)&((LightOwnerState *)arg0)->link;
    if (temp_t6 == 0) {
        s32 temp_v1 = *(s32 *)arg1;

        if ((temp_v1 == *(s32 *)temp_v0) ||
            (((Func15163FECTempV0 *)temp_v0)->unk_04 == *(u8 *)&((Func15163FECArg1 *)arg1)->unk_04)) {
            func_1516972C(arg0);
        }
    } else if (temp_t6 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = ((Func15163FECArg1 *)arg1)->unk_04;
            ((Func15163FECTempV0 *)temp_v0)->unk_04 = ((Func15163FECArg1 *)arg1)->unk_09;
        } else if (((Func15163FECArg1 *)arg1)->unk_04 == *(s32 *)temp_v0) {
            u8 *dst = temp_v0;

            *(s32 *)dst = *(s32 *)arg1;
            ((Func15163FECDst *)dst)->unk_04 = ((Func15163FECArg1 *)arg1)->unk_08;
        }
    } else {
        callback = D_8008B374[*(u8 *)((u8 *)arg0 + 0x2D)];
        if (callback != 0) {
            callback(arg0, arg1, arg2);
        }
    }
}
typedef struct LightActor {
    u8 pad0[0x3B];
    u8 type;
} LightActor;

typedef struct LightOwnerRecord {
    LightActor *owner;
    u8 type;
} LightOwnerRecord;

typedef struct LightEffectState {
    u8 pad0[0x18];
    LightOwnerRecord owner_record;
} LightEffectState;

typedef struct LightEvent {
    u8 pad0[4];
    LightOwnerRecord *owner_record;
} LightEvent;

typedef struct LightOutput {
    u8 pad0[0xE];
    s16 field_E;
    s16 field_10;
    s16 field_12;
} LightOutput;

typedef struct LightObject {
    u8 pad0[0x14];
    LightOutput *output;
} LightObject;

typedef struct LightInput {
    u8 pad0[0xC];
    s32 field_C;
} LightInput;

void func_15145CD0(s32, void **, f32 **, s32);

void func_151640C0(void *arg0, void *arg1, u8 arg2) {
    LightOwnerRecord *record;
    LightOwnerRecord *own = &((LightEffectState *)arg0)->owner_record;
    LightActor *recordOwner;
    LightActor *owner;
    u8 recordType;
    u8 ownType;

    if (arg2 == 0x29) {
        record = ((LightEvent *)arg1)->owner_record;
        recordOwner = record->owner;
        owner = own->owner;
        ownType = own->type;
        recordType = record->type;
        if (owner == recordOwner || ownType == recordType || owner->type == recordType) {
            func_1516972C(arg0);
        }
    }
}
extern void (*D_8008B37C[])(void *, void *, u8);

typedef struct Func15164134TempV0 {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04;
} Func15164134TempV0;

typedef struct Func15164134Dst {
    /* 0x00 */ u8 unk_00[0x4];
    /* 0x04 */ u8 unk_04;
} Func15164134Dst;

void func_15164134(void *arg0, void *arg1, u8 arg2) {
    void (*callback)(void *, void *, u8);
    s32 temp_t6;
    u8 *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (u8 *)&((LightEffectState *)arg0)->owner_record;
    if (temp_t6 == 0) {
        s32 temp_v1 = *(s32 *)arg1;

        if ((temp_v1 == *(s32 *)temp_v0) ||
            (((Func15164134TempV0 *)temp_v0)->unk_04 == *(u8 *)&((Func15163FECArg1 *)arg1)->unk_04)) {
            func_1516972C(arg0);
        }
    } else if (temp_t6 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)temp_v0) {
            *(s32 *)temp_v0 = ((Func15163FECArg1 *)arg1)->unk_04;
            ((Func15164134TempV0 *)temp_v0)->unk_04 = ((Func15163FECArg1 *)arg1)->unk_09;
        } else if (((Func15163FECArg1 *)arg1)->unk_04 == *(s32 *)temp_v0) {
            u8 *dst = temp_v0;

            *(s32 *)dst = *(s32 *)arg1;
            ((Func15164134Dst *)dst)->unk_04 = ((Func15163FECArg1 *)arg1)->unk_08;
        }
    } else {
        callback = D_8008B37C[*(u8 *)((u8 *)arg0 + 0x3D)];
        if (callback != 0) {
            callback(arg0, arg1, arg2);
        }
    }
}
typedef struct Func15164208Result {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func15164208Result;

void *func_15164208(s32 arg0, u8 arg1, u8 arg2, s32 arg3) {
    void *result;
    GameLightDescriptor sp2C;
    struct {
        f32 value;
        u8 selector;
        u8 pad[3];
    } payload;

    payload.value = 0.0f;
    payload.selector = arg1;
    sp2C.field0 = 0;
    sp2C.field1 = 0x14;
    sp2C.field2 = 0x12C;
    sp2C.field4 = 0x27;
    result = func_1516037C(&sp2C, arg0, 8, arg2, arg3);
    if (result != 0) {
        func_10022EC0(((Func15164208Result *)result)->unk_18, &payload, 8);
    }
    return result;
}
extern f32 D_800A6B10;

typedef struct Func1516429CArg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ void *unk_14;
    /* 0x18 */ f32 unk_18;
} Func1516429CArg0;

typedef struct Func1516429CArg0Unk14 {
    /* 0x00 */ u8 unk_00[0x2F];
    /* 0x2F */ s8 unk_2F;
} Func1516429CArg0Unk14;

s32 func_1516429C(void *arg0) {
    f32 value;

    ((Func1516429CArg0Unk14 *)((Func1516429CArg0 *)arg0)->unk_14)->unk_2F = (s8)(u32)((Func1516429CArg0 *)arg0)->unk_18;
    value = ((Func1516429CArg0 *)arg0)->unk_18;
    ((Func1516429CArg0 *)arg0)->unk_18 = value - (value * D_800A6B10);
    return 1;
}
void func_1516434C(void *arg0, void *arg1, u8 arg2) {
    void *temp_v0;

    temp_v0 = (u8 *)arg0 + 0x18;
    if ((arg2 == 0x33) &&
        (*(u8 *)((u8 *)arg1 + 4) == *(u8 *)((u8 *)temp_v0 + 4))) {
        *(f32 *)temp_v0 = *(f32 *)arg1;
        *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x14) + 5) = *(u8 *)((u8 *)arg1 + 5);
        *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x14) + 6) = *(u8 *)((u8 *)arg1 + 6);
        *(u8 *)((u8 *)*(void **)((u8 *)arg0 + 0x14) + 7) = *(u8 *)((u8 *)arg1 + 7);
    }
}
typedef struct Func151643A8Arg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ u8 unk_18[0x4];
} Func151643A8Arg0;

void func_151643A8(void *arg0, u8 arg1, u8 arg2) {
    u8 *state = ((Func151643A8Arg0 *)arg0)->unk_18;

    if (arg2 == 0x40) {
        state[0x24] |= 1;
    } else if (arg2 == 0x41) {
        state[0x24] &= ~1;
    }
}
void func_1516441C(void *, void *);
s32 func_151643F8(s32 arg0) {
    func_1516441C((void *) arg0, (void *) (arg0 + 0x18));
    return 1;
}
void func_1516441C(void *arg0, void *arg1) {
    void *sp2C;
    f32 *sp28;
    f32 sp1C[3];

    sp2C = arg1;
    sp28 = sp1C;
    func_15145CD0(((LightInput *)arg1)->field_C, &sp2C, &sp28, 1);
    ((LightObject *)arg0)->output->field_E = (s16)sp1C[0];
    ((LightObject *)arg0)->output->field_10 = (s16)sp1C[1];
    ((LightObject *)arg0)->output->field_12 = (s16)sp1C[2];
}
void func_151644F4(void *arg0, void *arg1, s32 arg2, f32 arg3, f32 arg4);

typedef struct Func151644A8Arg0 {
    /* 0x00 */ u8 unk_00[0x18];
    /* 0x18 */ s32 unk_18;
    /* 0x1C */ f32 unk_1C;
    /* 0x20 */ void *unk_20;
    /* 0x24 */ u8 unk_24[0x4];
} Func151644A8Arg0;

typedef struct Func151644A8TempV0 {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ u8 unk_04[0x4];
    /* 0x08 */ f32 unk_08;
} Func151644A8TempV0;

s32 func_151644A8(void *arg0) {
    f32 temp_fv0;
    void *temp_v0;

    temp_v0 = ((Func151644A8Arg0 *)arg0)->unk_20;
    temp_fv0 = ((Func151644A8Arg0 *)arg0)->unk_1C;
    func_151644F4(arg0, ((Func151644A8Arg0 *)arg0)->unk_24, ((Func151644A8Arg0 *)arg0)->unk_18, ((Func151644A8TempV0 *)temp_v0)->unk_00 * temp_fv0, ((Func151644A8TempV0 *)temp_v0)->unk_08 * temp_fv0);
    return 1;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A8050(void *, f32, f32, f32);

typedef struct Func151644F4Arg0 {
    /* 0x00 */ u8 unk_00[0x14];
    /* 0x14 */ u8 *unk_14;
} Func151644F4Arg0;

void func_151644F4(void *arg0, void *arg1, s32 arg2, f32 arg3, f32 arg4) {
    struct {
        s32 pad_28;
        f32 matrix[12];
        f32 input[3];
        s32 pad_68;
        f32 output[3];
    } locals;

    func_150A8050(locals.matrix, arg3, 0.0f, arg4);
    locals.input[0] = ((f32 *)arg1)[0];
    locals.input[1] = ((f32 *)arg1)[1];
    locals.input[2] = ((f32 *)arg1)[2];
    func_150A7960(locals.matrix, 0.0f, *(f32 *)&arg2, 0.0f,
                  &locals.output[0], &locals.output[1], &locals.output[2]);
    ((Func151604A0ObjectUnk14 *)((Func151644F4Arg0 *)arg0)->unk_14)->unk_0E = (s16)(s32)locals.output[0];
    ((Func151604A0ObjectUnk14 *)((Func151644F4Arg0 *)arg0)->unk_14)->unk_10 = (s16)(s32)locals.output[1];
    ((Func151604A0ObjectUnk14 *)((Func151644F4Arg0 *)arg0)->unk_14)->unk_12 = (s16)(s32)locals.output[2];
}
extern u8 D_800886F0[3];
extern u8 D_800886F4[3];
extern u8 D_800886F8[3];
extern u8 *D_800B0DF0;
extern s32 D_800BE9F0;
extern u8 D_800DCD20[3];
extern u8 D_800DCDD0;
void func_1511172C(s32);

void func_151645C4(u8 arg0) {
    D_800DCDD0 = arg0;
    if (arg0 != 0) {
        switch (D_800BE9F0) {
        case 0xB:
            func_1511172C(4);
            return;
        case 6:
            func_1515F170(0xA, 1);
            func_1511172C(4);
        case 0x39:
            D_800DCD20[0] = D_800886F0[0];
            D_800DCD20[1] = D_800886F0[1];
            D_800DCD20[2] = D_800886F0[2];
            D_800B0DF0[5] = D_800886F4[0];
            D_800B0DF0[6] = D_800886F4[1];
            D_800B0DF0[7] = D_800886F4[2];
            return;
        case 7:
        case 0xC:
        default:
            return;
        }
    }
    switch (D_800BE9F0) {
    case 6:
        func_1515F170(0xA, 0);
    case 7:
    case 0xC:
    case 0x39:
        func_1511172C(6);
        D_800DCD20[0] = D_800886F8[0];
        D_800DCD20[1] = D_800886F8[1];
        D_800DCD20[2] = D_800886F8[2];
        D_800B0DF0[5] = 0xFF;
        D_800B0DF0[6] = 0xFF;
        D_800B0DF0[7] = 0xFF;
        return;
    case 0xB:
        func_1511172C(6);
        return;
    case 0x29:
        func_1511172C(1);
        return;
    default:
        return;
    }
}
