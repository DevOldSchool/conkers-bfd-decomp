#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include <PR/gbi.h>

/*
 * Reviewed source unit: src/game/game_BC510.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_1509093C
 * - func_150918EC
 * - func_15093B58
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
extern s8 D_800D246D;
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

typedef struct GameBC510Player {
    u8 unk_00[0xAD];
    u8 unk_AD;
    u8 unk_AE[4];
    u16 unk_B2;
} GameBC510Player;

extern GameBC510Player D_800CC2D0;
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
    if (D_800CC2D0.unk_AD != 0) {
        value = D_800CC2D0.unk_B2;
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
GameBC510Command *func_15093B58(GameBC510Command *, s32, s16 *, s32, s32);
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
#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/func_1509093C.s")
void func_15043D90(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
extern u8 D_80083440[], D_800835C0[], D_80084160[], D_80084190[];

typedef struct GameBC510DisplayState {
    u8 matrices[0x80];
    u32 displayList;
    u32 buffers[2];
    u8 pad8C[0x14];
    f32 x, fieldA4, y;
    u8 padAC[4];
    u16 resources[4];
    u8 padB8[2];
    u8 alpha;
} GameBC510DisplayState;
extern GameBC510DisplayState D_800D24C8;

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
#pragma GLOBAL_ASM("asm/nonmatchings/game_BC510/func_15093B58.s")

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
