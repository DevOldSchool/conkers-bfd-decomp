#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_71820.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

void *memory_alloc(s32, s32, s32, s32);
void memory_set_tag(void *, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

typedef struct Game71820Bounds {
    u8 pad0[0x114];
    s16 vertical_offset;
    s16 horizontal_extent;
    s16 depth_extent;
} Game71820Bounds;

void func_15044370(void) {
    D_800CBD9C = 0;
}
void collision_select_layer(s32);
void actor_set_collision_box(Actor *, f32, f32, f32);
s32 actor_push_out_of_triangles(f32, f32, f32, Actor *, s32);
void actor_find_ledge(f32, f32, f32, Actor *, s32);

s32 actor_collide_with_triangles(f32 arg0, f32 arg1, f32 arg2, Actor *actor, s32 arg4, s32 arg5) {
    s32 index;
    s32 total;
    s32 saved_mode;
    u8 *active;

    D_800CBDF4 = -32768.0f;
    D_800CBDF8 = -32768.0f;
    total = 0;
    actor->touchedIndexPlusOne = 0;
    actor_set_collision_box(actor, arg0, arg1, arg2);
    saved_mode = D_800CBDD3;
    for (active = &D_80089123, index = 3; index >= 0; index--, active--) {
        if (*active == 1 && (index != 3 || !(actor->noShoveFlags & 0x200))) {
            collision_select_layer(index);
            if (D_800DBE62 == 0) continue;
            total += actor_push_out_of_triangles(arg0, arg1, arg2, actor, arg4);
        }
    }
    active = D_80089120;
    index = 0;
    if (arg5 != 0) {
        do {
            if (*active == 1) {
                collision_select_layer(index);
                if (D_800DBE62 != 0) {
                    actor_find_ledge(arg0, arg1, arg2, actor, 0);
                }
            }
            index++;
            active++;
        } while (index != 3);
    }
    collision_select_layer(0);
    D_800CBDD3 = saved_mode;
    return total;
}

void func_1504452C(s32 *arg0, void *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, s32 arg7) {
    s16 *vertex;
    f32 x;
    f32 z;
    f32 y;
    s32 i;

    for (i = 0; i < 3; i++) {
        vertex = (s16 *)(arg0[i] + arg7);
        x = (f32)vertex[0] - arg4;
        y = (f32)vertex[1] - arg5;
        z = (f32)vertex[2] - arg6;
        ((f32 (*)[3])arg1)[i][1] = y;
        ((f32 (*)[3])arg1)[i][0] = x * arg3 + z * arg2;
        ((f32 (*)[3])arg1)[i][2] = z * arg3 - x * arg2;
    }
}
void func_15044658(void) {

}
void actor_get_size(void *, s16 *, s16 *, s16 *);

void actor_set_collision_box(Actor *actor, f32 arg1, f32 arg2, f32 arg3) {
    s16 height;
    s16 width;
    s16 depth;
    s32 offset;
    s32 index;

    actor_get_size(actor, &height, &width, &depth);
    // RULE-EXCEPTION: uninitialised read, index is left unset for kinds 0x2C-0x2E and the reference loads it from a slot it never stores (0x150446CC lw $a3,0x20($sp)); initialising it scores 805
    if (actor->interaction_state == 0x2D || actor->interaction_state == 0x2E || actor->interaction_state == 0x2C) {
        D_800CBDDC = 0.0f;
        D_800CBDD8 = height;
    } else {
        height += fabsf(arg2 - actor->y_position);
        index = actor - gActors;
    }
    if (actor->drawType == 5) {
        D_800CBDDC = 0.0f;
        D_800CBDD8 = height;
    } else if (actor->in_water != 0) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
    } else if (actor->id == 0x53) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
    } else if (actor->id == 0x28) {
        // RULE-EXCEPTION: constant-only local, offset = 20 mirrors the 0x25 branch; the literal form swaps $f16/$f18 from 0x150447F0 (add.s $f4,$f18,$f16) and scores 60
        offset = 20;
        D_800CBDD8 = height - offset;
        D_800CBDDC = offset + D_800CBDD8 * 0.5f;
    } else if (index >= 0 && index < gPlayerCountWithBots && actor->heightAboveGround != 0.0f) {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
    } else if (actor->id == 0x25) {
        offset = height / 2;
        D_800CBDD8 = height - offset;
        D_800CBDDC = offset + D_800CBDD8 * 0.5f;
    } else {
        D_800CBDD8 = height;
        D_800CBDDC = height >> 1;
    }
}

TriggerVolume *func_15044964(s32, s32, s32, s32, s32, s32, s32, s32);

TriggerVolume *func_150448D0(s32 timer, s32 delay, s32 action, s32 depth, s32 width, s32 height, s32 yaw, s16 *arg7, s16 *sourceSize) {
    TriggerVolume *temp_v0;

    temp_v0 = func_15044964(0x20, 1, timer, delay, action, 0, 0, 0);
    if (temp_v0 == 0) {
        return 0;
    }
    temp_v0->depth = depth;
    temp_v0->width = width;
    temp_v0->height = height;
    temp_v0->yaw = yaw;
    temp_v0->source = arg7;
    temp_v0->sourceSize = sourceSize;
    return temp_v0;
}
TriggerVolume *func_15044964(s32 arg0, s32 arg1, s32 timer, s32 delay, s32 action, s32 arg5, s32 arg6, s32 arg7) {
    TriggerVolume *node;
    TriggerVolume *head;
    TriggerVolume *current;
    TriggerVolume *next;

    node = memory_alloc(arg0, 1, 0, 0);
    if (node == 0) {
        return 0;
    }
    node->next = 0;
    node->timer = timer;
    node->test = arg1;
    node->action = action;
    node->delay = delay;
    node->x = arg5;
    node->y = arg6;
    node->z = arg7;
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
s32 func_15044B78(TriggerVolume *);
s32 func_15044CE4(TriggerVolume *);
s32 func_15044D40(TriggerVolume *);
void func_15044DA0(void);
void func_15044DE8(void);
void func_15044E40(void);
void func_15044E88(void);

typedef s32 (*TriggerTest)(TriggerVolume *);

/*
 * This unit's .data from 0x80085E80 to 0x80085EA0: the per-node work callbacks
 * trigger_volumes_update indexes by test, then the completion callbacks it indexes by action.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
TriggerTest gTriggerVolumeTests[] = {
    func_15044B78,
    func_15044CE4,
    func_15044D40,
};
void (*gTriggerVolumeActions[])(void) = { NULL, func_15044DA0, func_15044DE8, func_15044E40, func_15044E88 };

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
s32 func_15044B78(TriggerVolume *arg0) {
    Actor *global;
    f32 angle_sin;
    f32 angle_cos;
    f32 delta_x;
    f32 adjusted_y;
    f32 delta_z;
    f32 temp;
    f32 distance;
    Game71820Bounds *bounds;
    s32 vertical_offset;
    s32 horizontal_extent;
    s32 depth_extent;

    global = gActors;
    bounds = (Game71820Bounds *)global->extension;
    vertical_offset = bounds->vertical_offset >> 1;
    horizontal_extent = bounds->horizontal_extent;
    depth_extent = bounds->depth_extent;
    delta_x = global->x_position - arg0->x;
    adjusted_y = (global->y_position - arg0->y) + vertical_offset;
    delta_z = global->z_position - arg0->z;
    angle_sin = math_sin_byte(arg0->yaw);
    angle_cos = math_cos_byte(arg0->yaw);
    temp = (delta_z * angle_cos) + (delta_x * angle_sin);
    delta_x = (delta_x * angle_cos) - (delta_z * angle_sin);
    delta_z = temp;
    distance = fabsf(adjusted_y);
    if (distance < (f32)(arg0->height + vertical_offset)) {
        distance = fabsf(delta_x);
        if (distance < (f32)(arg0->width + horizontal_extent)) {
            distance = fabsf(delta_z);
            if (distance < (f32)(arg0->depth + depth_extent)) {
                return 1;
            }
        }
    }
    return 0;
}

s32 func_15044CE4(TriggerVolume *arg0) {
    s32 temp_t0;
    s16 *temp_v0;

    temp_v0 = arg0->source;
    arg0->x = temp_v0[0];
    arg0->y = temp_v0[1];
    arg0->z = temp_v0[2];
    temp_t0 = *arg0->sourceSize / 32;
    arg0->depth = temp_t0;
    arg0->width = temp_t0;
    arg0->height = temp_t0;
    return func_15044B78(arg0);
}
void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);

s32 func_15044D40(TriggerVolume *arg0) {
    s32 sp1C;

    sp1C = 0;
    area_attack_apply((f32)arg0->x, (f32)arg0->y,
                  (f32)arg0->z, arg0->depth,
                  0xFF, 0, 0, sp1C);
    return 0;
}
s32 actor_take_hit(void *arg0, s32 arg1, u16 arg2, s32 arg3);

void func_15044DA0(void) {
    if ((gActors[0].stunned == 0) && (gActors[0].immune == 0)) {
        actor_take_hit(gActors, 5, gActors[0].facingAngle, -1);
    }
}
/* Call context: actor_take_hit: unique active project prototype */

void func_15044DE8(void) {
    if ((gActors[0].stunned == 0) && (gActors[0].immune == 0) && (gCutsceneState[0] != 1)) {
        actor_take_hit(gActors, 4, gActors[0].facingAngle, -1);
    }
}
void func_15044E40(void) {
    if ((gActors[0].stunned == 0) && (gActors[0].immune == 0)) {
        actor_take_hit(gActors, 0x40, gActors[0].facingAngle, -1);
    }
}
void func_15044E88(void) {
    if ((gActors[0].stunned == 0) && (gActors[0].immune == 0)) {
        actor_take_hit(gActors, 1, gActors[0].facingAngle, -1);
    }
}

s32 collision_find_level_surfaces(s32, s32);
void collision_select_layer(s32);
s32 collision_find_actor_surfaces(s32, s32);

s32 func_15044ED0(Vec3f *arg0, f32 arg1, Game71820Hit *arg2) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    if (arg1 < arg0->y) {
        arg2->flags &= ~2;
        return 0;
    }
    arg2->height = 99999.9f;
    best = -1;
    collision_select_layer(0);
    count = collision_find_level_surfaces((s32)arg0->x, (s32)arg0->z);
    scan_index = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((arg0->y <= height) && (height < arg2->height)) {
                best = scan_index;
                arg2->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        u32 index;
        s16 *(*tri)[3];
        u32 copy_index;
        s32 offset;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        copy_index = 0;
        index = (u32)candidate->base;
        offset = index * 0x10;
        for (; copy_index != 3; copy_index++) {
            s16 *point = (s16 *)((s32)(*tri)[copy_index] + offset);
            arg2->points[copy_index * 3] = point[0];
            arg2->points[copy_index * 3 + 1] = point[1];
            arg2->points[copy_index * 3 + 2] = point[2];
        }
        {
            s32 diff = candidate->tri - gCollisionTriangles;
            arg2->object = (s32)gCollisionSurfaceFlags[diff];
        }
        arg2->flags |= 5;
        arg2->active = 1;
        arg2->field20 = 0;
        if (arg2->height <= arg1) {
            arg2->flags |= 2;
            return 1;
        }
        return 0;
    }
    arg2->flags &= ~2;
    return 0;
}
s32 func_150450CC(Vec3f *arg0, f32 arg1, Game71820Hit *arg2) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    if (arg0->y < arg1) {
        arg2->flags &= ~2;
        return 0;
    }
    arg2->height = -10000.0f;
    best = -1;
    collision_select_layer(0);
    D_800DBE68 = arg0->x;
    D_800DBE6C = arg0->y;
    D_800DBE70 = arg0->z;
    D_800DBE74 = arg1;
    count = collision_find_level_surfaces((s32)arg0->x, (s32)arg0->z);
    scan_index = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= arg0->y) && (arg2->height < height)) {
                best = scan_index;
                arg2->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        u32 index;
        s16 *(*tri)[3];
        u32 copy_index;
        s32 offset;
        s32 *objects;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        copy_index = 0;
        index = (u32)candidate->base;
        offset = index * 0x10;
        for (; copy_index != 3; copy_index++) {
            s16 *point = (s16 *)((s32)(*tri)[copy_index] + offset);
            arg2->points[copy_index * 3] = point[0];
            arg2->points[copy_index * 3 + 1] = point[1];
            arg2->points[copy_index * 3 + 2] = point[2];
        }
        objects = gCollisionSurfaceFlags;
        if (objects) {
            s32 diff = candidate->tri - gCollisionTriangles;
            arg2->object = objects[diff];
        } else {
            arg2->object = 0;
        }
        arg2->flags |= 7;
        arg2->active = 1;
        arg2->field20 = 0;
        if (arg1 <= arg2->height) {
            arg2->flags |= 2;
            return 1;
        }
        return 0;
    }
    arg2->flags &= ~2;
    return 0;
}
s32 func_15044ED0(Vec3f *, f32, Game71820Hit *); /* extern */
s32 func_150470B0(Vec3f *, f32, struct Game71820Hit *);             /* extern */

s32 func_1504530C(Vec3f *arg0, f32 arg1, Game71820Hit *arg2) {
    /* func_150470B0 returns only 0, 1, or 2. */
    switch (func_150470B0(arg0, arg1, arg2)) {
    case 0:
        return func_15044ED0(arg0, arg1, arg2);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 func_15045384(Vec3f *arg0, f32 arg1, Game71820Hit *arg2) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    if (arg1 < arg0->y) {
        arg2->flags &= ~2;
        return 0;
    }
    arg2->height = 99999.9f;
    best = -1;
    collision_select_layer(3);
    count = collision_find_actor_surfaces((s32)arg0->x, (s32)arg0->z);
    scan_index = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((arg0->y <= height) && (height < arg2->height)) {
                best = scan_index;
                arg2->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        u32 copy_index;
        u8 *base;
        s32 flags;
        s32 updated_flags;
        s32 active;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copy_index = 0;
        for (; copy_index != 3; copy_index++) {
            s16 *point = (s16 *)((s32)(*tri)[copy_index] + base);
            arg2->points[copy_index * 3] = point[0];
            arg2->points[copy_index * 3 + 1] = point[1];
            arg2->points[copy_index * 3 + 2] = point[2];
        }
        arg2->object = 0;
        arg2->flags |= 6;
        arg2->active = 4;
        arg2->field20 = 0;
        if (arg2->height <= arg1) {
            arg2->flags |= 2;
            return 1;
        }
        return 0;
    }
    arg2->flags &= ~2;
    return 0;
}
s32 func_1504554C(Vec3f *arg0, f32 arg1, Game71820Hit *arg2) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    if (arg0->y < arg1) {
        arg2->flags &= ~2;
        return 0;
    }
    arg2->height = -10000.0f;
    best = -1;
    collision_select_layer(3);
    count = collision_find_actor_surfaces((s32)arg0->x, (s32)arg0->z);
    scan_index = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;

        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= arg0->y) && (arg2->height < height)) {
                best = scan_index;
                arg2->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        u32 copy_index;
        u8 *base;
        s32 flags;
        s32 updated_flags;
        s32 active;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copy_index = 0;
        for (; copy_index != 3; copy_index++) {
            s16 *point = (s16 *)((s32)(*tri)[copy_index] + base);
            arg2->points[copy_index * 3] = point[0];
            arg2->points[copy_index * 3 + 1] = point[1];
            arg2->points[copy_index * 3 + 2] = point[2];
        }
        arg2->object = 0;
        arg2->flags |= 6;
        arg2->active = 4;
        arg2->field20 = 0;
        if (arg1 <= arg2->height) {
            arg2->flags |= 2;
            return 1;
        }
        return 0;
    }
    arg2->flags &= ~2;
    return 0;
}
s32 func_150A6500(s16, s16, s32, u16);
void collision_select_layer(s32);

void func_15045714(Vec3f *arg0, u16 arg1, s32 *arg2, s32 arg3) {
    collision_select_layer(2);
    *arg2 = func_150A6500((s16)(s32)arg0->x, (s16)(s32)arg0->z, arg3, arg1);
}
s32 func_15045F8C(Vec3f *, f32, void *, Game71820Hit *); /* extern */

s32 func_15045780(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    s32 sp1C;
    s32 sp18;

    if (arg0->y < arg2) {
        arg3->flags &= ~2;
        return 0;
    }
    func_15045714(arg0, arg1, &sp1C, (s32) &sp18);
    return func_15045F8C(arg0, arg2, &sp18, arg3);
}
s32 func_15045780(Vec3f *, u16, f32, Game71820Hit *); /* extern */
s32 collision_test_known_triangle(Vec3f *, f32, struct Game71820Hit *);             /* extern */

s32 func_15045800(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    /* collision_test_known_triangle returns only 0, 1, or 2. */
    switch (collision_test_known_triangle(arg0, arg2, arg3)) {
    case 0:
        return func_15045780(arg0, arg1, arg2, arg3);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 collision_find_placed_object_surfaces(s32, s32, s32, void *);
void placed_object_build_vertices(s32, void *, s32);

u8 func_15045880(Vec3f *arg0, f32 arg1, s32 *arg2, Game71820Hit *arg3) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    arg3->height = 99999.9f;
    best = -1;
    placed_object_build_vertices(*arg2, D_800D37E0, 0);
    count = collision_find_placed_object_surfaces((s32)arg0->x, (s32)arg0->z, *arg2, D_800D37E0);
    scan_index = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((arg0->y <= height) && (height < arg3->height)) {
                best = scan_index;
                arg3->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        s32 copy_index;
        u8 *base;
        s32 *materials;
        u32 surface_index;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copy_index = 0;
        for (; copy_index != 3; copy_index++) {
            s16 *point = (s16 *)((s32)(*tri)[copy_index] + base);
            arg3->points[copy_index * 3] = point[0];
            arg3->points[copy_index * 3 + 1] = point[1];
            arg3->points[copy_index * 3 + 2] = point[2];
        }
        surface_index = candidate->id;
        arg3->field20 = &gPlacedObjects[surface_index];
        materials = arg3->field20->materials;
        if (materials != 0) {
            s32 triangle_index = tri - gCollisionTriangles - arg3->field20->firstTriangle;
            arg3->object = materials[triangle_index];
        } else {
            arg3->object = arg3->field20->material;
        }
        arg3->flags |= 6;
        {
            u32 index = candidate->id;

            if ((gPlacedObjects[index].viewMask & 0x80) == 0x80) {
                arg3->flags |= 1;
            }
        }
        arg3->active = 2;
        if (arg3->height <= arg1) {
            arg3->flags |= 2;
            return 1;
        }
        return 0;
    }
    arg3->flags &= ~2;
    return 0;
}

u8 func_15045AE4(Vec3f *arg0, f32 arg1, s32 *arg2, Game71820Hit *arg3) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    arg3->height = -10000.0f;
    best = -1;
    placed_object_build_vertices(*arg2, D_800D37E0, 0);
    count = collision_find_placed_object_surfaces((s32)arg0->x, (s32)arg0->z, *arg2, D_800D37E0);
    scan_index = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= arg0->y) && (arg3->height < height)) {
                best = scan_index;
                arg3->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        s32 copy_index;
        u8 *base;
        s32 *materials;
        u32 surface_index;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copy_index = 0;
        for (; copy_index != 3; copy_index++) {
            s16 *point = (s16 *)((s32)(*tri)[copy_index] + base);
            arg3->points[copy_index * 3] = point[0];
            arg3->points[copy_index * 3 + 1] = point[1];
            arg3->points[copy_index * 3 + 2] = point[2];
        }
        surface_index = candidate->id;
        arg3->field20 = &gPlacedObjects[surface_index];
        materials = arg3->field20->materials;
        if (materials != 0) {
            s32 triangle_index = tri - gCollisionTriangles - arg3->field20->firstTriangle;
            arg3->object = materials[triangle_index];
        } else {
            arg3->object = arg3->field20->material;
        }
        arg3->flags |= 6;
        {
            u32 index = candidate->id;

            if ((gPlacedObjects[index].viewMask & 0x80) == 0x80) {
                arg3->flags |= 1;
            }
        }
        arg3->active = 2;
        if (arg1 <= arg3->height) {
            arg3->flags |= 2;
            return 1;
        }
        return 0;
    }
    arg3->flags &= ~2;
    return 0;
}

s32 func_15045D48(Vec3f *arg0, f32 arg1, s32 *arg2, Game71820Hit *arg3) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    arg3->height = 99999.9f;
    best = -1;
    placed_object_build_vertices(*arg2, D_800D3830, 0);
    count = collision_find_placed_object_surfaces((s32)arg0->x, (s32)arg0->z, *arg2, D_800D3830);
    scan_index = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((arg0->y <= height) && (height < arg3->height)) {
                best = scan_index;
                arg3->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        s32 copy_index;
        s32 surface_index;
        u8 *base;
        s32 *materials;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copy_index = 0;
        for (; copy_index != 3; copy_index++) {
            s16 *point = (s16 *)((s32)(*tri)[copy_index] + base);
            arg3->points[copy_index * 3] = point[0];
            arg3->points[copy_index * 3 + 1] = point[1];
            arg3->points[copy_index * 3 + 2] = point[2];
        }
        surface_index = candidate->id;
        arg3->field20 = &gPlacedObjects[surface_index];
        materials = arg3->field20->materials;
        if (materials != 0) {
            s32 triangle_index = tri - gCollisionTriangles - arg3->field20->firstTriangle;
            arg3->object = materials[triangle_index];
        } else {
            arg3->object = arg3->field20->material;
        }
        arg3->flags |= 6;
        if ((arg3->field20->viewMask & 0x80) == 0x80) {
            arg3->flags |= 1;
        }
        arg3->active = 3;
        if (arg3->height <= arg1) {
            arg3->flags |= 2;
            return 1;
        }
        return 0;
    }
    arg3->flags &= ~2;
    return 0;
}

s32 func_15045F8C(Vec3f *arg0, f32 arg1, void *arg2, Game71820Hit *arg3) {
    s32 count;
    s32 best;
    s32 scan_index;
    f32 height;

    arg3->height = -10000.0f;
    best = -1;
    placed_object_build_vertices(*(s32 *)arg2, D_800D3830, 0);
    count = collision_find_placed_object_surfaces((s32)arg0->x, (s32)arg0->z, *(s32 *)arg2, D_800D3830);
    scan_index = 0;
    if (count > 0) {
        SurfaceCandidate *scan = gSurfaceCandidates;
        do {
            height = (f32)scan->height * 0.00390625f;
            if ((height <= arg0->y) && (arg3->height < height)) {
                best = scan_index;
                arg3->height = height;
            }
            scan_index++;
            scan++;
        } while (scan_index < count);
    }
    if (best != -1) {
        SurfaceCandidate *candidate;
        s16 *(*tri)[3];
        s32 copy_index;
        s32 surface_index;
        u8 *base;
        s32 *materials;

        candidate = &gSurfaceCandidates[best];
        tri = candidate->tri;
        base = candidate->base;
        copy_index = 0;
        for (; copy_index != 3; copy_index++) {
            s16 *point = (s16 *)((s32)(*tri)[copy_index] + base);
            arg3->points[copy_index * 3] = point[0];
            arg3->points[copy_index * 3 + 1] = point[1];
            arg3->points[copy_index * 3 + 2] = point[2];
        }
        surface_index = candidate->id;
        arg3->field20 = &gPlacedObjects[surface_index];
        materials = arg3->field20->materials;
        if (materials != 0) {
            s32 triangle_index = tri - gCollisionTriangles - arg3->field20->firstTriangle;
            arg3->object = materials[triangle_index];
        } else {
            arg3->object = arg3->field20->material;
        }
        arg3->flags |= 6;
        if ((arg3->field20->viewMask & 0x80) == 0x80) {
            arg3->flags |= 1;
        }
        arg3->active = 3;
        if (arg1 <= arg3->height) {
            arg3->flags |= 2;
            return 1;
        }
        return 0;
    }
    arg3->flags &= ~2;
    return 0;
}
u8 func_15045880(Vec3f *, f32, s32 *, Game71820Hit *);
s32 func_15045D48(Vec3f *, f32, s32 *, Game71820Hit *);

s32 func_150461D0(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    s32 first_set;
    s32 second_set;
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (arg2 < arg0->y) {
        arg3->flags &= ~2;
        return 0;
    }
    first_hit = *arg3;
    second_hit = *arg3;
    func_15045714(arg0, arg1, &first_set, (s32)&second_set);
    first_result = func_15045880(arg0, arg2, &first_set, &first_hit);
    second_result = func_15045D48(arg0, arg2, &second_set, &second_hit);
    if (first_result && second_result) {
        if (first_hit.height < second_hit.height) {
            *arg3 = first_hit;
            return 1;
        }
        *arg3 = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *arg3 = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *arg3 = second_hit;
        return 1;
    }
    if (first_hit.height < second_hit.height) {
        *arg3 = first_hit;
    } else {
        *arg3 = second_hit;
    }
    arg3->flags &= ~2;
    return 0;
}
u8 func_15045AE4(Vec3f *, f32, s32 *, Game71820Hit *);

s32 func_15046460(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    s32 first_set;
    s32 second_set;
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (arg0->y < arg2) {
        arg3->active = 0;
        arg3->field20 = 0;
        arg3->flags &= ~2;
        return 0;
    }
    first_hit = *arg3;
    second_hit = *arg3;
    func_15045714(arg0, arg1, &first_set, (s32)&second_set);
    first_result = func_15045AE4(arg0, arg2, &first_set, &first_hit);
    second_result = func_15045F8C(arg0, arg2, &second_set, &second_hit);
    if (first_result && second_result) {
        if (second_hit.height < first_hit.height) {
            *arg3 = first_hit;
            return 1;
        }
        *arg3 = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *arg3 = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *arg3 = second_hit;
        return 1;
    }
    if (second_hit.height < first_hit.height) {
        *arg3 = first_hit;
    } else {
        *arg3 = second_hit;
    }
    arg3->flags &= ~2;
    return 0;
}
s32 func_150461D0(Vec3f *, u16, f32, Game71820Hit *);

s32 func_150466F8(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (arg2 < arg0->y) {
        arg3->flags &= ~2;
        return 0;
    }
    first_hit = *arg3;
    second_hit = *arg3;
    first_result = func_150461D0(arg0, arg1, arg2, &first_hit);
    second_result = func_15044ED0(arg0, arg2, &second_hit);
    if (first_result != 0 && second_result != 0) {
        if (first_hit.height < second_hit.height) {
            *arg3 = first_hit;
            return 1;
        }
        *arg3 = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *arg3 = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *arg3 = second_hit;
        return 1;
    }
    if (first_hit.height < second_hit.height) {
        *arg3 = first_hit;
    } else {
        *arg3 = second_hit;
    }
    arg3->flags &= ~2;
    return 0;
}
s32 func_15046460(Vec3f *, u16, f32, Game71820Hit *);
s32 func_150450CC(Vec3f *, f32, Game71820Hit *);

s32 collision_search_ground(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (arg0->y < arg2) {
        arg3->flags &= ~2;
        return 0;
    }
    first_hit = *arg3;
    second_hit = *arg3;
    first_result = func_15046460(arg0, arg1, arg2, &first_hit);
    second_result = func_150450CC(arg0, arg2, &second_hit);
    if (first_result != 0 && second_result != 0) {
        if (second_hit.height < first_hit.height) {
            *arg3 = first_hit;
            return 1;
        }
        *arg3 = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *arg3 = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *arg3 = second_hit;
        return 1;
    }
    if (second_hit.height < first_hit.height) {
        *arg3 = first_hit;
    } else {
        *arg3 = second_hit;
    }
    arg3->flags &= ~2;
    return 0;
}
s32 func_150466F8(Vec3f *, u16, f32, Game71820Hit *);              /* extern */

s32 func_15046C00(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    /* func_150470B0 returns only 0, 1, or 2. */
    switch (func_150470B0(arg0, arg2, arg3)) {
    case 0:
        return func_150466F8(arg0, arg1, arg2, arg3);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 collision_search_ground(Vec3f *, u16, f32, Game71820Hit *);              /* extern */

s32 collision_find_ground(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    /* collision_test_known_triangle returns only 0, 1, or 2. */
    switch (collision_test_known_triangle(arg0, arg2, arg3)) {
    case 0:
        return collision_search_ground(arg0, arg1, arg2, arg3);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
s32 func_15046D00(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    Game71820Hit first_hit;
    Game71820Hit second_hit;
    u8 first_result;
    u8 second_result;

    if (arg0->y < arg2) {
        arg3->flags &= ~2;
        return 0;
    }
    first_hit = *arg3;
    second_hit = *arg3;
    first_result = collision_search_ground(arg0, arg1, arg2, &first_hit);
    second_result = func_1504554C(arg0, arg2, &second_hit);
    if (first_result != 0 && second_result != 0) {
        if (second_hit.height < first_hit.height) {
            *arg3 = first_hit;
            return 1;
        }
        *arg3 = second_hit;
        return 1;
    }
    if (first_result != 0) {
        *arg3 = first_hit;
        return 1;
    }
    if (second_result != 0) {
        *arg3 = second_hit;
        return 1;
    }
    if (second_hit.height < first_hit.height) {
        *arg3 = first_hit;
    } else {
        *arg3 = second_hit;
    }
    arg3->flags &= ~2;
    return 0;
}
s32 func_15046D00(Vec3f *, u16, f32, Game71820Hit *);              /* extern */

s32 func_15046F84(Vec3f *arg0, u16 arg1, f32 arg2, Game71820Hit *arg3) {
    /* collision_test_known_triangle returns only 0, 1, or 2. */
    switch (collision_test_known_triangle(arg0, arg2, arg3)) {
    case 0:
        return func_15046D00(arg0, arg1, arg2, arg3);
    case 1:
        return 0;
    case 2:
        return 1;
    }
}
extern s32 collision_triangle_height(f32, f32, s32, void *, f32 *);

s32 collision_test_known_triangle(Vec3f *arg0, f32 arg1, Game71820Hit *arg2) {
    f32 sp24;

    if ((arg2->flags & 4) &&
        (collision_triangle_height(arg0->x, arg0->z, 0, arg2->points, &sp24) != 0)) {
        if ((arg1 <= sp24) && (sp24 <= arg0->y)) {
            arg2->height = sp24;
            arg2->flags = (u8)(arg2->flags | 2);
            return 2;
        }
        return 1;
    }
    return 0;
}
s32 func_150470B0(Vec3f *arg0, f32 arg1, Game71820Hit *arg2) {
    f32 sp24;

    if ((arg2->flags & 4) &&
        (collision_triangle_height(arg0->x, arg0->z, 0, arg2->points, &sp24) != 0)) {
        if ((sp24 <= arg1) && (arg0->y <= sp24)) {
            arg2->height = sp24;
            arg2->flags = (u8)(arg2->flags | 2);
            return 2;
        }
        return 1;
    }
    return 0;
}
typedef struct Game71820Triangle {
    s16 points[9];
} Game71820Triangle;

typedef struct Game71820CollisionState {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0xD8];
    s32 flags;
    u8 padFC[0x84];
    f32 height;
    s32 object;
    u8 pad188[4];
    Game71820Triangle triangle;
    u8 pad19E[2];
    u16 index;
} Game71820CollisionState;

s32 func_15145C90(s32);

void collision_get_actor_ground(Game71820Hit *arg0, Game71820CollisionState *arg1) {
    s32 index;
    u16 id;

    arg0->height = arg1->height;
    if (arg1->flags & 0x200000) {
        s16 x;
        s16 y;
        s16 z;

        x = arg1->x;
        y = arg1->height;
        z = arg1->z;
        arg0->points[0] = x + 1000;
        arg0->points[1] = y;
        arg0->points[2] = z + 1000;
        arg0->points[3] = x - 1000;
        arg0->points[4] = y;
        arg0->points[5] = z;
        arg0->points[6] = x + 1000;
        arg0->points[7] = y;
        arg0->points[8] = z - 1000;
    } else {
        *(Game71820Triangle *)arg0->points = arg1->triangle;
    }
    arg0->object = arg1->object;
    arg0->flags = 6;
    id = arg1->index;
    index = id - 1;
    if (id != 0) {
        s32 active;

        arg0->active = 2;
        arg0->field20 = &gPlacedObjects[index];
        if (func_15145C90(index) != 0) {
            active = 1;
        } else {
            active = 0;
        }
        arg0->flags |= active;
    } else {
        arg0->active = 1;
        arg0->field20 = NULL;
        arg0->flags |= 1;
    }
}
typedef struct Game71820HalfBlock18 { u16 h[9]; } Game71820HalfBlock18;
void func_150472C0(Game71820Hit *arg0, Game1F1F60Hit *arg1) {
    arg0->height = arg1->hit.y;
    *(Game71820HalfBlock18 *)arg0->points = *(Game71820HalfBlock18 *)arg1->surface;
    arg0->object = arg1->field_60;
    arg0->flags = ((arg1->type == 1) ? 1 : 0) | ((arg1->type == 1) ? 2 : 0) | ((arg1->type == 1) ? 4 : 0);
    arg0->active = (arg1->type == 1) ? 1 : 0;
    arg0->field20 = arg1->field_5C;
}
typedef struct Game71820Matrix {
    f32 elements[16];
} Game71820Matrix;

void matrix_identity(Game71820Matrix *);
f32 func_10026530(f32);

void func_15047390(Game71820Matrix *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    f32 x;
    f32 y;
    f32 z;
    f32 side_x;
    f32 side_y;
    f32 side_z;
    f32 len;
    f32 mag;

    matrix_identity(arg0);
    x = arg4 - arg1;
    y = arg5 - arg2;
    z = arg6 - arg3;
    mag = func_10026530((x * x) + (y * y) + (z * z));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = -1.0f / mag;
    x *= len;
    y *= len;
    z *= len;
    side_x = (arg8 * z) - (arg9 * y);
    side_y = (arg9 * x) - (arg7 * z);
    side_z = (arg7 * y) - (arg8 * x);
    mag = func_10026530((side_x * side_x) + (side_y * side_y) + (side_z * side_z));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = 1.0f / mag;
    side_x *= len;
    side_y *= len;
    side_z *= len;
    arg7 = (y * side_z) - (z * side_y);
    arg8 = (z * side_x) - (x * side_z);
    arg9 = (x * side_y) - (y * side_x);
    mag = func_10026530((arg7 * arg7) + (arg8 * arg8) + (arg9 * arg9));
    if (mag == 0.0f) {
        mag = 0.001f;
    }
    len = 1.0f / mag;
    arg7 *= len;
    arg8 *= len;
    arg9 *= len;
    arg0->elements[0] = side_x;
    arg0->elements[4] = side_y;
    arg0->elements[8] = side_z;
    arg0->elements[12] = -((arg1 * side_x) + (arg2 * side_y) + (arg3 * side_z));
    arg0->elements[1] = arg7;
    arg0->elements[5] = arg8;
    arg0->elements[9] = arg9;
    arg0->elements[13] = -((arg1 * arg7) + (arg2 * arg8) + (arg3 * arg9));
    arg0->elements[2] = x;
    arg0->elements[6] = y;
    arg0->elements[10] = z;
    arg0->elements[14] = -((arg1 * x) + (arg2 * y) + (arg3 * z));
    arg0->elements[3] = 0.0f;
    arg0->elements[7] = 0.0f;
    arg0->elements[11] = 0.0f;
    arg0->elements[15] = 1.0f;
}

void func_15047390(Game71820Matrix *, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void matrix_to_fixed(void *, s32);

void func_15047688(s32 arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, f32 arg8, f32 arg9) {
    Game71820Matrix matrix;

    func_15047390(&matrix, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    matrix_to_fixed(&matrix, arg0);
}
/* Call context: matrix_identity: unique active project prototype */
void matrix_identity(Game71820Matrix *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
void func_15047700(Game71820Matrix *, LookAt *, f32, f32, f32, f32, f32, f32, f32, f32, f32);

#define FTOFRAC8(x) ((s32)MIN(((x) * (128.0f)), 127.0f) & 0xFF)
void func_15047700(Game71820Matrix *arg0, LookAt *arg1, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    f32 len;
    f32 xLook;
    f32 yLook;
    f32 zLook;
    f32 xRight;
    f32 yRight;
    f32 zRight;

    matrix_identity(arg0);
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

    arg1->l[0].l.dir[0] = FTOFRAC8(xRight);
    arg1->l[0].l.dir[1] = FTOFRAC8(yRight);
    arg1->l[0].l.dir[2] = FTOFRAC8(zRight);
    arg1->l[1].l.dir[0] = FTOFRAC8(xUp);
    arg1->l[1].l.dir[1] = FTOFRAC8(yUp);
    arg1->l[1].l.dir[2] = FTOFRAC8(zUp);
    arg1->l[0].l.col[0] = 0;
    arg1->l[0].l.col[1] = 0;
    arg1->l[0].l.col[2] = 0;
    arg1->l[0].l.pad1 = 0;
    arg1->l[0].l.colc[0] = 0;
    arg1->l[0].l.colc[1] = 0;
    arg1->l[0].l.colc[2] = 0;
    arg1->l[0].l.pad2 = 0;
    arg1->l[1].l.col[0] = 0;
    arg1->l[1].l.col[1] = 0x80;
    arg1->l[1].l.col[2] = 0;
    arg1->l[1].l.pad1 = 0;
    arg1->l[1].l.colc[0] = 0;
    arg1->l[1].l.colc[1] = 0x80;
    arg1->l[1].l.colc[2] = 0;
    arg1->l[1].l.pad2 = 0;

    arg0->elements[0] = xRight;
    arg0->elements[4] = yRight;
    arg0->elements[8] = zRight;
    arg0->elements[12] = -(xEye * xRight + yEye * yRight + zEye * zRight);
    arg0->elements[1] = xUp;
    arg0->elements[5] = yUp;
    arg0->elements[9] = zUp;
    arg0->elements[13] = -(xEye * xUp + yEye * yUp + zEye * zUp);
    arg0->elements[2] = xLook;
    arg0->elements[6] = yLook;
    arg0->elements[10] = zLook;
    arg0->elements[14] = -(xEye * xLook + yEye * yLook + zEye * zLook);
    arg0->elements[3] = 0.0f;
    arg0->elements[7] = 0.0f;
    arg0->elements[11] = 0.0f;
    arg0->elements[15] = 1.0f;
}
void func_15047B80(s32 arg0, s32 arg1, f32 xEye, f32 yEye, f32 zEye, f32 xAt, f32 yAt, f32 zAt, f32 xUp, f32 yUp, f32 zUp) {
    Game71820Matrix matrix;

    func_15047700(&matrix, (LookAt *)arg1, xEye, yEye, zEye, xAt, yAt, zAt, xUp, yUp, zUp);
    matrix_to_fixed(&matrix, arg0);
}
