#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1E9A30.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_151BC794
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

s32 func_151BC580(void *arg0) {
    s32 *value_ptr = *(s32 **)((u8 *)arg0 + 0x40);
    s32 result = 1;

    if (*value_ptr == 0) {
        return 0;
    }
    return result;
}

void func_151BC5A4(void *arg0, void *arg1, u8 arg2) {
    s32 temp_v1;
    u8 *temp_v0;

    temp_v1 = *(s32 *)((u8 *)arg0 + 0x40);
    if (arg2 == 0) {
        if ((temp_v1 == *(s32 *)arg1) || (*(u8 *)((u8 *)arg1 + 4) == *(u8 *)((u8 *)arg0 + 0x44))) {
            func_1516972C(arg0);
        }
    } else {
        temp_v0 = (u8 *)arg0 + 0x40;
        if (arg2 == 0x2D) {
            if (*(s32 *)arg1 == *(s32 *)temp_v0) {
                *(s32 *)temp_v0 = *(s32 *)((u8 *)arg1 + 4);
                *(u8 *)(temp_v0 + 4) = *(u8 *)((u8 *)arg1 + 9);
            } else if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)temp_v0) {
                *(s32 *)temp_v0 = *(s32 *)arg1;
                *(u8 *)(temp_v0 + 4) = *(u8 *)((u8 *)arg1 + 8);
            }
        }
    }
}
typedef struct Game1E9A30Trail {
    Vec3f position;
    s16 lifetime;
    u8 alpha;
    u8 pad_F;
    f32 texture;
} Game1E9A30Trail;

extern s32 D_800BE9E4;

s32 func_151BC64C(u8 *actor) {
    Game1E9A30Trail *entries;
    Game1E9A30Trail *entry;
    s32 cursor;
    s16 lifetime;
    s32 opacity;

    entries = *(Game1E9A30Trail **)(actor + 0x94);
    if ((*(s8 *)(actor + 0x2C) < 2) && (*(u16 *)(actor + 0x1E) & 8)) {
        return 0;
    }
    cursor = *(s8 *)(actor + 0x2E);
    if (cursor != *(s8 *)(actor + 0x2D)) {
        do {
            cursor--;
            if (cursor < 0) {
                cursor = actor[0x25] - 1;
            }
            entry = &entries[cursor];
            entry->lifetime -= D_800BE9E4;
            lifetime = entry->lifetime;
            if (lifetime < 0) {
                if (cursor != *(s8 *)(actor + 0x2D)) {
                    do {
                        *(s8 *)(actor + 0x2D) += 1;
                        if (actor[0x25] == *(s8 *)(actor + 0x2D)) {
                            *(s8 *)(actor + 0x2D) = 0;
                        }
                        *(s8 *)(actor + 0x2C) -= 1;
                    } while (cursor != *(s8 *)(actor + 0x2D));
                }
            } else if (lifetime < 0xA) {
                opacity = lifetime * 0x19;
                if (opacity < entry->alpha) {
                    entry->alpha = opacity;
                }
            }
        } while (cursor != *(s8 *)(actor + 0x2D));
    }
    if (*(s8 *)(actor + 0x2C) > 0) {
        *(Vec3i *)(actor + 0x54) = *(Vec3i *)((u8 (*)[sizeof(Game1E9A30Trail)])entries)[*(s8 *)(actor + 0x2D)];
    } else {
        *(f32 *)(actor + 0x54) = 0.0f;
        *(f32 *)(actor + 0x58) = 0.0f;
        *(f32 *)(actor + 0x5C) = 0.0f;
    }
    return 1;
}
extern f32 D_800AA848;
extern f32 D_800AA84C;
extern f32 D_800BE9A4;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_151BC794 CURRENT (2670) */
s32 func_151BC794(u8 *arg0) {
    u8 *sp9C;
    s32 sp98;
    typedef struct { f32 x, y, z; } Point;
    Point delta;
    Point position;
    volatile f32 sp4C;
    f32 stepX;
    f32 stepY;
    f32 stepZ;
    f32 stepAngle;
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv0_2;
    f32 temp_fv1;
    f32 temp_fv1_2;
    f32 var_fa1;
    f32 var_ft4;
    s8 temp_v1;
    u8 *temp_a2;
    u8 *temp_t3;
    u8 *temp_v0;
    u8 *temp_v0_2;

    temp_a2 = (void *)(*(void **)((u8 *)arg0 + 0x98));
    sp98 = *(s32 *)((u8 *)arg0 + 0x94);
    temp_v0 = (void *)(*(void **)((u8 *)temp_a2 + 0));
    if ((*(s32 *)((u8 *)temp_v0 + 0) == 0) || (*(u8 *)((u8 *)temp_a2 + 4) != *(u8 *)((u8 *)temp_v0 + 0x3B))) {
        *(u16 *)((u8 *)arg0 + 0x1E) = (u16) (*(u16 *)((u8 *)arg0 + 0x1E) | 8);
        return 1;
    }
    *(f32 *)((u8 *)arg0 + 0x10) = (f32) *(f32 *)((u8 *)temp_v0 + 0x14);
    *(f32 *)((u8 *)arg0 + 0x14) = (f32) *(f32 *)((u8 *)temp_v0 + 0x18);
    *(f32 *)((u8 *)arg0 + 0x18) = (f32) *(f32 *)((u8 *)temp_v0 + 0x1C);
    delta.x = *(f32 *)((u8 *)arg0 + 0x10) - *(f32 *)((u8 *)temp_a2 + 8);
    delta.y = *(f32 *)((u8 *)arg0 + 0x14) - *(f32 *)((u8 *)temp_a2 + 0xC);
    sp9C = temp_a2;
    delta.z = *(f32 *)((u8 *)arg0 + 0x18) - *(f32 *)((u8 *)temp_a2 + 0x10);
    temp_fv0 = func_15143E64(&delta);
    *(f32 *)((u8 *)sp9C + 0x14) = (f32) (*(f32 *)((u8 *)sp9C + 0x14) + (temp_fv0 * D_800AA848 * D_800BE9A4));
    temp_fv1 = *(f32 *)((u8 *)sp9C + 0x14);
    *(f32 *)((u8 *)sp9C + 0x1C) = (f32) (*(f32 *)((u8 *)sp9C + 0x1C) + (temp_fv0 * D_800AA84C));
    sp4C = temp_fv1;
    if (temp_fv1 > 1.0f) {
        temp_t3 = (void *)(sp9C + 8);
        temp_fv0_2 = 1.0f / sp4C;
        position = *(Point *)temp_t3;
        var_ft4 = *(f32 *)((u8 *)sp9C + 0x18) + D_800BE9A4;
        temp_fv1_2 = *(f32 *)((u8 *)sp9C + 0x20);
        var_fa1 = temp_fv1_2;
        temp_fs0 = -(var_ft4 * temp_fv0_2);
        stepX = delta.x * temp_fv0_2;
        stepY = delta.y * temp_fv0_2;
        stepZ = delta.z * temp_fv0_2;
        stepAngle = (*(f32 *)((u8 *)sp9C + 0x1C) - temp_fv1_2) * temp_fv0_2;
        do {
            temp_v0_2 = (void *)((*(s8 *)((u8 *)arg0 + 0x2E) * 0x14) + sp98);
            *(Point *)temp_v0_2 = position;
            *(s16 *)((u8 *)temp_v0_2 + 0xC) = 0xC;
            *(s8 *)((u8 *)temp_v0_2 + 0xE) = 0x64;
            *(f32 *)((u8 *)temp_v0_2 + 0x10) = var_fa1;
            if (var_fa1 > 16384.0f) {
                do {
                    *(f32 *)((u8 *)temp_v0_2 + 0x10) = (f32) (*(f32 *)((u8 *)temp_v0_2 + 0x10) - 32768.0f);
                } while (*(f32 *)((u8 *)temp_v0_2 + 0x10) > 16384.0f);
            }
            *(s8 *)((u8 *)arg0 + 0x2E) = (s8) (*(s8 *)((u8 *)arg0 + 0x2E) + 1);
            if (*(u8 *)((u8 *)arg0 + 0x25) == *(s8 *)((u8 *)arg0 + 0x2E)) {
                *(s8 *)((u8 *)arg0 + 0x2E) = 0;
            }
            temp_v1 = *(s8 *)((u8 *)arg0 + 0x2D);
            *(s8 *)((u8 *)arg0 + 0x2C) = (s8) (*(s8 *)((u8 *)arg0 + 0x2C) + 1);
            if (temp_v1 == *(s8 *)((u8 *)arg0 + 0x2E)) {
                *(s8 *)((u8 *)arg0 + 0x2D) = (s8) (temp_v1 + 1);
                if (*(u8 *)((u8 *)arg0 + 0x25) == *(s8 *)((u8 *)arg0 + 0x2D)) {
                    *(s8 *)((u8 *)arg0 + 0x2D) = 0;
                }
                *(s8 *)((u8 *)arg0 + 0x2C) = (s8) (*(s8 *)((u8 *)arg0 + 0x2C) - 1);
            }
            var_fa1 += stepAngle;
            position.x += stepX;
            position.y += stepY;
            var_ft4 += temp_fs0;
            position.z += stepZ;
            *(f32 *)((u8 *)sp9C + 0x14) = (f32) (*(f32 *)((u8 *)sp9C + 0x14) - 1.0f);
        } while (*(f32 *)((u8 *)sp9C + 0x14) > 1.0f);
        *(Point *)temp_t3 = position;
        *(f32 *)((u8 *)sp9C + 0x20) = var_fa1;
        *(f32 *)((u8 *)sp9C + 0x18) = var_ft4;
    }
    return 1;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_151BC794 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1E9A30/func_151BC794.s")
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_151D5D60(void *, s16, s32, void **, u8 *);
s32 func_15144B34(s32);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern u8 D_80090CD4[];
extern s32 D_800A4AC8[][2];
extern s32 D_800D2C9C;

Gfx *func_151BCA90(u8 *arg0, Gfx *arg1, s16 arg2) {
    Vtx_t *vtx;
    Game1E9A30Trail *records;
    Vec3f *camera;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    s32 index;
    s32 previous;
    f32 lengthSquared;
    f32 scale;
    f32 nextTexture;
    f32 curTexture;
    s32 curAlpha;
    s32 nextAlpha;

    if (*(s8 *)(arg0 + 0x2C) >= 2) {
        func_151D5D60(arg0 + 0x84, arg2, (arg0[0x25] * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            records = *(Game1E9A30Trail **)(arg0 + 0x94);
            camera = (Vec3f *)func_15144B34(arg2);
            flag = 1;
            arg1 = (Gfx *)func_15142E24((s32)arg1, (s32)D_80090CD4, 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            arg1 = func_15142C10(arg1, 0xFF, 0xFF, 0xFF, 0xFF, &flag);
            arg1 = func_1513F4E4(arg1, 0x4E, &flag);
            arg1 = func_15142B7C(arg1, 0x200005, 0x1F0600);
            arg1 = func_15142FBC(arg1, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[3][0] | D_800A4AC8[3][1], &flag);
            if (*(u16 *)(arg0 + 0x1E) & 2) {
                index = *(s8 *)(arg0 + 0x2E) - 1;
                if (index < 0) {
                    index = arg0[0x25] - 1;
                }
                cur = *(Vec3f *)(arg0 + 0x10);
                curAlpha = 0x80;
                curTexture = 0.0f;
            } else {
                previous = *(s8 *)(arg0 + 0x2E) - 1;
                if (previous < 0) {
                    previous = arg0[0x25] - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = arg0[0x25] - 1;
                }
                cur = records[previous].position;
                curAlpha = records[previous].alpha;
                curTexture = records[previous].texture;
            }
            next = records[index].position;
            nextAlpha = records[index].alpha;
            nextTexture = records[index].texture;
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                scale = 35.0f / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = curTexture;
            vtx->tc[1] = 0x7FF;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    scale = 35.0f / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = nextTexture;
                vtx->tc[1] = 0x7FF;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(arg1++, vtx - 4, 4, 0);
                gSP1Triangle(arg1++, 0, 1, 2, 0);
                gSP1Triangle(arg1++, 1, 3, 2, 0);
                previous = index;
                index--;
                if (index < 0) {
                    index = arg0[0x25] - 1;
                }
                if (previous != *(s8 *)(arg0 + 0x2D)) {
                    cur = next;
                    next = records[index].position;
                    nextAlpha = records[index].alpha;
                    nextTexture = records[index].texture;
                }
            } while (previous != *(s8 *)(arg0 + 0x2D));
        }
    }
    return arg1;
}
void func_151BD21C(void *arg0, void *arg1, u8 arg2) {
    void *target;
    s32 current;
    s32 value;

    target = *(void **)((u8 *)arg0 + 0x98);
    current = *(s32 *)target;
    if (arg2 == 0) {
        if (current == *(s32 *)arg1 || *(u8 *)((u8 *)target + 4) == *(u8 *)((u8 *)arg1 + 4)) {
            u16 *flags = (u16 *)((u8 *)arg0 + 0x1E);

            *(s8 *)((u8 *)arg0 + 0x30) = 0;
            *flags |= 8;
        }
    } else if (arg2 == 0x2D) {
        value = *(s32 *)arg1;
        if (value == *(s32 *)target) {
            *(s32 *)target = *(s32 *)((u8 *)arg1 + 4);
            *(u8 *)((u8 *)target + 4) = *(u8 *)((u8 *)arg1 + 9);
            return;
        }
        if (*(s32 *)((u8 *)arg1 + 4) == *(s32 *)target) {
            *(s32 *)target = value;
            *(u8 *)((u8 *)target + 4) = *(u8 *)((u8 *)arg1 + 8);
        }
    }
}
s32 func_151BD2BC(void *arg0) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0x28);
    if (*(s32 *)((u8 *)temp_v0 + 0) == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg0 + 0x2C) != *(u8 *)((u8 *)temp_v0 + 0x3B)) {
        return 0;
    }
    return 1;
}
typedef struct {
    s16 copyValue;
    u8 pad02[2];
    u8 id;
    u8 pad05[3];
    void *object;
    s8 active;
    u8 pad0D[3];
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;
    f32 z2;
    s8 field28;
    u8 pad29;
    s16 field2A;
    s16 field2C;
    s16 field2E;
    u8 pad30[2];
    s8 field32;
    s8 field33;
    s8 field34;
    u8 pad35[3];
    f32 scale;
    s8 field3C;
    s8 field3D;
    u8 pad3E[2];
} Game1E9A30Spawn;

void *func_10022EC0(void *, const void *, u32);
void *func_15134DAC(void *, s32);
extern f32 D_800AA850;

void func_151BD2F8(void *arg0, s32 arg1, s32 arg2) {
    Game1E9A30Spawn spawn;
    void *result;

    if (arg0 != 0) {
        spawn.id = *(u8 *)((u8 *)arg0 + 0x3B);
        spawn.object = arg0;
        spawn.active = 1;
        spawn.x1 = 31.0f;
        spawn.y1 = -34.0f;
        spawn.z1 = -117.0f;
        spawn.x2 = 35.0f;
        spawn.y2 = -24.0f;
        spawn.z2 = -182.0f;
        spawn.scale = D_800AA850;
        spawn.field28 = 0;
        spawn.field2A = 0x32;
        spawn.field2C = 0x64;
        spawn.field2E = 0x12C;
        spawn.field32 = 4;
        spawn.field33 = 4;
        spawn.field34 = 3;
        spawn.field3C = 5;
        spawn.field3D = -1;
        spawn.copyValue = 0;
        result = func_15134DAC(&spawn.id, 2);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x80, &spawn.copyValue, 2);
        }
        spawn.x1 = -spawn.x1;
        spawn.x2 = -spawn.x2;
        result = func_15134DAC(&spawn.id, 2);
        if (result != 0) {
            func_10022EC0((u8 *)result + 0x80, &spawn.copyValue, 2);
        }
    }
}
s32 func_151BD42C(u8 *arg0) {
    *(s16 *)(arg0 + 0x80) = 0;
    return 1;
}
typedef struct Game1E9A30Particle {
    s32 flags, zero4;
    s16 texture, lifetime;
    s32 zeroC, zero10;
    u8 red, green, blue, alpha0, red1, green1, blue1;
    u8 alpha, maximum, kind;
    s16 duration, period, field22;
    f32 field24, width, height;
    f32 x, y, z;
    f32 originX, originY, originZ;
    f32 vx, vy, vz, rotation;
    s32 mode, unused5C;
    s8 field60, field61, field62, field63, field64, field65;
    u8 pad66[0xA];
} Game1E9A30Particle;

typedef struct Game1E9A30Owner {
    void *object;
    u8 id;
} Game1E9A30Owner;

void *func_15130374(void *, u8, s32, u8, s32);
f32 func_150ADA68(void);
extern f32 D_800AA854, D_800AA858, D_800AA85C;

typedef struct Game1E9A30BurstActor {
    s32 unk_00;
    u8 unk_04[0x10];
    Vec3f unk_14;
    u8 unk_20[0x1B];
    u8 unk_3B;
    u8 unk_3C[0x38];
    u8 unk_74;
    u8 unk_75[0x15F];
    s32 unk_1D4;
    u8 unk_1D8[0x154];
} Game1E9A30BurstActor;

typedef struct Game1E9A30Emitter {
    u8 pad00;
    u8 field01;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[0xF];
    Game1E9A30BurstActor *owner;
    u8 pad20[0x54];
    f32 scale;
} Game1E9A30Emitter;

typedef struct Game1E9A30Spawned {
    u8 unk_00[0xA8];
    f32 unk_A8;
    u8 unk_AC[4];
    Game1E9A30Owner unk_B0;
} Game1E9A30Spawned;

void func_151BD43C(Vec3f *arg0, Vec3f *arg1, s32 arg2, s32 arg3, f32 arg4, Game1E9A30Emitter *arg5) {
    Game1E9A30Particle particle;
    f32 scale;
    Game1E9A30Spawned *spawned;
    Game1E9A30Owner owner;
    // RULE-EXCEPTION: once-used copy, obj holds arg5->owner in $v0 at 0x151BD460 (lw $v0,0x1C($s0)) and its home sizes the 0xB8 frame; reading arg5->owner directly scores 895 with frame 0xB0
    Game1E9A30BurstActor *obj = arg5->owner;

    if ((obj->unk_74 & 0xF) != 0xF) {
        particle.kind = 0x29;
        particle.texture = 0xE03;
        particle.flags = 0x200005;
        particle.zero4 = 0;
        particle.zeroC = 0;
        particle.zero10 = 0;
        particle.rotation = (func_150ADA68() * 251.0f + 44.0f) * D_800AA854;
        particle.duration = 0x14;
        particle.period = 0xC;
        particle.mode = ((func_150ADA20() & 1) ? 0x40 : 0) | (((func_150ADA20() & 1) ? 0x80 : 0) | 7) | 0x8000 | 0x4000 | 0x1000 | 0x800 | 0x400 | 0x200;
        particle.field60 = 3;
        particle.field61 = 3;
        particle.field63 = -1;
        particle.field64 = -1;
        particle.field65 = 7;
        particle.field22 = 0x22;
        particle.red = 0xDD;
        particle.green = 0xD3;
        particle.blue = 0xCD;
        particle.alpha0 = 0xFF;
        particle.red1 = 0x57;
        particle.green1 = 0x55;
        particle.blue1 = 0x5A;
        scale = D_800AA858;
        particle.field24 = D_800AA85C;
        particle.alpha = func_150ADA20() % 156U + 0x64;
        particle.maximum = 0xFF;
        particle.lifetime = func_150ADA20() % 18U + 0x19;
        particle.width = particle.height = func_150ADA68() * 53.0f + 49.0f;
        particle.vx = (arg1->x - arg0->x) * arg5->scale;
        particle.vy = (arg1->y - arg0->y) * arg5->scale;
        particle.vz = (arg1->z - arg0->z) * arg5->scale;
        particle.x = arg0->x - arg5->owner->unk_14.x;
        particle.y = arg0->y - arg5->owner->unk_14.y;
        particle.z = arg0->z - arg5->owner->unk_14.z;
        particle.x += particle.vx * arg4;
        particle.y += particle.vy * arg4;
        particle.z += particle.vz * arg4;
        owner.object = arg5->owner;
        owner.id = arg5->owner->unk_3B;
        particle.field62 = 0x13;
        particle.originX = arg5->owner->unk_14.x;
        particle.originY = arg5->owner->unk_14.y;
        particle.originZ = arg5->owner->unk_14.z;
        spawned = func_15130374(&particle, 1, 0x10, arg5->field0C, arg5->field01);
        if (spawned != NULL) {
            func_10022EC0(&spawned->unk_A8, &scale, 4);
            func_10022EC0(&spawned->unk_B0, &owner, 8);
        }
    }
}
extern f32 D_800AA860;
extern f32 D_800AA864;
extern s32 D_800BE9E4;

f32 func_151BD750(void *arg0) {
    s16 temp_v0;
    f32 result;

    temp_v0 = *(s16 *)((u8 *)arg0 + 0x80);
    result = (((f32) temp_v0 * 2) * D_800AA860) + D_800AA864;
    *(s16 *)((u8 *)arg0 + 0x80) = (s16) (temp_v0 + D_800BE9E4);
    return result;
}
/* Call context: func_1513170C: unique active project prototype */
s32 func_1513170C(u8 *, s32);

void func_151BD79C(u8 *arg0, s32 arg1) {
    void *temp_v0;

    temp_v0 = *(void **)((u8 *)arg0 + 0xB0);
    if ((*(s32 *)((u8 *)temp_v0 + 0) != 0) && (*(u8 *)((u8 *)temp_v0 + 4) != 0xFF)) {
        *(f32 *)((u8 *)arg0 + 0x4C) = (f32) *(f32 *)((u8 *)temp_v0 + 0x14);
        *(f32 *)((u8 *)arg0 + 0x50) = (f32) *(f32 *)((u8 *)temp_v0 + 0x18);
        *(f32 *)((u8 *)arg0 + 0x54) = (f32) *(f32 *)((u8 *)temp_v0 + 0x1C);
    }
    func_1513170C(arg0, arg1);
}

void func_151BD7F4(void *arg0) {
    struct {
        void *sp18;
        u8 sp1C;
    } sp;

    sp.sp18 = arg0;
    sp.sp1C = *(u8 *)((u8 *)arg0 + 0x3B);
    func_151494E0(&sp, 0x3B);
}
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
s32 func_151407D0(void *, u32, void *, u8, u8, u8, u8, s8, u8, s32);
extern u8 D_800A4AA0[];
extern Vec3f D_800A5480;

typedef struct Game1E9A30BurstData {
    void *owner;
    u8 id;
    u8 pad05[3];
    struct Game1E9A30SparkObject *sparks[2];
    struct Game1E9A30GlowObject *glows[2];
} Game1E9A30BurstData;

typedef struct Game1E9A30BurstSpark {
    void *owner;
    u8 id;
    u8 index;
    u8 pad06[2];
    f32 field08;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    void *object;
    f32 field54;
    u8 field58;
    u8 pad59[3];
} Game1E9A30BurstSpark;

typedef struct Game1E9A30BurstEffect {
    u8 kind;
    u8 mode;
    s16 flags;
    s16 lifetime;
    u8 pad06[2];
    s32 field08;
    s32 field0C;
    u8 color[4];
    f32 field14;
    f32 field18;
    Vec3f field1C;
    Vec3f field28;
    f32 field34;
    f32 field38;
    f32 field3C;
    s32 field40;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[0xB];
} Game1E9A30BurstEffect;

typedef struct Game1E9A30BurstGlowShape {
    f32 field00;
    f32 field04;
    f32 field08;
    f32 field0C;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    s32 field24;
    s32 field28;
    s32 field2C;
    s32 field30;
    s32 field34;
    s32 field38;
    s32 field3C;
    s32 field40;
    s32 field44;
    f32 field48;
    s16 field4C;
    s16 field4E;
    s16 field50;
    s16 field52;
    u8 field54;
    u8 field55;
    u8 field56;
    u8 field57;
    u8 field58;
    s8 field59;
    u8 pad5A[2];
} Game1E9A30BurstGlowShape;

typedef struct Game1E9A30BurstGlow {
    s16 field00;
    u8 pad02[2];
    f32 field04;
    void *object;
    u8 index;
    u8 pad0D[3];
    void *owner;
    u8 id;
    u8 pad15[3];
} Game1E9A30BurstGlow;

void func_151BD828(u8 *arg0, u8 arg1, s32 arg2) {
    void *object;
    Game1E9A30BurstData burst;
    Game1E9A30BurstData *data;

    burst.owner = arg0;
    burst.id = arg0[0x3B];
    burst.sparks[0] = 0;
    burst.sparks[1] = 0;
    burst.glows[0] = 0;
    burst.glows[1] = 0;
    object = func_15149130(0x12C, -1, 0x40, -1, 0, 0x33, 0x18, arg1, arg2);
    if (object != NULL) {
        data = (Game1E9A30BurstData *)((u8 *)object + 0x28);
        func_10022EC0(data, &burst, sizeof(burst));
        {
            Game1E9A30BurstSpark spark;
            Game1E9A30BurstEffect sparkEffect;

            spark.field58 = 0;
            spark.field54 = (*(f32 *)(arg0 + 0x150) + *(f32 *)(arg0 + 0x14C)) * 0.5f;
            spark.owner = arg0;
            spark.id = arg0[0x3B];
            spark.field08 = 15.045272f;
            spark.field10 = 5.8676558f;
            spark.field18 = 12.111444f;
            spark.field0C = 0.396174f;
            spark.field24 = 0.0f;
            spark.field28 = 0.0f;
            spark.field38 = 0.0f;
            sparkEffect.field14 = 0.0f;
            sparkEffect.field18 = 0.0f;
            spark.field3C = 0.0f;
            spark.field48 = 1.0f;
            spark.field40 = 1.0f;
            spark.field4C = 1.0f;
            spark.field44 = 1.0f;
            spark.object = object;
            sparkEffect.kind = 0x5F;
            sparkEffect.mode = 8;
            sparkEffect.flags = 0x2203;
            sparkEffect.lifetime = 0x12C;
            sparkEffect.field08 = 0;
            sparkEffect.field0C = 0;
            sparkEffect.color[0] = 0xFF;
            sparkEffect.color[1] = 0xFF;
            sparkEffect.color[2] = 0xFF;
            sparkEffect.color[3] = 0xFF;
            spark.field14 = 0.1042563f;
            spark.field20 = 0.5197371f;
            spark.field1C = 0.34404588f;
            spark.field2C = 160.0f;
            spark.field30 = 95.0f;
            spark.field34 = 207.5f;
            sparkEffect.field1C = D_800A5480;
            sparkEffect.field28 = D_800A5480;
            sparkEffect.field34 = 1.0f;
            sparkEffect.field38 = 1.0f;
            sparkEffect.field3C = 1.0f;
            sparkEffect.field40 = 0x40EC0000;
            sparkEffect.field44 = 0;
            sparkEffect.field45 = 0xFF;
            sparkEffect.field46 = 0;
            sparkEffect.field47 = 7;
            sparkEffect.field48 = 0;
            for (spark.index = 0; spark.index < 2; spark.index++) {
                data->sparks[spark.index] = func_1513D2F0(&sparkEffect, D_800A4AA0, 0, 0x25, 0, 0x1D,
                    ((func_150ADA20() & 1) ? 2 : 0) + 1, 0, 0, 0x5C, arg1, arg2);
                if (data->sparks[spark.index] != 0) {
                    func_10022EC0((u8 *)data->sparks[spark.index] + 0x110, &spark, sizeof(spark));
                }
            }
        }
        {
            Game1E9A30BurstGlowShape shape;
            Game1E9A30BurstEffect glowEffect;
            Game1E9A30BurstGlow glow;

            glow.field00 = 0;
            glow.field04 = 1.0f;
            glow.owner = arg0;
            glow.object = object;
            glow.id = arg0[0x3B];
            shape.field00 = 50.3f;
            shape.field04 = 50.3f;
            shape.field08 = 30.9f;
            shape.field0C = 30.9f;
            shape.field10 = 0.1f;
            shape.field14 = 0.1f;
            shape.field1C = 0.7f;
            shape.field20 = 0.000001f;
            shape.field24 = -1;
            shape.field34 = -1;
            shape.field28 = -1;
            shape.field38 = -1;
            shape.field2C = -1;
            shape.field3C = -1;
            shape.field30 = -1;
            shape.field40 = -1;
            shape.field18 = 1.0f;
            shape.field44 = 0;
            shape.field48 = 1.0f;
            shape.field4C = 0;
            shape.field4E = 0;
            shape.field50 = 0;
            shape.field52 = 0;
            shape.field54 = 0;
            shape.field55 = 0;
            shape.field56 = 0;
            shape.field57 = 0;
            shape.field58 = 0xF;
            shape.field59 = -1;
            glowEffect.kind = 0x60;
            glowEffect.mode = 3;
            glowEffect.flags = 0x2203;
            glowEffect.lifetime = 0x12C;
            glowEffect.field08 = 0;
            glowEffect.field0C = 0;
            glowEffect.color[0] = 0xFF;
            glowEffect.color[1] = 0xFF;
            glowEffect.color[2] = 0xFF;
            glowEffect.color[3] = 0xFF;
            glowEffect.field14 = 100.0f;
            glowEffect.field18 = 100.0f;
            glowEffect.field1C = D_800A5480;
            glowEffect.field28 = D_800A5480;
            glowEffect.field34 = 1.0f;
            glowEffect.field38 = 1.0f;
            glowEffect.field3C = 1.0f;
            glowEffect.field40 = 0xCD2002;
            glowEffect.field44 = 0xFF;
            glowEffect.field45 = 0xFF;
            glowEffect.field46 = 0;
            glowEffect.field47 = 7;
            glowEffect.field48 = 0;
            glowEffect.field4C = 0xFF;
            for (glow.index = 0; glow.index < 2; glow.index++) {
                data->glows[glow.index] = (void *)func_151407D0(&shape, 0x78, &glowEffect, 0, 0x2A, 0, 0, -1, arg1, arg2);
                if (data->glows[glow.index] != 0) {
                    func_10022EC0((u8 *)data->glows[glow.index] + 0x170, &glow, sizeof(glow));
                }
            }
        }
    }
}

typedef struct Game1E9A30BurstObject {
    u8 unk_00[0xE];
    s16 unk_0E;
    u8 unk_10[0x18];
    Game1E9A30BurstData data;
} Game1E9A30BurstObject;

typedef struct Game1E9A30SparkObject {
    u8 unk_00[0x34];
    Vec3f unk_34;
    Vec3f unk_40;
    u8 unk_4C[0xC4];
    Game1E9A30BurstSpark spark;
} Game1E9A30SparkObject;

typedef struct Game1E9A30GlowObject {
    u8 unk_00[0x34];
    Vec3f unk_34;
    Vec3f unk_40;
    u8 unk_4C[0xC];
    s32 unk_58;
    u8 unk_5C[0x114];
    Game1E9A30BurstGlow glow;
} Game1E9A30GlowObject;

void func_15145EA4(f32 **, f32 **, s32, s32);
extern Vec3f D_800AA778, D_800AA784, D_800AA790, D_800AA79C;
extern u16 **D_800BE728;
extern Game1E9A30BurstActor D_800CC2D0[];

void func_151BDD8C(Game1E9A30BurstObject *arg0) {
    Game1E9A30BurstData *data = &arg0->data;
    Game1E9A30BurstActor *owner = data->owner;

    if ((owner->unk_00 == 0) || (owner->unk_3B != data->id)) {
        arg0->unk_0E = -1;
        return;
    }
    if ((owner->unk_1D4 != 0) && ((owner->unk_74 & 0xF) != 0xF)) {
        Vec3f starts[2];
        Vec3f ends[2];
        u8 i;
        Vec3f *inputs[4];
        Vec3f *outputs[4];

        inputs[0] = &D_800AA778;
        inputs[1] = &D_800AA784;
        inputs[2] = &D_800AA790;
        inputs[3] = &D_800AA79C;
        outputs[0] = &starts[0];
        outputs[1] = &starts[1];
        outputs[2] = &ends[0];
        outputs[3] = &ends[1];
        func_15145EA4((f32 **)inputs, (f32 **)outputs, owner->unk_1D4 + 0x40, 4);
        for (i = 0; i < 2; i++) {
            if (data->sparks[i] != NULL) {
                Game1E9A30SparkObject *sparkObject = data->sparks[i];

                sparkObject->spark.field58 |= 1;
                sparkObject->unk_34 = starts[i];
                sparkObject->unk_40 = ends[i];
            }
            if (data->glows[i] != NULL) {
                Game1E9A30GlowObject *glowObject = data->glows[i];

                glowObject->unk_58 |= 2;
                glowObject->unk_58 &= ~4;
                glowObject->unk_34 = starts[i];
                glowObject->unk_40 = ends[i];
            }
        }
    } else {
        u8 i;

        for (i = 0; i < 2; i++) {
            if (data->sparks[i] != NULL) {
                Game1E9A30BurstSpark *spark = &data->sparks[i]->spark;

                spark->field58 &= ~1;
            }
            if (data->glows[i] != NULL) {
                data->glows[i]->unk_58 &= ~2;
            }
        }
    }
    {
        s32 player = owner - D_800CC2D0;

        if (player < 4) {
            u8 i;

            for (i = 0; i < 2; i++) {
                if (data->sparks[i] != NULL) {
                    Game1E9A30BurstSpark *spark = &data->sparks[i]->spark;

                    if (*D_800BE728[(u8)player] & 0x8000) {
                        spark->field48 = 6.0f;
                        spark->field4C = 21.0f;
                    } else {
                        spark->field48 = 3.0f;
                        spark->field4C = 8.0f;
                    }
                }
                if (data->glows[i] != NULL) {
                    Game1E9A30BurstGlow *glow = &data->glows[i]->glow;

                    if (*D_800BE728[(u8)player] & 0x8000) {
                        glow->field04 = 1.5f;
                    } else {
                        glow->field04 = 1.0f;
                    }
                }
            }
        }
    }
}
void func_15169850(s32, u8, s32, s32, s32);

void func_151BE0AC(void *arg0, void *arg1, u8 arg2) {
    u8 *temp_a2;

    temp_a2 = (u8 *)arg0 + 0x28;
    if (arg2 == 0x3B) {
        if (*(s32 *)temp_a2 == *(s32 *)arg1) {
            goto hit;
        }
        if (temp_a2[4] == ((u8 *)arg1)[4]) {
        hit:
            func_1516972C(arg0);
        }
    } else {
        func_15169850((s32) arg1, arg2, (s32) temp_a2, (s32) (temp_a2 + 4), (s32) arg0);
    }
}

void func_151BE138(u8 *arg0) {
    void **sub;

    sub = (void **)(arg0 + 0x28);
    if (sub[2] != NULL) {
        func_1516972C(sub[2]);
    }
    if (sub[3] != NULL) {
        func_1516972C(sub[3]);
    }
    if (sub[4] != NULL) {
        func_1516972C(sub[4]);
    }
    if (sub[5] != NULL) {
        func_1516972C(sub[5]);
    }
}
void func_151BE138(u8 *arg0);

void func_151BE1B8(void *arg0) {
    func_151BE138(arg0);
    func_1514933C(arg0);
}
void func_151BE1E4(void *arg0) {
    func_151BE138(arg0);
    func_15149368(arg0);
}
