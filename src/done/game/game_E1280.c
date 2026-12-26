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
 * Reviewed source unit: src/game/game_E1280.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

typedef struct GameE1280State {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_1C;
} GameE1280State;

void func_1000FC18(s32, s16, s16, s16, s32);
void func_15147D64(s32, u8);

void func_150B3DD0(void) {
    struct {
        s8 value;
        u8 pad[3];
    } packet;

    func_15147D64(0, 5);
    packet.value = 0;
    func_151494E0(&packet.value, 0x18);
    packet.value = 2;
    func_151494E0(&packet.value, 0x18);
    packet.value = 4;
    func_151494E0(&packet.value, 0x18);
    packet.value = 1;
    func_151494E0(&packet.value, 0x18);
    packet.value = 3;
    func_151494E0(&packet.value, 0x18);
    packet.value = 5;
    func_151494E0(&packet.value, 0x18);
}

void func_150B3E74(GameE1280State *arg0) {
    func_1000FC18(0x221, (s16)(s32)arg0->x, (s16)(s32)arg0->y,
                  (s16)(s32)arg0->z, 0xFA0);
    func_151478F4(arg0);
}
void func_150B3EE8(GameE1280State *arg0) {
    func_1000FC18(0x221, (s16)(s32)arg0->x, (s16)(s32)arg0->y,
                  (s16)(s32)arg0->z, 0xFA0);
    func_15147928(arg0);
}
void *memcpy(void *, const void *, u32);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
s32 D_1000EF40(void *, s32, s32 *, s32, s32, s32, s16 *);

typedef struct {
    GameE3900Spawn copied;
    f32 combined_copy;
    f32 zero_a;
    u8 flag_a;
    f32 combined;
    u8 flag_b;
    f32 zero_b;
    Vec3f position;
    s16 mode;
    s16 subtype;
    s32 number;
    u8 pad6C;
    u8 color;
} GameE1280Packet;

void *func_150B3F5C(GameE3900Spawn *arg0, Vec3f *arg1, s16 color) {
    Vec3f *position = arg1;
    GameE1280Packet packet;
    TrailEffect *result;

    memcpy(&packet, arg0, 0x40);
    packet.flag_a = 0;
    packet.zero_a = 0.0f;
    packet.color = color;
    packet.subtype = 2;
    packet.mode = 0x1F4;
    packet.combined = arg0->field14 + arg0->field18;
    packet.zero_b = 0.0f;
    packet.flag_b = 0;
    packet.combined_copy = packet.combined;
    packet.position = *position;
    packet.number = 9;
    result = func_15147A80(&packet.position, (void *)0x58, 0x24,
                           7, 7, 7, 0, 0, 0, 0xFF, 1);
    if (result != 0) {
        func_1000FA64(0x221, position->x, position->y, position->z, 0x61A8, 0xFA0, 0x258,
                      D_1000EF40, 0, 0, 8, func_150ADA20() & 0x40);
        memcpy(result->data, &packet, 0x58);
    }
    return result;
}
typedef struct GameE1280TimedEntry {
    Vec3f position;
    f32 velocityC;
    f32 velocity10;
    f32 velocity14;
    f32 velocity18;
    u16 state1C;
    s16 life1E;
    u8 alpha20;
    u8 pad21[3];
} GameE1280TimedEntry;

typedef struct GameE1280TimedState {
    Vec3f direction;
    f32 speedC;
    u8 phaseRange10;
    u8 pad11[3];
    f32 widthBase14;
    f32 widthRange18;
    u8 flags1C;
    u8 pad1D[3];
    f32 rate20;
    u8 color24;
    u8 pad25;
    s16 alpha26;
    f32 speed28;
    f32 width2C;
    u8 alphaBase30;
    u8 alphaRange31;
    u8 fadeInCount32;
    u8 fadeInStep33;
    u8 fadeOutCount34;
    u8 fadeOutStep35;
    s16 life36;
    u8 preset38;            // row of D_8009FBF0
    u8 pad39[3];
    f32 spawnRate3C;
    f32 scale40;
    f32 accum44;
    u8 alpha48;
    u8 pad49[3];
    f32 target4C;
    u8 phase50;
    u8 pad51[3];
    f32 spawn54;
} GameE1280TimedState;

typedef struct GameE1280TimedObject {
    u8 pad0[0x10];
    Vec3f position;
    u8 pad1C[2];
    u16 flags1E;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 pad2F[0x25];
    Vec3f output;
    u8 pad60[0x24];
    void *buffers[4];
    GameE1280TimedEntry *entries;
    GameE1280TimedState *state;
} GameE1280TimedObject;

s32 func_150B40E8(GameE1280TimedObject *arg0) {
    GameE1280TimedState *state = arg0->state;
    GameE1280TimedEntry *entries = arg0->entries;
    GameE1280TimedEntry *entry;
    s32 index;
    s32 expired;

    if (arg0->count < 2 && (state->flags1C & 1)) {
        return 0;
    }
    index = arg0->head;
    if (index != arg0->tail) {
        do {
            index--;
            expired = 0;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            entry = (GameE1280TimedEntry *)((u8 *)entries + index * 0x24);
            entry->state1C = 0xFF;
            entry->life1E -= gFrameTicks;
            if (entry->life1E < 0) {
                expired = 1;
            }
            entry->velocity10 += state->speedC * gFrameTimeStep;
            entry->position.x += entry->velocityC * gFrameTimeStep;
            entry->position.y += entry->velocity10 * gFrameTimeStep;
            entry->position.z += entry->velocity14 * gFrameTimeStep;
            entry->velocity18 += state->speed28 * gFrameTimeStep;
            if (expired != 0 && index != arg0->tail) {
                do {
                    arg0->tail = arg0->tail + 1;
                    if (arg0->tail == arg0->capacity) {
                        arg0->tail = 0;
                    }
                    arg0->count--;
                } while (index != arg0->tail);
            }
        } while (index != arg0->tail);
    }
    if (arg0->count > 0) {
        arg0->output = ((GameE1280TimedEntry *)((u8 *)entries + arg0->tail * 0x24))->position;
    } else {
        arg0->output.x = 0.0f;
        arg0->output.y = 0.0f;
        arg0->output.z = 0.0f;
    }
    return 1;
}
f32 func_150ADA68(void);
void func_150B5088(TrailEffect *arg0);

s32 func_150B4294(GameE1280TimedObject *arg0) {
    GameE1280TimedState *state = arg0->state;
    GameE1280TimedEntry *entries = arg0->entries;
    f32 inverse;
    f32 difference;
    f32 step;
    Vec3f direction;
    f32 scale;
    f32 stepDelta;
    f32 scaleDelta;

    state->phase50 += (func_150ADA20() % (state->phaseRange10 + 1)) * gFrameTicks;
    state->target4C = effect_cos_byte(state->phase50 - 0x40) * state->widthRange18 + state->widthBase14;
    state->accum44 += state->rate20 * gFrameTimeStep;
    if (state->accum44 > 1.0f) {
        inverse = 1.0f / state->accum44;
        step = gFrameTimeStep;
        direction = state->direction;
        scale = state->scale40;
        difference = state->target4C - state->scale40;
        stepDelta = gFrameTimeStep * inverse;
        scaleDelta = difference * inverse;
        do {
            state->spawn54 += state->spawnRate3C;
            if (state->spawn54 > 1.0f) {
                func_150B5088((TrailEffect *)arg0);
            }
            entries[arg0->head].position = arg0->position;
            entries[arg0->head].velocityC = direction.x * scale;
            entries[arg0->head].velocity10 = direction.y * scale;
            entries[arg0->head].velocity14 = direction.z * scale;
            entries[arg0->head].velocity18 = state->width2C;
            entries[arg0->head].state1C = 0xFF;
            entries[arg0->head].life1E = state->life36;
            entries[arg0->head].alpha20 = state->alpha48;
            state->alpha48 += state->alphaBase30 + func_150ADA68() * state->alphaRange31;
            entries[arg0->head].velocity10 += state->speedC * step;
            entries[arg0->head].position.x += entries[arg0->head].velocityC * step;
            entries[arg0->head].position.y += entries[arg0->head].velocity10 * step;
            entries[arg0->head].position.z += entries[arg0->head].velocity14 * step;
            arg0->head++;
            if (arg0->head == arg0->capacity) {
                arg0->head = 0;
            }
            arg0->count++;
            if (arg0->head == arg0->tail) {
                arg0->tail++;
                if (arg0->tail == arg0->capacity) {
                    arg0->tail = 0;
                }
                arg0->count--;
            }
            scale += scaleDelta;
            step -= stepDelta;
            state->accum44 -= 1.0f;
        } while (state->accum44 > 1.0f);
        state->scale40 = scale;
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_151D5D60(void **, s16, s32, void **, u8 *);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *func_150B4710(GameE1280TimedObject *arg0, Gfx *gdl, s16 arg2) {
    Vtx_t *vtx;
    GameE1280TimedEntry *records;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    GameE1280TimedState *settings;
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

    if (arg0->count >= 2) {
        func_151D5D60(arg0->buffers, arg2, (arg0->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            camera = &gCameras[arg2].position;
            settings = arg0->state;
            records = arg0->entries;
            flag = 1;
            {
                s32 cursor;

                if (settings->flags1C & 2) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = settings->fadeInCount32;
                    cursor = arg0->tail;
                    do {
                        records[cursor].state1C = value;
                        value += settings->fadeInStep33;
                        // RULE-EXCEPTION: layout, splitting the statement changes the bytes
                        if (++cursor == arg0->capacity) { cursor = 0; }
                    } while (--remaining != 0 && cursor != arg0->head);
                }
                if (settings->flags1C & 4) {
                    s16 remaining;
                    u8 value;

                    value = 0;
                    remaining = settings->fadeOutCount34;
                    cursor = arg0->head - 1;
                    if (cursor < 0) {
                        cursor = arg0->capacity - 1;
                    }
                    do {
                        records[cursor].state1C = value;
                        value += settings->fadeOutStep35;
                        // RULE-EXCEPTION: layout, splitting the statement changes the bytes
                        if (--cursor < 0) { cursor = arg0->capacity - 1; }
                    } while (--remaining != 0 && cursor != arg0->head);
                }
            }
            gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[146], 0, 0, 0, 0, 0x92, 0, 0, &flag, 3);
            gdl = render_set_geometry_mode(gdl, 1, 0x160600);
            gdl = render_set_combine_mode(gdl, 0x4D, &flag);
            gdl = render_set_env_color(gdl, settings->color24, settings->color24, settings->color24, 0xFF, &flag);
            gdl = render_set_other_mode(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (arg0->flags1E & 2) {
                index = arg0->head - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur = arg0->position;
                curTexture = records[index].alpha20;
                curAlpha = (records[index].state1C * settings->alpha26) >> 8;
            } else {
                previous = arg0->head - 1;
                if (previous < 0) {
                    previous = arg0->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                cur = records[previous].position;
                curTexture = records[previous].alpha20;
                curAlpha = (records[previous].state1C * settings->alpha26) >> 8;
            }
            next = records[index].position;
            nextTexture = records[index].alpha20;
            nextAlpha = (records[index].state1C * settings->alpha26) >> 8;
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
                f32 scale = records[index].velocity18 / sqrtf(lengthSquared);
                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->ob[0] = cur.x + normal.x;
            vtx->ob[1] = cur.y + normal.y;
            vtx->ob[2] = cur.z + normal.z;
            vtx->tc[0] = records[index].alpha20 << 6;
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
            vtx->tc[0] = records[index].alpha20 << 6;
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
                    f32 scale = records[index].velocity18 / sqrtf(lengthSquared);
                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->ob[0] = next.x + normal.x;
                vtx->ob[1] = next.y + normal.y;
                vtx->ob[2] = next.z + normal.z;
                vtx->tc[0] = records[index].alpha20 << 6;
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
                vtx->tc[0] = records[index].alpha20 << 6;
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
                    index = arg0->capacity - 1;
                }
                cur = records[previous].position;
                next = records[index].position;
                curTexture = nextTexture;
                nextTexture = records[index].alpha20;
                nextAlpha = (records[index].state1C * settings->alpha26) >> 8;
            } while (previous != arg0->tail);
        }
    }
    return gdl;
}
void func_150B5060(TrailEffect *arg0) {
    GameE1280State *temp_v0;

    temp_v0 = arg0->data;
    arg0->updateCallback2 = 0;
    arg0->flags = (u16)(arg0->flags & 0xFFFD);
    temp_v0->unk_1C |= 1;
}
f32 func_150ADA68(void);

typedef struct GameE1280TrailHeader {
    Vec3f position;
    s16 life;
    u16 flags;
    s32 callbackSet;
    u8 unused14;
    u8 capacity;
    u8 unused16[6];
} GameE1280TrailHeader;

typedef struct GameE1280TrailParameters {
    f32 width;
    Vec3f velocity;
    f32 gravity;
    u8 unused14[4];
    u8 flags;
    u8 texture;
    u8 intensity;
    u8 alpha;
    u8 unused1C[4];
} GameE1280TrailParameters;

typedef struct GameE1280TrailStyle {
    s32 renderFlags;
    s32 geometrySet;
    s32 geometryClear;
    s32 renderMode;
    s32 combineMode;
    s32 renderFlags2;
    s32 renderFlags3;
    s8 colorMode;
    s8 alphaMode;
    u8 padding[2];
} GameE1280TrailStyle;

typedef struct GameE1280TrailPreset {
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
} GameE1280TrailPreset;

/* The one trail preset: func_150B5088 takes the row of the effect's state byte 0x38, which the reader does not
 * bound; one row is what fits before the object's end.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const GameE1280TrailPreset D_8009FBF0[1] = { { 5.0f, 2.0f, 3.0f, 20.0f, 20.0f, 1.7f, 0.605f, 70, 0, 4, 3 } };

void func_150B5088(TrailEffect *arg0) {
    GameE1280TrailStyle style;
    GameE1280TimedState *state;
    GameE1280TrailHeader header;
    GameE1280TrailParameters parameters;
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
    const GameE1280TrailPreset *preset;

    state = arg0->data;
    preset = &D_8009FBF0[state->preset38];
    style.renderFlags = 0;
    style.geometrySet = 1;
    style.geometryClear = 0x160600;
    style.renderMode = 3;
    style.combineMode = 0x10;
    style.renderFlags2 = 0x80;
    style.renderFlags3 = 0x20;
    style.colorMode = 0;
    style.alphaMode = 9;
    header.flags = 1;
    parameters.texture = 6;
    parameters.intensity = state->color24;
    parameters.flags = 8;
    parameters.alpha = (s8)state->alpha26;
    header.position = arg0->position;
    do {
        speed = func_150ADA68() * preset->speedRange + preset->speed;
        angle1 = func_150ADA20() % 256;
        angle2 = func_150ADA20() % 256;
        cosine1 = effect_cos_byte(angle1 - 0x40);
        sine1 = effect_cos_byte(angle1);
        cosine2 = effect_cos_byte(angle2 - 0x40);
        sine2 = effect_cos_byte(angle2);
        x = state->direction.x + preset->radius * sine2 * cosine1;
        y = state->direction.y - preset->radius * cosine2;
        z = state->direction.z + preset->radius * sine2 * sine1;
        header.capacity = func_150ADA20() % (u32)(preset->capacityRange + 1) + preset->capacity;
        header.life = func_150ADA20() % (u32)(preset->lifeRange + 1) + preset->life;
        parameters.width = func_150ADA68() * preset->widthRange + preset->width;
        parameters.gravity = func_150ADA68() * preset->gravityRange + preset->gravity;
        parameters.velocity.x = speed * x;
        parameters.velocity.y = speed * y;
        parameters.velocity.z = speed * z;
        func_15147DA0(&header, &parameters, 0, 1, 7, 0, 0, 0, 0, 0, 0,
                     &style, 0, arg0->unk_0C, arg0->link.group);
        state->spawn54 -= 1.0f;
    } while (state->spawn54 > 1.0f);
}
void func_150B538C(TrailEffect *arg0, s32 arg1, u8 arg2) {
    if (arg2 == 5) {
        func_150B5060(arg0);
    }
}
