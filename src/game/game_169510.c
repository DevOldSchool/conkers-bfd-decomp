#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_169510.c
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
const u8 D_800A4BA8[92][16] = {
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

void quad_effect_update(QuadEffect *arg0) {
    s32 boundary;
    s8 expired;
    s32 speed;
    u8 callback;
    s32 size;

    if (!(arg0->active & 1)) return;
    expired = 0;
    if (arg0->flags & 1) {
        arg0->timer -= gFrameTicks;
        if (arg0->timer < 0) expired = 1;
    }
    callback = arg0->updateCallback;
    if (callback != 0) {
        if (gQuadEffectUpdateCallbacks[callback]((u8 *)arg0) == 0) expired = 1;
    }
    if ((arg0->flags & 0x8000) && expired == 0) {
        if (arg0->timer < arg0->fadeTime) {
            if (arg0->timer * arg0->fadeRate < arg0->alpha) {
                arg0->alpha = arg0->timer * arg0->fadeRate;
            }
        }
    }
    if ((arg0->flags & 0x10000) && expired == 0) {
        if (arg0->timer < arg0->fadeTime) {
            if (arg0->timer * arg0->fadeRate < arg0->alpha) arg0->colorAlpha = arg0->timer * arg0->fadeRate;
        }
    }
    if (expired == 0) {
        speed = arg0->frameSpeed;
        if (speed != 0) {
            size = gTextureSources[arg0->texture].frames;
            boundary = (size << 16) - 1;
            arg0->frame += speed * gFrameTicks;
            if (boundary < arg0->frame) {
                if (arg0->flags & 2) expired = 1;
                else if (arg0->flags & 0x40) {
                    arg0->frameSpeed = 0;
                    arg0->frame = boundary;
                } else if (arg0->flags & 4) {
                    arg0->frame = boundary - arg0->frame % boundary;
                    arg0->frameSpeed = -speed;
                } else {
                    do {
                        arg0->frame -= boundary;
                    } while (boundary < arg0->frame);
                }
            } else if (arg0->frame < 0) {
                if (arg0->flags & 8) expired = 1;
                else if (arg0->flags & 0x80) {
                    arg0->frameSpeed = 0;
                    arg0->frame = 0;
                } else if (arg0->flags & 4) {
                    arg0->frame = -arg0->frame % boundary;
                    arg0->frameSpeed = -speed;
                } else {
                    do {
                        arg0->frame += boundary;
                    } while (arg0->frame < 0);
                }
            }
        }
    }
    if (expired != 0) {
        callback = arg0->expiredCallback;
        if (callback != 0) {
            if (gQuadEffectExpiredCallbacks[callback]((u8 *)arg0) != 0) effect_destroy(arg0);
        } else effect_destroy(arg0);
    }
}

void *memcpy(void *, const void *, u32);
typedef struct Game169510CornerRow {
    s16 color[4];
    u16 flag;
} Game169510CornerRow;

void quad_set_texture_coordinates(void *, u8, u8);
void quad_set_vertex_colors(Vtx_t *, Game169510CornerRow *);
void *light_alloc_array(s32);

// arg0 and arg1 are pointers: arg0 is read through and copied with memcpy;
// arg1 is null-tested, replaced by &gBeamDefaultColors and passed to quad_set_vertex_colors.
void *quad_effect_create(QuadEffectParams *arg0, void *arg1, u8 updateCallback, u8 expiredCallback,
                     s32 arg4, s32 maxLights, s32 mask, void *arg7,
                     s32 arg8, s32 arg9, s32 group) {
    QuadEffect *effect;
    Vtx_t *vertices;
    s32 index;
    u8 kind;

    if (arg1 == NULL) {
        arg1 = &gBeamDefaultColors;
    }
    kind = (arg0->flags & 0x40000) ? 0x4A : 0x1B;
    effect = effect_create(kind, group, arg8 + 0xB0, 1,
                           ((u8 *)&arg9)[3], 1);
    if (effect == 0) {
        return 0;
    }
    memcpy(&effect->flags, arg0, 0x28);
    vertices = (Vtx_t *)effect->vertices;
    quad_set_texture_coordinates(vertices, effect->texture, (u8)arg4);
    quad_set_vertex_colors(vertices, arg1);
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
    if (arg7 != 0) {
        effect->unk_A4 = *(Vec3f *)arg7;
    }
    return effect;
}
void *quad_effect_create(QuadEffectParams *, void *, u8, u8, s32, s32, s32, void *, s32, s32, s32);
typedef struct Game169510DrawOwner Game169510DrawOwner;

void quad_effect_set_flat_vertices(struct Game169510DrawOwner *, f32, f32, f32, f32, f32, u8);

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

// arg1 is a pointer: it reaches quad_effect_create unchanged in a1 (jal at 0x1513C5F8), which
// substitutes &gBeamDefaultColors when it is null (0x1513C380..0x1513C38C) and hands it to
// quad_set_vertex_colors (0x1513C404), which reads through it; actor_create_stomp passes a stack array.
void *quad_effect_create_flat(QuadEffectParams *arg0, void *arg1, u8 updateCallback, u8 expiredCallback, f32 arg4,
    f32 arg5, f32 arg6, f32 width, f32 depth, u8 angle, u8 arg10,
    s32 arg11, u8 arg12, s32 group) {
    void *temp_v0;
    void *sp3C;

    temp_v0 = quad_effect_create(arg0, arg1, updateCallback, expiredCallback, (s32)arg10,
                            0, 0, 0, arg11, (s32)arg12, group);
    if (temp_v0 == 0) {
        return 0;
    }
    sp3C = temp_v0;
    quad_effect_set_flat_vertices(temp_v0, arg4, arg5, arg6, width, depth, (u8) (s32) angle);
    return sp3C;
}
s32 quad_effect_set_triangle_vertices(struct Game169510DrawOwner *, s32, s32, f32, f32, f32, f32, f32, u8);

void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *arg0, u8 updateCallback, u8 expiredCallback, s32 arg3, f32 arg4,
    f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9, u8 arg10, s32 maxLights,
    s32 mask, s32 arg13, u8 arg14, s32 group) {
    void *object;
    struct {
        f32 x;
        f32 y;
        f32 z;
    } packet;

    packet.x = arg4;
    packet.y = arg5;
    packet.z = arg6;
    object = quad_effect_create(arg0, NULL, updateCallback, expiredCallback, (s32)arg10, maxLights,
                           mask, &packet, arg13, (s32)arg14, group);
    if (object == 0) {
        return 0;
    }
    if (quad_effect_set_triangle_vertices(object, 0, arg3, arg4, arg5, arg6, arg7, arg8,
                      (s32)arg9) == 0) {
        effect_destroy(object);
        return 0;
    }
    return object;
}

void *quad_effect_create_on_triangle(QuadEffectParams *arg0, u8 updateCallback, u8 expiredCallback, s32 arg3, f32 arg4,
    f32 arg5, f32 arg6, f32 arg7, f32 arg8, u8 arg9, u8 arg10, s32 arg11,
    u8 arg12, s32 group) {
    void *temp_v0;

    temp_v0 = quad_effect_create(arg0, NULL, updateCallback, expiredCallback, (s32)arg10,
                            0, 0, 0, arg11, (s32)arg12, group);
    if (temp_v0 == 0) {
        return 0;
    }
    if (quad_effect_set_triangle_vertices(temp_v0, 0, arg3, arg4, arg5, arg6, arg7, arg8,
                      arg9) == 0) {
        effect_destroy(temp_v0);
        return 0;
    }
    return temp_v0;
}
void *func_1513C804(QuadEffectParams *arg0, s32 arg1, u8 updateCallback, u8 expiredCallback, s32 arg4,
                    f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9,
                    u8 arg10, u8 arg11, s32 arg12, u8 arg13, s32 group) {
    void *result;

    result = quad_effect_create(arg0, NULL, updateCallback, expiredCallback, arg11, 0, 0, 0, arg12,
                           arg13, group);
    if (result == 0) {
        return 0;
    }
    if (quad_effect_set_triangle_vertices(result, 0, arg4, arg5, arg6, arg7, arg8, arg9,
                      arg10) == 0) {
        effect_destroy(result);
        return 0;
    }
    return result;
}
void quad_effect_free_later(void *arg0) {
    quad_effect_release_lights(arg0);
    effect_free_later(arg0);
}
void quad_effect_free(void *arg0) {
    quad_effect_release_lights(arg0);
    effect_free(arg0);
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

void quad_effect_call_free_later(QuadEffect *arg0) {
    u8 var_v0;

    if (arg0->flags & 0x1000) {
        var_v0 = arg0->callbackSet;
    } else {
        var_v0 = 0;
    }
    gQuadEffectFreeLaterCallbacks[var_v0]();
}

void quad_effect_call_free(QuadEffect *arg0) {
    u8 var_v0;

    if (arg0->flags & 0x1000) {
        var_v0 = arg0->callbackSet;
    } else {
        var_v0 = 0;
    }
    gQuadEffectFreeCallbacks[var_v0]();
}
void beam_effect_release_slots(u8 *arg0) {
    effect_release_slots(arg0 + 0x100, arg0);
}
void beam_effect_free_later(void *arg0) {
    beam_effect_release_slots(arg0);
    beam_effect_release_lights(arg0);
    effect_free_later(arg0);
}
void beam_effect_free(void *arg0) {
    beam_effect_release_slots(arg0);
    beam_effect_release_lights(arg0);
    effect_free(arg0);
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

void beam_effect_call_free_later(BeamEffect *arg0) {
    u8 var_v0;

    if (arg0->flags & 0x400000) {
        var_v0 = arg0->callbackSet;
    } else {
        var_v0 = 0;
    }
    gBeamEffectFreeLaterCallbacks[var_v0]();
}

void beam_effect_call_free(BeamEffect *arg0) {
    u8 var_v0;

    if (arg0->flags & 0x400000) {
        var_v0 = arg0->callbackSet;
    } else {
        var_v0 = 0;
    }
    gBeamEffectFreeCallbacks[var_v0]();
}

struct Game169510DrawOwner {
    u8 pad0[0x10];
    s32 active;
    s32 state;
    s32 flags;
    s16 lifetime;
    u8 texture;
    u8 pad1F;
    s32 frame;
    s32 speed;
    u8 alpha;
    u8 blend;
    u8 red;
    u8 green;
    u8 blue;
    u8 intensity;
    u8 colorMode;
    u8 alphaMode;
    s32 renderMode;
    s32 transformMode;
    u8 viewportMask;
    u8 pad39[7];
    Vtx vertices[4];
    u8 pad80[4];
    u8 transform[0x20];
    u8 auxiliary[1];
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

Gfx *quad_effect_draw(Gfx *gdl, Game169510DrawOwner *owner, s16 viewport) {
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
        if ((owner->flags & 0x2000) && !(owner->viewportMask & (1 << viewport))) {
            return gdl;
        }
        changed = 1;
        // RULE-EXCEPTION: value-neutral mask, & 0xFF keeps renderMode's packed-word load in t7 ahead of the >>16 extract (reference lw $t7, 0x30($s0) at 0x1513CC58; no andi emitted); plain 655, & 0xFFFF also 0
        renderMode = owner->renderMode & 0xFF;
        combineMode = (owner->renderMode & 0xFFFF0000) >> 16;
        savedFlags = owner->flags & 0x30;
        mode = (owner->flags & 0x4000) ? owner->transformMode : 0;
        gdl = (Gfx *)effect_draw_lights((s32)gdl, owner->transform, 0, 0, 0,
                                  viewport, owner->auxiliary, 2, mode);
        effect_get_prim_color(&red, &green, &blue, &alpha, owner->red, owner->green,
                     owner->blue, owner->intensity, 255, 255, 255,
                     owner->alpha, owner->blend, (owner->flags & 0x100) ? owner->colorMode : 3);
        effect_get_env_color(&red2, &green2, &blue2, &alpha2, owner->red, owner->green,
                     owner->blue, owner->intensity, 255, 255, 255,
                     owner->alpha, owner->blend, (owner->flags & 0x200) ? owner->alphaMode : 4);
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

void quad_effect_call_event(s32 arg0, s32 arg1, u8 arg2) {
    gQuadEffectEventCallbacks(arg0, arg1, arg2);
}
void func_1513CFD0(s32 arg0, s32 arg1, s32 arg2) {
}

void beam_effect_update(BeamEffect *arg0) {
    s32 flags;
    s8 expired;
    s32 speed, boundary;
    u8 width;
    u8 callback;

    if (arg0->active & 1) {
        expired = 0;
        if (arg0->flags & 1) {
            arg0->timer -= gFrameTicks;
            if (arg0->timer < 0) expired = 1;
        }
        callback = arg0->updateCallback;
        if (callback != 0) {
            if (gBeamEffectUpdateCallbacks[callback](arg0) == 0) expired = 1;
        }
        callback = arg0->updateCallback2;
        if (callback != 0) {
            if (gBeamEffectUpdateCallbacks2[callback](arg0) == 0) expired = 1;
        }
        if ((arg0->flags & 0x08000000) && expired == 0) {
            if (arg0->timer < arg0->fadeTime) {
                if (arg0->timer * arg0->fadeRate < arg0->alpha) {
                    arg0->alpha = arg0->timer * arg0->fadeRate;
                }
            }
        }
        if ((arg0->flags & 0x10000000) && expired == 0) {
            if (arg0->timer < arg0->fadeTime) {
                if (arg0->timer * arg0->fadeRate < arg0->alpha) {
                    arg0->colorAlpha = arg0->timer * arg0->fadeRate;
                }
            }
        }
        if (expired == 0) {
            speed = arg0->frameSpeed;
            if (speed != 0) {
                width = gTextureSources[arg0->texture].frames;
                boundary = (width << 16) - 1;
                arg0->frame += speed * gFrameTicks;
                if (boundary < arg0->frame) {
                    if (arg0->flags & 0x800) expired = 1;
                    else if (arg0->flags & 0x400) {
                        arg0->frame = boundary - arg0->frame % boundary;
                        arg0->frameSpeed = -speed;
                    } else {
                        do {
                            arg0->frame -= boundary;
                        } while (boundary < arg0->frame);
                    }
                } else if (arg0->frame < 0) {
                    if (arg0->flags & 0x1000) expired = 1;
                    else if (arg0->flags & 0x400) {
                        arg0->frame = -arg0->frame % boundary;
                        arg0->frameSpeed = -speed;
                    } else {
                        do {
                            arg0->frame += boundary;
                        } while (arg0->frame < 0);
                    }
                }
            }
        }
        if (expired != 0) {
            callback = arg0->expiredCallback;
            if (callback != 0) {
                if (gBeamEffectExpiredCallbacks[callback](arg0) != 0) expired = 0;
            }
        }
        if (expired != 0) effect_destroy(arg0);
    }
}
typedef struct Game169510Effect {
    EffectLink link;
    u8 padC[4];
    s32 active;
    s32 state;
    BeamEffectParams descriptor;
    u8 type;
    u8 variant;
    u8 flag72;
    u8 flag73;
    u8 flag74;
    u8 pad75[3];
    f32 scale;
    u8 pad7C[0x14];
    s32 field90;
    u8 flag94;
    u8 flag95;
    u8 pad96[2];
    s32 field98;
    EffectLights attachment;
    u8 padBC[4];
    u8 transform[0x40];
    s32 instances[4];
} Game169510Effect;

void bzero(void *, s32);

void *beam_effect_create_with_colors(BeamEffectParams *arg0, void *arg1, u8 arg2, u8 arg3, u8 arg4,
    u8 arg5, u8 arg6, s32 maxLights, s32 mask, s32 arg9, u8 arg10, s32 group) {
    Game169510Effect *effect;
    u8 *cursor;
    s32 index;
    s32 kind;
    s32 flags;
    s32 count;
    void *allocation;

    flags = arg0->flags;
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
    allocation = effect_create(kind, group, arg9 + 0x110, 1, arg10, count);
    effect = allocation;
    if (effect == 0) {
        return 0;
    }
    memcpy(&effect->descriptor, arg0, 0x58);
    effect->type = arg2;
    effect->variant = arg3;
    effect->flag72 = arg4;
    effect->flag73 = arg5;
    effect->flag74 = 0;
    bzero(effect->instances, 0x10);
    cursor = effect->transform;
    quad_set_texture_coordinates(cursor, effect->descriptor.texture, arg6);
    quad_set_vertex_colors((Vtx_t *)cursor, arg1);
    effect->active = 1;
    effect->state = 0;
    effect->scale = -10000.0f;
    effect->field98 = 0;
    effect->flag95 = 0;
    effect->flag94 = 0;
    effect->field90 = 0;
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

void *func_1513D4B8(BeamEffectParams *arg0, void *arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, u8 arg6, s32 arg7, u8 arg8, s32 group) {
    return beam_effect_create_with_colors(arg0, arg1, arg2, arg3, arg4, arg5, arg6, 0, 0, arg7, arg8, group);
}

void *beam_effect_create(BeamEffectParams *arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, s32 arg6, u8 arg7, s32 group) {
    return beam_effect_create_with_colors(arg0, &gBeamDefaultColors, arg1, arg2, arg3, arg4, arg5,
                  0, 0, arg6, arg7, group);
}
s32 func_1513D6FC(void *, s16, f32, f32, s32, s32, s32);

void *beam_effect_create_on_ground_with_lights(BeamEffectParams *arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4,
                    u8 arg5, s16 angle, f32 arg7, f32 arg8, s32 arg9,
                    s32 arg10, s32 maxLights, s32 mask, u8 arg13, s32 arg14,
                    u8 arg15, s32 group) {
    BeamEffect *sp3C;
    BeamEffect *temp_v0;

    if (arg1 == 0) {
        arg1 = (s32)&gBeamDefaultColors;
    }
    temp_v0 = beam_effect_create_with_colors(arg0, (void *)arg1, arg2, arg3, arg4, 0xC, arg5,
                            maxLights, mask, arg14 + 0x18, arg15, group);
    sp3C = temp_v0;
    if ((temp_v0 != 0) &&
        (func_1513D6FC((u8 *)(temp_v0 + 1), angle, arg7, arg8,
                       arg9, arg10, arg13) == 0)) {
        effect_destroy((void *)sp3C);
        return 0;
    }
    return (void *)sp3C;
}
void *beam_effect_create_on_ground(BeamEffectParams *arg0, s32 arg1, u8 arg2, u8 arg3, u8 arg4, u8 arg5, s16 angle, f32 arg7, f32 arg8, s32 arg9, s32 arg10, u8 arg11, s32 arg12, u8 arg13, s32 group) {
    return beam_effect_create_on_ground_with_lights(arg0, arg1, arg2, arg3, (s32)arg4, (s32)arg5, (s32)angle,
                         arg7, arg8, arg9, arg10, 0, 0, (s32)arg11, arg12, (s32)arg13, group);
}
s32 collision_triangle_slopes(s16 **arg0, s16 (*arg1)[3], f32 *arg2, f32 *arg3);
s32 triangle_get_normal(void *arg0, void *arg1, void *arg2, void *arg3);
s32 vector_normalize(Vec3f *arg0, Vec3f *arg1, f32 *arg2, f32 *arg3);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_1513D6FC(void *arg0, s16 angle, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    if ((u8)arg6 != 0) {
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
        x2 = arg2 * sinA;
        z1 = arg3 * sinA;
        x1 = arg3 * cosA;
        z2 = -(arg2 * cosA);
        if (collision_triangle_slopes((s16 **)arg4, (s16 (*)[3])arg5, &slopeX, &slopeZ) == 0) {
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
        ((f32 *)arg0)[0] = sx * x1;
        ((f32 *)arg0)[1] = sx * yx + sz * yz + 0.5f;
        ((f32 *)arg0)[2] = sz * z1;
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
        ((f32 *)arg0)[3] = sx * x2;
        ((f32 *)arg0)[4] = sx * yx + sz * yz + 0.5f;
        ((f32 *)arg0)[5] = sz * z2;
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
        if (triangle_get_normal((void *)arg5, &u, &v, &w) == 0) {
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

            p = arg2 * sinB;
            q = arg2 * cosB;
            ((f32 *)arg0)[0] = p * u.x + q * v.x;
            ((f32 *)arg0)[1] = p * u.y + q * v.y;
            ((f32 *)arg0)[2] = p * u.z + q * v.z;
            r = -arg3 * cosB;
            s = arg3 * sinB;
            ((f32 *)arg0)[3] = r * u.x + s * v.x;
            ((f32 *)arg0)[4] = r * u.y + s * v.y;
            ((f32 *)arg0)[5] = r * u.z + s * v.z;
        }
        return 1;
    }
    return 1;
}

Gfx *beam_effect_draw(Gfx *gdl, Game169510Effect *owner, s16 viewport) {
    s32 mode;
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
            if (owner->instances[viewport] != 0) {
                memory_set_tag((void *)owner->instances[viewport], 2);
                owner->instances[viewport] = 0;
            }
            return gdl;
        }
        renderMode = owner->descriptor.modes & 0xFF;
        combineMode = (owner->descriptor.modes & 0xFF00) >> 8;
        savedFlags = owner->descriptor.flags & 0xC000;
        if ((owner->descriptor.flags & 0x01000000) && owner->descriptor.visibility != NULL &&
            !(owner->descriptor.visibility[1] & (1 << viewport))) {
            if (owner->instances[viewport] != 0) {
                memory_set_tag((void *)owner->instances[viewport], 2);
                owner->instances[viewport] = 0;
            }
            return gdl;
        }
        vertices = gBeamEffectVertexCallbacks[owner->flag73](owner, viewport);
        if (vertices == NULL) {
            if (owner->instances[viewport] != 0) {
                memory_set_tag((void *)owner->instances[viewport], 2);
                owner->instances[viewport] = 0;
            }
            return gdl;
        }
        mode = (owner->descriptor.flags & 0x04000000) ? owner->descriptor.unk_50 : 0;
        gdl = (Gfx *)effect_draw_lights((s32)gdl, (u8 *)&owner->attachment, 0, 0, 0, viewport,
                                   &owner->descriptor.position.x, 2,
                                   mode);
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

void beam_effect_call_event(BeamEffect *arg0, s32 arg1, u8 arg2) {
    s32 index;

    if (!(arg0->flags & 0x400000)) {
        index = 0;
        goto dispatch;
    }
    switch (arg0->callbackSet) {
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
    gBeamEffectEventCallbacks[index](arg0, arg1, arg2);
}
void func_1513E070(s32 arg0, s32 arg1, s32 arg2) {
}

void beam_effect_follow_owner_event(BeamEffect *arg0, EffectEvent *arg1, u8 arg2) {
    EffectOwner *state;

    state = (EffectOwner *)(arg0 + 1);
    if (arg2 == 0x1A) {
        if ((arg1->subject.address == *(s32 *)state) ||
            (state->actorKey == arg1->unk_04.key)) {
            effect_destroy(arg0);
        }
        return;
    }
    if (arg2 != 0x2D) {
        return;
    }
    if (arg1->subject.address == *(s32 *)state) {
        *(s32 *)state = arg1->unk_04.address;
        state->actorKey = arg1->unk_09;
    } else if (arg1->unk_04.address == *(s32 *)state) {
        *(s32 *)state = arg1->subject.address;
        state->actorKey = arg1->unk_08;
    }
}
void func_1513E134(void) {
}
/* Call context: effect_cos_byte: unique active project prototype */

void quad_effect_set_flat_vertices(Game169510DrawOwner *quad, f32 x, f32 y, f32 z, f32 width, f32 depth, u8 angle) {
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
s32 quad_effect_set_triangle_vertices(Game169510DrawOwner *owner, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, u8 arg8) {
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
    cosA = effect_cos_byte(arg8 - 0x40);
    sinA = effect_cos_byte(arg8);
    if (arg2 != 0) {
        if (triangle_get_normal((void *)arg2, &u, &v, NULL) == 0) {
            return 0;
        }
        vector_normalize(&u, &u, NULL, NULL);
        vector_normalize(&v, &v, NULL, NULL);
        {
            f32 p;
            f32 q;
            f32 r;
            f32 s;

            p = arg6 * sinA;
            q = arg6 * cosA;
            ax = p * u.x + q * v.x;
            ay = p * u.y + q * v.y;
            az = p * u.z + q * v.z;
            r = -arg7 * cosA;
            s = arg7 * sinA;
            bx = r * u.x + s * v.x;
            by = r * u.y + s * v.y;
            bz = r * u.z + s * v.z;
        }
        vtx[0].v.ob[0] = arg3 - ax + bx;
        vtx[0].v.ob[1] = arg4 - ay + by;
        vtx[0].v.ob[2] = arg5 - az + bz;
        vtx[1].v.ob[0] = arg3 + ax + bx;
        vtx[1].v.ob[1] = arg4 + ay + by;
        vtx[1].v.ob[2] = arg5 + az + bz;
        vtx[2].v.ob[0] = arg3 + ax - bx;
        vtx[2].v.ob[1] = arg4 + ay - by;
        vtx[2].v.ob[2] = arg5 + az - bz;
        vtx[3].v.ob[0] = arg3 - ax - bx;
        vtx[3].v.ob[1] = arg4 - ay - by;
        vtx[3].v.ob[2] = arg5 - az - bz;
        return 1;
    } else {
        if (collision_triangle_slopes((s16 **)arg1, (s16 (*)[3])arg2, &slopeX, &slopeZ) == 0) {
            return 0;
        }
        ws = arg6 * sinA;
        dc = arg7 * cosA;
        ds = arg7 * sinA;
        wc = arg6 * cosA;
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
            vtx->v.ob[0] = corners[i][0] * sx + arg3;
            vtx->v.ob[1] = sx * dx + arg4 + sz * dz + 0.5f;
            vtx->v.ob[2] = corners[i][1] * sz + arg5;
            vtx++;
        }
        return 1;
    }
}

typedef struct Game169510Motion {
    u8 unk_0[8];
    f32 vx, vy, vz;
    f32 vrx, vry, vrz;
    f32 vsx, vsy, vsz;
    f32 ay;
} Game169510Motion;

typedef struct Game169510ScaledOwner {
    u8 unknown0[0x2C];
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
    Game169510Motion motion;
} Game169510ScaledOwner;

s32 beam_effect_update_motion(Game169510ScaledOwner *owner) {
    Game169510Motion *motion = &owner->motion;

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

typedef struct Game169510ScaledVertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game169510ScaledVertex;

void double_buffer_get(void *, s16, s32, void **, u8 *);
void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void *func_1513E83C(Game169510ScaledOwner *owner, s16 arg1) {
    f32 matrix[4][4];
    s16 index;
    Game169510ScaledVertex *vertices;
    void *result;
    f32 coords[4][3];

    {
        u8 fresh;

        double_buffer_get(owner->buffers, arg1, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                memcpy(owner->buffers[arg1], owner->templateData, 0x40);
                memcpy(owner->buffers[arg1] + 0x40, owner->templateData, 0x40);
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

void *func_1513EAD8(void *arg0, s32 arg1, s16 arg2) {
    Game169510ScaledVertex *vertices;
    Game169510ScaledVertex *result;
    s16 coords[4][3];
    f32 heightDelta, heightScale, directionZ, directionX;
    u8 fresh;

    double_buffer_get(((BeamEffect *)arg0)->vertexBuffers, arg2, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy((u8 *)((BeamEffect *)arg0)->vertexBuffers[arg2], ((BeamEffect *)arg0)->templateVertices, 0x40);
            memcpy((Vtx *)((BeamEffect *)arg0)->vertexBuffers[arg2] + 4, ((BeamEffect *)arg0)->templateVertices, 0x40);
        }
    } else {
        return 0;
    }
    directionZ = gViewYawSin[arg2] * ((Game169510ScaledOwner *)arg0)->width;
    directionX = gViewYawCos[arg2] * ((Game169510ScaledOwner *)arg0)->width;
    heightScale = ((Game169510ScaledOwner *)arg0)->sy * ((Game169510ScaledOwner *)arg0)->height;
    heightDelta = ((Game169510ScaledOwner *)arg0)->height - heightScale;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    coords[3][0] = coords[0][0] = (s16)(s32)(((Game169510ScaledOwner *)arg0)->x + directionX);
    coords[1][1] = coords[0][1] = (s16)(s32)(((Game169510ScaledOwner *)arg0)->y - heightScale);
    coords[3][2] = coords[0][2] = (s16)(s32)(((Game169510ScaledOwner *)arg0)->z - directionZ);
    coords[2][0] = coords[1][0] = (s16)(s32)(((Game169510ScaledOwner *)arg0)->x - directionX);
    coords[3][1] = coords[2][1] = (s16)(s32)(((Game169510ScaledOwner *)arg0)->y + heightDelta);
    coords[2][2] = coords[1][2] = (s16)(s32)(((Game169510ScaledOwner *)arg0)->z + directionZ);
    if (*(u8 *)((u8 *)&arg1 + 3) != 0) {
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
void *func_1513EAD8(void *arg0, s32 arg1, s16 arg2);

void func_1513EDB4(void *arg0, s16 arg1) {
    func_1513EAD8(arg0, 0, arg1);
}
void *func_1513EDE4(void *arg0, s16 arg1) {
    return func_1513EAD8(arg0, 1, arg1);
}
void *func_1513EE14(Game169510ScaledOwner *owner, s16 arg1) {
    Game169510ScaledVertex *vertices;
    void *result;
    f32 matrix[4][4];
    f32 corners[4][2];
    f32 points[4][3];
    u8 fresh;

    double_buffer_get(owner->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(owner->buffers[arg1], owner->templateData, 0x40);
            memcpy(owner->buffers[arg1] + 0x40, owner->templateData, 0x40);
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

void *func_1513F114(Game169510ScaledOwner *owner, s16 arg1) {
    Game169510ScaledVertex *vertices;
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

    double_buffer_get(owner->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(owner->buffers[arg1], owner->templateData, 0x40);
            memcpy(owner->buffers[arg1] + 0x40, owner->templateData, 0x40);
        }
    } else {
        return NULL;
    }
    directionZ = gViewYawSin[arg1];
    directionX = gViewYawCos[arg1];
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

void beam_effect_build_axis_vertices_from_data(s32 arg0, s16 arg1) {
    beam_effect_build_axis_vertices(arg0, arg0 + 0x110, arg0 + 0x11C, arg1);
}
s16 func_15143044(u8, s32);


Gfx *render_set_combine_mode(Gfx *gdl, u8 arg1, u8 *arg2) {
    s32 v0;
    const u8 *p;

    v0 = func_15143044(arg1, 0);
    if (v0 != gEffectCombineMode) {
        if (*arg2 == 1) {
            gDPPipeSync(gdl++);
            *arg2 = 0;
        }
        p = D_800A4BA8[arg1];
        gDPSetCombine(gdl++,
            GCCc0w0(p[0], p[2], p[4], p[6]) | GCCc1w0(p[8], p[10]),
            GCCc0w1(p[1], p[3], p[5], p[7]) | GCCc1w1(p[9], p[12], p[14], p[11], p[13], p[15]));
        gEffectCombineMode = v0;
    }
    return gdl;
}
void beam_effect_set_callbacks(void *arg0, u8 updateCallback, u8 updateCallback2, u8 expiredCallback, u8 vertexCallback) {
    ((BeamEffect *)arg0)->updateCallback = updateCallback;
    ((BeamEffect *)arg0)->updateCallback2 = updateCallback2;
    ((BeamEffect *)arg0)->expiredCallback = expiredCallback;
    ((BeamEffect *)arg0)->vertexCallback = vertexCallback;
}
void quad_effect_set_callbacks(QuadEffect *arg0, u8 updateCallback, u8 expiredCallback) {
    arg0->updateCallback = updateCallback;
    arg0->expiredCallback = expiredCallback;
}

typedef struct Game169510Grow {
    u8 unk_00[0x18];
    f32 rate;
} Game169510Grow;

s32 beam_effect_grow(BeamEffect *arg0) {
    f32 rate;

    rate = ((Game169510Grow *)(arg0 + 1))->rate;
    arg0->width = (arg0->width + (rate * gFrameTimeStep));
    arg0->height = (arg0->height + (rate * gFrameTimeStep));
    return 1;
}

typedef struct Game169510Velocity {
    f32 x, y, z;
    f32 gravity;
    f32 damping;
    f32 rx, ry, rz;
} Game169510Velocity;

s32 beam_effect_move_with_gravity(Game169510ScaledOwner *owner) {
    Game169510Velocity *velocity;
    Vec3f previous;
    u32 ticks;

    velocity = (Game169510Velocity *)&owner->motion;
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

void *beam_effect_build_ribbon_vertices(struct Game169510ScaledOwner *, u8, struct BeamRibbonScale *, s16);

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

void *beam_effect_build_ribbon_vertices(Game169510ScaledOwner *owner, u8 startPairFirst, BeamRibbonScale *scale,
                                        s16 view) {
    Game169510ScaledVertex *vertices;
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
void quad_set_texture_coordinates(void *arg0, u8 arg1, u8 arg2) {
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

    if (arg1 == 0xFF) {
        return;
    }
    p = &gTextureSources[arg1];
    w = p->width - 1;
    h = p->height - 1;
    a = (arg2 & 1) ? (w << 6) : 0;
    ((LocalVtx *)arg0)[3].v.tc[0] = a;
    ((LocalVtx *)arg0)[0].v.tc[0] = a;
    a = (arg2 & 1) ? 0 : (w << 6);
    ((LocalVtx *)arg0)[2].v.tc[0] = a;
    ((LocalVtx *)arg0)[1].v.tc[0] = a;
    a = (arg2 & 2) ? (h << 6) : 0;
    ((LocalVtx *)arg0)[1].v.tc[1] = a;
    ((LocalVtx *)arg0)[0].v.tc[1] = a;
    a = (arg2 & 2) ? 0 : (h << 6);
    ((LocalVtx *)arg0)[3].v.tc[1] = a;
    ((LocalVtx *)arg0)[2].v.tc[1] = a;
}
void quad_set_vertex_colors(Vtx_t *arg0, Game169510CornerRow *arg1) {
    arg0->flag = arg1->flag;
    arg0->cn[0] = arg1->color[0];
    arg0->cn[1] = arg1->color[1];
    arg0->cn[2] = arg1->color[2];
    arg0->cn[3] = arg1->color[3];
    arg0->flag = 0;
    arg0++;
    arg1++;

    arg0->flag = arg1->flag;
    arg0->cn[0] = arg1->color[0];
    arg0->cn[1] = arg1->color[1];
    arg0->cn[2] = arg1->color[2];
    arg0->cn[3] = arg1->color[3];
    arg0->flag = 0;
    arg0++;
    arg1++;

    arg0->flag = arg1->flag;
    arg0->cn[0] = arg1->color[0];
    arg0->cn[1] = arg1->color[1];
    arg0->cn[2] = arg1->color[2];
    arg0->cn[3] = arg1->color[3];
    arg0->flag = 0;
    arg0++;
    arg1++;

    arg0->flag = arg1->flag;
    arg0->cn[0] = arg1->color[0];
    arg0->cn[1] = arg1->color[1];
    arg0->cn[2] = arg1->color[2];
    arg0->cn[3] = arg1->color[3];
    arg0->flag = 0;
}
typedef struct Game169510RenderOwner {
    u8 pad00[0x2C];
    f32 width, height, x, y, z, rx, ry, rz;
    u8 pad4C[0x74];
    u8 templateData[0x40];
    u8 *buffers[1];
} Game169510RenderOwner;
typedef struct Game169510Vertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game169510Vertex;
void double_buffer_get(void *, s16, s32, void **, u8 *);
void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);

void *func_15140190(Game169510RenderOwner *arg0, s16 arg1) {
    Game169510Vertex *vertices;
    void *result;
    f32 matrix[4][4];
    f32 coords[4][3];
    u8 index;

    {
        u8 fresh;

        double_buffer_get(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                memcpy(arg0->buffers[arg1], arg0->templateData, 0x40);
                memcpy(arg0->buffers[arg1] + 0x40, arg0->templateData, 0x40);
            }
        } else {
            return 0;
        }
    }
    coords[0][0] = arg0->width;
    coords[0][1] = arg0->height;
    coords[0][2] = 0.0f;
    coords[1][0] = -arg0->width;
    coords[1][1] = arg0->height;
    coords[1][2] = 0.0f;
    coords[2][0] = -arg0->width;
    coords[2][1] = -arg0->height;
    coords[2][2] = 0.0f;
    coords[3][0] = arg0->width;
    coords[3][1] = -arg0->height;
    coords[3][2] = 0.0f;
    matrix_rotate(matrix, arg0->rx, arg0->ry, arg0->rz);
    matrix[3][0] = arg0->x;
    matrix[3][1] = arg0->y;
    matrix[3][2] = arg0->z;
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

void beam_effect_send_event(void *arg0, u8 arg1) {
    effect_send_event(gBeamEffectTypes, 4, (s32) arg0, arg1);
}

void quad_effect_send_event(s32 arg0, u8 arg1) {
    effect_send_event(gQuadEffectTypes, 3, arg0, arg1);
}
s32 beam_effect_build_axis_vertices(s32 arg0, s32 arg1, s32 arg2, s16 arg3) {
    Game169510Vertex *vertices;
    Game169510Vertex *result;
    f32 ax, ay, az, bx, by, bz;

    {
        u8 fresh;

        double_buffer_get(((BeamEffect *)arg0)->vertexBuffers, arg3, 0x40, (void **)&vertices, &fresh);
        result = vertices;
        if (vertices != 0) {
            if (fresh != 0) {
                memcpy((u8 *)((BeamEffect *)arg0)->vertexBuffers[arg3], ((BeamEffect *)arg0)->templateVertices, 0x40);
                memcpy((Vtx *)((BeamEffect *)arg0)->vertexBuffers[arg3] + 4, ((BeamEffect *)arg0)->templateVertices, 0x40);
            }
        } else {
            return 0;
        }
    }
    ax = ((f32 *)arg1)[0] * ((Game169510RenderOwner *)arg0)->width;
    ay = ((f32 *)arg1)[1] * ((Game169510RenderOwner *)arg0)->width;
    az = ((f32 *)arg1)[2] * ((Game169510RenderOwner *)arg0)->width;
    bx = ((f32 *)arg2)[0] * ((Game169510RenderOwner *)arg0)->height;
    by = ((f32 *)arg2)[1] * ((Game169510RenderOwner *)arg0)->height;
    bz = ((f32 *)arg2)[2] * ((Game169510RenderOwner *)arg0)->height;
    vertices[0].x = (s32)(((Game169510RenderOwner *)arg0)->x + ax + bx);
    vertices[0].y = (s32)(((Game169510RenderOwner *)arg0)->y + ay + by);
    vertices[0].z = (s32)(((Game169510RenderOwner *)arg0)->z + az + bz);
    vertices[0].flag = 0;
    vertices[1].x = (s32)(((Game169510RenderOwner *)arg0)->x - ax + bx);
    vertices[1].y = (s32)(((Game169510RenderOwner *)arg0)->y - ay + by);
    vertices[1].z = (s32)(((Game169510RenderOwner *)arg0)->z - az + bz);
    vertices[1].flag = 0;
    vertices[2].x = (s32)(((Game169510RenderOwner *)arg0)->x - ax - bx);
    vertices[2].y = (s32)(((Game169510RenderOwner *)arg0)->y - ay - by);
    vertices[2].z = (s32)(((Game169510RenderOwner *)arg0)->z - az - bz);
    vertices[2].flag = 0;
    vertices[3].x = (s32)(((Game169510RenderOwner *)arg0)->x + ax - bx);
    vertices[3].y = (s32)(((Game169510RenderOwner *)arg0)->y + ay - by);
    vertices[3].z = (s32)(((Game169510RenderOwner *)arg0)->z + az - bz);
    vertices[3].flag = 0;
    return (s32)result;
}

s32 effect_list_sort_by_texture(s32 arg0, s32 arg1, s32 arg2, s16 arg3) {
    Game169510Effect head;
    EffectLink **slot;
    Game169510Effect *it;
    Game169510Effect *node;
    Game169510Effect *next;
    Game169510Effect *prev;
    s32 key;
    s32 other;

    if (arg3 != 0) {
        return arg0;
    }
    slot = &gEffectLists[arg2][arg1];
    it = (Game169510Effect *)*slot;
    head.descriptor.texture = 0;
    head.descriptor.frame = 0;
    head.link.next = (EffectLink *)it;
    it->link.prev = (EffectLink *)&head;
    if (it != NULL) {
        for (node = (Game169510Effect *)it->link.next; node != NULL; node = next) {
            prev = (Game169510Effect *)node->link.prev;
            next = (Game169510Effect *)node->link.next;
            key = (node->descriptor.texture << 8) + (node->descriptor.frame >> 16);
            for (it = prev; it != NULL; it = (Game169510Effect *)it->link.prev) {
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
    return arg0;
}

typedef s32 (*Game169510Callback)(u8 *);
typedef s32 (*Game169510Update)(void *);
typedef Vtx *(*Game169510Vertices)(Game169510Effect *, s16);
typedef void (*Game169510Hook)(void);
typedef void (*Game169510Event)(void *, s32, u8);

s32 quad_effect_update_fade_out(QuadEffect *);
s32 func_150B961C(void *);
s32 func_150BA35C(void *);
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
s32 func_150B9560(BeamEffect *);
s32 func_150BA37C(void *);
s32 func_1514A4EC(void *);
s32 func_1514A594(void *);
s32 func_1518EF54(void *);
s32 func_1518F058(void *);
s32 func_150DB114(void *);
s32 flame_jet_beam_move(void *);
s32 func_151AC9EC(BeamEffect *);
s32 func_15190F9C(u8 *);
s32 func_15191520(void *);
s32 liquid_splash_flat_update(BeamEffect *);
s8 func_150E6230(void *);
s32 func_151B118C(void *);
s32 func_151B1828(u8 *);
s32 func_1514B87C(BeamEffect *);
s32 func_150CD17C(void *);
s32 func_150C308C(void *);
s8 bullet_update(void *);
s32 func_150AE35C(s32);
s32 tripwire_beam_update(BeamEffect *);
s32 rocket_ribbon_update(void *);
s32 func_151CEA20(void *);
s32 lightning_beam_update(void *);
s32 func_150F00EC(u8 *);
s32 flamethrower_beam_move(void *);
s32 func_1514C258(s32);
s32 func_1514C288(s32);
s32 beam_effect_grow_by_xz_rates(void *);
s32 func_151B8CFC(u8 *);
s32 func_150F7E20(u8 *);
s32 func_15141928(void *);
s32 func_150F3214(u8 *);
s32 func_1519EF04(void *);
s32 canyon_zone_beam_update(void *);
s32 func_15102D90(void *);
s32 func_150B95FC(void *);
s32 func_150BA424(void *);
void flare_beam_update_linked_position(void *);
s32 func_1514A19C(void *);
s32 func_1514A380(void *);
s32 func_1514A498(void *);
s32 func_1518F108(void *);
s32 func_1518F15C(void *);
s32 func_1518F1A0(void *);
s32 func_150DB630(void *);
s32 flame_jet_beam_grow_and_fade(void *);
s32 func_1518F384(u8 *);
s32 flame_flicker(u8 *);
s32 flame_grow(u8 *);
s32 flame_shrink(void *);
s32 flame_rise_and_shrink(void *);
s32 func_151ACA20(void *);
s32 func_1519187C(void *);
s32 liquid_splash_flat_update_2(u8 *);
s32 liquid_splash_sprite_update_2(BeamEffect *);
s32 func_150E679C(void *);
s32 dinosaur_ground_mark_update(u8 *);
s32 buga_ground_mark_update(void *);
s32 ground_impact_mark_update(u8 *);
s32 func_150C2FCC(void *);
s32 ground_stain_update_growing(void *);
s32 func_151B1478(void *);
s32 flame_shrink_with_acceleration(void *);
s32 func_1514B8B0(void *);
s32 func_151022AC(u8 *);
s32 flare_beam_flicker_size(u8 *);
s32 flare_beam_cycle_size(void *);
s32 flamethrower_beam_shrink_and_fade(u8 *);
void func_1514BE00(u8 *);
void func_1514BF7C(u8 *);
s32 func_151BE210(u8 *);
s32 func_150D317C(BeamEffect *);
s32 func_150D4CC4(void *);
s32 flame_column_update(u8 *);
s32 flare_beam_pulse_size(u8 *);
s32 func_151BE6CC(void *);
s32 func_150FD514(BeamEffect *);
s32 flame_emit_puff_on_expiry(void *);
s32 func_1514C2B8(void *);
void * func_15149FD0(void *, s16);
void * beam_build_vertices_to_progress(void *, s16);
void * func_1518E73C(void *, s16);
void * func_1518EB10(void *, s16);
void * func_150DB2D8(void *, s16);
void * func_150DB714(void *, s16);
void * flame_jet_beam_build_vertices(void *, s16);
void * flame_build_vertices(void *, s16);
void * func_151AC810(void *, s16);
void * func_1519108C(u8 *, s16);
void * liquid_splash_sprite_build_vertices(void *, s16);
void * func_150E63A0(void *, s16);
void * func_151B14AC(u8 *, s16);
void * func_150CD59C(void *, s16);
void * func_151019C4(void *, s16);
void * func_15101F50(u8 *, s32);
void * bullet_write_vertices(void *, s16);
void * func_150AE36C(BeamEffect *, s16);
void * func_15102EB8(void *, s16);
void * tripwire_beam_build_vertices(void *, s16);
void rocket_ribbon_build_vertices(void *, s16);
void * flamethrower_beam_build_vertices(void *, s16);
void * func_151BE4B8(void *, s16);
void * func_150D2D6C(void *, s16);
void * flame_column_build_vertices(void *, s16);
void func_150F7F58(s32, s16);
void * func_150FDBA0(void *, s16);
void func_150F337C(s32, s16);
s32 canyon_zone_beam_build_vertices(s32, s16);
s32 func_15101378(void *);
Vtx *flare_beam_build_vertices(Game169510Effect *, s16);
void func_15101090(void *);
void func_151011E8(u8 *);
void flare_beam_call_free_later(void *);
void tripwire_beam_free_later(void *);
void func_150EF7B0(void *);
void func_151BE674(void *);
void func_150F6420(void *);
void flame_column_free_later(void *);
void func_150FDCAC(void *);
void func_15101148(void *);
void func_15101210(u8 *);
void flare_beam_call_free(void *);
void tripwire_beam_free(void *);
void func_150EF860(void *);
void func_151BE6A0(void *);
void func_150F644C(void *);
void flame_column_free(void *);
void func_150FDCD8(void *);
void func_15102D50(s32, s32, u8);
void tripwire_beam_event(BeamEffect *, void *, u8);
void flare_beam_call_event(u8 *, u8 *, u8);
void func_150EF910(BeamEffect *, EffectEvent *, u8);
void func_151BE604(s32, s32, u8);
void bullet_owner_event(BeamEffect *, EffectEvent *, u8);
void func_150FDB0C(u8 *, u8 *, u8);
void func_150F31D4(s32, s32, u8);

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
    (Game169510Callback)quad_effect_update_fade_out,
    (Game169510Callback)func_150B961C,
    (Game169510Callback)func_150BA35C,
    (Game169510Callback)quad_effect_fade_32_slot_4,
    (Game169510Callback)quad_effect_fade_32_slot_5,
    (Game169510Callback)quad_effect_fade_from_tail,
    (Game169510Callback)actor_state_update_surface_mark,
    (Game169510Callback)actor_state_update_mark_8,
    (Game169510Callback)actor_state_update_mark_9,
    (Game169510Callback)quad_effect_fade_32_slot_10,
    (Game169510Callback)quad_effect_fade_32_slot_11,
    (Game169510Callback)stomp_quad_fade,
    (Game169510Callback)quad_effect_fade_out,
};
s32 (*gQuadEffectExpiredCallbacks[])(u8 *) = {
    NULL,
    (Game169510Callback)actor_state_detach_surface_mark,
    (Game169510Callback)actor_state_detach_mark_8,
    (Game169510Callback)actor_state_detach_mark_9,
};
s32 (*gBeamEffectUpdateCallbacks[])(void *) = {
    NULL,
    (Game169510Update)beam_effect_update_motion,
    (Game169510Update)flare_beam_update_on_joint,
    (Game169510Update)func_150B9560,
    (Game169510Update)func_150BA37C,
    (Game169510Update)func_1514A4EC,
    (Game169510Update)func_1514A594,
    (Game169510Update)func_1518EF54,
    (Game169510Update)func_1518F058,
    (Game169510Update)func_150DB114,
    (Game169510Update)flame_jet_beam_move,
    (Game169510Update)func_151AC9EC,
    (Game169510Update)func_15190F9C,
    (Game169510Update)func_15191520,
    (Game169510Update)liquid_splash_flat_update,
    (Game169510Update)func_150E6230,
    (Game169510Update)func_151B118C,
    (Game169510Update)func_151B1828,
    (Game169510Update)func_1514B87C,
    (Game169510Update)func_150CD17C,
    (Game169510Update)func_150C308C,
    (Game169510Update)func_15101378,
    (Game169510Update)bullet_update,
    (Game169510Update)func_150AE35C,
    (Game169510Update)beam_effect_grow,
    (Game169510Update)beam_effect_move_with_gravity,
    (Game169510Update)tripwire_beam_update,
    (Game169510Update)rocket_ribbon_update,
    (Game169510Update)func_151CEA20,
    (Game169510Update)lightning_beam_update,
    (Game169510Update)func_150F00EC,
    (Game169510Update)flamethrower_beam_move,
    (Game169510Update)func_1514C258,
    (Game169510Update)func_1514C288,
    (Game169510Update)beam_effect_grow_by_xz_rates,
    (Game169510Update)func_151B8CFC,
    (Game169510Update)func_150F7E20,
    (Game169510Update)func_15141928,
    (Game169510Update)func_150F3214,
    (Game169510Update)func_1519EF04,
    (Game169510Update)canyon_zone_beam_update,
    (Game169510Update)func_15102D90,
};
s32 (*gBeamEffectUpdateCallbacks2[])(void *) = {
    NULL,
    (Game169510Update)func_150B95FC,
    (Game169510Update)func_150BA424,
    (Game169510Update)flare_beam_update_linked_position,
    (Game169510Update)func_1514A19C,
    (Game169510Update)func_1514A380,
    (Game169510Update)func_1514A498,
    (Game169510Update)func_1518F108,
    (Game169510Update)func_1518F15C,
    (Game169510Update)func_1518F1A0,
    (Game169510Update)func_150DB630,
    (Game169510Update)flame_jet_beam_grow_and_fade,
    (Game169510Update)func_1518F384,
    (Game169510Update)flame_flicker,
    (Game169510Update)flame_grow,
    (Game169510Update)flame_shrink,
    (Game169510Update)flame_rise_and_shrink,
    (Game169510Update)func_151ACA20,
    (Game169510Update)func_1519187C,
    (Game169510Update)liquid_splash_flat_update_2,
    (Game169510Update)liquid_splash_sprite_update_2,
    (Game169510Update)func_150E679C,
    (Game169510Update)dinosaur_ground_mark_update,
    (Game169510Update)buga_ground_mark_update,
    (Game169510Update)ground_impact_mark_update,
    (Game169510Update)func_150C2FCC,
    (Game169510Update)ground_stain_update_growing,
    (Game169510Update)func_151B1478,
    (Game169510Update)flame_shrink_with_acceleration,
    (Game169510Update)func_1514B8B0,
    (Game169510Update)func_150CD17C,
    (Game169510Update)func_151022AC,
    (Game169510Update)flare_beam_flicker_size,
    (Game169510Update)flare_beam_cycle_size,
    (Game169510Update)flamethrower_beam_shrink_and_fade,
    (Game169510Update)func_1514BE00,
    (Game169510Update)func_1514BF7C,
    (Game169510Update)func_151BE210,
    (Game169510Update)func_150D317C,
    (Game169510Update)func_150D4CC4,
    (Game169510Update)flame_column_update,
    (Game169510Update)flare_beam_pulse_size,
    (Game169510Update)func_151BE6CC,
    (Game169510Update)func_150FD514,
};
s32 (*gBeamEffectExpiredCallbacks[])(void *) = {
    NULL,
    (Game169510Update)flame_emit_puff_on_expiry,
    (Game169510Update)func_1514C2B8,
};
Game169510Vertices gBeamEffectVertexCallbacks[] = {
    (Game169510Vertices)func_1513E83C,
    (Game169510Vertices)flare_beam_build_vertices,
    (Game169510Vertices)func_15149FD0,
    (Game169510Vertices)func_1513F114,
    (Game169510Vertices)beam_build_vertices_to_progress,
    (Game169510Vertices)func_1518E73C,
    (Game169510Vertices)func_1518EB10,
    (Game169510Vertices)func_150DB2D8,
    (Game169510Vertices)func_150DB714,
    (Game169510Vertices)flame_jet_beam_build_vertices,
    (Game169510Vertices)flame_build_vertices,
    (Game169510Vertices)func_151AC810,
    (Game169510Vertices)beam_effect_build_axis_vertices_from_data,
    (Game169510Vertices)func_1519108C,
    (Game169510Vertices)liquid_splash_sprite_build_vertices,
    (Game169510Vertices)func_150E63A0,
    (Game169510Vertices)func_151B14AC,
    (Game169510Vertices)func_150CD59C,
    (Game169510Vertices)func_151019C4,
    (Game169510Vertices)func_15101F50,
    (Game169510Vertices)bullet_write_vertices,
    (Game169510Vertices)func_150AE36C,
    (Game169510Vertices)func_15102EB8,
    (Game169510Vertices)func_1513EE14,
    (Game169510Vertices)tripwire_beam_build_vertices,
    (Game169510Vertices)rocket_ribbon_build_vertices,
    (Game169510Vertices)flamethrower_beam_build_vertices,
    (Game169510Vertices)beam_effect_build_ribbon_side_pair,
    (Game169510Vertices)beam_effect_build_ribbon_start_pair,
    (Game169510Vertices)func_151BE4B8,
    (Game169510Vertices)func_15140190,
    (Game169510Vertices)func_150D2D6C,
    (Game169510Vertices)flame_column_build_vertices,
    (Game169510Vertices)func_150F7F58,
    (Game169510Vertices)func_1513EDB4,
    (Game169510Vertices)func_1513EDE4,
    (Game169510Vertices)func_150FDBA0,
    (Game169510Vertices)func_150F337C,
    (Game169510Vertices)canyon_zone_beam_build_vertices,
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
    (Game169510Hook)quad_effect_free_later,
    (Game169510Hook)quad_effect_free_later,
};
void (*gQuadEffectFreeCallbacks[])(void) = {
    (Game169510Hook)quad_effect_free,
    (Game169510Hook)quad_effect_free,
};
void (*gBeamEffectFreeLaterCallbacks[])(void) = {
    (Game169510Hook)beam_effect_free_later,
    (Game169510Hook)func_15101090,
    (Game169510Hook)func_151011E8,
    (Game169510Hook)flare_beam_call_free_later,
    (Game169510Hook)beam_effect_free_later,
    (Game169510Hook)beam_effect_free_later,
    (Game169510Hook)tripwire_beam_free_later,
    (Game169510Hook)func_150EF7B0,
    (Game169510Hook)func_151BE674,
    (Game169510Hook)func_150F6420,
    (Game169510Hook)flame_column_free_later,
    (Game169510Hook)func_150FDCAC,
    (Game169510Hook)beam_effect_free_later,
};
void (*gBeamEffectFreeCallbacks[])(void) = {
    (Game169510Hook)beam_effect_free,
    (Game169510Hook)func_15101148,
    (Game169510Hook)func_15101210,
    (Game169510Hook)flare_beam_call_free,
    (Game169510Hook)beam_effect_free,
    (Game169510Hook)beam_effect_free,
    (Game169510Hook)tripwire_beam_free,
    (Game169510Hook)func_150EF860,
    (Game169510Hook)func_151BE6A0,
    (Game169510Hook)func_150F644C,
    (Game169510Hook)flame_column_free,
    (Game169510Hook)func_150FDCD8,
    (Game169510Hook)beam_effect_free,
};
void (*gQuadEffectEventCallbacks)(s32, s32, u8) = (void (*)(s32, s32, u8))func_1513CFD0;
void (*gBeamEffectEventCallbacks[])(void *, s32, u8) = {
    (Game169510Event)func_1513E070,
    (Game169510Event)beam_effect_follow_owner_event,
    (Game169510Event)func_15102D50,
    (Game169510Event)tripwire_beam_event,
    (Game169510Event)flare_beam_call_event,
    (Game169510Event)func_150EF910,
    (Game169510Event)func_151BE604,
    (Game169510Event)func_151BE604,
    (Game169510Event)bullet_owner_event,
    (Game169510Event)func_150FDB0C,
    (Game169510Event)func_150F31D4,
};
