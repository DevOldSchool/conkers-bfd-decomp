#include "types.h"
#include "game_functions.h"
#ifndef F3DEX_GBI_2
#define F3DEX_GBI_2
#endif
#include <PR/mbi.h>
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/ground_track_strips.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_recovered_pointer_helper_groups_final.md
 */

typedef struct GroundTrackMotion {
    u8 *actor;
    u8 unk_04[0x14];
    Vec3f position;
    f32 deltaX;
    f32 deltaY;
    f32 deltaZ;
    f32 distance;
} GroundTrackMotion;

typedef struct GroundTrackOwner {
    u8 unk_00[0x28];
    GroundTrackMotion body;
} GroundTrackOwner;

typedef struct {
    GroundTrackOwner *owner;
    f32 textureT;
    u8 alphaBytes[4];
    f32 limit;
    f32 widthBase;
    f32 widthRange;
    f32 maxAlpha;
    f32 actorScale;
} GroundTrackStripState;

typedef struct GroundTrackNormal {
    f32 x, z;
} GroundTrackNormal;

typedef struct {
    Vec3f position;
    f32 length;
    f32 inverseLengthXZ;
    u8 alpha;
    u8 unk_15[3];
    f32 textureT;
    f32 width;
    GroundTrackNormal direction;
} GroundTrackPoint;

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 math_wrap_range(f32, f32, f32);

typedef struct GroundTrackStrip {
    u8 unk_0[0x10];
    Vec3f position;
    s16 timer;
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x65];
    GroundTrackPoint *points;
    GroundTrackStripState *state;
} GroundTrackStrip;

s32 ground_track_sample(GroundTrackStrip *trail) {
    GroundTrackStripState *state;
    GroundTrackPoint *points;
    GroundTrackOwner *owner;
    GroundTrackMotion *body;

    state = trail->state;
    points = trail->points;
    owner = state->owner;
    body = &owner->body;
    if (gFrameTicks > 0) {
        trail->position = body->position;
        trail->flags |= 4;
        {
            // RULE-EXCEPTION: block scope, the reference loads trail->head (lb $t3,46($a0) at 0x151D1624) only after the flags store; with these locals declared at the top of the if body the assembler moves it ahead of the store
            GroundTrackPoint *current = &points[trail->head];
            f32 length;

            current->position = trail->position;
            current->length = body->distance;
            length = sqrtf(body->deltaX * body->deltaX + body->deltaZ * body->deltaZ);
            if (length == 0.0f) {
                current->inverseLengthXZ = 1.0f;
            } else {
                current->inverseLengthXZ = 1.0f / length;
            }
            current->width = 100.0f;
            current->textureT = state->textureT;
            current->alpha = 255;
            state->textureT += current->length * 21.85f;
            state->textureT = math_wrap_range(state->textureT, 8192.0f, 0.0f);
            if (length) {
                current->direction.x = -body->deltaZ * current->inverseLengthXZ;
                current->direction.z = body->deltaX * current->inverseLengthXZ;
            } else {
                current->direction.x = 0.0f;
                current->direction.z = 0.0f;
            }
            trail->head++;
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
            if (trail->count >= 3) {
                GroundTrackPoint *middle;
                GroundTrackPoint *older;
                s16 index, previous;
                f32 nextX;
                f32 nextZ;
                GroundTrackNormal previousDirection;
                f32 currentInverse;
                f32 previousInverse;
                GroundTrackNormal normal;
                f32 magnitude;

                index = trail->head - 1;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                previous = index - 1;
                if (previous < 0) {
                    previous = trail->capacity - 1;
                }
                if (current->length) {
                    middle = &points[index];
                    if (middle->length) {
                        older = &points[previous];
                        // RULE-EXCEPTION: frame, the ROM never touches sp+0x40, this local's home; reading current->inverseLengthXZ directly moves the homes of normal, magnitude and body up 4 bytes
                        currentInverse = current->inverseLengthXZ;
                        previousInverse = middle->inverseLengthXZ;
                        nextX = (current->position.x - middle->position.x) * currentInverse;
                        nextZ = (current->position.z - middle->position.z) * currentInverse;
                        previousDirection.x = (older->position.x - middle->position.x) * previousInverse;
                        previousDirection.z = (older->position.z - middle->position.z) * previousInverse;
                        normal.x = -(nextZ - previousDirection.z);
                        normal.z = nextX - previousDirection.x;
                        magnitude = normal.x * normal.x + normal.z * normal.z;
                        if (magnitude > 0.0001f) {
                            f32 inverse = 1.0f / sqrtf(magnitude);

                            normal.x *= inverse;
                            normal.z *= inverse;
                            middle->direction = normal;
                        } else {
                            middle->direction.x = 0.0f;
                            middle->direction.z = 0.0f;
                        }
                    }
                }
            }
        }
    }
    return 1;
}

s32 ground_track_trim_and_fade(GroundTrackStrip *trail) {
    GroundTrackStripState *state;
    GroundTrackPoint *points;
    f32 total;
    f32 inverse;
    s32 count;

    state = trail->state;
    points = trail->points;
    if (state->owner != NULL) {
        Actor *actor = (Actor *)state->owner->body.actor;

        state->actorScale = actor->xz_scale;
    }
    count = trail->count;
    if (count >= 2) {
        f32 limit;
        s32 index;
        s32 current;
        GroundTrackPoint *point;

        total = 0.0f;
        index = trail->head - 1;
        if (index < 0) {
            index = trail->capacity - 1;
        }
        if (index != trail->tail) {
            limit = state->limit;
            do {
                current = index;
                index--;
                if (index < 0) {
                    index = trail->capacity - 1;
                }
                point = &points[current];
                total += point->length;
                if (limit < total) {
                    if (point->length != 0) {
                        GroundTrackPoint *next;
                        f32 ratio;
                        f32 nx, ny, nz;
                        f32 dx, dy, dz;

                        ratio = (total - limit) / point->length;
                        next = &points[index];
                        nx = next->position.x;
                        ny = next->position.y;
                        nz = next->position.z;
                        dx = nx - point->position.x;
                        dy = ny - point->position.y;
                        dz = nz - point->position.z;
                        next->position.x = nx - dx * ratio;
                        next->position.y = ny - dy * ratio;
                        next->position.z = nz - dz * ratio;
                        point->length *= 1.0f - ratio;
                    }
                    if (index != trail->tail) {
                        do {
                            trail->tail++;
                            if (trail->tail == trail->capacity) {
                                trail->tail = 0;
                            }
                            trail->count--;
                        } while (index != trail->tail);
                    }
                    limit = state->limit;
                    total = limit;
                }
            } while (index != trail->tail);
            count = trail->count;
        }
        if (total != 0) {
            inverse = 1.0f / total;
        } else {
            inverse = 0.0f;
        }
    }
    if (count >= 2) {
        f32 remaining;
        f32 widthFactor;
        f32 alphaFactor;
        s32 index;

        index = trail->head;
        remaining = total;
        widthFactor = state->widthRange * state->actorScale * inverse;
        alphaFactor = state->maxAlpha * inverse;
        do {
            GroundTrackPoint *point;

            index--;
            if (index < 0) {
                index = trail->capacity - 1;
            }
            point = &points[index];
            point->width = state->widthBase * state->actorScale + remaining * widthFactor;
            point->alpha = remaining * alphaFactor;
            remaining -= point->length;
        } while (index != trail->tail);
    }
    if ((trail->flags & 1) && (trail->flags & 8)) {
        state->alphaBytes[0] = trail->timer * 6;
    }
    return 1;
}
typedef struct GroundTrackVertex {
    s16 x, y, z;
    s16 flag;
    s16 s, t;
    u8 r, g, b, a;
} GroundTrackVertex;

typedef struct GroundTrackDrawState {
    u8 unk_0[8];
    u8 alpha;
} GroundTrackDrawState;

void *memcpy(void *, const void *, u32);
void double_buffer_get(void *, s16, s32, void **, u8 *);
s32 render_load_texture(s32, s32, s32, s32, s32, s32, s32, u8, s32, u8 *, s32);
Gfx *render_set_geometry_mode(Gfx *, s32, s32);
Gfx *render_set_combine_mode(Gfx *, u8, u8 *);
Gfx *render_set_other_mode(Gfx *, s32, s32, u8 *);

Gfx *ground_track_draw(u8 *trail, Gfx *gdl, s16 view) {
    GroundTrackDrawState *state;
    Vec3f next;
    Vec3f first;
    GroundTrackPoint *points;
    s32 index;
    s32 previous;
    u8 flag;
    u8 nextAlpha;
    f32 firstX;
    f32 firstZ;
    f32 nextX;
    f32 nextZ;
    f32 firstT;
    f32 nextT;
    u16 firstAlpha;
    GroundTrackVertex *vtx;

    if (((TrailEffect *)trail)->count < 2) {
        return gdl;
    }
    state = ((TrailEffect *)trail)->data;
    points = ((TrailEffect *)trail)->points;
    double_buffer_get(((TrailEffect *)trail)->buffers, view,
                      (((TrailEffect *)trail)->capacity * 2 + 10) * sizeof(GroundTrackVertex), (void **)&vtx, NULL);
    if (vtx == NULL) {
        return gdl;
    }
    flag = 1;
    gdl = (Gfx *)render_load_texture((s32)gdl, (s32)&gTextureSources[188], 0, 0, 0, 0, 0xBC, 0, 0, &flag, 3);
    gdl = render_set_geometry_mode(gdl, 0x220005, 0x1D0600);
    gdl = render_set_combine_mode(gdl, 0x4C, &flag);
    gdl = render_set_other_mode(gdl, gTextureLutMode | 0x80000 | 0x2000 | 0xC00 | 0x80 | 0x20, gRenderModes[1][0] | gRenderModes[1][1], &flag);
    previous = ((TrailEffect *)trail)->head - 1;
    if (previous < 0) {
        previous = ((TrailEffect *)trail)->capacity - 1;
    }
    index = previous - 1;
    if (index < 0) {
        index = ((TrailEffect *)trail)->capacity - 1;
    }
    first = points[previous].position;
    firstX = points[previous].width * points[previous].direction.x;
    firstZ = points[previous].width * points[previous].direction.z;
    firstAlpha = (points[previous].alpha * state->alpha) >> 8;
    firstT = points[previous].textureT;
    next = points[index].position;
    nextX = points[index].width * points[index].direction.x;
    nextZ = points[index].width * points[index].direction.z;
    nextAlpha = (points[index].alpha * state->alpha) >> 8;
    nextT = points[index].textureT;
    vtx->x = first.x + firstX;
    vtx->y = first.y;
    vtx->z = first.z + firstZ;
    vtx->a = firstAlpha;
    vtx->t = firstT;
    vtx->s = 0x7FF;
    vtx->flag = 0;
    vtx++;
    vtx->x = first.x - firstX;
    vtx->y = first.y;
    vtx->z = first.z - firstZ;
    vtx->a = firstAlpha;
    vtx->t = firstT;
    vtx->s = 0;
    vtx->flag = 0;
    vtx++;
    do {
        vtx->x = next.x + nextX;
        vtx->y = next.y;
        vtx->z = next.z + nextZ;
        vtx->a = nextAlpha;
        vtx->t = nextT;
        vtx->s = 0x7FF;
        vtx->flag = 0;
        vtx++;
        vtx->x = next.x - nextX;
        vtx->y = next.y;
        vtx->z = next.z - nextZ;
        vtx->a = nextAlpha;
        vtx->t = nextT;
        vtx->s = 0;
        vtx->flag = 0;
        vtx++;
        gSPVertex(gdl++, vtx - 4, 4, 0);
        gSP2Triangles(gdl++, 0, 1, 2, 0, 1, 3, 2, 0);
        if (firstT < nextT) {
            memcpy(vtx, vtx - 2, 0x20);
            vtx[-2].t -= 0x2000;
            vtx++;
            vtx[-2].t -= 0x2000;
            vtx++;
        }
        previous = index;
        index--;
        if (index < 0) {
            index = ((TrailEffect *)trail)->capacity - 1;
        }
        if (previous != ((TrailEffect *)trail)->tail) {
            next = points[index].position;
            nextX = points[index].width * points[index].direction.x;
            firstT = points[previous].textureT;
            nextZ = points[index].width * points[index].direction.z;
            nextT = points[index].textureT;
            nextAlpha = (points[index].alpha * state->alpha) >> 8;
        }
    } while (previous != ((TrailEffect *)trail)->tail);
    return gdl;
}
typedef struct GroundTrackReleaseOwner {
    u8 unk_0[0x30];
    s32 trail;
} GroundTrackReleaseOwner;

typedef struct GroundTrackReleaseStrip {
    u8 unk_0[0x98];
    GroundTrackReleaseOwner **data;
} GroundTrackReleaseStrip;

void ground_track_unlink(GroundTrackReleaseStrip *trail) {
    register GroundTrackReleaseOwner **link = trail->data;
    register GroundTrackReleaseOwner *owner = *link;

    if (owner) {
        owner->trail = 0;
    }
}
void ground_track_strip_free_later(GroundTrackReleaseStrip *trail) {
    ground_track_unlink(trail);
    trail_effect_free_later(trail);
}
void ground_track_strip_free(GroundTrackReleaseStrip *trail) {
    ground_track_unlink(trail);
    trail_effect_free(trail);
}
