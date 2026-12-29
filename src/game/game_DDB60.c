#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DDB60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_call_singletons.md
 */

/* The debris model id and its size factor for each of the two particle bursts of func_150B06B0: one pair for actor kind 0xA6, one for the others.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_8009F810[1] = { 226 };
const f32 D_8009F814[1] = { 1.0f };
const s32 D_8009F818[1] = { 57 };
const f32 D_8009F81C[1] = { 1.0f };

typedef struct GameDDB60Actor {
    u8 pad00[4];
    u8 kind;
    u8 pad05[0xF];
    Vec3f position;
} GameDDB60Actor;
typedef struct GameDDB60Hit {
    f32 height;
    s16 vertices[3][3];
    u8 pad16[2];
    s32 owner;
    u8 flags, kind;
    u8 pad1E[2];
    void *record;
} GameDDB60Hit;
s16 actor_get_aim_heading(Actor *);
void model_effect_emit(Game152190Config *, const void *, const void *, u32, f32, u8, u8, s32);
void collision_get_actor_ground(void *, void *);
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, void *, u8, s32);
void spark_burst_create(void *, u8, s32);

void func_150B06B0(GameDDB60Actor *arg0, Actor *arg1, u8 arg2, s32 group) {
    Vec3f position;
    s8 angle;
    GameDDB60Hit hit;
    Vec3f raised;
    Game152190Config special;
    Game152190Config normal;

    position.x = arg0->position.x;
    position.y = arg0->position.y;
    position.z = arg0->position.z;
    angle = actor_get_aim_heading(arg1) + 0x40;
    collision_get_actor_ground(&hit, arg0);
    if (arg0->kind == 0xA6) {
        raised.x = position.x;
        raised.y = position.y + 50.0f;
        raised.z = position.z;
        spark_burst_create(&raised, arg2, group);
        special.countBase = 10;
        special.countRange = 10;
        special.position = position;
        special.speedBase = 7.0f;
        special.speedRange = 17.0f;
        special.yawBase = angle - 0x28;
        special.yawRange = 0x50;
        special.pitchBase = -0x2D;
        special.pitchRange = 0x1A;
        special.lifeBase = 0x19;
        special.lifeRange = 0x19;
        special.gravityBase = -0.8f;
        special.gravityRange = 0.344f;
        special.sizeBase = 0.707f;
        special.sizeRange = 0.507f;
        special.spinRange = 26.411001f;
        model_effect_emit(&special, D_8009F810, D_8009F814, 1, 0.0f, 0, arg2, group);
        return;
    }
    normal.countBase = 10;
    normal.countRange = 10;
    normal.position = position;
    normal.speedBase = 7.0f;
    normal.speedRange = 17.0f;
    normal.yawBase = angle - 0x28;
    normal.yawRange = 0x50;
    normal.pitchBase = -0x15;
    normal.pitchRange = 0xD;
    normal.lifeBase = 0x19;
    normal.lifeRange = 0x19;
    normal.gravityBase = -0.8f;
    normal.gravityRange = 0.344f;
    normal.sizeBase = 0.049000002f;
    normal.sizeRange = 0.102000006f;
    normal.spinRange = 26.411001f;
    model_effect_emit(&normal, D_8009F818, D_8009F81C, 1, 0.0f, 0, arg2, group);
    {
        LiquidTrailEmission particles;
        LiquidTrailAngles angles;

        particles.position = position;
        particles.widthBase = 3.05f;
        particles.countBase = 7;
        particles.countRange = 3;
        angles.yawBase = angle - 0x3C;
        angles.yawRange = 0x78;
        angles.pitchBase = -0x1E;
        angles.pitchRange = 0x10;
        particles.capacityBase = 3;
        particles.capacityRange = 2;
        particles.lifeBase = 0x14;
        particles.lifeRange = 0x14;
        particles.alphaBase = 0x9B;
        particles.alphaRange = 0x64;
        particles.fadeOutStart = 0x10;
        particles.fadeOutRate = 0xF;
        particles.groundMaterial = 0;
        particles.kind = 0;
        particles.widthRange = 5.0099998f;
        particles.gravityBase = 0.70000005f;
        particles.gravityRange = 0.50100005f;
        particles.speedBase = 15.1f;
        particles.speedRange = 20.800001f;
        particles.chance = 0.5f;
        liquid_trail_emit(&angles, &particles, &hit, arg2, group);
        particles.kind = 1;
        liquid_trail_emit(&angles, &particles, &hit, arg2, group);
    }
}
