#include "types.h"
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/body_drips.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_owner_particle_lifecycle.md
 */

/* One effect kind: body_drip_send_event copies the list to a local and passes it with its length, 1, to effect_send_event.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gBodyDripEventType[1] = { 32 };

void *memcpy(void *, const void *, u32);
void bzero(void *, s32);
void body_drip_send_event(void *, u8);
u8 liquid_get_level_kind(void);

typedef struct BodyDripContact {
    f32 groundY;
    u8 triangleData[0x19];
    u8 surface;
    u8 unk_1E[6];
} BodyDripContact;

typedef struct BodyDripMotion {
    f32 velocity[3];
    f32 gravity;
    f32 horizontalDrag;
    s16 fadeTime;
    s16 fadeRate;
    f32 previousWeight;
    f32 tiltScale;
    u8 shape;
    u8 widthPhase;
    u8 heightPhase;
    s8 widthStep;
    s8 heightStep;
    u8 unk_25[3];
    BodyDripSize baseSize;
    BodyDripSize amplitude;
    BodyDripContact contact;
    u8 liquidKind;
    u8 unk_5D[3];
} BodyDripMotion;

typedef struct BodyDripParticle {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0xF];
    s16 timer;
    u8 unk_1E[0xE];
    f32 width;
    f32 height;
    Vec3f position;
    Vec3f previous;
    u8 unk_4C[0xC];
    s32 flags;
    u8 alpha;
    u8 unk_5D[0xB3];
    BodyDripMotion motion;
} BodyDripParticle;

typedef struct BodyDripSlot {
    BodyDripParticle *particle;
    s32 timer;
    struct BodyDripSlot *next;
} BodyDripSlot;

typedef struct BodyDripRequest {
    Actor *actor;
    u8 actorKey;
    u8 unk_5;
    s16 life;
    u8 flags;
    u8 unk_9;
    u8 emitter;
    u8 unk_B;
} BodyDripRequest;

typedef struct BodyDripEffect {
    u8 unk_0[0x10];
    BodyDripRequest spawn;
    f32 pending;
    s32 attachedCount;
    BodyDripSlot *slots;
    void *slotsEnd;
    u8 liquidKind;
} BodyDripEffect;

void *body_drip_create(void *request, s32 extraSize, u8 eventKey, s32 group) {
    BodyDripEffect *result;
    struct {
        void *actor;
        u8 actorKey;
    } event;

    event.actor = ((BodyDripRequest *)request)->actor;
    event.actorKey = ((BodyDripRequest *)request)->actor->unique_id;
    body_drip_send_event(&event, 0xE);
    result = effect_create(0x20, group, extraSize + 0x300, 1, eventKey, 1);
    if (result == 0) {
        return 0;
    }
    memcpy(&result->spawn, request, 0xC);
    result->slots = (BodyDripSlot *)(result + 1);
    result->slotsEnd = (BodyDripSlot *)(result + 1) + 0x3C;
    result->attachedCount = 0;
    result->pending = 0.0f;
    bzero(result + 1, 0x2D0);
    result->liquidKind = liquid_get_level_kind();
    return result;
}
void body_drip_release_all(BodyDripEffect *);

void body_drip_free_later(void *effect) {
    body_drip_release_all(effect);
    effect_free_later(effect);
}

void body_drip_free(void *effect) {
    body_drip_release_all(effect);
    effect_free(effect);
}

typedef struct BodyDripRestart {
    u8 unk_0[0x28];
    BodyDripRequest spawn;
} BodyDripRestart;

void *beam_effect_create(BeamEffectParams *, u8, u8, u8, u8, u8, s32, u8, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void collision_get_actor_ground(void *, void *);

void body_drip_update(void *effect) {
    BodyDripEffect *self;
    u8 done;
    const BodyDripEmitter *emitter;
    BodyDripSlot *slot;
    BodyDripSlot *head;
    BodyDripSlot *tail;
    const BodyDripShape *delay;
    u32 available;
    s32 i;
    s32 slotFree;
    u32 skip;
    s32 index;
    BodyDripMotion *state;
    s32 flags;
    f32 drag;

    BeamEffectParams packet;
    BodyDripMotion motion;
    s16 life;
    u8 timed;
    BodyDripRestart *restart;

    self = effect;
    done = 0;
    if (self->spawn.flags & 1) {
        self->spawn.life -= gFrameTicks;
        if (self->spawn.life < 0) {
            done = 1;
        }
    }
    if (!done && (self->spawn.actor->interaction_state == 0 || self->spawn.actor->unique_id != self->spawn.actorKey)) {
        done = 1;
    }
    if (done == 0) {
        if (self->spawn.actor->jointMatrices != NULL) {
            emitter = &gBodyDripEmitters[self->spawn.emitter];
            head = NULL;
            tail = NULL;
            available = 0;
            for (i = 0, slot = self->slots; i < emitter->count; i++, slot++) {
                if (slot->particle != NULL) {
                    slot->particle->previous = slot->particle->position;
                    matrix_transform_offset((f32 *)&emitter->points[i].offset[0], &slot->particle->position.x,
                                  (s32)&self->spawn.actor->jointMatrices[emitter->points[i].joint]);
                    slot->timer -= gFrameTicks;
                    if (slot->timer < 0) {
                        f32 vx;
                        f32 vz;

                        state = &slot->particle->motion;
                        delay = &gBodyDripShapes[state->shape];
                        vx = (slot->particle->position.x - slot->particle->previous.x) * gFrameTimeStepInverse;
                        vz = (slot->particle->position.z - slot->particle->previous.z) * gFrameTimeStepInverse;
                        state->velocity[0] = vx;
                        state->velocity[1] = 0.0f;
                        state->velocity[2] = vz;
                        beam_effect_set_callbacks(slot->particle, 0xD, 0x12, 0, 0xD);
                        slot->particle->timer = (random_u32() % (u32)(delay->lifeRange + 1)) + delay->lifeBase;
                        slot->particle->flags |= 1;
                        slot->particle = NULL;
                        self->attachedCount--;
                        slotFree = 1;
                    } else {
                        slotFree = 0;
                    }
                } else {
                    slotFree = 1;
                }
                if (slotFree != 0) {
                    available++;
                    if (tail == NULL) {
                        tail = slot;
                    }
                    slot->next = head;
                    head = slot;
                }
            }
            if (available != 0) {
                self->pending += emitter->rate * gFrameTimeStep;
                if (self->pending > 1.0f) {
                    drag = 0.2f;
                    {
                        const BodyDripShape *shape;

                        shape = &gBodyDripShapes[emitter->shape];
                        tail->next = head;
                        motion.velocity[0] = 0.0f;
                        motion.velocity[1] = 0.0f;
                        motion.velocity[2] = 0.0f;
                        motion.gravity = -1.0f;
                        motion.horizontalDrag = drag;
                        motion.fadeTime = 0xF;
                        motion.fadeRate = 0x11;
                        motion.previousWeight = 0.0f;
                        motion.tiltScale = drag;
                        motion.shape = emitter->shape;
                        collision_get_actor_ground(&motion.contact, self->spawn.actor);
                        motion.liquidKind = self->liquidKind;
                        packet.texture = gLiquidDripBeamTextures[self->liquidKind];
                        packet.modes = 0x1001;
                        packet.timer = 0x12C;
                        packet.frame = 0;
                        packet.frameSpeed = 0;
                        packet.red = 0;
                        packet.green = 0;
                        packet.blue = 0;
                        packet.colorAlpha = 0xFF;
                        packet.unk_28.x = 0.0f;
                        packet.unk_28.y = 0.0f;
                        packet.unk_28.z = 0.0f;
                        packet.flags = 0;
                        packet.intensity = 0xFF;
                        packet.unk_34.x = 1.0f;
                        packet.unk_34.y = 1.0f;
                        packet.unk_34.z = 1.0f;
                        motion.widthPhase = 0;
                        motion.heightPhase = 0;
                        do {
                            skip = random_u32() % available;
                            while (skip--) {
                                tail = head;
                                head = head->next;
                            }
                            index = head - self->slots;
                            packet.alpha = (random_u32() % 101) + 100;
                            packet.width = 0.0f;
                            packet.height = 0.0f;
                            motion.baseSize = shape->baseSize;
                            motion.amplitude = shape->amplitude;
                            motion.widthStep = (random_u32() % 5) + 4;
                            motion.heightStep = (random_u32() % 5) + 4;
                            matrix_transform_offset((f32 *)&emitter->points[index].offset[0], &packet.position.x,
                                          (s32)&self->spawn.actor->jointMatrices[emitter->points[index].joint]);
                            packet.unk_28 = packet.position;
                            if (self->spawn.actor->waterY < packet.position.y - motion.baseSize.height
                                - motion.amplitude.height) {
                                flags = ((random_u32() % 1) ? 1 : 0) | (gLiquidColorFlags[self->liquidKind] ? 0 : 2);
                                head->particle = beam_effect_create(&packet, 0xC, 0, 0, 0xD, flags, 0x60, 0xFF, 0);
                                if (head->particle != NULL) {
                                    memcpy(&head->particle->motion, &motion, 0x60);
                                    head->timer = (random_u32() % (u32)(emitter->lifeRange + 1)) + emitter->lifeBase;
                                    available--;
                                    head = head->next;
                                    tail->next = head;
                                    self->attachedCount++;
                                }
                            }
                            self->pending -= 1.0f;
                        } while (self->pending > 1.0f && available != 0 && self->attachedCount < emitter->limit);
                    }
                }
            }
        } else {
            done = 1;
            if (self->spawn.flags & 1) {
                timed = 1;
                life = self->spawn.life;
            } else {
                timed = 0;
                life = 0x12C;
            }
            restart = timer_callback_object_create_without_draw_callback(life, -1, 0xD, timed, 8, 0xC, 0xFF, 0);
            if (restart != NULL) {
                memcpy(&restart->spawn, &self->spawn, 0xC);
            }
        }
    }
    if (done != 0) {
        effect_destroy(self);
    }
}
/* Call context: effect_cos_byte: unique active project prototype */

s32 body_drip_update_attached(BeamEffect *beam) {
    u8 angle;
    f32 heightWave;
    f32 widthWave;
    BodyDripMotion *state = (BodyDripMotion *)(beam + 1);

    ((BodyDripMotion *)(beam + 1))->widthPhase += ((BodyDripMotion *)(beam + 1))->widthStep * gFrameTicks;
    ((BodyDripMotion *)(beam + 1))->heightPhase += ((BodyDripMotion *)(beam + 1))->heightStep * gFrameTicks;
    angle = ((BodyDripMotion *)(beam + 1))->widthPhase - 0x40;
    widthWave = effect_cos_byte(angle);
    heightWave = effect_cos_byte(state->heightPhase - 0x40);
    beam->width += ((state->baseSize.width + state->amplitude.width * widthWave) - beam->width) * 0.5f;
    beam->height += ((state->baseSize.height + state->amplitude.height * heightWave) - beam->height) * 0.5f;
    return 1;
}
void double_buffer_get(void *, s16, s32, void **, u8 *);
f32 cosf(f32);
f32 sinf(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void *body_drip_build_vertices(BeamEffect *beam, s16 viewIndex) {
    Vtx_t *vertices;
    void *base;
    f32 cosine;
    f32 sine;
    f32 widthCos;
    f32 heightCos;
    f32 heightSin;
    f32 widthSin;
    f32 negWidthCos;
    f32 projectedSpeed;
    f32 sign;
    f32 angle;
    u8 fresh;

    double_buffer_get(beam->vertexBuffers, viewIndex, 0x40, (void **)&vertices, &fresh);
    base = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(beam->vertexBuffers[viewIndex], beam->templateVertices, 0x40U);
            memcpy((Vtx_t *)beam->vertexBuffers[viewIndex] + 4, beam->templateVertices, 0x40U);
        }
    } else {
        return 0;
    }
    sign = -1.0f;
    projectedSpeed = (gViewYawCos[viewIndex] * (beam->unk_40.x - beam->position.x) -
         (beam->unk_40.z - beam->position.z) * gViewYawSin[viewIndex]) * gFrameTimeStepInverse;
    if (projectedSpeed < 0.0f) {
        sign = 1.0f;
        projectedSpeed = -projectedSpeed;
    }
    angle = ((BodyDripMotion *)(beam + 1))->tiltScale * sqrtf(projectedSpeed);
    if (1.5707964f < angle) angle = 1.5707964f;
    angle *= sign;
    sine = sinf(angle);
    cosine = cosf(angle);
    widthCos = beam->width * cosine;
    widthSin = beam->width * sine;
    heightCos = beam->height * cosine;
    heightSin = beam->height * sine;
    negWidthCos = -widthCos;
    vertices[0].ob[0] = (s32)(beam->position.x + gViewYawCos[viewIndex] * negWidthCos);
    vertices[0].ob[1] = (s32)(beam->position.y + widthSin);
    vertices[0].ob[2] = (s32)(beam->position.z - gViewYawSin[viewIndex] * negWidthCos);
    vertices[0].flag = 0;
    vertices[1].ob[0] = (s32)(beam->position.x + gViewYawCos[viewIndex] * widthCos);
    vertices[1].ob[1] = (s32)(beam->position.y - widthSin);
    vertices[1].ob[2] = (s32)(beam->position.z - gViewYawSin[viewIndex] * widthCos);
    vertices[1].flag = 0;
    vertices[2].ob[0] = (s32)(beam->position.x + gViewYawCos[viewIndex] * (widthCos - heightSin));
    vertices[2].ob[1] = (s32)(beam->position.y - widthSin - heightCos);
    vertices[2].ob[2] = (s32)(beam->position.z - gViewYawSin[viewIndex] * (widthCos - heightSin));
    vertices[2].flag = 0;
    vertices[3].ob[0] = (s32)(beam->position.x + gViewYawCos[viewIndex] * -(widthCos + heightSin));
    vertices[3].ob[1] = (s32)(beam->position.y + widthSin - heightCos);
    vertices[3].ob[2] = (s32)(beam->position.z - gViewYawSin[viewIndex] * -(widthCos + heightSin));
    vertices[3].flag = 0;
    return base;
}

void body_drip_release_all(BodyDripEffect *effect) {
    s32 i;
    BodyDripSlot *entry;
    const BodyDripShape *delay;
    BodyDripMotion *state;

    effect->pending = 0.0f;
    effect->attachedCount = 0;
    entry = effect->slots;
    for (i = 0; i < 0x3C; i++, entry++) {
        state = &entry->particle->motion;
        if (entry->particle != 0) {
            state->velocity[0] = 0.0f;
            state->velocity[1] = 0.0f;
            state->velocity[2] = 0.0f;
            delay = &gBodyDripShapes[state->shape];
            beam_effect_set_callbacks(entry->particle, 0xD, 0x12, 0, 0xD);
            entry->particle->timer = (random_u32() % (u32)(delay->lifeRange + 1)) + delay->lifeBase;
            entry->particle->flags |= 1;
        }
    }
    bzero(effect->slots, 0x2D0);
}
s32 vector_is_in_world(f32 *);
s32 collision_find_ground(f32 *, u16, f32, void *);
void liquid_ripple_create(u8, f32, s16, s32, f32 *, u8, s32);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);

s32 body_drip_update_falling(BodyDripParticle *beam) {
    f32 dx;
    f32 dz;
    f32 dy;
    BodyDripMotion *motion;
    s8 alive;
    f32 oldY;
    f32 oldVelocityZ;
    f32 oldVelocityX;

    oldY = beam->position.y;
    motion = &beam->motion;
    oldVelocityX = motion->velocity[0];
    alive = 1;
    oldVelocityZ = motion->velocity[2];
    motion->velocity[0] *= motion->horizontalDrag * gFrameTimeStep;
    motion->velocity[2] *= motion->horizontalDrag * gFrameTimeStep;
    dx = (motion->velocity[0] + oldVelocityX) * 0.5f * gFrameTimeStep;
    dy = motion->velocity[1] * gFrameTimeStep + motion->gravity * gFrameTimeStep * gFrameTimeStep * 0.5f;
    dz = (motion->velocity[2] + oldVelocityZ) * 0.5f * gFrameTimeStep;
    motion->velocity[1] += motion->gravity * gFrameTimeStep;
    beam->position.x += dx;
    beam->position.y += dy;
    beam->position.z += dz;
    beam->previous.x += dx;
    beam->previous.y += dy;
    beam->previous.z += dz;
    beam->previous.x = beam->position.x + (beam->previous.x - beam->position.x) * motion->previousWeight;
    beam->previous.y = beam->position.y + (beam->previous.y - beam->position.y) * motion->previousWeight;
    beam->previous.z = beam->position.z + (beam->previous.z - beam->position.z) * motion->previousWeight;
    {
        f32 position[3];

        position[0] = beam->position.x;
        position[1] = oldY - beam->height;
        position[2] = beam->position.z;
        if (vector_is_in_world(position) == 0) {
            return 0;
        }
        if (collision_find_ground(position, 0, beam->position.y - beam->height, &motion->contact.groundY) != 0) {
            position[1] = motion->contact.groundY;
            if (motion->contact.surface == 3) {
                liquid_ripple_create(motion->liquidKind, beam->width * beam->height * 0.25f,
                             beam->alpha, (s32)motion->contact.triangleData, position, beam->eventKey, beam->group);
            } else if (random_u32() & 1) {
                liquid_splat_create(motion->liquidKind, beam->width * beam->height * 0.15f,
                             beam->alpha, (s32)motion->contact.triangleData, position, random_u32() % 41U + 0x50,
                             1, 1, 0, beam->eventKey, beam->group);
            } else {
                liquid_splash_sprite_create(motion->liquidKind, beam->width * beam->height * 0.05f,
                             beam->alpha, position, 1, beam->eventKey, beam->group);
            }
            alive = 0;
        }
    }
    return alive;
}
s32 body_drip_fade(BodyDripParticle *beam) {
    s16 timer;
    s32 alphaLimit;

    timer = beam->timer;
    if (timer < beam->motion.fadeTime) {
        alphaLimit = timer;
        alphaLimit *= beam->motion.fadeRate;
        if (alphaLimit < (s32)beam->alpha) {
            beam->alpha = (u8) alphaLimit;
        }
    }
    return 1;
}

void body_drip_restart_update(TimedEffect *effect) {
    Actor *actor;
    BodyDripRequest *request;
    u8 done;

    request = (BodyDripRequest *)(effect + 1);
    actor = request->actor;
    done = 0;
    if (actor->interaction_state == 0) {
        done = 1;
    } else if (actor->unique_id != request->actorKey) {
        done = 1;
    }
    if (!done && (actor->jointMatrices != NULL)) {
        if ((effect->flags & 1) != 0) {
            request->life = effect->timer;
            request->flags |= 1;
        } else {
            request->life = 0x12C;
        }
        done = 1;
        body_drip_create(request, 0, effect->eventKey, effect->link.group);
    }
    if (done) {
        effect_destroy(effect);
    }
}
void effect_follow_owner_event(void *, u8, s32 *, u8 *, void *);

void body_drip_event(void *effect, void *event, u8 code) {
    if (code == 0xD) {
        if (((EffectEvent *)event)->subject.address == (s32)((BodyDripEffect *)effect)->spawn.actor) {
            goto hit2;
        }
        if (((EffectEvent *)event)->unk_04.key != ((BodyDripEffect *)effect)->spawn.actorKey) {
            goto skip;
        }
    hit2:
        ((BodyDripEffect *)effect)->spawn.flags |= 1;
        ((BodyDripEffect *)effect)->spawn.life = 0x64;
    skip:;
    } else if ((code == 0xC) || (code == 0x50) || (code == 0xE)) {
        if (((EffectEvent *)event)->subject.address == (s32)((BodyDripEffect *)effect)->spawn.actor) {
            goto hit;
        }
        if (((EffectEvent *)event)->unk_04.key == ((BodyDripEffect *)effect)->spawn.actorKey) {
        hit:
            effect_destroy(effect);
        }
    } else if (code == 0x4E) {
        effect_destroy(effect);
    } else {
        effect_follow_owner_event(event, code, (s32 *)&((BodyDripEffect *)effect)->spawn,
                                  &((BodyDripEffect *)effect)->spawn.actorKey, effect);
    }
}
void body_drip_restart_event(TimedEffect *effect, EffectEvent *event, u8 code) {
    EffectOwner *owner;

    owner = (EffectOwner *)(effect + 1);
    if ((code == 0xC) || (code == 0xE) || (code == 0x50)) {
        if (event->subject.address == (s32)owner->actor) {
            goto hit;
        }
        if (event->unk_04.key == owner->actorKey) {
        hit:
            effect_destroy(effect);
        }
    } else if (code == 0x4E) {
        effect_destroy(effect);
    } else if (code == 0xD) {
        if (event->subject.address == (s32)owner->actor) {
            goto hit2;
        }
        if (event->unk_04.key != owner->actorKey) {
            goto skip;
        }
    hit2:
        effect->flags |= 1;
        effect->timer = 0x64;
    skip:;
    } else {
        effect_follow_owner_event(event, code, (s32 *)owner, &owner->actorKey, effect);
    }
}
void effect_send_event(s32 *, s32, void *, u8);

void body_drip_send_event(void *event, u8 code) {
    s32 type;

    type = gBodyDripEventType[0];
    timed_effect_send_event(event, code);
    effect_send_event(&type, 1, event, code);
}
