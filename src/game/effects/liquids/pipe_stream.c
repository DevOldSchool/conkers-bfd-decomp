#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/pipe_stream.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

typedef struct PipeStreamFields {
    u8 unk_0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 flags;  // The stop handler uses this byte of the payload.
} PipeStreamFields;

void sound_stop_dynamic_at(s32, s16, s16, s16, s32);
void trail_effect_send_event(s32, u8);

void pipe_stream_stop_all(void) {
    struct {
        s8 id;
        u8 unk_1[3];
    } packet;

    trail_effect_send_event(0, 5);
    packet.id = 0;
    timed_effect_send_event(&packet.id, 0x18);
    packet.id = 2;
    timed_effect_send_event(&packet.id, 0x18);
    packet.id = 4;
    timed_effect_send_event(&packet.id, 0x18);
    packet.id = 1;
    timed_effect_send_event(&packet.id, 0x18);
    packet.id = 3;
    timed_effect_send_event(&packet.id, 0x18);
    packet.id = 5;
    timed_effect_send_event(&packet.id, 0x18);
}

void pipe_stream_free_later(PipeStreamFields *trail) {
    sound_stop_dynamic_at(0x221, (s16)(s32)trail->x, (s16)(s32)trail->y,
                  (s16)(s32)trail->z, 0xFA0);
    trail_effect_free_later(trail);
}
void pipe_stream_free(PipeStreamFields *trail) {
    sound_stop_dynamic_at(0x221, (s16)(s32)trail->x, (s16)(s32)trail->y,
                  (s16)(s32)trail->z, 0xFA0);
    trail_effect_free(trail);
}
void *memcpy(void *, const void *, u32);
struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);
s32 sound_callback_stop_when_silent_runtime(void *, s32, s32 *, s32, s32, s32, s16 *);

typedef struct {
    PipeStreamParams copied;
    f32 scale;
    f32 pointAccumulator;
    u8 textureS;
    f32 targetScale;
    u8 phase;
    f32 childAccumulator;
} PipeStreamPayload;

void *pipe_stream_create(PipeStreamParams *settings, Vec3f *origin, s16 capacity) {
    TrailEffectParams params;
    PipeStreamPayload packet;
    TrailEffect *result;
    Vec3f *position = origin;

    memcpy(&packet, settings, sizeof(*settings));
    packet.textureS = 0;
    packet.pointAccumulator = 0.0f;
    params.capacity = capacity;
    params.flags = 2;
    params.timer = 0x1F4;
    packet.targetScale = settings->scaleBase + settings->scaleRange;
    packet.childAccumulator = 0.0f;
    packet.phase = 0;
    packet.scale = packet.targetScale;
    params.position = *position;
    params.callbackSet = 9;
    result = trail_effect_create(&params, sizeof(packet), 0x24, 7, 7, 7, 0, 0, NULL, 0xFF, 1);
    if (result != NULL) {
        sound_start_dynamic(0x221, position->x, position->y, position->z, 0x61A8, 0xFA0, 0x258,
                      sound_callback_stop_when_silent_runtime, 0, 0, 8, random_u32() & 0x40);
        memcpy(result->data, &packet, sizeof(packet));
    }
    return result;
}
typedef struct PipeStreamPoint {
    Vec3f position;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 halfWidth;
    u16 alphaWeight;
    s16 life;
    u8 textureS;
    u8 unk_21[3];
} PipeStreamPoint;

typedef struct PipeStreamState {
    Vec3f direction;
    f32 gravity;
    u8 phaseRange;
    u8 unk_11[3];
    f32 scaleBase;
    f32 scaleRange;
    u8 flags;
    u8 unk_1D[3];
    f32 pointRate;
    u8 intensity;
    u8 unk_25;
    s16 alpha;
    f32 widthRate;
    f32 halfWidth;
    u8 textureStepBase;
    u8 textureStepRange;
    u8 tailFadeCount;
    u8 tailFadeStep;
    u8 headFadeCount;
    u8 headFadeStep;
    s16 pointLife;
    u8 childPreset;            // row of gPipeStreamChildPresets
    u8 unk_39[3];
    f32 childRate;
    f32 scale;
    f32 pointAccumulator;
    u8 textureS;
    u8 unk_49[3];
    f32 targetScale;
    u8 phase;
    u8 unk_51[3];
    f32 childAccumulator;
} PipeStreamState;

typedef struct PipeStreamTrail {
    u8 unk_0[0x10];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x25];
    Vec3f lightPosition;
    u8 unk_60[0x24];
    void *buffers[4];
    PipeStreamPoint *entries;
    PipeStreamState *state;
} PipeStreamTrail;

s32 pipe_stream_update_points(PipeStreamTrail *trail) {
    PipeStreamState *state = trail->state;
    PipeStreamPoint *entries = trail->entries;
    PipeStreamPoint *entry;
    s32 index;
    s32 expired;

    if (trail->count < 2 && (state->flags & 1)) {
        return 0;
    }
    index = trail->head;
    if (index != trail->tail) {
        do {
            index--;
            expired = 0;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            entry = (PipeStreamPoint *)((u8 *)entries + index * 0x24);
            entry->alphaWeight = 0xFF;
            entry->life -= gFrameTicks;
            if (entry->life < 0) {
                expired = 1;
            }
            entry->velocityY += state->gravity * gFrameTimeStep;
            entry->position.x += entry->velocityX * gFrameTimeStep;
            entry->position.y += entry->velocityY * gFrameTimeStep;
            entry->position.z += entry->velocityZ * gFrameTimeStep;
            entry->halfWidth += state->widthRate * gFrameTimeStep;
            if (expired != 0 && index != trail->tail) {
                do {
                    trail->tail = trail->tail + 1;
                    if (trail->tail == trail->capacity) {
                        trail->tail = 0;
                    }
                    trail->count--;
                } while (index != trail->tail);
            }
        } while (index != trail->tail);
    }
    if (trail->count > 0) {
        trail->lightPosition = ((PipeStreamPoint *)((u8 *)entries + trail->tail * 0x24))->position;
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    return 1;
}
f32 random_fraction(void);
void pipe_stream_emit_child_trails(TrailEffect *arg0);

s32 pipe_stream_emit_points(PipeStreamTrail *trail) {
    PipeStreamState *state = trail->state;
    PipeStreamPoint *entries = trail->entries;
    f32 inverse;
    f32 difference;
    f32 step;
    Vec3f direction;
    f32 scale;
    f32 stepDelta;
    f32 scaleDelta;

    state->phase += (random_u32() % (state->phaseRange + 1)) * gFrameTicks;
    state->targetScale = effect_cos_byte(state->phase - 0x40) * state->scaleRange + state->scaleBase;
    state->pointAccumulator += state->pointRate * gFrameTimeStep;
    if (state->pointAccumulator > 1.0f) {
        inverse = 1.0f / state->pointAccumulator;
        step = gFrameTimeStep;
        direction = state->direction;
        scale = state->scale;
        difference = state->targetScale - state->scale;
        stepDelta = gFrameTimeStep * inverse;
        scaleDelta = difference * inverse;
        do {
            state->childAccumulator += state->childRate;
            if (state->childAccumulator > 1.0f) {
                pipe_stream_emit_child_trails((TrailEffect *)trail);
            }
            entries[trail->head].position = trail->position;
            entries[trail->head].velocityX = direction.x * scale;
            entries[trail->head].velocityY = direction.y * scale;
            entries[trail->head].velocityZ = direction.z * scale;
            entries[trail->head].halfWidth = state->halfWidth;
            entries[trail->head].alphaWeight = 0xFF;
            entries[trail->head].life = state->pointLife;
            entries[trail->head].textureS = state->textureS;
            state->textureS += state->textureStepBase + random_fraction() * state->textureStepRange;
            entries[trail->head].velocityY += state->gravity * step;
            entries[trail->head].position.x += entries[trail->head].velocityX * step;
            entries[trail->head].position.y += entries[trail->head].velocityY * step;
            entries[trail->head].position.z += entries[trail->head].velocityZ * step;
            trail->head++;
            if (trail->head == trail->capacity) {
                trail->head = 0;
            }
            trail->count++;
            if (trail->head == trail->tail) {
                trail->tail++;
                if (trail->tail == trail->capacity) {
                    trail->tail = 0;
                }
                trail->count--;
            }
            scale += scaleDelta;
            step -= stepDelta;
            state->pointAccumulator -= 1.0f;
        } while (state->pointAccumulator > 1.0f);
        state->scale = scale;
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void double_buffer_get(void **, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *pipe_stream_draw(PipeStreamTrail *trail, Gfx *gdl, s16 view) {
    Vtx_t *vtx;
    PipeStreamPoint *records;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    PipeStreamState *settings;
    Vec3f *camera;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 lengthSquared;
    u8 nextTexture;
    u8 curTexture;
    s16 nextAlpha;
    s16 curAlpha;
    u8 flag;

    if (trail->count >= 2) {
        double_buffer_get(trail->buffers, view, (trail->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = &gCameras[view].position;
            settings = trail->state;
            records = trail->entries;
            flag = 1;
            {
                s32 cursor;

                if (settings->flags & 2) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = settings->tailFadeCount;
                    cursor = trail->tail;
                    do {
                        records[cursor].alphaWeight = value;
                        value += settings->tailFadeStep;
                        // RULE-EXCEPTION: layout, splitting the statement changes the bytes
                        if (++cursor == trail->capacity) { cursor = 0; }
                    } while (--remaining != 0 && cursor != trail->head);
                }
                if (settings->flags & 4) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = settings->headFadeCount;
                    cursor = trail->head - 1;
                    if (cursor < 0) {
                        cursor = trail->capacity - 1;
                    }
                    do {
                        records[cursor].alphaWeight = value;
                        value += settings->headFadeStep;
                        // RULE-EXCEPTION: layout, splitting the statement changes the bytes
                        if (--cursor < 0) { cursor = trail->capacity - 1; }
                    } while (--remaining != 0 && cursor != trail->head);
                }
            }
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[146], 0, 0, 0, 0, 0x92, 0, 0, &flag, 3);
            gdl = render_set_geometry_mode(gdl, 1, 0x160600);
            gdl = render_set_combine_mode(gdl, 0x4D, &flag);
            gdl = render_set_env_color(gdl, settings->intensity, settings->intensity, settings->intensity, 0xFF,
                                       &flag);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (trail->flags & 2) {
                index = trail->head - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = trail->position;
                curTexture = records[index].textureS;
                curAlpha = (records[index].alphaWeight * settings->alpha) >> 8;
            } else {
                previous = trail->head - 1;
                if (previous < 0) {
                    previous = trail->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = records[previous].position;
                curTexture = records[previous].textureS;
                curAlpha = (records[previous].alphaWeight * settings->alpha) >> 8;
            }
            next = records[index].position;
            nextTexture = records[index].textureS;
            nextAlpha = (records[index].alphaWeight * settings->alpha) >> 8;
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
            if (lengthSquared == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                f32 scale = records[index].halfWidth / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = records[index].textureS << 6;
            vtx->tc[1] = 0x43C0;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = cur.x - normal.x;
            vtx->ob[1] = cur.y - normal.y;
            vtx->ob[2] = cur.z - normal.z;
            vtx->tc[0] = records[index].textureS << 6;
            vtx->tc[1] = 0x4000;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = curAlpha;
            vtx->flag = 0;
            vtx++;
            do {
                delta.x = cur.x - next.x;
                delta.y = cur.y - next.y;
                delta.z = cur.z - next.z;
                toCamera.x = next.x - camera->x;
                toCamera.y = next.y - camera->y;
                toCamera.z = next.z - camera->z;
                normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
                normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
                normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
                lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
                if (lengthSquared == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    f32 scale = records[index].halfWidth / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = records[index].textureS << 6;
                vtx->tc[1] = 0x43C0;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - normal.x;
                vtx->ob[1] = next.y - normal.y;
                vtx->ob[2] = next.z - normal.z;
                vtx->tc[0] = records[index].textureS << 6;
                vtx->tc[1] = 0x4000;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = nextAlpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (curTexture < nextTexture) {
                    memcpy(vtx, vtx - 2, 0x20);
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[0] -= 0x4000;
                    vtx++;
                }
                previous = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = records[previous].position;
                next = records[index].position;
                curTexture = nextTexture;
                nextTexture = records[index].textureS;
                nextAlpha = (records[index].alphaWeight * settings->alpha) >> 8;
            } while (previous != trail->tail);
        }
    }
    return gdl;
}
void pipe_stream_stop_emission(TrailEffect *trail) {
    PipeStreamFields *state;

    state = trail->data;
    trail->updateCallback2 = 0;
    trail->flags = (u16)(trail->flags & 0xFFFD);
    state->flags |= 1;
}
f32 random_fraction(void);

typedef struct PipeStreamChildPreset {
    f32 radius;
    f32 speed;
    f32 speedRange;
    f32 width;
    f32 widthRange;
    f32 gravity;
    f32 gravityRange;
    s16 life;
    s16 lifeRange;
    s16 capacity;
    s16 capacityRange;
} PipeStreamChildPreset;

/* pipe_stream_emit_child_trails reads the preset index at payload offset 0x38.
 * It leaves the index unchecked. One record fits before the end of the object.
 * See docs/evidence/data-layout/game_rodata_tables.md.
 */
const PipeStreamChildPreset gPipeStreamChildPresets[1] = { { 5.0f, 2.0f, 3.0f, 20.0f, 20.0f, 1.7f, 0.605f, 70, 0, 4,
    3 } };

void pipe_stream_emit_child_trails(TrailEffect *trail) {
    TrailRenderParams style;
    PipeStreamState *state;
    TrailEffectParams header;
    TrailMotionParams parameters;
    f32 x;
    f32 y;
    f32 z;
    f32 speed;
    f32 cosine1;
    f32 sine1;
    f32 cosine2;
    f32 sine2;
    u8 angle1;
    u8 angle2;
    const PipeStreamChildPreset *preset;

    state = trail->data;
    preset = &gPipeStreamChildPresets[state->childPreset];
    style.renderFlags = 0;
    style.geometrySet = 1;
    style.geometryClear = 0x160600;
    style.renderMode = 3;
    style.combineMode = 0x10;
    style.renderFlags2 = 0x80;
    style.renderFlags3 = 0x20;
    style.primMode = 0;
    style.envMode = 9;
    header.flags = 1;
    parameters.texture = 6;
    parameters.intensity = state->intensity;
    parameters.flags = 8;
    parameters.alpha = (s8)state->alpha;
    header.position = trail->position;
    do {
        speed = random_fraction() * preset->speedRange + preset->speed;
        angle1 = random_u32() % 256;
        angle2 = random_u32() % 256;
        cosine1 = effect_cos_byte(angle1 - 0x40);
        sine1 = effect_cos_byte(angle1);
        cosine2 = effect_cos_byte(angle2 - 0x40);
        sine2 = effect_cos_byte(angle2);
        x = state->direction.x + preset->radius * sine2 * cosine1;
        y = state->direction.y - preset->radius * cosine2;
        z = state->direction.z + preset->radius * sine2 * sine1;
        header.capacity = random_u32() % (u32)(preset->capacityRange + 1) + preset->capacity;
        header.timer = random_u32() % (u32)(preset->lifeRange + 1) + preset->life;
        parameters.width = random_fraction() * preset->widthRange + preset->width;
        parameters.gravity = random_fraction() * preset->gravityRange + preset->gravity;
        parameters.velocity.x = speed * x;
        parameters.velocity.y = speed * y;
        parameters.velocity.z = speed * z;
        trail_effect_create_with_motion(&header, &parameters, 0, 1, 7, 0, 0, 0, 0, 0, 0,
                     &style, 0, trail->eventKey, trail->link.group);
        state->childAccumulator -= 1.0f;
    } while (state->childAccumulator > 1.0f);
}
void pipe_stream_event(TrailEffect *trail, s32 message, u8 eventType) {
    if (eventType == 5) {
        pipe_stream_stop_emission(trail);
    }
}
