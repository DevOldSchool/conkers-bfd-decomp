#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1DC150.c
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

void actor_create_ground_splatter(Actor *arg0, u8 arg1, s32 group) {
    CollisionSurfaceHit hit;
    LiquidTrailEmission params;
    LiquidTrailAngles angles;
    s32 count;
    Vec3f top;
    Vec3f pos;
    Vec3f base;
    Vec3f baseTop;
    // RULE-EXCEPTION: frame, the US frame is 0x160 and leaves sp+0x74..0xBB untouched. The debug build uses
    // six vectors at the same offsets from the entry sp in a path absent from US (0x151B23F8-0x151B2954).
    // The types here are inferred. Removing the six vectors shrinks the frame to 0x118.
    Vec3f offsetPos;
    Vec3f offsetTop;
    Vec3f spawnPos;
    Vec3f velocity;
    Vec3f rotation;
    Vec3f rotationSpeed;

    if (arg0 == NULL) {
        return;
    }
    collision_get_actor_ground(&hit, arg0);
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING), all 20 empty `hit.active` tests
    // below: the ROM shows no test here, so their wording, number and position are a guess (21 tests, or 20 empty tests
    // of `arg1`, give the same bytes). They only raise the basic-block count that uopt weighs callee-saved registers
    // by. Removing them grows the frame to 0x178 as &hit, the angle, 100.0f and 155.0f take extra saved
    // registers (score 7472).
    if (hit.active == 0) {}
    if (hit.active == 1) {}
    if (hit.active == 2) {}
    if (hit.active == 3) {}
    if (hit.active == 4) {}
    if (hit.active == 5) {}
    if (hit.active == 6) {}
    if (hit.active == 7) {}
    if (hit.active == 8) {}
    if (hit.active == 9) {}
    if (hit.active == 10) {}
    if (hit.active == 11) {}
    if (hit.active == 12) {}
    if (hit.active == 13) {}
    if (hit.active == 14) {}
    if (hit.active == 15) {}
    if (hit.active == 16) {}
    if (hit.active == 17) {}
    if (hit.active == 18) {}
    if (hit.active == 19) {}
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
}
