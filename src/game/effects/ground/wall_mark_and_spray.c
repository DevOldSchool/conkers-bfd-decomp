#include "types.h"
#include "game_vec.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/wall_mark_and_spray.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct WallSprayActor {
    u8 unk_0[0x14];
    Vec3f position;
} WallSprayActor;

typedef struct WallSprayTriangle {
    s16 words[9];
} WallSprayTriangle;

typedef struct WallSprayParams {
    s16 countBase;
    s16 countRange;
    Vec3f position;
    Vec3f normal;
    WallSprayTriangle triangle;
    u8 unk_2E[2];
    f32 spread;
    u8 texture;
    u8 callbackSet;
    u16 modes;
    s16 timerBase;
    s16 timerRange;
    f32 scaleBase;
    f32 scaleRange;
    s32 flags;
    u8 alphaBase;
    u8 alphaRange;
    u8 unk_4A[2];
    f32 gravityBase;
    f32 gravityRange;
    f32 speedBase;
    f32 speedRange;
    u8 unk_5C;
    u8 unk_5D;
    u8 unk_5E[2];
    s32 maxLights;
    s32 mask;
    s16 fadeTime;
    s16 fadeRate;
    f32 damping;
    f32 jitter;
} WallSprayParams;

s32 zone_point_in_neutral_subtype(s32, s16, s16, s16);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
s32 placed_object_allows_surface_mark(s32);
f32 random_fraction(void);
void beam_emit_surface_spray(WallSprayParams *, u8, s32);
void menu_check_code(void);
void menu_spawn_character(s32, s32);

void actor_create_wall_mark_and_spray(void *owner, f32 oldX, f32 oldZ, u8 eventKey, s32 group) {
    WallSprayActor *actor;
    s32 *cursor;
    s32 *end;
    s32 sum;

    actor = owner;
    if (actor != NULL) {
        sum = 0;
        end = (s32 *)menu_spawn_character;
        for (cursor = (s32 *)menu_check_code; cursor < end; cursor++) {
            sum += ~*cursor;
        }
        if (sum != 0x3843095E) {
            gPlayerPads[0] = 0xFF;
        }
        if (zone_point_in_neutral_subtype(2, actor->position.x, actor->position.y, actor->position.z) != 0) {
            return;
        }
        if (zone_point_in_neutral_subtype(1, actor->position.x, actor->position.y, actor->position.z) != 0) {
            return;
        }
        {
            f32 y;
            void *result;
            s32 found;
            f32 dz;
            f32 dy;
            f32 dx;
            Vec3f hit;
            WallSprayTriangle triangle;
            s32 surface;
            QuadEffectParams particle;
            WallSprayParams spray;

            y = actor->position.y + 80.0f;
            dx = -(actor->position.x - oldX);
            dy = 0.0f;
            dz = -(actor->position.z - oldZ);
            found = collision_cast_ray(actor->position.x, y, actor->position.z, dx, dy, dz, NULL, triangle.words,
                    &hit.x, &hit.y, &hit.z, NULL, &surface, NULL, 0.0f);
            if (found == 0) {
                return;
            }
            if (placed_object_allows_surface_mark(surface) != 0) {
                particle.texture = 6;
                particle.callbackSet = 0;
                particle.flags = 0x9F01;
                particle.timer = (random_u32() % 51U) + 100;
                particle.frame = 0;
                particle.frameSpeed = 0;
                particle.alpha = (random_u32() % 101U) + 155;
                particle.intensity = 0xFF;
                particle.red = 0xFF;
                particle.green = 0xFF;
                particle.blue = 0xFF;
                particle.colorAlpha = 0xFF;
                particle.unk_18 = 0x3B0002;
                particle.unk_16 = 0;
                particle.unk_17 = 7;
                particle.fadeTime = 0x19;
                particle.fadeRate = 0xA;
                result = quad_effect_create_on_triangle_with_lights(&particle, 0, 0, (s32)&triangle, hit.x, hit.y, hit.z,
                    random_fraction() * 20.0f + 40.0f, random_fraction() * 20.0f + 40.0f,
                    random_u32() & 0xFF,
                    (random_u32() & 1) * 2 + (random_u32() & 1), 3, 0xFF, 0, eventKey, group);
            }
            spray.countBase = 0xF;
            spray.countRange = 0xA;
            spray.position = hit;
            spray.normal.x = -dx;
            spray.normal.y = -dy;
            spray.normal.z = -dz;
            spray.triangle = triangle;
            spray.spread = 675.0f;
            spray.scaleBase = 7.0f;
            spray.scaleRange = 10.0f;
            spray.gravityBase = -1.0220001f;
            spray.gravityRange = 0.54200006f;
            spray.texture = 7;
            spray.modes = 0x3B01;
            spray.callbackSet = 0;
            spray.timerBase = 0x1A;
            spray.timerRange = 0x14;
            spray.flags = 0x5C0001;
            spray.alphaBase = 100;
            spray.alphaRange = 155;
            spray.unk_5C = 0;
            spray.unk_5D = 7;
            spray.maxLights = 3;
            spray.mask = 0xFF;
            spray.fadeTime = 0xA;
            spray.fadeRate = 0x19;
            spray.speedBase = 0.0374f;
            spray.speedRange = 0.0235f;
            spray.damping = 0.940404f;
            spray.jitter = 1.0840001f;
            beam_emit_surface_spray(&spray, eventKey, group);
        }
    }
}
typedef struct QuadTimerFade {
    u8 unk_0[0x1C];
    s16 timer;
    u8 unk_1E[0xA];
    s8 alpha;
} QuadTimerFade;

s32 quad_effect_fade_last_64(QuadTimerFade *quad) {
    s16 timer = quad->timer;

    if (timer < 0x40) {
        quad->alpha = timer * 4;
    }

    return 1;
}

typedef struct FallingBeamMotion {
    Vec3f velocity;
    f32 rotationRateX;             // per frame, added to unk_40.x
    f32 rotationRateY;             // per frame, added to unk_40.y
    f32 referenceY;             // the height at which the falling beam ends; it fades out on the way
} FallingBeamMotion;

s32 beam_effect_fall_and_spin(BeamEffect *beam) {
    ((FallingBeamMotion *)(beam + 1))->velocity.y =
        ((FallingBeamMotion *)(beam + 1))->velocity.y + (-0.6f * gFrameTimeStep);
    beam->position.x += ((FallingBeamMotion *)(beam + 1))->velocity.x * gFrameTimeStep;
    beam->position.y += ((FallingBeamMotion *)(beam + 1))->velocity.y * gFrameTimeStep;
    beam->position.z += ((FallingBeamMotion *)(beam + 1))->velocity.z * gFrameTimeStep;
    beam->unk_40.x += ((FallingBeamMotion *)(beam + 1))->rotationRateX * gFrameTimeStep;
    beam->unk_40.y += ((FallingBeamMotion *)(beam + 1))->rotationRateY * gFrameTimeStep;
    return 1;
}
s32 beam_effect_fade_above_height(void *beam) {
    f32 height;
    s32 timerAlpha;
    s32 heightAlpha;

    height = ((BeamEffect *)beam)->position.y - ((FallingBeamMotion *)((BeamEffect *)beam + 1))->referenceY;
    if (height < 0.0f) {
        return 0;
    }
    timerAlpha = ((BeamEffect *)beam)->timer;
    timerAlpha *= 0x10;
    if (timerAlpha >= 0x100) {
        timerAlpha = 0xFF;
    }
    heightAlpha = (s32) height * 4;
    if (heightAlpha >= 0x100) {
        heightAlpha = 0xFF;
    }
    if (heightAlpha < timerAlpha) {
        ((BeamEffect *)beam)->alpha = heightAlpha;
    } else {
        ((BeamEffect *)beam)->alpha = timerAlpha;
    }
    if ((s32) (u8) ((BeamEffect *)beam)->alpha < 0) {
        return 0;
    }
    return 1;
}
