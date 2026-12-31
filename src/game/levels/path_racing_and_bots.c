#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "game_path.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/levels/path_racing_and_bots.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_reconciled_empty_stub_splits.md
 *
 * All source-unit functions are implemented.
 */

/* This unit's .data section, 0x800872A0-0x80087384 plus end-of-object padding
 * to 0x80087390, in address order. The definitions after match_items_update's
 * counter follow that function below. Other units declare gRaceEntries,
 * gEventOperandCountsPlusOne and gSceneGroupCount extern.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
RaceEntry *gRaceEntries = NULL;
/* Aligns the first bot skill table after the race entry pointer. */
s32 gBotSkillTableAlignment[] = { 0, 0, 0 };
/* Five-entry tables indexed by gBotSkill. */
f32 gBotPlayerCostScales[] = { 1.5f, 1.2f, 0.8f, 0.4f, 0.15f };
s16 gBotNodeAimThresholds[] = { -1, -1, 600, 240, 0 };
s8 gBotFireIntervalLimits[] = { 80, 70, 60, 60, 45 };
s8 gBotFireHoldLimits[] = { 10, 20, 30, 60, 45 };
s8 gBotFirstShotDelays[] = { 120, 80, 40, 10, 0 };
s8 gBotAccuracyChances[] = { 10, 20, 50, 80, 100 };
s8 gBotAimTickThresholds[] = { 30, 25, 20, 15, 15 };
f32 gBotAimRates[] = { 0.05f, 0.1f, 0.125f, 0.25f, 1.0f };
/* Unreferenced by native code. */
f32 gBotSkillFractions[] = { 0.0f, 0.025f, 0.05f, 0.075f, 0.0f };
/* Three ranges for each gBotSkill value. */
s16 gBotFireDelays[] = {
    900, 300, 80,
    600, 300, 80,
    420, 300, 80,
    360, 240, 60,
    300, 180, 60,
};

f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
f32 path_nodes_get_distance(s32 first, s32 second) {
    f32 dy;
    f32 dz;
    f32 dx;

    if ((first == 0xFF) || (second == 0xFF)) {
        return 0.0f;
    }
    dx = (f32) (gPathNodes[first].pos[0] - gPathNodes[second].pos[0]);
    dy = (f32) (gPathNodes[first].pos[1] - gPathNodes[second].pos[1]);
    dz = (f32) (gPathNodes[first].pos[2] - gPathNodes[second].pos[2]);
    return sqrtf((dx * dx) + (dy * dy) + (dz * dz));
}
void path_node_noop(void) {

}
Zone *zone_find_at_point(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

// Returns zone_find_at_point's result: v0 stays live after the jal at 0x15086CA4 and
// func_15086098 tests it at 0x1508611C and passes it on at 0x15086120.
Zone *path_node_find_zone(s32 index) {
    s32 z;

    z = gPathNodes[index].pos[2];
    return zone_find_at_point(3, 0xB, gPathNodes[index].pos[0], gPathNodes[index].pos[1], z);
}

s32 path_node_get_position(s32 index, f32 *x, f32 *y, f32 *z) {
    if ((index < 0) || (index >= gPathNodeCount)) {
        return 0;
    }
    *x = (f32) gPathNodes[index].pos[0];
    *y = (f32) gPathNodes[index].pos[1];
    *z = (f32) gPathNodes[index].pos[2];
    return 1;
}

s32 path_node_find_index_by_id(s32 id) {
    s32 i;

    for (i = 0; i < gPathNodeCount; i++) {
        if (id == gPathNodes[i].id) {
            return i;
        }
    }
    return 0xFF;
}
u8 path_nodes_group_at_height(f32);

f32 path_links_find_crossing(f32 x, f32 y, f32 z, f32 dx, f32 dz) {
    s32 group;
    s32 i;
    s32 j;
    u8 n;
    PathNode *node;
    PathNode *other;
    f32 nx;
    f32 nz;
    f32 d;
    f32 s0;
    f32 s1;
    f32 hx;
    f32 hz;
    f32 len;
    f32 t;
    f32 best;

    group = path_nodes_group_at_height(y);
    best = 100.0f;
    for (i = 0; i < gPathNodeCount; i++) {
        node = &gPathNodes[i];
        if (node->type != 1) {
            continue;
        }
        if (group != node->group) {
            continue;
        }
        for (j = 0; j < 5; j++) {
            n = node->links[j];
            if (n == 0xFF || i >= n) {
                continue;
            }
            other = &gPathNodes[n];
            if (other->type != 1) {
                continue;
            }
            nx = other->pos[2] - node->pos[2];
            nz = -(f32)(other->pos[0] - node->pos[0]);
            d = -(nz * node->pos[2] + nx * node->pos[0]);
            s0 = x * nx + z * nz + d;
            s1 = (x + dx) * nx + (z + dz) * nz + d;
            if ((s1 < 0.0f && s0 >= 0.0f) || (s0 < 0.0f && s1 >= 0.0f)) {
                if (s1 < 0.0f) {
                    s1 = -s1;
                }
                if (s0 < 0.0f) {
                    s0 = -s0;
                }
                t = s0 / (s0 + s1);
                // RULE-EXCEPTION: reuse, the swap temporary shares d's register (0x15086F4C mov.s $f0,$f12; 0x15086F5C mov.s $f14,$f0; 0x15086F6C add.s $f0,$f6,$f8 computes the second plane constant into it); a separate f32 swap local scores 725 and swapping through hx, hz, len, s0 or s1 scores 600-800
                d = nx;
                nx = -nz;
                nz = d;
                d = -(nz * node->pos[2] + nx * node->pos[0]);
                hx = t * dx + x;
                hz = t * dz + z;
                s0 = hx * nx + hz * nz + d;
                s1 = nz * other->pos[2] + nx * other->pos[0] + d;
                if (((s1 > 0.0f && s0 > 0.0f && s0 <= s1) || (s1 < 0.0f && s0 < 0.0f && s1 <= s0)) && t < best) {
                    best = t;
                }
            }
        }
    }
    if (best <= 1.0f) {
        len = sqrtf(dx * dx + dz * dz);
        // RULE-EXCEPTION: uninitialised read, the reference returns the last crossing's t, not best, and loads t's home before any store (0x15086DF8 lwc1 $f28,0x54($sp); 0x150870A0 mul.s $f0,$f0,$f28); len * best scores 2559 and initialising t = 0.0f scores 1279
        return len * t;
    }
    return -1.0f;
}

s32 path_node_find_index_by_id(s32);
u8 race_find_next_node(u8, u8, s8);
void race_entry_reset(RaceEntry *);
s32 memory_alloc(s32, s32, s32, s32);

void race_entries_create(s32 arg0, s32 arg1, s32 arg2) {
    PathNode *current;
    PathNode *candidate;
    RaceEntry *object;
    s32 priority;
    s32 index;
    u8 start;
    u8 chosen;
    u8 forward;
    u8 backward;
    u8 path[3];
    s32 length;
    u8 node;

    gRaceEntries = NULL;
    start = path_node_find_index_by_id(arg0);
    if (start == 255) {
        return;
    }
    priority = gRaceReversed * 255;
    chosen = 255;
    current = &gPathNodes[start];
    priority &= 255;
    for (index = 0; index < 5; index++) {
        node = current->links[index];
        if (node != 255) {
            candidate = &gPathNodes[node];
            if (candidate->type == 0 &&
                ((gRaceReversed == 0 && candidate->raceCode >= priority) ||
                 (gRaceReversed != 0 && priority >= candidate->raceCode))) {
                priority = candidate->raceCode & 255;
                chosen = node;
            }
        }
    }
    if (chosen != 255) {
        forward = race_find_next_node(start, chosen, 0);
        backward = race_find_next_node(chosen, start, 0);
    }
    if (chosen == 255 || backward == 255 || forward == 255) {
        return;
    }
    path[1] = chosen;
    path[2] = forward;
    length = 0;
    do {
        path[0] = path[1];
        path[1] = path[2];
        path[2] = race_find_next_node(path[0], path[1], 0);
        length++;
    } while (path[0] != start);
    gRaceExtraEntryCount = arg2;
    gRaceEntryCount = arg1;
    arg1 += arg2;
    gRaceExtraEntryMask = 0;
    gRaceEntries = (RaceEntry *)memory_alloc(arg1 * sizeof(RaceEntry), 1, 0, 0);
    index = 0;
    if (arg1 > 0) {
        do {
            object = &gRaceEntries[index];
            race_entry_reset(object);
            object->nodes[0] = backward;
            object->nodes[1] = start;
            object->nodes[2] = chosen;
            object->nodes[3] = forward;
            if (index < gRaceEntryCount) {
                object->actor = index;
            }
            object->state = index >= gPlayerCount;
            object->length = length;
            index++;
        } while (index != arg1);
    }
    gRaceNextPlace = 1;
}

typedef struct BotActorExtension {
    u8 unk_0[0x84];
    u8 computerControlled;
    u8 unk_85[0x115];
    u8 grenadeCount;
    u8 unk_19B[0xF];
    s16 attackCount;
    u8 onFire;
    u8 unk_1AD[2];
    u8 swayContactScale;
} BotActorExtension;

void bcopy(void *, void *, s32);
s32 race_entry_advance(RaceEntry *, f32);
void race_entry_get_curve(RaceEntry *, f32 *, f32 *, f32 *);
f32 math_catmull_rom(f32 *, s32, f32);
f32 math_catmull_rom_with_derivative(f32 *, s32, f32, f32 *);
s32 race_entry_give_to_script(RaceEntry *, Actor *, s32);
f32 cosf(f32);
f32 sinf(f32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void race_entry_update(s32 entryIndex, s32 stickSpeed, f32 lookaheadStep) {
    f32 startX;
    f32 startZ;
    f32 actorX;
    f32 actorZ;
    f32 dx;
    f32 dz;
    f32 plane;
    f32 distance;
    f32 magnitude;
    f32 previous;
    f32 length;
    f32 step;
    f32 scale;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    RaceEntry *entry;
    Actor *actor;
    s8 iterations;
    s8 moved;
    RaceEntry copy;
    s32 again;
    f32 inverse;
    s32 i;
    RaceEntry *entries;
    s8 order[16];
    s32 j;
    s32 sorted;
    s8 swap;
    s8 index;
    f32 score;
    f32 scores[13];

    iterations = 0;
    entries = gRaceEntries;
    if (entries != NULL) {
        entry = &entries[entryIndex];
        actor = &gActors[entry->actor];
        actorX = actor->x_position;
        actorZ = actor->z_position;
        gRaceJumpSpeedIndex = 0;
        if (entry->state == 0) {
            entry->trackSide = 0.5f;
        } else {
            // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): startX holds the clamped
            // step here, then the X coordinate on the path. 0x15087444 mul.s writes the step to $f20, a call-saved
            // register, although no call follows before its last use, so it shares a variable that lives across calls.
            // The ROM does not show which one; a separate local grows the 0x1C8 frame to 0x1D0 (score
            // 65), and sharing startZ or scale scores 35.
            startX = (entry->targetTrackSide - entry->trackSide) * 0.125f;
            if (startX > 0.06f) {
                startX = 0.06f;
            }
            if (startX < -0.06f) {
                startX = -0.06f;
            }
            entry->trackSide += startX;
        }
        previous = 10000.0f;
        scale = 0.75f;
        moved = 1;
        do {
            again = 0;
            if (moved != 0) {
                race_entry_get_curve(entry, xs, ys, zs);
                dx = xs[2] - xs[1];
                dz = zs[2] - zs[1];
                length = sqrtf(dx * dx + dz * dz);
            }
            startX = math_catmull_rom_with_derivative(xs, 0, entry->phase, &dx);
            startZ = math_catmull_rom_with_derivative(zs, 0, entry->phase, &dz);
            inverse = -1.0f / sqrtf(dx * dx + dz * dz);
            dx *= inverse;
            dz *= inverse;
            entry->directionX = dx;
            entry->directionZ = dz;
            plane = -(startX * dx + startZ * dz);
            distance = dx * actorX + dz * actorZ + plane;
            if (distance < -50.0f || distance > 50.0f) {
                magnitude = distance;
                if (distance < 0.0f) {
                    magnitude = -distance;
                }
                if (magnitude > previous) {
                    scale *= 0.5f;
                }
                previous = magnitude;
                again = 1;
                step = distance * scale / length;
                if (step < -0.5f) {
                    step = -0.5f;
                }
                if (step > 0.5f) {
                    step = 0.5f;
                }
                moved = race_entry_advance(entry, -step);
            }
            iterations++;
            if (iterations >= 11) {
                again = 0;
            }
        } while (again != 0);
        hud_set_layout_flags(0x80);
        entry->frames = entry->nextFrames;
        entry->nextFrames = gFrameTicks;
        // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): magnitude holds the absolute
        // distance in the loop, then the travelled distance here. 0x15087700 sub.s writes $f12, the register of the
        // loop value; a separate local grows the frame (548), or scores 10 with scores[] one entry shorter.
        magnitude = (actor->old_x_position * dx + dz * actor->old_z_position + plane) - distance;
        entry->speed = magnitude * 4.0f / entry->frames;
        if (entry->state != 0) {
            bcopy(entry, &copy, sizeof(copy));
            race_entry_advance(&copy, 2.0f * lookaheadStep);
            race_entry_get_curve(&copy, xs, ys, zs);
            gRaceTargetX = math_catmull_rom(xs, 0, copy.phase);
            gRaceTargetY = math_catmull_rom(ys, 0, copy.phase);
            gRaceTargetZ = math_catmull_rom(zs, 0, copy.phase);
            if (entryIndex < gRaceEntryCount) {
                f32 angle;

                if (stickSpeed == 0) {
                    angle = gActorFirstYaw * 0.01745;
                    gRaceTargetX = sinf(angle) * 300.0f + actor->x_position;
                    gRaceTargetY = actor->y_position;
                    gRaceTargetZ = cosf(angle) * 300.0f + actor->z_position;
                }
                gSpawnPaths[actor->spawnIndex][1].x = gRaceTargetX;
                gSpawnPaths[actor->spawnIndex][1].y = gRaceTargetY;
                gSpawnPaths[actor->spawnIndex][1].z = gRaceTargetZ;
                actor->stickSpeed = stickSpeed;
                if (gRaceJumpSpeedIndex == 1) {
                    actor->y_velocity = 75.0f;
                } else if (gRaceJumpSpeedIndex == 2) {
                    actor->y_velocity = 55.0f;
                } else if (gRaceJumpSpeedIndex == 3) {
                    actor->y_velocity = 65.0f;
                }
                actor->pathPointIndex = 0;
            }
        } else {
            entry->trackSide = 0.0f;
            race_entry_get_curve(entry, xs, ys, zs);
            startX = math_catmull_rom(xs, 0, entry->phase);
            startZ = math_catmull_rom(zs, 0, entry->phase);
            entry->trackSide = 1.0f;
            race_entry_get_curve(entry, xs, ys, zs);
            dx = math_catmull_rom(xs, 0, entry->phase) - startX;
            dz = math_catmull_rom(zs, 0, entry->phase) - startZ;
            distance = sqrtf(dx * dx + dz * dz);
            if (distance > 1.0f) {
                // RULE-EXCEPTION: variable reuse (ruling of 2026-12-25): distance holds the plane
                // distance in the loop, the segment length above, then its reciprocal. 0x15087A00 div.s writes $f18, the
                // register of the loop distance; a separate local for the reciprocal grows the 0x1C8
                // frame to 0x1D0, one for the length and reciprocal scores 3464.
                distance = 1.0f / distance;
                dx *= distance;
                dz *= distance;
                entry->trackSide = ((dx * actorX + dz * actorZ) - (dx * startX + dz * startZ)) * distance;
            } else {
                entry->trackSide = 0.0f;
            }
        }
        entry->stickSpeed = stickSpeed;
        gRaceCameraUpdatePending = 1;
        if (entry->state == 0 && entry->stickSpeed > 0 && !(gPlayersOutMask & (1 << entry->actor))) {
            entry->elapsed += gFrameTicks;
        }
        if (entry->state >= 2 && actor->extension->computerControlled == 0) {
            race_entry_give_to_script(entry, actor, 0xD);
        }
        if (entryIndex == 0) {
            for (i = 0; i < gRaceEntryCount; i++) {
                order[i] = i;
                scores[i] = gRaceEntries[i].steps + gRaceEntries[i].phase;
                if (gRaceEntries[i].place != 0x7F) {
                    scores[i] += 30000.0f - gRaceEntries[i].place * 1000.0f;
                }
                index = gRaceEntries[i].actor;
                if (gPlayersOutMask & (1 << index)) {
                    scores[i] -= 10000.0f;
                }
            }
            do {
                sorted = 1;
                for (i = 0; i < gRaceEntryCount - 1; i++) {
                    j = i + 1;
                    if (scores[i] < scores[j]) {
                        score = scores[i];
                        swap = order[i];
                        // RULE-EXCEPTION: statement layout (ruling of 2026-12-25): the two element copies
                        // share a line. The ROM only shows the order of the addu instructions at 0x15087C00 ($v1) and 0x15087C04
                        // ($v0); on separate lines they change places (score 30).
                        order[i] = order[j]; scores[i] = scores[j];
                        sorted = 0;
                        scores[j] = score;
                        order[j] = swap;
                    }
                }
            } while (sorted == 0);
            for (i = 0; i < gRaceEntryCount; i++) {
                gRaceEntries[order[i]].rank = i + 1;
            }
        }
    }
}
void race_camera_update_finish(RaceEntry *, void *);
void race_camera_update_path(RaceEntry *, void *, s32);

void race_update_cameras(void) {
    s32 index;
    RaceEntry *entry;
    Actor *actor;

    gRaceCameraUpdatePending = 0;
    if (gRaceEntries != NULL) {
        for (index = 0; index < gRaceEntryCount; index++) {
            entry = &gRaceEntries[index];
            actor = gActors;
            actor += entry->actor;
            if (actor->camera != NULL) {
                if (entry->state >= 2) {
                    race_camera_update_finish(entry, actor);
                } else if (entry->stickSpeed == 0) {
                    race_camera_update_path(entry, actor, 0);
                } else if (entry->cameraActive != 0) {
                    race_camera_update_path(entry, actor, 1);
                }
            }
        }
    }
}
u8 race_find_next_node(u8, u8, s8);

void race_entry_set_group(s32 arg0, s32 group) {
    RaceEntry *temp_v1;
    u8 temp_v0;

    if (gRaceEntries != NULL) {
        temp_v1 = &gRaceEntries[arg0];
        if (group != temp_v1->group) {
            if (group != 0) {
                temp_v0 = race_find_next_node((s32)temp_v1->nodes[0], temp_v1->nodes[1], 1);
                temp_v1->nodes[2] = temp_v0;
                temp_v1->nodes[3] = race_find_next_node((s32)temp_v1->nodes[1], temp_v0, 1);
            }
            temp_v1->group = (s8) group;
        }
    }
}
/* Call context: math_heading: unique active project prototype */
u16 math_heading(f32, f32, s32);

void race_entry_limit_heading(s32 arg0, Actor *arg1) {
    s32 angle;
    u16 temp_t7;
    u16 temp_t9;
    RaceEntry *temp_v0;

    if (gRaceEntries != NULL) {
        temp_v0 = &gRaceEntries[arg0];
        angle = (math_heading(temp_v0->directionZ, temp_v0->directionX, 0) + 0x4000);
        temp_t7 = angle;
        temp_t9 = temp_t7 - arg1->moveAngle;
        if (temp_t9 & 0x8000) {
            if (temp_t9 < 0xDBFF) {
                arg1->moveAngle = (u16) (temp_t7 + 0x2400);
            }
        } else if (temp_t9 >= 0x2401) {
            arg1->moveAngle = (u16) (temp_t7 - 0x2400);
        }
    }
}
/* Call context: math_heading: unique active declaration in the allowed source */

void race_entry_turn_to_middle(s32 arg0, Actor *arg1) {
    union { RaceEntry *entry; s32 angle; } value;
    s32 temp_v0;

    if (gRaceEntries != NULL) {
        value.entry = &gRaceEntries[arg0];
        temp_v0 = math_heading(value.entry->directionZ, value.entry->directionX, 0);
        if (gRaceReversed == 0) {
            if (value.entry->trackSide < 0.5f) {
                value.angle = (temp_v0 + 0x4A00) & 0xFFFF;
            } else {
                value.angle = (temp_v0 + 0x3600) & 0xFFFF;
            }
        } else {
            if (value.entry->trackSide >= 0.5f) {
                value.angle = (temp_v0 + 0x4A00) & 0xFFFF;
            } else {
                value.angle = (temp_v0 + 0x3600) & 0xFFFF;
            }
        }
        arg1->moveAngle = value.angle;
    }
}

void race_entry_set_actor(s32 arg0, s32 actor) {
    RaceEntry *entry;

    if (gRaceEntries != NULL) {
        entry = &gRaceEntries[arg0];
        entry->actor = actor;
    }
}

void race_entry_set_target_side(s32 arg0, s32 arg1) {
    RaceEntry *entry;

    if (gRaceEntries != NULL) {
        entry = &gRaceEntries[arg0];
        entry->targetTrackSide = (f32) ((f32) arg1 * 0.00390625f);
    }
}
s32 actor_find_script_command(s32, s32);

s32 race_entry_give_to_script(RaceEntry *arg0, Actor *arg1, s32 scriptKey) {
    ActorExtension *object;

    object = arg1->extension;
    if (object->deathStage != 0) {
        return 1;
    }
    if (gPlayersOutMask & (1 << (arg1 - gActors))) {
        return 1;
    }
    object->computerControlled = 1;
    arg1->interaction_state = 0xC;
    arg1->scriptKey = scriptKey;
    gActorCurrent = arg1;
    gDebugActorIndex = arg0->actor;
    arg1->scriptCommand = (ActorScriptCommand *)actor_find_script_command(0, scriptKey);
    arg1->scriptTimer = 0;
    arg1->immune = 0xFF;
    arg0->state = 2;
    return 0;
}

s32 race_entry_finish(s32 arg0, s32 scriptKey) {
    RaceEntry *entry;
    Actor *actor;
    s32 result;
    s8 state;

    result = 0;
    if (gRaceEntries == NULL) {
        return 0;
    }
    entry = &gRaceEntries[arg0];
    state = entry->state;
    actor = &gActors[entry->actor];
    if (state == 0) {
        result = race_entry_give_to_script(entry, actor, scriptKey);
    } else if (state == 1) {
        entry->state = 2;
        actor->immune = 0xFF;
    }
    entry->place = gRaceNextPlace;
    gRaceNextPlace++;
    return result;
}

s32 race_entry_get_side(u8 *arg0) {
    RaceEntry *entry;

    if (gRaceEntries == NULL) {
        return 0;
    }
    entry = &gRaceEntries[(s32) arg0];
    return (s32) (entry->trackSide * 256.0f);
}

s32 race_entry_get_progress(s32 arg0) {
    RaceEntry *temp_a0;
    s32 steps;
    s32 temp_v0;

    if (gRaceEntries == NULL) {
        return 0;
    }
    temp_a0 = &gRaceEntries[arg0];
    steps = temp_a0->steps;
    temp_v0 = steps * 0x10;
    temp_v0 += (s32) (temp_a0->phase * 16.0f);
    return temp_v0;
}
s32 race_entry_get_speed(s32 arg0) {
    RaceEntry *entry;

    if (gRaceEntries == NULL) {
        return 0;
    }
    entry = &gRaceEntries[arg0];
    return (s32) entry->speed;
}
s8 race_entry_get_lap(s32 arg0) {
    RaceEntry *entry;

    if (gRaceEntries == NULL) {
        return 0;
    }
    entry = &gRaceEntries[arg0];
    return entry->lap;
}

s32 race_entry_get_gap_by_rank(s32 arg0, s32 arg1) {
    s32 var_a0;
    RaceEntry *var_a2;
    RaceEntry *temp_v1;
    s32 var_a3;
    s32 group;

    if (gRaceEntries == NULL) {
        return 0x10;
    }
    temp_v1 = &gRaceEntries[arg0];
    group = temp_v1->rank + arg1;
    var_a3 = 0;
    if (gRaceEntryCount > 0) {
        var_a2 = gRaceEntries;
        do {
        if ((group == var_a2->rank) && (var_a3 != arg0)) {
            var_a0 = temp_v1->steps * 0x10 + (s32)(temp_v1->phase * 16.0f);
            var_a0 = (var_a0 - var_a2->steps * 0x10) - (s32)(var_a2->phase * 16.0f);
            if (var_a0 < 0) {
                var_a0 = -var_a0;
            }
            return ((u32)var_a0 << 8) | var_a3;
        }
        var_a3++;
        var_a2++;
        } while (var_a3 < gRaceEntryCount);
    }
    return 0x10;
}

void *race_entry_find_nearest_in_direction(s32 arg0, s32 arg1, f32 *arg2, s32 *arg3) {
    RaceEntry *entry;
    Actor *winner;
    f32 best;
    f32 baseline;
    f32 dz;
    f32 dx;
    f32 sign;
    f32 distance;
    f32 x;
    f32 z;
    s32 i;
    s8 group;
    s8 self;

    if (gRaceEntries == NULL) {
        return NULL;
    }
    entry = &gRaceEntries[arg0];
    if (arg1 >= 0) {
        sign = -1.0f;
    } else {
        sign = 1.0f;
    }
    // RULE-EXCEPTION: reuse, arg0 holds the own actor's address after the entry index is consumed (0x1508844C addu $a0,$t4,$t8 builds it in arg0's register); a separate actor pointer scores 20, reusing arg1 190, i 145
    arg0 = (s32)((u8 *)gActors + entry->actor * 0x32C);
    group = entry->group;
    self = ((Actor *)arg0)->owner - 1;
    // RULE-EXCEPTION: reuse, x and z hold the own actor's position here and each candidate's in the loop (0x15088450/0x150884C8 lwc1 $fv1 and 0x15088454/0x150884CC lwc1 $fa0 share registers); separate candidate locals change the frame to 0x28 and score 2373
    x = ((Actor *)arg0)->x_position;
    z = ((Actor *)arg0)->z_position;
    dx = entry->directionX * sign;
    dz = entry->directionZ * sign;
    baseline = -(dx * x + dz * z);
    winner = NULL;
    best = 10000.0f;
    for (i = 0; i < gRaceEntryCount; i++) {
        // RULE-EXCEPTION: reuse, entry moves from the caller's entry to each candidate (0x15088498 addu $v1,$t2,$t7 rebuilds it in the prologue entry's register); a separate candidate pointer scores 200
        entry = &gRaceEntries[i];
        if (self != entry->actor && (group == 0 || group == entry->group)) {
            x = ((Actor *)((u8 *)gActors + entry->actor * 0x32C))->x_position;
            z = ((Actor *)((u8 *)gActors + entry->actor * 0x32C))->z_position;
            distance = dx * x + dz * z + baseline;
            if (distance > 0.0f && distance < best) {
                best = distance;
                *arg2 = entry->trackSide;
                *arg3 = entry->group;
                winner = (Actor *)((u8 *)gActors + entry->actor * 0x32C);
            }
        }
    }
    return winner;
}

s32 race_entry_find_by_actor(s32 arg0) {
    s32 index;
    s32 i;

    index = (arg0 - (s32)gActors) / 0x32C;
    if (gRaceEntries == NULL) {
        return -1;
    }
    if (index == 0) {
        return 0;
    }
    for (i = 1; i < gRaceEntryCount + gRaceExtraEntryCount; i++) {
        if (index == gRaceEntries[i].actor) {
            return i;
        }
    }
    return -1;
}
void bcopy(void *, void *, s32);

void race_entry_copy_progress(s32 arg0, s32 arg1) {
    s32 actor;
    s32 sp20;

    if (gRaceEntries != NULL) {
        actor = gRaceEntries[arg1].actor;
        sp20 = gRaceEntries[arg1].state;
        bcopy(&gRaceEntries[arg0], &gRaceEntries[arg1], sizeof(RaceEntry));
        gRaceEntries[arg1].actor = actor;
        gRaceEntries[arg1].state = sp20;
    }
}
void race_entry_reset(RaceEntry *);

/* Keep slot addresses inline: a named offset local changes IDO stack layout. */
s32 race_entry_allocate_extra(u8 *arg0) {
    s32 var_v1;
    s32 var_v0;

    if (gRaceEntries == NULL) {
        return -1;
    }
    var_v0 = 1;
    var_v1 = 0;
    if (gRaceExtraEntryCount > 0) {
        do {
            if (!(gRaceExtraEntryMask & var_v0)) {
                gRaceExtraEntryMask |= var_v0;
                var_v1 += gRaceEntryCount;
                race_entry_reset(&gRaceEntries[var_v1]);
                gRaceEntries[var_v1].state = 1;
                gRaceEntries[var_v1].actor =
                    (s8)(((s32)arg0 - (s32)gActors) / 812);
                return var_v1;
            }
            var_v1++;
            var_v0 *= 2;
        } while (var_v1 < gRaceExtraEntryCount);
    }
    return -1;
}
s32 race_entry_find_by_actor(s32);                             /* extern */

void race_entry_free_extra(s32 arg0) {
    s32 temp_v0;

    if (gRaceEntries != NULL) {
        temp_v0 = race_entry_find_by_actor(arg0);
        gRaceEntries[temp_v0].actor = 0;
        gRaceExtraEntryMask &= ~(1 << (temp_v0 - gRaceEntryCount));
    }
}
s32 race_camera_is_at_path_end(void) {
    if (gRaceEntries == NULL) {
        return 0;
    }
    return gRaceEntries->cameraNodes[2] == 0xFF;
}
void race_entry_reset(RaceEntry *arg0) {
    arg0->nodes[0] = 0;
    arg0->nodes[1] = 0;
    arg0->nodes[2] = 0;
    arg0->nodes[3] = 0;
    arg0->highestLap = 0;
    arg0->elapsed = 0;
    arg0->previousTime = 0;
    arg0->lastTime = -1;
    arg0->group = 0;
    arg0->phase = 0.0f;
    arg0->trackSide = 0.5f;
    arg0->targetTrackSide = 0.5f;
    arg0->steps = 0;
    arg0->length = 0;
    arg0->lap = 0;
    arg0->actor = 0;
    arg0->directionX = 0.0f;
    arg0->speed = 0.0f;
    arg0->nextFrames = 2;
    arg0->state = 0;
    arg0->place = 0x7F;
    arg0->cameraActive = 0;
    arg0->directionZ = 1.0f;
}

u8 race_find_next_node(u8 previous, u8 current, s8 group) {
    u8 best;
    u8 alternate;
    s32 wanted;
    s32 i;
    PathNode *node;
    PathNode *other;

    best = 0xFF;
    alternate = 0xFF;
    if (group != 0) {
        wanted = 1;
    } else {
        wanted = 2;
    }
    node = &gPathNodes[current];
    for (i = 0; i < 5; i++) {
        if (node->links[i] != 0xFF && node->links[i] != previous) {
            other = &gPathNodes[node->links[i]];
            if (other->type == 0) {
                if (wanted != other->raceCode) {
                    if (best == 0xFF || other->raceCode != 0) {
                        best = node->links[i];
                    }
                } else {
                    alternate = node->links[i];
                }
            }
        }
    }
    if (best == 0xFF) {
        best = alternate;
    }
    return best;
}
s32 race_entry_advance(RaceEntry *entry, f32 phaseStep) {
    f32 phase;
    s16 *best;
    s32 duration;
    s32 elapsed;
    s32 oldBest;
    s32 laps;
    s32 actor;
    s32 currentLap;
    s32 changed;
    s32 total;
    s32 kind;
    s32 alternateKind;

    changed = 0;
    entry->phase += phaseStep;
    phase = entry->phase;
    if (phase < 0.0f) {
        entry->phase = phase + 1.0f;
        entry->nodes[3] = entry->nodes[2];
        entry->nodes[2] = entry->nodes[1];
        entry->nodes[1] = entry->nodes[0];
        entry->nodes[0] = race_find_next_node(entry->nodes[2], entry->nodes[1], entry->group);
        changed = -1;
    } else if (phase >= 1.0f) {
        entry->phase = phase - 1.0f;
        entry->nodes[0] = entry->nodes[1];
        entry->nodes[1] = entry->nodes[2];
        entry->nodes[2] = entry->nodes[3];
        entry->nodes[3] = race_find_next_node(entry->nodes[1], entry->nodes[2], entry->group);
        changed = 1;
        if (gRaceReversed == 0) {
            kind = gPathNodes[entry->nodes[1]].raceCode;
            if (kind == 5) {
                gRaceJumpSpeedIndex = 1;
                kind = gPathNodes[entry->nodes[1]].raceCode;
            }
            if (kind == 6) {
                gRaceJumpSpeedIndex = 2;
            }
        } else {
            alternateKind = gPathNodes[entry->nodes[1]].raceCode;
            if (alternateKind == 7) {
                gRaceJumpSpeedIndex = 1;
                alternateKind = gPathNodes[entry->nodes[1]].raceCode;
            }
            if (alternateKind == 8) {
                gRaceJumpSpeedIndex = 2;
                alternateKind = gPathNodes[entry->nodes[1]].raceCode;
            }
            if (alternateKind == 9) {
                gRaceJumpSpeedIndex = 3;
            }
        }
    }
    if (changed != 0) {
        laps = gRaceLapLimit;
        entry->steps += changed;
        actor = entry->actor;
        entry->lap = entry->steps / entry->length;
        if ((gMultiplayer != 0) && (laps < entry->lap)) {
            entry->lap = laps + 1;
        }
        currentLap = entry->lap;
        if (entry->highestLap < currentLap) {
            entry->highestLap = currentLap;
            if ((actor < gPlayerCount) && (entry->state == 0)) {
                elapsed = entry->elapsed;
                if (elapsed > 0) {
                    currentLap = entry->highestLap;
                    if (laps >= currentLap) {
                        best = &gRaceBestTimes[actor];
                        duration = elapsed - entry->previousTime;
                        if (duration >= 0x7D01) {
                            duration = 0x7D00;
                        }
                        oldBest = *best;
                        if ((oldBest <= 0) || (duration < oldBest)) {
                            *best = duration;
                        }
                        entry->lastTime = duration;
                    }
                    currentLap = entry->highestLap;
                    if (laps == currentLap) {
                        total = entry->elapsed;
                        if (total >= 0x57E41) {
                            total = 0x57E40;
                        }
                        gRaceTotalTimes[actor] = total;
                    }
                }
            }
            currentLap = entry->highestLap;
            if (laps == currentLap) {
                entry->previousTime = -entry->elapsed;
            } else if (currentLap < laps) {
                entry->previousTime = entry->elapsed;
            }
        }
    }
    return changed;
}

s32 race_entry_advance(RaceEntry *, f32);
void race_entry_get_curve(RaceEntry *, f32 *, f32 *, f32 *);
f32 math_catmull_rom(f32 *, s32, f32);
f32 math_catmull_rom_with_derivative(f32 *, s32, f32, f32 *);
f32 math_wrap_degrees(f32);

void race_place_player_on_track(Actor *arg0) {
    RaceEntry *entry;
    f32 angle;
    f32 x_derivative;
    f32 z_derivative;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    s32 rotation;
    s32 index;
    s32 i;
    u8 link;
    s32 again;
    PathNode *target;
    PathNode *node;

    index = race_entry_find_by_actor((s32)arg0);
    if (index >= 0) {
        entry = &gRaceEntries[index];
        entry->trackSide = 0.5f;
        entry->targetTrackSide = 0.5f;
        entry->phase = 0.5f;
        do {
            again = 0;
            node = &gPathNodes[entry->nodes[1]];
            for (i = 0; i < 5; i++) {
                link = node->links[i];
                if (link != 0xFF) {
                    target = &gPathNodes[link];
                    if (target->type == 4) {
                        again = target->raceCode;
                    }
                }
            }
            if (again != 0) {
                race_entry_advance(entry, 1.0f);
            }
        } while (again != 0);
        entry->phase = 0.0f;
        race_entry_get_curve(entry, xs, ys, zs);
        arg0->x_position = math_catmull_rom_with_derivative(xs, 0, entry->phase, &x_derivative);
        arg0->y_position = math_catmull_rom(ys, 0, entry->phase);
        arg0->z_position = math_catmull_rom_with_derivative(zs, 0, entry->phase, &z_derivative);
        angle = math_wrap_degrees((f32)(math_heading(entry->directionZ, entry->directionX, 0) + 0x8000) * 0.005493164f);
        arg0->yaw = angle;
        rotation = (s32)(short)(s32)(angle * 182.04445f) - 0x4000;
        arg0->facingAngle = rotation;
        arg0->targetAngle = rotation;
        arg0->moveAngle = rotation;
    }
}

void race_entry_get_curve(RaceEntry *entry, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 x_delta;
    f32 z_delta;
    s32 j;
    s32 i;
    PathNode *node;
    PathNode *target;

    for (i = 0; i != 4; i++) {
        if (entry->nodes[i] != 0xFF) {
            node = &gPathNodes[entry->nodes[i]];
            target = node;
            for (j = 0; j < 5; j++) {
                if ((node->links[j] != 0xFF) && (gPathNodes[node->links[j]].type == 4)) {
                    target = &gPathNodes[node->links[j]];
                    j = 5;
                }
            }
            x_delta = (f32) (target->pos[0] - node->pos[0]);
            z_delta = (f32) (target->pos[2] - node->pos[2]);
            arg1[i] = (x_delta * entry->trackSide) + (f32) node->pos[0];
            arg2[i] = (f32) node->pos[1];
            arg3[i] = (z_delta * entry->trackSide) + (f32) node->pos[2];
        } else {
            arg1[i] = (f32) (i << 6);
            arg2[i] = 0.0f;
            arg3[i] = 0.0f;
        }
    }
}
u8 path_node_find_link(u8 index, u8 type, u8 exclude, u8 preferredRaceCode) {
    PathNode *entry;
    PathNode *neighbor;
    u8 fallback;
    s32 i;

    fallback = 0xFF;
    if (index >= gPathNodeCount) {
        return 0xFF;
    }
    entry = &gPathNodes[index];
    for (i = 0; i < 5; i++) {
        if (entry->links[i] != 0xFF && entry->links[i] != exclude) {
            neighbor = &gPathNodes[entry->links[i]];
            if (neighbor->type == type || type == 0xFF) {
                if (neighbor->raceCode == preferredRaceCode) {
                    return entry->links[i];
                }
                fallback = entry->links[i];
            }
        }
    }
    return fallback;
}
typedef struct {
    u8 unk_0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x20];
    f32 yaw;
    u8 unk_44[0x2D4];
    u8 *camera;
} RaceCameraActor;

u8 path_node_find_link(u8, u8, u8, u8);
f32 cosf(f32);
f32 sinf(f32);
void camera_push_command(void *, s32, void *);

typedef struct {
    u8 unk_0[0x19C];
    f32 fovOffsetX;
    f32 fovOffsetY;
    f32 targetFovOffsetX;
    f32 targetFovOffsetY;
} RaceCameraFov;

void race_camera_update_finish(RaceEntry *entry, void *actor) {
    s32 i;
    s32 j;
    PathNode *node;
    CameraPacket *packet;
    f32 dx;
    f32 dz;
    f32 nextDistance;
    f32 dy;
    s32 to;
    f32 distance;
    u8 from;
    PathNode *nextNode;
    u8 previous;
    u8 first;
    u8 current;
    u8 team;
    s32 next;
    RaceCameraFov *camera;

    if (((RaceCameraActor *)actor)->camera == NULL) {
        return;
    }
    if (gMatchFlags & 0x40) {
        team = 1;
    } else {
        team = 0;
    }
    camera = (RaceCameraFov *)((RaceCameraActor *)actor)->camera;
    if (entry->state == 2) {
        for (i = 0; i < gPathNodeCount; i++) {
            node = &gPathNodes[i];
            if (node->type == 5 && node->raceCode == 2) {
                entry->cameraNode = i;
                entry->cameraNextNode = i;
                for (j = 0; j < 5; j++) {
                    if (node->links[j] != 0xFF) {
                        nextNode = &gPathNodes[node->links[j]];
                        // The ROM unrolls this five-link loop by four. IDO sizes the body by
                        // operation count, and `== 0` / `!= 0` here make it too large for that.
                        if ((!gRaceReversed && nextNode->raceCode == 3) ||
                             (gRaceReversed && nextNode->raceCode != 3)) {
                            entry->cameraNextNode = node->links[j];
                        }
                    }
                }
                i = gPathNodeCount;
            }
        }
        current = entry->cameraNextNode;
        distance = 1000000000.0f;
        previous = entry->cameraNode;
        first = current;
        do {
            node = &gPathNodes[current];
            next = path_node_find_link(current, 0xFF, previous, team);
            previous = current;
            current = next;
            dx = ((RaceCameraActor *)actor)->x - node->pos[0];
            dz = ((RaceCameraActor *)actor)->z - node->pos[2];
            nextDistance = dx * dx + dz * dz;
            if (nextDistance < distance) {
                distance = nextDistance;
                entry->cameraNode = previous;
                entry->cameraNextNode = next;
            }
        } while (current != first);
        camera_push_command(((RaceCameraActor *)actor)->camera, 5, NULL);
        entry->state = 3;
    }
    node = &gPathNodes[entry->cameraNode];
    // RULE-EXCEPTION: value-neutral cast, (s32) keeps this index in $t1 (0x15089508 lbu) and node's in $t0 (0x15089534 lbu);
    // without it the two registers swap
    nextNode = &gPathNodes[(s32)entry->cameraNextNode];
    dx = ((RaceCameraActor *)actor)->x - nextNode->pos[0];
    dz = ((RaceCameraActor *)actor)->z - nextNode->pos[2];
    nextDistance = dx * dx + dz * dz;
    dx = ((RaceCameraActor *)actor)->x - node->pos[0];
    dz = ((RaceCameraActor *)actor)->z - node->pos[2];
    distance = dx * dx + dz * dz;
    if (nextDistance < distance) {
        to = entry->cameraNextNode;
        from = entry->cameraNode;
        entry->cameraNode = to;
        entry->cameraNextNode = path_node_find_link(to, 0xFF, from, team);
        node = nextNode;
        distance = nextDistance;
        dx = ((RaceCameraActor *)actor)->x - node->pos[0];
        dz = ((RaceCameraActor *)actor)->z - node->pos[2];
    }
    packet = &entry->packet;
    dy = ((RaceCameraActor *)actor)->y - node->pos[1];
    distance = sqrtf(dy * dy + distance);
    dx /= distance;
    dy /= distance;
    dz /= distance;
    if (distance > 1000.0f) {
        distance = 1000.0f;
    }
    packet->unk_0 = 0;
    packet->unk_20 = ((RaceCameraActor *)actor)->x;
    packet->unk_24 = ((RaceCameraActor *)actor)->y;
    packet->unk_28 = ((RaceCameraActor *)actor)->z;
    packet->position.x = ((RaceCameraActor *)actor)->x - dx * distance;
    packet->position.y = ((RaceCameraActor *)actor)->y - dy * distance;
    packet->position.z = ((RaceCameraActor *)actor)->z - dz * distance;
    packet->unk_4 = 0;
    packet->unk_30 = 30.0f;
    packet->unk_34 = 30.0f;
    packet->unk_2C = 0.0f;
    camera_push_command(((RaceCameraActor *)actor)->camera, 7, packet);
    camera->fovOffsetX = 30.0f;
    camera->targetFovOffsetX = 30.0f;
    camera->fovOffsetY = 30.0f;
    camera->targetFovOffsetY = 30.0f;
}

void race_camera_update_path(RaceEntry *entry, void *actor, s32 release) {
    u8 *camera;
    s32 i;
    s32 valid;
    f32 angle;
    u8 next;
    PathNode *p;
    CameraPacket *packet = &entry->packet;
    f32 xs[4];
    f32 ys[4];
    f32 zs[4];
    f32 xs2[4];
    f32 ys2[4];
    f32 zs2[4];

    if (((RaceCameraActor *)actor)->camera == NULL) {
        return;
    }
    camera = ((RaceCameraActor *)actor)->camera;
    if (release != 0) {
        packet->blendDuration = 0x78;
        packet->returnYaw = 999.0f;
        camera_push_command(((RaceCameraActor *)actor)->camera, 0xA, packet);
        camera_push_command(((RaceCameraActor *)actor)->camera, 6, (void *)camera[0x23D]);
        entry->cameraActive = 0;
        return;
    }
    if (entry->cameraActive == 0) {
        next = gRaceReversed + 1;
        for (i = 0; i < gPathNodeCount; i++) {
            p = &gPathNodes[i];
            if (p->type == 6 && p->raceCode == next) {
                entry->cameraNodes[0] = i;
                i = gPathNodeCount;
            }
        }
        entry->cameraNodes[1] = path_node_find_link(entry->cameraNodes[0], 6, 0xFF, 0);
        entry->cameraNodes[2] = path_node_find_link(entry->cameraNodes[1], 6, entry->cameraNodes[0], 0);
        entry->cameraNodes[3] = path_node_find_link(entry->cameraNodes[2], 6, entry->cameraNodes[1], 0);
        entry->cameraX = ((RaceCameraActor *)actor)->x;
        entry->cameraY = ((RaceCameraActor *)actor)->y;
        entry->cameraZ = ((RaceCameraActor *)actor)->z;
        entry->cameraPhase = 0.0f;
        camera_push_command(((RaceCameraActor *)actor)->camera, 5, (void *)camera[0x23D]);
        entry->cameraActive = 1;
    }
    entry->cameraPhase += 0.017f * gFrameTicks;
    if (entry->cameraPhase >= 1.0f) {
        if (entry->cameraNodes[2] == 0xFF) {
            entry->cameraPhase = 1.0f;
        } else {
            entry->cameraPhase -= 1.0f;
            entry->cameraNodes[0] = entry->cameraNodes[1];
            entry->cameraNodes[1] = entry->cameraNodes[2];
            entry->cameraNodes[2] = entry->cameraNodes[3];
            entry->cameraNodes[3] = path_node_find_link(entry->cameraNodes[2], 6, entry->cameraNodes[1], 0);
        }
    }
    valid = 0;
    for (i = 0; i < 4; i++) {
        if (entry->cameraNodes[i] != 0xFF) {
            path_node_get_position(entry->cameraNodes[i], &xs[i], &ys[i], &zs[i]);
            valid = 1;
            path_node_get_position(path_node_find_link(entry->cameraNodes[i], 4, 0xFF, 0), &xs2[i], &ys2[i], &zs2[i]);
        } else if (valid == 1) {
            valid = 0;
            angle = ((RaceCameraActor *)actor)->yaw * 0.01745;
            xs[i] = entry->cameraX - sinf(angle) * 500.0f;
            ys[i] = entry->cameraY + 180.0f;
            zs[i] = entry->cameraZ - cosf(angle) * 500.0f;
            xs2[i] = entry->cameraX;
            ys2[i] = entry->cameraY + 120.0f;
            zs2[i] = entry->cameraZ;
        } else {
            xs[i] = xs[i - 1] + (xs[i - 1] - xs[i - 2]);
            ys[i] = ys[i - 1] + (ys[i - 1] - ys[i - 2]);
            zs[i] = zs[i - 1] + (zs[i - 1] - zs[i - 2]);
            xs2[i] = xs2[i - 1] + (xs2[i - 1] - xs2[i - 2]);
            ys2[i] = ys2[i - 1] + (ys2[i - 1] - ys2[i - 2]);
            zs2[i] = zs2[i - 1] + (zs2[i - 1] - zs2[i - 2]);
        }
    }
    angle = entry->cameraPhase;
    packet->position.x = math_catmull_rom(xs, 0, angle);
    packet->position.y = math_catmull_rom(ys, 0, angle);
    packet->position.z = math_catmull_rom(zs, 0, angle);
    packet->unk_20 = math_catmull_rom(xs2, 0, angle);
    packet->unk_24 = math_catmull_rom(ys2, 0, angle);
    packet->unk_28 = math_catmull_rom(zs2, 0, angle);
    packet->unk_0 = 0;
    packet->unk_4 = 0;
    packet->unk_30 = 30.0f;
    packet->unk_34 = 30.0f;
    packet->unk_2C = 0.0f;
    camera_push_command(((RaceCameraActor *)actor)->camera, 7, packet);
}

void bots_reset(void) {
    gBotTable = NULL;
}
void *task_get_script_bss(s32);
void bot_init_enemy_weights(void);

s32 bot_table_init(void) {
    f32 *aimRates;
    s32 i;
    s32 scriptKey;
    void *scriptState;

    scriptKey = gCurrentEventScriptKey;
    scriptState = task_get_script_bss(scriptKey);
    if (scriptState == NULL) return 0;
    switch (scriptKey) {
    case 0xB9:
        gBotTable = scriptState;
        break;
    case 0xB8:
        gBotTable = scriptState;
        break;
    case 0xBB:
        gBotTable = scriptState;
        break;
    case 0xBA:
        gBotTable = scriptState;
        break;
    case 0xB7:
        gBotTable = scriptState;
        break;
    case 0xBD:
        gBotTable = scriptState;
        break;
    case 0xBE:
        gBotTable = scriptState;
        break;
    default:
        gBotTable = NULL;
        return 0;
    }
    bot_init_enemy_weights();
    gBotTable->sightActorA = 0;
    gBotTable->sightActorB = 0;
    gBotTable->playerCursor = 0;
    gBotTable->actorCursor = 0;
    gBotTable->rankingCursor = 0;
    gBotTable->tableId = scriptKey;
    gBotTable->playerCostScale = gBotPlayerCostScales[gBotSkill];
    gBotTable->dangerAreaCount = 0;
    aimRates = gBotAimRates;
    for (i = 0; i < 16; i++) {
        gBotTable->sightMasks[i] = 0;
        gBotTable->aimRate[i] = aimRates[gBotSkill];
        gBotTable->aimX[i] = 0.0f;
        gBotTable->aimY[i] = 0.0f;
        gBotTable->aimZ[i] = 0.0f;
    }
    gBotTable->aimTickThreshold = gBotAimTickThresholds[gBotSkill];
    return 0;
}

f32 sinf(f32);

s32 bot_choose_visible_player(s32 player) {
    s32 *teams;
    s32 mask;
    s32 count;
    s32 index;
    s32 result;
    s32 bit;
    f32 minimum;
    f32 maximum;
    f32 best;
    f32 distance;
    f32 value;
    Actor *other;
    Actor *actor;
    f32 dx;
    f32 dz;

    teams = gBotTable->teams;
    mask = gBotTable->activeMask;
    count = gBotTable->playerCount;
    if (gBotTable->rolesOrRoutes[player] == 0) {
        minimum = 750.0f;
        maximum = 3500.0f;
    } else {
        minimum = 1500.0f;
        maximum = 8000.0f;
    }
    best = -1000000.0f;
    result = -1;
    for (index = 0; index < count; index++) {
        bit = 1 << index;
        if (teams[index] != 3 && (mask & bit) &&
            (gBotTable->sightMasks[player] & (bit << 16))) {
            other = &gActors[index];
            if (other != NULL) {
                actor = &gActors[player];
                dx = actor->x_position - other->x_position;
                dz = actor->z_position - other->z_position;
                distance = sqrtf(dx * dx + dz * dz);
            } else {
                distance = 32000.0f;
            }
            if (maximum < distance) {
                distance = maximum;
            }
            if (distance < minimum) {
                distance = minimum;
            }
            value = sinf((distance - minimum) * (6.2831855f / (maximum - minimum)) + -1.5707964f) + 1.0f;
            if (best < value) {
                best = value;
                result = index;
            }
        }
    }
    return result;
}
s32 player_get_stat(s16, s16);

s32 bot_update_enemy_ranking(void) {
    s32 i;
    s32 j;
    s32 k;
    s32 distance;
    s32 n;
    s32 dist;
    s32 team;
    s32 idx;
    s32 flags;
    s32 nearestDistance;
    s32 *health;
    s32 *playerTeams;
    s32 *pathGroups;
    s32 count;
    s32 mask;
    s32 row;
    s32 *rolesOrRoutes;
    s32 *links;
    s32 *costs;
    f32 dx;
    Actor *other;
    Actor *me;

    playerTeams = gBotTable->teams;
    mask = gBotTable->activeMask;
    count = gBotTable->playerCount;
    rolesOrRoutes = gBotTable->rolesOrRoutes;
    health = gBotTable->health;
    pathGroups = gBotTable->pathGroups;
    links = gBotTable->enemyRanking;
    costs = gBotTable->enemyCosts;
    gBotTable->rankingCursor++;
    if (gBotTable->rankingCursor == gBotTable->playerCount) {
        gBotTable->rankingCursor = 0;
    }
    idx = gBotTable->rankingCursor;
    row = idx << 4;
    if (!((1 << idx) & mask)) {
        i = 0;
        while (i < 16) {
            links[row + i] = -1;
            i++;
        }
        return 0;
    }
    n = 0;
    nearestDistance = 32000;
    team = playerTeams[idx];
    flags = gBotTable->sightMasks[idx];
    me = &gActors[idx];
    for (i = 0; i < count; i++) {
        if (health[i] > 0 && team != playerTeams[i]) {
            other = &gActors[i];
            // RULE-EXCEPTION: always-true test on &array[i], asm 1508A344 beqz $v1 tests the element address
            if (other != NULL) {
                dx = me->x_position - other->x_position;
                dist = sqrtf(dx * dx + (me->z_position - other->z_position) * (me->z_position - other->z_position));
            } else {
                dist = 32000;
            }
            distance = dist;
            if (pathGroups[idx] != pathGroups[i]) {
                dist += 500;
            }
            if ((0x10000 << i) & flags) {
                if (dist > 3000 && other->parentIndexPlusOne != 0) {
                    dist = -1;
                }
            } else {
                if (i >= gPlayerCount) {
                    dist *= 2;
                }
                if (gBotTable->tableId != 0xB8 && (rolesOrRoutes[i] == 2 || rolesOrRoutes[i] == 3)) {
                    dist = -1;
                }
            }
            if (gBotTable->tableId == 0xB7) {
                if (dist == -1) {
                    dist = distance;
                }
                if (other->carriedActor != 0) {
                    if (i >= gPlayerCount) {
                        dist *= 2;
                    }
                    dist = dist / (player_get_stat(i, 6) + 2);
                }
            }
            if (i < gPlayerCount && dist != -1) {
                dist = dist * gBotTable->playerCostScale;
            }
            if (dist >= 0) {
                j = 0;
                while (j < n && costs[row + j] < dist) {
                    j++;
                }
                for (k = n; k > j; k--) {
                    links[row + k] = links[row + k - 1];
                    costs[row + k] = costs[row + k - 1];
                }
                links[row + j] = i;
                n++;
                costs[row + j] = dist;
            }
            if (distance < nearestDistance) {
                nearestDistance = distance;
            }
        }
    }
    i = n;
    while (i < 16) {
        links[row + i] = -1;
        i++;
    }
    // RULE-EXCEPTION: always-true test on inline array nearestEnemyDistances, asm 1508A6C0 beqz $t6 tests its address
    if (gBotTable->nearestEnemyDistances) {
        gBotTable->nearestEnemyDistances[idx] = nearestDistance;
    }
    return 0;
}
s32 match_item_drop(s32, s32);
void player_set_script_key_command(s32, s32);
void player_set_pressed_buttons_command(s32, s32);
void bots_find_danger_exits(void);
s32 bot_aim_at_target(s32, s32, s32, s32, s32, s32);
f32 random_fraction(void);
s32 bot_table_update(void) {
    s32 i;
    s32 bit;
    Actor *actor;
    s32 team;
    s32 added;
    s32 node;
    s32 state;
    s32 result;
    s32 trigger;
    s32 previous;
    s32 hit;
    s32 slot;
    s32 activeMask;
    s32 seenMask;
    s32 count;
    s32 *resets;
    s32 *teams;
    s32 *deathHandled;
    s32 *targets;
    s32 *health;
    s32 *aiStates;
    s32 *aimTicks;
    s32 *fireTimers;
    s32 *stateTimers;
    s32 *aButtonTimers;
    s32 *lastAttackers;
    s32 *pathGroups;
    s32 *teamScores;
    s32 *beachTimers;
    u8 idle;
    s32 half;
    s32 index;

    result = 0;
    activeMask = gBotTable->activeMask;
    seenMask = gBotTable->seenInactiveMask;
    count = gBotTable->playerCount;
    teams = gBotTable->teams;
    deathHandled = gBotTable->deathHandled;
    targets = gBotTable->aimTargetPlusTwo;
    aiStates = gBotTable->aiStates;
    aimTicks = gBotTable->aimTicks;
    fireTimers = gBotTable->fireTimers;
    stateTimers = gBotTable->stateTimers;
    aButtonTimers = gBotTable->aButtonTimers;
    lastAttackers = gBotTable->lastAttacker;
    teamScores = gBotTable->teamScores;
    beachTimers = gBotTable->beachTimers;
    resets = gBotTable->resetFlags;
    health = gBotTable->health;
    pathGroups = gBotTable->pathGroups;
    for (i = 0; i < count; i++) {
        bit = 1 << i;
        resets[i] = 0;
        added = 0;
        if (!(activeMask & bit)) {
            if (!(seenMask & bit)) {
                added = 1;
            }
            seenMask |= bit;
        }
        if ((activeMask & bit) || added) {
            actor = &gActors[i];
            team = teams[i];
            if (team != 0 && gBotTable->tableId == 0xB9) {
                actor->zoneSetId = 1;
            }
            previous = fireTimers[i];
            // RULE-EXCEPTION: compiler-deleted, dead store; without a non-constant def uopt hoists `trigger = 0` to the targets-block head, trigger lives across calls in $s5 instead of $a2 (ref 1508AD14 or $a2,$zero,$zero) (score 415); other dead non-constant stores also score 0
            trigger = previous;
            aimTicks[i] += gFrameTicks;
            fireTimers[i] += gFrameTicks;
            stateTimers[i] -= gFrameTicks;
            if (stateTimers[i] <= 0) {
                stateTimers[i] = 0;
            }
            aButtonTimers[i] -= gFrameTicks;
            if (aButtonTimers[i] <= 0) {
                aButtonTimers[i] = 0;
            }
            beachTimers[i] -= gFrameTicks;
            if (beachTimers[i] < 0) {
                beachTimers[i] = 0;
            }
            if (aiStates[i] == 3 && (stateTimers[i] & 0x1F) >= 0x1D) {
                player_set_pressed_buttons_command(i, 0x8000);
            }
            lastAttackers[i] = gPlayerLastAttackers[i];
            gPlayerLastAttackers[i] &= 0x7F;
            // RULE-EXCEPTION: always-true test on inline array grenadeCounts, asm 1508A9DC beq $t1,$at (-0x4DC) tests its address
            if (gBotTable->grenadeCounts != NULL) {
                gBotTable->grenadeCounts[i] = actor->extension->grenade_count;
            }
            health[i] = player_get_stat(i, 4);
            pathGroups[i] = path_nodes_group_at_height(actor->y_position);
            if (health[i] == 0 || added != 0 || actor->snapUpdates != 0) {
                if (deathHandled[i] == 0) {
                    node = actor->pathNode;
                    if (node != 0xFF) {
                        gBotTable->deathNodes[i] = node;
                    } else {
                        gBotTable->deathNodes[i] = -1;
                    }
                    deathHandled[i] = 1;
                    stateTimers[i] = 0;
                    aiStates[i] = 0;
                    gBotTable->pendingResets[i] = 1;
                    gBotTable->targetActors[i] = -1;
                    teamScores[team]--;
                    slot = lastAttackers[i] & 0x7F;
                    if (slot < count && team != teams[slot]) {
                        teamScores[teams[slot]]++;
                    }
                    if (gBotTable->tableId != 0xB9) {
                        gBotTable->forcedKinds[i] = 0;
                        match_item_drop(i, 1);
                    }
                    result |= bit;
                }
            } else {
                deathHandled[i] = 0;
            }
            idle = 1;
            if (targets[i] != 0 && gBotTable->tableId != 0xB8) {
                s32 limit;

                limit = 0;
                // RULE-EXCEPTION: goto, the skip adds uopt blocks so &aimTicks[i] gets $s7 and &deathHandled[i] $s6.
                // At 1508A8A0 the reference uses addu $s7,$t8,$s0. A plain if swaps the two and scores 75.
                if (aiStates[i] == 1 || aimTicks[i] >= 0x1E) {
                    goto targeted;
                }
                state = actor->scriptKey;
                actor->scriptTarget = targets[i] - 2;
                if (state != 4 && state != 5) {
                    player_set_script_key_command(i, 4);
                }
                if (state == 4) {
                    aimTicks[i] = 0;
                }
                if (state == 5) {
                    aimTicks[i] = 0x1E;
                    gBotTable->aimRate[i] = gBotAimRates[gBotSkill];
                    gBotTable->aimX[i] = random_fraction() * 50.0f + actor->x_position;
                    gBotTable->aimY[i] = actor->y_position + 40.0f;
                    gBotTable->aimZ[i] = random_fraction() * 50.0f + actor->z_position;
                    if (targets[i] - 2 >= 2) {
                        Actor *other;

                        other = &gActors[targets[i] - 2];
                        gBotTable->aimX[i] += (other->x_position - actor->x_position) * 0.5f;
                        gBotTable->aimZ[i] += (other->z_position - actor->z_position) * 0.5f;
                    }
                }
            targeted:
                idle = 0;
                trigger = 0;
                if (gBotFireIntervalLimits[gBotSkill] < fireTimers[i]) {
                    fireTimers[i] = 0;
                    previous = -1;
                }
                if (fireTimers[i] >= 0 && previous < 0) {
                    trigger = 1;
                }
                if (gBotNodeAimThresholds[gBotSkill] != -1 && aimTicks[i] >= gBotNodeAimThresholds[gBotSkill]) {
                    limit = 1;
                }
                gBotTable->aimSide[i] += (gBotTable->wantedAimSide[i] - gBotTable->aimSide[i]) >> 2;
                gBotTable->aimDrop[i] += (gBotTable->wantedAimDrop[i] - gBotTable->aimDrop[i]) >> 2;
                if (bot_aim_at_target(i, targets[i] - 2, trigger, limit, gBotTable->aimSide[i], gBotTable->aimDrop[i]) != 0 &&
                    aiStates[i] != 1) {
                    aimTicks[i] = 0;
                }
                if (fireTimers[i] == 0) {
                    gBotTable->wantedAimSide[i] = 0;
                    gBotTable->wantedAimDrop[i] = 0;
                    if (gBotAccuracyChances[gBotSkill] < (s32)(random_fraction() * 100.0f)) {
                        if (random_fraction() > 0.5f) {
                            gBotTable->wantedAimSide[i] = -50;
                        } else {
                            gBotTable->wantedAimSide[i] = 50;
                        }
                        if (random_fraction() > 0.5f) {
                            gBotTable->wantedAimDrop[i] = 50;
                        } else {
                            gBotTable->wantedAimDrop[i] = 0;
                        }
                    }
                }
            }
            if (idle && gBotTable->tableId != 0xB8) {
                fireTimers[i] = -gBotFirstShotDelays[gBotSkill];
            }
            hit = actor->moveFlags & 0x200;
            actor->moveFlags &= ~0x200;
            if (hit || (lastAttackers[i] & 0x80)) {
                aiStates[i] = 0;
                resets[i] = 1;
            }
            if (((BotActorExtension *)actor->extension)->onFire != 0) {
                stateTimers[i] = 20;
            }
        } else {
            health[i] = 0;
            pathGroups[i] = -1;
        }
    }
    gBotTable->seenInactiveMask = seenMask;
    if (gFrameTicks != 0) {
        gBotTable->frameTime = gFrameTicks;
    } else {
        gBotTable->frameTime = 1.0f;
    }
    // RULE-EXCEPTION: always-true test on inline array exitNodes, asm 1508B00C beql $t1,$at (-0x55C) tests its address
    if (gBotTable->exitNodes != NULL) {
        bots_find_danger_exits();
    }
    if (gBotTable->tableId == 0xB9) {
        half = (s32)(gViews->right - gViews->left) >> 1;
        hud_set_primary_rgba(0xFF, 0xFF, 0xFF, 0xFF);
        for (index = 0; index <= gViewLastIndex; index++) {
            Actor *entry = &gActors[index];

            if (entry->team == 0) {
                hud_queue_layout_at((s32)(gViews[index].left + half), (s32)(gViews[index].top + 6.0f), 1, (u8 *)"%d",
                              beachTimers[index] / 60);
            }
        }
    }
    return result;
}

s16 player_get_team_kills(s32 player) {
    if (player >= gPlayerCount) {
        return 0;
    }
    return gMenuState->players[player].teamKills;
}

void player_clear_team_kills(s32 player) {
    if (player < gPlayerCount) {
        gMenuState->players[player].teamKills = 0;
    }
}
void bot_add_danger_area(f32 x, f32 y, f32 z, f32 radius) {
    s32 i;

    if (gBotTable != NULL) {
        if (gBotTable->dangerAreaCount < 8) {
            i = gBotTable->dangerAreaCount++;
            gBotTable->dangerAreas[i].x = x;
            gBotTable->dangerAreas[i].y = y;
            gBotTable->dangerAreas[i].z = z;
            gBotTable->dangerAreas[i].radiusSq = radius * radius;
        }
    }
}
typedef struct BotExitSearch {
    /* 0x00 */ f32 x;
    /* 0x04 */ f32 z;
    /* 0x08 */ f32 radiusSq;
    /* 0x0C */ f32 distSq[8];
    /* 0x2C */ s16 count;
    /* 0x2E */ u8 nodes[8];
    /* 0x36 */ u8 visited[0x20];
} BotExitSearch;

void path_find_exits_from_area(u8 nodeIndex, BotExitSearch *state) {
    PathNode *node;
    s32 i;
    u8 link;
    f32 dx;
    f32 dz;

    state->visited[nodeIndex >> 3] |= 1 << (nodeIndex & 3);
    node = &gPathNodes[nodeIndex];
    dx = (f32)node->pos[0] - state->x;
    dz = (f32)node->pos[2] - state->z;
    // RULE-EXCEPTION: reused local dz, the reference sums into dz's register (1508B34C add.s $fv1, $ft0, $ft1)
    dz = dx * dx + dz * dz;
    if (state->radiusSq < dz) {
        if (state->count < 8) {
            state->nodes[state->count] = nodeIndex;
            state->distSq[state->count] = dz;
            state->count++;
        }
    } else {
        for (i = 0; i < 5; i++) {
            if (node->links[i] != 0xFF) {
                link = node->links[i];
                if (!(state->visited[link >> 3] & (1 << (link & 3)))) {
                    path_find_exits_from_area(node->links[i], state);
                }
            }
        }
    }
}
s32 path_nodes_find_nearest(f32 x, f32 y, f32 z, s8 type, s8 group);
void bzero(void *, s32);

void bots_find_danger_exits(void) {
    s32 i;
    s32 actorIndex;
    s32 j;
    u8 closest;
    u8 searched;
    s32 group;
    s32 node;
    s32 *nodes;
    PathNode *point;
    Actor *actor;
    f32 best;
    f32 x;
    f32 y;
    f32 z;
    f32 dx;
    f32 dz;
    BotExitSearch search;
    BotDangerArea *entries;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0xa4 that no instruction touches; without this local the frame is 0x138 not 0x140 (score 229)
    f32 dy;

    nodes = gBotTable->exitNodes;
    entries = gBotTable->dangerAreas;
    for (i = 0; i < gPlayerCountWithBots; i++) {
        if (nodes[i] != -1) {
            nodes[i] = -2;
        }
    }
    for (i = 0; i < gBotTable->dangerAreaCount; i++) {
        searched = 0;
        search.radiusSq = entries[i].radiusSq;
        x = entries[i].x;
        y = entries[i].y;
        z = entries[i].z;
        for (actorIndex = gPlayerCount; actorIndex < gPlayerCountWithBots; actorIndex++) {
            actor = &gActors[actorIndex];
            dy = actor->y_position - y;
            if (dy < 200.0f && dy > -100.0f) {
                dx = actor->x_position - x;
                dz = actor->z_position - z;
                if (dx * dx + dz * dz < search.radiusSq + 100.0f) {
                    best = 100000000.0f;
                    closest = 0xFF;
                    if (searched == 0) {
                        search.count = 0;
                        group = path_nodes_group_at_height(y);
                        node = path_nodes_find_nearest(x, y, z, 0, group);
                        searched = 1;
                        if (node != -1) {
                            search.x = x;
                            search.z = z;
                            search.count = 0;
                            bzero(search.visited, 0x20);
                            path_find_exits_from_area(node, &search);
                        }
                    }
                    for (j = 0; j < search.count; j++) {
                        point = &gPathNodes[search.nodes[j]];
                        // RULE-EXCEPTION: reuse, dx/dz also hold the node deltas; separate nx/nz locals grow the frame to 0x148 (0x1508B3F8 addiu sp,sp,-320 becomes -328, score 489)
                        dx = point->pos[0] - actor->x_position;
                        dz = point->pos[2] - actor->z_position;
                        // RULE-EXCEPTION: reuse, dz holds the squared distance as in sibling path_find_exits_from_area; a separate distSq local grows the frame to 0x150 (score 13890)
                        dz = dx * dx + dz * dz;
                        if (dz < search.distSq[j] && dz < best) {
                            closest = search.nodes[j];
                            best = dz;
                        }
                    }
                    if (closest != 0xFF) {
                        point = &gPathNodes[closest];
                        if (nodes[actorIndex] != -2) {
                            gBotTable->pendingResets[actorIndex] = 1;
                        }
                        nodes[actorIndex] = point->id;
                    }
                }
            }
        }
    }
    for (i = 0; i < gPlayerCountWithBots; i++) {
        if (nodes[i] < 0) {
            nodes[i] = -1;
        }
    }
    gBotTable->dangerAreaCount = 0;
}
s32 bot_update_sight(s32, s32);

s32 bot_choose_target(void) {
    s32 mode;
    s32 count;
    s32 *targets;
    u8 *weights;
    s32 winner;
    s32 minimum;
    s32 index;
    s32 cost;
    f32 distance;
    s32 current;
    s32 end;
    s32 *active;
    s32 *neighbors;
    s32 *costs;
    s32 cursor;
    f32 value;

    mode = 1;
    count = gBotTable->playerCount;
    current = gBotTable->currentPlayer;
    active = gBotTable->health;
    neighbors = gBotTable->enemyRanking;
    costs = gBotTable->enemyCosts;
    targets = gBotTable->targetActors;
    if (count >= 9) {
        mode = 4;
    }
    bot_update_sight(0, mode);
    bot_update_enemy_ranking();
    weights = &gBotTable->enemyWeights[current * 16];
    winner = -1;
    minimum = 10000000;
    index = 0;
    if (count > 0) {
        do {
            if (active[index] > 0) {
                cost = -1;
                if (index != current) {
                    cursor = index * 16;
                    end = cursor + 16;
                    while (cursor < end && neighbors[cursor] != -1) {
                        if (neighbors[cursor] == current) {
                            cost = costs[cursor];
                            cursor = end;
                        } else {
                            cursor++;
                        }
                    }
                    if (cost != -1) {
                        value = (f32)(u32)weights[index] * 0.003921569f;
                        if (index == targets[current]) {
                            value *= 0.8f;
                        }
                        cost = (s32)((f32)cost * value);
                        if (cost < minimum) {
                            minimum = cost;
                            winner = index;
                        }
                    }
                }
            }
            index++;
        } while (index != count);
    }
    gBotTable->chosenTargets[current] = winner;
    if (winner != -1) {
        f32 dx;
        f32 dz;
        Actor *actor;
        Actor *other;

        actor = &gActors[current];
        other = &gActors[winner];
        dx = actor->x_position - other->x_position;
        dz = actor->z_position - other->z_position;
        distance = sqrtf(dx * dx + dz * dz);
        gBotTable->chosenTargetCosts[current] = (s32)distance;
    } else {
        gBotTable->chosenTargetCosts[current] = minimum;
    }
    return 0;
}

f32 random_fraction(void);

void bot_init_enemy_weights(void) {
    s32 row;
    s32 count;
    s32 index;
    s32 direction;
    s32 brightness;
    f32 scale;
    s32 baseStep;
    s32 step;
    u8 *output;
    s32 i;
    s8 used[16];

    count = gPlayerCountWithBots;
    scale = count;
    output = gBotTable->enemyWeights;
    // RULE-EXCEPTION: reuse, i holds the halved count before the loops (0x1508BC5C sra $v0,$s3,1); a separate local grows the frame 0x88 -> 0x90 and scores 1532
    i = count >> 1;
    if (i < 2) {
        i = 2;
    }
    baseStep = 0xAA / i;
    for (row = 0; row < count; row++) {
        // RULE-EXCEPTION: layout, the clear loop and its body share a line; split, sb zero,-4($v0) leaves 0x1508BCE0 for the delay slot at 0x1508BCF0 (scores 20)
        for (i = 0; i < 16; i++) used[i] = 0;
        direction = -1;
        brightness = 0x55;
        step = baseStep;
        index = random_fraction() * scale;
        if (random_fraction() > 0.5f) {
            direction = 1;
        }
        while (used[index] != 0) {
            index += direction;
            if (index < 0) {
                index = count - 1;
            }
            if (index >= count) {
                index = 0;
            }
        }
        used[index] = 1;
        for (i = 0; i < count; i++) {
            if (brightness < 0x100) {
                output[index] = brightness;
            } else {
                output[index] = 0xFF;
            }
            index++;
            if (index >= count) {
                index = 0;
            }
            brightness += step;
            if (brightness >= 0x100) {
                step = -step;
            }
        }
        output += 0x10;
    }
}

s32 bot_assign_team_targets(void) {
    s32 player;
    s32 count;
    s32 pass;
    s32 team;
    s32 *teams;
    s32 *table;
    s32 *weights;
    s32 i;
    s32 j;
    s8 assignments[16];
    s32 k;
    s32 weight;
    s32 end;
    s32 *rolesOrRoutes;
    s32 *health;
    s32 *chosenCosts;
    s32 *chosenTargets;
    s32 best;
    s32 bestIndex;

    player = gBotTable->currentPlayer;
    count = gBotTable->playerCount;
    rolesOrRoutes = gBotTable->rolesOrRoutes;
    health = gBotTable->health;
    teams = gBotTable->teams;
    chosenCosts = gBotTable->chosenTargetCosts;
    chosenTargets = gBotTable->chosenTargets;
    team = teams[player];
    table = gBotTable->enemyRanking;
    weights = gBotTable->enemyCosts;
    i = 0;
    while (i < count) {
        assignments[i++] = 0;
    }
    for (pass = 0; pass < 2; pass++) {
        for (i = 0; i < count; i++) {
            // RULE-EXCEPTION: reuse, k holds the mode flag before the row scan (0x1508C004 or a0,zero,zero / 0x1508C018 li a0,1 share the scan index's $a0); a separate flag local scores 289 (frame 0xb0 -> 0xb8); reusing end/weight instead scores 160/125
            k = 0;
            if (rolesOrRoutes[i] == 2 || rolesOrRoutes[i] == 3) {
                k = 1;
            }
            if ((k && pass == 0) || (!k && pass != 0)) {
                if (team == teams[i]) {
                    bestIndex = -1;
                    best = 10000000;
                    for (j = 0; j < count; j++) {
                        if (health[j] > 0 && team != teams[j]) {
                            weight = -1;
                            k = j * 16;
                            end = k + 16;
                            while (k < end && table[k] != -1) {
                                if (i == table[k]) {
                                    weight = weights[k];
                                    k = end;
                                } else {
                                    k++;
                                }
                            }
                            if (weight != -1) {
                                weight <<= assignments[j];
                                if (weight < best) {
                                    best = weight;
                                    bestIndex = j;
                                }
                            }
                        }
                    }
                    assignments[bestIndex]++;
                    chosenCosts[i] = best;
                    chosenTargets[i] = bestIndex;
                }
            }
        }
    }
    return 0;
}
s32 event_match_command_8_stub(s32 firstArgument) {
    return 0;
}
typedef struct BotSightExtension {
    u8 unk_0[0x75];
    u8 availableAction;
    u8 unk_76[0xE];
    u8 computerControlled;
    u8 unk_85[0x8F];
    s16 height;
} BotSightExtension;

typedef struct BotSightActor {
    s32 interactionState;
    u8 unk_4[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0x184];
    s16 boxFrontX;
    s16 boxFrontY;
    s16 boxFrontZ;
    u8 unk_1AA[0x172];
    BotSightExtension *extension;
} BotSightActor;

void *actor_find_by_spawn_index(s32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
f32 path_links_find_crossing(f32, f32, f32, f32, f32);

void bot_test_sight(s32 actorA, s32 actorB) {
    s32 blocked;
    s32 seen;
    BotSightActor *from;
    BotSightActor *to;
    s32 fromBot;
    s32 toBot;
    BotSightExtension *fromExtension;
    f32 distance;
    f32 hitX;
    f32 hitY;
    f32 hitZ;
    f32 hitDistance;
    f32 x0;
    f32 x1;
    f32 y0;
    f32 y1;
    f32 z0;
    f32 z1;

    seen = 0;
    blocked = 0;
    from = actor_find_by_spawn_index(actorA & 0xFFFF0FFF);
    to = actor_find_by_spawn_index(actorB & 0xFFFF0FFF);
    if (from != NULL && to != NULL) {
        x0 = from->x;
        z0 = from->z;
        fromExtension = from->extension;
        fromBot = fromExtension->computerControlled;
        if (fromBot) {
            y0 = from->y + fromExtension->height * 0.75f;
            if ((fromExtension->availableAction & 0x7F) == 9) {
                y0 -= 50.0f;
            }
        } else if (from->interactionState == 0x1F) {
            y0 = from->y + 80.0f;
        } else if (to->extension->computerControlled && gBotNodeAimThresholds[gBotSkill] != -1) {
            x0 = from->boxFrontX;
            y0 = from->boxFrontY;
            z0 = from->boxFrontZ;
        } else {
            y0 = from->y + 40.0f;
        }
        x1 = to->x;
        z1 = to->z;
        toBot = to->extension->computerControlled;
        if (toBot) {
            y1 = to->y + to->extension->height * 0.75f;
            if ((to->extension->availableAction & 0x7F) == 9) {
                y1 -= 50.0f;
            }
        } else if (to->interactionState == 0x1F) {
            y1 = to->y + 80.0f;
        } else if (fromBot && gBotNodeAimThresholds[gBotSkill] != -1) {
            x1 = to->boxFrontX;
            y1 = to->boxFrontY;
            z1 = to->boxFrontZ;
        } else {
            y1 = to->y + 40.0f;
        }
        distance = sqrtf((x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0) +
                         (z1 - z0) * (z1 - z0));
        if (collision_cast_ray(x0, y0, z0, x1 - x0, y1 - y0, z1 - z0, NULL, NULL, &hitX,
                          &hitY, &hitZ, &hitDistance, NULL, NULL, 0.0f) == 0) {
            blocked = 1;
        } else if (distance < hitDistance) {
            blocked = 1;
        }
        seen = blocked;
        if (blocked && path_links_find_crossing(x0, y0, z0, x1 - x0, z1 - z0) > 0.0f) {
            blocked = 0;
        }
    }
    if (blocked) {
        gBotTable->sightMasks[actorA] |= 1 << actorB;
        gBotTable->sightMasks[actorB] |= 1 << actorA;
    }
    if (seen) {
        gBotTable->sightMasks[actorA] |= 0x10000 << actorB;
        gBotTable->sightMasks[actorB] |= 0x10000 << actorA;
    }
}
s32 bot_update_sight(s32 player, s32 pairCount) {
    u8 a;
    u8 b;
    u8 team;
    s32 i;
    s32 j;
    s32 m;
    f32 ox;
    f32 oz;
    f32 dx;
    f32 dz;
    s32 count;
    s32 other;
    s32 bits;
    s8 best[4];
    f32 dist[4];
    s32 *ids;

    a = gBotTable->sightActorA;
    b = gBotTable->sightActorB;
    ids = gBotTable->teams;
    if (pairCount != 0) {
        for (i = 0; i < gPlayerCount; i++) {
            ox = gActors[i].x_position;
            // The reference copies the 0x14 load for both (0x1508C664/0x1508C668 mov.s).
            oz = gActors[i].x_position;
            for (j = 0; j < 3; j++) {
                best[j] = -1;
                dist[j] = 900000000.0f;
            }
            for (j = gPlayerCount; j < gPlayerCountWithBots; j++) {
                if (ids[i] != ids[j] && !(gBotTable->sightMasks[i] & (0x10001 << j))) {
                    dx = ox - gActors[i].x_position;
                    dz = oz - gActors[i].z_position;
                    if (i == gBotTable->targetActors[j]) {
                        dx *= 0.5f;
                        dz *= 0.5f;
                    }
                    // RULE-EXCEPTION: reuse, dx holds the squared distance (0x1508C724 add.s $fv1 sums into dx's register); a separate local grows the frame to 0xD0 and scores 1101
                    dx = dx * dx + dz * dz;
                    m = 2;
                    while (m >= 0 && dx < dist[m]) {
                        dist[m + 1] = dist[m];
                        best[m + 1] = best[m];
                        best[m] = j;
                        dist[m] = dx;
                        m--;
                    }
                }
            }
            for (j = 0; j < 3; j++) {
                if (best[j] != -1) {
                    other = best[j];
                    gBotTable->sightMasks[i] &= ~(0x10001 << other);
                    gBotTable->sightMasks[other] &= ~(0x10001 << i);
                    bot_test_sight(i, other);
                }
            }
        }
    }
    while (pairCount != 0) {
        team = gActors[a].team;
        count = 0;
        do {
            b++;
            if (b >= gPlayerCountWithBots) {
                a++;
                if (a >= gPlayerCountWithBots - 1) {
                    a = 0;
                }
                team = gActors[a].team;
                b = a + 1;
            }
            gBotTable->sightMasks[a] &= ~(0x10001 << b);
            gBotTable->sightMasks[b] &= ~(0x10001 << a);
            bits = (1 << a) | (1 << b);
            count++;
        } while (count < 64 && ((gPlayersOutMask & bits) ||
                                team == gActors[b].team));
        bot_test_sight(a, b);
        pairCount--;
    }
    gBotTable->sightActorA = a;
    gBotTable->sightActorB = b;
    return gBotTable->sightMasks[player];
}

s32 bot_get_next_index(void) {
    s8 current;
    s32 found;
    s32 scanned;
    Actor *actor;
    ActorExtension *object;

    scanned = 0;
    found = -1;
    current = gBotTable->actorCursor;
    do {
        current += 1;
        if (current >= gPlayerCountWithBots) {
            current = 0;
        }
        actor = &gActors[current];
        if (actor->interaction_state != 0) {
            object = actor->extension;
            if (object != 0 && object->computerControlled != 0 &&
                !(gPlayersOutMask & (1 << current))) {
                scanned = gPlayerCountWithBots;
                found = current;
            }
        }
        scanned += 1;
    } while (scanned < gPlayerCountWithBots);
    gBotTable->actorCursor = current;
    return found;
}

s8 bot_get_next_player(void) {
    gBotTable->playerCursor++;
    if (gBotTable->playerCursor >= gPlayerCount) {
        gBotTable->playerCursor = 0;
    }
    return gBotTable->playerCursor;
}
typedef struct BotAimExtension {
    u8 unk_00[0x78];
    u8 currentAction;
    u8 unk_79[0xC];
    s8 stickX;
    s8 stickY;
    u8 unk_87[3];
    u16 heldButtons;
    s16 pressedButtons;
    s8 heldButtonsTicks;
    s8 pressedButtonsTicks;
    f32 pitch;
    u8 unk_94[0xAC];
    f32 viewOriginY;
    u8 unk_144[0x28];
    f32 viewAngles[2];
    f32 viewAngleTargets[2];
} BotAimExtension;

typedef struct BotAimTarget {
    s32 interactionState;
    u8 unk_04[0x10];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_20[0xC];
    f32 previousX;
    u8 unk_30[4];
    f32 previousZ;
    u8 unk_38[0x16C];
    s16 boxFrontX;
    s16 boxFrontY;
    s16 boxFrontZ;
} BotAimTarget;

f32 sinf(f32);
void math_wrap_degrees_in_place(f32 *);
void aimed_stream_send_speed(Actor *, f32);
f32 math_wrap_degrees(f32);

s32 bot_aim_at_target(s32 player, s32 targetIndex, s32 trigger, s32 aimAtNode, s32 offsetSide, s32 offsetDrop) {
    BotAimTarget *target;
    f32 amount;
    f32 dx;
    f32 dy;
    f32 dz;
    f32 speed;
    f32 wanted;
    f32 current;
    f32 yawDiff;
    f32 pitchDiff;
    f32 tilt;
    f32 dist;
    f32 side;
    f32 yaw;
    f32 *out;
    f32 aspect;
    f32 height;
    s32 held;
    s32 headAim;
    s32 mode;
    f32 rise;
    f32 pitch;
    s32 kind;
    s32 hasVehicle;
    s32 turned;
    Camera *vehicle;
    Actor *actor;

    headAim = 1;
    turned = 0;
    actor = &gActors[player];
    aspect = gViews->baseFovY / gViews->baseFovX;
    if (targetIndex != -1) {
        vehicle = actor->camera;
        if (vehicle != NULL) {
            hasVehicle = 1;
        } else {
            hasVehicle = 0;
        }
        kind = actor->extension->currentAction;
        if (kind == 9 || kind == 0x38 || kind == 0x15) {
            hasVehicle = 0;
        }
        target = actor_find_by_spawn_index(targetIndex & 0xFFFF0FFF);
        if (target == NULL) {
            return 1;
        }
        held = 0;
        mode = 0;
        if (kind == 0x24 || kind == 0x18 || kind == 0x23 || kind == 0x41) {
            held = 1;
        } else if (kind == 9) {
            mode = 1;
        } else if (kind == 0x15 || kind == 0x1B || kind == 3) {
            mode = 1;
            if (kind != 0x1B) {
                mode = 3;
            }
            headAim = 0;
        } else if (kind == 0x38) {
            mode = 2;
        }
        if (kind == 3) {
            aimAtNode = 0;
        }
        height = 40.0f;
        if (target->interactionState == 0x1F) {
            aimAtNode = 0;
            height = 80.0f;
        }
        dx = 0.0f;
        dz = 0.0f;
        if (gBotTable->tableId == 0xB9 || gBotSkill >= 3) {
            switch (actor->extension->currentAction) {
            case 0x18:
            case 0x41:
                amount = 0.016f;
                break;
            case 0x14:
            case 0x3F:
                amount = 0.024767801f;
                break;
            case 0x1B:
                amount = 0.016f;
                break;
            case 0x16:
                amount = 0.032f;
                break;
            default:
                amount = 0.0f;
                break;
            }
            if (amount != 0.0f) {
                dx = target->x - actor->x_position;
                dz = target->z - actor->z_position;
                dy = target->y - actor->y_position;
                amount = sqrtf(dx * dx + dy * dy + dz * dz) * amount / gBotTable->frameTime;
                dx = (target->x - target->previousX) * amount;
                dz = (target->z - target->previousZ) * amount;
            }
        }
        if (aimAtNode == 0) {
            dx = target->x + dx - gBotTable->aimX[player];
            dz = target->z + dz - gBotTable->aimZ[player];
        } else {
            dx = target->boxFrontX + dx - gBotTable->aimX[player];
            dz = target->boxFrontZ + dz - gBotTable->aimZ[player];
        }
        speed = gBotTable->aimRate[player] * gFrameTicks;
        if (kind == 3) {
            speed = 1.0f;
            offsetDrop = 0;
            offsetSide = 0;
        }
        if (speed > 1.0f) {
            speed = 1.0f;
        }
        gBotTable->aimX[player] += dx * speed;
        gBotTable->aimZ[player] += dz * speed;
        dx = gBotTable->aimX[player] - actor->x_position;
        dz = gBotTable->aimZ[player] - actor->z_position;
        dist = sqrtf(dx * dx + dz * dz);
        if (dist < 1.0f) {
            dist = 1.0f;
        } else {
            f32 oldDx;

            if ((dist < 100.0f || kind == 3) && offsetDrop != 0) {
                offsetDrop = 0;
                if (offsetSide == 0) {
                    offsetSide = 50;
                }
            }
            side = offsetSide;
            if (kind == 9) {
                side *= 1.25f;
            }
            side /= dist;
            oldDx = dx;
            dx -= dz * side;
            dz += oldDx * side;
        }
        wanted = (u32)math_heading(dx, -dz, 0) * 0.005493164f;
        if (kind != 3) {
            current = ((BotAimExtension *)actor->extension)->viewAngles[0];
        } else {
            current = actor->yaw - 90.0f;
        }
        wanted = math_wrap_degrees(wanted);
        current = math_wrap_degrees(current);
        yawDiff = math_wrap_degrees(current - wanted);
        if (yawDiff > 180.0f) {
            // RULE-EXCEPTION: operand order, 0x1508D0AC add.s $fv1,$ft1,$fv0 adds to a loaded -360.0; `-= 360.0f` scores 2483 and `+= -360.0f` scores 10
            yawDiff = -360.0f + yawDiff;
        }
        if (yawDiff > 45.0f || yawDiff < -45.0f) {
            turned = 1;
        }
        if (aimAtNode == 0) {
            rise = target->y + height - offsetDrop - gBotTable->aimY[player];
        } else {
            rise = (f32)target->boxFrontY - offsetDrop - gBotTable->aimY[player];
        }
        gBotTable->aimY[player] += rise * speed;
        // RULE-EXCEPTION: reuse, rise holds both height offsets (0x1508D128 and 0x1508D15C sub.s $fa1 use the argument register of 0x1508D1A8); passing the second one directly scores 1305
        rise = ((BotAimExtension *)actor->extension)->viewOriginY - gBotTable->aimY[player];
        wanted = (u32)math_heading(dist, rise, 0) * 0.005493164f;
        // RULE-EXCEPTION: reuse, current holds the pitch heading here as it held the yaw heading above (0x1508D1F4 lwc1 $fa1,0x170($t6) takes the same register); a separate local scores 4322
        current = ((BotAimExtension *)actor->extension)->viewAngles[1];
        while (wanted > 180.0f) {
            wanted -= 360.0f;
        }
        while (current > 180.0f) {
            current -= 360.0f;
        }
        pitchDiff = math_wrap_degrees(current - wanted);
        while (pitchDiff > 180.0f) {
            pitchDiff -= 360.0f;
        }
        yaw = yawDiff * 8.0f;
        pitch = pitchDiff * 8.0f;
        if (yaw < -90.0f) {
            yaw = -90.0f;
        }
        if (yaw > 90.0f) {
            yaw = 90.0f;
        }
        if (pitch < -30.0f) {
            pitch = -30.0f;
        }
        if (pitch > 30.0f) {
            pitch = 30.0f;
        }
        // RULE-EXCEPTION: reuse, amount holds a second scaled length (0x1508D36C sqrt.s, 0x1508D370 mul.s); the frame has 29 homes, 0x9C($sp) to 0x2C($sp), and a separate local is a 30th that moves the spills at 0x24($sp) and 0x1C($sp) (scores 112 at best); reusing dy, side, rise, pitchDiff or current instead also scores 0
        amount = sqrtf(yaw * yaw + pitch * pitch) * 1.5f;
        tilt = amount - 20.0f;
        if (amount < 20.0f) {
            tilt = 0.0f;
        }
        // RULE-EXCEPTION: operand order, 0x1508D394 add.s $ft5,$ft1,$ft5 adds to a loaded -80.0; `-= 80.0f` scores 205 and `+= -80.0f` scores 10
        tilt = -80.0f + tilt;
        if (kind == 3) {
            tilt = 35.0f;
            pitch = 0.0f;
        }
        if (headAim) {
            out = &((BotAimExtension *)actor->extension)->pitch;
            ((BotAimExtension *)actor->extension)->viewAngles[0] -= yawDiff;
            ((BotAimExtension *)actor->extension)->viewAngles[1] = wanted;
            math_wrap_degrees_in_place(((BotAimExtension *)actor->extension)->viewAngles);
            ((BotAimExtension *)actor->extension)->viewAngleTargets[0] =
                ((BotAimExtension *)actor->extension)->viewAngles[0];
            ((BotAimExtension *)actor->extension)->viewAngleTargets[1] =
                ((BotAimExtension *)actor->extension)->viewAngles[1];
            ((BotAimExtension *)actor->extension)->stickX = 0;
            ((BotAimExtension *)actor->extension)->stickY = 0;
        } else if (hasVehicle) {
            out = &vehicle->targetFovOffsetX;
            vehicle->controller->stick_x = yaw;
            vehicle->controller->stick_y = -pitch;
        } else {
            out = &((BotAimExtension *)actor->extension)->pitch;
            ((BotAimExtension *)actor->extension)->stickX = yaw;
            ((BotAimExtension *)actor->extension)->stickY = -pitch;
        }
        if (mode != 0) {
            if (kind == 0x1B) {
                if (tilt < -50.0f && (gBotTable->sightMasks[player] & (0x10001 << targetIndex))) {
                    ((BotAimExtension *)actor->extension)->heldButtons |= 0x2000;
                    actor->extension->heldButtonsTicks = 2;
                }
            } else if (kind == 3) {
                f32 rate;

                rate = (dist - 136.0f) / 664.0f;
                if (rate < 0.0f) {
                    rate = 0.0f;
                }
                rate = sinf((gDisplayTicks & 0x3F) * 0.09815625f) * 0.175f + rate;
                if (rate > 1.0f) {
                    rate = 1.0f;
                }
                rate = rate * 0.025690002f + 0.017241f;
                ((BotAimExtension *)actor->extension)->stickY = 0;
                ((BotAimExtension *)actor->extension)->stickX = 0;
                actor->moveAngle -= (s32)(yaw * 16.0f);
                actor->facingAngle = actor->moveAngle;
                actor->yaw = (s16)(actor->facingAngle + 0x4000) * 0.005493164f;
                aimed_stream_send_speed(actor, rate);
            } else if (gBotTable->fireTimers[player] >= 0) {
                ((BotAimExtension *)actor->extension)->heldButtons = 0x2000;
                if (mode == 1) {
                    actor->extension->heldButtonsTicks = 2;
                    if (gBotFireHoldLimits[gBotSkill] < gBotTable->fireTimers[player]) {
                        ((BotAimExtension *)actor->extension)->heldButtons &= ~0x2000;
                        actor->extension->heldButtonsTicks = 0;
                    }
                } else if (mode == 2) {
                    if (trigger != 0) {
                        actor->extension->heldButtonsTicks = 10;
                    } else {
                        ((BotAimExtension *)actor->extension)->heldButtons &= ~0x2000;
                    }
                } else {
                    actor->extension->heldButtonsTicks = 2;
                }
            }
        } else if (trigger != 0) {
            if (held) {
                ((BotAimExtension *)actor->extension)->pressedButtons = 0;
                ((BotAimExtension *)actor->extension)->heldButtons = 0;
            } else {
                ((BotAimExtension *)actor->extension)->pressedButtons = 0x2000;
                actor->extension->pressedButtonsTicks = 1;
            }
        } else if (held) {
            if (vehicle != NULL) {
                vehicle->controller->button |= 0x2000;
            }
            ((BotAimExtension *)actor->extension)->heldButtons = 0x2000;
            actor->extension->heldButtonsTicks = 2;
        }
        ((BotAimExtension *)actor->extension)->heldButtons |= 0x10;
        actor->extension->heldButtonsTicks = 1;
        *out += (tilt - *out) * 0.125f;
        if (hasVehicle) {
            vehicle->targetFovOffsetY = vehicle->targetFovOffsetX * aspect;
        }
        if (vehicle != NULL) {
            vehicle->controller->button |= 0x10;
        }
    }
    return turned;
}
typedef struct BotFireExtension {
    u8 unk_0[0x129];
    s8 targetIndex;
    s8 aimError;
} BotFireExtension;

void player_run_script_command(s32, s32, s32);
f32 random_fraction(void);

// RULE-EXCEPTION: falling off the end, s32 matches the event_match_and_spring.c caller prototype and the reference leaves $v0 unset after 0x1508D9AC; return 0 at the end scores 610
s32 bot_update_fire(s32 player) {
    s32 *targets;
    s32 *timers;
    s32 index;
    Actor *other;
    f32 dx;
    f32 dz;
    f32 dist;
    s32 range;
    s16 limit;
    Actor *self;

    targets = gBotTable->targetActors;
    timers = gBotTable->fireTimers;
    self = &gActors[player];
    ((BotFireExtension *)self->extension)->targetIndex = targets[player];
    index = targets[player];
    if (index < 0) {
        return 0;
    }
    other = &gActors[index];
    dx = other->x_position - self->x_position;
    dz = other->z_position - self->z_position;
    dist = sqrtf(dx * dx + dz * dz);
    if (5000.0f < dist) {
        range = 0;
    } else if (dist > 2000.0f) {
        range = 1;
    } else {
        range = 2;
    }
    // RULE-EXCEPTION: once-used copy, limit takes $v1 for lh v1 at 0x1508D950 (and lui v1 at 0x1508D888); the inline lookup scores 584 (first diff 0x1508D854 lui a3)
    limit = gBotFireDelays[gBotSkill * 3 + range];
    if (limit < timers[player]) {
        timers[player] = 0;
        if (gBotTable->sightMasks[player] & (0x10000 << targets[player])) {
            player_run_script_command(player, 0x61, 0x2000);
        }
    }
    if (timers[player] == 0) {
        ((BotFireExtension *)self->extension)->aimError = 0;
        if (gBotAccuracyChances[gBotSkill] < (s32)(random_fraction() * 100.0f)) {
            ((BotFireExtension *)self->extension)->aimError = 1;
        }
    }
}
// RULE-EXCEPTION: falling off the end, s32 matches the event_match_and_spring.c caller prototype and the reference leaves $v0 unset; void moves or $v0,$a0,$zero (0x1508DA94) into the blez delay slot (scores 290)
s32 match_items_init(void) {
    s32 *first = gBotTable->heldItems;
    s32 *second = gBotTable->itemOwners;
    s32 *third = gBotTable->forcedKinds;
    s32 *fourth = gBotTable->itemTimers;
    s32 *fifth = gBotTable->itemPlaces;
    s32 *sixth = gBotTable->dropTimers;
    s32 i;

    for (i = 0; i < gBotTable->playerCount; i++) {
        first[i] = -1;
    }
    for (i = 0; i < gBotTable->itemCount; i++) {
        second[i] = -1;
        third[i] = 0;
        fifth[i] = -1;
        fourth[i] = 1;
        sixth[i] = 0;
    }
}
s32 match_item_drop(s32 player, s32 dropMode) {
    Actor *actor;
    s32 current;
    s32 value;

    if (gBotTable == NULL) {
        return 0;
    }
    current = gBotTable->heldItems[player];
    if (current >= 0) {
        if (dropMode < 0) {
            return 1;
        }
        gBotTable->heldItems[player] = -1;
        if (!(gBotTable->itemFlags[current] & 2)) {
            gBotTable->itemOwners[current] = -1;
            gBotTable->itemPlaces[current] = -1;
            actor = &gActors[player];
            value = gBotTable->itemReturnTime;
            if (dropMode == 1) {
                gBotTable->dropTimers[current] = 300;
                gBotTable->dropX[current] = actor->x_position;
                gBotTable->dropY[current] = actor->y_position + 50.0f;
                gBotTable->dropZ[current] = actor->z_position;
                value = 4;
            }
            gBotTable->itemTimers[current] = value;
        }
    }
    return 0;
}
typedef struct MatchItemExtension {
    u8 unk_0[0x75];
    u8 availableAction;
    u8 unk_76[2];
    s8 currentAction;
    u8 unk_79[0xA1];
    u8 actionStage;
    u8 unk_11B[0xD];
    u8 matchItemFlags;
    u8 unk_129[3];
    s16 matchItemCharge;
    u8 unk_12E[0x6C];
    u8 grenadeCount;
    u8 grenadeThrowStage;
} MatchItemExtension;

typedef struct MatchItemMarker {
    u8 unk_0[0x10];
    s16 x;
    s16 y;
    s16 z;
    u8 unk_16[0x58];
    s8 disabled;
    u8 unk_6F[0x11];
    s32 ownerPlusOne;
} MatchItemMarker;

void actor_start_pulsing_tint(Actor *, s32, s32, s32, s32, s32);
void actor_end_pulsing_tint(Actor *);
void attachment_destroy(ActorAttachment *, s32);
s32 actor_collect_attachments(Actor *, ActorAttachment **);
void actor_remove(Actor *, s32);
void player_force_context_action(s32, s32, s32, s32);
s32 actor_add_attachment_set(Actor *, s32, f32, s32);
s32 player_action_get_attachment(s32);
void beam_effect_send_owner_event(Actor *);

/* Per-frame multiplayer update: refreshes each player's carried-item effects, then
 * the item markers' delay, respawn and pickup timers. */
s32 match_items_update(void) {
    s32 target;
    s32 i;
    // prev is unsigned: with s32 the k loop below no longer reloads i on each pass (lw $t8,0x110($sp) at 0x1508E1C4; score 1840)
    u32 prev;
    s32 next;
    s32 sound;
    s32 effect;
    s32 count;
    s32 j;
    s32 item;
    f32 x;
    f32 y;
    f32 z;
    MatchItemMarker *marker;
    s32 value;
    s32 node;
    s32 *assigned;
    s32 *markers;
    s32 *owners;
    s32 *carried;
    s32 *timers;
    s32 *spawned;
    s32 *items;
    s32 *flags;
    s32 *fixed;
    s32 *delays;
    s32 *posX;
    s32 *posY;
    s32 *posZ;
    ActorAttachment *list[10];
    Actor *actor;
    Actor *other;
    s32 k;
    s32 n;
    static s8 sMatchItemAttachmentCursor = 0;

    assigned = gBotTable->heldItems;
    markers = gBotTable->itemObjects;
    owners = gBotTable->itemOwners;
    carried = gBotTable->forcedKinds;
    timers = gBotTable->itemTimers;
    spawned = gBotTable->itemPlaces;
    items = gBotTable->itemKinds;
    flags = gBotTable->itemFlags;
    fixed = gBotTable->fixedItemPlaces;
    delays = gBotTable->dropTimers;
    posX = gBotTable->dropX;
    posY = gBotTable->dropY;
    posZ = gBotTable->dropZ;
    for (i = 0; i < gBotTable->playerCount; i++) {
        actor = &gActors[i];
        if (gBotTable->tableId == 0xB9 && actor->team != 0) {
            continue;
        }
        prev = actor->extension->availableAction & 0x7F;
        next = carried[i];
        if (actor->extension->grenadeThrowStage >= 5) {
            next = 0x3A;
        } else if (actor->extension->grenadeThrowStage > 0) {
            next = 0x26;
        }
        if (next == 0) {
            if (assigned[i] != -1) {
                next = items[assigned[i]];
            } else {
                next = gBotTable->defaultKind;
            }
        } else if (next == 0x457) {
            next = 0;
        }
        if (gBotTable->tableId == 0xB8) {
            prev = actor->extension->matchItemFlags & ~0x20;
        }
        if (next != prev) {
            sound = player_action_get_attachment(prev);
            if (sound != -1) {
                sound &= ~0x1000;
                player_run_script_command(i, 0x4C, sound);
                if (sound == 0x1D) {
                    player_run_script_command(i, 0x4C, 0x1E);
                }
                actor->extension->actionStage = 0;
            }
            effect = player_action_get_attachment(next);
            if (effect > 0x1000) {
                effect &= ~0x1000;
                player_run_script_command(i, 0x4B, effect);
            }
            if (gBotTable->tableId == 0xB8) {
                if (prev == 0x80) {
                    actor_end_pulsing_tint(actor);
                    actor->immune = 0;
                }
                actor->extension->matchItemFlags = next;
                if (next == 1) {
                    ((MatchItemExtension *)actor->extension)->matchItemCharge = 600;
                } else if (next == 0x80) {
                    ((MatchItemExtension *)actor->extension)->matchItemCharge = 1800;
                    actor_start_pulsing_tint(actor, 0, 0, 0xFF, 0xBF, 4);
                } else if (next == 0x10) {
                    ((MatchItemExtension *)actor->extension)->matchItemCharge = 3;
                }
            } else {
                player_force_context_action(i, 1, next, 0);
                if (next == 0 && prev != 3) {
                    ((MatchItemExtension *)actor->extension)->currentAction = 0;
                }
                if (prev == 0x20) {
                    player_run_script_command(i, 0x45, 4);
                }
                if (next == 0x20) {
                    player_run_script_command(i, 0x45, 3);
                }
            }
        }
        if (sMatchItemAttachmentCursor == i && gBotTable->tableId != 0xB8) {
            s32 found;

            sound = player_action_get_attachment(next);
            found = 0;
            count = actor_collect_attachments(actor, list);
            if (count == 0 && actor->extension->actionStage == 2 && sound != 0x55 && sound != 0x2E) {
                actor_add_attachment_set(actor, sound, 1.0f, 0);
                if (sound == 0x1D) {
                    actor_add_attachment_set(actor, 0x1E, 1.0f, 0);
                }
            }
            if (count != 0 && next != 0x20) {
                if (sound != -1) {
                    sound &= ~0x1000;
                    for (j = 0; j < count; j++) {
                        if ((list[j]->id != 0x1E || sound != 0x1D) && sound != list[j]->id &&
                            list[j]->id != 0x2A && list[j]->id != 0x22 && list[j]->id != 0x2D &&
                            list[j]->id != 0x72 && list[j]->id != 0x73 && list[j]->id != 0x76 &&
                            list[j]->id != 0x77 && list[j]->id != 0x78 && list[j]->id != 7) {
                            attachment_destroy(list[j], 0);
                            actor->extension->actionStage = 0;
                        } else if (sound == list[j]->id) {
                            found = 1;
                        }
                    }
                    if (!found && actor->extension->actionStage == 2 && sound != 0x55 && sound != 0x2E) {
                        actor_add_attachment_set(actor, sound, 1.0f, 0);
                        if (sound == 0x1D) {
                            actor_add_attachment_set(actor, 0x1E, 1.0f, 0);
                        }
                    }
                } else {
                    for (j = 0; j < count; j++) {
                        if (list[j]->id != 0x2A && list[j]->id != 0x22 && list[j]->id != 0x2C &&
                            list[j]->id != 0x64 && list[j]->id != 0x2D && list[j]->id != 0x72 &&
                            list[j]->id != 0x73 && list[j]->id != 0x76 && list[j]->id != 0x77 &&
                            list[j]->id != 0x78 && list[j]->id != 7) {
                            attachment_destroy(list[j], 0);
                            actor->extension->actionStage = 0;
                        }
                    }
                }
            }
            if (sound != 0x55) {
                for (k = gBotTable->playerCount; k < 25; k++) {
                    other = &gActors[k];
                    // RULE-EXCEPTION: interchangeable, split skips keep found in $s5 and actor in $s6; one && condition scores 415 (other splits also score 0)
                    if (other->interaction_state == 0) {
                        continue;
                    }
                    if (other->parentIndexPlusOne != i + 1) {
                        continue;
                    }
                    if (other->id != 0x6E) {
                        continue;
                    }
                    beam_effect_send_owner_event(other);
                    actor_remove(other, 0);
                    break;
                }
            }
        }
    }
    sMatchItemAttachmentCursor++;
    if (sMatchItemAttachmentCursor >= gBotTable->playerCount) {
        sMatchItemAttachmentCursor = 0;
    }
    for (i = 0; i < gBotTable->itemCount; i++) {
        marker = placed_object_find_by_id(markers[i]);
        if (marker == NULL) {
            continue;
        }
        if (delays[i] != 0) {
            delays[i] -= gFrameTicks;
            if (delays[i] <= 0) {
                timers[i] = 4;
                delays[i] = 0;
            }
        }
        if (timers[i] > 0) {
            timers[i] -= gFrameTicks;
            if (timers[i] <= 0) {
                timers[i] = 0;
                marker->disabled = 0;
                if (delays[i] != 0) {
                    marker->x = posX[i];
                    marker->y = posY[i];
                    marker->z = posZ[i];
                } else if (!(flags[i] & 4)) {
                    if (flags[i] & 1) {
                        // RULE-EXCEPTION: reuse, x holds the node count in the out-parameter's home, swc1 0xF0($sp) at 0x1508E384; a separate local scores 1422
                        x = gBotTable->itemPlaceCount;
                        do {
                            value = random_fraction() * 0.99999f * x;
                            for (n = 0; n < gBotTable->itemPlaceCount; n++) {
                                if (value == spawned[n]) {
                                    value = -1;
                                    n = 1000;
                                }
                            }
                        } while (value == -1);
                    } else {
                        value = fixed[i];
                    }
                    spawned[i] = value;
                    node = path_node_find_index_by_id(gBotTable->itemPlaceNodes[value]);
                    if (node != -1) {
                        path_node_get_position(node, &x, &y, &z);
                        marker->x = x;
                        // RULE-EXCEPTION: value-neutral cast, addiu $t9,$t8,0x3C at 0x1508E45C is an integer add; y + 60 scores 1335, (s32)y + 60 scores 710
                        marker->y = (s16)y + 60;
                        marker->z = z;
                    }
                }
            }
        } else if (timers[i] == 0) {
            target = marker->ownerPlusOne - 1;
            if (target != -1) {
                marker->ownerPlusOne = 0;
                if (items[i] == 0x8AE) {
                    gActors[target].extension->grenade_count += 3;
                    if (gActors[target].extension->grenade_count >= 7) {
                        gActors[target].extension->grenade_count = 6;
                    }
                    timers[i] = gBotTable->itemReturnTime;
                } else {
                    match_item_drop(target, 0);
                    if (flags[i] & 2) {
                        timers[i] = gBotTable->itemReturnTime;
                    } else {
                        timers[i] = -1;
                        owners[i] = target | 0x2000;
                        spawned[i] = -1;
                    }
                    delays[i] = 0;
                    assigned[target] = i;
                    gBotTable->pendingResets[target] = 1;
                }
                if (gBotTable->tableId == 0xB9) {
                    ((MatchItemExtension *)gActors[target].extension)->matchItemCharge = 600;
                }
                if (gBotTable->tableId == 0xB8) {
                    u8 current;

                    // RULE-EXCEPTION: once-used copy, current takes $a0 for lbu $a0,0x128($v0) at 0x1508E628; the direct field compare scores 60
                    // RULE-EXCEPTION: frame, item owns the untouched home at 0xF4($sp); reading items[i] directly swaps the compare operands (score 20; 178 without the local)
                    item = items[i];
                    current = gActors[target].extension->matchItemFlags;
                    if (item == current) {
                        if (item == 1) {
                            ((MatchItemExtension *)gActors[target].extension)->matchItemCharge = 600;
                        } else if (item == 0x80) {
                            ((MatchItemExtension *)gActors[target].extension)->matchItemCharge = 1800;
                        } else if (item == 0x10) {
                            ((MatchItemExtension *)gActors[target].extension)->matchItemCharge = 3;
                        }
                    }
                }
            }
        }
    }
}
/* Aligns the event tables after the attachment cursor. */
s32 gEventTableAlignment[] = { 0, 0, 0 };
/* Byte lengths for zero through four halfwords. The interpreter reads only the next table. */
u8 gEventHalfwordByteCounts[] = { 0, 2, 4, 6, 8 };
/* Read by event_script_interpreter (event_script_run). */
u8 gEventOperandCountsPlusOne[] = {
    1, 4, 4, 4, 4, 4, 3, 3,
    3, 4, 4, 4, 4, 4, 3, 2,
    3, 3, 4, 4, 4, 4, 4, 4,
    2, 2, 2, 2, 1, 4, 4, 0,
};
/* Aligns the scene group count after the operand table. */
s32 gSceneGroupCountAlignment[] = { 0, 0 };
s32 gSceneGroupCount = 0;
void match_items_noop(void) {

}
s32 bot_get_action_range(s32 action) {
    switch (action) {
    case 0x3F:
        return 0x708;
    case 0x14:
        return 0xC80;
    case 0x22:
        return 0x1F4;
    case 0x23:
        return 0x2710;
    case 0x16:
        return 0x186A0;
    case 0x15:
        return 0x1F4;
    case 0x21:
        return 0x1F4;
    case 0x24:
        return 0x186A0;
    case 0x19:
    case 0x40:
        return 0x1F4;
    case 0x9:
        return 0x1388;
    case 0x38:
        return 0x1388;
    case 0x18:
    case 0x41:
        return 0x186A0;
    case 0x3:
        return 0x2EE;
    case 0x37:
        return 0x5DC;
    default:
        return 0x186A0;
    }
}
s32 player_action_get_attachment(s32 action) {
    if (gBotTable->tableId != 0xB8) {
        switch (action) {                             /* switch 1 */
        case 0x14:                                  /* switch 1 */
            return 0x28;
        case 0x3F:                                  /* switch 1 */
            return 0x2F;
        case 0x22:                                  /* switch 1 */
            return 0x56;
        case 0x23:                                  /* switch 1 */
            return 0x16;
        case 0x16:                                  /* switch 1 */
            return 0x24;
        case 0x15:                                  /* switch 1 */
            return 0x4B;
        case 0x21:                                  /* switch 1 */
            return 0x58;
        case 0x24:                                  /* switch 1 */
            return 0x63;
        case 0x19:                                  /* switch 1 */
            return 0x57;
        case 0x40:                                  /* switch 1 */
            return 0x21;
        case 0x9:                                   /* switch 1 */
            return 0x1D;
        case 0x38:                                  /* switch 1 */
            return 0x7B;
        case 0x39:                                  /* switch 1 */
            return 0x82;
        case 0x37:                                  /* switch 1 */
            return 0x85;
        case 0x18:                                  /* switch 1 */
            return 0x55;
        case 0x41:                                  /* switch 1 */
            return 0x2E;
        case 0x25:                                  /* switch 1 */
            return 0x1060;
        default:                                    /* switch 1 */
            return -1;
        }
    } else {
        switch (action) {                             /* switch 2; irregular */
        case 8:                                     /* switch 2 */
            return -1;
        case 1:                                     /* switch 2 */
            return 0x105C;
        case 16:                                    /* switch 2 */
            return 0x1019;
        case 2:                                     /* switch 2 */
            return 0x1059;
        default:                                    /* switch 2 */
            return -1;
        }
    }
}
void player_set_stat(s16, s16, s32);
void actors_swap(Actor *, Actor *);

/* Resource returned by task_get_script_bss for the current scene: per-slot actor links. */
typedef struct RaptorPlayerSlots {
    u8 unk_0[0x24B8];
    s32 playerRefs[9];
    s32 playerIndices[9];
} RaptorPlayerSlots;

s32 player_take_over_bot(s32 player, s32 bot) {
    Actor *actor;
    s32 savedAttackCount;
    RaptorPlayerSlots *links;
    // RULE-EXCEPTION: frame, the reference reserves a home at 0x40 that no instruction touches; without this local the frame is 0x48 not 0x50 (score 138)
    Actor *linkedActor;
    u8 linkedIndex;

    if (gPlayersOutAlpha[player] >= 0x33) {
        if (!(gPlayersOutFading & (1 << player))) {
            actor = &gActors[player];
            gPlayersOutFading |= 1 << player;
            gPlayersOutMask &= ~(1 << player);
            gPlayersOutMask |= 1 << bot;
            player_set_stat(player, 2, player_get_stat(bot, 3));
            player_set_stat(bot, 2, 0);
            if (gBotTable->seenInactiveMask != 0) {
                gBotTable->seenInactiveMask &= ~(1 << player);
                gBotTable->seenInactiveMask |= 1 << bot;
            }
            // RULE-EXCEPTION: always-true test on inline array pathGroups, asm 1508E9A0 beqz $t8 tests its address
            if (gBotTable->pathGroups) {
                gBotTable->pathGroups[player] = gBotTable->pathGroups[bot];
            }
            // RULE-EXCEPTION: always-true test on inline array health, asm 1508E9D0 beqz $t7 tests its address
            if (gBotTable->health) {
                gBotTable->health[player] = gBotTable->health[bot];
            }
            // RULE-EXCEPTION: always-true test on inline array lastAttacker, asm 1508E9F0 beqz $t6 tests its address
            if (gBotTable->lastAttacker) {
                gBotTable->lastAttacker[player] = gBotTable->lastAttacker[bot];
            }
            // RULE-EXCEPTION: always-true test on inline array heldItems, asm 1508EA0C beqz $t8 tests its address
            if (gBotTable->heldItems) {
                gBotTable->heldItems[player] = gBotTable->heldItems[bot];
                if (gBotTable->heldItems[player] >= 0) {
                    gBotTable->itemOwners[gBotTable->heldItems[player]] = player;
                }
            }
            gBotTable->sightMasks[player] = gBotTable->sightMasks[bot];
            savedAttackCount = actor->extension->attackCount;
            actors_swap(&gActors[bot], actor);
            if (gLevel == LEVEL_WMP_RAPTOR && actor->carriedActor >= 0x64) {
                linkedIndex = actor->carriedActor - 0x64;
                links = task_get_script_bss(gCurrentEventScriptKey);
                if (links != NULL) {
                    s32 index = actor - gActors;
                    s32 slot;

                    linkedActor = &gActors[linkedIndex];
                    slot = linkedActor->unique_id - 0x14;

                    links->playerRefs[slot] = index | 0x2000;
                    links->playerIndices[slot] = index;
                }
            }
            actor->extension->computerControlled = 0;
            actor->immune = 0x5A;
            actor->extension->attackCount = savedAttackCount;
            ((BotActorExtension *)actor->extension)->swayContactScale = 0x40;
            camera_place_on_actor(actor->camera, actor);
            gPlayersAlive++;
        }
    }
    return 0;
}
s32 event_script_command(s32, s32, s32, ...);

void player_run_script_command(s32 player, s32 command, s32 value) {
    u8 spawnIndex;

    spawnIndex = (&gActorFirstSpawnIndex)[player * 0x32C];
    event_script_command(1, spawnIndex | 0x2000, command, value);
}
void player_set_script_key_command(s32 player, s32 key) {
    u8 spawnIndex;

    spawnIndex = (&gActorFirstSpawnIndex)[player * 0x32C];
    event_script_command(1, spawnIndex | 0x2000, 0x14, key);
}
void player_set_pressed_buttons_command(s32 player, s32 buttons) {
    u8 spawnIndex;

    spawnIndex = (&gActorFirstSpawnIndex)[player * 0x32C];
    event_script_command(1, spawnIndex | 0x2000, 0x61, buttons);
}

typedef struct SceneGroupRecord {
    u16 unk_0;
    u16 count;
    s32 unk_4;
    u16 entries[8];
} SceneGroupRecord;

s32 scene_group_find_other_member(u16 kind, u16 index, u16 otherKind) {
    u32 i;
    u32 j;
    u32 k;
    u16 key;

    key = (kind << 12) + index;
    for (i = 0; i < gSceneGroupCount; i++) {
        for (j = 0; j < ((SceneGroupRecord *)gSceneGroups)[i].count; j++) {
            if (key == ((SceneGroupRecord *)gSceneGroups)[i].entries[j]) {
                for (k = 0; k < ((SceneGroupRecord *)gSceneGroups)[i].count; k++) {
                    if (otherKind == (((SceneGroupRecord *)gSceneGroups)[i].entries[k] >> 12) && k != j) {
                        return ((SceneGroupRecord *)gSceneGroups)[i].entries[k] & 0xFFF;
                    }
                }
                return -1;
            }
        }
    }
    return -1;
}

void scene_group_clear_header(u32 groupIndex) {
    s32 offset;

    if (groupIndex < (u32) gSceneGroupCount) {
        offset = groupIndex * 0x18;
        *(s16 *)((u8 *)gSceneGroups + offset + 2) = 0;
        *(s32 *)((u8 *)gSceneGroups + offset + 4) = 0;
        *(s16 *)((u8 *)gSceneGroups + offset) = 0;
    }
}
void target_point_remove(s32);
void placed_object_remove(u32);


void scene_group_remove_by_member(u16 kind, u16 index) {
    u32 i;
    u32 j;
    s32 operand;
    u16 key;

    key = (kind << 12) + index;
    for (i = 0; i < gSceneGroupCount; i++) {
        for (j = 0; j < ((SceneGroupRecord *)gSceneGroups)[i].count; j++) {
            if (((SceneGroupRecord *)gSceneGroups)[i].entries[j] == key) {
                for (j = 0; j < ((SceneGroupRecord *)gSceneGroups)[i].count; j++) {
                    operand = ((SceneGroupRecord *)gSceneGroups)[i].entries[j] & 0xFFF;
                    switch (((SceneGroupRecord *)gSceneGroups)[i].entries[j] >> 12) {
                    case 2:
                        placed_object_remove(operand);
                        break;
                    case 3:
                        target_point_remove(operand);
                        break;
                    }
                }
                scene_group_clear_header(i);
                return;
            }
        }
    }
}
