#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1A6360.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_animated_emission_controllers.md
 */

void func_15178EB0(void) {
    D_800DD434 = 0;
    D_800DD446 = 0;
    D_800DD444 = 0x258;
    D_800DD432 = 0xF0;
    D_800DD433 = 0x14;
    D_800DD436 = 0;
    D_800DD440 = NULL;
}
void func_10004074(s32);
void func_100111C8(u16);

void func_15178EFC(s32 arg0) {
    s32 i;
    void *entry;

    if (arg0 == 2) {
        D_800DD434 = 0;
        D_800DD446 = 0;
        if (D_800DD440 != NULL) {
            for (i = 0; i < 300; i++) {
                entry = D_800DD440[i];
                if (entry != NULL) {
                    func_1516972C(entry);
                    D_800DD440[i] = NULL;
                }
            }
            func_10004074((s32)D_800DD440);
            D_800DD440 = NULL;
        }
        func_100111C8(D_800DD430);
        D_800DD444 = 0;
        D_800DD436 = 0;
        return;
    }
    if (arg0 == 3) {
        if (D_800DD446 == 0) {
            D_800DD444 = 0x258;
        } else if (D_800DD446 == 3) {
            D_800DD446 = 1;
        }
        D_800DD434 = arg0;
        return;
    }
    D_800DD434 = arg0;
}
void *func_10003C40(s32, s32, s32, s32);
void func_1000F85C(u16, s32, s32);
s32 func_10010F30(s32, s32, s32, s32, s32);
void func_151794C8(void);
void func_15179600(s32, s32);
void func_15179AB8(void);
void func_15179B14(s32);

void func_15179008(s32 arg0) {
    s32 timer;
    s32 i;
    s32 count = 300;

    timer = D_800DD432;
    timer -= D_800BE9E4;
    if (timer <= 0) {
        if (D_800DD433 < 40) {
            timer = func_150ADA20() % 31 + 20;
            D_800DD433 = (func_150ADA20() & 0xF) + 170;
        } else {
            timer = func_150ADA20() % 63 + 60;
            D_800DD433 = (func_150ADA20() & 0xF) + 20;
        }
    }
    D_800DD432 = timer;
    switch (D_800DD446) {
    case 0:
        if (D_800DD434 != 0) {
            if (D_800DD434 == 4 || D_800DD444 >= 600) {
                D_800DD440 = func_10003C40(count * 4, 1, 0, 0);
                i = 0;
                do {
                    D_800DD440[i] = NULL;
                    i++;
                } while (i < count);
                if (D_800DD440 != NULL) {
                    D_800DD446 = 1;
                    D_800DD444 = 0;
                    D_800DD430 = func_10010F30(0x6F, 0xC8, 0x40, 0, 0x80);
                }
            } else if (D_800C35EA[arg0] == 0) {
                D_800DD444 += D_800BE9E4;
            }
        }
        break;
    case 1:
        if (D_800DD436 == count) {
            D_800DD446 = 2;
            D_800DD444 = 0;
        } else {
            for (i = 0; i < 4; i++) {
                if (D_800DD436 != count) {
                    func_15179600(1, 1);
                }
            }
            if (D_800DD444 > 10 && D_800DD436 < count) {
                func_1000F85C(D_800DD430, 8, (D_800DD436 << 14) / count);
                func_1000F85C(D_800DD430, 0x2000, 0);
            }
            D_800DD444 += D_800BE9E4;
        }
        break;
    case 2:
        if (D_800DD434 == 1) {
            D_800DD446 = 4;
            D_800DD444 = D_800DD436;
        } else if (D_800DD434 == 0 || D_800DD444 >= 120) {
            D_800DD446 = 3;
            D_800DD444 = D_800DD436;
        } else if (D_800DD434 == 3 && D_800C35EA[arg0] == 0) {
            D_800DD444 += D_800BE9E4;
        }
        break;
    case 3:
        if (D_800DD436 == 0) {
            D_800DD446 = 0;
            D_800DD444 = 0;
            func_100111C8(D_800DD430);
            func_10004074((s32)D_800DD440);
            D_800DD440 = NULL;
        } else {
            for (i = 0; i < 4; i++) {
                func_15179AB8();
            }
            if (D_800DD444 != 0) {
                func_1000F85C(D_800DD430, 8, (D_800DD436 << 13) / D_800DD444);
            }
        }
        break;
    case 4:
        for (i = 0; i < D_800DD436; i++) {
            func_15179AB8();
        }
        D_800DD446 = 3;
        D_800DD434 = 0;
        break;
    }
    if (D_800DD436 != 0) {
        func_151794C8();
        func_15179B14(D_800DD436 / 30);
    }
}
f32 func_150AD780(f32);
f32 func_150AD78C(f32);

void func_151794C8(void) {
    s32 x;
    s32 y;
    s32 z;
    f32 zero = 0.0f;
    f32 horizontal;
    f32 depth;
    f32 trig;
    f32 cosine;
    f32 angle;

    x = (s32)D_800DBFF0->position.x;
    y = (s32)D_800DBFF0->position.y;
    z = (s32)D_800DBFF0->position.z;
    angle = D_800DBFF0->pitchRadians;
    trig = func_150AD78C(angle);
    cosine = func_150AD780(angle);
    horizontal = 500.0f * trig;
    depth = -500.0f * cosine;
    angle = D_800DBFF0->viewYawRadians;
    trig = func_150AD78C(angle);
    cosine = func_150AD780(angle);
    x = (s32)((f32)x + (zero + (depth * trig)));
    z = (s32)((f32)z + ((depth * cosine) - zero));
    y = (s32)((f32)y + horizontal);
    D_800DD438[0] = x;
    D_800DD438[2] = z;
    D_800DD438[1] = y;
}
void func_1516865C(u8 *, u8, u8, u8, u8);

void func_15179600(s32 arg0, s32 arg1) {
    s32 x;
    s32 y;
    s32 z;
    s32 base_x;
    s32 base_y;
    s32 base_z;
    struct108 *camera;
    void *effect;
    s32 random;
    s32 spD0;
    u8 packet[0xA8];

    packet[0xA0] = 0x11;
    *(s16 *)(packet + 0x8A) = 0x33;
    packet[0xA2] = 1;
    *(s16 *)(packet + 0x98) = 0;
    func_1516865C(packet, 0xFF, 0xFF, 0xFF, 0x50);
    camera = D_800DBFF0;
    base_x = (s32)camera->position.x;
    base_y = (s32)camera->position.y;
    base_z = (s32)camera->position.z;
    x = ((s32)func_150ADA20() % 500) + base_x;
    z = ((s32)func_150ADA20() % 500) + base_z;
    if (arg0 == 0) {
        y = base_y + 500;
    } else {
        y = ((s32)func_150ADA20() % 500) + base_y;
    }
    random = (u32)func_150ADA20() % 10U;
    *(s16 *)(packet + 0x8C) = x;
    *(s16 *)(packet + 0x90) = z;
    *(s16 *)(packet + 0x8E) = y;
    *(s16 *)(packet + 0x9C) = 0;
    *(s16 *)(packet + 0x9E) = 0;
    *(s16 *)(packet + 0x92) = 4;
    *(s16 *)(packet + 0x94) = random + 0x23;
    *(u16 *)(packet + 0x98) = 0x8C00;
    packet[0xA1] = random + 0xA;
    *(s32 *)(packet + 0x80) = arg1;
    *(s16 *)(packet + 0x84) = D_800DD436;
    effect = func_15168800(packet, 0xFF, 0);
    if (effect != 0) {
        *(void **)((u8 *)(s32)D_800DD440 + (D_800DD436 * 4)) = effect;
        D_800DD436 += 1;
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

/* A quad of type 0xE that falls near the camera; func_15179600 makes it. */
typedef struct Game1A6360Drop {
    EffectLink link;
    u8 unk_0C[4];
    u8 vertices[2][0x40];
    s32 flags;              // 1: hidden until it wraps, 2: ends when it wraps
    s16 index;              // in D_800DD440
    s16 unk_96;
    s16 progress;
    s16 progressSpeed;
    s16 x;
    s16 y;
    s16 z;
    u8 unk_A2[0xC];
    u16 angle;              // in 1/256 of func_150489B0's unit
    u8 unk_B0;
    u8 speed;
    u8 unk_B2[2];
    u8 alpha;
    u8 unk_B5[3];
} Game1A6360Drop;           // size 0xB8

void func_151797B0(Game1A6360Drop *arg0) {
    s32 value;
    s32 centerX;
    s32 centerY;
    s32 centerZ;
    f32 step;
    s32 wrapped;
    s32 temp;
    f32 trig;

    trig = sqrtf(((f32)arg0->z - D_800DBFF0->position.z) *
                     ((f32)arg0->z - D_800DBFF0->position.z) +
                 ((f32)arg0->x - D_800DBFF0->position.x) *
                     ((f32)arg0->x - D_800DBFF0->position.x));
    value = 80.0f - (80.0f * trig) / 1000.0f;
    if (value < 0) {
        value = 0;
    }
    temp = arg0->angle;
    arg0->alpha = value;
    temp += ((u32)(D_800DD433 * 0x10 * ((func_150ADA20() & 0xFF) + 0x80))) >> 9;
    temp = (f32)temp * 0.88889f;
    if (temp > 0x3200) {
        temp = 0x3200;
    }
    arg0->angle = temp;
    step = (s32)(arg0->speed * D_800BE9E4);
    trig = func_15048A40(arg0->angle >> 8);
    arg0->x = arg0->x + step * trig;
    trig = func_150489B0(arg0->angle >> 8);
    temp = arg0->x;
    arg0->y = arg0->y - step * trig;
    centerX = D_800DD438[0];
    centerY = D_800DD438[1];
    centerZ = D_800DD438[2];
    wrapped = 0;
    if (temp < centerX - 500) {
        arg0->x = (centerX - 500) - ((centerX - 500) - temp) + 1000;
        wrapped = 1;
    } else if (centerX + 500 < temp) {
        arg0->x = (centerX + 500) + (temp - (centerX + 500) - 1000);
        wrapped = 1;
    }
    {
        s32 pos;

        pos = arg0->y;
        if (pos < centerY - 500) {
            arg0->y = (centerY - 500) - ((centerY - 500) - pos) + 1000;
            wrapped = 1;
        } else if (centerY + 500 < pos) {
            arg0->y = (centerY + 500) + (pos - (centerY + 500) - 1000);
            wrapped = 1;
        }
        pos = arg0->z;
        if (pos < centerZ - 500) {
            arg0->z = (centerZ - 500) - ((centerZ - 500) - pos) + 1000;
            wrapped = 1;
        } else if (centerZ + 500 < pos) {
            arg0->z = (centerZ + 500) + (pos - (centerZ + 500) - 1000);
            wrapped = 1;
        }
    }
    if ((arg0->flags & 2) && wrapped) {
        D_800DD436 -= 1;
        D_800DD440[arg0->index] = 0;
        func_1516972C(arg0);
    } else if (arg0->flags & 1) {
        if (wrapped) {
            arg0->flags ^= 1;
        } else {
            arg0->alpha = 0;
        }
    }
}
void func_15179AB8(void) {
    void **ptr;
    Game1A6360Drop *temp_v0_2;
    s32 var_v1;
    int tmp1;
    s32 temp_v0;
    s32 temp_a1;

    tmp1 = D_800DD436 - 1;
    temp_v0 = tmp1;
    if (temp_v0 >= 0) {
        var_v1 = temp_v0 * 4;
        ptr = (void **)((u8 *)(s32)D_800DD440 + var_v1);
        do {
            temp_v0_2 = *ptr;
            var_v1 -= 4;
            if (temp_v0_2 != 0) {
                temp_a1 = temp_v0_2->flags;
                if (!(temp_a1 & 2)) {
                    temp_v0_2->flags = temp_a1 | 2;
                    return;
                }
            }
            ptr--;
        } while (var_v1 >= 0);
    }
}
s32 func_1510F8D8(s32, s32, s32, s32 *);
void func_1516865C(u8 *, u8, u8, u8, u8);

void func_15179B14(s32 arg0) {
    s16 baseX;
    s16 baseZ;
    s32 x;
    s32 z;
    s32 value;
    s32 count;
    f32 sentinel;

    baseX = D_800DD438[0];
    baseZ = D_800DD438[2];
    count = 0;
    if (arg0 > 0) {
        sentinel = -10000.0f;
        do {
            x = baseX + (s32)func_150ADA20() % 500;
            z = baseZ + (s32)func_150ADA20() % 500;
            value = func_1510F8D8(x, 0x2710, z, 0);
            if (sentinel != (f32)value) {
                u8 packet[0xB0];

                *(s32 *)(packet + 0x80) = 0;
                *(s16 *)(packet + 0x8A) = 0x80;
                *(s16 *)(packet + 0x8C) = x;
                *(s16 *)(packet + 0x8E) = value;
                *(s16 *)(packet + 0x90) = z;
                *(s16 *)(packet + 0x94) = 0x19;
                *(s16 *)(packet + 0x92) = 0x19;
                *(s16 *)(packet + 0x96) = 0;
                packet[0xA2] = 0xE;
                packet[0xA0] = 0x12;
                *(u16 *)(packet + 0x98) = 0x9804;
                packet[0xA1] = 0;
                func_1516865C(packet, 0xFF, 0xFF, 0xFF, 0xFF);
                func_15168800(packet, 0xFF, 0);
            }
            count++;
        } while (count != arg0);
    }
}

void func_15179CB0(Game1A6360Drop *arg0) {
    f32 temp_fa0;
    f32 temp_fv1;
    f32 scale;

    temp_fv1 = (f32) arg0->z - D_800DBFF0->position.z;
    temp_fa0 = (f32) arg0->x - D_800DBFF0->position.x;
    scale = 160.0f;
    scale *= sqrtf((temp_fv1 * temp_fv1) + (temp_fa0 * temp_fa0));
    arg0->alpha = (s8) (u32) (255.0f - (scale / 1000.0f));
}
