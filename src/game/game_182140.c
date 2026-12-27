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
#include "game_render_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_182140.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_descriptor_groups.md
 */

typedef s32 (*Game182140Callback)(u8 *, s8);

void screen_effect_update(ScreenEffect *arg0) {
    s32 index;
    s8 should_free;

    should_free = 0;
    if (arg0->flags & 1) {
        arg0->timer = arg0->timer - gFrameTicks;
        if (arg0->timer < 0) {
            should_free = 1;
        }
    }

    index = arg0->unk_68 & 0xF;
    if ((index != 0) && (should_free == 0)) {
        if (gScreenEffectUpdateCallbacks[index]((u8 *)arg0, should_free) == 0) {
            should_free = 1;
        }
    }

    if (arg0->flags & 8) {
        s32 a;

        a = arg0->timer;
        if (a < arg0->fadeTime) {
            if ((s16)(arg0->timer * arg0->fadeRate) < arg0->env[3]) {
                arg0->env[3] = (s16)(arg0->timer * arg0->fadeRate);
            }
        }
    }

    if (should_free != 0) {
        effect_destroy(arg0);
    }
}
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 fade_get_opacity(s32);
s32 wipe_is_open(s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *screen_effect_draw(Gfx *gdl, ScreenEffect *sprite, s16 player) {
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
    GameRenderView *view;

    sync = 1;
    view = &gViews[gViewCurrent];
    if ((sprite->flags & 0x10) && player != sprite->view) {
        return gdl;
    }
    if ((sprite->flags & 0x40) && gCutsceneState[0] == 1) {
        return gdl;
    }
    if ((sprite->flags & (1 << (player + 0xB))) && (wipe_is_open(player) == 0 || fade_get_opacity(player) > 200)) {
        return gdl;
    }
    texture = sprite->texture;
    if (texture != 0xFF) {
        gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[texture], 0, (sprite->flags & 0x200) ? 0 : 2, 0, 0,
                             texture, 0, 0, &sync, (sprite->flags & 0x400) ? 0x3E : 3);
    }
    gdl = render_set_geometry_mode(gdl, sprite->geometrySet, sprite->geometryClear);
    effect_get_prim_color(&red, &green, &blue, &alpha,
        sprite->prim[0], sprite->prim[1], sprite->prim[2], sprite->prim[3],
        sprite->env[0], sprite->env[1], sprite->env[2], sprite->env[3],
        sprite->unk_33, sprite->primMode);
    effect_get_env_color(&red2, &green2, &blue2, &alpha2,
        sprite->prim[0], sprite->prim[1], sprite->prim[2], sprite->prim[3],
        sprite->env[0], sprite->env[1], sprite->env[2], sprite->env[3],
        sprite->unk_33, sprite->envMode);
    gdl = render_set_env_color(gdl, red2, green2, blue2, alpha2, &sync);
    gdl = render_set_prim_color(gdl, 0, 0, red, green, blue, alpha, &sync);
    gdl = render_set_combine_mode(gdl, sprite->combineMode, &sync);
    gdl = render_set_other_mode(gdl, sprite->renderFlags | gTextureLutMode | 0x2000 | 0xC00 | sprite->renderFlags2 | sprite->renderFlags3,
                        gRenderModes[sprite->renderMode][0] | gRenderModes[sprite->renderMode][1], &sync);
    x = view->center_x + sprite->x * view->spriteScaleX;
    y = view->center_y + sprite->y * view->spriteScaleY;
    width = sprite->halfWidth * view->spriteScaleX;
    height = sprite->halfHeight * view->spriteScaleY;
    xl = (x - width) * 4.0f;
    yl = (y - height) * 4.0f;
    xh = (x + width) * 4.0f;
    yh = (y + height) * 4.0f;
    texWidth = gTextureSources[sprite->texture].width;
    texHeight = gTextureSources[sprite->texture].height;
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
        s = (gTextureSources[sprite->texture].width - 1) << 5;
        dsdx = -dsdx & 0xFFFF;
    }
    if (sprite->flags & 4) {
        // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
        // here, so its wording and position are a guess; an unsigned value is never below zero. The (u32) cast only
        // makes the test fold: without the cast, or without the test, 0x151550CC lhu $a2 (texture width) loads $a1
        // instead and the height at 0x151550EC takes $a2 (score 40). `(u32) height >= 0` around the assignment, and
        // the ternary and if/else forms of the same test, give the same bytes.
        if ((u32) gTextureSources[sprite->texture].height < 0) {
        }
        t = (gTextureSources[sprite->texture].height - 1) << 5;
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

void *memcpy(void *, const void *, u32);
s32 screen_effect_overlaps(f32 *, Game182140Extent *, s32 *, s32);

/* What the callers fill in: ScreenEffect from x on, up to unk_68. */
typedef struct Game182140SpritePacket {
    f32 x;
    f32 y;
    f32 halfWidth;
    f32 halfHeight;
    u8 texture;
    u8 unk_11;
    s16 timer;
    u16 flags;
    u8 unk_16[0x42];
} Game182140SpritePacket;

ScreenEffect *screen_effect_create(void *arg0, u8 arg1, s32 arg2, s32 arg3, s32 arg4, u8 arg5, s32 group) {
    ScreenEffect *sprite;
    Game182140Extent extent;

    if ((arg2 != 0) && (arg3 > 0)) {
        extent.x = ((Game182140SpritePacket *)arg0)->halfWidth;
        extent.y = ((Game182140SpritePacket *)arg0)->halfHeight;
        if (screen_effect_overlaps(arg0, &extent, (s32 *)arg2, arg3) != 0) {
            return NULL;
        }
    }
    sprite = effect_create((((Game182140SpritePacket *)arg0)->flags & 0x20) ? 0x57 : 0x5D, group, arg4 + sizeof(ScreenEffect), 1, arg5, 1);
    if (sprite == NULL) {
        return NULL;
    }
    memcpy(&sprite->x, arg0, sizeof(Game182140SpritePacket));
    sprite->unk_68 = 0;
    sprite->unk_68 |= arg1;
    return sprite;
}

void screen_effect_call_event(ScreenEffect *arg0, s32 arg1, u8 arg2) {
    void (*temp_v0)(void *, s32, u8);

    temp_v0 = gScreenEffectEventCallbacks[arg0->eventCallback];
    if (temp_v0 != 0) {
        temp_v0(arg0, arg1, arg2);
    }
}
typedef struct Game1555Pair {
    s32 entries[2];
} Game1555Pair;

typedef struct {
    s32 field_0;
    s32 field_4;
} Game182140Pair;

/* Two copies of one pair of effect kinds, each copied whole to a local: screen_effect_overlaps walks the effect lists
 * of the two kinds, and screen_effect_send_event passes its copy as a list of length 2 to effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game1555Pair D_800A6030 = { { 93, 87 } };
const Game182140Pair gScreenEffectTypes = { 93, 87 };

s32 screen_effect_overlaps(f32 *arg0, Game182140Extent *arg1, s32 *arg2, s32 arg3) {
    s32 j;

    for (j = 0; j < 2; j++) {
        Game1555Pair pair = D_800A6030;
        ScreenEffect *object;
        ScreenEffect *next;
        u8 index;
        s32 i;
        s32 found;

        for (index = 0; index < 2; index++) {
            for (object = (ScreenEffect *)gEffectLists[j][pair.entries[index]]; object != 0; object = next) {
                next = (ScreenEffect *)object->link.next;
                i = arg3;
                found = 0;
                while (i > 0 && found == 0) {
                    if (object->eventCallback == arg2[i - 1]) {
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
void effect_send_event(Game182140Pair *, s32, s32, u8);

void screen_effect_send_event(s32 arg0, u8 arg1) {
    Game182140Pair sp18;

    sp18 = gScreenEffectTypes;
    effect_send_event(&sp18, 2, arg0, arg1);
}

typedef void (*Game182140Event)(void *, s32, u8);

s32 blood_screen_drip_update(void *);
s32 screen_liquid_splat_update(ScreenEffect *);
s32 blood_screen_splat_update(ScreenEffect *);
void sight_update_fade_in(void *);
s32 sight_update_side_sprite(ScreenEffect *);
s32 func_150AFBF4(ScreenEffect *);
s32 sight_update_zoom_marker(u8 *);
s32 sight_update_zoom_bar(ScreenEffect *);
s32 sight_update_angle_scale(void *);
s32 func_150BE1C4(void *);
void sight_update_panel(ScreenEffect *);
s32 func_150CF800(void *);
s32 func_150CFC60(ScreenEffect *);
s32 func_150FB2E0(void *);
void screen_liquid_splat_event(void *, s16 *, u8);
void func_150CFBEC(u8 *, f32 *, u8);
void sight_event(ScreenEffect *, EffectEvent *, u8);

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
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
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

s32 (*gScreenEffectUpdateCallbacks[])(u8 *, s8) = {
    NULL,
    (Game182140Callback)blood_screen_drip_update,
    (Game182140Callback)screen_liquid_splat_update,
    (Game182140Callback)blood_screen_splat_update,
    (Game182140Callback)sight_update_fade_in,
    (Game182140Callback)sight_update_side_sprite,
    (Game182140Callback)func_150AFBF4,
    (Game182140Callback)sight_update_zoom_marker,
    (Game182140Callback)sight_update_zoom_bar,
    (Game182140Callback)sight_update_angle_scale,
    (Game182140Callback)func_150BE1C4,
    (Game182140Callback)sight_update_panel,
    (Game182140Callback)func_150CF800,
    (Game182140Callback)func_150CFC60,
    (Game182140Callback)func_150FB2E0,
};
void (*gScreenEffectEventCallbacks[])(void *, s32, u8) = {
    NULL,
    (Game182140Event)screen_liquid_splat_event,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (Game182140Event)sight_event,
    (Game182140Event)func_150CFBEC,
};
