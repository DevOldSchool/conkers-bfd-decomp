#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_command.h"

/*
 * Reviewed source unit: src/game/effects/effects_sfx_w1_bee_cavern.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_beta_camera_rope_bee.md
 */

/*
 * The names are the original ones. The ECTS build of func_150BDF0C and func_150BE1C4 (0x150B6C1C and
 * 0x150B7250) asks its tuning menu for each value and gives it the text "#define  POSITION_T %f \n" and so
 * on, with this file's name; the retail values stand in the same places.
 */
#define MINIMUM_FRAMES_TIL_SCREENSPLAT 25
#define FRAMES_TIL_SCREENSPLAT_RANGE 150
#define POSITION_S_RANGE 135.0f
#define POSITION_T -120.0f
#define MINIMUM_WIDTH 3.0f
#define WIDTH_RANGE 10.0f
#define MINIMUM_HEIGHT 9.0f
#define HEIGHT_RANGE 17.0f
#define MINIMUM_ALPHA 100
#define ALPHA_RANGE 155
#define MINIMUM_SPEED 2.513f
#define SPEED_RANGE 4.064f
#define BOTTOM_OF_SCREEN 120.0f

typedef struct {
    s32 owner;
    s16 field4;
} BeeCavernEffectPacket;

void *func_10022EC0(void *, const void *, u32);

void func_150BDE90(s32 arg0, u8 arg1, s32 group) {
    BeeCavernEffectPacket packet;
    u8 *effect;

    packet.field4 = 0;
    packet.owner = arg0;
    effect = func_15149130(0x12C, -1, 0x4F, -1, 0, 0x3C, 8, arg1, group);
    if (effect != 0) {
        func_10022EC0(effect + 0x28, &packet, sizeof(packet));
    }
}
typedef struct {
    f32 field0, field4, field8, fieldC;
    u8 field10, pad11;
    s16 field12;
    u16 field14, field16, field18;
    u8 field1A, field1B, field1C, field1D, field1E;
    u8 field1F, field20, field21, field22, field23;
    s32 field24, field28, field2C, field30, field34, field38, field3C;
    u8 field40, field41, pad42[2], sightRange, pad45[3];
    f32 field48, field4C, field50, field54;
} BeeCavernSpawn;

typedef struct {
    void *owner;
    u8 pad4[8];
    u8 fieldC, fieldD, padE[2];
    f32 field10;
    u8 tail14[0x44];
} BeeCavernPayload;

f32 func_150ADA68(void);

void func_150BDF0C(TimedEffect *arg0) {
    BeeCavernEffectPacket *state = (BeeCavernEffectPacket *)(arg0 + 1);
    BeeCavernSpawn spawn;
    ScreenEffect *effect;
    BeeCavernPayload payload;

    ((BeeCavernEffectPacket *)(arg0 + 1))->field4 -= D_800BE9E4;
    if (((BeeCavernEffectPacket *)(arg0 + 1))->field4 < 0) {
        spawn.field0 = func_150ADA68() * (POSITION_S_RANGE + POSITION_S_RANGE) + -POSITION_S_RANGE;
        spawn.field4 = POSITION_T;
        spawn.field8 = func_150ADA68() * WIDTH_RANGE + MINIMUM_WIDTH;
        spawn.fieldC = func_150ADA68() * HEIGHT_RANGE + MINIMUM_HEIGHT;
        spawn.field10 = 0xAB;
        spawn.field12 = 1000;
        spawn.field14 = 0x31;
        spawn.field16 = 1;
        spawn.field18 = 0xFF;
        spawn.field1A = 7;
        spawn.field1B = 0xFF;
        spawn.field1C = 0xFF;
        spawn.field1D = 0xFF;
        spawn.field1E = (u32)func_150ADA20() % (ALPHA_RANGE + 1) + MINIMUM_ALPHA;
        spawn.field1F = 0xFF;
        spawn.field20 = 0xFF;
        spawn.field21 = 0xFF;
        spawn.field22 = 0xFF;
        spawn.field23 = 0xFF;
        spawn.field24 = 0;
        spawn.field28 = 0x200004;
        spawn.field2C = 0x1F0601;
        spawn.field30 = 3;
        spawn.field34 = 0x22;
        spawn.field38 = 0x80;
        spawn.field3C = 0x20;
        spawn.field40 = 0;
        spawn.field41 = 7;
        spawn.sightRange = ((struct127 *)state->owner)->sightRange;
        spawn.field48 = 1.0f;
        spawn.field4C = 1.0f;
        spawn.field50 = 0.0f;
        spawn.field54 = 0.0f;
        payload.owner = (void *)state->owner;
        payload.fieldD = 0;
        payload.fieldC = 0;
        payload.field10 = func_150ADA68() * SPEED_RANGE + MINIMUM_SPEED;
        effect = func_1515548C(&spawn, 10, 0, 0, 0x58, arg0->unk_0C, 0);
        if (effect != 0) {
            func_10022EC0(effect + 1, &payload, 0x58);
        }
        state->field4 = (u32)func_150ADA20() % (FRAMES_TIL_SCREENSPLAT_RANGE + 1) + MINIMUM_FRAMES_TIL_SCREENSPLAT;
    }
}

typedef struct BeeCavernActor {
    u8 pad0[0x318];
    void *field_318;
} BeeCavernActor;

typedef struct BeeCavernEffect {
    u8 pad0[0x28];
    BeeCavernActor *field_28;
} BeeCavernEffect;

typedef struct BeeCavernMessage {
    BeeCavernActor *actor;
} BeeCavernMessage;

void func_150BE150(BeeCavernEffect *arg0, BeeCavernMessage *arg1, u8 arg2) {
    if (arg2 == 0x21) {
        if (arg1->actor == arg0->field_28) {
            func_1516972C(arg0);
        }
    } else if (arg2 == 0) {
        BeeCavernActor *actor = arg1->actor;

        if (actor->field_318 == arg0->field_28) {
            func_1516972C(arg0);
        }
    }
}

s32 func_150BE1C4(void *arg0) {
    ((ScreenEffect *)arg0)->y = (f32) (((ScreenEffect *)arg0)->y + (((BeeCavernPayload *)((ScreenEffect *)arg0 + 1))->field10 * D_800BE9A4));
    if (((ScreenEffect *)arg0)->y > BOTTOM_OF_SCREEN) {
        return 0;
    }
    return 1;
}
void func_1511650C(void *, s32, s32, f32);
void func_100111C8(u16);

void func_150BE210(PlacedObject *arg0) {

    if ((arg0->state & 3) != 3) {
        func_1511650C(arg0, 1, 0x62C, 500.0f);
        if (arg0->flags & 4) {
            arg0->unk_84.f += arg0->spinY;
        } else if (arg0->unk_84.f > 270.0f) {
            arg0->unk_84.f = 270.0f;
        }
        if (arg0->unk_84.f > 360.0f) {
            arg0->state &= 0xFFFC;
            arg0->state |= 3;
            arg0->spinY = 0.0f;
            func_100111C8(arg0->sound);
            arg0->sound = 0;
        }
    }
}

void func_150BE2E8(PlacedObject *arg0) {
    f32 temp_fa0;
    f32 temp_fs0;
    f32 temp_fv0;
    f32 temp_fv1;
    f32 var_fs1;
    f32 dest_x;
    f32 dest_y;
    f32 dest_z;
    f32 x;
    f32 y;
    f32 z;

    temp_fv0 = (f32) arg0->unk_7C.h[0];
    temp_fv1 = (f32) arg0->unk_7C.h[1];
    temp_fa0 = (f32) arg0->unk_80.h[0];
    dest_x = (f32) arg0->unk_80.h[1];
    dest_y = (f32) arg0->unk_84.h[0];
    dest_z = (f32) arg0->unk_84.h[1];
    temp_fs0 = (f32) arg0->settings.h[0] * 0.000061035156f;
    var_fs1 = (f32) arg0->settings.h[1] * 0.000061035156f;
    temp_fs0 -= temp_fs0 * 0.128f;
    var_fs1 += temp_fs0 * (f32) D_800BE9E4;
    x = ((dest_x - temp_fv0) * var_fs1) + temp_fv0;
    y = ((dest_y - temp_fv1) * var_fs1) + temp_fv1;
    z = ((dest_z - temp_fa0) * var_fs1) + temp_fa0;
    arg0->x = (s16) (s32) x;
    arg0->y = (s16) (s32) y;
    arg0->z = (s16) (s32) z;
    if (var_fs1 > 1.0f) {
        var_fs1 = 1.0f;
    }
    arg0->settings.h[0] = (s16) (s32) (temp_fs0 * 16384.0f);
    arg0->settings.h[1] = (s16) (s32) (var_fs1 * 16384.0f);
}

void *func_150BE438(void *arg0, s32 arg1) {
    struct127 *temp_v1;

    *(s16 *)arg0 = 0x68;
    temp_v1 = &D_800CC2D0[arg1];
    ((GameCommand *)arg0)[0].value = temp_v1->unk2E8;
    ((GameCommand *)arg0)[1].opcode = 0xE;
    ((GameCommand *)arg0)[1].value = temp_v1->unk2E4.w;
    return (GameCommand *)arg0 + 2;
}
typedef struct BeeCavernBounds {
    u8 pad0[0x14C];
    f32 lower, upper;
} BeeCavernBounds;
typedef struct BeeCavernHit {
    f32 height;
    s16 vertices[9];
    u8 pad16[2];
    s32 field18;
    u8 field1C, field1D, pad1E[2];
    void *field20;
} BeeCavernHit;
typedef struct BeeCavernPrimary {
    s32 countBase, countRange;
    Vec3i position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 timer, timerRange;
    f32 sizeBase, sizeRange, spinRange, chance;
    s8 kind;
    u8 pad41[3];
} BeeCavernPrimary;
typedef struct BeeCavernSecondary {
    s32 countBase, countRange;
    Vec3i position;
    s16 yawBase, yawRange, pitchBase, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    s16 timer, timerRange;
    f32 sizeBase, sizeRange, spinRange;
} BeeCavernSecondary;
typedef struct BeeCavernParticles {
    Vec3i position;
    f32 magnitudeBase, magnitudeRange, scaleBase, scaleRange, directionBase, directionRange;
    s16 countBase, countRange, variantBase, variantRange;
    s16 lifeBase, lifeRange, modeBase, modeRange;
    s8 kind;
    u8 pad35[3];
    f32 chance;
    s16 field3C, field3E;
    s32 field40;
} BeeCavernParticles;
void func_1504715C(void *, void *);
void func_1515080C(void *, const s32 *, const f32 *, s32, void *, u32, u8, u8, s8, void *, f32, u8, u8, u8, s32);
void func_15152190(void *, const void *, const void *, u32, f32, u8, u8, s32);
void func_15153F18(s16 *, void *, void *, u8, s32);

void func_150BE494(void *arg0, u8 arg1, s32 group) {
    Vec3i position;
    f32 upper;
    f32 lower;
    f32 radius;
    BeeCavernHit hit;
    BeeCavernPrimary primary;
    BeeCavernSecondary secondary;

    if (arg0 != NULL) {
        radius = (((BeeCavernBounds *)arg0)->lower + ((BeeCavernBounds *)arg0)->upper) * 0.5f;
        func_1515C244(arg0, &position, &upper, &lower);
        func_1504715C(&hit, arg0);
        primary.countBase = 10;
        primary.countRange = 0;
        primary.position = position;
        primary.yawBase = 0;
        primary.yawRange = 0xFF;
        primary.pitchBase = -0x40;
        primary.pitchRange = 0x32;
        primary.speedBase = 13.0f;
        primary.speedRange = 9.0f;
        primary.gravityBase = -1.3260001f;
        primary.gravityRange = 0.441f;
        primary.timer = 0x4B;
        primary.timerRange = 0x28;
        primary.sizeBase = radius;
        primary.sizeRange = 0.0f;
        primary.spinRange = 14.098001f;
        primary.chance = 1.0f;
        primary.kind = 0xB;
        func_1515080C(&primary, D_800A0010, D_800A0038, 10, NULL, 0, 0, 1, -1, &hit, 55.0f, 0, 0, arg1, group);
        secondary.countBase = 0x11;
        secondary.countRange = 9;
        secondary.position = position;
        secondary.speedBase = 14.0f;
        secondary.speedRange = 11.0f;
        secondary.yawBase = 0;
        secondary.yawRange = 0xFF;
        secondary.pitchBase = -0x3F;
        secondary.pitchRange = 0x4B;
        secondary.timer = 0x28;
        secondary.timerRange = 0x14;
        secondary.gravityBase = -0.8f;
        secondary.gravityRange = 0.303f;
        secondary.sizeBase = 0.15100001f;
        secondary.sizeRange = 0.15900001f;
        secondary.spinRange = 29.787f;
        func_15152190(&secondary, D_800A0060, D_800A0064, 1, 10.0f, 0, arg1, group);
        {
            BeeCavernParticles particles;
            s16 angles[4];

            particles.position = position;
            particles.magnitudeBase = 6.9f;
            particles.countBase = 4;
            particles.countRange = 3;
            angles[0] = 0;
            angles[1] = 0xFF;
            angles[2] = -0x2B;
            angles[3] = 0x1A;
            particles.variantBase = 3;
            particles.variantRange = 3;
            particles.lifeBase = 0x1E;
            particles.lifeRange = 0x14;
            particles.modeBase = 0x9B;
            particles.modeRange = 0x64;
            particles.field3C = 0x10;
            particles.field3E = 0xF;
            particles.field40 = 0;
            particles.kind = 0;
            particles.magnitudeRange = 14.900001f;
            particles.scaleBase = 1.281f;
            particles.scaleRange = 0.54300004f;
            particles.directionBase = 15.7f;
            particles.directionRange = 18.9f;
            particles.chance = 0.5f;
            func_15153F18(angles, &particles, &hit, arg1, group);
            particles.kind = 2;
            func_15153F18(angles, &particles, &hit, arg1, group);
            particles.kind = 0xA;
            func_15153F18(angles, &particles, &hit, arg1, group);
        }
    }
}
