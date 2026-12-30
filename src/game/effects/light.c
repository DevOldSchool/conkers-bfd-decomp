#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/light.c
 * Boundary evidence: docs/evidence/boundaries/effects/effects_light.md
 */

void *memcpy(void *, const void *, u32);
f32 random_fraction();


void effect_send_event_to_type(s32 arg0, s8 *arg1, u8 arg2);

typedef struct LightEntry {
    s32 unk0;
    u8 unk4;
} LightEntry;

/* Payload of update rows 1, 15 and 17, and what follows the LightJoint of light_effect_create_swing_at_joint: the range swings about a middle. */
typedef struct LightSwing {
    f32 middle;
    f32 amplitude;
    f32 angle;              // radians
    f32 speed;
} LightSwing;

typedef struct LightCallData {
    u8 value;
    u8 pad1[3];
    s32 arg2;
} LightCallData;

PointLight *point_light_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

void light_swing_range(LightSwing *, LightEffect *);

LightEffect *light_effect_create(LightSettings *settings, s32 *position, s32 range, s32 red, s32 green,
                  s32 blue, s32 objectMask, s32 disabled, s32 payloadSize, s32 eventKey, s32 group) {
    LightEffect *result;
    PointLight *allocated;

    result = 0;
    allocated = point_light_create(position[0], position[1], position[2], range, red, green,
                              blue, (u8)objectMask, (u8)disabled, 0);
    if (allocated != 0) {
        result = light_effect_create_with_light(settings, allocated,
                               payloadSize, (u8)eventKey, group);
        if (result != 0) {
            result->settings.flags |= 2;
        } else {
            point_light_free(allocated);
        }
    }
    return result;
}
LightEffect *light_effect_create_with_light(LightSettings *settings, PointLight *light, s32 payloadSize,
                                            u8 eventKey, s32 group) {
    LightEffect *temp_v0;
    LightEffect *sp24;

    temp_v0 = effect_create(0x35, group, payloadSize + sizeof(LightEffect), 1, eventKey, 1);
    if (temp_v0 == 0) {
        return 0;
    }
    sp24 = temp_v0;
    memcpy(&temp_v0->settings, settings, sizeof(LightSettings));
    sp24->light = light;
    return sp24;
}
typedef s32 (*LightCallback)(LightEffect *);

void light_effect_update(void *object) {
    LightEffect *light = object;
    u8 ret = 0;

    if ((light->settings.flags & 1) != 0) {
        light->settings.timer -= gFrameTicks;
        if (light->settings.timer < 0) {
            ret = 1;
        }
    }
    if ((ret == 0) && (light->settings.updateCallback != -1) && (gLightEffectUpdateCallbacks[light->settings.updateCallback](light) == 0)) {
        ret = 1;
    }
    if (ret) {
        effect_destroy(light);
    }
}
void spark_play_sound(u16, s16, u8, s32, Vec3f *, s16, s16);

void light_effect_call_event(void *object, EffectEvent *payload, u8 eventId) {
    LightEffect *light = object;
    void (*callback)(LightEffect *, EffectEvent *, u8);
    Vec3f position;

    switch (eventId) {
    case 0x17:
    case 0x18:
    case 0x1C:
    case 0x1F:
    case 0x22:
        if (light->settings.callbackSet != payload->subject.key) {
            return;
        }
        switch (eventId) {
        case 0:
            break;
        case 0x17:
            light->light->disabled = 0;
            break;
        case 0x18:
            light->light->disabled = 1;
            break;
        case 0x1C:
            position.x = (f32)light->light->position[0];
            position.y = (f32)light->light->position[1];
            position.z = (f32)light->light->position[2];
            spark_play_sound(0x3E80, 0, 0, 0, &position, 0x1F4, 0x3E8);
            return;
        case 0x1F:
            light->settings.updateCallback = 0xB;
            light->light->disabled = 0;
            break;
        case 0x22:
            effect_destroy(light);
            return;
        }
        break;
    default:
        callback = gLightEffectEventCallbacks[light->settings.callbackSet];
        if (callback != 0) {
            callback(light, payload, eventId);
        }
        break;
    }
}

s32 light_effect_update_tuned_range(LightEffect *effect) {
    effect->light->range =
        tuning_value_get(0, "scale", 0, 0xFF, 0xFF, "../Effects/Light/light.c", 0x23F);
    return 1;
}

typedef struct SparkSoundIds {
    s32 values[10];
} SparkSoundIds;

/* Light presets, two fixed offsets and the ten IDs used by spark_play_sound.
 * character_fire_create_light in game_1BC650 reads the three 24-entry tables.
 * They stand below light_effect_update_tuned_range because its two strings come first in the ROM.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gPlacedLightOffset[3] = { 0.0f, -415.0f, 0.0f };
const f32 gSparkLightPeakRanges[9] = { 70.0f, 38.0f, 70.0f, 55.0f, 50.0f, 80.0f, 140.0f, 70.0f, 34.0f };
const SparkSoundIds gSparkSoundIds = { { 1099, 1100, 1101, 1102, 1103, 1104, 1105, 1106, 1107, 1108 } };
const f32 gLightPulseBaseColors[3][3] = { { 128.0f, 59.5f, 59.5f }, { 187.0f, 59.5f, 59.5f }, { 128.0f, 17.5f,
    0.0f } };
const f32 gLightPulseAmplitudes[3][3] = { { 128.0f, 128.0f, 128.0f }, { 68.0f, 59.5f, 59.5f }, { 127.0f, 17.5f,
    0.0f } };
const f32 gLightPulseSpeeds[3] = { 0.0f, 0.1273f, 0.1273f };
const f32 gLightFlickerLows[24] = {
    0.0f, 1.0f, 3.0f, 20.0f, 10.0f, 10.0f, 35.0f, 2.0f,
    0.0f, 1.0f, 5.0f, 10.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    0.0f, 30.0f, 30.0f, 10.0f, 3.0f, 0.0f, 0.0f, 0.0f,
};
const f32 gLightFlickerPivots[24] = {
    0.0f, 12.0f, 10.0f, 30.0f, 25.0f, 18.0f, 55.0f, 25.0f,
    14.0f, 8.0f, 30.0f, 70.0f, 10.0f, 15.0f, 80.0f, 18.0f,
    8.0f, 110.0f, 90.0f, 30.0f, 10.0f, 25.0f, 30.0f, 35.0f,
};
const f32 gLightFlickerHighs[24] = {
    0.0f, 20.0f, 18.0f, 65.0f, 48.0f, 30.0f, 100.0f, 62.0f,
    60.0f, 19.0f, 60.0f, 255.0f, 50.0f, 40.0f, 255.0f, 44.0f,
    15.0f, 210.0f, 170.0f, 100.0f, 18.0f, 45.0f, 60.0f, 70.0f,
};
const f32 gLightCycleHighRanges[5] = { 0.0f, 50.0f, 50.0f, 50.0f, 50.0f };
const f32 gLightCycleLowRanges[5] = { 0.0f, 15.0f, 15.0f, 15.0f, 15.0f };
const f32 gLightCycleStartTimes[5] = { 0.0f, 0.0f, 15.5f, 31.0f, 46.5f };
const f32 gLightCycleLowDurations[5] = { 10.0f, 12.0f, 12.0f, 12.0f, 12.0f };
const f32 gLightCycleRampDurations[5] = { 10.0f, 25.0f, 25.0f, 25.0f, 25.0f };
const f32 gLightCycleHighDurations[5] = { 10.0f, 0.0f, 0.0f, 0.0f, 0.0f };
const f32 gLightFlashDecay[3] = { 1.0f, 0.165333f, 0.165333f };
const f32 gLightBurstDelays[3] = { 1.0f, 102.0f, 102.0f };
const f32 gLightBurstDelayRanges[3] = { 0.0f, 105.0f, 105.0f };
const s32 gLightBurstCounts[3] = { 5, 1, 1 };
const s32 gLightBurstCountRanges[3] = { 0, 4, 4 };
const f32 gLightFlashDelays[3] = { 1.0f, 6.0f, 6.0f };
const f32 gLightFlashDelayRanges[3] = { 0.0f, 9.0f, 9.0f };
const f32 gLightFlashBaseRanges[3] = { 255.0f, 155.0f, 255.0f };
const f32 gLightFlashRangeSpans[3] = { 0.0f, 100.0f, 0.0f };
const f32 gLightSwingCenters[14] = {
    127.0f, 25.0f, 40.0f, 80.0f, 85.0f, 90.0f, 60.0f, 87.0f,
    21.0f, 35.0f, 40.0f, 120.0f, 25.0f, 17.5f,
};
const f32 gLightSwingAmplitudes[14] = {
    126.0f, 24.0f, 40.0f, 40.0f, 55.0f, 60.0f, 30.0f, 43.0f,
    20.0f, 35.0f, 30.0f, 50.0f, 15.0f, 12.5f,
};
const f32 gLightSwingSpeeds[14] = {
    0.1021f, 0.1021f, 0.1021f, 0.1021f, 0.1021f, 0.1021f, 0.2021f, 0.1021f,
    0.1021f, 0.39999998f, 0.1021f, 0.1021f, 0.1021f, 0.19999999f,
};
const Vec3f gSwingLightJointOffset = { 0.0f, 35.0f, 73.0f };

s32 light_effect_swing(LightEffect *effect) {
    light_swing_range((LightSwing *)(effect + 1), effect);
    return 1;
}
void light_flicker_range(LightEffect *, LightFlicker *);
s32 light_effect_flicker(LightEffect *effect) {
    light_flicker_range(effect, (LightFlicker *)(effect + 1));
    return 1;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(void *, f32, f32, f32);

s32 light_effect_follow_placed_object(LightEffect *effect) {
    PlacedObject **source;
    PlacedObject *placedObject;
    struct {
        f32 output[3];
        f32 matrix[16];
    } locals;

    source = (PlacedObject **)(effect + 1);
    placedObject = *source;
    matrix_rotate(locals.matrix, placedObject->angleX,
                  placedObject->angleY,
                  placedObject->angleZ);
    locals.matrix[12] = (f32)(*source)->x;
    locals.matrix[13] = (f32)(*source)->y;
    locals.matrix[14] = (f32)(*source)->z;
    matrix_transform_point(locals.matrix, gPlacedLightOffset[0], gPlacedLightOffset[1],
                  gPlacedLightOffset[2], &locals.output[0], &locals.output[1],
                  &locals.output[2]);
    effect->light->position[0] =
        (s16)(s32)locals.output[0];
    effect->light->position[1] =
        (s16)(s32)locals.output[1];
    effect->light->position[2] =
        (s16)(s32)locals.output[2];
    return 1;
}
/* Payload of update row 4: the range climbs to `peak` a few times, then waits. */
typedef struct LightSpark {
    f32 peak;
    f32 value;
    f32 speed;
    f32 delay;
    s16 count;              // flashes left
    u8 sound;               // not 0: each flash is heard
} LightSpark;

void light_spark_start(f32 *, f32 *, f32 *, f32 *, LightEffect *);

s32 light_effect_update_sparks(LightEffect *effect) {
    LightSpark *spark = (LightSpark *)(effect + 1);
    f32 limit;

    if (spark->count != 0) {
        limit = spark->delay;
        if (limit < 0.0f) {
            spark->value += spark->speed * gFrameTimeStep;
            if (spark->peak < spark->value) {
                spark->value = spark->peak;
                spark->count -= 1;
                if (spark->count != 0) {
                    light_spark_start(&spark->value, &spark->peak, &spark->speed, &spark->delay, effect);
                }
            }
        } else {
            spark->delay = limit - gFrameTimeStep;
        }
    } else if (random_fraction() < 0.0050000004f) {
        spark->count = (random_u32() % 5U) + 1;
        light_spark_start(&spark->value, &spark->peak, &spark->speed, &spark->delay, effect);
    }
    effect->light->range = (s8)(u32)spark->value;
    return 1;
}
void light_spark_start(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3,
                   LightEffect *arg4) {
    LightEffect *state;
    f32 position[3];
    f32 rand;

    state = arg4;
    *arg0 = 0.0f;
    rand = random_fraction();
    *arg2 = *arg1 / ((rand * 12.0f) + 8.0f);
    rand = random_fraction();
    *arg3 = (rand * 28.0f) + 1.0f;
    position[0] = (f32) state->light->position[0];
    position[1] = (f32) state->light->position[1];
    position[2] = (f32) state->light->position[2];
    if (((LightSpark *)(state + 1))->sound != 0) {
        spark_play_sound(0x61A8U, 0, 0U, 0, (Vec3f *)position, 0x1F4, 0x5DC);
    }
}
/* Payload of update row 5: the light follows a point of a joint. More may follow it. */
typedef struct LightJoint {
    Actor *actor;
    u8 uniqueId;
    u8 joint;
    u8 unk_06[2];
    Vec3f offset;
    s8 updateCallback;      // row of gLightEffectJointCallbacks, -1 for none
    u8 eventCallback;       // row of gLightEffectJointEventCallbacks with callbackSet 0x10
} LightJoint;

LightEffect *light_effect_create_at_joint(Actor *actor, u8 joint, const void *arg2, u8 flags, s16 timer, s32 range, s32 arg6, s32 arg7, s32 arg8, s32 arg9, s32 argA, s8 argB, s32 argC, u8 argD, u8 argE, s32 argF) {
    LightEffect *v0;
    struct {
        s32 position[3];
        LightJoint payload;
        LightSettings settings;
    } s;

    if (actor == 0) {
        return 0;
    }

    s.settings.flags = flags;
    s.settings.updateCallback = 5;
    s.settings.timer = timer;
    s.settings.callbackSet = 0x10;

    s.payload.actor = actor;
    s.payload.uniqueId = actor->unique_id;
    s.payload.joint = joint;
    s.payload.offset = *(const Vec3f *) arg2;
    s.position[0] = 0;
    s.position[1] = 0;
    s.position[2] = 0;
    s.payload.updateCallback = argB;
    s.payload.eventCallback = argD;
    v0 = light_effect_create(&s.settings, s.position, range, arg6, arg7, arg8, 0xFF, 0, argC + sizeof(s.payload), argE, argF);
    if (v0 != 0) {
        memcpy(v0 + 1, &s.payload, sizeof(s.payload));
    }
    return v0;
}
void matrix_transform_offset(const f32 *, f32 *, s32);

u8 light_effect_follow_joint(LightEffect *effect) {
    u8 result;
    s8 selector;
    LightJoint *slot;
    Actor *entity;

    entity = *(Actor **)(effect + 1);
    result = 1;
    slot = (LightJoint *)(effect + 1);
    if (entity->interaction_state == 0) {
        return 0;
    }
    if (entity->unique_id != slot->uniqueId) {
        return 0;
    }
    if (entity->jointMatrices != NULL && (entity->hiddenViews & 0xF) != 0xF) {
        f32 transformed[3];

        matrix_transform_offset(&slot->offset.x, transformed,
                       (s32)&entity->jointMatrices[slot->joint]);
        effect->light->position[0] = (s16)(s32)transformed[0];
        effect->light->position[1] = (s16)(s32)transformed[1];
        effect->light->position[2] = (s16)(s32)transformed[2];
    } else {
        effect->light->position[0] =
            (s16)(s32)entity->x_position;
        effect->light->position[1] =
            (s16)(s32)entity->y_position;
        effect->light->position[2] =
            (s16)(s32)entity->z_position;
    }
    selector = slot->updateCallback;
    if (selector != -1) {
        result = gLightEffectJointCallbacks[selector](effect);
    }
    return result;
}
/* Payload of update row 6: the light sits where a ray from a joint hits. */
typedef struct LightRay {
    Actor *actor;
    u8 uniqueId;
    u8 joint;
    u8 unk_06[2];
    Vec3i start;            // holds floats, copied as words
    Vec3i end;
    f32 rangeScale;         // times the distance of the hit gives the range
    u8 flags;               // bit 0: on, set by event 0x40 and cleared by 0x41; bit 1: a hit on an actor with model 0x9E sets its unk2E4
    u8 eventCallback;       // row of gLightEffectRayEventCallbacks with callbackSet 0x11
    u8 unk_26[2];
} LightRay;


LightEffect *light_effect_create_ray(Actor *actor, u8 joint, void *arg2, void *arg3, f32 rangeScale,
                  u8 flags, s16 timer, s32 range, s32 arg8, s32 arg9,
                  s32 arg10, u8 arg11, u8 eventCallback, u8 arg13, u8 arg14,
                  s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    LightRay payload;
    s32 position[3];

    if (actor == 0) {
        return 0;
    }
    descriptor.flags = flags;
    descriptor.updateCallback = 6;
    descriptor.timer = timer;
    descriptor.callbackSet = 0x11;
    payload.actor = actor;
    payload.uniqueId = actor->unique_id;
    payload.joint = joint;
    payload.start = *(Vec3i *)arg2;
    payload.end = *(Vec3i *)arg3;
    payload.rangeScale = rangeScale;
    payload.flags = (arg11 ? 1 : 0) | (arg13 ? 2 : 0);
    payload.eventCallback = eventCallback;
    position[0] = 0;
    position[1] = 0;
    position[2] = 0;
    result = light_effect_create(&descriptor, position, range, arg8, arg9,
                           arg10, 0xFF, 0, sizeof(payload), arg14, group);
    if (result != 0) {
        memcpy(result + 1, &payload, sizeof(payload));
    }
    return result;
}
typedef struct LightRayHit {
    Actor *object;
    f32 distance;
    Vec3f position;
    u8 pad14[0x45];
    u8 type;                // 0 none, 1 the level, 2 and 3 an actor
    u8 pad5A[0xA];
} LightRayHit;

void matrix_transform_offsets(f32 **, f32 **, s32, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

s32 light_effect_follow_ray(LightEffect *effect) {
    u8 type;
    Actor *entity;
    LightRay *payload;

    entity = *(Actor **)(effect + 1);
    payload = (LightRay *)(effect + 1);
    if (entity->interaction_state == 0) {
        return 0;
    }
    if (entity->unique_id != payload->uniqueId) {
        return 0;
    }
    if (entity->jointMatrices != NULL && (payload->flags & 1) && (entity->hiddenViews & 0xF) != 0xF) {
        Vec3f second;
        Vec3f first;
        LightRayHit hit;

        {
            f32 *inputs[2];
            f32 *outputs[2];

            inputs[0] = (f32 *)&payload->start;
            inputs[1] = (f32 *)&payload->end;
            outputs[0] = &second.x;
            outputs[1] = &first.x;
            matrix_transform_offsets(inputs, outputs, (s32)&entity->jointMatrices[payload->joint], 2);
        }
        first.x -= second.x;
        first.y -= second.y;
        first.z -= second.z;
        {
            f32 length;
            f32 inverse;

            if (vector_normalize(&first.x, &first.x, &length, &inverse) == 0) {
                effect->light->position[0] = entity->x_position;
                effect->light->position[1] = entity->y_position;
                effect->light->position[2] = entity->z_position;
                effect->light->range = 0;
                effect->light->disabled = 1;
                return 1;
            }
        }
        shot_cast_ray(entity, second.x, second.y, second.z, first.x, first.y, first.z, &hit, 0.0f, 0, 0, 1, -1, 0, 0);
        type = hit.type;
        if (type == 0) {
            effect->light->position[0] = entity->x_position;
            effect->light->position[1] = entity->y_position;
            effect->light->position[2] = entity->z_position;
            effect->light->range = 0;
            effect->light->disabled = 1;
            return 1;
        }
        if ((payload->flags & 2) && type >= 2) {
            Actor *object = hit.object;

            if (object->id == 0x9E) {
                object->unk2E4.w = 1;
            }
        }
        effect->light->position[0] = hit.position.x;
        effect->light->position[1] = hit.position.y;
        effect->light->position[2] = hit.position.z;
        {
            f32 alpha = payload->rangeScale * hit.distance;

            if (alpha > 255.0f) {
                alpha = 255.0f;
            }
            if (alpha < 0.0f) {
                alpha = 0.0f;
            }
            effect->light->range = alpha;
        }
        effect->light->disabled = 0;
    } else {
        effect->light->position[0] = entity->x_position;
        effect->light->position[1] = entity->y_position;
        effect->light->position[2] = entity->z_position;
        effect->light->range = 0;
        effect->light->disabled = 1;
    }
    return 1;
}

s32 light_entry_passes_filter(LightEntry *entry, LightEntry *excluded) {
    if (entry->unk0 == 0) {
        return 0;
    }
    if (entry->unk4 == 0xFF) {
        return 0;
    }
    if (entry == excluded) {
        return 0;
    }
    return 1;
}

LightEffect *light_effect_create_swing_50(PointLight *light, u8 arg1, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    f32 values[4];

    values[0] = 50.0f;
    values[1] = 40.0f;
    values[2] = random_fraction() * 6.2831855f;
    descriptor.flags = 0;
    descriptor.updateCallback = 1;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = 5;
    values[3] = 0.1021f;
    result = light_effect_create_with_light(&descriptor, light, 0x10, arg1, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x10);
    }
    return result;
}
LightEffect *light_effect_create_flicker_20(PointLight *light, u8 arg1, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    f32 values[8];

    values[1] = 1.0f;
    values[3] = 1.0f;
    descriptor.flags = 0;
    descriptor.updateCallback = 2;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = 6;
    values[0] = 20.0f;
    values[2] = 50.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = 0.2489f;
    values[7] = 127.0f;
    result = light_effect_create_with_light(&descriptor, light, 0x20, arg1, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x20);
    }
    return result;
}
LightEffect *light_effect_create_on_placed_object(PointLight *light, u8 arg1, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    void *sp20;

    sp20 = placed_object_find_by_id(0xF9U);
    descriptor.flags = 0;
    descriptor.updateCallback = 3;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = 8;
    result = light_effect_create_with_light(&descriptor, light, 4, arg1, group);
    if (result != 0) {
        memcpy(result + 1, &sp20, 4);
    }
    return result;
}
LightEffect *light_effect_create_swing_127(PointLight *light, u8 arg1, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    f32 values[4];

    descriptor.flags = 0;
    descriptor.updateCallback = 1;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = 5;
    values[0] = 127.0f;
    values[1] = 100.0f;
    values[2] = 0.0f;
    values[3] = 0.08f;
    result = light_effect_create_with_light(&descriptor, light, 0x10, arg1, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x10);
    }
    return result;
}
LightEffect *light_effect_create_swing_28(PointLight *light, u8 arg1, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    f32 values[4];

    values[0] = 28.0f;
    values[1] = 27.0f;
    values[2] = random_fraction() * 6.2831855f;
    descriptor.flags = 0;
    descriptor.updateCallback = 1;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = 5;
    values[3] = 0.0766f;
    result = light_effect_create_with_light(&descriptor, light, 0x10, arg1, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x10);
    }
    return result;
}

LightEffect *light_effect_create_sparks(PointLight *light, u8 sound, u8 preset, u8 callbackSet, u8 eventKey,
                    s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    struct {
        f32 peak;
        f32 range;
        f32 speed;
        f32 delay;
        s16 count;
        u8 sound;
        u8 pad;
    } payload;
    f32 value;

    if ((s32)preset < 0) {
        return 0;
    }
    if ((s32)preset >= 9) {
        return 0;
    }
    value = gSparkLightPeakRanges[preset];
    payload.count = 0;
    descriptor.flags = 0;
    payload.sound = sound;
    descriptor.updateCallback = 4;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = callbackSet;
    payload.range = value;
    payload.speed = 0.0f;
    payload.delay = 0.0f;
    payload.peak = value;
    result = light_effect_create_with_light(&descriptor, light, 0x14, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 0x14);
    }
    return result;
}

void light_effect_send_event(u8 arg0, u8 arg1, s32 arg2) {
    LightCallData data;

    data.value = arg0;
    data.arg2 = arg2;
    effect_send_event_to_type(0x35, (s8 *)&data, arg1);
}

void light_effect_detach_and_free_later(LightEffect *effect) {
    actor_detach_effect(effect, ((LightOwner *)(effect + 1))->actor);
    light_effect_free_later(effect);
}
void light_effect_detach_and_free(LightEffect *effect) {
    actor_detach_effect(effect, ((LightOwner *)(effect + 1))->actor);
    light_effect_free(effect);
}
void light_effect_detach_ray_and_free_later(LightEffect *effect) {
    actor_detach_effect(effect, ((LightOwner *)(effect + 1))->actor);
    light_effect_free_later(effect);
}
void light_effect_detach_ray_and_free(LightEffect *effect) {
    actor_detach_effect(effect, ((LightOwner *)(effect + 1))->actor);
    light_effect_free(effect);
}
void light_effect_free_later(LightEffect *effect) {
    effect_free_later(effect);
}
void light_effect_free(LightEffect *effect) {
    effect_free(effect);
}

void light_effect_call_free_later(LightEffect *effect) {
    LightEffect *lightEffect;

    lightEffect = effect;
    if (lightEffect->settings.flags & 2) {
        point_light_free(lightEffect->light);
    }
    gLightEffectFreeLaterCallbacks[lightEffect->settings.callbackSet](lightEffect);
}

void light_effect_call_free(LightEffect *effect) {
    if (effect->settings.flags & 2) {
        point_light_free(effect->light);
    }
    gLightEffectFreeCallbacks[effect->settings.callbackSet](effect);
}
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

void spark_play_sound(u16 arg0, s16 arg1, u8 arg2, s32 arg3,
                   Vec3f *arg4, s16 arg5, s16 arg6) {
    SparkSoundIds ids;

    ids = gSparkSoundIds;
    sound_play(ids.values[random_u32() % 10U], arg0, arg1, arg2,
                   arg3, (s32)arg4->x,
                   (s32)arg4->y,
                   (s32)arg4->z, arg5, arg6);
}

LightEffect *light_effect_create_on_cutscene_track(s32 arg0, s16 timer, u8 arg2, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    s32 payload;
    s32 position[3];

    payload = arg0;
    descriptor.flags = 3;
    descriptor.updateCallback = 9;
    descriptor.timer = timer;
    descriptor.callbackSet = 0x14;
    position[0] = 0;
    position[1] = 0;
    position[2] = 0;
    result = light_effect_create(&descriptor, position, 0xFF, 0xFF, 0xFF, 0xFF,
                           0xFF, 0, 4, arg2, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 4);
    }
    return result;
}

s32 light_effect_follow_cutscene_track(LightEffect *effect) {
    if (gCutsceneState[0] == 1) {
        GameTrackState *light;
        f32 red;
        f32 green;
        f32 blue;
        f32 range;
        f32 value;

        light = *(s32 *)(effect + 1) + gCutsceneTrackStates[0];
        effect->light->position[0] = light->x;
        effect->light->position[1] = light->y;
        effect->light->position[2] = light->z;
        red = light->unk_24;
        value = (red < 0.0f) ? 0.0f : (red > 255.0f) ? 255.0f : red;
        light->unk_24 = value;
        effect->light->color[0] = value;
        green = light->unk_28;
        value = (green < 0.0f) ? 0.0f : (green > 255.0f) ? 255.0f : green;
        light->unk_28 = value;
        effect->light->color[1] = value;
        blue = light->unk_2C;
        value = (blue < 0.0f) ? 0.0f : (blue > 255.0f) ? 255.0f : blue;
        light->unk_2C = value;
        effect->light->color[2] = value;
        range = light->unk_18;
        value = (range < 0.0f) ? 0.0f : (range > 255.0f) ? 255.0f : range;
        light->unk_18 = value;
        effect->light->range = value;
    }
    return 1;
}
LightEffect *light_effect_create_on_actor(Actor *actor, u8 eventCallback, u8 flags, s16 timer,
                 s32 range, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    LightOwner payload;
    s32 position[3];

    if (actor == 0) {
        return 0;
    }
    descriptor.flags = (u8)flags;
    descriptor.updateCallback = 0xA;
    descriptor.timer = (s16)timer;
    descriptor.callbackSet = 0x15;
    payload.actor = actor;
    payload.uniqueId = actor->unique_id;
    payload.eventCallback = (u8)eventCallback;
    position[0] = (s32)actor->x_position;
    position[1] = (s32)actor->y_position;
    position[2] = (s32)actor->z_position;
    result = light_effect_create(&descriptor, position, range, arg5, arg6, arg7,
                          0xFF, 0, 8, (u8)arg8, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 8);
    }
    return result;
}
s32 light_move_to_actor(LightEffect *, LightOwner *);
void light_effect_follow_actor(LightEffect *effect) {
    light_move_to_actor(effect, (LightOwner *)(effect + 1));
}

void light_effect_actor_event(LightEffect *effect, EffectEvent *payload, u8 eventId) {
    void (*callback)(LightEffect *, EffectEvent *, u8);
    LightOwner *link = (LightOwner *)(effect + 1);

    if (eventId == 0) {
        EffectEvent *event = payload;

        // RULE-EXCEPTION: operand order, 0x15161F70 lw $t7,0x0($v0) loads link->actor before the actor of the event; writing link->actor first swaps t7/t8 and scores 20
        if (event->subject.actor == link->actor || event->unk_04.key == link->uniqueId) {
            effect_destroy(effect);
        }
    } else if (eventId == 0x2D) {
        EffectEvent *event = payload;

        if (link->actor == event->subject.actor) {
            link->actor = event->unk_04.actor;
            link->uniqueId = event->unk_09;
        } else if (link->actor == event->unk_04.actor) {
            link->actor = event->subject.actor;
            link->uniqueId = event->unk_08;
        }
    }
    callback = gLightEffectActorEventCallbacks[((LightOwner *)(effect + 1))->eventCallback];
    if (callback != 0) {
        callback(effect, payload, eventId);
    }
}

LightEffect *light_effect_create_flicker_22(PointLight *light, u8 arg1, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    f32 values[8];

    values[1] = 15.0f;
    values[0] = 22.0f;
    descriptor.flags = 0;
    descriptor.updateCallback = 2;
    descriptor.timer = 0x12C;
    descriptor.callbackSet = 6;
    values[2] = 45.0f;
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = 0.2489f;
    values[7] = 127.0f;
    result = light_effect_create_with_light(&descriptor, light, 0x20, arg1, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x20);
    }
    return result;
}

void ambient_light_create_pulse(s32 arg0) {
    TimedEffect *temp_v0;
    struct {
        f32 values[8];
    } payload;

    payload.values[1] = 15.0f;
    payload.values[2] = 0.0f;
    payload.values[4] = 15.0f;
    payload.values[5] = 0.0f;
    payload.values[6] = 0.0f;
    payload.values[0] = 42.5f;
    payload.values[3] = 37.5f;
    payload.values[7] = 0.0761f;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x1E, -1, 0, 0, 0x20, 0xFF, 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, payload.values, 0x20);
    }
}
f32 sinf(f32);
f32 math_wrap_two_pi(f32);
void light_set_ambient(s32, s32, s32, u8);

typedef struct LightColorPulse {
    f32 red, green, blue, redAmplitude, greenAmplitude, blueAmplitude, angle, speed;
} LightColorPulse;

void ambient_light_update_pulse(TimedEffect *effect) {
    LightColorPulse *pulse = (LightColorPulse *)(effect + 1);
    f32 sine;

    sine = sinf(pulse->angle);
    light_set_ambient((u8)(pulse->red + (sine * pulse->redAmplitude)),
                      (u8)(pulse->green + (sine * pulse->greenAmplitude)),
                  (u8)(pulse->blue + (sine * pulse->blueAmplitude)), 0);
    pulse->angle += pulse->speed * gFrameTimeStep;
    pulse->angle = math_wrap_two_pi(pulse->angle);
}

LightEffect *light_effect_create_color_pulse(PointLight *light, u8 preset, u8 callbackSet, u8 flags, s8 updateCallback,
                    s16 timer, u8 eventKey, s32 group) {
    typedef struct { f32 x; f32 y; f32 z; } Triple;
    struct { Triple baseColor; Triple amplitude; f32 angle; f32 speed; } values;
    LightSettings descriptor;
    LightEffect *result;

    if (preset >= 3) {
        return 0;
    }
    values.baseColor = ((const Triple *)gLightPulseBaseColors)[preset];
    values.amplitude = ((const Triple *)gLightPulseAmplitudes)[preset];
    values.angle = 0.0f;
    values.speed = gLightPulseSpeeds[preset];
    descriptor.flags = flags;
    descriptor.updateCallback = updateCallback;
    descriptor.timer = timer;
    descriptor.callbackSet = callbackSet;
    result = light_effect_create_with_light(&descriptor, light, 0x20, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &values, 0x20);
    }
    return result;
}
f32 sinf(f32);
f32 math_wrap_two_pi(f32);

s32 light_effect_pulse_color(LightEffect *effect) {
    LightColorPulse *pulse = (LightColorPulse *)(effect + 1);
    f32 sine;
    sine = sinf(((LightColorPulse *)(effect + 1))->angle);
    effect->light->color[0] = pulse->red + (sine * pulse->redAmplitude);
    effect->light->color[1] = pulse->green + (sine * pulse->greenAmplitude);
    effect->light->color[2] = pulse->blue + (sine * pulse->blueAmplitude);
    pulse->angle += pulse->speed * gFrameTimeStep;
    pulse->angle = math_wrap_two_pi(pulse->angle);
    return 1;
}

LightEffect *light_effect_create_flicker(PointLight *light, u8 preset, u8 callbackSet, u8 flags, s16 timer,
                    s8 updateCallback, u8 eventKey, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    f32 values[8];

    if (preset >= 0x18) {
        return 0;
    }
    values[0] = gLightFlickerPivots[preset];
    values[1] = gLightFlickerLows[preset];
    values[2] = gLightFlickerHighs[preset];
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = 0.2489f;
    values[7] = 127.0f;
    descriptor.flags = flags;
    descriptor.updateCallback = updateCallback;
    descriptor.timer = timer;
    descriptor.callbackSet = callbackSet;
    result = light_effect_create_with_light(&descriptor, light, 0x20, eventKey,
                           group);
    if (result != 0) {
        memcpy(result + 1, values, 0x20);
    }
    return result;
}

LightEffect *light_effect_create_flicker_at(LightSettings *settings, s32 *position, s32 red, s32 green, s32 blue,
                   u8 objectMask, u8 disabled, s32 extraBytes, u8 preset, u8 eventKey,
                   s32 group) {
    LightEffect *result;
    f32 values[8];

    if ((s32)preset >= 0x18) {
        return 0;
    }
    values[0] = gLightFlickerPivots[preset];
    values[1] = gLightFlickerLows[preset];
    values[2] = gLightFlickerHighs[preset];
    values[3] = 1.0f;
    values[4] = 0.0f;
    values[5] = 10.0f;
    values[6] = 0.2489f;
    values[7] = 127.0f;
    result = light_effect_create(settings, position, 0, red, green, blue,
                            (s32)objectMask, (s32)disabled, extraBytes + 0x20,
                            (s32)eventKey, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x20);
    }
    return result;
}

typedef struct LightCycle {
    f32 values[9];
    s8 phase;
    s8 phaseCallbacks[4];   // rows of gLightEffectCyclePhaseCallbacks called when phase 0 to 3 starts, -1 for none
} LightCycle;

/* zone_light_start_cycle adds the id of a placed object, which light_cycle_turn_on and light_cycle_turn_off look up. */
typedef struct LightObjectSequence {
    LightCycle sequence;
    u8 pad2C[4];
    u8 objectId;
} LightObjectSequence;

LightEffect *light_effect_create_cycle(PointLight *light, u8 preset, u8 callbackSet, u8 flags, s16 timer,
                   s8 updateCallback, s8 lowCallback, s8 riseCallback, s8 highCallback, s8 fallCallback,
                   s32 extraBytes, u8 eventKey, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    LightCycle payload;

    if (preset >= 5) {
        return 0;
    }
    payload.phaseCallbacks[0] = lowCallback;
    payload.phaseCallbacks[1] = riseCallback;
    payload.phaseCallbacks[2] = highCallback;
    payload.phaseCallbacks[3] = fallCallback;
    payload.values[0] = gLightCycleHighRanges[preset];
    payload.values[1] = gLightCycleLowRanges[preset];
    payload.values[2] = gLightCycleHighRanges[preset] - gLightCycleLowRanges[preset];
    payload.values[3] = gLightCycleStartTimes[preset];
    payload.values[4] = gLightCycleLowDurations[preset];
    payload.values[5] = gLightCycleLowDurations[preset] + gLightCycleRampDurations[preset];
    payload.values[6] = gLightCycleLowDurations[preset] + gLightCycleRampDurations[preset] +
                        gLightCycleHighDurations[preset];
    payload.values[7] = gLightCycleLowDurations[preset] + gLightCycleRampDurations[preset] +
                        gLightCycleHighDurations[preset] + gLightCycleRampDurations[preset];
    // RULE-EXCEPTION: mixed spelling, the reference compares against the gLightCycleLowDurations load still in $f0 (c.lt.s at 0x151629FC) and reloads only values[3]; payload.values[4] scores 1194, a local grows the frame (1457)
    if (payload.values[3] < gLightCycleLowDurations[preset]) {
        payload.phase = 0;
    } else if (payload.values[3] < payload.values[5]) {
        payload.phase = 1;
    } else if (payload.values[3] < payload.values[6]) {
        payload.phase = 2;
    } else if (payload.values[3] < payload.values[7]) {
        payload.phase = 3;
    } else {
        payload.phase = 4;
    }
    descriptor.flags = flags;
    descriptor.updateCallback = updateCallback;
    descriptor.timer = timer;
    descriptor.callbackSet = callbackSet;
    payload.values[8] = 1.0f / gLightCycleRampDurations[preset];
    result = light_effect_create_with_light(&descriptor, light, extraBytes + 0x30, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 0x30);
    }
    return result;
}

s32 light_effect_update_cycle(LightEffect *effect) {
    u8 previous;
    s32 index;
    LightCycle *state;

    previous = ((LightCycle *)(effect + 1))->phase;
    state = (LightCycle *)(effect + 1);
    if (state->values[3] < state->values[4]) {
        effect->light->range = (u32)state->values[1];
        state->phase = 0;
    } else if (state->values[3] < state->values[5]) {
        f32 level = state->values[8] * (state->values[3] - state->values[4]);
        effect->light->range = (u32)(state->values[2] * level + state->values[1]);
        state->phase = 1;
    } else if (state->values[3] < state->values[6]) {
        effect->light->range = (u32)state->values[0];
        state->phase = 2;
    } else {
        f32 level = 1.0f - state->values[8] * (state->values[3] - state->values[6]);
        effect->light->range = (u32)(state->values[2] * level + state->values[1]);
        state->phase = 3;
    }
    if (previous != (u8)state->phase) {
        switch ((u8)state->phase) {
        default: index = -1; break;
        case 0: index = state->phaseCallbacks[0]; break;
        case 1: index = state->phaseCallbacks[1]; break;
        case 2: index = state->phaseCallbacks[2]; break;
        case 3: index = state->phaseCallbacks[3]; break;
        }
        if (index != -1) {
            gLightEffectCyclePhaseCallbacks[index](effect);
        }
    }
    state->values[3] += gFrameTimeStep;
    while (state->values[7] < state->values[3]) {
        state->values[3] -= state->values[7];
    }
    return 1;
}
void beam_effect_send_event(void *, u8);

void light_cycle_turn_on(LightEffect *arg0) {
    s8 sp1C[12];
    PlacedObject *temp_v0;

    temp_v0 = placed_object_find_by_id(((LightObjectSequence *)(arg0 + 1))->objectId);
    if (temp_v0 != 0) {
        temp_v0->unk_7C.w |= 1;
    }
    sp1C[0] = arg0->settings.callbackSet - 0x15;
    beam_effect_send_event(sp1C, 0x24);
}
void light_cycle_turn_off(LightEffect *arg0) {
    s8 sp1C[12];
    PlacedObject *temp_v0;

    temp_v0 = placed_object_find_by_id(((LightObjectSequence *)(arg0 + 1))->objectId);
    if (temp_v0 != 0) {
        temp_v0->unk_7C.w &= ~1;
    }
    sp1C[0] = arg0->settings.callbackSet - 0x15;
    beam_effect_send_event(sp1C, 0x25);
}

typedef struct LightFlashBurst {
    f32 range;
    f32 decay;
    f32 burstTimer;
    f32 burstDelay;
    f32 burstDelayRange;
    s32 flashesLeft;
    s32 minFlashes;
    s32 flashCountRange;
    f32 flashTimer;
    f32 flashDelay;
    f32 flashDelayRange;
    f32 baseRange;
    f32 rangeSpan;
} LightFlashBurst;

LightEffect *light_effect_create_flashes(PointLight *light, u8 preset, u8 callbackSet, u8 flags,
                    s16 timer, s8 updateCallback, u8 eventKey, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    LightFlashBurst payload;

    if (preset >= 3) {
        return 0;
    }
    payload.range = 0.0f;
    payload.decay = gLightFlashDecay[preset];
    payload.burstTimer = 0.0f;
    payload.burstDelay = gLightBurstDelays[preset];
    payload.burstDelayRange = gLightBurstDelayRanges[preset];
    payload.flashesLeft = 0;
    payload.minFlashes = gLightBurstCounts[preset];
    payload.flashCountRange = gLightBurstCountRanges[preset];
    payload.flashTimer = 0.0f;
    payload.flashDelay = gLightFlashDelays[preset];
    payload.flashDelayRange = gLightFlashDelayRanges[preset];
    payload.baseRange = gLightFlashBaseRanges[preset];
    payload.rangeSpan = gLightFlashRangeSpans[preset];
    descriptor.flags = flags;
    descriptor.updateCallback = updateCallback;
    descriptor.timer = timer;
    descriptor.callbackSet = callbackSet;
    result = light_effect_create_with_light(&descriptor, light, 0x34,
                           eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 0x34);
    }
    return result;
}
// The callee is music_get_cue (src/main/init_B1B0.c), defined with two
// pointer arguments; light_effect_update_flashes passes a null a0 and a1 (0x15163368/0x15163370).
s32 music_get_cue(s32 *, s32 *);
s32 guRandom(void);

s32 light_effect_update_flashes(LightEffect *effect) {
    LightFlashBurst *state;
    PointLight *light;
    s32 sound[2];

    light = effect->light;
    state = (LightFlashBurst *)(effect + 1);
    if (light->disabled == 1) {
        return 1;
    }
    light->range = (u32)state->range;
    {
        s32 ticks;

        for (ticks = gFrameTicks; ticks != 0; ticks--) {
            state->range -= state->range * state->decay;
        }
    }
    if (state->flashesLeft > 0) {
        state->flashTimer -= gFrameTimeStep;
        if (state->flashTimer < 0.0f) {
            state->range = random_fraction() * state->rangeSpan + state->baseRange;
            state->flashTimer = random_fraction() * state->flashDelayRange + state->flashDelay;
            {
                // RULE-EXCEPTION: compiler-deleted, the dead initialiser makes volume take $a2 and pitch $a3 (0x1516335C/0x15163358); without it the two swap (score 30)
                s32 volume = 0;
                s32 pitch;

                pitch = guRandom() % 1200 + state->flashesLeft * 800 - 2400;
                volume = 60 - state->flashesLeft * 10;
                // RULE-EXCEPTION: write-only store, the reference stores volume and pitch to sp+0x20/0x24 (0x15163360/0x15163364) and never reads them; without the stores the frame is 0x20 (score 3690)
                sound[0] = volume;
                sound[1] = pitch;
                music_get_cue(0, 0);
            }
            state->flashesLeft--;
        }
    } else {
        state->burstTimer -= gFrameTimeStep;
        if (state->burstTimer < 0.0f) {
            state->flashesLeft = random_u32() % (u32)(state->flashCountRange + 1) + state->minFlashes;
            state->flashTimer = 0.0f;
            state->burstTimer = random_fraction() * state->burstDelayRange + state->burstDelay;
        }
    }
    return 1;
}
/* Payload of update row 14: the light follows a position kept elsewhere. More may follow it. */
typedef struct LightTarget {
    f32 *x;
    f32 *y;
    f32 *z;
    s8 updateCallback;      // row of gLightEffectPointersUpdateCallbacks, -1 for none
    u8 eventCallback;       // row of gLightEffectPointersEventCallbacks with callbackSet 0x1F
} LightTarget;

LightEffect *light_effect_create_at_pointers(LightSettings *settings, f32 *x, f32 *y, f32 *z, s8 updateCallback,
                  u8 eventCallback, u8 range, u8 red, u8 green, u8 blue, u8 objectMask,
                  u8 disabled, s32 dataSize, u8 eventKey, s32 group) {
    LightEffect *result;
    LightTarget payload;
    s32 position[3];

    payload.x = x;
    payload.y = y;
    payload.z = z;
    payload.updateCallback = updateCallback;
    payload.eventCallback = eventCallback;
    position[0] = (s32)*x;
    position[1] = (s32)*y;
    position[2] = (s32)*z;
    result = light_effect_create(settings, position, (s32)range, (s32)red,
                            (s32)green, (s32)blue, (s32)objectMask, (s32)disabled,
                            dataSize + sizeof(payload), (s32)eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &payload, sizeof(payload));
    }
    return result;
}

s32 light_effect_follow_pointers(LightEffect *effect) {
    s32 result;
    s8 *handler;

    result = 1;
    handler = &((LightTarget *)(effect + 1))->updateCallback;
    effect->light->position[0] = (s16)(s32)*((LightTarget *)(effect + 1))->x;
    effect->light->position[1] = (s16)(s32)*((LightTarget *)(effect + 1))->y;
    effect->light->position[2] = (s16)(s32)*((LightTarget *)(effect + 1))->z;
    if (((LightTarget *)(effect + 1))->updateCallback != -1) {
        return gLightEffectPointersUpdateCallbacks[*handler](effect);
    }
    return result;
}

void light_effect_pointers_event(LightEffect *effect, EffectEvent *event, u8 code) {
    u8 *handler;

    handler = &((LightTarget *)(effect + 1))->eventCallback;
    if (gLightEffectPointersEventCallbacks[((LightTarget *)(effect + 1))->eventCallback] != 0) {
        gLightEffectPointersEventCallbacks[*handler](effect, event, code);
    }
}

LightEffect *light_effect_create_swing(PointLight *light, u8 preset, u8 callbackSet, s16 timer, u8 flags,
                    s32 arg5, u8 eventKey, s32 group) {
    LightEffect *result;
    LightSettings descriptor;
    f32 values[4];

    if (preset < 0) {
        return 0;
    }
    if (preset >= 0xE) {
        return 0;
    }
    values[0] = gLightSwingCenters[preset];
    values[1] = gLightSwingAmplitudes[preset];
    values[2] = random_fraction() * 6.2831855f;
    values[3] = gLightSwingSpeeds[preset];
    descriptor.flags = flags;
    descriptor.updateCallback = 1;
    descriptor.timer = timer;
    descriptor.callbackSet = callbackSet;
    result = light_effect_create_with_light(&descriptor, light, 0x10, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x10);
    }
    return result;
}
f32 sinf(f32);
f32 math_wrap_two_pi(f32);

s32 light_effect_update_half_swing(LightEffect *effect) {
    LightSwing *state = (LightSwing *)(effect + 1);
    f32 value;
    f32 angle;

    value = sinf(state->angle);
    effect->light->range = (u32)(state->middle + state->amplitude * value);
    state->angle += state->speed * gFrameTimeStep;
    angle = math_wrap_two_pi(state->angle);
    state->angle = angle;
    if (angle > 3.1415927f) {
        return 0;
    }
    return 1;
}
void light_effect_create_without_update(PointLight *light, u8 callbackSet, u8 eventKey, s32 group) {
    LightSettings settings;

    settings.flags = 0;
    settings.updateCallback = -1;
    settings.timer = 0x12C;
    settings.callbackSet = callbackSet;
    light_effect_create_with_light(&settings, light, 0, eventKey, group);
}
LightEffect *light_effect_create_with_settings(PointLight *light, u8 flags, s8 updateCallback, s16 timer, u8 callbackSet,
                    s32 arg5, u8 arg6, s32 group) {
    LightSettings sp20;

    sp20.flags = flags;
    sp20.updateCallback = updateCallback;
    sp20.timer = timer;
    sp20.callbackSet = callbackSet;
    return light_effect_create_with_light(&sp20, light, arg5, arg6, group);
}
void pulse_track_get_color(s32, s32 *);
void pulse_track_get_level(s32, f32 *);

/* Payload of update row 16: the range follows the level (0 to 1) of a row of gPulseTracks. */
typedef struct LightLevelRow {
    s32 row;                // from pulse_track_add
    f32 base;
    f32 scale;
} LightLevelRow;

s32 light_effect_follow_pulse_track(LightEffect *effect) {
    LightLevelRow *track;
    s32 color[3];
    f32 level;

    track = (LightLevelRow *)(effect + 1);
    pulse_track_get_color(((LightLevelRow *)(effect + 1))->row, color);
    pulse_track_get_level(track->row, &level);
    effect->light->range = track->base + (track->scale * level);
    return 1;
}
void light_effect_switch_event(LightEffect *effect, EffectEvent *payload, u8 eventId) {
    if (eventId == 0x27) {
        effect->light->disabled = 1;
        return;
    }
    if (eventId == 0x28) {
        effect->light->disabled = 0;
    }
}
void light_effect_inverse_switch_event(LightEffect *effect, EffectEvent *payload, u8 eventId) {
    if (eventId == 0x27) {
        effect->light->disabled = 0;
        return;
    }
    if (eventId == 0x28) {
        effect->light->disabled = 1;
    }
}

LightEffect *light_effect_create_green_swing_for_object(u8 objectId, u8 eventKey, s32 group) {
    LightEffect *result;
    LightSettings settings;
    f32 values[4];
    PlacedObject *object;
    s32 position[3];

    object = placed_object_find_by_id(objectId);
    if (object == 0) {
        return 0;
    }
    values[0] = gLightSwingCenters[6];
    values[1] = gLightSwingAmplitudes[6];
    values[2] = random_fraction() * 6.2831855f;
    values[3] = gLightSwingSpeeds[6];
    position[0] = object->x;
    position[1] = object->y;
    position[2] = object->z;
    settings.flags = 2;
    settings.updateCallback = 0x11;
    settings.timer = 0x12C;
    settings.callbackSet = 5;
    result = light_effect_create(&settings, position, (s32)gLightSwingCenters[6], 0, 0xFF, 0, 0xFF, 0, 0x14,
                                 eventKey, group);
    if (result != 0) {
        memcpy(result + 1, values, 0x10);
        memcpy((LightSwing *)(result + 1) + 1, (void *)&object, 4);
    }
    return result;
}
s32 light_effect_swing(LightEffect *);

s32 light_effect_swing_with_object(LightEffect *effect) {
    PlacedObject *object;

    if (light_effect_swing(effect) == 0) {
        return 0;
    }
    object = *(PlacedObject **)((LightSwing *)(effect + 1) + 1);
    if (object->disabled == 1) {
        return 0;
    }
    return 1;
}

LightEffect *light_effect_create_swing_at_joint(Actor *actor, u8 eventKey, s32 group) {
    LightEffect *result;
    f32 values[4];

    values[0] = gLightSwingCenters[6];
    values[1] = gLightSwingAmplitudes[6];
    values[2] = random_fraction() * 6.2831855f;
    values[3] = gLightSwingSpeeds[6];
    result = light_effect_create_at_joint(actor, 1, &gSwingLightJointOffset, 2, 0x12C, 0x64, 0, 0xFF, 0, 0xFF, 0, 0,
                                          0x10, 1, eventKey, group);
    if (result != 0) {
        memcpy((LightJoint *)(result + 1) + 1, values, 0x10);
    }
    return result;
}
s32 light_effect_swing_at_joint(LightEffect *arg0) {
    light_swing_range((LightSwing *)((LightJoint *)(arg0 + 1) + 1), arg0);
    return 1;
}
f32 sinf(f32);
f32 math_wrap_two_pi(f32);

void light_swing_range(LightSwing *swing, LightEffect *light) {
    LightSwing *state;
    LightEffect *owner;
    f32 factor;

    state = swing;
    owner = light;
    factor = sinf(state->angle);
    owner->light->range =
        (s8)(u32)(state->middle + (state->amplitude * factor));
    state->angle += state->speed * gFrameTimeStep;
    state->angle = math_wrap_two_pi(state->angle);
}
void light_flicker_range(LightEffect *effect, LightFlicker *flicker) {
    LightFlicker *state = flicker;
    f32 current;

    state->timer -= gFrameTimeStep;
    if (state->timer < 0.0f) {
        state->timer = random_fraction() * state->duration;
        if (random_u32() & 3) {
            state->target = random_fraction() *
                (state->middle - state->low) + state->low;
        } else {
            state->target = random_fraction() *
                (state->high - state->middle) + state->middle;
        }
    }
    state->range += (state->target - state->range) * state->weight;
    effect->light->range =
        (s8)(u32)state->range;
}
s32 light_move_to_actor(LightEffect *arg0, LightOwner *arg1) {
    Actor *actor;

    actor = arg1->actor;
    if (actor->interaction_state == 0) {
        return 0;
    }
    if (actor->id == 0xFF) {
        return 0;
    }
    if (actor->unique_id != arg1->uniqueId) {
        return 0;
    }
    arg0->light->position[0] = (s16) actor->x_position;
    arg0->light->position[1] = (s16) actor->y_position;
    arg0->light->position[2] = (s16) actor->z_position;
    return 1;
}

void light_effect_joint_event(LightEffect *effect, EffectEvent *payload, u8 eventId) {
    void (*callback)(LightEffect *, EffectEvent *, u8);
    s32 eventId32;
    LightOwner *owner;

    eventId32 = eventId;
    owner = (LightOwner *)(effect + 1);
    if (eventId32 == 0) {
        Actor *actor = payload->subject.actor;

        if ((actor == owner->actor) ||
            (payload->unk_04.key == owner->uniqueId)) {
            effect_destroy(effect);
        }
    } else if (eventId32 == 0x2D) {
        if (owner->actor == payload->subject.actor) {
            owner->actor = payload->unk_04.actor;
            owner->uniqueId = payload->unk_09;
        } else if (owner->actor == payload->unk_04.actor) {
            LightOwner *dst = owner;

            dst->actor = payload->subject.actor;
            dst->uniqueId = payload->unk_08;
        }
    } else {
        callback = gLightEffectJointEventCallbacks[((LightJoint *)(effect + 1))->eventCallback];
        if (callback != 0) {
            callback(effect, payload, eventId);
        }
    }
}
void placed_object_transform_point_list(PlacedObject *, void **, f32 **, s32);

void light_effect_joint_destroy_event(LightEffect *effect, EffectEvent *payload, u8 eventId) {
    LightOwner *record;
    LightOwner *own = (LightOwner *)(effect + 1);
    Actor *recordOwner;
    Actor *owner;
    u8 recordType;
    u8 ownType;

    if (eventId == 0x29) {
        record = payload->unk_04.object;
        recordOwner = record->actor;
        owner = own->actor;
        ownType = own->uniqueId;
        recordType = record->uniqueId;
        if (owner == recordOwner || ownType == recordType || owner->unique_id == recordType) {
            effect_destroy(effect);
        }
    }
}

void light_effect_ray_event(LightEffect *effect, EffectEvent *payload, u8 eventId) {
    void (*callback)(LightEffect *, EffectEvent *, u8);
    s32 eventId32;
    LightOwner *owner;

    eventId32 = eventId;
    owner = (LightOwner *)(effect + 1);
    if (eventId32 == 0) {
        Actor *actor = payload->subject.actor;

        if ((actor == owner->actor) ||
            (payload->unk_04.key == owner->uniqueId)) {
            effect_destroy(effect);
        }
    } else if (eventId32 == 0x2D) {
        if (owner->actor == payload->subject.actor) {
            owner->actor = payload->unk_04.actor;
            owner->uniqueId = payload->unk_09;
        } else if (owner->actor == payload->unk_04.actor) {
            LightOwner *dst = owner;

            dst->actor = payload->subject.actor;
            dst->uniqueId = payload->unk_08;
        }
    } else {
        callback = gLightEffectRayEventCallbacks[((LightRay *)(effect + 1))->eventCallback];
        if (callback != 0) {
            callback(effect, payload, eventId);
        }
    }
}
/* Payload of update row 20: the range fades away. */
typedef struct LightFade {
    f32 range;
    u8 selector;            // event 0x33 with this number lights it again
    u8 unk_05[3];
} LightFade;

/* Event 0x33. */
typedef struct LightFadeEvent {
    f32 value;
    u8 selector;
    u8 color[3];
} LightFadeEvent;

LightEffect *light_effect_create_fade(PointLight *light, u8 arg1, u8 arg2, s32 group) {
    LightEffect *result;
    LightSettings sp2C;
    LightFade payload;

    payload.range = 0.0f;
    payload.selector = arg1;
    sp2C.flags = 0;
    sp2C.updateCallback = 0x14;
    sp2C.timer = 0x12C;
    sp2C.callbackSet = 0x27;
    result = light_effect_create_with_light(&sp2C, light, 8, arg2, group);
    if (result != 0) {
        memcpy(result + 1, &payload, 8);
    }
    return result;
}

s32 light_effect_update_fade(LightEffect *effect) {
    f32 value;

    effect->light->range = (s8)(u32)((LightFade *)(effect + 1))->range;
    value = ((LightFade *)(effect + 1))->range;
    ((LightFade *)(effect + 1))->range = value - (value * 0.70000005f);
    return 1;
}
void light_effect_fade_event(LightEffect *effect, LightFadeEvent *payload, u8 eventId) {
    LightFade *fade;

    fade = (LightFade *)(effect + 1);
    if ((eventId == 0x33) &&
        (fade->selector == payload->selector)) {
        fade->range = payload->value;
        effect->light->color[0] = payload->color[0];
        effect->light->color[1] = payload->color[1];
        effect->light->color[2] = payload->color[2];
    }
}
void light_effect_ray_set_hidden_event(LightEffect *effect, EffectEvent *payload, u8 eventId) {
    LightRay *state = (LightRay *)(effect + 1);

    if (eventId == 0x40) {
        state->flags |= 1;
    } else if (eventId == 0x41) {
        state->flags &= ~1;
    }
}
/* Payload of update row 21: the light keeps its place on a placed object. No maker is known. */
typedef struct LightObjectPoint {
    Vec3f offset;
    PlacedObject *object;
} LightObjectPoint;

void light_move_to_object_point(LightEffect *, LightObjectPoint *);
s32 light_effect_follow_object_point(LightEffect *effect) {
    light_move_to_object_point(effect, (LightObjectPoint *)(effect + 1));
    return 1;
}
void light_move_to_object_point(LightEffect *arg0, LightObjectPoint *arg1) {
    void *sp2C;
    f32 *sp28;
    f32 sp1C[3];

    sp2C = arg1;
    sp28 = sp1C;
    placed_object_transform_point_list(arg1->object, &sp2C, &sp28, 1);
    arg0->light->position[0] = (s16)sp1C[0];
    arg0->light->position[1] = (s16)sp1C[1];
    arg0->light->position[2] = (s16)sp1C[2];
}
/* Payload of update row 23: the light hangs from a placed object and swings with its angles. */
typedef struct LightPendulum {
    s32 length;             // the bits of a float
    f32 angleScale;
    PlacedObject *object;
    Vec3f position;
} LightPendulum;

void light_set_pendulum_position(LightEffect *arg0, Vec3f *arg1, s32 arg2, f32 arg3, f32 arg4);

s32 light_effect_update_pendulum(LightEffect *effect) {
    f32 angleScale;
    PlacedObject *object;

    object = ((LightPendulum *)(effect + 1))->object;
    angleScale = ((LightPendulum *)(effect + 1))->angleScale;
    light_set_pendulum_position(effect, &((LightPendulum *)(effect + 1))->position,
                                ((LightPendulum *)(effect + 1))->length, object->angleX * angleScale,
                                object->angleZ * angleScale);
    return 1;
}
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_rotate(void *, f32, f32, f32);

void light_set_pendulum_position(LightEffect *effect, Vec3f *origin, s32 offsetBits, f32 angleX, f32 angleZ) {
    struct {
        s32 pad_28;
        f32 matrix[12];
        f32 input[3];
        s32 pad_68;
        f32 output[3];
    } locals;

    matrix_rotate(locals.matrix, angleX, 0.0f, angleZ);
    locals.input[0] = origin->x;
    locals.input[1] = origin->y;
    locals.input[2] = origin->z;
    matrix_transform_point(locals.matrix, 0.0f, *(f32 *)&offsetBits, 0.0f,
                  &locals.output[0], &locals.output[1], &locals.output[2]);
    effect->light->position[0] = (s16)(s32)locals.output[0];
    effect->light->position[1] = (s16)(s32)locals.output[1];
    effect->light->position[2] = (s16)(s32)locals.output[2];
}
void sky_set_selection(s32);

void level_set_flare_lighting(u8 enabled) {
    gLevelFlareEnabled = enabled;
    if (enabled != 0) {
        switch (gLevel) {
        case LEVEL_W1_COG_LAND:
            sky_set_selection(4);
            return;
        case LEVEL_THE_WINDMILL:
            point_light_set_group_disabled(0xA, 1);
            sky_set_selection(4);
        case LEVEL_W5_BANK_ENTRANCE:
            gAmbientLightColor[0] = gFlareOnAmbientColor[0];
            gAmbientLightColor[1] = gFlareOnAmbientColor[1];
            gAmbientLightColor[2] = gFlareOnAmbientColor[2];
            gSceneHeader->color[0] = gFlareOnSceneColor[0];
            gSceneHeader->color[1] = gFlareOnSceneColor[1];
            gSceneHeader->color[2] = gFlareOnSceneColor[2];
            return;
        case LEVEL_W1_DOG_FISH:
        case LEVEL_W1_BARN_OUTSIDE:
        default:
            return;
        }
    }
    switch (gLevel) {
    case LEVEL_THE_WINDMILL:
        point_light_set_group_disabled(0xA, 0);
    case LEVEL_W1_DOG_FISH:
    case LEVEL_W1_BARN_OUTSIDE:
    case LEVEL_W5_BANK_ENTRANCE:
        sky_set_selection(6);
        gAmbientLightColor[0] = gFlareOffAmbientColor[0];
        gAmbientLightColor[1] = gFlareOffAmbientColor[1];
        gAmbientLightColor[2] = gFlareOffAmbientColor[2];
        gSceneHeader->color[0] = 0xFF;
        gSceneHeader->color[1] = 0xFF;
        gSceneHeader->color[2] = 0xFF;
        return;
    case LEVEL_W1_COG_LAND:
        sky_set_selection(6);
        return;
    case LEVEL_W1_TRAINING:
        sky_set_selection(1);
        return;
    default:
        return;
    }
}

/*
 * This unit's complete .data section, 0x8008B0F0-0x8008B384 plus end-of-object padding to 0x8008B390.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gLightEffectUpdateCallbacks[])(LightEffect *) = {
    light_effect_update_tuned_range,
    light_effect_swing,
    light_effect_flicker,
    light_effect_follow_placed_object,
    light_effect_update_sparks,
    (LightCallback)light_effect_follow_joint,
    light_effect_follow_ray,
    swinging_beam_lamp_update_light,
    swinging_lamp_update_light,
    light_effect_follow_cutscene_track,
    (LightCallback)light_effect_follow_actor,
    light_effect_pulse_color,
    light_effect_update_cycle,
    light_effect_update_flashes,
    light_effect_follow_pointers,
    light_effect_update_half_swing,
    light_effect_follow_pulse_track,
    light_effect_swing_with_object,
    light_effect_flicker_on_actor,
    light_effect_move_over_ground,
    light_effect_update_fade,
    light_effect_follow_object_point,
    light_effect_follow_model_tilt,
    light_effect_update_pendulum,
};
void (*gLightEffectEventCallbacks[])(LightEffect *, EffectEvent *, u8) = {
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    light_effect_joint_event,
    light_effect_ray_event,
    NULL, NULL, NULL,
    light_effect_actor_event,
    NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL,
    NULL,
    light_effect_pointers_event,
    NULL, NULL, NULL,
    light_effect_switch_event,
    light_effect_inverse_switch_event,
    light_effect_destroy_with_actor_event,
    NULL,
    (void (*)(LightEffect *, EffectEvent *, u8))light_effect_fade_event,
    NULL, NULL,
};
u8 (*gLightEffectJointCallbacks[])(LightEffect *) = {
    (u8 (*)(LightEffect *))light_effect_swing_at_joint,
    (u8 (*)(LightEffect *))light_effect_joint_set_range_from_texture,
    (u8 (*)(LightEffect *))light_effect_joint_test_expression,
    (u8 (*)(LightEffect *))light_effect_joint_test_neutral_expression,
};
void (*gLightEffectFreeLaterCallbacks[])(LightEffect *) = {
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    actor_beam_light_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_detach_and_free_later,
    light_effect_detach_ray_and_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    lightning_beam_light_free_later,
    flamethrower_light_free_later,
    light_effect_free_later,
    light_effect_free_later,
    character_fire_light_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
    light_effect_free_later,
};
void (*gLightEffectFreeCallbacks[])(LightEffect *) = {
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    actor_beam_light_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_detach_and_free,
    light_effect_detach_ray_and_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    lightning_beam_light_free,
    flamethrower_light_free,
    light_effect_free,
    light_effect_free,
    character_fire_light_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
    light_effect_free,
};
void (*gLightEffectActorEventCallbacks[])(LightEffect *, EffectEvent *, u8) = {
    NULL,
    actor_glow_light_event,
    NULL,
};
void (*gLightEffectCyclePhaseCallbacks[])(LightEffect *) = {
    light_cycle_turn_on,
    light_cycle_turn_off,
};
s32 (*gLightEffectPointersUpdateCallbacks[])(LightEffect *) = {
    lit_projectile_light_check_owner,
};
void (*gLightEffectPointersEventCallbacks[])(LightEffect *, EffectEvent *, u8) = {
    NULL,
};
void (*gLightEffectJointEventCallbacks[])(LightEffect *, EffectEvent *, u8) = {
    NULL,
    light_effect_joint_destroy_event,
};
void (*gLightEffectRayEventCallbacks[])(LightEffect *, EffectEvent *, u8) = {
    NULL,
    light_effect_ray_set_hidden_event,
};
