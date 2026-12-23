#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1F3780.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_anchor_owner_cores.md
 */

/* Matrix offset and attachment points of the left and right side. No code
 * reads D_800AAB80.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_800AAB00[2] = { 576, 256 };
const Vec3f D_800AAB08[2] = {
    { 3.0f, -117.0f, 27.0f },
    { -4.0f, -117.0f, 27.0f },
};
const Vec3f D_800AAB20[2] = {
    { 3.0f, -200.0f, 27.0f },
    { -4.0f, -200.0f, 27.0f },
};
const Vec3f D_800AAB38[2] = {
    { -6.0f, -38.0f, 32.0f },
    { 6.0f, -38.0f, 32.0f },
};
const Vec3f D_800AAB50[2] = {
    { -31.0f, -38.0f, 56.0f },
    { 31.0f, -38.0f, 57.0f },
};
const Vec3f D_800AAB68[2] = {
    { 3.0f, 11.0f, 27.0f },
    { -4.0f, 11.0f, 27.0f },
};
const Vec3f D_800AAB80[10] = {
    { 37.780003f, -50.954f, 33.052002f },
    { -37.780003f, -50.954f, 33.052002f },
    { 37.780003f, -80.0f, 33.052002f },
    { -37.780003f, -80.0f, 33.052002f },
    { 45.1012f, 20.005f, 36.368f },
    { -45.1012f, 20.005f, 36.368f },
    { 85.101204f, 20.005f, 36.368f },
    { -85.101204f, 20.005f, 36.368f },
    { 37.780003f, 44.479797f, 33.052002f },
    { -37.780003f, 44.479797f, 33.052002f },
};

typedef struct Game1F3780Owner {
    u8 unk_00[0x23D];
    u8 unk_23D;
} Game1F3780Owner;

typedef struct Game1F3780Actor {
    u8 unk_00[0x14];
    Vec3f position;
    u8 unk_20[0x54];
    u8 unk_74;
    u8 unk_75[0x15F];
    s32 unk_1D4;
    u8 unk_1D8[0x11C];
    void *unk_2F4;
    u8 unk_2F8[0x20];
    Game1F3780Owner *unk_318;
} Game1F3780Actor;

typedef struct Game1F3780EventPacket {
    u8 type;
    u8 pad1;
    s16 duration;
    u8 field4;
    u8 field5;
    s8 field6;
    u8 pad7;
} Game1F3780EventPacket;

f32 func_150ADA68(void);
s32 func_15142A5C(void *);
void func_15145740(void *, Vec3f *, Vec3f *, Vec3f *, f32);
s32 func_1514654C(void *, void *, s32, f32 **, f32 **, s32);
void func_15145EA4(f32 **, f32 **, s32, s32);
void func_151C6D70(s32, u8, s32, s16, u8, s32);
void func_151D4408(void *, void *, s32, void *, f32, s32, s32);
void func_151D5148(void *);
void func_151D5174(void *, void *, void *, void *, void *, void *, void *, void **, void **, void *);
void *func_151D8868(Game1F3780EventPacket *, s32, u8, s32);
void *func_151C229C(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *,
                    u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
f32 sqrtf(f32);
f32 fabsf(f32);
#pragma intrinsic(sqrtf, fabsf)

void *func_151C62D0(Game1F3780Actor *arg0, u8 arg1, u8 arg2, void *arg3, s16 arg4, u8 arg5, s32 arg6) {
    Vec3f position;
    Vec3f direction;
    Vec3f start;
    Vec3f second;
    Vec3f third;
    Vec3f side;
    Vec3f first;
    Vec3f delta;
    s32 transform;
    s32 matrix;
    void *outA;
    void *outB;
    Vec3f up;

    if (arg0 == NULL) {
        return NULL;
    }
    if (arg1 >= 2) {
        return NULL;
    }
    if (func_15142A5C(arg0) != 0) {
        return NULL;
    }
    func_151D5148(arg0);
    if (!arg2) {
        func_15145740(arg0, &direction, &side, &up, 0.81100005f);
    }
    matrix = arg0->unk_1D4;
    if (matrix != 0) {
        Vec3f *inputs[5];
        Vec3f *outputs[5];

        transform = D_800AAB00[arg1] + matrix;
        outputs[0] = &position;
        outputs[1] = &first;
        outputs[2] = &delta;
        outputs[3] = &start;
        outputs[4] = &direction;
        inputs[0] = (Vec3f *)&D_800AAB08[arg1];
        inputs[1] = (Vec3f *)&D_800AAB38[arg1];
        inputs[2] = (Vec3f *)&D_800AAB50[arg1];
        inputs[3] = (Vec3f *)&D_800AAB68[arg1];
        inputs[4] = (Vec3f *)D_800AAB20 + arg1;
        if (arg3 != NULL) {
            if (func_1514654C(arg0, arg3, 0, (f32 **)inputs, (f32 **)outputs, arg2 ? 5 : 4) == 0) {
                return NULL;
            }
        } else {
            func_15145EA4((f32 **)inputs, (f32 **)outputs, transform, arg2 ? 5 : 4);
        }
        delta.x -= first.x;
        delta.y -= first.y;
        delta.z -= first.z;
        if (arg2) {
            direction.x -= position.x;
            direction.y -= position.y;
            direction.z -= position.z;
        }
    } else {
        f32 scale;
        f32 sinv;
        f32 cosv;

        if (arg2) {
            return NULL;
        }
        if ((fabsf(direction.x) > 0.0001f) || (fabsf(direction.z) > 0.0001f)) {
            f32 inv = 1.0f / sqrtf((direction.x * direction.x) + (direction.z * direction.z));

            cosv = direction.z * inv;
            sinv = -direction.x * inv;
        } else {
            cosv = 1.0f;
            sinv = 0.0f;
        }
        if (arg1) {
            scale = 34.0f;
        } else {
            scale = -34.0f;
        }
        position.x = arg0->position.x + (scale * sinv);
        position.y = arg0->position.y + 49.0f;
        position.z = arg0->position.z + (scale * cosv);
        start = position;
    }
    func_151D5174(arg0, &position, &direction, &side, &up, &second, &third, &outA, &outB, &start);
    if (arg0->unk_318 != NULL) {
        Game1F3780EventPacket packet;

        packet.type = 1;
        packet.duration = (func_150ADA20() % 11U) + 11;
        packet.field5 = 1 << arg0->unk_318->unk_23D;
        packet.field4 = (func_150ADA20() % 1U) + 8;
        packet.field6 = -1;
        func_151D8868(&packet, 0, 0xFF, 1);
    }
    if ((arg0->unk_1D4 != 0) && ((arg0->unk_74 & 0xF) != 0xF)) {
        s32 mask;
        u32 i;

        if (arg2 || ((D_80082FA0 < 2) && (func_150ADA20() & 1))) {
            func_151D3F14(&position, arg5, arg6);
        }
        if ((arg2 || (D_80082FA0 < 2)) && (func_150ADA20() & 1)) {
            func_151D4408(&first, &delta, transform, arg0, 1.0f, arg5, arg6);
        }
        mask = 1;
        for (i = D_800DCA20; i > 0; i--) {
            mask |= 1 << i;
        }
        if (arg2 || ((func_150ADA20() & mask) == 0)) {
            func_151C6D70((s32)arg0, arg1, (s32)&position, arg4, arg5, arg6);
        }
    }
    return func_151C229C(&start, &direction, (s32)outA, outB, 1, 0, 300.0f, 0.0033333334f,
                         (func_150ADA68() * 10.0f) + 25.0f, (func_150ADA68() * 150.0f) + 400.0f, 50.0f,
                         (func_150ADA20() % 156U) + 100, (u8 *)arg0, arg2 ? 0 : 1, arg2 ? 0 : 1,
                         arg2 ? 0 : 1, 8, arg2 ? 0 : 1, 1, 0, 0x1A, 0.0f, 0xFF, -1, 0,
                         arg5, arg6);
}
void func_151C69CC();

void func_151C6974(s32 arg0, s32 arg1, s32 arg2) {
    func_151C69CC(arg0, arg2, 0, arg2);
}
void func_151C69A0(s32 arg0, s32 arg1, s32 arg2) {
    func_151C69CC(arg0, arg2, 1, arg2);
}
void func_15143134(const f32 *, f32 *, s32);
void *func_15102B38(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);

void func_151C69CC(arg0, arg1, arg2)
s32 arg0;
s32 arg1;
u8 arg2;
{
    s32 matrixAddress;

    matrixAddress = *(s32 *)((u8 *)arg0 + 0x1D4) + D_800AAB00[arg2];
    func_15143134((f32 *)((u8 *)D_800AAB08 + (arg2 * 0xC)), (f32 *)arg1,
                   matrixAddress);
}

typedef struct Game1F3780EffectPacket {
    u8 pad0[8];
    Vec3f position;
    u8 pad14[0x18];
    Vec3f end;
    u8 pad38[0x21];
    u8 count;
    u8 pad5A[0xA];
} Game1F3780EffectPacket;

void func_150F7470(Vec3f *, Vec3f *, s32, Vec3f *, u8, s32, f32, f32, f32, u8 *, u8, u8, u8, u8, s32, s8, s32, u8, u8, s32);
s32 func_1514ECE0(void *, s16, void **);

typedef struct Game1F3780EffectState {
    u8 unk_00[0x10];
    Game1F3780EffectPacket packet;
    u8 unk_74;
} Game1F3780EffectState;

typedef struct Game1F3780EffectObject {
    u8 unk_00[0x28];
    Game1F3780EffectState state;
} Game1F3780EffectObject;

typedef struct Game1F3780EffectEntry {
    u8 unk_00[0x10];
    Game1F3780EffectObject *object;
} Game1F3780EffectEntry;


void func_151C6A28(Game1F3780Actor *arg0, u8 arg1, u8 arg2, s32 arg3) {
    Vec3f first;
    Vec3f second;
    Vec3f third;
    s32 transform;

    if (arg0 == NULL) {
        goto end;
    }
    if (arg1 >= 2) {
        goto end;
    }
    if (func_15142A5C(arg0) != 0) {
        goto end;
    }
    func_151D5148(arg0);
    {
        Vec3f *inputs[3];
        Vec3f *outputs[3];
        s32 matrix;

        matrix = arg0->unk_1D4;
        if (matrix == 0) {
            goto end;
        }
        transform = D_800AAB00[arg1] + matrix;
        inputs[0] = (Vec3f *)&D_800AAB08[arg1];
        inputs[1] = (Vec3f *)&D_800AAB38[arg1];
        inputs[2] = (Vec3f *)&D_800AAB50[arg1];
        outputs[0] = &first;
        outputs[1] = &second;
        outputs[2] = &third;
        func_15145EA4((f32 **)inputs, (f32 **)outputs, transform, 3);
        third.x -= second.x;
        third.y -= second.y;
        third.z -= second.z;
    }
    func_151D3F14(&first, arg2, arg3);
    func_151D4408(&second, &third, transform, arg0, 1.0f, arg2, arg3);
    func_151C6D70((s32)arg0, arg1, (s32)&first, -1, arg2, arg3);
    {
        Vec3f position;
        Game1F3780EffectEntry *entry;
        Game1F3780EffectState *state;
        Game1F3780EffectPacket *original;

        if (func_1514ECE0(arg0->unk_2F4, 0x1B, (void **)&entry) == 0) {
            goto end;
        }
        if (!(entry->object->state.unk_74 & 1)) {
            goto end;
        }
        state = &entry->object->state;
        original = &state->packet;
        if (original->count == 0) {
            goto end;
        }
        if (original->count >= 2) {
            f32 deltaX = original->position.x - first.x;
            f32 deltaY = original->position.y - first.y;
            f32 deltaZ = original->position.z - first.z;

            position.x = deltaX * 1.1f + first.x;
            position.y = deltaY * 1.1f + first.y;
            position.z = deltaZ * 1.1f + first.z;
        } else {
            position = original->position;
        }
        {
            Game1F3780EffectPacket packet;

            packet = *original;
            packet.end = position;
            func_150F7470(&first, NULL, 0, 0, 0, (s32)&packet,
                           54.000004f, 0.018518517f, 500.0f, (u8 *)arg0,
                           0, (original->count >= 2) ? 0 : 1, 1, 0, 0x1A, -1, 0, 1, arg2, arg3);
        }
    }
end:
    return;
}

void func_151C6D70(s32 arg0, u8 arg1, s32 arg2, s16 arg3, u8 arg4,
                   s32 arg5) {
    f32 values[2];
    f32 angle;
    u32 random1;
    u32 random0;

    values[1] = (func_150ADA68() * 1.001f) + 0.60400003f;
    values[0] = (func_150ADA68() * 5.9f) + 14.1f;
    random0 = func_150ADA20();
    /* Range form shared with the other func_15102B38 callers; here lo == hi == 0xFF. */
    random1 = func_150ADA20();
    angle = func_150ADA68();
    func_15102B38(arg0, (u32)D_800AAB00[arg1] >> 6,
                  (s32)((u8 *)D_800AAB08 + arg1 * 0xC), (s32)((u8 *)D_800AAB20 + arg1 * 0xC), values,
                  (random0 % 4U) + 6,
                  (random1 % 1U) + 0xFF, (angle * 270.0f) + 359.0f,
                  arg2, 0xFF, 0, arg3, arg4, arg5);
}
