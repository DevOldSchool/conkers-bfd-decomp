#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include <PR/gbi.h>
#include "game_render_view.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_BC510.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * This source unit is fully implemented.
 */

typedef struct GameBC510Entry {
    s16 x;
    s16 y;
    s16 originX;
    s16 size;
    s16 radius;
    s16 timer;
    u8 acceleration;
    u8 state;
    u8 angle;
    u8 phase;
} GameBC510Entry;

extern GameBC510Entry D_800D2460[];
extern u8 D_800D246D;
extern u8 D_800D247D;
extern s32 D_800D24C0;

void func_1508F060(void) {
    s32 i;

    for (i = 0; i < 6; i++) {
        D_800D2460[i].state = 0;
    }
    D_800D24C0 = 0;
}
void func_1508F0D4(void);
void func_1508F9F4(void);
void func_1509093C(void);

void func_1508F0A4(void) {
    func_1508F0D4();
    func_1508F9F4();
    func_1509093C();
}
typedef struct GameBC510Node {
    Mtx matrices[2];
    struct GameBC510Node *next;
    f32 field84[3];
    f32 field90[3];
    f32 field9C[3];
    f32 fieldA8[3];
    u8 fieldB4;
    u8 padB5[3];
} GameBC510Node;
#define MAX(a, b) (((a) > (b)) ? (a) : (b))

void func_1508F7BC(void);
void func_1508F9C4(void);
void func_100043B4(void *, s32);
void func_10010F30(s32, s32, s32, s32, s32);
extern GameBC510Node *D_800D245C;
extern s32 D_800BE9E4;
extern u8 D_800D2457;
extern u8 D_800D2456;
extern u8 D_800CC49A;
extern s32 D_800D2444;
extern Vec3f D_800D2428;
extern s16 D_8009DCB4[];
extern f32 D_800D2890[];
extern f32 D_800D2438[];
extern f32 D_800D2410[];
void func_1508F0D4(void) {
    s32 timer;
    s32 i;
    s32 j;
    f32 step;
    s32 n;
    GameBC510Node *node;
    GameBC510Node **prev;
    f32 inc;

    node = D_800D245C;
    prev = &D_800D245C;
    while (node != NULL) {
        node->field90[1] -= 5.0f;
        node->field84[0] += node->field90[0];
        node->field84[1] += node->field90[1];
        node->field84[2] += node->field90[2];
        node->field9C[0] += node->fieldA8[0];
        node->field9C[1] += node->fieldA8[1];
        node->field9C[2] += node->fieldA8[2];
        timer = node->fieldB4;
        timer -= D_800BE9E4;
        if (timer <= 0) {
            *prev = node->next;
            func_100043B4(node, 3);
        } else {
            node->fieldB4 = timer;
            prev = &node->next;
        }
        node = node->next;
    }
    if (D_800CC49A < D_800D2457) {
        D_800D2444 = 0xF0;
        while (D_800CC49A != D_800D2457) {
            D_800D2457--;
            if (D_800D2428.x == (f32)D_8009DCB4[3]) {
                func_1508F7BC();
            }
        }
        func_10010F30(0x1A6, 0x7FFF, 0x40, 0, 0);
    } else if (D_800D2457 < D_800CC49A) {
        D_800D2444 = 0xF0;
        while (D_800CC49A != D_800D2457) {
            D_800D2457++;
            if (D_800D2428.x == (f32)D_8009DCB4[3]) {
                func_1508F9C4();
            }
        }
    }
    if (D_800D2444 != 0) {
        if (D_800D2428.x == (f32)D_8009DCB4[3]) {
            D_800D2444 -= D_800BE9E4;
            if (D_800D2444 <= 0) {
                D_800D2444 = 0;
            }
            for (j = 0; j != 4; j += 2) {
                for (i = 0; i < D_800BE9E4; i++) {
                    D_800D2890[j] += D_800D2438[j] * -0.1f;
                    D_800D2890[j] *= 0.85f;
                    D_800D2438[j] += D_800D2890[j] * (f32)D_800BE9E4;
                }
            }
        } else if (D_800D2457 < D_800D2456) {
            D_800D2428.x += 50.0f * D_800BE9E4;
            if ((f32)D_8009DCB4[3] <= D_800D2428.x) {
                D_800D2428.x = D_8009DCB4[3];
                n = D_800D2456 - D_800D2457;
                for (i = 0; i < n; i++) {
                    func_1508F7BC();
                }
                func_10010F30(0x1A6, 0x7FFF, 0x40, 0, 0);
            }
        } else {
            D_800D2428.x += 50.0f * D_800BE9E4;
            if ((f32)D_8009DCB4[3] <= D_800D2428.x) {
                D_800D2428.x = D_8009DCB4[3];
                n = D_800D2457 - D_800D2456;
                for (i = 0; i < n; i++) {
                    func_1508F9C4();
                }
            }
        }
    } else if (D_800D2428.x != (f32)D_8009DCB4[0]) {
        step = (D_8009DCB4[3] - D_800D2428.x) * 0.1f;
        step = MAX(0.01f, step);
        D_800D2428.x -= step * D_800BE9E4;
        if (D_800D2428.x < (f32)D_8009DCB4[0]) {
            D_800D2428.x = D_8009DCB4[0];
        }
    }
    for (i = 0; i < 6; i++) {
        if (D_800D2410[i] != 1.0f) {
            inc = D_800BE9E4 * 0.03f;
            D_800D2410[i] += inc;
            if (D_800D2410[i] > 1.0f) {
                D_800D2410[i] = 1.0f;
            }
        }
    }
}

void *func_10003C40(s32, s32, s32, s32);
void func_151EFEB8(void *, s32);
void func_1503E5F8(u8 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern u8 D_800D2456;
extern GameBC510Node *D_800D245C;
extern u8 D_800BE9C0;
extern Mtx D_800D2590[][2];
extern f32 D_800D2890[];

void func_1508F7BC(void) {
    f32 matrix[4][4];
    f32 unused;
    GameBC510Node *node;
    f32 value;

    D_800D2456--;
    D_800D2890[0] = (f32)(func_150ADA20() % 5U);
    value = D_800D2890[0];
    D_800D2890[2] = sqrtf(25.0f - value * value);
    node = func_10003C40(sizeof(*node), 1, 1, 0);
    node->next = D_800D245C;
    D_800D245C = node;
    func_151EFEB8(matrix, (s32)&D_800D2590[D_800D2456][D_800BE9C0 ^ 1]);
    func_1503E5F8((u8 *)matrix, (s32)&node->field84[0],
                  (s32)&node->field84[1], (s32)&node->field84[2],
                  (s32)&node->field9C[0], (s32)&node->field9C[1],
                  (s32)&node->field9C[2], (s32)&unused, (s32)&unused,
                  (s32)&unused);
    node->field90[0] = (f32)((func_150ADA20() & 0xFU) + 10);
    node->field90[1] = (f32)((func_150ADA20() & 0x1FU) + 20);
    node->field90[2] = 0.0f;
    node->fieldA8[0] = (f32)(func_150ADA20() & 0xFU);
    node->fieldA8[1] = (f32)(func_150ADA20() & 0xFU);
    node->fieldA8[2] = (f32)(func_150ADA20() & 0xFU);
    node->fieldB4 = 0x78;
}
extern f32 D_800D2410[];
extern u8 D_800D2456;

void func_1508F9C4(void) {
    D_800D2410[D_800D2456] = 0.0f;
    D_800D2456 += 1;
}

typedef struct GameBC510Model {
    u8 pad0[0x75];
    u8 flags;
    u8 pad076[0xB2];
    u8 unk_128;
    u8 pad129[3];
    u16 unk_12C;
    u8 pad12E[0x6C];
    u8 unk_19A;
    u8 pad19B[0x13];
    s8 unk_1AE;
} GameBC510Model;

/* 0x32C-byte player records. */
typedef struct GameBC510Player {
    s32 kind;
    u8 unk_04;
    u8 pad05[0xF];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x8D];
    u8 unk_AD;
    u8 unk_AE[4];
    u16 unk_B2;
    u8 padB4[0x88];
    u8 unk_13C;
    u8 pad13D[0x8D];
    u8 active;
    u8 pad1CB[0x14D];
    struct108 *view;
    GameBC510Model *model;
    u8 pad320[8];
    s8 team;
    u8 pad329[3];
} GameBC510Player;

extern GameBC510Player D_800CC2D0[];
extern s32 D_800BE9E4;

void func_1508F9F4(void) {
    GameBC510Entry *entry;
    s32 timer;
    // RULE-EXCEPTION: uninitialised read, enabled stays unset when duration != 0 (lw t2,0x44(sp) at 0x1508FB30 reads a slot stored only on the other paths); enabled = 1 there scores 1600
    s32 enabled;
    // RULE-EXCEPTION: reuse, value holds the D_800D24C0 countdown and then the player level (lui v1,%hi(D_800CC2D0) at 0x1508FA28 moves); a separate counter local scores 729
    s32 value;
    // RULE-EXCEPTION: uninitialised read, duration stays unset when value < 0x5B (lw s7,0x3C(sp) at 0x1508FABC reloads its never-stored slot); duration = 0 there scores 347
    s32 duration;
    s32 step;
    s32 k;

    value = D_800D24C0;
    if (value != 0) {
        // RULE-EXCEPTION: in-place update, value is decremented after the copy (lui v1,%hi(D_800CC2D0) at 0x1508FA28 moves); value = D_800D24C0 - D_800BE9E4 inside the test scores 750
        value -= D_800BE9E4;
        if (value < 0) {
            value = 0;
        }
        D_800D24C0 = value;
    }
    if (D_800CC2D0[0].unk_AD != 0) {
        value = D_800CC2D0[0].unk_B2;
    } else {
        value = 0;
    }
    if (value >= 0x5B) {
        duration = value / 240;
        if (duration >= 7) {
            duration = 6;
        }
        // RULE-EXCEPTION: in-place update, duration steps through 6 - duration and * 9 in s7 (bnez at; li t8,6 at 0x1508FA90); (6 - duration) * 9 scores 1475
        duration = 6 - duration;
        duration *= 9;
        if (duration == 0) {
            enabled = 0;
        }
    } else {
        enabled = 0;
    }
    for (k = 0; k < 6; k++) {
        entry = &D_800D2460[k];
        if (entry->state == 2) {
            s32 left = entry->timer;

            // RULE-EXCEPTION: in-place update, left is decremented after the copy (lh v0,0xA(s0) at 0x1508FAE0 moves); a combined initializer scores 465
            left -= D_800BE9E4;
            if (left <= 0) {
                left = 6;
                entry->state = 3;
            }
            entry->timer = left;
        }
        switch (entry->state) {
        case 0:
            if (enabled != 0 && D_800D24C0 == 0) {
                D_800D24C0 = 10;
                entry->state = 1;
                entry->x = 0xFC;
                entry->y = 0x60;
                entry->size = 0;
                entry->acceleration = 0;
                entry->angle = func_150ADA20();
                entry->radius = 0x500;
                entry->originX = 0xFC - ((s32)(func_15048A40(entry->angle) * (f32)entry->radius) >> 8);
                entry->phase = 0;
                entry->timer = duration;
            }
            break;
        case 1: {
            s32 size = entry->size;

            // RULE-EXCEPTION: in-place update, size grows after the copy (lw t2,0(s2) at 0x1508FB14 moves); a combined initializer scores 315
            size += D_800BE9E4 * 200;
            if (size >= 0x666) {
                entry->state = 2;
                size = 0x666;
            }
            entry->size = size;
            break;
        }
        case 2: {
            s32 i;
            s32 accel;

            step = D_800BE9E4;
            accel = entry->acceleration;
            i = 0;
            if (accel < 0x20) {
                accel += step;
                if (accel >= 0x21) {
                    accel = 0x20;
                }
                entry->acceleration = accel;
            }
            {
                s32 y = entry->y;

                // RULE-EXCEPTION: in-place update, y drops after the copy (lh t4,0xA(s0) at 0x1508FB24 moves); a combined initializer scores 250
                y -= (step * entry->acceleration) >> 4;
                entry->y = y;
            }
            timer = entry->size;
            while (i < step) {
                i++;
                timer = (timer * 0x104) >> 8;
            }
            entry->size = timer;
            entry->angle += step * 5;
            entry->radius += step * 30;
            entry->x = ((s32)(func_15048A40(entry->angle) * entry->radius) >> 8) + entry->originX;
            entry->phase += D_800BE9E4 * 10;
        }
            break;
        case 3:
            if (entry->timer == 0) {
                entry->state = 0;
            }
            break;
        }
    }
}
typedef struct GameBC510Command {
    u32 w0;
    u32 w1;
} GameBC510Command;
GameBC510Command *func_150900F0(GameBC510Command *, s32);
GameBC510Command *func_150918EC(GameBC510Command *);
GameBC510Command *func_150938BC(GameBC510Command *);
GameBC510Command *func_15093B58(GameBC510Command *, s32, s16 *, s32, u8);
GameBC510Command *func_15090630(GameBC510Command *);
GameBC510Command *func_150911F4(GameBC510Command *);
void *func_15094F40(void *);
void *func_15096934(void *);
void func_1518CA04(s32);
extern u8 D_8008CD00, D_800BE616, D_800C35EA, D_800D2458;
extern f32 D_8008FE1C;
extern Vec3f D_800D2428;
extern s16 D_8009DCB4[];
extern u16 D_800D2454;
extern s32 D_800BE9F0, D_800BEBA4, D_800D2588;
extern GameBC510Command *D_800BE9C8[];
extern u8 D_800D23D0[];

GameBC510Command *func_1508FD38(register GameBC510Command *arg0) {
    GameBC510Command *original;
    s32 index;
    s32 step;
    s32 overflow;
    s16 rows[33];

    original = arg0;
    if (D_800BE9F0 == 0x1D) return arg0;
    { GameBC510Command *packet0 = arg0++; packet0->w0 = 0xDB0E0000; packet0->w1 = D_800D2454; }
    { GameBC510Command *packet1 = arg0++; packet1->w0 = 0xDA380007; packet1->w1 = (u32)D_800D23D0; }
    if (D_800BE616 != 0) {
        arg0 = func_150918EC(arg0);
        overflow = D_800BEBA4 < arg0 - *(D_800BE9C8 + D_800BE9C0) ? 1 : 0;
        if (overflow != 0) return original;
        return arg0;
    }
    if (D_800D2458 != 0) arg0 = func_150938BC(arg0);
    if (D_800C35EA == 1) return arg0;
    if (D_8008CD00 != 0) {
        step = 0x400;
        if (D_8008FE1C != 1.0f) {
            step = (s32)((f32)step / D_8008FE1C);
            for (index = 0; index < 33; index++) *(rows + index) = (s32)((f32)index * D_8008FE1C);
        } else {
            for (index = 0; index < 33; index++) *(rows + index) = index;
        }
        arg0 = func_15093B58(arg0, step, rows, 0x2C30, 1);
    }
    if (D_800D2428.x != (f32)D_8009DCB4[0]) arg0 = func_150900F0(arg0, 0);
    else if (D_800D2588 != 0) {
        func_1518CA04(0xB8);
        D_800D2588 = 0;
    }
    arg0 = func_150911F4(arg0);
    arg0 = func_15094F40(arg0);
    arg0 = func_15090630(arg0);
    arg0 = func_15096934(arg0);
    overflow = D_800BEBA4 < arg0 - *(D_800BE9C8 + D_800BE9C0) ? 1 : 0;
    if (overflow != 0) return original;
    return arg0;
}
s32 func_1518C900(s32);
void func_15043E68(s32, f32, f32, f32, f32, f32, f32);
void func_15043EC8(void *, f32, f32, f32, f32, f32, f32);
void func_150A7790(void *, s32);
void func_150A7A48(void *, void *, void *);
void func_150A7CB0(void *, f32, f32, f32);
void func_150A8050(void *, f32, f32, f32);
extern s16 D_8008FDCC;
extern s16 D_8009DC90[][3];
extern f32 D_8009DD1C;
extern u8 D_800CC49A;
extern f32 D_800D2438[];

GameBC510Command *func_150900F0(GameBC510Command *dl, s32 mode) {
    s32 i;
    s32 count;
    f32 x;
    f32 y;
    f32 z;
    f32 scale;
    f32 mtx[4][4];
    f32 base[4][4];
    GameBC510Node *node;
    s32 list;

    if (D_800D2588 == 0) {
        D_800D2588 = func_1518C900(0xB8);
    }
    { GameBC510Command *packet = dl++; packet->w0 = 0xD9F1FDFE; packet->w1 = 0; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xD7000002; packet->w1 = 0xFFFFFFFF; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xD9FFFFFF; packet->w1 = 0x400; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xFA000000; packet->w1 = 0xFF; }
    if (mode == 0) {
        { GameBC510Command *packet = dl++; packet->w0 = 0xEF08AC0F; packet->w1 = 0x55204C; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xFC127E24; packet->w1 = 0xFFFFF9FC; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xFB000000; packet->w1 = 0; }
    } else {
        { GameBC510Command *packet = dl++; packet->w0 = 0xDB0E0000; packet->w1 = D_800D2454; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xDA380007; packet->w1 = (u32)D_800D23D0; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xEF08AC0F; packet->w1 = 0x5041CC; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xFC12D225; packet->w1 = 0xFFA7FFFF; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xFB000000; packet->w1 = (D_8008FDCC & 0xFF) | 0xFFFFFF00; }
    }
    count = D_800D2456;
    list = D_800D2588;
    if (mode != 0) {
        x = D_8009DCB4[3] - 54.0f;
        y = D_8009DCB4[4] - 52.0f;
        z = D_8009DCB4[5] - D_8009DD1C;
        count = D_800CC49A;
        func_150A8050(base, 50.0f, -20.0f, -20.0f);
        scale = 1.0f;
        {
            GameBC510Command *cmd;
            u32 op;

            cmd = (GameBC510Command *)list;
            do {
                op = (cmd->w0 >> 24) & 0xFF;
                if (op != 0xEF) {
                    if (op == 0xFC) {
                        cmd->w0 = 0;
                    }
                } else {
                    cmd->w1 = 0x5041C8;
                }
                cmd++;
            } while (op != 0xDF);
        }
    } else {
        x = D_800D2428.x;
        y = D_800D2428.y;
        z = D_800D2428.z;
        func_150A8050(base, D_800D2438[0] + 50.0f, -20.0f, D_800D2438[2] + -20.0f);
    }
    func_15043EC8(base, 1.0f, 1.0f, 1.0f, x, y, z);
    for (i = 0; i < count; i++) {
        if (mode == 0) {
            scale = D_800D2410[i];
        }
        func_150A7CB0(mtx, scale, scale, scale);
        mtx[3][0] = D_8009DC90[i][0];
        mtx[3][1] = D_8009DC90[i][1];
        mtx[3][2] = D_8009DC90[i][2];
        func_150A7A48(mtx, base, mtx);
        func_150A7790(mtx, (s32)&D_800D2590[i][D_800BE9C0]);
        { GameBC510Command *packet = dl++; packet->w0 = 0xDA380003; packet->w1 = (u32)&D_800D2590[i][D_800BE9C0]; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xDE000000; packet->w1 = list; }
    }
    if (mode == 0) {
        for (node = D_800D245C; node != NULL; node = node->next) {
            func_15043E68((s32)&node->matrices[D_800BE9C0], node->field9C[0], node->field9C[1], node->field9C[2],
                          node->field84[0], node->field84[1], node->field84[2]);
            { GameBC510Command *packet = dl++; packet->w0 = 0xDA380003; packet->w1 = (u32)&node->matrices[D_800BE9C0]; }
            { GameBC510Command *packet = dl++; packet->w0 = 0xDE000000; packet->w1 = list; }
        }
    }
    return dl;
}

typedef struct GameBC510Sprite {
    u8 pad0[6];
    s16 width;
    s16 height;
    u8 alpha;
    u8 padB[2];
    u8 flags;
    u8 padE[2];
    void *texture;
} GameBC510Sprite;

s32 func_15095A48(s32, void *, f32, f32);
s32 func_1510D0EC(s32, s32 *, s32, s32);
s32 func_15094F70();
extern s32 D_800903D4;
extern s32 D_80091840;
extern f32 D_8009DD20;
extern f32 D_8009DD24;
extern s32 D_800BE9E4;

GameBC510Command *func_15090630(GameBC510Command *dl) {
    GameBC510Sprite sprite;
    s32 i;
    s32 first;
    f32 wave;
    s16 x;
    s16 y;
    s32 flags;
    s32 remaining;
    s16 dim;
    s32 loaded;

    sprite.alpha = 0xFF;
    sprite.flags = 0;
    { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xFCFFB5FF; packet->w1 = 0xFFFCFE38; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xEF102C0F; packet->w1 = 0x0C184244; }
    first = 1;
    for (i = 0; i < 6; i++) {
        if (D_800D2460[i].state == 1 || D_800D2460[i].state == 2) {
            if (first != 0) {
                func_1510D0EC(D_80091840, &loaded, 3, 0);
                first = 0;
                dl = (GameBC510Command *)func_15094F70((s32)dl, &D_800903D4,
                                                       0, &sprite, 0, 0, 0, 2, 3);
            }
            wave = func_15048A40(D_800D2460[i].phase);
            x = D_800D2460[i].x;
            y = D_800D2460[i].y;
            sprite.width = D_800D2460[i].size * ((0.2f * wave) + 1.0f);
            sprite.height = D_800D2460[i].size * ((-0.2f * wave) + 1.0f);
            dl = (GameBC510Command *)func_15095A48((s32)dl, &sprite, (f32)x, (f32)y);
        }
    }
    first = 1;
    for (i = 0; i < 6; i++) {
        flags = 0;
        if (D_800D2460[i].state == 3) {
            dim = D_800D2460[i].size;
            x = D_800D2460[i].x;
            y = D_800D2460[i].y;
            sprite.width = dim;
            sprite.height = dim;
            if ((func_150ADA20() & 0xFFU) < 0x80U) {
                flags = 1;
            }
            if ((func_150ADA20() & 0xFFU) < 0x80U) {
                flags |= 2;
            }
            sprite.flags = flags;
            if (first != 0) {
                first = 0;
                dl = (GameBC510Command *)func_15094F70((s32)dl, &D_80091840,
                                                       0, &sprite, 0, 0, 0, 2, 3);
            }
            dl = (GameBC510Command *)func_15095A48((s32)dl, &sprite, (f32)x, (f32)y);
            remaining = D_800D2460[i].timer;
            remaining -= D_800BE9E4;
            if (remaining < 0) {
                remaining = 0;
            }
            D_800D2460[i].timer = remaining;
        }
    }
    return dl;
}
typedef struct GameBC510MorphVertex {
    s16 pos[3];
    u8 color[4];
} GameBC510MorphVertex;

typedef struct GameBC510DisplayState {
    u8 matrices[0x80];
    u32 displayList;
    u32 buffers[2];
    GameBC510MorphVertex *frames[2];
    f32 blend;
    f32 blendSpeed;
    f32 progress;
    f32 x, fieldA4, y;
    f32 ySpeed;
    u16 resources[4];
    s16 timer;
    u8 alpha;
    u8 count;
} GameBC510DisplayState;
extern GameBC510DisplayState D_800D24C8;

void func_10023A10(void *, void *, s32);
s32 func_1502FE10(s32, void *, void *, void **, void *, s32, s32);
s32 func_1502B7F0(void **, s32, ...);
extern u16 D_8009025A;
extern u16 D_80090262;
extern u16 D_80090266;
extern u16 D_8009026E;
extern u16 D_80090272;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

/* One colour channel faded from white towards `to`; amount is 0..255. */
#define FADE_FROM_WHITE(to, amount) (255 + ((((to) - 255) * (amount)) >> 8))

void func_1509093C(void) {
    f32 low;
    f32 high;
    // RULE-EXCEPTION: frame, the ROM reserves a home at sp+0x94 that no instruction touches; without this local the
    // homes declared after it move up 4 bytes (score 166).
    f32 speed;
    s32 i;
    // RULE-EXCEPTION: frame, the ROM reserves a home at sp+0x8C that no instruction touches; without this local the
    // homes declared after it move up 4 bytes (score 158).
    s32 count;
    s32 amount;
    s32 level;
    s32 red;
    s32 green;
    s32 blue;
    u32 *header;
    u8 sp73;
    Vtx *vertices;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    GameBC510MorphVertex *base;
    Vtx *out;
    GameBC510MorphVertex *target;
    f32 blend;
    s32 midRed;
    s32 midGreen;
    s32 midBlue;
    u16 id;

    if (D_800CC2D0[0].unk_AD != 0) {
        level = D_800CC2D0[0].unk_B2;
    } else {
        level = 0;
    }
    if (level > 90) {
        if (D_800D24C8.alpha == 0) {
            D_800D24C8.alpha = 0xFF;
            // RULE-EXCEPTION: mixed zero spelling, blend takes its own zero (mtc1 zero,$ft0 at 0x15090994) apart from the
            // 0.0f of x, y and ySpeed (mtc1 zero,$fv0 at 0x150909A8); 0.0f here scores 945.
            D_800D24C8.blend = 0;
            D_800D24C8.blendSpeed = 0.02f;
            D_800D24C8.x = 0.0f;
            D_800D24C8.fieldA4 = 3.2f;
            D_800D24C8.y = 0.0f;
            D_800D24C8.ySpeed = 0.0f;
            D_800D24C8.timer = (func_150ADA20() & 0x3F) + 60;
        }
    } else {
        D_800D24C8.alpha = 0;
        return;
    }
    D_800D24C8.progress = D_800CC2D0[0].unk_B2 / 720.0f;
    if (D_800D24C8.progress > 1.0f) {
        D_800D24C8.progress = 1.0f;
    }
    if (level <= 1440) {
        D_800D24C8.blend += D_800D24C8.blendSpeed * D_800BE9E4;
        low = D_800D24C8.progress - 0.2f;
        if (low < 0.0f) {
            low = 0.0f;
        }
        if (D_800D24C8.blend <= low) {
            D_800D24C8.blend = (low + low) - D_800D24C8.blend;
            D_800D24C8.blendSpeed = -D_800D24C8.blendSpeed;
        } else {
            high = D_800D24C8.progress + 0.2f;
            if (high > 1.0f) {
                high = 1.0f;
            }
            if (high <= D_800D24C8.blend) {
                D_800D24C8.blend = (high + high) - D_800D24C8.blend;
                D_800D24C8.blendSpeed = -D_800D24C8.blendSpeed;
            }
        }
    }
    if (D_800D24C8.displayList == 0) {
        func_1502FE10(0xB9, &header, &sp73, (void **)&vertices, &sp68, (s32)&sp64, (s32)&sp60);
        D_800D24C8.displayList = *header;
        count = ((u32)header - (u32)vertices) / sizeof(Vtx);
        D_800D24C8.count = count;
        D_800D24C8.buffers[0] = (u32)vertices;
        D_800D24C8.buffers[1] = (u32)func_10003C40(D_800D24C8.count * sizeof(Vtx), 1, 2, 0);
        func_10023A10(vertices, (void *)D_800D24C8.buffers[1], D_800D24C8.count * sizeof(Vtx));
        D_800D24C8.frames[0] = func_10003C40(D_800D24C8.count * sizeof(GameBC510MorphVertex), 1, 0, 0);
        // RULE-EXCEPTION: same-role reuse, target walks frame 0 here and frame 1 in the blend loop: $v0 holds both
        // pointers (sh at 0x15090C10, lh at 0x15090D04); using base here scores 315.
        target = D_800D24C8.frames[0];
        for (i = 0; i < D_800D24C8.count; i++) {
            target[i].pos[0] = vertices[i].v.ob[0];
            target[i].pos[1] = vertices[i].v.ob[1];
            target[i].pos[2] = vertices[i].v.ob[2];
            target[i].color[0] = vertices[i].v.cn[0];
            target[i].color[1] = vertices[i].v.cn[1];
            target[i].color[2] = vertices[i].v.cn[2];
            target[i].color[3] = vertices[i].v.cn[3];
        }
        for (i = 1; i < 2; i++) {
            func_1502B7F0((void **)&D_800D24C8.frames[i], 2, 0x18, i - 1);
        }
    }
    base = D_800D24C8.frames[0];
    out = (Vtx *)D_800D24C8.buffers[D_800BE9C0];
    target = D_800D24C8.frames[1];
    blend = D_800D24C8.blend;
    for (i = 0; i < D_800D24C8.count; i++) {
        out[i].v.ob[0] = base[i].pos[0] + ((f32)target[i].pos[0] - base[i].pos[0]) * blend;
        out[i].v.ob[1] = base[i].pos[1] + ((f32)target[i].pos[1] - base[i].pos[1]) * blend;
        out[i].v.ob[2] = base[i].pos[2] + ((f32)target[i].pos[2] - base[i].pos[2]) * blend;
    }
    if (level < 480) {
        id = D_8009026E;
        D_800D24C8.resources[3] = id;
        D_800D24C8.resources[2] = id;
        id = D_8009025A;
        D_800D24C8.resources[1] = id;
        D_800D24C8.resources[0] = id;
    } else if (level < 960) {
        id = D_80090272;
        D_800D24C8.resources[3] = id;
        D_800D24C8.resources[2] = id;
        id = D_8009025A;
        D_800D24C8.resources[1] = id;
        D_800D24C8.resources[0] = id;
    } else if (level < 1200) {
        id = D_80090272;
        D_800D24C8.resources[3] = id;
        D_800D24C8.resources[2] = id;
        id = D_80090266;
        D_800D24C8.resources[1] = id;
        D_800D24C8.resources[0] = id;
    } else {
        id = D_80090272;
        D_800D24C8.resources[3] = id;
        D_800D24C8.resources[2] = id;
        id = D_80090262;
        D_800D24C8.resources[1] = id;
        D_800D24C8.resources[0] = id;
    }
    amount = (level - 720) * 255 / 480;
    if (amount < 0) {
        amount = 0;
    } else if (amount > 255) {
        amount = 255;
    }
    red = FADE_FROM_WHITE(104, amount);
    green = FADE_FROM_WHITE(91, amount);
    blue = FADE_FROM_WHITE(255, amount);
    midRed = FADE_FROM_WHITE(158, amount);
    midGreen = FADE_FROM_WHITE(161, amount);
    midBlue = FADE_FROM_WHITE(164, amount);
    // RULE-EXCEPTION: compiler-deleted dead store (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no store
    // here, so its value and position are a guess. It ends the clamped value before the colour loop, so the six channel
    // values stay in registers (computed at 0x15090EBC-0x15090F50, before the loop); without it 8620. Assigning level or
    // (level - 720) * 255 instead matches as well. The rule checker does not flag it.
    amount = 0;
    for (i = 0; i < D_800D24C8.count; i++) {
        if (i < 208) {
            out[i].v.cn[0] = (base[i].color[0] * red) >> 8;
            out[i].v.cn[1] = (base[i].color[1] * green) >> 8;
            out[i].v.cn[2] = (base[i].color[2] * blue) >> 8;
        } else if (i >= 220) {
            out[i].v.cn[0] = red;
            out[i].v.cn[1] = green;
            out[i].v.cn[2] = blue;
        } else {
            out[i].v.cn[0] = midRed;
            out[i].v.cn[1] = midGreen;
            out[i].v.cn[2] = midBlue;
        }
    }
    if (level > 1440) {
        D_800D24C8.ySpeed = 0.0f;
    } else if (level > 1200) {
        speed = fabsf(D_800D24C8.ySpeed);
        if (speed < 0.6f) {
            D_800D24C8.ySpeed = 0.6f;
        }
    } else if (D_800D24C8.timer != 0) {
        s32 timer = D_800D24C8.timer - D_800BE9E4;

        if (timer <= 0) {
            timer = 0;
            D_800D24C8.ySpeed = 0.2f;
            D_800D24C8.y = D_800BE9E4 * D_800D24C8.ySpeed;
        }
        D_800D24C8.timer = timer;
    }
    D_800D24C8.y += D_800D24C8.ySpeed * D_800BE9E4;
    if (D_800D24C8.y > 2.0f) {
        D_800D24C8.y = 4.0f - D_800D24C8.y;
        D_800D24C8.ySpeed = -D_800D24C8.ySpeed;
    } else if (D_800D24C8.y < -2.0f) {
        D_800D24C8.y = -4.0f - D_800D24C8.y;
        D_800D24C8.ySpeed = -D_800D24C8.ySpeed;
    } else if (D_800D24C8.timer == 0 && level < 1200 && D_800D24C8.y >= 0.0f &&
               D_800D24C8.y < D_800D24C8.ySpeed * D_800BE9E4) {
        D_800D24C8.timer = (func_150ADA20() & 0x3F) + 60;
        D_800D24C8.y = 0.0f;
        D_800D24C8.ySpeed = 0.0f;
    }
    if (level >= 1440 && D_800D24C8.x > -22.0f) {
        D_800D24C8.fieldA4 -= 0.25f * D_800BE9E4;
        D_800D24C8.x += D_800D24C8.fieldA4;
    }
}
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 D_80083440[], D_800835C0[], D_80084160[], D_80084190[];


GameBC510Command *func_150911F4(GameBC510Command *dl) {
    s32 address0, address1, address2, address3;
    f32 x;
    s32 loaded;
    f32 y;
    // RULE-EXCEPTION: frame, the reference reserves one more named home below &loaded (sp+0x90) that no instruction touches; without this local the frame is 0xa0 not 0xa8 (score 30); z = 0.0f or an unused word also score 0; address0..3 are real call results that likewise fill homes (one shared address scores 30, frame 0x98)
    f32 scale = 4.05f;

    if (D_800D24C8.alpha == 0) {
        return dl;
    }
    gSPDisplayList(dl++, D_80084160);
    gSPSetGeometryMode(dl++, 0x400);
    gSPClearGeometryMode(dl++, 0x0E0201);
    gSPClearGeometryMode(dl++, 0x420000);
    if (D_800D24C8.alpha < 0xFF) {
        gSPSegment(dl++, 8, D_80083440);
    } else {
        gSPSegment(dl++, 8, D_800835C0);
    }
    y = -11.0f + D_800D24C8.y;
    x = -1.0f - D_800D24C8.x;
    func_15043D90((s32)(D_800D24C8.matrices + (D_800BE9C0 << 6)), x, y, 0.0f,
                  scale, scale, scale, 667.0f, 152.0f, -1668.0f);
    gSPMatrix(dl++, D_800D24C8.matrices + (D_800BE9C0 << 6), G_MTX_NOPUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    gDPSetFogColor(dl++, 0, 0, 0, 0xFF);
    gDPSetPrimColor(dl++, 0xF2, 0, 0, 0, 0, 0);
    gDPSetEnvColor(dl++, 0, 0, 0, D_800D24C8.alpha);
    gSPSegment(dl++, 3, D_800D24C8.matrices + (D_800BE9C0 << 6));
    gSPSegment(dl++, 1, D_800D24C8.buffers[D_800BE9C0]);
    if (D_800D24C8.resources[0]) {
        address0 = func_1510D0EC(D_800D24C8.resources[0], &loaded, 3, 0);
        gSPSegment(dl++, 6, address0);
    }
    if (D_800D24C8.resources[1]) {
        address1 = func_1510D0EC(D_800D24C8.resources[1], &loaded, 3, 0);
        gSPSegment(dl++, 7, address1);
    }
    if (D_800D24C8.resources[2]) {
        address2 = func_1510D0EC(D_800D24C8.resources[2], &loaded, 3, 0);
        gSPSegment(dl++, 10, address2);
    }
    if (D_800D24C8.resources[3]) {
        address3 = func_1510D0EC(D_800D24C8.resources[3], &loaded, 3, 0);
        gSPSegment(dl++, 11, address3);
    }
    gSPDisplayList(dl++, D_800D24C8.displayList);
    gSPDisplayList(dl++, D_80084190);
    return dl;
}
s32 func_1510D0EC(s32, s32 *, s32, s32);
extern u8 D_D16[];

GameBC510Command *func_15091534(GameBC510Command *arg0, s32 arg1, u8 *arg2) {
    s32 address;

    *arg2 = 0;
    address = func_1510D0EC((s32)&D_D16 + arg1, 0, 3, 0);
    if (address != 0x80000000) {
        { GameBC510Command *command = arg0++; command->w0 = 0xFD500000; command->w1 = address; }
        { GameBC510Command *command = arg0++; command->w0 = 0xF5500000; command->w1 = 0x07098260; }
        { GameBC510Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
        { GameBC510Command *command = arg0++; command->w0 = 0xF3000000; command->w1 = 0x073FF000; }
        { GameBC510Command *command = arg0++; command->w0 = 0xE7000000; command->w1 = 0; }
        { GameBC510Command *command = arg0++; command->w0 = 0xF5400800; command->w1 = 0x00098260; }
        { GameBC510Command *command = arg0++; command->w0 = 0xF2000000; command->w1 = 0x000FC0FC; }
        { GameBC510Command *command = arg0++; command->w0 = 0xFD100000; command->w1 = address + 0x800; }
        { GameBC510Command *command = arg0++; command->w0 = 0xE6000000; command->w1 = 0; }
        { GameBC510Command *command = arg0++; command->w0 = 0xF0000000; command->w1 = 0x0603C000; }
        { GameBC510Command *command = arg0++; command->w0 = 0xEF00AC3F; command->w1 = 0x00504244; }
        *arg2 = 1;
    }
    return arg0;
}
extern u8 D_8009DCC0[];
extern u8 D_8009DCC4[];
extern u8 D_8009DCCC[];
extern u8 D_8009DCD4[];
extern u8 D_8009DCD8[];
extern u8 D_8009DCE0[];

void func_150916B4(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 seconds;
    s32 minutes;
    s32 shift;
    s32 hundredths;
    s32 rem;

    if (arg2 >= 0x57030) {
        arg2 = 0x57030;
    }
    hundredths = ((arg2 % 60) * 100) / 60;
    if (hundredths >= 100) {
        hundredths = 99;
    }
    arg0 -= 8;
    if (arg2 >= 0) {
        seconds = arg2 / 60;
        minutes = seconds / 60;
        if (minutes >= 10) {
            shift = 5;
        } else {
            shift = 0;
        }
        func_15042D94(arg0 - shift - 8, arg1, arg3, D_8009DCC0, minutes);
        rem = seconds % 60;
        func_15042D94(arg0, arg1, arg3, D_8009DCC4, rem);
        func_15042D94(arg0 + 0x10, arg1, arg3, D_8009DCCC, hundredths);
    } else {
        func_15042D94(arg0 - 8, arg1, arg3, D_8009DCD4);
        func_15042D94(arg0, arg1, arg3, D_8009DCD8);
        func_15042D94(arg0 + 0x10, arg1, arg3, D_8009DCE0);
    }
}
/* func_150918EC: score record (0x84 stride) and track timing records. */
typedef struct GameBC510Score {
    u8 pad00[0x1C];
    s32 unk1C;
    s32 unk20;
    u8 pad24[3];
    s8 unk27;
    u8 pad28[0x5C];
} GameBC510Score;

typedef struct GameBC510Track {
    u8 pad00[0x20];
    s32 unk20[4];
} GameBC510Track;

typedef struct GameBC510Lap {
    u8 pad00[0x46];
    s16 laps[4];
} GameBC510Lap;

s32 func_150859AC(s16, s16);
extern s32 D_80082FA0;
extern s8 D_80087270[];
extern GameBC510Score *D_800872A0;
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern u16 D_8008FDBC;
extern u16 D_8008FDC0;
extern GameBC510Lap *D_8008FDD4;
extern u8 D_8009DCE8[], D_8009DCEC[], D_8009DCF4[], D_8009DCF8[];
extern u8 D_800BEAC1;
extern s8 D_800E0AC0[];
extern GameBC510Track *D_800E0BD8;
extern s8 D_800E0BE7;
extern u8 D_CF1[], D_CF2[], D_D13[], D_D14[];
extern u8 D_800873B4[], D_800873BC[], D_800873C4[], D_800873C8[];
/*
 * D_80087390 opens this unit's .data; the four zero bytes at 0x800873B0 are the initializer of the local bars, which
 * func_150918EC copies whole into its frame (0x15091920). The tables at the end of this file complete the section.
 */
Gfx D_80087390[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};

/* The flag bytes at sp+0x215..sp+0x217; func_15091534 writes loaded through its address. */
typedef struct GameBC510HudFlags {
    u8 unk_0;
    u8 barMode;
    u8 started;
    u8 loaded;
} GameBC510HudFlags;

GameBC510Command *func_150918EC(GameBC510Command *dl) {
    s32 i;
    // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): besides the loop index, j holds the
    // unk_128 bits, a model kind and the map texture. The ROM keeps each in $s1 (lbu at 0x150926F0 and 0x15092C18, the
    // D_CF2/D_CF1 address at 0x1509313C-0x15093154) but does not show which local held it: the bits in offset match as
    // well. Locals of their own score 8979 (bits), 544 (kind) and 4041 (texture). The rule checker does not flag it.
    s32 j;
    s32 left;
    s32 top;
    s32 x;
    s32 y;
    s32 value;
    s32 icon;
    s32 count;
    s32 kind;
    s32 tileS;
    s32 tileT;
    s32 width;
    s32 offset;
    s32 right;
    s32 tex;
    s32 size;
    s32 total;
    s32 adjust;
    s16 *row;
    s32 rowA;
    s32 rowB;
    s32 shift;
    s32 step;
    GameBC510HudFlags flags;
    u8 bars[4] = { 0, 0, 0, 0 };
    s8 showCross;
    s8 lap;
    s16 rows[33];
    GameBC510Player *racer;

    flags.barMode = 0;
    showCross = 0;
    width = D_800BE628->right - D_800BE628->left;
    gSPDisplayList(dl++, D_80087390);
    func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
    step = 0x400;
    if (D_8008FE1C != 1.0f) {
        step /= D_8008FE1C;
        for (j = 0; j < 33; j++) { rows[j] = j * D_8008FE1C; }
    } else {
        for (j = 0, row = rows; j < 33; j++, row++) { *row = j; }
    }
    if (D_8008FDC0 & 0xC02) {
        flags.started = 0;
        flags.loaded = 0;
        for (i = 0; i <= D_80082FA0; i++) {
            if (D_80087270[i] != 10) {
                left = D_800BE628[i].left;
                top = D_800BE628[i].top + rows[6];
                if (D_8008FDC0 & 2) {
                    if (!flags.started) {
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM
                        // shows no test here, so its wording and position are a guess; without it the $a0 copy at
                        // 0x15091BE4 moves after the store of started at 0x15091BEC (score 60).
                        if (D_D14) {}
                        flags.started = 1;
                        tex = func_1510D0EC((s32)D_D14, NULL, 3, 0);
                        if (tex != 0x80000000) {
                            { GameBC510Command *packet = dl++; packet->w0 = 0xFD180000; packet->w1 = tex; }
                            { GameBC510Command *packet = dl++; packet->w0 = 0xF5180000; packet->w1 = 0x07094250; }
                            { GameBC510Command *packet = dl++; packet->w0 = 0xE6000000; packet->w1 = 0; }
                            { GameBC510Command *packet = dl++; packet->w0 = 0xF3000000; packet->w1 = 0x073FF000; }
                            { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
                            { GameBC510Command *packet = dl++; packet->w0 = 0xF5181000; packet->w1 = 0x00094250; }
                            { GameBC510Command *packet = dl++; packet->w0 = 0xF2000000; packet->w1 = 0x0007C07C; }
                            flags.loaded = 1;
                        }
                        { GameBC510Command *packet = dl++; packet->w0 = 0xEF002C3F; packet->w1 = 0x00504244; }
                        { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
                        { GameBC510Command *packet = dl++; packet->w0 = 0xFB000000; packet->w1 = 0xFFFFFF80; }
                    }
                    x = rows[5] + left;
                    value = func_150859AC(i, 3);
                    tileS = D_800873C4[value & 3] << 5; tileT = D_800873C8[value >> 2] << 5;
                    if (flags.loaded) {
                        gSPScisTextureRectangle(dl++, x << 2, top << 2, (rows[5] + x) << 2, (rows[7] + top) << 2,
                                                G_TX_RENDERTILE, tileS, tileT, step, step);
                    }
                }
                if (D_8008FDC0 & 0x400) {
                    x = (width >> 1) + left - 8;
                    if (D_8008FE1C != 1.0f) {
                        x -= 8;
                    }
                    func_15042D94(x, top, 0x41, D_8009DCE8, D_8008FDD4->laps[i]);
                }
                if (D_8008FDC0 & 0x800) {
                    x = (width >> 1) + left + 0x10;
                    if (D_8008FE1C != 1.0f) {
                        x += 0x10;
                    }
                    func_15042D94(x, top, 0x41, D_8009DCEC, D_800E0BD8->unk20[D_800E0AC0[i]]);
                }
            }
        }
    }
    if (D_8008FDC0 & 0x14) {
        flags.started = 0;
        flags.loaded = 0;
        for (i = 0; i <= D_80082FA0; i++) {
            if (D_80087270[i] != 10) {
                left = D_800BE628[i].left + rows[5];
                right = D_800BE628[i].right - rows[5];
                top = D_800BE628[i].top + rows[5];
                if (D_8008FDC0 & 4) {
                    racer = &D_800CC2D0[i];
                    count = 1;
                    kind = racer->model->flags & 0x7F;
                    if (racer->kind == 0x1F) {
                        kind = 0;
                    }
                    switch (kind) {
                    case 0x9:
                        icon = 0;
                        break;
                    case 0x16:
                        icon = 1;
                        break;
                    case 0x14:
                    case 0x3F:
                        icon = 3;
                        break;
                    case 0x20:
                        icon = 5;
                        break;
                    case 0x18:
                    case 0x41:
                        icon = 6;
                        break;
                    case 0x15:
                        icon = 7;
                        break;
                    case 0x22:
                        icon = 9;
                        break;
                    case 0x23:
                        icon = 10;
                        break;
                    case 0x21:
                        icon = 12;
                        break;
                    case 0x24:
                        icon = 13;
                        break;
                    case 0x25:
                        icon = 14;
                        break;
                    case 0x26:
                    case 0x3A:
                        icon = -1;
                        if (racer->active != 0) {
                            showCross = 1;
                        }
                        break;
                    case 0x38:
                        icon = -1;
                        break;
                    case 0x32:
                    case 0x33:
                        count = racer->model->unk_1AE;
                        icon = 11;
                        break;
                    case 0x40:
                        icon = 4;
                        adjust = -3;
                        break;
                    default:
                        if (D_800BE9F0 == 0x1A) {
                            icon = 4;
                            adjust = 4;
                        } else {
                            icon = -1;
                        }
                        break;
                    }
                    if (racer->unk_13C != 0) {
                        icon = -1;
                    }
                    if (icon >= 0) {
                        offset = 0;
                        if (!flags.started) {
                            flags.started = 1;
                            dl = func_15091534(dl, 0, &flags.loaded);
                        }
                        x = (right - rows[25]) << 2;
                        tileT = D_800873B4[icon / 3] << 5;
                        size = rows[D_800873BC[icon / 3]] << 2;
                        if (icon == 4) {
                            offset = 4;
                            size -= 8;
                            tileT += adjust << 5;
                        }
                        if (icon == 1) {
                            size -= 4;
                        }
                        do {
                            if (flags.loaded) {
                                gSPTextureRectangle(dl++, x, (top << 2) + offset, (rows[22] << 2) + x,
                                                    (top << 2) + size + offset, G_TX_RENDERTILE,
                                                    ((icon % 3) * 25) << 5, tileT, step, step);
                            }
                            x -= 0x48;
                        } while (--count > 0);
                    }
                }
                if (D_8008FDC0 & 0x10) {
                    if (!flags.started) {
                        dl = func_15091534(dl, 0, &flags.loaded);
                    }
                    value = func_150859AC(i, 4);
                    x = rows[22] + left;
                    count = ((value + 1) >> 1) * 5;
                    if (count != 0 && flags.loaded) {
                        gSPTextureRectangle(dl++, (x - rows[count]) << 2, top << 2, x << 2,
                                            (rows[4] << 2) + (top << 2), G_TX_RENDERTILE, 0x620, 0xA0, step, step);
                    }
                    count = (value >> 1) * 5;
                    if (count != 0 && flags.loaded) {
                        gSPTextureRectangle(dl++, (x - rows[count]) << 2, (rows[5] << 2) + (top << 2), x << 2,
                                            (rows[9] << 2) + (top << 2), G_TX_RENDERTILE, 0x620, 0xA0, step, step);
                    }
                }
            }
        }
    }
    if (D_8008FDC0 & 4) {
        s32 toff;

        flags.started = 0;
        flags.loaded = 0;
        for (i = 0; i <= D_80082FA0; i++) {
            if (D_80087270[i] != 10) {
                right = D_800BE628[i].right - 5.0f;
                top = D_800BE628[i].top + 5.0f;
                racer = &D_800CC2D0[i];
                count = 1;
                icon = -1;
                toff = 0;
                if (racer->kind == 0x1E) {
                    j = racer->model->unk_128;
                    if (j & 1) {
                        icon = 6;
                        shift = 4;
                    } else if (j & 2) {
                        icon = 3;
                    } else if (j & 0x80) {
                        icon = 0;
                        shift = 6;
                    } else if (j & 0x10) {
                        icon = 9;
                        shift = -3;
                    }
                    if (icon >= 0 && icon != 3) {
                        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM
                        // shows no test here, so its wording and position are a guess; without it the constant 1 is
                        // loaded before the bars address at 0x15092754 (score 215).
                        if (bars[i]) {}
                        flags.barMode = 1;
                        if (shift > 0) {
                            bars[i] = racer->model->unk_12C >> shift;
                        } else {
                            bars[i] = racer->model->unk_12C << -shift;
                        }
                    }
                } else {
                    toff = 3;
                    switch (racer->model->flags & 0x7F) {
                    case 0x37:
                        icon = 7;
                        break;
                    case 0x38:
                        icon = 4;
                        break;
                    case 0x39:
                        icon = 10;
                        break;
                    case 0x30:
                    case 0x31:
                        count = racer->model->unk_1AE;
                        icon = 6;
                        break;
                    case 0x3E:
                        bars[i] = racer->model->unk_12C >> 4;
                        flags.barMode = 2;
                        break;
                    }
                }
                if (icon >= 0) {
                    if (!flags.started) {
                        flags.started = 1;
                        dl = func_15091534(dl, 1, &flags.loaded);
                    }
                    x = right - rows[25];
                    tileS = (icon % 3) * 25;
                    icon /= 3;
                    tileT = D_800873B4[icon] + toff;
                    tileS <<= 5;
                    tileT <<= 5;
                    do {
                        if (flags.loaded) {
                            gSPTextureRectangle(dl++, x << 2, top << 2, (x + rows[22]) << 2,
                                                (rows[D_800873BC[icon]] + top) << 2, G_TX_RENDERTILE,
                                                tileS, tileT, step, step);
                        }
                        x -= 0x12;
                    } while (--count > 0);
                }
            }
        }
    }
    if (flags.barMode != 0) {
        // RULE-EXCEPTION: variable reuse (maintainer ruling 2026-12-22, MATCH-PENDING): offset held the vertical icon
        // offset above and holds the horizontal bar inset here. The ROM keeps both in $s1 (0x1509225C, 0x15092A2C) but
        // does not show which local was shared: the inset in j matches as well; a separate local scores 1039. The rule
        // checker does not flag it.
        gDPPipeSync(dl++);
        { GameBC510Command *packet = dl++; packet->w0 = 0xEF002C3F; packet->w1 = 0x0F0A4004; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xFCFFFFFF; packet->w1 = 0xFFFDF6FB; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xFA000000; packet->w1 = 0xFF0000FF; }
        if (flags.barMode == 2) {
            offset = 15;
        } else {
            offset = 30;
        }
        for (i = 0; i <= D_80082FA0; i++) {
            if (bars[i] != 0) {
                x = (s32)D_800BE628[i].right - offset;
                y = (s32)D_800BE628[i].top + 10;
                gDPFillRectangle(dl++, x - bars[i], y, x, y + 4);
            }
        }
    }
    if (showCross) {
        tex = func_1510D0EC((s32)D_D13, NULL, 3, 0);
        { GameBC510Command *packet = dl++; packet->w0 = 0xFD100000; packet->w1 = tex; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xF5100000; packet->w1 = 0x07094250; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xE6000000; packet->w1 = 0; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xF3000000; packet->w1 = 0x073FF000; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xF5101000; packet->w1 = 0x00094250; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xF2000000; packet->w1 = 0x0007C07C; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xEF002C3F; packet->w1 = 0x00504244; }
        for (i = 0; i <= D_80082FA0; i++) {
            j = D_800CC2D0[i].model->flags & 0x7F;
            if (j == 0x26 || j == 0x3A) {
                x = ((s32)D_800BE628[i].right - 15) << 2;
                y = ((s32)D_800BE628[i].top + 5) << 2;
                switch (D_800BE9F0) {
                case 0x1A:
                case 0x3F:
                    rowA = 11;
                    rowB = 14;
                    tileS = 0x200;
                    tileT = 0x1E0;
                    break;
                default:
                    if (D_800CC2D0[i].unk_04 == 0x75 || D_800CC2D0[i].unk_04 == 0xB1) {
                        rowA = 5;
                        rowB = 20;
                        tileS = 0xC0;
                        tileT = 0x100;
                    } else if (D_800CC2D0[i].unk_04 == 0x3B) {
                        rowA = 11;
                        rowB = 14;
                        tileS = 0x200;
                        tileT = 0x1E0;
                    } else {
                        rowA = 8;
                        rowB = 9;
                        tileS = 0x240;
                        tileT = 0x60;
                    }
                    break;
                }
                for (j = 0; j < D_800CC2D0[i].model->unk_19A; j++) {
                    gSPScisTextureRectangle(dl++, x, y, (rows[rowA] << 2) + x, (rows[rowB] << 2) + y,
                                            G_TX_RENDERTILE, tileS, tileT, 0x400, step);
                    x -= 0x2C;
                }
            }
        }
    }
    if ((D_8008FDC0 & 0x80) && D_800872A0 != NULL) {
        total = D_800E0BE7;
        for (i = 0; i <= D_80082FA0; i++) {
            y = (s32)D_800BE628[i].top + 5;
            func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
            if (D_800872A0[i].unk20 > 0) {
                x = D_800BE628[i].left;
                func_150916B4(x + 0x17, y + 0x19, D_800872A0[i].unk20, 0xC0);
            }
            x = (s32)D_800BE628[i].left + (width >> 1);
            lap = D_800872A0[i].unk27 + 1;
            if (lap <= total) {
                func_15042D94(x, y, 0xC1, D_8009DCF4, D_800E0BD8->unk20[D_800E0AC0[i]]);
                func_15042D94((s32)D_800BE628[i].left + 0x1D, y + 0xE, 0xC1, D_8009DCF8, lap, total);
                func_150916B4(x, (s32)D_800BE628[i].bottom - 0xC, D_800872A0[i].unk1C, 0xC0);
            }
        }
    }
    if (D_800BEAC1 == 0 && (D_8008FDC0 & 0x1000)) {
        f32 scale;
        s32 radius;
        s32 rectX;
        s32 rectY;
        f32 dx;
        f32 dy;
        f32 px;
        s32 size;
        f32 pz;
        f32 centerX;
        f32 centerY;

        scale = 0.013f;
        x = ((s32)D_800BE628->right - rows[32]) << 2;
        if (D_8008FE1C != 1.0f) {
            radius = 6;
            scale *= 1.56f;
            size = 0x63;
        } else {
            radius = 4;
            size = 0x40;
        }
        if (D_8008FDBC & 0x40) {
            j = (s32)D_CF2;
        } else {
            j = (s32)D_CF1;
        }
        tex = func_1510D0EC(j, NULL, 3, 0);
        { GameBC510Command *packet = dl++; packet->w0 = 0xFD700000; packet->w1 = tex; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xF5700000; packet->w1 = 0x07098260; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xE6000000; packet->w1 = 0; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xF3000000; packet->w1 = 0x077FF000; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xF5681000; packet->w1 = 0x00098260; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xF2000000; packet->w1 = 0x000FC0FC; }
        { GameBC510Command *packet = dl++; packet->w0 = 0xEF002C3F; packet->w1 = 0x00504244; }
        for (i = 0; i < D_8008FD90; i++) {
            if (func_150859AC(i, 3) > 0) {
                y = ((s32)D_800BE628[i].top + rows[21] + rows[24]) << 2;
                { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
                { GameBC510Command *packet = dl++; packet->w0 = 0xFB000000; packet->w1 = 0xFFFFFF80; }
                { GameBC510Command *packet = dl++; packet->w0 = 0xFC129A25; packet->w1 = 0xFF37FFFF; }
                rectX = x - (rows[32] << 2);
                rectY = y - (rows[32] << 2);
                gSPScisTextureRectangle(dl++, rectX, rectY, (size << 2) + rectX, (size << 2) + rectY,
                                        G_TX_RENDERTILE, 0, 0, step, step);
                { GameBC510Command *packet = dl++; packet->w0 = 0xE7000000; packet->w1 = 0; }
                { GameBC510Command *packet = dl++; packet->w0 = 0xFC62FEC5; packet->w1 = 0xFFFFFBFD; }
                for (j = 0; j != 25; j++) {
                    if (j == i || (j < D_8008FD8C && func_150859AC(j, 3) > 0) || D_800CC2D0[j].team != 0) {
                        gDPPipeSync(dl++);
                        centerY = y + 3.4f;
                        centerX = x + 3.6f;
                        if (j == i) {
                            { GameBC510Command *packet = dl++; packet->w0 = 0xFB000000; packet->w1 = 0x00FF00FF; }
                        } else if (j < D_8008FD8C) {
                            { GameBC510Command *packet = dl++; packet->w0 = 0xFB000000; packet->w1 = 0xFF0000FF; }
                        } else {
                            { GameBC510Command *packet = dl++; packet->w0 = 0xFB000000; packet->w1 = 0xFFFFFFFF; }
                        }
                        dx = D_800CC2D0[j].x * scale;
                        dy = D_800CC2D0[j].z * scale;
                        px = (s32)dx;
                        pz = (s32)dy;
                        gSPScisTextureRectangle(dl++, (s32)(centerX + px) - radius, (s32)(centerY + pz) - radius, (s32)(centerX + px) + radius, (s32)(centerY + pz) + radius,
                                                G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                    }
                }
            }
        }
    }
    if (D_800BEAC1 == 0 && (D_8008FDC0 & 0x20)) {
        dl = func_15093B58(dl, step, rows, 0x2C30, 0);
    }
    return dl;
}
/* Call context: func_15093878: unique active project prototype */
void func_15093878(void);
extern u8 D_800D2458;

/* Descriptive role: timer_display_set_enabled.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_15093818(s32 enabled) {
    if ((enabled != 0) && (D_800D2458 == 0)) {
        D_800D2458 = 1;
        func_15093878();
        return;
    }
    if ((enabled == 0) && (D_800D2458 != 0)) {
        D_800D2458 = 0;
    }
}
extern void *func_10003C40(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 func_1518C900(s32 arg0);
extern s32 D_800D2448;
extern Mtx *D_800D244C;

/* Descriptive role: timer_display_init.
 * Evidence: docs/evidence/assets/naming/model_resource_role_names.md.
 */
void func_15093878(void) {
    D_800D2448 = func_1518C900(0xBA);
    D_800D244C = func_10003C40(0x80, 1, 1, 0);
}
void func_150A7D00(volatile s64 *, f32, f32, f32);
extern u8 D_11AD;
extern s32 D_800D2450;

#define _SHIFTL(v, s, w) ((u32)(((u32)(v) & ((0x01 << (w)) - 1)) << (s)))
GameBC510Command *func_150938BC(GameBC510Command *dl) {
    // RULE-EXCEPTION: constant-only locals, the reference converts them at run time (0x15093A88 li $t7,0x78 ... cvt.s.w); literal arguments score 1810
    s32 x = 0x78;
    s32 y = 0x81;
    s32 z = -0x12F;
    s32 digit;
    s32 value;
    s32 address;

    digit = 4;
    value = (D_800D2450 / 30) % 60;
    do {
        address = func_1510D0EC((s32)&D_11AD + value % 10, 0, 3, 0);
        if (address == 0x80000000) {
            return dl;
        }
        { GameBC510Command *packet = dl++; packet->w0 = _SHIFTL(0xDB, 24, 8) | _SHIFTL(6, 16, 8) | _SHIFTL(digit * 4, 0, 16); packet->w1 = address; }
        if (digit == 3) {
            value = (D_800D2450 / 30) / 60;
        } else {
            value /= 10;
        }
        digit--;
    } while (digit != 0);
    func_150A7D00((s64 *)&D_800D244C[D_800BE9C0], x, y, z);
    { GameBC510Command *packet = dl++; packet->w0 = 0xDA380003; packet->w1 = (u32)&D_800D244C[D_800BE9C0]; }
    { GameBC510Command *packet = dl++; packet->w0 = 0xDE000000; packet->w1 = D_800D2448; }
    return dl;
}
f32 func_15047C00(f32);
f32 func_15047D60(f32);
s32 func_150859AC(s16, s16);
u8 func_15085DA8(f32);
extern s8 D_8008FD8C;
extern s8 D_8008FD90;
extern u8 D_800AB62C[];
extern u16 D_800E0BCC;
extern u8 D_CF2[];

GameBC510Command *func_15093B58(GameBC510Command *dl, s32 step, s16 *rows, s32 mode, u8 zoomed) {
    s32 texture;
    f32 range;
    f32 zoom;
    f32 sinA;
    f32 cosA;
    s32 j;
    f32 angle;
    s32 team;
    f32 rangeSq;
    f32 dx;
    f32 dz;
    s32 i;
    GameBC510Player *actor;
    s32 dsdx;
    s32 radius;
    s32 size;
    s8 otherLevel;
    s8 level;
    s32 other;

    range = 0.013499999f;
    rangeSq = 3136.0f;
    dsdx = step;
    radius = rows[16];
    if (zoomed) {
        zoom = 1.3290001f;
    } else {
        zoom = 1.0f;
    }
    if (D_8008FD90 == 1) {
        range = 0.02025f;
        rangeSq = 7744.0f;
        dsdx = step * 2 / 3;
        radius = rows[24];
    }
    range *= D_8008FE1C;
    rangeSq *= D_8008FE1C;
    size = (D_8008FE1C == 1.0f) ? 4 : 6;
    texture = func_1510D0EC((s32)&D_CF2[1], NULL, 3, 0);
    if (texture == (s32)0x80000000) {
        return dl;
    }
    gDPLoadTextureBlockS(dl++, texture, G_IM_FMT_IA, G_IM_SIZ_8b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
    gDPSetOtherMode(dl++, mode | 0xF, 0x504244);
    for (i = 0; i < D_8008FD90; i++) {
        if (func_150859AC(i, 3) > 0) {
            s32 rectSize;
            s32 scale;
            s32 x;
            s32 y;
            f32 px;
            f32 pz;
            s32 sx;
            s32 sy;
            GameBC510Player *target;
            struct108 *camera;
            struct108 *view;

            x = ((s32)(D_800BE628 + i)->right - rows[7] - radius) * 4;
            y = (rows[21] + (s32)(D_800BE628 + i)->top + radius) * 4;
            if (zoomed) {
                x -= 0x1C6;
                y -= 0x46;
            }
            gDPPipeSync(dl++);
            gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, 0x80);
            gDPSetCombineLERP(dl++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0);
            if (zoomed) {
                rectSize = radius * 4 * 0.85800004f;
                // RULE-EXCEPTION: cast, the reference converts the step to float and back (cvt.s.w at 0x15093ED0; trunc.w.s at 0x15093ED8) before scaling it; without the casts it scores 5209
                scale = (s32)(f32)dsdx * 1.1655011f;
            } else {
                rectSize = radius * 4;
                scale = dsdx;
            }
            gSPScisTextureRectangle(dl++, x - rectSize, y - rectSize, x + rectSize, y + rectSize, G_TX_RENDERTILE, 0, 0, scale, scale);
            gDPPipeSync(dl++);
            gDPSetCombineLERP(dl++, 1, 0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT, 1, 0, ENVIRONMENT, 0, 0, 0, 0, ENVIRONMENT);
            gDPSetEnvColor(dl++, 0xFF, 0x00, 0x00, 0xFF);
            camera = &D_800DBFF0[i];
            angle = camera->unk37C * 0.01745328f;
            sinA = func_15047D60(angle);
            cosA = func_15047C00(angle);
            if (D_800CC2D0[i].kind != 0x25) {
                px = D_800CC2D0[i].x;
                pz = D_800CC2D0[i].z;
                other = -1;
                level = func_15085DA8(D_800CC2D0[i].y);
            } else {
                other = 0;
                if (D_800CC2D0[i].view != NULL) {
                    view = D_800CC2D0[i].view;
                    if (view->unk23D == 3) {
                        other = 1;
                    }
                }
                target = &D_800CC2D0[other];
                px = target->x;
                pz = target->z;
                level = func_15085DA8(target->y);
            }
            for (j = 0; j < 25; j++) {
                if (j == i || j == other) {
                    continue;
                }
                actor = &D_800CC2D0[j];
                if (actor->kind != 0 && actor->team != 0) {
                    team = actor->team - 1;
                    if (j < D_8008FD8C) {
                        if (func_150859AC(j, 3) <= 0) {
                            team = -1;
                        } else if (func_150859AC(j, 4) <= 0) {
                            team = -1;
                        } else if (D_800E0BCC & (1 << j)) {
                            team = -1;
                        } else if (actor->active == 0) {
                            team = -1;
                        } else if ((actor->model->flags & 0x7F) == 0x21) {
                            team = -1;
                        }
                    }
                    if (team != -1) {
                        // RULE-EXCEPTION: in-place update, team becomes the offset of its three-byte colour in its own register (addu $t8,$s0,$s0 at 0x15094378; addu $s0,$t8,$s0 at 0x15094384); a separate local scores 2550, team *= 3 930, D_800AB62C[team][k] 485
                        team += team + team;
                        dx = (actor->x - px) * range;
                        dz = (actor->z - pz) * range;
                        if (dx * dx + dz * dz < rangeSq) {
                            gDPPipeSync(dl++);
                            gDPSetEnvColor(dl++, D_800AB62C[team], D_800AB62C[team + 1], D_800AB62C[team + 2], 0xFF);
                            sx = (s32)((dx * cosA - dz * sinA) * zoom) + x;
                            sy = (s32)((dx * sinA + dz * cosA) * zoom) + y;
                            gSPScisTextureRectangle(dl++, sx - size, sy - size, sx + size, sy + size, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                            otherLevel = func_15085DA8(actor->y);
                            if (level != otherLevel) {
                                gDPPipeSync(dl++);
                                gDPSetEnvColor(dl++, 0x00, 0x00, 0x00, 0xFF);
                                if (level < otherLevel) {
                                    gSPScisTextureRectangle(dl++, sx - size, sy - size - size, sx + size, sy - size, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                                } else if (otherLevel < level) {
                                    gSPScisTextureRectangle(dl++, sx - size, sy + size, sx + size, sy + size + size, G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return dl;
}

/*
 * The last tables of this unit's .data section, 0x80087390-0x800873CC plus end-of-object padding to 0x800873D0. The
 * section opens with D_80087390 and the initializer of a func_150918EC local, both above.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_800873B4[] = { 4, 16, 25, 39, 53 };
u8 D_800873BC[] = { 12, 9, 14, 12, 10 };
/* Indexed by the low and high bits of one func_150859AC result. */
u8 D_800873C4[] = { 1, 8, 15, 21 };
u8 D_800873C8[] = { 0, 8, 16, 0 };
