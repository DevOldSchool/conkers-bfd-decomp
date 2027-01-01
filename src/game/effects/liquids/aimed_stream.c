#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/aimed_stream.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_particle_emitter_groups.md
 */

/* The payload of a trail with a sound. */
typedef struct AimedStreamSound {
    u8 unk_00[0x30];
    u16 sound;
} AimedStreamSound;

void aimed_stream_stop_sound(struct TrailEffect *);
void sound_stop(s32 arg0, u16 arg1);
void actor_get_aim_vectors(Actor *, Vec3f *, Vec3f *, Vec3f *, f32);

void aimed_stream_get_origin(Actor *actor, Vec3f *position) {
    position->x = actor->x_position;
    position->y = (actor->y_position + 20.0f);
    position->z = actor->z_position;
}

void aimed_stream_get_axis(void *actor, void *axis) {
    Vec3f direction;
    Vec3f pitchAxis;
    actor_get_aim_vectors(actor, &direction, &pitchAxis, axis,
                  (gMultiplayer != 0) ? 0.84000003f : 1.1520001f);
}
typedef struct AimedStreamEmitter {
    void *owner;
    u8 ownerKey;
    Vec3f initialPosition;
    Vec3f previousPosition;
    Vec3f previousAxis;
    f32 remainingTime;
    s16 sound;
    f32 emissionPhase;
    f32 texturePhase;
    f32 speedScale;
    Vec3f impactCounters;
    u8 flags;
    s8 attackTicks;
} AimedStreamEmitter;
void music_change(s32, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
void aimed_stream_get_axis(void *, void *);
struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);
s32 guRandom(void);

void aimed_stream_create(Actor *owner) {
    TrailEffectParams spawn;
    TrailEffect *trail;
    AimedStreamEmitter payload;
    Vec3f position;
    ActorExtension *extension;

    if (owner->extension != 0) {
        if (gLevel == LEVEL_W2_BOILERROOM) {
            music_change(0xA, 0x37, 0);
        }
        aimed_stream_get_origin(owner, &spawn.position);
        payload.attackTicks = 0;
        payload.flags = 1;
        payload.owner = owner;
        payload.ownerKey = owner->unique_id;
        position = spawn.position;
        payload.initialPosition = position;
        payload.previousPosition = position;
        aimed_stream_get_axis(owner, &payload.previousAxis);
        payload.speedScale = 0.017241f;
        payload.sound = sound_play((guRandom() % 2) + 0x1B6, 0x7FFFU, 0, 0, 0, 0, 0, 0, 500, 5000);
        payload.emissionPhase = 0.0f;
        payload.remainingTime = 0.0f;
        payload.impactCounters.x = 0.0f;
        payload.impactCounters.y = 0.0f;
        payload.impactCounters.z = 0.0f;
        payload.texturePhase = -16384.0f;
        extension = owner->extension;
        if (extension != 0 && extension->computerControlled != 0) {
            payload.flags &= 0xFFFE;
        }
        spawn.capacity = 0x32;
        spawn.timer = 0x12C;
        spawn.flags = 0x36;
        spawn.callbackSet = 2;
        spawn.updateCallback3 = 5;
        spawn.groundMaterial = 0;
        trail = trail_effect_create(&spawn, sizeof(payload), 0x24, 0xE, 1, 0x11, 3, 0xFF, NULL, 0xFF, 1);
        if (trail != 0) {
            memcpy(trail->data, &payload, sizeof(payload));
        }
    }
}


void aimed_stream_advance_point(Vec3f *position, Vec3f *velocity, f32 step) {
    Vec3f previousVelocity;

    previousVelocity = *velocity;
    velocity->y += -1.9120001f * step;
    position->x += previousVelocity.x * step;
    position->y += (previousVelocity.y * step) + (-0.95600003f * step * step);
    position->z += previousVelocity.z * step;
}
void aimed_stream_stop_emission(TrailEffect *trail) {
    trail->updateCallback2 = 0;
    trail->flags &= ~2;
    trail->flags |= 8;
    trail->flags |= 1;
    trail->timer = 0x28;
}
typedef struct AimedStreamControls {
    u8 unk_0[0x78];
    u8 currentAction;
    u8 unk_79[0x11];
    u16 heldButtons;
    u8 unk_8C[0x11E];
    s16 attackCount;
} AimedStreamControls;

typedef struct AimedStreamOwner {
    s32 interactionState;
    u8 id[0x10];
    Vec3f position;
    u8 unk_20[0x1B];
    u8 uniqueId;
    u8 unk_3C[0x18E];
    u8 health;
    u8 unk_1CB[0x151];
    AimedStreamControls *extension;
} AimedStreamOwner;

typedef struct AimedStreamTimers {
    AimedStreamOwner *owner;
    u8 unk_4[0x2C];
    u16 sound;
    u8 unk_32[6];
    f32 texturePhase;
    u8 unk_3C[4];
    f32 splatPhase;
    f32 trailPhase;
    f32 mistPhase;
    u8 flags;
    s8 attackTicks;
} AimedStreamTimers;

typedef struct AimedStreamTrail {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[3];
    Vec3f origin;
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
    u8 unk_60[0x34];
    u8 *samples;
    AimedStreamTimers *timer;
} AimedStreamTrail;

typedef struct AimedStreamPoint {
    Vec3f position;
    Vec3f velocity;
    f32 length;
    u8 alpha;
    u8 unk_1D[3];
    f32 texture;
} AimedStreamPoint;

s32 aimed_stream_update_points(AimedStreamTrail *trail) {
    AimedStreamTimers *timer;
    AimedStreamPoint *samples;

    timer = trail->timer;
    samples = (AimedStreamPoint *)trail->samples;
    if ((trail->count < 2) && (trail->flags & 8)) {
        return 0;
    } else {
        s32 index = trail->head;

        while (index != trail->tail) {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            aimed_stream_advance_point(&samples[index].position, &samples[index].velocity, gFrameTimeStep);
        }
    }
    if (trail->count > 0) {
        trail->lightPosition = samples[trail->tail].position;
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    timer->attackTicks += gFrameTicks;
    if (timer->attackTicks >= 0x3D) {
        if (timer->owner != NULL && timer->owner->extension != NULL) {
            timer->owner->extension->attackCount += 1;
        }
        timer->attackTicks = 0;
    }
    return 1;
}
s32 aimed_stream_emit(AimedStreamTrail *trail) {
    AimedStreamEmitter *data = (AimedStreamEmitter *)trail->timer;
    AimedStreamPoint *samples = (AimedStreamPoint *)trail->samples;
    AimedStreamOwner *owner = data->owner;
    Vec3f position;
    Vec3f velocity;

    // RULE-EXCEPTION: redundant test, u8 <= 0 is the reference's bgtzl at 0x150D900C; == 0 scores 200 (bnezl)
    if (owner->extension->currentAction != 3 || owner->health <= 0) {
        aimed_stream_stop_emission((TrailEffect *)trail);
    }
    // RULE-EXCEPTION: operand order, 0x150D9028 lbu t8,0x4(s1) loads data->ownerKey before owner->uniqueId; data->ownerKey first scores 20
    if (owner->interactionState == 0 || owner->uniqueId != data->ownerKey) {
        return 0;
    }
    aimed_stream_get_origin((Actor *)owner, &position);
    aimed_stream_get_axis(owner, &velocity);
    trail->origin = position;
    if (data->flags & 1) {
        // RULE-EXCEPTION: once-used copy, flags shifts temporaries from 0x150D8FF8 (lw t6,0x31C(s2)); the inline test scores 704, an unused u16 565
        u16 flags = owner->extension->heldButtons;

        if (flags & 0x2000) {
            data->speedScale += 0.001379f * gFrameTimeStep;
            if (data->speedScale > 0.042931f) {
                data->speedScale = 0.042931f;
            }
        } else {
            data->speedScale -= 0.001379f * gFrameTimeStep;
            if (data->speedScale < 0.017241f) {
                data->speedScale = 0.017241f;
            }
        }
    }
    data->emissionPhase += 0.38000003f * gFrameTimeStep;
    if (data->emissionPhase > 1.0f) {
        f32 time;
        f32 inv;
        f32 step;
        Vec3f deltaPos;
        Vec3f deltaVel;
        Vec3f curPos;
        Vec3f curVel;
        Vec3f posStep;
        Vec3f velStep;

        time = data->remainingTime + gFrameTimeStep;
        inv = 1.0f / data->emissionPhase;
        curPos = data->previousPosition;
        curVel = data->previousAxis;
        step = time * inv;
        deltaPos.x = position.x - data->previousPosition.x;
        deltaPos.y = position.y - data->previousPosition.y;
        deltaPos.z = position.z - data->previousPosition.z;
        deltaVel.x = velocity.x - data->previousAxis.x;
        deltaVel.y = velocity.y - data->previousAxis.y;
        deltaVel.z = velocity.z - data->previousAxis.z;
        posStep.x = deltaPos.x * inv;
        posStep.y = deltaPos.y * inv;
        posStep.z = deltaPos.z * inv;
        velStep.x = deltaVel.x * inv;
        velStep.y = deltaVel.y * inv;
        velStep.z = deltaVel.z * inv;
        do {
            AimedStreamPoint *sample = &samples[trail->head];

            sample->position = curPos;
            sample->velocity.x = data->speedScale * curVel.x;
            sample->velocity.y = data->speedScale * curVel.y;
            sample->velocity.z = data->speedScale * curVel.z;
            sample->length = 0.0f;
            sample->alpha = 0xFF;
            sample->texture = 0.0f;
            aimed_stream_advance_point(&sample->position, &sample->velocity, time);
            trail->head++;
            time -= step;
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
            curPos.x += posStep.x;
            curPos.y += posStep.y;
            curPos.z += posStep.z;
            curVel.x += velStep.x;
            curVel.y += velStep.y;
            curVel.z += velStep.z;
            data->emissionPhase -= 1.0f;
        } while (data->emissionPhase > 1.0f);
        data->previousPosition = curPos;
        data->previousAxis = curVel;
        data->remainingTime = time;
    }
    return 1;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
typedef struct AimedStreamTarget {
    u8 unk_0[4];
    u8 modelIndex;
    u8 unk_5[0xF];
    Vec3f position;
    u8 unk_20[0x1C];
    f32 xzVelocity;
    u8 unk_40[0xE5];
    u8 immune;
    u8 unk_126[0x3E];
    f32 extraVelocityX;
    f32 extraVelocityZ;
    u8 unk_16C[0xAC];
    s32 scriptCommand;
    u8 unk_21C[0x16];
    u8 scriptKey;
    u8 unk_233[0x1E];
    u8 mode;
    u8 unk_252[0x9A];
    s32 hitFlag;
} AimedStreamTarget;

typedef struct AimedStreamTriangle {
    s16 v[9];
} AimedStreamTriangle;

typedef struct AimedStreamHit {
    AimedStreamTarget *actor;
    f32 distance;
    Vec3f position;
    u8 unk_14[0x30];
    AimedStreamTriangle triangle;
    u8 unk_56[3];
    u8 type;
    u8 unk_5A[0xA];
} AimedStreamHit;

void sound_update_position(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
f32 math_atan2(f32, f32);
void math_approach_xz(f32, f32, f32, f32 *, f32 *);
s32 actor_take_hit(void *, s32, u16, s32);
f32 math_wrap_range(f32, f32, f32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void aimed_stream_emit_impact(struct AimedStreamTrail *, struct AimedStreamHit *, Vec3f *);

s32 aimed_stream_trace(AimedStreamTrail *trail) {
    AimedStreamTimers *timer;
    AimedStreamPoint *records;
    f32 length;
    AimedStreamOwner *owner;
    Vec3f *previous;
    AimedStreamPoint *record;
    Vec3f delta;
    s32 index;
    f32 inverse;
    Vec3f direction;

    timer = trail->timer;
    records = (AimedStreamPoint *)trail->samples;
    owner = timer->owner;
    if (trail->count >= 2) {
        length = 0.0f;
        index = trail->head;
        if (trail->flags & 2) {
            previous = &trail->origin;
        } else {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            previous = &records[index].position;
        }
        do {
            f32 excess;
            AimedStreamHit hit;

            inverse = -9999.0f;
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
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
                while (index != trail->tail) {
                    trail->tail++;
                    if (trail->tail == trail->capacity) {
                        trail->tail = 0;
                    }
                    trail->count--;
                }
            }
            if (record->length != 0.0f) {
                if (inverse == -9999.0f) {
                    inverse = 1.0f / record->length;
                    direction.x = delta.x * inverse;
                    direction.y = delta.y * inverse;
                    direction.z = delta.z * inverse;
                }
                shot_cast_ray(owner, previous->x, previous->y, previous->z, direction.x, direction.y, direction.z,
                              &hit, record->length, 0, 0, 1, -1, 0, 0);
                if (hit.type != 0) {
                    aimed_stream_emit_impact(trail, &hit, &direction);
                    if (hit.type >= 2) {
                        AimedStreamTarget *target = hit.actor;

                        target->hitFlag = 1;
                        if (target->modelIndex == 0x3A) {
                            target->scriptKey = 0xA;
                            target->scriptCommand = 0;
                        } else if (target->modelIndex == 0x10 && target->mode == 1) {
                            f32 dx = target->position.x - hit.position.x;
                            f32 dz = target->position.z - hit.position.z;
                            f32 falloff = 1.0f - (length - 50.0f) * 0.0010526315f;
                            f32 speed = falloff * 0.455f + 0.201f;

                            math_approach_xz(dx, dz, speed, &target->extraVelocityX, &target->extraVelocityZ);
                            if (target->scriptKey == 0xF) {
                                target->scriptCommand = 0;
                            }
                        } else if (target->modelIndex == 0x10) {
                            f32 dx = record->position.x - owner->position.x;
                            f32 dz = record->position.z - owner->position.z;

                            if (target->scriptKey == 0x10) {
                                f32 distance;
                                f32 scale;

                                target->xzVelocity *= 0.72f;
                                distance = sqrtf(dx * dx + dz * dz);
                                scale = 1.0f / (distance * -0.07f);
                                math_approach_xz(dx * scale, dz * scale, 0.7f, &target->extraVelocityX,
                                    &target->extraVelocityZ);
                            }
                            if (target->immune == 0) {
                                target->scriptKey = 0xF;
                                target->scriptCommand = 0;
                            }
                        } else if (target->modelIndex == 0x91) {
                            target->scriptKey = 3;
                            target->scriptCommand = 0;
                        } else if (target->modelIndex == 0x90) {
                            target->scriptKey = 0x2C;
                            target->scriptCommand = 0;
                        } else {
                            actor_take_hit(target, 0xE0036,
                                          ((u16)(math_atan2(direction.x, direction.z) * 10430.378f) - 0x4000) | 1,
                                          (Actor *)owner - gActors);
                        }
                    }
                    record->position = hit.position;
                    length -= record->length;
                    record->length = hit.distance;
                    length += record->length;
                    while (index != trail->tail) {
                        trail->tail++;
                        if (trail->tail == trail->capacity) {
                            trail->tail = 0;
                        }
                        trail->count--;
                    }
                    if (timer->sound != 0) {
                        sound_update_position(timer->sound, 0x7FFF, 0, 0, 0, record->position.x, record->position.y,
                                      record->position.z, 500, 5000);
                    }
                }
            }
            previous = &record->position;
        } while (index != trail->tail);
    }
    if (trail->count >= 2) {
        s32 i;
        AimedStreamPoint *entry;
        f32 sum;

        timer->texturePhase += -395.0f * gFrameTimeStep;
        timer->texturePhase = math_wrap_range(timer->texturePhase, 16383.0f, -16384.0f);
        sum = 0.0f;
        i = trail->head;
        for (;;) {
            i--;
            if (i < 0) {
                i = trail->capacity - 1;
            }
            entry = &records[i];
            sum += entry->length;
            entry->texture = math_wrap_range(timer->texturePhase + sum * 29.029999f, 16383.0f, -16384.0f);
            if (i == trail->tail) {
                break;
            }
        }
    }
    if (trail->count >= 2) {
        f32 fade;
        f32 sum;
        f32 range;
        f32 scale;
        s32 i;

        fade = length * 0.80200005f;
        sum = 0.0f;
        range = length - fade;
        scale = 1.0f / range;
        i = trail->head;
        do {
            i--;
            if (i < 0) {
                i = trail->capacity - 1;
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
        } while (i != trail->tail);
    }
    return 1;
}

void double_buffer_get(void *, s16, s32, void **, u8 *);
Vec3f *camera_get_position(s32);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *aimed_stream_draw(TrailEffect *trail, Gfx *gdl, s16 view) {
    AimedStreamPoint *records;
    Vec3f next;
    Vec3f cur;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    AimedStreamEmitter *state;
    Vec3f *camera;
    s32 index;
    s32 previous;
    f32 lengthSquared;
    u8 flag;
    u8 alpha;
    f32 nextTexture;
    f32 curTexture;
    Vtx_t *vtx;

    if (trail->count < 2) {
        return gdl;
    }
    state = trail->data;
    records = trail->points;
    double_buffer_get(trail->buffers, view, (trail->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    camera = camera_get_position(view);
    flag = 1;
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[146], 0, 0, 0, 0, 0x92, 0, 0, &flag, 3);
    gdl = render_set_geometry_mode(gdl, 0x220005, 0x1D0600);
    gdl = render_set_combine_mode(gdl, 0x4E, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &flag);
    if (trail->flags & 2) {
        index = trail->head - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        cur = trail->position;
        curTexture = state->texturePhase;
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
            index = trail->capacity - 1;
        }
        cur = records[previous].position;
        next = records[index].position;
        alpha = records[index].alpha;
        curTexture = records[previous].texture;
        nextTexture = records[index].texture;
    } while (previous != trail->tail);
    return gdl;
}
void aimed_stream_stop_sound(TrailEffect *trail) {
    AimedStreamSound *state;
    u16 sound;

    state = trail->data;
    sound = state->sound;
    if (sound != 0) {
        sound_stop(sound & 0xFFFF, sound);
    }
}
void aimed_stream_free_later(void *trail) {
    aimed_stream_stop_sound(trail);
    trail_effect_free_later(trail);
}
void aimed_stream_free(void *trail) {
    aimed_stream_stop_sound(trail);
    trail_effect_free(trail);
}

/* Event 0x44: the new length of the trails of one actor. */
typedef struct AimedStreamSpeedEvent {
    void *owner;
    u8 ownerKey;
    f32 speedScale;
} AimedStreamSpeedEvent;

void aimed_stream_event(TrailEffect *trail, EffectEvent *message, u8 code) {
    s32 value;
    AimedStreamEmitter *data;

    data = trail->data;
    value = code;
    if (value == 0x44) {
        if ((message->subject.address == (s32)data->owner) || (message->unk_04.key == data->ownerKey)) {
            AimedStreamSpeedEvent *event = (AimedStreamSpeedEvent *)message;

            data->speedScale = event->speedScale;
        }
    } else if (value == 0) {
        value = message->subject.address;
        if (((s32)data->owner == value) || (data->ownerKey == message->unk_04.key)) {
            effect_destroy(trail);
        }
    } else if (value == 0x2D) {
        if ((s32)data->owner == message->subject.address) {
            data->owner = (void *)message->unk_04.address;
            data->ownerKey = message->unk_09;
        } else if ((s32)data->owner == message->unk_04.address) {
            data->owner = (void *)message->subject.address;
            data->ownerKey = message->unk_08;
        }
    }
}
void trail_effect_send_event(void *, u8);

void aimed_stream_send_speed(Actor *owner, f32 speedScale) {
    struct {
        void *actor;
        u8 ownerKey;
        f32 scale;
    } packet;

    packet.actor = owner;
    packet.ownerKey = owner->unique_id;
    packet.scale = speedScale;
    trail_effect_send_event(&packet, 0x44);
}
void sprite_apply_horizontal_sway(s32, s32, s32, s32);
void vector_damp(void *, f32, s32);

s32 aimed_stream_mist_update(s32 sprite, s32 previousPosition) {
    struct {
        s32 state;
        s32 pad;
    } locals;

    locals.state = sprite + 0xA8;
    sprite_apply_horizontal_sway(sprite, sprite + 0xAC, locals.state, sprite + 0xAA);
    vector_damp((void *)(sprite + 0x58), *(f32 *)(locals.state + 0xC), locals.state);
    return 1;
}
f32 random_fraction(void);
void collision_hit_from_ray(void *, void *);
void liquid_trail_emit_from_surface(void *, void *, void *, u8, s32);
void liquid_trail_emit_in_cone(void *, void *, void *, u8, s32);
void liquid_splat_create(u8, f32, u8, void *, f32 *, s16, u8, u8, u8, u8, s32);

typedef struct AimedStreamMistSway {
    u8 phaseX, phaseZ, stepX, stepZ;
    f32 amplitudeX, amplitudeZ, damping;
} AimedStreamMistSway;

typedef struct AimedStreamMistSprite {
    u8 unk_0[0xA8];
    AimedStreamMistSway aux;
} AimedStreamMistSprite;

typedef struct AimedStreamSplashParams {
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, capacityBase, capacityRange, lifeBase, lifeRange, alphaBase, alphaRange;
    u8 kind;
    u8 unk_35[3];
    f32 chance;
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} AimedStreamSplashParams;

typedef struct AimedStreamSplashCone {
    s8 flag;
    f32 x, y, z;
    Vec3f a, b;
    f32 range;
} AimedStreamSplashCone;

typedef struct AimedStreamSurfaceSplash {
    f32 x, y, z;
    AimedStreamTriangle triangle;
    f32 range;
} AimedStreamSurfaceSplash;

void aimed_stream_emit_impact(AimedStreamTrail *trail, AimedStreamHit *hit, Vec3f *direction) {
    AimedStreamTarget *target;
    AimedStreamTimers *timer;
    SpriteEffectParams packet;
    AimedStreamMistSway aux;

    timer = trail->timer;
    target = hit->actor;
    if (hit->type != 0) {
        if (hit->type >= 2 && (target->modelIndex == 0x33 || target->modelIndex == 0x3A)) {
            timer->mistPhase += (0.19900002f + random_fraction() * 0.15400001f) * gFrameTimeStep;
            if (timer->mistPhase > 1.0f) {
                AimedStreamMistSprite *result;

                aux.damping = 0.993627f;
                packet.texture = 0x6C;
                packet.modes = 0x5103;
                packet.geometrySet = 0x200005;
                packet.fadeTime = 0x2E;
                packet.fadeRate = 5;
                packet.flags = 0x90DE07;
                packet.primMode = 8;
                packet.envMode = 6;
                packet.updateCallback = 0x24;
                packet.expiredCallback = -1;
                packet.geometryClear = 0;
                packet.frame = 0;
                packet.frameSpeed = 0;
                packet.drawCallback = -1;
                packet.callbackSet = 0;
                packet.resizeTime = 0x2E;
                packet.red = 0xDD;
                packet.green = 0xD3;
                packet.blue = 0xCD;
                packet.colorAlpha = 0xFF;
                packet.red2 = 0x57;
                packet.green2 = 0x55;
                packet.blue2 = 0x5A;
                packet.intensity = 0xFF;
                packet.resizeRate = 1.038235f;
                packet.offset.x = 0.0f;
                packet.offset.y = 0.0f;
                packet.offset.z = 0.0f;
                packet.position = hit->position;
                packet.velocity = gVectorZero;
                do {
                    aux.phaseX = random_u32();
                    // RULE-EXCEPTION: value-neutral cast, (s16) makes the reference's move t9,v0 at 0x150DA884; without it 975
                    aux.phaseZ = (s16)random_u32();
                    aux.stepX = random_u32() % 5U + 4;
                    aux.stepZ = random_u32() % 5U + 4;
                    aux.amplitudeX = random_fraction() * 10.0f;
                    aux.amplitudeZ = random_fraction() * 10.0f;
                    packet.gravity = random_fraction() * 0.091000006f + 0.101f;
                    packet.flags &= ~0xC0;
                    packet.flags |= (random_u32() & 1 ? 0x40 : 0) | (random_u32() & 1 ? 0x80 : 0);
                    packet.alpha = random_u32() % 101U + 0x64;
                    packet.timer = random_u32() % 11U + 0x46;
                    packet.halfWidth = packet.halfHeight = random_fraction() * 116.0f + 131.0f;
                    result = sprite_effect_create_with_ground(&packet, 1, NULL, 0x10, trail->eventKey, trail->group);
                    if (result != NULL) {
                        memcpy(&result->aux, &aux, 0x10);
                    }
                    timer->mistPhase -= 1.0f;
                } while (timer->mistPhase > 1.0f);
            }
        } else {
            timer->trailPhase += (0.060000002f + random_fraction() * 0.060000002f) * gFrameTimeStep;
            if (timer->trailPhase > 1.0f) {
                AimedStreamSplashParams config;
                CollisionSurfaceHit ground;

                collision_hit_from_ray(&ground, hit);
                config.position = hit->position;
                config.widthBase = 3.48f;
                config.countBase = 1;
                config.countRange = 2;
                config.capacityBase = 3;
                config.capacityRange = 1;
                config.lifeBase = 0x14;
                config.lifeRange = 0xA;
                config.alphaBase = 0xC8;
                config.alphaRange = 0x37;
                config.fadeOutStart = 0x10;
                config.fadeOutRate = 0xF;
                config.groundMaterial = 0;
                config.kind = 3;
                config.widthRange = 2.6599998f;
                config.gravityBase = 1.3310001f;
                config.gravityRange = 1.1600001f;
                config.speedBase = 0.015f;
                config.speedRange = 0.0069999998f;
                config.chance = 0.2f;
                if (hit->type >= 2) {
                    AimedStreamSplashCone burst;

                    burst.flag = 1;
                    burst.x = -direction->x;
                    burst.y = -direction->y;
                    burst.z = -direction->z;
                    burst.a = burst.b = gVectorZero;
                    burst.range = 300.0f;
                    do {
                        liquid_trail_emit_in_cone(&burst, &config, &ground, trail->eventKey, trail->group);
                        timer->trailPhase -= 1.0f;
                    } while (timer->trailPhase > 1.0f);
                } else {
                    AimedStreamSurfaceSplash spray;

                    spray.x = -direction->x;
                    spray.y = -direction->y;
                    spray.z = -direction->z;
                    spray.triangle = hit->triangle;
                    spray.range = 300.0f;
                    do {
                        liquid_trail_emit_from_surface(&spray, &config, &ground, trail->eventKey, trail->group);
                        timer->trailPhase -= 1.0f;
                    } while (timer->trailPhase > 1.0f);
                }
            }
        }
        if (hit->type == 1) {
            timer->splatPhase += (0.2f + random_fraction() * 0.104f) * gFrameTimeStep;
            if (timer->splatPhase > 1.0f) {
                do {
                    liquid_splat_create(3, random_fraction() * 30.0f + 15.0f,
                                  random_u32() % 101U + 0x64, &hit->triangle,
                                  &hit->position.x, random_u32() % 81U + 0x3C,
                                  1, 1, 1, trail->eventKey, trail->group);
                    timer->splatPhase -= 1.0f;
                } while (timer->splatPhase > 1.0f);
            }
        }
    }
}
