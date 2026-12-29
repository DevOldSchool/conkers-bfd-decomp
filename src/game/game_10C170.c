#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_10C170.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct Game10C170Smoke {
    s16 count;
    u8 unk_2[2];
    Vec3f position;
    s16 unk_10;
    u8 unk_12[2];
    f32 unk_14;
    s16 unk_18, unk_1A, unk_1C, unk_1E;
    f32 unk_20, unk_24, unk_28, unk_2C;
    f32 unk_30, unk_34, unk_38, unk_3C;
    f32 unk_40, unk_44, unk_48, unk_4C, unk_50;
    s8 unk_54, unk_55;
    s16 unk_56, unk_58;
    u8 unk_5A[2];
} Game10C170Smoke;

typedef struct Game10C170Effect {
    u8 unk_0[0x28];
    Vec3f position;
} Game10C170Effect;

void *memcpy(void *, const void *, u32);
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, void *, s32, u8, s32);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);
void explosion_emit_debris(s16 *, u8, u8, s32);
void explosion_shake_views(void *, f32, f32, f32, u8, u8, s32);
void explosion_sparks_create(f32 *, u8, s32);
f32 random_fraction(void);
/* Offset, velocity scales, speed and range index of the 15 particles.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A0D60[15] = {
    { -29.022f, -20.655f, -14.009f },
    { -51.612f, -23.07f, -212.214f },
    { 93.48f, -24.76f, -141.967f },
    { 136.363f, -20.358f, 54.784f },
    { -1.247f, -25.218f, 139.536f },
    { -183.712f, -27.429f, 80.539f },
    { -200.619f, -25.171f, -83.532f },
    { 71.607f, -19.136f, -323.491f },
    { 220.55f, -22.568f, -166.693f },
    { 240.525f, -22.392f, 124.099f },
    { 90.442f, -32.245f, 300.165f },
    { -177.672f, -23.695f, 237.533f },
    { -339.578f, -20.367f, 32.438f },
    { -254.773f, -20.701f, -179.78f },
    { -135.739f, -23.215f, -316.984f },
};
const f32 D_800A0E14[15] = {
    -0.900571f, -0.236319f, 0.549948f, 0.927915f, -0.008936f,
    -0.915855f, -0.923174f, 0.216125f, 0.797771f, 0.888685f,
    0.288496f, -0.598969f, -0.995468f, -0.817058f, -0.393647f,
};
const f32 D_800A0E50[15] = {
    -0.434708f, -0.971676f, -0.835199f, 0.372791f, 0.99996f,
    0.401509f, -0.384383f, -0.976366f, -0.60296f, 0.458518f,
    0.957481f, 0.800772f, 0.095092f, -0.576555f, -0.919262f,
};
const f32 D_800A0E8C[15] = {
    32.226208f, 218.40005f, 169.97981f, 146.95631f, 139.54156f,
    200.59071f, 217.31447f, 331.32156f, 276.4577f, 270.65262f,
    313.49448f, 296.62985f, 341.1238f, 311.81744f, 344.8245f,
};
const f32 D_800A0EC8[15] = {
    0.0f, 1.0f, 1.0f, 1.0f, 1.0f,
    1.0f, 1.0f, 2.0f, 2.0f, 2.0f,
    2.0f, 2.0f, 2.0f, 2.0f, 2.0f,
};
/* This unit's complete .data section, 0x80088960-0x80088978 plus end-of-object
 * padding to 0x80088980: base and range tables indexed by D_800A0EC8 (0-2).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
f32 D_80088960[] = { 28.0f, 23.0f, 15.0f };
f32 D_8008896C[] = { 4.0f, 5.0f, 4.0f };

void explosion_with_aftermath_create(f32 *arg0, u8 arg1, s32 group) {
    s32 bias;
    Game10C170Effect *result;

    bias = (s32)(gCameras[gViewCurrent].viewYaw * 0.7111111f);
    {
        ModelEffectParams packet;
        s32 i;
        Game10C170Smoke smoke;
        u8 index;

        packet.groundOffset = 15.0f;
        packet.bounce = 0.2f;
        packet.yScale = 1.0f;
        packet.xzScale = 1.0f;
        packet.rotation = gVectorZero;
        packet.scale.x = 1.0f;
        packet.scale.y = 1.0f;
        packet.scale.z = 1.0f;
        packet.rotationSpeed.y = 0.0f;
        packet.flags = 0x29E9;
        packet.callbackSet = 0;
        packet.visibility = 0;
        packet.alpha = 0xFF;
        packet.updateCallback = 0xD;
        packet.updateCallback2 = 0;
        packet.groundCallback = 0xA;
        packet.secondListCallback = 0;
        packet.wallCallback = 0;
        packet.expiredCallback = 0;
        packet.impactCallback = 0;
        packet.matrixCallback = 2;
        packet.lightMode = 2;
        packet.actor = 0;
        packet.actorKey = 0;
        packet.fadeTime = 0x23;
        packet.fadeRate = 7;
        packet.soundHandle = 0;
        packet.velocity.x = 0.0f;
        packet.velocity.z = 0.0f;
        for (i = 0; i < 15; i++) {
            index = D_800A0EC8[i];
            packet.position.x = arg0[0] + D_800A0D60[i].x;
            packet.position.y = arg0[1] + D_800A0D60[i].y;
            packet.position.z = arg0[2] + D_800A0D60[i].z;
            packet.velocity.y = D_80088960[index] + random_fraction() * D_8008896C[index];
            packet.rotationSpeed.x = D_800A0E8C[i] * D_800A0E50[i] * 0.019000001f;
            packet.rotationSpeed.z = D_800A0E8C[i] * D_800A0E14[i] * 0.019000001f;
            packet.gravity = random_fraction() * 0.208f + -1.0320001f;
            packet.timer = random_u32() % 111U + 0x82;
            if (random_u32() & 1) {
                packet.modelIndex = 0xC4;
            } else {
                packet.modelIndex = 0xC5;
            }
            model_effect_create_with_params(&packet, 3, 0xFF, 0, 0, arg1, group);
        }
        expanding_quad_create(-1, arg0[0], arg0[1], arg0[2], 0x1E, 0x32, 0, arg1, group);
        explosion_rumble_create(arg0, 506.0f, 1013.0f, 0.0009871669f, 0xF, 0x14, arg1, group);
        explosion_shake_views(arg0, 506.0f, 1013.0f, 0.0009871669f, 5, arg1, group);
        explosion_sparks_create(arg0, arg1, group);
        explosion_light_create(arg0, arg1, group);
        model_effect_create_expanding(arg0, random_fraction() * 4.0f + 12.0f, 1.6409999f, random_u32() % 56U + 0xC8, 0.0f, arg1, group);
        smoke.count = (random_u32() & 3) + 3;
        smoke.unk_10 = 0xBE;
        smoke.unk_18 = bias - 0x40;
        smoke.unk_1A = 0x80;
        smoke.unk_1C = -0x3F;
        smoke.unk_1E = 0x5A;
        smoke.unk_14 = 250.0f;
        smoke.position = *(Vec3f *)arg0;
        smoke.unk_20 = 5.0f;
        smoke.unk_28 = 15.0f;
        smoke.unk_2C = 15.0f;
        smoke.unk_30 = 0.0f;
        smoke.unk_34 = 0.0f;
        smoke.unk_54 = 1;
        smoke.unk_55 = 1;
        smoke.unk_56 = 0x64;
        smoke.unk_58 = 0x32;
        smoke.unk_24 = 10.0f;
        smoke.unk_50 = 10.0f;
        smoke.unk_38 = 0.0f;
        smoke.unk_3C = 0.25f;
        smoke.unk_40 = 0.5f;
        smoke.unk_44 = -0.7f;
        smoke.unk_48 = -0.62f;
        smoke.unk_4C = -5.0f;
        explosion_emit_debris(&smoke.count, 0, arg1, group);
        {
            Vec3f position;

            position = *(Vec3f *)arg0;
            result = timer_callback_object_create(0xF, 8, -1, -1, 1, 0, 0xC, arg1, group);
            if (result != NULL) {
                memcpy(&result->position, &position, 0xC);
            }
        }
    }
}

extern s32 collision_search_ground(Vec3f *, u16, f32, Game71820Hit *);
extern void smoke_column_create(Vec3f *, s16, u8, s32);
void ground_points_run_callback(Vec3f *, f32, f32, f32 *, s32, u8, s32, u8, s32);

void explosion_aftermath_expire(TimedEffect *arg0) {
    Vec3f *position;
    Game71820Hit hit;
    u8 flag;
    Vec3f alternate;
    Vec3f start;
    Vec3f result;

    flag = 0;
    position = (Vec3f *)(arg0 + 1);
    start.x = position->x;
    start.y = position->y + 500.0f;
    start.z = position->z;
    if (collision_search_ground(&start, 0, start.y - 1000.0f, &hit) != 0) {
        alternate.x = position->x;
        alternate.y = hit.height;
        alternate.z = position->z;
        flag = 1;
    }
    smoke_column_create(flag ? &alternate : position, (s16)((random_u32() % 62U) + 0x78),
                  arg0->unk_0C, arg0->link.group);
    result = *(flag ? &alternate : position);
    result.y += 500.0f;
    ground_points_run_callback(&result, result.y - 1000.0f, 250.0f, &hit.height, (random_u32() % 3U) + 3, 1, 0,
                  arg0->unk_0C, arg0->link.group);
}
typedef struct GroundFlameParams {
    Vec3f position;
    f32 maxWidth;
    f32 maxHeight;
    f32 minWidth;
    f32 minHeight;
    f32 peakHeight;
    s16 maxFrameSpeed;
    s16 minFrameSpeed;
    s16 timer;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    s16 flags;
    u8 alpha;
    u8 intensity;
    u8 updateCallback;
    u8 expiredCallback;
    s32 extraSize;
    u8 finalUpdate;
    f32 accelerationY;
    f32 ceilingY;
    f32 shrinkRate;
    f32 growthRate;
} GroundFlameParams;

f32 random_fraction(void);
void *flame_create(f32 *, u8, u8, u8, u8, s32);

void ground_point_create_flame(Vec3f *position, s32 arg1, s32 arg2, u8 eventKey, s32 group) {
    GroundFlameParams particle;
    f32 firstScale;
    f32 secondScale;
    s32 count;

    particle.position = *position;
    firstScale = random_fraction() * 0.5f + 1.0f;
    secondScale = random_fraction() * 0.5f + 1.0f;
    particle.maxWidth = 22.6f * firstScale;
    particle.minWidth = 13.786f * firstScale;
    particle.maxHeight = 57.969f * secondScale;
    particle.minHeight = 42.714f * secondScale;
    particle.peakHeight = 118.763f * secondScale;
    particle.maxFrameSpeed = 0x6231; particle.minFrameSpeed = 0x1A4D;
    particle.timer = random_u32() % 151 + 150;
    particle.red = 0;
    particle.green = 0;
    particle.blue = 0;
    particle.colorAlpha = 0xFF;
    particle.flags = 1;
    particle.alpha = random_u32() % 156 + 100;
    particle.intensity = 0xFF;
    particle.updateCallback = 0;
    particle.expiredCallback = 1;
    particle.extraSize = 0;
    particle.finalUpdate = 0xF;
    particle.accelerationY = 0.0f;
    particle.ceilingY = 10000.0f;
    particle.shrinkRate = 0.045f;
    particle.growthRate = 0.7f;
    flame_create(&particle.position.x, 10, 0, 0, eventKey, group);
    count = random_u32() % 3 + 1;
    for (; count > 0; count--) {
        math_polar_to_xy(random_u32() & 0xFF, 30.0f, &particle.position.x, &particle.position.z);
        particle.position.x += position->x;
        particle.position.z += position->z;
        firstScale = random_fraction() * 0.5f + 0.75f;
        secondScale = random_fraction() * 0.5f + 0.75f;
        particle.maxWidth = 22.6f * firstScale;
        particle.minWidth = 13.786f * firstScale;
        particle.maxHeight = 57.969f * secondScale;
        particle.minHeight = 42.714f * secondScale;
        particle.peakHeight = 118.763f * secondScale;
        particle.timer = random_u32() % 151 + 150;
        particle.alpha = random_u32() % 156 + 100;
        particle.expiredCallback = 0;
        flame_create(&particle.position.x, 10, 0, 0, eventKey, group);
    }
}
