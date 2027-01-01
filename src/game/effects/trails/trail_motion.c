#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/trail_motion.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_parametric_elements.md
 */

void *memcpy(void *, const void *, u32);
struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);

void *trail_effect_create_with_motion(TrailEffectParams *params, TrailMotionParams *motionParams, s32 extraBytes,
                                      s32 update, s32 callback, s32 endCallback, s32 hitCallback, s32 hitCallback3,
                                      s32 arg8, s32 maxLights, s32 lightMask, TrailRenderParams *render, s32 ground,
                                      u8 eventKey, s32 group) {
    TrailEffect *effect;
    TrailMotion *motion;

    params->callbackSet = 1;
    effect = trail_effect_create(params, extraBytes + sizeof(*motion), 0x14, 1, 0, 1, maxLights, lightMask,
                                 (struct TrailGroundPacket *)ground, eventKey, group);
    if (effect == NULL) {
        return NULL;
    }
    motion = effect->data;
    memcpy(motion, motionParams, sizeof(*motionParams));
    motion->update = update;
    motion->callback = callback;
    motion->endCallback = endCallback;
    motion->hitCallback = hitCallback;
    motion->hitCallback3 = hitCallback3;
    motion->unk_25 = arg8;
    *(TrailRenderParams *)&motion->renderFlags = *render;
    return effect;
}
typedef s32 (*TrailMotionUpdateCallback)();

s8 trail_motion_update(TrailEffect *trail) {
    TrailMotion *motion = trail->data;
    s8 state = 0;
    u8 index;
    TrailMotionPoint *points;

    index = motion->update;
    if (index != 0) {
        if (gTrailMotionUpdateCallbacks[index](trail) == 0) {
            state = 1;
        }
    }
    index = motion->callback;
    // RULE-EXCEPTION: mixed zero spellings, !state here and state == 0 below keep IDO from sharing one sltiu; one spelling hoists sltiu a3,a2,1 above the flags test (reference bnez a2 at 0x15147F58) and scores 1244
    if (index != 0 && !state) {
        if (gTrailMotionUpdateCallbacks2[index](trail) == 0) {
            state = 1;
        }
    }
    if ((motion->flags & 0x40) && state == 0) {
        s16 count;
        s32 product;

        count = trail->timer;
        if (count < motion->fadeOutStart) {
            product = count * motion->fadeOutRate;
            if (product < motion->alpha) {
                motion->alpha = product;
            }
        }
    }
    if (state != 0) {
        index = motion->endCallback;
        if (index != 0) {
            gTrailMotionEndCallbacks[index](trail, state == 0, state);
        }
    }
    points = trail->points;
    if (trail->count > 0) {
        // RULE-EXCEPTION: (u32) byte arithmetic as in trail_motion_grow. Using points + trail->tail
        // swaps addu t8,v0,t7 at 0x15147FEC (score 10).
        trail->lightPosition = *(Vec3f *)((u32)points + trail->tail * 0x14);
    } else {
        trail->lightPosition.x = 0.0f;
        trail->lightPosition.y = 0.0f;
        trail->lightPosition.z = 0.0f;
    }
    return state == 0;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
typedef struct TrailMotionVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} TrailMotionVertex;

typedef struct TrailMotionColor {
    s16 alpha, blue, green, red;
} TrailMotionColor;

void double_buffer_get(void **, s16, s32, void **, u8 *);
Vec3f *camera_get_position(s32);
u32 texture_get_image(s32, s32, s32, u8);
s32 texture_load_resolved(Gfx *, void *, s32, s32, s32, s32, s32, s32, s32, s32);
void effect_get_prim_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, s32, u8, u8, u8, u8, u8, u8);
void effect_get_env_color(s16 *, s16 *, s16 *, s16 *, u8, u8, u8, u8, u8, u8, u8, u8, u8, u8);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *trail_motion_draw(TrailEffect *trail, Gfx *gdl, s16 view) {
    TrailMotion *motion;
    TrailMotionVertex *vtx;
    u8 flag;
    Vec3f next;
    Vec3f cur;
    s32 index;
    s32 previous;
    Vec3f *camera;
    TrailMotionPoint *points;
    Vec3f toCamera;
    Vec3f delta;
    Vec3f normal;
    f32 length;
    TrailMotionColor primColor;
    TrailMotionColor envColor;
    u32 texture;

    motion = trail->data;
    if (trail->count >= 2) {
        double_buffer_get(trail->buffers, view, (trail->capacity * 2 - 2) * sizeof(TrailMotionVertex),
                          (void **)&vtx, NULL);
        if (vtx == NULL) {
            return gdl;
        }
        // RULE-EXCEPTION: redundant test, the reference tests vtx again after the early return (0x151480CC beqz $v0); without it scores 1840
        if (vtx != NULL) {
            if (gFrameBufferIndex != 0) {
                vtx += trail->capacity * 2 - 2;
            }
            flag = 1;
            camera = camera_get_position(view);
            points = trail->points;
            texture = texture_get_image(0, motion->texture, 0, 2);
            if (texture != gRenderLastTexture) {
                gTrailMotionTexture.image = gTrailMotionTextureIds[motion->texture];
                gdl = (Gfx *)texture_load_resolved(gdl, &gTrailMotionTexture, 0, 0, 0, 0, 2, 0x100, 0x100,
                       (motion->flags & 0x80) ? 0x3E : 3);
                gRenderLastTexture = texture;
            }
            effect_get_prim_color(&primColor.red, &primColor.green, &primColor.blue, &primColor.alpha,
                                  0, 0, 0, 0, 0, 0, 0, motion->alpha, motion->intensity, motion->primMode);
            effect_get_env_color(&envColor.red, &envColor.green, &envColor.blue, &envColor.alpha,
                                  0, 0, 0, 0, 0, 0, 0, motion->alpha, motion->intensity, motion->envMode);
            gdl = render_set_geometry_mode(gdl, motion->geometrySet, motion->geometryClear);
            gdl = render_set_env_color(gdl, envColor.red, envColor.green, envColor.blue, envColor.alpha, &flag);
            gdl = render_set_prim_color(gdl, 0, 0, primColor.red, primColor.green,
                                        primColor.blue, primColor.alpha, &flag);
            gdl = render_set_combine_mode(gdl, motion->combineMode, &flag);
            gdl = render_set_other_mode(gdl, motion->renderFlags | 0x80000 | gTextureLutMode | 0x2000 | 0xC00 | motion->renderFlags2 | motion->renderFlags3,
                                 gRenderModes[motion->renderMode][0] | gRenderModes[motion->renderMode][1], &flag);
            previous = trail->head - 1;
            if (previous < 0) {
                previous = trail->capacity - 1;
            }
            index = previous - 1;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            // RULE-EXCEPTION: byte arithmetic on points as in trail_motion_update; &points[i] swaps addu v0,t5,t9 at 0x15148378 (scores 40)
            cur = *(Vec3f *)((u8 *)points + previous * 0x14);
            next = *(Vec3f *)((u8 *)points + index * 0x14);
            delta.x = cur.x - next.x;
            delta.y = cur.y - next.y;
            delta.z = cur.z - next.z;
            toCamera.x = cur.x - camera->x;
            toCamera.y = cur.y - camera->y;
            toCamera.z = cur.z - camera->z;
            normal.x = delta.y * toCamera.z - toCamera.y * delta.z;
            normal.y = delta.z * toCamera.x - toCamera.z * delta.x;
            normal.z = delta.x * toCamera.y - toCamera.x * delta.y;
            length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
            if (length == 0.0f) {
                normal.x = 0.0f;
                normal.y = 0.0f;
                normal.z = 0.0f;
            } else {
                f32 scale = motion->width / length;

                normal.x *= scale;
                normal.y *= scale;
                normal.z *= scale;
            }
            vtx->x = cur.x + normal.x;
            vtx->y = cur.y + normal.y;
            vtx->z = cur.z + normal.z;
            vtx->t = (points + previous)->textureOffset + 0x4000;
            vtx->s = 0x43C0;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = 0xFF;
            vtx->flag = 0;
            vtx++;
            vtx->x = cur.x - normal.x;
            vtx->y = cur.y - normal.y;
            vtx->z = cur.z - normal.z;
            vtx->t = (points + previous)->textureOffset + 0x4000;
            vtx->s = 0x4000;
            vtx->r = 0xFF;
            vtx->g = 0xFF;
            vtx->b = 0xFF;
            vtx->a = 0xFF;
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
                length = sqrtf(normal.x * normal.x + normal.y * normal.y + normal.z * normal.z);
                if (length == 0.0f) {
                    normal.x = 0.0f;
                    normal.y = 0.0f;
                    normal.z = 0.0f;
                } else {
                    f32 scale = motion->width / length;

                    normal.x *= scale;
                    normal.y *= scale;
                    normal.z *= scale;
                }
                vtx->x = next.x + normal.x;
                vtx->y = next.y + normal.y;
                vtx->z = next.z + normal.z;
                vtx->t = (points + index)->textureOffset + 0x4000;
                vtx->s = 0x43C0;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = 0xFF;
                vtx->flag = 0;
                vtx++;
                vtx->x = next.x - normal.x;
                vtx->y = next.y - normal.y;
                vtx->z = next.z - normal.z;
                vtx->t = (points + index)->textureOffset + 0x4000;
                vtx->s = 0x4000;
                vtx->r = 0xFF;
                vtx->g = 0xFF;
                vtx->b = 0xFF;
                vtx->a = 0xFF;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                previous = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                cur = *(Vec3f *)((u8 *)points + previous * 0x14);
                next = *(Vec3f *)((u8 *)points + index * 0x14);
            } while (previous != trail->tail);
        }
    }
    return gdl;
}

s32 trail_motion_grow(TrailEffect *trail) {
    TrailMotionPoint *points;
    TrailMotion *motion;
    s32 phase;
    struct {
        u16 step;
        u8 pad2[2];
    } interval;
    s32 index;
    s32 count;
    s32 phaseIndex;
    TrailMotionPoint *point;

    points = trail->points;
    motion = trail->data;
    index = trail->tail;
    if (index != trail->head) {
        do {
            point = (TrailMotionPoint *)((u32)points + index * 0x14);
            index++;
            point->velocityY -= motion->gravity * gFrameTimeStep;
            point->position.x += motion->velocityX * gFrameTimeStep;
            point->position.y += point->velocityY * gFrameTimeStep;
            point->position.z += motion->velocityZ * gFrameTimeStep;
            if (index == trail->capacity) {
                index = 0;
            }
        } while (index != trail->head);
    }
    count = trail->count;
    if (count < trail->capacity - 1) {
        phase = (motion->flags & 0x20) ? 0x1000 : 0;
        if (count != 0) {
            interval.step = 0x1000 / count;
        }
        trail->count = count + 1;
        points[trail->head].position = trail->position;
        points[trail->head].velocityY = motion->velocityY;
        trail->head++;
        if (trail->head == trail->capacity) {
            trail->head = 0;
        }
        phaseIndex = trail->tail;
        if (phaseIndex != trail->head) {
            do {
                points[phaseIndex].textureOffset = phase;
                if (motion->flags & 0x20) {
                    phase = (phase - interval.step) & 0xFFFF;
                } else {
                    phase += interval.step;
                    phase &= 0xFFFF;
                }
                phaseIndex++;
                if (phaseIndex == trail->capacity) {
                    phaseIndex = 0;
                }
            } while (phaseIndex != trail->head);
        }
    } else if (motion->flags & 0x17) {
        motion->update = 3;
    } else {
        motion->update = 2;
    }
    return 1;
}

s32 trail_motion_move(TrailEffect *trail) {
    s32 index;
    TrailMotionPoint *point;
    TrailMotion *motion;
    u8 *records = trail->points;

    motion = trail->data;
    index = trail->head;
    do {
        index -= 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        point = (TrailMotionPoint *)((s32)records + (index * 0x14));
        point->velocityY = (f32) (point->velocityY - (motion->gravity * gFrameTimeStep));
        point->position.x = (f32) (point->position.x + (motion->velocityX * gFrameTimeStep));
        point->position.y = (f32) (point->position.y + (point->velocityY * gFrameTimeStep));
        point->position.z = (f32) (point->position.z + (motion->velocityZ * gFrameTimeStep));
    } while (index != trail->tail);
    return 1;
}

typedef s32 (*TrailMotionHitCallback)(void *, f32, f32, f32, f32, void *);
s32 collision_find_ground(f32 *, u16, f32, void *);

s32 trail_motion_move_and_collide(TrailEffect *trail) {
    s32 index;
    TrailMotion *motion;
    s32 points;
    Vec3f oldPosition;
    Vec3f position;
    u8 callback;

    motion = trail->data;
    points = (s32)trail->points;
    index = trail->head;
    if (motion->flags & 7) {
        oldPosition = *(Vec3f *)((u32)points + trail->tail * 0x14);
    }
    do {
        index--;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        ((TrailMotionPoint *)((u32)points + index * 0x14))->velocityY -= motion->gravity * gFrameTimeStep;
        ((TrailMotionPoint *)((u32)points + index * 0x14))->position.x += motion->velocityX * gFrameTimeStep;
        ((TrailMotionPoint *)((u32)points + index * 0x14))->position.y += ((TrailMotionPoint *)((u32)points + index * 0x14))->velocityY * gFrameTimeStep;
        ((TrailMotionPoint *)((u32)points + index * 0x14))->position.z += motion->velocityZ * gFrameTimeStep;
    } while (index != trail->tail);
    if (motion->flags & 0x17) {
        if (((TrailMotionPoint *)((u32)points + trail->tail * 0x14))->position.y < oldPosition.y) {
            position.x = ((TrailMotionPoint *)((u32)points + trail->tail * 0x14))->position.x;
            position.y = oldPosition.y;
            position.z = ((TrailMotionPoint *)((u32)points + trail->tail * 0x14))->position.z;
            if (collision_find_ground(&position.x, 0,
                                      ((TrailMotionPoint *)((u32)points + trail->tail * 0x14))->position.y,
                                      &trail->ground) != 0) {
                if (trail->ground.active == 3) {
                    callback = motion->hitCallback3;
                    if (callback != 0 &&
                        gTrailMotionWaterHitCallbacks[callback](trail, oldPosition.x, oldPosition.y,
                                             oldPosition.z, trail->ground.height,
                                             trail->ground.points) == 0) {
                        return 0;
                    }
                } else {
                    callback = motion->hitCallback;
                    if (callback != 0 &&
                        gTrailMotionHitCallbacks[callback](trail, oldPosition.x, oldPosition.y,
                                             oldPosition.z, trail->ground.height,
                                             trail->ground.points) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

s32 trail_motion_shrink(TrailEffect *trail) {
    TrailMotion *motion;
    TrailMotionPoint *points;
    u16 step;
    u16 value;
    s32 i;

    if (trail->count >= 3) {
        trail->count--;
        points = trail->points;
        motion = trail->data;
        i = trail->tail;
        step = 0x1000 / trail->count;
        value = (motion->flags & 0x20) ? 0x1000 : 0;
        if (--trail->head < 0) {
            trail->head = trail->capacity - 1;
        }
        while (i != trail->head) {
            points[i].textureOffset = value;
            if (motion->flags & 0x20) {
                value -= step;
            } else {
                value += step;
            }
            if (++i == trail->capacity) {
                i = 0;
            }
        }
        return 1;
    }
    return 0;
}
s32 trail_motion_stop_on_hit(TrailEffect *trail, s32 unusedX, s32 unusedY, s32 unusedZ) {
    TrailMotion *motion;

    motion = trail->data;
    motion->update = 4;
    return 1;
}

typedef struct CutsceneTrailParams {
    f32 x;
    f32 y;
    f32 z;
    s16 timer;
    s16 flags;
    s32 callbackSet;
    u8 updateCallback3;
    s8 capacity;
    u8 unk_16[2];
} CutsceneTrailParams;

void cutscene_create_angled_trail(u8 texture, f32 x, f32 y, f32 z, s32 extraCapacity,
                    s32 yaw, s32 pitch, f32 speed, s16 timer, f32 width,
                    f32 gravity, u8 eventKey) {
    f32 horizontalSpeed;
    CutsceneTrailParams trail;
    TrailMotionParams motion;
    f32 pitchCos;
    f32 pitchSin;
    f32 yawCos;
    f32 yawSin;
    TrailRenderParams colors;

    pitchCos = effect_cos_byte((u8)pitch);
    pitchSin = effect_cos_byte((u8)(pitch - 0x40));
    yawCos = effect_cos_byte((u8)yaw);
    yawSin = effect_cos_byte((u8)(yaw - 0x40));

    trail.callbackSet = 1;
    trail.flags = 1;
    motion.intensity = 0xFF;
    motion.flags = 8;
    motion.texture = texture;
    if (texture == 0xA) {
        motion.flags = 0x28;
    }

    trail.x = x;
    trail.y = y;
    trail.z = z;
    motion.width = width;
    motion.gravity = gravity;
    horizontalSpeed = speed * pitchCos;
    motion.velocity.x = horizontalSpeed * yawSin;
    motion.velocity.y = -speed * pitchSin;
    motion.alpha = 0xFF;
    motion.velocity.z = horizontalSpeed * yawCos;
    trail.capacity = extraCapacity + 3;
    trail.timer = timer;

    colors.renderFlags = 0;
    colors.geometrySet = 1;
    colors.geometryClear = 0x160600;
    colors.renderMode = 3;
    colors.combineMode = 0x10;
    colors.renderFlags2 = 0x80;
    colors.renderFlags3 = 0x20;
    colors.primMode = 0;
    colors.envMode = 9;
    trail_effect_create_with_motion((TrailEffectParams *)&trail, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                  &colors, 0, eventKey, 1);
}
s32 trail_motion_fade(TrailEffect *trail) {
    s32 alpha;
    TrailMotion *motion;

    motion = trail->data;
    alpha = trail->timer * 8;
    if (alpha >= 0x100) {
        alpha = 0xFF;
    }
    motion->alpha = alpha;
    // The ROM tests the stored byte unsigned (andi 0xFF; bgez), so this branch is never taken.
    if ((alpha & 0xFF) < 0) {
        return 0;
    }
    return 1;
}
void trail_motion_free(void *effect) {
    trail_effect_free_later(effect);
}

s32 actor_trail_grow_from_box(TrailEffect *);
s32 actor_trail_fade(TrailEffect *);
s32 death_drip_trail_fade(TrailEffect *);
s32 trail_ring_burst_fade(TrailEffect *);
s32 cutscene_spray_fade(TrailEffect *);
s32 arc_trail_fade(TrailEffect *);
s32 pipe_trail_fade(TrailEffect *);
s32 trail_motion_fade_by_eight(TrailEffect *);
s32 trail_motion_fade_by_sixteen(TrailEffect *);
s32 spray_trail_check_water(TrailEffect *);
s32 edge_trail_fade(TrailEffect *);
s32 lava_trail_fade(TrailEffect *);
s32 actor_trail_hit_ground(TrailEffect *, s32, s32, s32, f32);
s32 trail_hit_create_large_splat(TrailEffect *, s32, s32, s32, f32, void *);
s32 trail_hit_create_small_splat(TrailEffect *, s32, s32, s32, f32, void *);
s32 pipe_trail_hit_ground(TrailEffect *, s32, s32, s32, f32, s32);
s32 surface_splash_trail_hit_ground(TrailEffect *, s32, s32, s32, f32, s32);
s32 liquid_trail_hit_ground(TrailEffect *, s32, s32, s32, f32, s32);
s32 actor_trail_hit_water(TrailEffect *, s32, s32, s32, f32, s32);
s32 surface_splash_trail_hit_water(TrailEffect *, s32, s32, s32, f32, s32);
s32 trail_motion_water_hit_noop(s32, s32, s32, s32);
s32 liquid_trail_hit_water(TrailEffect *, s32, s32, s32, f32, s32);

/*
 * This unit's complete .data section, five callback tables at
 * 0x8008A3E0-0x8008A464 plus end-of-object padding to 0x8008A470.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gTrailMotionUpdateCallbacks[])() = {
    NULL,
    (TrailMotionUpdateCallback)trail_motion_grow,
    (TrailMotionUpdateCallback)trail_motion_move,
    (TrailMotionUpdateCallback)trail_motion_move_and_collide,
    (TrailMotionUpdateCallback)trail_motion_shrink,
    (TrailMotionUpdateCallback)actor_trail_grow_from_box,
};
s32 (*gTrailMotionUpdateCallbacks2[])() = {
    NULL,
    (TrailMotionUpdateCallback)actor_trail_fade,
    (TrailMotionUpdateCallback)death_drip_trail_fade,
    (TrailMotionUpdateCallback)trail_ring_burst_fade,
    (TrailMotionUpdateCallback)cutscene_spray_fade,
    (TrailMotionUpdateCallback)arc_trail_fade,
    (TrailMotionUpdateCallback)trail_motion_fade,
    (TrailMotionUpdateCallback)pipe_trail_fade,
    (TrailMotionUpdateCallback)trail_motion_fade_by_eight,
    (TrailMotionUpdateCallback)trail_motion_fade_by_sixteen,
    (TrailMotionUpdateCallback)spray_trail_check_water,
    (TrailMotionUpdateCallback)edge_trail_fade,
    (TrailMotionUpdateCallback)lava_trail_fade,
};
s32 (*gTrailMotionEndCallbacks[])() = {
    NULL,
};
s32 (*gTrailMotionHitCallbacks[])(void *, f32, f32, f32, f32, void *) = {
    NULL,
    (TrailMotionHitCallback)trail_motion_stop_on_hit,
    (TrailMotionHitCallback)actor_trail_hit_ground,
    (TrailMotionHitCallback)trail_hit_create_large_splat,
    (TrailMotionHitCallback)trail_hit_create_small_splat,
    (TrailMotionHitCallback)pipe_trail_hit_ground,
    (TrailMotionHitCallback)surface_splash_trail_hit_ground,
    (TrailMotionHitCallback)liquid_trail_hit_ground,
};
s32 (*gTrailMotionWaterHitCallbacks[])(void *, f32, f32, f32, f32, void *) = {
    NULL,
    (TrailMotionHitCallback)actor_trail_hit_water,
    (TrailMotionHitCallback)surface_splash_trail_hit_water,
    (TrailMotionHitCallback)trail_motion_water_hit_noop,
    (TrailMotionHitCallback)liquid_trail_hit_water,
};
