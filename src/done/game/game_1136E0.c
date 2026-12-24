#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1136E0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

typedef struct Game1136E0MotionState {
    u8 flags;
    u8 pad1[3];
    f32 target[3];
    u8 pad10[0x18];
    f32 previousSign;
    s8 callback;
} Game1136E0MotionState;

typedef struct Game1136E0MotionActor {
    u8 pad0[0x34];
    f32 position[3];
    f32 velocity[3];
    u8 pad4C[4];
    f32 factor;
    u8 pad54[0xBC];
    Game1136E0MotionState state;
} Game1136E0MotionActor;

f32 func_15144A74(void *, void *);

s8 func_150E6230(Game1136E0MotionActor *arg0) {
    s8 result;

    result = 1;
    {
        Game1136E0MotionState *state = &arg0->state;
        f32 sign;
        f32 delta[3];

        if (state->flags & 1) {
            delta[0] = state->target[0] - arg0->position[0];
            delta[1] = state->target[1] - arg0->position[1];
            delta[2] = state->target[2] - arg0->position[2];
            sign = (func_15144A74(delta, state->target) < 0.0f) ? -1.0f : 1.0f;
            if (sign != state->previousSign) {
                result = (state->callback != -1) ? D_80088A10[state->callback](arg0) : 0;
            }
        }
    }
    {
        f32 stepX = arg0->velocity[0] * arg0->factor;
        f32 stepY = arg0->velocity[1] * arg0->factor;
        f32 stepZ = arg0->velocity[2] * arg0->factor;

        arg0->position[0] += stepX * D_800BE9A4;
        arg0->position[1] += stepY * D_800BE9A4;
        arg0->position[2] += stepZ * D_800BE9A4;
    }
    return result;
}
typedef struct Game1136E0StripVertex {
    s16 x, y, z, flag;
    u8 pad8[7];
    u8 alpha;
} Game1136E0StripVertex;

typedef struct Game1136E0Strip {
    u8 pad0[0x2C];
    f32 width;
    f32 length;
    Vec3f position;
    Vec3f direction;
    u8 pad4C[0x10];
    u8 alpha;
    u8 pad5D[0x63];
    u8 vertexTemplate[0x40];
    u8 *buffers[1];
} Game1136E0Strip;

void *func_10022EC0(void *, const void *, u32);
void func_151D5D60(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *func_150E63A0(Game1136E0Strip *arg0, s16 arg1) {
    Vec3f start;
    Vec3f end;
    f32 dx, dy, dz;
    f32 midX, midY, midZ;
    f32 viewX, viewY, viewZ;
    f32 sideX, sideY, sideZ;
    f32 lengthSquared;
    f32 scale;
    Vec3f *eye;
    Game1136E0StripVertex *vertices;
    void *result;
    u8 fresh;
    f32 length;

    func_151D5D60(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            func_10022EC0(arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    eye = &D_800DBFF0[arg1].position;
    length = arg0->length;
    start = arg0->position;
    end.x = arg0->position.x - arg0->direction.x * length;
    end.y = arg0->position.y - arg0->direction.y * length;
    end.z = arg0->position.z - arg0->direction.z * length;
    dx = end.x - start.x;
    dy = end.y - start.y;
    dz = end.z - start.z;
    midX = dx * 0.5f + start.x;
    midY = dy * 0.5f + start.y;
    midZ = dz * 0.5f + start.z;
    viewX = midX - eye->x;
    viewY = midY - eye->y;
    viewZ = midZ - eye->z;
    sideX = dy * viewZ - viewY * dz;
    sideY = dz * viewX - viewZ * dx;
    sideZ = dx * viewY - viewX * dy;
    lengthSquared = sideX * sideX + sideY * sideY + sideZ * sideZ;
    if (lengthSquared == 0.0f) {
        sideX = 0.0f;
        sideY = 0.0f;
        sideZ = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        // RULE-EXCEPTION: in-place update, sideX/Y/Z hold the cross product and then the scaled offset (0x150E65BC mul.s $fa0,$ft1,$fv1 scales into the offset register the zero path also sets); separate offset locals score 385 with a 0xa8 frame, reusing view or dx/dy/dz instead scores 2058 / 3946
        sideX *= scale;
        sideY *= scale;
        sideZ *= scale;
    }
    vertices->x = start.x - sideX;
    vertices->y = start.y - sideY;
    vertices->z = start.z - sideZ;
    vertices->alpha = arg0->alpha;
    vertices->flag = 0;
    vertices++;
    vertices->x = end.x - sideX;
    vertices->y = end.y - sideY;
    vertices->z = end.z - sideZ;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->x = end.x + sideX;
    vertices->y = end.y + sideY;
    vertices->z = end.z + sideZ;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->x = start.x + sideX;
    vertices->y = start.y + sideY;
    vertices->z = start.z + sideZ;
    vertices->alpha = arg0->alpha;
    vertices->flag = 0;
    return result;
}
s32 func_150E679C(BeamEffect *arg0) {
    s16 temp_v0;
    s32 temp_v1;

    temp_v0 = arg0->timer;
    if (temp_v0 < 8) {
        temp_v1 = temp_v0 << 5;
        if (temp_v1 < (s32)arg0->alpha) {
            arg0->alpha = (u8) temp_v1;
        }
    }
    return 1;
}

typedef struct Game1136E0Descriptor {
    s32 field_0;
    s16 field_4;
    s8 field_6;
    u8 pad7;
    s32 field_8;
    s32 field_C;
    u8 field_10;
    u8 field_11;
    u8 field_12;
    u8 field_13;
    u8 field_14;
    u8 field_15;
    u8 pad16[2];
    s32 field_18;
    u8 pad1C[0x14];
} Game1136E0Descriptor;

/* The payload that func_150E67D0 reads. */
typedef struct Game1136E0Payload {
    u8 unk_00[4];
    Vec3f unk_04;
    u8 unk_10[4];
    u8 unk_14[4];
} Game1136E0Payload;

s32 func_150E67D0(BeamEffect *arg0) {
    Game1136E0Descriptor descriptor;
    Game1136E0Payload *temp_v1;

    descriptor.field_6 = 0x3A;
    descriptor.field_0 = 1;
    descriptor.field_4 = 0x64;
    descriptor.field_8 = 0;
    descriptor.field_C = 0;
    descriptor.field_10 = 0xFF;
    descriptor.field_11 = 0xFF;
    descriptor.field_12 = 0;
    descriptor.field_13 = 0;
    descriptor.field_14 = 0;
    descriptor.field_15 = 0xFF;
    descriptor.field_18 = 0x130001;
    temp_v1 = (Game1136E0Payload *)(arg0 + 1);
    func_1513C73C((s32)&descriptor, 0, 0, (s32)temp_v1->unk_14,
                  temp_v1->unk_04.x, temp_v1->unk_04.y,
                  temp_v1->unk_04.z, 50.0f, 50.0f,
                  func_150ADA20() & 0xFF, 0, 0, arg0->unk_0C, arg0->link.group);
    return 0;
}

/*
 * This unit's complete .data section, 0x80088A10-0x80088A14 plus end-of-object padding to 0x80088A20.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*D_80088A10[])(void *) = { (s32 (*)(void *))func_150E67D0 };
