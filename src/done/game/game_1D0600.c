#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_1D0600.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_continued.md
 */

typedef struct Game1D0600Particle {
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
} Game1D0600Particle;

typedef struct Game1D0600Owner {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x2B];
    f32 field38;
    f32 field3C;
    Vec3f position40;
    Vec3f offset4C;
    u8 pad58[0x10];
    s32 flags68;
} Game1D0600Owner;

void func_15152B38(void *, u8, s32, void *);

void func_151A3150(Game1D0600Owner *arg0) {
    Game1D0600Particle descriptor;

    descriptor.countBase = 0xA;
    descriptor.countRange = 0xF;
    descriptor.position8 = arg0->position40;
    if (arg0->flags68 & 0x1000) {
        descriptor.position8.x += arg0->offset4C.x;
        descriptor.position8.y += arg0->offset4C.y;
        descriptor.position8.z += arg0->offset4C.z;
    }
    descriptor.sizeBase = (arg0->field38 + arg0->field3C) * 0.5f * 0.0212f;
    descriptor.sizeRange = (arg0->field38 + arg0->field3C) * 0.5f * 0.0532f;
    descriptor.spreadBase = -1.031f;
    descriptor.spreadRange = 0.0f;
    descriptor.speedBase = 8.0f;
    descriptor.speedRange = 8.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x56;
    descriptor.burstBase = 3;
    descriptor.burstRange = 2;
    descriptor.lifeBase = 0xF;
    descriptor.lifeRange = 0x1E;
    descriptor.kind = 1;
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xC8;
    descriptor.fields42[5] = 0xC8;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0x37;
    descriptor.fields42[9] = 0x37;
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
    descriptor.fields42[21] = 1;
    descriptor.fields42[22] = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 0xF;
    descriptor.period = 0x11;
    descriptor.repeat = 1;
    descriptor.field6A = 0;
    descriptor.scale = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, (s32) arg0->fieldC, (s32) arg0->field1, arg0);
}
