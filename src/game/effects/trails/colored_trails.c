#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/colored_trails.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void *memcpy(void *, const void *, u32);
void *trail_effect_create(TrailEffectParams *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

void *colored_trail_create(TrailEffectParams *params, void *extraSize, s32 motion, s32 ground, u8 eventKey,
                           s32 group) {
    TrailEffect *trail;
    TrailEffect *result;

    params->callbackSet = 0xA;
    trail = trail_effect_create(params, (void *)((s32)extraSize + 0x40), 0x10, 8, 8, 8, 0, 0,
                            ground, eventKey, group);
    if (trail == 0) {
        return 0;
    }
    result = trail;
    memcpy(trail->data, (void *)motion, 0x3C);
    return result;
}

typedef struct ColoredTrailPoint {
    Vec3f position;
    f32 velocityY;
} ColoredTrailPoint;

typedef struct ColoredTrailMotion {
    f32 width;
    f32 velocityX;
    f32 velocityY;          // start value of a point's vertical speed
    f32 velocityZ;
    f32 gravity;
    u8 flags;
    u8 primMode;
    u8 envMode;
    u8 secondRed;
    u8 secondGreen;
    u8 secondBlue;
    u8 alpha;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    u8 intensity;
    u8 renderMode;
    u8 combineMode;
    u8 unk_22[2];
    s32 geometrySet;
    s32 geometryClear;
    s16 fadeOutStart;       // with flag 4, alpha is at most timer * fadeOutRate once the falling timer is below this
    s16 fadeOutRate;
    s16 widthDecayStart;    // with flag 8, width is multiplied by widthDecayFactor once the timer is below this
    u8 widthDecayPaused;
    u8 unk_33;
    f32 widthDecayFactor;   // gFrameTicks times per update
    s8 pointCallback;       // into gColoredTrailPointCallbacks, -1 for none
    s8 lengthCallback; // into gColoredTrailLengthCallbacks, -1 for none
} ColoredTrailMotion;

s32 colored_trail_update_points(TrailEffect *trail) {
    ColoredTrailMotion *settings = trail->data;
    u8 callbackFailed = 0;
    ColoredTrailPoint *points = trail->points;
    Vec3f initial;
    s32 index;

    if (trail->count) {
        // RULE-EXCEPTION: write-only copy initial, the reference stores the tail point to 0x28($sp) (0x1515C3BC..0x1515C3D0)
        initial = points[trail->tail].position;
        index = trail->tail;
        if (index != trail->head) {
            do {
                // RULE-EXCEPTION: interchangeable, base then index gives addu $v0,$a3,$t6 at 0x1515C3FC; `&points[index]` swaps the operands (scores 10); the twin trail_motion_grow forms its point the same way round
                ColoredTrailPoint *point = points;

                point += index;
                point->position.x += settings->velocityX * gFrameTimeStep;
                point->position.y += point->velocityY * gFrameTimeStep + settings->gravity * gFrameTimeStep * gFrameTimeStep * 0.5f;
                point->position.z += settings->velocityZ * gFrameTimeStep;
                point->velocityY += settings->gravity * gFrameTimeStep;
                index++;
                if (index == trail->capacity) {
                    index = 0;
                }
            } while (index != trail->head);
        }
    }
    if (settings->pointCallback != -1) {
        callbackFailed = gColoredTrailPointCallbacks[settings->pointCallback](trail) == 0;
    }
    if (trail->count > 0) {
        trail->lightPosition = points[trail->tail].position;
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    if (callbackFailed != 0) {
        return 0;
    }
    return 1;
}
typedef s32 (*ColoredTrailLengthCallback)(void *, void *);

s32 colored_trail_update_fade(TrailEffect *trail) {
    ColoredTrailMotion *settings;
    s32 callbackFailed;
    u32 ticks;

    settings = trail->data;
    callbackFailed = 0;
    if (settings->lengthCallback != -1) {
        callbackFailed = (gColoredTrailLengthCallbacks[settings->lengthCallback](trail, settings) == 0) & 0xFF;
    }
    if (callbackFailed == 0) {
        if (settings->flags & 4) {
            s16 time = trail->timer;
            s32 alphaLimit;

            if (time < settings->fadeOutStart) {
                alphaLimit = time * settings->fadeOutRate;
                if (alphaLimit < settings->alpha) {
                    settings->alpha = alphaLimit;
                }
            }
        }
        if ((settings->flags & 8) && trail->timer < settings->widthDecayStart && settings->widthDecayPaused == 0) {
            ticks = gFrameTicks;
            if (ticks != 0) {
                do {
                    settings->width *= settings->widthDecayFactor;
                    ticks--;
                } while (ticks != 0);
            }
        }
    }
    if (callbackFailed != 0) {
        return 0;
    }
    return 1;
}
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
void double_buffer_get(void **, s16, s32, void **, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

Gfx *colored_trail_draw(TrailEffect *trail, Gfx *gdl, s16 viewport) {
    Vtx *vertices;
    ColoredTrailMotion *settings;
    u8 changed;
    Vec3f current;
    Vec3f previous;
    ColoredTrailPoint *points;
    s32 index;
    Vec3f *eye;
    s32 next;
    s32 stepS;
    s32 stepAlpha;
    s32 s;
    s32 fade;
    f32 dx, dy, dz;
    f32 ex, ey, ez;
    s16 red, green, blue, alpha;
    s16 red2, green2, blue2, alpha2;
    f32 nx, ny, nz;
    f32 lengthSq;
    s32 fadeAlpha;

    if (trail->count >= 2) {
        double_buffer_get(trail->buffers, viewport, (trail->capacity * 2 + 10) * sizeof(Vtx), (void **)&vertices,
                          NULL);
        if (vertices != NULL) {
            settings = trail->data;
            changed = 1;
            eye = &gCameras[viewport].position;
            points = trail->points;
            effect_get_prim_color(&red, &green, &blue, &alpha, settings->red, settings->green, settings->blue,
                          settings->colorAlpha, settings->secondRed, settings->secondGreen, settings->secondBlue,
                          settings->alpha, settings->intensity, settings->primMode);
            effect_get_env_color(&red2, &green2, &blue2, &alpha2, settings->red, settings->green, settings->blue,
                          settings->colorAlpha, settings->secondRed, settings->secondGreen, settings->secondBlue,
                          settings->alpha, settings->intensity, settings->envMode);
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[66], 0, 0, 0, 0, 0x42, 0, 0, &changed, 0x3E);
            gdl = render_set_combine_mode(gdl, settings->combineMode, &changed);
            gdl = render_set_geometry_mode(gdl, settings->geometrySet, settings->geometryClear);
            gdl = render_set_prim_color(gdl, 0, 0, red, green, blue, alpha, &changed);
            gdl = render_set_env_color(gdl, red2, green2, blue2, alpha2, &changed);
            gdl = render_set_other_mode(gdl, ((settings->flags & 1) ? 0x100000 : 0) | 0x80000 | gTextureLutMode | 0x2000 | 0xC00 | 0x80 | 0x20,
                                gRenderModes[settings->renderMode][0] | gRenderModes[settings->renderMode][1], &changed);
            index = trail->head - 1;
            index = (index < 0) ? trail->capacity - 1 : index;
            next = index - 1;
            next = (next < 0) ? trail->capacity - 1 : next;
            previous = points[index].position;
            current = points[next].position;
            stepS = 0x800 / (trail->count - 1);
            stepAlpha = 0xFF / (trail->count - 1);
            dx = previous.x - current.x;
            dy = previous.y - current.y;
            dz = previous.z - current.z;
            ex = previous.x - eye->x;
            ey = previous.y - eye->y;
            ez = previous.z - eye->z;
            nx = dy * ez - ey * dz;
            ny = dz * ex - ez * dx;
            nz = dx * ey - ex * dy;
            lengthSq = nx * nx + ny * ny + nz * nz;
            if (lengthSq == 0.0f) {
                nx = 0.0f;
                ny = 0.0f;
                nz = 0.0f;
            } else {
                f32 scale;

                scale = settings->width / sqrtf(lengthSq);
                nx *= scale;
                ny *= scale;
                nz *= scale;
            }
            vertices->v.ob[0] = previous.x + nx;
            vertices->v.ob[1] = previous.y + ny;
            vertices->v.ob[2] = previous.z + nz;
            vertices->v.tc[0] = 0;
            vertices->v.tc[1] = 0x3FF;
            vertices->v.cn[0] = 0xFF;
            vertices->v.cn[1] = 0xFF;
            vertices->v.cn[2] = 0xFF;
            vertices->v.cn[3] = 0;
            vertices->v.flag = 0;
            vertices++;
            vertices->v.ob[0] = previous.x - nx;
            vertices->v.ob[1] = previous.y - ny;
            vertices->v.ob[2] = previous.z - nz;
            vertices->v.tc[0] = 0;
            vertices->v.tc[1] = 0;
            vertices->v.cn[0] = 0xFF;
            vertices->v.cn[1] = 0xFF;
            vertices->v.cn[2] = 0xFF;
            vertices->v.cn[3] = 0;
            vertices->v.flag = 0;
            vertices++;
            s = stepS;
            fade = stepAlpha;
            do {
                index = next;
                dx = previous.x - current.x;
                dy = previous.y - current.y;
                dz = previous.z - current.z;
                ex = current.x - eye->x;
                ey = current.y - eye->y;
                ez = current.z - eye->z;
                nx = dy * ez - ey * dz;
                ny = dz * ex - ez * dx;
                nz = dx * ey - ex * dy;
                lengthSq = nx * nx + ny * ny + nz * nz;
                if (lengthSq == 0.0f) {
                    nx = 0.0f;
                    ny = 0.0f;
                    nz = 0.0f;
                } else {
                    f32 scale;

                    scale = settings->width / sqrtf(lengthSq);
                    nx *= scale;
                    ny *= scale;
                    nz *= scale;
                }
                fadeAlpha = (settings->alpha * fade) >> 8;
                fade += stepAlpha;
                vertices->v.ob[0] = current.x + nx;
                vertices->v.ob[1] = current.y + ny;
                vertices->v.ob[2] = current.z + nz;
                vertices->v.tc[0] = s;
                vertices->v.tc[1] = 0x3FF;
                vertices->v.cn[0] = 0xFF;
                vertices->v.cn[1] = 0xFF;
                vertices->v.cn[2] = 0xFF;
                vertices->v.cn[3] = fadeAlpha;
                vertices->v.flag = 0;
                vertices++;
                vertices->v.ob[0] = current.x - nx;
                vertices->v.ob[1] = current.y - ny;
                vertices->v.ob[2] = current.z - nz;
                vertices->v.tc[0] = s;
                s += stepS;
                vertices->v.tc[1] = 0;
                vertices->v.cn[0] = 0xFF;
                vertices->v.cn[1] = 0xFF;
                vertices->v.cn[2] = 0xFF;
                vertices->v.cn[3] = fadeAlpha;
                vertices->v.flag = 0;
                vertices++;
                gSPVertex(gdl++, vertices - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (--next < 0) {
                    next = trail->capacity - 1;
                }
                previous = current;
                current = points[next].position;
            } while (index != trail->tail);
        }
    }
    return gdl;
}

s32 colored_trail_grow(TrailEffect *trail, ColoredTrailMotion *motion) {
    s8 count;

    count = trail->count;
    if (count < trail->capacity - 1) {
        ColoredTrailPoint *points = trail->points;

        trail->count = count + 1;
        points[trail->head].position = trail->position;
        points[trail->head].velocityY = motion->velocityY;
        trail->head++;
        if (trail->head == trail->capacity) {
            trail->head = 0;
        }
    } else {
        motion->lengthCallback = -1;
    }
    return 1;
}
s32 colored_trail_shrink(TrailEffect *trail, s32 motion) {
    s32 active;
    s8 count;

    count = trail->count;
    active = 1;
    if (count >= 3) {
        trail->count = (s8) (count - 1);
        trail->head = (s8)(trail->head - 1);
        if (trail->head < 0) {
            trail->head = (s8)(trail->capacity - 1);
        }
    } else {
        active = 0;
    }
    return active;
}

s32 zone_create_colored_trail_emitter(Zone *zone) {
    s32 selectorOrEffect;
    struct { void *owner; f32 accumulator; s8 selector; } packet;

    packet.selector = (s8)zone->unk_18.w;
    selectorOrEffect = (u8)packet.selector;
    if ((selectorOrEffect < 0) || (selectorOrEffect >= 2)) {
        return 0;
    }
    packet.owner = zone;
    packet.accumulator = 0.0f;
    selectorOrEffect = (s32)timer_callback_object_create_without_draw_callback(0x12C, -1, 0x11, 0, 0xD, 0xC, 0xFF, 1);
    if (selectorOrEffect != 0) {
        memcpy((TimedEffect *)selectorOrEffect + 1, &packet, 0xC);
    }
    return selectorOrEffect;
}

typedef struct ColoredTrailEmitterPreset {
    f32 rateBase;
    f32 rateRange;
    s32 countBase;
    s32 countRange;
    f32 widthBase;
    f32 widthRange;
    f32 gravityBase;
    f32 gravityRange;
    f32 speedBase;
    f32 speedRange;
    s32 capacityBase;
    s32 capacityRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 fadeOutStart;
    s16 fadeOutRate;
    s16 widthDecayStart;
    f32 widthDecayFactor;
} ColoredTrailEmitterPreset;

/* The settings of the two emitter kinds: colored_trail_emitter_update takes the row of the effect's selector, and
 * zone_create_colored_trail_emitter creates the effect only for selector 0 or 1. Row 0 is all zero.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const ColoredTrailEmitterPreset gColoredTrailEmitterSettings[2] = {
    { 0.0f, 0.0f, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0.0f },
    { 0.0f, 0.033f, 5, 15, 6.0f, 9.0f, -2.2050002f, 0.753f, 20.1f, 10.1f, 3, 4, 16, 9, 6, 42, 6, 0.99000007f },
};

typedef struct ColoredTrailEmitterState {
    s16 *origin;
    f32 accumulator;
    u8 selector;
} ColoredTrailEmitterState;

typedef struct ColoredTrailEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    ColoredTrailEmitterState state;
} ColoredTrailEmitter;

void math_spherical_to_vector(s16, s16, f32, void *);
void colored_trail_emit(ColoredTrailEmission *, u8, s32);
f32 random_fraction();

void colored_trail_emitter_update(ColoredTrailEmitter *emitter) {
    const ColoredTrailEmitterPreset *settings;
    ColoredTrailEmitterState *state;
    ColoredTrailEmission descriptor;
    s32 randomAngle;

    settings = &gColoredTrailEmitterSettings[emitter->state.selector];
    state = &emitter->state;
    state->accumulator += settings->rateBase + random_fraction() * settings->rateRange;
    if (state->accumulator > 1.0f) {
        do {
            descriptor.countBase = settings->countBase;
            descriptor.countRange = settings->countRange;
            descriptor.widthBase = settings->widthBase;
            descriptor.widthRange = settings->widthRange;
            descriptor.gravityBase = settings->gravityBase;
            descriptor.gravityRange = settings->gravityRange;
            descriptor.speedBase = settings->speedBase;
            descriptor.speedRange = settings->speedRange;
            descriptor.yawBase = 0;
            descriptor.yawRange = 0xFF;
            descriptor.pitchBase = -0x3F;
            descriptor.pitchRange = 0x50;
            descriptor.capacityBase = settings->capacityBase;
            descriptor.capacityRange = settings->capacityRange;
            descriptor.lifeBase = settings->lifeBase;
            descriptor.lifeRange = settings->lifeRange;
            descriptor.trailFlags = 1;
            descriptor.motionFlags = 0xC;
            descriptor.primMode = 2;
            descriptor.envMode = 3;
            descriptor.secondColorBase[0] = 0xB4;
            descriptor.secondColorBase[1] = 0;
            descriptor.secondColorBase[2] = 0;
            descriptor.secondColorBase[3] = 0x9B;
            descriptor.secondColorRange[0] = 0x32;
            descriptor.secondColorRange[1] = 0x64;
            descriptor.secondColorRange[2] = 0;
            descriptor.secondColorRange[3] = 0x64;
            descriptor.colorBase[0] = 0xFF;
            descriptor.colorBase[1] = 0xFF;
            descriptor.colorBase[2] = 0xFF;
            descriptor.colorBase[3] = 0xFF;
            descriptor.colorRange[0] = 0;
            descriptor.colorRange[1] = 0;
            descriptor.colorRange[2] = 0;
            descriptor.colorRange[3] = 0;
            descriptor.intensityBase = 0xFF;
            descriptor.intensityRange = 0;
            descriptor.renderMode = 1;
            descriptor.combineMode = 0x24;
            descriptor.geometrySet = 0x200005;
            descriptor.geometryClear = 0x60600;
            descriptor.fadeOutStart = settings->fadeOutStart;
            descriptor.fadeOutRate = settings->fadeOutRate;
            descriptor.widthDecayStart = settings->widthDecayStart;
            descriptor.widthDecayPaused = 0;
            descriptor.widthDecayFactor = settings->widthDecayFactor;
            descriptor.pointCallback = -1;
            descriptor.lengthCallback = 0;
            randomAngle = random_u32();
            math_spherical_to_vector((s16)(randomAngle & 0xFF),
                         (s16)(0x40 - (random_u32() & 0x7F)),
                         (f32)state->origin[3], &descriptor.position);
            descriptor.position.x += (f32)state->origin[0];
            descriptor.position.y += (f32)state->origin[1];
            descriptor.position.z += (f32)state->origin[2];
            colored_trail_emit(&descriptor, emitter->eventKey, emitter->group);
            state->accumulator -= 1.0f;
        } while (state->accumulator > 1.0f);
    }
}

/*
 * This unit's complete .data section, 0x8008B080-0x8008B08C plus end-of-object padding to 0x8008B090.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gColoredTrailPointCallbacks[])(void *) = { NULL };
s32 (*gColoredTrailLengthCallbacks[])(void *, void *) = {
    (ColoredTrailLengthCallback)colored_trail_grow,
    (ColoredTrailLengthCallback)colored_trail_shrink,
};
