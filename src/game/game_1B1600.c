#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "game_vec.h"

/*
 * Reviewed source unit: src/game/game_1B1600.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_clipping_resource_families.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15186794
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game184150Matrix {
    f32 values[16];
} Game184150Matrix;

typedef struct Game184DF0Actor {
    s32 active;
    u8 unk_4;
    u8 unk_5[0xF];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x45];
    u8 field_65;
    u8 field_66;
    u8 pad67[0xD];
    u8 field_74;
    u8 pad75[0xF];
    u16 field_84;
    u8 pad86[0x46];
    s16 field_CC;
    u8 padCE[0x55];
    u8 field_123;
    u8 field_124;
    u8 pad125[2];
    u8 field_127;
    u8 pad128[0x24];
    f32 scaleXZ;
    f32 scaleY;
    u8 pad154[0x74];
    u8 field_1C8;
    u8 pad1C9[0xB];
    Game184150Matrix *matrices;
    u8 pad1D8[5];
    u8 field_1DD;
    u8 pad1DE[0xEA];
    u8 field_2C8;
    u8 pad2C9[0x53];
    struct Game1B1600Owner *owner;
    u8 pad320[0xC];
} Game184DF0Actor;

extern Game184DF0Actor D_800CC2D0[];
extern u8 D_800C3E90;
typedef struct Game1B1600Model {
    u8 unk_0[0xE];
    u16 radius;
    s16 height;
    u8 unk_12[8];
    s16 unk_1A;
    s16 unk_1C;
    s16 unk_1E;
} Game1B1600Model;

extern Game1B1600Model *D_800D1C90[];

s32 func_15184150(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3) {
    s32 kind;
    Game184DF0Actor *actor;
    s32 count;
    s32 i;
    f32 x;
    f32 y;
    f32 z;

    actor = &D_800CC2D0[arg0];
    kind = actor->unk_4;
    *arg3 = 0.0f;
    *arg2 = 0.0f;
    *arg1 = 0.0f;
    if (actor->matrices == NULL || D_800C3E90 != 0) {
        return 0;
    }
    count = func_1502DB20(kind);
    for (i = 0; i < count; i++) {
        // RULE-EXCEPTION: copy of actor->matrices, the reference reloads lw $v1,0x1D4($t0) once per iteration (0x15184200, 0x151842AC) and indexes from it; indexing actor->matrices directly scores 220 with frame 0x38
        Game184150Matrix *matrices = actor->matrices;

        // RULE-EXCEPTION: in-place update, x/y/z hold the matrix translation and are then reduced in place (0x1518421C sub.s $f0,$f0,$f4 subtracts into the loaded register); the joined subtraction scores 140
        x = matrices[i].values[12];
        y = matrices[i].values[13];
        z = matrices[i].values[14];
        x -= actor->x;
        y -= actor->y;
        z -= actor->z;
        if (x < 0.0f) {
            x = -x;
        }
        if (*arg1 < x) {
            *arg1 = x;
        }
        if (y < 0.0f) {
            y = -y;
        }
        if (*arg2 < y) {
            *arg2 = y;
        }
        if (z < 0.0f) {
            z = -z;
        }
        if (*arg3 < z) {
            *arg3 = z;
        }
    }
    if (*arg1 == 0.0f || *arg2 == 0.0f || *arg3 == 0.0f) {
        // RULE-EXCEPTION: reuse, x and y (loop distances) hold the converted size and the radius (0x15184314 cvt.s.w $fv0; 0x15184318 mul.s $fv1; 0x1518434C cvt.s.w $fv0 again); fresh locals score 125, the 17 other x/y/z assignments 10-35
        x = D_800D1C90[actor->unk_4]->unk_1A;
        y = actor->scaleXZ * x;
        *arg3 = y;
        *arg1 = y;
        x = D_800D1C90[actor->unk_4]->unk_1C + D_800D1C90[actor->unk_4]->unk_1E;
        *arg2 = actor->scaleY * x;
    }
    // RULE-EXCEPTION: falling off the end, the reference leaves $v0 unset on this path (0x151842E4 bc1fl to the epilogue) while the early exit sets it (0x151841C4 or $v0,$zero,$zero); the void form scores 1465
}
typedef struct Game184368Light {
    struct Game184368Light *next;
    u8 unk_4;
    u8 unk_5[4];
    u8 unk_9;
    u8 unk_A[4];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_14[0x20];
} Game184368Light;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15047390(f32 *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_15047F00(void *, void *, f32, f32, f32, f32, f32);
f32 func_150484A0(f32, f32);
void func_150A7790(void *, s32);
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150A7A48(void *, void *, void *);
void func_150A7CB0(void *, f32, f32, f32);
f32 func_150AD930(void *);
s32 func_150AD9A0(s32, s32, s32);
extern s8 D_8008D3F8[8][3];
extern u8 D_800BE9C0;
extern f32 D_800D3680;
extern f32 D_800D3684;
extern f32 D_800D3688;
extern f32 D_800D368C;
extern s32 D_800DBFF4;
extern Game184368Light *D_800DCD78;
extern f32 D_800DDFB0[][3];
extern f32 D_800DE010[3];
extern f32 D_800DE028;
extern f32 D_800DE02C;
extern s32 D_800DE034;
extern s32 D_800DE038;
extern f32 D_800DE03C;
extern u8 D_800DE040;
extern u8 D_800DE048[];
extern s32 D_800DF088;
extern u16 D_800DF0D0[];
extern u8 D_800DF0E1;
extern Game184150Matrix D_800DF0F8[];
extern u8 D_800DF2F8[];
extern f32 D_800DF6F8;

f32 func_15184368(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    Vec3f delta;
    f32 pos[3];
    f32 target[3];
    f32 sx;
    f32 sy;
    f32 sz;
    f32 maxX;
    f32 maxY;
    f32 maxZ;
    f32 best;
    f32 scale;
    s32 i;
    f32 m[16];
    f32 m2[16];
    f32 minY;
    s32 done;
    f32 dist;
    Game184368Light *light;
    f32 lp[3];
    s32 count;
    f32 s;
    f32 ratio;
    f32 elem;

    done = 0;
    best = 5000.0f;
    pos[0] = D_800CC2D0[arg0].x;
    pos[1] = D_800CC2D0[arg0].y;
    pos[2] = D_800CC2D0[arg0].z;
    scale = 2.0f;
    count = 0;
    if (D_800DE034 == 0) {
        for (light = D_800DCD78; light != NULL; light = light->next) {
            if (light->unk_4 == 0 && light->unk_9 == 0) {
                lp[0] = light->x;
                lp[1] = light->y;
                lp[2] = light->z;
                dist = func_150AD9A0(lp[0] - pos[0], lp[1] - pos[1], lp[2] - pos[2]);
                if (dist < best && arg5 < dist) {
                    best = dist;
                    count++;
                    target[0] = lp[0];
                    target[1] = lp[1];
                    target[2] = lp[2];
                }
            }
        }
    }
    if (count == 0) {
        if (arg5 != 0.0f) {
            return 0.0f;
        }
        if (D_800DE010[1] <= 0.0f) {
            D_800DE010[0] = 100.0f;
            D_800DE010[1] = 600.0f;
            D_800DE010[2] = -200.0f;
        }
        best = 1.0f;
        target[0] = pos[0] + D_800DE010[0] * D_800DE03C;
        target[1] = pos[1] + D_800DE010[1] * D_800DE03C;
        target[2] = pos[2] + D_800DE010[2] * D_800DE03C;
    }
    if (D_800DBFF4 != 0 || D_800DE038 >= 2) {
        D_800DDFB0[arg1][0] = target[0];
        D_800DDFB0[arg1][1] = target[1];
        D_800DDFB0[arg1][2] = target[2];
    } else {
        D_800DDFB0[arg1][0] += (target[0] - D_800DDFB0[arg1][0]) * 0.3f;
        D_800DDFB0[arg1][1] += (target[1] - D_800DDFB0[arg1][1]) * 0.3f;
        D_800DDFB0[arg1][2] += (target[2] - D_800DDFB0[arg1][2]) * 0.3f;
    }
    func_15048F90(pos, D_800DDFB0[arg1], &delta);
    D_800DF6F8 = func_150AD930(&delta);
    if (D_800DF6F8 < 200.0f) {
        f32 x;

        s = 200.0f / D_800DF6F8;
        D_800DF6F8 = 200.0f;
        x = delta.x * s;
        D_800DDFB0[arg1][0] += x - delta.x;
        delta.x = x;
        D_800DDFB0[arg1][1] += delta.y * s - delta.y;
        delta.y *= s;
        D_800DDFB0[arg1][2] += delta.z * s - delta.z;
        delta.z *= s;
    }
    if (D_800DE040 != 0) {
        minY = sqrtf(delta.x * delta.x + delta.z * delta.z) * 0.57735f;
        if (minY < 10.0f) {
            minY = 10.0f;
        }
    } else {
        minY = 10.0f;
    }
    if (delta.y < minY) {
        D_800DDFB0[arg1][1] += minY - delta.y;
        delta.y = minY;
        dist = func_150AD9A0(delta.x, delta.y, delta.z);
        ratio = D_800DF6F8 / dist;
        D_800DF6F8 = dist;
        D_800DDFB0[arg1][0] += delta.x * ratio - delta.x;
        D_800DDFB0[arg1][1] += delta.y * ratio - delta.y;
        D_800DDFB0[arg1][2] += delta.z * ratio - delta.z;
    }
    if (5000.0f * D_800DE03C < D_800DF6F8) {
        D_800D3688 = 0.0f;
        D_800D368C = D_800D3688;
        return 0.0f;
    }
    if (D_800DF0E1 != 0) {
        arg3 *= 0.25f;
        D_800D3688 = -(D_800DE028 * D_800DE03C * 0.5f) - D_800DF6F8;
    } else {
        D_800D3688 = -D_800DE028 * D_800DE03C - D_800DF6F8;
    }
    func_15047390(D_800DF0F8[arg1].values, D_800DDFB0[arg1][0], D_800DDFB0[arg1][1], D_800DDFB0[arg1][2], pos[0], pos[1], pos[2], 0.0f, 1.0f, 0.0f);
    maxY = 0.0f;
    maxX = 0.0f;
    maxZ = -1000000.0f;
    for (i = 0; i < 8; i++) {
        func_150A7960(&D_800DF0F8[arg1], pos[0] + D_8008D3F8[i][0] * arg2, pos[1] + D_8008D3F8[i][1] * arg3, pos[2] + D_8008D3F8[i][2] * arg4, &sx, &sy, &sz);
        if (sz == 0.0f) {
            sz = 0.0001f;
        }
        sx /= sz;
        sy /= sz;
        if (sx < 0.0f) {
            sx = -sx;
        }
        if (maxX < sx) {
            maxX = sx;
        }
        if (sy < 0.0f) {
            sy = -sy;
        }
        if (maxY < sy) {
            maxY = sy;
        }
        if (maxZ < sz) {
            maxZ = sz;
        }
    }
    if (maxX < 0.01f || maxY < 0.01f) {
        D_800D3688 = 0.0f;
        D_800D368C = D_800D3688;
        return 0.0f;
    }
    D_800D3680 = 1.0f / maxX;
    D_800D3684 = 1.0f / maxY;
    if (D_800D3680 < 1.0f) {
        D_800D3680 = 1.0f;
    }
    if (D_800D3684 < 1.0f) {
        D_800D3684 = 1.0f;
    }
    if (maxZ < -1.0f) {
        D_800D368C = maxZ;
        do {
            f32 v = 1.0f;

            func_15047F00(m, &D_800DF0D0[arg1], func_150484A0(1.0f, D_800D3684) * 57.295776f, func_150484A0(1.0f, D_800D3680) * 57.295776f, -D_800D368C, -D_800D3688, scale);
            func_150A7A48(&D_800DF0F8[arg1], m, m);
            for (i = 0; i < 16; i++) {
                elem = m[i];
                if (elem < 0.0f) {
                    elem = -elem;
                }
                if (v < elem) {
                    v = elem;
                }
            }
            if (v < 32767.0f) {
                done = 1;
            } else {
                scale *= 0.5f;
            }
        } while (done == 0);
        func_150A7CB0(m2, 0.5f, 0.5f, 1.0f);
        func_150A7A48(m, m2, m);
        func_150A7790(m, (s32)(D_800DF2F8 + (arg1 << 7) + (D_800BE9C0 << 6)));
    } else {
        D_800D3688 = 0.0f;
        D_800D368C = D_800D3688;
        return 0.0f;
    }
    D_800DF088 = ((s32)D_800DE048 + 0x3F) & ~0x3F;
    D_800DE02C = 0xFF - (D_800CC2D0[arg0].field_1DD >> 1);
    if (D_800DE02C > 185.0f) {
        D_800DE02C = 185.0f;
    }
    if (D_800CC2D0[arg0].field_CC < -10.0f) {
        D_800DE02C += D_800DE02C * (D_800CC2D0[arg0].field_CC + 10.0f) * 0.02f;
        if (D_800DE02C <= 5.0f) {
            return 0.0f;
        }
    }
    return best;
}

typedef struct Game184DF0Camera {
    u8 pad0[0x2F8];
    f32 x;
    f32 y;
    f32 z;
    u8 pad304[0x69C];
} Game184DF0Camera;

s32 func_150AD9A0(s32, s32, s32);
s32 func_15184150(s32, f32 *, f32 *, f32 *);
extern Game184DF0Camera *D_800DBFF0;
extern f32 D_800A7378;
extern f32 D_800D3688;
extern f32 D_800D368C;

s32 func_15184DF0(s32 arg0, s32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    f32 x;
    f32 y;
    f32 z;
    s32 distance;
    f32 scale;

    x = D_800CC2D0[arg0].x;
    y = D_800CC2D0[arg0].y;
    z = D_800CC2D0[arg0].z;
    distance = func_150AD9A0((s32)(x - D_800DBFF0[arg1].x), (s32)(y - D_800DBFF0[arg1].y), (s32)(z - D_800DBFF0[arg1].z));
    if (distance >= 0x7D1) {
        D_800D3688 = 0.0f;
        D_800D368C = D_800D3688;
        return 0;
    }
    func_15184150(arg0, arg2, arg3, arg4);
    scale = D_800A7378;
    *arg2 *= scale;
    *arg3 *= scale;
    *arg4 *= scale;
    if ((*arg2 == 0.0f) || (*arg3 == 0.0f) || (*arg4 == 0.0f)) {
        D_800D3688 = 0.0f;
        D_800D368C = D_800D3688;
        return 0;
    }
    return distance;
}
typedef struct Game1B1600Command {
    u32 w0;
    u32 w1;
} Game1B1600Command;

void *func_1501A490(void *, s16, s32, s32, s32, s32);
void *func_1501A680(void *);
void *func_1502CCFC(void *, s32, s32, Game184150Matrix *, s32, s32 *, s32, s32);
void *func_1510B7B4(void *, s32);
extern s16 D_80082FA6;
extern Vp D_8008D3E8[];
extern Gfx D_8008D448[];
extern u8 D_800BE9C0;
extern s32 D_800DF088;
extern u16 D_800DF0D0[];
extern u8 D_800DF2F8[];
extern u8 D_89470[];

void *func_15184FA4(Game1B1600Command *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 count;
    s32 bounds[3];

    if (D_800CC2D0[arg1].field_127 == 0xFF) {
        count = D_800CC2D0[arg1].field_1C8 + 1;
    } else {
        count = D_800CC2D0[arg1].field_1C8;
    }
    { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xFF48003F; command->w1 = D_800DF088; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDE000000; command->w1 = (u32)D_8008D448; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDB0E0000; command->w1 = D_800DF0D0[arg2]; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDC080008; command->w1 = (u32)D_8008D3E8; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDA380007; command->w1 = (u32)(D_800DF2F8 + (arg2 << 7) + (D_800BE9C0 << 6)); }
    { Game1B1600Command *command = arg0++; command->w0 = 0xDA380003; command->w1 = (u32)D_89470; }
    bounds[0] = bounds[1] = bounds[2] = 0;
    arg0 = func_1502CCFC(arg0, arg1, arg3, D_800CC2D0[arg1].matrices, func_1506196C((u8 *)&D_800CC2D0[arg1], arg3), bounds, 3, 1);
    { Game1B1600Command *command = arg0++; command->w0 = 0xD7000002; command->w1 = 0xFFFFFFFF; }
    { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    if (count < 2) {
        { Game1B1600Command *command = arg0++; command->w0 = 0xFCFFFFFF; command->w1 = 0xFFFCF87C; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xFA000000; command->w1 = 0xFFFFFFFF; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xEF003C3F; command->w1 = 0x0F0A4000; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xFD900000; command->w1 = D_800DF088; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF5900000; command->w1 = 0x07018060; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = 0x077FF100; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF5881000; command->w1 = 0x00018060; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE40FC0FC; command->w1 = 0; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE1000000; command->w1 = 0x00100010; }
        { Game1B1600Command *command = arg0++; command->w0 = 0xF1000000; command->w1 = 0x04000400; }
        if (count == 0) {
            { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xFD900000; command->w1 = D_800DF088; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF5900000; command->w1 = 0x07018060; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = 0x077FF100; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF5881000; command->w1 = 0x00018060; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xE40FC0FC; command->w1 = 0; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xE1000000; command->w1 = 0x00100010; }
            { Game1B1600Command *command = arg0++; command->w0 = 0xF1000000; command->w1 = 0x04000400; }
        }
        { Game1B1600Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
    }
    { Game1B1600Command *command = arg0++; command->w0 = 0xD9FFFFFF; command->w1 = 0x00200001; }
    arg0 = func_1501A680(arg0);
    arg0 = func_1501A490(arg0, D_80082FA6, 0, 0, 0, 0);
    arg0 = func_1510B7B4(arg0, arg3);
    D_800CC2D0[arg1].field_123 = 1;
    return arg0;
}
void *func_15185454(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (*(f32 *)(arg0 + 8) - *(f32 *)(arg0 + 4)) /
        ((*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) - (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8)));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = *(f32 *)(arg2 + 8) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_15185554(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 8) < *(f32 *)((u8 *)arg0 + 4);
}
void *func_1518557C(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (*(f32 *)(arg0 + 8) + *(f32 *)arg0) /
        ((*(f32 *)(arg0 + 8) - *(f32 *)(arg1 + 8)) + (*(f32 *)arg0 - *(f32 *)arg1));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = -*(f32 *)arg2;
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_1518567C(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 0) < -*(f32 *)((u8 *)arg0 + 8);
}
void *func_151856A8(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (*(f32 *)(arg0 + 8) + *(f32 *)(arg0 + 4)) /
        ((*(f32 *)(arg0 + 8) - *(f32 *)(arg1 + 8)) + (*(f32 *)(arg0 + 4) - *(f32 *)(arg1 + 4)));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = -*(f32 *)(arg2 + 4);
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_151857B0(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 4) < -*(f32 *)((u8 *)arg0 + 8);
}
void *func_151857DC(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (*(f32 *)(arg0 + 8) - *(f32 *)arg0) /
        ((*(f32 *)arg1 - *(f32 *)arg0) - (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8)));
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = *(f32 *)arg2;
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_151858D4(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 8) < *(f32 *)((u8 *)arg0 + 0);
}
extern f32 D_800D3688;

void *func_151858FC(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (D_800D3688 - *(f32 *)(arg0 + 8)) / (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8));
    *(f32 *)(arg2 + 0) = (*(f32 *)(arg1 + 0) - *(f32 *)(arg0 + 0)) * ratio + *(f32 *)(arg0 + 0);
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = D_800D3688;
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
extern f32 D_800D3688;

s32 func_151859FC(void *arg0) {
    return D_800D3688 < *(f32 *)((u8 *)arg0 + 8);
}
extern f32 D_800D368C;

void *func_15185A28(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = (D_800D368C - *(f32 *)(arg0 + 8)) / (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8));
    *(f32 *)(arg2 + 0) = (*(f32 *)(arg1 + 0) - *(f32 *)(arg0 + 0)) * ratio + *(f32 *)(arg0 + 0);
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = D_800D368C;
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
extern f32 D_800D368C;

s32 func_15185B28(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 8) < D_800D368C;
}
void *func_15185B54(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = *(f32 *)arg0 / (*(f32 *)arg0 - *(f32 *)arg1);
    *(f32 *)arg2 = 0.0f;
    *(f32 *)(arg2 + 4) = (*(f32 *)(arg1 + 4) - *(f32 *)(arg0 + 4)) * ratio + *(f32 *)(arg0 + 4);
    *(f32 *)(arg2 + 8) = (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8)) * ratio + *(f32 *)(arg0 + 8);
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_15185C44(f32 *arg0) {
    return *arg0 <= 0.0f;
}
void *func_15185C6C(u8 *arg0, u8 *arg1, u8 *arg2) {
    f32 ratio;

    ratio = *(f32 *)(arg0 + 4) / (*(f32 *)(arg0 + 4) - *(f32 *)(arg1 + 4));
    *(f32 *)(arg2 + 4) = 0.0f;
    *(f32 *)arg2 = (*(f32 *)arg1 - *(f32 *)arg0) * ratio + *(f32 *)arg0;
    *(f32 *)(arg2 + 8) = (*(f32 *)(arg1 + 8) - *(f32 *)(arg0 + 8)) * ratio + *(f32 *)(arg0 + 8);
    *(s16 *)(arg2 + 0xC) = (s32)((f32)(*(s16 *)(arg1 + 0xC) - *(s16 *)(arg0 + 0xC)) * ratio + (f32)*(s16 *)(arg0 + 0xC));
    *(s16 *)(arg2 + 0xE) = (s32)((f32)(*(s16 *)(arg1 + 0xE) - *(s16 *)(arg0 + 0xE)) * ratio + (f32)*(s16 *)(arg0 + 0xE));
    *(s16 *)(arg2 + 0x10) = (s32)((f32)(*(s16 *)(arg1 + 0x10) - *(s16 *)(arg0 + 0x10)) * ratio + (f32)*(s16 *)(arg0 + 0x10));
    return arg2 + 0x14;
}
s32 func_15185D5C(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 4) <= 0.0f;
}
s32 func_15185D84(f32 *arg0) {
    return *arg0 > 0.0f;
}
s32 func_15185DAC(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 4) > 0.0f;
}
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    union {
        s16 color[3];
        s16 *source;
    } c;
} Game1B1600Record;

extern Game1B1600Record *(*D_8008D498[])(Game1B1600Record *, Game1B1600Record *, Game1B1600Record *);
extern s32 (*D_8008D4C0[])(Game1B1600Record *);

Game1B1600Record *func_15185DD4(Game1B1600Record *arg0, s32 arg1, s32 arg2,
                                  Game1B1600Record *arg3) {
    s32 (*predicate)(Game1B1600Record *);
    Game1B1600Record *(*combine)(Game1B1600Record *, Game1B1600Record *, Game1B1600Record *);
    Game1B1600Record *previous;
    Game1B1600Record *current;
    s32 index;

    previous = arg0 + arg1 - 1;
    combine = D_8008D498[arg2];
    predicate = D_8008D4C0[arg2];
    current = arg0;
    index = 0;
    if (arg1 > 0) {
        do {
            if (predicate(current) != 0) {
                if (predicate(previous) != 0) {
                    arg3++;
                    arg3[-1] = *current;
                } else {
                    arg3 = combine(previous, current, arg3);
                    *arg3++ = *current;
                }
            } else if (predicate(previous) != 0) {
                arg3 = combine(previous, current, arg3);
            }
            index++;
            previous = current;
            current++;
        } while (index != arg1);
    }
    return arg3;
}
s32 func_15185F24(Game1B1600Record *verts, s32 count, s32 maxVerts, Vtx *out, s32 *quadEnd, s32 split) {
    Game1B1600Record buffers[2][26];
    s32 i;
    s32 j;
    f32 scale;
    s16 *color;
    Game1B1600Record *dst;
    Game1B1600Record *src;
    s32 ends[3];
    Game1B1600Record *rec;
    s32 *quad;

    src = verts;
    dst = buffers[0];
    for (i = 0; i < count; i++) {
        color = verts[i].c.source;
        *dst = *src;
        dst->c.color[0] = color[0];
        dst->c.color[1] = color[1];
        dst->c.color[2] = color[2];
        dst++;
        src++;
    }
    for (i = 0; i < 6; i++) {
        dst = func_15185DD4(buffers[i & 1], count, i, buffers[(i & 1) ^ 1]);
        count = ((u32)dst - (u32)buffers[(i & 1) ^ 1]) / sizeof(Game1B1600Record);
    }
    ends[0] = 0;
    quadEnd[0] = 0;
    if (split) {
        for (j = 0; j < 2; j++) {
            dst = func_15185DD4(buffers[i & 1], count, j + 6, &buffers[(i & 1) ^ 1][ends[j]]);
            ends[j + 1] = ((u32)dst - (u32)buffers[(i & 1) ^ 1]) / sizeof(Game1B1600Record);
        }
        i++;
        for (j = 0, quad = quadEnd; j < 4;) {
            count = ends[1] - ends[0];
            dst = func_15185DD4(&buffers[i & 1][ends[0]], count, (j++ >> 1) + 8, &buffers[(i & 1) ^ 1][*quad++]);
            *quad = ((u32)dst - (u32)buffers[(i & 1) ^ 1]) / sizeof(Game1B1600Record);
            count = ends[2] - ends[1];
            dst = func_15185DD4(&buffers[i & 1][ends[1]], count, (j++ >> 1) + 8, &buffers[(i & 1) ^ 1][*quad++]);
            *quad = ((u32)dst - (u32)buffers[(i & 1) ^ 1]) / sizeof(Game1B1600Record);
        }
        count = *quad;
        i++;
    } else {
        quadEnd[4] = count;
        quadEnd[3] = count;
        quadEnd[2] = count;
        quadEnd[1] = count;
    }
    rec = buffers[i & 1];
    for (i = 0; i < count; i++) {
        out[i].v.ob[0] = rec->c.color[0];
        out[i].v.ob[1] = rec->c.color[1];
        out[i].v.ob[2] = rec->c.color[2];
        scale = 1020.0f / rec->z;
        rec->x *= scale;
        rec->y *= scale;
        out[i].v.tc[0] = 1024.0f - rec->x;
        out[i].v.tc[1] = rec->y + 1024.0f;
        out[i].v.cn[0] = 0;
        out[i].v.cn[1] = 0;
        out[i].v.cn[2] = 0;
        out[i].v.cn[3] = D_800DE02C - (rec->z - D_800D368C) / (D_800D3688 - D_800D368C) * D_800DE02C;
        out[i].v.flag = 0;
        rec++;
    }
    return count;
}
void func_1510F800(s32);
void func_100226F0(void *, s32);
s32 func_1510F720(s32, s32, s32, void **);
s32 func_150A5B90(u32 *, s32, s32, s32);
extern u8 *D_800D3668;
extern u32 *D_800D3694;
extern u8 D_800DE041;
extern s32 D_800D3690, D_800DBE3C;
extern s32 D_800DF0E8, D_800DF0EC, D_800DF0F0, D_800DF0F4;

s32 func_1518652C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    void *items[16];
    s32 count;
    u32 bits[187];
    u8 *data;
    u32 index;
    u32 maximum;
    u8 code;

    maximum = 0;
    func_1510F800(0);
    count = func_1510F720(arg0, arg1, arg2, items);
    if (count != 0) {
        func_100226F0(bits, 0x2EC);
        while (count != 0) {
            data = items[count - 1];
            index = 0;
            count--;
            data += 0xE;
            if (D_800DE041 != 0) {
                code = *data;
                while (code != 0) {
                    if (*data & 0x80) {
                        index = *data++ << 8;
                        index |= *data++;
                        index &= 0x7FFF;
                    } else {
                        index += *data++;
                    }
                    if (index < 0x1760 && D_800D3668[index] == 1) {
                        bits[index >> 5] |= 1 << (index & 0x1F);
                        if (maximum < index) {
                            maximum = index;
                        }
                    }
                    code = *data;
                }
            } else {
                code = *data;
                while (code != 0) {
                    if (*data & 0x80) {
                        index = *data++ << 8;
                        index |= *data++;
                        index &= 0x7FFF;
                    } else {
                        index += *data++;
                    }
                    if (index < 0x1760) {
                        bits[index >> 5] |= 1 << (index & 0x1F);
                        if (maximum < index) {
                            maximum = index;
                        }
                    }
                    code = *data;
                }
            }
        }
        D_800D3690 = D_800DBE3C;
        D_800D3694 = &bits[maximum >> 5] + 1;
        D_800DF0E8 = arg0 - arg2;
        D_800DF0EC = arg0 + arg2;
        D_800DF0F0 = arg1 - arg2;
        D_800DF0F4 = arg1 + arg2;
        return (func_150A5B90(bits, arg3, arg4, arg5) - arg3) / 20;
    }
    return 0;
}
typedef struct Game1B1600Owner {
    u8 unk_00[0x95];
    u8 busy;
    u8 unk_96[2];
    u8 locked;
} Game1B1600Owner;

typedef struct Game1B1600Settings {
    u8 unk_00[0x1E];
    u16 shadowLevel;
} Game1B1600Settings;

typedef struct Game1B1600View {
    u8 unk_00[0x40];
    Vp viewports[4];
    u8 unk_80[0x100];
} Game1B1600View;

void *func_10003C40(s32, s32, s32, s32);
s32 func_151873E4(s32, s32, s32, s32, s32, s32, s32);
void func_10004074(void *);
void *func_10022EC0(void *, const void *, u32);
s32 func_1503DA9C(Game184DF0Actor *, s32, s32, s32);
u8 func_150849CC(Game184DF0Actor *, s32 *);
extern s32 D_80082FA4;
extern s32 D_8008D3E0;
extern Gfx D_8008D410[];
extern f32 D_800A737C;
extern f32 D_800A7380;
extern Game1B1600Settings *D_800B0DF0;
extern Game1B1600View *D_800BE628;
extern Gfx *D_800BE9C8[];
extern s32 D_800BEBA4;
extern s32 *D_800C48F0;
extern s32 D_800DE01C;
extern s32 D_800DE020;
extern s32 D_800DE024;
extern s32 D_800DE030;
extern Vp D_800DF090[];
extern u8 D_800DF0E0;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15186794 CURRENT (30615) */
Gfx *func_15186794(Gfx *gdl, s32 view) {
    Game1B1600Record *records;
    s32 n;
    s32 count;
    u32 j;
    s32 batch;
    s32 split;
    u32 pass;
    Gfx *pending;
    Gfx *cursor;
    s32 *end;
    s32 ends[5];
    s32 i;
    s32 drawn;
    s32 left;
    s32 base;
    Gfx *head;
    s32 index;
    s32 kind;
    s32 a;
    f32 dx;
    f32 dy;
    f32 dz;
    s32 b;
    Gfx *start;
    s32 c;
    s32 d;
    s32 shift;
    s32 prev;
    s32 lo;
    s32 hi;
    f32 value;
    s32 high;
    s32 twice;
    u32 next;
    s32 bit;
    Game1B1600Owner *link;
    Vp *vp;
    Vtx *vtx;
    u32 total;
    u8 model;
    f32 last;
    Game184DF0Actor *owner;
    Game184DF0Actor *actor;

    drawn = 0;
    start = gdl;
    if (view != 0) {
        return gdl;
    }
    count = D_8008D3E0;
    if (D_800DE01C < count) {
        D_8008D3E0 = D_800DE01C;
        count = D_800DE01C;
        D_800DE028 *= D_800A737C;
    } else {
        if (D_800B0DF0->shadowLevel == 0) {
            D_800B0DF0->shadowLevel = 400;
            count = D_8008D3E0;
        }
        if (count < D_800DE020) {
            D_800DE028 += ((u32)D_800B0DF0->shadowLevel - D_800DE028) * D_800A7380;
        }
        if (count < D_800DE024) {
            D_8008D3E0 = D_800DE024;
            count = D_800DE024;
        }
    }
    vtx = func_10003C40(count * sizeof(Vtx) + 0x1C0, 3, 1, 1);
    if (vtx == NULL) {
        return gdl;
    }
    records = func_10003C40(D_8008D3E0 * sizeof(Game1B1600Record), 2, 1, 1);
    if (records == NULL) {
        func_10004074(vtx);
        return gdl;
    }
    vp = &D_800DF090[view];
    func_10022EC0(vp, &D_800BE628[D_80082FA4].viewports[D_800BE9C0], sizeof(Vp));
    head = gdl;
    total = 0;
    vp->vp.vtrans[2] = (vp->vp.vtrans[2] * D_800DE030) >> 10;
    for (i = 0, actor = D_800CC2D0; i != 25; i++, actor++) {
        if (actor->active == 0 || actor->matrices == NULL || (bit = 1 << view, (actor->field_74 & bit)) ||
            actor->unk_5[0] != 0 || (actor->field_66 & 0x10) != 0x10 || bit == (actor->field_74 & bit) ||
            actor->field_84 == 0x2D8 || ((link = actor->owner) != NULL && (link->busy != 0 || link->locked != 0)) ||
            (D_800DF0E0 & (1 << i))) {
            continue;
        }
        if (actor->field_65 != 0 && actor->unk_4 != 0x62) {
            continue;
        }
        if (actor->field_2C8 != 0) {
            model = func_150849CC(actor, &kind);
            func_1503DA9C(actor, model, kind, 0);
        } else {
            model = actor->unk_4;
            kind = 0;
        }
        if (D_800C48F0[model] != 0 && func_15184DF0(i, view, &dx, &dy, &dz) != 0) {
            last = 0.0f;
            for (pass = 0; D_800DE038 != 0 && drawn < 8 && total < (u32)D_8008D3E0; ) {
                value = func_15184368(i, drawn, dx, dy, dz, last);
                last = value;
                if (value != 0.0f) {
                    Game184150Matrix *matrix = &D_800DF0F8[drawn];
                    s32 limit;

                    limit = func_1518652C((s32)actor->x, (s32)actor->z, 0xE6, (s32)records, (s32)matrix,
                                          (s32)(records + D_8008D3E0 - 2));
                    n = func_151873E4((s32)actor->x, (s32)actor->z, 0xE6, (s32)records, (s32)matrix,
                                      (s32)(records + D_8008D3E0 - 2), limit);
                    if (n != 0) {
                        Vp *viewport = &D_800DF090[view];

                        j = 0;
                        batch = 0;
                        cursor = func_15184FA4(gdl, i, drawn, view);
                        if (actor->field_127 != 0xFF && actor->field_1C8 < 2) {
                            split = 1;
                        } else {
                            owner = &D_800CC2D0[actor->field_124];
                            if (i + 1 == owner->field_65 && owner->field_127 != 0xFF && actor->unk_4 == 0x53) {
                                split = 1;
                            } else {
                                split = 0;
                            }
                        }
                        cursor->words.w0 = 0xDE000000;
                        cursor->words.w1 = (u32)D_8008D410;
                        cursor++;
                        cursor->words.w0 = 0xDC080008;
                        cursor->words.w1 = (u32)viewport;
                        cursor++;
                        cursor->words.w0 = 0xEF082C3F;
                        cursor->words.w1 = 0x5049D8;
                        cursor++;
                        cursor->words.w0 = 0xFD900000;
                        cursor->words.w1 = D_800DF088;
                        cursor++;
                        cursor->words.w0 = 0xF5900000;
                        cursor->words.w1 = 0x07080200;
                        cursor++;
                        cursor->words.w0 = 0xE6000000;
                        cursor->words.w1 = 0;
                        cursor++;
                        cursor->words.w0 = 0xF3000000;
                        cursor->words.w1 = 0x077FF100;
                        cursor++;
                        cursor->words.w0 = 0xE7000000;
                        cursor->words.w1 = 0;
                        cursor++;
                        cursor->words.w0 = 0xF5881000;
                        cursor->words.w1 = 0x00080200;
                        cursor++;
                        cursor->words.w0 = 0xF2000000;
                        cursor->words.w1 = 0x000FC0FC;
                        cursor++;
                        pending = cursor++;
                        while (n != 0 && total < (u32)D_8008D3E0) {
                            if (j % 3 == 2) {
                                func_15185F24(&records[j - 2], 3, 0x1A, vtx, ends, split);
                                for (end = ends; end != &ends[4]; end++) {
                                    hi = end[1];
                                    lo = end[0];
                                    left = hi - lo;
                                    batch += left;
                                    vtx += left;
                                    total += left;
                                    if (batch > 0x10) {
                                        prev = batch - left;
                                        pending->words.w0 = ((prev & 0xFF) << 12) | 0x01000000 | ((prev & 0x7F) << 1);
                                        pending->words.w1 = (u32)(vtx - batch);
                                        pending = cursor++;
                                        batch = left;
                                    }
                                    base = batch - left;
                                    left -= 2;
                                    index = base + left;
                                    while (left > 0) {
                                        if (left >= 4) {
                                            a = index - 2;
                                            b = (index - 1) & 0x1F;
                                            c = base & 0x1F;
                                            d = index & 0x1F;
                                            shift = c << 10;
                                            cursor->words.w0 = (c << 23) | 0x10000000 | (((index - 3) & 0x1F) << 18) |
                                                               (((a >> 2) & 7) << 15) | shift | ((a & 0x1F) << 5) | b;
                                            cursor->words.w1 = (a << 30) | (c << 25) | (d << 20) | (((index + 1) & 0x1F) << 15) |
                                                               shift | (b << 5) | d;
                                            cursor++;
                                            left -= 4;
                                            index -= 4;
                                        } else {
                                            high = ((base * 2) & 0xFF) << 16;
                                            twice = index * 2;
                                            if (left >= 2) {
                                                cursor->words.w0 = high | ((twice & 0xFF) << 8) | ((twice + 2) & 0xFF) | 0x06000000;
                                                cursor->words.w1 = high | (((twice - 2) & 0xFF) << 8) | (twice & 0xFF);
                                                cursor++;
                                                left -= 2;
                                                index -= 2;
                                            } else {
                                                cursor->words.w0 = high | ((twice & 0xFF) << 8) | ((twice + 2) & 0xFF) | 0x05000000;
                                                cursor->words.w1 = 0;
                                                cursor++;
                                                left -= 1;
                                                index -= 1;
                                            }
                                        }
                                    }
                                }
                            }
                            j++;
                            if (j >= (u32)n) {
                                break;
                            }
                        }
                        if (batch != 0) {
                            pending->words.w0 = ((batch & 0xFF) << 12) | 0x01000000 | ((batch & 0x7F) << 1);
                            pending->words.w1 = (u32)(vtx - batch);
                        } else {
                            cursor = pending;
                        }
                        cursor->words.w0 = 0xE7000000;
                        cursor->words.w1 = 0;
                        cursor++;
                        gdl = cursor;
                        drawn++;
                    }
                }
                next = pass + 1;
                if (next >= (u32)D_800DE038 || drawn >= 8) {
                    break;
                }
                pass = next;
            }
        }
    }
    if (drawn != 0) {
        gdl = func_1510B7B4(gdl, view);
        gdl->words.w0 = 0xDC080008;
        gdl->words.w1 = (u32)&D_800BE628[D_80082FA4].viewports[D_800BE9C0];
        gdl++;
    } else {
        gdl = head;
    }
    if (total >= (u32)D_8008D3E0) {
        D_8008D3E0 = total + 0x30;
    } else {
        D_8008D3E0 = total;
    }
    D_800DF0E0 = 0;
    D_800DF0E1 = 0;
    func_10004074(records);
    if (D_800BEBA4 < (gdl - D_800BE9C8[D_800BE9C0])) {
        return start;
    }
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15186794 */
#pragma GLOBAL_ASM("asm/nonmatchings/game_1B1600/func_15186794.s")
extern s32 D_800DE01C;
extern s32 D_800DE020;
extern s32 D_800DE024;
extern s32 D_800DE030;
extern s32 D_800DE034;
extern s32 D_800DE038;
extern f32 D_800DE03C;
extern u8 D_800DE040;

void func_151872B0(s32 arg0) {
    D_800DE01C = 0x258;
    D_800DE020 = 0xB4;
    D_800DE024 = 0x5A;
    D_800DE030 = 0x3F8;
    D_800DE034 = 0;
    D_800DE038 = 1;
    D_800DE03C = 1.0f;
    D_800DE040 = 1;
    D_800DE041 = 1;
    switch (arg0) {
    case 33:
        D_800DE01C = 0x12C0;
        D_800DE020 = D_800DE01C - 1;
        D_800DE024 = D_800DE01C - 2;
        D_800DE030 = 0x3F2;
        D_800DE034 = 1;
        D_800DE038 = 4;
        D_800DE040 = 0;
        return;
    case 34:
        D_800DE01C = 0x960;
        D_800DE020 = D_800DE01C - 1;
        D_800DE024 = D_800DE01C - 2;
        D_800DE038 = 4;
        D_800DE040 = 0;
        return;
    case 20:
        D_800DE041 = 0;
        return;
    case 41:
        D_800DE01C = 0x4B0;
        D_800DE020 = 0x258;
        D_800DE024 = 0x12C;
        return;
    }
}
/* Call context: func_150A44F0: unique active project prototype */
void func_150A44F0(s32, void *, s32);

s32 func_150A5E44(void *, s32, s32, s32);
void func_1510F800(s32);
extern s32 D_800D3690;
extern u8 D_800D37E0[];
extern s32 D_800DBE3C;
extern s32 D_800DBEF0;
extern void *D_800DBEF4;
extern s32 D_800DF0E4;
extern s32 D_800DF0E8;
extern s32 D_800DF0EC;
extern s32 D_800DF0F0;
extern s32 D_800DF0F4;

typedef struct {
    u8 pad0[0x10];
    s16 x;
    u8 pad12[2];
    s16 z;
    u8 pad16[0x39];
    u8 flags;
    u16 width;
    u16 depth;
    u8 pad54[0x1A];
    u8 hidden;
    u8 pad6F[0x31];
} Game1873E4Entry;

s32 func_151873E4(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    Game1873E4Entry *entry;
    s32 count;
    s32 i;
    s32 radius;

    if (D_800DBEF0 == 0) {
        return arg6;
    }
    func_1510F800(2);
    arg3 += arg6 * 0x14;
    D_800DF0E8 = arg0 - arg2;
    D_800DF0EC = arg0 + arg2;
    D_800DF0F0 = arg1 - arg2;
    D_800DF0F4 = arg1 + arg2;
    count = 0;
    for (i = 0; i < D_800DBEF0; i++) {
        entry = &((Game1873E4Entry *)D_800DBEF4)[i];
        if (entry->hidden != 0) {
            continue;
        }
        if (entry->flags & 0x60) {
            continue;
        }
        radius = (entry->depth < entry->width) ? entry->width : entry->depth;
        if (D_800DF0EC < entry->x - radius) {
            continue;
        }
        if (entry->x + radius < D_800DF0E8) {
            continue;
        }
        if (D_800DF0F4 < entry->z - radius) {
            continue;
        }
        if (entry->z + radius < D_800DF0F0) {
            continue;
        }
        ((s16 *)D_800D37E0)[count] = i;
        count++;
    }
    if (count != 0) {
        func_150A44F0(count, D_800D37E0, 0);
        D_800D3690 = D_800DBE3C;
        D_800DF0E4 = count;
        arg6 += (func_150A5E44(D_800D37E0, arg3, arg4, arg5) - arg3) / 20;
    }
    return arg6;
}

/*
 * This unit's complete .data section, 0x8008D3E0-0x8008D4E8 plus end-of-object padding to 0x8008D4F0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
typedef Game1B1600Record *(*Game1B1600Combine)(Game1B1600Record *, Game1B1600Record *, Game1B1600Record *);
typedef s32 (*Game1B1600Predicate)(Game1B1600Record *);

/* func_15186794 reads and writes this word; IDO places the viewport on the next 8-byte boundary. */
s32 D_8008D3E0 = 0;
Vp D_8008D3E8[] = {
    { { { 128, 128, 511, 0 }, { 128, 128, 511, 0 } } },
};
/* The eight corners of a unit cube. */
s8 D_8008D3F8[8][3] = {
    { 1, 1, 1 }, { 1, 1, -1 }, { 1, -1, -1 }, { 1, -1, 1 },
    { -1, 1, 1 }, { -1, 1, -1 }, { -1, -1, -1 }, { -1, -1, 1 },
};
/* Unreferenced by native code: its address only ends the loop over D_8008D3F8. */
Gfx D_8008D410[] = {
    gsDPPipeSync(),
    gsDPSetCombineLERP(0, 0, 0, SHADE, 1, TEXEL0, SHADE, 0,
                       0, 0, 0, SHADE, 1, TEXEL0, SHADE, 0),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsSPClearGeometryMode(G_CULL_FRONT | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_LOD),
    gsSPSetGeometryMode(G_SHADE | G_CULL_BACK | G_SHADING_SMOOTH),
    gsSPEndDisplayList(),
};
/* Unreferenced by native code: eight zero bytes. */
u32 D_8008D440[2] = { 0, 0 };
Gfx D_8008D448[] = {
    gsDPSetFillColor(0xFFFFFFFF),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_NONE | G_CYC_FILL | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_NOOP | G_RM_NOOP2),
    gsSPClearGeometryMode(G_ZBUFFER | G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR | G_SHADING_SMOOTH),
    gsDPSetScissor(G_SC_NON_INTERLACE, 0, 0, 65, 65),
    gsDPFillRectangle(0, 0, 63, 63),
    gsDPPipeSync(),
    gsDPSetScissor(G_SC_NON_INTERLACE, 1, 1, 63, 63),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_OFF),
    gsDPSetOtherMode(G_AD_DISABLE | G_CD_MAGICSQ | G_CK_NONE | G_TC_FILT | G_TF_BILERP | G_TT_NONE |
                     G_TL_TILE | G_TD_CLAMP | G_TP_PERSP | G_CYC_1CYCLE | G_PM_NPRIMITIVE | 0xF,
                     G_AC_NONE | G_ZS_PIXEL | G_RM_NOOP | G_RM_NOOP2),
    gsSPEndDisplayList(),
};
Game1B1600Combine D_8008D498[] = {
    (Game1B1600Combine)func_15185454, (Game1B1600Combine)func_1518557C, (Game1B1600Combine)func_151856A8, (Game1B1600Combine)func_151857DC, (Game1B1600Combine)func_151858FC,
    (Game1B1600Combine)func_15185A28, (Game1B1600Combine)func_15185B54, (Game1B1600Combine)func_15185B54, (Game1B1600Combine)func_15185C6C, (Game1B1600Combine)func_15185C6C,
};
Game1B1600Predicate D_8008D4C0[] = {
    (Game1B1600Predicate)func_15185554, (Game1B1600Predicate)func_1518567C, (Game1B1600Predicate)func_151857B0, (Game1B1600Predicate)func_151858D4, (Game1B1600Predicate)func_151859FC,
    (Game1B1600Predicate)func_15185B28, (Game1B1600Predicate)func_15185C44, (Game1B1600Predicate)func_15185D84, (Game1B1600Predicate)func_15185DAC, (Game1B1600Predicate)func_15185D5C,
};
