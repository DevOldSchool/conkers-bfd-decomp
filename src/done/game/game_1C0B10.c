#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_1C0B10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

typedef struct Game193660Packet {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, jitter, sizeBase, sizeRange;
    s16 lifeBase, lifeRange;
    s32 field34, field38, field3C;
    f32 field40, field44, scaleBase, scaleRange;
    Vec3f velocityBase, velocityRange;
    u8 firstColor[4];
    u8 secondColor[4];
    u8 flags, mode;
    s16 field72, field74;
} Game193660Packet;

typedef struct Game193660Actor {
    s32 unk_00;
    u8 unk_04[0x1D0];
    s32 unk_1D4;
} Game193660Actor;

void func_15152520(void *, u8, s32);

void func_15193660(Game193660Actor *arg0, u8 arg1, s32 arg2) {
    Game193660Packet packet;

    if (arg0 != NULL && arg0->unk_00 != 0 && arg0->unk_1D4 != 0) {
        func_15142314((void *)arg0->unk_1D4, 0xA, &packet.position.x);
        packet.countBase = 8;
        packet.countRange = 7;
        packet.yawBase = 0;
        packet.yawRange = 0xFF;
        packet.pitchBase = -0x21;
        packet.pitchRange = 0x18;
        packet.lifeBase = 0x28;
        packet.lifeRange = 0x23;
        packet.field34 = 0xA0;
        packet.field38 = 0x13;
        packet.field3C = 0;
        packet.field40 = 0.0f;
        packet.scaleRange = 0.0f;
        packet.velocityBase.z = -12.86f;
        packet.velocityBase.x = -12.86f;
        // RULE-EXCEPTION: mixed zero spelling, the reference materialises zero twice (0x151936E4 mtc1 $zero,$fv0 for field40/scaleRange; 0x151936E8 mtc1 $zero,$fa0 for the velocity y stores 0x151937D4/D8); 0.0f here scores 354, regrouping the pairs 46; which pair takes the int spelling is not determined (swapped also 0)
        packet.velocityBase.y = 0;
        packet.velocityRange.y = 0;
        packet.velocityRange.z = 25.38f;
        packet.velocityRange.x = 25.38f;
        packet.speedBase = 12.403001f;
        packet.speedRange = 5.039f;
        packet.jitter = 0.908871f;
        packet.sizeBase = -0.707f;
        packet.sizeRange = 0.261f;
        packet.field44 = 1.96f;
        packet.scaleBase = 0.307f;
        packet.flags = 0x21;
        packet.firstColor[0] = 0xFF;
        packet.firstColor[1] = 0xFF;
        packet.firstColor[2] = 0xFF;
        packet.firstColor[3] = 0xFF;
        packet.secondColor[0] = 0xFF;
        packet.secondColor[1] = 0xFF;
        packet.secondColor[2] = 0xFF;
        packet.secondColor[3] = 0xFF;
        packet.mode = 0xF;
        packet.field72 = 0x19;
        packet.field74 = 0xA;
        func_15152520(&packet, arg1, arg2);
    }
}
typedef struct {
    u8 id;
    u8 pad1[3];
    void *object;
    s8 field8;
    u8 pad9[3];
    f32 values[6];
    s8 field24;
    u8 pad25;
    s16 field26;
    s16 field28;
    s16 field2A;
    u8 pad2C[2];
    s8 field2E;
    s8 field2F;
    s8 field30;
    u8 pad31[3];
    f32 field34;
    s8 field38;
    s8 field39;
} Game1C0B10Packet;

void *func_15134DAC(void *, s32);

void func_151937F4(struct127 *arg0, s32 arg1, s32 arg2) {
    Game1C0B10Packet packet;

    if ((arg0 != 0) && (arg0->interaction_state != 0)) {
        packet.id = arg0->unique_id;
        packet.values[0] = -28.0f;
        packet.object = arg0;
        packet.field8 = 0;
        packet.field24 = 2;
        packet.field26 = 0x1E;
        packet.field28 = 0x19;
        packet.field2A = 0x2EE;
        packet.field2E = 3;
        packet.field2F = 3;
        packet.field30 = -1;
        packet.field38 = 4;
        packet.field39 = -1;
        packet.values[1] = 6.0f;
        packet.values[2] = 1.0f;
        packet.values[3] = -58.0f;
        packet.values[4] = -3.0f;
        packet.values[5] = -31.0f;
        packet.field34 = 0.31157f;
        func_15134DAC(&packet.id, 0);
    }
}

s32 func_151938E4(u8 *arg0) {
    *(f32 *)(arg0 + 0x74) = 0.402f;
    return 1;
}

typedef struct Game1938FCDescriptor {
    u8 kind, field01, field02;
    s8 field03, field04;
    u8 pad05;
    s16 lifetime;
    s32 field08, field0C, field10, flags14, flags18;
    s32 field1C, field20, field24, field28;
    u8 field2C, field2D;
    u8 pad2E[2];
    u8 colors[8];
    u8 field38;
    u8 pad39[3];
    struct Game1890A0State *owner;
    u8 generation, field41;
    u8 pad42[2];
    Vec3f position;
    u8 pad50[4];
    s16 field54, field56;
} Game1938FCDescriptor;

typedef struct Game1938FCMotion {
    f32 rotationX, rotationY, rotationZ;
    f32 speed;
    Vec3f velocity;
    f32 field1C, field20, field24, field28, field2C;
    u8 flags;
    u8 pad31[3];
} Game1938FCMotion;

s32 func_15157898(void *, void *, s32, f32, s32, s32, s32, u8, s32);
f32 func_150ADA68(void);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct Game1938FCEmitter {
    u8 pad00;
    u8 field01;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[0xF];
    struct Game1890A0State *owner;
    u8 pad20[0x54];
    f32 scale;
} Game1938FCEmitter;

void func_151938FC(Vec3f *arg0, Vec3f *arg1, s32 arg2, s32 arg3, f32 arg4, Game1938FCEmitter *arg5) {
    Game1938FCDescriptor descriptor;
    Game1938FCMotion motion;
    Vec3f *velocity;
    Vec3f delta;
    f32 random;

    if (func_1515C0F8(arg5->owner, (u8 **)&velocity) != 0) {
        if (*(u8 *)((u8 *)arg5->owner + 0xAD) == 0) {
            delta.x = velocity->x;
            delta.y = velocity->y;
            delta.z = velocity->z;
            if (!(sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z) < 8.1f)) {
                descriptor.field38 = 0;
                descriptor.kind = 0x27;
                descriptor.field01 = 0;
                descriptor.field02 = 1;
                descriptor.field03 = -1;
                descriptor.field04 = -1;
                descriptor.lifetime = func_150ADA20() % 41U + 0x5A;
                descriptor.field08 = 0xA0;
                descriptor.field0C = 0x13;
                descriptor.flags14 = 0x220405;
                descriptor.flags18 = 0x40200;
                descriptor.field2D = 8;
                descriptor.field1C = 1;
                descriptor.field20 = 0x38;
                descriptor.field10 = 0;
                descriptor.field2C = 0;
                descriptor.field24 = 0x80;
                descriptor.field28 = 0x20;
                descriptor.colors[0] = 0xFF;
                descriptor.colors[1] = 0xFF;
                descriptor.colors[2] = 0xFF;
                descriptor.colors[3] = 0xFF;
                descriptor.colors[4] = 0xFF;
                descriptor.colors[5] = 0xFF;
                descriptor.colors[6] = 0xFF;
                descriptor.colors[7] = 0xFF;
                descriptor.owner = arg5->owner;
                descriptor.generation = *(u8 *)((u8 *)arg5->owner + 0x3B);
                descriptor.field41 = 1;
                descriptor.position = *arg0;
                motion.velocity.x = (arg1->x - arg0->x) * arg5->scale;
                motion.velocity.y = (arg1->y - arg0->y) * arg5->scale;
                motion.velocity.z = (arg1->z - arg0->z) * arg5->scale;
                descriptor.position.x += motion.velocity.x * arg4;
                descriptor.position.y += motion.velocity.y * arg4;
                descriptor.position.z += motion.velocity.z * arg4;
                motion.rotationX = func_150ADA68() * 360.0f;
                motion.rotationY = func_150ADA68() * 360.0f;
                motion.rotationZ = func_150ADA68() * 360.0f;
                // The reference calls func_150ADA68 and drops its result (0x15193B64), then multiplies 340.0f by the 0.001f word at run time (0x15193B7C). Written as a random value with a range of zero, in the form of the statements below; a local that holds the scale after a bare call gives the same code.
                motion.speed = (func_150ADA68() * 0.0f + 340.0f) * 0.001f;
                random = func_150ADA68() * 1000.0f;
                motion.field1C = (random + -500.0f) * 0.01f;
                motion.field20 = 0.0f;
                motion.field24 = (func_150ADA68() * 1000.0f + -500.0f) * 0.01f;
                random = func_150ADA68() * 121.0f + -135.0f;
                descriptor.field54 = 0x19;
                descriptor.field56 = 0xA;
                motion.flags = 0xF;
                motion.field28 = random * 0.001f;
                motion.field2C = 0.982883f;
                func_15157898(&descriptor, &motion, 0, func_150ADA68() * 1814.0f * 0.001f,
                    0, 0, 0, arg5->field0C, arg5->field01);
            }
        }
    }
}
