#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/quad_and_beam_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_dispatcher_callback_groups.md
 */

/* The default corner colours of an effect quad, the render-mode pairs, the colour-combiner arguments (a row per combine mode, read by render_set_combine_mode) and two lists of effect kinds. No code is shown to reach render mode 27.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s16 gBeamDefaultColors[4][5] = {
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
    { 255, 255, 255, 255, 0 },
};
const s32 gRenderModes[28][2] = {
    { 4213208, 1067480 },
    { 4213208, 1067480 },
    { 4214232, 4214232 },
    { 4211536, 1065808 },
    { 4211544, 1065816 },
    { 4213240, 1067512 },
    { 4214264, 1068536 },
    { 4211144, 1065416 },
    { 4211264, 1065536 },
    { 4468856, 1126520 },
    { -939524096, 1122864 },
    { -939524096, 1067600 },
    { -939524096, 1067512 },
    { 201850880, 1065416 },
    { 201850880, 1067512 },
    { 201850880, 1067480 },
    { 4464760, 1122424 },
    { 201850880, 1067600 },
    { 201863736, 50475576 },
    { 4464712, 1122376 },
    { 4465200, 1122864 },
    { 4213240, 1067512 },
    { 4464760, 1122424 },
    { 4211520, 1065792 },
    { 4212848, 1067120 },
    { 4212800, 1067072 },
    { 201850880, 1065808 },
    { 4211520, 1065792 },
};
const u8 gEffectCombineInputs[92][16] = {
    { 1, 31, 5, 3, 1, 7, 5, 3, 1, 31, 5, 3, 1, 7, 5, 3 },
    { 1, 3, 5, 31, 1, 3, 5, 7, 1, 3, 5, 31, 1, 3, 5, 7 },
    { 1, 31, 5, 3, 1, 7, 5, 3, 1, 31, 5, 3, 1, 7, 5, 3 },
    { 1, 31, 5, 3, 1, 7, 5, 7, 1, 31, 5, 3, 1, 7, 5, 7 },
    { 31, 31, 5, 3, 1, 7, 5, 7, 31, 31, 5, 3, 1, 7, 5, 7 },
    { 1, 31, 5, 31, 1, 7, 4, 7, 1, 31, 5, 31, 1, 7, 4, 7 },
    { 1, 31, 5, 31, 1, 7, 4, 7, 1, 31, 5, 31, 1, 7, 4, 7 },
    { 1, 31, 5, 31, 1, 7, 4, 7, 1, 31, 5, 31, 1, 7, 4, 7 },
    { 1, 31, 5, 3, 1, 7, 5, 7, 1, 31, 5, 3, 1, 7, 5, 7 },
    { 1, 31, 5, 3, 1, 7, 5, 7, 31, 31, 31, 0, 7, 7, 7, 0 },
    { 1, 3, 5, 31, 1, 7, 5, 7, 31, 31, 31, 0, 7, 7, 7, 0 },
    { 1, 31, 5, 31, 1, 7, 4, 7, 1, 31, 5, 31, 1, 7, 4, 7 },
    { 31, 31, 31, 1, 1, 7, 3, 7, 31, 31, 31, 1, 1, 7, 3, 7 },
    { 3, 5, 1, 5, 3, 7, 1, 7, 3, 5, 1, 5, 3, 7, 1, 7 },
    { 3, 5, 8, 5, 3, 7, 1, 7, 3, 5, 8, 5, 3, 7, 1, 7 },
    { 3, 5, 1, 5, 3, 7, 2, 7, 31, 31, 31, 0, 7, 7, 7, 0 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 1, 31, 5, 31, 1, 7, 5, 7 },
    { 1, 31, 3, 31, 1, 7, 3, 7, 1, 31, 3, 31, 1, 7, 3, 7 },
    { 1, 31, 2, 31, 1, 7, 2, 7, 0, 31, 3, 31, 0, 7, 3, 7 },
    { 31, 31, 31, 1, 7, 7, 7, 1, 31, 31, 31, 1, 7, 7, 7, 1 },
    { 31, 31, 31, 1, 1, 7, 3, 7, 31, 31, 31, 1, 1, 7, 3, 7 },
    { 7, 31, 3, 31, 7, 7, 7, 3, 7, 31, 3, 31, 7, 7, 7, 3 },
    { 31, 31, 31, 4, 4, 7, 5, 7, 31, 31, 31, 4, 4, 7, 5, 7 },
    { 1, 31, 5, 31, 7, 7, 7, 1, 1, 31, 5, 31, 7, 7, 7, 1 },
    { 31, 31, 31, 4, 7, 7, 7, 5, 31, 31, 31, 4, 7, 7, 7, 5 },
    { 31, 31, 31, 5, 1, 7, 5, 7, 31, 31, 31, 5, 1, 7, 5, 7 },
    { 31, 31, 31, 5, 1, 7, 5, 7, 31, 31, 31, 5, 1, 7, 5, 7 },
    { 1, 31, 4, 31, 1, 7, 4, 7, 1, 31, 4, 31, 1, 7, 4, 7 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 3, 31, 1, 7, 5, 7, 1, 31, 3, 31, 1, 7, 5, 7 },
    { 1, 5, 15, 3, 3, 7, 1, 7, 1, 5, 15, 3, 3, 7, 1, 7 },
    { 1, 31, 5, 31, 1, 7, 3, 7, 1, 31, 5, 31, 1, 7, 3, 7 },
    { 3, 5, 8, 5, 3, 7, 1, 7, 3, 5, 8, 5, 3, 7, 1, 7 },
    { 2, 1, 13, 1, 2, 1, 0, 1, 4, 31, 0, 31, 0, 7, 4, 7 },
    { 31, 31, 31, 1, 1, 7, 5, 7, 31, 31, 31, 1, 1, 7, 5, 7 },
    { 31, 31, 31, 1, 1, 7, 4, 7, 31, 31, 31, 1, 1, 7, 4, 7 },
    { 31, 31, 31, 3, 1, 7, 4, 7, 31, 31, 31, 3, 1, 7, 4, 7 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 1, 31, 5, 31, 1, 7, 5, 7 },
    { 1, 31, 5, 31, 1, 7, 3, 7, 1, 31, 5, 31, 1, 7, 3, 7 },
    { 1, 31, 5, 31, 1, 7, 3, 7, 1, 31, 5, 31, 1, 7, 3, 7 },
    { 1, 31, 5, 31, 1, 7, 3, 7, 1, 31, 5, 31, 1, 7, 3, 7 },
    { 31, 31, 31, 1, 7, 7, 7, 1, 31, 31, 31, 1, 7, 7, 7, 1 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 1, 31, 5, 31, 1, 7, 5, 7 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 1, 31, 5, 31, 1, 7, 5, 7 },
    { 31, 31, 31, 1, 7, 7, 7, 1, 31, 31, 31, 1, 7, 7, 7, 1 },
    { 1, 31, 5, 31, 7, 7, 7, 1, 6, 5, 3, 0, 7, 7, 7, 0 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 0, 31, 4, 31, 7, 7, 7, 0 },
    { 31, 31, 31, 5, 1, 7, 5, 7, 31, 31, 31, 5, 1, 7, 5, 7 },
    { 31, 31, 31, 5, 1, 7, 5, 7, 31, 31, 31, 5, 1, 7, 5, 7 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 1, 31, 5, 31, 1, 7, 5, 7 },
    { 31, 31, 31, 5, 1, 7, 5, 7, 31, 31, 31, 5, 1, 7, 5, 7 },
    { 31, 31, 31, 6, 7, 7, 7, 6, 31, 31, 31, 6, 7, 7, 7, 6 },
    { 31, 31, 31, 4, 7, 7, 7, 4, 31, 31, 31, 4, 7, 7, 7, 4 },
    { 1, 31, 4, 31, 1, 7, 4, 7, 1, 31, 4, 31, 1, 7, 4, 7 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 5, 31, 4, 7, 5, 7, 1, 31, 5, 31, 4, 7, 5, 7 },
    { 31, 31, 31, 4, 7, 7, 7, 4, 31, 31, 31, 4, 7, 7, 7, 4 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 1, 31, 5, 31, 1, 7, 5, 7 },
    { 31, 31, 31, 1, 1, 7, 5, 7, 31, 31, 31, 1, 1, 7, 5, 7 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 1, 31, 5, 31, 1, 7, 5, 7 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 31, 31, 31, 1, 1, 7, 5, 7, 31, 31, 31, 1, 1, 7, 5, 7 },
    { 31, 31, 31, 1, 7, 7, 7, 1, 31, 31, 31, 1, 7, 7, 7, 1 },
    { 1, 31, 5, 31, 1, 7, 5, 7, 1, 31, 5, 31, 1, 7, 5, 7 },
    { 31, 31, 31, 1, 1, 7, 4, 7, 31, 31, 31, 1, 1, 7, 4, 7 },
    { 1, 31, 4, 31, 1, 7, 5, 7, 1, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 4, 31, 7, 7, 7, 6, 1, 31, 4, 31, 7, 7, 7, 6 },
    { 5, 31, 4, 31, 1, 7, 5, 7, 5, 31, 4, 31, 1, 7, 5, 7 },
    { 1, 31, 4, 31, 7, 7, 7, 1, 1, 31, 4, 31, 7, 7, 7, 1 },
    { 31, 31, 31, 4, 4, 7, 5, 7, 31, 31, 31, 4, 4, 7, 5, 7 },
    { 31, 31, 31, 1, 1, 7, 3, 7, 31, 31, 31, 1, 1, 7, 3, 7 },
    { 31, 31, 31, 1, 1, 7, 4, 7, 31, 31, 31, 1, 1, 7, 4, 7 },
    { 1, 31, 5, 31, 1, 7, 4, 7, 1, 31, 5, 31, 1, 7, 4, 7 },
    { 1, 31, 4, 31, 1, 7, 4, 7, 1, 31, 4, 31, 1, 7, 4, 7 },
    { 31, 31, 31, 6, 7, 7, 7, 4, 31, 31, 31, 6, 7, 7, 7, 4 },
    { 1, 31, 3, 31, 1, 7, 3, 7, 6, 1, 5, 0, 7, 7, 7, 0 },
    { 3, 5, 1, 5, 1, 7, 5, 7, 3, 5, 1, 5, 1, 7, 5, 7 },
    { 1, 3, 5, 3, 1, 7, 3, 7, 1, 3, 5, 3, 1, 7, 3, 7 },
    { 31, 31, 31, 1, 7, 7, 7, 5, 31, 31, 31, 1, 7, 7, 7, 5 },
    { 31, 31, 31, 5, 7, 7, 7, 5, 31, 31, 31, 5, 7, 7, 7, 5 },
    { 31, 31, 31, 6, 1, 7, 5, 7, 31, 31, 31, 6, 1, 7, 5, 7 },
    { 31, 31, 31, 6, 1, 7, 4, 7, 31, 31, 31, 6, 1, 7, 4, 7 },
    { 31, 31, 31, 5, 1, 7, 4, 7, 31, 31, 31, 5, 1, 7, 4, 7 },
    { 1, 31, 5, 31, 5, 7, 4, 7, 1, 31, 5, 31, 5, 7, 4, 7 },
    { 31, 31, 31, 5, 5, 7, 4, 7, 31, 31, 31, 5, 5, 7, 4, 7 },
    { 31, 31, 31, 5, 1, 7, 5, 7, 31, 31, 31, 5, 1, 7, 5, 7 },
    { 31, 31, 31, 5, 1, 7, 5, 7, 31, 31, 31, 0, 0, 7, 4, 7 },
};
const s32 gBeamEffectTypes[4] = { 28, 73, 86, 98 };
const s32 gQuadEffectTypes[3] = { 27, 97, 74 };

void quad_effect_release_lights(QuadEffect *arg0);
void beam_effect_release_lights(BeamEffect *arg0);

void quad_effect_update(QuadEffect *effect) {
    s32 boundary;
    s8 expired;
    s32 speed;
    u8 callback;
    s32 size;

    if (!(effect->active & 1)) return;
    expired = 0;
    if (effect->flags & 1) {
        effect->timer -= gFrameTicks;
        if (effect->timer < 0) expired = 1;
    }
    callback = effect->updateCallback;
    if (callback != 0) {
        if (gQuadEffectUpdateCallbacks[callback]((u8 *)effect) == 0) expired = 1;
    }
    if ((effect->flags & 0x8000) && expired == 0) {
        if (effect->timer < effect->fadeTime) {
            if (effect->timer * effect->fadeRate < effect->alpha) {
                effect->alpha = effect->timer * effect->fadeRate;
            }
        }
    }
    if ((effect->flags & 0x10000) && expired == 0) {
        if (effect->timer < effect->fadeTime) {
            if (effect->timer * effect->fadeRate < effect->alpha) effect->colorAlpha = effect->timer * effect->fadeRate;
        }
    }
    if (expired == 0) {
        speed = effect->frameSpeed;
        if (speed != 0) {
            size = gTextureSources[effect->texture].frames;
            boundary = (size << 16) - 1;
            effect->frame += speed * gFrameTicks;
            if (boundary < effect->frame) {
                if (effect->flags & 2) expired = 1;
                else if (effect->flags & 0x40) {
                    effect->frameSpeed = 0;
                    effect->frame = boundary;
                } else if (effect->flags & 4) {
                    effect->frame = boundary - effect->frame % boundary;
                    effect->frameSpeed = -speed;
                } else {
                    do {
                        effect->frame -= boundary;
                    } while (boundary < effect->frame);
                }
            } else if (effect->frame < 0) {
                if (effect->flags & 8) expired = 1;
                else if (effect->flags & 0x80) {
                    effect->frameSpeed = 0;
                    effect->frame = 0;
                } else if (effect->flags & 4) {
                    effect->frame = -effect->frame % boundary;
                    effect->frameSpeed = -speed;
                } else {
                    do {
                        effect->frame += boundary;
                    } while (effect->frame < 0);
                }
            }
        }
    }
    if (expired != 0) {
        callback = effect->expiredCallback;
        if (callback != 0) {
            if (gQuadEffectExpiredCallbacks[callback]((u8 *)effect) != 0) effect_destroy(effect);
        } else effect_destroy(effect);
    }
}

void *memcpy(void *, const void *, u32);
typedef struct QuadCornerColor {
    s16 color[4];
    u16 flag;
} QuadCornerColor;

void quad_set_texture_coordinates(void *, u8, u8);
void quad_set_vertex_colors(Vtx_t *, QuadCornerColor *);
void *light_alloc_array(s32);

// The constructor copies params and uses gBeamDefaultColors when colors is null.
void *quad_effect_create(QuadEffectParams *params, void *colors, u8 updateCallback, u8 expiredCallback,
                     s32 flips, s32 maxLights, s32 mask, void *lightPosition,
                     s32 dataSize, s32 eventKey, s32 group) {
    QuadEffect *effect;
    Vtx_t *vertices;
    s32 index;
    u8 kind;

    if (colors == NULL) {
        colors = &gBeamDefaultColors;
    }
    kind = (params->flags & 0x40000) ? 0x4A : 0x1B;
    effect = effect_create(kind, group, dataSize + 0xB0, 1,
                           ((u8 *)&eventKey)[3], 1);
    if (effect == 0) {
        return 0;
    }
    memcpy(&effect->flags, params, 0x28);
    vertices = (Vtx_t *)effect->vertices;
    quad_set_texture_coordinates(vertices, effect->texture, (u8)flips);
    quad_set_vertex_colors(vertices, colors);
    effect->updateCallback = updateCallback;
    effect->expiredCallback = expiredCallback;
    effect->active = 1;
    effect->unk_14 = 0;
    effect->lights.maxLights = maxLights;
    effect->lights.mask = mask;
    for (index = 0; index < 4; index++) {
        effect->lights.lights[index] = 0;
    }
    effect->lights.ambient = 0;
    if (maxLights != 0) {
        for (index = 0; index <= gViewLastIndex; index++) {
            effect->lights.lights[index] = light_alloc_array(maxLights);
        }
        effect->lights.ambient = light_alloc_ambient();
    }
    if (lightPosition != 0) {
        effect->unk_A4 = *(Vec3f *)lightPosition;
    }
    return effect;
}
void *quad_effect_create(QuadEffectParams *, void *, u8, u8, s32, s32, s32, void *, s32, s32, s32);
typedef struct QuadDrawState QuadDrawState;

void quad_effect_set_flat_vertices(struct QuadDrawState *, f32, f32, f32, f32, f32, u8);

void *quad_effect_create_flat_with_lights(QuadEffectParams *arg0, s32 arg1, register u8 updateCallback, register u8 expiredCallback, f32 arg4,
    f32 arg5, f32 arg6, f32 width, f32 depth, u8 angle, u8 arg10, s32 maxLights,
    s32 mask, s32 arg13, u8 arg14, s32 group) {
    void *temp_v0;
    struct {
        f32 first;
        f32 second;
        f32 third;
    } packet;

    packet.first = arg4;
    packet.second = arg5;
    packet.third = arg6;
    temp_v0 = quad_effect_create(arg0, (void *)arg1, updateCallback, expiredCallback,
        (s32)arg10, maxLights, mask, &packet, arg13, (s32)arg14, group);
    if (temp_v0 == 0) {
        return 0;
    }
    quad_effect_set_flat_vertices(temp_v0, arg4, arg5, arg6, width, depth, angle);
    return temp_v0;
}

// The colors pointer reaches quad_effect_create unchanged in a1 (jal at 0x1513C5F8), which
// substitutes &gBeamDefaultColors when it is null (0x1513C380..0x1513C38C) and hands it to
// quad_set_vertex_colors (0x1513C404), which reads through it; actor_create_stomp passes a stack array.
void *quad_effect_create_flat(QuadEffectParams *params, void *colors, u8 updateCallback, u8 expiredCallback, f32 x,
    f32 y, f32 z, f32 width, f32 depth, u8 angle, u8 flips,
    s32 dataSize, u8 eventKey, s32 group) {
    void *quad;
    void *result;

    quad = quad_effect_create(params, colors, updateCallback, expiredCallback, (s32)flips,
                            0, 0, 0, dataSize, (s32)eventKey, group);
    if (quad == 0) {
        return 0;
    }
    result = quad;
    quad_effect_set_flat_vertices(quad, x, y, z, width, depth, (u8) (s32) angle);
    return result;
}
s32 quad_effect_set_triangle_vertices(struct QuadDrawState *, s32, s32, f32, f32, f32, f32, f32, u8);

void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *params, u8 updateCallback, u8 expiredCallback,
    s32 coordinates, f32 originX,
    f32 originY, f32 originZ, f32 width, f32 height, u8 angle, u8 flips, s32 maxLights,
    s32 mask, s32 dataSize, u8 eventKey, s32 group) {
    void *object;
    struct {
        f32 x;
        f32 y;
        f32 z;
    } packet;

    packet.x = originX;
    packet.y = originY;
    packet.z = originZ;
    object = quad_effect_create(params, NULL, updateCallback, expiredCallback, (s32)flips, maxLights,
                           mask, &packet, dataSize, (s32)eventKey, group);
    if (object == 0) {
        return 0;
    }
    if (quad_effect_set_triangle_vertices(object, 0, coordinates, originX, originY, originZ, width, height,
                      (s32)angle) == 0) {
        effect_destroy(object);
        return 0;
    }
    return object;
}

void *quad_effect_create_on_triangle(QuadEffectParams *params, u8 updateCallback, u8 expiredCallback,
                                     s32 coordinates, f32 x,
    f32 y, f32 z, f32 width, f32 height, u8 angle, u8 flips, s32 dataSize,
    u8 eventKey, s32 group) {
    void *quad;

    quad = quad_effect_create(params, NULL, updateCallback, expiredCallback, (s32)flips,
                            0, 0, 0, dataSize, (s32)eventKey, group);
    if (quad == 0) {
        return 0;
    }
    if (quad_effect_set_triangle_vertices(quad, 0, coordinates, x, y, z, width, height,
                      angle) == 0) {
        effect_destroy(quad);
        return 0;
    }
    return quad;
}
void *quad_effect_create_on_triangle_alt(QuadEffectParams *params, s32 arg1, u8 updateCallback, u8 expiredCallback,
                                         s32 coordinates,
                    f32 x, f32 y, f32 z, f32 width, f32 height,
                    u8 angle, u8 flips, s32 dataSize, u8 eventKey, s32 group) {
    void *result;

    result = quad_effect_create(params, NULL, updateCallback, expiredCallback, flips, 0, 0, 0, dataSize,
                           eventKey, group);
    if (result == 0) {
        return 0;
    }
    if (quad_effect_set_triangle_vertices(result, 0, coordinates, x, y, z, width, height,
                      angle) == 0) {
        effect_destroy(result);
        return 0;
    }
    return result;
}
void quad_effect_free_later(void *effect) {
    quad_effect_release_lights(effect);
    effect_free_later(effect);
}
void quad_effect_free(void *effect) {
    quad_effect_release_lights(effect);
    effect_free(effect);
}
void memory_set_tag(void *, s32);

void quad_effect_release_lights(QuadEffect *arg0) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if ((s32)arg0->lights.lights[i] != 0) {
            memory_set_tag((void *)(s32)arg0->lights.lights[i], 4);
        }
    }
    if ((s32)arg0->lights.ambient != 0) {
        memory_set_tag((void *)(s32)arg0->lights.ambient, 4);
    }
}

void quad_effect_call_free_later(QuadEffect *effect) {
    u8 callbackIndex;

    if (effect->flags & 0x1000) {
        callbackIndex = effect->callbackSet;
    } else {
        callbackIndex = 0;
    }
    gQuadEffectFreeLaterCallbacks[callbackIndex]();
}

void quad_effect_call_free(QuadEffect *effect) {
    u8 callbackIndex;

    if (effect->flags & 0x1000) {
        callbackIndex = effect->callbackSet;
    } else {
        callbackIndex = 0;
    }
    gQuadEffectFreeCallbacks[callbackIndex]();
}
void beam_effect_release_slots(u8 *arg0) {
    effect_release_slots(arg0 + 0x100, arg0);
}
void beam_effect_free_later(void *effect) {
    beam_effect_release_slots(effect);
    beam_effect_release_lights(effect);
    effect_free_later(effect);
}
void beam_effect_free(void *effect) {
    beam_effect_release_slots(effect);
    beam_effect_release_lights(effect);
    effect_free(effect);
}
void beam_effect_release_lights(BeamEffect *arg0) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if ((s32)arg0->lights.lights[i] != 0) {
            memory_set_tag((void *)(s32)arg0->lights.lights[i], 4);
        }
    }
    if ((s32)arg0->lights.ambient != 0) {
        memory_set_tag((void *)(s32)arg0->lights.ambient, 4);
    }
}

void beam_effect_call_free_later(BeamEffect *effect) {
    u8 callbackIndex;

    if (effect->flags & 0x400000) {
        callbackIndex = effect->callbackSet;
    } else {
        callbackIndex = 0;
    }
    gBeamEffectFreeLaterCallbacks[callbackIndex]();
}

void beam_effect_call_free(BeamEffect *effect) {
    u8 callbackIndex;

    if (effect->flags & 0x400000) {
        callbackIndex = effect->callbackSet;
    } else {
        callbackIndex = 0;
    }
    gBeamEffectFreeCallbacks[callbackIndex]();
}

struct QuadDrawState {
    u8 unk_0[0x10];
    s32 active;
    s32 state;
    s32 flags;
    s16 timer;
    u8 texture;
    u8 callbackSet;
    s32 frame;
    s32 frameSpeed;
    u8 alpha;
    u8 intensity;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 colorMode;
    u8 alphaMode;
    s32 renderMode;
    s32 transformMode;
    u8 viewMask;
    u8 unk_39[7];
    Vtx vertices[4];
    u8 unk_80[4];
    u8 lights[0x20];
    u8 lightPosition[1];
};

Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
s32 effect_draw_lights(s32, u8 *, u8, u8 *, u8, s16, f32 *, u8, s32);

Gfx *quad_effect_draw(Gfx *gdl, QuadDrawState *owner, s16 viewport) {
    // RULE-EXCEPTION: frame/interchangeable, the reference reserves a home at sp+0x7C that no instruction touches (changed sits at 0x7B); without this local changed lands at 0x7F (score 129); naming the transformMode or colorMode ternary as mode both score 0
    s32 mode;
    u8 changed;
    u8 renderMode;
    u8 combineMode;
    s16 savedFlags;
    s32 geometry;
    s16 red, green, blue, alpha;
    s16 red2, green2, blue2, alpha2;
    u8 texture;

    if (owner->active & 1) {
        if ((owner->flags & 0x2000) && !(owner->viewMask & (1 << viewport))) {
            return gdl;
        }
        changed = 1;
        // RULE-EXCEPTION: value-neutral mask, & 0xFF keeps renderMode's packed-word load in t7 ahead of the >>16 extract (reference lw $t7, 0x30($s0) at 0x1513CC58; no andi emitted); plain 655, & 0xFFFF also 0
        renderMode = owner->renderMode & 0xFF;
        combineMode = (owner->renderMode & 0xFFFF0000) >> 16;
        savedFlags = owner->flags & 0x30;
        mode = (owner->flags & 0x4000) ? owner->transformMode : 0;
        gdl = (Gfx *)effect_draw_lights((s32)gdl, owner->lights, 0, 0, 0,
                                  viewport, owner->lightPosition, 2, mode);
        effect_get_prim_color(&red, &green, &blue, &alpha, owner->red, owner->green,
                     owner->blue, owner->colorAlpha, 255, 255, 255,
                     owner->alpha, owner->intensity, (owner->flags & 0x100) ? owner->colorMode : 3);
        effect_get_env_color(&red2, &green2, &blue2, &alpha2, owner->red, owner->green,
                     owner->blue, owner->colorAlpha, 255, 255, 255,
                     owner->alpha, owner->intensity, (owner->flags & 0x200) ? owner->alphaMode : 4);
        geometry = 0;
        if (savedFlags & 0x10) {
            geometry = 0x200;
        }
        if (savedFlags & 0x20) {
            geometry |= 0x400;
        }
        gdl = render_set_geometry_mode(gdl, ((owner->flags & 0x400) ? 0x20000 : 0) | geometry | 1, 0x600);
        texture = owner->texture;
        if (texture != 255) {
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[texture],
                                     owner->frame, 2, 0, 0, texture, 0, 0,
                                     &changed, (owner->flags & 0x20000) ? 0x3E : 3);
        }
        gdl = render_set_env_color(gdl, red2, green2, blue2, alpha2, &changed);
        gdl = render_set_prim_color(gdl, 0, 0, red, green, blue, alpha, &changed);
        gdl = render_set_combine_mode(gdl, combineMode, &changed);
        gdl = render_set_other_mode(gdl, ((owner->texture == 255) ? 0 : gTextureLutMode) | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20,
                           gRenderModes[renderMode][0] | gRenderModes[renderMode][1], &changed);
        gSPVertex(gdl++, owner->vertices, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 0, 2, 3, 0);
    }
    return gdl;
}

void quad_effect_call_event(s32 effect, s32 payload, u8 eventId) {
    gQuadEffectEventCallbacks(effect, payload, eventId);
}
void quad_effect_ignore_event(s32 quad, s32 event, s32 kind) {
}

void beam_effect_update(BeamEffect *effect) {
    s32 flags;
    s8 expired;
    s32 speed, boundary;
    u8 width;
    u8 callback;

    if (effect->active & 1) {
        expired = 0;
        if (effect->flags & 1) {
            effect->timer -= gFrameTicks;
            if (effect->timer < 0) expired = 1;
        }
        callback = effect->updateCallback;
        if (callback != 0) {
            if (gBeamEffectUpdateCallbacks[callback](effect) == 0) expired = 1;
        }
        callback = effect->updateCallback2;
        if (callback != 0) {
            if (gBeamEffectUpdateCallbacks2[callback](effect) == 0) expired = 1;
        }
        if ((effect->flags & 0x08000000) && expired == 0) {
            if (effect->timer < effect->fadeTime) {
                if (effect->timer * effect->fadeRate < effect->alpha) {
                    effect->alpha = effect->timer * effect->fadeRate;
                }
            }
        }
        if ((effect->flags & 0x10000000) && expired == 0) {
            if (effect->timer < effect->fadeTime) {
                if (effect->timer * effect->fadeRate < effect->alpha) {
                    effect->colorAlpha = effect->timer * effect->fadeRate;
                }
            }
        }
        if (expired == 0) {
            speed = effect->frameSpeed;
            if (speed != 0) {
                width = gTextureSources[effect->texture].frames;
                boundary = (width << 16) - 1;
                effect->frame += speed * gFrameTicks;
                if (boundary < effect->frame) {
                    if (effect->flags & 0x800) expired = 1;
                    else if (effect->flags & 0x400) {
                        effect->frame = boundary - effect->frame % boundary;
                        effect->frameSpeed = -speed;
                    } else {
                        do {
                            effect->frame -= boundary;
                        } while (boundary < effect->frame);
                    }
                } else if (effect->frame < 0) {
                    if (effect->flags & 0x1000) expired = 1;
                    else if (effect->flags & 0x400) {
                        effect->frame = -effect->frame % boundary;
                        effect->frameSpeed = -speed;
                    } else {
                        do {
                            effect->frame += boundary;
                        } while (effect->frame < 0);
                    }
                }
            }
        }
        if (expired != 0) {
            callback = effect->expiredCallback;
            if (callback != 0) {
                if (gBeamEffectExpiredCallbacks[callback](effect) != 0) expired = 0;
            }
        }
        if (expired != 0) effect_destroy(effect);
    }
}
typedef struct BeamDrawState {
    EffectLink link;
    u8 unk_C[4];
    s32 active;
    s32 state;
    BeamEffectParams descriptor;
    u8 updateCallback;
    u8 updateCallback2;
    u8 expiredCallback;
    u8 vertexCallback;
    u8 unk_74;
    u8 unk_75[3];
    f32 groundHeight;
    u8 unk_7C[0x14];
    s32 groundObject;
    u8 groundFlags;
    u8 groundActive;
    u8 unk_96[2];
    s32 groundPlacedObject;
    EffectLights attachment;
    u8 unk_BC[4];
    u8 templateVertices[0x40];
    s32 buffers[4];
} BeamDrawState;

void bzero(void *, s32);

void *beam_effect_create_with_colors(BeamEffectParams *params, void *colors, u8 updateCallback, u8 updateCallback2,
                                     u8 expiredCallback,
    u8 vertexCallback, u8 flips, s32 maxLights, s32 mask, s32 dataSize, u8 eventKey, s32 group) {
    BeamDrawState *effect;
    u8 *cursor;
    s32 index;
    s32 kind;
    s32 flags;
    s32 count;
    void *allocation;

    flags = params->flags;
    if (flags & 0x800000) {
        kind = 0x56;
    } else if (flags & 0x02000000) {
        kind = 0x49;
    } else {
        kind = 0x1C;
    }
    if (flags & 0x80000000) {
        count = 2;
    } else {
        count = 1;
    }
    allocation = effect_create(kind, group, dataSize + 0x110, 1, eventKey, count);
    effect = allocation;
    if (effect == 0) {
        return 0;
    }
    memcpy(&effect->descriptor, params, 0x58);
    effect->updateCallback = updateCallback;
    effect->updateCallback2 = updateCallback2;
    effect->expiredCallback = expiredCallback;
    effect->vertexCallback = vertexCallback;
    effect->unk_74 = 0;
    bzero(effect->buffers, 0x10);
    cursor = effect->templateVertices;
    quad_set_texture_coordinates(cursor, effect->descriptor.texture, flips);
    quad_set_vertex_colors((Vtx_t *)cursor, colors);
    effect->active = 1;
    effect->state = 0;
    effect->groundHeight = -10000.0f;
    effect->groundPlacedObject = 0;
    effect->groundActive = 0;
    effect->groundFlags = 0;
    effect->groundObject = 0;
    effect->attachment.maxLights = maxLights;
    effect->attachment.mask = mask;
    effect->attachment.count = 0;
    for (index = 0; index < 4; index++) {
        effect->attachment.lights[index] = 0;
    }
    effect->attachment.ambient = 0;
    if (maxLights != 0) {
        for (index = 0; index <= gViewLastIndex; index++) {
            effect->attachment.lights[index] = light_alloc_array(maxLights);
        }
        effect->attachment.ambient = light_alloc_ambient();
    }
    return effect;
}

void *beam_effect_create_with_vertex_colors(BeamEffectParams *params, void *colors, u8 updateCallback,
                                            u8 updateCallback2, u8 expiredCallback, u8 vertexCallback, u8 flips,
                                            s32 dataSize, u8 eventKey, s32 group) {
    return beam_effect_create_with_colors(params, colors, updateCallback, updateCallback2, expiredCallback,
                                          vertexCallback, flips, 0, 0, dataSize, eventKey, group);
}

void *beam_effect_create(BeamEffectParams *params, u8 updateCallback, u8 updateCallback2, u8 expiredCallback,
                         u8 vertexCallback, u8 flips, s32 dataSize, u8 eventKey, s32 group) {
    return beam_effect_create_with_colors(params, &gBeamDefaultColors, updateCallback, updateCallback2,
                                          expiredCallback, vertexCallback, flips,
                  0, 0, dataSize, eventKey, group);
}
s32 beam_effect_set_ground_axes(void *, s16, f32, f32, s32, s32, s32);

void *beam_effect_create_on_ground_with_lights(BeamEffectParams *params, s32 colors, u8 updateCallback,
    u8 updateCallback2, u8 expiredCallback,
                    u8 flips, s16 angle, f32 width, f32 height, s32 vertices,
                    s32 coordinates, s32 maxLights, s32 mask, u8 useSlopes, s32 dataSize,
                    u8 eventKey, s32 group) {
    BeamEffect *result;
    BeamEffect *beam;

    if (colors == 0) {
        colors = (s32)&gBeamDefaultColors;
    }
    beam = beam_effect_create_with_colors(params, (void *)colors, updateCallback, updateCallback2, expiredCallback,
                                          0xC, flips,
                            maxLights, mask, dataSize + 0x18, eventKey, group);
    result = beam;
    if ((beam != 0) &&
        (beam_effect_set_ground_axes((u8 *)(beam + 1), angle, width, height,
                       vertices, coordinates, useSlopes) == 0)) {
        effect_destroy((void *)result);
        return 0;
    }
    return (void *)result;
}
void *beam_effect_create_on_ground(BeamEffectParams *params, s32 colors, u8 updateCallback, u8 updateCallback2,
                                   u8 expiredCallback, u8 flips, s16 angle, f32 width, f32 height, s32 vertices,
                                   s32 coordinates, u8 useSlopes, s32 dataSize, u8 eventKey, s32 group) {
    return beam_effect_create_on_ground_with_lights(params, colors, updateCallback, updateCallback2,
        (s32)expiredCallback, (s32)flips, (s32)angle,
                         width, height, vertices, coordinates, 0, 0, (s32)useSlopes, dataSize, (s32)eventKey, group);
}
s32 collision_triangle_slopes(s16 **arg0, s16 (*arg1)[3], f32 *arg2, f32 *arg3);
s32 triangle_get_normal(void *arg0, void *arg1, void *arg2, void *arg3);
s32 vector_normalize(Vec3f *arg0, Vec3f *arg1, f32 *arg2, f32 *arg3);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 beam_effect_set_ground_axes(void *axes, s16 angle, f32 width, f32 height, s32 vertices, s32 coordinates,
                                s32 useSlopes) {
    if ((u8)useSlopes != 0) {
        f32 slopeX;
        f32 slopeZ;
        f32 cosA;
        f32 sinA;
        f32 x2;
        f32 x1;
        f32 z1;
        f32 z2;
        f32 dyz1;
        f32 dyz2;
        // RULE-EXCEPTION: frame, the reference reserves a home at 0x94 that no instruction touches; without this local the frame is 0xb8 not 0xc0 (score 469)
        f32 dyx1;
        // RULE-EXCEPTION: frame, the reference reserves a home at 0x90 that no instruction touches; without this local the frame is 0xb8 not 0xc0 (score 469)
        f32 dyx2;
        f32 yx;
        f32 sx;
        f32 yz;
        f32 sz;

        cosA = effect_cos_byte(angle - 0x40);
        sinA = effect_cos_byte(angle);
        x2 = width * sinA;
        z1 = height * sinA;
        x1 = height * cosA;
        z2 = -(width * cosA);
        if (collision_triangle_slopes((s16 **)vertices, (s16 (*)[3])coordinates, &slopeX, &slopeZ) == 0) {
            return 0;
        }
        dyz1 = z1 * slopeZ;
        // RULE-EXCEPTION: compiler-deleted, the reference takes abs.s/sqrt.s of z1 at 0x1513D788/0x1513D7AC before the x1 test and reuses them in the z1 branch; without this dead store the score is 7371
        sz = fabsf(z1) / sqrtf(z1 * z1 + dyz1 * dyz1);
        if (x1 != 0) {
            dyx1 = x1 * slopeX;
            yx = dyx1;
            sx = fabsf(x1) / sqrtf(x1 * x1 + dyx1 * dyx1);
        } else {
            yx = 0.0f;
            sx = 0.0f;
        }
        if (z1 != 0) {
            yz = dyz1;
            sz = fabsf(z1) / sqrtf(z1 * z1 + dyz1 * dyz1);
        } else {
            yz = 0.0f;
            sz = 0.0f;
        }
        ((f32 *)axes)[0] = sx * x1;
        ((f32 *)axes)[1] = sx * yx + sz * yz + 0.5f;
        ((f32 *)axes)[2] = sz * z1;
        dyz2 = z2 * slopeZ;
        // RULE-EXCEPTION: compiler-deleted, the reference takes abs.s/sqrt.s of z2 at 0x1513D89C/0x1513D8BC before the x2 test and reuses them in the z2 branch; without this dead store the score is 4779
        sz = fabsf(z2) / sqrtf(z2 * z2 + dyz2 * dyz2);
        if (x2 != 0) {
            dyx2 = x2 * slopeX;
            yx = dyx2;
            sx = fabsf(x2) / sqrtf(x2 * x2 + dyx2 * dyx2);
        } else {
            yx = 0.0f;
            sx = 0.0f;
        }
        if (z2 != 0) {
            yz = dyz2;
            sz = fabsf(z2) / sqrtf(z2 * z2 + dyz2 * dyz2);
        } else {
            yz = 0.0f;
            sz = 0.0f;
        }
        ((f32 *)axes)[3] = sx * x2;
        ((f32 *)axes)[4] = sx * yx + sz * yz + 0.5f;
        ((f32 *)axes)[5] = sz * z2;
    } else {
        f32 cosB;
        f32 sinB;
        Vec3f u;
        Vec3f v;
        Vec3f w;
        f32 length;
        f32 inverse;

        cosB = effect_cos_byte(angle - 0x40);
        sinB = effect_cos_byte(angle);
        if (triangle_get_normal((void *)coordinates, &u, &v, &w) == 0) {
            return 0;
        }
        if (vector_normalize(&u, &u, &length, &inverse) == 0) {
            return 0;
        }
        if (vector_normalize(&v, &v, &length, &inverse) == 0) {
            return 0;
        }
        {
            f32 p;
            f32 q;
            f32 r;
            f32 s;

            p = width * sinB;
            q = width * cosB;
            ((f32 *)axes)[0] = p * u.x + q * v.x;
            ((f32 *)axes)[1] = p * u.y + q * v.y;
            ((f32 *)axes)[2] = p * u.z + q * v.z;
            r = -height * cosB;
            s = height * sinB;
            ((f32 *)axes)[3] = r * u.x + s * v.x;
            ((f32 *)axes)[4] = r * u.y + s * v.y;
            ((f32 *)axes)[5] = r * u.z + s * v.z;
        }
        return 1;
    }
    return 1;
}

Gfx *beam_effect_draw(Gfx *gdl, BeamDrawState *owner, s16 viewport) {
    s32 groundMaterial;
    u8 changed;
    s16 red;
    s16 green;
    s16 blue;
    s16 alpha;
    s16 red2;
    s16 green2;
    s16 blue2;
    s16 alpha2;
    u8 renderMode;
    u8 combineMode;
    s16 savedFlags;
    s32 geometry;
    Vtx *vertices;
    s32 cycleFlags;

    if (owner->active & 1) {
        changed = 1;
        if ((owner->descriptor.flags & 8) && !(owner->descriptor.viewMask & (1 << viewport))) {
            if (owner->buffers[viewport] != 0) {
                memory_set_tag((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        renderMode = owner->descriptor.modes & 0xFF;
        combineMode = (owner->descriptor.modes & 0xFF00) >> 8;
        savedFlags = owner->descriptor.flags & 0xC000;
        if ((owner->descriptor.flags & 0x01000000) && owner->descriptor.visibility != NULL &&
            !(owner->descriptor.visibility[1] & (1 << viewport))) {
            if (owner->buffers[viewport] != 0) {
                memory_set_tag((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        vertices = gBeamEffectVertexCallbacks[owner->vertexCallback](owner, viewport);
        if (vertices == NULL) {
            if (owner->buffers[viewport] != 0) {
                memory_set_tag((void *)owner->buffers[viewport], 2);
                owner->buffers[viewport] = 0;
            }
            return gdl;
        }
        groundMaterial = (owner->descriptor.flags & 0x04000000) ? owner->descriptor.groundMaterial : 0;
        gdl = (Gfx *)effect_draw_lights((s32)gdl, (u8 *)&owner->attachment, 0, 0, 0, viewport,
                                   &owner->descriptor.position.x, 2,
                                   groundMaterial);
        effect_get_prim_color(&red, &green, &blue, &alpha, owner->descriptor.red, owner->descriptor.green,
                      owner->descriptor.blue, owner->descriptor.colorAlpha, 255, 255, 255,
                      owner->descriptor.alpha, owner->descriptor.intensity,
                      (owner->descriptor.flags & 0x40000) ? owner->descriptor.unk_46 : 4);
        effect_get_env_color(&red2, &green2, &blue2, &alpha2, owner->descriptor.red, owner->descriptor.green,
                      owner->descriptor.blue, owner->descriptor.colorAlpha, 255, 255, 255,
                      owner->descriptor.alpha, owner->descriptor.intensity,
                      (owner->descriptor.flags & 0x80000) ? owner->descriptor.unk_47 : 5);
        geometry = 0;
        if (savedFlags & 0x4000) {
            geometry = 0x200;
        }
        if (savedFlags & 0x8000) {
            geometry |= 0x400;
        }
        if (owner->descriptor.flags & 0x100000) {
            geometry |= 0x20000;
        }
        gdl = render_set_geometry_mode(gdl, geometry | 1, 0x600);
        if (owner->descriptor.texture != 255) {
            s32 wrap = (owner->descriptor.flags & 0x200000) ? 0 : 2;

            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[owner->descriptor.texture],
                                       owner->descriptor.frame, wrap, 0, 0, owner->descriptor.texture, 0, 0,
                                       &changed, (owner->descriptor.flags & 0x40000000) ? 0x3E : 3);
        }
        gdl = render_set_env_color(gdl, red2, green2, blue2, alpha2, &changed);
        gdl = render_set_prim_color(gdl, 0xF2, 0, red, green, blue, alpha, &changed);
        gdl = render_set_combine_mode(gdl, combineMode, &changed);
        cycleFlags = (owner->descriptor.flags & 0x20000000) ? 0x100000 : 0;
        gdl = render_set_other_mode(gdl, cycleFlags | 0x80000 | ((owner->descriptor.texture == 255) ? 0 : gTextureLutMode) | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[renderMode][0] | gRenderModes[renderMode][1], &changed);
        gSPVertex(gdl++, vertices, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 0, 2, 3, 0);
    }
    return gdl;
}

void beam_effect_call_event(BeamEffect *beam, s32 event, u8 kind) {
    s32 index;

    if (!(beam->flags & 0x400000)) {
        index = 0;
        goto dispatch;
    }
    switch (beam->callbackSet) {
    case 12:
        index = 10;
        break;
    case 11:
        index = 9;
        break;
    case 0:
    case 2:
        index = 0;
        break;
    case 1:
        index = 1;
        break;
    case 5:
        index = 2;
        break;
    case 6:
        index = 3;
        break;
    case 3:
        index = 4;
        break;
    case 7:
        index = 5;
        break;
    case 8:
        index = 6;
        break;
    case 9:
        index = 7;
        break;
    case 4:
        index = 8;
        break;
    default:
        goto unknown_type;
    }
    goto dispatch;
unknown_type:
    index = 0;
dispatch:
    gBeamEffectEventCallbacks[index](beam, event, kind);
}
void beam_effect_ignore_event(s32 beam, s32 event, s32 kind) {
}

void beam_effect_follow_owner_event(BeamEffect *effect, EffectEvent *payload, u8 eventId) {
    EffectOwner *state;

    state = (EffectOwner *)(effect + 1);
    if (eventId == 0x1A) {
        if ((payload->subject.address == *(s32 *)state) ||
            (state->actorKey == payload->unk_04.key)) {
            effect_destroy(effect);
        }
        return;
    }
    if (eventId != 0x2D) {
        return;
    }
    if (payload->subject.address == *(s32 *)state) {
        *(s32 *)state = payload->unk_04.address;
        state->actorKey = payload->unk_09;
    } else if (payload->unk_04.address == *(s32 *)state) {
        *(s32 *)state = payload->subject.address;
        state->actorKey = payload->unk_08;
    }
}
void func_1513E134(void) {
}
/* Call context: effect_cos_byte: unique active project prototype */

void quad_effect_set_flat_vertices(QuadDrawState *quad, f32 x, f32 y, f32 z, f32 width, f32 depth, u8 angle) {
    f32 sine, cosine, wc, dc, ws, ds;
    Vtx *v;

    cosine = effect_cos_byte(angle - 0x40);
    sine = effect_cos_byte(angle);
    v = quad->vertices;
    wc = width * cosine;
    dc = depth * cosine;
    ws = width * sine;
    ds = depth * sine;
    v[0].v.ob[0] = x + ws - dc;
    v[0].v.ob[1] = y;
    v[0].v.ob[2] = z + ds + wc;
    v[1].v.ob[0] = x - ws - dc;
    v[1].v.ob[1] = y;
    v[1].v.ob[2] = z + ds - wc;
    v[2].v.ob[0] = x - ws + dc;
    v[2].v.ob[1] = y;
    v[2].v.ob[2] = z - ds - wc;
    v[3].v.ob[0] = x + ws + dc;
    v[3].v.ob[1] = y;
    v[3].v.ob[2] = z - ds + wc;
}
void func_1513E2A4(void) {

}
s32 quad_effect_set_triangle_vertices(QuadDrawState *owner, s32 vertices, s32 coordinates, f32 x, f32 y, f32 z,
                                      f32 width, f32 height, u8 angle) {
    Vtx *vtx;
    f32 cosA;
    f32 sinA;
    f32 ax;
    f32 ay;
    f32 az;
    f32 bx;
    f32 by;
    f32 bz;
    Vec3f u;
    Vec3f v;
    f32 ws;
    f32 dc;
    f32 ds;
    f32 wc;
    f32 slopeX;
    f32 slopeZ;
    s16 i;
    f32 corners[4][2];

    vtx = owner->vertices;
    cosA = effect_cos_byte(angle - 0x40);
    sinA = effect_cos_byte(angle);
    if (coordinates != 0) {
        if (triangle_get_normal((void *)coordinates, &u, &v, NULL) == 0) {
            return 0;
        }
        vector_normalize(&u, &u, NULL, NULL);
        vector_normalize(&v, &v, NULL, NULL);
        {
            f32 p;
            f32 q;
            f32 r;
            f32 s;

            p = width * sinA;
            q = width * cosA;
            ax = p * u.x + q * v.x;
            ay = p * u.y + q * v.y;
            az = p * u.z + q * v.z;
            r = -height * cosA;
            s = height * sinA;
            bx = r * u.x + s * v.x;
            by = r * u.y + s * v.y;
            bz = r * u.z + s * v.z;
        }
        vtx[0].v.ob[0] = x - ax + bx;
        vtx[0].v.ob[1] = y - ay + by;
        vtx[0].v.ob[2] = z - az + bz;
        vtx[1].v.ob[0] = x + ax + bx;
        vtx[1].v.ob[1] = y + ay + by;
        vtx[1].v.ob[2] = z + az + bz;
        vtx[2].v.ob[0] = x + ax - bx;
        vtx[2].v.ob[1] = y + ay - by;
        vtx[2].v.ob[2] = z + az - bz;
        vtx[3].v.ob[0] = x - ax - bx;
        vtx[3].v.ob[1] = y - ay - by;
        vtx[3].v.ob[2] = z - az - bz;
        return 1;
    } else {
        if (collision_triangle_slopes((s16 **)vertices, (s16 (*)[3])coordinates, &slopeX, &slopeZ) == 0) {
            return 0;
        }
        ws = width * sinA;
        dc = height * cosA;
        ds = height * sinA;
        wc = width * cosA;
        corners[0][0] = ws - dc;
        corners[0][1] = ds + wc;
        corners[1][0] = -ws - dc;
        corners[1][1] = ds - wc;
        corners[2][0] = -ws + dc;
        corners[2][1] = -ds - wc;
        corners[3][0] = ws + dc;
        corners[3][1] = -ds + wc;
        for (i = 0; i < 4; i++) {
            f32 dx;
            f32 dz;
            f32 sx;
            f32 sz;

            // RULE-EXCEPTION: compiler-deleted, the reference takes z * slopeZ, z * z and abs.s of z at 0x1513E5D4-0x1513E5EC before the x test and reuses them in the z branch; without these two dead stores the score is 4543
            dz = corners[i][1] * slopeZ;
            sz = fabsf(corners[i][1]) / sqrtf(corners[i][1] * corners[i][1] + dz * dz);
            if (corners[i][0] != 0) {
                dx = corners[i][0] * slopeX;
                sx = fabsf(corners[i][0]) / sqrtf(corners[i][0] * corners[i][0] + dx * dx);
            } else {
                dx = 0.0f;
                sx = 0.0f;
            }
            if (corners[i][1] != 0) {
                dz = corners[i][1] * slopeZ;
                sz = fabsf(corners[i][1]) / sqrtf(corners[i][1] * corners[i][1] + dz * dz);
            } else {
                dz = 0.0f;
                sz = 0.0f;
            }
            vtx->v.ob[0] = corners[i][0] * sx + x;
            vtx->v.ob[1] = sx * dx + y + sz * dz + 0.5f;
            vtx->v.ob[2] = corners[i][1] * sz + z;
            vtx++;
        }
        return 1;
    }
}

typedef struct BeamMotion {
    u8 unk_0[8];
    f32 vx, vy, vz;
    f32 vrx, vry, vrz;
    f32 vsx, vsy, vsz;
    f32 ay;
} BeamMotion;

typedef struct ScaledBeam {
    u8 unk_0[0x2C];
    f32 width, height;
    f32 x, y, z;
    f32 rx, ry, rz;
    f32 sx, sy, sz;
    s32 flags;
    u8 unk_5C;
    u8 unk_5D;
    u8 unk_5E[0x62];
    u8 templateData[0x40];
    u8 *buffers[1];
    u8 unk_104[0xC];
    BeamMotion motion;
} ScaledBeam;

s32 beam_effect_update_motion(ScaledBeam *owner) {
    BeamMotion *motion = &owner->motion;

    if (owner->flags & 0x20) {
        motion->vy += motion->ay * gFrameTimeStep;
    }
    if (owner->flags & 0x40) {
        owner->x += motion->vx * gFrameTimeStep;
        owner->y += motion->vy * gFrameTimeStep;
        owner->z += motion->vz * gFrameTimeStep;
    }
    if (owner->flags & 0x80) {
        owner->rx += motion->vrx * gFrameTimeStep;
        owner->ry += motion->vry * gFrameTimeStep;
        owner->rz += motion->vrz * gFrameTimeStep;
    }
    if (owner->flags & 0x100) {
        owner->sx += motion->vsx * gFrameTimeStep;
        owner->sy += motion->vsy * gFrameTimeStep;
        owner->sz += motion->vsz * gFrameTimeStep;
    }
    owner->unk_5D = 0xFF;
    return 1;
}

typedef struct ScaledBeamVertex {
    s16 x, y, z, flag;
    u8 other[8];
} ScaledBeamVertex;

void double_buffer_get(void *, s16, s32, void **, u8 *);
void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void *beam_effect_build_scaled_quad_vertices(ScaledBeam *owner, s16 viewport) {
    f32 matrix[4][4];
    s16 index;
    ScaledBeamVertex *vertices;
    void *result;
    f32 coords[4][3];

    {
        u8 fresh;

        double_buffer_get(owner->buffers, viewport, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                memcpy(owner->buffers[viewport], owner->templateData, 0x40);
                memcpy(owner->buffers[viewport] + 0x40, owner->templateData, 0x40);
            }
        } else {
            return 0;
        }
    }
    coords[0][0] = owner->width;
    coords[0][1] = owner->height;
    coords[1][0] = -owner->width;
    coords[1][1] = owner->height;
    coords[2][0] = -owner->width;
    coords[2][1] = -owner->height;
    coords[3][0] = owner->width;
    coords[3][1] = -owner->height;
    matrix_rotate(matrix, owner->rx, owner->ry, owner->rz);
    matrix[3][0] = owner->x;
    matrix[3][1] = owner->y;
    matrix[3][2] = owner->z;
    matrix[0][0] *= owner->sx;
    matrix[0][1] *= owner->sx;
    matrix[0][2] *= owner->sx;
    matrix[1][0] *= owner->sy;
    matrix[1][1] *= owner->sy;
    matrix[1][2] *= owner->sy;
    matrix[2][0] *= owner->sz;
    matrix[2][1] *= owner->sz;
    matrix[2][2] *= owner->sz;
    for (index = 0; index < 4; index++) {
        f32 *point = coords[index];
        matrix_transform_point(matrix, point[0], point[1], 0.0f, &point[0], &point[1], &point[2]);
        vertices->x = (s32)point[0];
        vertices->y = (s32)point[1];
        vertices->z = (s32)point[2];
        vertices->flag = 0;
        vertices++;
    }
    return result;
}

void *beam_effect_build_billboard_vertices(void *beam, s32 shiftCorners, s16 viewport) {
    ScaledBeamVertex *vertices;
    ScaledBeamVertex *result;
    s16 coords[4][3];
    f32 heightDelta, heightScale, directionZ, directionX;
    u8 fresh;

    double_buffer_get(((BeamEffect *)beam)->vertexBuffers, viewport, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy((u8 *)((BeamEffect *)beam)->vertexBuffers[viewport], ((BeamEffect *)beam)->templateVertices, 0x40);
            memcpy((Vtx *)((BeamEffect *)beam)->vertexBuffers[viewport] + 4, ((BeamEffect *)beam)->templateVertices,
                   0x40);
        }
    } else {
        return 0;
    }
    directionZ = gViewYawSin[viewport] * ((ScaledBeam *)beam)->width;
    directionX = gViewYawCos[viewport] * ((ScaledBeam *)beam)->width;
    heightScale = ((ScaledBeam *)beam)->sy * ((ScaledBeam *)beam)->height;
    heightDelta = ((ScaledBeam *)beam)->height - heightScale;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    coords[3][0] = coords[0][0] = (s16)(s32)(((ScaledBeam *)beam)->x + directionX);
    coords[1][1] = coords[0][1] = (s16)(s32)(((ScaledBeam *)beam)->y - heightScale);
    coords[3][2] = coords[0][2] = (s16)(s32)(((ScaledBeam *)beam)->z - directionZ);
    coords[2][0] = coords[1][0] = (s16)(s32)(((ScaledBeam *)beam)->x - directionX);
    coords[3][1] = coords[2][1] = (s16)(s32)(((ScaledBeam *)beam)->y + heightDelta);
    coords[2][2] = coords[1][2] = (s16)(s32)(((ScaledBeam *)beam)->z + directionZ);
    if (*(u8 *)((u8 *)&shiftCorners + 3) != 0) {
        vertices[0].x = coords[1][0];
        vertices[0].y = coords[1][1];
        vertices[0].z = coords[1][2];
        vertices[1].x = coords[2][0];
        vertices[1].y = coords[2][1];
        vertices[1].z = coords[2][2];
        vertices[2].x = coords[3][0];
        vertices[2].y = coords[3][1];
        vertices[2].z = coords[3][2];
        vertices[3].x = coords[0][0];
        vertices[3].y = coords[0][1];
        vertices[3].z = coords[0][2];
    } else {
        vertices[0].x = coords[0][0];
        vertices[0].y = coords[0][1];
        vertices[0].z = coords[0][2];
        vertices[1].x = coords[1][0];
        vertices[1].y = coords[1][1];
        vertices[1].z = coords[1][2];
        vertices[2].x = coords[2][0];
        vertices[2].y = coords[2][1];
        vertices[2].z = coords[2][2];
        vertices[3].x = coords[3][0];
        vertices[3].y = coords[3][1];
        vertices[3].z = coords[3][2];
    }
    return result;
}
void *beam_effect_build_billboard_vertices(void *arg0, s32 arg1, s16 arg2);

void beam_effect_build_billboard_default(void *beam, s16 viewport) {
    beam_effect_build_billboard_vertices(beam, 0, viewport);
}
void *beam_effect_build_billboard_shifted(void *beam, s16 viewport) {
    return beam_effect_build_billboard_vertices(beam, 1, viewport);
}
void *beam_effect_build_rotated_quad_vertices(ScaledBeam *owner, s16 viewport) {
    ScaledBeamVertex *vertices;
    void *result;
    f32 matrix[4][4];
    f32 corners[4][2];
    f32 points[4][3];
    u8 fresh;

    double_buffer_get(owner->buffers, viewport, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(owner->buffers[viewport], owner->templateData, 0x40);
            memcpy(owner->buffers[viewport] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return 0;
    }
    matrix_rotate(matrix, owner->rx, owner->ry, owner->rz);
    matrix[3][0] = owner->x;
    matrix[3][1] = owner->y;
    matrix[3][2] = owner->z;
    corners[0][0] = owner->width;
    corners[0][1] = owner->height;
    corners[1][0] = -owner->width;
    corners[1][1] = owner->height;
    corners[2][0] = -owner->width;
    corners[2][1] = -owner->height;
    corners[3][0] = owner->width;
    corners[3][1] = -owner->height;
    matrix_transform_point(matrix, corners[0][0], corners[0][1], 0.0f, &points[0][0], &points[0][1], &points[0][2]);
    matrix_transform_point(matrix, corners[1][0], corners[1][1], 0.0f, &points[1][0], &points[1][1], &points[1][2]);
    matrix_transform_point(matrix, corners[2][0], corners[2][1], 0.0f, &points[2][0], &points[2][1], &points[2][2]);
    matrix_transform_point(matrix, corners[3][0], corners[3][1], 0.0f, &points[3][0], &points[3][1], &points[3][2]);
    vertices->x = (s32)points[0][0];
    vertices->y = (s32)points[0][1];
    vertices->z = (s32)points[0][2];
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)points[1][0];
    vertices->y = (s32)points[1][1];
    vertices->z = (s32)points[1][2];
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)points[2][0];
    vertices->y = (s32)points[2][1];
    vertices->z = (s32)points[2][2];
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)points[3][0];
    vertices->y = (s32)points[3][1];
    vertices->z = (s32)points[3][2];
    vertices->flag = 0;
    return result;
}
f32 cosf(f32);
f32 sinf(f32);

void *beam_effect_build_tilted_billboard(ScaledBeam *owner, s16 viewport) {
    ScaledBeamVertex *vertices;
    void *result;
    f32 directionZ, directionX;
    f32 lower, upper;
    f32 sine, cosine;
    f32 widthCosine, widthSine;
    f32 lowerSine;
    f32 lowerCosine;
    f32 upperSine;
    f32 upperCosine;
    f32 temp;
    f32 sign;
    f32 angle;
    u8 fresh;

    double_buffer_get(owner->buffers, viewport, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(owner->buffers[viewport], owner->templateData, 0x40);
            memcpy(owner->buffers[viewport] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return NULL;
    }
    directionZ = gViewYawSin[viewport];
    directionX = gViewYawCos[viewport];
    lower = -(owner->sy * owner->height);
    upper = owner->height + lower;
    // RULE-EXCEPTION: interchangeable, temp holds the distance and later each corner offset; the reference has one f32 home fewer than separate distance/offset locals (natural 65, all homes shifted 4); folding the distance into cosine, lowerSine, upperSine or upperCosine also scores 0
    temp = ((owner->rx - owner->x) * directionX - directionZ * (owner->rz - owner->z)) * gFrameTimeStepInverse;
    sign = -1.0f;
    if (temp < 0.0f) {
        sign = 1.0f;
        temp = -temp;
    }
    angle = sqrtf(temp) * owner->sx;
    if (1.5707964f < angle) {
        angle = 1.5707964f;
    }
    angle *= sign;
    sine = sinf(angle);
    cosine = cosf(angle);
    widthCosine = owner->width * cosine;
    widthSine = owner->width * sine;
    upperSine = upper * sine;
    upperCosine = upper * cosine;
    lowerSine = lower * sine;
    lowerCosine = lower * cosine;
    temp = widthCosine - lowerSine;
    vertices[0].x = (s32)(owner->x + temp * directionX);
    vertices[0].y = (s32)(owner->y + lowerCosine + widthSine);
    vertices[0].z = (s32)(owner->z - temp * directionZ);
    vertices[0].flag = 0;
    temp = -(widthCosine + lowerSine);
    vertices[1].x = (s32)(owner->x + temp * directionX);
    vertices[1].y = (s32)(owner->y + lowerCosine - widthSine);
    vertices[1].z = (s32)(owner->z - temp * directionZ);
    vertices[1].flag = 0;
    temp = -(widthCosine + upperSine);
    vertices[2].x = (s32)(owner->x + temp * directionX);
    vertices[2].y = (s32)(owner->y + upperCosine - widthSine);
    vertices[2].z = (s32)(owner->z - temp * directionZ);
    vertices[2].flag = 0;
    temp = widthCosine - upperSine;
    vertices[3].x = (s32)(owner->x + temp * directionX);
    vertices[3].y = (s32)(owner->y + upperCosine + widthSine);
    vertices[3].z = (s32)(owner->z - temp * directionZ);
    vertices[3].flag = 0;
    return result;
}

s32 beam_effect_build_axis_vertices(s32, s32, s32, s16);

void beam_effect_build_axis_vertices_from_data(s32 beam, s16 viewport) {
    beam_effect_build_axis_vertices(beam, beam + 0x110, beam + 0x11C, viewport);
}
s16 render_combine_mode_key(u8, s32);


Gfx *render_set_combine_mode(Gfx *gdl, u8 mode, u8 *needsSync) {
    s32 key;
    const u8 *inputs;

    key = render_combine_mode_key(mode, 0);
    if (key != gEffectCombineMode) {
        if (*needsSync == 1) {
            gDPPipeSync(gdl++);
            *needsSync = 0;
        }
        inputs = gEffectCombineInputs[mode];
        gDPSetCombine(gdl++,
            GCCc0w0(inputs[0], inputs[2], inputs[4], inputs[6]) | GCCc1w0(inputs[8], inputs[10]),
            GCCc0w1(inputs[1], inputs[3], inputs[5], inputs[7]) | GCCc1w1(inputs[9], inputs[12], inputs[14],
                    inputs[11], inputs[13], inputs[15]));
        gEffectCombineMode = key;
    }
    return gdl;
}
void beam_effect_set_callbacks(void *beam, u8 updateCallback, u8 updateCallback2, u8 expiredCallback,
                               u8 vertexCallback) {
    ((BeamEffect *)beam)->updateCallback = updateCallback;
    ((BeamEffect *)beam)->updateCallback2 = updateCallback2;
    ((BeamEffect *)beam)->expiredCallback = expiredCallback;
    ((BeamEffect *)beam)->vertexCallback = vertexCallback;
}
void quad_effect_set_callbacks(QuadEffect *quad, u8 updateCallback, u8 expiredCallback) {
    quad->updateCallback = updateCallback;
    quad->expiredCallback = expiredCallback;
}

typedef struct BeamGrowth {
    u8 unk_00[0x18];
    f32 rate;
} BeamGrowth;

s32 beam_effect_grow(BeamEffect *beam) {
    f32 rate;

    rate = ((BeamGrowth *)(beam + 1))->rate;
    beam->width = (beam->width + (rate * gFrameTimeStep));
    beam->height = (beam->height + (rate * gFrameTimeStep));
    return 1;
}

typedef struct BeamVelocity {
    f32 x, y, z;
    f32 gravity;
    f32 damping;
    f32 rx, ry, rz;
} BeamVelocity;

s32 beam_effect_move_with_gravity(ScaledBeam *owner) {
    BeamVelocity *velocity;
    Vec3f previous;
    u32 ticks;

    velocity = (BeamVelocity *)&owner->motion;
    previous = *(Vec3f *)velocity;
    for (ticks = (u32)gFrameTicks; ticks != 0; ticks--) {
        velocity->x *= velocity->damping;
        velocity->y *= velocity->damping;
        velocity->z *= velocity->damping;
    }
    {
        f32 dx;
        f32 dy;
        f32 dz;

        velocity->y += velocity->gravity * gFrameTimeStep;
        dx = (velocity->x - previous.x) * gFrameTimeStepInverse;
        dy = (velocity->y - previous.y) * gFrameTimeStepInverse;
        dz = (velocity->z - previous.z) * gFrameTimeStepInverse;
        owner->x += (previous.x + ((0.5f * dx) * gFrameTimeStep)) * gFrameTimeStep;
        owner->y += (previous.y + ((0.5f * dy) * gFrameTimeStep)) * gFrameTimeStep;
        owner->z += (previous.z + ((0.5f * dz) * gFrameTimeStep)) * gFrameTimeStep;
    }
    owner->rx += velocity->rx * gFrameTimeStep;
    owner->ry += velocity->ry * gFrameTimeStep;
    owner->rz += velocity->rz * gFrameTimeStep;
    return 1;
}

typedef struct BeamRibbonScale {
    f32 width, length;
} BeamRibbonScale;

void *beam_effect_build_ribbon_vertices(struct ScaledBeam *, u8, struct BeamRibbonScale *, s16);

void beam_effect_build_ribbon_side_pair(void *beam, s16 view) {
    BeamRibbonScale scale;

    scale.width = 1.0f;
    scale.length = 1.0f;
    beam_effect_build_ribbon_vertices(beam, 0, &scale, view);
}
void beam_effect_build_ribbon_start_pair(void *beam, s16 view) {
    BeamRibbonScale scale;

    scale.width = 1.0f;
    scale.length = 1.0f;
    beam_effect_build_ribbon_vertices(beam, 1, &scale, view);
}
Vec3f *camera_get_position(s32);
void vector_cross(f32 *, f32 *, f32 *);

void *beam_effect_build_ribbon_vertices(ScaledBeam *owner, u8 startPairFirst, BeamRibbonScale *scale,
                                        s16 view) {
    ScaledBeamVertex *vertices;
    void *result;
    Vec3f *camera;
    Vec3f delta;
    Vec3f end;
    Vec3f center;
    Vec3f middle;
    Vec3f offset;
    f32 lengthSq;
    f32 length;
    f32 width;

    {
        u8 fresh;

        double_buffer_get(owner->buffers, view, 0x40, (void **)&vertices, &fresh);
        if ((result = vertices) != NULL) {
            if (fresh != 0) {
                memcpy(owner->buffers[view], owner->templateData, 0x40);
                memcpy(owner->buffers[view] + 0x40, owner->templateData, 0x40);
            }
        } else {
            return NULL;
        }
    }
    camera = camera_get_position(view);
    width = owner->width * scale->width;
    length = owner->height * scale->length;
    delta.x = owner->rx - owner->x;
    delta.y = owner->ry - owner->y;
    delta.z = owner->rz - owner->z;
    delta.x *= length;
    delta.y *= length;
    delta.z *= length;
    end.x = owner->x + delta.x;
    end.y = owner->y + delta.y;
    end.z = owner->z + delta.z;
    center.x = owner->x + delta.x * 0.5f;
    center.y = owner->y + delta.y * 0.5f;
    center.z = owner->z + delta.z * 0.5f;
    middle.x = center.x - camera->x;
    middle.y = center.y - camera->y;
    middle.z = center.z - camera->z;
    vector_cross(&delta.x, &middle.x, &offset.x);
    lengthSq = offset.x * offset.x + offset.y * offset.y + offset.z * offset.z;
    if (lengthSq != 0.0f) {
        f32 inverse = width / sqrtf(lengthSq);

        offset.x *= inverse;
        offset.y *= inverse;
        offset.z *= inverse;
    } else {
        offset.x = 0;
        offset.y = 0;
        offset.z = 0;
    }
    if (startPairFirst != 0) {
        vertices->x = owner->x + offset.x;
        vertices->y = owner->y + offset.y;
        vertices->z = owner->z + offset.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = owner->x - offset.x;
        vertices->y = owner->y - offset.y;
        vertices->z = owner->z - offset.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = end.x - offset.x;
        vertices->y = end.y - offset.y;
        vertices->z = end.z - offset.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = end.x + offset.x;
        vertices->y = end.y + offset.y;
        vertices->z = end.z + offset.z;
        vertices->flag = 0;
    } else {
        vertices->x = owner->x - offset.x;
        vertices->y = owner->y - offset.y;
        vertices->z = owner->z - offset.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = end.x - offset.x;
        vertices->y = end.y - offset.y;
        vertices->z = end.z - offset.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = end.x + offset.x;
        vertices->y = end.y + offset.y;
        vertices->z = end.z + offset.z;
        vertices->flag = 0;
        vertices++;
        vertices->x = owner->x + offset.x;
        vertices->y = owner->y + offset.y;
        vertices->z = owner->z + offset.z;
        vertices->flag = 0;
    }
    return result;
}
void quad_set_texture_coordinates(void *vertices, u8 texture, u8 flips) {
    typedef struct {
        s16 ob[3];
        u16 flag;
        s16 tc[2];
        u8 cn[4];
    } LocalVtx_t;
    typedef struct {
        LocalVtx_t v;
    } LocalVtx;
    TextureSource *p;
    s32 a;
    u16 w;
    u16 h;

    if (texture == 0xFF) {
        return;
    }
    p = &gTextureSources[texture];
    w = p->width - 1;
    h = p->height - 1;
    a = (flips & 1) ? (w << 6) : 0;
    ((LocalVtx *)vertices)[3].v.tc[0] = a;
    ((LocalVtx *)vertices)[0].v.tc[0] = a;
    a = (flips & 1) ? 0 : (w << 6);
    ((LocalVtx *)vertices)[2].v.tc[0] = a;
    ((LocalVtx *)vertices)[1].v.tc[0] = a;
    a = (flips & 2) ? (h << 6) : 0;
    ((LocalVtx *)vertices)[1].v.tc[1] = a;
    ((LocalVtx *)vertices)[0].v.tc[1] = a;
    a = (flips & 2) ? 0 : (h << 6);
    ((LocalVtx *)vertices)[3].v.tc[1] = a;
    ((LocalVtx *)vertices)[2].v.tc[1] = a;
}
void quad_set_vertex_colors(Vtx_t *vertex, QuadCornerColor *corner) {
    vertex->flag = corner->flag;
    vertex->cn[0] = corner->color[0];
    vertex->cn[1] = corner->color[1];
    vertex->cn[2] = corner->color[2];
    vertex->cn[3] = corner->color[3];
    vertex->flag = 0;
    vertex++;
    corner++;

    vertex->flag = corner->flag;
    vertex->cn[0] = corner->color[0];
    vertex->cn[1] = corner->color[1];
    vertex->cn[2] = corner->color[2];
    vertex->cn[3] = corner->color[3];
    vertex->flag = 0;
    vertex++;
    corner++;

    vertex->flag = corner->flag;
    vertex->cn[0] = corner->color[0];
    vertex->cn[1] = corner->color[1];
    vertex->cn[2] = corner->color[2];
    vertex->cn[3] = corner->color[3];
    vertex->flag = 0;
    vertex++;
    corner++;

    vertex->flag = corner->flag;
    vertex->cn[0] = corner->color[0];
    vertex->cn[1] = corner->color[1];
    vertex->cn[2] = corner->color[2];
    vertex->cn[3] = corner->color[3];
    vertex->flag = 0;
}
typedef struct RotatedBeam {
    u8 unk_0[0x2C];
    f32 width, height, x, y, z, rx, ry, rz;
    u8 unk_4C[0x74];
    u8 templateData[0x40];
    u8 *buffers[1];
} RotatedBeam;
typedef struct RotatedBeamVertex {
    s16 x, y, z, flag;
    u8 other[8];
} RotatedBeamVertex;
void double_buffer_get(void *, s16, s32, void **, u8 *);
void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void *beam_effect_rotate_quad_in_place(RotatedBeam *beam, s16 viewport) {
    RotatedBeamVertex *vertices;
    void *result;
    f32 matrix[4][4];
    f32 coords[4][3];
    u8 index;

    {
        u8 fresh;

        double_buffer_get(beam->buffers, viewport, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                memcpy(beam->buffers[viewport], beam->templateData, 0x40);
                memcpy(beam->buffers[viewport] + 0x40, beam->templateData, 0x40);
            }
        } else {
            return 0;
        }
    }
    coords[0][0] = beam->width;
    coords[0][1] = beam->height;
    coords[0][2] = 0.0f;
    coords[1][0] = -beam->width;
    coords[1][1] = beam->height;
    coords[1][2] = 0.0f;
    coords[2][0] = -beam->width;
    coords[2][1] = -beam->height;
    coords[2][2] = 0.0f;
    coords[3][0] = beam->width;
    coords[3][1] = -beam->height;
    coords[3][2] = 0.0f;
    matrix_rotate(matrix, beam->rx, beam->ry, beam->rz);
    matrix[3][0] = beam->x;
    matrix[3][1] = beam->y;
    matrix[3][2] = beam->z;
    for (index = 0; index < 4; index++) {
        f32 *point = coords[index];
        matrix_transform_point(matrix, point[0], point[1], 0.0f, &point[0], &point[1], &point[2]);
        vertices->x = (s32)point[0];
        vertices->y = (s32)point[1];
        vertices->z = (s32)point[2];
        vertices->flag = 0;
        vertices++;
    }
    return result;
}
void effect_send_event(void *arg0, s32 arg1, s32 arg2, u8 arg3);

void beam_effect_send_event(void *payload, u8 eventId) {
    effect_send_event(gBeamEffectTypes, 4, (s32) payload, eventId);
}

void quad_effect_send_event(s32 payload, u8 eventId) {
    effect_send_event(gQuadEffectTypes, 3, payload, eventId);
}
s32 beam_effect_build_axis_vertices(s32 beam, s32 widthAxis, s32 heightAxis, s16 viewport) {
    RotatedBeamVertex *vertices;
    RotatedBeamVertex *result;
    f32 ax, ay, az, bx, by, bz;

    {
        u8 fresh;

        double_buffer_get(((BeamEffect *)beam)->vertexBuffers, viewport, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                memcpy((u8 *)((BeamEffect *)beam)->vertexBuffers[viewport], ((BeamEffect *)beam)->templateVertices,
                       0x40);
                memcpy((Vtx *)((BeamEffect *)beam)->vertexBuffers[viewport] + 4,
                       ((BeamEffect *)beam)->templateVertices, 0x40);
            }
        } else {
            return 0;
        }
    }
    ax = ((f32 *)widthAxis)[0] * ((RotatedBeam *)beam)->width;
    ay = ((f32 *)widthAxis)[1] * ((RotatedBeam *)beam)->width;
    az = ((f32 *)widthAxis)[2] * ((RotatedBeam *)beam)->width;
    bx = ((f32 *)heightAxis)[0] * ((RotatedBeam *)beam)->height;
    by = ((f32 *)heightAxis)[1] * ((RotatedBeam *)beam)->height;
    bz = ((f32 *)heightAxis)[2] * ((RotatedBeam *)beam)->height;
    vertices[0].x = (s32)(((RotatedBeam *)beam)->x + ax + bx);
    vertices[0].y = (s32)(((RotatedBeam *)beam)->y + ay + by);
    vertices[0].z = (s32)(((RotatedBeam *)beam)->z + az + bz);
    vertices[0].flag = 0;
    vertices[1].x = (s32)(((RotatedBeam *)beam)->x - ax + bx);
    vertices[1].y = (s32)(((RotatedBeam *)beam)->y - ay + by);
    vertices[1].z = (s32)(((RotatedBeam *)beam)->z - az + bz);
    vertices[1].flag = 0;
    vertices[2].x = (s32)(((RotatedBeam *)beam)->x - ax - bx);
    vertices[2].y = (s32)(((RotatedBeam *)beam)->y - ay - by);
    vertices[2].z = (s32)(((RotatedBeam *)beam)->z - az - bz);
    vertices[2].flag = 0;
    vertices[3].x = (s32)(((RotatedBeam *)beam)->x + ax - bx);
    vertices[3].y = (s32)(((RotatedBeam *)beam)->y + ay - by);
    vertices[3].z = (s32)(((RotatedBeam *)beam)->z + az - bz);
    vertices[3].flag = 0;
    return (s32)result;
}

s32 effect_list_sort_by_texture(s32 displayList, s32 effectType, s32 group, s16 view) {
    BeamDrawState head;
    EffectLink **slot;
    BeamDrawState *it;
    BeamDrawState *node;
    BeamDrawState *next;
    BeamDrawState *prev;
    s32 key;
    s32 other;

    if (view != 0) {
        return displayList;
    }
    slot = &gEffectLists[group][effectType];
    it = (BeamDrawState *)*slot;
    head.descriptor.texture = 0;
    head.descriptor.frame = 0;
    head.link.next = (EffectLink *)it;
    it->link.prev = (EffectLink *)&head;
    if (it != NULL) {
        for (node = (BeamDrawState *)it->link.next; node != NULL; node = next) {
            prev = (BeamDrawState *)node->link.prev;
            next = (BeamDrawState *)node->link.next;
            key = (node->descriptor.texture << 8) + (node->descriptor.frame >> 16);
            for (it = prev; it != NULL; it = (BeamDrawState *)it->link.prev) {
                other = (it->descriptor.texture << 8) + (it->descriptor.frame >> 16);
                if (key >= other) {
                    if (it != prev) {
                        prev->link.next = node->link.next;
                        if (node->link.next != NULL) {
                            node->link.next->prev = node->link.prev;
                        }
                        node->link.next = it->link.next;
                        if (node->link.next != NULL) {
                            node->link.next->prev = (EffectLink *)node;
                        }
                        node->link.prev = (EffectLink *)it;
                        it->link.next = (EffectLink *)node;
                    }
                    break;
                }
            }
        }
    }
    *slot = head.link.next;
    head.link.next->prev = NULL;
    return displayList;
}

typedef s32 (*QuadUpdateCallback)(u8 *);
typedef s32 (*BeamUpdateCallback)(void *);
typedef Vtx *(*BeamVertexCallback)(BeamDrawState *, s16);
typedef void (*QuadBeamFreeCallback)(void);
typedef void (*BeamEventCallback)(void *, s32, u8);

s32 quad_effect_update_fade_out(QuadEffect *);
s32 quad_effect_fade_last_64_ticks(void *);
s32 quad_effect_fade_last_64(void *);
s32 quad_effect_fade_32_slot_4(void *);
s32 quad_effect_fade_32_slot_5(void *);
s32 quad_effect_fade_from_tail(void *);
s8 actor_state_update_surface_mark(QuadEffect *);
s8 actor_state_update_mark_8(QuadEffect *);
s8 actor_state_update_mark_9(QuadEffect *);
s32 quad_effect_fade_32_slot_10(QuadEffect *);
s32 quad_effect_fade_32_slot_11(QuadEffect *);
s32 stomp_quad_fade(QuadEffect *);
s32 quad_effect_fade_out(void *);
s32 actor_state_detach_surface_mark(void *);
s32 actor_state_detach_mark_8(void *);
s32 actor_state_detach_mark_9(void *);
s32 flare_beam_update_on_joint(void *);
s32 beam_effect_fall_and_stretch(BeamEffect *);
s32 beam_effect_fall_and_spin(void *);
s32 beam_move_save_previous(void *);
s32 beam_move_blend_end(void *);
s32 joint_particle_move_and_blend_endpoints(void *);
s32 joint_particle_move_endpoints(void *);
s32 cutscene_joint_ring_update(void *);
s32 flame_jet_beam_move(void *);
s32 beam_effect_expand_uniformly(BeamEffect *);
s32 body_drip_update_attached(u8 *);
s32 body_drip_update_falling(void *);
s32 liquid_splash_flat_update(BeamEffect *);
s8 tracer_beam_update(void *);
s32 bite_blood_update_falling(void *);
s32 bite_blood_update_attached(u8 *);
s32 lava_ground_beam_grow(BeamEffect *);
s32 fading_beam_update(void *);
s32 distant_flame_check_view(void *);
s8 bullet_update(void *);
s32 beam_effect_update_keep_alive(s32);
s32 tripwire_beam_update(BeamEffect *);
s32 rocket_ribbon_update(void *);
s32 beam_effect_integrate_height_and_fade(void *);
s32 lightning_beam_update(void *);
s32 lightning_beam_flare_update(u8 *);
s32 flamethrower_beam_move(void *);
s32 rising_beam_update_motion(s32);
s32 rising_beam_update_upright_motion(s32);
s32 beam_effect_grow_by_xz_rates(void *);
s32 beam_effect_bob_and_spin(u8 *);
s32 slow_bullet_trail_update(u8 *);
s32 flare_beam_update_from_object(void *);
s32 target_ring_beam_update(u8 *);
s32 cutscene_track_beam_update(void *);
s32 canyon_zone_beam_update(void *);
s32 muzzle_flash_update_endpoints(void *);
s32 beam_effect_fade_last_32_ticks(void *);
s32 beam_effect_fade_above_height(void *);
void flare_beam_update_linked_position(void *);
s32 beam_flicker_size_and_frame_speed(void *);
s32 beam_grow_to_flicker(void *);
s32 beam_shrink_and_fade(void *);
s32 joint_particle_scale_and_fade(void *);
s32 joint_particle_scale_height_and_fade(void *);
s32 joint_particle_vary_size_and_frame_speed(void *);
s32 cutscene_track_ring_update_alpha(void *);
s32 flame_jet_beam_grow_and_fade(void *);
s32 joint_particle_approach_fixed_size(u8 *);
s32 flame_flicker(u8 *);
s32 flame_grow(u8 *);
s32 flame_shrink(void *);
s32 flame_rise_and_shrink(void *);
s32 beam_effect_limit_alpha_by_timer(void *);
s32 body_drip_fade(void *);
s32 liquid_splash_flat_update_2(u8 *);
s32 liquid_splash_sprite_update_2(BeamEffect *);
s32 tracer_beam_fade(void *);
s32 dinosaur_ground_mark_update(u8 *);
s32 buga_ground_mark_update(void *);
s32 ground_impact_mark_update(u8 *);
s32 distant_flame_shrink_and_move(void *);
s32 ground_stain_update_growing(void *);
s32 bite_blood_fade(void *);
s32 flame_shrink_with_acceleration(void *);
s32 lava_ground_beam_fade(void *);
s32 actor_beam_animate(u8 *);
s32 flare_beam_flicker_size(u8 *);
s32 flare_beam_cycle_size(void *);
s32 flamethrower_beam_shrink_and_fade(u8 *);
void rising_beam_update_initial_size(u8 *);
void rising_beam_update_released_size(u8 *);
s32 jet_spark_update(u8 *);
s32 beam_fan_update_spark(BeamEffect *);
s32 attachment_trail_update_spark(void *);
s32 flame_column_update(u8 *);
s32 flare_beam_pulse_size(u8 *);
s32 twin_jet_glow_update(void *);
s32 actor_strike_beam_update(BeamEffect *);
s32 flame_emit_puff_on_expiry(void *);
s32 rising_beam_start_second_phase(void *);
void * beam_build_upright_quad(void *, s16);
void * beam_build_vertices_to_progress(void *, s16);
void * joint_particle_build_swing_vertices(void *, s16);
void * joint_particle_build_segment_vertices(void *, s16);
void * cutscene_joint_ring_vertices(void *, s16);
void * cutscene_track_ring_vertices(void *, s16);
void * flame_jet_beam_build_vertices(void *, s16);
void * flame_build_vertices(void *, s16);
void * beam_effect_build_scaled_billboard(void *, s16);
void * body_drip_build_vertices(u8 *, s16);
void * liquid_splash_sprite_build_vertices(void *, s16);
void * tracer_beam_build_vertices(void *, s16);
void * bite_blood_build_vertices(u8 *, s16);
void * fading_beam_build_vertices(void *, s16);
void * actor_beam_build_vertices(void *, s16);
void * actor_beam_surface_build_vertices(u8 *, s32);
void * bullet_write_vertices(void *, s16);
void * beam_effect_build_model_billboard(BeamEffect *, s16);
void * muzzle_flash_build_vertices(void *, s16);
void * tripwire_beam_build_vertices(void *, s16);
void rocket_ribbon_build_vertices(void *, s16);
void * flamethrower_beam_build_vertices(void *, s16);
void * jet_spark_build_vertices(void *, s16);
void * beam_fan_build_vertices(void *, s16);
void * flame_column_build_vertices(void *, s16);
void slow_bullet_trail_build_vertices(s32, s16);
void * actor_strike_beam_build_vertices(void *, s16);
void target_ring_beam_vertices(s32, s16);
s32 canyon_zone_beam_build_vertices(s32, s16);
s32 actor_beam_update_endpoints(void *);
Vtx *flare_beam_build_vertices(BeamDrawState *, s16);
void actor_beam_free_later(void *);
void actor_beam_surface_free_later(u8 *);
void flare_beam_call_free_later(void *);
void tripwire_beam_free_later(void *);
void lightning_beam_free_later(void *);
void twin_jet_spark_free_later(void *);
void underside_beam_child_free_later(void *);
void flame_column_free_later(void *);
void actor_strike_beam_free_later(void *);
void actor_beam_free(void *);
void actor_beam_surface_free(u8 *);
void flare_beam_call_free(void *);
void tripwire_beam_free(void *);
void lightning_beam_free(void *);
void twin_jet_spark_free(void *);
void underside_beam_child_free(void *);
void flame_column_free(void *);
void actor_strike_beam_free(void *);
void muzzle_flash_owner_event(s32, s32, u8);
void tripwire_beam_event(BeamEffect *, void *, u8);
void flare_beam_call_event(u8 *, u8 *, u8);
void lightning_beam_event(BeamEffect *, EffectEvent *, u8);
void jet_spark_event(s32, s32, u8);
void bullet_owner_event(BeamEffect *, EffectEvent *, u8);
void actor_strike_beam_owner_event(u8 *, u8 *, u8);
void target_ring_beam_event(s32, s32, u8);

/*
 * This unit's complete .data section, 0x80089C70-0x80089F90: the effect
 * callback tables, two display lists that native code does not reference (the
 * records at 0x8008BA20, 0x8008BA54, 0x8008C378, 0x8008C3AC and 0x8008C61C,
 * which carry this unit's callbacks, point at them), the hook tables and the
 * event table.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gQuadEffectUpdateCallbacks[])(u8 *) = {
    NULL,
    (QuadUpdateCallback)quad_effect_update_fade_out,
    (QuadUpdateCallback)quad_effect_fade_last_64_ticks,
    (QuadUpdateCallback)quad_effect_fade_last_64,
    (QuadUpdateCallback)quad_effect_fade_32_slot_4,
    (QuadUpdateCallback)quad_effect_fade_32_slot_5,
    (QuadUpdateCallback)quad_effect_fade_from_tail,
    (QuadUpdateCallback)actor_state_update_surface_mark,
    (QuadUpdateCallback)actor_state_update_mark_8,
    (QuadUpdateCallback)actor_state_update_mark_9,
    (QuadUpdateCallback)quad_effect_fade_32_slot_10,
    (QuadUpdateCallback)quad_effect_fade_32_slot_11,
    (QuadUpdateCallback)stomp_quad_fade,
    (QuadUpdateCallback)quad_effect_fade_out,
};
s32 (*gQuadEffectExpiredCallbacks[])(u8 *) = {
    NULL,
    (QuadUpdateCallback)actor_state_detach_surface_mark,
    (QuadUpdateCallback)actor_state_detach_mark_8,
    (QuadUpdateCallback)actor_state_detach_mark_9,
};
s32 (*gBeamEffectUpdateCallbacks[])(void *) = {
    NULL,
    (BeamUpdateCallback)beam_effect_update_motion,
    (BeamUpdateCallback)flare_beam_update_on_joint,
    (BeamUpdateCallback)beam_effect_fall_and_stretch,
    (BeamUpdateCallback)beam_effect_fall_and_spin,
    (BeamUpdateCallback)beam_move_save_previous,
    (BeamUpdateCallback)beam_move_blend_end,
    (BeamUpdateCallback)joint_particle_move_and_blend_endpoints,
    (BeamUpdateCallback)joint_particle_move_endpoints,
    (BeamUpdateCallback)cutscene_joint_ring_update,
    (BeamUpdateCallback)flame_jet_beam_move,
    (BeamUpdateCallback)beam_effect_expand_uniformly,
    (BeamUpdateCallback)body_drip_update_attached,
    (BeamUpdateCallback)body_drip_update_falling,
    (BeamUpdateCallback)liquid_splash_flat_update,
    (BeamUpdateCallback)tracer_beam_update,
    (BeamUpdateCallback)bite_blood_update_falling,
    (BeamUpdateCallback)bite_blood_update_attached,
    (BeamUpdateCallback)lava_ground_beam_grow,
    (BeamUpdateCallback)fading_beam_update,
    (BeamUpdateCallback)distant_flame_check_view,
    (BeamUpdateCallback)actor_beam_update_endpoints,
    (BeamUpdateCallback)bullet_update,
    (BeamUpdateCallback)beam_effect_update_keep_alive,
    (BeamUpdateCallback)beam_effect_grow,
    (BeamUpdateCallback)beam_effect_move_with_gravity,
    (BeamUpdateCallback)tripwire_beam_update,
    (BeamUpdateCallback)rocket_ribbon_update,
    (BeamUpdateCallback)beam_effect_integrate_height_and_fade,
    (BeamUpdateCallback)lightning_beam_update,
    (BeamUpdateCallback)lightning_beam_flare_update,
    (BeamUpdateCallback)flamethrower_beam_move,
    (BeamUpdateCallback)rising_beam_update_motion,
    (BeamUpdateCallback)rising_beam_update_upright_motion,
    (BeamUpdateCallback)beam_effect_grow_by_xz_rates,
    (BeamUpdateCallback)beam_effect_bob_and_spin,
    (BeamUpdateCallback)slow_bullet_trail_update,
    (BeamUpdateCallback)flare_beam_update_from_object,
    (BeamUpdateCallback)target_ring_beam_update,
    (BeamUpdateCallback)cutscene_track_beam_update,
    (BeamUpdateCallback)canyon_zone_beam_update,
    (BeamUpdateCallback)muzzle_flash_update_endpoints,
};
s32 (*gBeamEffectUpdateCallbacks2[])(void *) = {
    NULL,
    (BeamUpdateCallback)beam_effect_fade_last_32_ticks,
    (BeamUpdateCallback)beam_effect_fade_above_height,
    (BeamUpdateCallback)flare_beam_update_linked_position,
    (BeamUpdateCallback)beam_flicker_size_and_frame_speed,
    (BeamUpdateCallback)beam_grow_to_flicker,
    (BeamUpdateCallback)beam_shrink_and_fade,
    (BeamUpdateCallback)joint_particle_scale_and_fade,
    (BeamUpdateCallback)joint_particle_scale_height_and_fade,
    (BeamUpdateCallback)joint_particle_vary_size_and_frame_speed,
    (BeamUpdateCallback)cutscene_track_ring_update_alpha,
    (BeamUpdateCallback)flame_jet_beam_grow_and_fade,
    (BeamUpdateCallback)joint_particle_approach_fixed_size,
    (BeamUpdateCallback)flame_flicker,
    (BeamUpdateCallback)flame_grow,
    (BeamUpdateCallback)flame_shrink,
    (BeamUpdateCallback)flame_rise_and_shrink,
    (BeamUpdateCallback)beam_effect_limit_alpha_by_timer,
    (BeamUpdateCallback)body_drip_fade,
    (BeamUpdateCallback)liquid_splash_flat_update_2,
    (BeamUpdateCallback)liquid_splash_sprite_update_2,
    (BeamUpdateCallback)tracer_beam_fade,
    (BeamUpdateCallback)dinosaur_ground_mark_update,
    (BeamUpdateCallback)buga_ground_mark_update,
    (BeamUpdateCallback)ground_impact_mark_update,
    (BeamUpdateCallback)distant_flame_shrink_and_move,
    (BeamUpdateCallback)ground_stain_update_growing,
    (BeamUpdateCallback)bite_blood_fade,
    (BeamUpdateCallback)flame_shrink_with_acceleration,
    (BeamUpdateCallback)lava_ground_beam_fade,
    (BeamUpdateCallback)fading_beam_update,
    (BeamUpdateCallback)actor_beam_animate,
    (BeamUpdateCallback)flare_beam_flicker_size,
    (BeamUpdateCallback)flare_beam_cycle_size,
    (BeamUpdateCallback)flamethrower_beam_shrink_and_fade,
    (BeamUpdateCallback)rising_beam_update_initial_size,
    (BeamUpdateCallback)rising_beam_update_released_size,
    (BeamUpdateCallback)jet_spark_update,
    (BeamUpdateCallback)beam_fan_update_spark,
    (BeamUpdateCallback)attachment_trail_update_spark,
    (BeamUpdateCallback)flame_column_update,
    (BeamUpdateCallback)flare_beam_pulse_size,
    (BeamUpdateCallback)twin_jet_glow_update,
    (BeamUpdateCallback)actor_strike_beam_update,
};
s32 (*gBeamEffectExpiredCallbacks[])(void *) = {
    NULL,
    (BeamUpdateCallback)flame_emit_puff_on_expiry,
    (BeamUpdateCallback)rising_beam_start_second_phase,
};
BeamVertexCallback gBeamEffectVertexCallbacks[] = {
    (BeamVertexCallback)beam_effect_build_scaled_quad_vertices,
    (BeamVertexCallback)flare_beam_build_vertices,
    (BeamVertexCallback)beam_build_upright_quad,
    (BeamVertexCallback)beam_effect_build_tilted_billboard,
    (BeamVertexCallback)beam_build_vertices_to_progress,
    (BeamVertexCallback)joint_particle_build_swing_vertices,
    (BeamVertexCallback)joint_particle_build_segment_vertices,
    (BeamVertexCallback)cutscene_joint_ring_vertices,
    (BeamVertexCallback)cutscene_track_ring_vertices,
    (BeamVertexCallback)flame_jet_beam_build_vertices,
    (BeamVertexCallback)flame_build_vertices,
    (BeamVertexCallback)beam_effect_build_scaled_billboard,
    (BeamVertexCallback)beam_effect_build_axis_vertices_from_data,
    (BeamVertexCallback)body_drip_build_vertices,
    (BeamVertexCallback)liquid_splash_sprite_build_vertices,
    (BeamVertexCallback)tracer_beam_build_vertices,
    (BeamVertexCallback)bite_blood_build_vertices,
    (BeamVertexCallback)fading_beam_build_vertices,
    (BeamVertexCallback)actor_beam_build_vertices,
    (BeamVertexCallback)actor_beam_surface_build_vertices,
    (BeamVertexCallback)bullet_write_vertices,
    (BeamVertexCallback)beam_effect_build_model_billboard,
    (BeamVertexCallback)muzzle_flash_build_vertices,
    (BeamVertexCallback)beam_effect_build_rotated_quad_vertices,
    (BeamVertexCallback)tripwire_beam_build_vertices,
    (BeamVertexCallback)rocket_ribbon_build_vertices,
    (BeamVertexCallback)flamethrower_beam_build_vertices,
    (BeamVertexCallback)beam_effect_build_ribbon_side_pair,
    (BeamVertexCallback)beam_effect_build_ribbon_start_pair,
    (BeamVertexCallback)jet_spark_build_vertices,
    (BeamVertexCallback)beam_effect_rotate_quad_in_place,
    (BeamVertexCallback)beam_fan_build_vertices,
    (BeamVertexCallback)flame_column_build_vertices,
    (BeamVertexCallback)slow_bullet_trail_build_vertices,
    (BeamVertexCallback)beam_effect_build_billboard_default,
    (BeamVertexCallback)beam_effect_build_billboard_shifted,
    (BeamVertexCallback)actor_strike_beam_build_vertices,
    (BeamVertexCallback)target_ring_beam_vertices,
    (BeamVertexCallback)canyon_zone_beam_build_vertices,
};

Gfx gQuadEffectStartList[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gQuadEffectEndList[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

void (*gQuadEffectFreeLaterCallbacks[])(void) = {
    (QuadBeamFreeCallback)quad_effect_free_later,
    (QuadBeamFreeCallback)quad_effect_free_later,
};
void (*gQuadEffectFreeCallbacks[])(void) = {
    (QuadBeamFreeCallback)quad_effect_free,
    (QuadBeamFreeCallback)quad_effect_free,
};
void (*gBeamEffectFreeLaterCallbacks[])(void) = {
    (QuadBeamFreeCallback)beam_effect_free_later,
    (QuadBeamFreeCallback)actor_beam_free_later,
    (QuadBeamFreeCallback)actor_beam_surface_free_later,
    (QuadBeamFreeCallback)flare_beam_call_free_later,
    (QuadBeamFreeCallback)beam_effect_free_later,
    (QuadBeamFreeCallback)beam_effect_free_later,
    (QuadBeamFreeCallback)tripwire_beam_free_later,
    (QuadBeamFreeCallback)lightning_beam_free_later,
    (QuadBeamFreeCallback)twin_jet_spark_free_later,
    (QuadBeamFreeCallback)underside_beam_child_free_later,
    (QuadBeamFreeCallback)flame_column_free_later,
    (QuadBeamFreeCallback)actor_strike_beam_free_later,
    (QuadBeamFreeCallback)beam_effect_free_later,
};
void (*gBeamEffectFreeCallbacks[])(void) = {
    (QuadBeamFreeCallback)beam_effect_free,
    (QuadBeamFreeCallback)actor_beam_free,
    (QuadBeamFreeCallback)actor_beam_surface_free,
    (QuadBeamFreeCallback)flare_beam_call_free,
    (QuadBeamFreeCallback)beam_effect_free,
    (QuadBeamFreeCallback)beam_effect_free,
    (QuadBeamFreeCallback)tripwire_beam_free,
    (QuadBeamFreeCallback)lightning_beam_free,
    (QuadBeamFreeCallback)twin_jet_spark_free,
    (QuadBeamFreeCallback)underside_beam_child_free,
    (QuadBeamFreeCallback)flame_column_free,
    (QuadBeamFreeCallback)actor_strike_beam_free,
    (QuadBeamFreeCallback)beam_effect_free,
};
void (*gQuadEffectEventCallbacks)(s32, s32, u8) = (void (*)(s32, s32, u8))quad_effect_ignore_event;
void (*gBeamEffectEventCallbacks[])(void *, s32, u8) = {
    (BeamEventCallback)beam_effect_ignore_event,
    (BeamEventCallback)beam_effect_follow_owner_event,
    (BeamEventCallback)muzzle_flash_owner_event,
    (BeamEventCallback)tripwire_beam_event,
    (BeamEventCallback)flare_beam_call_event,
    (BeamEventCallback)lightning_beam_event,
    (BeamEventCallback)jet_spark_event,
    (BeamEventCallback)jet_spark_event,
    (BeamEventCallback)bullet_owner_event,
    (BeamEventCallback)actor_strike_beam_owner_event,
    (BeamEventCallback)target_ring_beam_event,
};
