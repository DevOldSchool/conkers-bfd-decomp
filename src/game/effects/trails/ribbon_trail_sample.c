#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/trails/ribbon_trail_sample.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_direct_helper_pairs.md
 */

s32 trail_get_actor_or_sprite_position(Vec3f *position, Actor *actor, void *sprite) {
    s32 var_v0;

    var_v0 = 1;
    if (sprite != 0) {
        *position = ((SpriteEffect *)sprite)->position;
    } else {
        position->x = actor->x_position;
        position->y = actor->y_position;
        position->z = actor->z_position;
    }
    return var_v0;
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

typedef struct { f32 x, y, z; } RibbonTrailPosition;
typedef struct { f32 x, z; } RibbonTrailVector;
typedef struct { f32 w[4]; } TrailQuad;

typedef struct {
    s32 interactionState;
    u8 unk_4[0x37];
    u8 actorKey;
} RibbonTrailActor;

typedef struct {
    RibbonTrailActor *actor;
    u8 actorKey;
    u8 unk_5[3];
    void *sprite;
    RibbonTrailVector scaled;
    RibbonTrailVector normal;
    u8 flags;
} RibbonTrailState;

typedef struct {
    RibbonTrailPosition pos;
    f32 dist;
    f32 invLen;
    f32 wave;
    RibbonTrailVector scaled;
    RibbonTrailVector normal;
} RibbonTrailPoint;

typedef struct RibbonTrailRing {
    u8 unk_0[0x10];
    RibbonTrailPosition pos;
    u8 unk_1C[2];
    u16 flags;
    u8 unk_20[5];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 tail;
    s8 head;
    u8 unk_2F[0x65];
    RibbonTrailPoint *entries;
    RibbonTrailState *info;
} RibbonTrailRing;

s32 ribbon_trail_sample(RibbonTrailRing *trail) {
    RibbonTrailState *info;
    RibbonTrailPoint *entries;
    RibbonTrailActor *actor;
    void *sprite;
    RibbonTrailPosition prev;
    RibbonTrailPosition delta;
    f32 dist;
    f32 len;
    f32 inv;
    f32 dx;
    f32 dz;
    f32 nx;
    f32 nz;

    info = trail->info;
    entries = trail->entries;
    actor = info->actor;
    sprite = info->sprite;
    if (actor != NULL) {
        if (actor->interactionState == 0 || actor->actorKey != info->actorKey) {
            return 0;
        }
    }
    if (gFrameTicks > 0) {
        prev = trail->pos;
        if (trail_get_actor_or_sprite_position((Vec3f *)&trail->pos, (Actor *)actor, sprite) != 0) {
            if (!(trail->flags & 4)) {
                prev = trail->pos;
            } else if (!(info->flags & 1)) {
                dx = trail->pos.x - prev.x;
                dz = trail->pos.z - prev.z;
                len = sqrtf(dx * dx + dz * dz);
                if (len != 0.0f) {
                    inv = 1.0f / len;
                    info->flags |= 1;
                    nz = dx * inv;
                    nx = -(dz * inv);
                    info->normal.x = nx;
                    info->scaled.x = nx * 51.0f;
                    info->normal.z = nz;
                    info->scaled.z = nz * 51.0f;
                }
            }
            trail->flags |= 4;
        } else {
            trail->flags &= ~4;
            return 1;
        }
        delta.x = trail->pos.x - prev.x;
        delta.y = trail->pos.y - prev.y;
        delta.z = trail->pos.z - prev.z;
        dist = vector_length(&delta);
        if (dist > 0.0001f) {
            RibbonTrailPoint *e;

            e = &entries[trail->head];
            e->pos = trail->pos;
            e->dist = dist;
            len = sqrtf(delta.x * delta.x + delta.z * delta.z);
            if (len == 0.0f) {
                e->invLen = 1.0f;
            } else {
                e->invLen = 1.0f / len;
            }
            e->wave = 0.0f;
            e->scaled = info->scaled;
            e->normal = info->normal;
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
            if ((info->flags & 2) && trail->count >= 3) {
                RibbonTrailPoint *e1;
                RibbonTrailPoint *e2;
                f32 headInv;
                s16 j;
                s16 k;
                f32 d1z;
                f32 d1x;
                f32 d2z;
                f32 d2x;
                f32 midInv;
                f32 scale;
                RibbonTrailVector n;
                f32 lenSq;

                j = trail->head - 1;
                if (j < 0) {
                    j = trail->capacity - 1;
                }
                j = j - 1;
                if (j < 0) {
                    j = trail->capacity - 1;
                }
                k = j - 1;
                if (k < 0) {
                    k = trail->capacity - 1;
                }
                e1 = &entries[j];
                e2 = &entries[k];
                headInv = e->invLen;
                midInv = e1->invLen;
                d1x = (e->pos.x - e1->pos.x) * headInv;
                d1z = (e->pos.z - e1->pos.z) * headInv;
                d2x = (e2->pos.x - e1->pos.x) * midInv;
                d2z = (e2->pos.z - e1->pos.z) * midInv;
                n.x = -(d1z - d2z);
                n.z = d1x - d2x;
                lenSq = n.x * n.x + n.z * n.z;
                if (lenSq > 0.0001f) {
                    f32 normInv;

                    scale = 51.0f;
                    normInv = 1.0f / sqrtf(lenSq);
                    n.x *= normInv;
                    n.z *= normInv;
                    e1->normal = n;
                    e1->scaled.x = n.x * scale;
                    e1->scaled.z = n.z * scale;
                } else {
                    e1->scaled.x = 0.0f;
                    e1->scaled.z = 0.0f;
                    e1->normal.x = 0.0f;
                    e1->normal.z = 0.0f;
                }
            }
        }
    }
    return 1;
}
