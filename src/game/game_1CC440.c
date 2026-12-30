#include "types.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1CC440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_attachment_cores.md
 */

typedef struct WakeTrailSlots {
    s32 trail6;
    u8 unk_4[4];
    s32 trail7;
} WakeTrailSlots;

typedef struct WakeTrailNode {
    u8 unk_0[0x18];
    void *actor;
    u8 actorId;
    u8 unk_1D[0x17];
    u8 ground[0x24];
    WakeTrailSlots trails;
} WakeTrailNode;

typedef struct WakeTrailConfig {
    void *owner;
    u8 flags;
    u8 unk_5[3];
    f32 pointsPerUnit;
    f32 emissionAccumulator;
    Vec3f position;
    f32 elapsed;
    f32 lastX;
    f32 lastZ;
    s16 textureS;
    u8 color[3];
    u8 unk_2D;
    s16 life;
    s16 initialOpacity;
    s16 delay;
    s16 fadeRate;
    u8 unk_36[2];
    f32 initialWidth;
    f32 widthRate;
    u8 tailFadeCount;
    u8 tailFadeStep;
    u8 headFadeCount;
    u8 headFadeStep;
    u8 textureStep;
    u8 textureStepRange;
    s16 textureT;
    s16 scrollRate;
    s16 textureSpan;
    f32 lateralSpeed;
} WakeTrailConfig;

typedef struct WakeTrail {
    u8 unk_0[0x10];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    s32 mode;
    u8 updateCallback3;
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 updateCallback;
    u8 updateCallback2;
    u8 unk_31[0x2F];
    f32 ground;
    u8 unk_64[0x20];
    void *buffer;
    u8 unk_88[0xC];
    struct WakeTrailPoint *points;
    WakeTrailNode **ownerLink;
} WakeTrail;

typedef struct WakeTrailAttachments {
    WakeTrail *trail6;
    WakeTrail *restart6;
    WakeTrail *trail7;
    WakeTrail *restart7;
} WakeTrailAttachments;

typedef struct WakeAttachmentOwner {
    u8 unk_0[0x58];
    WakeTrailAttachments attachments;
} WakeAttachmentOwner;


/* Call context: effect_cos_byte: unique active project prototype */
/* Call context: actor_facing_byte_plus_quarter_turn: unique active project prototype */
s32 actor_facing_byte_plus_quarter_turn(u16 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 wake_trail_get_point(u8 *settings, u8 mode, u8 *result) {
    Actor *state;
    f32 *data;
    f32 dx;
    f32 dz;
    f32 dirX;
    f32 dirZ;
    f32 dist;

    data = (f32 *)&((WakeTrailNode *)((WakeTrailConfig *)settings)->owner)->trails;
    state = ((WakeTrailNode *)((WakeTrailConfig *)settings)->owner)->actor;
    if (state->jointMatrices == NULL) {
        return 0;
    }
    dx = state->x_position - ((WakeTrailConfig *)settings)->lastX;
    dz = state->z_position - ((WakeTrailConfig *)settings)->lastZ;
    if ((0.0001f < fabsf(dx)) || (0.0001f < fabsf(dz))) {
        f32 inv;

        inv = 1.0f / sqrtf((dx * dx) + (dz * dz));
        dirX = dz * inv;
        dirZ = dx * inv;
    } else {
        u8 angle;

        angle = actor_facing_byte_plus_quarter_turn((u16 *)state);
        dirX = effect_cos_byte(angle);
        dirZ = effect_cos_byte(angle - 0x40);
    }
    if (mode == 6) {
        dist = data[4];
    } else {
        dist = -data[4];
    }
    ((Vec3f *)result)->x = state->x_position + (dist * dirX);
    ((Vec3f *)result)->z = state->z_position - (dist * dirZ);
    if (state->waterY < -9500.0f) {
        ((Vec3f *)result)->y = state->y_position;
    } else {
        ((Vec3f *)result)->y = state->waterY;
    }
    return 1;
}
void wake_trail_free_later(WakeTrail *trail) {
    WakeTrailNode **link;
    WakeTrailSlots *data;

    link = trail->ownerLink;
    if (*link != NULL) {
        data = &(*link)->trails;
        if (trail->mode == 6) {
            data->trail6 = 0;
        }
        if (trail->mode == 7) {
            data->trail7 = 0;
        }
    }
    trail_effect_free_later(trail);
}
void wake_trail_free(WakeTrail *trail) {
    WakeTrailNode **link;
    WakeTrailSlots *data;

    link = trail->ownerLink;
    if (*link != NULL) {
        data = &(*link)->trails;
        if (trail->mode == 6) {
            data->trail6 = 0;
        }
        if (trail->mode == 7) {
            data->trail7 = 0;
        }
    }
    trail_effect_free(trail);
}

typedef struct WakeTrailParams {
    Vec3f position;
    s16 duration;
    u16 flags;
    s32 callbackSet;
    u8 unk_14;
    u8 capacity;
    u8 unk_16[2];
} WakeTrailParams;

void *memcpy(void *, const void *, u32);
void *trail_effect_create(void *, void *, s32, s32, s32, s32, s32, s32, s32, u8, s32);
u8 liquid_get_level_kind(void);
s32 wake_trail_get_point(u8 *, u8, u8 *);

s32 wake_trail_create(WakeTrailNode *owner, u8 requestedMode) {
    Actor *actor;
    u32 mode;
    WakeTrailParams spawn;
    WakeTrailConfig config;
    WakeTrail *result;
    u8 liquidKind;
    u8 *color;

    actor = owner->actor;
    liquidKind = liquid_get_level_kind();
    config.owner = owner;
    spawn.flags = 0x42;
    spawn.duration = 0x12C;
    spawn.capacity = 0xA;
    config.life = 0xC8;
    config.flags = 6;
    config.tailFadeCount = 3;
    config.tailFadeStep = 0x55;
    config.headFadeCount = 3;
    config.headFadeStep = 0x55;
    config.textureStep = 0x88;
    config.textureStepRange = 0xC4;
    config.textureS = 0;
    config.textureT = 0;
    config.initialOpacity = 0xFF;
    config.delay = 0x28;
    config.fadeRate = 0x19;
    config.scrollRate = 6;
    config.textureSpan = 0x325;
    config.pointsPerUnit = 0.015000001f;
    config.initialWidth = 5.8f;
    config.widthRate = 1.0f;
    config.emissionAccumulator = 0.0f;
    config.elapsed = 0.0f;
    // RULE-EXCEPTION: widening copy, mode holds requestedMode as u32 for spawn.callbackSet and the call (andi a1,a3,0xff at 0x1519F2D4 narrows it back); using requestedMode directly scores 383
    mode = requestedMode;
    spawn.callbackSet = mode;
    config.lateralSpeed = 1.5f;
    config.lastX = actor->x_position;
    config.lastZ = actor->z_position;
    if (wake_trail_get_point((u8 *)&config, mode, (u8 *)&spawn.position) != 0) {
        config.position = spawn.position;
        spawn.flags |= 4;
    }
    color = gLiquidRippleColors[liquidKind];
    config.color[0] = color[0];
    config.color[1] = color[1];
    config.color[2] = color[2];
    result = trail_effect_create(&spawn, (void *)0x50, 0x24, 5, 5, 5, 0, 0,
                           (s32)&owner->ground, 0xFF, 1);
    if (result != 0) {
        memcpy(result->ownerLink, &config, 0x50U);
    }
    return (s32)result;
}

void wake_trails_start(ActorStateEffect *effect) {
    WakeTrailAttachments *slots;

    slots = (WakeTrailAttachments *)(effect + 1);
    slots->trail6 = (WakeTrail *)wake_trail_create((WakeTrailNode *)effect, 6);
    slots->restart6 = 0;
    slots->trail7 = (WakeTrail *)wake_trail_create((WakeTrailNode *)effect, 7);
    slots->restart7 = 0;
}
void wake_trail_detach(WakeTrail *);
void wake_restart_unlink(struct TimedEffect *);

void wake_trails_stop(ActorStateEffect *effect) {
    WakeTrail *attached;
    register WakeTrailAttachments *slots;

    slots = (WakeTrailAttachments *)(effect + 1);
    if (*(WakeTrail **)slots != 0) {
        wake_trail_detach(*(WakeTrail **)slots);
    }
    attached = slots->trail7;
    if (attached != 0) {
        wake_trail_detach(attached);
    }
    attached = slots->restart6;
    if (attached != 0) {
        wake_restart_unlink((TimedEffect *)attached);
        effect_destroy(slots->restart6);
    }
    attached = slots->restart7;
    if (attached != 0) {
        wake_restart_unlink((TimedEffect *)attached);
        effect_destroy(slots->restart7);
    }
}
void wake_trail_detach(WakeTrail *trail) {
    WakeTrailNode **link;
    WakeTrailSlots *data;

    link = trail->ownerLink;
    if (*link != NULL) {
        data = &(*link)->trails;
        if (trail->mode == 6) {
            data->trail6 = 0;
        }
        if (trail->mode == 7) {
            data->trail7 = 0;
        }
        *link = NULL;
    }
    trail->updateCallback2 = 0;
    trail->flags &= 0xFFFD;
    ((WakeTrailConfig *)link)->flags |= 1;    // the node is the first member of the config
}
typedef struct WakeTrailVelocity {
    f32 x, z;
} WakeTrailVelocity;

typedef struct WakeTrailPoint {
    f32 x, z, y, width;
    s16 opacity, delay, alpha, textureS;
    s16 life;
    u8 unk_1A[2];
    WakeTrailVelocity velocity;
} WakeTrailPoint;

s32 collision_find_second_list_ground(Vec3f *, u16, f32, void *);

s32 wake_trail_update_points(TrailEffect *trail) {
    WakeTrailPoint *base;
    WakeTrailPoint *point;
    WakeTrailConfig *config;
    s32 index, expired;

    config = trail->data;
    base = trail->points;
    if (trail->count < 2 && (config->flags & 1)) return 0;
    index = trail->head;
    if (index != trail->tail) {
        do {
            index--;
            expired = 0;
            if (index < 0) index = trail->capacity - 1;
            point = base + index;
            point->life = (u32)point->life - (u32)gFrameTicks;
            if (point->life < 0) expired = 1;
            point->alpha = 255;
            if (point->delay > 0) point->delay = (u32)point->delay - (u32)gFrameTicks;
            else point->opacity = (u32)point->opacity - (u32)config->fadeRate * (u32)gFrameTicks;
            point->width += config->widthRate * gFrameTimeStep;
            point->x += point->velocity.x * gFrameTimeStep;
            point->z += point->velocity.z * gFrameTimeStep;
            {
                Vec3f probe;
                probe.x = point->x;
                probe.y = point->y + 30.0f;
                probe.z = point->z;
                if (20000.0f < fabsf(probe.x) || 20000.0f < fabsf(probe.z)) expired = 1;
                else if (collision_find_second_list_ground(&probe, 0, point->y - 30.0f, &trail->ground) != 0) {
                    point->y = trail->ground.height;
                } else expired = 1;
            }
            if (point->opacity < 0) expired = 1;
            if (expired != 0) {
                if (index != trail->tail) {
                    do {
                        trail->tail += 1;
                        if (trail->tail == trail->capacity) trail->tail = 0;
                        trail->count -= 1;
                    } while (index != trail->tail);
                }
                base[trail->tail].opacity = 0;
            }
        } while (index != trail->tail);
    }
    config->textureT = (u32)config->textureT + (u32)config->scrollRate * (u32)gFrameTicks;
    if (trail->count > 0) {
        trail->lightPosition.x = base[trail->tail].x;
        trail->lightPosition.y = base[trail->tail].y;
        trail->lightPosition.z = base[trail->tail].z;
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    return 1;
}
typedef struct WakeRestartParams {
    void *object;
    s8 mode;
} WakeRestartParams;

typedef struct WakeRestartTimer {
    u8 unk_0[0x28];
    WakeRestartParams params;
} WakeRestartTimer;

s32 wake_trail_update(WakeTrail *trail) {
    WakeTrailConfig *config;
    WakeTrailPoint *base;
    WakeTrailNode *node;
    Actor *target;
    s32 found;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 invLength;
    WakeRestartParams spawn;
    WakeTrailAttachments *attachments;
    void *result;
    s32 prev;
    s32 index;

    config = (WakeTrailConfig *)trail->ownerLink;
    base = trail->points;
    node = config->owner;
    target = node->actor;
    if (target->interaction_state == 0) {
        return 0;
    }
    if (target->jointMatrices == NULL) {
        return 0;
    }
    if (target->unique_id != node->actorId) {
        return 0;
    }
    found = 0;
    if (!(trail->flags & 4)) {
        if (wake_trail_get_point((u8 *)config, trail->mode, (u8 *)&trail->position) != 0) {
            found = 1;
            config->position = trail->position;
            trail->flags |= 4;
        } else {
            return 1;
        }
    }
    if (found == 0 && wake_trail_get_point((u8 *)config, trail->mode, (u8 *)&trail->position) == 0) {
        wake_trail_detach(trail);
        attachments = &((WakeAttachmentOwner *)config->owner)->attachments;
        spawn.object = config->owner;
        spawn.mode = trail->mode;
        result = timer_callback_object_create_without_draw_callback(0x12C, -1, 0xB, 0, 6, 8, 0xFF, 0);
        if (result != NULL) {
            memcpy(&((WakeRestartTimer *)result)->params, &spawn, 8);
        }
        if (trail->mode == 6) {
            attachments->restart6 = result;
        } else {
            attachments->restart7 = result;
        }
        return 1;
    }
    config->lastX = target->x_position;
    config->lastZ = target->z_position;
    dx = trail->position.x - config->position.x;
    dy = trail->position.y - config->position.y;
    dz = trail->position.z - config->position.z;
    if (0.0001f < fabsf(dx) || 0.0001f < fabsf(dy) || 0.0001f < fabsf(dz)) {
        invLength = sqrtf(dx * dx + dy * dy + dz * dz);
        config->emissionAccumulator += invLength * config->pointsPerUnit;
        invLength = 1.0f / invLength;
    }
    if (config->emissionAccumulator > 1.0f) {
        f32 decrement;
        f32 scale;
        Vec3f position;
        f32 width;
        f32 step;
        f32 stepX;
        f32 stepY;
        f32 stepZ;
        f32 widthStep;
        WakeTrailVelocity velocity;
        f32 inv;

        inv = 1.0f / config->emissionAccumulator;
        scale = config->elapsed + gFrameTimeStep;
        decrement = scale * inv;
        position = config->position;
        width = config->initialWidth + config->widthRate * scale;
        step = config->initialWidth - width;
        if (trail->mode == 7) {
            velocity.x = -dz * invLength * config->lateralSpeed;
            velocity.z = dx * invLength * config->lateralSpeed;
        } else {
            velocity.x = dz * invLength * config->lateralSpeed;
            velocity.z = -dx * invLength * config->lateralSpeed;
        }
        // The four wrap tests in this function assign inside the condition. This function's own bytes do not depend on
        // that, but wake_trail_draw's registers do: splitting all four into two statements gives it a diff of 7340.
        if ((prev = trail->head - 1) < 0) {
            prev = trail->capacity - 1;
        }
        stepX = dx * inv;
        stepY = dy * inv;
        stepZ = dz * inv;
        widthStep = step * inv;
        if (prev != trail->tail && trail->count != 0) {
            if ((index = prev - 1) < 0) {
                index = trail->capacity - 1;
            }
            (base + index)->velocity.x = ((base + index)->velocity.x + velocity.x) * 0.5f;
            (base + index)->velocity.z = ((base + index)->velocity.z + velocity.z) * 0.5f;
        }
        do {
            WakeTrailPoint *point;
            s32 valid;
            u32 random;

            valid = 1;
            point = &base[trail->head];
            point->velocity = velocity;
            point->x = position.x;
            point->z = position.z;
            point->life = config->life;
            point->width = width;
            point->opacity = config->initialOpacity;
            point->delay = config->delay;
            point->alpha = 0xFF;
            point->textureS = config->textureS;
            random = random_u32();
            config->textureS = config->textureS + config->textureStep + random % (config->textureStepRange + 1);
            point->x += point->velocity.x * scale;
            point->z += point->velocity.z * scale;
            {
            Vec3f probe;
            f32 height;

            probe.x = point->x;
            height = target->waterY;
            if (height < -9500.0f) {
                probe.y = target->y_position + 100.0f;
            } else {
                probe.y = height + 100.0f;
            }
            probe.z = point->z;
            if (20000.0f < fabsf(probe.x) || 20000.0f < fabsf(probe.z)) {
                valid = 0;
            } else if (collision_find_second_list_ground(&probe, 0, probe.y - 200.0f, &trail->ground) != 0) {
                point->y = trail->ground;
            } else {
                valid = 0;
            }
            }
            if (valid != 0) {
                if (++trail->head == trail->capacity) {
                    trail->head = 0;
                }
                trail->count++;
                if (trail->head == trail->tail) {
                    if (++trail->tail == trail->capacity) {
                        trail->tail = 0;
                    }
                    trail->count--;
                }
            }
            position.x += stepX;
            position.y += stepY;
            position.z += stepZ;
            width += widthStep;
            scale -= decrement;
            config->emissionAccumulator -= 1.0f;
        } while (config->emissionAccumulator > 1.0f);
        config->position = position;
        config->elapsed = scale;
    }
    return 1;
}
typedef struct WakeTrailVertex {
    s16 x, y, z;
    u16 flags;
    s16 s, t;
    u8 r, g, b, a;
} WakeTrailVertex;

void double_buffer_get(void **, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *wake_trail_draw(WakeTrail *trail, Gfx *gdl, s16 view) {
    WakeTrailVertex *vtx;
    WakeTrailConfig *config;
    WakeTrailPoint *points;
    Vec3f next;
    Vec3f cur;
    f32 dx;
    f32 dz;
    f32 scale;
    f32 nextWidth;
    s32 index;
    s32 previous;
    s32 cursor;
    u8 left;
    u8 right;
    f32 offsetX;
    f32 width;
    s32 curAlpha;
    s32 nextAlpha;
    s16 curTexture;
    s16 tex[3];
    s16 nextTexture;
    u8 flag;
    f32 offsetZ;

    if (trail->count >= 2) {
        double_buffer_get(&trail->buffer, view, (trail->capacity * 3 + 18) * sizeof(WakeTrailVertex), (void **)&vtx,
                          NULL);
        if (vtx != NULL) {
            config = (WakeTrailConfig *)trail->ownerLink;
            points = trail->points;
            flag = 1;
            if (config->flags & 2) {
                s16 remaining;
                u8 fade;

                fade = 0;
                remaining = config->tailFadeCount;
                cursor = trail->tail;
                do {
                    points[cursor].alpha = fade;
                    cursor++;
                    fade += config->tailFadeStep;
                    if (cursor == trail->capacity) {
                        cursor = 0;
                    }
                    remaining--;
                } while (remaining != 0 && cursor != trail->head);
            }
            if (config->flags & 4) {
                s16 remaining;
                u8 fade;

                fade = 0;
                remaining = config->headFadeCount;
                cursor = trail->head - 1;
                if (cursor < 0) {
                    cursor = trail->capacity - 1;
                }
                do {
                    points[cursor].alpha = (points[cursor].alpha * fade) >> 8;
                    cursor--;
                    fade += config->headFadeStep;
                    if (cursor < 0) {
                        cursor = trail->capacity - 1;
                    }
                    remaining--;
                } while (remaining != 0 && cursor != trail->head);
            }
            gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[57], 0, 0, 0, 0, 0x39, 0, 0, &flag, 0x3E);
            gdl = render_set_geometry_mode(gdl, 1, 0x160600);
            gdl = render_set_env_color(gdl, config->color[0], config->color[1], config->color[2], 0xFF, &flag);
            gdl = render_set_prim_color(gdl, 0, 0, 0xFF, 0xFF, 0xFF, 0, &flag);
            gdl = render_set_combine_mode(gdl, 7, &flag);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, 0x5049D8, &flag);
            if (trail->flags & 2) {
                index = trail->head - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = trail->position;
                curTexture = points[index].textureS;
                curAlpha = (points[index].opacity * points[index].alpha) >> 8;
                width = config->initialWidth;
            } else {
                previous = trail->head - 1;
                if (previous < 0) {
                    previous = trail->capacity - 1;
                }
                index = previous - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur.x = points[previous].x;
                cur.y = points[previous].y;
                cur.z = points[previous].z;
                curTexture = points[previous].textureS;
                width = points[previous].width;
                curAlpha = (points[previous].opacity * points[previous].alpha) >> 8;
            }
            next.x = points[index].x;
            next.y = points[index].y;
            next.z = points[index].z;
            nextTexture = points[index].textureS;
            nextWidth = points[index].width;
            nextAlpha = (points[index].opacity * points[index].alpha) >> 8;
            dx = next.x - cur.x;
            dz = next.z - cur.z;
            if (0.0001f < fabsf(dx) || 0.0001f < fabsf(dz)) {
                scale = 1.0f / sqrtf(dx * dx + dz * dz);
            } else {
                scale = 1.0f;
            }
            tex[0] = config->textureT;
            tex[2] = config->textureT + config->textureSpan;
            if (tex[2] < tex[0]) {
                tex[0] = tex[0] % 1024;
                config->textureT = tex[0];
                tex[2] = config->textureT + config->textureSpan;
            }
            tex[1] = (tex[0] + tex[2]) >> 1;
            if (trail->mode == 6) {
                left = 0;
                right = 2;
            } else if (trail->mode == 7) {
                // Both remaining arms are the same in the ROM: mode 7 is tested at 0x151A033C and each arm sets 2 and 0.
                left = 2;
                right = 0;
            } else {
                left = 2;
                right = 0;
            }
            offsetX = -dz * scale * width;
            offsetZ = dx * scale * width;
            vtx->x = cur.x + offsetX;
            vtx->y = cur.y;
            vtx->z = cur.z + offsetZ;
            vtx->s = curTexture;
            vtx->t = tex[left];
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = 0;
            vtx->flags = 0;
            vtx++;
            vtx->x = cur.x;
            vtx->y = cur.y;
            vtx->z = cur.z;
            vtx->s = curTexture;
            vtx->t = tex[1];
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = curAlpha;
            vtx->flags = 0;
            vtx++;
            vtx->x = cur.x - offsetX;
            vtx->y = cur.y;
            vtx->z = cur.z - offsetZ;
            vtx->s = curTexture;
            vtx->t = tex[right];
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = 0;
            vtx->flags = 0;
            vtx++;
            do {
                offsetX = -dz * scale * nextWidth;
                offsetZ = dx * scale * nextWidth;
                vtx->x = next.x + offsetX;
                vtx->y = next.y;
                vtx->z = next.z + offsetZ;
                vtx->s = nextTexture;
                vtx->t = tex[left];
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = 0;
                vtx->flags = 0;
                vtx++;
                vtx->x = next.x;
                vtx->y = next.y;
                vtx->z = next.z;
                vtx->s = nextTexture;
                vtx->t = tex[1];
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = nextAlpha;
                vtx->flags = 0;
                vtx++;
                vtx->x = next.x - offsetX;
                vtx->y = next.y;
                vtx->z = next.z - offsetZ;
                vtx->s = nextTexture;
                vtx->t = tex[right];
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = 0;
                vtx->flags = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 6, 6, 0);
                gSP1Triangle(gdl++, 0, 3, 4, 0);
                gSP1Triangle(gdl++, 0, 4, 1, 0);
                gSP1Triangle(gdl++, 1, 4, 5, 0);
                gSP1Triangle(gdl++, 1, 5, 2, 0);
                // RULE-EXCEPTION: compiler-deleted test (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM shows no test
                // here, so its wording and position are a guess (`!=` and `>` give the same bytes); the form follows sibling
                // joint_trail_draw, which compares its two shades at the same place. Without it curTexture is not kept in $t2
                // through the loop and the diff is 4428.
                if (curTexture < nextTexture) {
                }
                previous = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                if (previous != trail->tail) {
                    cur = next;
                    next.x = points[index].x;
                    next.y = points[index].y;
                    next.z = points[index].z;
                    dx = next.x - cur.x;
                    dz = next.z - cur.z;
                    // RULE-EXCEPTION: compiler-deleted copy (maintainer ruling 2026-12-22, MATCH-PENDING): the ROM has no
                    // instruction for it, only a skipped temporary before 0x151A07A8 (lh $t8,0x10($v0)); without it 6350.
                    curTexture = nextTexture;
                    nextTexture = points[index].textureS;
                    nextAlpha = (points[index].opacity * points[index].alpha) >> 8;
                    if (next.x != cur.x || dz != 0.0f) {
                        scale = 1.0f / sqrtf(dx * dx + dz * dz);
                    } else {
                        scale = 1.0f;
                    }
                    nextWidth = points[index].width;
                }
            } while (previous != trail->tail);
        }
    }
    return gdl;
}
/* Call context: wake_restart_unlink: unique active project prototype */
void wake_restart_unlink(TimedEffect *);
s32 wake_trail_create(WakeTrailNode *, u8);

void wake_restart_update(TimedEffect *timer) {
    struct Lookup { WakeTrailNode *node; u8 mode; };
    struct Lookup *lookup;
    WakeTrailSlots *data;
    Actor *object;
    u8 done;

    done = 0;
    lookup = (struct Lookup *)(timer + 1);
    object = (Actor *)lookup->node->actor;
    data = &lookup->node->trails;
    if (object->interaction_state == 0) {
        done = 1;
    }
    if (object->unique_id != lookup->node->actorId) {
        done = 1;
    }
    if ((done == 0) && (object->jointMatrices != NULL)) {
        s32 result;

        done = 1;
        result = wake_trail_create(lookup->node, lookup->mode);
        if (lookup->mode == 6) {
            data->trail6 = result;
        } else {
            data->trail7 = result;
        }
    }
    if (done) {
        wake_restart_unlink(timer);
        timer->timer = -1;
        timer->flags |= 1;
    }
}
typedef struct WakeTrailLookup {
    void *subject;
    u8 modeOrActorId;
} WakeTrailLookup;

void wake_restart_unlink(TimedEffect *timer) {
    WakeTrailAttachments *slots;

    slots = &(*(WakeAttachmentOwner **)(timer + 1))->attachments;
    if (((WakeTrailLookup *)(timer + 1))->modeOrActorId == 6) {
        slots->restart6 = 0;
        return;
    }
    slots->restart7 = 0;
}
void wake_trail_detach(WakeTrail *);

void wake_trail_event(WakeTrail *trail, WakeTrailLookup *event, u8 eventType) {
    WakeTrailNode **link;
    WakeTrailNode *node;

    link = trail->ownerLink;
    if (eventType == 0xA) {
        node = *link;
        if (node != 0) {
            void *key = node->actor;
            if ((event->subject == key) ||
                (event->modeOrActorId == node->actorId)) {
                wake_trail_detach(trail);
            }
        }
    }
}

void wake_restart_event(TimedEffect *timer, EffectEvent *event, u8 eventType) {
    Actor *actor;

    actor = (*(ActorStateEffect **)(timer + 1))->actor;
    if ((eventType == 0) && ((actor == event->subject.actor) ||
        (event->unk_04.key == actor->unique_id))) {
        wake_restart_unlink(timer);
        effect_destroy(timer);
    }
}
