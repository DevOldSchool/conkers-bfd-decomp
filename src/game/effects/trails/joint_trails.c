#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/joint_trails.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

void trail_effect_send_event(u8 *arg0, u8 arg1);
void joint_trail_stop(u8 arg0);

void joint_trail_stop(u8 kind) {
    u8 data[4];

    data[0] = kind;
    trail_effect_send_event(data, 6);
}
typedef struct JointTrailControl {
    u8 unk_0[6];
    u8 flags;
} JointTrailControl;

typedef struct JointTrailControlView {
    u8 unk_0[0x1E];
    u16 flags;
    u8 unk_20[0x10];
    u8 updateCallback2;
    u8 unk_31[0x67];
    JointTrailControl *packet;
} JointTrailControlView;

void joint_trail_stop_emitting(JointTrailControlView *trail) {
    JointTrailControl *packet;

    packet = trail->packet;
    trail->updateCallback2 = 0;
    trail->flags &= ~2;
    packet->flags = (packet->flags |= 1) | 4;
}
/* Call context: actor_detach_effect: unique active project prototype */
void joint_trail_free_later(TrailEffect *trail) {
    void **owner;

    owner = (void **)trail->data;
    actor_detach_effect(trail, *owner);
    trail_effect_free_later(trail);
}
/* Call context: actor_detach_effect: unique active project prototype */
void joint_trail_free(TrailEffect *trail) {
    void **owner;

    owner = (void **)trail->data;
    actor_detach_effect(trail, *owner);
    trail_effect_free(trail);
}

typedef struct JointTrailActor {
    s32 active;
    u8 unk_4[0x10];
    Vec3f position;
    u8 unk_20[0x1B];
    u8 generation;
    u8 unk_3C[0x2B8];
    void *links;
} JointTrailActor;

typedef struct JointTrailSpec {
    f32 accelerationY;
    f32 emissionRate;
    u8 environmentShade;
    u8 unk_9[3];
    s32 capacity;
    u8 jointIndex;
    u8 unk_11[3];
    Vec3f position;
    s16 fade;
    s16 delay;
    s16 fadeRate;
    u8 unk_26[2];
    f32 halfWidth;
    f32 widthRate;
    f32 horizontalDamping;
    f32 jointBlend;
    s16 shadeStep;
    s16 shadeRange;
    u8 headFadeCount;
    u8 headFadeStep;
    u8 tailFadeCount;
    u8 tailFadeStep;
} JointTrailSpec;

/* The settings of the particle trails that joint_trail_create attaches to an actor, one row per kind. joint_trail_pair_start
 * asks for rows 3 and 4, cutscene_events for row 0, and joint_trail_restart_update for the row stored in a timed effect; the
 * count of 5 is the highest constant index and the space up to the next object.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const JointTrailSpec gJointTrailTypes[5] = {
    { 0.6f, 0.37f, 255, { 0 }, 11, 22, { 0 }, { 0.0f, 45.0f, 0.0f }, 255, 6, 18, { 0 }, 4.0f, 0.4f, 0.3f, 1.0f, 0, 7, 2, 127, 2, 127 },
    { 0.6f, 0.37f, 255, { 0 }, 11, 6, { 0 }, { 35.0f, 27.0f, 59.0f }, 100, 6, 4, { 0 }, 7.0f, 0.6f, 0.3f, 0.4f, 0, 32, 2, 127, 2, 127 },
    { 0.14999999f, 0.38f, 255, { 0 }, 10, 15, { 0 }, { -21.0f, -12.0f, 32.0f }, 150, 16, 6, { 0 }, 2.8f, 0.099999994f, 0.3f, 1.0f, 0, 5, 2, 127, 2, 127 },
    { 0.14999999f, 0.38f, 127, { 0 }, 15, 4, { 0 }, { -5.3f, -93.0f, 39.0f }, 150, 45, 7, { 0 }, 6.2000003f, 0.17f, 0.3f, 0.5f, 0, 7, 2, 127, 2, 127 },
    { 0.14999999f, 0.38f, 127, { 0 }, 15, 9, { 0 }, { 5.3f, -93.0f, 39.0f }, 150, 45, 7, { 0 }, 6.2000003f, 0.17f, 0.3f, 0.5f, 0, 7, 2, 127, 2, 127 },
};

typedef struct JointTrailState {
    void *owner;
    u8 generation;
    u8 index;
    u8 flags;
    u8 shade;
    Vec3f position;
    Vec3f transformed;
    f32 elapsed;
    f32 accelerationY;
    f32 emissionRate;
    f32 emissionAccumulator;
    f32 horizontalDamping;
    f32 widthRate;
    f32 initialHalfWidth;
    f32 jointBlend;
    u8 environmentShade;
    u8 unk_41;
    s16 fade;
    s16 delay;
    s16 fadeRate;
    s16 shadeStep;
    s16 shadeRange;
    u8 kind;
    u8 unk_4D[3];
    Vec3f origin;
    u8 headFadeCount;
    u8 headFadeStep;
    u8 tailFadeCount;
    u8 tailFadeStep;
} JointTrailState;

struct JointTrailTransform;
s32 joint_trail_get_point(struct JointTrailTransform *, f32 *, f32, f32, f32, f32);
void *memcpy(void *, const void *, u32);
void *trail_effect_create(TrailEffectParams *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

s32 joint_trail_create(void *owner, s32 kind, s16 lifetime, u8 timed, u8 eventKey, s32 group) {
    struct {
        JointTrailState data;
        TrailEffectParams spawn;
    } locals;
    JointTrailControlView *result;
    s32 flags;
    const JointTrailSpec *spec;

    if (owner == 0) {
        return 0;
    }
    locals.data.elapsed = 0.0f;
    locals.data.origin.x = ((JointTrailActor *)owner)->position.x;
    spec = &gJointTrailTypes[kind];
    locals.data.origin.y = ((JointTrailActor *)owner)->position.y;
    locals.data.origin.z = ((JointTrailActor *)owner)->position.z;
    locals.data.owner = owner;
    locals.data.generation = ((JointTrailActor *)owner)->generation;
    locals.data.flags = 2;
    locals.data.shade = 0;
    locals.data.kind = kind;
    locals.spawn.timer = lifetime;
    locals.data.emissionAccumulator = 0.0f;
    flags = timed ? 1 : 0;
    locals.spawn.flags = flags | 2;
    locals.data.accelerationY = spec->accelerationY;
    locals.data.emissionRate = spec->emissionRate;
    locals.data.environmentShade = spec->environmentShade;
    locals.spawn.capacity = spec->capacity;
    locals.data.index = spec->jointIndex;
    locals.data.position = spec->position;
    locals.data.fade = spec->fade;
    locals.data.delay = spec->delay;
    locals.data.fadeRate = spec->fadeRate;
    locals.data.initialHalfWidth = spec->halfWidth;
    locals.data.widthRate = spec->widthRate;
    locals.data.horizontalDamping = spec->horizontalDamping;
    locals.data.jointBlend = spec->jointBlend;
    locals.data.shadeStep = spec->shadeStep;
    locals.data.shadeRange = spec->shadeRange;
    locals.data.headFadeCount = spec->headFadeCount;
    locals.data.headFadeStep = spec->headFadeStep;
    locals.data.tailFadeCount = spec->tailFadeCount;
    locals.data.tailFadeStep = spec->tailFadeStep;
    if (joint_trail_get_point((struct JointTrailTransform *)&locals.data,
                      &locals.spawn.position.x, 0.0f, 0.0f, 0.0f, 1.0f) != 0) {
        locals.data.transformed = locals.spawn.position;
        locals.spawn.flags |= 4;
    }
    locals.spawn.callbackSet = 4;
    result = trail_effect_create(&locals.spawn, (void *)0x60, 0x24, 3, 3, 3,
                           0, 0, 0, eventKey, group);
    if (result != 0) {
        memcpy(result->packet, &locals.data, sizeof(locals.data));
    }
    return (s32)result;
}
typedef struct JointTrailParticle {
    Vec3f position;
    Vec3f velocity;
    f32 halfWidth;
    s16 fade;
    s16 delay;
    u8 alphaScale;
    u8 shade;
    u8 unk_22[2];
} JointTrailParticle;

typedef struct JointTrail {
    u8 unk_0[0x10];
    Vec3f current;
    s16 lifetime;
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 unk_2F[0x25];
    Vec3f position;
    u8 unk_60[0x34];
    JointTrailParticle *particles;
    JointTrailState *data;
} JointTrail;

s32 joint_trail_update_particles(JointTrail *trail) {
    s16 delay;
    s32 offset;
    s32 base;
    s32 index;
    JointTrailParticle *particle;
    JointTrailParticle *velocity;
    JointTrailState *data;

    data = trail->data;
    base = (s32)trail->particles;
    if (trail->count < 2 && (data->flags & 1)) {
        return 0;
    }
    index = trail->tail;
    if (index != trail->head) {
        do {
            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            offset = index * 0x24;
            particle = (JointTrailParticle *)(offset + base);
            particle->alphaScale = 0xFF;
            velocity = &((JointTrailParticle *)base)[index];
            delay = particle->delay;
            particle->velocity.x *= data->horizontalDamping;
            particle->velocity.y += data->accelerationY * gFrameTimeStep;
            particle->velocity.z *= data->horizontalDamping;
            particle->position.x += velocity->velocity.x * gFrameTimeStep;
            particle->position.y += velocity->velocity.y * gFrameTimeStep;
            particle->position.z += velocity->velocity.z * gFrameTimeStep;
            if (delay > 0) {
                particle->delay = delay - gFrameTicks;
            } else {
                particle->fade -= gFrameTicks * data->fadeRate;
            }
            particle->halfWidth += gFrameTimeStep * data->widthRate;
            if (particle->fade < 0) {
                data->flags &= ~2;
                if (index != trail->head) {
                    do {
                        trail->head++;
                        if (trail->head == trail->capacity) {
                            trail->head = 0;
                        }
                        trail->count--;
                    } while (index != trail->head);
                }
                ((JointTrailParticle *)(base + trail->head * 0x24))->fade = 0;
            }
        } while (index != trail->head);
    }
    if (trail->count > 0) {
        trail->position = ((JointTrailParticle *)base)[trail->head].position;
    } else {
        trail->position.x = 0.0f;
        trail->position.y = 0.0f;
        trail->position.z = 0.0f;
    }
    return 1;
}

typedef struct JointTrailTimerLink {
    u8 *actor;
    u8 generation;
    u8 unk_5[3];
    s32 kindOrTicks;
} JointTrailTimerLink;

typedef struct JointTrailLinkedTimer {
    u8 unk_0[0x28];
    JointTrailTimerLink link;
} JointTrailLinkedTimer;

s32 joint_trail_update(JointTrail *trail) {
    JointTrailState *data;
    JointTrailParticle *base;
    JointTrailActor *actor;
    f32 oldX;
    f32 oldZ;
    JointTrailTimerLink link;
    s32 initialized;
    JointTrailLinkedTimer *effect;

    data = trail->data;
    base = trail->particles;
    actor = data->owner;
    if (actor->active == 0) {
        return 0;
    }
    if (actor->generation != data->generation) {
        return 0;
    }
    initialized = 0;
    if (!(trail->flags & 4)) {
        if (joint_trail_get_point((struct JointTrailTransform *)data, &trail->current.x, 0.0f, 0.0f, 0.0f,
             1.0f) != 0) {
            initialized = 1;
            data->transformed = trail->current;
            trail->flags |= 4;
        } else {
            return 1;
        }
    }
    oldX = trail->current.x;
    oldZ = trail->current.z;
    if (initialized == 0 &&
        joint_trail_get_point((struct JointTrailTransform *)data, &trail->current.x,
                      trail->current.x, trail->current.y, trail->current.z, data->jointBlend) == 0) {
        joint_trail_stop_emitting((JointTrailControlView *)trail);
        link.actor = data->owner;
        link.generation = ((JointTrailActor *)data->owner)->generation;
        link.kindOrTicks = data->kind;
        effect = timer_callback_object_create_without_draw_callback(trail->lifetime, -1, 8,
            (trail->flags & 1) ? 1 : 0, 2, 0xC, 0xFF, 0);
        if (effect != NULL) {
            memcpy(&effect->link, &link, sizeof(link));
            if (attached_effect_find_object(((JointTrailActor *)data->owner)->links, trail, NULL) != 0) {
                actor_attach_effect((s32)effect, (s32)data->owner, 0x11);
            }
        }
        return 1;
    }
    data->emissionAccumulator += data->emissionRate * gFrameTimeStep;
    if (data->emissionAccumulator > 1.0f) {
        f32 time;
        f32 stepTime;
        Vec3f delta;
        f32 widthDelta;
        Vec3f position;
        f32 halfWidth;
        f32 stepX;
        f32 stepY;
        f32 stepZ;
        f32 widthStep;
        Vec3f velocity;
        f32 inverse;

        inverse = 1.0f / data->emissionAccumulator;
        time = data->elapsed + gFrameTimeStep;
        stepTime = time * inverse;
        position = data->transformed;
        halfWidth = data->initialHalfWidth + data->widthRate * time;
        delta.x = trail->current.x - data->transformed.x;
        delta.y = trail->current.y - data->transformed.y;
        delta.z = trail->current.z - data->transformed.z;
        widthDelta = data->initialHalfWidth - halfWidth;
        stepX = delta.x * inverse;
        stepY = delta.y * inverse;
        stepZ = delta.z * inverse;
        widthStep = widthDelta * inverse;
        velocity.x = (trail->current.x - oldX) * gFrameTimeStepInverse;
        velocity.y = 0.0f;
        velocity.z = (trail->current.z - oldZ) * gFrameTimeStepInverse;
        do {
            JointTrailParticle *particle;

            particle = &base[trail->tail];
            particle->position.x = position.x;
            particle->position.y = position.y;
            particle->position.z = position.z;
            particle->velocity = velocity;
            particle->shade = data->shade;
            particle->halfWidth = halfWidth;
            particle->fade = data->fade;
            particle->delay = data->delay;
            data->shade += data->shadeStep + random_u32() % (u32)(data->shadeRange + 1);
            particle->alphaScale = 0xFF;
            particle->velocity.y += data->accelerationY * time;
            particle->position.x += particle->velocity.x * time;
            particle->position.y += particle->velocity.y * time;
            particle->position.z += particle->velocity.z * time;
            time -= stepTime;
            trail->tail++;
            if (trail->tail == trail->capacity) {
                trail->tail = 0;
            }
            trail->count++;
            if (trail->tail == trail->head) {
                trail->head++;
                if (trail->head == trail->capacity) {
                    trail->head = 0;
                }
                trail->count--;
            }
            position.x += stepX;
            position.y += stepY;
            position.z += stepZ;
            halfWidth += widthStep;
            data->emissionAccumulator -= 1.0f;
        } while (data->emissionAccumulator > 1.0f);
        data->transformed = position;
        data->elapsed = time;
    }
    // RULE-EXCEPTION: block scope, the reference has no function-scope homes for these locals (time is at 0xCC, 16 bytes lower otherwise) and keeps li $s3,36 (0x1519D924) ahead of lw $a1,0($s2) (0x1519D928); at function scope the score is 664
    {
        s32 index;
        f32 dx;
        f32 dy;
        f32 dz;

        actor = data->owner;
        dx = actor->position.x - data->origin.x;
        dy = actor->position.y - data->origin.y;
        dz = actor->position.z - data->origin.z;
        index = trail->tail;
        if (index != trail->head) {
            do {
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                (base + index)->position.x += dx;
                (base + index)->position.y += dy;
                (base + index)->position.z += dz;
            } while (index != trail->head);
            actor = data->owner;
        }
        data->origin.x = actor->position.x;
        data->origin.y = actor->position.y;
        data->origin.z = actor->position.z;
    }
    return 1;
}
typedef struct JointTrailVertex {
    s16 x, y, z;
    u16 flags;
    s16 s, t;
    u8 r, g, b, a;
} JointTrailVertex;

s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
void double_buffer_get(void *, s16, s32, void **, u8 *);

Gfx *joint_trail_draw(JointTrail *trail, Gfx *gdl, s16 view) {
    JointTrailVertex *vtx;
    JointTrailState *data;
    JointTrailParticle *particles;
    Vec3f next;
    Vec3f position;
    s32 index;
    s32 previous;
    u8 shade;
    u8 previousShade;
    s16 alpha;
    s16 previousAlpha;
    u8 flag;
    f32 widthZ;
    f32 widthX;
    f32 previousWidthZ;
    f32 previousWidthX;
    s32 cursor;

    if (trail->count >= 2) {
        double_buffer_get(((TrailEffect *)trail)->buffers, view,
                          (trail->capacity * 2 + 10) * sizeof(JointTrailVertex), (void **)&vtx, NULL);
        if (vtx != NULL) {
            data = trail->data;
            particles = trail->particles;
            flag = 1;
            if (data->flags & 2) {
                s16 remaining;
                u8 fade;

                fade = 0;
                remaining = data->headFadeCount;
                cursor = trail->head;
                do {
                    particles[cursor].alphaScale = fade;
                    cursor++;
                    fade += data->headFadeStep;
                    if (cursor == trail->capacity) {
                        cursor = 0;
                    }
                    remaining--;
                } while (remaining != 0 && cursor != trail->tail);
            }
            if (data->flags & 4) {
                s16 remaining;
                u8 fade;

                fade = 0;
                remaining = data->tailFadeCount;
                cursor = trail->tail - 1;
                if (cursor < 0) {
                    cursor = trail->capacity - 1;
                }
                do {
                    particles[cursor].alphaScale = (particles[cursor].alphaScale * fade) >> 8;
                    cursor--;
                    fade += data->tailFadeStep;
                    if (cursor < 0) {
                        cursor = trail->capacity - 1;
                    }
                    remaining--;
                } while (remaining != 0 && cursor != trail->tail);
            }
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[31], 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            gdl = render_set_env_color(gdl, data->environmentShade, data->environmentShade, data->environmentShade,
                                       0xFF, &flag);
            gdl = render_set_combine_mode(gdl, 6, &flag);
            gdl = render_set_geometry_mode(gdl, 1, 0x160600);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (trail->flags & 2) {
                index = trail->tail - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                position = trail->current;
                previousShade = particles[index].shade;
                previousWidthX = particles[index].halfWidth * gViewYawCos[view];
                previousWidthZ = particles[index].halfWidth * gViewYawSin[view];
                previousAlpha = (particles[index].fade * particles[index].alphaScale) >> 8;
            } else {
                previous = trail->tail - 1;
                if (previous < 0) {
                    previous = trail->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                position = particles[previous].position;
                previousWidthX = particles[previous].halfWidth * gViewYawCos[view];
                previousShade = particles[previous].shade;
                previousWidthZ = particles[previous].halfWidth * gViewYawSin[view];
                previousAlpha = (particles[previous].fade * particles[previous].alphaScale) >> 8;
            }
            next = particles[index].position;
            alpha = (particles[index].fade * particles[index].alphaScale) >> 8;
            shade = particles[index].shade;
            widthX = particles[index].halfWidth * gViewYawCos[view];
            widthZ = particles[index].halfWidth * gViewYawSin[view];
            vtx->x = position.x + previousWidthX;
            vtx->y = position.y;
            vtx->z = position.z - previousWidthZ;
            vtx->s = previousShade << 6;
            vtx->t = 0x7C0;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = previousAlpha;
            vtx->flags = 0;
            vtx++;
            vtx->x = position.x - previousWidthX;
            vtx->y = position.y;
            vtx->z = position.z + previousWidthZ;
            vtx->s = previousShade << 6;
            vtx->t = 0;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = previousAlpha;
            vtx->flags = 0;
            vtx++;
            do {
                vtx->x = next.x + widthX;
                vtx->y = next.y;
                vtx->z = next.z - widthZ;
                vtx->s = shade << 6;
                vtx->t = 0x7C0;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = alpha;
                vtx->flags = 0;
                vtx++;
                vtx->x = next.x - widthX;
                vtx->y = next.y;
                vtx->z = next.z + widthZ;
                vtx->s = shade << 6;
                vtx->t = 0;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = alpha;
                vtx->flags = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (previousShade < shade) {
                    memcpy(vtx, vtx - 2, 0x20);
                    vtx[-2].s -= 0x4000;
                    vtx++;
                    vtx[-2].s -= 0x4000;
                    vtx++;
                }
                previous = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                if (previous != trail->head) {
                    previousShade = shade;
                    position = particles[previous].position;
                    next = particles[index].position;
                    alpha = (particles[index].fade * particles[index].alphaScale) >> 8;
                    widthX = particles[index].halfWidth * gViewYawCos[view];
                    shade = particles[index].shade;
                    widthZ = particles[index].halfWidth * gViewYawSin[view];
                }
            } while (previous != trail->head);
        }
    }
    return gdl;
}

void joint_trail_event(void *owner, void *event, u8 eventType) {
    s32 ownerAddress;
    JointTrailState *data;

    data = ((TrailEffect *)owner)->data;
    if (eventType == 0) {
        if ((((EffectEvent *)event)->subject.address == (s32)data->owner) ||
             (((EffectEvent *)event)->unk_04.key == data->generation)) {
            joint_trail_stop_emitting(owner);
        }
    } else if (eventType == 6) {
        if (data->kind == ((EffectEvent *)event)->subject.key) {
            joint_trail_stop_emitting(owner);
        }
    } else if (eventType == 7) {
        if ((((EffectEvent *)event)->subject.address == (s32)data->owner) ||
             (((EffectEvent *)event)->unk_04.key == data->generation)) {
            joint_trail_stop_emitting(owner);
        }
    } else if (eventType == 0x2D) {
        owner = ((EffectEvent *)event)->subject.object;
        ownerAddress = (s32)data->owner;
        if ((s32)owner == ownerAddress) {
            data->owner = ((EffectEvent *)event)->unk_04.object;
            data->generation = ((EffectEvent *)event)->unk_09;
            return;
        }
        ownerAddress = ((EffectEvent *)event)->unk_04.address ^ ownerAddress;
        if (ownerAddress == 0) {
            data->owner = owner;
            data->generation = ((EffectEvent *)event)->unk_08;
        }
    }
}

typedef struct JointTrailTransform {
    Actor *actor;
    u8 generation;
    u8 index;
    u8 flags;
    u8 unk_7;
    f32 position[3];
} JointTrailTransform;

void matrix_transform_offset(const f32 *, f32 *, s32);

s32 joint_trail_get_point(JointTrailTransform *transform, f32 *result,
                    f32 fromX, f32 fromY, f32 fromZ, f32 blend) {
    f32 transformed[3];
    f32 (*matrix)[4][4];

    matrix = transform->actor->jointMatrices;
    if (matrix == NULL) {
        return 0;
    }
    matrix_transform_offset(transform->position, transformed, (s32)matrix + (transform->index << 6));
    result[0] = ((transformed[0] - fromX) * blend) + fromX;
    result[1] = ((transformed[1] - fromY) * blend) + fromY;
    result[2] = ((transformed[2] - fromZ) * blend) + fromZ;
    return 1;
}
void joint_trail_pair_stop(void);
s32 joint_trail_create(void *, s32, s16, u8, u8, s32);

void joint_trail_pair_start(void *owner, s16 initialTimer, u8 eventKey, s32 group) {
    joint_trail_pair_stop();
    joint_trail_create(owner, 3, 0x12C, 0, eventKey, group);
    joint_trail_create(owner, 4, 0x12C, 0, eventKey, group);
    timer_callback_object_create_without_draw_callback(initialTimer, 6, -1, 1, 3, 0, eventKey, group);
}
typedef struct JointTrailTimerOwner {
    Actor *actor;
    u8 generation;
    u8 unk_5[3];
    s32 kindOrTicks;
} JointTrailTimerOwner;

void joint_trail_restart_update(TimedEffect *arg0) {
    struct {
        s32 result;
        u8 pad4[3];
        u8 remove;
        JointTrailTimerOwner *link;
    } locals;

    locals.remove = 0;
    locals.link = (JointTrailTimerOwner *)(arg0 + 1);
    if (((JointTrailTimerOwner *)(arg0 + 1))->actor->interaction_state == 0) {
        locals.remove = 1;
    }
    if (locals.link->actor->unique_id != locals.link->generation) {
        locals.remove = 1;
    }
    if (locals.remove == 0 && locals.link->actor->jointMatrices != 0) {
        locals.remove = 1;
        locals.result = joint_trail_create(locals.link->actor, locals.link->kindOrTicks, arg0->timer,
                               arg0->flags & 1, arg0->eventKey, arg0->link.group);
        if (locals.result != 0) {
            if (attached_effect_find_object(locals.link->actor->attachedEffects, arg0, 0) != 0) {
                actor_attach_effect(locals.result, (s32)locals.link->actor, 0x10);
            }
        }
    }
    if (locals.remove != 0) {
        arg0->timer = -1;
        arg0->flags |= 1;
    }
}

void joint_trail_restart_event(TimedEffect *effect, EffectEvent *payload, u8 eventId) {
    JointTrailTimerLink *link;

    link = (JointTrailTimerLink *)(effect + 1);
    if (eventId == 0) {
        if (payload->subject.object == link->actor ||
            payload->unk_04.key == link->generation) {
            effect_destroy(effect);
        }
    } else if (eventId == 0x2D) {
        if (link->actor == payload->subject.object) {
            link->actor = payload->unk_04.object;
            link->generation = payload->unk_09;
        } else if (link->actor == payload->unk_04.object) {
            link->actor = payload->subject.object;
            link->generation = payload->unk_08;
        }
    }
}

void joint_trail_pair_event(void *effect, s32 payload, u8 eventId) {
    if ((eventId == 0) || (eventId == 9)) {
        effect_destroy(effect);
    }
}
void joint_trail_pair_expire(s32 arg0) {
    joint_trail_stop(3);
    joint_trail_stop(4);
}
void joint_trail_pair_stop(void) {
    joint_trail_stop(3);
    joint_trail_stop(4);
    trail_effect_send_event((u8 *)0, 9);
}
void joint_trail_pair_stop(void);
void *memcpy(void *, const void *, u32);

void joint_trail_pair_watch_animation(u8 *actor) {
    JointTrailTimerLink link;
    TimedEffect *result;

    joint_trail_pair_stop();
    if (gJointTrailPairWatch == 0) {
        link.kindOrTicks = 0;
        link.actor = actor;
        link.generation = actor[0x3B];
        result = timer_callback_object_create_without_draw_callback(0x12C, -1, 9, 0, 4, 0xC, 0xFF, 0);
        if ((gJointTrailPairWatch = result) != 0) {
            memcpy(result + 1, &link, sizeof(link));
        }
    }
}

void joint_trail_pair_watch_update(TimedEffect *arg0) {
    JointTrailTimerOwner *link;
    u8 remove;

    remove = 0;
    link = (JointTrailTimerOwner *)(arg0 + 1);
    if (((JointTrailTimerOwner *)(arg0 + 1))->actor->interaction_state == 0) {
        remove = 1;
    }
    if (link->actor->unique_id != link->generation) {
        remove = 1;
    }
    if (remove == 0) {
        link->kindOrTicks += gFrameTicks;
        if (link->actor->animationId.uh != 0x7C) {
            remove = 1;
            if (link->kindOrTicks > 200) {
                joint_trail_pair_start(link->actor, 0x12C, arg0->eventKey, arg0->link.group);
            }
        }
    }
    if (remove != 0) {
        gJointTrailPairWatch = 0;
        arg0->timer = -1;
        arg0->flags |= 1;
    }
}
void joint_trail_pair_watch_event(TimedEffect *effect, EffectEvent *payload, u8 eventId) {
    s32 eventId32;
    EffectOwner *actorLink;

    eventId32 = eventId;
    actorLink = (EffectOwner *)(effect + 1);
    if (eventId32 == 0) {
        if ((payload->subject.address == (s32)actorLink->actor) ||
            (payload->unk_04.key == actorLink->actorKey)) {
            u8 *owner = (u8 *)effect;

            effect_destroy(owner);
            gJointTrailPairWatch = 0;
        }
    } else if (eventId32 == 0x2D) {
        if ((s32)actorLink->actor == payload->subject.address) {
            actorLink->actor = (struct Actor *)payload->unk_04.address;
            actorLink->actorKey = payload->unk_09;
        } else if ((s32)actorLink->actor == payload->unk_04.address) {
            EffectOwner *dst = actorLink;

            dst->actor = (struct Actor *)payload->subject.address;
            dst->actorKey = payload->unk_08;
        }
    }
}
/* Call context: timed_effect_free_later: unique active project prototype */
/* Call context: actor_detach_effect: unique active project prototype */

void joint_trail_restart_free_later(TimedEffect *effect) {
    actor_detach_effect(effect, ((EffectOwner *)(effect + 1))->actor);
    timed_effect_free_later(effect);
}
void joint_trail_restart_free(TimedEffect *effect) {
    actor_detach_effect(effect, ((EffectOwner *)(effect + 1))->actor);
    timed_effect_free(effect);
}
/* Call context: timed_effect_free_later: unique active project prototype */

void joint_trail_pair_watch_free_later(void *effect) {
    gJointTrailPairWatch = 0;
    timed_effect_free_later(effect);
}
void joint_trail_pair_watch_free(void *effect) {
    gJointTrailPairWatch = 0;
    timed_effect_free(effect);
}
