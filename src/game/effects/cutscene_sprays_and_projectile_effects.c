#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/cutscene_sprays_and_projectile_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct DistantFlame {
    BeamEffect beam;
    u8 unk_110[0x50];
    f32 angle;
} DistantFlame;

typedef struct CutsceneTrailBurst {
    f32 positionAndMotion[9];
    s16 countAnglesCapacityLife[10];
    u8 textureAndFlags[4];
    s32 callbacks[6];
    u8 intensityAndAlpha[4];
    s32 lightAndRenderSettings[9];
    u8 colorModes[4];
    s16 fadeTiming[2];
    s32 groundMaterial;
} CutsceneTrailBurst;

typedef struct {
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    f32 position[3];
    s16 countBase;
    s16 countRange;
    f32 directionBase;
    f32 directionRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 gravityBase;
    f32 gravityRange;
    s8 alphaBase;
    s8 alphaRange;
    u8 unk_2E[2];
    f32 sizeBase;
    f32 sizeRange;
    s8 unk_38;
    s8 kind;
    u8 unk_3A[2];
    f32 landingChance;
    s8 wobble;
    u8 unk_41[3];
    f32 bounceChance;
} CutsceneDropBurst;

void liquid_drop_emit(s16 *, f32 *, s32, u8, s32);
void trail_motion_emit(f32 *, u8, s32);

void cutscene_emit_negative_z_sprays(u8 eventKey) {
    CutsceneTrailBurst packet;

    packet.positionAndMotion[0] = 8152.0f;
    packet.positionAndMotion[1] = 40.0f;
    packet.positionAndMotion[2] = -309.0f;
    packet.positionAndMotion[7] = 40.92f;
    packet.positionAndMotion[8] = 20.45f;
    packet.positionAndMotion[3] = 9.0f;
    packet.positionAndMotion[4] = 21.9f;
    packet.countAnglesCapacityLife[0] = 0xC;
    packet.countAnglesCapacityLife[1] = 0xD;
    packet.countAnglesCapacityLife[2] = -0xA0;
    packet.countAnglesCapacityLife[4] = -0x3C;
    packet.countAnglesCapacityLife[3] = 0x45;
    packet.countAnglesCapacityLife[5] = 0x43;
    packet.countAnglesCapacityLife[6] = 3;
    packet.countAnglesCapacityLife[7] = 5;
    packet.countAnglesCapacityLife[8] = 0x32;
    packet.countAnglesCapacityLife[9] = 0x1F;
    packet.positionAndMotion[5] = 1.46f;
    packet.positionAndMotion[6] = 0.5f;
    packet.textureAndFlags[0] = 0xB;
    packet.textureAndFlags[1] = 1;
    packet.textureAndFlags[2] = 0x28;
    packet.callbacks[0] = 1;
    packet.callbacks[1] = 4;
    packet.callbacks[2] = 0;
    packet.callbacks[3] = 0;
    packet.callbacks[4] = 0;
    packet.callbacks[5] = 0;
    packet.intensityAndAlpha[0] = 0xFF;
    packet.intensityAndAlpha[1] = 0xFF;
    packet.intensityAndAlpha[2] = 0;
    packet.lightAndRenderSettings[0] = 3;
    packet.lightAndRenderSettings[1] = 0xFF;
    packet.lightAndRenderSettings[2] = 0;
    packet.lightAndRenderSettings[3] = 0x220005;
    packet.lightAndRenderSettings[4] = 0x1D0600;
    packet.lightAndRenderSettings[5] = 1;
    packet.lightAndRenderSettings[6] = 0x3B;
    packet.lightAndRenderSettings[7] = 0x80;
    packet.lightAndRenderSettings[8] = 0x20;
    packet.colorModes[0] = 0;
    packet.colorModes[1] = 7;
    packet.fadeTiming[0] = 0xC;
    packet.fadeTiming[1] = 0x15;
    trail_motion_emit(packet.positionAndMotion, eventKey, 1);
    packet.positionAndMotion[7] = 100.0f;
    packet.positionAndMotion[8] = 57.5f;
    packet.positionAndMotion[3] = 55.6f;
    packet.positionAndMotion[4] = 39.0f;
    packet.countAnglesCapacityLife[0] = 2;
    packet.countAnglesCapacityLife[1] = 3;
    packet.countAnglesCapacityLife[2] = -0x6C;
    packet.countAnglesCapacityLife[4] = -0x16;
    packet.countAnglesCapacityLife[3] = 0x15;
    packet.countAnglesCapacityLife[5] = 0x16;
    packet.countAnglesCapacityLife[6] = 7;
    packet.countAnglesCapacityLife[7] = 0;
    packet.countAnglesCapacityLife[8] = 0x30;
    packet.countAnglesCapacityLife[9] = 0x15;
    packet.positionAndMotion[5] = 0.46f;
    packet.positionAndMotion[6] = 1.0f;
    trail_motion_emit(packet.positionAndMotion, eventKey, 1);
    {
        CutsceneDropBurst spawn;

        *(Vec3f *)spawn.position = *(Vec3f *)packet.positionAndMotion;
        spawn.countBase = 0x19;
        spawn.countRange = 0x12;
        spawn.yawBase = -0x9F;
        spawn.yawRange = 0x44;
        spawn.pitchBase = -0x34;
        spawn.pitchRange = 0x26;
        spawn.lifeBase = 0x19;
        spawn.lifeRange = 0x19;
        *(u8 *)&spawn.alphaBase = 0x9B;
        spawn.alphaRange = 0x64;
        spawn.unk_38 = 1;
        spawn.kind = 6;
        spawn.landingChance = 0.0f;
        spawn.wobble = 1;
        spawn.bounceChance = 0.0f;
        spawn.directionBase = 40.0f;
        spawn.directionRange = 35.0f;
        spawn.gravityBase = -2.0210001f;
        spawn.gravityRange = 0.89400005f;
        spawn.sizeBase = 1152.0f;
        spawn.sizeRange = 848.0f;
        liquid_drop_emit(&spawn.yawBase, spawn.position, 0, eventKey, 1);
    }
}


void trail_motion_emit(f32 *, u8, s32);

void cutscene_emit_positive_z_spray(u8 eventKey) {
    CutsceneTrailBurst packet;

    packet.positionAndMotion[0] = 8152.0f;
    packet.positionAndMotion[1] = 40.0f;
    packet.positionAndMotion[2] = 309.0f;
    packet.positionAndMotion[7] = 100.0f;
    packet.positionAndMotion[8] = 57.5f;
    packet.positionAndMotion[3] = 55.6f;
    packet.positionAndMotion[4] = 39.0f;
    packet.countAnglesCapacityLife[0] = 2;
    packet.countAnglesCapacityLife[1] = 3;
    packet.countAnglesCapacityLife[2] = -0x29;
    packet.countAnglesCapacityLife[4] = -0x16;
    packet.countAnglesCapacityLife[3] = 0x15;
    packet.countAnglesCapacityLife[5] = 0x16;
    packet.countAnglesCapacityLife[6] = 7;
    packet.countAnglesCapacityLife[7] = 0;
    packet.countAnglesCapacityLife[8] = 0x30;
    packet.countAnglesCapacityLife[9] = 0x15;
    packet.positionAndMotion[5] = 0.46f;
    packet.positionAndMotion[6] = 1.0f;
    packet.textureAndFlags[0] = 0xB;
    packet.textureAndFlags[1] = 1;
    packet.textureAndFlags[2] = 0x28;
    packet.callbacks[0] = 1;
    packet.callbacks[1] = 4;
    packet.callbacks[2] = 0;
    packet.callbacks[3] = 0;
    packet.callbacks[4] = 0;
    packet.callbacks[5] = 0;
    packet.intensityAndAlpha[0] = 0xFF;
    packet.intensityAndAlpha[1] = 0xFF;
    packet.intensityAndAlpha[2] = 0;
    packet.lightAndRenderSettings[0] = 3;
    packet.lightAndRenderSettings[1] = 0xFF;
    packet.lightAndRenderSettings[2] = 0;
    packet.lightAndRenderSettings[3] = 0x220005;
    packet.lightAndRenderSettings[4] = 0x1D0600;
    packet.lightAndRenderSettings[5] = 1;
    packet.lightAndRenderSettings[6] = 0x3B;
    packet.lightAndRenderSettings[7] = 0x80;
    packet.lightAndRenderSettings[8] = 0x20;
    packet.colorModes[0] = 0;
    packet.colorModes[1] = 7;
    packet.fadeTiming[0] = 0xC;
    packet.fadeTiming[1] = 0x15;
    trail_motion_emit(packet.positionAndMotion, eventKey, 1);
}
f32 random_fraction(void);
void arc_run_line_callback(f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, s32, u8);

void cutscene_emit_spray_lines(u8 eventKey) {
    arc_run_line_callback(
        8500.0f,
        -490.0f,
        -328.0f,
        8500.0f,
        -490.0f,
        328.0f,
        (random_fraction() * 8.0f) + 8.0f,
        1,
        0,
        0.0f,
        0,
        eventKey
    );
    arc_run_line_callback(
        8843.0f,
        -560.0f,
        -580.0f,
        8117.0f,
        -560.0f,
        -580.0f,
        (random_fraction() * 3.0f) + 4.0f,
        3,
        0,
        0.0f,
        0,
        eventKey
    );
}

s32 cutscene_spray_fade(TrailEffect *trail) {
    TrailMotion *motion = trail->data;
    s32 alpha = trail->timer * 8;

    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    motion->alpha = alpha;
    if ((u8)alpha < 0) {
        return 0;
    }
    return 1;
}

s32 arc_point_cutscene_spray(s32 arcMode, s32 pointIndex, f32 x, f32 y, f32 z,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 angle, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, u8 eventKey) {
    CutsceneTrailBurst packet;

    packet.positionAndMotion[0] = x;
    packet.positionAndMotion[1] = y;
    packet.positionAndMotion[2] = (z + 15.0f) - random_fraction() * 30.0f;
    packet.countAnglesCapacityLife[0] = 1;
    packet.countAnglesCapacityLife[1] = 0;
    packet.countAnglesCapacityLife[2] = (s32)(packet.positionAndMotion[2] * 0.07012195f) - 0x40;
    packet.countAnglesCapacityLife[4] = 0;
    packet.countAnglesCapacityLife[3] = 9;
    packet.countAnglesCapacityLife[5] = 0;
    packet.countAnglesCapacityLife[6] = 3;
    packet.countAnglesCapacityLife[7] = 3;
    packet.countAnglesCapacityLife[8] = 0x28;
    packet.countAnglesCapacityLife[9] = 0x15;
    packet.positionAndMotion[7] = 200.0f;
    packet.positionAndMotion[8] = 150.0f;
    packet.positionAndMotion[3] = 22.0f;
    packet.positionAndMotion[4] = 44.0f;
    packet.positionAndMotion[5] = 0.0f;
    packet.positionAndMotion[6] = 0.0f;
    packet.textureAndFlags[0] = 0xB;
    packet.textureAndFlags[1] = 1;
    packet.textureAndFlags[2] = 0x28;
    packet.callbacks[0] = 1;
    packet.callbacks[1] = 4;
    packet.callbacks[2] = 0;
    packet.callbacks[3] = 0;
    packet.callbacks[4] = 0;
    packet.callbacks[5] = 0;
    packet.intensityAndAlpha[0] = 0xFF;
    packet.intensityAndAlpha[1] = 0xFF;
    packet.intensityAndAlpha[2] = 0;
    packet.lightAndRenderSettings[0] = 3;
    packet.lightAndRenderSettings[1] = 0xFF;
    packet.lightAndRenderSettings[2] = 0;
    packet.lightAndRenderSettings[3] = 0x220005;
    packet.lightAndRenderSettings[4] = 0x1D0600;
    packet.lightAndRenderSettings[5] = 1;
    packet.lightAndRenderSettings[6] = 0x3B;
    packet.lightAndRenderSettings[7] = 0x80;
    packet.lightAndRenderSettings[8] = 0x20;
    packet.colorModes[0] = 0;
    packet.colorModes[1] = 7;
    packet.fadeTiming[0] = 0xC;
    packet.fadeTiming[1] = 0x15;
    trail_motion_emit(packet.positionAndMotion, eventKey, 1);
    return 1;
}


void liquid_drop_emit(s16 *, f32 *, s32, u8, s32);

s32 arc_point_cutscene_drops(s32 arcMode, s32 pointIndex, f32 x, f32 y, f32 z,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 angle, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, u8 eventKey) {
    CutsceneDropBurst spawn;

    spawn.position[0] = x;
    spawn.position[1] = y;
    spawn.position[2] = z;
    spawn.countBase = 6;
    spawn.countRange = 5;
    spawn.yawBase = 0x6B;
    spawn.yawRange = 0x46;
    spawn.pitchBase = -0x1F;
    spawn.pitchRange = 0x2E;
    spawn.lifeBase = 0x64;
    spawn.lifeRange = 0;
    *(u8 *)&spawn.alphaBase = 0x9B;
    spawn.alphaRange = 0x64;
    spawn.sizeRange = 0.0f;
    spawn.unk_38 = 1;
    spawn.kind = 6;
    spawn.landingChance = 0.0f;
    spawn.wobble = 1;
    spawn.bounceChance = 0.0f;
    spawn.directionBase = 30.0f;
    spawn.directionRange = 35.0f;
    spawn.gravityBase = -2.328f;
    spawn.gravityRange = 1.6630001f;
    spawn.sizeBase = 1655.0f;
    liquid_drop_emit(&spawn.yawBase, spawn.position, 0, eventKey, 1);
    return 1;
}

typedef struct {
    s32 x;
    s32 y;
    s32 z;
    f32 radius;
    f32 rate;
    s16 lifetime;
    s8 flags;
    s8 emitter;
    s8 callbackSet;
    s8 callback;
} CutsceneBloodTrailParams;

void cutscene_create_blood_trail(s32 x, s32 y, s32 z, s16 lifetime, u8 eventKey, s32 group) {
    CutsceneBloodTrailParams params;

    params.radius = 10.3f;
    params.x = x;
    params.y = y;
    params.z = z;
    params.rate = 0.5009f;
    params.lifetime = lifetime;
    params.flags = 5;
    params.emitter = 6;
    params.callbackSet = 3;
    params.callback = -1;
    blood_trail_create(&params, 0, eventKey, group);
}
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, s32, u8, u8, u8, s32);

void blood_trail_emit_drop_kind_6(f32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   f32 arg5, BloodTrailEffect *arg6) {
    f32 sp6C[3];
    f32 sp60[3];
    f32 temp_fv1;
    f32 random_float;
    u32 sp54;
    u32 sp50;
    f32 sp4C;

    sp6C[0] = arg0;
    sp6C[1] = arg1;
    sp6C[2] = arg2;
    temp_fv1 = ((random_fraction() * 112.0f) + 247.0f) * 0.001f;
    sp60[0] = -arg3 * temp_fv1;
    sp60[1] = -arg4 * temp_fv1;
    sp60[2] = -arg5 * temp_fv1;
    sp4C = random_fraction();
    sp50 = random_u32();
    sp54 = random_u32();
    random_float = random_fraction();
    liquid_drop_create(sp6C, sp60, 6, (sp4C * 0.27f) + -0.31f,
                   (sp50 & 0xF) + 0x19, (sp54 % 101U) + 0x9B,
                   (random_float * 119.0f) + 129.0f, 0, 1.0f, 1.0f,
                   1, 0, 1, 0, arg6->eventKey,
                   arg6->link.group);
}
typedef struct DiscFlameParams {
    f32 position[3];
    f32 maxWidth;
    f32 maxHeight;
    f32 minWidth;
    f32 minHeight;
    f32 peakHeight;
    s16 maxFrameSpeed;
    s16 minFrameSpeed;
    s16 timer;
    u8 color[4];
    s16 flags;
    u8 alpha;
    u8 intensity;
    u8 updateCallback;
    u8 expiredCallback;
    s32 extraSize;
    u8 finalUpdate;
    u8 unk_35[3];
    f32 accelerationY;
    f32 ceilingY;
    f32 shrinkRate;
    f32 growthRate;
} DiscFlameParams;

typedef struct DiscFlameEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D;
    s16 timer;
    u8 unk_10[0x18];
    f32 positionOrTime[4];
} DiscFlameEmitter;

void *flame_create(f32 *, u8, u8, u8, u8, s32);

void disc_flame_emitter_expire(DiscFlameEmitter *emitter) {
    f32 *position;
    DiscFlameParams packet;
    f32 firstScale;
    f32 secondScale;
    u8 angle;
    f32 waveX;
    f32 waveZ;
    f32 radius;

    angle = random_u32() & 0xFF;
    waveX = effect_cos_byte(angle - 0x40);
    waveZ = effect_cos_byte(angle);
    position = emitter->positionOrTime;
    radius = position[2] * random_fraction();
    packet.maxFrameSpeed = 0x6231; packet.minFrameSpeed = 0x1A4D;
    packet.color[0] = 0;
    packet.color[1] = 0;
    packet.color[2] = 0;
    packet.color[3] = 0xFF;
    packet.alpha = 0xFF;
    packet.intensity = 0xFF;
    packet.extraSize = 0;
    packet.flags = 1;
    packet.updateCallback = 0;
    packet.expiredCallback = 1;
    packet.timer = (random_u32() % 201U) + 100;
    packet.finalUpdate = 0xF;
    packet.accelerationY = 0.0f;
    packet.shrinkRate = 0.045f;
    packet.growthRate = 0.7f;
    packet.position[0] = position[0] + radius * waveX;
    packet.position[1] = position[3];
    packet.position[2] = position[1] + radius * waveZ;
    packet.ceilingY = 10000.0f;
    firstScale = random_fraction() * 0.5f + 1.0f;
    secondScale = random_fraction() * 0.5f + 1.0f;
    packet.maxWidth = 22.6f * firstScale;
    packet.minWidth = 13.786f * firstScale;
    packet.maxHeight = 57.969f * secondScale;
    packet.minHeight = 42.714f * secondScale;
    packet.peakHeight = 118.763f * secondScale;
    flame_create(packet.position, 0xA, 1, 0, emitter->eventKey, emitter->group);
    emitter->timer = (random_u32() % 51U) + 25;
}
f32 math_atan2(f32, f32);
Vec3f *camera_get_position(s32);
f32 angle_difference_radians(f32, f32);
void *memcpy(void *, const void *, u32);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
void distant_flame_emitter_update(DiscFlameEmitter *emitter) {
    f32 *timer;
    Vec3f *vector;
    DistantFlame *created;
    DiscFlameParams packet;
    f32 distance;
    f32 angle;

    timer = &emitter->positionOrTime[0];
    *timer += random_fraction() * 20.0f * 1.0e-09f * gFrameTimeStep * 36447764.0f;
    if (*timer > 1.0f) {
        vector = camera_get_position(gViewCurrent);
        distance = vector->x * vector->x + vector->z * vector->z;
        if (2500000.0f < distance) {
            packet.maxFrameSpeed = 0x6231;
            packet.minFrameSpeed = 0x1A4D;
            packet.position[1] = -390.0f;
            packet.color[0] = 0;
            packet.color[1] = 0;
            packet.color[2] = 0;
            packet.color[3] = 255;
            packet.intensity = 255;
            packet.updateCallback = 20;
            packet.expiredCallback = 1;
            packet.extraSize = 4;
            packet.flags = 1;
            packet.finalUpdate = 25;
            packet.ceilingY = 0.0f;
            packet.shrinkRate = 0.045f;
            packet.growthRate = 0.7f;
            do {
                angle = random_fraction() * 5.8659425f + 0.957204f;
                if (angle_difference_radians(math_atan2(vector->x, vector->z), angle) < 0.4f) {
                    f32 firstScale;
                    f32 secondScale;

                    math_polar_to_xz(angle, random_fraction() * 1278.0f + 3900.0f,
                                  &packet.position[0], &packet.position[2]);
                    firstScale = (random_fraction() * 1991.0f + 1985.0f) * 0.001f;
                    secondScale = (random_fraction() * 1493.0f + 3000.0f) * 0.001f;
                    packet.maxWidth = 22.6f * firstScale;
                    packet.minWidth = 13.786f * firstScale;
                    packet.maxHeight = 57.969f * secondScale;
                    packet.minHeight = 42.714f * secondScale;
                    packet.peakHeight = 118.763f * secondScale;
                    packet.timer = random_u32() % 151U + 50;
                    packet.accelerationY = random_fraction() * 500.0f * 0.001f;
                    packet.alpha = random_u32() % 156U + 100;
                    created = flame_create(packet.position, 10, 1, 0, emitter->eventKey, emitter->group);
                    if (created != 0) {
                        memcpy(&created->angle, &angle, 4U);
                    }
                }
                *timer -= 1.0f;
            } while (*timer > 1.0f);
        } else {
            do {
                *timer -= 1.0f;
            } while (*timer > 1.0f);
        }
    }
}


typedef struct DistantFlameMotion {
    u8 unk_0[0x2C];
    f32 width, height, unk_34, y;
    u8 unk_3C[0x10];
    f32 accelerationY, velocityY;
    u8 unk_54[0xFC];
    f32 shrinkRate;
} DistantFlameMotion;

s32 distant_flame_shrink_and_move(DistantFlameMotion *flame) {
    f32 *dt = &gFrameTimeStep;

    flame->width = flame->width - (flame->width * flame->shrinkRate);
    flame->height = flame->height - (flame->height * flame->shrinkRate);
    flame->y += (flame->velocityY * *dt) + (((0.5f * flame->accelerationY) * *dt) * *dt);
    flame->velocityY += flame->accelerationY * *dt;
    if ((flame->width < 10.0f) || (flame->height < 10.0f)) {
        return 0;
    }
    return 1;
}

s32 distant_flame_check_view(void *flame) {
    u8 shortenTimer;
    f32 tmp1;
    u8 clearFlag;
    f32 cameraX;
    f32 cameraZ;
    f32 magnitude;
    f32 *position;

    shortenTimer = 0;
    if (((BeamEffect *)flame)->timer >= 6) {
        clearFlag = 0;
        position = (f32 *)camera_get_position(gViewCurrent);
        cameraX = position[0];
        tmp1 = position[2];
        cameraZ = (magnitude = tmp1);
        tmp1 = cameraX;
        magnitude = tmp1 * tmp1 + magnitude * cameraZ;
        if (magnitude < 2500000.0f) {
            shortenTimer = 1;
        } else {
            shortenTimer = clearFlag;
            magnitude = position[0];
            if (0.4f <
                angle_difference_radians(math_atan2(magnitude,
                                           position[2]),
                              ((DistantFlame *)flame)->angle)) {
                shortenTimer = 1;
            }
        }
    }
    if (shortenTimer != 0) {
        ((BeamEffect *)flame)->timer = 5;
    }
    return 1;
}
Gfx *actor_scroll_tile_four(Gfx *gdl, Actor *actor)
{
  s32 tileEndS;
  f32 progress;
  s32 tileStartS;
  s32 scrollS;
  s32 scrollT;
  s32 duration;
  duration = actor->unk2E8;
  if (duration != 0)
  {
    progress = ((f32)actor->unk2E4.w) / ((f32) duration);
  }
  else
  {
    progress = 1.0f;
  }
  progress = 1.0f - progress;
  scrollS = (s32) ((500.0f * progress) + 2.0f);
  scrollT = 2 - actor->unk2EC;
  tileStartS = scrollS;
  actor->unk2EC = tileStartS / 3;
  while (scrollT < 0)
  {
    scrollT += 0x40;
  }

 { Gfx *_g = (Gfx *) (gdl++); _g->words.w0 = ((0xF2 << 24) | ((tileStartS & 0xFFF) << 12)) | (scrollT & 0xFFF);
    tileEndS = 0x1FE;
    _g->words.w1 = ((4 << 24) | (tileEndS << 12)) | 0x3E;
  }
  return gdl;
}
void actor_move(void *);
void actor_apply_gravity(void *);
void actor_update_ground(u8 *, f32);
void actor_update_landing(u8 *, f32);
void actor_play_animation(void *, u16, f32, f32, f32, f32, s32);
void actor_sync_child_animation_time(void *, void *);
void bot_add_danger_area(f32, f32, f32, f32);
void actor_remove(u8 *, s32);
void actor_dispatch_projectile_effect(void *, s32, void *);

typedef struct TimedProjectileRelease {
    void *owner;
    Vec3f position;
    s32 index;
} TimedProjectileRelease;

void actor_update_timed_attachment(Actor *actor) {
    u32 index;
    s32 mode;
    Actor *linked;
    s32 reason;
    TimedProjectileRelease release;

    actor->noShoveFlags |= 0x04000000;
    if (actor->scriptTarget != 0 && actor->parentIndexPlusOne == 0) {
        actor->old_x_position = gActors[actor->owner - 1].x_position;
        actor->old_y_position = gActors[actor->owner - 1].y_position;
        actor->old_z_position = gActors[actor->owner - 1].z_position;
        actor->scriptTarget = 0;
    }
    actor_move(actor);
    actor_apply_gravity(actor);
    actor_update_ground((u8 *)actor, actor->old_y_position);
    actor_update_landing((u8 *)actor, actor->groundY);
    if (actor->heightAboveGround == 0.0f) {
        actor->xz_velocity *= 0.5f;
    }
    index = actor->parentIndexPlusOne;
    if (index != 0) {
        s32 kind;

        actor->scriptTarget = index;
        kind = gActors[index - 1].animationId.uh;
        if (kind == 0x1F9) {
            mode = 2;
        } else if (kind == 0x1FB) {
            mode = 3;
        } else {
            mode = 1;
        }
    } else {
        mode = 0;
    }
    actor_play_animation(actor, mode, 0.0f, 0.0f, 0.0f, 0.0f, 0);
    if (actor->parentIndexPlusOne != 0) {
        actor_sync_child_animation_time(actor, &gActors[actor->parentIndexPlusOne - 1]);
    }
    if (actor->unk2E4.w != 0) {
        if (actor->parentIndexPlusOne != 0) {
            linked = &gActors[actor->parentIndexPlusOne - 1];
            if (linked->interaction_state == 5) {
                actor->parentIndexPlusOne = 0;
                actor->unk2E4.w = 0;
            }
        } else {
            linked = NULL;
        }
        if (gMultiplayer == 0 && gCutsceneState[0] == 0 && actor->parentIndexPlusOne == 0) {
            actor->unk2E4.w = 0;
        }
        if (gFrameTicks < actor->unk2E4.w) {
            actor->unk2E4.w -= gFrameTicks;
            if (gMultiplayer != 0) {
                bot_add_danger_area(actor->x_position, actor->y_position, actor->z_position, 900.0f);
            }
        } else {
            release.position.x = actor->x_position;
            release.position.y = actor->y_position;
            release.position.z = actor->z_position;
            release.owner = &gActors[actor->owner - 1];
            release.index = actor->parentIndexPlusOne;
            if (linked != NULL) {
                linked->immune = linked->stunned = 0;
                if (linked->health != 0) {
                    linked->health = 1;
                }
            }
            if (gMultiplayer != 0) {
                reason = 0xB;
            } else {
                reason = 0xE;
            }
            actor_dispatch_projectile_effect(actor, reason, &release);
            actor_remove((u8 *)actor, 1);
        }
    }
}

void math_approach_xz(f32, f32, f32, f32 *, f32 *);
void actor_approach_speed(f32, void *, f32, f32, u8);
void actor_run_script_movement(u8 *);
void actor_update_carried(u8 *);
void actor_update_physics(u8 *);
u16 math_heading(f32, f32, s32);
u8 actor_turn_towards(u8 *, u8, u16);
void actor_pitch_by_travel_direction(void *, u16, f32, f32);
void actor_event_play_channel2_to_1800(void);
void actor_event_play_channel1_to_1800(void);
void sound_stop_actor_channel2(s32);
s32 sound_actor_channel2_is_playing(u8 *);
void sound_set_actor_channel2_volume(u8 *, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void actor_update_rolling(Actor *actor) {
    f32 brakeRate;
    f32 travelSpeed;
    f32 velocityX;
    f32 rollRate;
    f32 velocityZ;
    u16 angle;
    u16 turnHeading;
    s32 volume;

    brakeRate = 0.25f;
    rollRate = 0.5f;
    actor->counter2 = 10;
    if (actor->id == 0x25) {
        math_approach_xz(0.0f, 0.0f, 0.15f, &actor->extraVelocityX, &actor->extraVelocityZ);
        brakeRate = 0.1f;
        if (actor->unk87 & 1) {
            actor->unk224 = actor->y_position;
        }
        actor->shadowSize = 0;
    }
    actor_approach_speed(0.0f, actor, 2.0f, brakeRate, 0);
    actor->gravity = 3.0f;
    if (actor->id == 0x10) {
        rollRate = 0.375f;
    }
    if (actor->id == 0xAC) {
        rollRate = 1.5f;
    }
    rollRate *= 0.75f;
    actor_run_script_movement((u8 *)actor);
    if (actor->carrierActor != 0) {
        actor_update_carried((u8 *)actor);
    }
    actor_update_physics((u8 *)actor);
    actor->unk_BC = (actor->x_position - actor->old_x_position) * gFrameTimeStepInverse;
    velocityX = actor->unk_BC;
    actor->unk148 = (actor->z_position - actor->old_z_position) * gFrameTimeStepInverse;
    velocityZ = actor->unk148;
    travelSpeed = sqrtf(velocityX * velocityX + velocityZ * velocityZ);
    if ((travelSpeed + 4.0f) * 2.0f < actor->xz_velocity) {
        actor->xz_velocity = travelSpeed * 2.0f;
    }
    if (actor->unk87 == 4) {
        gActorEventParameter = 0xFF020133;
        gActorCurrent = gActors;
        actor_event_play_channel1_to_1800();
        gActorCurrent = actor;
        actor->extraVelocityX = actor->unk_BC;
        actor->extraVelocityZ = actor->unk148;
        actor->xz_velocity = 0.0f;
    }
    actor->unk87 *= 2;
    if (travelSpeed > 0.5f && actor->carrierActor == 0) {
        actor->targetAngle = math_heading(actor->x_position - actor->old_x_position,
                                              actor->old_z_position - actor->z_position, 0);
    }
    angle = actor->targetAngle;
    if ((actor->facingAngle - angle - 0x4000) & 0x8000) {
        turnHeading = angle;
    } else {
        turnHeading = angle ^ 0x8000;
    }
    actor_turn_towards((u8 *)actor, 2, turnHeading);
    if (actor->heightAboveGround > 30.0f) {
        actor->stickSpeed *= 0.9f;
    } else {
        actor->stickSpeed = travelSpeed * 2.0f;
    }
    if (actor->carrierActor != 0) {
        actor->stickSpeed = 0.0f;
    }
    actor_pitch_by_travel_direction(actor, actor->targetAngle, actor->stickSpeed,
                  (2.0f - actor->xz_scale) * rollRate);
    if (actor->stickSpeed < 0.2f) {
        sound_stop_actor_channel2((s32)actor);
    } else if (sound_actor_channel2_is_playing((u8 *)actor) == 0) {
        if (actor->id == 0xAC) {
            gActorEventParameter = 0x630;
        } else if (actor->id == 0x25) {
            gActorEventParameter = 0x67A;
        } else {
            gActorEventParameter = 0x62A;
        }
        actor_event_play_channel2_to_1800();
    } else {
        volume = actor->stickSpeed * 2500.0f;
        if (volume > 0x6D60) {
            volume = 0x6D60;
        }
        if (actor->id == 0x25) {
            volume >>= 1;
        }
        sound_set_actor_channel2_volume((u8 *)actor, volume);
    }
    if (actor->stickSpeed < 0.2f) {
        sound_stop_actor_channel2((s32)actor);
    }
}
void actor_update_physics(u8 *);
void actor_remove(u8 *, s32);
void actor_dispatch_projectile_effect(void *, s32, void *);
void projectile_emit_trail_arc(f32, f32, f32, u8);
void projectile_emit_impact(Actor *);
void motion_trail_start(u8 *, s32, s32);
void radial_sprite_emitter_create(s32, s32, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s16, s32, u8, s32);
s32 sound_play_at_actor(s32, void *, u32, s16, s32);
void sound_play_at_actor_overlap(u16, void *, s32, s32, s32);

void actor_update_spinning_projectile(Actor *actor) {
    if (actor->interaction_state == 0x14) {
        if (actor->unk2E4.w == 0) {
            radial_sprite_emitter_create(0x2F, 1, actor->x_position, actor->y_position + 30.0f,
                          actor->z_position, 0x7D0, 0x3E8, 0x190, 0xC8, 0xC00, 0xC00, 1, 1, 0,
                          0xFF, 0);
        } else {
            motion_trail_start((u8 *)actor, 0x64, 0);
        }
    }
    if (actor->y_velocity < 0.0f && actor->heightAboveGround > 20.0f && actor->unk_136 == 0 &&
        actor->heightAboveGround < -20.0f * actor->y_velocity) {
        sound_play_at_actor_overlap(0x92, actor, 0x7D00, 0xC8, 0x9C4);
        actor->unk_136 = 1;
    }
    if (actor->counter5 == 0) {
        actor->unk148 = 70.0f;
        if (actor->unk2E4.w == 0) {
            radial_sprite_emitter_create(0x2F, 1, actor->x_position, actor->y_position + 30.0f,
                          actor->z_position, 0x898, 0x500, 0x320, 0x2BC, 0xC00, 0xC00, 0x14, 1,
                          0, 0xFF, 0);
            projectile_emit_trail_arc(actor->x_position, actor->y_position + 30.0f,
                          actor->z_position, 0xFF);
            actor_dispatch_projectile_effect(actor, 6, NULL);
        } else {
            motion_trail_start((u8 *)actor, 0x64, 0);
        }
        sound_play_at_actor(0x1A9, actor, 0x7FFF, 0x3E8, 0x7D0);
        actor->attackMoveIndexPlusOne = 1;
        actor->attackMoveTimeLeft = 500.0f;
        actor->noShoveFlags |= 0x01008000;
    }
    actor->immune = 0xFF;
    if (++actor->counter5 >= 11) {
        actor->noShoveFlags &= ~0x8000;
    }
    actor->yaw = (actor->facingAngle + 0x4000) * 0.005493164f;
    actor_update_physics((u8 *)actor);
    actor->pitch += actor->unk148;
    actor->unk148 *= 0.96f;
    if ((actor->heightAboveGround == 0.0f && actor->counter5 >= 21 && actor->rootOffsetY == 0) ||
        actor->hasHit != 0 || actor->health == 0) {
        projectile_emit_impact(actor);
        sound_play_at_actor_overlap(0x93, actor, 0x7D00, 0xC8, 0x9C4);
        actor_remove((u8 *)actor, 1);
    }
}
u32 projectile_offset_pi_address(u32 address) {
    return address + 0xEDCBA988;
}
void memory_free(void *);
s32 osPiReadIo(u32, u32 *);
void particle_sprite_scatter_upward(s32, s32, s32, s32, f32, u8, s32);
void model_fragment_scatter(s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, u8, s32);
void particle_emitter_create(s16, s16, s16, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
                             s32, s32, s32, s32, s32, s32, s32, u8, s32, s32, s32, s32, s32, u8, s32);

void projectile_emit_impact(Actor *actor) {
    u32 check;
    s32 (*readCode)(u32, u32 *);
    u32 *code;
    LightSettings light;
    s32 position[3];

    radial_sprite_emitter_create(0x2F, 1, (s16)(s32)actor->x_position,
                  (s16)(s32)actor->y_position,
                  (s16)(s32)actor->z_position, 0x578, 0x500, 0x320,
                  0x4B0, 0x200, 0x200, 0x1E, 1, 0, 255, 0);
    check = 0xC23459B8;
    readCode = osPiReadIo;
    readCode(projectile_offset_pi_address(0xC23459B8), &check);
    if (check != 0x0330C820) {
        code = (u32 *)memory_free;
        code[0] = 0x03E00008;
        code[1] = 0;
    }
    model_fragment_scatter(3, 0xCB, actor->x_position, actor->y_position,
                   actor->z_position, 10.0f, 1.0f, 2.0f, 60.0f, 3,
                   60, -0.7f, 255, 0);
    particle_sprite_scatter_upward((s32)actor->x_position,
                   (s32)(actor->y_position + 20.0f),
                   (s32)actor->z_position, 10, 2000.0f, 255, 0);
    particle_emitter_create((s16)(s32)actor->x_position,
                   (s16)(s32)actor->y_position,
                   (s16)(s32)actor->z_position,
                   0xD, 0, 0, 0, 0, 0, 0, 0, 0, 4, 0, 0, 0, 255, 0, 0, 0,
                   20, 20, 2, 0, 0, 0, 0, 0x51, 0x51, 0x51, 0x51, 10, 1,
                   0, 255, 10, 0x578, 0x190, 1, 1, 0, 1, 0, 0, 0, 0, 0, 255, 0);
    light.flags = 3;
    light.updateCallback = -1;
    light.timer = random_u32() % 11U + 10;
    light.callbackSet = 0;
    position[0] = actor->x_position;
    position[1] = actor->y_position;
    position[2] = actor->z_position;
    light_effect_create(&light, position, random_u32() % 52U + 40,
                   255, 255, 90, 255, 0, 0, 255, 1);
}
