#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/scenery/swinging_beam_lamp.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

/* Position and scale of the six effect sites.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gSwingingBeamLampPositions[6] = {
    { 1993.0f, 367.0f, 7294.0f },
    { 1993.0f, 367.0f, 6183.0f },
    { 695.0f, 737.0f, -2.0f },
    { -453.0f, 737.0f, -2.0f },
    { -1860.0f, 737.0f, 1650.0f },
    { -1830.0f, 737.0f, 3017.0f },
};
const f32 gSwingingBeamLampScales[6] = { 1.0f, 1.0f, 2.0f, 2.0f, 2.0f, 2.0f };

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void collision_select_layer(s32);
void *spatial_tree_find_leaf(s32, s32);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
s32 flare_beam_effect_create(void *, u32, BeamEffectParams *, u8, u8, u8, u8, s8, u8, s32);

typedef struct SwingingBeamLampModelPrefix {
    f32 groundOffset, bounce, xzScale, yScale;
    f32 rotation[3], scale[3];
    Vec3f position;
    f32 velocity[3];
    f32 rotationSpeedX, rotationSpeedY, rotationSpeedZ, gravity;
    s32 flags;
    s16 timer, modelIndex;
    u8 callbackSet, unk_59[3];
    void *visibility;
    u8 alphaAndCallbacks[8];
    u8 matrixCallback, drawCallback, lightMode, unk_6B;
    s32 actor;
    u8 actorKey, unk_71;
    s16 fadeTime, fadeRate;
    u8 unk_76[2];
} SwingingBeamLampModelPrefix;

typedef struct SwingingBeamLampLink {
    void *model;
    s32 flare;
    f32 inverseScale;
} SwingingBeamLampLink;

typedef struct SwingingBeamLampFlare {
    f32 nearSize[2];
    f32 farSize[2];
    f32 nearOffset, farOffset, nearTint, farTint, falloff;
    s32 sampleX[4];
    s32 sampleY[4];
    s32 flareNode;
    f32 size;
    s16 packedDepth[4];
    u8 alphaAndSet[5];
    s8 visibleCallback;
    u8 unk_5A[6];
} SwingingBeamLampFlare;

typedef struct {
    f32 angleZ;
    f32 amplitude;
    f32 phase;
    f32 speed;
    f32 targetAmplitude;
    f32 targetSpeed;
    f32 timer;
    f32 amplitudeRate;
    f32 speedRate;
} SwingingBeamLampMotion;

typedef struct SwingingBeamLampModel {
    u8 unk_0[0x170];
    SwingingBeamLampMotion osc;
} SwingingBeamLampModel;

typedef struct SwingingBeamLampLight {
    LightEffect light;
    SwingingBeamLampLink link;
} SwingingBeamLampLight;

void swinging_beam_lamp_create(PointLight *point, u8 site, u8 eventKey, s32 group) {
    SwingingBeamLampModel *result;
    s32 flags;
    SwingingBeamLampModelPrefix model;
    SwingingBeamLampMotion osc;
    LightSettings desc;

    osc.angleZ = 0.0f;
    osc.amplitude = 17.316f;
    osc.targetAmplitude = 17.316f;
    osc.phase = random_fraction() * 6.2831855f;
    osc.speed = 0.088f;
    osc.targetSpeed = 0.088f;
    model.groundOffset = 1.0f;
    model.bounce = 1.0f;
    model.scale[0] = 1.0f;
    model.scale[1] = 1.0f;
    model.scale[2] = 1.0f;
    osc.timer = 0.0f;
    osc.amplitudeRate = 0.0f;
    osc.speedRate = 0.0f;
    model.rotation[0] = 0.0f;
    model.rotation[1] = 0.0f;
    model.rotation[2] = 0.0f;
    model.yScale = gSwingingBeamLampScales[site];
    model.xzScale = model.yScale;
    model.position = gSwingingBeamLampPositions[site];
    model.timer = 0x12C;
    model.modelIndex = 0x22;
    model.velocity[0] = 0.0f;
    model.velocity[1] = 0.0f;
    model.velocity[2] = 0.0f;
    model.rotationSpeedX = 0.0f;
    model.rotationSpeedY = 0.0f;
    model.rotationSpeedZ = 0.0f;
    model.gravity = 0.0f;
    collision_select_layer(0);
    model.visibility = spatial_tree_find_leaf((s32)model.position.x, (s32)model.position.z);
    if (model.visibility) {
        flags = 0x400;
    } else {
        flags = 0;
    }
    model.flags = flags | 0x800 | 0x100;
    model.callbackSet = 0;
    model.alphaAndCallbacks[0] = 0xFF;
    model.alphaAndCallbacks[1] = 9;
    model.alphaAndCallbacks[2] = 0;
    model.alphaAndCallbacks[3] = 0;
    model.alphaAndCallbacks[4] = 0;
    model.alphaAndCallbacks[5] = 0;
    model.alphaAndCallbacks[6] = 0;
    model.alphaAndCallbacks[7] = 0;
    model.matrixCallback = 4;
    model.lightMode = 2;
    model.actor = 0;
    model.actorKey = 0;
    model.fadeTime = 1;
    model.fadeRate = 0xFF;
    result = model_effect_create((ModelEffectParams *)&model, 3, 0xFF, 0x24, eventKey, group);
    if (result != 0) {
        memcpy(&result->osc, &osc, sizeof(osc));
        // RULE-EXCEPTION: block, link is scoped after the osc copy so sw $zero,268($sp) stays after sw $v1,264($sp) (0x151B8FA8); declared in the if body scores 18 (both blocks removed 138)
        {
            SwingingBeamLampLink link;
            SwingingBeamLampLight *object;

            link.model = result;
            link.flare = 0;
            link.inverseScale = 1.0f / gSwingingBeamLampScales[site];
            desc.flags = 0;
            desc.updateCallback = 7;
            desc.timer = 0x12C;
            desc.callbackSet = 0x12;
            object = (SwingingBeamLampLight *)light_effect_create_with_light(&desc, point, 0xC, eventKey, group);
            if (object != 0) {
                memcpy(&object->link, &link, sizeof(link));
                // RULE-EXCEPTION: block, light/beam/target scoped after the link copy (0x151B9010 lw $t4,68($sp)); declared in the if body scores 120
                {
                    SwingingBeamLampFlare light;
                    BeamEffectParams beam;
                    SwingingBeamLampLink *target = &object->link;

                    light.nearSize[1] = gSwingingBeamLampScales[site] * 43.3f;
                    light.farSize[1] = gSwingingBeamLampScales[site] * 30.2f;
                    light.sampleX[0] = -1;
                    light.sampleY[0] = -1;
                    light.sampleX[1] = -1;
                    light.sampleY[1] = -1;
                    light.sampleX[2] = -1;
                    light.sampleY[2] = -1;
                    light.sampleX[3] = -1;
                    light.nearSize[0] = light.nearSize[1];
                    light.farSize[0] = light.farSize[1];
                    light.sampleY[3] = -1;
                    light.visibleCallback = -1;
                    light.flareNode = 0;
                    light.size = 1.0f;
                    light.packedDepth[0] = 0;
                    light.packedDepth[1] = 0;
                    light.packedDepth[2] = 0;
                    light.packedDepth[3] = 0;
                    light.alphaAndSet[0] = 0;
                    light.alphaAndSet[1] = 0;
                    light.alphaAndSet[2] = 0;
                    light.alphaAndSet[3] = 0;
                    light.alphaAndSet[4] = 0;
                    beam.texture = 0x69;
                    beam.callbackSet = 3;
                    beam.modes = 0x3403;
                    beam.timer = 0x12C;
                    beam.frame = 0;
                    beam.frameSpeed = 0;
                    beam.red = 0xFF;
                    beam.green = 0xFF;
                    beam.blue = 0xFF;
                    beam.colorAlpha = 0xFF;
                    beam.width = 100.0f;
                    beam.height = 100.0f;
                    light.nearOffset = 0.2f;
                    light.farOffset = 0.25f;
                    light.nearTint = 0.8f;
                    light.farTint = 0.6f;
                    light.falloff = 0.000001f;
                    beam.position = model.position;
                    beam.unk_28.x = model.position.x;
                    beam.unk_28.y = model.position.y - 500.0f;
                    beam.unk_28.z = model.position.z;
                    beam.unk_34.x = 1.0f;
                    beam.unk_34.y = 1.0f;
                    beam.unk_34.z = 1.0f;
                    beam.flags = 0x01CD2006;
                    beam.alpha = 0xFF;
                    beam.intensity = 0xFF;
                    beam.unk_46 = 0;
                    beam.unk_47 = 6;
                    beam.visibility = model.visibility;
                    beam.viewMask = 0xFF;
                    target->flare = flare_beam_effect_create(&light, 0x60, &beam, 0, 0, 0, 0, -1, eventKey, group);
                }
            }
        }
    }
}

/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 swinging_beam_lamp_swing(ModelEffect *model) {
    SwingingBeamLampMotion *motion;

    motion = (SwingingBeamLampMotion *)(model + 1);
    motion->phase += motion->speed * gFrameTimeStep;
    motion->phase = math_wrap_two_pi(motion->phase);
    motion->angleZ = sinf(motion->phase) * motion->amplitude;
    if (motion->timer > 0.0f) {
        motion->timer -= gFrameTimeStep;
        motion->speed += motion->speedRate * gFrameTimeStep;
        motion->amplitude = motion->amplitude + motion->amplitudeRate * gFrameTimeStep;
    } else {
        motion->speed += (motion->targetSpeed - motion->speed) * 0.0234f;
        motion->amplitude += (motion->targetAmplitude - motion->amplitude) * 0.0234f;
    }
    return 1;
}
