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
 * Reviewed source unit: src/game/effects/screen/screen_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_emission_descriptor_groups.md
 */

typedef s32 (*ScreenUpdateCallback)(u8 *, s8);

void screen_effect_update(ScreenEffect *sprite) {
    s32 index;
    s8 shouldFree;

    shouldFree = 0;
    if (sprite->flags & 1) {
        sprite->timer = sprite->timer - gFrameTicks;
        if (sprite->timer < 0) {
            shouldFree = 1;
        }
    }

    index = sprite->updateCallback & 0xF;
    if ((index != 0) && (shouldFree == 0)) {
        if (gScreenEffectUpdateCallbacks[index]((u8 *)sprite, shouldFree) == 0) {
            shouldFree = 1;
        }
    }

    if (sprite->flags & 8) {
        s32 timer;

        timer = sprite->timer;
        if (timer < sprite->fadeTime) {
            if ((s16)(sprite->timer * sprite->fadeRate) < sprite->env[3]) {
                sprite->env[3] = (s16)(sprite->timer * sprite->fadeRate);
            }
        }
    }

    if (shouldFree != 0) {
        effect_destroy(sprite);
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
        sprite->intensity, sprite->primMode);
    effect_get_env_color(&red2, &green2, &blue2, &alpha2,
        sprite->prim[0], sprite->prim[1], sprite->prim[2], sprite->prim[3],
        sprite->env[0], sprite->env[1], sprite->env[2], sprite->env[3],
        sprite->intensity, sprite->envMode);
    gdl = render_set_env_color(gdl, red2, green2, blue2, alpha2, &sync);
    gdl = render_set_prim_color(gdl, 0, 0, red, green, blue, alpha, &sync);
    gdl = render_set_combine_mode(gdl, sprite->combineMode, &sync);
    gdl = render_set_other_mode(gdl, sprite->renderFlags | gTextureLutMode | 0x2000 | 0xC00 | sprite->renderFlags2 | sprite->renderFlags3,
                        gRenderModes[sprite->renderMode][0] | gRenderModes[sprite->renderMode][1], &sync);
    x = view->centerX + sprite->x * view->spriteScaleX;
    y = view->centerY + sprite->y * view->spriteScaleY;
    width = sprite->halfWidth * view->spriteScaleX;
    height = sprite->halfHeight * view->spriteScaleY;
    xl = (x - width) * 4.0f;
    yl = (y - height) * 4.0f;
    xh = (x + width) * 4.0f;
    yh = (y + height) * 4.0f;
    // RULE-EXCEPTION: out-of-bounds read, the sight in Machine Gun Nest reaches this point with texture 0xFF.
    // The table has 207 entries. US 0x151550CC and 0x151550EC read 2 and 0 from 0x8009175A and 0x8009175C.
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
typedef struct ScreenHalfExtent {
    f32 x;
    f32 y;
} ScreenHalfExtent;

void *memcpy(void *, const void *, u32);
s32 screen_effect_overlaps(ScreenEffectParams *, ScreenHalfExtent *, s32 *, s32);

ScreenEffect *screen_effect_create(void *params, u8 updateCallback, s32 overlapEvents, s32 overlapCount,
                                   s32 payloadSize, u8 eventKey, s32 group) {
    ScreenEffect *sprite;
    ScreenHalfExtent extent;

    if ((overlapEvents != 0) && (overlapCount > 0)) {
        extent.x = ((ScreenEffectParams *)params)->halfWidth;
        extent.y = ((ScreenEffectParams *)params)->halfHeight;
        if (screen_effect_overlaps(params, &extent, (s32 *)overlapEvents, overlapCount) != 0) {
            return NULL;
        }
    }
    sprite = effect_create((((ScreenEffectParams *)params)->flags & 0x20) ? 0x57 : 0x5D, group,
                           payloadSize + sizeof(ScreenEffect), 1, eventKey, 1);
    if (sprite == NULL) {
        return NULL;
    }
    memcpy(&sprite->x, params, sizeof(ScreenEffectParams));
    sprite->updateCallback = 0;
    sprite->updateCallback |= updateCallback;
    return sprite;
}

void screen_effect_call_event(ScreenEffect *sprite, s32 event, u8 code) {
    void (*callback)(void *, s32, u8);

    callback = gScreenEffectEventCallbacks[sprite->eventCallback];
    if (callback != 0) {
        callback(sprite, event, code);
    }
}
typedef struct ScreenOverlapTypes {
    s32 entries[2];
} ScreenOverlapTypes;

typedef struct {
    s32 first;
    s32 second;
} ScreenEventTypes;

/* Two copies of the same pair. screen_effect_overlaps walks the lists
 * of the two kinds, and screen_effect_send_event passes its copy as a list of length 2 to effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const ScreenOverlapTypes gScreenOverlapTypes = { { 93, 87 } };
const ScreenEventTypes gScreenEffectTypes = { 93, 87 };

s32 screen_effect_overlaps(ScreenEffectParams *params, ScreenHalfExtent *extent, s32 *events, s32 eventCount) {
    s32 group;

    for (group = 0; group < 2; group++) {
        ScreenOverlapTypes pair = gScreenOverlapTypes;
        ScreenEffect *object;
        ScreenEffect *next;
        u8 index;
        s32 i;
        s32 found;

        for (index = 0; index < 2; index++) {
            for (object = (ScreenEffect *)gEffectLists[group][pair.entries[index]]; object != 0; object = next) {
                next = (ScreenEffect *)object->link.next;
                i = eventCount;
                found = 0;
                while (i > 0 && found == 0) {
                    if (object->eventCallback == events[i - 1]) {
                        found = 1;
                    } else {
                        i--;
                    }
                }
                if (found != 0) {
                    f32 xExtent = object->halfWidth + extent->x;
                    f32 yExtent = object->halfHeight + extent->y;

                    if (params->x - xExtent <= object->x && object->x <= params->x + xExtent &&
                        params->y - yExtent <= object->y && object->y <= params->y + yExtent) {
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}
void effect_send_event(ScreenEventTypes *, s32, s32, u8);

void screen_effect_send_event(s32 event, u8 code) {
    ScreenEventTypes types;

    types = gScreenEffectTypes;
    effect_send_event(&types, 2, event, code);
}

typedef void (*ScreenEventCallback)(void *, s32, u8);

s32 blood_screen_drip_update(void *);
s32 screen_liquid_splat_update(ScreenEffect *);
s32 blood_screen_splat_update(ScreenEffect *);
void sight_update_alpha(void *);
s32 sight_update_side_sprite(ScreenEffect *);
s32 screen_effect_sway_x(ScreenEffect *);
s32 sight_update_zoom_marker(u8 *);
s32 sight_update_zoom_bar(ScreenEffect *);
s32 sight_update_angle_scale(void *);
s32 view_drop_update(void *);
void sight_update_panel(ScreenEffect *);
s32 cutscene_marker_update(void *);
s32 cutscene_marker_particle_update(ScreenEffect *);
s32 screen_effect_fade_in(void *);
void screen_liquid_splat_event(void *, s16 *, u8);
void cutscene_marker_event(u8 *, f32 *, u8);
void sight_event(ScreenEffect *, EffectEvent *, u8);

/*
 * This unit's complete .data section, 0x8008AC70-0x8008AD28 plus end-of-object
 * padding to 0x8008AD30: two display lists that native code does not reference
 * (the records at 0x8008C650 and 0x8008C788, which carry this unit's
 * callbacks, point at them) and two callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gScreenEffectSetupDL[] = {
    gsDPPipeSync(),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gScreenEffectEndDL[] = {
    gsDPPipeSync(),
    gsDPSetTexturePersp(G_TP_PERSP),
    gsDPSetDepthSource(G_ZS_PIXEL),
    gsDPSetAlphaCompare(G_AC_NONE),
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*gScreenEffectUpdateCallbacks[])(u8 *, s8) = {
    NULL,
    (ScreenUpdateCallback)blood_screen_drip_update,
    (ScreenUpdateCallback)screen_liquid_splat_update,
    (ScreenUpdateCallback)blood_screen_splat_update,
    (ScreenUpdateCallback)sight_update_alpha,
    (ScreenUpdateCallback)sight_update_side_sprite,
    (ScreenUpdateCallback)screen_effect_sway_x,
    (ScreenUpdateCallback)sight_update_zoom_marker,
    (ScreenUpdateCallback)sight_update_zoom_bar,
    (ScreenUpdateCallback)sight_update_angle_scale,
    (ScreenUpdateCallback)view_drop_update,
    (ScreenUpdateCallback)sight_update_panel,
    (ScreenUpdateCallback)cutscene_marker_update,
    (ScreenUpdateCallback)cutscene_marker_particle_update,
    (ScreenUpdateCallback)screen_effect_fade_in,
};
void (*gScreenEffectEventCallbacks[])(void *, s32, u8) = {
    NULL,
    (ScreenEventCallback)screen_liquid_splat_event,
    NULL,
    NULL,
    NULL,
    NULL,
    NULL,
    (ScreenEventCallback)sight_event,
    (ScreenEventCallback)cutscene_marker_event,
};
