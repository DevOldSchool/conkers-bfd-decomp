#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/zones/zone_triggers.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_state_lifecycle_groups.md
 */

s32 zone_test_actor(Actor *, Zone *, s32);
s32 music_set_channel_volume(s32, s32, s32, s32);
void sound_stop_dynamic_at(s32, s16, s16, s16, s32);
void zone_activate_sound(Zone *);

void zone_update_all(s32 frameTicks) {
    u32 index;
    s32 remaining;

    for (index = 0; index < gZoneCount; index++) {
        switch (gZones[index].kindAndShape >> 2) {
        case ZONE_KIND_SOUND:
            if (gZones[index].unk_20 == 1) {
                gZones[index].unk_20 ^= 3;
            } else if (gZones[index].unk_20 == 2) {
                sound_stop_dynamic_at((gZones[index].unk_1C.w >> 16) & 0xFFFF, gZones[index].x, gZones[index].y, gZones[index].z, gZones[index].unk_18.w);
                gZones[index].unk_20 = 0;
            }
            if (gCutsceneState[0] == 1 && zone_test_actor(gActors, (&gZones[index]), 0) == 0) {
                zone_activate_sound((&gZones[index]));
            }
            break;
        case ZONE_KIND_TUNE_CHANNEL:
            if ((gZones[index].kindAndShape & 3) == 3) {
                gZones[index].unk_20 = 0;
            } else if (gZones[index].unk_20 == 1) {
                gZones[index].unk_20 = 2;
            } else if (gZones[index].unk_20 == 2 && music_set_channel_volume(gZones[index].subType, 0, gZones[index].unk_18.w, 0) != 0) {
                if (music_set_channel_volume(gZones[index].subType, 100, gZones[index].unk_1C.w, 0) != 0) {
                    gZones[index].unk_20 = 0;
                }
            }
            break;
        case ZONE_KIND_MINI_SHAPE:
            if (gZones[index].subType != 9) {
                remaining = gZones[index].unk_1C.w & 0xFF;
                if (remaining != 0) {
                    if (gZones[index].disabled == 0) {
                        remaining--;
                    } else {
                        remaining = 0;
                    }
                    gZones[index].unk_1C.w = (gZones[index].unk_1C.w & ~0xFF) | remaining;
                    if (remaining == 0) {
                        // RULE-EXCEPTION: once-used local, packed holds the reloaded word (0x150A0BD4 lw $v1,0x1C($v0)); inline and an unused declaration score 275; a function-scope copy or reusing remaining as (u32) also score 0 (plain s32 reuse 200)
                        u32 packed = gZones[index].unk_1C.w;

                        gCreatureFlockActive[(packed >> 8) & 0xFF] = 0;
                        gZones[index].unk_1C.w &= 0xFFFF0000;
                    }
                }
            }
            /* fallthrough */
        case ZONE_KIND_CAMERA:
            if (gZones[index].subType == 12 && gZones[index].disabled == 0) {
                s32 actorIndex;

                for (actorIndex = 0; actorIndex <= gViewLastIndex; actorIndex++) {
                    Camera *actor = &gCameras[actorIndex];

                    actor->keepOutX = gZones[index].x;
                    actor->keepOutY = gZones[index].y;
                    actor->keepOutZ = gZones[index].z;
                    actor->keepOutRadius = gZones[index].halfWidth;
                    actor->unk_949 = gZones[index].unk_18.w;
                    actor->keepOutActive = 1;
                }
            }
            break;
        }
    }
}

f32 math_cos(f32);                             /* extern */
f32 math_sin(f32);                             /* extern */

void zone_cache_rotation(Zone *zone) {
    f32 radians;

    radians = zone->pitch * 0.017453292f;
    zone->sinPitch = math_sin(radians);
    zone->cosPitch = math_cos(radians);
    radians = zone->yaw * 0.017453292f;
    zone->sinYaw = math_sin(radians);
    zone->cosYaw = math_cos(radians);
}
s32 math_approximate_length(s32, s32, s32);
void actor_reflection_queue(s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

void zones_queue_reflections(void) {
    u32 zoneIndex;
    s32 offset;
    s32 actorIndex;
    Actor *actor;
    Zone *zone;
    s16 vertical;
    s32 distance;
    f32 edge;

    for (zoneIndex = 0, offset = 0; zoneIndex < gZoneCount; zoneIndex++, offset += sizeof(Zone)) {
        zone = (Zone *)((u8 *)gZones + offset);
        if (zone->disabled == 0 && (zone->kindAndShape >> 2) == ZONE_KIND_REFLECTION) {
            for (actorIndex = 0; actorIndex != 25; actorIndex++) {
                actor = gActors + actorIndex;
                if (actor->interaction_state == 0) {
                    continue;
                }
                if ((actor->drawType == 0 || actor->drawType == 1) && zone_test_actor(actor, (Zone *)(offset + (u32)gZones), 1) == 0) {
                    zone = (Zone *)((u8 *)gZones + offset);
                    vertical = actor->y_position - zone->y;
                    if (zone->subType == 0) {
                        distance = math_approximate_length((s16)(actor->x_position - zone->x), vertical, (s16)(actor->z_position - zone->z));
                        zone = (Zone *)((u8 *)gZones + offset);
                        if (distance < zone->halfWidth) {
                            edge = zone->halfWidth * 0.2f;
                            if (edge > 100.0f) {
                                edge = 100.0f;
                            }
                            actor_reflection_queue(2, actorIndex, zone->x, zone->y, zone->z, 0.0f, zone->yaw, zone->halfWidth - edge, zone->halfWidth, 255.0f);
                        }
                    } else {
                        actor_reflection_queue(1, actorIndex, actor->x_position, actor->groundY, actor->z_position, 0.0f, 0.0f, 100.0f, 150.0f, 255.0f);
                    }
                }
            }
        }
    }
}
s32 zone_offset_pi_word(s32 word) {
    return word + 0x400;
}

void zone_apply_camera_flags(Camera *camera, Zone **zones, s32 count) {
    Actor actor;
    Zone *entry;

    actor.x_position = camera->position.x;
    actor.y_position = camera->position.y;
    actor.z_position = camera->position.z;
    actor.groundY = actor.y_position;
    actor.old_x_position = camera->previousPosition.x;
    actor.old_y_position = camera->previousPosition.y;
    actor.old_z_position = camera->previousPosition.z;
    camera->waterYOverride = -10000.0f;
    camera->availableModes &= ~0x40000;
    for (; count != 0; count--, zones++) {
        entry = *zones;
        if (entry != NULL && zone_test_actor(&actor, entry, 0) == 0) {
            entry = *zones;
            if ((entry->kindAndShape >> 2) != ZONE_KIND_CHARACTER_FLAGS) {
                continue;
            }
            switch (entry->subType) {
            case 2:
                camera->waterYOverride = (f32)(entry->height + entry->y);
                break;
            case 0:
                camera->availableModes |= 0x40000;
                break;
            case 6:
                camera->availableModes &= ~0x40000;
                break;
            }
        }
    }
}
typedef struct ZoneCandidateMask {
    u64 words[3];
} ZoneCandidateMask;

typedef struct GameCDE80Camera {
    u8 pad0[0x700];
    u16 zone;
} GameCDE80Camera;

typedef struct GameCDE80Rider {
    u8 pad0[0x4C];
    u16 angle;
    u8 pad4E[0x47];
    u8 zone;
    u8 unk96;
    u8 flip;
    u8 pad98[0x82];
    u8 unk11A;
} GameCDE80Rider;


u64 __ull_rshift(u64, u64);
u64 __ll_lshift(u64, u64);
void music_change(s32, s32, s32);
void __osPiGetAccess(void);
void __osPiRelAccess(void);
void osPiRawReadIo(s32, s32 *);
void cutscene_start(s32, s32, s32, s32, s32);
void player_begin_shrinking_death(Actor *);
void player_set_context_action(Actor *, Zone *, s32, s32, s32);
void player_clear_zone_actions(s32);
void actor_init_no_shove_flags(Actor *);
void zone_apply_camera_flags(Camera *, Zone **, s32);
void zone_spawn_creatures(Zone *, s32);
void camera_push_command(void *, s32, void *);
void rope_rider_enter_zone(Actor *, void *);

void zone_apply_actor_effect(Zone *, Actor *, s32, s64);
void zone_check_actor(Actor *actor) {
    u32 i;
    u32 base;
    u64 *current;
    u64 *previous;
    u32 best;
    s32 slot;
    s16 x;
    s16 y;
    s32 found;
    s16 z;
    GameCDE80Camera *camera;
    s32 k;
    ZoneCandidateMask mask;
    VolumeBounds *box;
    u64 bits;
    u64 prevBits;
    GameCDE80Rider *rider;
    u16 angle;
    s32 flip;
    u16 *entry;
    s32 slotIndex;
    s32 word;

    best = 1000;
    slot = actor->playerIndex;
    camera = (GameCDE80Camera *)actor->camera;
    if (camera == NULL) {
        slot = 0xFF;
    } else if (gZoneCameraFlagCount != 0) {
        zone_apply_camera_flags((Camera *)camera, gZoneCameraFlagZones, gZoneCameraFlagCount);
    }
    x = actor->x_position;
    y = actor->y_position;
    z = actor->z_position;
    if (actor->playerIndex != 0xFF) {
        player_clear_zone_actions(actor->playerIndex);
    }
    actor_init_no_shove_flags(actor);
    actor->minWaterY = -10000;
    gZoneActorCheckResetWord = 0;
    slotIndex = actor - gActors;
    found = 0;
    if (slotIndex < 16) {
        entry = &gZoneCachedBoundsPlusOne[slotIndex];
        if (*entry > 0) {
            box = &gZoneBounds[*entry - 1];
            if (box->minX < x && x < box->maxX && box->minY < y && y < box->maxY && box->minZ < z && z < box->maxZ) {
                for (i = 0; i < 3; i++) {
                    mask.words[i] = box->mask[i];
                }
                found = 1;
            }
        }
        *entry = 0;
    }
    if (!found) {
        for (i = 0; i < 3; i++) {
            mask.words[i] = gZoneBoundedMask[i];
        }
    }
    current = mask.words;
    bits = mask.words[0];
    for (i = 0, base = 0; i < gZoneCount; i++) {
        if (bits == 0) {
            bits = current[1];
            base += 64;
            i = base;
            current++;
            if (i >= gZoneCount) {
                continue;
            }
        }
        if (bits & 1) {
            box = &gZoneBounds[i];
            if (box->minX < x && x < box->maxX && box->minY < y && y < box->maxY && box->minZ < z && z < box->maxZ) {
                for (k = 0; k < 3; k++) {
                    mask.words[k] &= box->mask[k];
                }
                if (slotIndex < 16 && box->count < best) {
                    gZoneCachedBoundsPlusOne[slotIndex] = i + 1;
                    best = box->count;
                }
            } else {
                *current ^= __ll_lshift(1, i - base);
            }
        }
        bits = __ull_rshift(bits, 1);
    }
    current = mask.words;
    base = 0;
    for (i = 0; i < 3; i++) {
        mask.words[i] |= gZoneAlwaysTestMask[i];
    }
    if (slotIndex < 16) {
        previous = ((u64 (*)[3])gZoneActorHitMasks)[slotIndex];
        prevBits = previous[0];
        previous[0] = 0;
    } else {
        // RULE-EXCEPTION: prevBits stays unset for actors past the 16 tracked slots; this path in the ROM
        // (0x150A1644) stores nothing to 0x80($sp), which is still read at 0x150A1D48
        previous = NULL;
    }
    bits = mask.words[0];
    for (i = 0; i < gZoneCount; i++) {
        if (bits == 0) {
            base += 64;
            i = base;
            if (i >= gZoneCount) {
                continue;
            }
            bits = current[1];
            current++;
            if (previous != NULL) {
                prevBits = previous[1];
                previous++;
                *previous = 0;
            }
        }
        if (bits & 1) {
            if (zone_test_actor(actor, (&gZones[i]), 0) == 0) {
                switch (gZones[i].kindAndShape >> 2) {
                case ZONE_KIND_CAMERA:
                    if (camera != NULL && gZones[i].subType != 12) {
                        camera_push_command(camera, 1, (&gZones[i]));
                        camera->zone = i;
                    }
                    break;
                case ZONE_KIND_CHARACTER_FLAGS:
                    switch (gZones[i].subType) {
                    case 0:
                        actor->noShoveFlags &= ~4;
                        break;
                    case 1:
                        actor->noShoveFlags &= ~2;
                        break;
                    case 2:
                        actor->minWaterY = gZones[i].y + gZones[i].height;
                        break;
                    case 3:
                        actor->noShoveFlags |= 2;
                        break;
                    case 4:
                        player_begin_shrinking_death(actor);
                        break;
                    case 5:
                        rider = (GameCDE80Rider *)actor->extension;
                        if (rider->zone == 0 && actor->stunned == 0 && actor->health != 0 && actor->disable_run == 0 &&
                            (rider->unk11A == 0 || gLevel == LEVEL_THE_WINDMILL) && actor->stickSpeed > 8.0f) {
                            f32 height;

                            height = gZones[i].y + gZones[i].height;
                            flip = 0;
                            angle = gZones[i].yaw * 182.04445f;
                            angle -= rider->angle;
                            if (height < actor->y_position + 250.0f && actor->heightAboveGround == 0.0f) {
                                angle -= 0x8000;
                                flip = 1;
                            }
                            if (angle > 0x2000 && angle < 0x6000) {
                                rider->flip = flip;
                                ((GameCDE80Rider *)actor->extension)->unk96 = 0;
                                actor->disable_jump = 0x12;
                                ((GameCDE80Rider *)actor->extension)->zone = i + 1;
                                if (gZones[i].unk_18.w != 0) {
                                    rider = (GameCDE80Rider *)actor->extension;
                                    rider->zone |= 0x80;
                                }
                            }
                        }
                        break;
                    case 6:
                        actor->noShoveFlags |= 4;
                        break;
                    case 7:
                        actor->movementControl |= 0x100000;
                        break;
                    case 8:
                        if (gZones[i].unk_18.w != 0) {
                            gShadowReducedProjectionMask |= 1 << slotIndex;
                        } else {
                            gShadowExcludedActors |= 1 << slotIndex;
                        }
                        break;
                    case 9:
                        actor->noShoveFlags |= 0x08000000;
                        break;
                    }
                    break;
                case ZONE_KIND_SOUND:
                    zone_activate_sound((&gZones[i]));
                    break;
                case ZONE_KIND_TUNE_CHANNEL:
                    if (gZones[i].unk_20 == 0) {
                        if (music_set_channel_volume(gZones[i].subType, 100, gZones[i].unk_18.w, 0) != 0) {
                            if (music_set_channel_volume(gZones[i].subType, 0, gZones[i].unk_1C.w, 0) != 0) {
                                gZones[i].unk_20 = 1;
                            }
                        }
                    } else {
                        gZones[i].unk_20 = 1;
                    }
                    break;
                case ZONE_KIND_TUNE:
                    if (slot != 0xFF && !(prevBits & 1)) {
                        music_change(gZones[i].subType, gZones[i].unk_18.w, gZones[i].unk_1C.w & 0xFF);
                        if (gZones[i].subType) {
                            music_set_channel_volume(gZones[i].subType, 0, gZones[i].unk_20 & 0xFFFF, 0);
                        }
                    }
                    break;
                case ZONE_KIND_AUDIO_CONTROL:
                    if (gZones[i].subType == 0) {
                        gSoundFxMixOffset = gZones[i].unk_18.w;
                    }
                    break;
                case ZONE_KIND_MINI_SHAPE:
                    zone_spawn_creatures((&gZones[i]), slot);
                    break;
                case ZONE_KIND_WARP:
                    __osPiGetAccess();
                    osPiRawReadIo(zone_offset_pi_word(0xB0000054), &word);
                    __osPiRelAccess();
                    if (zone_offset_pi_word(word) == 0x01090C2B && gCutsceneState[0] == 0 && actor->health != 0) {
                        // RULE-EXCEPTION: block-scoped local; without this block the constant 0xFF is loaded above the
                        // branch at 0x150A1BDC, but the ROM loads it below (0x150A1BE8) and leaves the delay slot at
                        // 0x150A1BF8 empty. The compare below reloads the zone table (0x150A1BC8). The table comes first in the
                        // address sum at 0x150A1BB8 (addu $v0,$t5,$s0); (&gZones[i]) here puts the index first and swaps the operands
                        Zone *zone = &gZones[0] + i;

                        player_request_warp(actor, zone->subType, zone->unk_18.w);
                        if (gLevel != gZones[i].subType) {
                            actor->immune = 0xFF;
                            actor->fallStartY = actor->y_position;
                        }
                    }
                    break;
                case ZONE_KIND_CONTEXT:
                    player_set_context_action(actor, (&gZones[i]), 1, gZones[i].subType, gZones[i].unk_18.w);
                    break;
                case ZONE_KIND_EFFECT:
                    zone_apply_actor_effect((&gZones[i]), actor, slot, prevBits);
                    break;
                case ZONE_KIND_NEUTRAL:
                    if (gZones[i].subType == 5) {
                        rope_rider_enter_zone(actor, (&gZones[i]));
                    }
                    break;
                case ZONE_KIND_CUTSCENE:
                    if (slot != 0xFF && !(prevBits & 1) && gMenuScreen == 0 && actor->health != 0 && gCutsceneState[0] == 0) {
                        if (gZones[i].subType == 0) {
                            gZones[i].disabled = 1;
                        }
                        cutscene_start(gLevel, gZones[i].unk_18.w, 0, 0, 0);
                        gZones[i].unk_1C.w++;
                    }
                    break;
                }
                if (previous != NULL) {
                    *previous |= __ll_lshift(1, i - base);
                }
            }
        }
        bits = __ull_rshift(bits, 1);
        prevBits = __ull_rshift(prevBits, 1);
    }
}

s32 math_approximate_distance(s32, s32, s32, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

/* A zero result means the actor is in the zone or has crossed its plane. */
s32 zone_test_actor(Actor *actor, Zone *zone, s32 useRadius) {
    s16 x, y, z, margin;
    s16 prevX, prevY, prevZ;
    f32 cos, sin;
    f32 temp, rotZ;
    f32 fraction;
    f32 prevTemp, prevRotZ;

    /* The US code reads zone->disabled before the two null checks. */
    if (zone->disabled == 1 || actor == NULL || zone == NULL) {
        return 1;
    }
    x = actor->x_position - zone->x;
    y = actor->y_position - zone->y;
    z = actor->z_position - zone->z;
    if (useRadius) {
        margin = actor->collisionRadius;
    } else {
        margin = 0;
    }

    if (!(zone->flags & 1) || (s32)actor->y_position - actor->groundY <= 5.0f) {
        switch (zone->kindAndShape & 3) {
            case 0: /* Cylinder */
                if (zone->pitch > 0.01f || zone->yaw > 0.01f) {
                    sin = zone->sinYaw;
                    cos = zone->cosYaw;
                    temp = x;
                    rotZ = z;
                    x = temp * cos - rotZ * sin;
                    rotZ = rotZ * cos + temp * sin;
                    sin = zone->sinPitch;
                    cos = zone->cosPitch;
                    temp = y;
                    z = rotZ * cos - temp * sin;
                    y = temp * cos + rotZ * sin;
                }
                if (math_approximate_distance(x, z, 0, 0) < zone->halfWidth + margin && y > 0 && y < zone->height) {
                    return 0;
                }
                break;
            case 1: /* Sphere */
                if (math_approximate_length(x, y, z) < zone->halfWidth + margin) {
                    return 0;
                }
                break;
            case 2: /* Box */
                sin = zone->sinYaw;
                cos = zone->cosYaw;
                temp = x;
                rotZ = z;
                x = temp * cos - rotZ * sin;
                if (x >= zone->halfWidth + margin || x <= -zone->halfWidth - margin) {
                    break;
                }
                rotZ = rotZ * cos + temp * sin;
                sin = zone->sinPitch;
                cos = zone->cosPitch;
                temp = y;
                z = rotZ * cos - temp * sin;
                if (z >= zone->halfDepth + margin || z <= -zone->halfDepth - margin) {
                    break;
                }
                y = temp * cos + rotZ * sin;
                if (y < zone->height && y > 0) {
                    return 0;
                }
                break;
            case 3: /* Test where the segment crosses the plane from negative Z. */
                prevX = actor->old_x_position - zone->x;
                prevY = actor->old_y_position - zone->y;
                prevZ = actor->old_z_position - zone->z;
                sin = zone->sinYaw;
                cos = zone->cosYaw;
                temp = x;
                rotZ = z;
                x = temp * cos - rotZ * sin;
                prevTemp = prevX;
                prevRotZ = prevZ;
                prevX = prevTemp * cos - prevRotZ * sin;
                rotZ = rotZ * cos + temp * sin;
                prevRotZ = prevRotZ * cos + prevTemp * sin;
                sin = zone->sinPitch;
                cos = zone->cosPitch;
                temp = y;
                z = rotZ * cos - temp * sin;
                prevTemp = prevY;
                prevZ = prevRotZ * cos - prevTemp * sin;
                if (prevZ < 0 && z >= 0) {
                    y = temp * cos + rotZ * sin;
                    prevY = prevTemp * cos + prevRotZ * sin;
                    fraction = (f32)prevZ / (prevZ - z);
                    if (fabsf(prevX + fraction * (x - prevX)) < zone->halfWidth) {
                        temp = prevY + fraction * (y - prevY);
                        if (temp >= 0.0f && temp < zone->height) {
                            return 0;
                        }
                    }
                }
                break;
        }
    }
    return 1;
}

void zone_activate_sound(Zone *entry) {
    Zone *zone = entry;

    if (zone->unk_20 == 0) {
        s32 flags;
        s32 farFlags;
        u32 packed;
        u8 mode;

        farFlags = 0;
        flags = 8;
        if (!(zone->kindAndShape & 3)) {
            farFlags = 0x8000;
        }
        mode = zone->subType;
        if ((mode >> 7) != 0) {
            flags = 0x108;
        }
        packed = zone->unk_1C.w;
        sound_start_dynamic(packed >> 16, zone->x, zone->y, zone->z, (mode & 0x7F) * 0x147,
                      zone->unk_18.w | farFlags, (u16)packed, 0, 0, 0, flags, 0);
        zone->unk_20 = 1;
    } else {
        zone->unk_20 = 1;
    }
}
s32 creature_flock_spawn(s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

void zone_spawn_creatures(Zone *spawnZone, s32 playerIndex) {
    Zone *zone = spawnZone;
    s32 mode;
    s32 low18;
    s32 half18;
    s32 byte1A;
    s32 byte1C;
    s32 byte1D;
    s32 state;
    s32 result;
    s32 count;

    if (playerIndex == 0xFF) {
        return;
    }
    if ((zone->unk_1C.w & 0xFF) == 0 || zone->subType == 9) {
        mode = zone->subType;
        low18 = zone->unk_18.w & 0xFF;
        half18 = zone->unk_18.h[0];
        byte1A = zone->unk_18.ub[2];
        byte1C = zone->unk_1C.ub[0];
        byte1D = zone->unk_1C.ub[1];
        state = zone->unk_20;
        result = creature_flock_spawn(zone->x, zone->y + byte1D * 16, zone->z, low18, mode, zone->halfWidth,
                                      playerIndex, half18, byte1A, byte1C, state);
        if (result != -1 && zone->subType != 9) {
            zone->unk_1C.w = (result << 8) | 0xF0 | (zone->unk_1C.w & 0xFFFF0000);
        }
    } else {
        count = zone->unk_1C.w & 0xFF;
        if (count < 2) {
            count = 2;
        }
        zone->unk_1C.w = (zone->unk_1C.w & ~0xFF) | count;
    }
}

void zone_try_screen_impact(s32, s32, s32);
void zone_fire_tracer(void *, s32, void *, u8);
void sound_play_at_actor(s32, void *, s32, s32, s32);
void tripwire_beams_check_actor(void *, s32);
void zone_dispatch_action(void *, void *);
void liquid_column_check_actor(void *, void *);

void zone_apply_actor_effect(Zone *event, Actor *actor, s32 slot, s64 prevBits) {
    u8 *color;

    switch (event->subType) {
    case 0:
        break;
    case 1:
        if (slot != 0xFF) {
            zone_try_screen_impact(slot, 0xFF, 0);
        }
        break;
    case 2:
        if (slot != 0xFF) {
            color = gViewTintOverrides[slot];
            color[0] = event->unk_18.w;
            color[1] = event->unk_1C.w;
            color[2] = event->unk_20;
        }
        break;
    case 3:
        if (slot != 0xFF) {
            zone_fire_tracer(actor, slot, event, event->unk_18.w);
        }
        break;
    case 6:
        {
            u8 *timer = &gZoneEffectTimer;

            if (!(prevBits & 1)) {
                *timer = 30;
                sound_play_at_actor(0x66F, actor, 0x5DC0, 0x190, 0x1F4);
            }
            *timer += gFrameTicks;
            if (*timer >= 31) {
                if (actor->airUsedTicks > 1440) {
                    actor->airUsedTicks = 1200;
                } else if (actor->airUsedTicks < 241) {
                    actor->airUsedTicks = 90;
                } else {
                    actor->airUsedTicks -= 240;
                }
                *timer = 0;
            }
        }
        break;
    case 8:
        tripwire_beams_check_actor(actor, (s32)event);
        break;
    case 9:
        zone_dispatch_action(actor, event);
        break;
    case 10:
        liquid_column_check_actor(actor, event);
        break;
    }
}
s32 zone_test_actor();

void zone_check_actor_warps(Actor *actor) {
    u32 index;

    if (actor->parentIndexPlusOne == 0) {
        index = 0;
        if (gZoneCount != 0) {
            do {
                if (((gZones[index].kindAndShape >> 2) == ZONE_KIND_WARP) &&
                    (zone_test_actor(actor, &gZones[index], 0) == 0)) {
                    player_request_warp(actor, gZones[index].subType, gZones[index].unk_18.w);
                }
                index++;
            } while (index < gZoneCount);
        }
    }
}
u64 __ll_lshift(u64, u64);

void zone_set_disabled(u32 zoneIndex, s32 disabled) {
    s32 i;

    zoneIndex &= 0xFFF;
    if (zoneIndex < gZoneCount) {
        gZones[zoneIndex].disabled = disabled;
    }
    if (disabled == 1) {
        for (i = 0; i < 16; i++) {
            ((u64 (*)[3])gZoneActorHitMasks)[i][zoneIndex >> 6] &= ~__ll_lshift(1, zoneIndex & 0x3F);
        }
    }
}

void zone_update_value_and_subtype(s32 zoneIndex, s32 value, s32 subType) {
    u32 index;

    zoneIndex &= 0xFFF;
    index = zoneIndex;
    if (index < (u32) gZoneCount) {
        if (value != -1) {
            gZones[index].unk_18.w = value;
        }
        if (subType != -1) {
            gZones[index].subType = subType;
        }
        gZones[index].unk_1C.w = 0;
    }
}
u64 __ull_rshift(u64, u64);

s32 zone_test_actor_by_index(u32 arg0, u32 arg1) {
    arg1 &= 0xFFF;
    if (gZoneCount < arg1) {
        return 1;
    }
    if (arg0 < 0x10U && (gPlayerMask & (1 << arg0))) {
        if (__ull_rshift(((u64 (*)[3])gZoneActorHitMasks)[arg0][arg1 >> 6], arg1 & 0x3F) & 1) {
            return 0;
        }
        return 1;
    }
    return zone_test_actor(gActors + arg0, &gZones[arg1], 1);
}
u64 __ull_rshift(u64, u64);

typedef struct GameA2AECRow {
    s32 words[6];
} GameA2AECRow;

u32 zone_find_first_actor_hit(u32 actorIndex, s32 zoneCount, s32 *zoneIds) {
    u32 index;
    s32 count;

    if (actorIndex < 0x10U && (gPlayerMask & (1 << actorIndex))) {
        for (count = 0; count < zoneCount; count++) {
            index = zoneIds[count] & 0xFFF;
            if (index < gZoneCount) {
                if (__ull_rshift(((u64 (*)[3])gZoneActorHitMasks)[actorIndex][index >> 6], index & 0x3F) & 1) {
                    return index;
                }
            }
        }
    } else {
        for (count = 0; count < zoneCount; count++) {
            index = zoneIds[count] & 0xFFF;
            if (index < gZoneCount &&
                zone_test_actor(&gActors[actorIndex],
                               &gZones[index], 1) == 0) {
                return index;
            }
        }
    }
    return -1U;
}

u64 __ull_rshift(u64, u64);

s32 zone_find_first_player(s32 zoneIndex) {
    s32 i;
    u32 index;

    zoneIndex &= 0xFFF;
    index = zoneIndex;

    if (gZoneCount < index) {
        return -1;
    }
    for (i = 0; i != 16; i++) {
        if (gPlayerState.playerMask & (1 << i)) {
            if (__ull_rshift(((u64 (*)[3])gZoneActorHitMasks)[i][index >> 6], index & 0x3F) & 1) {
                return i;
            }
        }
    }
    return -1;
}

s32 zone_test_camera_by_index(s32 cameraIndex, s32 zoneIndex) {
    Camera *source;
    Actor actor;

    source = &gCameras[cameraIndex];
    zoneIndex &= 0xFFF;
    if ((u32) gZoneCount < (u32)zoneIndex) {
        return 1;
    }
    actor.x_position = source->position.x;
    actor.y_position = source->position.y;
    actor.z_position = source->position.z;
    actor.groundY = actor.y_position;
    actor.old_x_position = source->previousPosition.x;
    actor.old_y_position = source->previousPosition.y;
    actor.old_z_position = source->previousPosition.z;
    return zone_test_actor(&actor, &gZones[zoneIndex], 0);
}

/* Test which side of the rotated zone plane contains the point. */
s32 zone_test_plane_side(Zone *zone, f32 x, f32 y, f32 z) {
    f32 sin;
    f32 cos;
    f32 originalX;
    f32 rotZ;
    f32 rotY;

    x -= zone->x;
    y -= zone->y;
    /* At 0x150A2E88 the US code subtracts zone Z from the adjusted Y. */
    z = y - zone->z;
    sin = zone->sinYaw;
    cos = zone->cosYaw;
    /* Same yaw rotation as zone_test_actor. Only its Z result reaches the pitch test. */
    originalX = x;
    x = originalX * cos - z * sin;
    rotZ = z * cos + originalX * sin;
    sin = zone->sinPitch;
    cos = zone->cosPitch;
    rotY = rotZ * cos - y * sin;
    if (0.0f >= rotY) {
        return 1;
    }
    return 0;
}

s32 zone_test_plane_side(Zone *, f32, f32, f32);

s32 zone_test_actor_plane_side(s32 actorIndex, s32 zoneIndex) {
    Actor *actor;

    zoneIndex &= 0xFFF;
    if (gZoneCount < (u32)zoneIndex) {
        return 1;
    }
    if ((gZones[zoneIndex].kindAndShape & 3) == 3) {
        actor = gActors + actorIndex;
        return zone_test_plane_side(&gZones[zoneIndex], actor->x_position, actor->y_position, actor->z_position);
    }
    return 0;
}

s32 zone_test_camera_plane_side(s32 cameraIndex, s32 zoneIndex) {
    Camera *camera;

    camera = &gCameras[cameraIndex];
    zoneIndex &= 0xFFF;
    if (gZoneCount < zoneIndex) {
        return 1;
    }
    if ((gZones[zoneIndex].kindAndShape & 3) == 3) {
        return zone_test_plane_side(&gZones[zoneIndex], camera->position.x, camera->position.y, camera->position.z);
    }
    return 0;
}
s32 zone_point_in_neutral_subtype(s32 subType, s16 x, s16 y, s16 z) {
    u32 i;
    Actor actor;

    actor.x_position = (f32)x;
    actor.old_x_position = (f32)x;
    actor.y_position = (f32)y;
    actor.groundY = (f32)y;
    actor.old_y_position = (f32)y;
    actor.z_position = (f32)z;
    actor.old_z_position = (f32)z;
    for (i = 0; i < gZoneCount; i++) {
        if ((gZones[i].disabled == 0) &&
            (((s32)gZones[i].kindAndShape >> 2) == ZONE_KIND_NEUTRAL) &&
            (subType == gZones[i].subType) &&
            (zone_test_actor(&actor, &gZones[i], 0) == 0)) {
            return 1;
        }
    }
    return 0;
}
Zone *zone_find_at_point(s32 kind, s32 subType, s32 x, s32 y, s32 z) {
    u32 i;
    Actor actor;

    actor.x_position = (f32)x;
    actor.old_x_position = (f32)x;
    actor.y_position = (f32)y;
    actor.groundY = (f32)y;
    actor.old_y_position = (f32)y;
    actor.z_position = (f32)z;
    actor.old_z_position = (f32)z;
    for (i = 0; i < gZoneCount; i++) {
        if ((gZones[i].disabled == 0) &&
            (kind == ((s32)gZones[i].kindAndShape >> 2)) &&
            (subType == gZones[i].subType) &&
            (zone_test_actor(&actor, &gZones[i], 0) == 0)) {
            return &gZones[i];
        }
    }
    return NULL;
}

s32 zone_test_actor(Actor *, Zone *, s32); /* extern */

s32 zone_contains_point(Zone *zone, s32 x, s32 y, s32 z) {
    Actor actor;

    actor.x_position = (f32)x;
    actor.y_position = (f32)y;
    actor.z_position = (f32)z;
    actor.old_z_position = (f32)z;
    actor.groundY = (f32)y;
    actor.old_y_position = (f32)y;
    actor.old_x_position = (f32)x;
    if (zone_test_actor(&actor, zone, 0) == 0) {
        return 1;
    }
    return 0;
}

void zone_get_parameters(s32 zoneIndex, s32 *subType, s32 *value, s32 *settings, s32 *state) {
    *subType = gZones[zoneIndex].subType;
    *value = gZones[zoneIndex].unk_18.w;
    *settings = gZones[zoneIndex].unk_1C.w;
    *state = gZones[zoneIndex].unk_20;
}
void zone_set_parameters(s32 zoneIndex, u16 mask, s32 subType, s32 value, s32 settings, s32 state) {
    if (mask & 1) {
        gZones[zoneIndex].subType = subType;
    }
    if (mask & 2) {
        gZones[zoneIndex].unk_18.w = value;
    }
    if (mask & 4) {
        gZones[zoneIndex].unk_1C.w = settings;
    }
    if (mask & 8) {
        gZones[zoneIndex].unk_20 = state;
    }
}
void zone_set_position(s32 zoneIndex, s16 x, s16 y, s16 z) {
    gZones[zoneIndex].x = x;
    gZones[zoneIndex].y = y;
    gZones[zoneIndex].z = z;
}
