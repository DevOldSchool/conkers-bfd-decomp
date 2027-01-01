#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/effects/scenery/swarm_control.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_final.md
 */

s32 moving_effect_draw(s32, void *, s16);

typedef struct SwarmEmitter {
    EffectLink link;
    u8 unk_0C[4];
    union {
        s16 pos[3];
        s32 words[2];
        f32 *target;
    } source;
    s32 x;
    s32 y;
    s32 z;
    u8 unk_24[4];
    s16 lastX;
    s16 lastY;
    s16 lastZ;
    u16 handle;
    s16 offsetY;
    s16 memberSpeed;
    u8 id;
    u8 memberCount;
    u8 mask;
    u8 active;
} SwarmEmitter;

/* The effect that swarm_draw_member draws: its emitter says which views see it. */
typedef struct SwarmDrawMember {
    u8 unk_00[0x14];
    SwarmEmitter *emitter;
} SwarmDrawMember;

s32 swarm_draw_member(s32 gdl, SwarmDrawMember *member, s16 view) {
    s32 viewBit;
    SwarmEmitter *emitter;

    emitter = member->emitter;
    viewBit = 1 << view;
    if (emitter->mask & viewBit) {
        return moving_effect_draw(gdl, member, view);
    }
    return gdl;
}
void effect_frame_noop(void) {

}
void sound_update_position(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void swarm_update(SwarmEmitter *emitter) {
    f32 fromX;
    f32 fromY;
    f32 fromZ;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 dist;
    s32 sourceTag;
    s32 tx;
    s32 ty;
    s32 tz;
    s32 mask;
    s32 distSq;
    s16 limit;

    emitter->lastX = emitter->x;
    emitter->lastY = emitter->y;
    emitter->lastZ = emitter->z;
    // RULE-EXCEPTION: once-used copy, the reference keeps pos[2] in its own register so x,y,z load into a1..a3 (0x34 lw a1,24(s3)); testing pos[2] directly scores 82, reusing sourceTag in the second test scores 2125
    sourceTag = emitter->source.pos[2];
    if (sourceTag == -0x8000) {
        f32 *target = emitter->source.target;

        fromX = target[0];
        fromY = target[1];
        fromZ = target[2];
    } else {
        fromX = emitter->source.pos[0];
        fromY = emitter->source.pos[1];
        fromZ = emitter->source.pos[2];
    }
    dx = fromX - emitter->x;
    dy = fromY - emitter->y;
    dz = fromZ - emitter->z;
    dist = sqrtf(dx * dx + dy * dy + dz * dz);
    if (dist > 1.0f) {
        // RULE-EXCEPTION: reuse, dist holds 16/dist and the reference has no home for a scale local; a separate scale local scores 1441 (frame 0xD0)
        dist = 16.0f / dist;
        emitter->x = emitter->x + dx * dist;
        emitter->y = emitter->y + dy * dist;
        emitter->z = emitter->z + dz * dist;
    }
    // RULE-EXCEPTION: block scope, the reference fills the bc1f delay slot with nop (0x10C) only when i is block-local; a function-scope i scores 400
    {
        s32 i;

        mask = 0;
        for (i = 0; i <= gViewLastIndex; i++) {
            // RULE-EXCEPTION: frame, the reference reserves homes at 0x84 and 0x80 that no instruction touches; without view and matrix the frame is 0xC0 not 0xC8 (score 10), with view only 32, with matrix only 72
            GameRenderView *view = &gViews[i];
            u8 *matrix = &gViewMatricesFloat[i * 0x40];

            if (view_test_box(view, matrix, emitter->x, emitter->y, emitter->z, 100.0f, 100.0f, 2500.0f)) {
                mask |= 1 << i;
            }
        }
    }
    emitter->mask = mask;
    if (emitter->active != 0) {
        u16 handle = emitter->handle;

        if (handle == 0) {
            emitter->handle = sound_play(0x4A2, 10000, 0, 0, 0, emitter->x, emitter->y, emitter->z, 100, 800);
        } else {
            sound_update_position(handle, 10000, 0, 0, 0, emitter->x, emitter->y, emitter->z, 100, 800);
        }
    }
    if (emitter->source.pos[2] == -0x8000) {
        f32 *target = emitter->source.target;

        tx = target[0];
        ty = target[1];
        tz = target[2];
    } else {
        tx = emitter->source.pos[0];
        ty = emitter->source.pos[1];
        tz = emitter->source.pos[2];
    }
    ty += emitter->offsetY;
    distSq = (tx - emitter->x) * (tx - emitter->x) + (ty - emitter->y) * (ty - emitter->y) + (tz - emitter->z) * (tz - emitter->z);
    if (distSq > 10000) {
        limit = 1600;
        if (emitter->memberSpeed != limit) {
            emitter->memberSpeed += gFrameTicks + 40;
            if (emitter->memberSpeed > limit) {
                emitter->memberSpeed = limit;
            }
        }
    } else {
        limit = 800;
        if (emitter->memberSpeed != limit) {
            emitter->memberSpeed -= gFrameTicks + 40;
            if (emitter->memberSpeed < limit) {
                emitter->memberSpeed = limit;
            }
        }
    }
}

void *swarm_find_by_id(u8 swarmId) {
    SwarmEmitter *emitter;
    u8 target;

    emitter = gSwarmEmitterHead;
    target = swarmId;
    while (emitter != 0) {
        if (emitter->id == target) {
            return emitter;
        }
        emitter = (SwarmEmitter *)emitter->link.next;
    }
    return 0;
}
/* Call context: swarm_find_by_id: unique active project prototype */
void * swarm_find_by_id(u8);

void swarm_follow_target(u8 swarmId, void *target, s16 offsetY) {
    SwarmEmitter *emitter;

    emitter = swarm_find_by_id(swarmId);
    if (emitter != 0) {
        emitter->source.target = target;
        emitter->source.words[1] = 0x80000000;
        emitter->offsetY = offsetY;
    }
}
/* Call context: swarm_find_by_id: unique active project prototype */

void swarm_move_to(u8 swarmId, s32 x, s32 y, s32 z, s16 offsetY) {
    SwarmEmitter *emitter;

    emitter = swarm_find_by_id(swarmId);
    if (emitter != 0) {
        emitter->source.words[0] = (s32) ((x << 0x10) | (y & 0xFFFF));
        emitter->source.words[1] = (s32) (z << 0x10);
        emitter->offsetY = offsetY;
    }
}

s32 swarm_distance_to_actor(u8 swarmId, s32 actorIndex) {
    s32 dz;
    s32 dy;
    s32 dx;
    Actor *actor;
    SwarmEmitter *emitter;

    emitter = swarm_find_by_id(swarmId);
    if (emitter != 0) {
        actor = &gActors[actorIndex];
        dx = (s32)(actor->x_position -
                             (f32)emitter->x);
        dy = (s32)(actor->y_position -
                             (f32)emitter->y);
        dz = (s32)(actor->z_position -
                             (f32)emitter->z);
        dx *= dx;
        dy *= dy;
        dz *= dz;
        return (s32)sqrtf((f32)(dx + dy + dz));
    }
    return 1;
}
typedef struct SwarmSoundOwner {
    u8 unk_0[0x2E];
    u16 soundHandle;
} SwarmSoundOwner;

typedef struct SwarmMemberLink {
    u8 unk_0[8];
    struct SwarmMemberLink *next;
    u8 unk_C[8];
    SwarmSoundOwner *owner;
} SwarmMemberLink;

void sound_stop(s32, SwarmMemberLink *);

void swarm_destroy(SwarmSoundOwner *emitter) {
    SwarmMemberLink *next;
    SwarmMemberLink *node;

    node = (SwarmMemberLink *)gEffectLists[0][0x3B];
    sound_stop(emitter->soundHandle, node);
    while (node != 0) {
        next = node->next;
        if (emitter == node->owner) {
            effect_destroy((u8 *)node);
        }
        node = next;
    }
    effect_free(emitter);
}
void *swarm_find_by_id(u8);

void swarm_destroy_by_id(u8 swarmId) {
    swarm_destroy(swarm_find_by_id(swarmId));
}
