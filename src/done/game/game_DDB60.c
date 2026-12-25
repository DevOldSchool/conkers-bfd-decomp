#include "types.h"
#include "game_functions.h"
#include "globals.h"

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
typedef struct GameDDB60Emitter {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 lifeBase, lifeRange;
    f32 sizeBase, sizeRange, spinRange;
} GameDDB60Emitter;
typedef struct GameDDB60Particles {
    Vec3f position;
    f32 magnitudeBase, magnitudeRange, scaleBase, scaleRange, directionBase, directionRange;
    s16 countBase, countRange, variantBase, variantRange, lifeBase, lifeRange, modeBase, modeRange;
    u8 kind;
    u8 pad35[3];
    f32 chance;
    s16 field3C, field3E;
    s32 field40;
} GameDDB60Particles;
s16 func_15143E24(struct127 *);
void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);
void func_1504715C(void *, void *);
void func_15153F18(s16 *, void *, void *, u8, s32);
void func_151C329C(void *, u8, s32);

void func_150B06B0(GameDDB60Actor *arg0, struct127 *arg1, u8 arg2, s32 group) {
    Vec3f position;
    s8 angle;
    GameDDB60Hit hit;
    Vec3f raised;
    GameDDB60Emitter special;
    GameDDB60Emitter normal;

    position.x = arg0->position.x;
    position.y = arg0->position.y;
    position.z = arg0->position.z;
    angle = func_15143E24(arg1) + 0x40;
    func_1504715C(&hit, arg0);
    if (arg0->kind == 0xA6) {
        raised.x = position.x;
        raised.y = position.y + 50.0f;
        raised.z = position.z;
        func_151C329C(&raised, arg2, group);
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
        func_15152190(&special, D_8009F810, D_8009F814, 1, 0.0f, 0, arg2, group);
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
    func_15152190(&normal, D_8009F818, D_8009F81C, 1, 0.0f, 0, arg2, group);
    {
        GameDDB60Particles particles;
        s16 direction[4];

        particles.position = position;
        particles.magnitudeBase = 3.05f;
        particles.countBase = 7;
        particles.countRange = 3;
        direction[0] = angle - 0x3C;
        direction[1] = 0x78;
        direction[2] = -0x1E;
        direction[3] = 0x10;
        particles.variantBase = 3;
        particles.variantRange = 2;
        particles.lifeBase = 0x14;
        particles.lifeRange = 0x14;
        particles.modeBase = 0x9B;
        particles.modeRange = 0x64;
        particles.field3C = 0x10;
        particles.field3E = 0xF;
        particles.field40 = 0;
        particles.kind = 0;
        particles.magnitudeRange = 5.0099998f;
        particles.scaleBase = 0.70000005f;
        particles.scaleRange = 0.50100005f;
        particles.directionBase = 15.1f;
        particles.directionRange = 20.800001f;
        particles.chance = 0.5f;
        func_15153F18(direction, &particles, &hit, arg2, group);
        particles.kind = 1;
        func_15153F18(direction, &particles, &hit, arg2, group);
    }
}
