#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/liquid_column.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

/* Three textures for liquid_column_draw. Only joint_strands_and_ground_tracks reads the remaining tables, with points and IDs of
 * seven burst pieces (actor_death_model_25_burst), two beam starts, the beam end and two joints
 * (joint_strand_draw), and the points of actor_create_joint_2_spray and ground_track_transform_point.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const s32 gLiquidColumnTextureSources[3] = { 25, 26, 192 };
const f32 gModel25DeathPieceOffsets[7][3] = {
    { 12.219999f, 63.100998f, -34.88f },
    { 59.459f, 27.048f, 23.373001f },
    { -30.837f, 62.339996f, 27.969f },
    { 36.037003f, -40.093f, -43.316998f },
    { -41.902f, -24.303999f, -39.914f },
    { -51.708f, -18.105f, 40.625f },
    { 14.183f, -58.028f, 35.02f },
};
const Model25DeathPieces gModel25DeathPieceModels = { { 111, 112, 113, 114, 115, 116, 117 } };
const Vec3f gJointStrandStarts[2] = { { -109.0f, -87.0f, 31.0f }, { 109.0f, -87.0f, 31.0f } };
const Vec3f gJointStrandEnd = { -1.0f, -27.0f, 1.0f };
const u8 gJointStrandEndJoints[2] = { 23, 34 };
const Vec3f gJointSprayOrigin = { 0.0f, -26.0f, -20.0f };
const Vec3f gJointSprayTarget = { 0.0f, 29.0f, 131.0f };
const Vec3f gGroundTrackRootOffsets[2] = { { 100.0f, 8.0f, -20.0f }, { -100.0f, 8.0f, -20.0f } };

void *memcpy(void *, const void *, u32);

typedef struct LiquidColumnZoneInit {
    void *zone;
    s32 id;
    s32 trail;
    s8 textureIndex;
    u8 unk_D[3];
} LiquidColumnZoneInit;

s32 zone_create_liquid_column(void *zone, u8 eventKey, s32 group) {
    s32 result;
    LiquidColumnZoneInit packet;

    packet.zone = zone;
    packet.id = ((Zone *)zone)->unk_18.w;
    packet.trail = 0;
    packet.textureIndex = (s8) ((Zone *)zone)->unk_1C.w;
    result = (s32)timer_callback_object_create(0x12C, -1, -1, -1, 0, 0x1E, 0x10, (s32) eventKey, group);
    if (result != 0) {
        memcpy((void *)(result + 0x28), &packet, 0x10);
    }
    return result;
}
void liquid_column_send_start(s32 id) {
    s32 columnId;

    if ((id >= 0) && (id < 4)) {
        columnId = id;
        timed_effect_send_event(&columnId, 0x17);
    }
}
void liquid_column_send_stop(s32 id) {
    s32 columnId;

    if ((id >= 0) && (id < 4)) {
        columnId = id;
        timed_effect_send_event(&columnId, 0x18);
    }
}
typedef struct LiquidColumnZoneState {
    void *zone;
    s32 id;
    void *trail;
    u8 textureIndex;
} LiquidColumnZoneState;

typedef struct LiquidColumnTimer {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1B];
    LiquidColumnZoneState state;
} LiquidColumnTimer;

typedef struct LiquidColumnZone {
    s16 x;
    s16 y;
    s16 z;
    s16 halfWidth;
    s16 height;
} LiquidColumnZone;
s32 liquid_column_create(LiquidColumnZone *, u8, s32, u8, s32);
typedef struct LiquidColumnStopView LiquidColumnStopView;
void liquid_column_stop(LiquidColumnStopView *);

void zone_liquid_column_event(LiquidColumnTimer *timer, s32 *columnId, u8 code) {
    s32 event = code;
    LiquidColumnZoneState *state = &timer->state;
    if (event == 0x17) {
        s32 id = state->id;

        if ((id == *columnId) && (state->trail == 0)) {
            state->trail = (void *)liquid_column_create(state->zone, state->textureIndex, id, timer->eventKey,
                            timer->group);
            ((Zone *)state->zone)->disabled = 0;
        }
    } else if (event == 0x18) {
        if (state->id == *columnId) {
            void *trail = state->trail;

            if (trail != 0) {
                liquid_column_stop(trail);
            }
        }
    } else if ((event == 0x23) && (state->id == *columnId)) {
        state->trail = 0;
        ((Zone *)state->zone)->disabled = 1;
    }
}

struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);

typedef struct LiquidColumnInit {
    f32 values[18];
    s32 id;
    u8 textureIndex;
    u8 unk_4D[3];
} LiquidColumnInit;

typedef struct LiquidColumnPayloadView {
    u8 unk_0[0x98];
    LiquidColumnInit *data;
} LiquidColumnPayloadView;

s32 liquid_column_create(LiquidColumnZone *zone, u8 textureIndex, s32 id, u8 eventKey, s32 group) {
    LiquidColumnPayloadView *result;
    TrailEffectParams spawn;
    LiquidColumnInit data;
    f32 radius;

    radius = zone->halfWidth;
    spawn.capacity = 0x23;
    spawn.position.x = zone->x;
    spawn.position.y = zone->y + zone->height;
    spawn.position.z = zone->z;
    spawn.timer = 0x12C;
    spawn.flags = 0x34;
    spawn.callbackSet = 0xB;
    data.values[17] = zone->y;
    data.values[0] = radius * 0.125f;
    data.values[4] = 0.030000001f;
    data.values[2] = 0.0f;
    data.values[3] = 0.0f;
    data.values[1] = radius * 0.125f;
    data.values[5] = 0.040000003f;
    data.values[6] = spawn.position.x;
    data.values[7] = spawn.position.z;
    data.values[9] = radius * 0.875f;
    data.values[13] = data.values[9];
    data.values[10] = radius * 0.0625f;
    data.values[11] = 0.0f;
    data.values[12] = 0.055000003f;
    data.values[16] = 0.0f;
    data.id = id;
    data.values[14] = -16384.0f;
    data.values[15] = -16384.0f;
    data.values[8] = 0.0f;
    data.textureIndex = textureIndex;
    spawn.groundMaterial = 0;
    spawn.updateCallback3 = 7;
    result = trail_effect_create(&spawn, sizeof(data), 0x1C, 9, 9, 9, 0, 0, NULL, eventKey, group);
    if (result != NULL) {
        memcpy(result->data, &data, sizeof(data));
    }
    return (s32)result;
}

typedef struct LiquidColumnPoint {
    Vec3f position;
    f32 velocityY;
    f32 halfWidth;
    s16 alpha;
    u8 unk_16[2];
    f32 textureT;
} LiquidColumnPoint;

s32 liquid_column_update_points(TrailEffect *trail) {
    LiquidColumnInit *state;
    LiquidColumnPoint *particles;
    LiquidColumnPoint *particle;
    s32 cursor;
    f32 velocityY;
    f32 gravity;
    f32 halfGravity;
    f32 step;
    f32 travel;
    f32 squared;

    state = trail->data;
    particles = trail->points;
    if ((trail->count < 2) && (trail->flags & 8)) {
        return 0;
    }
    cursor = trail->head;
    if (cursor != trail->tail) {
        gravity = -0.25500003f;
        halfGravity = -0.12750001f;
        do {
            cursor--;
            if (cursor < 0) {
                cursor = trail->capacity - 1;
            }
            particle = &particles[cursor];
            velocityY = particle->velocityY;
            step = gFrameTimeStep;
            travel = velocityY * step;
            squared = step * step;
            particle->position.y = particle->position.y + (travel + halfGravity * squared);
            particle->velocityY = (f32)velocityY + gravity * gFrameTimeStep;
            if (particle->position.y < state->values[17]) {
                if (cursor != trail->tail) {
                    do {
                        trail->tail += 1;
                        if (trail->tail == trail->capacity) {
                            trail->tail = 0;
                        }
                        trail->count -= 1;
                    } while (cursor != trail->tail);
                }
                particles[trail->tail].position.y = state->values[17];
            }
        } while (cursor != trail->tail);
    }
    trail->lightPosition = trail->position;
    return 1;
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 random_fraction();                                /* extern */
f32 math_wrap_two_pi(f32);                             /* extern */

typedef struct LiquidColumnPosition {
    f32 x, z;
} LiquidColumnPosition;

typedef struct LiquidColumnState {
    f32 radiusX, radiusZ;
    f32 angleX, angleZ;
    f32 spinX, spinZ;
    LiquidColumnPosition position;
    f32 timeRemainder;
    f32 widthBase;
    f32 widthAmplitude;
    f32 widthAngle;
    f32 widthSpin;
    f32 halfWidth;
    f32 textureT;
    f32 targetT;
    f32 emissionRemainder;
    f32 floorY;
    s32 id;
    u8 textureIndex;
} LiquidColumnState;

typedef struct LiquidColumnTrail {
    EffectLink link;
    u8 unk_0C[4];
    Vec3f position;
    u8 unk_1C[2];
    u16 flags;
    s32 callbackSet;
    u8 updateCallback3;
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x55];
    void *buffers[4];
    LiquidColumnPoint *particles;
    LiquidColumnState *state;
} LiquidColumnTrail;

s32 liquid_column_emit(LiquidColumnTrail *trail) {
    LiquidColumnState *state;
    LiquidColumnPoint *particles;
    f32 inv;
    f32 elapsed;
    f32 timeStep;
    f32 dz;
    f32 dx;
    LiquidColumnPosition position;
    f32 halfWidth;
    f32 textureT;
    f32 widthDelta;
    f32 stepX;
    f32 stepZ;
    f32 textureDelta;
    LiquidColumnPoint *particle;
    s32 tail;
    f32 step;

    state = trail->state;
    particles = trail->particles;
    state->angleX += state->spinX * gFrameTimeStep;
    state->angleZ += state->spinZ * gFrameTimeStep;
    state->angleX = math_wrap_two_pi(state->angleX);
    state->angleZ = math_wrap_two_pi(state->angleZ);
    state->widthAngle += state->widthSpin * gFrameTimeStep;
    state->widthAngle = math_wrap_two_pi(state->widthAngle);
    state->emissionRemainder += 0.273013f * gFrameTimeStep;
    state->targetT += (10220.0f + random_fraction() * 9434.0f) * 0.01f * gFrameTimeStep;
    while (state->targetT >= 16384.0f) {
        state->targetT -= 16384.0f;
    }
    if (state->emissionRemainder > 1.0f) {
        inv = 1.0f / state->emissionRemainder;
        elapsed = state->timeRemainder + gFrameTimeStep;
        timeStep = -(elapsed * inv);
        position = state->position;
        dx = sinf(state->angleX) * state->radiusX + trail->position.x - state->position.x;
        dz = sinf(state->angleZ) * state->radiusZ + trail->position.z - state->position.z;
        widthDelta = sinf(state->widthAngle) * state->widthAmplitude + state->widthBase - state->halfWidth;
        textureDelta = state->targetT - state->textureT;
        halfWidth = state->halfWidth;
        textureT = state->targetT;
        stepX = dx * inv;
        stepZ = dz * inv;
        while (state->emissionRemainder > 1.0f) {
            particle = &particles[trail->head];
            particle->position.x = position.x;
            particle->position.y = trail->position.y;
            particle->position.z = position.z;
            particle->velocityY = -3.772f;
            particle->halfWidth = halfWidth;
            particle->alpha = 0xFF;
            particle->textureT = textureT;
            step = gFrameTimeStep;
            particle->position.y += -3.772f * step + -0.12750001f * (step * step);
            particle->velocityY += -0.25500003f * gFrameTimeStep;
            trail->head++;
            if (trail->head == trail->capacity) {
                trail->head = 0;
            }
            tail = trail->tail;
            trail->count++;
            if (tail == trail->head) {
                trail->tail = tail + 1;
                if (trail->tail == trail->capacity) {
                    trail->tail = 0;
                }
                trail->count--;
            }
            halfWidth += widthDelta * inv;
            textureT += textureDelta * inv;
            position.x += stepX;
            position.z += stepZ;
            elapsed += timeStep;
            state->emissionRemainder -= 1.0f;
        }
        state->position = position;
        state->halfWidth = halfWidth;
        state->textureT = textureT;
        state->timeRemainder = elapsed;
    }
    return 1;
}

f32 fabsf(f32);
#pragma intrinsic (fabsf)

s32 liquid_column_fade(TrailEffect *trail) {
    LiquidColumnPoint *base;
    s32 prev;
    s32 i;
    LiquidColumnPoint *first;
    LiquidColumnPoint *entry;
    f32 span;
    f32 inv;
    f32 diff;
    f32 scale;
    f32 ratio;

    base = trail->points;
    if (trail->count <= 0) {
        return 1;
    }
    prev = trail->head - 1;
    if (prev < 0) {
        prev = trail->capacity - 1;
    }
    first = &base[trail->tail];
    span = fabsf((prev + base)->position.y - first->position.y);
    if (span == 0.0f) {
        return 1;
    }
    inv = 1.0f / span;
    scale = inv * 10.0f;
    i = trail->tail;
    do {
        entry = &base[i];
        diff = entry->position.y - first->position.y;
        entry->alpha = 0xFF;
        if (diff < span * 0.19700001f) {
            ratio = inv * 5.076142f;
            entry->alpha = (u32)(diff * ratio * 255.0f) & 0xFF;
        } else if (span - span * 0.1f < diff) {
            entry->alpha = (u32)((span - diff) * scale * 255.0f) & 0xFF;
        }
        i++;
        if (i >= trail->capacity) {
            i = 0;
        }
    } while (i != trail->head);
    return 1;
}
void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

/*
 * Draws the trail as a ribbon of quads, two vertices per particle.
 * RULE-EXCEPTION: interchangeable forms, the merged assignments in the three wrap
 * tests before the loop and the explicit `!= 0` select ugen's node numbering, which
 * keeps vtx in $t2 for the loop's second vertex (ROM 0x151CE2B8-0x151CE320). Splitting
 * any one of those tests, or dropping only the `!= 0`, reloads vtx before the stores
 * there; merging just two of the tests without the `!= 0` also matches. The numbering
 * also depends on liquid_column_emit, so check this function again after editing that one.
 */
Gfx *liquid_column_draw(LiquidColumnTrail *trail, Gfx *gdl, s16 view) {
    Vtx_t *vtx;
    LiquidColumnPoint *points;
    LiquidColumnState *state;
    u8 changed;
    s32 index;
    s32 previous;
    Vec3f next;
    Vec3f first;
    f32 offsetZ;
    f32 offsetX;

    if (trail->count >= 2) {
        double_buffer_get(trail->buffers, view, (trail->capacity * 2 + 10) * sizeof(Vtx_t), (void **)&vtx, NULL);
        if (vtx != NULL) {
            state = trail->state;
            points = trail->particles;
            changed = 1;
            gdl = (Gfx *)render_load_texture((s32)gdl,
                   (s32)&gTextureSources[gLiquidColumnTextureSources[state->textureIndex]], 0, 0, 0, 0,
                   gLiquidColumnTextureSources[state->textureIndex], 0, 0, &changed, 3);
            gdl = render_set_combine_mode(gdl, 0x4E, &changed);
            gdl = render_set_geometry_mode(gdl, 0x200005, 0x1F0600);
            gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[3][0] | gRenderModes[3][1], &changed);
            if ((trail->flags & 2) != 0) {
                if ((index = trail->head - 1) < 0) {
                    index = trail->capacity - 1;
                }
                first = trail->position;
                previous = index;
            } else {
                if ((previous = trail->head - 1) < 0) {
                    previous = trail->capacity - 1;
                }
                if ((index = previous - 1) < 0) {
                    index = trail->capacity - 1;
                }
                first = points[previous].position;
            }
            next = points[index].position;
            offsetZ = gViewYawSin[view] * points[previous].halfWidth;
            offsetX = gViewYawCos[view] * points[previous].halfWidth;
            vtx->ob[0] = first.x + offsetX;
            vtx->ob[1] = first.y;
            vtx->ob[2] = first.z - offsetZ;
            vtx->tc[0] = 0;
            vtx->tc[1] = points[previous].textureT;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = points[previous].alpha;
            vtx->flag = 0;
            vtx++;
            vtx->ob[0] = first.x - offsetX;
            vtx->ob[1] = first.y;
            vtx->ob[2] = first.z + offsetZ;
            vtx->tc[0] = 0x7FF;
            vtx->tc[1] = points[previous].textureT;
            vtx->cn[0] = 0xFF;
            vtx->cn[1] = 0xFF;
            vtx->cn[2] = 0xFF;
            vtx->cn[3] = points[previous].alpha;
            vtx->flag = 0;
            vtx++;
            do {
                offsetZ = gViewYawSin[view] * points[index].halfWidth;
                offsetX = gViewYawCos[view] * points[index].halfWidth;
                vtx->ob[0] = next.x + offsetX;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z - offsetZ;
                vtx->tc[0] = 0;
                vtx->tc[1] = points[index].textureT;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                vtx->ob[0] = next.x - offsetX;
                vtx->ob[1] = next.y;
                vtx->ob[2] = next.z + offsetZ;
                vtx->tc[0] = 0x7FF;
                vtx->tc[1] = points[index].textureT;
                vtx->cn[0] = 0xFF;
                vtx->cn[1] = 0xFF;
                vtx->cn[2] = 0xFF;
                vtx->cn[3] = points[index].alpha;
                vtx->flag = 0;
                vtx++;
                gSPVertex(gdl++, vtx - 4, 4, 0);
                gSP1Triangle(gdl++, 0, 1, 2, 0);
                gSP1Triangle(gdl++, 1, 3, 2, 0);
                if (points[previous].textureT < points[index].textureT) {
                    memcpy(vtx, vtx - 2, 2 * sizeof(Vtx_t));
                    vtx[-2].tc[1] -= 0x4000;
                    vtx++;
                    vtx[-2].tc[1] -= 0x4000;
                    vtx++;
                }
                previous = index;
                if (--index < 0) {
                    index = trail->capacity - 1;
                }
                /* The ROM makes this copy (0x151CE404-0x151CE420), though nothing reads it. */
                first = points[previous].position;
                next = points[index].position;
            } while (previous != trail->tail);
        }
    }
    return gdl;
}
struct LiquidColumnStopView {
    u8 unk_00[0x1E];
    u16 flags;
    u8 unk_20[0x10];
    s8 updateCallback2;
};

void liquid_column_stop(LiquidColumnStopView *trail) {
    trail->updateCallback2 = 0;
    trail->flags &= 0xFFFD;
    trail->flags |= 8;
}
void liquid_column_free_later(TrailEffect *trail) {
    s32 columnId;
    LiquidColumnInit *state;

    state = trail->data;
    columnId = state->id;
    timed_effect_send_event(&columnId, 0x23);
    trail_effect_free_later(trail);
}
void liquid_column_free(TrailEffect *trail) {
    s32 columnId;
    LiquidColumnInit *state;

    state = trail->data;
    columnId = state->id;
    timed_effect_send_event(&columnId, 0x23);
    trail_effect_free(trail);
}
void *liquid_column_find(s32);
void actor_get_hit_cylinder(void *, void *, f32 *, f32 *);
s32 actor_take_hit(void *, s32, u16, s32);

typedef struct {
    f32 position[3];
    u8 unk_C[0x10];
} LiquidColumnHeightPoint;

void liquid_column_check_actor(Actor *actor, Zone *zone) {
    f32 position[3];
    f32 radius;
    f32 height;
    LiquidColumnTrail *trail;

    trail = liquid_column_find(zone->unk_18.w);
    if (trail != 0) {
        actor_get_hit_cylinder(actor, position, &radius, &height);
        if (trail->flags & 8) {
            f32 bottom;
            f32 level;

            bottom = position[1] - height;
            if (trail->count > 0) {
                s32 index;
                LiquidColumnHeightPoint *points;

                index = trail->head - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                points = (LiquidColumnHeightPoint *)trail->particles;
                level = points[index].position[1];
            } else {
                return;
            }
            if (bottom <= level) {
                actor_take_hit(actor, 0x60019, 0, -1);
            }
        } else {
            f32 top;
            f32 level;

            top = position[1] + height;
            if (trail->count > 0) {
                LiquidColumnHeightPoint *points;

                points = (LiquidColumnHeightPoint *)trail->particles;
                level = points[trail->tail].position[1];
            } else {
                return;
            }
            if (level <= top) {
                actor_take_hit(actor, 0x60019, 0, -1);
            }
        }
    }
}

void *liquid_column_find(s32 id) {
    u8 typeIndex;
    s32 group;
    EffectLink *node;

    for (typeIndex = 0; typeIndex < 2; typeIndex++) {
        for (group = 0; group < 2; group++) {
            for (node = gEffectLists[group][gTrailEffectTypes[typeIndex]]; node != 0; node = node->next) {
                if (((LiquidColumnTrail *)node)->callbackSet == 0xB) {
                    LiquidColumnState *state = ((LiquidColumnTrail *)node)->state;

                    if (id == state->id) {
                        return node;
                    }
                }
            }
        }
    }
    return 0;
}
