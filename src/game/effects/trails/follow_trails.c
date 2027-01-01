#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/follow_trails.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_render_effect_lifecycles.md
 */

/* Attachment points and their joints.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gFollowTrailPointOffsets[7][3] = {
    { -21.0f, -12.0f, 32.0f },
    { -22.0f, -4.0f, 16.0f },
    { -8.0f, 24.0f, 2.0f },
    { -24.0f, 16.0f, 18.0f },
    { 6.0f, 14.0f, 35.0f },
    { 35.0f, 27.0f, 59.0f },
    { -79.0f, 18.0f, 36.0f },
};
const u8 gFollowTrailPointJoints[7] = { 15, 17, 15, 2, 6, 6, 14 };

void *memcpy(void *, const void *, u32);

s32 follow_trail_create(s16 initialTimer, u8 flags, u8 callbackSet, f32 maxStep,
                  s32 payloadSize, u8 eventKey, s32 group) {
    TimedEffect *result;
    struct {
        s32 trail;
        u8 callbackSet;
        s8 flags;
        f32 position[3];
        f32 maxStep;
    } packet;

    packet.trail = 0;
    packet.flags = 0;
    packet.position[0] = 0.0f;
    packet.position[1] = 0.0f;
    packet.position[2] = 0.0f;
    packet.maxStep = maxStep;
    packet.callbackSet = callbackSet;
    result = timer_callback_object_create((s16)initialTimer, -1, 0x42, -1,
                            (s32)flags, 0x36, payloadSize + 0x18,
                            (s32)eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &packet, 0x18);
    }
    return (s32)result;
}
void follow_trail_start(struct TimedEffect *);
void follow_trail_end();

/* Whom a point follows; actor_point_trail_create fills it in. */
typedef struct FollowTrailActor {
    Actor *actor;
    u8 actorKey;            // the actor's unique_id
    u8 point;               // row of gFollowTrailPointOffsets and gFollowTrailPointJoints
    s8 check;               // row of gFollowTrailChecks, -1 for none
    u8 unk_07;
} FollowTrailActor;

typedef struct FollowTrailLink {
    TrailEffect *trail;     // from follow_trail_start, while the point moves less than maxStep per update
    u8 callbackSet;         // row of gFollowTrailUpdateCallbacks
    u8 flags;               // 1: the position is valid
    u8 unk_06[2];
    Vec3f position;
    f32 maxStep;
    FollowTrailActor owner;
} FollowTrailLink;

typedef struct FollowTrailState {
    TimedEffect *owner;     // the FollowTrailLink effect that made the trail
    Vec3f previous;
    f32 time;
    f32 phase;
    f32 textureS;
} FollowTrailState;

void follow_trail_update(TimedEffect *owner) {
    FollowTrailLink *link;
    Vec3f previous;
    u8 flag;
    Vec3f delta;

    link = (FollowTrailLink *)(owner + 1);
    previous = link->position;
    flag = link->flags & 1;
    if (gFollowTrailUpdateCallbacks[((FollowTrailLink *)(owner + 1))->callbackSet](owner) == 0) {
        owner->timer = -1;
        owner->flags |= 1;
        return;
    }
    if (link->flags & 1) {
        if (flag != 0) {
            delta.x = link->position.x - previous.x;
            delta.y = link->position.y - previous.y;
            delta.z = link->position.z - previous.z;
            if (vector_length(&delta) < link->maxStep) {
                if (link->trail == NULL) {
                    follow_trail_start(owner);
                }
            } else {
                follow_trail_end(owner);
            }
        } else {
            follow_trail_end(owner);
        }
    } else {
        follow_trail_end(owner);
    }
}

void follow_trail_event(void *owner, s32 event, u8 code) {
    u8 *selector;

    selector = &((FollowTrailLink *)((TimedEffect *)owner + 1))->callbackSet;
    if (gFollowTrailEventCallbacks[*selector] != 0) {
        gFollowTrailEventCallbacks[*selector](owner, event, code);
    }
}
void follow_trail_end();

void follow_trail_destroy() {
    follow_trail_end();
}

void follow_trail_free_later(void *owner) {
    follow_trail_destroy(owner);
    timed_effect_free_later(owner);
}

void follow_trail_free(void *owner) {
    follow_trail_destroy(owner);
    timed_effect_free(owner);
}

void actor_point_trails_send_stop(Actor *actor) {
    struct {
        void *actor;
        u8 actorKey;
    } event;

    event.actor = actor;
    event.actorKey = actor->unique_id;
    timed_effect_send_event(&event, 0x3D);
}
void *memcpy(void *, const void *, u32);
s32 follow_trail_create(s16, u8, u8, f32, s32, u8, s32);

void actor_point_trail_create(Actor *actor, u8 point, s8 check, u8 eventKey, s32 group) {
    FollowTrailActor packet;
    s32 effect;

    packet.actor = actor;
    packet.actorKey = actor->unique_id;
    packet.point = point;
    packet.check = check;
    effect = follow_trail_create(0x12C, 0, 0, 12.0f, 8, (s32)eventKey, group);
    if (effect != 0) {
        memcpy((void *)(effect + 0x40), &packet, 8);
    }
}
void effect_forward_owner_event(s32, u8, s32, s32, s32);

void follow_trail_event_actor_point(TimedEffect *owner, EffectEvent *event, u8 code) {
    FollowTrailActor *source;

    source = &((FollowTrailLink *)(owner + 1))->owner;
    if (code == 0x3D) {
        if (event->subject.address == (s32)source->actor) {
            goto hit;
        }
        if (event->unk_04.key == source->actorKey) {
        hit:
            effect_destroy(owner);
        }
    } else {
        effect_forward_owner_event((s32) event, code, (s32) source, (s32) &source->actorKey, (s32) owner);
    }
}
void matrix_transform_offset(const f32 *, f32 *, s32);

s32 follow_trail_update_actor_point(void *owner) {
    FollowTrailActor *packet;
    Actor *actor;
    FollowTrailLink *link;

    link = (FollowTrailLink *)((TimedEffect *)owner + 1);
    packet = &((FollowTrailLink *)((TimedEffect *)owner + 1))->owner;
    actor = packet->actor;
    if (actor->interaction_state == 0 || actor->unique_id != packet->actorKey) {
        return 0;
    }
    if (actor->jointMatrices == NULL) {
        link->flags &= ~1;
        return 1;
    }
    if (actor->extension != 0 &&
        actor->extension->firstPersonView != 0 &&
        (s32)actor->camera != 0) {
        link->flags &= ~1;
        return 1;
    }
    if (actor->opacity != 0xFF) {
        link->flags &= ~1;
        return 1;
    }
    matrix_transform_offset((f32 *)gFollowTrailPointOffsets[packet->point], &link->position.x,
                  (s32)&actor->jointMatrices[gFollowTrailPointJoints[packet->point]]);
    link->flags |= 1;
    if (packet->check != -1) {
        return gFollowTrailChecks[packet->check](owner);
    }
    return 1;
}
s32 follow_trail_check_part_and_animation(TimedEffect *effect) {
    FollowTrailLink *state = (FollowTrailLink *)(effect + 1);
    Actor *owner = ((FollowTrailLink *)(effect + 1))->owner.actor;

    if ((owner->hiddenParts & 2) || (owner->animationId.uh == 4) ||
        (owner->animationId.uh == 0xA) || (owner->animationId.uh == 0xC)) {
        state->flags &= ~1;
    }
    return 1;
}
s32 follow_trail_check_not_idle(TimedEffect *effect) {
    Actor *actor;
    FollowTrailLink *link;

    actor = ((FollowTrailLink *)(effect + 1))->owner.actor;
    link = (FollowTrailLink *)(effect + 1);
    if (actor->animationId.uh == 0) {
        link->flags = (u8)(link->flags & 0xFFFE);
    }
    return 1;
}
s32 follow_trail_check_out_of_water(TimedEffect *effect) {
    Actor *actor;
    FollowTrailLink *link;
    u8 temp_t7;

    actor = ((FollowTrailLink *)(effect + 1))->owner.actor;
    link = (FollowTrailLink *)(effect + 1);
    if (actor->in_water != 0) {
        link->flags = (u8)(link->flags & 0xFFFE);
    }
    return 1;
}
void follow_trail_end(TimedEffect *owner) {
    FollowTrailState *state;
    TrailEffect **strip;

    strip = &((FollowTrailLink *)(owner + 1))->trail;
    if (*strip != 0) {
        state = (*strip)->data;
        (*strip)->updateCallback2 = 0;
        (*strip)->flags &= 0xFFFD;
        (*strip)->flags |= 8;
        (*strip)->flags |= 1;
        (*strip)->timer = 0x14;
        state->owner = 0;
        *strip = 0;
    }
}
void *trail_effect_create(TrailEffectParams *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

typedef struct FollowTrailInitialState {
    void *owner;
    Vec3f position;
    f32 initialValues[3];
} FollowTrailInitialState;

void follow_trail_start(TimedEffect *owner) {
    TrailEffect *result;
    struct {
        TrailEffectParams spawn;
        FollowTrailInitialState link;
    } locals;
    Vec3f *source;

    locals.link.owner = owner;
    source = &((FollowTrailLink *)(owner + 1))->position;
    locals.link.position = *source;
    locals.link.initialValues[0] = 0.0f;
    locals.link.initialValues[1] = 0.0f;
    locals.link.initialValues[2] = 0.0f;
    locals.spawn.capacity = 0x19;
    locals.spawn.position = *source;
    locals.spawn.timer = 0x12C;
    locals.spawn.flags = 0x76;
    locals.spawn.callbackSet = 0x12;
    locals.spawn.updateCallback3 = 4;
    locals.spawn.groundMaterial = 0;
    result = trail_effect_create(&locals.spawn, (void *)0x20, 0x1C, 0xD,
                           0x10, 0x10, 0, 0, 0,
                           owner->eventKey,
                           owner->link.group);
    if (result != 0) {
        source = result->data;
        memcpy(source, &locals.link, 0x1C);
        ((FollowTrailLink *)(owner + 1))->trail = result;
    }
}
void follow_trail_raise_point(Vec3f *, f32 *, f32);

typedef struct FollowTrailPoint {
    Vec3f position;
    f32 velocityY;
    f32 length;
    u8 alpha;
    u8 unk_15[3];
    f32 textureS;
} FollowTrailPoint;

s32 follow_trail_update_points(TrailEffect *trail) {
    FollowTrailPoint *points;

    points = trail->points;
    if ((trail->count < 2) &&
        (trail->flags & 8)) {
        return 0;
    } else {
        s32 index = trail->head;

        while (index != trail->tail) {
            FollowTrailPoint *point;

            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            point = &points[index];
            follow_trail_raise_point(&point->position, &point->velocityY, gFrameTimeStep);
        }
    }
    if (trail->count > 0) {
        trail->lightPosition = points[trail->tail].position;
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    return 1;
}
typedef struct FollowTrailStrip {
    u8 unk_00[0x10];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x65];
    FollowTrailPoint *points;
    FollowTrailState *state;
} FollowTrailStrip;

s32 follow_trail_sample(FollowTrailStrip *trail) {
    FollowTrailState *state;
    FollowTrailPoint *points;
    Vec3f endpoint;
    TimedEffect *owner;
    f32 phase;
    f32 reciprocal;
    f32 xDifference;
    f32 yDifference;
    f32 zDifference;
    f32 time;
    f32 timeStep;
    Vec3f position;
    f32 xStep;
    f32 yStep;
    f32 zStep;

    state = trail->state;
    points = trail->points;
    owner = state->owner;
    if (!(((FollowTrailLink *)(owner + 1))->flags & 1)) {
        return 0;
    }
    endpoint = ((FollowTrailLink *)(owner + 1))->position;
    trail->position = endpoint;
    state->phase += 0.25f * gFrameTimeStep;
    phase = state->phase;
    if (phase > 1.0f) {
        reciprocal = 1.0f / phase;
        time = state->time + gFrameTimeStep;
        position = state->previous;
        xDifference = endpoint.x - state->previous.x;
        yDifference = endpoint.y - state->previous.y;
        zDifference = endpoint.z - state->previous.z;
        timeStep = time * reciprocal;
        xStep = xDifference * reciprocal;
        yStep = yDifference * reciprocal;
        zStep = zDifference * reciprocal;
        do {
            FollowTrailPoint *point = &points[trail->head];
            point->position = position;
            point->velocityY = 0.0f;
            point->length = 0.0f;
            point->alpha = 0;
            point->textureS = 0.0f;
            follow_trail_raise_point((Vec3f *)point, &point->velocityY, time);
            trail->head++;
            time -= timeStep;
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
            position.x += xStep;
            position.y += yStep;
            position.z += zStep;
            state->phase -= 1.0f;
        } while (state->phase > 1.0f);
        state->previous = position;
        state->time = time;
    }
    return 1;
}
f32 math_wrap_range(f32, f32, f32);

s32 follow_trail_trim_and_fade(FollowTrailStrip *trail) {
    f32 fraction;
    f32 inverse;
    f32 total;
    f32 fadeStart;
    f32 fadeSpan;
    Vec3f delta;
    f32 walkDistance;
    f32 fadeDistance;
    Vec3f *previous;
    FollowTrailPoint *points;
    FollowTrailState *state;
    s32 index;
    s32 walkIndex;
    s32 fadeIndex;
    f32 reciprocal;
    f32 measuredLength;

    state = trail->state;
    points = trail->points;
    if (trail->count >= 2) {
        total = 0.0f;
        index = trail->head;
        if (trail->flags & 2) {
            previous = &trail->position;
        } else {
            index--;
            if (index < 0) index = trail->capacity - 1;
            previous = &points[index].position;
        }
        do {
            FollowTrailPoint *point;

            index--;
            if (index < 0) index = trail->capacity - 1;
            point = &points[index];
            delta.x = point->position.x - previous->x;
            delta.y = point->position.y - previous->y;
            delta.z = point->position.z - previous->z;
            measuredLength = vector_length(&delta);
            total += measuredLength;
            point->length = measuredLength;
            if (total > 80.0f) {
                if (point->length != 0) {
                    f32 excess;

                    inverse = 1.0f / point->length;
                    excess = total - 80.0f;
                    fraction = excess * inverse;
                    point->position.x -= delta.x * fraction;
                    point->position.y -= delta.y * fraction;
                    point->position.z -= delta.z * fraction;
                    point->length *= 1.0f - fraction;
                }
                total = 80.0f;
                while (index != trail->tail) {
                    trail->tail++;
                    if (trail->tail == trail->capacity) trail->tail = 0;
                    trail->count--;
                }
            }
            previous = &point->position;
        } while (index != trail->tail);
    }
    if (trail->count >= 2) {
        state->textureS += -41.0f * gFrameTimeStep;
        state->textureS = math_wrap_range(state->textureS, 16383.0f, -16384.0f);
        walkDistance = 0.0f;
        walkIndex = trail->head;
        do {
            FollowTrailPoint *walkPoint;
            f32 phase;

            walkIndex--;
            if (walkIndex < 0) walkIndex = trail->capacity - 1;
            walkPoint = &points[walkIndex];
            walkDistance += walkPoint->length;
            phase = state->textureS + walkDistance * 46.879997f;
            walkPoint->textureS = math_wrap_range(phase,
                                               16383.0f, -16384.0f);
        } while (walkIndex != trail->tail);
    }
    if (trail->count >= 2) {
        fadeDistance = 0.0f;
        fadeStart = total * 0.29900002f;
        fadeIndex = trail->head;
        fadeSpan = total - fadeStart;
        reciprocal = 1.0f / fadeSpan;
        do {
            FollowTrailPoint *fadePoint;

            fadeIndex--;
            if (fadeIndex < 0) fadeIndex = trail->capacity - 1;
            fadePoint = &points[fadeIndex];
            if (fadeStart < fadeDistance) {
                f32 remainder;
                f32 alpha;

                remainder = fadeDistance - fadeStart;
                if (fadeSpan < remainder) remainder = fadeSpan;
                alpha = (fadeSpan - remainder) * reciprocal * 60.0f;
                fadePoint->alpha = (u32)alpha;
            } else {
                fadePoint->alpha = 60;
            }
            fadeDistance += fadePoint->length;
        } while (fadeIndex != trail->tail);
    }
    return 1;
}


typedef struct FollowTrailVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} FollowTrailVertex;

void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *follow_trail_draw(FollowTrailStrip *trail, Gfx *gdl, s16 view) {
    FollowTrailState *state;
    Vec3f next;
    Vec3f previous;
    s32 index;
    s32 last;
    FollowTrailPoint *points;
    u8 flag;
    u8 previousAlpha;
    u8 alpha;
    f32 xOffset;
    f32 zOffset;
    f32 previousS;
    f32 s;
    u8 scale;
    FollowTrailVertex *vtx;

    if (trail->count < 2) {
        return gdl;
    }
    points = trail->points;
    state = trail->state;
    double_buffer_get(((TrailEffect *)trail)->buffers, view, (trail->capacity * 2 + 10) * sizeof(FollowTrailVertex),
                      (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    flag = 1;
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[31], 0, 0, 0, 0, 0x1F, 0, 0, &flag, 0x3E);
    gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
    gdl = render_set_combine_mode(gdl, 0x4C, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[1][0] | gRenderModes[1][1], &flag);
    if (trail->flags & 2) {
        index = trail->head - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        previous = trail->position;
        previousAlpha = 0;
        previousS = state->textureS;
    } else {
        s32 cursor;

        cursor = trail->head - 1;
        if (cursor < 0) {
            cursor = trail->capacity - 1;
        }
        index = cursor - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        previous = points[cursor].position;
        previousAlpha = points[cursor].alpha;
        previousS = points[cursor].textureS;
    }
    next = points[index].position;
    xOffset = gViewYawCos[view] * 5.5f;
    zOffset = gViewYawSin[view] * 5.5f;
    alpha = points[index].alpha;
    s = points[index].textureS;
    if (trail->flags & 8) {
        scale = (u8)(((TrailEffect *)trail)->timer * 12);
    } else {
        scale = 0xFF;
    }
    previousAlpha = (previousAlpha * scale) >> 8;
    vtx->x = previous.x + xOffset;
    vtx->y = previous.y;
    vtx->z = previous.z - zOffset;
    vtx->s = previousS;
    vtx->t = 0x800;
    vtx->r = 0xFF;
    vtx->g = 0xFF;
    vtx->b = 0xFF;
    vtx->a = previousAlpha;
    vtx->flag = 0;
    vtx++;
    vtx->x = previous.x - xOffset;
    vtx->y = previous.y;
    vtx->z = previous.z + zOffset;
    vtx->s = previousS;
    vtx->t = 0;
    vtx->r = 0xFF;
    vtx->g = 0xFF;
    vtx->b = 0xFF;
    vtx->a = previousAlpha;
    vtx->flag = 0;
    vtx++;
    do {
        alpha = (alpha * scale) >> 8;
        vtx->x = next.x + xOffset;
        vtx->y = next.y;
        vtx->z = next.z - zOffset;
        vtx->s = s;
        vtx->t = 0x800;
        vtx->r = 0xFF;
        vtx->g = 0xFF;
        vtx->b = 0xFF;
        vtx->a = alpha;
        vtx->flag = 0;
        vtx++;
        vtx->x = next.x - xOffset;
        vtx->y = next.y;
        vtx->z = next.z + zOffset;
        vtx->s = s;
        vtx->t = 0;
        vtx->r = 0xFF;
        vtx->g = 0xFF;
        vtx->b = 0xFF;
        vtx->a = alpha;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP1Triangle(gdl++, 0, 1, 2, 0);
        gSP1Triangle(gdl++, 1, 3, 2, 0);
        if (s < previousS) {
            memcpy(vtx, vtx - 2, 0x20);
            vtx[-2].s -= 0x8000;
            vtx++;
            vtx[-2].s -= 0x8000;
            vtx++;
        }
        last = index;
        index--;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        next = points[index].position;
        alpha = points[index].alpha;
        previousS = points[last].textureS;
        s = points[index].textureS;
    } while (last != trail->tail);
    return gdl;
}

void follow_trail_raise_point(Vec3f *position, f32 *velocityY, f32 time) {
    f32 oldVelocityY;

    oldVelocityY = *velocityY;
    *velocityY += 0.23400001f * time;
    position->y = (f32) (position->y + ((oldVelocityY * time) + (0.117000006f * (time * time))));
}
void follow_trail_unlink(TrailEffect *trail) {
    register void **link = (void **)trail->data;
    register void *owner = *link;

    if (owner) {
        ((FollowTrailLink *)((TimedEffect *)owner + 1))->trail = NULL;
    }
}
/* Call context: follow_trail_unlink: unique active project prototype */
void follow_trail_strip_free_later(void *trail) {
    follow_trail_unlink(trail);
    trail_effect_free_later(trail);
}
/* Call context: follow_trail_unlink: unique active project prototype */
void follow_trail_strip_free(void *trail) {
    follow_trail_unlink(trail);
    trail_effect_free(trail);
}

/*
 * This unit's complete .data section, 0x8008FCA0-0x8008FCB4 plus end-of-object
 * padding to 0x8008FCC0: the test table indexed by the byte at 0x2C, the
 * message table and the packet table, all holding this unit's functions.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gFollowTrailUpdateCallbacks[])(void *) = { follow_trail_update_actor_point };
void (*gFollowTrailEventCallbacks[])(void *, s32, u8) = { (void (*)(void *, s32, u8))follow_trail_event_actor_point };
s32 (*gFollowTrailChecks[])(void *) = {
    (s32 (*)(void *))follow_trail_check_part_and_animation,
    (s32 ( *)(void*))follow_trail_check_not_idle,
    (s32 ( *)(void*))follow_trail_check_out_of_water,
};
