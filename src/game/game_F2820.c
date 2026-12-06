#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_vec.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_F2820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_path_owner_lifecycles.md
 */

void *func_10022EC0(void *, const void *, u32);

typedef struct F2820Vertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} F2820Vertex;

typedef struct F2820Obj {
    u8 pad00[0x10];
    s32 field10;
    s32 field14;
    f32 pos[3];
    f32 prev[3];
    u8 unk_30[4];
    f32 field34;
    u8 unk_38[8];
    F2820Vertex vtx[2][4];
    f32 fieldC0;
} F2820Obj;

void *func_150C5370(void *arg0, s32 arg1) {
    F2820Obj *object;

    object = func_15167A68(0x46, 0, arg1 + 0xC8, 1, 0xFF, 1);
    if (object == 0) {
        return 0;
    }
    func_10022EC0(object->pos, arg0, 0x24);
    {
        f32 delta[3];

        delta[0] = object->pos[0] - object->prev[0];
        delta[1] = object->pos[1] - object->prev[1];
        delta[2] = object->pos[2] - object->prev[2];
        object->fieldC0 = func_15143E64(delta);
    }
    object->field10 = 1;
    object->field14 = 0;
    return object;
}

void func_150C5430(void *arg0) {
    func_15169804(arg0);
}
void func_150C5450(void *arg0) {
    func_15169824(arg0);
}
typedef struct {
    u8 pad_0[0x38];
    u8 field_38;
} GameF2820State;

extern void (*D_800887B8[])(void *);

void func_150C5470(GameF2820State *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->field_38;
    if ((s32)temp_v0 < 0) {
        temp_v0 = 0;
    } else if ((s32)temp_v0 >= 2) {
        temp_v0 = 0;
    }
    D_800887B8[temp_v0](arg0);
}
extern void (*D_800887C0[])(void *);

void func_150C54C0(GameF2820State *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->field_38;
    if ((s32)temp_v0 < 0) {
        temp_v0 = 0;
    } else if ((s32)temp_v0 >= 2) {
        temp_v0 = 0;
    }
    D_800887C0[temp_v0](arg0);
}
/* Call context: func_150C5430: unique active project prototype */
/* Call context: func_1514EDF0: unique active project prototype */

void func_150C5510(void *arg0) {
    func_1514EDF0(arg0, *(void **)((u8 *)arg0 + 0xC8));
    func_150C5430(arg0);
}
/* Call context: func_150C5450: unique active project prototype */
/* Call context: func_1514EDF0: unique active project prototype */

void func_150C553C(void *arg0) {
    func_1514EDF0(arg0, *(void **)((u8 *)arg0 + 0xC8));
    func_150C5450(arg0);
}
extern s32 (*D_80088760[])(u8 *);

void func_150C5568(u8 *arg0) {
    s32 result;
    u8 removed;
    f32 prevZ;
    f32 prevY;
    f32 prevX;
    Vec3f delta;
    s8 handler;

    if (*(s32 *)(arg0 + 0x10) & 1) {
        removed = 0;
        handler = *(s8 *)(arg0 + 0x30);
        prevX = *(f32 *)(arg0 + 0x18) - *(f32 *)(arg0 + 0x24);
        prevY = *(f32 *)(arg0 + 0x1C) - *(f32 *)(arg0 + 0x28);
        prevZ = *(f32 *)(arg0 + 0x20) - *(f32 *)(arg0 + 0x2C);
        if (handler != -1) {
            result = D_80088760[handler](arg0);
            if (result == 0) {
                removed = 1;
            }
        }
        if (removed == 0) {
            delta.x = *(f32 *)(arg0 + 0x18) - *(f32 *)(arg0 + 0x24);
            delta.y = *(f32 *)(arg0 + 0x1C) - *(f32 *)(arg0 + 0x28);
            delta.z = *(f32 *)(arg0 + 0x20) - *(f32 *)(arg0 + 0x2C);
            if (delta.x != prevX || delta.y != prevY || delta.z != prevZ) {
                *(f32 *)(arg0 + 0xC0) = func_15143E64(&delta);
            }
        }
        if (removed) {
            func_1516972C(arg0);
        }
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u8 D_80090DE8[];
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;
extern u8 D_800BE9C0;
extern u8 D_800D9B68[][3];
extern u8 D_800D9B78[][3];

Gfx *func_150C56A4(Gfx *gdl, void *arg1, s16 arg2) {
    F2820Obj *obj = arg1;
    u8 flag;
    F2820Vertex *vtx;
    Vec3f *camera;
    Vec3f delta;
    Vec3f toCamera;
    Vec3f normal;
    f32 lengthSquared;
    f32 scale;
    s32 t;

    if (obj->field10 & 1) {
        flag = 1;
        vtx = obj->vtx[D_800BE9C0];
        camera = (Vec3f *)&D_800DBFF0[arg2].unk2F8;
        gdl = func_15142B7C(gdl, 1, 0x600);
        gdl = (Gfx *)func_15142E24((s32)gdl, (s32)D_80090DE8, 0, 0, 0, 0, 0x36, 0, 0, &flag, 3);
        if (D_800DBFF0[arg2].unk5F0 & 1) {
            gdl = func_15142C10(gdl, D_800D9B78[arg2][0], D_800D9B78[arg2][1], D_800D9B78[arg2][2], 0xFF, &flag);
            gdl = func_15142CF0(gdl, 0xF2, 0, D_800D9B68[arg2][0], D_800D9B68[arg2][1], D_800D9B68[arg2][2], 0xFF, &flag);
            gdl = func_1513F4E4(gdl, 0x1E, &flag);
        } else {
            gdl = func_15142C10(gdl, 0, 0, 0, 0, &flag);
            gdl = func_15142CF0(gdl, 0, 0, 0, 0, 0, 0, &flag);
            gdl = func_1513F4E4(gdl, 0x13, &flag);
        }
        gdl = func_15142FBC(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[1][0] | D_800A4AC8[1][1], &flag);
        delta.x = obj->prev[0] - obj->pos[0];
        delta.y = obj->prev[1] - obj->pos[1];
        delta.z = obj->prev[2] - obj->pos[2];
        toCamera.x = obj->prev[0] - camera->x;
        toCamera.y = obj->prev[1] - camera->y;
        toCamera.z = obj->prev[2] - camera->z;
        normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
        normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
        normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
        lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
        if (lengthSquared == 0.0f) {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        } else {
            scale = 8.4f / sqrtf(lengthSquared);
            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        }
        t = obj->fieldC0 * obj->field34 * 64.0f;
        vtx->x = obj->prev[0] + normal.x;
        vtx->y = obj->prev[1] + normal.y;
        vtx->z = obj->prev[2] + normal.z;
        vtx->s = 0;
        vtx->t = 0;
        vtx++;
        vtx->x = obj->prev[0] - normal.x;
        vtx->y = obj->prev[1] - normal.y;
        vtx->z = obj->prev[2] - normal.z;
        vtx->s = 0x3C0;
        vtx->t = 0;
        vtx++;
        vtx->x = obj->pos[0] - normal.x;
        vtx->y = obj->pos[1] - normal.y;
        vtx->z = obj->pos[2] - normal.z;
        vtx->s = 0x3C0;
        vtx->t = t;
        vtx++;
        vtx->x = obj->pos[0] + normal.x;
        vtx->y = obj->pos[1] + normal.y;
        vtx->z = obj->pos[2] + normal.z;
        vtx->s = 0;
        vtx->t = t;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}
s32 func_150C5B88(void *arg0) {
    void **temp_v1;

    temp_v1 = (void **)((u8 *)arg0 + 0xC8);
    if (*(s32 *)*(void **)((u8 *)arg0 + 0xC8) == 0) {
        return 0;
    }
    *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)((u8 *)*temp_v1 + 0x14);
    *(f32 *)((u8 *)arg0 + 0x28) = *(f32 *)((u8 *)*temp_v1 + 0x18);
    *(f32 *)((u8 *)arg0 + 0x2C) = *(f32 *)((u8 *)*temp_v1 + 0x1C);
    return 1;
}
void func_15143134(f32 *, f32 *, s32);

s32 func_150C5BD4(void *arg0) {
    u8 *temp_t0;
    void *temp_v0;
    void *temp_v1;

    temp_v0 = (u8 *)arg0 + 0xC8;
    if (*(s32 *)*(void **)temp_v0 == 0) {
        return 0;
    }
    temp_v1 = *(void **)temp_v0;
    if (*(u8 *)((u8 *)temp_v0 + 4) != *(u8 *)((u8 *)temp_v1 + 0x3B)) {
        return 0;
    }
    temp_t0 = *(u8 **)((u8 *)temp_v1 + 0x1D4);
    if (temp_t0 == 0) {
        *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)((u8 *)temp_v1 + 0x14);
        *(f32 *)((u8 *)arg0 + 0x28) = *(f32 *)((u8 *)*(void **)temp_v0 + 0x18);
        *(f32 *)((u8 *)arg0 + 0x2C) = *(f32 *)((u8 *)*(void **)temp_v0 + 0x1C);
    } else {
        func_15143134((f32 *)((u8 *)temp_v0 + 8), (f32 *)((u8 *)arg0 + 0x24),
                      (s32)((u8 (*)[0x40])temp_t0)[*(u8 *)((u8 *)temp_v0 + 5)]);
    }
    return 1;
}
s32 func_1514D3B0(void *arg0, s16 arg1, s32 arg2, s32 arg3);

void func_150C5C74(void *arg0) {
    func_1514D3B0(arg0, 0x15, 1, 0);
}
void func_150C5C9C(void *arg0) {
    func_1514D3B0(arg0, 0x15, 2, 0);
}
extern void (*D_800887C8[])(void *, void *, u8);

void func_150C5CC4(void *arg0, void *arg1, u8 arg2) {
    void (*temp_v0)(void *, void *, u8);

    temp_v0 = D_800887C8[((u8 *)arg0)[0x38]];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}

void func_150C5D0C(void *arg0, void *arg1, u8 arg2) {
    s32 temp_v0;
    u8 *temp_a3 = (u8 *)arg0 + 0xC8;

    temp_v0 = arg2;
    if (temp_v0 == 0) {
        if (*(s32 *)temp_a3 == *(s32 *)arg1 ||
            (*(u8 *)(temp_a3 + 4) == *(u8 *)((u8 *)arg1 + 4))) {
            func_1516972C((u8 *)arg0);
        }
    } else if (temp_v0 == 0x2D) {
        if (*(s32 *)arg1 == *(s32 *)temp_a3) {
            *(s32 *)temp_a3 = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)(temp_a3 + 4) = *(u8 *)((u8 *)arg1 + 9);
        } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)temp_a3) {
            *(s32 *)temp_a3 = *(s32 *)arg1;
            *(u8 *)(temp_a3 + 4) = *(u8 *)((u8 *)arg1 + 8);
        }
    }
}

/*
 * This unit's complete .data section, 0x80088760-0x800887D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
extern Mtx D_80089470;

s32 (*D_80088760[])(u8 *) = {
    (s32 (*)(u8 *))func_150C5B88,
    (s32 (*)(u8 *))func_150C5BD4,
};

Gfx D_80088768[] = {
    gsDPPipeSync(),
    gsSPMatrix(&D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsDPSetConvert(0, 0, 0, 0, 0, 255),
    gsSPEndDisplayList(),
};

Gfx D_80088790[] = {
    gsDPPipeSync(),
    gsSPTexture(0, 0, 0, 0, 0),
    gsDPPipeSync(),
    gsDPSetConvert(175, -33, 7, 222, 114, 42),
    gsSPEndDisplayList(),
};

void (*D_800887B8[])(void *) = { func_150C5430, func_150C5510 };
void (*D_800887C0[])(void *) = { func_150C5450, func_150C553C };
void (*D_800887C8[])(void *, void *, u8) = { NULL, func_150C5D0C };
