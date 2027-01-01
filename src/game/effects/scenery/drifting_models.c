#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/scenery/drifting_models.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_secondary_stream_families.md
 */

/* The particle kinds and their scales of the two rows of gDriftingModelChoices (3 and 16 choices), from which
 * camera_drifting_model_emitter_update here and zone_drifting_model_emitter_update in twin_jets_zone_lights_and_million_display pick one at random.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u16 gDriftingModelKinds0[3] = { 9, 10, 11 };
const f32 gDriftingModelScales0[3] = { 1.0f, 1.0f, 1.0f };
const u16 gDriftingModelKinds1[16] = {
    6, 7, 8, 0x23, 0x24, 0x25, 0x2D, 0x2E, 0x52, 0xA8, 0xA9, 0xAA, 0xAB, 0xBE, 0xBF, 0x95,
};
const f32 gDriftingModelScales1[16] = {
    0.2f, 0.1f, 0.1f, 0.025f, 0.025f, 0.08f, 0.2f, 0.2f,
    0.1f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.35f, 0.2f,
};

void *memcpy(void *, const void *, u32);

typedef struct {
    f32 duration;
    Vec3f position;
    f32 angle, rate, cosine, sine, radius;
    u8 flags;
} DriftingModelMotion;

typedef struct DriftingModel {
    u8 unk_00[0x20];
    Vec3f rotation;
    u8 unk_2C[0xC];
    Vec3f position;
    Vec3f velocity;
    Vec3f rotationSpeed;
    u8 unk_5C[0x14];
    u8 opacity;
    u8 updateCallback;
    u8 unk_72[0x16];
    u32 soundAndHandle;
    u8 unk_8C[0xE4];
    DriftingModelMotion motion;
} DriftingModel;

f32 random_fraction(void);
f32 cosf(f32);
f32 sinf(f32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);

void drifting_model_create(Vec3f *start, Vec3f *end, u8 modelIndex,
                   f32 speed, f32 inverseSpeed, f32 scale, u8 fadeNearCamera, s32 soundId, u8 eventKey, s32 group) {
    ModelEffectParams descriptor;
    Vec3f direction;
    Vec3f delta;
    f32 length;
    f32 inverse;
    DriftingModelMotion motion;
    u8 *result;

    delta.x = end->x - start->x;
    delta.y = end->y - start->y;
    delta.z = end->z - start->z;
    if (vector_normalize(&delta.x, &direction.x, &length, &inverse) != 0) {
        motion.flags = (fadeNearCamera != 0 ? 1 : 0) | (soundId != 0 ? 2 : 0);
        motion.duration = length * inverseSpeed;
        motion.position = *start;
        motion.angle = random_fraction() * 6.2831855f;
        motion.rate = random_fraction() * 0.2f + 0.080000006f;
        if (random_u32() & 1) {
            motion.rate = -motion.rate;
        }
        motion.radius = random_fraction() * 21.0f + 13.0f;
        {
            f32 angle = random_fraction() * 6.2831855f;
            motion.cosine = cosf(angle);
            motion.sine = sinf(angle);
        }
        descriptor.groundOffset = 1.0f;
        descriptor.bounce = 1.0f;
        descriptor.yScale = scale;
        descriptor.xzScale = scale;
        descriptor.rotation.x = random_fraction() * 360.0f;
        descriptor.rotation.y = random_fraction() * 360.0f;
        descriptor.rotation.z = random_fraction() * 360.0f;
        descriptor.scale.x = 1.0f;
        descriptor.scale.y = 1.0f;
        descriptor.scale.z = 1.0f;
        descriptor.position = *start;
        descriptor.velocity.x = direction.x * speed;
        descriptor.velocity.y = direction.y * speed;
        descriptor.velocity.z = direction.z * speed;
        descriptor.rotationSpeed.x = random_fraction() * 21.903002f + -10.951501f;
        descriptor.rotationSpeed.y = 0.0f;
        descriptor.rotationSpeed.z = random_fraction() * 21.903002f + -10.951501f;
        descriptor.flags = 0x14900;
        descriptor.timer = 0x12C;
        descriptor.modelIndex = modelIndex;
        descriptor.callbackSet = 8;
        descriptor.alpha = 0xFF;
        descriptor.updateCallback = 0x16;
        descriptor.visibility = 0;
        descriptor.updateCallback2 = 7;
        descriptor.groundCallback = 0;
        descriptor.secondListCallback = 0;
        descriptor.wallCallback = 0;
        descriptor.expiredCallback = 0;
        descriptor.impactCallback = 0;
        descriptor.matrixCallback = 2;
        descriptor.drawCallback = -1;
        descriptor.lightMode = 2;
        descriptor.actor = 0;
        descriptor.actorKey = 0;
        descriptor.fadeTime = 1;
        descriptor.fadeRate = 0xFF;
        descriptor.gravity = 0.0f;
        descriptor.soundHandle = soundId;
        result = model_effect_create_with_params(&descriptor, 3, 0xFF, 0, 0x28, eventKey, group);
        if (result != NULL) {
            memcpy(result + 0x170, &motion, 0x28U);
        }
    }
}
/* Call context: math_polar_to_xz: unique active project prototype */
void math_polar_to_xz(f32, f32, f32 *, f32 *);

s32 drifting_model_update(DriftingModel *model) {
    DriftingModelMotion *motion = &model->motion;

    motion->duration -= gFrameTimeStep;
    if (motion->duration <= 0.0f) {
        return 0;
    }
    // RULE-EXCEPTION: block, its end keeps lwc1 $f6,0x50($a0) and lwc1 $f18,0x20($a0) after the position.z store at 0x150F49DC; function-scope locals score 285
    {
        f32 vertical;
        f32 horizontal;

        math_polar_to_xz(motion->angle, motion->radius, &horizontal, &vertical);
        motion->angle += motion->rate * gFrameTimeStep;
        motion->position.x += model->velocity.x * gFrameTimeStep;
        motion->position.y += model->velocity.y * gFrameTimeStep;
        motion->position.z += model->velocity.z * gFrameTimeStep;
        model->position.x = motion->position.x + horizontal * motion->cosine;
        model->position.y = motion->position.y + vertical;
        model->position.z = motion->position.z - horizontal * motion->sine;
    }
    model->rotation.x += model->rotationSpeed.x * gFrameTimeStep;
    model->rotation.y += model->rotationSpeed.y * gFrameTimeStep;
    model->rotation.z += model->rotationSpeed.z * gFrameTimeStep;
    // RULE-EXCEPTION: falls off the end, the reference sets no return value on the update path ($v0 still holds motion, reloaded at 0x150F4930); return 1 inserts li v0,1 at 0x150F49F4 (scores 200)
}

Vec3f *camera_get_position(s32);
void sound_update_pan(s32, s32, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 drifting_model_update_fade_and_sound(DriftingModel *model) {
    DriftingModelMotion *motion = &model->motion;
    f32 distance;
    u32 handle;

    if ((motion->flags & 1) || (motion->flags & 2)) {
        Vec3f delta;
        Vec3f *camera;

        camera = camera_get_position(0);
        delta.x = model->position.x - camera->x;
        delta.y = model->position.y - camera->y;
        delta.z = model->position.z - camera->z;
        distance = vector_length(&delta);
    }
    if (motion->flags & 1) {
        if (distance < 500.0f) {
            model->opacity = 0;
        } else if (distance < 1200.0f) {
            model->opacity = (u32) ((f64) (distance - 500.0f) * 0.0014285714285714286 * 255.0);
        } else {
            model->opacity = 255;
        }
    }
    if ((motion->flags & 2) && !(motion->flags & 4)) {
        handle = model->soundAndHandle >> 16;
        if (handle != 0) {
            sound_update_pan(handle & 0xFFFF, (s16) (s32) model->position.x,
                         (s16) (s32) model->position.y, (s16) (s32) model->position.z);
        } else if (distance < 200.0f) {
            handle = sound_play(model->soundAndHandle & 0xFFFF,
                (u16) ((random_u32() & 0x3FFF) + 0x4000), 0, 0, -1,
                (s32) model->position.x, (s32) model->position.y, (s32) model->position.z,
                10000, 20000);
            model->soundAndHandle |= handle << 16;
        }
    }
    return 1;
}


void drifting_model_event(DriftingModel *model, u8 payloadByte, u8 eventId) {
    DriftingModelMotion *motion = &model->motion;

    if (eventId == 0x4E) {
        model->updateCallback = 0;
        motion->flags |= 5;
    } else if (eventId == 0x4F) {
        effect_destroy((u8 *)model);
    }
}

void camera_drifting_model_emitter_create(Camera *camera, s8 condition, u8 choiceRow, u8 eventKey, s32 group) {
    struct {
        Camera *owner;
        f32 pending;
        s8 condition;
        u8 choiceRow;
        u8 padA[2];
    } packet;
    u8 *effect;

    packet.owner = camera;
    packet.pending = 0.0f;
    packet.condition = condition;
    packet.choiceRow = choiceRow;
    effect = timer_callback_object_create(0x12C, -1, 0x56, -1, 0, 0, 0xC, (s32) eventKey, group);
    if (effect != 0) {
        memcpy(effect + 0x28, &packet, 0xC);
    }
}
typedef struct CameraDriftEmitterState {
    Camera *owner;
    f32 pending;
    s8 condition;
    u8 choiceRow;
    u8 unk_A[2];
} CameraDriftEmitterState;

void drifting_model_create(Vec3f *, Vec3f *, u8, f32, f32, f32, u8, s32, u8, s32);

/* This unit's .data section, 0x80088B20-0x80088B3C plus end-of-object padding
 * to 0x80088B40 (partial: the start is the nearest boundary). twin_jets_zone_lights_and_million_display also
 * reads the second gDriftingModelChoices entry.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
ParticleChoices gDriftingModelChoices[] = {
    { 3, { 0 }, gDriftingModelKinds0, gDriftingModelScales0 },
    { 16, { 0 }, gDriftingModelKinds1, gDriftingModelScales1 },
};
s32 (*gDriftingModelConditions[])(void) = { drifting_models_take_request };

void camera_drifting_model_emitter_update(TimedEffect *effect) {
    ParticleChoices *choices;
    CameraDriftEmitterState *state;
    Vec3f *camera;
    Vec3f first;
    Vec3f second;
    f32 speed;
    s32 index;
    s32 base;
    Vec3f swap;

    state = (CameraDriftEmitterState *)(effect + 1);
    if (state->condition != -1 && gDriftingModelConditions[state->condition]() == 0) return;
    state->pending += (0.051000003f + random_fraction() * 0.15300001f) * gFrameTimeStep;
    if (state->pending > 1.0f) {
        camera = camera_get_position(state->owner->viewIndex);
        base = (state->owner->viewYaw + 180.0f) * 0.7111111f;
        do {
            math_polar_to_xy(base + 0x15, random_fraction() * 381 + 254.0f, &first.x, &first.z);
            first.y = random_fraction() * 212.0f + -133.0f;
            first.x += camera->x;
            first.y += camera->y;
            first.z += camera->z;
            math_polar_to_xy(base - 0x15, random_fraction() * 381 + 254.0f, &second.x, &second.z);
            second.y = random_fraction() * 212.0f + -133.0f;
            second.x += camera->x;
            second.y += camera->y;
            second.z += camera->z;
            if (random_u32() & 1) {
                swap = first;
                first = second;
                second = swap;
            }
            choices = &gDriftingModelChoices[state->choiceRow];
            index = ((u32)random_u32() % choices->count) & 0xFF;
            speed = random_fraction() * 10.0f + 5.0f;
            drifting_model_create(&first, &second, choices->kinds[index], speed, 1.0f / speed,
                         choices->scales[index] * (random_fraction() * 0.075f + 0.075f),
                         0, 0, effect->eventKey, effect->link.group);
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}
