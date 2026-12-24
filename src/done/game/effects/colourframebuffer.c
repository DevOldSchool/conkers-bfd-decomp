#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/colourframebuffer.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_colourframebuffer.md
 */

typedef struct ColourFramebufferPayload {
    u8 unk_00;
    s8 unk_01;
    s8 unk_02;
    u8 unk_03;
    s16 timer;              // counted down while bit 0 of unk_00 is set
    u8 unk_06;              // row of D_8008B0E4
    u8 unk_07;
} ColourFramebufferPayload;

typedef struct ColourFramebufferEffect {
    EffectLink link;
    u8 padC[2];
    ColourFramebufferPayload payload;
    u8 pad16[2];
} ColourFramebufferEffect;

typedef struct ColourFramebufferGroup {
    ColourFramebufferEffect *head;
    u8 pad4[0x19C];
} ColourFramebufferGroup;

extern ColourFramebufferGroup D_800DCF20[];
extern void (*D_8008B0D8[])(ColourFramebufferEffect *, s32);
s32 func_1517EF00(s32);
s32 func_15181CC8(s32);

void func_1515FDA0(s32 arg0) {
    u8 row;

    for (row = 0; row < 2; row++) {
        ColourFramebufferEffect *effect = D_800DCF20[row].head;

        D_800DD190++;
        while (effect != NULL) {
            D_800DD198[D_800DD190] = effect->link.next;
            if (effect->payload.unk_00 & 4) {
                effect->payload.unk_00 &= ~4;
            } else if (effect->payload.unk_02 != -1) {
                u8 enabled = 1;

                if ((effect->payload.unk_00 & 2) && D_800C35EA[0] == 1) {
                    enabled = 0;
                }
                if ((effect->payload.unk_00 & 8) && (func_15181CC8(0) == 0 || func_1517EF00(0) != 0)) {
                    enabled = 0;
                }
                if (enabled) {
                    D_8008B0D8[effect->payload.unk_02](effect, arg0);
                }
            }
            effect = (ColourFramebufferEffect *)D_800DD198[D_800DD190];
        }
        D_800DD190--;
    }
}

void *func_10022EC0(void *, const void *, u32);

ColourFramebufferEffect *func_1515FF74(void *arg0, s32 arg1, u8 arg2, s32 arg3) {
    ColourFramebufferEffect *effect;

    effect = func_15167A68(0x34, arg3, arg1 + sizeof(ColourFramebufferEffect), 1, arg2, 1);
    if (effect == 0) {
        return 0;
    }
    func_10022EC0(&effect->payload, arg0, sizeof(effect->payload));
    return effect;
}
typedef s32 (*ColourFramebufferCallback)(void *);

void func_1515FFEC(ColourFramebufferEffect *arg0) {
    ColourFramebufferEffect *p = arg0;
    u8 finished = 0;

    if (p->payload.unk_00 & 1) {
        p->payload.timer -= D_800BE9E4;
        if (p->payload.timer < 0) {
            finished = 1;
        }
    }
    if (finished == 0) {
        s8 callback = p->payload.unk_01;
        if (callback != -1) {
            if (D_8008B0D0[callback](arg0) == 0) {
                finished = 1;
            }
        }
    }
    if (finished) {
        func_1516972C(arg0);
    }
}

void func_15160090(ColourFramebufferEffect *arg0, s32 arg1, u8 arg2) {
    void (*temp_v0)(void *, s32, u8);

    temp_v0 = D_8008B0E4[arg0->payload.unk_06];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}

s32 func_151600D8(u8 *arg0) {
    f32 *values;
    s32 index;
    s32 selector;

    selector = 0;
    values = (f32 *)((ColourFramebufferEffect *)arg0 + 1);
    index = func_151422DC(selector++, "pos s", -0x7D0, 0x7D0, 0, "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1C4);
    values[0] = (f32)index * 0.001f;
    index = func_151422DC(selector++, "pos t", -0x7D0, 0x7D0, 0, "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1C9);
    values[1] = (f32)index * 0.001f;
    index = func_151422DC(selector++, "size s", 0, 0x7D0, 0x1F4, "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1CE);
    values[2] = (f32)index * 0.001f;
    index = func_151422DC(selector++, "size t", 0, 0x7D0, 0x1F4, "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1D3);
    values[3] = (f32)index * 0.001f;
    *(s32 *)(values + 4) = func_151422DC(selector, "pixelation", 0, 0x10000, 0x10000, "../Effects/ColourFrameBuffer/colourframebuffer.c", 0x1D9);
    return 1;
}
typedef struct {
    s32 field_0;
} ColourFramebufferArgs;

/* The one-entry texture list that func_15160274 copies and passes to func_15169260.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const ColourFramebufferArgs D_800A6670 = { 52 };

void func_15169260(ColourFramebufferArgs *, s32, s32, u8);

void func_15160274(s32 arg0, u8 arg1) {
    ColourFramebufferArgs sp1C;

    sp1C = D_800A6670;
    func_15169260(&sp1C, 1, arg0, arg1);
}

/*
 * This unit's complete .data section, 0x8008B0D0-0x8008B0F0.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 func_151600D8(u8 *);
s32 func_150CE200(void *);
void func_150CE450(void *, s32);
void func_151CB110(void *, void *);
void func_150AF790(s32, s32);
void func_151CB49C(void *, EffectEvent *, u8);
void func_150CE694(void *, void *, u8);

s32 (*D_8008B0D0[])(void *) = {
    (ColourFramebufferCallback)func_151600D8,
    func_150CE200,
};
void (*D_8008B0D8[])(ColourFramebufferEffect *, s32) = {
    (void (*)(ColourFramebufferEffect *, s32))func_150CE450,
    (void (*)(ColourFramebufferEffect *, s32))func_151CB110,
    (void (*)(ColourFramebufferEffect *, s32))func_150AF790,
};
void (*D_8008B0E4[])(void *, s32, u8) = {
    NULL,
    (void (*)(void *, s32, u8))func_151CB49C,
    (void (*)(void *, s32, u8))func_150CE694,
};
