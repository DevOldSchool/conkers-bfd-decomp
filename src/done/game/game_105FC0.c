#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_105FC0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_particle_emitter_groups.md
 */

/* The payload of a trail with a sound. */
typedef struct Game105FC0SoundPayload {
    u8 unk_00[0x30];
    u16 sound;
} Game105FC0SoundPayload;

void func_150DA484(struct TrailEffect *);
void sound_stop(s32 arg0, u16 arg1);
void func_15145740(void *arg0, void *arg1, void *arg2, void *arg3, f32 arg4);

void func_150D8B10(struct127 *arg0, Vec3f *arg1) {
    arg1->x = arg0->x_position;
    arg1->y = (arg0->y_position + 20.0f);
    arg1->z = arg0->z_position;
}

void func_150D8B3C(void *arg0, void *arg1) {
    Vec3f first;
    Vec3f second;
    func_15145740(arg0, &first, &second, arg1,
                  (D_800BE616 != 0) ? 0.84000003f : 1.1520001f);
}
typedef struct Game105FC0Spawn {
    Vec3f position;
    s16 life;
    s16 count;
    s32 callbackSet;
    s8 updateCallback3;
    s8 capacity;
    s32 flags;
} Game105FC0Spawn;
typedef struct Game105FC0Payload {
    void *owner;
    u8 kind;
    Vec3f first;
    Vec3f second;
    Vec3f velocity;
    f32 value2C;
    s16 sound;
    f32 value34;
    f32 value38;
    f32 length;
    Vec3f offset;
    u8 flags;
    s8 timer;
} Game105FC0Payload;
void func_1000D96C(s32, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
void func_150D8B3C(void *, void *);
void *func_15147A80(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
s32 guRandom(void);

void func_150D8B88(struct127 *owner) {
    Game105FC0Spawn spawn;
    TrailEffect *object;
    Game105FC0Payload payload;
    Vec3f position;
    struct126 *entity;

    if (owner->extension != 0) {
        if (gLevel == LEVEL_W2_BOILERROOM) {
            func_1000D96C(0xA, 0x37, 0);
        }
        func_150D8B10(owner, &spawn.position);
        payload.timer = 0;
        payload.flags = 1;
        payload.owner = owner;
        payload.kind = owner->unique_id;
        position = spawn.position;
        payload.first = position;
        payload.second = position;
        func_150D8B3C(owner, &payload.velocity);
        payload.length = 0.017241f;
        payload.sound = sound_play((guRandom() % 2) + 0x1B6, 0x7FFFU, 0, 0, 0, 0, 0, 0, 500, 5000);
        payload.value34 = 0.0f;
        payload.value2C = 0.0f;
        payload.offset.x = 0.0f;
        payload.offset.y = 0.0f;
        payload.offset.z = 0.0f;
        payload.value38 = -16384.0f;
        entity = owner->extension;
        if (entity != 0 && entity->computerControlled != 0) {
            payload.flags &= 0xFFFE;
        }
        spawn.capacity = 0x32;
        spawn.life = 0x12C;
        spawn.count = 0x36;
        spawn.callbackSet = 2;
        spawn.updateCallback3 = 5;
        spawn.flags = 0;
        object = func_15147A80(&spawn, (void *)0x50, 0x24, 0xE, 1, 0x11, 3, 0xFF, 0, 0xFF, 1);
        if (object != 0) {
            memcpy(object->data, &payload, 0x50U);
        }
    }
}


void func_150D8D84(Vec3f *arg0, Vec3f *arg1, f32 arg2) {
    Vec3f sp4;

    sp4 = *arg1;
    arg1->y += -1.9120001f * arg2;
    arg0->x += sp4.x * arg2;
    arg0->y += (sp4.y * arg2) + (-0.95600003f * arg2 * arg2);
    arg0->z += sp4.z * arg2;
}
void func_150D8E1C(TrailEffect *arg0) {
    arg0->updateCallback2 = 0;
    arg0->flags &= 0xFFFD;
    arg0->flags |= 8;
    arg0->flags |= 1;
    arg0->timer = 0x28;
}
typedef struct Game105FC0Sub {
    u8 unk_0[0x78];
    u8 unk_78;
    u8 unk_79[0x11];
    u16 unk_8A;
    u8 unk_8C[0x11E];
    s16 count;
} Game105FC0Sub;

typedef struct Game105FC0Owner {
    s32 interactionState;
    u8 id[0x10];
    Vec3f position;
    u8 unk_20[0x1B];
    u8 uniqueId;
    u8 unk_3C[0x18E];
    u8 health;
    u8 unk_1CB[0x151];
    Game105FC0Sub *sub;
} Game105FC0Owner;

typedef struct Game105FC0Timer {
    Game105FC0Owner *owner;
    u8 pad4[0x2C];
    u16 sound;
    u8 pad32[6];
    f32 phase;
    u8 unk_3C[4];
    f32 unk_40;
    f32 unk_44;
    f32 unk_48;
    u8 unk_4C;
    s8 count;
} Game105FC0Timer;

typedef struct Game105FC0State {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[3];
    Vec3f origin;
    u8 pad1C[2];
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 mode;
    s8 stop;
    s8 current;
    u8 pad2F[0x25];
    Vec3f position;
    u8 pad60[0x34];
    u8 *samples;
    Game105FC0Timer *timer;
} Game105FC0State;

typedef struct Game105FC0TrailRecord {
    Vec3f position;
    Vec3f velocity;
    f32 length;
    u8 alpha;
    u8 pad1D[3];
    f32 texture;
} Game105FC0TrailRecord;

s32 func_150D8E4C(Game105FC0State *arg0) {
    Game105FC0Timer *timer;
    Game105FC0TrailRecord *samples;

    timer = arg0->timer;
    samples = (Game105FC0TrailRecord *)arg0->samples;
    if ((arg0->mode < 2) && (arg0->flags & 8)) {
        return 0;
    } else {
        s32 index = arg0->current;

        while (index != arg0->stop) {
            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            func_150D8D84(&samples[index].position, &samples[index].velocity, gFrameTimeStep);
        }
    }
    if (arg0->mode > 0) {
        arg0->position = samples[arg0->stop].position;
    } else {
        arg0->position.x = 0.0f;
        arg0->position.y = 0.0f;
        arg0->position.z = 0.0f;
    }
    timer->count += gFrameTicks;
    if (timer->count >= 0x3D) {
        if (timer->owner != NULL && timer->owner->sub != NULL) {
            timer->owner->sub->count += 1;
        }
        timer->count = 0;
    }
    return 1;
}
s32 func_150D8FAC(Game105FC0State *arg0) {
    Game105FC0Payload *data = (Game105FC0Payload *)arg0->timer;
    Game105FC0TrailRecord *samples = (Game105FC0TrailRecord *)arg0->samples;
    Game105FC0Owner *owner = data->owner;
    Vec3f position;
    Vec3f velocity;

    // RULE-EXCEPTION: redundant test, u8 <= 0 is the reference's bgtzl at 0x150D900C; == 0 scores 200 (bnezl)
    if (owner->sub->unk_78 != 3 || owner->health <= 0) {
        func_150D8E1C((TrailEffect *)arg0);
    }
    // RULE-EXCEPTION: operand order, 0x150D9028 lbu t8,0x4(s1) loads data->kind before owner->uniqueId; data->kind first scores 20
    if (owner->interactionState == 0 || owner->uniqueId != data->kind) {
        return 0;
    }
    func_150D8B10((struct127 *)owner, &position);
    func_150D8B3C(owner, &velocity);
    arg0->origin = position;
    if (data->flags & 1) {
        // RULE-EXCEPTION: once-used copy, flags shifts temporaries from 0x150D8FF8 (lw t6,0x31C(s2)); the inline test scores 704, an unused u16 565
        u16 flags = owner->sub->unk_8A;

        if (flags & 0x2000) {
            data->length += 0.001379f * gFrameTimeStep;
            if (data->length > 0.042931f) {
                data->length = 0.042931f;
            }
        } else {
            data->length -= 0.001379f * gFrameTimeStep;
            if (data->length < 0.017241f) {
                data->length = 0.017241f;
            }
        }
    }
    data->value34 += 0.38000003f * gFrameTimeStep;
    if (data->value34 > 1.0f) {
        f32 time;
        f32 inv;
        f32 step;
        Vec3f deltaPos;
        Vec3f deltaVel;
        Vec3f curPos;
        Vec3f curVel;
        Vec3f posStep;
        Vec3f velStep;

        time = data->value2C + gFrameTimeStep;
        inv = 1.0f / data->value34;
        curPos = data->second;
        curVel = data->velocity;
        step = time * inv;
        deltaPos.x = position.x - data->second.x;
        deltaPos.y = position.y - data->second.y;
        deltaPos.z = position.z - data->second.z;
        deltaVel.x = velocity.x - data->velocity.x;
        deltaVel.y = velocity.y - data->velocity.y;
        deltaVel.z = velocity.z - data->velocity.z;
        posStep.x = deltaPos.x * inv;
        posStep.y = deltaPos.y * inv;
        posStep.z = deltaPos.z * inv;
        velStep.x = deltaVel.x * inv;
        velStep.y = deltaVel.y * inv;
        velStep.z = deltaVel.z * inv;
        do {
            Game105FC0TrailRecord *sample = &samples[arg0->current];

            sample->position = curPos;
            sample->velocity.x = data->length * curVel.x;
            sample->velocity.y = data->length * curVel.y;
            sample->velocity.z = data->length * curVel.z;
            sample->length = 0.0f;
            sample->alpha = 0xFF;
            sample->texture = 0.0f;
            func_150D8D84(&sample->position, &sample->velocity, time);
            arg0->current++;
            time -= step;
            if (arg0->current == arg0->capacity) {
                arg0->current = 0;
            }
            arg0->mode++;
            if (arg0->current == arg0->stop) {
                arg0->stop++;
                if (arg0->stop == arg0->capacity) {
                    arg0->stop = 0;
                }
                arg0->mode--;
            }
            curPos.x += posStep.x;
            curPos.y += posStep.y;
            curPos.z += posStep.z;
            curVel.x += velStep.x;
            curVel.y += velStep.y;
            curVel.z += velStep.z;
            data->value34 -= 1.0f;
        } while (data->value34 > 1.0f);
        data->second = curPos;
        data->velocity = curVel;
        data->value2C = time;
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
typedef struct Game105FC0Target {
    u8 pad0[4];
    u8 kind;
    u8 pad5[0xF];
    Vec3f position;
    u8 pad20[0x1C];
    f32 speed;
    u8 pad40[0xE5];
    u8 grounded;
    u8 pad126[0x3E];
    f32 headingX;
    f32 headingZ;
    u8 pad16C[0xAC];
    s32 timer;
    u8 pad21C[0x16];
    u8 action;
    u8 pad233[0x1E];
    u8 mode;
    u8 pad252[0x9A];
    s32 hit;
} Game105FC0Target;

typedef struct Game105FC0Blob {
    s16 v[9];
} Game105FC0Blob;

typedef struct Game105FC0Hit {
    Game105FC0Target *object;
    f32 distance;
    Vec3f position;
    u8 unk_14[0x30];
    Game105FC0Blob blob;
    u8 unk_56[3];
    u8 count;
    u8 pad5A[0xA];
} Game105FC0Hit;

void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
f32 math_atan2(f32, f32);
void func_1505A250(f32, f32, f32, f32 *, f32 *);
s32 func_1505D024(void *, s32, u16, s32);
f32 func_15144528(f32, f32, f32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_150DA67C(struct Game105FC0State *, struct Game105FC0Hit *, Vec3f *);

s32 func_150D942C(Game105FC0State *arg0) {
    Game105FC0Timer *timer;
    Game105FC0TrailRecord *records;
    f32 length;
    Game105FC0Owner *owner;
    Vec3f *previous;
    Game105FC0TrailRecord *record;
    Vec3f delta;
    s32 index;
    f32 inverse;
    Vec3f direction;

    timer = arg0->timer;
    records = (Game105FC0TrailRecord *)arg0->samples;
    owner = timer->owner;
    if (arg0->mode >= 2) {
        length = 0.0f;
        index = arg0->current;
        if (arg0->flags & 2) {
            previous = &arg0->origin;
        } else {
            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            previous = &records[index].position;
        }
        do {
            f32 excess;
            Game105FC0Hit hit;

            inverse = -9999.0f;
            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            record = &records[index];
            delta.x = record->position.x - previous->x;
            delta.y = record->position.y - previous->y;
            delta.z = record->position.z - previous->z;
            record->length = vector_length(&delta);
            length += record->length;
            if (length > 1195.0f) {
                if (record->length) {
                    inverse = 1.0f / record->length;
                    direction.x = delta.x * inverse;
                    direction.y = delta.y * inverse;
                    direction.z = delta.z * inverse;
                    excess = (length - 1195.0f) * inverse;
                    record->position.x -= delta.x * excess;
                    record->position.y -= delta.y * excess;
                    record->position.z -= delta.z * excess;
                    record->length *= 1.0f - excess;
                }
                length = 1195.0f;
                while (index != arg0->stop) {
                    arg0->stop++;
                    if (arg0->stop == arg0->capacity) {
                        arg0->stop = 0;
                    }
                    arg0->mode--;
                }
            }
            if (record->length != 0.0f) {
                if (inverse == -9999.0f) {
                    inverse = 1.0f / record->length;
                    direction.x = delta.x * inverse;
                    direction.y = delta.y * inverse;
                    direction.z = delta.z * inverse;
                }
                func_15081690(owner, previous->x, previous->y, previous->z, direction.x, direction.y, direction.z,
                              &hit, record->length, 0, 0, 1, -1, 0, 0);
                if (hit.count != 0) {
                    func_150DA67C(arg0, &hit, &direction);
                    if (hit.count >= 2) {
                        Game105FC0Target *target = hit.object;

                        target->hit = 1;
                        if (target->kind == 0x3A) {
                            target->action = 0xA;
                            target->timer = 0;
                        } else if (target->kind == 0x10 && target->mode == 1) {
                            f32 dx = target->position.x - hit.position.x;
                            f32 dz = target->position.z - hit.position.z;
                            f32 falloff = 1.0f - (length - 50.0f) * 0.0010526315f;
                            f32 speed = falloff * 0.455f + 0.201f;

                            func_1505A250(dx, dz, speed, &target->headingX, &target->headingZ);
                            if (target->action == 0xF) {
                                target->timer = 0;
                            }
                        } else if (target->kind == 0x10) {
                            f32 dx = record->position.x - owner->position.x;
                            f32 dz = record->position.z - owner->position.z;

                            if (target->action == 0x10) {
                                f32 distance;
                                f32 scale;

                                target->speed *= 0.72f;
                                distance = sqrtf(dx * dx + dz * dz);
                                scale = 1.0f / (distance * -0.07f);
                                func_1505A250(dx * scale, dz * scale, 0.7f, &target->headingX, &target->headingZ);
                            }
                            if (target->grounded == 0) {
                                target->action = 0xF;
                                target->timer = 0;
                            }
                        } else if (target->kind == 0x91) {
                            target->action = 3;
                            target->timer = 0;
                        } else if (target->kind == 0x90) {
                            target->action = 0x2C;
                            target->timer = 0;
                        } else {
                            func_1505D024(target, 0xE0036,
                                          ((u16)(math_atan2(direction.x, direction.z) * 10430.378f) - 0x4000) | 1,
                                          (struct127 *)owner - gActors);
                        }
                    }
                    record->position = hit.position;
                    length -= record->length;
                    record->length = hit.distance;
                    length += record->length;
                    while (index != arg0->stop) {
                        arg0->stop++;
                        if (arg0->stop == arg0->capacity) {
                            arg0->stop = 0;
                        }
                        arg0->mode--;
                    }
                    if (timer->sound != 0) {
                        func_1000F91C(timer->sound, 0x7FFF, 0, 0, 0, record->position.x, record->position.y,
                                      record->position.z, 500, 5000);
                    }
                }
            }
            previous = &record->position;
        } while (index != arg0->stop);
    }
    if (arg0->mode >= 2) {
        s32 i;
        Game105FC0TrailRecord *entry;
        f32 sum;

        timer->phase += -395.0f * gFrameTimeStep;
        timer->phase = func_15144528(timer->phase, 16383.0f, -16384.0f);
        sum = 0.0f;
        i = arg0->current;
        for (;;) {
            i--;
            if (i < 0) {
                i = arg0->capacity - 1;
            }
            entry = &records[i];
            sum += entry->length;
            entry->texture = func_15144528(timer->phase + sum * 29.029999f, 16383.0f, -16384.0f);
            if (i == arg0->stop) {
                break;
            }
        }
    }
    if (arg0->mode >= 2) {
        f32 fade;
        f32 sum;
        f32 range;
        f32 scale;
        s32 i;

        fade = length * 0.80200005f;
        sum = 0.0f;
        range = length - fade;
        scale = 1.0f / range;
        i = arg0->current;
        do {
            i--;
            if (i < 0) {
                i = arg0->capacity - 1;
            }
            record = &records[i];
            sum += record->length;
            if (fade < sum) {
                f32 over = sum - fade;
                f32 alpha = (range - over) * scale * 155.0f;

                record->alpha = alpha;
            } else {
                record->alpha = 155;
            }
        } while (i != arg0->stop);
    }
    return 1;
}

void func_151D5D60(void *, s16, s32, void **, u8 *);
Vec3f *camera_get_position(s32);
s32 func_15142E24(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *func_150D9C7C(TrailEffect *arg0, Gfx *gdl, s16 arg2) {
    Game105FC0TrailRecord *records;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    Game105FC0Payload *state;
    Vec3f *camera;
    s32 index;
    s32 previous;
    f32 lengthSquared;
    u8 flag;
    u8 alpha;
    f32 nextTexture;
    f32 curTexture;
    Vtx_t *vtx;

    if (arg0->count < 2) {
        return gdl;
    }
    state = arg0->data;
    records = arg0->points;
    func_151D5D60(arg0->buffers, arg2, (arg0->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = camera_get_position(arg2);
    flag = 1;
    gdl = (Gfx *)func_15142E24((s32)gdl, (s32)&D_80090B60[146], 0, 0, 0, 0, 0x92, 0, 0, &flag, 3);
    gdl = render_set_geometry_mode(gdl, 0x220005, 0x1D0600);
    gdl = render_set_combine_mode(gdl, 0x4E, &flag);
    gdl = render_set_other_mode(gdl, D_800D2C9C | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, D_800A4AC8[3][0] | D_800A4AC8[3][1], &flag);
    if (arg0->flags & 2) {
        index = arg0->head - 1;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        cur = arg0->position;
        curTexture = state->value38;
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
        curTexture = records[previous].texture;
    }
    next = records[index].position;
    alpha = records[index].alpha;
    nextTexture = records[index].texture;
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
    if (lengthSquared != 0.0f) {
        f32 scale = 4.0f / sqrtf(lengthSquared);

        normal.x *= scale;
        normal.y *= scale;
        normal.z *= scale;
    } else {
        normal.x = 0.0f;
        normal.y = 0.0f;
        normal.z = 0.0f;
    }
    vtx->ob[0] = cur.x + normal.x;
    vtx->ob[1] = cur.y + normal.y;
    vtx->ob[2] = cur.z + normal.z;
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0x400;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = alpha;
    vtx->flag = 0;
    vtx++;
    vtx->ob[0] = cur.x - normal.x;
    vtx->ob[1] = cur.y - normal.y;
    vtx->ob[2] = cur.z - normal.z;
    vtx->tc[0] = curTexture;
    vtx->tc[1] = 0;
    vtx->cn[0] = 0xFF;
    vtx->cn[1] = 0xFF;
    vtx->cn[2] = 0xFF;
    vtx->cn[3] = alpha;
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
        if (lengthSquared != 0.0f) {
            f32 scale = 4.0f / sqrtf(lengthSquared);

            normal.x *= scale;
            normal.y *= scale;
            normal.z *= scale;
        } else {
            normal.x = 0.0f;
            normal.y = 0.0f;
            normal.z = 0.0f;
        }
        vtx->ob[0] = next.x + normal.x;
        vtx->ob[1] = next.y + normal.y;
        vtx->ob[2] = next.z + normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0x400;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = alpha;
        vtx->flag = 0;
        vtx++;
        vtx->ob[0] = next.x - normal.x;
        vtx->ob[1] = next.y - normal.y;
        vtx->ob[2] = next.z - normal.z;
        vtx->tc[0] = nextTexture;
        vtx->tc[1] = 0;
        vtx->cn[0] = 0xFF;
        vtx->cn[1] = 0xFF;
        vtx->cn[2] = 0xFF;
        vtx->cn[3] = alpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 1, 3, 2, 0);
        if (nextTexture < curTexture) {
            memcpy(vtx, vtx - 2, 0x20);
            vtx[-2].tc[0] -= 0x8000;
            vtx++;
            vtx[-2].tc[0] -= 0x8000;
            vtx++;
        }
        previous = index;
        index--;
        if (index < 0) {
            index = arg0->capacity - 1;
        }
        cur = records[previous].position;
        next = records[index].position;
        alpha = records[index].alpha;
        curTexture = records[previous].texture;
        nextTexture = records[index].texture;
    } while (previous != arg0->tail);
    return gdl;
}
void func_150DA484(TrailEffect *arg0) {
    Game105FC0SoundPayload *temp_v0;
    u16 sound;

    temp_v0 = arg0->data;
    sound = temp_v0->sound;
    if (sound != 0) {
        sound_stop(sound & 0xFFFF, sound);
    }
}
void func_150DA4B4(void *arg0) {
    func_150DA484(arg0);
    func_151478F4(arg0);
}
void func_150DA4E0(void *arg0) {
    func_150DA484(arg0);
    func_15147928(arg0);
}

/* Event 0x44: the new length of the trails of one actor. */
typedef struct Game105FC0LengthEvent {
    void *owner;
    u8 kind;
    f32 length;
} Game105FC0LengthEvent;

void func_150DA50C(TrailEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 value;
    Game105FC0Payload *data;

    data = arg0->data;
    value = arg2;
    if (value == 0x44) {
        if ((arg1->subject.address == (s32)data->owner) || (arg1->unk_04.key == data->kind)) {
            Game105FC0LengthEvent *event = (Game105FC0LengthEvent *)arg1;

            data->length = event->length;
        }
    } else if (value == 0) {
        value = arg1->subject.address;
        if (((s32)data->owner == value) || (data->kind == arg1->unk_04.key)) {
            effect_destroy(arg0);
        }
    } else if (value == 0x2D) {
        if ((s32)data->owner == arg1->subject.address) {
            data->owner = (void *)arg1->unk_04.address;
            data->kind = arg1->unk_09;
        } else if ((s32)data->owner == arg1->unk_04.address) {
            data->owner = (void *)arg1->subject.address;
            data->kind = arg1->unk_08;
        }
    }
}
void func_15147D64(void *, u8);

void func_150DA5EC(struct127 *arg0, f32 arg1) {
    struct {
        void *object;
        u8 type;
        f32 value;
    } packet;

    packet.object = arg0;
    packet.type = arg0->unique_id;
    packet.value = arg1;
    func_15147D64(&packet, 0x44);
}
void func_15131828(s32, s32, s32, s32);
void func_15131958(void *, f32, s32);

s32 func_150DA628(s32 arg0, s32 arg1) {
    struct {
        s32 state;
        s32 pad;
    } locals;

    locals.state = arg0 + 0xA8;
    func_15131828(arg0, arg0 + 0xAC, locals.state, arg0 + 0xAA);
    func_15131958((void *)(arg0 + 0x58), *(f32 *)(locals.state + 0xC), locals.state);
    return 1;
}
f32 func_150ADA68(void);
void func_150472C0(void *, void *);
void func_15153C84(void *, void *, void *, u8, s32);
void func_15153CCC(void *, void *, void *, u8, s32);
void func_151D9B8C(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

typedef struct Game105FC0SparkDescriptor {
    s32 geometrySet, geometryClear;
    s16 modes, timer;
    s32 frame, frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Vec3f position;
    f32 offsetX, offsetY, offsetZ;
    Vec3f velocity;
    f32 gravity;
    u32 flags;
    u8 visibility[4];
    s8 field60, field61, updateCallback, expiredCallback, drawCallback, callbackSet;
    u8 unk_66[0xA];
} Game105FC0SparkDescriptor;

typedef struct Game105FC0SparkAux {
    u8 field0, field1, field2, field3;
    f32 x, y, z;
} Game105FC0SparkAux;

typedef struct Game105FC0SparkEffect {
    u8 unk_0[0xA8];
    Game105FC0SparkAux aux;
} Game105FC0SparkEffect;

typedef struct Game105FC0DebrisConfig {
    Vec3f position;
    f32 f0C, f10, f14, f18, f1C, f20;
    s16 s24, s26, s28, s2A, s2C, s2E, s30, s32;
    u8 kind;
    u8 unk_35[3];
    f32 chance;
    s16 field3C, field3E;
    s32 field40;
} Game105FC0DebrisConfig;

typedef struct Game105FC0DebrisBurst {
    s8 flag;
    f32 x, y, z;
    Vec3f a, b;
    f32 range;
} Game105FC0DebrisBurst;

typedef struct Game105FC0DebrisSpray {
    f32 x, y, z;
    Game105FC0Blob blob;
    f32 range;
} Game105FC0DebrisSpray;

void func_150DA67C(Game105FC0State *arg0, Game105FC0Hit *arg1, Vec3f *arg2) {
    Game105FC0Target *target;
    Game105FC0Timer *timer;
    Game105FC0SparkDescriptor packet;
    Game105FC0SparkAux aux;

    timer = arg0->timer;
    target = arg1->object;
    if (arg1->count != 0) {
        if (arg1->count >= 2 && (target->kind == 0x33 || target->kind == 0x3A)) {
            timer->unk_48 += (0.19900002f + func_150ADA68() * 0.15400001f) * gFrameTimeStep;
            if (timer->unk_48 > 1.0f) {
                Game105FC0SparkEffect *result;

                aux.z = 0.993627f;
                packet.texture = 0x6C;
                packet.modes = 0x5103;
                packet.geometrySet = 0x200005;
                packet.fadeTime = 0x2E;
                packet.fadeRate = 5;
                packet.flags = 0x90DE07;
                packet.field60 = 8;
                packet.field61 = 6;
                packet.updateCallback = 0x24;
                packet.expiredCallback = -1;
                packet.geometryClear = 0;
                packet.frame = 0;
                packet.frameSpeed = 0;
                packet.drawCallback = -1;
                packet.callbackSet = 0;
                packet.field22 = 0x2E;
                packet.red = 0xDD;
                packet.green = 0xD3;
                packet.blue = 0xCD;
                packet.colorAlpha = 0xFF;
                packet.red2 = 0x57;
                packet.green2 = 0x55;
                packet.blue2 = 0x5A;
                packet.intensity = 0xFF;
                packet.field24 = 1.038235f;
                packet.offsetX = 0.0f;
                packet.offsetY = 0.0f;
                packet.offsetZ = 0.0f;
                packet.position = arg1->position;
                packet.velocity = gVectorZero;
                do {
                    aux.field0 = func_150ADA20();
                    // RULE-EXCEPTION: value-neutral cast, (s16) makes the reference's move t9,v0 at 0x150DA884; without it 975
                    aux.field1 = (s16)func_150ADA20();
                    aux.field2 = func_150ADA20() % 5U + 4;
                    aux.field3 = func_150ADA20() % 5U + 4;
                    aux.x = func_150ADA68() * 10.0f;
                    aux.y = func_150ADA68() * 10.0f;
                    packet.gravity = func_150ADA68() * 0.091000006f + 0.101f;
                    packet.flags &= ~0xC0;
                    packet.flags |= (func_150ADA20() & 1 ? 0x40 : 0) | (func_150ADA20() & 1 ? 0x80 : 0);
                    packet.alpha = func_150ADA20() % 101U + 0x64;
                    packet.timer = func_150ADA20() % 11U + 0x46;
                    packet.halfWidth = packet.halfHeight = func_150ADA68() * 116.0f + 131.0f;
                    result = func_15130280(&packet, 1, NULL, 0x10, arg0->unk_C, arg0->group);
                    if (result != NULL) {
                        memcpy(&result->aux, &aux, 0x10);
                    }
                    timer->unk_48 -= 1.0f;
                } while (timer->unk_48 > 1.0f);
            }
        } else {
            timer->unk_44 += (0.060000002f + func_150ADA68() * 0.060000002f) * gFrameTimeStep;
            if (timer->unk_44 > 1.0f) {
                Game105FC0DebrisConfig config;
                u8 out[0x24];

                func_150472C0(out, arg1);
                config.position = arg1->position;
                config.f0C = 3.48f;
                config.s24 = 1;
                config.s26 = 2;
                config.s28 = 3;
                config.s2A = 1;
                config.s2C = 0x14;
                config.s2E = 0xA;
                config.s30 = 0xC8;
                config.s32 = 0x37;
                config.field3C = 0x10;
                config.field3E = 0xF;
                config.field40 = 0;
                config.kind = 3;
                config.f10 = 2.6599998f;
                config.f14 = 1.3310001f;
                config.f18 = 1.1600001f;
                config.f1C = 0.015f;
                config.f20 = 0.0069999998f;
                config.chance = 0.2f;
                if (arg1->count >= 2) {
                    Game105FC0DebrisBurst burst;

                    burst.flag = 1;
                    burst.x = -arg2->x;
                    burst.y = -arg2->y;
                    burst.z = -arg2->z;
                    burst.a = burst.b = gVectorZero;
                    burst.range = 300.0f;
                    do {
                        func_15153CCC(&burst, &config, out, arg0->unk_C, arg0->group);
                        timer->unk_44 -= 1.0f;
                    } while (timer->unk_44 > 1.0f);
                } else {
                    Game105FC0DebrisSpray spray;

                    spray.x = -arg2->x;
                    spray.y = -arg2->y;
                    spray.z = -arg2->z;
                    spray.blob = arg1->blob;
                    spray.range = 300.0f;
                    do {
                        func_15153C84(&spray, &config, out, arg0->unk_C, arg0->group);
                        timer->unk_44 -= 1.0f;
                    } while (timer->unk_44 > 1.0f);
                }
            }
        }
        if (arg1->count == 1) {
            timer->unk_40 += (0.2f + func_150ADA68() * 0.104f) * gFrameTimeStep;
            if (timer->unk_40 > 1.0f) {
                do {
                    func_151D9B8C(3, func_150ADA68() * 30.0f + 15.0f,
                                  func_150ADA20() % 101U + 0x64, &arg1->blob,
                                  &arg1->position.x, func_150ADA20() % 81U + 0x3C,
                                  1, 1, 1, arg0->unk_C, arg0->group);
                    timer->unk_40 -= 1.0f;
                } while (timer->unk_40 > 1.0f);
            }
        }
    }
}
