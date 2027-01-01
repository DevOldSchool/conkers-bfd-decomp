#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/actors/actor_pair_strand.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_radial_queue_render_groups.md
 */

/* The two end points of the strand between two characters, each in the space of a joint of its character. actor_pair_strand_draw reads them.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gPairStrandStart[3] = { -3.0f, 11.0f, -4.0f };
const f32 gPairStrandEnd[3] = { 0.0f, -5.0f, -7.0f };

void *memcpy(void *, const void *, u32);
void *actor_find_by_id(u8);

typedef struct {
    Vtx_t vertices[2][44];
    Actor *first;
    u8 firstKey;
    u8 unk_585[3];
    Actor *second;
    u8 secondKey;
    u8 unk_58D[3];
    f32 width;
    f32 fadeStart;
    f32 fadeEnd;
    f32 fadeScale;
    f32 fadeMax;
    u8 unk_5A4[4];    // included in the 0x5A8 bytes copied to the timed effect
} ActorPairStrand;

s32 actor_pair_strand_create(s16 initialTimer, u8 eventKey, s32 group) {
    TimedEffect *effect;
    f32 fadeEnd;
    ActorPairStrand packet;

    packet.firstKey = 0x17;
    packet.secondKey = 0x16;
    packet.first = actor_find_by_id(packet.firstKey);
    packet.second = actor_find_by_id(packet.secondKey);
    fadeEnd = 250.0f;
    packet.fadeEnd = fadeEnd;
    packet.width = 18.0f;
    packet.fadeStart = 0.0f;
    packet.fadeMax = 0.9f;
    packet.fadeScale = 1.0f / fadeEnd;
    effect = timer_callback_object_create(initialTimer, -1, -1, 1, 1, 0x15, sizeof(packet), eventKey, group);
    if (effect != NULL) {
        memcpy(effect + 1, &packet, sizeof(packet));
    }
    return (s32)effect;
}
typedef struct {
    Actor *first;
    Actor *second;
    u8 firstKey;
    u8 secondKey;
} ActorPairStrandSwap;

f32 sinf(f32);
void matrix_transform_offset(const f32 *, f32 *, s32);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_env_color(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *render_set_prim_color(Gfx *, s32, s32, s32, s32, s32, s32, u8 *);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

Gfx *actor_pair_strand_draw(Gfx *gdl, TimedEffect *effect, s16 view) {
    ActorPairStrand *state;
    u8 failed;
    u8 changed;
    s32 i;
    Vtx_t *vtx;
    Vec3f *pos;
    f32 lenSq;
    f32 inv;
    Vec3f perp;
    f32 w;
    Vec3f start;
    Vec3f end;
    Vec3f dir;
    f32 dx, dy, dz;
    Vec3f cur;
    f32 t;
    f32 count;
    f32 length;
    f32 fade;
    f32 stepX, stepY, stepZ;
    f32 angle;
    f32 mag;
    f32 wave;

    failed = 0;
    state = (ActorPairStrand *)(effect + 1);
    if (state->first->interaction_state == 0 || state->first->unique_id != state->firstKey) {
        failed = 1;
    }
    if (state->second->interaction_state == 0 || state->second->unique_id != state->secondKey) {
        failed = 1;
    }
    if (!failed && state->first->jointMatrices != NULL && state->second->jointMatrices != NULL) {
        matrix_transform_offset(gPairStrandStart, &start.x, (s32)&state->first->jointMatrices[gPairStrandStartJoint]);
        matrix_transform_offset(gPairStrandEnd, &end.x, (s32)&state->second->jointMatrices[gPairStrandEndJoint]);
        changed = 1;
        vtx = state->vertices[gFrameBufferIndex];
        pos = &gCameras[view].position;
        gdl = render_set_geometry_mode(gdl, 0x200005, 0x60600);
        gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[86], 0, 0, 0, 0, 0x56, 0, 0, &changed, 3);
        gdl = render_set_env_color(gdl, 0xFF, 0xFF, 0xFF, 0xFF, &changed);
        gdl = render_set_prim_color(gdl, 0, 0, 0xFF, 0xFF, 0xFF, 0xFF, &changed);
        gdl = render_set_combine_mode(gdl, 0x2E, &changed);
        gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[5][0] | gRenderModes[5][1], &changed);
        dir.x = end.x - start.x;
        dir.y = end.y - start.y;
        dir.z = end.z - start.z;
        length = vector_length(&dir);
        dx = dir.x * 0.5f + start.x - pos->x;
        dy = dir.y * 0.5f + start.y - pos->y;
        dz = dir.z * 0.5f + start.z - pos->z;
        perp.x = dir.y * dz - dy * dir.z;
        perp.y = dir.z * dx - dz * dir.x;
        perp.z = dir.x * dy - dx * dir.y;
        lenSq = perp.x * perp.x + perp.y * perp.y + perp.z * perp.z;
        if (lenSq == 0.0f) {
            perp.x = 0.0f;
            perp.y = 0.0f;
            perp.z = 0.0f;
        } else {
            mag = sqrtf(lenSq);
            inv = state->width / mag;
            perp.x *= inv;
            perp.y *= inv;
            perp.z *= inv;
        }
        stepX = dir.x * 0.1f;
        stepY = dir.y * 0.1f;
        stepZ = dir.z * 0.1f;
        if (length < state->fadeStart) {
            fade = 0.0f;
        } else if (length < state->fadeEnd) {
            fade = (length - state->fadeStart) * state->fadeScale * state->fadeMax;
        } else {
            fade = state->fadeMax;
        }
        i = 0;
        cur = start;
        angle = 0.0f;
        t = 0.0f;
        count = 0.0f;
        do {
            wave = sinf(angle);
            w = 1.0f - wave * fade;
            vtx[0].ob[0] = perp.x * w + cur.x;
            vtx[0].ob[1] = perp.y * w + cur.y;
            vtx[0].ob[2] = perp.z * w + cur.z;
            vtx[0].cn[0] = 0xFF;
            vtx[0].cn[1] = 0;
            vtx[0].cn[2] = 0;
            vtx[0].cn[3] = 0xFF;
            vtx[0].tc[0] = 0;
            vtx[0].tc[1] = t;
            vtx[1].ob[0] = cur.x - perp.x * w;
            vtx[1].ob[1] = cur.y - perp.y * w;
            vtx[1].ob[2] = cur.z - perp.z * w;
            vtx[1].cn[0] = 0xFF;
            vtx[1].cn[1] = 0;
            vtx[1].cn[2] = 0;
            vtx[1].cn[3] = 0xFF;
            vtx[1].tc[0] = 0x7C0;
            vtx[1].tc[1] = t;
            vtx += 2;
            wave = sinf(angle + 0.31415927f);
            w = 1.0f - wave * fade;
            vtx[0].ob[0] = cur.x + stepX - perp.x * w;
            vtx[0].ob[1] = cur.y + stepY - perp.y * w;
            vtx[0].ob[2] = cur.z + stepZ - perp.z * w;
            vtx[0].cn[0] = 0xFF;
            vtx[0].cn[1] = 0;
            vtx[0].cn[2] = 0;
            vtx[0].cn[3] = 0xFF;
            vtx[0].tc[0] = 0x7C0;
            vtx[0].tc[1] = t + 204.8f;
            vtx[1].ob[0] = cur.x + stepX + perp.x * w;
            vtx[1].ob[1] = cur.y + stepY + perp.y * w;
            vtx[1].ob[2] = cur.z + stepZ + perp.z * w;
            vtx[1].cn[0] = 0xFF;
            vtx[1].cn[1] = 0;
            vtx[1].cn[2] = 0;
            vtx[1].cn[3] = 0xFF;
            vtx[1].tc[0] = 0;
            vtx[1].tc[1] = t + 204.8f;
            vtx += 2;
            gSPVertex(gdl++, vtx - 4, 4, 0);
            gSP1Triangle(gdl++, 0, 1, 2, 0);
            gSP1Triangle(gdl++, 0, 2, 3, 0);
            cur.x += stepX;
            cur.y += stepY;
            cur.z += stepZ;
            angle += 0.31415927f;
            t += 204.8f;
            count += 0.1f;
            i++;
        } while (i != 10);
    }
    if (failed) {
        effect->timer = -1;
    }
    return gdl;
}

void actor_pair_strand_event(TimedEffect *effect, EffectEvent *event, u8 eventType) {
    ActorPairStrand *state = (ActorPairStrand *)(effect + 1);

    if (eventType == 0x2D) {
        ActorPairStrandSwap *pair = (ActorPairStrandSwap *)event;

        if (state->first == pair->first) {
            state->first = pair->second;
            state->firstKey = pair->secondKey;
        } else if (state->first == pair->second) {
            state->first = pair->first;
            state->firstKey = pair->firstKey;
        }
        if (state->second == pair->first) {
            state->second = pair->second;
            state->secondKey = pair->secondKey;
        } else if (state->second == pair->second) {
            state->second = pair->first;
            state->secondKey = pair->firstKey;
        }
    } else if (eventType == 0) {
        s32 current = event->subject.address;

        if (current == (s32)state->first || current == (s32)state->second ||
            event->unk_04.key == state->firstKey || event->unk_04.key == state->secondKey) {
            effect_destroy(effect);
        }
    }
}

/*
 * This unit's complete .data section, 0x8008FB80-0x8008FB85 plus end-of-object padding to 0x8008FB90.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 gPairStrandStartJoint = 1;
u8 gPairStrandEndJoint = 1;
