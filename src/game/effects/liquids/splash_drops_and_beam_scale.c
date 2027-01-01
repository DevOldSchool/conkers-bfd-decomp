#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/liquids/splash_drops_and_beam_scale.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_table_runs.md
 */

u8 liquid_get_level_kind(void);
void liquid_ripple_create(s32, f32, s16, s32, f32 *, u8, s32);

s32 surface_splash_trail_hit_water(TrailEffect *trail, s32 arg1, s32 arg2, s32 arg3, f32 hitHeight,
                  s32 triangle) {
    TrailMotion *motion;
    TrailMotionPoint *points;
    f32 values[3];

    motion = trail->data;
    points = trail->points;
    values[0] = points[trail->tail].position.x;
    values[1] = hitHeight;
    values[2] = points[trail->tail].position.z;
    liquid_ripple_create(liquid_get_level_kind() & 0xFF,
                  motion->width * 7.0f,
                  motion->alpha, triangle, values,
                  trail->eventKey, trail->link.group);
    motion->update = 4;
    return 1;
}
typedef struct SurfaceSplashDropPayload {
    s32 surface;
    s32 group;
    u8 kind;
} SurfaceSplashDropPayload;

f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32,
                   u8, f32, f32, u8, s32, u8, u8, s32, s32);

/* gArcPointCallbacks[12] points here; its existing callback declaration fixes the slots. */
s32 surface_splash_emit_drop(s32 arcMode, s16 pointIndex, f32 x, f32 y, f32 z,
                   f32 originX, f32 originY, f32 originZ, s32 yaw, s32 baseAngle,
                   f32 radius, s32 splashKind, f32 userValue, SurfaceSplashDropPayload *payload,
                   s32 eventKey) {
    SurfaceSplashDropPayload *owner;
    f32 scale;
    const s8 *entry;
    f32 position[3];
    f32 direction[3];
    const SurfaceSplashDropStyle *config;

    owner = payload;
    scale = 1.0f;
    entry = &gSurfaceSplashSelections[splashKind].dropStyle;
    config = &gSurfaceSplashDropStyles[*entry];
    position[0] = x;
    position[1] = y;
    position[2] = z;
    math_spherical_to_vector((s16)yaw,
        (s16)((random_u32() % (u32)(config->angleRange + 1)) + config->angle),
        random_fraction() * config->speedRange + config->speed, direction);
    liquid_drop_create(position, direction, owner->kind,
        random_fraction() * config->rateRange + config->rate,
        (random_u32() % (u32)(config->lifeRange + 1)) + config->life,
        (random_u32() % (u32)(config->alphaRange + 1)) + config->alpha,
        random_fraction() * config->sizeRange + config->size,
        random_fraction() < config->probability,
        scale, scale, 1, owner->surface, 1, 0, (u8)eventKey, owner->group);
    return 1;
}

typedef struct BeamBillboardVertex {
    s16 x, y, z, flag;
    u8 other[8];
} BeamBillboardVertex;

typedef struct ScaledBeamBillboard {
    u8 unk_0[0x2C];
    f32 scale;
    f32 height;
    f32 x, y, z;
    u8 unk_40[0xC];
    f32 scaleMultiplier;
    f32 heightMultiplier;
    u8 unk_54[0x6C];
    u8 templateData[0x40];
    u8 *buffers[1];
} ScaledBeamBillboard;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

void *beam_effect_build_scaled_billboard(ScaledBeamBillboard *beam, s16 viewIndex) {
    BeamBillboardVertex *vertices;
    void *result;
    f32 scale;
    f32 height;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    double_buffer_get(beam->buffers, viewIndex, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(beam->buffers[viewIndex], beam->templateData, 0x40);
            memcpy(beam->buffers[viewIndex] + 0x40, beam->templateData, 0x40);
        }
    } else {
        return 0;
    }
    scale = beam->scale * beam->scaleMultiplier;
    height = beam->height * beam->heightMultiplier;
    offsetZ = gViewYawSin[viewIndex] * scale;
    offsetX = gViewYawCos[viewIndex] * scale;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].x = vertices[3].x = (s32)(beam->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)beam->y;
    vertices[0].z = vertices[3].z = (s32)(beam->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(beam->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(beam->y + height);
    vertices[1].z = vertices[2].z = (s32)(beam->z + offsetZ);
    return result;
}

s32 beam_effect_expand_uniformly(BeamEffect *beam) {
    f32 sizeDelta;

    sizeDelta = beam->unk_4C.x * gFrameTimeStep;
    beam->width = (beam->width + sizeDelta);
    beam->height = (beam->height + sizeDelta);
    return 1;
}
s32 beam_effect_limit_alpha_by_timer(BeamEffect *beam) {
    s16 timer;
    s16 alphaLimit;

    alphaLimit = 0xFF;
    timer = beam->timer;
    if (timer < 0x10) {
        alphaLimit = timer * 0x10;
    }
    if (alphaLimit < (s32)beam->alpha) {
        beam->alpha = (u8) alphaLimit;
    }
    return 1;
}
