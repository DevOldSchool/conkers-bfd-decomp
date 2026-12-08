#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"

/*
 * Reviewed source unit: src/game/game_1A5C00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_final.md
 */

s32 func_15168118(s32, void *, s16);

s32 func_15178750(s32 arg0, void *arg1, s16 arg2) {
    s32 temp_t0;
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg1 + 0x14);
    temp_t0 = 1 << arg2;
    if (*(u8 *)((u8 *)temp_v0 + 0x36) & temp_t0) {
        return func_15168118(arg0, arg1, arg2);
    }
    return arg0;
}
void func_151787A4(void) {

}
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s32 D_80082FA0;
extern s32 D_800BE9E4;
extern u8 D_800D9C10[];

typedef struct Game1A5C00Emitter {
    u8 unk_00[0x10];
    union {
        s16 pos[3];
        f32 *target;
    } source;
    s32 x;
    s32 y;
    s32 z;
    u8 unk_24[4];
    s16 lastX;
    s16 lastY;
    s16 lastZ;
    u16 handle;
    s16 offsetY;
    s16 volume;
    u8 unk_34[2];
    u8 mask;
    u8 active;
} Game1A5C00Emitter;

void func_151787AC(Game1A5C00Emitter *arg0) {
    f32 fromX;
    f32 fromY;
    f32 fromZ;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 sourceTag;
    s32 tx;
    s32 ty;
    s32 tz;
    s32 mask;
    s32 distSq;
    s16 limit;

    arg0->lastX = arg0->x;
    arg0->lastY = arg0->y;
    arg0->lastZ = arg0->z;
    // RULE-EXCEPTION: once-used copy, the reference keeps pos[2] in its own register so x,y,z load into a1..a3 (0x34 lw a1,24(s3)); testing pos[2] directly scores 82, reusing sourceTag in the second test scores 2125
    sourceTag = arg0->source.pos[2];
    if (sourceTag == -0x8000) {
        f32 *target = arg0->source.target;

        fromX = target[0];
        fromY = target[1];
        fromZ = target[2];
    } else {
        fromX = arg0->source.pos[0];
        fromY = arg0->source.pos[1];
        fromZ = arg0->source.pos[2];
    }
    dx = fromX - arg0->x;
    dy = fromY - arg0->y;
    dz = fromZ - arg0->z;
    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    if (dist > 1.0f) {
        // RULE-EXCEPTION: reuse, dist holds 16/dist and the reference has no home for a scale local; a separate scale local scores 1441 (frame 0xD0)
        dist = 16.0f / dist;
        arg0->x = arg0->x + dx * dist;
        arg0->y = arg0->y + dy * dist;
        arg0->z = arg0->z + dz * dist;
    }
    // RULE-EXCEPTION: block scope, the reference fills the bc1f delay slot with nop (0x10C) only when i is block-local; a function-scope i scores 400
    {
        s32 i;

        mask = 0;
        for (i = 0; i <= D_80082FA0; i++) {
            // RULE-EXCEPTION: frame, the reference reserves homes at 0x84 and 0x80 that no instruction touches; without view and matrix the frame is 0xC0 not 0xC8 (score 10), with view only 32, with matrix only 72
            GameRenderView *view = &D_800BE628[i];
            u8 *matrix = &D_800D9C10[i * 0x40];

            if (func_150A6360(view, matrix, arg0->x, arg0->y, arg0->z, 100.0f, 100.0f, 2500.0f)) {
                mask |= 1 << i;
            }
        }
    }
    arg0->mask = mask;
    if (arg0->active != 0) {
        u16 handle = arg0->handle;

        if (handle == 0) {
            arg0->handle = func_10010F88(0x4A2, 10000, 0, 0, 0, arg0->x, arg0->y, arg0->z, 100, 800);
        } else {
            func_1000F91C(handle, 10000, 0, 0, 0, arg0->x, arg0->y, arg0->z, 100, 800);
        }
    }
    if (arg0->source.pos[2] == -0x8000) {
        f32 *target = arg0->source.target;

        tx = target[0];
        ty = target[1];
        tz = target[2];
    } else {
        tx = arg0->source.pos[0];
        ty = arg0->source.pos[1];
        tz = arg0->source.pos[2];
    }
    ty += arg0->offsetY;
    distSq = (tx - arg0->x) * (tx - arg0->x) + (ty - arg0->y) * (ty - arg0->y) + (tz - arg0->z) * (tz - arg0->z);
    if (distSq > 10000) {
        limit = 1600;
        if (arg0->volume != limit) {
            arg0->volume += D_800BE9E4 + 40;
            if (arg0->volume > limit) {
                arg0->volume = limit;
            }
        }
    } else {
        limit = 800;
        if (arg0->volume != limit) {
            arg0->volume -= D_800BE9E4 + 40;
            if (arg0->volume < limit) {
                arg0->volume = limit;
            }
        }
    }
}

extern void *D_800DCF38;

void *func_15178B98(u8 arg0) {
    void *var_v1;
    u8 target;

    var_v1 = D_800DCF38;
    target = arg0;
    while (var_v1 != 0) {
        if (target == *(u8 *)((u8 *)var_v1 + 0x34)) {
            return var_v1;
        }
        var_v1 = *(void **)((u8 *)var_v1 + 8);
    }
    return 0;
}
/* Call context: func_15178B98: unique active project prototype */
void * func_15178B98(u8);

void func_15178BE4(u8 arg0, void *arg1, s16 arg2) {
    void *temp_v0;

    temp_v0 = func_15178B98(arg0);
    if (temp_v0 != 0) {
        *(void **)((u8 *)temp_v0 + 0x10) = arg1;
        *(s32 *)((u8 *)temp_v0 + 0x14) = 0x80000000;
        *(s16 *)((u8 *)temp_v0 + 0x30) = arg2;
    }
}
/* Call context: func_15178B98: unique active project prototype */

void func_15178C34(u8 arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4) {
    void *temp_v0;

    temp_v0 = func_15178B98(arg0);
    if (temp_v0 != 0) {
        *(s32 *)((u8 *)temp_v0 + 0x10) = (s32) ((arg1 << 0x10) | (arg2 & 0xFFFF));
        *(s32 *)((u8 *)temp_v0 + 0x14) = (s32) (arg3 << 0x10);
        *(s16 *)((u8 *)temp_v0 + 0x30) = arg4;
    }
}
extern s32 D_800CC2D0;

s32 func_15178C9C(u8 arg0, s32 arg1) {
    s32 temp_ft2;
    s32 temp_ft3;
    s32 temp_ft4;
    u8 *temp_a2;
    u8 *temp_v0;

    temp_v0 = func_15178B98(arg0);
    if (temp_v0 != 0) {
        temp_a2 = (arg1 * 0x32C) + (u8 *)&D_800CC2D0;
        temp_ft4 = (s32)(*(f32 *)(temp_a2 + 0x14) -
                             (f32)*(s32 *)(temp_v0 + 0x18));
        temp_ft3 = (s32)(*(f32 *)(temp_a2 + 0x18) -
                             (f32)*(s32 *)(temp_v0 + 0x1C));
        temp_ft2 = (s32)(*(f32 *)(temp_a2 + 0x1C) -
                             (f32)*(s32 *)(temp_v0 + 0x20));
        temp_ft4 *= temp_ft4;
        temp_ft3 *= temp_ft3;
        temp_ft2 *= temp_ft2;
        return (s32)sqrtf((f32)(temp_ft4 + temp_ft3 + temp_ft2));
    }
    return 1;
}
typedef struct Game1A5C00Owner {
    u8 pad0[0x2E];
    u16 field_2E;
} Game1A5C00Owner;

typedef struct Game1A5C00Node {
    u8 pad0[8];
    struct Game1A5C00Node *next_8;
    u8 padC[8];
    Game1A5C00Owner *owner_14;
} Game1A5C00Node;

void func_100111C8(s32, Game1A5C00Node *);
extern Game1A5C00Node *D_800DCF3C;

void func_15178DA4(Game1A5C00Owner *arg0) {
    Game1A5C00Node *next;
    Game1A5C00Node *node;

    node = D_800DCF3C;
    func_100111C8(arg0->field_2E, node);
    while (node != 0) {
        next = node->next_8;
        if (arg0 == node->owner_14) {
            func_1516972C((u8 *)node);
        }
        node = next;
    }
    func_15169824(arg0);
}
void *func_15178B98(u8);
void func_15178DA4(Game1A5C00Owner *);

void func_15178E14(u8 arg0) {
    func_15178DA4(func_15178B98(arg0));
}
