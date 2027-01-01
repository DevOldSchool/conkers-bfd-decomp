#include "types.h"
#include "game_functions.h"
#include "game_render_view.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/actors/actor_spawning_and_shots.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_core_state_groups.md
 */

typedef struct ActorCombatExtension {
    u8 unk_0[0x56];
    u8 unk_56;
    u8 unk_57[0x2D];
    u8 computerControlled;
    u8 unk_85[0x115];
    u8 grenadeCount;
    u8 unk_19B[0xF];
    s16 attackCount;
    u8 onFire;
    u8 unk_1AD;
    u8 ammoCount;
    u8 swayContactScale;
    s8 lastTeamRespawnIndex;
    u8 unk_1B1[7];
    f32 turretPitch;
} ActorCombatExtension;

typedef struct GameAEB40Blend {
    f32 unk_00;
    f32 unk_04;
    u8 unk_08;
    u8 unk_09;
} GameAEB40Blend;

void bzero(void *, s32);
s32 collision_cast_ray(f32, f32, f32, f32, f32, f32, void *, s16 *, f32 *, f32 *, f32 *, f32 *, s32 *, void *, f32);
s32 shot_intersect_joint_spheres(Actor *, void *, void *, void *, void *, void *, f32 *, s32 *, s32 *, s32 *, void *);
s32 shot_intersect_actor_ellipsoid(void *arg0, void *arg1, Actor *arg2, s32 arg3, s32 arg4, f32 *arg5, f32 *arg6);

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ShotRayVector;

typedef struct {
    Actor *actor;
    f32 dist;
    ShotRayVector hit;
    ShotRayVector normal;
    ShotRayVector point;
    ShotRayVector start;
    ShotRayVector end;
    s16 surface[9];
    u16 joint;
    u8 priority;
    u8 type;
    u8 sphereIndex;
    u8 unk_5B;
    PlacedObject *placedObject;
    s32 surfaceFlags;
} ShotRayHit;

void shot_cast_ray(Actor *shooter, f32 originX, f32 originY, f32 originZ, f32 dirX, f32 dirY, f32 dirZ,
                   ShotRayHit *result, f32 maxDistance, s32 skipWorld, s32 skipActors, s32 skipJointSpheres,
                   s8 filterIndex, s32 filterArg, s32 excludedActors) {
    f32 sp124;
    f32 worldX;
    f32 worldY;
    f32 worldZ;
    f32 dist;
    f32 secondDistance;
    s32 priority;
    s32 joint;
    s32 sp104;
    s32 localOffset;
    Actor *actor;
    s32 i;
    s32 best;
    s32 self;
    s32 r;
    u8 map[0x1C];
    ShotRayVector hit;
    ShotRayVector point;
    ShotRayVector normal;
    ShotRayVector start;
    ShotRayVector end;
    s32 sphereIndex;
    s32 placedIndex;

    start.x = originX;
    start.y = originY;
    start.z = originZ;
    end.x = dirX;
    end.y = dirY;
    end.z = dirZ;
    result->dist = -1.0f;
    result->actor = NULL;
    result->type = 0;
    result->start = start;
    best = -1;
    result->end = end;
    result->placedObject = NULL;
    result->surfaceFlags = 0;
    if (maxDistance == 0.0f) {
        maxDistance = 9999999.0f;
    }
    if (shooter != NULL) {
        self = shooter->owner - 1;
    } else {
        self = -1;
    }
    bzero(map, 0x19);
    for (i = 0; i < 0x19; i++) {
        actor = &gActors[i];
        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->parentIndexPlusOne != 0) {
            map[actor->parentIndexPlusOne - 1] = i + 1;
        }
    }
    if (skipWorld == 0 &&
         collision_cast_ray(originX, originY, originZ, dirX, dirY, dirZ, &sp124, result->surface, &worldX, &worldY, &worldZ, &dist, &placedIndex, &result->surfaceFlags, 0.0f) != 0 && dist < maxDistance) {
        result->dist = dist;
        result->type = 1;
        result->hit.x = worldX;
        result->hit.y = worldY;
        result->hit.z = worldZ;
        result->point = result->hit;
        if (placedIndex != -1) {
            result->placedObject = &gPlacedObjects[placedIndex];
        } else {
            result->placedObject = NULL;
        }
    }
    if (skipActors != 0) {
        return;
    }
    for (i = 0; i != 0x19; i++) {
        if ((1 << i) & excludedActors) {
            continue;
        }
        if (self == i) {
            continue;
        }
        actor = &gActors[i];
        if (actor->interaction_state == 0) {
            continue;
        }
        if (actor->drawType == 3) {
            continue;
        }
        if (actor == shooter) {
            continue;
        }
        if (!(actor->noShoveFlags & 0x40)) {
            continue;
        }
        if (filterIndex != -1 && gShotFilterCallbacks[filterIndex](actor, shooter, filterArg) == 0) {
            continue;
        }
        if (skipJointSpheres == 0) {
            r = shot_intersect_joint_spheres(actor, &start, &end, &hit, &point, &normal, &dist, &sphereIndex,
                                             &joint, &priority, &localOffset);
            if (r > 0 && dist < maxDistance && (result->dist == -1.0f || dist < result->dist) && best != map[i]) {
                result->dist = dist;
                result->actor = actor;
                best = i + 1;
                result->priority = priority;
                result->joint = joint;
                result->hit = hit;
                result->normal = normal;
                result->sphereIndex = sphereIndex;
                result->point = point;
                result->type = 3;
            }
            if (r != -1) {
                continue;
            }
        }
        if (shot_intersect_actor_ellipsoid(&start, &end, actor, (s32)&hit, (s32)&point, &dist, &secondDistance) != 0 && dist < maxDistance && (result->dist == -1.0f || dist < result->dist) && best != map[i]) {
            result->dist = dist;
            result->actor = actor;
            best = i + 1;
            result->hit = hit;
            result->point = point;
            result->type = 2;
        }
    }
}
s32 ray_intersect_sphere(void *, void *, Vec3f *, f32, Vec3f *, Vec3f *, f32 *, f32 *);
s32 vector_normalize(void *, void *, f32 *, f32 *);

s32 shot_intersect_actor_ellipsoid(void *rayOrigin, void *rayDirection, Actor *actor,
                   s32 outHit, s32 outSecondPoint, f32 *outDistance, f32 *outSecondDistance) {
    f32 world[3];

    world[0] = actor->x_position;
    world[1] = actor->y_position + (f32)actor->hitCenterY;
    world[2] = actor->z_position;
    {
        f32 origin[3];
        f32 direction[3];
        f32 center[3];
        f32 scale = actor->hitRadiusOverHeight;
        f32 inverse = actor->hitHeightOverRadius;

        origin[0] = ((f32 *)rayOrigin)[0];
        origin[1] = ((f32 *)rayOrigin)[1] * scale;
        origin[2] = ((f32 *)rayOrigin)[2];
        direction[0] = ((f32 *)rayDirection)[0];
        direction[1] = ((f32 *)rayDirection)[1] * scale;
        direction[2] = ((f32 *)rayDirection)[2];
        if (vector_normalize(direction, direction, NULL, NULL) == 0) {
            return 0;
        }
        center[0] = world[0];
        center[1] = world[1] * scale;
        center[2] = world[2];
        if (ray_intersect_sphere(origin, direction, (Vec3f *)center, (f32)actor->hitRadius,
                           (Vec3f *)outHit, (Vec3f *)outSecondPoint, outDistance, outSecondDistance) == 0) {
            return 0;
        }
        ((f32 *)outHit)[1] *= inverse;
        ((f32 *)outSecondPoint)[1] *= inverse;
        {
            f32 delta[3];

            delta[0] = ((f32 *)outHit)[0] - ((f32 *)rayOrigin)[0];
            delta[1] = ((f32 *)outHit)[1] - ((f32 *)rayOrigin)[1];
            delta[2] = ((f32 *)outHit)[2] - ((f32 *)rayOrigin)[2];
            *outDistance = vector_length(delta);
            delta[0] = ((f32 *)outSecondPoint)[0] - ((f32 *)rayOrigin)[0];
            delta[1] = ((f32 *)outSecondPoint)[1] - ((f32 *)rayOrigin)[1];
            delta[2] = ((f32 *)outSecondPoint)[2] - ((f32 *)rayOrigin)[2];
            *outSecondDistance = vector_length(delta);
        }
    }
    return 1;
}
void actor_hide_parts_by_hit_priority(void *, s32);

void actor_apply_shot_part_damage(Actor *actor, u16 priority, u8 distant) {
    if (gMultiplayer == 0) {
        if (actor->health != 0) {
            actor->health = 7;
        }
        if ((distant == 0) || (priority != 0xA)) {
            actor_hide_parts_by_hit_priority(actor, priority);
        }
    }
}
void actor_shot_part_hit_noop(f32, f32, f32, s32);
void actor_dispatch_projectile_effect(void *, s32, s32);
void explosion_create_with_particle_streams(void *, void *, f32 *, u8, s32);
s32 tank_factory_test_shot_segment(Vec3f *, f32 *, void *);
void shot_create_surface_impact(void *, f32 *, void *, s32, u8, s32);
void vector_to_yaw_pitch(void *, f32 *, f32 *);
void spark_trail_burst_create_large(void *, u8, s32, void *);
void shot_create_spark_flash(u8, s32);
void actor_hide_head(void *);
void actor_play_voice_sound(s32, void *);
void actor_play_sound(s32, void *);
void actor_create_head_burst(void *, u8, s32);
void actor_create_hit_effects(void *, void *, void *, void *, u8, s32);
void explosion_create_with_particle_spread(void *, u8, s32);
s32 actor_take_hit(void *, s32, u16, s32);

s32 shot_apply_hit(Actor *shooter, ShotRayHit *shot, u32 attackIndex) {
    s32 attackMove;
    f32 yaw;
    f32 pitch;
    u8 collide;
    Actor *actor;
    s32 effect2;
    s32 alive;
    s32 far;

    collide = 1;
    if (shooter->extension != NULL) {
        shooter->extension->attackCount++;
    }
    if (shot->type == 0) {
        return 0;
    }
    if (shot->type == 1) {
        s32 effect;

        switch (attackIndex) {
        case 18:
            effect = 4;
            break;
        case 6:
            effect = 0;
            break;
        case 2:
            effect = 1;
            break;
        case 7:
            effect = 5;
            break;
        case 11:
            effect = 3;
            break;
        case 12:
            effect = 2;
            break;
        case 13:
            effect = -1;
            explosion_create_with_particle_streams(shot->surface, &shot->hit, &shot->end.x, 0xFF, 1);
            break;
        case 5:
            if (gLevel == LEVEL_W2_TANK_FACTORY) {
                u8 result[12];
                Vec3f near;
                Vec3f farPoint;

                near.x = shot->hit.x + shot->end.x * 5.0f;
                near.y = shot->hit.y + shot->end.y * 5.0f;
                near.z = shot->hit.z + shot->end.z * 5.0f;
                farPoint.x = shot->hit.x - shot->end.x * 5.0f;
                farPoint.y = shot->hit.y - shot->end.y * 5.0f;
                farPoint.z = shot->hit.z - shot->end.z * 5.0f;
                tank_factory_test_shot_segment(&near, &farPoint.x, result);
            }
        case 9:
        case 10:
            effect = -1;
            actor_shot_part_hit_noop(shot->hit.x, shot->hit.y, shot->hit.z, shooter->owner);
            actor_dispatch_projectile_effect(shooter, 2, 0);
            break;
        default:
            effect = 5;
            break;
        }
        if (effect != -1) {
            shot_create_surface_impact(&shot->hit, &shot->end.x, shot->surface, effect & 0xFF, 0xFF, 1);
        }
        return 1;
    }
    actor = shot->actor;
    if (attackIndex == 5 || attackIndex == 9 || attackIndex == 10) {
        actor_dispatch_projectile_effect(shooter, 3, 0);
    }
    if (actor->health == 0) {
        alive = 1;
    } else {
        alive = 0;
    }
    if ((actor->immune != 0 || actor->stunned != 0) && alive == 0) {
        return 2;
    }
    far = 0;
    attackMove = gThrownObjectMoves[attackIndex];
    if (attackIndex == 7 && gLevel == LEVEL_WMP_BEACH) {
        attackMove = 0x27;
    }
    vector_to_yaw_pitch(&shot->end, &yaw, &pitch);
    if (shot->type == 2) {
        if (actor->id == 0x94) {
            collide = 0;
            spark_trail_burst_create_large(&shot->hit, 0xFF, 1, (void *)attackIndex);
            shot_create_spark_flash(0xFF, 1);
        }
    } else if (shot->type == 3) {
        if (gMultiplayer == 0 && (actor->id == 0x9F || actor->id == 0xA0) && shot->dist > 1000.0f) {
            far = 1;
        }
        if (shot->priority == 10 && (actor->extension == NULL ||
             ((ActorCombatExtension *)actor->extension)->unk_1AD == 0) && far == 0) {
            if (attackIndex != 2 && attackIndex != 0x12 && attackIndex != 0xB && attackIndex != 0xC) {
                actor_hide_head(actor);
                if (actor->extension != NULL) {
                    ((ActorCombatExtension *)actor->extension)->unk_1AD = 1;
                }
                if (actor->id == 0x80 && shot->sphereIndex == 0 && shot->normal.y < shot->hit.y - 5.5f) {
                    actor_play_voice_sound((random_u32() & 7) + 0x2E3, actor);
                }
                actor_create_head_burst(actor, 0xFF, 1);
                attackMove = 0x20;
                if ((actor->id == 0x9F || actor->id == 0xA0) && actor->unk2EC != 0) {
                    attackMove = 0x3D;
                }
                actor_play_sound(0xAA, actor);
            } else {
                actor_play_sound(0x107, actor);
            }
            if (attackIndex != 0xB && attackIndex != 0xC && actor->health != 0) {
                actor->health = 1;
            }
        } else if (actor->id == 0x9F || actor->id == 0xA0) {
            actor_apply_shot_part_damage(actor, shot->priority, far);
        }
        switch (attackIndex) {
        case 2:
            effect2 = 0x2A;
            break;
        case 18:
            effect2 = 0x22;
            break;
        case 12:
            effect2 = 0x6B;
            break;
        case 11:
            effect2 = 0x6D;
            break;
        default:
            effect2 = 0;
            break;
        }
        if (effect2 != 0 && actor->health < 2) {
            Actor spawn;

            spawn.x_position = shot->hit.x;
            spawn.y_position = shot->hit.y;
            spawn.z_position = shot->hit.z;
            spawn.pitch = pitch;
            spawn.yaw = yaw + 180.0f;
            spawn.roll = 0.0f;
            spawn.xz_scale = actor->xz_scale;
            spawn.y_scale = actor->y_scale;
            attachment_create_from_actor_transform(&spawn, actor, effect2, shot->joint, 1, 0);
            if (shot->priority == 10) {
                attackMove = 0x20;
            }
        }
    }
    if (collide) {
        actor_create_hit_effects(shot->actor, &shot->hit, &shot->point, &shot->end, 0xFF, 1);
    }
    if (gThrowExplosionMove == &gThrownObjectMoves[attackIndex]) {
        explosion_create_with_particle_spread(&shot->hit, 0xFF, 1);
    }
    if (alive == 0) {
        actor_take_hit(actor, attackMove | 0x80000, (yaw - 90.0f) * 182.04445f, shooter - gActors);
    }
    return 2;
}
s32 view_test_box(void *, void *, f32, f32, f32, f32, f32, f32);
s32 actor_spawn(SpawnRecord *, s32, s32, s32, s32);

s32 spawns_try_record(s32 index, s32 arg1) {
    f32 radiusSquared;
    s32 i;
    u8 flags;
    u8 mode;
    u8 allowed;
    u8 blocked;
    f32 dx;
    f32 dz;

    if (gSpawnStates[index] != 0) {
        return 0;
    }
    if (gSpawnRecords[index].inactive == 1) {
        return 0;
    }
    if (gSpawnRecords[index].x == 0x7FFF) {
        return 0;
    }
    if (gSpawnDelays[index]) {
        gSpawnDelays[index] = (gFrameSteps >= gSpawnDelays[index]) ? 0 : gSpawnDelays[index] - gFrameSteps;
        return 0;
    }
    flags = gSpawnRecords[index].spawnFlags;
    if (index >= 5) {
        mode = flags & 6;
        if (mode != 0) {
            if (mode == 2) {
                radiusSquared = 422500.0f;
            } else if (mode == 4) {
                radiusSquared = 1690000.0f;
            } else {
                radiusSquared = 7562500.0f;
            }
            blocked = 1;
            for (i = 0; i < gPlayerCountWithBots; i++) {
                if (gActors[i].interaction_state == 0) {
                    continue;
                }
                if (gActors[i].playerIndex == 0xFF) {
                    continue;
                }
                if ((1 << gActors[i].playerIndex) & gPlayerState.playerMask) {
                    dx = gActors[i].x_position - gSpawnRecords[index].x;
                    dz = gActors[i].z_position - gSpawnRecords[index].z;
                    // RULE-EXCEPTION: in-place update, the reference squares dx and dz in their own registers (0x150827C8 mul.s $f0,$f0,$f0); dx * dx + dz * dz scores 30
                    dx *= dx;
                    dz *= dz;
                    if (dx + dz <= radiusSquared) {
                        blocked = 0;
                        break;
                    }
                }
            }
            if (blocked) {
                return 0;
            }
        }
    }
    if (flags & 8) {
        allowed = 1;
        for (i = 0; i <= gViewLastIndex; i++) {
            if (view_test_box(&gViews[i], gViewMatricesFloat + i * 0x40, gSpawnRecords[index].x,
                              gSpawnRecords[index].y + 150, gSpawnRecords[index].z, 150.0f, 150.0f,
                              20000.0f) != 0) {
                allowed = 0;
            }
        }
        if (allowed == 0) {
            return 0;
        }
    }
    return actor_spawn(&gSpawnRecords[index], index, 0, 0, 0);
}
s32 spawns_try_record(s32, s32);

void spawns_update(s32 level, s32 arg1, s32 prefix) {
    s32 current;
    s32 end;
    s32 start;

    if (prefix != 0) {
        start = 0;
        end = gSpawnPrefixCount;
    } else {
        start = gSpawnPrefixCount;
        end = gSpawnRecordCount;
    }
    current = start;
    if (start < end) {
        do {
            spawns_try_record(current, arg1);
            current++;
        } while (current != end);
    }
}

void actor_init_no_shove_flags(Actor *actor) {
    actor->noShoveFlags &= 0xF7FFFFFD;
    actor->noShoveFlags |= 4;
    if ((actor->extension != 0) && (((ActorCombatExtension *)actor->extension)->unk_56 == 0)) {
        switch (gLevel) {
            case LEVEL_W1_BULL_PADDOCK:
            case LEVEL_W2_BOILERROOM:
            case LEVEL_W2_TANK_FACTORY:
            case LEVEL_W1_INSIDE_SAFE:
            case LEVEL_W2_HARBOUR:
            case LEVEL_W1_VOLCANO_INSIDE:
            case LEVEL_W2_LIFTTUNNEL:
            case LEVEL_W1_POO_CABIN:
            case LEVEL_W3_HAUNTED_HOUSE:
            case LEVEL_W3_HAUNTED_OUTHOUSE:
            case LEVEL_W1_BRONTO_THROAT:
            case LEVEL_W1_RAPTOR_NEST:
            case LEVEL_W1_RAPTOR_NEST_FLOODED:
                break;
            default:
                actor->noShoveFlags |= 2;
                break;
        }
    }
}
void actor_reset(Actor *);
void actor_load_representation_resources(u8 *, s32, s32);
void *memory_alloc(s32, s32, s32, s32);
void actor_fade(Actor *, u8, u8, u8, u8);
s32 player_get_team(s32);
void actor_apply_character_defaults(Actor *, s32, SpawnRecord *);
void actor_assign_model(s32, s32, s32);
s32 actor_allocate_animation(Actor *, s32, s32, f32);
s32 actor_prepare_representation_model(Actor *, s32, s32, s32);
s32 actor_add_attachment_set(s32, s32, f32, s32);
s32 player_get_stat(s16, s16);
struct ActorAppearanceState;
void actor_apply_appearance(struct ActorAppearanceState *, s32);
void actor_allocate_view_lights(Actor *);
s32 actor_find_sound_table(s32);
s32 actor_create_start_effects(Actor *);
void actor_randomize_model_94_animation(Actor *);
u8 *actor_find_free(void);

s32 actor_spawn(SpawnRecord *spawnRecord, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 model;
    s32 index;
    Actor *actor;
    s32 count;
    s32 i;
    GameAEB40Blend *alloc;
    s32 variant;
    s32 kind;
    s32 found;

    if (gSpawnStates[arg1] & ~0x80) {
        return 0;
    }
    model = spawnRecord->kind;
    if (arg4 != 0) {
        actor = &gActors[arg4 - 1];
        actor_reset(actor);
    } else if ((arg1 != -1) && (arg1 < gPlayerCountWithBots)) {
        actor = &gActors[arg1];
        actor_reset(actor);
    } else {
        actor = (Actor *)actor_find_free();
    }
    index = actor - gActors;
    if (index == 0x19) {
        return 0;
    }
    if (arg1 != -1) {
        if (spawnRecord->spawnFlags & 0x21) {
            gSpawnStates[arg1] = index + 1;
        } else {
            gSpawnStates[arg1] = index + 0x81;
        }
        actor->spawnIndex = arg1;
        if (arg1 < gPlayerCountWithBots) {
            actor->playerIndex = arg1;
        } else {
            actor->playerIndex = 0xFF;
        }
    }
    actor->spawnRecord = spawnRecord;
    actor_load_representation_resources((u8 *)spawnRecord, actor->spawnIndex, arg3);
    if ((index < gPlayerCountWithBots) || (model == 0x98) || (model == 0x28)) {
        actor->extension = (ActorExtension *)memory_alloc(0x1C0, 1, 0, 0);
        bzero(actor->extension, 0x1C0);
        ((ActorCombatExtension *)actor->extension)->turretPitch = 5.0f;
    }
    actor->unique_id = spawnRecord->id;
    actor->wantedBlendTime = 2;
    actor->xz_scale = spawnRecord->xzScale;
    actor->y_scale = spawnRecord->yScale;
    actor->targetXzScale = spawnRecord->xzScale;
    actor->targetYScale = spawnRecord->yScale;
    actor->interaction_state = spawnRecord->interactionState;
    actor->x_position = spawnRecord->x;
    actor->y_position = spawnRecord->y;
    actor->z_position = spawnRecord->z;
    actor->pathNodeHints[0] = 0xFF;
    actor->pathNode = 0xFF;
    actor->previousPathNode = 0xFF;
    actor->goalPathNode = 0xFF;
    actor->team = 0xFF;
    actor->old_x_position = actor->x_position;
    actor->old_y_position = actor->y_position;
    actor->fallStartY = actor->y_position;
    actor->old_z_position = actor->z_position;
    // RULE-EXCEPTION: redundant condition; the reference tests the flags three times (andi 0x6 at 0x15082D48, andi 0x4 at 0x15082D50, andi 0x2 at 0x15082D58), cf. menu_and_hud_draw.c
    if ((spawnRecord->spawnFlags & 6) || (spawnRecord->spawnFlags & 4) || (spawnRecord->spawnFlags & 2)) {
        actor_fade(actor, 4, 0, 0, 0);
    }
    actor->scriptKey = spawnRecord->scriptKey;
    if ((arg1 < gPlayerCountWithBots) && (gMenuSlotPlayers[arg1] == -2)) {
        actor->extension->computerControlled = 1;
        actor->scriptKey = 1;
    }
    {
        s32 low;

        if (actor->playerIndex != 0xFF) {
            actor->team = player_get_team(actor->playerIndex);
            actor->extension->grenade_count = gStartingGrenades;
            ((ActorCombatExtension *)actor->extension)->swayContactScale = 0x40;
            ((ActorCombatExtension *)actor->extension)->lastTeamRespawnIndex = -1;
        }
        actor->health = spawnRecord->healthAndFlags & 0xF;
        actor->moveTurnStep = spawnRecord->moveTurnStep;
        actor->faceTurnStep = actor->moveTurnStep;
        actor->pathStep = 1;
        actor->defaultNearRange = spawnRecord->defaultNearRange;
        actor->sightRange = spawnRecord->sightRange;
        actor->moveAngle = spawnRecord->heading << 8;
        actor->facingAngle = actor->moveAngle;
        actor->targetAngle = actor->moveAngle;
        actor->yaw = (f32)(actor->moveAngle + 0x4000) * 0.005493164f;
        actor->unk140 = arg2;
        actor->gravity = 6.0f;
        actor->noShoveFlags = spawnRecord->flags;
        if (actor->noShoveFlags & 0x200000) {
            actor->unk224 = actor->y_position;
        }
        if (actor->noShoveFlags & 0x10000000) {
            actor->removeBelowY = actor->y_position - 500.0f;
        }
        if (actor->noShoveFlags & 0x800000) {
            gActorCullCandidateSeen = 1;
        }
        actor->zoneSetId = spawnRecord->zoneSetId;
        actor->drawFlags = spawnRecord->drawFlags;
        actor->ambientColor[0] = 0x78;
        actor->ambientColor[1] = 0x78;
        actor->ambientColor[2] = 0x78;
        actor->unk_1E0[0] = 0xFF;
        actor->unk_1E0[1] = 0xFF;
        actor->unk_1E0[2] = 0xFF;
        actor->arrivalDistance = 4;
        actor->animationRateControl = 1;
        actor->acceleration = 0x64;
        actor->deceleration = 0x64;
        actor->motionFlags |= 2;
        actor_apply_character_defaults(actor, model, spawnRecord);
        low = spawnRecord->objectLink & 0x7F;
        actor->objectLink = ((spawnRecord->objectLink & 0x80) << 8) | low;
        actor->objectOffsetY = spawnRecord->objectOffsetY;
        actor_assign_model(index, model, 1);
    }
    if (model != 0xFF) {
        actor_allocate_animation(actor, 0, 0, 1.0f);
    } else {
        actor->drawType = 3;
    }
    if (actor->noShoveFlags & 0x4000) {
        actor_prepare_representation_model(actor, actor->id, 0, 0);
    }
    if (spawnRecord->attachmentSet) {
        actor_add_attachment_set((s32)actor, spawnRecord->attachmentSet, 1.0f, 0);
    }
    if (actor->playerIndex != 0xFF) {
        actor->health = player_get_stat(actor->playerIndex, 4);
        actor->airUsedTicks = gLevelChangeAirUsedTicks;
        actor_init_no_shove_flags(actor);
        actor_apply_appearance((struct ActorAppearanceState *)actor, player_get_stat(index, 1));
    }
    if (((actor->drawFlags & 0xC) == 8) || ((actor->drawFlags & 0xC) == 0xC)) {
        actor_allocate_view_lights(actor);
    } else {
        actor->ambientLight = 0;
    }
    actor->soundTableIndex = actor_find_sound_table(model);
    if (gMultiplayer != 0) {
        variant = player_get_team(actor->playerIndex);
        if (variant >= 4) {
            variant = 3;
        }
        if (model == 0x3B) {
            actor->textureIndex[0] = variant + 1;
        } else if (model == 0x77) {
            actor->textureIndex[0] = variant + 0x10;
        }
    }
    if ((gMemoryExpanded == 0) && (gLevel != LEVEL_FRONTEND) && (spawnRecord->keepModels == 0xFF)) {
        count = actor->representationCount;
        if (count == 0) {
            count = 1;
        }
        for (i = 0; i < count; i++) {
            gModelReleaseTimers[actor->representationModels[i]] = 0xFF;
        }
    }
    if (gLevel == LEVEL_FRONTEND) {
        actor->drawFlags &= 0xFFDF;
    }
    actor_create_start_effects(actor);
    kind = actor_get_override_or_base_representation_model(actor);
    found = 0;
    for (i = 0; i < 2; i++) {
        if (kind == gModelMorphConfigs[i].set) {
            found = 1;
            break;
        }
    }
    if (found) {
        actor->morphBlend = alloc = memory_alloc(0xC, 1, 0, 2);
        if (alloc != 0) {
            alloc->unk_08 = 0;
            alloc->unk_09 = 0xFF;
            alloc->unk_00 = 0.0f;
            alloc->unk_04 = 1.0f;
        }
    }
    actor_randomize_model_94_animation(actor);
    return index + 1;
}
void *light_alloc_array(s32);                              /* extern */

void actor_allocate_view_lights(Actor *actor) {
    SpawnRecord *obj;
    s32 i;
    u8 maxLights;
    s32 mode;

    obj = actor->spawnRecord;
    if (obj != NULL) {
        maxLights = obj->maxLights;
        if (maxLights == 0) {
            mode = (actor->playerIndex == 0) ? 5 : 3;
        } else {
            mode = maxLights;
        }
        for (i = 0; i <= gViewLastIndex; i++) {
            actor->viewLights[i] = light_alloc_array(mode);
        }
        if (actor->viewLights[i - 1] != NULL) {
            actor->lightCounts[0] = mode;
        }
        actor->ambientLight = light_alloc_ambient();
    }
}
typedef struct ActorAppearanceState {
    u8 unk_0[0x94];
    u32 hiddenParts;
    u8 unk_98[0x284];
    u8 *extension;
} ActorAppearanceState;
s32 actor_add_attachment_set(s32, s32, f32, s32);

void actor_apply_appearance(ActorAppearanceState *actor, s32 appearance) {
    s32 attachmentSet = -1;

    switch (appearance) {
    case 37:
    case 38:
        if (actor->extension != 0) {
            actor->extension[0x1B2] = 1;
        }
        break;
    case 9:
        actor->hiddenParts |= 2;
        break;
    case 13:
        attachmentSet = 0x76;
        break;
    case 14:
        attachmentSet = 0x78;
        break;
    case 15:
        attachmentSet = 0x77;
        actor->hiddenParts |= 2;
        break;
    case 29:
    case 30:
    case 31:
    case 32: {
        s32 group = appearance - 29;

        actor->hiddenParts = 0x1E;
        if (group < 2) {
            actor->hiddenParts &= ~0x14;
        } else {
            actor->hiddenParts &= ~8;
        }
        if (group >> 1) {
            actor->hiddenParts &= ~2;
        }
    }
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28: {
        s32 group = (appearance - 17) >> 2;

        actor->hiddenParts = 0x3E;
        switch (group) {
        case 0: actor->hiddenParts &= ~4; break;
        case 1: actor->hiddenParts &= ~8; break;
        case 2: actor->hiddenParts &= ~0x10; break;
        }
        switch (appearance - (group << 2) - 17) {
        case 1: actor->hiddenParts &= ~2; break;
        case 2: actor->hiddenParts &= ~0x20; break;
        case 3: actor->hiddenParts &= ~0x22; break;
        }
    }
        break;
    }
    if (attachmentSet != -1) {
        actor_add_attachment_set((s32)actor, attachmentSet, 0.0f, 0);
    }
}
typedef struct {
    u8 *entries;
    u8 count;
    u8 unk_5[3];
} AttachmentSet;

extern AttachmentSet gAttachmentSets[];
s32 actor_spawn_child(s32, s32, s32, s32, s32, s32, s32, s32, f32);
s32 attachment_create(s32, s32, s32, s32, s32, s32, s32, s32, s32, u8 *, s32, s32, s32);

s32 actor_add_attachment_set(s32 actor, s32 setId, f32 animationSpeed, s32 lifetime) {
    u8 *entry;
    s32 index;
    s32 result;
    u8 *entries;

    setId -= 1;
    result = 0;
    entries = gAttachmentSets[setId].entries;
    for (index = 0; index < gAttachmentSets[setId].count; index++) {
        entry = entries + index * 0x10;
        if (entry[3] == 0) {
            result = actor_spawn_child(actor, entry[1], entry[0], 0,
                                    entry[2], entry[4], entry[5], entry[6], animationSpeed);
        } else {
            s32 animationSet;

            if (entry[3] == 2) {
                animationSet = entry[6];
            } else {
                animationSet = -1;
            }
            result = attachment_create(actor, entry[0], entry[1], entry[7],
                                   entry[4], entry[5], lifetime, setId + 1,
                                   entry[2], entry + 8, animationSet,
                                   entry[0xE], entry[0xF]);
        }
    }
    return result;
}

void actor_remove_attachments_by_id(void *, s32);
Actor *actor_find_active_by_id(s32);
void actor_remove(Actor *, s32);

void actor_remove_attachment_set(Actor *actor, s32 setOrEntry) {
    s32 index;
    Actor *child;
    AttachmentSet *set;
    s32 first;

    actor_remove_attachments_by_id(actor, setOrEntry);
    setOrEntry -= 1;
    set = &gAttachmentSets[setOrEntry];
    first = (s32)set->entries;
    index = 0;
    if ((s32)set->count > 0) {
        setOrEntry = first;
        do {
            if (((AttachmentSetEntry *)setOrEntry)->kind == 0) {
                child = actor_find_active_by_id(((AttachmentSetEntry *)setOrEntry)->modelIndex);
                if ((child != NULL) &&
                    (child->parentIndexPlusOne == (((s32)(actor - gActors)) + 1))) {
                    actor_remove(child, 0);
                }
            }
            index += 1;
            setOrEntry += 0x10;
        } while (index < (s32)set->count);
    }
}
u8 *asset_find_rom_address(s32 *, s32, ...);
s32 actor_get_animation_model_representative(void *);

/* Semantic role: actor_assign_model.
 * Writes the mutable model byte at +4, handles model 0xFF, applies related
 * defaults, and updates the animation-model byte. A nonzero bank-0F route count
 * gates caching the resolved bank-02 ROM/archive address at +0x58; zero leaves
 * that cache unchanged.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
void actor_assign_model(s32 arg0, s32 arg1, s32 arg2) {
    Actor *state;

    state = &gActors[arg0];
    state->id = arg1;
    if (arg1 == 0xFF) {
        state->collisionRadius = 0;
        state->collisionHalfHeight = 0;
        state->collisionCenterY = 0;
        state->hitRadius = 0x46;
        state->hitHalfHeight = 0x46;
        state->hitCenterY = 0;
        state->shadowSize = 0;
        state->modelOffsetY = 0.0f;
    } else {
        ModelDescriptor *p;

        state->modelOffsetY = (f32)gModelDescriptors[arg1]->modelOffsetY;
        actor_set_scale(state, state->xz_scale, state->y_scale);
        p = gModelDescriptors[arg1];
        state->drawType = p->unk_12;
    }
    state->animationModel = actor_get_animation_model_representative(state);
    if (gModelAnimationRouteCounts[state->animationModel] != 0) {
        state->unk_58 = asset_find_rom_address(0, 2, 2, state->animationModel);
    }
}
void *memory_alloc(s32, s32, s32, s32);
void bzero(void *, s32);
void actor_play_animation(Actor *, u16, f32, f32, f32, f32, s32);

/* arg1 is a word that actor_play_animation's u16 parameter narrows (0x1508398C lhu $a1,0x2E($sp)): actor_spawn_child passes it
 * unnarrowed (0x15083D60 lw $a1,0x54($sp)). arg3 is the f32 scale actor_play_animation takes. */
s32 actor_allocate_animation(Actor *actor, s32 animationId, s32 arg2, f32 animationSpeed) {
    u8 index;

    index = actor->id;
    if (gModelAnimationRoutes[index] == 0) {
        return 0;
    }
    if (gModelAnimationRouteCounts[index] == 0) {
        return 0;
    }
    actor->animation = memory_alloc(0x3E0, 1, 2, 0);
    if (actor->animation == NULL) {
        return 1;
    }
    bzero(actor->animation, 0x40);
    actor_play_animation(actor, animationId, animationSpeed, 0.0f, 0.0f, 0.0f, arg2);
    return 0;
}

/* Semantic role: actor_apply_character_defaults (shared, not character-specific).
 * See docs/evidence/assets/naming/character_semantic_naming.md; keep the linked symbol stable.
 */
void actor_apply_character_defaults(Actor *actor, s32 modelIndex, SpawnRecord *spawnRecord) {
    u16 spawnOverride;
    s32 value;
    ModelDescriptor *defaults;

    value = modelIndex;
    if (value != 0xFF) {
        defaults = gModelDescriptors[value];
        if (spawnRecord != 0) {
            spawnOverride = spawnRecord->drawDistance;
            value = spawnOverride;
            if (spawnOverride == 0) {
                actor->drawDistance = defaults->drawDistance;
            } else if (value == 1) {
                actor->drawDistance = 0;
            } else {
                actor->drawDistance = spawnOverride;
            }
            if (gLevel == LEVEL_FRONTEND) {
                actor->drawDistance = 0x3E8;
            }
        } else {
            actor->drawDistance = 0;
        }
        actor->unk_13B = defaults->unk_39;
        actor->bounceFactor = defaults->bounceFactor;
        actor->impactSound = defaults->impactSound;
        actor->drawType = defaults->unk_12;
        actor->textureIndex[0] = defaults->texture0;
        actor->textureIndex[1] = defaults->texture1;
        actor->shadowSize = defaults->shadowSize;
        if (defaults->linkedCount != 0) {
            actor->representationModels = gActorRepresentationModelLists[defaults->linkedList];
            actor->automaticRepresentationCount = defaults->linkedCount;
        }
        actor->representationCount =
            actor->automaticRepresentationCount + defaults->extraLinkedCount;
        if (defaults->jointTable != 0) {
            actor_init_look_state((struct ActorLookOwner *)actor);
        }
    }
}
s32 model_load_animation_routes(s32, s32);
s32 model_load_bank11_defaults(s32, s32);
u8 *actor_find_free(void);
void actor_reset_opacity(void *);
void actor_assign_model(s32, s32, s32);

s32 actor_spawn_child(s32 parentAddress, s32 parentJoint, s32 modelIndex, s32 arg3,
    s32 interactionState, s32 childFlags, s32 inheritScale, s32 animationId, f32 animationSpeed) {
    Actor *parent;
    Actor *actor;
    s32 mode;
    s32 index;
    u32 restore;

    parent = (Actor *)parentAddress;
    model_load_bank11_defaults(modelIndex, 0);
    model_load_animation_routes(modelIndex, 0);
    actor = (Actor *)actor_find_free();
    actor->unique_id = 0xFF - (actor - gActors);
    actor->unkAB = arg3;
    actor->interaction_state = interactionState;
    actor_reset_opacity(actor);
    actor->scriptKey = 1;
    actor->health = 1;
    actor->immune = 0xFF;
    actor->parentIndexPlusOne = (parent - gActors) + 1;
    actor->parentJoint = parentJoint;
    actor->unk123 = 1;
    actor->id = modelIndex;
    actor->drawFlags = parent->drawFlags;
    // RULE-EXCEPTION: same-value store, the reference stores the cleared flags twice (0x15083BA0 and 0x15083BA4 sb $t0,0x66($s2)); a single `&=` scores 933, the statement written twice 565
    actor->drawFlags = (actor->drawFlags &= ~0x10);
    actor->ambientColor[0] = parent->ambientColor[0];
    actor->ambientColor[1] = parent->ambientColor[1];
    actor->ambientColor[2] = parent->ambientColor[1];
    actor->unk_1E0[0] = parent->unk_1E0[0];
    actor->unk_1E0[1] = parent->unk_1E0[1];
    actor->unk_1E0[2] = parent->unk_1E0[2];
    if (inheritScale == 0) {
        actor->xz_scale = 1.0f;
        actor->y_scale = 1.0f;
        actor->targetXzScale = 1.0f;
        actor->targetYScale = 1.0f;
    } else {
        actor->xz_scale = parent->xz_scale;
        actor->y_scale = parent->y_scale;
        actor->targetXzScale = parent->targetXzScale;
        actor->targetYScale = parent->targetYScale;
    }
    actor->unk101 = inheritScale;
    actor->unk_AC = childFlags;
    model_load_bank11_defaults(modelIndex, 0);
    if (childFlags & 1) {
        actor->noShoveFlags |= 0x4000;
        actor->scaledRadius = actor->xz_scale * (f32)gModelDescriptors[modelIndex]->radius;
    }
    mode = 0;
    if (childFlags & 2) {
        mode = 1;
    }
    for (index = 0; index <= gViewLastIndex; index++) {
        actor->viewLights[index] = light_alloc_array(1);
    }
    if (actor->viewLights[index - 1] != 0) {
        actor->lightCounts[0] = 1;
    }
    actor->ambientLight = light_alloc_ambient();
    if (gCutsceneState[0] == 1) {
        restore = 1;
    } else {
        restore = 0;
    }
    if (restore != 0) {
        gCutsceneActorsOnly = 0;
    }
    actor_apply_character_defaults(actor, modelIndex, 0);
    actor_assign_model(actor - gActors, modelIndex, 1);
    actor_allocate_animation(actor, animationId, mode, animationSpeed);
    if (restore != 0) {
        gCutsceneActorsOnly = 1;
    }
    return (s32)actor;
}

s32 spawns_choose_record_id(void) {
    s32 index;
    s32 candidate;
    s32 temp_v1;

    candidate = 1;
    index = 0;
    if ((s32) gSpawnRecordCount > 0) {
        do {
            if (candidate == gSpawnRecords[index].id) {
                candidate += 1;
                index = 0;
            }
            index += 1;
        } while (index < (s32) gSpawnRecordCount);
    }
    if (candidate >= 0x100) {
        candidate = 0xFF;
    }
    return candidate;
}
s32 spawn_find_index_by_id(u8 arg0) {
    s32 i;

    if (arg0 == 0) {
        return -1;
    }
    for (i = 0; i < gSpawnRecordCount; i++) {
        if (gSpawnRecords[i].id == arg0) {
            return (i + gSpawnRecords) - gSpawnRecords;
        }
    }
    return -1;
}

/* Zero is reserved. Only active actors can match a unique ID. */
void *actor_find_by_id(u8 arg0) {
    Actor *actor;
    s32 i;

    if (arg0 == 0) {
        return NULL;
    }
    actor = gActors;
    for (i = 0; i < 26; i++, actor++) {
        if (actor->interaction_state != 0 && actor->unique_id == arg0) {
            return actor;
        }
    }
    return NULL;
}

/* Call context: actor_find_by_id: unique active project prototype */
void *actor_find_by_id(u8 arg0);

s32 actor_find_index_by_id(u8 arg0) {
    void *temp_v0;

    temp_v0 = actor_find_by_id(arg0);
    if (temp_v0 != 0) {
        return (s32) ((Actor *)temp_v0 - gActors);
    }
    return -1;
}
extern s32 *actor_find_by_spawn_index(s32 arg0);

/* Convert the live actor for this spawn record to a slot in the actor array. */
s32 actor_slot_from_spawn_index(s32 spawnIndex) {
    Actor *actor;

    actor = (Actor *)actor_find_by_spawn_index(spawnIndex);
    if (actor != 0) {
        return actor - gActors;
    }
    return -1;
}

void memory_free(s32);
void bcopy(void *, void *, s32);

s32 actor_prepare_representation_vertices(Actor *actor, s32 representation) {
    SpawnRecord *config;
    s32 mode;
    s32 size;
    s32 i;
    s16 parent;
    u8 model;
    s32 failed;

    parent = actor->parentIndexPlusOne;
    if (parent != 0) {
        config = gActors[parent - 1].spawnRecord;
    } else {
        config = actor->spawnRecord;
    }
    model = actor->representationModels[representation];
    mode = (config != NULL) ? config->drawFlags & 3 : 0;
    if (model == 0) {
        mode = 2;
    }
    if (actor->representationVertices[representation][0] != 0 &&
        actor->representationVertices[representation][1] != 0) {
        return 0;
    }
    if (gModelVertices[model] == NULL) {
        return 0;
    }
    failed = 0;
    if (mode == 0) {
        actor->representationVertices[representation][0] =
            actor->representationVertices[representation][1] = gModelVertices[model];
        gModelVertexReferences[model] += 2;
    } else if (mode == 1) {
        if (actor->representationVertices[representation][0] == 0 ||
            actor->representationVertices[representation][0] == gModelVertices[model]) {
            if (gModelVertexReferences[model] != 0) {
                size = gModelVertexCounts[model] * 0x10;
                actor->representationVertices[representation][0] = memory_alloc(size, 1, 2, 2);
                if (actor->representationVertices[representation][0] == 0) {
                    failed = 1;
                } else {
                    if (actor->representationVertices[representation][0] != 0) {
                        // RULE-EXCEPTION: register-only cast, representationVertices is already void *; the (s32) round trip keeps its loads in $a3 (0x150841B0 lw $a3,0x28C($s4)), without it they go straight to $a1 (36 instruction diff lines)
                        bcopy(gModelVertices[model], (void *)(s32)actor->representationVertices[representation][0],
                              size);
                    } else {
                        actor->representationVertices[representation][0] = gModelVertices[model];
                    }
                }
            } else {
                actor->representationVertices[representation][0] =
                    actor->representationVertices[representation][1] = gModelVertices[model];
                gModelVertexReferences[model] += 2;
            }
        }
        actor->representationVertices[representation][1] = actor->representationVertices[representation][0];
    } else if (mode == 2) {
        for (i = 0; i < 2; i++) {
            if (actor->representationVertices[representation][i] == 0 ||
                actor->representationVertices[representation][i] == gModelVertices[model] ||
                (i == 1 && actor->representationVertices[representation][0] ==
                    actor->representationVertices[representation][1])) {
                if (gModelVertexReferences[model] != 0) {
                    size = gModelVertexCounts[model] * 0x10;
                    actor->representationVertices[representation][i] = memory_alloc(size, 1, 2, 2);
                    if (actor->representationVertices[representation][i] == 0) {
                        failed = 1;
                        if (i == 1) {
                            if (actor->representationVertices[representation][0] != gModelVertices[model]) {
                                memory_free((s32)actor->representationVertices[representation][0]);
                            } else {
                                gModelVertexReferences[model] -= 1;
                            }
                            actor->representationVertices[representation][0] = 0;
                        }
                        break;
                    }
                    if (actor->representationVertices[representation][i] != 0) {
                        // RULE-EXCEPTION: register-only cast, as in the mode 1 copy above; it keeps the loads in $v0 (0x150842D4 lw $v0,0x28C($s0); 0x150842E0 move $a1,$v0), without it 12 instruction diff lines
                        bcopy(gModelVertices[model], (void *)(s32)actor->representationVertices[representation][i],
                              size);
                    } else {
                        actor->representationVertices[representation][i] = gModelVertices[model];
                    }
                } else {
                    actor->representationVertices[representation][i] = gModelVertices[model];
                    gModelVertexReferences[model] += 1;
                }
            }
        }
    }
    return failed;
}
void actor_release_representation_vertices(Actor *, s32);

void actor_release_all_representation_vertices(Actor *actor) {
    s32 index;
    s32 count;

    count = actor->representationCount;
    if (count == 0) {
        count = 1;
    }
    index = 0;
    if (count > 0) {
        do {
            actor_release_representation_vertices(actor, index);
            index += 1;
        } while (index != count);
    }
}
void memory_set_tag(s32, s32);

void actor_release_representation_vertices(Actor *actor, s32 representation) {
    s32 i;
    s32 resource;
    u8 resource_index;

    if ((actor->representationVertices[representation][0] != NULL) ||
        (actor->representationVertices[representation][1] != NULL)) {
        resource_index = actor->representationModels[representation];
        for (i = 0; i < 2; i++) {
            resource = (s32)actor->representationVertices[representation][i];
            if (resource == 0) {
                continue;
            }
            if (resource != (s32)gModelVertices[resource_index]) {
                memory_set_tag(resource, 3);
            } else {
                gModelVertexReferences[resource_index] -= 1;
            }
            actor->representationVertices[representation][i] = NULL;
        }
    }
}
s32 model_load_animation_routes(s32, s32);
s32 model_load_bank11_defaults(s32, s32);

/* Semantic role: actor_load_representation_resources.
 * Load bank-11 defaults and bank-0F routes for the spawn model's representation
 * list. arg1 is unused here; arg2 is forwarded without assigning it a role.
 * See docs/evidence/assets/naming/actor_representation_asset_semantics.md.
 */
void actor_load_representation_resources(u8 *spawnRecord, s32 arg1, s32 arg2) {
    s32 modelCount;
    s32 modelOffset;
    ModelDescriptor *defaults;
    u8 *modelEntry;
    u8 *modelIndices;
    u8 modelIndex;

    modelIndex = spawnRecord[4];
    if (modelIndex != 0xFF) {
        model_load_bank11_defaults(modelIndex, arg2);
        defaults = gModelDescriptors[modelIndex];
        modelIndices = spawnRecord + 4;
        modelCount = defaults->linkedCount;
        if (modelCount == 0) {
            modelCount = 1;
        } else {
            modelIndices = gActorRepresentationModelLists[defaults->linkedList];
        }
        modelOffset = 0;
        modelEntry = modelIndices;
        modelCount += defaults->extraLinkedCount;
        if (modelCount > 0) {
            do {
                model_load_bank11_defaults(*modelEntry, arg2);
                model_load_animation_routes(*modelEntry, arg2);
                modelOffset++;
                modelEntry++;
            } while (modelOffset != modelCount);
        }
    }
}

/* The 0x10 bytes in front of a ModelDescriptor: the start of its bank-11 block.
 * actor_get_expression_record and actor_get_expression_count read the expression pair. */
typedef struct GameAEB40ModelHeader {
    /* 0x0 */ ModelDescriptor *descriptor;
    /* 0x4 */ s32 unk_4;
    /* 0x8 */ s32 expressions;
    /* 0xC */ s32 expressionBytes;
} GameAEB40ModelHeader;

void actor_release_model_resources(Actor *actor) {
    Actor *other;
    u8 *entries;
    u8 n;
    s32 self;
    s32 count;
    u8 *list;
    s32 model;
    s32 i;
    s32 j;
    s32 k;
    s32 freeShared;
    s32 freeRoute;
    s32 freeDefaults;
    s32 duplicate;
    AnimationRoute *route;
    GameAEB40ModelHeader *defaults;

    model = actor->id;
    if (model != 0xFF && gModelVertices[model] != NULL) {
        count = actor->representationCount;
        list = actor->representationModels;
        actor_release_all_representation_vertices(actor);
        self = actor - gActors;
        for (i = 0; i < count; i++) {
            freeShared = 1;
            freeRoute = 1;
            freeDefaults = 1;
            // RULE-EXCEPTION: compiler-deleted statement, the reference keeps the j < i counting loop with no body
            // (0x15084604..0x15084648) and one more named home (frame 0x90); without the flag the frame is 0x88
            // (score 110), without the loop the score is 3422
            duplicate = 0;
            for (j = 0; j < i; j++) {
                if (list[j] == list[i]) {
                    duplicate = 1;
                }
            }
            for (j = 0; j < 25; j++) {
                if (j != self) {
                    other = &gActors[j];
                    if (other->interaction_state != 0 && other->id != 0xFF && other->drawType != 2) {
                        n = other->representationCount;
                        entries = other->representationModels;
                        for (k = 0; k < n; k++) {
                            if (entries[k] == list[i]) {
                                freeShared = 0;
                            }
                            if (gModelAnimationRoutes[entries[k]] == gModelAnimationRoutes[list[i]] && gModelAnimationRoutes[entries[k]] != NULL) {
                                freeRoute = 0;
                            }
                            if (gModelDescriptors[entries[k]] == gModelDescriptors[list[i]] && gModelDescriptors[entries[k]] != NULL) {
                                freeDefaults = 0;
                            }
                        }
                    }
                }
            }
            if (freeRoute) {
                if (gModelAnimationRoutes[list[i]] != NULL) {
                    route = gModelAnimationRoutes[list[i]];
                    memory_set_tag((s32)((ModelRouteHeader *)route - 1), 3);
                    for (k = 0; k < 187; k++) {
                        if (route == gModelAnimationRoutes[k]) {
                            gModelAnimationRoutes[k] = NULL;
                        }
                    }
                }
            }
            if (freeDefaults) {
                defaults = (GameAEB40ModelHeader *)gModelDescriptors[list[i]];
                if (defaults != NULL) {
                    defaults--;
                    memory_set_tag((s32)defaults, 3);
                    gModelDescriptors[list[i]] = NULL;
                }
            }
            if (freeShared) {
                if (gModelVertices[list[i]] != NULL) {
                    if (gModelVertexBatches[model] != NULL) {
                        memory_free((s32)gModelVertexBatches[model]);
                        gModelVertexBatches[model] = NULL;
                        memory_free((s32)gModelTriangleOffsets[model]);
                        gModelTriangleOffsets[model] = NULL;
                    }
                    // RULE-EXCEPTION: value-neutral cast, the reference loads, tests and passes one copy in $a0 (0x15084948-0x15084954); without it a move $a0,$v0 is added
                    if ((s32)gModelSavedTextureCoords[model] != 0) {
                        memory_free((s32)gModelSavedTextureCoords[model]);
                        gModelSavedTextureCoords[model] = NULL;
                    }
                }
            }
        }
    }
}
/* Semantic role: actor_get_override_or_base_representation_model.
 * Override selector zero uses the first model, not the applied ordinal at +1C8.
 * Nonzero selectors are one-based; no sentinel or bounds normalization occurs.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
s32 actor_get_override_or_base_representation_model(Actor *actor) {
    u8 representationOverrideSelector;

    representationOverrideSelector = actor->representationOverride;
    if (representationOverrideSelector != 0) {
        return *(actor->representationModels + representationOverrideSelector - 1);
    }
    return *actor->representationModels;
}
/* Semantic role: actor_get_override_or_last_automatic_model.
 * A nonzero override selects its one-based entry; otherwise use the last
 * automatic entry, or entry zero when the automatic count is zero.
 * Optionally output that ordinal; no sentinel or bounds normalization occurs.
 * See docs/evidence/assets/naming/actor_representation_selection_semantics.md.
 */
u8 actor_get_override_or_last_automatic_model(Actor *arg0, s32 *arg1) {
    s32 index;

    if (arg0->representationOverride) {
        index = arg0->representationOverride - 1;
    } else if (arg0->automaticRepresentationCount) {
        index = arg0->automaticRepresentationCount - 1;
    } else {
        index = 0;
    }
    if (arg1) {
        *arg1 = index;
    }
    return arg0->representationModels[index];
}
void memory_free(s32);
void flat_asset_release_delayed(s32);

void model_update_release_timers(void) {
    s32 i;
    s32 n;
    s32 j;
    s32 k;
    ModelTexture *entry;
    Actor *actor;

    for (i = 0; i < 0xBB; i++) {
        if (gModelReleaseTimers[i] == 0xFF || gModelReleaseTimers[i] == 0) {
            continue;
        }
        if (gModelReleaseTimers[i] == 1 && gModelVertices[i] != NULL && gModelVertexBatches[i] == 0) {
            for (n = 0; n < 0x19; n++) {
                actor = &gActors[n];
                if (actor->interaction_state != 0) {
                    for (j = 0; j < actor->representationCount; j++) {
                        for (k = 0; k < 2; k++) {
                            if (actor->representationVertices[j][k] == gModelVertices[i]) {
                                actor->representationVertices[j][k] = NULL;
                            }
                        }
                        if (i == actor->representationModels[j]) {
                            actor_release_representation_vertices(actor, j);
                        }
                    }
                }
            }
            entry = gModelTextures[i];
            for (k = 0; k < gModelTextureCounts[i]; k++) {
                if (entry[k].address >= 0x10000000U) {
                    flat_asset_release_delayed(entry[k].textureId);
                }
            }
            memory_free((s32)((ModelStreamHeader *)gModelVertices[i] - 1));
            gModelVertexReferences[i] = 0;
            gModelVertices[i] = NULL;
        }
        gModelReleaseTimers[i]--;
    }
}

void actor_randomize_model_94_animation(Actor *actor) {
    struct {
        u32 unk_0;
        AnimationPlayback *animation;
    } local;
    f32 animationTime;

    if (actor->id == 0x94) {
        local.animation = actor->animation;
        animationTime = (f32)(random_u32() % (u32)(s32)local.animation->duration);
        local.animation->animationTime = animationTime;
    }
}

s32 actor_find_sound_table(s32 model) {
    s32 i;
    s32 result;

    result = 0;
    for (i = 0; i < gActorSoundTableCount; i++) {
        if (model == gActorSoundTableModels[i]) {
            result = i;
            break;
        }
    }
    return result;
}

typedef s32 (*ShotFilterCallback)(Actor *, void *, s32);

/* Model index lists and command entry lists in this unit's .rodata. */

/*
 * This unit's complete .data section, 0x80086C90-0x8008723C plus
 * end-of-object padding to 0x80087240, in address order. gunfire_and_explosion_effects reads
 * gShotFilterCallbacks and actor_animation_events reads gActorRepresentationModelLists; both keep their extern.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
/* Hit filters shot_cast_ray calls by index; handlers of later units. */
s32 (*gShotFilterCallbacks[5])(Actor *, void *, s32) = {
    (ShotFilterCallback)shot_filter_exclude_models_12_23_73_8a,
    (ShotFilterCallback)shot_filter_exclude_helmet_weasel,
    (ShotFilterCallback)shot_filter_exclude_tediz_set,
    (ShotFilterCallback)shot_filter_rocket,
    (ShotFilterCallback)shot_filter_only_model_28,
};
/* Keeps the first non-null model list pointer at a 16-byte boundary. */
s32 gActorRepresentationEntriesAlignment[] = { 0, 0 };
/* Model index lists, indexed by the defaults byte at +5. */
u8 *gActorRepresentationModelLists[] = {
    NULL, (u8 *)gActorModel0Representations, (u8 *)gActorModel58Representations,
    (u8 *)gActorModel150Representations, (u8 *)gActorModel84Representations, (u8 *)gActorModel90Representations,
};
/* Command entry lists (16-byte entries) and their counts. */
AttachmentSet gAttachmentSets[] = {
    { (u8 *)gAttachmentSet1Rigid, 1 }, { (u8 *)gAttachmentSet2Child, 1 }, { (u8 *)gAttachmentSet3Rigid, 1 },
    { (u8 *)gAttachmentSet4Rigid, 1 },
    { (u8 *)gAttachmentSet5ExpressionAnimated, 1 },
    { (u8 *)gAttachmentSet6ExpressionRigid, 1 },
    { (u8 *)gAttachmentSet7ExpressionRigid, 1 }, { (u8 *)gAttachmentSet8Rigid, 1 }, { (u8 *)gAttachmentSet9Rigid, 1 },
    { (u8 *)gAttachmentSet10ExpressionRigid, 1 },
    { (u8 *)gAttachmentSet11ExpressionMixedPair, 2 },
    { (u8 *)gAttachmentSet12Rigid, 1 },
    { (u8 *)gAttachmentSet13Rigid, 1 }, { (u8 *)gAttachmentSet14RigidPair, 2 }, { (u8 *)gAttachmentSet15Child, 1 },
    { (u8 *)gAttachmentSet16Rigid, 1 }, { (u8 *)gAttachmentSet17Child, 1 }, { (u8 *)gAttachmentSet18Rigid, 1 },
    { (u8 *)gAttachmentSet19Animated, 1 }, { (u8 *)gAttachmentSet20Rigid, 1 }, { (u8 *)gAttachmentSet21Rigid, 1 },
    { (u8 *)gAttachmentSet22Rigid, 1 }, { (u8 *)gAttachmentSet23Rigid, 1 }, { (u8 *)gAttachmentSet24Rigid, 1 },
    { (u8 *)gAttachmentSet25Rigid, 1 }, { (u8 *)gAttachmentSet26Animated, 1 }, { (u8 *)gAttachmentSet27Rigid, 1 },
    { (u8 *)gAttachmentSet28Animated, 1 }, { (u8 *)gAttachmentSet29Rigid, 1 }, { (u8 *)gAttachmentSet30Rigid, 1 },
    { (u8 *)gAttachmentSet31Animated, 1 }, { (u8 *)gAttachmentSet32Rigid, 1 }, { (u8 *)gAttachmentSet33Rigid, 1 },
    { (u8 *)gAttachmentSet34Rigid, 1 }, { (u8 *)gAttachmentSet35Animated, 1 }, { (u8 *)gAttachmentSet36Rigid, 1 },
    { (u8 *)gAttachmentSet37Rigid, 1 }, { (u8 *)gAttachmentSet38Rigid, 1 }, { (u8 *)gAttachmentSet39Rigid, 1 },
    { (u8 *)gAttachmentSet40Rigid, 1 }, { (u8 *)gAttachmentSet41Rigid, 1 }, { (u8 *)gAttachmentSet42Rigid, 1 },
    { (u8 *)gAttachmentSet43Animated, 1 }, { (u8 *)gAttachmentSet44Rigid, 1 }, { (u8 *)gAttachmentSet45Rigid, 1 },
    { (u8 *)gAttachmentSet46Child, 1 }, { (u8 *)gAttachmentSet47Rigid, 1 }, { (u8 *)gAttachmentSet48Rigid, 1 },
    { (u8 *)gAttachmentSet49Rigid, 1 }, { (u8 *)gAttachmentSet50Rigid, 1 }, { (u8 *)gAttachmentSet51Animated, 1 },
    { (u8 *)gAttachmentSet52Rigid, 1 }, { (u8 *)gAttachmentSet53Rigid, 1 }, { (u8 *)gAttachmentSet54Child, 1 },
    { (u8 *)gAttachmentSet55Animated, 1 }, { (u8 *)gAttachmentSet56RigidPair, 2 }, { (u8 *)gAttachmentSet57Rigid, 1 },
    { (u8 *)gAttachmentSet58Animated, 1 }, { (u8 *)gAttachmentSet59Animated, 1 }, { (u8 *)gAttachmentSet60Rigid, 1 },
    { (u8 *)gAttachmentSet61Rigid, 1 }, { (u8 *)gAttachmentSet62Rigid, 1 }, { (u8 *)gAttachmentSet63Rigid, 1 },
    { (u8 *)gAttachmentSet64Animated, 1 },
    { (u8 *)gAttachmentSet65Animated, 1 },
    { (u8 *)gAttachmentSet66Animated, 1 },
    { (u8 *)gAttachmentSet67Animated, 1 }, { (u8 *)gAttachmentSet68Rigid, 1 }, { (u8 *)gAttachmentSet69Rigid, 1 },
    { (u8 *)gAttachmentSet70Animated, 1 }, { (u8 *)gAttachmentSet71Animated, 1 }, { (u8 *)gAttachmentSet72Rigid, 1 },
    { (u8 *)gAttachmentSet73Rigid, 1 }, { (u8 *)gAttachmentSet74Rigid, 1 }, { (u8 *)gAttachmentSet75Rigid, 1 },
    { (u8 *)gAttachmentSet76Rigid, 1 }, { (u8 *)gAttachmentSet77Rigid, 1 }, { (u8 *)gAttachmentSet78Rigid, 1 },
    { (u8 *)gAttachmentSet79Child, 1 }, { (u8 *)gAttachmentSet80Rigid, 1 }, { (u8 *)gAttachmentSet81Rigid, 1 },
    { (u8 *)gAttachmentSet82Rigid, 1 }, { (u8 *)gAttachmentSet83Rigid, 1 }, { (u8 *)gAttachmentSet84Animated, 1 },
    { (u8 *)gAttachmentSet85Child, 1 }, { (u8 *)gAttachmentSet86Rigid, 1 }, { (u8 *)gAttachmentSet87Rigid, 1 },
    { (u8 *)gAttachmentSet88Rigid, 1 }, { (u8 *)gAttachmentSet89Rigid, 1 }, { (u8 *)gAttachmentSet90Rigid, 1 },
    { (u8 *)gAttachmentSet91Animated, 1 }, { (u8 *)gAttachmentSet92Rigid, 1 }, { (u8 *)gAttachmentSet93Rigid, 1 },
    { (u8 *)gAttachmentSet94Animated, 1 }, { (u8 *)gAttachmentSet95Rigid, 1 }, { (u8 *)gAttachmentSet96Rigid, 1 },
    { (u8 *)gAttachmentSet97Rigid, 1 }, { (u8 *)gAttachmentSet98Rigid, 1 }, { (u8 *)gAttachmentSet99Rigid, 1 },
    { (u8 *)gAttachmentSet100Rigid, 1 }, { (u8 *)gAttachmentSet101Rigid, 1 }, { (u8 *)gAttachmentSet102Rigid, 1 },
    { (u8 *)gAttachmentSet103Animated, 1 },
    { (u8 *)gAttachmentSet104Animated, 1 },
    { (u8 *)gAttachmentSet105Rigid, 1 },
    { (u8 *)gAttachmentSet106Rigid, 1 }, { (u8 *)gAttachmentSet107Rigid, 1 }, { (u8 *)gAttachmentSet108Rigid, 1 },
    { (u8 *)gAttachmentSet109Rigid, 1 }, { (u8 *)gAttachmentSet110Rigid, 1 }, { (u8 *)gAttachmentSet111Rigid, 1 },
    { (u8 *)gAttachmentSet112Rigid, 1 }, { (u8 *)gAttachmentSet113Rigid, 1 }, { (u8 *)gAttachmentSet114Rigid, 1 },
    { (u8 *)gAttachmentSet115Rigid, 1 },
    { (u8 *)gAttachmentSet116Animated, 1 },
    { (u8 *)gAttachmentSet117Animated, 1 },
    { (u8 *)gAttachmentSet118AppearanceRigid, 1 },
    { (u8 *)gAttachmentSet119AppearanceRigid, 1 },
    { (u8 *)gAttachmentSet120AppearanceRigid, 1 },
    { (u8 *)gAttachmentSet121Rigid, 1 }, { (u8 *)gAttachmentSet122Rigid, 1 }, { (u8 *)gAttachmentSet123Rigid, 1 },
    { (u8 *)gAttachmentSet124Rigid, 1 }, { (u8 *)gAttachmentSet125Rigid, 1 }, { (u8 *)gAttachmentSet126Rigid, 1 },
    { (u8 *)gAttachmentSet127Rigid, 1 }, { (u8 *)gAttachmentSet128Rigid, 1 }, { (u8 *)gAttachmentSet129Rigid, 1 },
    { (u8 *)gAttachmentSet130Rigid, 1 }, { (u8 *)gAttachmentSet131Rigid, 1 }, { (u8 *)gAttachmentSet132Animated, 1 },
    { (u8 *)gAttachmentSet133Rigid, 1 }, { (u8 *)gAttachmentSet134Child, 1 }, { (u8 *)gAttachmentSet135Rigid, 1 },
    { (u8 *)gAttachmentSet136Rigid, 1 }, { (u8 *)gAttachmentSet137Rigid, 1 }, { (u8 *)gAttachmentSet138Rigid, 1 },
    { (u8 *)gAttachmentSet139Rigid, 1 }, { (u8 *)gAttachmentSet140Rigid, 1 }, { (u8 *)gAttachmentSet141Rigid, 1 },
    { (u8 *)gAttachmentSet142Rigid, 1 },
    { (u8 *)gAttachmentSet143Animated, 1 },
    { (u8 *)gAttachmentSet144Animated, 1 },
    { (u8 *)gAttachmentSet145Rigid, 1 }, { (u8 *)gAttachmentSet146Rigid, 1 }, { (u8 *)gAttachmentSet147Rigid, 1 },
    { (u8 *)gAttachmentSet148Rigid, 1 }, { (u8 *)gAttachmentSet149Rigid, 1 }, { (u8 *)gAttachmentSet150Rigid, 1 },
    { (u8 *)gAttachmentSet151Rigid, 1 }, { (u8 *)gAttachmentSet152Rigid, 1 }, { (u8 *)gAttachmentSet153Rigid, 1 },
    { (u8 *)gAttachmentSet154Rigid, 1 }, { (u8 *)gAttachmentSet155Rigid, 1 }, { (u8 *)gAttachmentSet156Rigid, 1 },
    { (u8 *)gAttachmentSet157Rigid, 1 }, { (u8 *)gAttachmentSet158Rigid, 1 }, { (u8 *)gAttachmentSet159Child, 1 },
    { (u8 *)gAttachmentSet160Rigid, 1 }, { (u8 *)gAttachmentSet161Rigid, 1 }, { (u8 *)gAttachmentSet162Rigid, 1 },
    { (u8 *)gAttachmentSet163Rigid, 1 }, { (u8 *)gAttachmentSet164Rigid, 1 }, { (u8 *)gAttachmentSet165Rigid, 1 },
    { (u8 *)gAttachmentSet166Rigid, 1 }, { (u8 *)gAttachmentSet167Rigid, 1 }, { (u8 *)gAttachmentSet168Animated, 1 },
    { (u8 *)gAttachmentSet169Animated, 1 },
    { (u8 *)gAttachmentSet170Rigid, 1 },
    { (u8 *)gAttachmentSet171Animated, 1 },
    { (u8 *)gAttachmentSet172Animated, 1 }, { (u8 *)gAttachmentSet173Rigid, 1 }, { (u8 *)gAttachmentSet174Rigid, 1 },
    { (u8 *)gAttachmentSet175Rigid, 1 },
};
