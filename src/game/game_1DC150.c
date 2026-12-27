#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1DC150.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

typedef struct {
    f32 height;
    s16 vertices[3][3];
    u8 pad16[2]; s32 owner;
    u8 flags, kind, pad1E[2];
    void *record;
} Game1DC150Hit;
typedef struct {
    Vec3f position;
    f32 values[6];
    s16 ranges[8];
    u8 flags, pad35[3];
    f32 scale;
    s16 mode, count;
    s32 word40;
} Game1DC150Params;
typedef struct { u8 pad00[0x14]; Vec3f position; } Game1DC150Actor;
void collision_get_actor_ground(void *, void *);
s32 collision_find_ground(void *, u16, f32, void *);
f32 random_fraction(void);
void liquid_trail_emit(s16 *, void *, void *, u8, s32);
// The definition in game_2062D0.c takes the fourth argument as `s32` and casts it to `void *`. The ROM passes an address
// here and needs the pointer form: with `s32` and a cast the address is computed early and spilled (score 750).
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);
void *ground_stain_create_growing(f32, f32, u8, u8, s16, void *, void *, u8, u8, u8, s32);

void actor_create_ground_splatter(Game1DC150Actor *arg0, u8 arg1, s32 group) {
    Game1DC150Hit hit;
    Game1DC150Params params;
    s16 angles[4];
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
    // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING), all 20 empty `hit.kind` tests
    // below: the ROM shows no test here, so their wording, number and position are a guess (21 tests, or 20 empty tests
    // of `arg1`, give the same bytes). They only raise the basic-block count that uopt weighs callee-saved registers
    // by. Removing them grows the frame to 0x178 as &hit, the angle, 100.0f and 155.0f take extra saved
    // registers (score 7472).
    if (hit.kind == 0) {}
    if (hit.kind == 1) {}
    if (hit.kind == 2) {}
    if (hit.kind == 3) {}
    if (hit.kind == 4) {}
    if (hit.kind == 5) {}
    if (hit.kind == 6) {}
    if (hit.kind == 7) {}
    if (hit.kind == 8) {}
    if (hit.kind == 9) {}
    if (hit.kind == 10) {}
    if (hit.kind == 11) {}
    if (hit.kind == 12) {}
    if (hit.kind == 13) {}
    if (hit.kind == 14) {}
    if (hit.kind == 15) {}
    if (hit.kind == 16) {}
    if (hit.kind == 17) {}
    if (hit.kind == 18) {}
    if (hit.kind == 19) {}
    params.position.x = arg0->position.x;
    params.position.y = arg0->position.y;
    params.position.z = arg0->position.z;
    params.values[0] = 5.08f;
    params.ranges[0] = 10;
    angles[1] = 255;
    angles[2] = -63;
    params.ranges[1] = 0;
    angles[0] = 0;
    angles[3] = 45;
    params.ranges[2] = 3;
    params.ranges[3] = 2;
    params.ranges[4] = 40;
    params.ranges[5] = 20;
    params.ranges[6] = 155;
    params.ranges[7] = 100;
    params.mode = 16;
    params.count = 15;
    params.word40 = 0;
    params.flags = 0;
    params.values[1] = 3.02f;
    params.values[2] = 0.80700004f;
    params.values[3] = 0.70100003f;
    params.values[4] = 18.0f;
    params.values[5] = 11.8f;
    params.scale = 0.5f;
    liquid_trail_emit(angles, &params.position, &hit, 255, 1);
    count = random_u32() % 6U + 7;
    top.y = arg0->position.y + 100.0f;
    if (count != 0) {
        for (;;) {
            math_polar_to_xy((s16)(random_u32() & 0xFF), random_fraction() * 59.0f + 90.0f, &pos.x, &pos.z);
            pos.x += arg0->position.x;
            pos.z += arg0->position.z;
            top.x = pos.x;
            top.z = pos.z;
            if (collision_find_ground(&top, 0, arg0->position.y - 500.0f, &hit) == 0) {
                return;
            }
            pos.y = hit.height;
            if (hit.kind == 3) {
                return;
            }
            pos.y += 10.0f;
            if (random_u32() & 1) {
                liquid_splat_create(0, random_fraction() * 4.5f + 15.0f, random_fraction() * 100 + 155, hit.vertices, &pos.x, 100, 0, 1, 0, arg1, group);
            } else {
                liquid_splash_sprite_create(0, random_fraction() * 5.9f + 6.1f, random_fraction() * 100 + 155, &pos.x, 1, arg1, group);
            }
            count--;
            if (count == 0) {
                break;
            }
        }
    }
    base.x = arg0->position.x;
    base.y = arg0->position.y;
    base.z = arg0->position.z;
    baseTop.x = base.x;
    baseTop.y = base.y + 100.0f;
    baseTop.z = base.z;
    if (collision_find_ground(&baseTop, 0, base.y - 500.0f, &hit) == 0) {
        return;
    }
    base.y = hit.height;
    if (hit.kind == 3) {
        return;
    }
    base.y += 10.0f;
    ground_stain_create_growing((random_fraction() * 30.0f + 90.0f) * 0.001f, (random_fraction() * 103.0f + 103.0f) * 0.00001f, random_u32() % 101U + 0x9B, random_u32() % 101U + 0x64, random_u32() % 56U + 0x46, hit.vertices, &base, 0, 1, arg1, group);
}
