#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/beams/beam_fan.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_child_chain_render_lists.md
 */

/* Call context: beam_fan_create: unique active declaration in the allowed source */
void beam_fan_create(s32, void *, u8, s32);

typedef struct BeamFanTimer {
    s32 record;
    s32 baseDelay;
    s32 delayRange;
    s32 countdown;
    u8 matrix[0x40];
    u8 flags;               // bit 0: count down
    u8 key;
} BeamFanTimer;

void beam_fan_emitter_update(TimedEffect *effect) {
    BeamFanTimer *state = (BeamFanTimer *)(effect + 1);

    if (((BeamFanTimer *)(effect + 1))->flags & 1) {
        if ((state->countdown -= gFrameTicks) < 0) {
            beam_fan_create(state->record, state->matrix, effect->eventKey, effect->link.group);
            state->countdown = state->baseDelay + (random_u32() % (u32)(state->delayRange + 1));
        }
    }
}
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

void beam_fan_create(s32 record, void *matrix, u8 eventKey, s32 group) {
    u8 packet[0x60];
    u8 *object;

    *(s32 *)(packet + 0) = record;
    *(f32 *)(packet + 4) = (2.0f * random_fraction()) * 3.1415927f;
    *(f32 *)(packet + 8) = (random_fraction() * 0.4f) + 0.3f;
    *(f32 *)(packet + 0xC) = 1.0f / *(f32 *)(packet + 8);
    *(f32 *)(packet + 0x10) = (random_fraction() * 0.13000001f) + 0.3f;
    if (random_u32() & 1) {
        *(f32 *)(packet + 0x10) = -*(f32 *)(packet + 0x10);
    }
    *(f32 *)(packet + 0x14) = 0.0f;
    *(f32 *)(packet + 0x18) = 0.0f;
    memcpy(packet + 0x1C, matrix, 0x40);
    {
        const u8 choices[9] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00 };

        object = (u8 *)choices + (((random_u32() % 3U) & 0xFF) * 3);
        packet[0x5C] = object[0];
        packet[0x5D] = object[1];
        packet[0x5E] = object[2];
    }
    object = timer_callback_object_create((s16)((random_u32() % 101U) + 0x64), -1,
                           0x32, -1, 1, 0, 0x60, eventKey, group);
    if (object != 0) {
        memcpy(object + 0x28, packet, 0x60);
    }
}
void math_polar_to_xz(f32, f32, f32 *, f32 *);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct BeamFanEmitter {
    s16 *record;
    f32 angle;
    f32 rate;
    f32 fade;
    f32 spin;
    f32 counter;
    f32 age;
    u8 matrix[0x40];
    u8 color[3];
} BeamFanEmitter;

typedef struct BeamFanSpark {
    f32 endS;
    f32 startS;
    f32 endBaseS;
    f32 startBaseS;
    f32 endAmplitude;
    f32 startAmplitude;
    f32 endPhase;
    f32 startPhase;
    f32 endRate;
    f32 startRate;
    f32 remaining;
    f32 alphaPerTick;
} BeamFanSpark;

void beam_fan_update(TimedEffect *effect) {
    BeamFanEmitter *emitter = (BeamFanEmitter *)(effect + 1);
    BeamEffectParams spawn;
    s16 *record;
    BeamFanSpark spark;

    emitter->counter += emitter->rate * gFrameTimeStep;
    emitter->age += gFrameTimeStep;
    if (emitter->counter > 1.0f) {
        f32 point[3];

        record = emitter->record;
        spark.alphaPerTick = 9.0f;
        spark.endPhase = 0.0f;
        spark.startPhase = 0.0f;
        spawn.texture = 0x59;
        spawn.callbackSet = 0;
        spawn.modes = 0x5A03;
        spawn.timer = 0x16;
        spawn.frame = 0;
        spawn.frameSpeed = 0;
        spawn.red = emitter->color[0];
        spawn.green = emitter->color[1];
        spawn.blue = emitter->color[2];
        spawn.colorAlpha = 0xFF;
        spawn.height = 1.0f;
        spawn.position.x = record[0];
        spawn.position.y = record[1];
        spawn.position.z = record[2];
        spawn.unk_34.x = 1.0f;
        spawn.unk_34.y = 1.0f;
        spawn.unk_34.z = 1.0f;
        spawn.flags = 0x26C0000;
        spawn.intensity = 0xFF;
        spawn.unk_46 = 0;
        spawn.unk_47 = 6;
        spawn.visibility = 0;
        spawn.viewMask = 0xFF;
        do {
            spark.remaining = 22.0f - emitter->age;
            if (spark.remaining > 0.0f) {
                BeamEffect *result;

                math_polar_to_xz(emitter->angle, record[3], &point[0], &point[2]);
                point[1] = record[4];
                matrix_transform_point(emitter->matrix, point[0], point[1], point[2],
                              &spawn.unk_28.x, &spawn.unk_28.y, &spawn.unk_28.z);
                spawn.width = random_fraction() * 25.0f + 50.0f;
                spark.endS = spark.endBaseS = random_fraction() * 1024.0f + -2560.0f + 2048.0f;
                spark.startBaseS = random_fraction() * 1024.0f + 1536.0f + 2048.0f;
                spark.startS = spark.startBaseS;
                spark.endAmplitude = random_fraction() * 768.0f + 768.0f;
                spark.startAmplitude = random_fraction() * 768.0f + 768.0f;
                spark.endRate = (random_fraction() * 80.0f + 50.0f) * 0.001f;
                spark.startRate = (random_fraction() * 80.0f + 50.0f) * 0.001f;
                spawn.alpha = spark.alphaPerTick * spark.remaining;
                result = beam_effect_create_with_colors(&spawn, &gBeamDefaultColors, 0, 0x26, 0, 0x1F, 0, 0, 0, 0x30,
                                       effect->eventKey, effect->link.group);
                if (result != NULL) {
                    memcpy(result + 1, &spark, 0x30);
                }
            }
            emitter->angle += emitter->spin;
            emitter->age -= emitter->fade;
            emitter->counter -= 1.0f;
        } while (emitter->counter > 1.0f);
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
typedef struct BeamFanVertex {
    s16 x;
    s16 y;
    s16 z;
    s16 flag;
    s16 s;
    s16 t;
    u8 color[4];
} BeamFanVertex;

void vector_cross(f32 *, f32 *, f32 *);
Vec3f *camera_get_position(s32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct BeamFanQuad {
    u8 unk_0[0x2C];
    f32 width;
    u8 unk_30[4];
    Vec3f start;
    Vec3f end;
    u8 unk_4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[4];
    f32 texture[2];
} BeamFanQuad;

void *beam_fan_build_vertices(BeamFanQuad *beam, s16 viewIndex) {
    BeamFanVertex *vertices;
    void *result;
    Vec3f *camera;
    Vec3f delta;
    Vec3f end;
    Vec3f middle;
    Vec3f view;
    Vec3f side;
    f32 lengthSquared;
    f32 *texture;
    u8 fresh;

    double_buffer_get(beam->buffers, viewIndex, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(beam->buffers[viewIndex], beam->vertexTemplate, 0x40);
            memcpy(beam->buffers[viewIndex] + 0x40, beam->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    texture = beam->texture;
    camera = camera_get_position(viewIndex);
    delta.x = beam->end.x - beam->start.x;
    delta.y = beam->end.y - beam->start.y;
    delta.z = beam->end.z - beam->start.z;
    end.x = beam->start.x + delta.x;
    end.y = beam->start.y + delta.y;
    end.z = beam->start.z + delta.z;
    middle.x = beam->start.x + delta.x * 0.5f;
    middle.y = beam->start.y + delta.y * 0.5f;
    middle.z = beam->start.z + delta.z * 0.5f;
    view.x = middle.x - camera->x;
    view.y = middle.y - camera->y;
    view.z = middle.z - camera->z;
    vector_cross(&delta.x, &view.x, &side.x);
    lengthSquared = side.x * side.x + side.y * side.y + side.z * side.z;
    if (lengthSquared != 0.0f) {
        f32 scale = beam->width / sqrtf(lengthSquared);

        side.x = side.x * scale;
        side.y = side.y * scale;
        side.z = side.z * scale;
    } else {
        side.x = 0;
        side.y = 0;
        side.z = 0;
    }
    vertices->x = beam->start.x - side.x;
    vertices->y = beam->start.y - side.y;
    vertices->z = beam->start.z - side.z;
    vertices->s = texture[1];
    vertices->flag = 0;
    vertices++;
    vertices->x = end.x - side.x;
    vertices->y = end.y - side.y;
    vertices->z = end.z - side.z;
    vertices->s = texture[0];
    vertices->flag = 0;
    vertices++;
    vertices->x = end.x + side.x;
    vertices->y = end.y + side.y;
    vertices->z = end.z + side.z;
    vertices->s = texture[0];
    vertices->flag = 0;
    vertices++;
    vertices->x = beam->start.x + side.x;
    vertices->y = beam->start.y + side.y;
    vertices->z = beam->start.z + side.z;
    vertices->s = texture[1];
    vertices->flag = 0;
    return result;
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 beam_fan_update_spark(BeamEffect *beam) {
    BeamFanSpark *spark;

    ((BeamFanSpark *)(beam + 1))->endPhase += ((BeamFanSpark *)(beam + 1))->endRate * gFrameTimeStep;
    ((BeamFanSpark *)(beam + 1))->startPhase += ((BeamFanSpark *)(beam + 1))->startRate * gFrameTimeStep;
    spark = (BeamFanSpark *)(beam + 1);
    spark->endPhase = math_wrap_two_pi(((BeamFanSpark *)(beam + 1))->endPhase);
    spark->startPhase = math_wrap_two_pi(spark->startPhase);
    spark->endS = spark->endBaseS + spark->endAmplitude * sinf(spark->endPhase);
    spark->startS = spark->startBaseS + spark->startAmplitude * sinf(spark->startPhase);
    spark->remaining = (f32) (spark->remaining - gFrameTimeStep);
    beam->alpha = (s8) (u32) (spark->alphaPerTick * spark->remaining);
    if (spark->remaining > 0.0f) {
        return 1;
    }
    return 0;
}
void beam_fan_create(s32, void *, u8, s32);

void beam_fan_emitter_event(TimedEffect *effect, EffectEvent *event, u8 eventId) {
    BeamFanTimer *child = (BeamFanTimer *)(effect + 1);

    if (eventId == 0x34 && child->key == event->subject.key) {
        beam_fan_create(child->record, child->matrix, effect->eventKey, effect->link.group);
    }
}
