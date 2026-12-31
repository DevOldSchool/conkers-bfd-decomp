#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/twin_jets_zone_lights_and_million_display.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

/*
 * The unit's const tables, 0x800A1CC0-0x800A1D20, in ROM order. The initializer of the const local in
 * cutscene_create_million_display follows them at 0x800A1D20. The float literals occupy 0x800A1D60-0x800A1DC4.
 * The four points read by cutscene_fire_joint_14 in screen_fade_and_joint_fire come between them, so the unit has two .rodata
 * pieces. The points are in data/game_data_800A1D30.c. Their original unit is unknown.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */

/* Offset of the light that twin_jets_create_timed attaches. */
const Vec3f gTimedTwinJetLightOffset = { 0.0f, -8.0f, -85.0f };

/* Joint-space ends of the two lines that twin_jets_update_timed transforms. */
const Vec3f gTimedTwinJetStart0 = { 24.0f, -8.0f, -85.0f };
const Vec3f gTimedTwinJetStart1 = { -24.0f, -8.0f, -85.0f };
const Vec3f gTimedTwinJetEnd0 = { 30.0f, -70.0f, -85.0f };
const Vec3f gTimedTwinJetEnd1 = { -30.0f, -70.0f, -85.0f };

/* Joint-space spray positions; actor_create_joint_5_splash takes the row its caller names, and actor_animation_events names 0, 1 and 2. */
const Vec3f gJoint5SplashOffsets[3] = {
    { -31.0f, -6.0f, 24.0f },
    { 31.0f, -6.0f, 24.0f },
    { 1.0f, -51.0f, 53.0f },
};

typedef struct MillionModelPosition {
    u8 unk_0[0x54];
    f32 positionX;
    f32 positionY;
    f32 positionZ;
} MillionModelPosition;

void *memcpy(void *, const void *, u32);
void *rumble_effect_create(RumbleEffectParams *, s32, u8, s32);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
s32 flare_beam_effect_create(void *, u32, BeamEffectParams *, u8, u8, u8, u8, s8, u8, s32);

typedef struct TimedTwinJetGlowShape {
    f32 nearWidth;
    f32 nearHeight;
    f32 farWidth;
    f32 farHeight;
    f32 nearOffset;
    f32 farOffset;
    f32 nearTint;
    f32 farTint;
    f32 falloff;
    s32 x0;
    s32 x1;
    s32 x2;
    s32 x3;
    s32 y0;
    s32 y1;
    s32 y2;
    s32 y3;
    s32 node;
    f32 size;
    s16 value0;
    s16 value1;
    s16 value2;
    s16 value3;
    u8 alpha0;
    u8 alpha1;
    u8 alpha2;
    u8 alpha3;
    u8 callbackSet;
    s8 visibleCallback;
    u8 unk_5A[2];
} TimedTwinJetGlowShape;

void twin_jets_create_timed(Actor *owner, u8 eventKey, s32 group) {
    TimedEffect *object;
    TwinJetState burst;
    TwinJetState *data;

    burst.owner = owner;
    burst.id = owner->unique_id;
    burst.sparks[0] = 0;
    burst.sparks[1] = 0;
    burst.glows[0] = 0;
    burst.glows[1] = 0;
    object = timer_callback_object_create(0x46, -1, 0x4D, -1, 1, 0x33, 0x18, eventKey, group);
    if (object != NULL) {
        data = (TwinJetState *)(object + 1);
        memcpy(data, &burst, sizeof(burst));
        {
            JetSparkState spark;
            BeamEffectParams sparkEffect;

            spark.flags = 0;
            spark.ownerScale = (owner->xz_scale + owner->y_scale) * 0.5f;
            spark.owner = owner;
            spark.id = owner->unique_id;
            spark.widthBase = 15.045272f;
            spark.widthRange = 5.8676558f;
            spark.targetWidth = 12.111444f;
            spark.heightBase = 0.396174f;
            spark.widthTimer = 0.0f;
            spark.heightTimer = 0.0f;
            spark.alphaTimer = 0.0f;
            sparkEffect.width = 0.0f;
            sparkEffect.height = 0.0f;
            spark.alpha = 0.0f;
            spark.targetWidthScale = 1.0f;
            spark.widthScale = 1.0f;
            spark.targetLengthScale = 1.0f;
            spark.lengthScale = 1.0f;
            spark.object = object;
            sparkEffect.texture = 0x5F;
            sparkEffect.callbackSet = 8;
            sparkEffect.modes = 0x2203;
            sparkEffect.timer = 0x12C;
            sparkEffect.frame = 0;
            sparkEffect.frameSpeed = 0;
            sparkEffect.red = 0xFF;
            sparkEffect.green = 0xFF;
            sparkEffect.blue = 0xFF;
            sparkEffect.colorAlpha = 0xFF;
            spark.shortHeightRange = 0.1042563f;
            spark.longHeightRange = 0.5197371f;
            spark.targetHeight = 0.34404588f;
            spark.alphaBase = 160.0f;
            spark.alphaRange = 95.0f;
            spark.targetAlpha = 207.5f;
            sparkEffect.position = gVectorZero;
            sparkEffect.unk_28 = gVectorZero;
            sparkEffect.unk_34.x = 1.0f;
            sparkEffect.unk_34.y = 1.0f;
            sparkEffect.unk_34.z = 1.0f;
            sparkEffect.flags = 0x40EC0000;
            sparkEffect.alpha = 0;
            sparkEffect.intensity = 0xFF;
            sparkEffect.unk_46 = 0;
            sparkEffect.unk_47 = 7;
            sparkEffect.visibility = 0;
            for (spark.index = 0; spark.index < 2; spark.index++) {
                data->sparks[spark.index] = beam_effect_create_with_colors(&sparkEffect, gBeamDefaultColors, 0, 0x25, 0, 0x1D,
                    ((random_u32() & 1) ? 2 : 0) + 1, 0, 0, 0x5C, eventKey, group);
                if (data->sparks[spark.index] != 0) {
                    memcpy(data->sparks[spark.index] + 1, &spark, sizeof(spark));
                }
            }
        }
        {
            TimedTwinJetGlowShape shape;
            BeamEffectParams glowEffect;
            TwinJetGlowState glow;

            glow.textureTimer = 0;
            glow.targetSize = 1.0f;
            glow.owner = owner;
            glow.object = object;
            glow.id = owner->unique_id;
            shape.nearWidth = 50.3f;
            shape.nearHeight = 50.3f;
            shape.farWidth = 30.9f;
            shape.farHeight = 30.9f;
            shape.nearOffset = 0.1f;
            shape.farOffset = 0.1f;
            shape.farTint = 0.7f;
            shape.falloff = 0.000001f;
            shape.x0 = -1;
            shape.y0 = -1;
            shape.x1 = -1;
            shape.y1 = -1;
            shape.x2 = -1;
            shape.y2 = -1;
            shape.x3 = -1;
            shape.y3 = -1;
            shape.nearTint = 1.0f;
            shape.node = 0;
            shape.size = 1.0f;
            shape.value0 = 0;
            shape.value1 = 0;
            shape.value2 = 0;
            shape.value3 = 0;
            shape.alpha0 = 0;
            shape.alpha1 = 0;
            shape.alpha2 = 0;
            shape.alpha3 = 0;
            shape.callbackSet = 0xF;
            shape.visibleCallback = -1;
            glowEffect.texture = 0x60;
            glowEffect.callbackSet = 3;
            glowEffect.modes = 0x2203;
            glowEffect.timer = 0x12C;
            glowEffect.frame = 0;
            glowEffect.frameSpeed = 0;
            glowEffect.red = 0xFF;
            glowEffect.green = 0xFF;
            glowEffect.blue = 0xFF;
            glowEffect.colorAlpha = 0xFF;
            glowEffect.width = 100.0f;
            glowEffect.height = 100.0f;
            glowEffect.position = gVectorZero;
            glowEffect.unk_28 = gVectorZero;
            glowEffect.unk_34.x = 1.0f;
            glowEffect.unk_34.y = 1.0f;
            glowEffect.unk_34.z = 1.0f;
            glowEffect.flags = 0xCD2002;
            glowEffect.alpha = 0xFF;
            glowEffect.intensity = 0xFF;
            glowEffect.unk_46 = 0;
            glowEffect.unk_47 = 7;
            glowEffect.visibility = 0;
            glowEffect.viewMask = 0xFF;
            for (glow.index = 0; glow.index < 2; glow.index++) {
                data->glows[glow.index] = (void *)flare_beam_effect_create(&shape, 0x78, &glowEffect, 0, 0x2A, 0, 0,
                                           -1, eventKey, group);
                if (data->glows[glow.index] != 0) {
                    memcpy(data->glows[glow.index] + 1, &glow, sizeof(glow));
                }
            }
        }
    }
    {
        RumbleEffectParams event;

        event.flags = 1;
        event.timer = 0x46;
        event.viewMask = 1;
        event.strength = 8;
        event.updateCallback = -1;
        rumble_effect_create(&event, 0, eventKey, group);
    }
    light_effect_create_at_joint(owner, 1, &gTimedTwinJetLightOffset, 3, 0x46, 0x28, 0xFF, 0xFF, 0xFF, 0xFF, 0, -1,
                                 0, 0, eventKey, group);
}
void matrix_transform_offsets(const f32 **, f32 **, s32, s32);

void twin_jets_update_timed(TimedEffect *effect) {
    Actor *owner;
    TwinJetState *group;
    Vec3f starts[2];
    Vec3f ends[2];
    u8 k;

    owner = ((TwinJetState *)(effect + 1))->owner;
    group = (TwinJetState *)(effect + 1);
    if (!owner->interaction_state || owner->unique_id != group->id) {
        effect->timer = -1;
        return;
    }
    if (owner->jointMatrices) {
        const f32 *inputs[4];
        f32 *outputs[4];
        u8 i;

        inputs[0] = &gTimedTwinJetStart0.x;
        inputs[1] = &gTimedTwinJetStart1.x;
        inputs[2] = &gTimedTwinJetEnd0.x;
        inputs[3] = &gTimedTwinJetEnd1.x;
        outputs[0] = &starts[0].x;
        outputs[1] = &starts[1].x;
        outputs[2] = &ends[0].x;
        outputs[3] = &ends[1].x;
        matrix_transform_offsets(inputs, outputs, (s32)&owner->jointMatrices[1], 4);
        for (i = 0; i < 2; i++) {
            if (group->sparks[i] != NULL) {
                BeamEffect *sparkBeam = group->sparks[i];

                ((JetSparkState *)(sparkBeam + 1))->flags |= 1;
                sparkBeam->position = starts[i];
                sparkBeam->unk_40 = ends[i];
            }
            if (group->glows[i] != NULL) {
                FlareBeamEffect *glowBeam = group->glows[i];

                glowBeam->beam.flags |= 2;
                glowBeam->beam.flags &= ~4;
                glowBeam->beam.position = starts[i];
                glowBeam->beam.unk_40 = ends[i];
            }
        }
    } else {
        u8 j;

        for (j = 0; j < 2; j++) {
            FlareBeamEffect *glowBeam;

            if (group->sparks[j] != NULL) {
                JetSparkState *spark = (JetSparkState *)(group->sparks[j] + 1);

                spark->flags &= ~1;
            }
            glowBeam = group->glows[j];
            if (glowBeam != NULL) {
                glowBeam->beam.flags &= ~2;
            }
        }
    }
    for (k = 0; k < 2; k++) {
        if (group->sparks[k] != NULL) {
            JetSparkState *spark = (JetSparkState *)(group->sparks[k] + 1);

            if (effect->timer < 10) {
                spark->targetWidthScale = 0.0f;
                spark->targetLengthScale = 0.0f;
            } else {
                spark->targetWidthScale = 6.0f;
                spark->targetLengthScale = 15.0f;
            }
        }
        if (group->glows[k] != NULL) {
            TwinJetGlowState *glow = (TwinJetGlowState *)(group->glows[k] + 1);

            if (effect->timer < 10) {
                glow->targetSize = 0.0f;
            } else {
                glow->targetSize = 1.3060001f;
            }
        }
    }
}
void light_set_ambient(s32, s32, s32, u8);

void ambient_switched_light_event(TimedEffect *timer, s32 event, u8 code) {
    if (code == 0x4C) {
        timer->tickCallback = -1;
        light_set_ambient(0, 0, 0, 0xFF);
        return;
    }
    if (code == 0x4D) {
        timer->tickCallback = 0x1E;
        return;
    }
    if (code == 0x4E) {
        timer->tickCallback = -1;
        return;
    }
    if (code == 0x4F) {
        timer->tickCallback = -1;
        light_set_ambient(0xFF, 0xFF, 0xFF, 0xFF);
    }
}
typedef struct {
    s16 angles[4];
    Vec3f position;
    s16 countBase, countRange;
    f32 directionBase, directionRange;
    s16 lifeBase, lifeRange;
    f32 gravityBase, gravityRange;
    u8 alphaBase, alphaRange;
    u8 unk_2E[2];
    f32 sizeBase, sizeRange;
    u8 unk_38, kind;
    u8 unk_3A[2];
    f32 landingChance;
    u8 wobble;
    u8 unk_41[3];
    f32 bounceChance;
} Joint5DropBurst;
typedef struct {
    f32 elapsed, duration, scale, brightness, decay;
} Joint5FlashFade;
typedef struct {
    u8 unk_0[0xA8];
    Joint5FlashFade fade;
} Joint5FlashSprite;
void matrix_transform_offset(const f32 *, f32 *, s32);
void collision_get_actor_ground(void *, void *);
void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, void *, u8, s32);
void liquid_drop_emit(s16 *, f32 *, s32, u8, s32);
void *memcpy(void *, const void *, u32);
void spark_burst_create(void *, u8, s32);
f32 random_fraction(void);

void actor_create_joint_5_splash(Actor *actor, u8 offsetIndex, u8 eventKey, s32 group) {
    Vec3f position;
    CollisionSurfaceHit hit;

    if (!actor->jointMatrices) {
        return;
    }
    matrix_transform_offset(&gJoint5SplashOffsets[offsetIndex].x, &position.x, (s32)&actor->jointMatrices[5]);
    collision_get_actor_ground(&hit, actor);
    {
        LiquidTrailEmission spray;
        LiquidTrailAngles angles;

        spray.position = position;
        spray.countBase = 9;
        spray.countRange = 6;
        angles.yawBase = 0;
        angles.yawRange = 0xFF;
        angles.pitchBase = -0x28;
        angles.pitchRange = 0x32;
        spray.widthBase = 4.0f;
        spray.capacityBase = 3;
        spray.capacityRange = 1;
        spray.lifeBase = 0x1E;
        spray.lifeRange = 0x32;
        spray.alphaBase = 100;
        spray.alphaRange = 100;
        spray.fadeOutStart = 0x10;
        spray.fadeOutRate = 0xF;
        spray.groundMaterial = 0;
        spray.widthRange = 3.8799999f;
        spray.gravityBase = 0.694f;
        spray.gravityRange = 0.45000002f;
        spray.speedBase = 12.0f;
        spray.speedRange = 13.900001f;
        spray.chance = 1.0f;
        spray.kind = 1;
        liquid_trail_emit(&angles, &spray, &hit, eventKey, group);
    }
    {
        Joint5DropBurst splash;

        splash.position = position;
        splash.angles[0] = 0;
        splash.countBase = 7;
        splash.countRange = 6;
        splash.directionBase = 8.0f;
        splash.directionRange = 10.0f;
        splash.angles[1] = 0xFF;
        splash.angles[2] = -0x3F;
        splash.angles[3] = 0x18;
        splash.lifeBase = 0x23;
        splash.lifeRange = 0xB;
        splash.gravityBase = -1.266f;
        splash.gravityRange = 0.46600002f;
        splash.alphaBase = 100;
        splash.alphaRange = 100;
        splash.sizeBase = 123.0f;
        splash.sizeRange = 104.0f;
        splash.unk_38 = 1;
        splash.kind = 1;
        splash.landingChance = 1.0f;
        splash.wobble = 1;
        splash.bounceChance = 0.3f;
        liquid_drop_emit(splash.angles, &splash.position.x, (s32)&hit, eventKey, group);
    }
    {
        SpriteEffectParams flash;
        Joint5FlashFade fade;
        Joint5FlashSprite *flashSprite;

        fade.elapsed = 0.0f;
        fade.scale = 1369.4299f;
        fade.duration = random_fraction() * 3.0f + 10.0f;
        fade.brightness = random_fraction() * 100.0f + 100.0f;
        fade.decay = fade.brightness / (fade.duration * fade.duration);
        flash.alpha = fade.brightness;
        flash.texture = 0x79;
        flash.modes = 0x4403;
        flash.geometrySet = 0x200005;
        flash.geometryClear = 0;
        flash.frame = 0;
        flash.frameSpeed = 0;
        flash.red2 = 0xDC;
        flash.green2 = 0xDC;
        flash.blue2 = 0xFF;
        flash.colorAlpha = 0xFF;
        flash.red = 0xFF;
        flash.green = 0xFF;
        flash.blue = 0xFF;
        flash.intensity = 0xFF;
        flash.position = position;
        flash.offset = gVectorZero;
        flash.fadeTime = 1;
        flash.fadeRate = 0xFF;
        flash.resizeTime = 1;
        flash.resizeRate = 1.0f;
        flash.flags = 0x4C000 | ((random_u32() & 1) ? 0x40 : 0) | ((random_u32() & 1) ? 0x80 : 0);
        flash.primMode = 6;
        flash.envMode = 6;
        flash.updateCallback = 0x27;
        flash.expiredCallback = -1;
        flash.drawCallback = -1;
        flash.callbackSet = 0;
        flash.visibility = 0;
        flash.viewMask = 0xFF;
        flash.velocity = gVectorZero;
        flash.timer = 0x12C;
        flash.halfWidth = 0.0f;
        flash.halfHeight = 0.0f;
        flash.gravity = 0.0f;
        flashSprite = sprite_effect_create_with_ground(&flash, 1, 0, 0x14, eventKey, group);
        if (flashSprite != NULL) {
            memcpy(&flashSprite->fade, &fade, sizeof(fade));
        }
    }
    spark_burst_create(&position, eventKey, group);
}
/* This unit's .data section, one byte at 0x80088B60 plus alignment to
 * 0x80088B70 (partial: the zero block at 0x80088B70 stays outside).
 * level_effect_setup also clears it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gZoneDriftingModelEmitterStarted = 0;

void zone_drifting_model_emitter_create(u8 eventKey, s32 group) {
    struct { Zone *first; Zone *second; f32 count; } packet;
    TimedEffect *effect;

    if (gZoneDriftingModelEmitterStarted == 0) {
        packet.first = &gZones[35];
        packet.second = &gZones[34];
        packet.count = 0.0f;
        effect = timer_callback_object_create(0x12C, -1, 0x57, -1, 0, 0x46, 0xC, (s32)eventKey, group);
        if (effect != 0) {
            gZoneDriftingModelEmitterStarted = 1;
        }
        if (effect != 0) {
            memcpy(effect + 1, &packet, 0xCU);
        }
    }
}
typedef struct ZoneDriftEmission {
    Zone *first;
    Zone *second;
    f32 count;
} ZoneDriftEmission;

f32 random_fraction(void);
void zone_random_point(Zone *, void *);
void drifting_model_create(Vec3f *, Vec3f *, u8, f32, f32, f32, u8, s32, u8, s32);
typedef struct ZoneDriftEmitter {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    ZoneDriftEmission emission;
} ZoneDriftEmitter;


#define RAND_RANGE(min, range) (random_fraction() * (range) + (min))

void zone_drifting_model_emitter_update(ZoneDriftEmitter *effect) {
    ParticleChoices *choices;
    Vec3f first;
    Vec3f second;
    f32 speed;
    s32 index;
    ZoneDriftEmission *emission;

    emission = &effect->emission;
    emission->count += (0.080000006f + random_fraction() * 0.18f) * gFrameTimeStep;
    if (emission->count > 1.0f) {
        do {
            zone_random_point(emission->first, &first);
            zone_random_point(emission->second, &second);
            choices = &gDriftingModelChoices[1];
            index = (random_u32() % choices->count) & 0xFF;
            speed = RAND_RANGE(30.0f, 25.0f);
            drifting_model_create(&first, &second, choices->kinds[index], speed, 1.0f / speed,
                         choices->scales[index] * RAND_RANGE(1, 1),
                         1, random_u32() % 3U + 750, effect->eventKey, effect->group);
            emission->count -= 1.0f;
        } while (emission->count > 1.0f);
    }
}

void zone_drifting_model_emitter_event(void *effect, s32 payload, u8 eventId) {
    if ((eventId == 0x4E) || (eventId == 0x4F)) {
        effect_destroy(effect);
    }
}

void level_enable_zone_25_lights(void) {
    point_light_set_group_disabled(8, 0);
    point_light_set_group_disabled(0xB, 1);
    timed_effect_send_event(&gZones[25], 0x30);
    timed_effect_send_event(0, 0x4D);
}
void level_disable_zone_25_lights(void) {
    point_light_set_group_disabled(8, 1);
    point_light_set_group_disabled(7, 0);
    timed_effect_send_event(&gZones[25], 0x31);
    timed_effect_send_event(0, 0x4C);
}
void flare_beam_switch_event(BeamEffect *beam, s32 event, u8 code) {

    if (code == 0x53) {
        beam->flags = (beam->flags | 2);
        return;
    }
    if (code == 0x54) {
        beam->flags = (beam->flags & ~2);
    }
}
typedef struct {
    u8 flags, updateCallback, updateCallback2, preCallback, postCallback, unk_5;
    s16 timer;
    s32 modelId, animationSet, state, geometrySet, geometryClear;
    s32 presetIndex, combineWord, modeBits1, modeBits2;
    u8 primColorMode, envColorMode, unk_2E[2];
    u8 colors[8];
    u8 unk_38, unk_39[3];
    s32 actor;
    u8 actorKey, attachmentMode, unk_42[2];
    Vec3f position;
    s32 visibility;
    s16 fadeTime, fadeRate;
} MillionModelParams;

s32 animated_model_effect_create(s32, s32, f32, s32, s32, s32, s32, s32);

void cutscene_create_million_display(s16 duration, u8 eventKey, s32 group) {
    s16 initialDuration[1];

    initialDuration[0] = duration;
    {
        MillionModelParams model;
        u8 *money;

        model.flags = 0x61;
        model.updateCallback = 3;
        model.updateCallback2 = 4;
        model.preCallback = 2;
        model.modelId = 0xA5;
        model.animationSet = 0x17;
        model.geometrySet = 0x200405;
        model.geometryClear = 0x60200;
        model.envColorMode = 8;
        model.presetIndex = 1;
        model.combineWord = 0x38;
        model.modeBits1 = 0x80;
        model.unk_38 = 0;
        model.postCallback = 0;
        model.timer = duration;
        model.state = 0;
        model.primColorMode = 0;
        model.modeBits2 = 0x20;
        model.colors[0] = 0xFF;
        model.colors[1] = 0xFF;
        model.colors[2] = 0xFF;
        model.colors[3] = 0xFF;
        model.colors[4] = 0xFF;
        model.colors[5] = 0xFF;
        model.colors[6] = 0xFF;
        model.colors[7] = 0xFF;
        model.actor = 0;
        model.actorKey = 0;
        model.attachmentMode = 1;
        model.position = gVectorZero;
        model.fadeTime = 10;
        model.fadeRate = 25;
        money = (u8 *)animated_model_effect_create((s32)&model, 0, 1, 0, 0, 2, eventKey, group);
        if (money != 0) {
            memcpy(money + 0x120, initialDuration, 2);
        }
        {
            ScreenEffectParams sprite;
            u8 index;
            const s16 digitTextures[8] = { 0xCE, 0xC5, 0xC4, 0xC4, 0xC4, 0xC4, 0xC4, 0xC4 };
            ScreenEffect *effect;

            sprite.flags = 0x29;
            sprite.fadeTime = 10;
            sprite.fadeRate = 25;
            sprite.env[0] = 0xFF;
            sprite.env[1] = 0xFF;
            sprite.env[2] = 0xFF;
            sprite.env[3] = 0xFF;
            sprite.prim[0] = 0xFF;
            sprite.prim[1] = 0xFF;
            sprite.timer = duration;
            sprite.halfWidth = 16.0f;
            sprite.halfHeight = 16.0f;
            sprite.eventCallback = 0;
            sprite.prim[2] = 0xFF;
            sprite.prim[3] = 0xFF;
            sprite.intensity = 0xFF;
            sprite.renderFlags = 0;
            sprite.geometrySet = 0x200405;
            sprite.geometryClear = 0x60200;
            sprite.primMode = 0;
            sprite.envMode = 7;
            sprite.renderMode = 25;
            sprite.combineMode = 0x22;
            sprite.renderFlags2 = 0x80;
            sprite.renderFlags3 = 0x20;
            sprite.view = 0;
            sprite.scaleS = 1.0f;
            sprite.scaleT = 1.0f;
            sprite.offsetS = 0.0f;
            sprite.offsetT = 0.0f;
            sprite.y = 62.0f;
            for (index = 0; index < 8; index++) {
                sprite.x = -65.0f + index * 24.75f;
                sprite.texture = digitTextures[index];
                effect = screen_effect_create(&sprite, 14, 0, 0, 2, eventKey, group);
                if (effect != 0) {
                    memcpy(effect + 1, initialDuration, 2);
                }
            }
        }
    }
}

s32 animated_model_build_million_matrix(MillionModelPosition *effect) {
    AnimatedModelTransform transform;

    effect->positionZ = 0.0f;
    effect->positionX = -95.0f;
    effect->positionY = -80.0f;
    transform.angles.x = 0.0f;
    transform.angles.y = 0.0f;
    transform.angles.z = 0.0f;
    transform.scale = 0.3f;
    transform.scaleY = 0.3f;
    animated_model_build_matrix((AnimatedModelEffect *)effect, &transform);
    return 1;
}

void *animated_model_load_ortho(s32, s32, s32, s32, s32);
s32 animated_model_bind_texture_pair(s32, s32, s32, s32, s32);

void animated_model_bind_ortho_pair(s32 gdl, s32 effect, s32 viewport, s32 sync, s32 proceed) {
    animated_model_load_ortho(animated_model_bind_texture_pair(gdl, effect, viewport, sync, proceed), effect,
                              viewport, sync, proceed);
}
