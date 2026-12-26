#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_E2E00.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_cores.md
 */

typedef struct GameE2E00Owner5950 {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 field_C;
    u8 padD;
    s16 result;
    u8 pad10[0x18];
    struct127 *target;
    u8 field_2C;
} GameE2E00Owner5950;

f32 func_150ADA68(void);
void func_150B5A3C(void *, u8, s32);
void func_150B60E0(struct127 *, f32 *);

/* Five values for each spawn kind of func_150B648C of game_E3900: three factors and two integers. The reader does
 * not bound the kind; three rows each are what fits up to the next table. No function of this unit reads them;
 * they are defined here because D_8009FC6C and every object after it, up to this unit's literals, stands off a
 * 16-byte address. Evidence: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_8009FC60[3] = { -3.71f, -1.302f, -1.302f };
const f32 D_8009FC6C[3] = { 1.84f, 1.5430001f, 1.5430001f };
const f32 D_8009FC78[3] = { 47.0f, 130.0f, 130.0f };
const s16 D_8009FC84[3] = { 30, 70, 70 };
/* The reader passes the low half of the word. */
const s32 D_8009FC8C[3] = { 20, 50, 50 };

void func_150B5950(GameE2E00Owner5950 *arg0) {
    // RULE-EXCEPTION: frame, the reference reserves a home at sp+0x34 that no instruction touches; without this local the frame is 0x30 not 0x38 (score 61); an unused or once-used roll also scores 0
    f32 roll;
    f32 position[3];
    struct127 *target;

    target = arg0->target;
    if ((target->interaction_state == 0) || (target->unique_id != arg0->field_2C)) {
        arg0->result = -1;
        return;
    }
    if (target->jointMatrices != NULL) {
        roll = func_150ADA68();
        if (roll < 0.10824f) {
            position[0] = target->x_position;
            position[1] = target->y_position;
            position[2] = target->z_position;
            func_150B5A3C(position, arg0->field_C, arg0->group);
        }
        roll = func_150ADA68();
        if (roll < 0.10824f) {
            func_150B60E0(target, position);
            func_150B5A3C(position, arg0->field_C, arg0->group);
        }
    }
}

typedef struct GameE2E00Particle {
    s32 countBase;
    s32 countRange;
    Vec3f position8;
    f32 sizeBase;
    f32 sizeRange;
    f32 spreadBase;
    f32 spreadRange;
    f32 speedBase;
    f32 speedRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 burstBase;
    s32 burstRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 kind;
    u8 fields42[23];
    s32 flags;
    s32 mode;
    s16 duration;
    s16 period;
    s16 repeat;
    u8 field6A;
    f32 scale;
    s8 fields70[4];
} GameE2E00Particle;

void func_150B5E34(void *, u8, s32);
void func_150B6000(Vec3f *, u8, s32);
void func_15152B38(void *, u8, s32);

void func_150B5A3C(void *arg0, u8 arg1, s32 group) {
    GameE2E00Particle descriptor;

    descriptor.countBase = 5;
    descriptor.countRange = 5;
    descriptor.position8 = *(Vec3f *)arg0;
    descriptor.sizeBase = 20.0f;
    descriptor.sizeRange = 10.08f;
    descriptor.spreadBase = -1.353f;
    descriptor.spreadRange = 0.731f;
    descriptor.speedBase = 39.0f;
    descriptor.speedRange = 35.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x1F;
    descriptor.pitchRange = 0x50;
    descriptor.burstBase = 3;
    descriptor.burstRange = 2;
    descriptor.lifeBase = 0x14;
    descriptor.lifeRange = 0x1E;
    descriptor.kind = 1;
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xFF;
    descriptor.fields42[5] = 0xFF;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0;
    descriptor.fields42[9] = 0;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xFF;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 3;
    descriptor.fields42[22] = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 8;
    descriptor.period = 0x1F;
    descriptor.repeat = 1;
    descriptor.field6A = 0;
    descriptor.scale = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg1, group);
    func_150B5E34(arg0, arg1, group);
    func_150B6000(arg0, arg1, group);
}

void func_150B5C38(void *arg0, u8 arg1, s32 group) {
    GameE2E00Particle descriptor;

    descriptor.countBase = 0xD;
    descriptor.countRange = 8;
    descriptor.position8 = *(Vec3f *)arg0;
    descriptor.sizeBase = 15.88f;
    descriptor.sizeRange = 36.1f;
    descriptor.spreadBase = -3.6030002f;
    descriptor.spreadRange = 2.1660001f;
    descriptor.speedBase = 152.0f;
    descriptor.speedRange = 100.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x14;
    descriptor.pitchRange = 0x32;
    descriptor.burstBase = 3;
    descriptor.burstRange = 2;
    descriptor.lifeBase = 0x14;
    descriptor.lifeRange = 0xF;
    descriptor.kind = 1;
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xFF;
    descriptor.fields42[5] = 0xB4;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0;
    descriptor.fields42[9] = 0;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xB4;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 3;
    descriptor.fields42[22] = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 8;
    descriptor.period = 0x1F;
    descriptor.repeat = 1;
    descriptor.field6A = 0;
    descriptor.scale = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg1, group);
    func_150B5E34(arg0, arg1, group);
    func_150B6000(arg0, arg1, group);
}

typedef struct GameE2E00Spawn {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 colors14[9];
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position30;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 gravity;
    s32 flags;
    s32 visibility;
    s8 fields60[6];
    /* The constructor copies a full 0x70-byte record; these fields are unused here. */
    u8 fields66[0xA];
} GameE2E00Spawn;


void func_150B5E34(void *arg0, u8 arg1, s32 group) {
    GameE2E00Spawn spawn;
    s32 var_v0;
    s32 var_v1;

    spawn.texture = 0x2B;
    spawn.modes = 0x4403;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0x20000;
    spawn.timer = (func_150ADA20() % 7U) + 4;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.colors14[0] = 0xFF;
    spawn.colors14[1] = 0xFF;
    spawn.colors14[2] = 0xFF;
    spawn.colors14[3] = 0xFF;
    spawn.colors14[4] = 0xFF;
    spawn.colors14[5] = 0xFF;
    spawn.colors14[6] = 0xFF;
    spawn.colors14[7] = 0xFF;
    spawn.colors14[8] = 0xFF;
    spawn.halfWidth = spawn.halfHeight = func_150ADA68() * 500.0f + 500.0f;
    spawn.position30 = *(Vec3f *)arg0;
    spawn.fadeTime = 3;
    spawn.fadeRate = 0x55;
    spawn.field22 = 1;
    spawn.offsetX = 0.0f;
    spawn.offsetY = 0.0f;
    spawn.offsetZ = 0.0f;
    spawn.velocityX = 0.0f;
    spawn.velocityY = 0.0f;
    spawn.velocityZ = 0.0f;
    spawn.gravity = 0.0f;
    spawn.field24 = 1.0f;
    if (func_150ADA20() & 1) {
        var_v1 = 0x40;
    } else {
        var_v1 = 0;
    }
    if (func_150ADA20() & 1) {
        var_v0 = 0x80;
    } else {
        var_v0 = 0;
    }
    spawn.flags = var_v0 | 1 | var_v1 | 0x8000 | 0x4000 | 0x200;
    spawn.fields60[0] = 6;
    spawn.fields60[1] = 6;
    spawn.fields60[2] = -1;
    spawn.fields60[3] = -1;
    spawn.fields60[4] = -1;
    spawn.fields60[5] = 4;
    func_15130280(&spawn, 1, 0, 0, arg1, group);
}

void func_150B6000(Vec3f *arg0, u8 arg1, s32 group) {
    LightSettings descriptor;
    s32 position[3];

    descriptor.flags = 3;
    descriptor.updateCallback = -1;
    descriptor.timer = (func_150ADA20() % 9U) + 3;
    descriptor.callbackSet = 0;
    position[0] = (s32)arg0->x;
    position[1] = (s32)arg0->y;
    position[2] = (s32)arg0->z;
    light_effect_create(&descriptor, position, (func_150ADA20(arg0) % 201U) + 0x37,
                  0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, group);
}
/* Call context: func_15143134: unique active project prototype */
void func_15143134(const f32 *, f32 *, s32);

void func_150B60E0(struct127 *arg0, f32 *arg1) {
    func_15143134(&D_8009FC30.x, arg1, (s32)&arg0->jointMatrices[5]);
}
