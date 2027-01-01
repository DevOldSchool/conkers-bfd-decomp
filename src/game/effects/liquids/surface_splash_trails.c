#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/surface_splash_trails.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct SurfaceSplashGround {
    u8 pad0[4];
    f32 normal[3];
    u8 pad10[0xC];
    u8 flags;
} SurfaceSplashGround;

typedef struct SurfaceSplashPayload {
    SurfaceSplashGround *surface;
    s32 group;
    u8 kind;
} SurfaceSplashPayload;

u8 liquid_get_level_kind(void);
void arc_run_point_callback(f32, f32, f32, f32, s16, s16, s16, u8, s32, f32, void *, u8);
void liquid_ripple_create_on_ground(u8, f32, f32, s16, void *, void *, u8, u8, u8, s32);

void surface_splash_create(Vec3f *position, SurfaceSplashGround *surface,
                   s32 splashKind, s32 arg3, s32 group) {
    const SurfaceSplashSelection *selection;
    u8 kind;

    kind = liquid_get_level_kind();
    if (surface != 0) {
        selection = &gSurfaceSplashSelections[splashKind];
        if (selection->trailRange != -1) {
            SurfaceSplashPayload trailPayload;

            trailPayload.surface = surface;
            trailPayload.group = group;
            trailPayload.kind = kind;
            {
                const SurfaceSplashRange *trailRange = &gSurfaceSplashTrailRanges[selection->trailRange];

                arc_run_point_callback(position->x, position->y, position->z, trailRange->radius, 0, 0xFF,
                             (random_u32() % (u32)(trailRange->range + 1)) + trailRange->base,
                             0xB, splashKind, 0.0f, &trailPayload, ((u8 *)&arg3)[3]);
            }
        }
        if (selection->dropRange != -1) {
            SurfaceSplashPayload dropPayload;

            dropPayload.surface = surface;
            dropPayload.group = group;
            dropPayload.kind = kind;
            {
                const SurfaceSplashRange *dropRange = &gSurfaceSplashDropRanges[selection->dropRange];

                arc_run_point_callback(position->x, position->y, position->z, dropRange->radius, 0, 0xFF,
                             (random_u32() % (u32)(dropRange->range + 1)) + dropRange->base,
                             0xC, splashKind, 0.0f, &dropPayload, ((u8 *)&arg3)[3]);
            }
        }
        if ((selection->ripple != -1) && (surface->flags & 1)) {
            const SurfaceSplashRipple *ripple = &gSurfaceSplashRipples[selection->ripple];

            liquid_ripple_create_on_ground(kind, ripple->scale, ripple->magnitude, ripple->duration,
                         position, surface->normal, 0x96, 0, ((u8 *)&arg3)[3], group);
        }
    }
}
f32 random_fraction(void);

s32 surface_splash_emit_trail(s32 arcMode, s32 pointIndex, f32 x, f32 y, f32 z,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                   s32 radiusBits, s32 splashKind, s32 userValueBits, SurfaceSplashPayload *payload,
                   s32 eventKey) {
    TrailEffectParams spawn;
    TrailMotionParams motion;
    f32 roll;
    TrailRenderParams flags;
    f32 sineYaw;
    f32 cosineYaw;
    f32 speed;
    f32 horizontal;
    f32 vertical;
    s16 pitch;
    f32 sinePitch;
    f32 cosinePitch;
    u32 random;
    s32 hitCallback;
    s32 waterHitCallback;
    const SurfaceSplashTrailStyle *style;

    {
        s32 colorFlag;

        style = &gSurfaceSplashTrailStyles[gSurfaceSplashSelections[splashKind].trailStyle];
        sineYaw = effect_cos_byte(((u8 *)&yaw)[3]);
        cosineYaw = effect_cos_byte(yaw - 0x40);
        flags.renderFlags = 0;
        flags.geometrySet = 1;
        flags.geometryClear = 0x160600;
        flags.renderMode = 1;
        flags.combineMode = 0x10;
        flags.renderFlags2 = 0x80;
        flags.renderFlags3 = 0x20;
        flags.primMode = 0;
        flags.envMode = 9;
        spawn.callbackSet = 1;
        spawn.flags = 1;
        spawn.position.y = y;
        motion.unk_14 = y;
        spawn.position.x = x;
        spawn.position.z = z;
        motion.texture = gLiquidTrailTextures[payload->kind];
        motion.intensity = 0xFF;
        colorFlag = gLiquidColorFlags[payload->kind] != 0 ? 0x20 : 0;
        motion.flags = colorFlag | 8;
    }
    roll = random_fraction();
    if (roll < style->chance) {
        motion.flags |= 3;
        hitCallback = 6;
        waterHitCallback = 2;
    } else {
        hitCallback = 0;
        waterHitCallback = 0;
        motion.flags &= 0xFFFC;
    }
    random = random_u32();
    motion.alpha = random % (u32)(style->alphaRange + 1) + style->alphaBase;
    random = random_u32();
    pitch = random % (u32)(style->pitchRange + 1) + style->pitchBase;
    sinePitch = effect_cos_byte(pitch);
    cosinePitch = effect_cos_byte(pitch - 0x40);
    speed = random_fraction() * style->speedRange + style->speedBase;
    horizontal = speed * sinePitch;
    motion.velocity.x = horizontal * cosineYaw;
    vertical = -speed * cosinePitch;
    motion.velocity.y = vertical;
    motion.velocity.z = horizontal * sineYaw;
    random = random_u32();
    spawn.capacity = random % (u32)(style->fadeRange + 1) + style->fadeBase;
    random = random_u32();
    spawn.timer = random % (u32)(style->lifeRange + 1) + style->lifeBase;
    motion.width = random_fraction() * style->sizeRange + style->sizeBase;
    motion.gravity = random_fraction() * style->growthRange + style->growthBase;
    trail_effect_create_with_motion(&spawn, &motion, 0, 1, 8, 0, hitCallback, waterHitCallback, 0, 0, 0,
                  &flags, (s32)payload->surface, ((u8 *)&eventKey)[3], payload->group);
    return 1;
}
s32 trail_motion_fade_by_eight(TrailEffect *trail) {
    s32 alphaLimit;
    TrailMotion *motion;

    motion = trail->data;
    alphaLimit = trail->timer;
    alphaLimit *= 8;
    if (alphaLimit >= 0x100) {
        alphaLimit = 0xFF;
    }
    if (alphaLimit < motion->alpha) {
        motion->alpha = alphaLimit;
    }
    return 1;
}
u8 liquid_get_level_kind(void);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);

s32 surface_splash_trail_hit_ground(TrailEffect *trail, s32 arg1, s32 arg2, s32 arg3,
                  f32 hitHeight, s32 triangle) {
    TrailMotionPoint *points;
    TrailMotion *motion;
    f32 position[3];
    u8 effect;

    points = trail->points;
    motion = trail->data;
    position[0] = points[trail->tail].position.x;
    position[1] = hitHeight;
    position[2] = points[trail->tail].position.z;
    effect = liquid_get_level_kind();
    if (random_u32() & 1) {
        liquid_splat_create(effect, motion->width * 6.0f, motion->alpha, triangle,
                       position, (random_u32() % 41U) + 0x50, 1, 1, 0,
                       trail->eventKey, trail->link.group);
    } else {
        liquid_splash_sprite_create(effect, motion->width * 1.5f, motion->alpha,
                       position, 1, trail->eventKey,
                       trail->link.group);
    }
    motion->update = 4;
    return 1;
}
