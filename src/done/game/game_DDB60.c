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
    s32 count, countRange;
    Vec3f position;
    s16 yaw, yawRange, pitch, pitchRange;
    f32 field1C, field20, field24, field28;
    s16 field2C, field2E;
    f32 field30, field34, field38;
} GameDDB60Emitter;
typedef struct GameDDB60Particles {
    Vec3f position;
    f32 field0C, field10, field14, field18, field1C, field20;
    s16 field24, field26, field28, field2A, field2C, field2E, field30, field32;
    u8 mode;
    u8 pad35[3];
    f32 field38;
    s16 field3C, field3E;
    s32 field40;
} GameDDB60Particles;
s16 func_15143E24(struct127 *);
void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);
void func_1504715C(void *, void *);
void func_15153F18(s16 *, void *, void *, u8, s32);
void func_151C329C(void *, u8, s32);

void func_150B06B0(GameDDB60Actor *arg0, struct127 *arg1, u8 arg2, s32 arg3) {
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
        func_151C329C(&raised, arg2, arg3);
        special.count = 10;
        special.countRange = 10;
        special.position = position;
        special.field1C = 7.0f;
        special.field20 = 17.0f;
        special.yaw = angle - 0x28;
        special.yawRange = 0x50;
        special.pitch = -0x2D;
        special.pitchRange = 0x1A;
        special.field2C = 0x19;
        special.field2E = 0x19;
        special.field24 = -0.8f;
        special.field28 = 0.344f;
        special.field30 = 0.707f;
        special.field34 = 0.507f;
        special.field38 = 26.411001f;
        func_15152190(&special, D_8009F810, D_8009F814, 1, 0.0f, 0, arg2, arg3);
        return;
    }
    normal.count = 10;
    normal.countRange = 10;
    normal.position = position;
    normal.field1C = 7.0f;
    normal.field20 = 17.0f;
    normal.yaw = angle - 0x28;
    normal.yawRange = 0x50;
    normal.pitch = -0x15;
    normal.pitchRange = 0xD;
    normal.field2C = 0x19;
    normal.field2E = 0x19;
    normal.field24 = -0.8f;
    normal.field28 = 0.344f;
    normal.field30 = 0.049000002f;
    normal.field34 = 0.102000006f;
    normal.field38 = 26.411001f;
    func_15152190(&normal, D_8009F818, D_8009F81C, 1, 0.0f, 0, arg2, arg3);
    {
        GameDDB60Particles particles;
        s16 direction[4];

        particles.position = position;
        particles.field0C = 3.05f;
        particles.field24 = 7;
        particles.field26 = 3;
        direction[0] = angle - 0x3C;
        direction[1] = 0x78;
        direction[2] = -0x1E;
        direction[3] = 0x10;
        particles.field28 = 3;
        particles.field2A = 2;
        particles.field2C = 0x14;
        particles.field2E = 0x14;
        particles.field30 = 0x9B;
        particles.field32 = 0x64;
        particles.field3C = 0x10;
        particles.field3E = 0xF;
        particles.field40 = 0;
        particles.mode = 0;
        particles.field10 = 5.0099998f;
        particles.field14 = 0.70000005f;
        particles.field18 = 0.50100005f;
        particles.field1C = 15.1f;
        particles.field20 = 20.800001f;
        particles.field38 = 0.5f;
        func_15153F18(direction, &particles, &hit, arg2, arg3);
        particles.mode = 1;
        func_15153F18(direction, &particles, &hit, arg2, arg3);
    }
}
