#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1CA420.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_resource_helper_groups.md
 */

void trail_effect_send_event(u8 *arg0, u8 arg1);
void joint_trail_stop(u8 arg0);

void joint_trail_stop(u8 arg0) {
    u8 data[4];

    data[0] = arg0;
    trail_effect_send_event(data, 6);
}
typedef struct Game1CA420Packet {
    u8 pad0[6];
    u8 flags;
} Game1CA420Packet;

typedef struct Game1CA420Actor {
    u8 pad0[0x1E];
    u16 flags;
    u8 pad20[0x10];
    u8 state;
    u8 pad31[0x67];
    Game1CA420Packet *packet;
} Game1CA420Actor;

void func_1519CFA0(Game1CA420Actor *arg0) {
    Game1CA420Packet *packet;

    packet = arg0->packet;
    arg0->state = 0;
    arg0->flags &= ~2;
    packet->flags = (packet->flags |= 1) | 4;
}
/* Call context: actor_detach_effect: unique active project prototype */
void func_1519CFD0(TrailEffect *arg0) {
    void **temp_v0;

    temp_v0 = (void **)arg0->data;
    actor_detach_effect(arg0, *temp_v0);
    trail_effect_free_later(arg0);
}
/* Call context: actor_detach_effect: unique active project prototype */
void func_1519D000(TrailEffect *arg0) {
    void **temp_v0;

    temp_v0 = (void **)arg0->data;
    actor_detach_effect(arg0, *temp_v0);
    trail_effect_free(arg0);
}

typedef struct Game1CA420TrailOwner {
    s32 active;
    u8 pad4[0x10];
    Vec3f position;
    u8 pad20[0x1B];
    u8 generation;
    u8 pad3C[0x2B8];
    void *links;
} Game1CA420TrailOwner;

typedef struct Game1CA420TrailSpec {
    f32 field0;
    f32 field4;
    u8 field8;
    u8 pad9[3];
    s32 capacity;
    u8 field10;
    u8 pad11[3];
    Vec3f position;
    s16 field20;
    s16 field22;
    s16 field24;
    u8 pad26[2];
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    s16 field38;
    s16 field3A;
    u8 field3C;
    u8 field3D;
    u8 field3E;
    u8 field3F;
} Game1CA420TrailSpec;

/* The settings of the particle trails that joint_trail_create attaches to an actor, one row per kind. joint_trail_pair_start
 * asks for rows 3 and 4, game_50D80 for row 0, and joint_trail_restart_update for the row stored in a timed effect; the
 * count of 5 is the highest constant index and the space up to the next object.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Game1CA420TrailSpec gJointTrailTypes[5] = {
    { 0.6f, 0.37f, 255, { 0 }, 11, 22, { 0 }, { 0.0f, 45.0f, 0.0f }, 255, 6, 18, { 0 }, 4.0f, 0.4f, 0.3f, 1.0f, 0, 7, 2, 127, 2, 127 },
    { 0.6f, 0.37f, 255, { 0 }, 11, 6, { 0 }, { 35.0f, 27.0f, 59.0f }, 100, 6, 4, { 0 }, 7.0f, 0.6f, 0.3f, 0.4f, 0, 32, 2, 127, 2, 127 },
    { 0.14999999f, 0.38f, 255, { 0 }, 10, 15, { 0 }, { -21.0f, -12.0f, 32.0f }, 150, 16, 6, { 0 }, 2.8f, 0.099999994f, 0.3f, 1.0f, 0, 5, 2, 127, 2, 127 },
    { 0.14999999f, 0.38f, 127, { 0 }, 15, 4, { 0 }, { -5.3f, -93.0f, 39.0f }, 150, 45, 7, { 0 }, 6.2000003f, 0.17f, 0.3f, 0.5f, 0, 7, 2, 127, 2, 127 },
    { 0.14999999f, 0.38f, 127, { 0 }, 15, 9, { 0 }, { 5.3f, -93.0f, 39.0f }, 150, 45, 7, { 0 }, 6.2000003f, 0.17f, 0.3f, 0.5f, 0, 7, 2, 127, 2, 127 },
};

typedef struct Game1CA420TrailData {
    void *owner;
    u8 generation;
    u8 index;
    u8 flags;
    u8 shade;
    Vec3f position;
    Vec3f transformed;
    f32 field20;
    f32 field24;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
    f32 field38;
    f32 field3C;
    u8 field40;
    u8 pad41;
    s16 fade;
    s16 delay;
    s16 field46;
    s16 field48;
    s16 field4A;
    u8 field4C;
    u8 pad4D[3];
    Vec3f origin;
    u8 field5C;
    u8 field5D;
    u8 field5E;
    u8 field5F;
} Game1CA420TrailData;

struct Game1CA420Transform;
s32 joint_trail_get_point(struct Game1CA420Transform *, f32 *, f32, f32, f32, f32);
void *memcpy(void *, const void *, u32);
void *trail_effect_create(TrailEffectParams *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);

s32 joint_trail_create(void *owner, s32 arg1, s16 lifetime, u8 arg3, u8 arg4, s32 group) {
    struct {
        Game1CA420TrailData data;
        TrailEffectParams spawn;
    } locals;
    Game1CA420Actor *result;
    s32 flags;
    const Game1CA420TrailSpec *spec;

    if (owner == 0) {
        return 0;
    }
    locals.data.field20 = 0.0f;
    locals.data.origin.x = ((Game1CA420TrailOwner *)owner)->position.x;
    spec = &gJointTrailTypes[arg1];
    locals.data.origin.y = ((Game1CA420TrailOwner *)owner)->position.y;
    locals.data.origin.z = ((Game1CA420TrailOwner *)owner)->position.z;
    locals.data.owner = owner;
    locals.data.generation = ((Game1CA420TrailOwner *)owner)->generation;
    locals.data.flags = 2;
    locals.data.shade = 0;
    locals.data.field4C = arg1;
    locals.spawn.timer = lifetime;
    locals.data.field2C = 0.0f;
    flags = arg3 ? 1 : 0;
    locals.spawn.flags = flags | 2;
    locals.data.field24 = spec->field0;
    locals.data.field28 = spec->field4;
    locals.data.field40 = spec->field8;
    locals.spawn.capacity = spec->capacity;
    locals.data.index = spec->field10;
    locals.data.position = spec->position;
    locals.data.fade = spec->field20;
    locals.data.delay = spec->field22;
    locals.data.field46 = spec->field24;
    locals.data.field38 = spec->field28;
    locals.data.field34 = spec->field2C;
    locals.data.field30 = spec->field30;
    locals.data.field3C = spec->field34;
    locals.data.field48 = spec->field38;
    locals.data.field4A = spec->field3A;
    locals.data.field5C = spec->field3C;
    locals.data.field5D = spec->field3D;
    locals.data.field5E = spec->field3E;
    locals.data.field5F = spec->field3F;
    if (joint_trail_get_point((struct Game1CA420Transform *)&locals.data,
                      &locals.spawn.position.x, 0.0f, 0.0f, 0.0f, 1.0f) != 0) {
        locals.data.transformed = locals.spawn.position;
        locals.spawn.flags |= 4;
    }
    locals.spawn.callbackSet = 4;
    result = trail_effect_create(&locals.spawn, (void *)0x60, 0x24, 3, 3, 3,
                           0, 0, 0, arg4, group);
    if (result != 0) {
        memcpy(result->packet, &locals.data, sizeof(locals.data));
    }
    return (s32)result;
}
typedef struct Game1CA420Particle {
    Vec3f position;
    Vec3f velocity;
    f32 angle;
    s16 fade;
    s16 delay;
    u8 active;
    u8 shade;
    u8 pad22[2];
} Game1CA420Particle;

typedef struct Game1CA420Trail {
    u8 pad0[0x10];
    Vec3f current;
    s16 lifetime;
    u16 flags;
    u8 pad20[5];
    u8 capacity;
    u8 pad26[6];
    s8 count;
    s8 head;
    s8 tail;
    u8 pad2F[0x25];
    Vec3f position;
    u8 pad60[0x34];
    Game1CA420Particle *particles;
    Game1CA420TrailData *data;
} Game1CA420Trail;

s32 func_1519D240(Game1CA420Trail *arg0) {
    s16 delay;
    s32 offset;
    s32 base;
    s32 index;
    Game1CA420Particle *particle;
    Game1CA420Particle *velocity;
    Game1CA420TrailData *data;

    data = arg0->data;
    base = (s32)arg0->particles;
    if (arg0->count < 2 && (data->flags & 1)) {
        return 0;
    }
    index = arg0->tail;
    if (index != arg0->head) {
        do {
            index--;
            if (index < 0) {
                index = arg0->capacity - 1;
            }
            offset = index * 0x24;
            particle = (Game1CA420Particle *)(offset + base);
            particle->active = 0xFF;
            velocity = &((Game1CA420Particle *)base)[index];
            delay = particle->delay;
            particle->velocity.x *= data->field30;
            particle->velocity.y += data->field24 * gFrameTimeStep;
            particle->velocity.z *= data->field30;
            particle->position.x += velocity->velocity.x * gFrameTimeStep;
            particle->position.y += velocity->velocity.y * gFrameTimeStep;
            particle->position.z += velocity->velocity.z * gFrameTimeStep;
            if (delay > 0) {
                particle->delay = delay - gFrameTicks;
            } else {
                particle->fade -= gFrameTicks * data->field46;
            }
            particle->angle += gFrameTimeStep * data->field34;
            if (particle->fade < 0) {
                data->flags &= ~2;
                if (index != arg0->head) {
                    do {
                        arg0->head++;
                        if (arg0->head == arg0->capacity) {
                            arg0->head = 0;
                        }
                        arg0->count--;
                    } while (index != arg0->head);
                }
                ((Game1CA420Particle *)(base + arg0->head * 0x24))->fade = 0;
            }
        } while (index != arg0->head);
    }
    if (arg0->count > 0) {
        arg0->position = ((Game1CA420Particle *)base)[arg0->head].position;
    } else {
        arg0->position.x = 0.0f;
        arg0->position.y = 0.0f;
        arg0->position.z = 0.0f;
    }
    return 1;
}

typedef struct Game1CA420Link {
    u8 *actor;
    u8 generation;
    u8 pad5[3];
    s32 value;
} Game1CA420Link;

typedef struct Game1CA420LinkedEffect {
    u8 pad0[0x28];
    Game1CA420Link link;
} Game1CA420LinkedEffect;

s32 joint_trail_update(Game1CA420Trail *arg0) {
    Game1CA420TrailData *data;
    Game1CA420Particle *base;
    Game1CA420TrailOwner *actor;
    f32 oldX;
    f32 oldZ;
    Game1CA420Link link;
    s32 initialized;
    Game1CA420LinkedEffect *effect;

    data = arg0->data;
    base = arg0->particles;
    actor = data->owner;
    if (actor->active == 0) {
        return 0;
    }
    if (actor->generation != data->generation) {
        return 0;
    }
    initialized = 0;
    if (!(arg0->flags & 4)) {
        if (joint_trail_get_point((struct Game1CA420Transform *)data, &arg0->current.x, 0.0f, 0.0f, 0.0f, 1.0f) != 0) {
            initialized = 1;
            data->transformed = arg0->current;
            arg0->flags |= 4;
        } else {
            return 1;
        }
    }
    oldX = arg0->current.x;
    oldZ = arg0->current.z;
    if (initialized == 0 &&
        joint_trail_get_point((struct Game1CA420Transform *)data, &arg0->current.x,
                      arg0->current.x, arg0->current.y, arg0->current.z, data->field3C) == 0) {
        func_1519CFA0((Game1CA420Actor *)arg0);
        link.actor = data->owner;
        link.generation = ((Game1CA420TrailOwner *)data->owner)->generation;
        link.value = data->field4C;
        effect = timer_callback_object_create_without_draw_callback(arg0->lifetime, -1, 8, (arg0->flags & 1) ? 1 : 0, 2, 0xC, 0xFF, 0);
        if (effect != NULL) {
            memcpy(&effect->link, &link, sizeof(link));
            if (attached_effect_find_object(((Game1CA420TrailOwner *)data->owner)->links, arg0, NULL) != 0) {
                actor_attach_effect((s32)effect, (s32)data->owner, 0x11);
            }
        }
        return 1;
    }
    data->field2C += data->field28 * gFrameTimeStep;
    if (data->field2C > 1.0f) {
        f32 time;
        f32 stepTime;
        Vec3f delta;
        f32 angleDelta;
        Vec3f position;
        f32 angle;
        f32 stepX;
        f32 stepY;
        f32 stepZ;
        f32 stepAngle;
        Vec3f velocity;
        f32 inverse;

        inverse = 1.0f / data->field2C;
        time = data->field20 + gFrameTimeStep;
        stepTime = time * inverse;
        position = data->transformed;
        angle = data->field38 + data->field34 * time;
        delta.x = arg0->current.x - data->transformed.x;
        delta.y = arg0->current.y - data->transformed.y;
        delta.z = arg0->current.z - data->transformed.z;
        angleDelta = data->field38 - angle;
        stepX = delta.x * inverse;
        stepY = delta.y * inverse;
        stepZ = delta.z * inverse;
        stepAngle = angleDelta * inverse;
        velocity.x = (arg0->current.x - oldX) * gFrameTimeStepInverse;
        velocity.y = 0.0f;
        velocity.z = (arg0->current.z - oldZ) * gFrameTimeStepInverse;
        do {
            Game1CA420Particle *particle;

            particle = &base[arg0->tail];
            particle->position.x = position.x;
            particle->position.y = position.y;
            particle->position.z = position.z;
            particle->velocity = velocity;
            particle->shade = data->shade;
            particle->angle = angle;
            particle->fade = data->fade;
            particle->delay = data->delay;
            data->shade += data->field48 + random_u32() % (u32)(data->field4A + 1);
            particle->active = 0xFF;
            particle->velocity.y += data->field24 * time;
            particle->position.x += particle->velocity.x * time;
            particle->position.y += particle->velocity.y * time;
            particle->position.z += particle->velocity.z * time;
            time -= stepTime;
            arg0->tail++;
            if (arg0->tail == arg0->capacity) {
                arg0->tail = 0;
            }
            arg0->count++;
            if (arg0->tail == arg0->head) {
                arg0->head++;
                if (arg0->head == arg0->capacity) {
                    arg0->head = 0;
                }
                arg0->count--;
            }
            position.x += stepX;
            position.y += stepY;
            position.z += stepZ;
            angle += stepAngle;
            data->field2C -= 1.0f;
        } while (data->field2C > 1.0f);
        data->transformed = position;
        data->field20 = time;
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
        index = arg0->tail;
        if (index != arg0->head) {
            do {
                index--;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                (base + index)->position.x += dx;
                (base + index)->position.y += dy;
                (base + index)->position.z += dz;
            } while (index != arg0->head);
            actor = data->owner;
        }
        data->origin.x = actor->position.x;
        data->origin.y = actor->position.y;
        data->origin.z = actor->position.z;
    }
    return 1;
}
typedef struct Game1CA420Vertex {
    s16 x, y, z;
    u16 flags;
    s16 s, t;
    u8 r, g, b, a;
} Game1CA420Vertex;

s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
void double_buffer_get(void *, s16, s32, void **, u8 *);

Gfx *func_1519D9F4(Game1CA420Trail *arg0, Gfx *gdl, s16 arg2) {
    Game1CA420Vertex *vtx;
    Game1CA420TrailData *data;
    Game1CA420Particle *particles;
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

    if (arg0->count >= 2) {
        double_buffer_get(((TrailEffect *)arg0)->buffers, arg2, (arg0->capacity * 2 + 10) * sizeof(Game1CA420Vertex), (void **)&vtx, NULL);
        if (vtx != NULL) {
            data = arg0->data;
            particles = arg0->particles;
            flag = 1;
            if (data->flags & 2) {
                s16 remaining;
                u8 fade;

                fade = 0;
                remaining = data->field5C;
                cursor = arg0->head;
                do {
                    particles[cursor].active = fade;
                    cursor++;
                    fade += data->field5D;
                    if (cursor == arg0->capacity) {
                        cursor = 0;
                    }
                    remaining--;
                } while (remaining != 0 && cursor != arg0->tail);
            }
            if (data->flags & 4) {
                s16 remaining;
                u8 fade;

                fade = 0;
                remaining = data->field5E;
                cursor = arg0->tail - 1;
                if (cursor < 0) {
                    cursor = arg0->capacity - 1;
                }
                do {
                    particles[cursor].active = (particles[cursor].active * fade) >> 8;
                    cursor--;
                    fade += data->field5F;
                    if (cursor < 0) {
                        cursor = arg0->capacity - 1;
                    }
                    remaining--;
                } while (remaining != 0 && cursor != arg0->tail);
            }
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[31], 0, 0, 0, 0, 0x1F, 0, 0, &flag, 3);
            gdl = render_set_env_color(gdl, data->field40, data->field40, data->field40, 0xFF, &flag);
            gdl = render_set_combine_mode(gdl, 6, &flag);
            gdl = render_set_geometry_mode(gdl, 1, 0x160600);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (arg0->flags & 2) {
                index = arg0->tail - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                position = arg0->current;
                previousShade = particles[index].shade;
                previousWidthX = particles[index].angle * gViewYawCos[arg2];
                previousWidthZ = particles[index].angle * gViewYawSin[arg2];
                previousAlpha = (particles[index].fade * particles[index].active) >> 8;
            } else {
                previous = arg0->tail - 1;
                if (previous < 0) {
                    previous = arg0->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = arg0->capacity - 1;
                }
                position = particles[previous].position;
                previousWidthX = particles[previous].angle * gViewYawCos[arg2];
                previousShade = particles[previous].shade;
                previousWidthZ = particles[previous].angle * gViewYawSin[arg2];
                previousAlpha = (particles[previous].fade * particles[previous].active) >> 8;
            }
            next = particles[index].position;
            alpha = (particles[index].fade * particles[index].active) >> 8;
            shade = particles[index].shade;
            widthX = particles[index].angle * gViewYawCos[arg2];
            widthZ = particles[index].angle * gViewYawSin[arg2];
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
                    index = arg0->capacity - 1;
                }
                if (previous != arg0->head) {
                    previousShade = shade;
                    position = particles[previous].position;
                    next = particles[index].position;
                    alpha = (particles[index].fade * particles[index].active) >> 8;
                    widthX = particles[index].angle * gViewYawCos[arg2];
                    shade = particles[index].shade;
                    widthZ = particles[index].angle * gViewYawSin[arg2];
                }
            } while (previous != arg0->head);
        }
    }
    return gdl;
}

void func_1519E1F4(void *owner, void *arg1, u8 arg2) {
    s32 temp_v1;
    Game1CA420TrailData *temp_v0;

    temp_v0 = ((TrailEffect *)owner)->data;
    if (arg2 == 0) {
        if ((((EffectEvent *)arg1)->subject.address == (s32)temp_v0->owner) || (((EffectEvent *)arg1)->unk_04.key == temp_v0->generation)) {
            func_1519CFA0(owner);
        }
    } else if (arg2 == 6) {
        if (temp_v0->field4C == ((EffectEvent *)arg1)->subject.key) {
            func_1519CFA0(owner);
        }
    } else if (arg2 == 7) {
        if ((((EffectEvent *)arg1)->subject.address == (s32)temp_v0->owner) || (((EffectEvent *)arg1)->unk_04.key == temp_v0->generation)) {
            func_1519CFA0(owner);
        }
    } else if (arg2 == 0x2D) {
        owner = ((EffectEvent *)arg1)->subject.object;
        temp_v1 = (s32)temp_v0->owner;
        if ((s32)owner == temp_v1) {
            temp_v0->owner = ((EffectEvent *)arg1)->unk_04.object;
            temp_v0->generation = ((EffectEvent *)arg1)->unk_09;
            return;
        }
        temp_v1 = ((EffectEvent *)arg1)->unk_04.address ^ temp_v1;
        if (temp_v1 == 0) {
            temp_v0->owner = owner;
            temp_v0->generation = ((EffectEvent *)arg1)->unk_08;
        }
    }
}

typedef struct Game1CA420Transform {
    Actor *actor;
    u8 generation;
    u8 index;
    u8 flags;
    u8 pad7;
    f32 position[3];
} Game1CA420Transform;

void matrix_transform_offset(const f32 *, f32 *, s32);

s32 joint_trail_get_point(Game1CA420Transform *arg0, f32 *arg1,
                    f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 transformed[3];
    f32 (*matrix)[4][4];

    matrix = arg0->actor->jointMatrices;
    if (matrix == NULL) {
        return 0;
    }
    matrix_transform_offset(arg0->position, transformed, (s32)matrix + (arg0->index << 6));
    arg1[0] = ((transformed[0] - arg2) * arg5) + arg2;
    arg1[1] = ((transformed[1] - arg3) * arg5) + arg3;
    arg1[2] = ((transformed[2] - arg4) * arg5) + arg4;
    return 1;
}
void joint_trail_pair_stop(void);
s32 joint_trail_create(void *, s32, s16, u8, u8, s32);

void joint_trail_pair_start(void *owner, s16 initialTimer, u8 arg2, s32 group) {
    joint_trail_pair_stop();
    joint_trail_create(owner, 3, 0x12C, 0, arg2, group);
    joint_trail_create(owner, 4, 0x12C, 0, arg2, group);
    timer_callback_object_create_without_draw_callback(initialTimer, 6, -1, 1, 3, 0, arg2, group);
}
typedef struct Game1CA420OwnerLink {
    Actor *actor;
    u8 generation;
    u8 pad5[3];
    s32 value;
} Game1CA420OwnerLink;

void joint_trail_restart_update(TimedEffect *arg0) {
    struct {
        s32 result;
        u8 pad4[3];
        u8 remove;
        Game1CA420OwnerLink *link;
    } locals;

    locals.remove = 0;
    locals.link = (Game1CA420OwnerLink *)(arg0 + 1);
    if (((Game1CA420OwnerLink *)(arg0 + 1))->actor->interaction_state == 0) {
        locals.remove = 1;
    }
    if (locals.link->actor->unique_id != locals.link->generation) {
        locals.remove = 1;
    }
    if (locals.remove == 0 && locals.link->actor->jointMatrices != 0) {
        locals.remove = 1;
        locals.result = joint_trail_create(locals.link->actor, locals.link->value, arg0->timer,
                               arg0->flags & 1, arg0->unk_0C, arg0->link.group);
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

void joint_trail_restart_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    Game1CA420Link *link;

    link = (Game1CA420Link *)(arg0 + 1);
    if (arg2 == 0) {
        if (arg1->subject.object == link->actor ||
            arg1->unk_04.key == link->generation) {
            effect_destroy(arg0);
        }
    } else if (arg2 == 0x2D) {
        if (link->actor == arg1->subject.object) {
            link->actor = arg1->unk_04.object;
            link->generation = arg1->unk_09;
        } else if (link->actor == arg1->unk_04.object) {
            link->actor = arg1->subject.object;
            link->generation = arg1->unk_08;
        }
    }
}

void joint_trail_pair_event(void *arg0, s32 arg1, u8 arg2) {
    if ((arg2 == 0) || (arg2 == 9)) {
        effect_destroy(arg0);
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
    Game1CA420Link link;
    TimedEffect *result;

    joint_trail_pair_stop();
    if (gJointTrailPairWatch == 0) {
        link.value = 0;
        link.actor = actor;
        link.generation = actor[0x3B];
        result = timer_callback_object_create_without_draw_callback(0x12C, -1, 9, 0, 4, 0xC, 0xFF, 0);
        if ((gJointTrailPairWatch = result) != 0) {
            memcpy(result + 1, &link, sizeof(link));
        }
    }
}

void joint_trail_pair_watch_update(TimedEffect *arg0) {
    Game1CA420OwnerLink *link;
    u8 remove;

    remove = 0;
    link = (Game1CA420OwnerLink *)(arg0 + 1);
    if (((Game1CA420OwnerLink *)(arg0 + 1))->actor->interaction_state == 0) {
        remove = 1;
    }
    if (link->actor->unique_id != link->generation) {
        remove = 1;
    }
    if (remove == 0) {
        link->value += gFrameTicks;
        if (link->actor->animationId.uh != 0x7C) {
            remove = 1;
            if (link->value > 200) {
                joint_trail_pair_start(link->actor, 0x12C, arg0->unk_0C, arg0->link.group);
            }
        }
    }
    if (remove != 0) {
        gJointTrailPairWatch = 0;
        arg0->timer = -1;
        arg0->flags |= 1;
    }
}
void joint_trail_pair_watch_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (temp_t6 == 0) {
        if ((arg1->subject.address == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            u8 *owner = (u8 *)arg0;

            effect_destroy(owner);
            gJointTrailPairWatch = 0;
        }
    } else if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct Actor *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct Actor *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    }
}
/* Call context: timed_effect_free_later: unique active project prototype */
/* Call context: actor_detach_effect: unique active project prototype */

void joint_trail_restart_free_later(TimedEffect *arg0) {
    actor_detach_effect(arg0, ((EffectOwner *)(arg0 + 1))->actor);
    timed_effect_free_later(arg0);
}
void joint_trail_restart_free(TimedEffect *arg0) {
    actor_detach_effect(arg0, ((EffectOwner *)(arg0 + 1))->actor);
    timed_effect_free(arg0);
}
/* Call context: timed_effect_free_later: unique active project prototype */

void joint_trail_pair_watch_free_later(void *arg0) {
    gJointTrailPairWatch = 0;
    timed_effect_free_later(arg0);
}
void joint_trail_pair_watch_free(void *arg0) {
    gJointTrailPairWatch = 0;
    timed_effect_free(arg0);
}
