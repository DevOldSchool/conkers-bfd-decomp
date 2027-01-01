#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/ground_fire_sweep.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_slot_motion_attachment_groups.md
 */

SweepEffect *ground_fire_sweep_create(s32 startX, s32 startY, s32 startZ, s32 targetX,
                   s32 targetY, s32 targetZ, s32 hitFlags, f32 speed, s32 targetActor,
                   f32 sourceX, f32 sourceY, f32 sourceZ, s32 targetPosition, s16 timer) {
    SweepEffect *object;
    f32 y;
    s32 i;

    object = effect_create(0x27, 0, 0x80, 1, 0xFF, 1);
    if (object == NULL) {
        return NULL;
    }
    object->shotRemainder = 0.0f;
    object->flashRemainder = 0.0f;
    object->ground.height = -10000.0f;
    object->ground.surfaceFlags = 0;
    object->ground.flags = 0;
    object->ground.active = 0;
    object->ground.placedObject = NULL;
    object->timer = timer;
    object->targetPosition = (Vec3f *)targetPosition;
    object->position.x = startX;
    object->position.y = y = startY;
    object->position.z = startZ;
    object->target.x = targetX;
    object->target.y = targetY;
    object->target.z = targetZ;
    object->source.x = sourceX;
    object->source.y = sourceY;
    object->source.z = sourceZ;
    object->speed = speed;
    object->startY = y;
    object->targetActor = (Actor *)targetActor;
    object->hitFlags = hitFlags;
    object->overrunTimer = 0;
    object->soundHandle = 0;
    for (i = 0; i < 8; i++) {
        if (gGroundFireSweeps[i] == NULL) {
            gGroundFireSweeps[i] = object;
            object->index = i;
            return object;
        }
    }
    object->index = 0;
    return object;
}
/* Call context: math_approximate_length: unique active project prototype */
s32 math_approximate_length(s32, s32, s32);
SweepEffect *ground_fire_sweep_create(s32, s32, s32, s32, s32, s32, s32, f32, s32, f32, f32, f32, s32, s16); /* extern */

s32 ground_fire_sweep_between_points(s32 startX, s32 startY, s32 startZ, s32 targetX, s32 targetY, s32 targetZ,
                                     s32 hitFlags, s32 duration) {
    SweepEffect *sweep;

    sweep = ground_fire_sweep_create(startX, startY, startZ, targetX, targetY, targetZ, hitFlags,
                                     (f32) math_approximate_length(startX - targetX, startY - targetY,
                                     startZ - targetZ) / (f32) duration, 0, 0.0f, 0.0f, 0.0f, 0, -0x63);
    if (sweep != 0) {
        return sweep->index + 1;
    }
    return 0;
}
/* Call context: ground_fire_sweep_create: unique active project prototype */
SweepEffect *ground_fire_sweep_create(s32, s32, s32, s32, s32, s32, s32, f32, s32, f32, f32, f32, s32, s16);

s32 ground_fire_sweep_toward_actor(s32 startX, s32 startY, s32 startZ, s32 targetActor, s32 hitFlags, f32 speed) {
    SweepEffect *sweep;

    sweep = ground_fire_sweep_create(startX, startY, startZ, 0, 0, 0, hitFlags, speed, targetActor, 0.0f, 0.0f,
                                     0.0f, 0, -0x63);
    if (sweep != 0) {
        return sweep->index + 1;
    }
    return 0;
}
/* Call context: ground_fire_sweep_create: unique active project prototype */

void ground_fire_sweep_follow_position(Vec3f *source, Vec3i *start, s32 targetPosition, s16 timer) {
    s32 startX;
    s32 startY;
    s32 startZ;

    startX = start->x;
    startY = start->y;
    startZ = start->z;
    ground_fire_sweep_create(startX, startY, startZ, startX, startY, startZ, 0x1A, 10.0f, 0, source->x, source->y,
                             source->z, targetPosition, (s32) timer);
}
void music_post_cue(s32, s32);

s32 ground_fire_sweep_sound_callback(s32 arg0, s32 arg1, void **cueValue, s32 arg3) {
    if (*cueValue == NULL) {
        return 1;
    }
    music_post_cue(2, (s32)*cueValue);
    return 0;
}
s32 ground_fire_sweep_sound_callback(s32, s32, void **, s32);

s32 ground_fire_sweep_toward_actor_with_sound(s32 sourceX, s32 sourceY, s32 sourceZ, s32 startX, s32 startY,
    s32 startZ, s32 targetActor, s32 hitFlags, f32 speed) {
    SweepEffect *sweep;

    sweep = ground_fire_sweep_create(startX, startY, startZ, 0, 0, 0, hitFlags, speed, targetActor,
                            (f32) sourceX, (f32) sourceY, (f32) sourceZ, 0, -0x63);
    if (sweep != 0) {
        sweep->soundHandle = sound_start_dynamic(
            0x2D0, (s16) sourceX, (s16) sourceY, (s16) sourceZ,
            0x5DC0, 0x1770, 0x3E8, (void *)ground_fire_sweep_sound_callback, 0, 0, 0, 0);
        return sweep->index + 1;
    }
    return 0;
}

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void sound_stop(u16);

void ground_fire_sweep_destroy(SweepEffect *sweep) {
    SweepEffect **slot;
    u16 handle;
    u8 index;

    index = sweep->index;
    if ((s32) index >= 0) {
        slot = &gGroundFireSweeps[index];
        if (sweep == *slot) {
            *slot = 0;
        }
    }
    handle = sweep->soundHandle;
    if (handle != 0) {
        sound_stop(handle);
        sweep->soundHandle = 0;
        sound_play(0x2D7, 0x5DC0, 0, 0, 0,
                      (s32) sweep->source.x,
                      (s32) sweep->source.y,
                      (s32) sweep->source.z,
                      0x3E8, 0x1770);
    }
    effect_destroy(sweep);
}

void ground_fire_sweep_stop(s32 handle) {
    EffectLink *(*block)[104];
    EffectLink *(*end)[104];

    handle -= 1;
    for (block = gEffectLists, end = gEffectLists + 2; block != end; block++) {
        SweepEffect *node = (SweepEffect *)(*block)[39];

        gEffectWalkDepth += 1;
        while (node != 0) {
            gEffectWalkNext[gEffectWalkDepth] = node->link.next;
            if ((handle == -1) || (handle == node->index)) {
                ground_fire_sweep_destroy(node);
            }
            node = (SweepEffect *)gEffectWalkNext[gEffectWalkDepth];
        }
        gEffectWalkDepth -= 1;
    }
}

void ground_fire_sweep_get_position(s32 handle, s32 *outX, s32 *outY, s32 *outZ) {
    SweepEffect *slot;

    handle--;
    if ((handle >= 0) && (handle < 8)) {
        slot = gGroundFireSweeps[handle];
        if ((slot != 0) && (slot->link.type == 0x27)) {
            *outX = (s32) slot->position.x;
            *outY = (s32) slot->position.y;
            *outZ = (s32) slot->position.z;
        }
    }
}
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 random_fraction(void);
s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
s32 vector_normalize(Vec3f *, Vec3f *, f32 *, f32 *);
void *bullet_create(Vec3f *, Vec3f *, s32, Vec3f *, u8, void *, f32, f32, f32, f32, f32, u8, u8 *,
                    u8, u8, u8, u8, u8, u8, s8, s32, f32, u8, s8, s32, u8, s32);
void muzzle_flash_sprite_create(s32, s32, f32, Vec3f *, s32, s32, s32);


/* Copies the nine corner values of a CollisionSurfaceHit in one assignment. */
typedef struct SweepShotTriangle {
    s16 value[9];
} SweepShotTriangle;

typedef struct SweepShotPath {
    s32 zero;
    f32 length;
    Vec3f hit;
    Vec3f normal;
    Vec3f point;
    Vec3f start;
    Vec3f direction;
    SweepShotTriangle points;
    s16 zero56;
    u8 zero58;
    u8 one59;
    u8 zero5A;
    u8 unk_5B;
    s32 extra;
    s32 flags;
    s32 unused64;
    s32 unused68;
} SweepShotPath;

void ground_fire_sweep_update(void *data) {
    SweepEffect *slot = data;
    Vec3f origin;
    Vec3f next;
    Vec3f delta;
    Vec3f step;
    f32 distance;
    f32 speed;
    f32 t;
    u32 r2;
    Vec3f spawn;
    Vec3f ground;
    s32 spawned;
    Vec3f start;
    Vec3f direction;
    f32 length;

    spawned = 0;
    if (slot->timer != -0x63) {
        slot->timer -= gFrameTicks;
        if (slot->timer < 0) {
            ground_fire_sweep_destroy(slot);
        }
    }
    origin = slot->position;
    if (slot->targetActor != NULL) {
        if (slot->targetActor->interaction_state == 0) {
            ground_fire_sweep_destroy(slot);
            return;
        }
        slot->target.x = slot->targetActor->x_position;
        slot->target.y = slot->targetActor->y_position;
        slot->target.z = slot->targetActor->z_position;
    } else if (slot->targetPosition != NULL) {
        slot->target.x = slot->targetPosition->x;
        slot->target.y = slot->targetPosition->y;
        slot->target.z = slot->targetPosition->z;
    }
    delta.x = slot->target.x - slot->position.x;
    delta.y = slot->target.y - slot->position.y;
    delta.z = slot->target.z - slot->position.z;
    distance = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
    speed = slot->speed * gFrameTicks;
    if (slot->targetPosition == 0) {
        if (slot->overrunTimer == 0) {
            if (distance <= speed) {
                if (slot->targetActor != 0) {
                    slot->overrunTimer = 0x1E;
                    slot->targetActor = NULL;
                    slot->target.x += delta.x * 500.0f;
                    slot->target.y += delta.y * 500.0f;
                    slot->target.z += delta.z * 500.0f;
                } else {
                    ground_fire_sweep_destroy(slot);
                    return;
                }
            }
        } else {
            slot->overrunTimer -= gFrameTicks;
            if (slot->overrunTimer <= 0) {
                ground_fire_sweep_destroy(slot);
                return;
            }
        }
    }
    if (distance != 0.0f) {
        f32 ratio = speed / distance;

        step.x = ratio * delta.x;
        step.y = ratio * delta.y;
        step.z = ratio * delta.z;
        next.x = origin.x + step.x;
        next.y = origin.y + step.y;
        next.z = origin.z + step.z;
    } else {
        next = slot->target;
        step = delta;
    }
    slot->position = next;
    slot->shotRemainder += (526.0f + random_fraction() * 1228.0f) * 0.001f * gFrameTimeStep;
    while (slot->shotRemainder > 1.0f) {
        start = slot->source;
        {
            f32 offsetZ;
            f32 offsetX;

            t = random_fraction();
            math_polar_to_xy(random_u32() & 0xFF, random_fraction() * 129.0f, &offsetX, &offsetZ);
            spawn.x = t * step.x + origin.x + offsetX;
            spawn.y = t * step.y + origin.y + 200.0f;
            spawn.z = t * step.z + origin.z + offsetZ;
        }
        ground = spawn;
        if (collision_find_ground(&spawn, 0, spawn.y - 1000.0f, &slot->ground) != 0) {
            ground.y = slot->ground.height;
        }
        direction.x = ground.x - start.x;
        direction.y = ground.y - start.y;
        direction.z = ground.z - start.z;
        {
            f32 inverse;
            SweepShotPath path;
            f32 rnd;
            f32 u;

            if (vector_normalize(&direction, &direction, &length, &inverse) != 0) {
                rnd = random_fraction() * gFrameTimeStep;
                start.x += direction.x * (190.0f * rnd);
                start.y += direction.y * (190.0f * rnd);
                start.z += direction.z * (190.0f * rnd);
                length -= 190.0f * rnd;
            }
            path.zero = 0;
            path.length = length;
            path.hit = ground;
            path.normal = ground;
            path.point = ground;
            path.start = start;
            path.direction = direction;
            path.points = *(SweepShotTriangle *)slot->ground.points;
            path.zero56 = 0;
            path.zero58 = 0;
            path.one59 = 1;
            path.zero5A = 0;
            if (slot->ground.active == 2 || slot->ground.active == 3) {
                path.extra = (s32)slot->ground.placedObject;
            } else {
                path.extra = 0;
            }
            path.flags = slot->ground.surfaceFlags;
            u = random_fraction();
            t = random_fraction();
            r2 = random_u32();
            if (bullet_create(&start, NULL, 0, NULL, 0, &path, 190.0f, 1.0f / 190.0f, u * 50.0f + 10.0f,
                              t * 191.0f + 160.0f, 80.0f, r2 % 176 + 80, 0, 0, 0, 0, 0, 0, 1, (spawned != 0 || slot->targetPosition != 0) ? 2 : 1,
                              slot->hitFlags, 0.0f, 0xFF, -1, 0, slot->eventKey, slot->link.group) != 0) {
                spawned = 1;
            }
        }
        slot->shotRemainder -= 1.0f;
    }
    if (slot->targetPosition == 0) {
        slot->flashRemainder += (56.0f + random_fraction() * 235.0f) * 0.001f * gFrameTimeStep;
        while (slot->flashRemainder > 1.0f) {
            r2 = random_u32();
            muzzle_flash_sprite_create((s16)((r2 & 3) + 6), (u8)(random_u32() % 156 + 100),
                                       random_fraction() * 1548.0f + 1093.0f,
                          &slot->source, 0xFF, slot->eventKey, slot->link.group);
            slot->flashRemainder -= 1.0f;
        }
    }
}
