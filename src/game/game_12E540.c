#include "types.h"
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_12E540.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15101378
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

void func_100111C8(u16);

void func_15101090(void *arg0) {
    u8 *p;

    p = (u8 *)arg0 + 0x110;
    if (*(u16 *)(p + 0x90) != 0) {
        func_100111C8(*(u16 *)(p + 0x90));
    }
    if (*(void **)(p + 0x28) != NULL) {
        func_1516972C(*(void **)(p + 0x28));
    }
    if (*(void **)(p + 0x2C) != NULL) {
        func_1516972C(*(void **)(p + 0x2C));
    }
    if (*(void **)(p + 0x24) != NULL) {
        func_1516972C(*(void **)(p + 0x24));
    }
    if (*(void **)(p + 0x30) != NULL) {
        func_1516972C(*(void **)(p + 0x30));
    }
    if (*(void **)(p + 0x34) != NULL) {
        func_1516972C(*(void **)(p + 0x34));
    }
    func_1513CA6C(arg0);
}

void func_15101148(void *arg0) {
    u8 *p;

    p = (u8 *)arg0 + 0x110;
    if (*(void **)(p + 0x28) != NULL) {
        func_1516979C(*(void **)(p + 0x28));
    }
    if (*(void **)(p + 0x2C) != NULL) {
        func_1516979C(*(void **)(p + 0x2C));
    }
    if (*(void **)(p + 0x24) != NULL) {
        func_1516979C(*(void **)(p + 0x24));
    }
    if (*(void **)(p + 0x30) != NULL) {
        func_1516979C(*(void **)(p + 0x30));
    }
    if (*(void **)(p + 0x34) != NULL) {
        func_1516979C(*(void **)(p + 0x34));
    }
    func_1513CAA0(arg0);
}

void func_151011E8(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x124) + 0x110;
    *(s32 *)(temp_v0 + 0x28) = 0;
    func_1513CA6C(arg0);
}

void func_15101210(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x124) + 0x110;
    *(s32 *)(temp_v0 + 0x28) = 0;
    func_1513CAA0(arg0);
}

void func_15101238(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x18) + 0x110;
    *(s32 *)(temp_v0 + 0x2C) = 0;
    func_151617C4(arg0);
}

void func_15101260(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x18) + 0x110;
    *(s32 *)(temp_v0 + 0x2C) = 0;
    func_151617E4(arg0);
}

void func_15101288(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0xD0) + 0x110;
    *(s32 *)(temp_v0 + 0x24) = 0;
    func_1513173C(arg0);
}

void func_151012B0(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0xD0) + 0x110;
    *(s32 *)(temp_v0 + 0x24) = 0;
    func_1513175C(arg0);
}

void func_151012D8(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x170) + 0x110;
    *(s32 *)(temp_v0 + 0x30) = 0;
    func_151411A4(arg0);
}

void func_15101300(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0x170) + 0x110;
    *(s32 *)(temp_v0 + 0x30) = 0;
    func_151411C4(arg0);
}
void func_15101328(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0xA8) + 0x110;
    *(s32 *)(temp_v0 + 0x34) = 0;
    func_1513173C(arg0);
}
void func_15101350(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(arg0 + 0xA8) + 0x110;
    *(s32 *)(temp_v0 + 0x34) = 0;
    func_1513175C(arg0);
}
#pragma GLOBAL_ASM("asm/nonmatchings/game_12E540/func_15101378.s")
void *func_10022EC0(void *, const void *, u32);
f32 func_15047D60(f32);
s32 func_15144B34(s32);
void func_15145548(Vec3f *, Vec3f *, Vec3f *, Vec3f *, f32 *);
void func_151D5D60(void *, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct Game12E540Target {
    u8 unk_0[0x197];
    u8 unk_197;
} Game12E540Target;

typedef struct Game12E540Owner {
    u8 unk_0[0x31C];
    Game12E540Target *unk_31C;
} Game12E540Owner;

typedef struct Game12E540BeamState {
    Game12E540Owner *owner;
    u8 unk_4[0x1E];
    u8 unk_22;
    u8 flags;
    u8 unk_24[0x14];
    f32 width;
    u8 unk_3C[8];
    f32 maxLength;
    f32 unk_48;
    f32 unk_4C;
    f32 phase;
    u8 unk_54[4];
    f32 unk_58;
} Game12E540BeamState;

typedef struct Game12E540Beam {
    u8 unk_0[0x34];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x74];
    Vtx_t vertexTemplate[4];
    Vtx_t *buffers[4];
    Game12E540BeamState state;
} Game12E540Beam;

Vtx_t *func_151019C4(Game12E540Beam *arg0, s16 arg1) {
    s32 w;
    Vtx_t *vtx;
    Vtx_t *start;
    Vec3f *camera;
    Vec3f dir;
    Vec3f out;
    f32 dz;
    f32 dy;
    f32 dx;
    f32 nz;
    f32 ny;
    f32 nx;
    f32 lenSq;
    s32 e;
    s32 s;
    Vec3f p0;
    Vec3f p1;
    f32 len;
    u8 fresh;
    Game12E540BeamState *state;
    s32 d;

    state = &arg0->state;
    if (arg1 == state->unk_22 && (state->owner == NULL || state->owner->unk_31C->unk_197 != 0)) {
        return NULL;
    }
    if (state->flags & 1) {
        f32 k;

        func_151D5D60(arg0->buffers, arg1, sizeof(arg0->vertexTemplate), (void **)&vtx, &fresh);
        start = vtx;
        if (vtx != NULL) {
            if (fresh) {
                func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, sizeof(arg0->vertexTemplate));
                func_10022EC0(arg0->buffers[arg1] + 4, arg0->vertexTemplate, sizeof(arg0->vertexTemplate));
            }
        } else {
            return NULL;
        }
        camera = (Vec3f *)func_15144B34(arg1);
        p0 = arg0->start;
        if (3508.0f < state->maxLength) {
            f32 scale = 3508.0f / state->maxLength;
            dir.x = (arg0->end.x - p0.x) * scale;
            dir.y = (arg0->end.y - p0.y) * scale;
            dir.z = (arg0->end.z - p0.z) * scale;
            p1.x = p0.x + dir.x;
            p1.y = p0.y + dir.y;
            p1.z = p0.z + dir.z;
            len = 3508.0f;
        } else {
            p1 = arg0->end;
            dir.x = p1.x - p0.x;
            dir.y = p1.y - p0.y;
            dir.z = p1.z - p0.z;
            len = state->maxLength;
        }
        func_15145548(&p0, &dir, camera, &out, NULL);
        dx = out.x - camera->x;
        dy = out.y - camera->y;
        dz = out.z - camera->z;
        nx = dir.y * dz - dy * dir.z;
        ny = dir.z * dx - dz * dir.x;
        nz = dir.x * dy - dx * dir.y;
        lenSq = nx * nx + ny * ny + nz * nz;
        if (lenSq == 0.0f) {
            nx = 0.0f;
            ny = 0.0f;
            nz = 0.0f;
        } else {
            k = state->width / sqrtf(lenSq);
            nx *= k;
            ny *= k;
            nz *= k;
        }
        {
            f32 wave = func_15047D60(state->phase);
            f32 amp = state->unk_48 + state->unk_4C * wave;

            s = state->unk_58;
            e = state->unk_58 + len * amp;
            d = e - s;
        }
        if (e >= 0x8000 || s < -0x8000) {
            w = s;
            while (w > 0x2000) {
                w -= 0x2000;
            }
            while (w < 0) {
                w += 0x2000;
            }
            s = w - 0x8000;
            e = w + d - 0x8000;
        }
        vtx->ob[0] = p1.x + nx;
        vtx->ob[1] = p1.y + ny;
        vtx->ob[2] = p1.z + nz;
        vtx->tc[1] = 0;
        vtx->tc[0] = e;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p1.x - nx;
        vtx->ob[1] = p1.y - ny;
        vtx->ob[2] = p1.z - nz;
        vtx->tc[1] = 0x7C0;
        vtx->tc[0] = e;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p0.x - nx;
        vtx->ob[1] = p0.y - ny;
        vtx->ob[2] = p0.z - nz;
        vtx->tc[1] = 0x7C0;
        vtx->tc[0] = s;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = p0.x + nx;
        vtx->ob[1] = p0.y + ny;
        vtx->ob[2] = p0.z + nz;
        vtx->tc[1] = 0;
        vtx->tc[0] = s;
        vtx->flag = 0;
        return start;
    }
    return NULL;
}
