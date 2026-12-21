#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_15D730.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_text_view_descriptor_groups.md
 *
 * TODO: Implement these source-unit functions:
 * - func_15130A9C
 *
 * Unmatched members use generated GLOBAL_ASM placeholders below.
 */

typedef struct Game15D730ColorState {
    u8 pad0[0x24];
    u8 field24;
    u8 field25;
    u8 field26;
    u8 field27;
    u8 field28;
    u8 field29;
    u8 field2A;
    u8 field2B;
    u8 field2C;
    u8 pad2D[0x43];
    u8 mode70;
    u8 mode71;
} Game15D730ColorState;

void func_1513137C(s16 *, s16 *, s16 *, s16 *, Game15D730ColorState *);
void func_15131514(s16 *, s16 *, s16 *, s16 *, Game15D730ColorState *);

typedef struct Game15D730CopyBlock {
    s32 words[9];
} Game15D730CopyBlock;

void *func_10022EC0(void *, const void *, u32);

void *func_15130280(void *arg0, u8 arg1, Game15D730CopyBlock *arg2,
                   s32 arg3, u8 arg4, s32 arg5) {
    void *sp24;
    s32 var_a0;

    switch (arg1) {
    case 0:
        var_a0 = 0x2B;
        break;
    case 1:
        var_a0 = 0x52;
        break;
    case 2:
        var_a0 = 0x47;
        break;
    default:
        var_a0 = 0x2B;
        break;
    }
    sp24 = func_15167A68(var_a0, arg5, arg3 + 0xA8, 1, arg4, 1);
    if (sp24 == 0) {
        return 0;
    }
    func_10022EC0((u8 *)sp24 + 0x10, arg0, 0x70);
    if (arg2 != 0) {
        *(Game15D730CopyBlock *)((u8 *)sp24 + 0x80) = *arg2;
    } else {
        *(s8 *)((u8 *)sp24 + 0x9C) = 0;
    }
    return sp24;
}

void *func_15130374(void *arg0, u8 arg1, s32 arg2, u8 arg3, s32 arg4) {
    return func_15130280(arg0, arg1, 0, arg2, arg3, arg4);
}

void *func_15130374(void *, u8, s32, u8, s32);

void *func_151303BC(void *arg0, u8 arg1, s32 arg2) {
    return func_15130374(arg0, arg1, arg2, 0xFF, 0);
}
typedef struct Game15D730Particle {
    u8 pad0[0x1A];
    s16 timer1A;
    s32 frame1C;
    s32 rate20;
    u8 pad24[0x7];
    u8 alpha2B;
    u8 pad2C;
    u8 anim2D;
    s16 fade2E;
    s16 fadeMul30;
    s16 scaleT32;
    f32 scaleK34;
    f32 scale38;
    f32 scale3C;
    Vec3f pos40;
    u8 pad4C[0xC];
    f32 vel58;
    f32 vel5C;
    f32 vel60;
    f32 grav64;
    s32 flags68;
    u8 pad6C[6];
    s8 update72;
    s8 kill73;
} Game15D730Particle;

typedef struct Game15D730AnimEntry {
    u8 frames;
    u8 pad1[0xB];
} Game15D730AnimEntry;

extern s32 D_800BE9E4;
extern f32 D_800BE9A4;
extern s32 (*D_80089760[])(Game15D730Particle *, Vec3f *);
extern void (*D_80089800[])(Game15D730Particle *);
extern Game15D730AnimEntry D_80090B64[];

void func_151303EC(Game15D730Particle *arg0) {
    s32 unused;
    Vec3f sp48;
    u8 dead;
    s32 i;
    s32 max;
    s32 rate;
    s32 frames;

    dead = 0;
    if (arg0->flags68 & 1) {
        arg0->timer1A -= D_800BE9E4;
        if (arg0->timer1A < 0) {
            dead = 1;
        }
    }
    if (arg0->flags68 & 2) {
        arg0->vel5C += arg0->grav64 * D_800BE9A4;
    }
    sp48 = arg0->pos40;
    if (arg0->flags68 & 4) {
        arg0->pos40.x += arg0->vel58 * D_800BE9A4;
        arg0->pos40.y += arg0->vel5C * D_800BE9A4;
        arg0->pos40.z += arg0->vel60 * D_800BE9A4;
    }
    if (arg0->flags68 & 0x200) {
        if (arg0->timer1A < arg0->fade2E) {
            i = arg0->timer1A * arg0->fadeMul30;
            i = (s16)i;
            if (i < arg0->alpha2B) {
                arg0->alpha2B = i;
            }
        }
    }
    if ((arg0->flags68 & 0x400) && (arg0->timer1A < arg0->scaleT32)) {
        if (arg0->flags68 & 0x800) {
            i = D_800BE9E4;
            if (arg0->flags68 & 0x80000) {
                for (; i != 0; i--) {
                    arg0->scale38 *= arg0->scaleK34;
                }
            } else if (arg0->flags68 & 0x100000) {
                for (; i != 0; i--) {
                    arg0->scale3C *= arg0->scaleK34;
                }
            } else {
                for (; i != 0; i--) {
                    arg0->scale38 *= arg0->scaleK34;
                    arg0->scale3C *= arg0->scaleK34;
                }
            }
        } else {
            if (!(arg0->flags68 & 0x80000)) {
                arg0->scale3C += arg0->scaleK34 * D_800BE9E4;
            }
            if (!(arg0->flags68 & 0x100000)) {
                arg0->scale38 += arg0->scaleK34 * D_800BE9E4;
            }
        }
    }
    if (!dead) {
        rate = arg0->rate20;
        if (rate != 0) {
            frames = D_80090B64[arg0->anim2D].frames;
            max = (frames << 16) - 1;
            arg0->frame1C += rate * D_800BE9E4;
            if (max < arg0->frame1C) {
                if (arg0->flags68 & 0x10) {
                    dead = 1;
                } else if (arg0->flags68 & 8) {
                    arg0->frame1C = max - arg0->frame1C % max;
                    arg0->rate20 = -rate;
                } else {
                    do {
                        arg0->frame1C -= max;
                    } while (max < arg0->frame1C);
                }
            } else if (arg0->frame1C < 0) {
                if (arg0->flags68 & 0x20) {
                    dead = 1;
                } else if (arg0->flags68 & 8) {
                    arg0->frame1C = -arg0->frame1C % max;
                    arg0->rate20 = -rate;
                } else {
                    do {
                        arg0->frame1C += max;
                    } while (arg0->frame1C < 0);
                }
            }
        }
    }
    if (arg0->update72 != -1 && !dead) {
        if (D_80089760[arg0->update72](arg0, &sp48) == 0) {
            dead = 1;
        }
    }
    if (dead) {
        if (arg0->kill73 != -1) {
            D_80089800[arg0->kill73](arg0);
        }
        func_1516972C(arg0);
    }
}
typedef struct Game15D730Sprite {
    u8 unk_0[0x10];
    s32 unk_10;
    s32 unk_14;
    u16 unk_18;
    u8 unk_1A[2];
    s32 frame;
    u8 unk_20[0xB];
    u8 alpha;
    u8 unk_2C;
    u8 sheet;
    u8 unk_2E[0xA];
    f32 scaleX;
    f32 scaleY;
    Vec3f position;
    Vec3f offset;
    u8 unk_58[0x10];
    s32 flags;
    struct Game15D730Owner *owner;
    u8 unk_70[4];
    s8 test;
    u8 unk_75;
    u8 viewMask;
    u8 unk_77;
    s16 minimum;
    u8 unk_7A[2];
    f32 maximum;
} Game15D730Sprite;
typedef struct Game15D730Owner {
    s16 unk_0;
    s16 viewMask;
} Game15D730Owner;
typedef struct Game15D730View {
    u8 unk_0[0x1C];
    f32 scaleX;
    f32 scaleY;
    f32 top;
    f32 bottom;
    f32 left;
    f32 right;
    u8 unk_34[0xC];
    Vp viewports[2];
    u8 unk_60[0x120];
} Game15D730View;
typedef struct Game15D730Sheet {
    u8 unk_0[6];
    u16 width;
    u16 height;
    u8 unk_A[2];
} Game15D730Sheet;
typedef struct Game15D730Blend {
    s32 unk_0;
    s32 unk_4;
} Game15D730Blend;
s32 func_15144CEC(f32 *, f32 *, f32 *, f32 *, f32 *, u8);
void func_1515E888(s32, s32, s32, s32, s32, u8 *, u32, s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
void func_1513164C(s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, s16 *, Game15D730ColorState *);
extern s32 (*D_80089804[])(Game15D730Particle *, s16);
extern Game15D730Sheet D_80090B60[];
extern f32 D_800A37FC;
extern Game15D730Blend D_800A4AC8[];
extern Game15D730View *D_800BE628;
extern u8 D_800BE9C0;
extern s32 D_800D2C9C;

#if 0 /* CONKER_DEFERRED_CANDIDATE func_15130A9C CURRENT (12088) */
void *func_15130A9C(void *arg0, void *arg1, s16 view) {
    Gfx *gdl = arg0;
    Game15D730Sprite *sprite = arg1;
    Game15D730View *viewport;
    Vec3f position;
    u8 sync;
    u8 blend;
    u8 mode;
    s16 red;
    s16 green;
    s16 blue;
    s16 alpha;
    s16 envRed;
    s16 envGreen;
    s16 envBlue;
    s16 envAlpha;
    f32 screen[2];
    f32 depth;
    f32 w;
    f32 scale;

    if ((sprite->flags & 0x40000) && !(sprite->viewMask & (1 << view))) {
        return gdl;
    }
    sync = 1;
    mode = (sprite->unk_18 & 0xFF00) >> 8;
    blend = sprite->unk_18;
    if (sprite->flags & 0x8000) {
        if (sprite->test != -1 && D_80089804[sprite->test]((Game15D730Particle *)sprite, view) == 0) {
            return gdl;
        }
    }
    if (sprite->flags & 0x20000) {
        if (sprite->owner != NULL && !(sprite->owner->viewMask & (1 << view))) {
            return gdl;
        }
    }
    if (sprite->flags & 0x1000) {
        position.x = sprite->position.x + sprite->offset.x;
        position.y = sprite->position.y + sprite->offset.y;
        position.z = sprite->position.z + sprite->offset.z;
    } else {
        position = sprite->position;
    }
    if (func_15144CEC(&position.x, screen, &depth, &w, &scale, view) != 0) {
        f32 halfWidth;
        f32 halfHeight;
        f32 left;
        f32 top;
        f32 right;
        f32 bottom;
        Game15D730Sheet *sheet;
        u32 width;
        s32 height;
        f32 widthF;
        f32 rangeY;
        s32 s;
        s32 t;
        s32 dsdx;
        s32 dtdy;
        u8 light[3];

        viewport = &D_800BE628[view];
        halfWidth = sprite->scaleX * scale * viewport->scaleX * D_800A37FC;
        halfHeight = sprite->scaleY * scale * viewport->scaleY * D_800A37FC;
        if (sprite->flags & 0x200000) {
            if (sprite->maximum < halfWidth) {
                halfWidth = sprite->maximum;
            }
            if (sprite->maximum < halfHeight) {
                halfHeight = sprite->maximum;
            }
        }
        if (sprite->flags & 0x400000) {
            if (halfWidth < sprite->minimum) {
                halfWidth = sprite->minimum;
            }
            if (halfHeight < sprite->minimum) {
                halfHeight = sprite->minimum;
            }
        }
        if (viewport->left <= screen[0] + halfWidth && screen[0] - halfWidth <= viewport->right &&
            viewport->top <= screen[1] + halfHeight && screen[1] - halfHeight <= viewport->bottom) {
            left = (screen[0] - halfWidth) * 4.0f;
            top = (screen[1] - halfHeight) * 4.0f;
            right = (screen[0] + halfWidth) * 4.0f;
            bottom = (screen[1] + halfHeight) * 4.0f;
            if (sync) {
                gDPPipeSync(gdl++);
                sync = 0;
            }
            gDPSetPrimDepth(gdl++, (s32)((D_800BE628[view].viewports[D_800BE9C0].vp.vtrans[2] +
                                          depth * scale * D_800BE628[view].viewports[D_800BE9C0].vp.vscale[2]) * 32.0f), 0);
            sheet = &D_80090B60[sprite->sheet];
            width = sheet->width;
            height = sheet->height;
            widthF = width;
            if (left < right) {
                dsdx = (4096.0f * widthF) / (right - left);
            } else {
                dsdx = 0;
            }
            rangeY = bottom - top;
            if (rangeY > 0.0f) {
                dtdy = (4096.0f * height) / rangeY;
            } else {
                dtdy = 0;
            }
            s = 0;
            t = 0;
            if (sprite->flags & 0x40) {
                s = (width - 1) << 5;
                dsdx = -dsdx & 0xFFFF;
            }
            if (sprite->flags & 0x80) {
                t = (height - 1) << 5;
                dtdy = -dtdy & 0xFFFF;
            }
            if (sprite->flags & 0x10000) {
                func_1513137C(&red, &green, &blue, &alpha, (Game15D730ColorState *)sprite);
                func_1515E888(view, position.x, position.y, position.z, 0xFF, light, 0, 0);
                envRed = light[0];
                envGreen = light[1];
                envBlue = light[2];
                envAlpha = sprite->alpha;
            } else {
                func_1513164C(&red, &green, &blue, &alpha, &envRed, &envGreen, &envBlue, &envAlpha,
                              (Game15D730ColorState *)sprite);
            }
            gdl = func_1513F4E4(gdl, mode, &sync);
            gdl = func_15142B7C(gdl, sprite->unk_10, sprite->unk_14 | 0x10000 | 0x100000);
            gdl = func_15142CF0(gdl, 0, 0, red, green, blue, alpha, &sync);
            gdl = func_15142C10(gdl, envRed, envGreen, envBlue, envAlpha, &sync);
            gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[sprite->sheet], sprite->frame, 2, 0, 0,
                                       sprite->sheet, 0, 0, &sync, (sprite->flags & 0x800000) ? 0x3E : 3);
            gdl = func_15142FBC(gdl, ((sprite->flags & 0x100) ? 0x100000 : 0) | D_800D2C9C | 0x2CA0,
                                D_800A4AC8[blend].unk_4 | D_800A4AC8[blend].unk_0 | 4, &sync);
            gSPScisTextureRectangle(gdl++, left, top, right, bottom, 0, s, t, dsdx, dtdy);
        }
    }
    return gdl;
}
#endif /* CONKER_DEFERRED_CANDIDATE func_15130A9C */
#pragma GLOBAL_ASM("asm/nonmatchings/game_15D730/func_15130A9C.s")
void func_1513137C(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, Game15D730ColorState *arg4) {
    s16 temp_v0;
    s16 temp_v0_2;
    s16 temp_v0_3;

    switch (arg4->mode70) {
    case 1:
        *arg2 = 0;
        temp_v0 = *arg2;
        *arg1 = temp_v0;
        *arg0 = temp_v0;
        *arg3 = (s16) ((s32) (arg4->field27 * arg4->field2B) >> 8);
        return;
    case 2:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = (s16) ((s32) (arg4->field27 * arg4->field2B) >> 8);
        return;
    case 3:
        *arg0 = (s16) arg4->field28;
        *arg1 = (s16) arg4->field29;
        *arg2 = (s16) arg4->field2A;
        *arg3 = (s16) ((s32) (arg4->field27 * arg4->field2B) >> 8);
        return;
    case 4:
    case 6:
        *arg3 = 0;
        temp_v0_2 = *arg3;
        *arg2 = temp_v0_2;
        *arg1 = temp_v0_2;
        *arg0 = temp_v0_2;
        return;
    case 5:
        *arg2 = 0;
        temp_v0_3 = *arg2;
        *arg1 = temp_v0_3;
        *arg0 = temp_v0_3;
        *arg3 = (s16) arg4->field2B;
        return;
    case 7:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = (s16) arg4->field2B;
        return;
    case 8:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = 0;
        return;
    default:
        *arg0 = (s16) ((s32) (arg4->field24 * arg4->field2C) >> 8);
        *arg1 = (s16) ((s32) (arg4->field25 * arg4->field2C) >> 8);
        *arg2 = (s16) ((s32) (arg4->field26 * arg4->field2C) >> 8);
        *arg3 = 0;
        return;
    }
}
void func_15131514(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3, Game15D730ColorState *arg4) {
    s16 temp_v0;
    s16 temp_v0_3;
    u8 temp_v0_2;
    u8 temp_v0_4;
    u8 temp_v0_5;

    switch (arg4->mode71) {
    case 1:
    case 5:
        *arg2 = 0;
        temp_v0 = *arg2;
        *arg1 = temp_v0;
        *arg0 = temp_v0;
        *arg3 = 0;
        return;
    case 2:
        temp_v0_2 = arg4->field2C;
        *arg2 = (s16) temp_v0_2;
        *arg1 = (s16) temp_v0_2;
        *arg0 = (s16) temp_v0_2;
        *arg3 = 0;
        return;
    case 8:
        *arg2 = 0;
        temp_v0_3 = *arg2;
        *arg1 = temp_v0_3;
        *arg0 = temp_v0_3;
        *arg3 = (s16) arg4->field2B;
        return;
    case 3:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = 0;
        return;
    case 4:
    case 6:
        *arg0 = (s16) arg4->field28;
        *arg1 = (s16) arg4->field29;
        *arg2 = (s16) arg4->field2A;
        *arg3 = (s16) arg4->field2B;
        return;
    case 7:
        temp_v0_4 = arg4->field2C;
        *arg2 = (s16) temp_v0_4;
        *arg1 = (s16) temp_v0_4;
        *arg0 = (s16) temp_v0_4;
        *arg3 = (s16) arg4->field2B;
        return;
    case 9:
        *arg0 = (s16) arg4->field24;
        *arg1 = (s16) arg4->field25;
        *arg2 = (s16) arg4->field26;
        *arg3 = (s16) arg4->field2B;
        return;
    default:
        temp_v0_5 = arg4->field2C;
        *arg2 = (s16) temp_v0_5;
        *arg1 = (s16) temp_v0_5;
        *arg0 = (s16) temp_v0_5;
        *arg3 = (s16) ((s32) (arg4->field27 * arg4->field2B) >> 8);
        return;
    }
}
void func_1513164C(s16 *arg0, s16 *arg1, s16 *arg2, s16 *arg3,
                   s16 *arg4, s16 *arg5, s16 *arg6, s16 *arg7,
                   Game15D730ColorState *arg8) {
    func_15131514(arg4, arg5, arg6, arg7, arg8);
    func_1513137C(arg0, arg1, arg2, arg3, arg8);
}
void func_151318E8(void *, f32);

s32 func_151316AC(u8 *arg0, s32 arg1) {
    func_151318E8(arg0 + 0x58, *(f32 *)((u8 *)arg0 + 0xA8));
    return 1;
}
void func_15131918(void *, f32);

s32 func_151316DC(u8 *arg0, s32 arg1) {
    func_15131918(arg0 + 0x58, *(f32 *)((u8 *)arg0 + 0xA8));
    return 1;
}
void func_15131958(void *, f32);

s32 func_1513170C(u8 *arg0, s32 arg1) {
    func_15131958(arg0 + 0x58, *(f32 *)((u8 *)arg0 + 0xA8));
    return 1;
}
void func_1513173C(void *arg0) {
    func_15169804(arg0);
}
void func_1513175C(void *arg0) {
    func_15169824(arg0);
}
extern void (*D_80089814[])(void);

void func_1513177C(void *arg0) {
    u8 var_v0;

    if (*(s32 *)((u8 *)arg0 + 0x68) & 0x4000) {
        var_v0 = *(u8 *)((u8 *)arg0 + 0x75);
    } else {
        var_v0 = 0;
    }
    D_80089814[var_v0]();
}
extern void (*D_80089844[])(void);

void func_151317C8(void *arg0) {
    u8 var_v0;

    if (*(s32 *)((u8 *)arg0 + 0x68) & 0x4000) {
        var_v0 = *(u8 *)((u8 *)arg0 + 0x75);
    } else {
        var_v0 = 0;
    }
    D_80089844[var_v0]();
}
s32 func_15131814(s32 arg0, s32 arg1) {
    return 0;
}
/* Call context: func_151423D8: unique active project prototype */
extern s32 D_800BE9E4;

void func_15131828(void *arg0, void *arg1, void *arg2, void *arg3) {
    *(f32 *)((u8 *)arg0 + 0x4C) = *(f32 *)((u8 *)arg1 + 0) * func_151423D8(*(u8 *)((u8 *)arg2 + 0) - 0x40);
    *(f32 *)((u8 *)arg0 + 0x54) = *(f32 *)((u8 *)arg1 + 4) * func_151423D8(*(u8 *)((u8 *)arg2 + 1) - 0x40);
    *(u8 *)((u8 *)arg2 + 0) += *(u8 *)((u8 *)arg3 + 0) * D_800BE9E4;
    *(u8 *)((u8 *)arg2 + 1) += *(u8 *)((u8 *)arg3 + 1) * D_800BE9E4;
}
extern s32 D_800BE9E4;

void func_151318E8(void *arg0, f32 arg1) {
    s32 var_v0;

    var_v0 = D_800BE9E4;
    if (var_v0 > 0) {
        do {
            var_v0 -= 1;
            *(f32 *)((u8 *)arg0 + 4) = (f32) (*(f32 *)((u8 *)arg0 + 4) * arg1);
        } while (var_v0 > 0);
    }
}
void func_15131918(void *arg0, f32 arg1) {
    s32 var_v0;

    var_v0 = D_800BE9E4;
    if (var_v0 > 0) {
        do {
            var_v0 -= 1;
            *(f32 *)((u8 *)arg0 + 0) = (f32) (*(f32 *)((u8 *)arg0 + 0) * arg1);
            *(f32 *)((u8 *)arg0 + 8) = (f32) (*(f32 *)((u8 *)arg0 + 8) * arg1);
        } while (var_v0 > 0);
    }
}
void func_15131958(void *arg0, f32 arg1) {
    s32 var_v0;

    var_v0 = D_800BE9E4;
    if (var_v0 > 0) {
        do {
            var_v0 -= 1;
            *(f32 *)((u8 *)arg0 + 0) = (f32) (*(f32 *)((u8 *)arg0 + 0) * arg1);
            *(f32 *)((u8 *)arg0 + 4) = (f32) (*(f32 *)((u8 *)arg0 + 4) * arg1);
            *(f32 *)((u8 *)arg0 + 8) = (f32) (*(f32 *)((u8 *)arg0 + 8) * arg1);
        } while (var_v0 > 0);
    }
}
s32 func_151319C4(void *arg0, s32 arg1, void *arg2);

void func_151319A4(void *arg0, s32 arg1) {
    func_151319C4(arg0, arg1, (u8 *)arg0 + 0xA8);
}
s32 func_1514672C(f32 *);
s32 func_15046C80(f32 *, u16, f32, void *);
extern s32 (*D_80089874[])();
extern f32 D_800A3844;

s32 func_151319C4(void *arg0, s32 arg1, void *arg2) {
    u8 result;
    s8 index;

    result = 1;
    if ((*(u8 *)arg2 & 1) &&
        ((index = *(s8 *)((u8 *)arg2 + 1)) != -1) &&
        (D_80089874[index] != 0) &&
        (*(f32 *)(((u8 *)arg0) + 0x44) < *(f32 *)(arg1 + 4))) {
        f32 position[3];
        position[0] = *(f32 *)(((u8 *)arg0) + 0x40);
        position[1] = *(f32 *)(arg1 + 4);
        position[2] = *(f32 *)((u8 *)arg0 + 0x48);
        if (func_1514672C(position) == 0) {
            return 0;
        }
        if (func_15046C80(position, 0,
                          *(f32 *)((u8 *)arg0 + 0x44) -
                              (*(f32 *)((u8 *)arg0 + 0x3C) * D_800A3844),
                          (u8 *)arg0 + 0x80) != 0) {
            f32 output[3];
            output[0] = position[0];
            output[1] = *(f32 *)((u8 *)arg0 + 0x80);
            output[2] = position[2];
            result = D_80089874[*(s8 *)((u8 *)arg2 + 1)](
                arg0, arg1, output, arg2);
        }
    }
    return result;
}
/* Call context: func_15131958: unique active project prototype */
/* Call context: func_151319C4: unique active project prototype */

void func_15131AFC(u8 *arg0, s32 arg1) {
    func_15131958(arg0 + 0x58, *(f32 *)((u8 *)arg0 + 0xA8));
    func_151319C4(arg0, arg1, arg0 + 0xB0);
}
/* Call context: func_15131918: unique active project prototype */
/* Call context: func_151319C4: unique active project prototype */

void func_15131B3C(u8 *arg0, s32 arg1) {
    func_15131918(arg0 + 0x58, *(f32 *)((u8 *)arg0 + 0xA8));
    func_151319C4(arg0, arg1, arg0 + 0xB0);
}
extern f32 D_800A3848;
extern f32 D_800A384C;
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_15131B7C(void *arg0, s32 arg1, void *arg2, void *arg3) {
    f32 temp_fv0;

    *(f32 *)((u8 *)arg0 + 0x44) = (f32) ((*(f32 *)((u8 *)arg0 + 0x3C) * D_800A3848) + *(f32 *)((u8 *)arg2 + 4));
    *(f32 *)((u8 *)arg0 + 0x58) *= *(f32 *)((u8 *)arg3 + 4);
    *(f32 *)((u8 *)arg0 + 0x5C) *= -*(f32 *)((u8 *)arg3 + 4);
    temp_fv0 = fabsf(*(f32 *)((u8 *)arg0 + 0x5C));
    *(f32 *)((u8 *)arg0 + 0x60) *= *(f32 *)((u8 *)arg3 + 4);
    if (temp_fv0 < D_800A384C) {
        *(f32 *)((u8 *)arg0 + 0x58) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x5C) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x60) = 0.0f;
        *(f32 *)((u8 *)arg0 + 0x64) = 0.0f;
        *(u8 *)((u8 *)arg3 + 0) = (u8) (*(u8 *)((u8 *)arg3 + 0) & 0xFFFE);
        *(s32 *)((u8 *)arg0 + 0x68) = (s32) (*(s32 *)((u8 *)arg0 + 0x68) & ~6);
    }
    return 1;
}
typedef void (*Game15D730Callback)(void *, s32, u8);

extern Game15D730Callback D_80089878[];

void func_15131C2C(void *arg0, s32 arg1, u8 arg2) {
    Game15D730Callback temp_v0;

    if (*(s32 *)((u8 *)arg0 + 0x68) & 0x4000) {
        temp_v0 = D_80089878[*(u8 *)((u8 *)arg0 + 0x75)];
        if (temp_v0 != 0) {
            temp_v0(arg0, arg1, arg2);
        }
    }
}
/* Call context: func_151423D8: unique active project prototype */

void func_15131C84(s16 *arg0, s16 *arg1, s32 arg2, s32 *arg3, s32 *arg4, s32 *arg5) {
    ((u8 *)arg0)[0] += ((s8 *)arg1)[0] * D_800BE9E4;
    ((u8 *)arg0)[1] += ((s8 *)arg1)[1] * D_800BE9E4;
    *(f32 *)arg4 = *(f32 *)&arg2 + ((f32 *)arg3)[0] * func_151423D8(((u8 *)arg0)[0] - 0x40);
    *(f32 *)arg5 = *(f32 *)&arg2 + ((f32 *)arg3)[1] * func_151423D8(((u8 *)arg0)[1] - 0x40);
}
typedef struct {
    s32 field_0;
    s32 field_4;
    s32 field_8;
} Game15D730Args;

extern Game15D730Args D_800A37F0;
void func_15169260(Game15D730Args *, s32, void *, u8);

void func_15131D4C(void *arg0, u8 arg1) {
    Game15D730Args sp1C;

    sp1C = D_800A37F0;
    func_15169260(&sp1C, 3, arg0, arg1);
}
typedef struct {
    u8 pad_0[0x38];
    s32 field_38;
    s32 field_3C;
    u8 pad_40[0x68];
    s16 field_A8;
    s16 field_AA;
    s32 field_AC;
    s32 field_B0;
} Game15D730State;

void func_15131C84(s16 *, s16 *, s32, s32 *, s32 *, s32 *);

s32 func_15131D9C(Game15D730State *arg0, s32 arg1) {
    func_15131C84(&arg0->field_A8, &arg0->field_AA, arg0->field_AC, &arg0->field_B0,
                  &arg0->field_38, &arg0->field_3C);
    return 1;
}
extern f32 D_800BE9A4;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
s32 func_15131DEC(void *arg0, s32 arg1) {
    f32 temp_fa0;
    f32 temp_fv1;

    temp_fv1 = *(f32 *)((u8 *)arg0 + 0xA8);
    temp_fa0 = *(f32 *)((u8 *)arg0 + 0xB0) * sqrtf(temp_fv1);
    *(f32 *)((u8 *)arg0 + 0x3C) = temp_fa0;
    *(f32 *)((u8 *)arg0 + 0x38) = temp_fa0;
    *(s8 *)((u8 *)arg0 + 0x2B) = (s8) (u32) (*(f32 *)((u8 *)arg0 + 0xB4) - (*(f32 *)((u8 *)arg0 + 0xB8) * temp_fv1 * temp_fv1));
    *(f32 *)((u8 *)arg0 + 0xA8) = (f32) (temp_fv1 + D_800BE9A4);
    if (*(f32 *)((u8 *)arg0 + 0xAC) < *(f32 *)((u8 *)arg0 + 0xA8)) {
        return 0;
    }
    return 1;
}
typedef struct Game131EE4Spawn {
    s32 flags;
    s32 resource;
    s16 renderFlags;
    s16 lifetime;
    s32 frame;
    s32 frameStep;
    u8 primaryR, primaryG, primaryB, primaryA;
    u8 secondaryR, secondaryG, secondaryB, secondaryA;
    u8 intensity;
    u8 effect;
    s16 fadeStart;
    s16 fadeRate;
    s16 resizeStart;
    f32 resizeRate;
    f32 width;
    f32 height;
    Game15D730Args position;
    Game15D730Args offset;
    Game15D730Args velocity;
    f32 acceleration;
    s32 behavior;
    s32 attachment;
    u8 colorMode;
    u8 alternateColorMode;
    s8 update;
    s8 death;
    s8 render;
    u8 callback;
    u8 visibility;
    s16 minimumSize;
    s16 reserved6A;
    f32 maximumSize;
} Game131EE4Spawn;

typedef struct Game131EE4Fade {
    f32 elapsed;
    f32 duration;
    f32 scale;
    f32 brightness;
    f32 decay;
} Game131EE4Fade;

f32 func_150ADA68(void);
extern f32 D_800A3850;
extern Game15D730Args D_800A5480;

void *func_15131EE4(void *arg0, f32 arg1, u8 arg2, s32 arg3) {
    Game131EE4Spawn spawn;
    Game131EE4Fade fade;
    void *result;
    s32 secondFlag;
    s32 firstFlag;

    fade.elapsed = 0.0f;
    fade.scale = D_800A3850 * arg1;
    fade.duration = 2.0f * func_150ADA68() + 5.0f;
    fade.brightness = func_150ADA68() * 15.0f + 240.0f;
    fade.decay = fade.brightness / (fade.duration * fade.duration);
    spawn.secondaryA = (u8)(u32)fade.brightness;
    spawn.effect = 0x69;
    spawn.renderFlags = 0x4417;
    spawn.flags = 0x200004;
    spawn.resource = 1;
    spawn.frame = 0;
    spawn.frameStep = 0;
    spawn.secondaryR = 0xFF;
    spawn.secondaryG = 0xFF;
    spawn.secondaryB = 0xFF;
    spawn.primaryA = 0xFF;
    spawn.primaryR = 0xFF;
    spawn.primaryG = 0xFF;
    spawn.primaryB = 0xFF;
    spawn.intensity = 0xFF;
    spawn.position = *(Game15D730Args *)arg0;
    spawn.offset = D_800A5480;
    spawn.fadeStart = 1;
    spawn.fadeRate = 0xFF;
    spawn.resizeStart = 1;
    spawn.resizeRate = 1.0f;
    firstFlag = (func_150ADA20() & 1) ? 0x40 : 0;
    if (func_150ADA20() & 1) {
        secondFlag = 0x80;
    } else {
        secondFlag = 0;
    }
    spawn.behavior = secondFlag | 0x4C000 | firstFlag;
    spawn.colorMode = 6;
    spawn.alternateColorMode = 6;
    spawn.update = 0x27;
    spawn.death = -1;
    spawn.render = -1;
    spawn.callback = 0;
    spawn.attachment = 0;
    spawn.visibility = 0xFF;
    spawn.velocity = D_800A5480;
    spawn.lifetime = 300;
    spawn.width = 0.0f;
    spawn.height = 0.0f;
    spawn.acceleration = 0.0f;
    result = func_15130280(&spawn, 1, 0, sizeof(fade), arg2, arg3);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0xA8, &fade, sizeof(fade));
    }
    return result;
}

extern Mtx D_80089470;
typedef s32 (*Game15D730Update)(Game15D730Particle *, Vec3f *);
typedef void (*Game15D730Kill)(Game15D730Particle *);
typedef s32 (*Game15D730Spawn)(Game15D730Particle *, s16);
typedef void (*Game15D730Hook)(void);
typedef s32 (*Game15D730Landing)();

s32 func_151A483C(u8 *, s32);
s32 func_151A4900(u8 *, s32);
s32 func_150BB260(f32 *, s32);
u8 func_15159594(u8 *, s32);
u8 func_151596BC(u8 *, s32);
s32 func_151DB97C(void *, s32);
s32 func_151AFEA4(void *, s32);
s32 func_150CBCE0(void *, s32);
s32 func_150CC8D4(void *, s32);
s32 func_150CAC28(void *, s32);
s32 func_151025F4(u8 *, s32);
s32 func_1515A11C(u8 *, s32);
s32 func_15192308(s32, s32);
s32 func_15192358(s32, s32);
s32 func_1519257C(s32, s32);
void func_151A2960(u8 *, s32);
s32 func_151045F4(s32, s32);
void func_151BD79C(u8 *, s32);
s32 func_1515A60C(u8 *, s32);
u8 func_1515A78C(u8 *, s32);
s32 func_150AF6E4(s32, s32);
void func_151B8BE0(void *, void *);
s32 func_15108658(u8 *, s32);
s32 func_150E8824(s32, s32);
s32 func_150D6CC4(u8 *, s32);
s32 func_150D6F0C(u8 *, s32);
s32 func_151D4D04(s32, s32);
s32 func_151D93F4(s32, s32);
s32 func_151D9534(u8 *, s32);
s32 func_150DA628(s32, s32);
s32 func_150F0E48(u8 *, s32);
void func_150C1198(u8 *);
s32 func_1510281C(void *, s16);
s32 func_15102884(void *, s32);
s32 func_15104620(s32, s32);
void func_15101288(u8 *);
void func_15101328(u8 *);
void func_151D0F08(void *);
void func_151012B0(u8 *);
void func_15101350(u8 *);
void func_151D0F34(void *);
void func_151BE558(void *, void *, u8);
void func_150D6E60(void *, void *, u8);
void func_150D7068(void *, void *, u8);
void func_150F1020(void *, void *, u8);

/*
 * This unit's complete .data section, 0x80089700-0x800898A4 plus end-of-object
 * padding to 0x800898B0: two display lists that native code does not reference
 * (the records at 0x8008BD60, 0x8008C310 and 0x8008C54C, which carry this
 * unit's callbacks, point at them) and the particle callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_80089700[] = {
    gsDPPipeSync(),
    gsSPMatrix(&D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(0xFFFF, 0xFFFF, 0, G_TX_RENDERTILE, G_ON),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsDPSetBlendColor(0, 0, 0, 32),
    gsSPEndDisplayList(),
};

Gfx D_80089730[] = {
    gsDPPipeSync(),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPClearGeometryMode(G_FOG | G_LIGHTING | G_TEXTURE_GEN | G_TEXTURE_GEN_LINEAR),
    gsSPSetGeometryMode(G_ZBUFFER | G_SHADE | G_SHADING_SMOOTH),
    gsSPEndDisplayList(),
};

Game15D730Update D_80089760[] = {
    (Game15D730Update)func_151A483C,
    (Game15D730Update)func_151A4900,
    (Game15D730Update)func_150BB260,
    (Game15D730Update)func_15159594,
    (Game15D730Update)func_151596BC,
    (Game15D730Update)func_151DB97C,
    (Game15D730Update)func_151AFEA4,
    (Game15D730Update)func_150CBCE0,
    (Game15D730Update)func_150CC8D4,
    (Game15D730Update)func_150CAC28,
    (Game15D730Update)func_151316DC,
    (Game15D730Update)func_151025F4,
    (Game15D730Update)func_1515A11C,
    (Game15D730Update)func_15192308,
    (Game15D730Update)func_15192358,
    (Game15D730Update)func_1519257C,
    (Game15D730Update)func_1513170C,
    (Game15D730Update)func_151A2960,
    (Game15D730Update)func_151045F4,
    (Game15D730Update)func_151BD79C,
    (Game15D730Update)func_1515A60C,
    (Game15D730Update)func_1515A78C,
    (Game15D730Update)func_150AF6E4,
    (Game15D730Update)func_151B8BE0,
    (Game15D730Update)func_15108658,
    (Game15D730Update)func_150E8824,
    (Game15D730Update)func_151316AC,
    (Game15D730Update)func_151319A4,
    (Game15D730Update)func_15131AFC,
    (Game15D730Update)func_15131B3C,
    (Game15D730Update)func_150D6CC4,
    (Game15D730Update)func_150D6F0C,
    (Game15D730Update)func_151D4D04,
    (Game15D730Update)func_151D93F4,
    (Game15D730Update)func_151D9450,
    (Game15D730Update)func_151D9534,
    (Game15D730Update)func_150DA628,
    (Game15D730Update)func_150F0E48,
    (Game15D730Update)func_15131D9C,
    (Game15D730Update)func_15131DEC,
};
Game15D730Kill D_80089800[] = {
    (Game15D730Kill)func_150C1198,
};
Game15D730Spawn D_80089804[] = {
    (Game15D730Spawn)func_1510281C,
    (Game15D730Spawn)func_15102884,
    (Game15D730Spawn)func_15104620,
    (Game15D730Spawn)func_15131814,
};
Game15D730Hook D_80089814[] = {
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_15101288,
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_15101328,
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_1513173C,
    (Game15D730Hook)func_151D0F08,
};
Game15D730Hook D_80089844[] = {
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_151012B0,
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_15101350,
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_1513175C,
    (Game15D730Hook)func_151D0F34,
};
Game15D730Landing D_80089874[] = {
    (Game15D730Landing)func_15131B7C,
};
Game15D730Callback D_80089878[] = {
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (Game15D730Callback)func_151BE558,
    (Game15D730Callback)func_150D6E60,
    (Game15D730Callback)func_150D7068,
    (Game15D730Callback)func_150F1020,
};
