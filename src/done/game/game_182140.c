#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>

/*
 * Reviewed source unit: src/game/game_182140.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_descriptor_groups.md
 */

typedef s32 (*Game182140Callback)(u8 *, s8);

extern Game182140Callback D_8008ACC8[];
extern s32 D_800BE9E4;

void func_15154C90(u8 *arg0) {
    s32 index;
    s8 should_free;

    should_free = 0;
    if (*(u16 *)(arg0 + 0x24) & 1) {
        *(s16 *)(arg0 + 0x22) = *(s16 *)(arg0 + 0x22) - D_800BE9E4;
        if (*(s16 *)(arg0 + 0x22) < 0) {
            should_free = 1;
        }
    }

    index = arg0[0x68] & 0xF;
    if ((index != 0) && (should_free == 0)) {
        if (D_8008ACC8[index](arg0, should_free) == 0) {
            should_free = 1;
        }
    }

    if (*(u16 *)(arg0 + 0x24) & 8) {
        s32 a;

        a = *(s16 *)(arg0 + 0x22);
        if (a < *(s16 *)(arg0 + 0x26)) {
            if ((s16)(*(s16 *)(arg0 + 0x22) * *(s16 *)(arg0 + 0x28)) < arg0[0x2E]) {
                arg0[0x2E] = (s16)(*(s16 *)(arg0 + 0x22) * *(s16 *)(arg0 + 0x28));
            }
        }
    }

    if (should_free != 0) {
        func_1516972C(arg0);
    }
}
typedef struct Game182140Sprite {
    u8 unk_00[0x10];
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 texture;
    u8 unk_21;
    s16 timer;
    u16 flags;
    s16 unk_26;
    s16 unk_28;
    u8 group;
    u8 env[4];
    u8 prim[4];
    u8 unk_33;
    s32 mode;
    s32 combineA;
    s32 combineB;
    s32 blend;
    u8 unk_44[3];
    u8 unk_47;
    s32 unk_48;
    s32 unk_4C;
    s8 unk_50;
    s8 unk_51;
    u8 unk_52[2];
    u8 view;
    u8 unk_55[3];
    f32 scaleS;
    f32 scaleT;
    f32 offsetS;
    f32 offsetT;
    u8 unk_68;
} Game182140Sprite;

typedef struct Game182140View {
    u8 unk_00[0x14];
    f32 scaleX;
    f32 scaleY;
    u8 unk_1C[0x18];
    f32 offsetX;
    f32 offsetY;
    u8 unk_3C[0x144];
} Game182140View;

typedef struct Game182140Texture {
    u8 unk_00[6];
    u16 width;
    u16 height;
    u8 unk_0A[2];
} Game182140Texture;

s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
void func_151441A4(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void func_151442FC(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 func_1517EF00(s32);
s32 func_15181CC8(s32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142B7C(Gfx *, s32, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142CF0(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *func_15142FBC(Gfx *, s32, s32, u8 *);
extern s32 D_80082FA4;
extern Game182140Texture D_80090B60[];
extern s32 D_800A4AC8[28][2];
extern Game182140View *D_800BE628;
extern u8 D_800C35EA[2];
extern u32 D_800D2C9C;

Gfx *func_15154D80(Gfx *gdl, Game182140Sprite *sprite, s16 player) {
    s32 dsdx;
    u8 sync;
    f32 xl;
    f32 yl;
    f32 xh;
    f32 yh;
    f32 x;
    f32 y;
    f32 width;
    f32 dx;
    f32 dy;
    u8 texture;
    s32 dtdy;
    f32 height;
    f32 texWidth;
    f32 texHeight;
    s32 s;
    s32 t;
    s16 red, green, blue, alpha;
    s16 red2, green2, blue2, alpha2;
    Game182140View *view;

    sync = 1;
    view = &D_800BE628[D_80082FA4];
    if ((sprite->flags & 0x10) && player != sprite->view) {
        return gdl;
    }
    if ((sprite->flags & 0x40) && D_800C35EA[0] == 1) {
        return gdl;
    }
    if ((sprite->flags & (1 << (player + 0xB))) && (func_15181CC8(player) == 0 || func_1517EF00(player) > 200)) {
        return gdl;
    }
    texture = sprite->texture;
    if (texture != 0xFF) {
        gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[texture], 0, (sprite->flags & 0x200) ? 0 : 2, 0, 0,
                             texture, 0, 0, &sync, (sprite->flags & 0x400) ? 0x3E : 3);
    }
    gdl = func_15142B7C(gdl, sprite->combineA, sprite->combineB);
    func_151441A4(&red, &green, &blue, &alpha,
        sprite->prim[0], sprite->prim[1], sprite->prim[2], sprite->prim[3],
        sprite->env[0], sprite->env[1], sprite->env[2], sprite->env[3],
        sprite->unk_33, sprite->unk_50);
    func_151442FC(&red2, &green2, &blue2, &alpha2,
        sprite->prim[0], sprite->prim[1], sprite->prim[2], sprite->prim[3],
        sprite->env[0], sprite->env[1], sprite->env[2], sprite->env[3],
        sprite->unk_33, sprite->unk_51);
    gdl = func_15142C10(gdl, red2, green2, blue2, alpha2, &sync);
    gdl = func_15142CF0(gdl, 0, 0, red, green, blue, alpha, &sync);
    gdl = func_1513F4E4(gdl, sprite->unk_47, &sync);
    gdl = func_15142FBC(gdl, sprite->mode | D_800D2C9C | 0x2000 | 0xC00 | sprite->unk_48 | sprite->unk_4C,
                        D_800A4AC8[sprite->blend][0] | D_800A4AC8[sprite->blend][1], &sync);
    x = view->offsetX + sprite->x * view->scaleX;
    y = view->offsetY + sprite->y * view->scaleY;
    width = sprite->halfWidth * view->scaleX;
    height = sprite->halfHeight * view->scaleY;
    xl = (x - width) * 4.0f;
    yl = (y - height) * 4.0f;
    xh = (x + width) * 4.0f;
    yh = (y + height) * 4.0f;
    texWidth = D_80090B60[sprite->texture].width;
    texHeight = D_80090B60[sprite->texture].height;
    dx = xh - xl + 1.0f;
    dy = yh - yl + 1.0f;
    if (sprite->flags & 0x80) {
        dx *= sprite->scaleS;
        dy *= sprite->scaleT;
    }
    if (dx != 0.0f) {
        dsdx = 4096.0f * texWidth / dx;
    } else {
        dsdx = 0;
    }
    if (dy != 0.0f) {
        dtdy = 4096.0f * texHeight / dy;
    } else {
        dtdy = 0;
    }
    s = 0;
    t = 0;
    if (sprite->flags & 2) {
        s = (D_80090B60[sprite->texture].width - 1) << 5;
        dsdx = -dsdx & 0xFFFF;
    }
    if (sprite->flags & 4) {
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here, so its wording and position are a guess; an unsigned value is never below zero. The (u32) cast only
        // makes the test fold: without the cast, or without the test, 0x151550CC lhu $a2 (texture width) loads $a1
        // instead and the height at 0x151550EC takes $a2 (score 40). `(u32) height >= 0` around the assignment, and
        // the ternary and if/else forms of the same test, give the same bytes.
        if ((u32) D_80090B60[sprite->texture].height < 0) {
        }
        t = (D_80090B60[sprite->texture].height - 1) << 5;
        dtdy = -dtdy & 0xFFFF;
    }
    if (sprite->flags & 0x100) {
        s = s + sprite->offsetS;
        t = t + sprite->offsetT;
    }
    gSPScisTextureRectangle(gdl++, (s32)xl, (s32)yl, (s32)xh, (s32)yh, 0, s, t, dsdx, dtdy);
    return gdl;
}
typedef struct Game182140Extent {
    f32 x;
    f32 y;
} Game182140Extent;

void *func_10022EC0(void *, const void *, u32);
s32 func_151555AC(f32 *, Game182140Extent *, s32 *, s32);

void *func_1515548C(void *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4,
                    u8 arg5, s32 arg6) {
    struct { Game182140Extent extent; void *result; } locals;
    s32 kind;

    if ((arg2 != 0) && (arg3 > 0)) {
        locals.extent.x = *(f32 *)((u8 *)arg0 + 8);
        locals.extent.y = *(f32 *)((u8 *)arg0 + 0xC);
        if (func_151555AC(arg0, &locals.extent, (s32 *)arg2, arg3) != 0) {
            return 0;
        }
    }
    if (*(u16 *)((u8 *)arg0 + 0x14) & 0x20) {
        kind = 0x57;
    } else {
        kind = 0x5D;
    }
    locals.result = func_15167A68(kind, arg6, arg4 + 0x70, 1, arg5, 1);
    if (locals.result == 0) {
        return 0;
    }
    func_10022EC0((u8 *)locals.result + 0x10, arg0, 0x58);
    arg0 = locals.result;
    if (1) {
    }
    *(u8 *)((u8 *)arg0 + 0x68) = 0;
    *(u8 *)((u8 *)arg0 + 0x68) |= arg1;
    return arg0;
}
extern void (*D_8008AD04[])(void *, s32, u8);

void func_15155564(void *arg0, s32 arg1, u8 arg2) {
    void (*temp_v0)(void *, s32, u8);

    temp_v0 = D_8008AD04[*(u8 *)((u8 *)arg0 + 0x2A)];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}
typedef struct Game1555Pair {
    s32 entries[2];
} Game1555Pair;

extern Game1555Pair D_800A6030;
typedef struct Game182140Object {
    u8 unk_00[0x8];
    struct Game182140Object *next;
    u8 unk_0C[0x10 - 0xC];
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 unk_20[0x2A - 0x20];
    u8 group;
} Game182140Object;

typedef struct Game182140Grid {
    Game182140Object *lists[104];
} Game182140Grid;

extern Game182140Grid D_800DCE50[2];

s32 func_151555AC(f32 *arg0, Game182140Extent *arg1, s32 *arg2, s32 arg3) {
    s32 j;

    for (j = 0; j < 2; j++) {
        Game1555Pair pair = D_800A6030;
        Game182140Object *object;
        Game182140Object *next;
        u8 index;
        s32 i;
        s32 found;

        for (index = 0; index < 2; index++) {
            for (object = D_800DCE50[j].lists[pair.entries[index]]; object != 0; object = next) {
                next = object->next;
                i = arg3;
                found = 0;
                while (i > 0 && found == 0) {
                    if (object->group == arg2[i - 1]) {
                        found = 1;
                    } else {
                        i--;
                    }
                }
                if (found != 0) {
                    f32 x_extent = object->halfWidth + arg1->x;
                    f32 y_extent = object->halfHeight + arg1->y;

                    if (arg0[0] - x_extent <= object->x && object->x <= arg0[0] + x_extent &&
                        arg0[1] - y_extent <= object->y && object->y <= arg0[1] + y_extent) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
typedef struct {
    s32 field_0;
    s32 field_4;
} Game182140Pair;

void func_15169260(Game182140Pair *, s32, s32, u8);
extern Game182140Pair D_800A6038;

void func_1515572C(s32 arg0, u8 arg1) {
    Game182140Pair sp18;

    sp18 = D_800A6038;
    func_15169260(&sp18, 2, arg0, arg1);
}

extern Mtx D_80089470;
typedef void (*Game182140Event)(void *, s32, u8);

s32 func_15134CEC(void *);
s32 func_1515B994(void *);
s32 func_15135BF8(u8 *);
void func_151CB510(void *);
s32 func_151CB970(u8 *);
s32 func_150AFBF4(u8 *);
s32 func_151CBBE0(u8 *);
s32 func_151CBC60(u8 *);
s32 func_151CC77C(void *);
s32 func_150BE1C4(void *);
void func_151CD224(u8 *);
s32 func_150CF800(void *);
s32 func_150CFC60(void *);
s32 func_150FB2E0(void *);
void func_1515B62C(void *, s16 *, u8);
void func_150CFBEC(u8 *, f32 *, u8);
void func_151CAACC(void *, void **, u8);

/*
 * This unit's complete .data section, 0x8008AC70-0x8008AD28 plus end-of-object
 * padding to 0x8008AD30: two display lists that native code does not reference
 * (the records at 0x8008C650 and 0x8008C788, which carry this unit's
 * callbacks, point at them) and two callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx D_8008AC70[] = {
    gsDPPipeSync(),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPMatrix(&D_80089470, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx D_8008AC98[] = {
    gsDPPipeSync(),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetDepthSource(G_ZS_PIXEL),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

Game182140Callback D_8008ACC8[] = {
    NULL,
    (Game182140Callback)func_15134CEC,
    (Game182140Callback)func_1515B994,
    (Game182140Callback)func_15135BF8,
    (Game182140Callback)func_151CB510,
    (Game182140Callback)func_151CB970,
    (Game182140Callback)func_150AFBF4,
    (Game182140Callback)func_151CBBE0,
    (Game182140Callback)func_151CBC60,
    (Game182140Callback)func_151CC77C,
    (Game182140Callback)func_150BE1C4,
    (Game182140Callback)func_151CD224,
    (Game182140Callback)func_150CF800,
    (Game182140Callback)func_150CFC60,
    (Game182140Callback)func_150FB2E0,
};
Game182140Event D_8008AD04[] = {
    NULL,
    (Game182140Event)func_1515B62C,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (Game182140Event)func_151CAACC,
    (Game182140Event)func_150CFBEC,
};
