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
 * TODO: Implement these source-unit functions:
 * - func_1509093C
 * - func_150918EC
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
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
extern s8 D_800D247D;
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
extern f32 D_8009DD28;
extern f32 D_8009DD2C;
extern f32 D_8009DD30;
extern f32 D_8009DD34;
extern f32 D_8009DD38;
extern f32 D_8009DD3C;
extern u16 D_800CC382;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

#if 0 /* CONKER_DEFERRED_CANDIDATE func_1509093C CURRENT (10320) */
void func_1509093C(void) {
    GameBC510MorphVertex *base;
    GameBC510MorphVertex *target;
    Vtx *out;
    s32 i;
    GameBC510MorphVertex *record;
    s32 timer;
    s32 value;
    s32 level;
    s32 fade;
    f32 delta;
    u32 *header;
    u8 sp73;
    Vtx *vertices;
    s32 sp68;
    s32 sp64;
    s32 sp60;
    f32 limit;
    f32 step;
    u32 red;
    u32 green;
    u32 blue;
    u32 midRed;
    u32 midGreen;
    u32 midBlue;
    u16 id;
    GameBC510MorphVertex **frame;

    if (D_800CC2D0[0].unk_AD != 0) {
        value = D_800CC2D0[0].unk_B2;
    } else {
        value = 0;
    }
    if (value >= 0x5B) {
        if (D_800D24C8.alpha == 0) {
            D_800D24C8.alpha = 0xFF;
            D_800D24C8.blend = 0;
            D_800D24C8.x = 0.0f;
            D_800D24C8.blendSpeed = D_8009DD28;
            D_800D24C8.y = 0.0f;
            D_800D24C8.ySpeed = 0.0f;
            D_800D24C8.fieldA4 = D_8009DD2C;
            D_800D24C8.timer = (func_150ADA20() & 0x3F) + 0x3C;
        }
    } else {
        D_800D24C8.alpha = 0;
        return;
    }
    D_800D24C8.progress = D_800CC382 / 720.0f;
    if (D_800D24C8.progress > 1.0f) {
        D_800D24C8.progress = 1.0f;
    }
    if (value < 0x5A1) {
        D_800D24C8.blend += D_800D24C8.blendSpeed * D_800BE9E4;
        limit = D_800D24C8.progress - D_8009DD30;
        if (limit < 0.0f) {
            limit = 0;
        }
        if (D_800D24C8.blend <= limit) {
            D_800D24C8.blendSpeed = -D_800D24C8.blendSpeed;
            D_800D24C8.blend = 2.0f * limit - D_800D24C8.blend;
        } else {
            limit = D_800D24C8.progress + D_8009DD34;
            if (limit > 1.0f) {
                limit = 1.0f;
            }
            if (limit <= D_800D24C8.blend) {
                D_800D24C8.blendSpeed = -D_800D24C8.blendSpeed;
                D_800D24C8.blend = 2.0f * limit - D_800D24C8.blend;
            }
        }
    }
    if (D_800D24C8.displayList == 0) {
        func_1502FE10(0xB9, &header, &sp73, (void **)&vertices, &sp68, (s32)&sp64, (s32)&sp60);
        D_800D24C8.displayList = *header;
        D_800D24C8.count = ((u32)header - (u32)vertices) / sizeof(Vtx);
        D_800D24C8.buffers[0] = (u32)vertices;
        D_800D24C8.buffers[1] = (u32)func_10003C40(D_800D24C8.count * sizeof(Vtx), 1, 2, 0);
        func_10023A10(vertices, (void *)D_800D24C8.buffers[1], D_800D24C8.count * sizeof(Vtx));
        record = func_10003C40(D_800D24C8.count * sizeof(GameBC510MorphVertex), 1, 0, 0);
        D_800D24C8.frames[0] = record;
        for (i = 0; i < D_800D24C8.count; i++) {
            record->pos[0] = vertices[i].v.ob[0];
            record->pos[1] = vertices[i].v.ob[1];
            record->pos[2] = vertices[i].v.ob[2];
            record->color[0] = vertices[i].v.cn[0];
            record->color[1] = vertices[i].v.cn[1];
            record->color[2] = vertices[i].v.cn[2];
            record->color[3] = vertices[i].v.cn[3];
            record++;
        }
        for (i = 1, frame = &D_800D24C8.frames[1]; i < 2; i++, frame++) {
            func_1502B7F0((void **)frame, 2, 0x18, i - 1);
        }
    }
    base = D_800D24C8.frames[0];
    out = (Vtx *)D_800D24C8.buffers[D_800BE9C0];
    target = D_800D24C8.frames[1];
    step = D_800D24C8.blend;
    for (i = 0; i < D_800D24C8.count; i++) {
        out[i].v.ob[0] = base[i].pos[0] + (target[i].pos[0] - (f32)base[i].pos[0]) * step;
        out[i].v.ob[1] = base[i].pos[1] + (target[i].pos[1] - (f32)base[i].pos[1]) * step;
        out[i].v.ob[2] = base[i].pos[2] + (target[i].pos[2] - (f32)base[i].pos[2]) * step;
    }
    if (value < 0x1E0) {
        id = D_8009026E;
        D_800D24C8.resources[3] = id;
        D_800D24C8.resources[2] = id;
        id = D_8009025A;
        D_800D24C8.resources[1] = id;
        D_800D24C8.resources[0] = id;
    } else if (value < 0x3C0) {
        id = D_80090272;
        D_800D24C8.resources[3] = id;
        D_800D24C8.resources[2] = id;
        id = D_8009025A;
        D_800D24C8.resources[1] = id;
        D_800D24C8.resources[0] = id;
    } else if (value < 0x4B0) {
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
    level = (value - 720) * 255;
    fade = level / 480;
    if (fade < 0) {
        fade = 0;
    } else if (fade > 0xFF) {
        fade = 0xFF;
    }
    green = ((fade * -164) >> 8) + 0xFF;
    red = ((fade * -151) >> 8) + 0xFF;
    midRed = ((fade * -97) >> 8) + 0xFF;
    midGreen = ((fade * -94) >> 8) + 0xFF;
    midBlue = ((fade * -91) >> 8) + 0xFF;
    blue = 0xFF;
    for (i = 0; i < D_800D24C8.count; i++) {
        if (i < 0xD0) {
            out[i].v.cn[0] = (s32)(base[i].color[0] * red) >> 8;
            out[i].v.cn[1] = (s32)(base[i].color[1] * green) >> 8;
            out[i].v.cn[2] = (s32)(base[i].color[2] * blue) >> 8;
        } else if (i >= 0xDC) {
            out[i].v.cn[0] = red;
            out[i].v.cn[1] = green;
            out[i].v.cn[2] = blue;
        } else {
            out[i].v.cn[0] = midRed;
            out[i].v.cn[1] = midGreen;
            out[i].v.cn[2] = midBlue;
        }
    }
    delta = D_800BE9E4;
    if (level >= 721 * 255) {
        D_800D24C8.ySpeed = 0.0f;
    } else if (level >= 481 * 255) {
        if (fabsf(D_800D24C8.ySpeed) < D_8009DD38) {
            D_800D24C8.ySpeed = D_8009DD38;
        }
    } else {
        if (D_800D24C8.timer != 0) {
            timer = D_800D24C8.timer - D_800BE9E4;
            if (timer <= 0) {
                timer = 0;
                D_800D24C8.ySpeed = D_8009DD3C;
                D_800D24C8.y = delta * D_800D24C8.ySpeed;
            }
            D_800D24C8.timer = timer;
        }
    }
    step = D_800D24C8.ySpeed * delta;
    D_800D24C8.y += step;
    if (D_800D24C8.y > 2.0f) {
        D_800D24C8.ySpeed = -D_800D24C8.ySpeed;
        D_800D24C8.y = 4.0f - D_800D24C8.y;
    } else if (D_800D24C8.y < -2.0f) {
        D_800D24C8.ySpeed = -D_800D24C8.ySpeed;
        D_800D24C8.y = -4.0f - D_800D24C8.y;
    } else if (D_800D24C8.timer == 0 && level < 480 * 255 && D_800D24C8.y >= 0.0f && D_800D24C8.y < step) {
        D_800D24C8.timer = (func_150ADA20() & 0x3F) + 0x3C;
        D_800D24C8.y = 0.0f;
        D_800D24C8.ySpeed = 0.0f;
    }
    if (level >= 720 * 255 && D_800D24C8.x > -22.0f) {
        D_800D24C8.fieldA4 -= 0.25f * D_800BE9E4;
        D_800D24C8.x += D_800D24C8.fieldA4;
    }
}
#endif /* CONKER_DEFERRED_CANDIDATE func_1509093C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/func_1509093C.s")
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
extern u8 D_D16;

GameBC510Command *func_15091534(GameBC510Command *arg0, s32 arg1, s8 *arg2) {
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
/* func_150918EC: per-player viewport (0x180 stride), score record (0x84 stride) and track timing records. */
typedef struct GameBC510Camera {
    u8 pad00[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    u8 pad34[0x14C];
} GameBC510Camera;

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
extern f32 D_8009DE6C, D_8009DE70, D_8009DE74, D_8009DE78;
extern u8 D_800BEAC1;
extern s8 D_800E0AC0[];
extern GameBC510Track *D_800E0BD8;
extern s8 D_800E0BE7;
extern u8 D_CF1[], D_CF2[], D_D13[], D_D14[];
extern Gfx D_80087390[];
extern u8 D_800873B0[4];
extern u8 D_800873B4[], D_800873BC[], D_800873C4[], D_800873C8[];
/*
 * TODO (typed m2c draft, round-42 HH5): frame 0x2a8 vs 0x278 (each gDP/gSP macro adds its _g block local, so
 * the remaining m2c temporaries must go). Display-list words are GBI macros except the 0xEF SetOtherMode words.
 * Left: remaining m2c names, loop shapes (for loops score slightly worse so far), flags template ownership (the
 * unit defines D_800873B0; a live build must drop it) and the jump-table rodata ranges (jtbl_8009DD4C,
 * jtbl_8009DE30).
 */
#if 0 /* CONKER_DEFERRED_CANDIDATE func_150918EC CURRENT (48668) */
GameBC510Command *func_150918EC(GameBC510Command *dl) {
    s32 var_a3;
    s32 temp_t2;
    s32 player;
    s32 temp_s3;
    s32 temp_s4;
    s32 temp_s5;
    s32 temp_s6;
    s32 temp_v0_3;
    s32 var_t0_2;
    s32 temp_t1;
    s32 var_s1_3;
    s32 var_s2;
    s32 viewWidth;
    s32 temp_lo;
    s32 var_t3;
    s32 var_t1;
    GameBC510Camera *temp_v0_7;
    GameBC510Player *actor;
    s32 rowShift;
    GameBC510Model *temp_a1_2;
    GameBC510Model *playerState;
    s32 var_v0_3;
    s32 sp21C;
    s32 scale;
    u8 textured;
    u8 loaded;
    u8 meters;
    u8 flags[4] = { 0, 0, 0, 0 };
    s8 flash;
    s16 rows[33];

    meters = 0;
    flash = 0;
    viewWidth = (s32)(((GameBC510Camera *)D_800BE628)[0].unk30 - ((GameBC510Camera *)D_800BE628)[0].unk2C);
    gSPDisplayList(dl++, D_80087390);
    func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
    scale = 0x400;
    if (D_8008FE1C != 1.0f) {
        scale = scale / D_8008FE1C;
        for (var_s1_3 = 0; var_s1_3 < 33; var_s1_3++) {
            rows[var_s1_3] = var_s1_3 * D_8008FE1C;
        }
    } else {
        for (var_s1_3 = 0; var_s1_3 < 33; var_s1_3++) {
            rows[var_s1_3] = var_s1_3;
        }
    }
    if (D_8008FDC0 & 0xC02) {
        loaded = 0;
        textured = 0;
        player = 0;
        if (D_80082FA0 >= 0) {
            do {
                if (D_80087270[player] != 0xA) {
                    temp_v0_7 = &((GameBC510Camera *)D_800BE628)[player];
                    temp_s6 = (s32) temp_v0_7->unk2C;
                    temp_s4 = (s32) ((f32) rows[6] + temp_v0_7->unk24);
                    if (D_8008FDC0 & 2) {
                        if (loaded == 0) {
                            loaded = 1;
                            temp_v0_3 = func_1510D0EC((s32)D_D14, 0, 3, 0);
                            if (temp_v0_3 != 0x80000000) {
                                gDPLoadTextureBlockS(dl++, temp_v0_3, G_IM_FMT_RGBA, G_IM_SIZ_32b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
                                textured = 1;
                            }
                            gDPSetOtherMode(dl++, 0x2C3F, 0x504244);
                            gDPPipeSync(dl++);
                            gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, 0x80);
                        }
                        temp_s3 = rows[5] + temp_s6;
                        temp_v0_3 = func_150859AC(player, 3);
                        temp_t1 = D_800873C8[temp_v0_3 >> 2] << 5;
                        temp_t2 = D_800873C4[temp_v0_3 & 3] << 5;
                        if (textured != 0) {
                            gSPScisTextureRectangle(dl++, temp_s3 * 4, temp_s4 * 4, (rows[5] + temp_s3) * 4, (rows[7] + temp_s4) * 4,
                                                    G_TX_RENDERTILE, temp_t2, temp_t1, scale, scale);
                        }
                    }
                    if (D_8008FDC0 & 0x400) {
                        temp_v0_3 = ((viewWidth >> 1) + temp_s6) - 8;
                        temp_s3 = temp_v0_3;
                        if (D_8008FE1C != 1.0f) {
                            temp_s3 = temp_v0_3 - 8;
                        }
                        func_15042D94(temp_s3, temp_s4, 0x41, D_8009DCE8, (s32) D_8008FDD4->laps[player]);
                    }
                    if (D_8008FDC0 & 0x800) {
                        temp_v0_3 = (viewWidth >> 1) + temp_s6 + 0x10;
                        temp_s3 = temp_v0_3;
                        if (D_8008FE1C != 1.0f) {
                            temp_s3 = temp_v0_3 + 0x10;
                        }
                        func_15042D94(temp_s3, temp_s4, 0x41, D_8009DCEC, D_800E0BD8->unk20[D_800E0AC0[player]]);
                    }
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }
    if (D_8008FDC0 & 0x14) {
        loaded = 0;
        textured = 0;
        player = 0;
        if (D_80082FA0 >= 0) {
            do {
                if (D_80087270[player] != 0xA) {
                    temp_v0_7 = &((GameBC510Camera *)D_800BE628)[player];
                    temp_s6 = (s32) (rows[5] + temp_v0_7->unk2C);
                    var_t3 = (s32) (temp_v0_7->unk30 - rows[5]);
                    temp_s4 = (s32) (rows[5] + temp_v0_7->unk24);
                    if (D_8008FDC0 & 4) {
                        actor = &(&D_800CC2D0)[player];
                        playerState = actor->model;
                        var_t0_2 = 1;
                        var_v0_3 = playerState->flags & 0x7F;
                        if (actor->kind == 0x1F) {
                            var_v0_3 = 0;
                        }
                        switch (var_v0_3) {
                        case 0x9:
                            var_s2 = 0;
                            break;
                        case 0x16:
                            var_s2 = 1;
                            break;
                        case 0x14:
                        case 0x3F:
                            var_s2 = 3;
                            break;
                        case 0x20:
                            var_s2 = 5;
                            break;
                        case 0x18:
                        case 0x41:
                            var_s2 = 6;
                            break;
                        case 0x15:
                            var_s2 = 7;
                            break;
                        case 0x22:
                            var_s2 = 9;
                            break;
                        case 0x23:
                            var_s2 = 0xA;
                            break;
                        case 0x21:
                            var_s2 = 0xC;
                            break;
                        case 0x24:
                            var_s2 = 0xD;
                            break;
                        case 0x25:
                            var_s2 = 0xE;
                            break;
                        case 0x26:
                        case 0x3A:
                            var_s2 = -1;
                            if (actor->active != 0) {
                                flash = 1;
                            }
                            break;
                        case 0x38:
                            var_s2 = -1;
                            break;
                        case 0x32:
                        case 0x33:
                            var_t0_2 = playerState->unk_1AE;
                            var_s2 = 0xB;
                            break;
                        case 0x40:
                            var_s2 = 4;
                            rowShift = -3;
                            break;
                        default:
                            var_s2 = -1;
                            if (D_800BE9F0 == 0x1A) {
                                var_s2 = 4;
                                rowShift = 4;
                            }
                            break;
                        }
                        if (actor->unk_13C != 0) {
                            var_s2 = -1;
                        }
                        if (var_s2 >= 0) {
                            var_s1_3 = 0;
                            if (loaded == 0) {
                                loaded = 1;
                                dl = func_15091534(dl, 0, &textured);
                            }
                            temp_lo = var_s2 / 3;
                            temp_s3 = (var_t3 - rows[25]) * 4;
                            var_t1 = D_800873B4[temp_lo] << 5;
                            var_a3 = rows[D_800873BC[temp_lo]] * 4;
                            if (var_s2 == 4) {
                                var_s1_3 = 4;
                                var_a3 -= 8;
                                var_t1 += rowShift << 5;
                            }
                            if (var_s2 == 1) {
                                var_a3 -= 4;
                            }
                            do {
                                var_t0_2 -= 1;
                                if (textured != 0) {
                                    gSPTextureRectangle(dl++, temp_s3, temp_s4 * 4 + var_s1_3, rows[22] * 4 + temp_s3,
                                                        temp_s4 * 4 + var_a3 + var_s1_3, G_TX_RENDERTILE, ((var_s2 % 3) * 25) << 5, var_t1, scale, scale);
                                }
                                temp_s3 -= 0x48;
                            } while (var_t0_2 > 0);
                        }
                    }
                    if (D_8008FDC0 & 0x10) {
                        s32 count;

                        if (loaded == 0) {
                            dl = func_15091534(dl, 0, &textured);
                        }
                        temp_v0_3 = func_150859AC(player, 4);
                        count = (s32) (temp_v0_3 + 1) >> 1;
                        temp_s3 = rows[22] + temp_s6;
                        if (((count * 5) != 0) && (textured != 0)) {
                            gSPTextureRectangle(dl++, (temp_s3 - rows[count * 5]) * 4, temp_s4 * 4, temp_s3 * 4,
                                                (rows[4] + temp_s4) * 4, G_TX_RENDERTILE, 0x620, 0xA0, scale, scale);
                        }
                        count = temp_v0_3 >> 1;
                        if (((count * 5) != 0) && (textured != 0)) {
                            gSPTextureRectangle(dl++, (temp_s3 - rows[count * 5]) * 4, (rows[5] + temp_s4) * 4, temp_s3 * 4,
                                                (rows[9] + temp_s4) * 4, G_TX_RENDERTILE, 0x620, 0xA0, scale, scale);
                        }
                    }
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }
    if (D_8008FDC0 & 4) {
        loaded = 0;
        textured = 0;
        player = 0;
        if (D_80082FA0 >= 0) {
            do {
                if (D_80087270[player] != 0xA) {
                    s32 var_v1_6;
                    s32 temp_s1;

                    temp_v0_7 = &((GameBC510Camera *)D_800BE628)[player];
                    actor = &(&D_800CC2D0)[player];
                    var_t3 = (s32) (temp_v0_7->unk30 - 5.0f);
                    temp_s4 = (s32) (temp_v0_7->unk24 + 5.0f);
                    var_t0_2 = 1;
                    var_s2 = -1;
                    var_v1_6 = 0;
                    if (actor->kind == 0x1E) {
                        temp_a1_2 = actor->model;
                        temp_s1 = temp_a1_2->unk_128;
                        if (temp_s1 & 1) {
                            var_s2 = 6;
                            sp21C = 4;
                        } else if (temp_s1 & 2) {
                            var_s2 = 3;
                        } else if (temp_s1 & 0x80) {
                            var_s2 = 0;
                            sp21C = 6;
                        } else if (temp_s1 & 0x10) {
                            var_s2 = 9;
                            sp21C = -3;
                        }
                        if ((var_s2 >= 0) && (var_s2 != 3)) {
                            meters = 1;
                            if (sp21C > 0) {
                                flags[player] = (s8) ((s32) temp_a1_2->unk_12C >> sp21C);
                            } else {
                                flags[player] = temp_a1_2->unk_12C << -sp21C;
                            }
                        }
                    } else {
                        temp_a1_2 = actor->model;
                        var_v1_6 = 3;
                        switch ((temp_a1_2->flags & 0x7F)) {
                        case 0x37:
                            var_s2 = 7;
                            break;
                        case 0x38:
                            var_s2 = 4;
                            break;
                        case 0x39:
                            var_s2 = 0xA;
                            break;
                        case 0x30:
                        case 0x31:
                            var_t0_2 = temp_a1_2->unk_1AE;
                            var_s2 = 6;
                            break;
                        case 0x3E:
                            flags[player] = (s8) ((s32) temp_a1_2->unk_12C >> 4);
                            meters = 2;
                            break;
                        }
                    }
                    if (var_s2 >= 0) {
                        if (loaded == 0) {
                            loaded = 1;
                            dl = func_15091534(dl, 1, &textured);
                        }
                        temp_lo = var_s2 / 3;
                        temp_s3 = var_t3 - rows[25];
                        do {
                            var_t0_2 -= 1;
                            if (textured != 0) {
                                gSPTextureRectangle(dl++, temp_s3 * 4, temp_s4 * 4, (temp_s3 + rows[22]) * 4,
                                                    (rows[D_800873BC[temp_lo]] + temp_s4) * 4, G_TX_RENDERTILE, ((var_s2 % 3) * 25) << 5,
                                                    (D_800873B4[temp_lo] + var_v1_6) << 5, scale, scale);
                            }
                            temp_s3 -= 0x12;
                        } while (var_t0_2 > 0);
                    }
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }
    if (meters != 0) {
        u8 *var_a0_3;

        gDPPipeSync(dl++);
        gDPSetOtherMode(dl++, 0x2C3F, 0x0F0A4004);
        gDPSetCombineMode(dl++, G_CC_PRIMITIVE, G_CC_PRIMITIVE);
        gDPSetPrimColor(dl++, 0, 0, 0xFF, 0x00, 0x00, 0xFF);
        player = 0;
        if (meters == 2) {
            var_s1_3 = 0xF;
        } else {
            var_s1_3 = 0x1E;
        }
        var_a0_3 = flags;
        if (D_80082FA0 >= 0) {
            do {
                if (*var_a0_3 != 0) {
                    temp_v0_7 = &((GameBC510Camera *)D_800BE628)[player];
                    temp_s3 = (s32) temp_v0_7->unk30 - var_s1_3;
                    temp_s5 = (s32) temp_v0_7->unk24 + 0xA;
                    gDPFillRectangle(dl++, temp_s3 - *var_a0_3, temp_s5, temp_s3, temp_s5 + 4);
                }
                player += 1;
                var_a0_3 += 1;
            } while (D_80082FA0 >= player);
        }
    }
    if (flash != 0) {
        GameBC510Player *other;
        s32 var_t2;
        s32 rowIndex;
        s16 temp_t9_6;
        s16 var_s3_5;

        player = 0;
        temp_v0_3 = func_1510D0EC((s32)D_D13, 0, 3, 0);
        gDPLoadTextureBlockS(dl++, temp_v0_3, G_IM_FMT_RGBA, G_IM_SIZ_16b, 32, 32, 0, G_TX_CLAMP, G_TX_CLAMP, 5, 5, G_TX_NOLOD, G_TX_NOLOD);
        gDPPipeSync(dl++);
        gDPSetOtherMode(dl++, 0x2C3F, 0x504244);
        other = &D_800CC2D0;
        if (D_80082FA0 >= 0) {
            do {
                temp_a1_2 = other->model;
                if (((temp_a1_2->flags & 0x7F) == 0x26) || ((temp_a1_2->flags & 0x7F) == 0x3A)) {
                    temp_v0_7 = &((GameBC510Camera *)D_800BE628)[player];
                    var_v0_3 = 0xB;
                    var_t2 = 0x200;
                    temp_s5 = (s32) temp_v0_7->unk24 + 5;
                    temp_t9_6 = temp_s5 * 4;
                    var_s3_5 = ((s32) temp_v0_7->unk30 - 0xF) * 4;
                    if ((D_800BE9F0 == 0x1A) || (D_800BE9F0 == 0x3F)) {
                        rowIndex = 0xE;
                        var_t1 = 0x1E0;
                    } else {
                        temp_v0_3 = other->unk_04;
                        rowIndex = 0x14;
                        var_t2 = 0xC0;
                        if ((temp_v0_3 == 0x75) || (temp_v0_3 == 0xB1)) {
                            var_v0_3 = 5;
                            var_t1 = 0x100;
                        } else {
                            rowIndex = 9;
                            if (temp_v0_3 == 0x3B) {
                                var_v0_3 = 0xB;
                                rowIndex = 0xE;
                                var_t2 = 0x200;
                                var_t1 = 0x1E0;
                            } else {
                                var_v0_3 = 8;
                                var_t2 = 0x240;
                                var_t1 = 0x60;
                            }
                        }
                    }
                    var_s1_3 = 0;
                    if ((s32) temp_a1_2->unk_19A > 0) {
                        do {
                            gSPScisTextureRectangle(dl++, var_s3_5, temp_t9_6, rows[var_v0_3] * 4 + var_s3_5,
                                                    rows[rowIndex] * 4 + temp_t9_6, G_TX_RENDERTILE, var_t2, var_t1, 0x400, scale);
                            var_s1_3 += 1;
                            var_s3_5 -= 0x2C;
                        } while (var_s1_3 < (s32) (other->model)->unk_19A);
                    }
                }
                player += 1;
                other = other + 1;
            } while (D_80082FA0 >= player);
        }
    }
    if ((D_8008FDC0 & 0x80) && (D_800872A0 != NULL)) {
        temp_s6 = D_800E0BE7;
        player = 0;
        if (D_80082FA0 >= 0) {
            do {
                s8 rank;

                temp_s5 = (s32) ((GameBC510Camera *)D_800BE628)[player].unk24 + 5;
                func_1504332C(0xFF, 0xFF, 0xFF, 0xFF);
                if (D_800872A0[player].unk20 > 0) {
                    func_150916B4((s32) ((GameBC510Camera *)D_800BE628)[player].unk2C + 0x17, temp_s5 + 0x19, D_800872A0[player].unk20, 0xC0);
                }
                rank = D_800872A0[player].unk27 + 1;
                temp_s3 = (s32) ((GameBC510Camera *)D_800BE628)[player].unk2C + (viewWidth >> 1);
                if (temp_s6 >= rank) {
                    func_15042D94(temp_s3, temp_s5, 0xC1, D_8009DCF4, D_800E0BD8->unk20[D_800E0AC0[player]]);
                    func_15042D94((s32) ((GameBC510Camera *)D_800BE628)[player].unk2C + 0x1D, temp_s5 + 0xE, 0xC1, D_8009DCF8, (s32) rank, (s32) temp_s6);
                    func_150916B4(temp_s3, (s32) ((GameBC510Camera *)D_800BE628)[player].unk28 - 0xC, D_800872A0[player].unk1C, 0xC0);
                }
                player += 1;
            } while (D_80082FA0 >= player);
        }
    }
    if ((D_800BEAC1 == 0) && (D_8008FDC0 & 0x1000)) {
        s32 barSize;
        f32 mapScale;
        s32 markerHalf;
        u8 *mapTexture;
        GameBC510Player *markerActor;

        mapScale = D_8009DE6C;
        player = 0;
        temp_s3 = ((s32) ((GameBC510Camera *)D_800BE628)[0].unk30 - rows[32]) * 4;
        if (D_8008FE1C != 1.0f) {
            markerHalf = 6;
            mapScale = D_8009DE6C * D_8009DE70;
            barSize = 0x63;
        } else {
            markerHalf = 4;
            barSize = 0x40;
        }
        if (D_8008FDBC & 0x40) {
            mapTexture = (u8 *) D_CF2;
        } else {
            mapTexture = (u8 *) D_CF1;
        }
        temp_v0_3 = func_1510D0EC((s32)mapTexture, 0, 3, 0);
        gDPLoadTextureBlockS(dl++, temp_v0_3, G_IM_FMT_IA, G_IM_SIZ_8b, 64, 64, 0, G_TX_CLAMP, G_TX_CLAMP, 6, 6, G_TX_NOLOD, G_TX_NOLOD);
        gDPSetOtherMode(dl++, 0x2C3F, 0x504244);
        if (D_8008FD90 > 0) {
            do {
                if (func_150859AC(player, 3) > 0) {
                    temp_s5 = (rows[24] + (s32) ((GameBC510Camera *)D_800BE628)[player].unk24 + rows[21]) * 4;
                    temp_t1 = temp_s3 - rows[32] * 4;
                    temp_t2 = temp_s5 - rows[32] * 4;
                    gDPPipeSync(dl++);
                    gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, 0x80);
                    gDPSetCombineLERP(dl++, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0, ENVIRONMENT, 0, TEXEL0, 0,
                                      ENVIRONMENT, 0);
                    gSPScisTextureRectangle(dl++, temp_t1, temp_t2, barSize * 4 + temp_t1, barSize * 4 + temp_t2,
                                            G_TX_RENDERTILE, 0, 0, scale, scale);
                    gDPPipeSync(dl++);
                    gDPSetCombineLERP(dl++, 1, 0, ENVIRONMENT, 0, 0, 0, 0, 1, 1, 0, ENVIRONMENT, COMBINED, 0, COMBINED, 0,
                                      PRIMITIVE);
                    markerActor = &D_800CC2D0;
                    var_s1_3 = 0;
                    do {
                        if ((var_s1_3 == player) || ((var_s1_3 < D_8008FD8C) && (func_150859AC(var_s1_3, 3) > 0)) || (markerActor->team != 0)) {
                            gDPPipeSync(dl++);
                            if (var_s1_3 == player) {
                                gDPSetEnvColor(dl++, 0x00, 0xFF, 0x00, 0xFF);
                            } else if (var_s1_3 < D_8008FD8C) {
                                gDPSetEnvColor(dl++, 0xFF, 0x00, 0x00, 0xFF);
                            } else {
                                gDPSetEnvColor(dl++, 0xFF, 0xFF, 0xFF, 0xFF);
                            }
                            var_s2 = (s32) ((f32) temp_s3 + D_8009DE78 + (f32) (s32) (markerActor->x * mapScale));
                            var_t1 = (s32) ((f32) temp_s5 + D_8009DE74 + (f32) (s32) (markerActor->z * mapScale));
                            gSPScisTextureRectangle(dl++, var_s2 - markerHalf, var_t1 - markerHalf, var_s2 + markerHalf, var_t1 + markerHalf,
                                                    G_TX_RENDERTILE, 0, 0, 0x400, 0x400);
                        }
                        var_s1_3 += 1;
                        markerActor++;
                    } while (var_s1_3 != 0x19);
                }
                player += 1;
            } while (player < D_8008FD90);
        }
    }
    if ((D_800BEAC1 == 0) && (D_8008FDC0 & 0x20)) {
        dl = func_15093B58(dl, scale, &rows[0], 0x2C30, 0);
    }
    return dl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_150918EC */
#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/func_150918EC.s")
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
 * This unit's complete .data section, 0x80087390-0x800873CC plus end-of-object padding to 0x800873D0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_80087390[] = {
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPPipeSync(),
    gsDPSetCombineMode(G_CC_DECALRGBA, G_CC_DECALRGBA),
    gsSPEndDisplayList(),
};
/* func_150918EC copies these four bytes whole into its frame: likely a local initializer. */
u8 D_800873B0[4] = { 0, 0, 0, 0 };
u8 D_800873B4[] = { 4, 16, 25, 39, 53 };
u8 D_800873BC[] = { 12, 9, 14, 12, 10 };
/* Indexed by the low and high bits of one func_150859AC result. */
u8 D_800873C4[] = { 1, 8, 15, 21 };
u8 D_800873C8[] = { 0, 8, 16, 0 };
