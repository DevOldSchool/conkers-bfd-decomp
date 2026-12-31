#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/collision/collision_queries_and_triggers.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

void *memory_alloc(s32, s32, s32, s32);
void memory_set_tag(void *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct TriggerPlayerBounds {
    u8 unk_0[0x114];
    s16 verticalOffset;
    s16 horizontalExtent;
    s16 depthExtent;
} TriggerPlayerBounds;

void collision_reset_actor_width_offset(void) {
    gActorCollisionWidthOffset = 0;
}
void collision_select_layer(s32);
void actor_set_collision_box(Actor *, f32, f32, f32);
s32 actor_push_out_of_triangles(f32, f32, f32, Actor *, s32);
void actor_find_ledge(f32, f32, f32, Actor *, s32);

s32 actor_collide_with_triangles(f32 startX, f32 startY, f32 startZ, Actor *actor, s32 arg4, s32 checkLedges) {
    s32 index;
    s32 total;
    s32 savedPushTest;
    u8 *active;

    gLedgeAheadY = -32768.0f;
    gLedgeBehindY = -32768.0f;
    total = 0;
    actor->touchedIndexPlusOne = 0;
    actor_set_collision_box(actor, startX, startY, startZ);
    savedPushTest = gCollisionExtraPushTest;
    for (active = &gCollisionLastLayerEnabled, index = 3; index >= 0; index--, active--) {
        if (*active == 1 && (index != 3 || !(actor->noShoveFlags & 0x200))) {
            collision_select_layer(index);
            if (gCollisionTreesReady == 0) continue;
            total += actor_push_out_of_triangles(startX, startY, startZ, actor, arg4);
        }
    }
    active = gCollisionLayerEnabled;
    index = 0;
    if (checkLedges != 0) {
        do {
            if (*active == 1) {
                collision_select_layer(index);
                if (gCollisionTreesReady != 0) {
                    actor_find_ledge(startX, startY, startZ, actor, 0);
                }
            }
            index++;
            active++;
        } while (index != 3);
    }
    collision_select_layer(0);
    gCollisionExtraPushTest = savedPushTest;
    return total;
}

void collision_transform_triangle(s32 *vertices, void *output, f32 sinAngle, f32 cosAngle, f32 originX,
                                  f32 originY, f32 originZ, s32 offset) {
    s16 *vertex;
    f32 x;
    f32 z;
    f32 y;
    s32 i;

    for (i = 0; i < 3; i++) {
        vertex = (s16 *)(vertices[i] + offset);
        x = (f32)vertex[0] - originX;
        y = (f32)vertex[1] - originY;
        z = (f32)vertex[2] - originZ;
        ((f32 (*)[3])output)[i][1] = y;
        ((f32 (*)[3])output)[i][0] = x * cosAngle + z * sinAngle;
        ((f32 (*)[3])output)[i][2] = z * cosAngle - x * sinAngle;
    }
}
void collision_triangle_noop(void) {

}
void actor_get_size(void *, s16 *, s16 *, s16 *);

void actor_set_collision_box(Actor *actor, f32 startX, f32 startY, f32 startZ) {
    s16 height;
    s16 width;
    s16 depth;
    s32 offset;
    s32 index;

    actor_get_size(actor, &height, &width, &depth);
    // RULE-EXCEPTION: uninitialised read, index is left unset for kinds 0x2C-0x2E and the reference loads it from a slot it never stores (0x150446CC lw $a3,0x20($sp)); initialising it scores 805
    if (actor->interaction_state == 0x2D || actor->interaction_state == 0x2E || actor->interaction_state == 0x2C) {
        gActorCollisionCenterY = 0.0f;
        gActorCollisionHeight = height;
    } else {
        height += fabsf(startY - actor->y_position);
        index = actor - gActors;
    }
    if (actor->drawType == 5) {
        gActorCollisionCenterY = 0.0f;
        gActorCollisionHeight = height;
    } else if (actor->in_water != 0) {
        gActorCollisionHeight = height;
        gActorCollisionCenterY = height >> 1;
    } else if (actor->id == 0x53) {
        gActorCollisionHeight = height;
        gActorCollisionCenterY = height >> 1;
    } else if (actor->id == 0x28) {
        // RULE-EXCEPTION: constant-only local, offset = 20 mirrors the 0x25 branch; the literal form swaps $f16/$f18 from 0x150447F0 (add.s $f4,$f18,$f16) and scores 60
        offset = 20;
        gActorCollisionHeight = height - offset;
        gActorCollisionCenterY = offset + gActorCollisionHeight * 0.5f;
    } else if (index >= 0 && index < gPlayerCountWithBots && actor->heightAboveGround != 0.0f) {
        gActorCollisionHeight = height;
        gActorCollisionCenterY = height >> 1;
    } else if (actor->id == 0x25) {
        offset = height / 2;
        gActorCollisionHeight = height - offset;
        gActorCollisionCenterY = offset + gActorCollisionHeight * 0.5f;
    } else {
        gActorCollisionHeight = height;
        gActorCollisionCenterY = height >> 1;
    }
}

TriggerVolume *trigger_volume_append(s32, s32, s32, s32, s32, s32, s32, s32);

TriggerVolume *trigger_volume_create_following(s32 timer, s32 delay, s32 action, s32 depth, s32 width,
                                               s32 height, s32 yaw, s16 *source, s16 *sourceSize) {
    TriggerVolume *volume;

    volume = trigger_volume_append(0x20, 1, timer, delay, action, 0, 0, 0);
    if (volume == 0) {
        return 0;
    }
    volume->depth = depth;
    volume->width = width;
    volume->height = height;
    volume->yaw = yaw;
    volume->source = source;
    volume->sourceSize = sourceSize;
    return volume;
}
TriggerVolume *trigger_volume_append(s32 size, s32 test, s32 timer, s32 delay, s32 action, s32 x, s32 y, s32 z) {
    TriggerVolume *node;
    TriggerVolume *head;
    TriggerVolume *current;
    TriggerVolume *next;

    node = memory_alloc(size, 1, 0, 0);
    if (node == 0) {
        return 0;
    }
    node->next = 0;
    node->timer = timer;
    node->test = test;
    node->action = action;
    node->delay = delay;
    node->x = x;
    node->y = y;
    node->z = z;
    head = gTriggerVolumes;
    if (head == 0) {
        gTriggerVolumes = node;
    } else {
        current = head;
        next = current->next;
        while (next != 0) {
            current = next;
            next = next->next;
        }
        current->next = node;
    }
    return node;
}
s32 trigger_volume_test_player(TriggerVolume *);
s32 trigger_volume_test_following(TriggerVolume *);
s32 trigger_volume_apply_area_attack(TriggerVolume *);
void trigger_volume_hit_player_5(void);
void trigger_volume_hit_player_4(void);
void trigger_volume_hit_player_64(void);
void trigger_volume_hit_player_1(void);

typedef s32 (*TriggerTest)(TriggerVolume *);

/*
 * This unit's .data from 0x80085E80 to 0x80085EA0: the per-node work callbacks
 * trigger_volumes_update indexes by test, then the completion callbacks it indexes by action.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
TriggerTest gTriggerVolumeTests[] = {
    trigger_volume_test_player,
    trigger_volume_test_following,
    trigger_volume_apply_area_attack,
};
void (*gTriggerVolumeActions[])(void) = {
    NULL,
    trigger_volume_hit_player_5,
    trigger_volume_hit_player_4,
    trigger_volume_hit_player_64,
    trigger_volume_hit_player_1
};

void trigger_volumes_update(void) {
    TriggerVolume *current;
    TriggerVolume *previous;
    TriggerVolume *next;
    s32 timer;
    s32 work;
    s32 delay;

    current = gTriggerVolumes;
    previous = 0;
    while (current != 0) {
        delay = current->delay;
        work = current->test;
        next = current->next;
        if (delay == 0) {
            if (gTriggerVolumeTests[work](current) != 0) {
                gTriggerVolumeActions[current->action]();
            }
        } else {
            work = delay - gFrameTicks;
            if (work < 0) {
                work = 0;
            }
            current->delay = work;
        }
        timer = current->timer;
        if (timer != -1) {
            timer -= gFrameTicks;
            if (timer <= 0) {
                if (previous == 0) {
                    gTriggerVolumes = current->next;
                } else {
                    previous->next = current->next;
                }
                memory_set_tag(current, 2);
            } else {
                current->timer = timer;
                previous = current;
            }
        } else {
            previous = current;
        }
        current = next;
    }
}
s32 trigger_volume_test_player(TriggerVolume *volume) {
    Actor *player;
    f32 sinYaw;
    f32 cosYaw;
    f32 deltaX;
    f32 adjustedY;
    f32 deltaZ;
    f32 rotatedZ;
    f32 distance;
    TriggerPlayerBounds *bounds;
    s32 verticalOffset;
    s32 horizontalExtent;
    s32 depthExtent;

    player = gActors;
    bounds = (TriggerPlayerBounds *)player->extension;
    verticalOffset = bounds->verticalOffset >> 1;
    horizontalExtent = bounds->horizontalExtent;
    depthExtent = bounds->depthExtent;
    deltaX = player->x_position - volume->x;
    adjustedY = (player->y_position - volume->y) + verticalOffset;
    deltaZ = player->z_position - volume->z;
    sinYaw = math_sin_byte(volume->yaw);
    cosYaw = math_cos_byte(volume->yaw);
    rotatedZ = (deltaZ * cosYaw) + (deltaX * sinYaw);
    deltaX = (deltaX * cosYaw) - (deltaZ * sinYaw);
    deltaZ = rotatedZ;
    distance = fabsf(adjustedY);
    if (distance < (f32)(volume->height + verticalOffset)) {
        distance = fabsf(deltaX);
        if (distance < (f32)(volume->width + horizontalExtent)) {
            distance = fabsf(deltaZ);
            if (distance < (f32)(volume->depth + depthExtent)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 trigger_volume_test_following(TriggerVolume *volume) {
    s32 extent;
    s16 *source;

    source = volume->source;
    volume->x = source[0];
    volume->y = source[1];
    volume->z = source[2];
    extent = *volume->sourceSize / 32;
    volume->depth = extent;
    volume->width = extent;
    volume->height = extent;
    return trigger_volume_test_player(volume);
}
void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);

s32 trigger_volume_apply_area_attack(TriggerVolume *volume) {
    s32 sp1C;

    sp1C = 0;
    area_attack_apply((f32)volume->x, (f32)volume->y,
                  (f32)volume->z, volume->depth,
                  0xFF, 0, 0, sp1C);
    return 0;
}
s32 actor_take_hit(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void trigger_volume_hit_player_5(void) {
    if ((gActors[0].stunned == 0) && (gActors[0].immune == 0)) {
        actor_take_hit(gActors, 5, gActors[0].facingAngle, -1);
    }
}
/* Call context: actor_take_hit: unique active project prototype */

void trigger_volume_hit_player_4(void) {
    if ((gActors[0].stunned == 0) && (gActors[0].immune == 0) && (gCutsceneState[0] != 1)) {
        actor_take_hit(gActors, 4, gActors[0].facingAngle, -1);
    }
}
void trigger_volume_hit_player_64(void) {
    if ((gActors[0].stunned == 0) && (gActors[0].immune == 0)) {
        actor_take_hit(gActors, 0x40, gActors[0].facingAngle, -1);
    }
}
void trigger_volume_hit_player_1(void) {
    if ((gActors[0].stunned == 0) && (gActors[0].immune == 0)) {
        actor_take_hit(gActors, 1, gActors[0].facingAngle, -1);
    }
}

s32 collision_find_level_surfaces(s32, s32);
void collision_select_layer(s32);
s32 collision_find_actor_surfaces(s32, s32);

s32 collision_search_level_ceiling(Vec3f *position, f32 maxY, CollisionSurfaceHit *hit) {
    s32 count;
    s32 best;
    s32 scanIndex;
    f32 height;

    if (maxY < position->y) {
        hit->flags &= ~2;
        return 0;
    }
    hit->height = 99999.9f;
    best = -1;
    collision_select_layer(0);
    count = collision_find_level_surfaces((s32)position->x, (s32)position->z);
    scanIndex = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((position->y <= height) && (height < hit->height)) {
                best = scanIndex;
                hit->height = height;
            }
            scanIndex++;
            scan++;
        } while (scanIndex < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        u32 index;
        s16 *(*tri)[3];
        u32 copyIndex;
        s32 offset;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        copyIndex = 0;
        index = (u32)candidate->base;
        offset = index * 0x10;
        for (; copyIndex != 3; copyIndex++) {
            s16 *point = (s16 *)((s32)(*tri)[copyIndex] + offset);
            hit->points[copyIndex * 3] = point[0];
            hit->points[copyIndex * 3 + 1] = point[1];
            hit->points[copyIndex * 3 + 2] = point[2];
        }
        {
            s32 diff = candidate->tri - gCollisionTriangles;
            hit->surfaceFlags = (s32)gCollisionSurfaceFlags[diff];
        }
        hit->flags |= 5;
        hit->active = 1;
        hit->placedObject = 0;
        if (hit->height <= maxY) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
s32 collision_search_level_ground(Vec3f *position, f32 minY, CollisionSurfaceHit *hit) {
    s32 count;
    s32 best;
    s32 scanIndex;
    f32 height;

    if (position->y < minY) {
        hit->flags &= ~2;
        return 0;
    }
    hit->height = -10000.0f;
    best = -1;
    collision_select_layer(0);
    gCollisionQueryX = position->x;
    gCollisionQueryY = position->y;
    gCollisionQueryZ = position->z;
    gCollisionQueryMinY = minY;
    count = collision_find_level_surfaces((s32)position->x, (s32)position->z);
    scanIndex = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= position->y) && (hit->height < height)) {
                best = scanIndex;
                hit->height = height;
            }
            scanIndex++;
            scan++;
        } while (scanIndex < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        u32 index;
        s16 *(*tri)[3];
        u32 copyIndex;
        s32 offset;
        s32 *objects;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        copyIndex = 0;
        index = (u32)candidate->base;
        offset = index * 0x10;
        for (; copyIndex != 3; copyIndex++) {
            s16 *point = (s16 *)((s32)(*tri)[copyIndex] + offset);
            hit->points[copyIndex * 3] = point[0];
            hit->points[copyIndex * 3 + 1] = point[1];
            hit->points[copyIndex * 3 + 2] = point[2];
        }
        objects = gCollisionSurfaceFlags;
        if (objects) {
            s32 diff = candidate->tri - gCollisionTriangles;
            hit->surfaceFlags = objects[diff];
        } else {
            hit->surfaceFlags = 0;
        }
        hit->flags |= 7;
        hit->active = 1;
        hit->placedObject = 0;
        if (minY <= hit->height) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
s32 collision_search_level_ceiling(Vec3f *, f32, CollisionSurfaceHit *); /* extern */
s32 collision_test_known_ceiling_triangle(Vec3f *, f32, struct CollisionSurfaceHit *);             /* extern */

s32 collision_find_level_ceiling(Vec3f *position, f32 maxY, CollisionSurfaceHit *hit) {
    /* collision_test_known_ceiling_triangle returns only 0, 1, or 2. */
    switch (collision_test_known_ceiling_triangle(position, maxY, hit)) {
    case 0:
        return collision_search_level_ceiling(position, maxY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 collision_search_actor_ceiling(Vec3f *position, f32 maxY, CollisionSurfaceHit *hit) {
    s32 count;
    s32 best;
    s32 scanIndex;
    f32 height;

    if (maxY < position->y) {
        hit->flags &= ~2;
        return 0;
    }
    hit->height = 99999.9f;
    best = -1;
    collision_select_layer(3);
    count = collision_find_actor_surfaces((s32)position->x, (s32)position->z);
    scanIndex = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((position->y <= height) && (height < hit->height)) {
                best = scanIndex;
                hit->height = height;
            }
            scanIndex++;
            scan++;
        } while (scanIndex < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        u32 copyIndex;
        u8 *base;
        s32 flags;
        s32 updated_flags;
        s32 active;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copyIndex = 0;
        for (; copyIndex != 3; copyIndex++) {
            s16 *point = (s16 *)((s32)(*tri)[copyIndex] + base);
            hit->points[copyIndex * 3] = point[0];
            hit->points[copyIndex * 3 + 1] = point[1];
            hit->points[copyIndex * 3 + 2] = point[2];
        }
        hit->surfaceFlags = 0;
        hit->flags |= 6;
        hit->active = 4;
        hit->placedObject = 0;
        if (hit->height <= maxY) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
s32 collision_search_actor_ground(Vec3f *position, f32 minY, CollisionSurfaceHit *hit) {
    s32 count;
    s32 best;
    s32 scanIndex;
    f32 height;

    if (position->y < minY) {
        hit->flags &= ~2;
        return 0;
    }
    hit->height = -10000.0f;
    best = -1;
    collision_select_layer(3);
    count = collision_find_actor_surfaces((s32)position->x, (s32)position->z);
    scanIndex = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= position->y) && (hit->height < height)) {
                best = scanIndex;
                hit->height = height;
            }
            scanIndex++;
            scan++;
        } while (scanIndex < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        u32 copyIndex;
        u8 *base;
        s32 flags;
        s32 updated_flags;
        s32 active;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copyIndex = 0;
        for (; copyIndex != 3; copyIndex++) {
            s16 *point = (s16 *)((s32)(*tri)[copyIndex] + base);
            hit->points[copyIndex * 3] = point[0];
            hit->points[copyIndex * 3 + 1] = point[1];
            hit->points[copyIndex * 3 + 2] = point[2];
        }
        hit->surfaceFlags = 0;
        hit->flags |= 6;
        hit->active = 4;
        hit->placedObject = 0;
        if (minY <= hit->height) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
s32 collision_list_objects_at_xz(s16, s16, s32, u16);
void collision_select_layer(s32);

void collision_list_objects_at_point(Vec3f *position, u16 skipIndexPlusOne, s32 *firstCount, s32 secondCountAddress) {
    collision_select_layer(2);
    *firstCount = collision_list_objects_at_xz((s16)(s32)position->x, (s16)(s32)position->z,
                                                secondCountAddress, skipIndexPlusOne);
}
s32 collision_scan_second_list_ground(Vec3f *, f32, void *, CollisionSurfaceHit *); /* extern */

s32 collision_search_second_list_ground(Vec3f *position, u16 skipIndexPlusOne, f32 minY, CollisionSurfaceHit *hit) {
    s32 firstCount;
    s32 secondCount;

    if (position->y < minY) {
        hit->flags &= ~2;
        return 0;
    }
    collision_list_objects_at_point(position, skipIndexPlusOne, &firstCount, (s32) &secondCount);
    return collision_scan_second_list_ground(position, minY, &secondCount, hit);
}
s32 collision_search_second_list_ground(Vec3f *, u16, f32, CollisionSurfaceHit *); /* extern */
s32 collision_test_known_triangle(Vec3f *, f32, struct CollisionSurfaceHit *);             /* extern */

s32 collision_find_second_list_ground(Vec3f *position, u16 skipIndexPlusOne, f32 minY, CollisionSurfaceHit *hit) {
    /* collision_test_known_triangle returns only 0, 1, or 2. */
    switch (collision_test_known_triangle(position, minY, hit)) {
    case 0:
        return collision_search_second_list_ground(position, skipIndexPlusOne, minY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 collision_find_placed_object_surfaces(s32, s32, s32, void *);
void placed_object_build_vertices(s32, void *, s32);

u8 collision_scan_first_list_ceiling(Vec3f *position, f32 maxY, s32 *objectCount, CollisionSurfaceHit *hit) {
    s32 count;
    s32 best;
    s32 scanIndex;
    f32 height;

    hit->height = 99999.9f;
    best = -1;
    placed_object_build_vertices(*objectCount, gCollisionFirstObjectList, 0);
    count = collision_find_placed_object_surfaces((s32)position->x, (s32)position->z, *objectCount,
        gCollisionFirstObjectList);
    scanIndex = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((position->y <= height) && (height < hit->height)) {
                best = scanIndex;
                hit->height = height;
            }
            scanIndex++;
            scan++;
        } while (scanIndex < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        s32 copyIndex;
        u8 *base;
        s32 *materials;
        u32 surface_index;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copyIndex = 0;
        for (; copyIndex != 3; copyIndex++) {
            s16 *point = (s16 *)((s32)(*tri)[copyIndex] + base);
            hit->points[copyIndex * 3] = point[0];
            hit->points[copyIndex * 3 + 1] = point[1];
            hit->points[copyIndex * 3 + 2] = point[2];
        }
        surface_index = candidate->id;
        hit->placedObject = &gPlacedObjects[surface_index];
        materials = hit->placedObject->materials;
        if (materials != 0) {
            s32 triangle_index = tri - gCollisionTriangles - hit->placedObject->firstTriangle;
            hit->surfaceFlags = materials[triangle_index];
        } else {
            hit->surfaceFlags = hit->placedObject->material;
        }
        hit->flags |= 6;
        {
            u32 index = candidate->id;

            if ((gPlacedObjects[index].viewMask & 0x80) == 0x80) {
                hit->flags |= 1;
            }
        }
        hit->active = 2;
        if (hit->height <= maxY) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}

u8 collision_scan_first_list_ground(Vec3f *position, f32 minY, s32 *objectCount, CollisionSurfaceHit *hit) {
    s32 count;
    s32 best;
    s32 scanIndex;
    f32 height;

    hit->height = -10000.0f;
    best = -1;
    placed_object_build_vertices(*objectCount, gCollisionFirstObjectList, 0);
    count = collision_find_placed_object_surfaces((s32)position->x, (s32)position->z, *objectCount,
        gCollisionFirstObjectList);
    scanIndex = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= position->y) && (hit->height < height)) {
                best = scanIndex;
                hit->height = height;
            }
            scanIndex++;
            scan++;
        } while (scanIndex < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        s32 copyIndex;
        u8 *base;
        s32 *materials;
        u32 surface_index;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copyIndex = 0;
        for (; copyIndex != 3; copyIndex++) {
            s16 *point = (s16 *)((s32)(*tri)[copyIndex] + base);
            hit->points[copyIndex * 3] = point[0];
            hit->points[copyIndex * 3 + 1] = point[1];
            hit->points[copyIndex * 3 + 2] = point[2];
        }
        surface_index = candidate->id;
        hit->placedObject = &gPlacedObjects[surface_index];
        materials = hit->placedObject->materials;
        if (materials != 0) {
            s32 triangle_index = tri - gCollisionTriangles - hit->placedObject->firstTriangle;
            hit->surfaceFlags = materials[triangle_index];
        } else {
            hit->surfaceFlags = hit->placedObject->material;
        }
        hit->flags |= 6;
        {
            u32 index = candidate->id;

            if ((gPlacedObjects[index].viewMask & 0x80) == 0x80) {
                hit->flags |= 1;
            }
        }
        hit->active = 2;
        if (minY <= hit->height) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}

s32 collision_scan_second_list_ceiling(Vec3f *position, f32 maxY, s32 *objectCount, CollisionSurfaceHit *hit) {
    s32 count;
    s32 best;
    s32 scanIndex;
    f32 height;

    hit->height = 99999.9f;
    best = -1;
    placed_object_build_vertices(*objectCount, gCollisionSecondObjectList, 0);
    count = collision_find_placed_object_surfaces((s32)position->x, (s32)position->z, *objectCount,
        gCollisionSecondObjectList);
    scanIndex = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((position->y <= height) && (height < hit->height)) {
                best = scanIndex;
                hit->height = height;
            }
            scanIndex++;
            scan++;
        } while (scanIndex < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        s32 copyIndex;
        s32 surface_index;
        u8 *base;
        s32 *materials;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copyIndex = 0;
        for (; copyIndex != 3; copyIndex++) {
            s16 *point = (s16 *)((s32)(*tri)[copyIndex] + base);
            hit->points[copyIndex * 3] = point[0];
            hit->points[copyIndex * 3 + 1] = point[1];
            hit->points[copyIndex * 3 + 2] = point[2];
        }
        surface_index = candidate->id;
        hit->placedObject = &gPlacedObjects[surface_index];
        materials = hit->placedObject->materials;
        if (materials != 0) {
            s32 triangle_index = tri - gCollisionTriangles - hit->placedObject->firstTriangle;
            hit->surfaceFlags = materials[triangle_index];
        } else {
            hit->surfaceFlags = hit->placedObject->material;
        }
        hit->flags |= 6;
        if ((hit->placedObject->viewMask & 0x80) == 0x80) {
            hit->flags |= 1;
        }
        hit->active = 3;
        if (hit->height <= maxY) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}

s32 collision_scan_second_list_ground(Vec3f *position, f32 minY, void *objectCount, CollisionSurfaceHit *hit) {
    s32 count;
    s32 best;
    s32 scanIndex;
    f32 height;

    hit->height = -10000.0f;
    best = -1;
    placed_object_build_vertices(*(s32 *)objectCount, gCollisionSecondObjectList, 0);
    count = collision_find_placed_object_surfaces((s32)position->x, (s32)position->z, *(s32 *)objectCount,
        gCollisionSecondObjectList);
    scanIndex = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= position->y) && (hit->height < height)) {
                best = scanIndex;
                hit->height = height;
            }
            scanIndex++;
            scan++;
        } while (scanIndex < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        s32 copyIndex;
        s32 surface_index;
        u8 *base;
        s32 *materials;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copyIndex = 0;
        for (; copyIndex != 3; copyIndex++) {
            s16 *point = (s16 *)((s32)(*tri)[copyIndex] + base);
            hit->points[copyIndex * 3] = point[0];
            hit->points[copyIndex * 3 + 1] = point[1];
            hit->points[copyIndex * 3 + 2] = point[2];
        }
        surface_index = candidate->id;
        hit->placedObject = &gPlacedObjects[surface_index];
        materials = hit->placedObject->materials;
        if (materials != 0) {
            s32 triangle_index = tri - gCollisionTriangles - hit->placedObject->firstTriangle;
            hit->surfaceFlags = materials[triangle_index];
        } else {
            hit->surfaceFlags = hit->placedObject->material;
        }
        hit->flags |= 6;
        if ((hit->placedObject->viewMask & 0x80) == 0x80) {
            hit->flags |= 1;
        }
        hit->active = 3;
        if (minY <= hit->height) {
            hit->flags |= 2;
            return 1;
        }
        return 0;
    }
    hit->flags &= ~2;
    return 0;
}
u8 collision_scan_first_list_ceiling(Vec3f *, f32, s32 *, CollisionSurfaceHit *);
s32 collision_scan_second_list_ceiling(Vec3f *, f32, s32 *, CollisionSurfaceHit *);

s32 collision_search_placed_object_ceiling(Vec3f *position, u16 skipIndexPlusOne, f32 maxY, CollisionSurfaceHit *hit) {
    s32 firstCount;
    s32 secondCount;
    CollisionSurfaceHit firstHit;
    CollisionSurfaceHit secondHit;
    u8 firstResult;
    u8 secondResult;

    if (maxY < position->y) {
        hit->flags &= ~2;
        return 0;
    }
    firstHit = *hit;
    secondHit = *hit;
    collision_list_objects_at_point(position, skipIndexPlusOne, &firstCount, (s32)&secondCount);
    firstResult = collision_scan_first_list_ceiling(position, maxY, &firstCount, &firstHit);
    secondResult = collision_scan_second_list_ceiling(position, maxY, &secondCount, &secondHit);
    if (firstResult && secondResult) {
        if (firstHit.height < secondHit.height) {
            *hit = firstHit;
            return 1;
        }
        *hit = secondHit;
        return 1;
    }
    if (firstResult != 0) {
        *hit = firstHit;
        return 1;
    }
    if (secondResult != 0) {
        *hit = secondHit;
        return 1;
    }
    if (firstHit.height < secondHit.height) {
        *hit = firstHit;
    } else {
        *hit = secondHit;
    }
    hit->flags &= ~2;
    return 0;
}
u8 collision_scan_first_list_ground(Vec3f *, f32, s32 *, CollisionSurfaceHit *);

s32 collision_search_placed_object_ground(Vec3f *position, u16 skipIndexPlusOne, f32 minY, CollisionSurfaceHit *hit) {
    s32 firstCount;
    s32 secondCount;
    CollisionSurfaceHit firstHit;
    CollisionSurfaceHit secondHit;
    u8 firstResult;
    u8 secondResult;

    if (position->y < minY) {
        hit->active = 0;
        hit->placedObject = 0;
        hit->flags &= ~2;
        return 0;
    }
    firstHit = *hit;
    secondHit = *hit;
    collision_list_objects_at_point(position, skipIndexPlusOne, &firstCount, (s32)&secondCount);
    firstResult = collision_scan_first_list_ground(position, minY, &firstCount, &firstHit);
    secondResult = collision_scan_second_list_ground(position, minY, &secondCount, &secondHit);
    if (firstResult && secondResult) {
        if (secondHit.height < firstHit.height) {
            *hit = firstHit;
            return 1;
        }
        *hit = secondHit;
        return 1;
    }
    if (firstResult != 0) {
        *hit = firstHit;
        return 1;
    }
    if (secondResult != 0) {
        *hit = secondHit;
        return 1;
    }
    if (secondHit.height < firstHit.height) {
        *hit = firstHit;
    } else {
        *hit = secondHit;
    }
    hit->flags &= ~2;
    return 0;
}
s32 collision_search_placed_object_ceiling(Vec3f *, u16, f32, CollisionSurfaceHit *);

s32 collision_search_ceiling(Vec3f *position, u16 skipIndexPlusOne, f32 maxY, CollisionSurfaceHit *hit) {
    CollisionSurfaceHit firstHit;
    CollisionSurfaceHit secondHit;
    u8 firstResult;
    u8 secondResult;

    if (maxY < position->y) {
        hit->flags &= ~2;
        return 0;
    }
    firstHit = *hit;
    secondHit = *hit;
    firstResult = collision_search_placed_object_ceiling(position, skipIndexPlusOne, maxY, &firstHit);
    secondResult = collision_search_level_ceiling(position, maxY, &secondHit);
    if (firstResult != 0 && secondResult != 0) {
        if (firstHit.height < secondHit.height) {
            *hit = firstHit;
            return 1;
        }
        *hit = secondHit;
        return 1;
    }
    if (firstResult != 0) {
        *hit = firstHit;
        return 1;
    }
    if (secondResult != 0) {
        *hit = secondHit;
        return 1;
    }
    if (firstHit.height < secondHit.height) {
        *hit = firstHit;
    } else {
        *hit = secondHit;
    }
    hit->flags &= ~2;
    return 0;
}
s32 collision_search_placed_object_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
s32 collision_search_level_ground(Vec3f *, f32, CollisionSurfaceHit *);

s32 collision_search_ground(Vec3f *position, u16 skipIndexPlusOne, f32 minY, CollisionSurfaceHit *hit) {
    CollisionSurfaceHit firstHit;
    CollisionSurfaceHit secondHit;
    u8 firstResult;
    u8 secondResult;

    if (position->y < minY) {
        hit->flags &= ~2;
        return 0;
    }
    firstHit = *hit;
    secondHit = *hit;
    firstResult = collision_search_placed_object_ground(position, skipIndexPlusOne, minY, &firstHit);
    secondResult = collision_search_level_ground(position, minY, &secondHit);
    if (firstResult != 0 && secondResult != 0) {
        if (secondHit.height < firstHit.height) {
            *hit = firstHit;
            return 1;
        }
        *hit = secondHit;
        return 1;
    }
    if (firstResult != 0) {
        *hit = firstHit;
        return 1;
    }
    if (secondResult != 0) {
        *hit = secondHit;
        return 1;
    }
    if (secondHit.height < firstHit.height) {
        *hit = firstHit;
    } else {
        *hit = secondHit;
    }
    hit->flags &= ~2;
    return 0;
}
s32 collision_search_ceiling(Vec3f *, u16, f32, CollisionSurfaceHit *);              /* extern */

s32 collision_find_ceiling(Vec3f *position, u16 skipIndexPlusOne, f32 maxY, CollisionSurfaceHit *hit) {
    /* collision_test_known_ceiling_triangle returns only 0, 1, or 2. */
    switch (collision_test_known_ceiling_triangle(position, maxY, hit)) {
    case 0:
        return collision_search_ceiling(position, skipIndexPlusOne, maxY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 collision_search_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);              /* extern */

s32 collision_find_ground(Vec3f *position, u16 skipIndexPlusOne, f32 minY, CollisionSurfaceHit *hit) {
    /* collision_test_known_triangle returns only 0, 1, or 2. */
    switch (collision_test_known_triangle(position, minY, hit)) {
    case 0:
        return collision_search_ground(position, skipIndexPlusOne, minY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 collision_search_ground_with_actors(Vec3f *position, u16 skipIndexPlusOne, f32 minY, CollisionSurfaceHit *hit) {
    CollisionSurfaceHit firstHit;
    CollisionSurfaceHit secondHit;
    u8 firstResult;
    u8 secondResult;

    if (position->y < minY) {
        hit->flags &= ~2;
        return 0;
    }
    firstHit = *hit;
    secondHit = *hit;
    firstResult = collision_search_ground(position, skipIndexPlusOne, minY, &firstHit);
    secondResult = collision_search_actor_ground(position, minY, &secondHit);
    if (firstResult != 0 && secondResult != 0) {
        if (secondHit.height < firstHit.height) {
            *hit = firstHit;
            return 1;
        }
        *hit = secondHit;
        return 1;
    }
    if (firstResult != 0) {
        *hit = firstHit;
        return 1;
    }
    if (secondResult != 0) {
        *hit = secondHit;
        return 1;
    }
    if (secondHit.height < firstHit.height) {
        *hit = firstHit;
    } else {
        *hit = secondHit;
    }
    hit->flags &= ~2;
    return 0;
}
s32 collision_search_ground_with_actors(Vec3f *, u16, f32, CollisionSurfaceHit *);              /* extern */

s32 collision_find_ground_with_actors(Vec3f *position, u16 skipIndexPlusOne, f32 minY, CollisionSurfaceHit *hit) {
    /* collision_test_known_triangle returns only 0, 1, or 2. */
    switch (collision_test_known_triangle(position, minY, hit)) {
    case 0:
        return collision_search_ground_with_actors(position, skipIndexPlusOne, minY, hit);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
extern s32 collision_triangle_height(f32, f32, s32, void *, f32 *);

s32 collision_test_known_triangle(Vec3f *position, f32 minY, CollisionSurfaceHit *hit) {
    f32 height;

    if ((hit->flags & 4) &&
        (collision_triangle_height(position->x, position->z, 0, hit->points, &height) != 0)) {
        if ((minY <= height) && (height <= position->y)) {
            hit->height = height;
            hit->flags = (u8)(hit->flags | 2);
            return 2;
        }
        return 1;
    }
    return 0;
}
s32 collision_test_known_ceiling_triangle(Vec3f *position, f32 maxY, CollisionSurfaceHit *hit) {
    f32 height;

    if ((hit->flags & 4) &&
        (collision_triangle_height(position->x, position->z, 0, hit->points, &height) != 0)) {
        if ((height <= maxY) && (position->y <= height)) {
            hit->height = height;
            hit->flags = (u8)(hit->flags | 2);
            return 2;
        }
        return 1;
    }
    return 0;
}
typedef struct GroundTrianglePoints {
    s16 points[9];
} GroundTrianglePoints;

typedef struct ActorGroundState {
    u8 unk_0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0xD8];
    s32 flags;
    u8 unk_FC[0x84];
    f32 groundY;
    s32 groundMaterial;
    u8 unk_188[4];
    GroundTrianglePoints groundVertices;
    u8 unk_19E[2];
    u16 groundObjectIndexPlusOne;
} ActorGroundState;

s32 placed_object_allows_surface_mark(s32);

void collision_get_actor_ground(CollisionSurfaceHit *hit, ActorGroundState *actor) {
    s32 objectIndex;
    u16 indexPlusOne;

    hit->height = actor->groundY;
    if (actor->flags & 0x200000) {
        s16 x;
        s16 y;
        s16 z;

        x = actor->x;
        y = actor->groundY;
        z = actor->z;
        hit->points[0] = x + 1000;
        hit->points[1] = y;
        hit->points[2] = z + 1000;
        hit->points[3] = x - 1000;
        hit->points[4] = y;
        hit->points[5] = z;
        hit->points[6] = x + 1000;
        hit->points[7] = y;
        hit->points[8] = z - 1000;
    } else {
        *(GroundTrianglePoints *)hit->points = actor->groundVertices;
    }
    hit->surfaceFlags = actor->groundMaterial;
    hit->flags = 6;
    indexPlusOne = actor->groundObjectIndexPlusOne;
    objectIndex = indexPlusOne - 1;
    if (indexPlusOne != 0) {
        s32 allowsMark;

        hit->active = 2;
        hit->placedObject = &gPlacedObjects[objectIndex];
        if (placed_object_allows_surface_mark(objectIndex) != 0) {
            allowsMark = 1;
        } else {
            allowsMark = 0;
        }
        hit->flags |= allowsMark;
    } else {
        hit->active = 1;
        hit->placedObject = NULL;
        hit->flags |= 1;
    }
}
typedef struct RaySurfacePoints {
    u16 points[9];
} RaySurfacePoints;
void collision_hit_from_ray(CollisionSurfaceHit *surfaceHit, ShotPath *rayHit) {
    surfaceHit->height = rayHit->hit.y;
    *(RaySurfacePoints *)surfaceHit->points = *(RaySurfacePoints *)rayHit->surface;
    surfaceHit->surfaceFlags = rayHit->surfaceFlags;
    surfaceHit->flags = ((rayHit->type == 1) ? 1 : 0) | ((rayHit->type == 1) ? 2 : 0) | ((rayHit->type == 1) ? 4 : 0);
    surfaceHit->active = (rayHit->type == 1) ? 1 : 0;
    surfaceHit->placedObject = rayHit->placedObject;
}
typedef struct LookAtViewMatrix {
    f32 elements[16];
} LookAtViewMatrix;

void matrix_identity(LookAtViewMatrix *);
f32 sqrtf_runtime(f32);

void matrix_look_at_view(LookAtViewMatrix *mf, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp,
                         f32 yUp, f32 zUp) {
    f32 xLook;
    f32 yLook;
    f32 zLook;
    f32 xRight;
    f32 yRight;
    f32 zRight;
    f32 len;
    f32 mag;

    matrix_identity(mf);
    xLook = xAt - xEye;
    yLook = yAt - yEye;
    zLook = zAt - zEye;
    mag = sqrtf_runtime((xLook * xLook) + (yLook * yLook) + (zLook * zLook));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = -1.0f / mag;
    xLook *= len;
    yLook *= len;
    zLook *= len;
    xRight = (yUp * zLook) - (zUp * yLook);
    yRight = (zUp * xLook) - (xUp * zLook);
    zRight = (xUp * yLook) - (yUp * xLook);
    mag = sqrtf_runtime((xRight * xRight) + (yRight * yRight) + (zRight * zRight));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = 1.0f / mag;
    xRight *= len;
    yRight *= len;
    zRight *= len;
    xUp = (yLook * zRight) - (zLook * yRight);
    yUp = (zLook * xRight) - (xLook * zRight);
    zUp = (xLook * yRight) - (yLook * xRight);
    mag = sqrtf_runtime((xUp * xUp) + (yUp * yUp) + (zUp * zUp));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = 1.0f / mag;
    xUp *= len;
    yUp *= len;
    zUp *= len;
    mf->elements[0] = xRight;
    mf->elements[4] = yRight;
    mf->elements[8] = zRight;
    mf->elements[12] = -((xEye * xRight) + (yEye * yRight) + (zEye * zRight));
    mf->elements[1] = xUp;
    mf->elements[5] = yUp;
    mf->elements[9] = zUp;
    mf->elements[13] = -((xEye * xUp) + (yEye * yUp) + (zEye * zUp));
    mf->elements[2] = xLook;
    mf->elements[6] = yLook;
    mf->elements[10] = zLook;
    mf->elements[14] = -((xEye * xLook) + (yEye * yLook) + (zEye * zLook));
    mf->elements[3] = 0.0f;
    mf->elements[7] = 0.0f;
    mf->elements[11] = 0.0f;
    mf->elements[15] = 1.0f;
}

void matrix_look_at_view(LookAtViewMatrix *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void matrix_to_fixed(void *, s32);

void matrix_look_at_view_fixed(s32 m, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp,
                               f32 zUp) {
    LookAtViewMatrix matrix;

    matrix_look_at_view(&matrix, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    matrix_to_fixed(&matrix, m);
}
/* Call context: matrix_identity: unique active project prototype */
void matrix_identity(LookAtViewMatrix *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void matrix_look_at_view_reflect(LookAtViewMatrix *, LookAt *, f32, f32, f32, f32, f32, f32, f32, f32, f32);

#define FTOFRAC8(x) ((s32)MIN(((x) * (128.0f)), 127.0f) & 0xFF)
void matrix_look_at_view_reflect(LookAtViewMatrix *mf, LookAt *l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt,
                                 f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 len;
    f32 xLook;
    f32 yLook;
    f32 zLook;
    f32 xRight;
    f32 yRight;
    f32 zRight;

    matrix_identity(mf);
    xLook = xAt - xEye;
    yLook = yAt - yEye;
    zLook = zAt - zEye;
    if (xLook == 0.0f && yLook == 0.0f && zLook == 0.0f) {
        xLook = 0.0f;
        yLook = 0.0f;
        zLook = 1.0f;
    }
    len = -1.0f / sqrtf(xLook * xLook + yLook * yLook + zLook * zLook);
    xLook *= len;
    yLook *= len;
    zLook *= len;

    xRight = yUp * zLook - zUp * yLook;
    yRight = zUp * xLook - xUp * zLook;
    zRight = xUp * yLook - yUp * xLook;
    len = xRight * xRight + yRight * yRight + zRight * zRight;
    if (len != 0.0f) {
        len = 1.0f / sqrtf(len);
        xRight *= len;
        yRight *= len;
        zRight *= len;
    } else {
        xRight = 1.0f;
        yRight = 0.0f;
        zRight = 0.0f;
    }

    xUp = yLook * zRight - zLook * yRight;
    yUp = zLook * xRight - xLook * zRight;
    zUp = xLook * yRight - yLook * xRight;
    len = xUp * xUp + yUp * yUp + zUp * zUp;
    if (len != 0.0f) {
        len = 1.0f / sqrtf(len);
        xUp *= len;
        yUp *= len;
        zUp *= len;
    } else {
        xUp = 0.0f;
        yUp = 1.0f;
        zUp = 0.0f;
    }

    l->l[0].l.dir[0] = FTOFRAC8(xRight);
    l->l[0].l.dir[1] = FTOFRAC8(yRight);
    l->l[0].l.dir[2] = FTOFRAC8(zRight);
    l->l[1].l.dir[0] = FTOFRAC8(xUp);
    l->l[1].l.dir[1] = FTOFRAC8(yUp);
    l->l[1].l.dir[2] = FTOFRAC8(zUp);
    l->l[0].l.col[0] = 0;
    l->l[0].l.col[1] = 0;
    l->l[0].l.col[2] = 0;
    l->l[0].l.pad1 = 0;
    l->l[0].l.colc[0] = 0;
    l->l[0].l.colc[1] = 0;
    l->l[0].l.colc[2] = 0;
    l->l[0].l.pad2 = 0;
    l->l[1].l.col[0] = 0;
    l->l[1].l.col[1] = 0x80;
    l->l[1].l.col[2] = 0;
    l->l[1].l.pad1 = 0;
    l->l[1].l.colc[0] = 0;
    l->l[1].l.colc[1] = 0x80;
    l->l[1].l.colc[2] = 0;
    l->l[1].l.pad2 = 0;

    mf->elements[0] = xRight;
    mf->elements[4] = yRight;
    mf->elements[8] = zRight;
    mf->elements[12] = -(xEye * xRight + yEye * yRight + zEye * zRight);
    mf->elements[1] = xUp;
    mf->elements[5] = yUp;
    mf->elements[9] = zUp;
    mf->elements[13] = -(xEye * xUp + yEye * yUp + zEye * zUp);
    mf->elements[2] = xLook;
    mf->elements[6] = yLook;
    mf->elements[10] = zLook;
    mf->elements[14] = -(xEye * xLook + yEye * yLook + zEye * zLook);
    mf->elements[3] = 0.0f;
    mf->elements[7] = 0.0f;
    mf->elements[11] = 0.0f;
    mf->elements[15] = 1.0f;
}
void matrix_look_at_view_reflect_fixed(s32 m, s32 l, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt,
                                       f32 xUp, f32 yUp, f32 zUp) {
    LookAtViewMatrix matrix;

    matrix_look_at_view_reflect(&matrix, (LookAt *)l, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    matrix_to_fixed(&matrix, m);
}
