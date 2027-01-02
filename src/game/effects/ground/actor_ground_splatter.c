#include "types.h"
#include "game_functions.h"
#include "game_effects.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/ground/actor_ground_splatter.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

void collision_get_actor_ground(CollisionSurfaceHit *, void *);
s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
f32 random_fraction(void);
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, void *, u8, s32);
// The fourth argument is the address of hit.points. The definition in game_2062D0.c takes s32 and casts it back
// to a pointer. Casting both uses of hit.points to s32 here saves the address in $s0 at candidate offset 0x248 and shifts
// the other saved registers (score 2099). Keep the pointer declaration for this call.
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);
void *ground_stain_create_growing(f32, f32, u8, u8, s16, s32, void *, u8, u8, u8, s32);
void math_spherical_to_vector(s16, s16, f32, Vec3f *);
void blood_quad_create_on_triangle(f32, u8, u8, s16, s16, void *, f32 *, u8, s32);
void *pulsing_model_2_create(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, s16, u8, s32, f32, u8, u8, u8, s32);
void *pulsing_model_3_create(Vec3f *, Vec3f *, f32, Vec3f *, Vec3f *, f32, s16, u8, s32, f32, u8, u8, u8, s32);

void actor_create_ground_splatter(Actor *arg0, u8 arg1, s32 group) {
    CollisionSurfaceHit hit;
    LiquidTrailEmission params;
    LiquidTrailAngles angles;
    s32 count;
    Vec3f top;
    Vec3f pos;
    Vec3f base;
    Vec3f baseTop;

    if (arg0 == NULL) {
        return;
    }
    collision_get_actor_ground(&hit, arg0);
    params.position.x = arg0->x_position;
    params.position.y = arg0->y_position;
    params.position.z = arg0->z_position;
    params.widthBase = 5.08f;
    params.countBase = 10;
    angles.yawRange = 255;
    angles.pitchBase = -63;
    params.countRange = 0;
    angles.yawBase = 0;
    angles.pitchRange = 45;
    params.capacityBase = 3;
    params.capacityRange = 2;
    params.lifeBase = 40;
    params.lifeRange = 20;
    params.alphaBase = 155;
    params.alphaRange = 100;
    params.fadeOutStart = 16;
    params.fadeOutRate = 15;
    params.groundMaterial = 0;
    params.kind = 0;
    params.widthRange = 3.02f;
    params.gravityBase = 0.80700004f;
    params.gravityRange = 0.70100003f;
    params.speedBase = 18.0f;
    params.speedRange = 11.8f;
    params.chance = 0.5f;
    liquid_trail_emit(&angles, &params, &hit, 255, 1);
    count = random_u32() % 6U + 7;
    top.y = arg0->y_position + 100.0f;
    if (count != 0) {
        for (;;) {
            math_polar_to_xy((s16)(random_u32() & 0xFF), random_fraction() * 59.0f + 90.0f, &pos.x, &pos.z);
            pos.x += arg0->x_position;
            pos.z += arg0->z_position;
            top.x = pos.x;
            top.z = pos.z;
            if (collision_find_ground(&top, 0, arg0->y_position - 500.0f, &hit) == 0) {
                return;
            }
            pos.y = hit.height;
            if (hit.active == 3) {
                return;
            }
            pos.y += 10.0f;
            if (random_u32() & 1) {
                liquid_splat_create(0, random_fraction() * 4.5f + 15.0f, random_fraction() * 100 + 155, hit.points, &pos.x, 100, 0, 1, 0, arg1, group);
            } else {
                liquid_splash_sprite_create(0, random_fraction() * 5.9f + 6.1f, random_fraction() * 100 + 155, &pos.x, 1, arg1, group);
            }
            count--;
            if (count == 0) {
                break;
            }
        }
    }
    // RULE-EXCEPTION: compiler-deleted arm (ruling of 2026-12-28): US always leaves the stain. The other arm is live in the debug
    // build (0x151B23F8-0x151B2954), where the test is `health != 0 || multiplayer`. With that test this source gives all
    // 728 debug instructions apart from linked addresses and two member offsets. US keeps only traces of it: the six vectors at
    // sp+0x74..0xBB are untouched and the callee-saved registers are priced for the arm's calls. Without it 7472.
    // The added terms are a guess. The final 1 stands for whatever turned the pieces off. The registers also need one more
    // test here that loads nothing (298 without it), and the NULL test is one that fits.
    if (arg0 == NULL || arg0->health != 0 || gMultiplayer != 0 || 1) {
        base.x = arg0->x_position;
        base.y = arg0->y_position;
        base.z = arg0->z_position;
        baseTop.x = base.x;
        baseTop.y = base.y + 100.0f;
        baseTop.z = base.z;
        if (collision_find_ground(&baseTop, 0, base.y - 500.0f, &hit) == 0) {
            return;
        }
        base.y = hit.height;
        if (hit.active == 3) {
            return;
        }
        base.y += 10.0f;
        ground_stain_create_growing((random_fraction() * 30.0f + 90.0f) * 0.001f, (random_fraction() * 103.0f + 103.0f) * 0.00001f, random_u32() % 101U + 0x9B, random_u32() % 101U + 0x64, random_u32() % 56U + 0x46, (s32)hit.points, &base, 0, 1, arg1, group);
    } else {
        Vec3f offsetPos;
        Vec3f offsetTop;
        Vec3f spawnPos;
        Vec3f velocity;
        Vec3f rotation;
        Vec3f rotationSpeed;

        math_polar_to_xy(arg0->facingAngle >> 8, -60.0f, &offsetPos.x, &offsetPos.z);
        offsetPos.x += arg0->x_position;
        offsetPos.y = arg0->y_position;
        offsetPos.z += arg0->z_position;
        offsetTop.x = offsetPos.x;
        offsetTop.y = offsetPos.y + 100.0f;
        offsetTop.z = offsetPos.z;
        if (collision_find_ground(&offsetTop, 0, offsetPos.y - 500.0f, &hit) == 0) {
            return;
        }
        offsetPos.y = hit.height;
        if (hit.active == 3) {
            return;
        }
        offsetPos.y += 10.0f;
        blood_quad_create_on_triangle((random_fraction() * 100.0f + 500.0f) * 0.1f, random_u32() % 101U + 0x9B, random_u32() % 101U + 0x64, -1,
                                      0x40 - (arg0->facingAngle >> 8), hit.points, &offsetPos.x, arg1, group);
        spawnPos.x = arg0->x_position;
        spawnPos.y = arg0->groundY + 50.0f;
        spawnPos.z = arg0->z_position;
        math_spherical_to_vector((s16)(random_u32() & 0xFF), (s16)(random_u32() % 54U - 63), (random_fraction() * 1519.0f + 512.0f) * 0.01f, &velocity);
        rotation.x = random_fraction() * 360.0f;
        rotation.y = random_fraction() * 360.0f;
        rotation.z = random_fraction() * 360.0f;
        rotationSpeed.x = (random_fraction() * 200.0f + -100.0f) * 0.1f;
        rotationSpeed.y = 0.0f;
        rotationSpeed.z = (random_fraction() * 200.0f + -100.0f) * 0.1f;
        pulsing_model_3_create(&spawnPos, &velocity, (random_fraction() * 295.0f + 404.0f) * 0.001f, &rotation, &rotationSpeed,
                               (random_fraction() * 742.0f + -1449.0f) * 0.001f, 300, 0xFF, 0xFF,
                               (random_fraction() * 301.0f + 324.0f) * 0.001f, 3, 1, arg1, group);
        math_spherical_to_vector((s16)(random_u32() & 0xFF), (s16)(random_u32() % 54U - 63), (random_fraction() * 1519.0f + 512.0f) * 0.01f, &velocity);
        rotation.x = random_fraction() * 360.0f;
        rotation.y = random_fraction() * 360.0f;
        rotation.z = random_fraction() * 360.0f;
        rotationSpeed.x = (random_fraction() * 200.0f + -100.0f) * 0.1f;
        rotationSpeed.y = 0.0f;
        rotationSpeed.z = (random_fraction() * 200.0f + -100.0f) * 0.1f;
        pulsing_model_2_create(&spawnPos, &velocity, (random_fraction() * 295.0f + 404.0f) * 0.001f, &rotation, &rotationSpeed,
                               (random_fraction() * 742.0f + -1449.0f) * 0.001f, 300, 0xFF, 0xFF,
                               (random_fraction() * 301.0f + 324.0f) * 0.001f, 3, 1, arg1, group);
        arg0->noShoveFlags |= 0x1000000;
    }
}
