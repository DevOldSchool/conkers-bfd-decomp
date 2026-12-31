#include "types.h"
#include "game_functions.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/pipeexplode.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_pipeexplode.md
 */

/* Position and facing of the three pipes. projection_footsteps_and_sparks reads them too.
 * Extent: docs/evidence/data-layout/effects_pipeexplode_rodata.md
 */
const PipeOrigin gPipeOrigins[3] = {
    { { 975.0f, 351.0f, 1723.0f }, 148 },
    { { 1005.0f, 351.0f, -1706.0f }, 234 },
    { { -1980.0f, 351.0f, -17.0f }, 63 },
};

typedef struct PipeExplodeSmoke {
    s16 count;
    u8 unk_2[2];
    Vec3f position;
    s16 unk_10;
    u8 unk_12[2];
    f32 radius;
    s16 pitchBase, pitchRange;
    s16 yawBase, yawRange;
    f32 speedBase, speedRange;
    f32 upBase, upRange;
    Vec3f direction;
    f32 sizeBase, sizeRange;
    f32 spinBase, spinRange;
    f32 rollBase, rollRange;
    u8 spawn, alternate;
    s16 first, last;
} PipeExplodeSmoke;

typedef struct PipeExplodeColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} PipeExplodeColor;

typedef struct PipeExplodeBurst {
    s16 countBase, countRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 startSpeedBase, startSpeedRange, endSpeedBase, endSpeedRange;
    PipeExplodeColor firstColor, secondColor;
    u8 flags;
    s16 lifeBase, lifeRange;
    u16 modes;
    f32 widthBase, widthRange;
    u8 alphaBase, alphaRange;
    s16 fadeStart, fadeRate;
    u8 kind;
} PipeExplodeBurst;

typedef struct PipeExplodeDebris {
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, motionFlags, unk_3A[2];
    s32 callbacks[6];
    u8 intensity, alpha;
} PipeExplodeDebris;

typedef struct PipeExplodeMessage {
    u8 id;
    u8 unk_1[3];
} PipeExplodeMessage;

void camera_shake(Camera *, s32, s32);
void explosion_emit_debris(s16 *, u8, u8, s32);
void arc_run_vertical_callback(f32, f32, f32, f32, s16, s16, s16, s16, u8, s32, f32, s32, u8);
void line_effect_emit(void *, u8);
void motion_trail_emit(void *, u8);
void *pipe_stream_create(void *, Vec3f *, s16);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
f32 random_fraction(void);

void pipe_explosion_create(u8 pipeIndex, u8 eventKey) {
    PipeExplodeSmoke smoke;
    f32 size;
    s16 count;
    PipeExplodeBurst burst;

    camera_shake(&gCameras[gPlayerViewLastIndex], 7, 1);
    smoke.count = (random_u32() & 1) + 3;
    smoke.position = gPipeOrigins[pipeIndex].position;
    smoke.radius = 170.0f;
    smoke.speedBase = 16.2f;
    smoke.speedRange = 17.6f;
    smoke.upBase = 19.300001f;
    smoke.upRange = 21.300001f;
    smoke.unk_10 = 0x12C;
    smoke.pitchBase = gPipeOrigins[pipeIndex].angle - 0x20;
    smoke.pitchRange = 0x41;
    smoke.yawBase = -0x28;
    smoke.yawRange = 0x50;
    smoke.spawn = 1;
    smoke.alternate = 0;
    smoke.first = 0x32;
    smoke.last = 0x19;
    smoke.direction.x = 0.0f;
    smoke.direction.y = 0.0f;
    smoke.direction.z = 0.0f;
    smoke.sizeBase = 0.467f;
    smoke.sizeRange = 0.514f;
    smoke.spinBase = -1.0f;
    smoke.spinRange = -2.6000001f;
    smoke.rollBase = -5.0f;
    smoke.rollRange = 10.0f;
    explosion_emit_debris(&smoke.count, 0, eventKey, 1);
    count = (random_u32() & 1) + 1;
    while (count--) {
        size = random_fraction() * 73.0f + 31.0f;
        arc_run_vertical_callback(gPipeOrigins[pipeIndex].position.x, gPipeOrigins[pipeIndex].position.y,
                                  gPipeOrigins[pipeIndex].position.z,
                      size, gPipeOrigins[pipeIndex].angle + 0x40, 0, 0xFF,
                      random_u32() % 3U + 4, 9, 0, 0.009615385f, 0, eventKey);
    }
    burst.countBase = 0x1E;
    burst.countRange = 0xF;
    burst.position = gPipeOrigins[pipeIndex].position;
    burst.yawBase = gPipeOrigins[pipeIndex].angle - 0x40;
    burst.yawRange = 0x80;
    burst.pitchBase = -0x2D;
    burst.pitchRange = 0x5A;
    burst.firstColor.red = 0xFF;
    burst.firstColor.green = 0xFF;
    burst.firstColor.blue = 0xFF;
    burst.firstColor.alpha = 0xFF;
    burst.secondColor.red = 0xFF;
    burst.secondColor.green = 0xFF;
    burst.secondColor.blue = 0xFF;
    burst.secondColor.alpha = 0xFF;
    burst.flags = 9;
    burst.lifeBase = 0x10;
    burst.lifeRange = 0x16;
    burst.modes = 0x1601;
    burst.alphaBase = 0x7F;
    burst.alphaRange = 0x7F;
    burst.fadeStart = 0xA;
    burst.fadeRate = 0x19;
    burst.kind = 0;
    burst.startSpeedBase = 6.0f;
    burst.startSpeedRange = 2.55f;
    burst.endSpeedBase = 2.7f;
    burst.endSpeedRange = 3.4199998f;
    burst.widthBase = 4.14f;
    burst.widthRange = 4.8599997f;
    line_effect_emit(&burst, eventKey);
    {
        PipeExplodeDebris debris;

        debris.position = gPipeOrigins[pipeIndex].position;
        debris.countBase = 0xF;
        debris.countRange = 8;
        debris.yawBase = gPipeOrigins[pipeIndex].angle - 0x19;
        debris.yawRange = 0x32;
        debris.pitchBase = -0x32;
        debris.pitchRange = 0x3C;
        debris.capacityBase = 3;
        debris.capacityRange = 2;
        debris.lifeBase = 0x3C;
        debris.lifeRange = 0x14;
        debris.texture = 6;
        debris.motionFlags = 8;
        debris.callbacks[0] = 1;
        debris.callbacks[1] = 7;
        debris.callbacks[2] = 0;
        debris.callbacks[3] = 0;
        debris.callbacks[4] = 0;
        debris.callbacks[5] = 0;
        debris.intensity = 0xFF;
        debris.alpha = 0xA0;
        debris.speedBase = 20.0f;
        debris.speedRange = 40.0f;
        debris.widthBase = 10.0f;
        debris.widthRange = 30.0f;
        debris.gravityBase = 1.5f;
        debris.gravityRange = 1.0f;
        motion_trail_emit(&debris, eventKey);
        debris.countBase = 0xA;
        debris.countRange = 6;
        debris.lifeBase = 0x64;
        debris.lifeRange = 0;
        debris.motionFlags = 9;
        debris.callbacks[3] = 5;
        motion_trail_emit(&debris, eventKey);
    }
    {
        f32 sinYaw;
        f32 cosYaw;
        Vec3f position;
        PipeStreamParams stream;
        PipeExplodeMessage message;

        cosYaw = effect_cos_byte(gPipeOrigins[pipeIndex].angle);
        sinYaw = effect_cos_byte(gPipeOrigins[pipeIndex].angle - 0x40);
        position.x = gPipeOrigins[pipeIndex].position.x - 150.0f * sinYaw;
        position.y = gPipeOrigins[pipeIndex].position.y;
        position.z = gPipeOrigins[pipeIndex].position.z - 150.0f * cosYaw;
        stream.intensity = 0x80;
        stream.direction.x = 10.0f * sinYaw;
        stream.direction.y = 3.0f;
        stream.direction.z = 10.0f * cosYaw;
        stream.gravity = -3.71f;
        stream.alpha = 0xFF;
        stream.textureStepBase = 2;
        stream.textureStepRange = 5;
        stream.phaseRange = 4;
        stream.childPreset = 0;
        stream.pointLife = 0x1E;
        stream.flags = 6;
        stream.tailFadeCount = 5;
        stream.tailFadeStep = 0x33;
        stream.headFadeCount = 3;
        stream.headFadeStep = 0x55;
        stream.pointRate = 0.4f;
        stream.halfWidth = 47.0f;
        stream.widthRate = 1.84f;
        stream.scaleBase = 3.3f;
        stream.scaleRange = 0.7f;
        stream.childRate = 0.3f;
        {
            const s32 firstIds[3] = { 0, 2, 4 };
            const s32 secondIds[3] = { 1, 3, 5 };

            message.id = firstIds[pipeIndex];
            // RULE-EXCEPTION: value-neutral cast, (s32) on both message addresses keeps the reference frame (0x150B2740 addiu sp,sp,-0x1F8); &message alone gives frame 0x1F0 and scores 1473
            timed_effect_send_event((void *)(s32)&message, 0x17);
            message.id = secondIds[pipeIndex];
            timed_effect_send_event((void *)(s32)&message, 0x17);
        }
        pipe_stream_create(&stream, &position, 0x14);
        sound_play(0xE7, 0x7FFF, 0, 2, 0, gPipeOrigins[pipeIndex].position.x, gPipeOrigins[pipeIndex].position.y,
                      gPipeOrigins[pipeIndex].position.z, 0x3E8, 0xBB8);
        sound_play(0x22, 0x7FFF, 0, 0, 0, gPipeOrigins[pipeIndex].position.x, gPipeOrigins[pipeIndex].position.y,
                      gPipeOrigins[pipeIndex].position.z, 0x3E8, 0xBB8);
    }
}
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
f32 random_fraction(void);

s32 arc_point_pipe_fragment(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 angle, s32 heading,
                   f32 radius, s32 userParam, f32 spread, s32 userData, u8 eventKey) {
    f32 angleSine;
    f32 angleCosine;
    f32 pitchCosine;
    f32 yawSine;
    f32 yawCosine;
    f32 pitchSine;
    f32 size;
    f32 magnitude;
    ModelEffectParams packet;

    angleSine = effect_cos_byte(angle - 0x40);
    angleCosine = effect_cos_byte(angle);
    packet.flags = 0x9E8;
    packet.rotation.x = 0.0f;
    packet.rotation.y = 0.0f;
    packet.rotation.z = 0.0f;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    packet.bounce = 0.2f;
    magnitude = random_fraction() * 31.0f + 18.0f;
    yawSine = effect_cos_byte((s16)(heading - 0x40 + (s16)(60.0f * angleCosine * radius * spread)) - 0x40);
    yawCosine = effect_cos_byte((s16)(heading - 0x40 + (s16)(60.0f * angleCosine * radius * spread)));
    pitchSine = effect_cos_byte((s16)((s16)(48.0f * angleSine) - 0x14) - 0x40);
    pitchCosine = effect_cos_byte((s16)((s16)(48.0f * angleSine) - 0x14));
    packet.velocity.x = magnitude * pitchCosine * yawSine;
    packet.velocity.y = -magnitude * pitchSine;
    packet.velocity.z = magnitude * pitchCosine * yawCosine;
    packet.rotationSpeed.x = random_fraction() * 80.0f + -40.0f;
    packet.rotationSpeed.y = 0.0f;
    packet.rotationSpeed.z = random_fraction() * 80.0f + -40.0f;
    packet.timer = 100;
    packet.gravity = random_fraction() * -1.7520001f + -0.837f;
    packet.groundOffset = 1.0f;
    size = random_fraction() * 72.5f + 29.800001f;
    packet.modelIndex = 0x1C;
    packet.callbackSet = 0;
    packet.xzScale = size;
    packet.visibility = 0;
    packet.alpha = 0xFF;
    packet.updateCallback = 1;
    packet.updateCallback2 = 0;
    packet.groundCallback = 0;
    packet.secondListCallback = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.impactCallback = 0;
    packet.matrixCallback = 0;
    packet.lightMode = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.yScale = size;
    model_effect_create(&packet, 3, 0xFF, 0, eventKey, 0);
    return 1;
}
void *memcpy(void *, const void *, u32);

s32 arc_point_tuned_pipe_fragment(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 angle, s32 heading,
                   f32 radius, s32 userParam, f32 spread, s32 userData, u8 eventKey) {
    f32 angleSine;
    f32 angleCosine;
    f32 pitchCosine;
    f32 yawSine;
    f32 yawCosine;
    f32 pitchSine;
    f32 size;
    f32 magnitude;
    s16 life;
    f32 gravityBase;
    f32 gravityRange;
    f32 speedBase;
    f32 speedRange;
    f32 scaleBase;
    f32 scaleRange;
    f32 angleXZ;
    f32 angleYZ;
    ModelEffectParams packet;
    ModelEffect *result;
    f32 bounceThreshold;

    angleSine = effect_cos_byte(angle - 0x40);
    angleCosine = effect_cos_byte(angle);
    life = tuning_value_get(6, "life", 1, 0x1F4, 0x12C,
                             "../Effects/PipeExplode/pipeexplode.c", 0x742);
    gravityBase = tuning_value_get(7, "min grav", -0x1388, 0, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x750) * 0.001f;
    gravityRange = tuning_value_get(8, "grav range", -0x1388, 0, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x752) * 0.001f;
    speedBase = tuning_value_get(9, "min speed", 0, 0x1F4, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x75A);
    speedRange = tuning_value_get(0xA, "speeed range", 0, 0x1F4, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x75C);
    scaleBase = tuning_value_get(0xB, "min scale", 0, 0x1388, 0x3E8,
                             "../Effects/PipeExplode/pipeexplode.c", 0x761) * 0.1f;
    scaleRange = tuning_value_get(0xC, "scale  range", 0, 0x1388, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x763) * 0.1f;
    angleXZ = tuning_value_get(0xD, "xz angle", -0xFF, 0xFF, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x769);
    angleYZ = tuning_value_get(0xE, "yz angle", -0xFF, 0xFF, 0,
                             "../Effects/PipeExplode/pipeexplode.c", 0x76F);
    packet.flags = 0x29E9;
    packet.scale.x = 1.0f;
    packet.scale.y = 1.0f;
    packet.scale.z = 1.0f;
    packet.rotation.x = 0.0f;
    packet.rotation.y = 0.0f;
    packet.rotation.z = 0.0f;
    bounceThreshold = -18.0f;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    packet.bounce = 0.2f;
    magnitude = random_fraction() * speedRange + speedBase;
    yawSine = effect_cos_byte((s16)(heading - 0x40 + (s16)(angleXZ * angleCosine * radius * spread)) - 0x40);
    yawCosine = effect_cos_byte((s16)(heading - 0x40 + (s16)(angleXZ * angleCosine * radius * spread)));
    pitchSine = effect_cos_byte((s16)((s16)(angleYZ * angleSine) - 0x14) - 0x40);
    pitchCosine = effect_cos_byte((s16)((s16)(angleYZ * angleSine) - 0x14));
    packet.velocity.x = magnitude * pitchCosine * yawSine;
    packet.velocity.y = -magnitude * pitchSine;
    packet.velocity.z = magnitude * pitchCosine * yawCosine;
    packet.rotationSpeed.x = random_fraction() * 4.0f + -2.0f;
    packet.rotationSpeed.y = 0.0f;
    packet.rotationSpeed.z = random_fraction() * 4.0f + -2.0f;
    packet.timer = life + 0x20;
    packet.gravity = random_fraction() * gravityRange + gravityBase;
    size = random_fraction() * scaleRange + scaleBase;
    packet.xzScale = size;
    packet.groundOffset = size * 0.1f;
    packet.modelIndex = 0x1C;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.alpha = 0xFF;
    packet.updateCallback = 1;
    packet.updateCallback2 = 0;
    packet.groundCallback = 5;
    packet.secondListCallback = 0;
    packet.wallCallback = 0;
    packet.expiredCallback = 0;
    packet.impactCallback = 0;
    packet.matrixCallback = 0;
    packet.lightMode = 2;
    packet.actor = 0;
    packet.actorKey = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    packet.yScale = size;
    result = model_effect_create(&packet, 3, 0xFF, 4, eventKey, 0);
    if (result != NULL) {
        memcpy((u8 *)(result + 1), &bounceThreshold, 4);
    }
    return 1;
}
s32 pipe_fragment_hit_ground(ModelEffect *fragment, s32 arg1, s32 arg2, s32 arg3, f32 groundY) {
    f32 scale;

    fragment->position.y = fragment->groundOffset + groundY;
    if (*(f32 *)(fragment + 1) < fragment->velocity.y) {
        fragment->flags &= ~7;
        fragment->flags &= ~8;
        fragment->flags &= ~0x40;
        fragment->flags &= ~0x20;
        fragment->velocity.x = 0.0f;
        fragment->velocity.y = 0.0f;
        fragment->velocity.z = 0.0f;
        if (fragment->timer > 0x20) {
            fragment->timer = 0x20;
        }
    } else {
        scale = fragment->bounce;
        fragment->velocity.x *= scale;
        fragment->velocity.y = -fragment->velocity.y * scale;
        fragment->velocity.z *= scale;
        fragment->rotationSpeed.x *= scale;
        fragment->rotationSpeed.y *= scale;
        fragment->rotationSpeed.z *= scale;
    }
    return 1;
}
s32 pipe_trail_fade(TrailEffect *trail) {
    s32 alphaLimit;
    TrailMotion *motion = trail->data;

    alphaLimit = trail->timer << 4;
    if (alphaLimit >= 0x100) {
        alphaLimit = 0xFF;
    }
    if (alphaLimit < motion->alpha) {
        motion->alpha = alphaLimit;
    }
    return 1;
}
typedef struct { s16 texture[3]; } PipeImpactTextures;

extern PipeImpactTextures gPipeImpactQuadTextures;

s32 pipe_trail_hit_ground(TrailEffect *source, s32 arg1, s32 arg2, s32 arg3,
                   f32 groundY, s32 triangle) {
    TrailMotion *parent;
    TrailMotionPoint *points;
    QuadEffectParams particle;
    f32 size;
    PipeImpactTextures kinds;

    parent = source->data;
    points = source->points;
    kinds = gPipeImpactQuadTextures;
    parent->update = 4;
    size = random_fraction() * 50.0f + 50.0f;
    particle.texture = kinds.texture[random_u32() % 3U];
    particle.frame = 0;
    particle.frameSpeed = 0;
    particle.flags = 0x11;
    particle.timer = 0x96;
    particle.alpha = parent->alpha;
    particle.intensity = parent->intensity;
    particle.red = 0;
    particle.green = 0;
    particle.blue = 0;
    particle.colorAlpha = 0xFF;
    particle.unk_18 = 0x30002;
    /* The disabled option flags leave these copied bytes unused. */
    quad_effect_create_on_triangle(&particle, 1, 0, triangle, points[source->tail].position.x, groundY,
                  points[source->tail].position.z, size, size, random_u32() & 0xFF,
                  (random_u32() & 1) + (random_u32() & 1), 0, source->eventKey, source->link.group);
    {
        TrailEffectParams trail;
        TrailMotionParams motion;
        TrailRenderParams render;

        render.renderFlags = 0;
        render.geometrySet = 1;
        render.geometryClear = 0x160600;
        render.renderMode = 3;
        render.combineMode = 0x10;
        render.renderFlags2 = 0x80;
        render.renderFlags3 = 0x20;
        render.primMode = 0;
        render.envMode = 9;
        trail.callbackSet = 1;
        trail.flags = 1;
        motion.texture = parent->texture;
        motion.intensity = parent->intensity;
        motion.flags = 8;
        motion.alpha = parent->alpha;
        trail.position.x = points[source->tail].position.x;
        trail.position.y = groundY;
        trail.position.z = points[source->tail].position.z;
        trail.capacity = source->capacity;
        trail.timer = 0x3C;
        motion.width = parent->width * 0.75f;
        motion.gravity = parent->gravity;
        motion.velocity.x = parent->velocityX;
        motion.velocity.y = random_fraction() * 15.0f + 15.0f;
        motion.velocity.z = parent->velocityZ;
        trail_effect_create_with_motion(&trail, &motion, 0, 1, 7, 0, 0, 0, 0, 0, 0, &render, 0,
                      source->eventKey, source->link.group);
    }
    return 1;
}

/*
 * This unit's .data section, 0x80088700-0x80088706 plus end-of-object padding
 * to 0x80088710: the three particle kinds pipe_trail_hit_ground copies whole.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
PipeImpactTextures gPipeImpactQuadTextures = { { 15, 16, 17 } };
