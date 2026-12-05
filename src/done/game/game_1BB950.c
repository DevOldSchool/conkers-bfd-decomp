#include "types.h"
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1BB950.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups.md
 */


void func_1518E4A0(void *arg0) {
    func_1518E308(arg0);
    func_1514EDF0(arg0, *(void **)((u8 *)arg0 + 0x18));
}
void func_1518E4CC(void *arg0) {
    func_1518E4A0(arg0);
    func_15169804(arg0);
}
void func_1518E4F8(void *arg0) {
    func_1518E4A0(arg0);
    func_15169824(arg0);
}

void func_1518E524(s8 *arg0, u8 *arg1, s8 *arg2, s8 *arg3, s8 *arg4, u8 *arg5, s16 *arg6) {
    s32 temp_v1;

    *arg1 = 2;
    if (func_150ADA20() & 1) {
        *arg1 |= 1;
    }
    temp_v1 = func_150ADA20() & 1;
    switch (temp_v1) {                              /* irregular */
    case 0:
        *arg0 = 0x13;
        break;
    case 1:
        *arg0 = 0x14;
        break;
    }
    *arg2 = 0;
    *arg3 = 0;
    *arg4 = 0;
    *arg5 = 0xFF;
    *arg6 = 0x301;
}
/* Call context: func_151429E0: unique active project prototype */
void func_151429E0(u8, u8 *, u8 *, u8 *);

void func_1518E5D8(s8 *arg0, u8 *arg1, u8 *arg2, u8 *arg3, u8 *arg4, u8 *arg5, s16 *arg6) {
    s32 var_v0;

    if (func_150ADA20() & 1) {
        *arg1 |= 1;
    }
    *arg0 = 0x16;
    if (func_150ADA20() & 1) {
        var_v0 = 3;
    } else {
        var_v0 = 4;
    }
    func_151429E0(var_v0, arg2, arg3, arg4);
    *arg5 = 0xC8;
    *arg6 = 0x401;
}
typedef struct Game1BB950State {
    u8 pad0;
    u8 variant;
    u8 pad2[0xA];
    u8 intensity;
    u8 padD[0xB];
    s32 owner;
    u8 pad1C[2];
    s16 timer;
    u8 pad20;
    s8 callback;
} Game1BB950State;

void *func_1518D1C0(s32, s16, s16, u8, u8, s32, void *);
extern u8 D_800A7460;
extern u8 D_800A749C;

s32 func_1518E66C(Game1BB950State *arg0) {
    func_1518D1C0(arg0->owner, 3, 0, 0, arg0->intensity, arg0->variant, &D_800A7460);
    arg0->timer = 0x80;
    arg0->callback = -1;
    return 0;
}
s32 func_1518E6D4(Game1BB950State *arg0) {
    func_1518D1C0(arg0->owner, 4, 0, 0, arg0->intensity, arg0->variant, &D_800A749C);
    arg0->timer = 0x80;
    arg0->callback = -1;
    return 0;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
/* Call context: func_10022EC0: verified SDK alias memcpy=0x10022EC0 in config/game/us-sdk.ld; prototype and unsigned size_t in lib/ultralib/include/compiler/ido/memory.h */
/* Call context: func_151D5D60: unique active project prototype */
void *func_10022EC0(void *, const void *, u32);
void func_151D5D60(void *, s16, s32, void **, u8 *);

extern f32 D_800BE9A8;
extern f32 D_800DD1D8[];
extern f32 D_800DD1E8[];

typedef struct Game1BB950Strip {
    u8 unk_0[0x2C];
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f target;
    u8 unk_4C[0x74];
    u8 vertexTemplate[0x40];
    void *buffers[4];
    u8 unk_110[0x50];
    f32 swing;
} Game1BB950Strip;

void *func_1518E73C(Game1BB950Strip *arg0, s16 arg1) {
    Vtx *verts;
    void *result;
    f32 sinY;
    f32 cosY;
    f32 c;
    f32 s;
    f32 dist;
    f32 speed;
    f32 ac;
    f32 bs;
    f32 bc;
    f32 as;

    {
        u8 angle;
        s32 sign;
        u8 fresh;

        func_151D5D60(arg0->buffers, arg1, 0x40, (void **)&verts, &fresh);
        // RULE-EXCEPTION: once-used copy, the reference stores the returned copy to its own slot (0x1518E77C sw $v0,0x70($sp)); returning verts scores 755 (frame 0x70)
        result = verts;
        if (verts != NULL) {
            if (fresh) {
                func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
                func_10022EC0((Vtx *)arg0->buffers[arg1] + 4, arg0->vertexTemplate, 0x40);
            }
        } else {
            return NULL;
        }
        cosY = D_800DD1D8[arg1];
        sinY = D_800DD1E8[arg1];
        sign = -1;
        dist = ((arg0->target.x - arg0->position.x) * sinY - cosY * (arg0->target.z - arg0->position.z)) * D_800BE9A8;
        if (dist < 0.0f) {
            dist = -dist;
            sign = 0;
        }
        speed = arg0->swing * sqrtf(dist);
        if (1.5707964f < speed) {
            speed = 1.5707964f;
        }
        if (sign) {
            speed = -speed;
        }
        angle = speed * 40.743664f;
        s = func_15048A40(angle);
        c = func_150489B0(angle);
    }
    ac = arg0->width * c;
    as = arg0->width * s;
    bs = arg0->height * s;
    bc = arg0->height * c;
    verts[0].v.ob[0] = arg0->position.x + ac * sinY;
    verts[0].v.ob[1] = arg0->position.y + as;
    verts[0].v.ob[2] = arg0->position.z - ac * cosY;
    verts[1].v.ob[0] = arg0->position.x + -ac * sinY;
    verts[1].v.ob[1] = arg0->position.y - as;
    verts[1].v.ob[2] = arg0->position.z - -ac * cosY;
    verts[2].v.ob[0] = arg0->position.x + -(ac + bs) * sinY;
    verts[2].v.ob[1] = arg0->position.y + bc - as;
    verts[2].v.ob[2] = arg0->position.z - -(ac + bs) * cosY;
    verts[3].v.ob[0] = arg0->position.x + (ac - bs) * sinY;
    verts[3].v.ob[1] = arg0->position.y + bc + as;
    verts[3].v.ob[2] = arg0->position.z - (ac - bs) * cosY;
    return result;
}
