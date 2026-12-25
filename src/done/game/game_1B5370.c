#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1B5370.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_display_transition_groups.md
 */

/* Delays in ticks between flashes of a type 2 light fade, which func_151880C0 steps through and repeats.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_800A7390[8] = { 60, 6, 100, 6, 40, 55, 6, 90 };

void func_100226F0(void *, s32);

typedef union Game1B5370FadeWord {
    f32 f;
    s32 i;
    u32 u;
} Game1B5370FadeWord;

typedef struct Game1B5370Fade {
    u8 color[6];            // the two ends, red, green and blue of each
    u8 current[3];          // between them by t; func_151880C0 writes it every update
    u8 pad9[3];
    f32 t;
    u32 type;
    f32 rate;
    s32 unk18;
    Game1B5370FadeWord a;
    Game1B5370FadeWord b;
} Game1B5370Fade;

extern Game1B5370Fade D_800DF700[];

s32 func_15187EC0(s32 arg0, f32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, u8 arg7) {
    if (D_800DF7B4 < 5) {
        D_800DF700[D_800DF7B4].type = arg0;
        D_800DF700[D_800DF7B4].rate = arg1;
        D_800DF700[D_800DF7B4].color[0] = D_800DF700[D_800DF7B4].current[0] = arg2;
        D_800DF700[D_800DF7B4].color[1] = D_800DF700[D_800DF7B4].current[1] = arg3;
        D_800DF700[D_800DF7B4].color[2] = D_800DF700[D_800DF7B4].current[2] = arg4;
        D_800DF700[D_800DF7B4].color[3] = arg5;
        D_800DF700[D_800DF7B4].color[4] = arg6;
        D_800DF700[D_800DF7B4].color[5] = arg7;
        func_100226F0(&D_800DF700[D_800DF7B4].unk18, 0xC);
        D_800DF7B4++;
        return D_800DF7B4 - 1;
    }
    return -1;
}
void func_100226F0(void *arg0, s32 arg1);

void func_15187F90(void) {
    func_100226F0(&D_800DF700, 0xB4);
    D_800DF7B4 = 0;
}
void func_15187FC0(s32 arg0, s32 *arg1) {
    Game1B5370Fade *fade;

    if ((arg0 < D_800DF7B4) && (arg0 >= 0)) {
        fade = &D_800DF700[arg0];
        arg1[0] = fade->current[0];
        arg1[1] = fade->current[1];
        arg1[2] = fade->current[2];
    }
}

void func_15188010(s32 arg0, f32 *arg1) {
    if ((arg0 < D_800DF7B4) && (arg0 >= 0)) {
        *arg1 = D_800DF700[arg0].t;
    }
}
void func_1518804C(s32 arg0, f32 arg1) {
    if ((arg0 < D_800DF7B4) && (arg0 >= 0)) {
        if (arg1 > 1.0f) {
            arg1 = 1.0f;
        } else if (arg1 < 0.0f) {
            arg1 = 0.0f;
        }
        D_800DF700[arg0].t = arg1;
    }
}
f32 func_15047D60(f32);
s32 func_151EF610(void);

void func_151880C0(void) {
    s32 i;

    for (i = 0; i < D_800DF7B4; i++) {
        switch (D_800DF700[i].type) {
        case 0:
            break;
        case 1:
            D_800DF700[i].t = (func_15047D60(D_800DF700[i].a.f) + 1.0f) * 0.5f;
            D_800DF700[i].a.f += D_800DF700[i].rate * D_800BE9A4;
            if (D_800DF700[i].a.f >= 6.2831855f) {
                D_800DF700[i].a.f -= 6.2831855f;
            }
            break;
        case 2:
            if (D_800DF700[i].b.i == 0) {
                D_800DF700[i].b.i = -8;
                D_800DF700[i].t = 1.0f;
            } else if (D_800DF700[i].b.i < 0) {
                D_800DF700[i].b.i += D_800BE9E4;
                if (D_800DF700[i].b.i >= 0) {
                    D_800DF700[i].t = 0.0f;
                    if (++D_800DF700[i].a.u >= 8) {
                        D_800DF700[i].a.u = 0;
                    }
                    D_800DF700[i].b.i = D_800A7390[D_800DF700[i].a.u];
                }
            } else {
                D_800DF700[i].b.i -= D_800BE9E4;
                if (D_800DF700[i].b.i < 0) {
                    D_800DF700[i].b.i = 0;
                }
            }
            break;
        case 3:
            switch (D_800DF700[i].a.u) {
            case 0:
                D_800DF700[i].t += D_800DF700[i].rate * D_800BE9E4;
                if (D_800DF700[i].b.f <= D_800DF700[i].t) {
                    D_800DF700[i].t = D_800DF700[i].b.f;
                    if (D_800DF700[i].b.f == 1.0f) {
                        D_800DF700[i].b.f = !(func_151EF610() & 1) ? 0.0f : 0.5f;
                        D_800DF700[i].a.u = 2;
                    } else {
                        D_800DF700[i].a.u = 1;
                        D_800DF700[i].b.i = func_151EF610() % 30 + 30;
                    }
                }
                break;
            case 1:
                D_800DF700[i].b.i -= D_800BE9E4;
                if (D_800DF700[i].b.i <= 0) {
                    D_800DF700[i].a.u = (func_151EF610() % 2) * 2;
                    if (D_800DF700[i].a.u == 0) {
                        D_800DF700[i].b.f = 1.0f;
                    } else {
                        D_800DF700[i].b.f = 0.0f;
                    }
                }
                break;
            case 2:
                D_800DF700[i].t -= D_800DF700[i].rate * D_800BE9E4;
                if (D_800DF700[i].t <= D_800DF700[i].b.f) {
                    D_800DF700[i].t = D_800DF700[i].b.f;
                    if (D_800DF700[i].b.f == 0.0f) {
                        D_800DF700[i].a.u = 3;
                        D_800DF700[i].b.i = func_151EF610() % 30 + 30;
                    } else {
                        D_800DF700[i].a.u = 1;
                        D_800DF700[i].b.i = func_151EF610() % 30 + 30;
                    }
                }
                break;
            case 3:
                D_800DF700[i].b.i -= D_800BE9E4;
                if (D_800DF700[i].b.i <= 0) {
                    D_800DF700[i].a.u = 0;
                    D_800DF700[i].b.f = !(func_151EF610() & 1) ? 0.5f : 1.0f;
                }
                break;
            }
            break;
        }
        D_800DF700[i].current[0] = (u32)((u32)D_800DF700[i].color[0] + (D_800DF700[i].color[3] - D_800DF700[i].color[0]) * D_800DF700[i].t);
        D_800DF700[i].current[1] = (u32)((u32)D_800DF700[i].color[1] + (D_800DF700[i].color[4] - D_800DF700[i].color[1]) * D_800DF700[i].t);
        D_800DF700[i].current[2] = (u32)((u32)D_800DF700[i].color[2] + (D_800DF700[i].color[5] - D_800DF700[i].color[2]) * D_800DF700[i].t);
    }
}
