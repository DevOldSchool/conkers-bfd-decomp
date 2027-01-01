#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/trail_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_effect_dispatch_engine.md
 */

void trail_effect_update(TrailEffect *trail) {
    s8 tertiary;
    u8 primary;
    u8 secondary;
    u8 primaryIndex;
    s8 done;

    done = 0;
    if (trail->flags & 1) {
        trail->timer -= gFrameTicks;
        if (trail->timer < 0) {
            done = 1;
        }
    }
    primary = trail->updateCallback;
    if (primary >= 0xF) {
        effect_destroy(trail);
        return;
    }
    primaryIndex = primary;
    if (primaryIndex != 0 && done == 0) {
        if (gTrailEffectUpdateCallbacks[primary](trail, done) == 0) {
            done = 1;
        }
    }
    secondary = trail->updateCallback2;
    if (secondary >= 0x12) {
        effect_destroy(trail);
        return;
    }
    if (secondary != 0 && done == 0) {
        if (gTrailEffectUpdateCallbacks2[secondary](trail, done) == 0) {
            done = 1;
        }
    }
    if (trail->flags & 0x10) {
        tertiary = trail->updateCallback3;
        if (tertiary < -1 || tertiary >= 8) {
            effect_destroy(trail);
            return;
        }
        if (tertiary != -1 && done == 0) {
            if (gTrailEffectUpdateCallbacks3[tertiary](trail, done) == 0) {
                done = 1;
            }
        }
    }
    if (done != 0) {
        effect_destroy(trail);
    }
}
void trail_effect_release_slots(u8 *arg0) {
    effect_release_slots(arg0 + 0x84, arg0);
}
void trail_effect_release_lights(TrailEffect *arg0);

void trail_effect_free_later(void *effect) {
    trail_effect_release_slots(effect);
    trail_effect_release_lights(effect);
    effect_free_later(effect);
}
void trail_effect_free(void *effect) {
    trail_effect_release_slots(effect);
    trail_effect_release_lights(effect);
    effect_free(effect);
}
void memory_set_tag(void *, s32);

void trail_effect_release_lights(TrailEffect *trail) {
    s32 i;

    for (i = 0; i <= gViewLastIndex; i++) {
        if ((s32)trail->lights.lights[i] != 0) {
            memory_set_tag((void *)(s32)trail->lights.lights[i], 4);
        }
    }
    if ((s32)trail->lights.ambient != 0) {
        memory_set_tag((void *)(s32)trail->lights.ambient, 4);
    }
}
typedef struct TrailCallbackState {
    u8 unk_0[0x20];
    s32 callbackSet;
} TrailCallbackState;

void trail_effect_call_free_later(TrailCallbackState *trail) {
    s32 callbackSet;

    callbackSet = trail->callbackSet;
    if (callbackSet < 0) {
        callbackSet = 0;
    } else if (callbackSet >= 0x14) {
        callbackSet = 0;
    }
    gTrailEffectFreeLaterCallbacks[callbackSet]();
}

void trail_effect_call_free(TrailCallbackState *trail) {
    s32 callbackSet;

    callbackSet = trail->callbackSet;
    if (callbackSet < 0) {
        callbackSet = 0;
    } else if (callbackSet >= 0x14) {
        callbackSet = 0;
    }
    gTrailEffectFreeCallbacks[callbackSet]();
}
void *memcpy(void *, const void *, u32);
void bzero(void *, s32);
void *light_alloc_array(s32);

typedef struct TrailGroundPacket {
    u32 words[9];
} TrailGroundPacket;

typedef struct TrailAllocation {
    u8 unk_0[0x10];
    u8 header[0x1C];
    u8 count;
    u8 tail;
    u8 head;
    u8 updateCallback;
    u8 updateCallback2;
    u8 drawCallback;
    u8 unk_32[2];
    s32 maxLights;
    u8 lightCount;
    u8 unk_39[3];
    void *lights[4];
    void *ambient;
    s32 lightMask;
    f32 lightPosition[3];
    TrailGroundPacket ground;
    u8 buffers[0x10];
    void *points;
    void *data;
    u8 unk_9C[4];
} TrailAllocation;

void *trail_effect_create(TrailEffectParams *params, s32 dataSize, s32 pointSize, s32 updateCallback,
                   s32 updateCallback2, s32 drawCallback, s32 maxLights, s32 lightMask,
                   TrailGroundPacket *ground, u8 eventKey, s32 group) {
    TrailAllocation *allocation;
    s32 i;
    s32 size;
    u8 type;

    size = params->capacity * pointSize;
    type = (params->flags & 0x40) ? 0x4D : 0x22;
    allocation = effect_create(type, group, dataSize + size + 0xA0, 1, eventKey, 1);
    if (allocation == NULL) {
        return NULL;
    }
    allocation->data = (TrailEffect *)allocation + 1;
    allocation->points = (u8 *)allocation->data + dataSize;
    memcpy(allocation->header, params, 0x1C);
    allocation->count = 0;
    allocation->tail = 0;
    allocation->head = 0;
    allocation->updateCallback = updateCallback;
    allocation->updateCallback2 = updateCallback2;
    allocation->drawCallback = drawCallback;
    if (ground != NULL) {
        allocation->ground = *ground;
    } else {
        ((CollisionSurfaceHit *)&allocation->ground)->flags = 0;
    }
    allocation->maxLights = maxLights;
    allocation->lightMask = lightMask;
    allocation->lightCount = 0;
    for (i = 0; i < 4; i++) {
        allocation->lights[i] = NULL;
    }
    allocation->ambient = NULL;
    if (maxLights != 0) {
        for (i = 0; i <= gViewLastIndex; i++) {
            allocation->lights[i] = light_alloc_array(maxLights);
        }
        allocation->ambient = light_alloc_ambient();
    }
    allocation->lightPosition[0] = 0.0f;
    allocation->lightPosition[1] = 0.0f;
    allocation->lightPosition[2] = 0.0f;
    bzero(allocation->buffers, 0x10);
    return allocation;
}
s32 effect_draw_lights(s32, void *, u8, s32, u8, s16, void *, u8, s32);

s32 trail_effect_draw(s32 gdl, TrailEffect *trail, s16 viewport) {
    u8 index;

    gdl = effect_draw_lights(gdl, &trail->lights.maxLights, 0, 0, 0, viewport, &trail->lightPosition, 2,
                             (trail->flags & 0x20) ? trail->groundMaterial : 0);
    index = trail->drawCallback;
    if (index >= 0x13) {
        effect_destroy(trail);
        return gdl;
    }
    if (index != 0) {
        return gTrailEffectDrawCallbacks[index](trail, gdl, viewport);
    }
    return gdl;
}

void trail_effect_call_event(TrailEffect *trail, s32 message, u8 eventType) {
    void (*callback)(TrailEffect *, s32, u8);

    callback = gTrailEffectEventCallbacks[trail->callbackSet];
    if (callback != 0) {
        callback(trail, message, eventType);
    }
}
void effect_send_event(void *, s32, s32, u8);

void trail_effect_send_event(s32 message, u8 eventType) {
    effect_send_event(&gTrailEffectTypes, 2, message, eventType);
}

typedef s32 (*TrailUpdateCallback)(TrailEffect *, s32);
typedef s32 (*TrailDrawCallback)(TrailEffect *, s32, s16);
typedef void (*TrailFreeCallback)(void);
typedef void (*TrailEventCallback)(TrailEffect *, s32, u8);

s8 trail_motion_update(TrailEffect *);
s32 flame_jet_update_points(void *);
s32 joint_trail_update_particles(void *);
s32 wake_trail_update_points(TrailEffect *);
s32 missile_smoke_trail_age(void *);
s32 pipe_stream_update_points(void *);
s32 colored_trail_update_points(TrailEffect *);
s32 liquid_column_update_points(TrailEffect *);
s32 lit_projectile_trail_age(u8 *);
s32 projectile_trail_age(TrailEffect *);
s32 flamethrower_trail_update_points(void *);
s32 follow_trail_update_points(TrailEffect *);
s32 aimed_stream_update_points(void *);
s32 aimed_stream_emit(void *);
s32 flame_jet_update_emit(void *, s32);
s32 joint_trail_update(void *);
s32 liquid_stream_emit(void *);
s32 wake_trail_update(void *);
s32 missile_smoke_trail_update(void *);
s32 pipe_stream_emit_points(void *);
s32 colored_trail_update_fade(TrailEffect *);
s32 liquid_column_emit(void *);
s32 lit_projectile_trail_sample(void *);
s32 projectile_trail_sample(TrailEffect *);
s32 flamethrower_trail_update_emit(void *);
s32 attachment_trail_sample(void *);
s32 linked_trail_sample(TrailEffect *);
s32 ribbon_trail_sample(void *);
s32 follow_trail_sample(void *);
s32 ground_track_sample(u8 *);
s32 flamethrower_trail_clip_and_texture(void *);
s32 attachment_trail_trim(void *);
s32 linked_trail_trim(TrailEffect *);
s32 ribbon_trail_trim_and_wave(void *);
s32 follow_trail_trim_and_fade(void *);
s32 aimed_stream_trace(void *);
s32 ground_track_trim_and_fade(void *);
s32 liquid_column_fade(TrailEffect *);
Gfx * trail_motion_draw(TrailEffect *, Gfx *, s16);
Gfx * flame_jet_draw(u8 *, Gfx *, s16);
Gfx * joint_trail_draw(void *, Gfx *, s16);
Gfx * liquid_stream_draw(void *, Gfx *, s16);
Gfx * missile_smoke_trail_draw(TrailEffect *, Gfx *, s16);
Gfx * pipe_stream_draw(void *, Gfx *, s16);
Gfx * colored_trail_draw(TrailEffect *, Gfx *, s16);
Gfx * lit_projectile_trail_draw(u8 *, Gfx *, s16);
Gfx *projectile_trail_draw(TrailEffect *, Gfx *, s16);
Gfx * flamethrower_trail_draw(void *, Gfx *, s16);
Gfx * attachment_trail_draw(void *, Gfx *, s16);
Gfx *linked_trail_draw(TrailEffect *, Gfx *, s16);
Gfx * ribbon_trail_draw(void *, Gfx *, s16);
Gfx * follow_trail_draw(void *, Gfx *, s16);
Gfx * aimed_stream_draw(u8 *, Gfx *, s16);
Gfx * ground_track_draw(u8 *, Gfx *, s16);
void trail_motion_free(void *);
void aimed_stream_free_later(void *);
void flame_jet_free_later(void *);
void joint_trail_free_later(void *);
void wake_trail_free_later(void *);
void pipe_stream_free_later(void *);
void liquid_column_free_later(void *);
void flamethrower_trail_free_later(void *);
void attachment_trail_free_later(void *);
void linked_trail_free_later(void *);
void follow_trail_strip_free_later(void *);
void ground_track_strip_free_later(void *);
void aimed_stream_free(void *);
void flame_jet_free(void *);
void joint_trail_free(void *);
void wake_trail_free(void *);
void pipe_stream_free(void *);
void liquid_column_free(void *);
void flamethrower_trail_free(void *);
void attachment_trail_free(void *);
void linked_trail_free(void *);
void follow_trail_strip_free(void *);
void ground_track_strip_free(void *);
void aimed_stream_event(TrailEffect *, EffectEvent *, u8);
void flame_jet_event(void *, void *, u8);
void joint_trail_event(void *, void *, u8);
void wake_trail_event(void *, void *, u8);
void missile_smoke_trail_event(TrailEffect *, EffectEvent *, u8);
void pipe_stream_event(TrailEffect *, s32, u8);
void lit_projectile_trail_event(void *, void *, u8);
void projectile_trail_event(TrailEffect *, EffectEvent *, u8);
void flamethrower_trail_event(void *, void *, u8);
void attachment_trail_event(TrailEffect *, EffectEvent *, u8);
void linked_trail_event(TrailEffect *, s32, u8);
void ribbon_trail_event(TrailEffect *, s32, u8);
s32 liquid_stream_update(u8 *, s32);
s32 wake_trail_draw(u8 *, s32, s16);
s32 liquid_column_draw(u8 *, s32, s16);

/*
 * This unit's complete .data section, 0x8008A1D0-0x8008A3D8 plus end-of-object
 * padding to 0x8008A3E0: two display lists that native code does not reference
 * (the records at 0x8008BB8C and 0x8008C448, which carry this unit's callbacks,
 * point at them) and the effect callback tables.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Gfx gTrailEffectSetupDL[] = {
    gsDPPipeSync(),
    gsSPMatrix(&gMatrixIdentity, G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH),
    gsSPTexture(32768, 32768, 0, 0, 1),
    gsSPEndDisplayList(),
};

Gfx gTrailEffectEndDL[] = {
    gsSPTexture(0, 0, 0, 0, 0),
    gsSPEndDisplayList(),
};

s32 (*gTrailEffectUpdateCallbacks[])(TrailEffect *, s32) = {
    NULL,
    (TrailUpdateCallback)trail_motion_update,
    (TrailUpdateCallback)flame_jet_update_points,
    (TrailUpdateCallback)joint_trail_update_particles,
    (TrailUpdateCallback)liquid_stream_update,
    (TrailUpdateCallback)wake_trail_update_points,
    (TrailUpdateCallback)missile_smoke_trail_age,
    (TrailUpdateCallback)pipe_stream_update_points,
    (TrailUpdateCallback)colored_trail_update_points,
    (TrailUpdateCallback)liquid_column_update_points,
    (TrailUpdateCallback)lit_projectile_trail_age,
    (TrailUpdateCallback)projectile_trail_age,
    (TrailUpdateCallback)flamethrower_trail_update_points,
    (TrailUpdateCallback)follow_trail_update_points,
    (TrailUpdateCallback)aimed_stream_update_points,
};
s32 (*gTrailEffectUpdateCallbacks2[])(TrailEffect *, s32) = {
    NULL,
    (TrailUpdateCallback)aimed_stream_emit,
    (TrailUpdateCallback)flame_jet_update_emit,
    (TrailUpdateCallback)joint_trail_update,
    (TrailUpdateCallback)liquid_stream_emit,
    (TrailUpdateCallback)wake_trail_update,
    (TrailUpdateCallback)missile_smoke_trail_update,
    (TrailUpdateCallback)pipe_stream_emit_points,
    (TrailUpdateCallback)colored_trail_update_fade,
    (TrailUpdateCallback)liquid_column_emit,
    (TrailUpdateCallback)lit_projectile_trail_sample,
    (TrailUpdateCallback)projectile_trail_sample,
    (TrailUpdateCallback)flamethrower_trail_update_emit,
    (TrailUpdateCallback)attachment_trail_sample,
    (TrailUpdateCallback)linked_trail_sample,
    (TrailUpdateCallback)ribbon_trail_sample,
    (TrailUpdateCallback)follow_trail_sample,
    (TrailUpdateCallback)ground_track_sample,
};
s32 (*gTrailEffectUpdateCallbacks3[])(TrailEffect *, s32) = {
    (TrailUpdateCallback)flamethrower_trail_clip_and_texture,
    (TrailUpdateCallback)attachment_trail_trim,
    (TrailUpdateCallback)linked_trail_trim,
    (TrailUpdateCallback)ribbon_trail_trim_and_wave,
    (TrailUpdateCallback)follow_trail_trim_and_fade,
    (TrailUpdateCallback)aimed_stream_trace,
    (TrailUpdateCallback)ground_track_trim_and_fade,
    (TrailUpdateCallback)liquid_column_fade,
};
s32 (*gTrailEffectDrawCallbacks[])(TrailEffect *, s32, s16) = {
    NULL,
    (TrailDrawCallback)trail_motion_draw,
    (TrailDrawCallback)flame_jet_draw,
    (TrailDrawCallback)joint_trail_draw,
    (TrailDrawCallback)liquid_stream_draw,
    (TrailDrawCallback)wake_trail_draw,
    (TrailDrawCallback)missile_smoke_trail_draw,
    (TrailDrawCallback)pipe_stream_draw,
    (TrailDrawCallback)colored_trail_draw,
    (TrailDrawCallback)liquid_column_draw,
    (TrailDrawCallback)lit_projectile_trail_draw,
    (TrailDrawCallback)projectile_trail_draw,
    (TrailDrawCallback)flamethrower_trail_draw,
    (TrailDrawCallback)attachment_trail_draw,
    (TrailDrawCallback)linked_trail_draw,
    (TrailDrawCallback)ribbon_trail_draw,
    (TrailDrawCallback)follow_trail_draw,
    (TrailDrawCallback)aimed_stream_draw,
    (TrailDrawCallback)ground_track_draw,
};
void (*gTrailEffectFreeLaterCallbacks[])(void) = {
    (TrailFreeCallback)trail_effect_free_later,
    (TrailFreeCallback)trail_motion_free,
    (TrailFreeCallback)aimed_stream_free_later,
    (TrailFreeCallback)flame_jet_free_later,
    (TrailFreeCallback)joint_trail_free_later,
    (TrailFreeCallback)trail_effect_free_later,
    (TrailFreeCallback)wake_trail_free_later,
    (TrailFreeCallback)wake_trail_free_later,
    (TrailFreeCallback)trail_effect_free_later,
    (TrailFreeCallback)pipe_stream_free_later,
    (TrailFreeCallback)trail_effect_free_later,
    (TrailFreeCallback)liquid_column_free_later,
    (TrailFreeCallback)trail_effect_free_later,
    (TrailFreeCallback)trail_effect_free_later,
    (TrailFreeCallback)flamethrower_trail_free_later,
    (TrailFreeCallback)attachment_trail_free_later,
    (TrailFreeCallback)linked_trail_free_later,
    (TrailFreeCallback)trail_effect_free_later,
    (TrailFreeCallback)follow_trail_strip_free_later,
    (TrailFreeCallback)ground_track_strip_free_later,
};
void (*gTrailEffectFreeCallbacks[])(void) = {
    (TrailFreeCallback)trail_effect_free,
    (TrailFreeCallback)trail_motion_free,
    (TrailFreeCallback)aimed_stream_free,
    (TrailFreeCallback)flame_jet_free,
    (TrailFreeCallback)joint_trail_free,
    (TrailFreeCallback)trail_effect_free,
    (TrailFreeCallback)wake_trail_free,
    (TrailFreeCallback)wake_trail_free,
    (TrailFreeCallback)trail_effect_free,
    (TrailFreeCallback)pipe_stream_free,
    (TrailFreeCallback)trail_effect_free,
    (TrailFreeCallback)liquid_column_free,
    (TrailFreeCallback)trail_effect_free,
    (TrailFreeCallback)trail_effect_free,
    (TrailFreeCallback)flamethrower_trail_free,
    (TrailFreeCallback)attachment_trail_free,
    (TrailFreeCallback)linked_trail_free,
    (TrailFreeCallback)trail_effect_free,
    (TrailFreeCallback)follow_trail_strip_free,
    (TrailFreeCallback)ground_track_strip_free,
};
void (*gTrailEffectEventCallbacks[])(TrailEffect *, s32, u8) = {
    NULL,
    NULL,
    (TrailEventCallback)aimed_stream_event,
    (TrailEventCallback)flame_jet_event,
    (TrailEventCallback)joint_trail_event,
    NULL,
    (TrailEventCallback)wake_trail_event,
    (TrailEventCallback)wake_trail_event,
    (TrailEventCallback)missile_smoke_trail_event,
    pipe_stream_event,
    NULL,
    NULL,
    (TrailEventCallback)lit_projectile_trail_event,
    (TrailEventCallback)projectile_trail_event,
    (TrailEventCallback)flamethrower_trail_event,
    (TrailEventCallback)attachment_trail_event,
    (TrailEventCallback)linked_trail_event,
    ribbon_trail_event,
};
