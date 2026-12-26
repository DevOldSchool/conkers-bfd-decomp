#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DC6B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

/* The five model ids and their size factors that func_150B0348 gives to func_15152190, which picks one pair at random for each particle.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 D_8009F790[5] = { 6, 6, 6, 82, 82 };
const f32 D_8009F7A4[5] = { 0.2f, 0.2f, 0.2f, 0.2f, 0.2f };

s32 func_1505D024(void *, s32, u16, s32);

void func_150AF200(s32 arg0, s32 arg1) {
    s32 delta;

    if (D_800CC3D4 == 0) {
        delta = (PlacedObject *)placed_object_find_by_id((u8)arg0) - gPlacedObjects;
        if (D_800DBF94[delta] & 1) {
            func_1505D024(gActors, 0x3F, 0x6E00, -1);
            return;
        }
        delta = (PlacedObject *)placed_object_find_by_id((u8)arg1) - gPlacedObjects;
        if (D_800DBF94[delta] & 1) {
            func_1505D024(gActors, 0x3F, 0xEE00, -1);
        }
    }
}
extern void func_151CF898(void *arg0, f32 arg1, f32 arg2);

void func_150AF2E0(void *arg0, struct178 *arg1) {
    s32 temp_v0;

    temp_v0 = arg1->y;
    func_151CF898(arg0, (f32)(arg1->y + arg1->height), (f32)temp_v0);
}
typedef struct GameAF328Packet {
    u32 geometrySet;
    s32 geometryClear;
    s16 modes, timer;
    s32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha, red2, green2;
    u8 blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Vec3f position;
    f32 offsetX, offsetY, offsetZ, velocityX, velocityY, velocityZ;
    f32 gravity;
    u32 spriteFlags;
    u8 pad5C[4];
    u8 field60, field61, updateCallback;
    s8 expiredCallback, drawCallback;
    u8 callbackSet;
    u8 pad66[0xA];
} GameAF328Packet;
typedef struct GameAF328Extension {
    u8 field0, field1, field2, field3;
    f32 x, y, scale;
} GameAF328Extension;
f32 func_150ADA68(void);
void *memcpy(void *, const void *, u32);

void func_150AF328(TimedEffect *arg0) {
    GameAF328State *state;
    GameAF328Packet packet;

    state = (GameAF328State *)(arg0 + 1);
    state->counter += (1352.0f + func_150ADA68() * 1698.0f) * 0.0001f * gFrameTimeStep;
    if (state->counter > 1.0f) {
        GameAF328Extension extension;
        extension.scale = 0.97047f;
        packet.texture = 0x6C;
        packet.modes = 0x5103;
        packet.geometrySet = 0x200005;
        packet.fadeTime = 0x46;
        packet.fadeRate = 3;
        packet.spriteFlags = 0x80DE07;
        packet.field60 = 8;
        packet.field61 = 6;
        extension.field0 = 0;
        extension.field1 = 0;
        packet.geometryClear = 0;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.updateCallback = 0x16;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.field22 = 0x46;
        packet.red = 0xC7;
        packet.green = 0x78;
        packet.blue = 8;
        packet.colorAlpha = 0xFF;
        packet.red2 = 0x30;
        packet.green2 = 0xE;
        packet.blue2 = 0;
        packet.intensity = 0xFF;
        packet.field24 = 1.021029f;
        packet.position = state->position;
        packet.offsetX = 0.0f;
        packet.offsetY = 0.0f;
        packet.offsetZ = 0.0f;
        packet.velocityX = 0.0f;
        packet.velocityY = 0.0f;
        packet.velocityZ = 0.0f;
        do {
            SpriteEffect *result;
            extension.field2 = func_150ADA20() % 5U + 4;
            extension.field3 = func_150ADA20() % 5U + 4;
            extension.x = func_150ADA68() * 11.0f;
            extension.y = func_150ADA68() * 11.0f;
            packet.gravity = func_150ADA68() * 0.172f + 0.098000005f;
            packet.spriteFlags &= ~0xC0;
            packet.spriteFlags |= (func_150ADA20() & 1 ? 0x40 : 0) | (func_150ADA20() & 1 ? 0x80 : 0);
            packet.alpha = func_150ADA20() % 101U + 0x64;
            packet.timer = func_150ADA20() % 51U + 0x50;
            packet.halfWidth = packet.halfHeight = func_150ADA68() * 71.0f + 80.0f;
            result = func_15130280(&packet, 0, NULL, 0x10, arg0->unk_0C, arg0->link.group);
            if (result != NULL) {
                memcpy(result + 1, &extension, 0x10);
            }
            state->counter -= 1.0f;
        } while (state->counter > 1.0f);
    }
}

/* Call context: func_15131828: unique active project prototype */
/* Call context: func_15131958: unique active project prototype */
void func_15131828(s32, s32, s32, s32);
void func_15131958(void *, f32, s32);

s32 func_150AF6E4(s32 arg0, s32 arg1) {
    SpriteSway *sp20;
    SpriteSway *temp_a2;

    temp_a2 = (SpriteSway *)((SpriteEffect *)arg0 + 1);
    sp20 = temp_a2;
    func_15131828(arg0, (s32)((SpriteSway *)((SpriteEffect *)arg0 + 1))->speed, (s32)temp_a2, (s32)((SpriteSway *)((SpriteEffect *)arg0 + 1))->phaseStep);
    func_15131958(&((SpriteEffect *)arg0)->velocity, temp_a2->damping, (s32)temp_a2);
    return 1;
}
struct ColourFramebufferEffect;
struct ColourFramebufferEffect *func_1515FF74(void *, s32, u8, s32);

void func_150AF738(s16 arg0, u8 arg1, void *arg2) {
    struct {
        s8 sp18;
        s8 sp19;
        s8 sp1A;
        u8 pad1B;
        s16 sp1C;
        s8 sp1E;
    } locals;

    locals.sp18 = 1;
    locals.sp19 = -1;
    locals.sp1A = 2;
    locals.sp1E = 0;
    locals.sp1C = arg0;
    func_1515FF74(&locals.sp18, 0, arg1, (s32) arg2);
}
void func_150B1DB0(s32 arg0, s32 arg1, s32 arg2);

void func_150AF790(s32 arg0, s32 arg1) {
    func_150B1DB0(arg1, arg1 + 0x1ECC0, arg1);
}
typedef struct GameDC6B0SmokeTimers {
    s16 puff;
    s16 spark;
} GameDC6B0SmokeTimers;

typedef struct GameDC6B0SmokeSource {
    u8 pad0;
    u8 owner;
    u8 pad2[0xA];
    u8 group;
    u8 padD;
    s16 maxLifetime;
    u8 pad10[0x18];
    GameDC6B0SmokeTimers timers;
} GameDC6B0SmokeSource;

typedef struct GameDC6B0SmokePacket {
    f32 x, y;
    f32 halfWidth, halfHeight;
    u8 texture;
    u8 pad11;
    s16 lifetime, flags, fadeTime, fadeRate;
    u8 color0, envRed, envGreen, envBlue, envAlpha;
    u8 primRed, primGreen, primBlue, primAlpha, color9;
    s32 renderFlags, geometrySet, geometryClear, renderMode, combineMode, renderFlags2, renderFlags3;
    u8 primMode, envMode;
    u8 pad42[2];
    u8 view;
    u8 pad45[0x13];
} GameDC6B0SmokePacket;

typedef struct GameDC6B0SmokeMotion {
    f32 x, y, speed, angle;
} GameDC6B0SmokeMotion;

u8 func_151D8E6C(void);

void func_150AF7C4(GameDC6B0SmokeSource *arg0) {
    ScreenEffect *result;
    struct {
        GameDC6B0SmokeMotion motion;
        GameDC6B0SmokePacket packet;
    } puff;
    GameDC6B0SmokeTimers *timers;
    GameDC6B0SmokePacket spark;

    timers = &arg0->timers;
    timers->puff -= gFrameTicks;
    if (timers->puff < 0) {
        puff.motion.x = func_150ADA68() * 280.0f + -140.0f;
        puff.motion.y = func_150ADA68() * 50.0f;
        puff.motion.speed = 2.0f * (func_150ADA68() * 3.1415927f);
        puff.motion.angle = func_150ADA68() * 0.268f;
        puff.packet.x = 0.0f;
        puff.packet.y = 0.0f;
        func_150ADA68();
        puff.packet.texture = 0xFF;
        puff.packet.halfWidth = 1.0f;
        puff.packet.halfHeight = 115.0f;
        puff.packet.lifetime = func_150ADA20() % 71U + 20;
        if (arg0->maxLifetime < puff.packet.lifetime) {
            puff.packet.lifetime = arg0->maxLifetime;
        }
        puff.packet.flags = 0x21;
        puff.packet.fadeTime = 1;
        puff.packet.fadeRate = 0xFF;
        puff.packet.color0 = 0;
        puff.packet.envRed = 0xFF;
        puff.packet.envGreen = 0xFF;
        puff.packet.envBlue = 0xFF;
        puff.packet.envAlpha = func_150ADA20() % 71U + 40;
        puff.packet.primRed = 0xFF;
        puff.packet.primGreen = 0xFF;
        puff.packet.primBlue = 0xFF;
        puff.packet.primAlpha = 0xFF;
        puff.packet.color9 = 0xFF;
        puff.packet.renderFlags = 0;
        puff.packet.geometrySet = 0x200004;
        puff.packet.geometryClear = 0x1F0601;
        puff.packet.renderMode = 0x19;
        puff.packet.combineMode = 0x54;
        puff.packet.renderFlags2 = 0x80;
        puff.packet.renderFlags3 = 0x20;
        puff.packet.primMode = 0;
        puff.packet.envMode = 0xA;
        puff.packet.view = 0;
        result = func_1515548C(&puff.packet, 6, 0, 0, 0x10, arg0->group, arg0->owner);
        if (result != NULL) {
            memcpy(result + 1, &puff.motion, sizeof(puff.motion));
        }
        timers->puff = func_150ADA20() % 41U + 45;
    }
    timers->spark -= gFrameTicks;
    if (timers->spark < 0) {
        spark.x = func_150ADA68() * 280.0f + -140.0f;
        spark.y = func_150ADA68() * 200.0f + -100.0f;
        spark.halfWidth = spark.halfHeight = 2.0f * func_150ADA68() + 1.0f;
        spark.texture = func_151D8E6C();
        spark.lifetime = func_150ADA20() % 7U + 5;
        if (arg0->maxLifetime < spark.lifetime) {
            spark.lifetime = arg0->maxLifetime;
        }
        spark.flags = 1 | (func_150ADA20() ? 2 : 0) | (func_150ADA20() ? 4 : 0) | 0x20;
        spark.fadeTime = 1;
        spark.fadeRate = 0xFF;
        spark.color0 = 0;
        spark.envRed = 0xFF;
        spark.envGreen = 0xFF;
        spark.envBlue = 0xFF;
        spark.envAlpha = func_150ADA20() % 121U + 80;
        spark.primRed = 0xFF;
        spark.primGreen = 0xFF;
        spark.primBlue = 0xFF;
        spark.primAlpha = 0xFF;
        spark.color9 = 0xFF;
        spark.renderFlags = 0;
        spark.geometrySet = 0x200004;
        spark.geometryClear = 0x1F0601;
        spark.renderMode = 0x19;
        spark.combineMode = 0x55;
        spark.renderFlags2 = 0x80;
        spark.renderFlags3 = 0x20;
        spark.primMode = 0;
        spark.envMode = 7;
        spark.view = 0;
        func_1515548C(&spark, 0, 0, 0, 0, arg0->group, arg0->owner);
        timers->spark = func_150ADA20() % 11U + 3;
    }
}
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_150AFBF4(ScreenEffect *arg0) {
    f32 *temp_v1;

    temp_v1 = (f32 *)(arg0 + 1);
    temp_v1[2] = (temp_v1[3] * gFrameTimeStep) + temp_v1[2];
    temp_v1[2] = math_wrap_two_pi(temp_v1[2]);
    arg0->x = (f32) (temp_v1[0] + (temp_v1[1] * func_15047D60(temp_v1[2])));
    return 1;
}
void func_1516D99C(s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);

void func_150AFC68(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u8 arg4, s32 group) {
    func_1516D99C(1, 0, 0, 0xD, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 0xFF, 0xFF, 0xFF, 0, 0xFF, 0, 1, 0, 0, 0, 0, 0xAA, 0xAA, 0xAA, 0xAA, arg2, arg3, 0, arg0, 0xF0, 0x50, 0x50, 1, 4, 0, 1, 0, 0, 0, arg1, 0, (u8) (s32) arg4, group);
}

void func_150AFDB0(void) {
    EffectLink *node;

    node = D_800DCE94;
    D_800DD190++;
    while (node != 0) {
        D_800DD198[D_800DD190] = node->next;
        if (gDebugActorIndex == ((Game19A8B0Emitter *)node)->data[0x1B]) {
            effect_destroy(node);
        }
        node = D_800DD198[D_800DD190];
    }
    D_800DD190--;
}
void func_150A7960(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void func_150E1AB0(s32, f32, f32, f32, f32, f32, f32, f32, f32, f32, f32, s16, u16, s8, s16, s16, s32, u8, u8, s32, u8, u8, f32, f32, f32, f32, f32, f32);
void func_150E2DB4(s32, u8, s16, s32, f32, f32, f32, f32, f32, f32, s16, s16, u16, u8);

void func_150AFE64(s32 owner) {
    f32 near_x;
    f32 near_y;
    f32 near_z;
    f32 far_x;
    f32 far_y;
    f32 far_z;
    s32 index;
    /* Keep the matrix snapshot in its local home across the transform call. */
    void *matrix[1];
    f32 (*matrices)[4][4];

    matrices = D_800D154C->jointMatrices;
    if (matrices != NULL) {
        if (owner == 0) {
            index = 3;
        } else {
            index = 2;
        }
        matrix[0] = matrices[index];
        near_x = 0.0f;
        near_y = 0.0f;
        near_z = -20.0f;
        func_150A7960(matrix[0], 0.0f, 0.0f, -20.0f, &near_x, &near_y, &near_z);
        far_x = 0.0f;
        far_y = 0.0f;
        far_z = -150.0f;
        func_150A7960(matrix[0], 0.0f, 0.0f, -150.0f, &far_x, &far_y, &far_z);
        func_150E1AB0(0, near_x, near_y, near_z, far_x, far_y, far_z,
                     40.0f, 0.0f, 2.0f, 120.0f, 60, 35,
                     0, 0, 0, 0, 0, 0, 0, 0, 0,
                     0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
        owner = (s32)D_800D154C;
        func_150E2DB4(owner, ((struct127 *)owner)->unique_id,
                     (s16)index, -1, 0.0f, 0.0f, -39.0f,
                     0.0f, 0.0f, -150.0f, 3, 255, 4, 0);
    }
}
void func_15179008(s32);
void func_150AF200(s32, s32);

void level_the_windmill_update(s32 arg0) {
    if (gLevel == LEVEL_THE_WINDMILL) {
        func_15179008(0);
        func_150AF200(0xE2, 0xE1);
        return;
    }
    func_150AF200(0xDF, 0xDE);
}

typedef struct GameDC6B0Packet {
    f32 field0, field4, field8, fieldC;
    f32 rotationX, rotationY, rotationZ;
    Vec3f scale;
    Vec3f position;
    Vec3f velocity;
    Vec3f rotationSpeed;
    f32 gravity;
    s32 flags;
    s16 timer, field56;
    u8 callbackSet;
    u8 pad59[3];
    s32 visibility;
    u8 alpha, updateCallback, updateCallback2, groundCallback;
    u8 field64, wallCallback, expiredCallback, field67;
    u8 matrixCallback, pad69, field6A, pad6B;
    s32 actor;
    u8 actorKey, pad71;
    s16 fadeTime, fadeRate;
    u8 pad76[2];
    s32 soundHandle;
} GameDC6B0Packet;

typedef struct GameDC6B0Link {
    void *object;
    s32 zero;
} GameDC6B0Link;

void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);
void func_15145974(Vec3f *, f32 *, f32 *);
void *func_151B7328(void *, u8, u32, u8, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);

void func_150B0094(Vec3f *arg0, Vec3f *arg1, u8 arg2, s32 group) {
    GameDC6B0Packet packet;
    Vec3f delta;
    f32 length;
    f32 inverse_length;
    ModelEffect *created;
    GameDC6B0Link link;
    void **slot;

    link.zero = 0;
    delta.x = arg1->x - arg0->x;
    delta.y = arg1->y - arg0->y;
    delta.z = arg1->z - arg0->z;
    if (vector_normalize(&delta.x, &delta.x, &length, &inverse_length) != 0) {
        packet.field4 = packet.field0 = 1.0f;
        packet.field8 = packet.fieldC = 0.7f;
        packet.position = *arg0;
        packet.velocity.x = delta.x * 80.0f;
        packet.velocity.y = delta.y * 80.0f;
        packet.velocity.z = delta.z * 80.0f;
        func_15145974(&packet.velocity, &packet.rotationY, &packet.rotationX);
        packet.scale.z = packet.scale.y = packet.scale.x = 1.0f;
        packet.rotationZ = 0.0f;
        packet.rotationSpeed = gVectorZero;
        packet.flags = 0x19A0;
        packet.timer = 0x12C;
        packet.field56 = 0xD2;
        packet.callbackSet = 7;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback = 8;
        packet.updateCallback2 = 0;
        packet.groundCallback = 0;
        packet.field64 = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.field67 = 0;
        packet.matrixCallback = 2;
        packet.field6A = 0;
        packet.actor = 0;
        packet.actorKey = 0;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.soundHandle = 0;
        packet.gravity = 0.0f;
        created = func_1513264C(&packet, 3, 0xFF, 0, 4, arg2, group);
        if (created != 0) {
            slot = (void **)(created + 1);
            memcpy(slot, &link.zero, 4);
            link.object = created;
            *slot = func_151B7328(&link, 1, 8, arg2, group);
        }
    }
}
void func_150B02C0(ModelEffect *arg0);

void func_150B02C0(ModelEffect *arg0) {
    void **field_170 = (void **)(arg0 + 1);

    if (*field_170 != 0) {
        effect_destroy((void *)*field_170);
    }
}

void func_150B02F0(void *arg0) {
    func_150B02C0(arg0);
    func_15132570(arg0);
}
void func_150B031C(void *arg0) {
    func_150B02C0(arg0);
    func_1513259C(arg0);
}
typedef struct GameDC6B0Burst {
    s16 count, countRange;
    u8 kind, pad5;
    u16 field6;
    s32 flags, fieldC;
    s16 timer, timerRange;
    s32 field14, field18;
    u8 field1C, field1D, field1E, field1F, field20;
    u8 field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    Vec3f position;
    s16 yaw, pitch, yawRange, pitchRange;
    f32 speed, speedRange, field54, field58;
    u32 field5C;
    s8 field60, field61;
    u8 field62, field63, field64;
    u8 pad65[3];
    f32 field68;
} GameDC6B0Burst;

typedef struct GameDC6B0Emission {
    s32 countBase, countRange;
    Vec3f position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 timer, timerRange;
    f32 sizeBase, sizeRange, spinRange;
} GameDC6B0Emission;

void func_15153634(GameDC6B0Burst *, u8, u8, s32);
void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);

void func_150B0348(struct127 *arg0, s32 arg1, s32 group) {
    Vec3f position;
    GameDC6B0Burst burst;
    GameDC6B0Emission emission;

    {
        Vec3f *src = (Vec3f *)&arg0->x_position;

        position.x = src->x;
        position.y = src->y + 30.0f;
        position.z = src->z;
    }
    burst.count = 10;
    burst.countRange = 7;
    burst.kind = 0x6C;
    burst.field6 = 0x5103;
    burst.flags = 0x200005;
    burst.timer = 30;
    burst.timerRange = 15;
    burst.field1F = 0xFF;
    burst.field1C = 0x7F;
    burst.fieldC = 0;
    burst.field14 = 0;
    burst.field18 = 0;
    burst.field1D = 0x4B;
    burst.field1E = 6;
    burst.field20 = 0x80;
    burst.field21 = 0x53;
    burst.field22 = 0;
    burst.field23 = 100;
    burst.field24 = 100;
    burst.field25 = 0xFF;
    burst.field26 = 32;
    burst.field28 = 7;
    burst.field2A = 32;
    burst.field2C = 1.025729f;
    burst.field30 = 351.0f;
    burst.field34 = 200.0f;
    burst.position = position;
    burst.yaw = 0;
    burst.pitch = -25;
    burst.yawRange = 255;
    burst.pitchRange = 21;
    burst.field5C = 0x40E07;
    burst.field60 = 16;
    burst.field61 = -1;
    burst.field62 = 8;
    burst.field63 = 6;
    burst.field64 = 1;
    burst.speed = 5.0f;
    burst.speedRange = 25.0f;
    burst.field54 = 0.008f;
    burst.field58 = 0.266f;
    burst.field68 = 0.938608f;
    func_15153634(&burst, 255, *((u8 *) &arg1 + 3), group);
    emission.countBase = 36;
    emission.countRange = 10;
    emission.position = position;
    emission.speedBase = 11.0f;
    emission.speedRange = 8.0f;
    emission.yawBase = 0;
    emission.yawRange = 255;
    emission.pitchBase = -40;
    emission.pitchRange = 20;
    emission.timer = 34;
    emission.timerRange = 15;
    emission.gravityBase = -1.09f;
    emission.gravityRange = 0.37100002f;
    emission.sizeBase = 0.30200002f;
    emission.sizeRange = 0.31800002f;
    emission.spinRange = 9.687f;
    func_15152190(&emission, D_8009F790, D_8009F7A4, 5, 65.0f, 0, *((u8 *) &arg1 + 3), group);
}

/* Call context: placed_object_find_by_id: unique active project prototype */

s32 func_150B060C(u8 objectId, void *arg1) {
    PlacedObject *temp_v0;
    PlacedObject *temp_v1;

    temp_v0 = placed_object_find_by_id(objectId);
    ((Game16DC80Reach *)arg1)->object = temp_v0;
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v1 = ((Game16DC80Reach *)arg1)->object;
    ((Game16DC80Reach *)arg1)->unk_00 = -150.0f;
    ((Game16DC80Reach *)arg1)->unk_04 = 4.5f;
    ((Game16DC80Reach *)arg1)->position.x = (f32)temp_v1->x;
    ((Game16DC80Reach *)arg1)->position.y = (f32)temp_v1->y;
    ((Game16DC80Reach *)arg1)->position.z = (f32)temp_v1->z;
    return 1;
}
