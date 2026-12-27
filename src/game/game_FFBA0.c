#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_FFBA0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_child_chain_render_lists.md
 */

/* Call context: beam_fan_create: unique active declaration in the allowed source */
void beam_fan_create(s32, void *, u8, s32);

typedef struct GameFFBA0Timer {
    s32 arg;
    s32 baseDelay;
    s32 delayRange;
    s32 countdown;
    u8 data[0x40];
    u8 flags;               // bit 0: count down
    u8 key;
} GameFFBA0Timer;

void beam_fan_emitter_update(TimedEffect *arg0) {
    GameFFBA0Timer *state = (GameFFBA0Timer *)(arg0 + 1);

    if (((GameFFBA0Timer *)(arg0 + 1))->flags & 1) {
        if ((state->countdown -= gFrameTicks) < 0) {
            beam_fan_create(state->arg, state->data, arg0->unk_0C, arg0->link.group);
            state->countdown = state->baseDelay + (random_u32() % (u32)(state->delayRange + 1));
        }
    }
}
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

void beam_fan_create(s32 arg0, void *arg1, u8 arg2, s32 group) {
    u8 packet[0x60];
    u8 *object;

    *(s32 *)(packet + 0) = arg0;
    *(f32 *)(packet + 4) = (2.0f * random_fraction()) * 3.1415927f;
    *(f32 *)(packet + 8) = (random_fraction() * 0.4f) + 0.3f;
    *(f32 *)(packet + 0xC) = 1.0f / *(f32 *)(packet + 8);
    *(f32 *)(packet + 0x10) = (random_fraction() * 0.13000001f) + 0.3f;
    if (random_u32() & 1) {
        *(f32 *)(packet + 0x10) = -*(f32 *)(packet + 0x10);
    }
    *(f32 *)(packet + 0x14) = 0.0f;
    *(f32 *)(packet + 0x18) = 0.0f;
    memcpy(packet + 0x1C, arg1, 0x40);
    {
        const u8 choices[9] = { 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00 };

        object = (u8 *)choices + (((random_u32() % 3U) & 0xFF) * 3);
        packet[0x5C] = object[0];
        packet[0x5D] = object[1];
        packet[0x5E] = object[2];
    }
    object = timer_callback_object_create((s16)((random_u32() % 101U) + 0x64), -1,
                           0x32, -1, 1, 0, 0x60, arg2, group);
    if (object != 0) {
        memcpy(object + 0x28, packet, 0x60);
    }
}
void math_polar_to_xz(f32, f32, f32 *, f32 *);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

typedef struct GameFFBA0Emitter {
    s16 *record;
    f32 angle;
    f32 rate;
    f32 fade;
    f32 spin;
    f32 counter;
    f32 age;
    u8 matrix[0x40];
    u8 color[3];
} GameFFBA0Emitter;

typedef struct GameFFBA0Spark {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 field10;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
} GameFFBA0Spark;

void beam_fan_update(TimedEffect *arg0) {
    GameFFBA0Emitter *emitter = (GameFFBA0Emitter *)(arg0 + 1);
    BeamEffectParams spawn;
    s16 *record;
    GameFFBA0Spark spark;

    emitter->counter += emitter->rate * gFrameTimeStep;
    emitter->age += gFrameTimeStep;
    if (emitter->counter > 1.0f) {
        f32 point[3];

        record = emitter->record;
        spark.field2C = 9.0f;
        spark.field18 = 0.0f;
        spark.field1C = 0.0f;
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
            spark.field28 = 22.0f - emitter->age;
            if (spark.field28 > 0.0f) {
                BeamEffect *result;

                math_polar_to_xz(emitter->angle, record[3], &point[0], &point[2]);
                point[1] = record[4];
                matrix_transform_point(emitter->matrix, point[0], point[1], point[2],
                              &spawn.unk_28.x, &spawn.unk_28.y, &spawn.unk_28.z);
                spawn.width = random_fraction() * 25.0f + 50.0f;
                spark.field0 = spark.field8 = random_fraction() * 1024.0f + -2560.0f + 2048.0f;
                spark.fieldC = random_fraction() * 1024.0f + 1536.0f + 2048.0f;
                spark.field4 = spark.fieldC;
                spark.field10 = random_fraction() * 768.0f + 768.0f;
                spark.field14 = random_fraction() * 768.0f + 768.0f;
                spark.field20 = (random_fraction() * 80.0f + 50.0f) * 0.001f;
                spark.field24 = (random_fraction() * 80.0f + 50.0f) * 0.001f;
                spawn.alpha = spark.field2C * spark.field28;
                result = beam_effect_create_with_colors(&spawn, &gBeamDefaultColors, 0, 0x26, 0, 0x1F, 0, 0, 0, 0x30,
                                       arg0->unk_0C, arg0->link.group);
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
typedef struct GameFFBA0BeamVertex {
    s16 x;
    s16 y;
    s16 z;
    s16 flag;
    s16 s;
    s16 t;
    u8 color[4];
} GameFFBA0BeamVertex;

void vector_cross(f32 *, f32 *, f32 *);
Vec3f *camera_get_position(s32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct GameFFBA0Beam {
    u8 pad0[0x2C];
    f32 width;
    u8 pad30[4];
    Vec3f start;
    Vec3f end;
    u8 pad4C[0x74];
    u8 vertexTemplate[0x40];
    u8 *buffers[4];
    f32 texture[2];
} GameFFBA0Beam;

void *func_150D2D6C(GameFFBA0Beam *arg0, s16 arg1) {
    GameFFBA0BeamVertex *vertices;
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

    double_buffer_get(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            memcpy(arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    texture = arg0->texture;
    camera = camera_get_position(arg1);
    delta.x = arg0->end.x - arg0->start.x;
    delta.y = arg0->end.y - arg0->start.y;
    delta.z = arg0->end.z - arg0->start.z;
    end.x = arg0->start.x + delta.x;
    end.y = arg0->start.y + delta.y;
    end.z = arg0->start.z + delta.z;
    middle.x = arg0->start.x + delta.x * 0.5f;
    middle.y = arg0->start.y + delta.y * 0.5f;
    middle.z = arg0->start.z + delta.z * 0.5f;
    view.x = middle.x - camera->x;
    view.y = middle.y - camera->y;
    view.z = middle.z - camera->z;
    vector_cross(&delta.x, &view.x, &side.x);
    lengthSquared = side.x * side.x + side.y * side.y + side.z * side.z;
    if (lengthSquared != 0.0f) {
        f32 scale = arg0->width / sqrtf(lengthSquared);

        side.x = side.x * scale;
        side.y = side.y * scale;
        side.z = side.z * scale;
    } else {
        side.x = 0;
        side.y = 0;
        side.z = 0;
    }
    vertices->x = arg0->start.x - side.x;
    vertices->y = arg0->start.y - side.y;
    vertices->z = arg0->start.z - side.z;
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
    vertices->x = arg0->start.x + side.x;
    vertices->y = arg0->start.y + side.y;
    vertices->z = arg0->start.z + side.z;
    vertices->s = texture[1];
    vertices->flag = 0;
    return result;
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 func_150D317C(BeamEffect *arg0) {
    GameFFBA0Spark *temp_s0;

    ((GameFFBA0Spark *)(arg0 + 1))->field18 += ((GameFFBA0Spark *)(arg0 + 1))->field20 * gFrameTimeStep;
    ((GameFFBA0Spark *)(arg0 + 1))->field1C += ((GameFFBA0Spark *)(arg0 + 1))->field24 * gFrameTimeStep;
    temp_s0 = (GameFFBA0Spark *)(arg0 + 1);
    temp_s0->field18 = math_wrap_two_pi(((GameFFBA0Spark *)(arg0 + 1))->field18);
    temp_s0->field1C = math_wrap_two_pi(temp_s0->field1C);
    temp_s0->field0 = temp_s0->field8 + temp_s0->field10 * sinf(temp_s0->field18);
    temp_s0->field4 = temp_s0->fieldC + temp_s0->field14 * sinf(temp_s0->field1C);
    temp_s0->field28 = (f32) (temp_s0->field28 - gFrameTimeStep);
    arg0->alpha = (s8) (u32) (temp_s0->field2C * temp_s0->field28);
    if (temp_s0->field28 > 0.0f) {
        return 1;
    }
    return 0;
}
void beam_fan_create(s32, void *, u8, s32);

void beam_fan_emitter_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    GameFFBA0Timer *child = (GameFFBA0Timer *)(arg0 + 1);

    if (arg2 == 0x34 && child->key == arg1->subject.key) {
        beam_fan_create(child->arg, child->data, arg0->unk_0C, arg0->link.group);
    }
}
