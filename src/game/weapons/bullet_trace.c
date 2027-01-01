#include "types.h"
#include "game_vec.h"
#include "globals.h"
#include "game_collision.h"

/*
 * Reviewed source unit: src/game/weapons/bullet_trace.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

typedef struct BulletEventState {
    u8 unk_00[0x90];
    EffectOwner owner;
} BulletEventState;

void bullet_owner_event(BeamEffect *bullet, EffectEvent *event, u8 eventType) {
    s32 subject;
    BulletEventState *payload;

    payload = (BulletEventState *)(bullet + 1);
    if (eventType == 0x2D) {
        subject = event->subject.address;
        if (subject == (s32)payload->owner.actor) {
            payload->owner.actor = (Actor *) (s32) event->unk_04.address;
            payload->owner.actorKey = event->unk_09;
            return;
        }
        if ((s32)payload->owner.actor == event->unk_04.address) {
            payload->owner.actor = (Actor *) subject;
            payload->owner.actorKey = event->unk_08;
        }
    }
}
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
void bullet_post_hit_cue(Actor *, Vec3f *, Vec3f *, s32, f32);

s32 bullet_trace_path(ShotPath *sourcePath, ShotPath *path, Vec3f *origin, Vec3f *direction, f32 *lifetime,
                      f32 inverseSpeed,
                  u8 traceWorld, Vec3f *targetOrigin, Vec3f *targetDirection, u8 *flags, u8 clearOnMiss,
                      f32 fallbackLife, void *owner, s8 filterIndex,
                  u8 testActors, u8 testJoints, s32 excludedActors, u8 checkWorld) {
    ShotPath hit;

    if (sourcePath != NULL) {
        *path = *sourcePath;
        if (origin->x != path->start.x || origin->y != path->start.y || origin->z != path->start.z) {
            path->end.x = path->hit.x - origin->x;
            path->end.y = path->hit.y - origin->y;
            path->end.z = path->hit.z - origin->z;
            path->start = *origin;
            if (vector_normalize(&path->end.x, &path->end.x, &path->dist, NULL) == 0) {
                return 0;
            }
        }
        if (checkWorld != 0 && (path->type == 2 || path->type == 3)) {
            shot_cast_ray(owner, path->start.x, path->start.y, path->start.z, path->end.x, path->end.y,
                          path->end.z, &hit, 0.0f, 0, 1, 1, -1, 0, excludedActors);
            if (hit.type != 0) {
                *path = hit;
            }
        }
        *lifetime = path->dist * inverseSpeed;
    } else if (traceWorld != 0) {
        u8 found;
        s32 index;

        index = -1;
        if (targetOrigin != NULL && targetDirection != NULL) {
            path->start = *targetOrigin;
            path->end = *targetDirection;
        } else {
            path->start = *origin;
            path->end = *direction;
        }
        shot_cast_ray(owner, path->start.x, path->start.y, path->start.z, path->end.x, path->end.y,
                      path->end.z, path, 0.0f, 0, testActors ? 0 : 1, (testJoints != 0 &&
                          testActors != 0) ? 0 : 1, filterIndex,
                      0, excludedActors);
        if (path->placedObject == NULL) {
            index = -1;
        } else {
            index = path->placedObject - gPlacedObjects;
        }
        if (path->type == 0) {
            found = 0;
        } else if (path->type == 1) {
            found = 1;
        } else if (targetOrigin != NULL && targetDirection != NULL) {
            f32 dist;
            ShotPath saved;

            saved = *path;
            path->start = *origin;
            path->end.x = path->hit.x - origin->x;
            path->end.y = path->hit.y - origin->y;
            path->end.z = path->hit.z - origin->z;
            if (vector_normalize(&path->end.x, &path->end.x, &path->dist, NULL) == 0) {
                return 0;
            }
            dist = path->dist;
            found = collision_cast_ray(path->hit.x, path->hit.y, path->hit.z, path->end.x, path->end.y, path->end.z,
                                  NULL, path->surface, &path->hit.x, &path->hit.y, &path->hit.z, &path->dist,
                                  &index, &path->surfaceFlags, 0.0f);
            if (found) {
                path->dist += dist;
                path->start = *origin;
            }
        } else {
            found = collision_cast_ray(origin->x, origin->y, origin->z, path->end.x, path->end.y, path->end.z, NULL,
                                  path->surface, &path->hit.x, &path->hit.y, &path->hit.z, &path->dist, &index,
                                  &path->surfaceFlags, 0.0f);
        }
        if (found) {
            *lifetime = path->dist * inverseSpeed;
            if (origin->x != path->start.x || origin->y != path->start.y || origin->z != path->start.z) {
                path->end.x = path->hit.x - origin->x;
                path->end.y = path->hit.y - origin->y;
                path->end.z = path->hit.z - origin->z;
                path->start = *origin;
                if (vector_normalize(&path->end.x, &path->end.x, &path->dist, NULL) == 0) {
                    return 0;
                }
            }
            bullet_post_hit_cue(owner, &path->hit, &path->end, path->surfaceFlags, path->dist);
            if (index == -1) {
                path->placedObject = NULL;
            } else {
                path->placedObject = &gPlacedObjects[index];
            }
        } else {
            *flags &= ~clearOnMiss;
            *lifetime = fallbackLife;
            if (direction == NULL && targetDirection == NULL) {
                return 0;
            }
        }
    } else {
        *flags &= ~clearOnMiss;
        *lifetime = fallbackLife;
        path->start = *origin;
        if (direction != NULL) {
            path->end = *direction;
        } else if (targetDirection != NULL) {
            path->end = *targetDirection;
        } else {
            return 0;
        }
    }
    return 1;
}
