#include "types.h"
#include "game_vec.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E7380.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct GameE7380Actor {
    u8 pad0[0x14];
    Vec3f position;
} GameE7380Actor;

typedef struct GameE7380Triangle {
    s16 words[9];
} GameE7380Triangle;

typedef struct GameE7380Spray {
    s16 countBase;
    s16 countRange;
    Vec3f position;
    Vec3f normal;
    GameE7380Triangle triangle;
    u8 pad2E[2];
    f32 spread;
    u8 field34;
    u8 field35;
    u16 field36;
    s16 field38;
    s16 field3A;
    f32 scaleBase;
    f32 scaleRange;
    s32 flags;
    u8 lifeBase;
    u8 lifeRange;
    u8 pad4A[2];
    f32 durationBase;
    f32 durationRange;
    f32 speedBase;
    f32 speedRange;
    u8 field5C;
    u8 field5D;
    u8 pad5E[2];
    s32 field60;
    s32 field64;
    s16 field68;
    s16 field6A;
    f32 field6C;
    f32 jitter;
} GameE7380Spray;

s32 zone_point_in_neutral_subtype(s32, s16, s16, s16);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
s32 placed_object_allows_surface_mark(s32);
f32 random_fraction(void);
void func_151511FC(GameE7380Spray *, u8, s32);
void menu_check_code(void);
void menu_spawn_character(s32, s32);

void func_150B9ED0(void *arg0, f32 arg1, f32 arg2, u8 arg3, s32 group) {
    GameE7380Actor *actor;
    s32 *cursor;
    s32 *end;
    s32 sum;

    actor = arg0;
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
            GameE7380Triangle triangle;
            s32 surface;
            QuadEffectParams particle;
            GameE7380Spray spray;

            y = actor->position.y + 80.0f;
            dx = -(actor->position.x - arg1);
            dy = 0.0f;
            dz = -(actor->position.z - arg2);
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
                    (random_u32() & 1) * 2 + (random_u32() & 1), 3, 0xFF, 0, arg3, group);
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
            spray.durationBase = -1.0220001f;
            spray.durationRange = 0.54200006f;
            spray.field34 = 7;
            spray.field36 = 0x3B01;
            spray.field35 = 0;
            spray.field38 = 0x1A;
            spray.field3A = 0x14;
            spray.flags = 0x5C0001;
            spray.lifeBase = 100;
            spray.lifeRange = 155;
            spray.field5C = 0;
            spray.field5D = 7;
            spray.field60 = 3;
            spray.field64 = 0xFF;
            spray.field68 = 0xA;
            spray.field6A = 0x19;
            spray.speedBase = 0.0374f;
            spray.speedRange = 0.0235f;
            spray.field6C = 0.940404f;
            spray.jitter = 1.0840001f;
            func_151511FC(&spray, arg3, group);
        }
    }
}
typedef struct GameE7380Object {
    u8 pad0[0x1C];
    s16 field_1C;
    u8 pad1E[0xA];
    s8 field_28;
} GameE7380Object;

s32 func_150BA35C(GameE7380Object *arg0) {
    s16 value = arg0->field_1C;

    if (value < 0x40) {
        arg0->field_28 = value * 4;
    }

    return 1;
}

typedef struct GameE7380Payload {
    Vec3f velocity;
    f32 unk_0C;             // per frame, added to unk_40.x
    f32 unk_10;             // per frame, added to unk_40.y
    f32 unk_14;             // the height at which the falling beam ends; it fades out on the way
} GameE7380Payload;

s32 func_150BA37C(BeamEffect *arg0) {
    ((GameE7380Payload *)(arg0 + 1))->velocity.y = ((GameE7380Payload *)(arg0 + 1))->velocity.y + (-0.6f * gFrameTimeStep);
    arg0->position.x += ((GameE7380Payload *)(arg0 + 1))->velocity.x * gFrameTimeStep;
    arg0->position.y += ((GameE7380Payload *)(arg0 + 1))->velocity.y * gFrameTimeStep;
    arg0->position.z += ((GameE7380Payload *)(arg0 + 1))->velocity.z * gFrameTimeStep;
    arg0->unk_40.x += ((GameE7380Payload *)(arg0 + 1))->unk_0C * gFrameTimeStep;
    arg0->unk_40.y += ((GameE7380Payload *)(arg0 + 1))->unk_10 * gFrameTimeStep;
    return 1;
}
s32 func_150BA424(void *arg0) {
    f32 temp_fv0;
    s32 var_v0;
    s32 var_v1;

    temp_fv0 = ((BeamEffect *)arg0)->position.y - ((GameE7380Payload *)((BeamEffect *)arg0 + 1))->unk_14;
    if (temp_fv0 < 0.0f) {
        return 0;
    }
    var_v0 = ((BeamEffect *)arg0)->timer;
    var_v0 *= 0x10;
    if (var_v0 >= 0x100) {
        var_v0 = 0xFF;
    }
    var_v1 = (s32) temp_fv0 * 4;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    if (var_v1 < var_v0) {
        ((BeamEffect *)arg0)->alpha = var_v1;
    } else {
        ((BeamEffect *)arg0)->alpha = var_v0;
    }
    if ((s32) (u8) ((BeamEffect *)arg0)->alpha < 0) {
        return 0;
    }
    return 1;
}
