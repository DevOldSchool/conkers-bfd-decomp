#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/task_and_zone_setup.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_early_callback_state_groups.md
 */

void bzero(void *, s32);
void event_scripts_update(s32);
void task_move_done_bits(void);
void event_counters_reset(void);

void task_reset_all(void) {
    task_move_done_bits();
    bzero(gTaskDoneBits, 0x1B);
    bzero(gTaskResetBuffer, 0x10);
    bzero(gKnownActions, 9);
    bzero(gTaskStates, 0xCC);
    gSavingDisabled = 0;
}
void tasks_init(void) {
    event_scripts_update(1);
    bzero(&gEventScripts, 0xC);
    event_counters_reset();
    gCameraSceneReturnYaw = 999.0f;
    gTaskInitByte0 = 0xA;
    gTaskInitByte1 = 6;
    gEventInterpreterFrame = 0;
    gSavingDisabled = 0;
}
void task_start_level_list(s16, s32);
EventScript *task_find_script(s16);

void task_start_level_scripts(void) {
    s32 index;
    s32 offset;
    EventScript *node;

    index = 0;
    offset = 0;
    if ((s32) gLevelTaskCount > 0) {
        do {
            node = task_find_script(*(s16 *) ((u8 *) gLevelTasks + offset));
            if ((node != 0) && (node->key & TASK_FLAG_PURGE_BETWEEN_SECTIONS)) {
                node->scene = gLevel;
            }
            index += 1;
            offset += 2;
        } while (index < (s32) gLevelTaskCount);
    }
    event_scripts_update(0);
    task_start_level_list(*(s16 *) ((u8 *) &gLevel + 2), 1);
}

void *memory_alloc(s32, s32, s32, s32);
void zones_build_bounds(Zone *, s32);
s32 asset_load_path(s32 *, s32, ...);

void zones_load(s32 level) {
    s32 offset;
    u32 index;
    s32 type;
    Zone *entry;
    u32 count;

    gZoneCount = asset_load_path((s32 *)&gZones, 3, 12, level, 5);
    count = gZoneCount / sizeof(Zone);
    gZoneCount = count;
    zones_build_bounds(gZones, count);
    gZoneCameraFlagCount = 0;
    gZoneCameraFlagZones = 0;
    index = 0;
    if (gZoneCount != 0) {
        offset = 0;
        do {
            index++;
            entry = (Zone *)((u8 *)gZones + offset);
            if ((entry->kindAndShape >> 2) == ZONE_KIND_CHARACTER_FLAGS && (entry->subType == 2 || entry->subType == 0 || entry->subType == 6)) {
                gZoneCameraFlagCount++;
            }
            // RULE-EXCEPTION: direct read beside its copy, the reference loads entry->kindAndShape again after the gZoneCameraFlagCount store (0x15017A08 lbu $a0,0x15($v1)); assigning type before the first test scores 650 and testing without the local scores 20
            type = entry->kindAndShape >> 2;
            if (type == ZONE_KIND_SOUND || type == ZONE_KIND_TUNE_CHANNEL) {
                entry->unk_20 = 0;
            }
            offset += sizeof(Zone);
        } while (index < gZoneCount);
    }
    if (gZoneCameraFlagCount != 0) {
        gZoneCameraFlagZones = memory_alloc(gZoneCameraFlagCount * 4, 1, 0, 0);
        if (gZoneCameraFlagZones != NULL) {
            Zone **out = gZoneCameraFlagZones;

            index = 0;
            if (gZoneCount != 0) {
                offset = 0;
                do {
                    index++;
                    entry = (Zone *)((u8 *)gZones + offset);
                    if ((entry->kindAndShape >> 2) == ZONE_KIND_CHARACTER_FLAGS && (entry->subType == 2 || entry->subType == 0 || entry->subType == 6)) {
                        *out = (Zone *)(offset + (u32)gZones);
                        out++;
                    }
                    offset += sizeof(Zone);
                } while (index < gZoneCount);
            }
        }
    }
    bzero(gZoneActorHitMasks, 0x180);
    bzero(gZoneCachedBoundsPlusOne, 0x20);
}

void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
void matrix_multiply(void *, void *, void *);
void matrix_scale(void *, f32, f32, f32);
void matrix_translate(void *, f32, f32, f32);
void matrix_rotate(void *, f32, f32, f32);

void zone_cache_rotation(Zone *);
void zone_compute_bounds(Zone *arg0, VolumeBounds *arg1);
void zones_build_bounds(Zone *arg0, s32 arg1) {
    s32 i;
    s32 j;
    Zone *entry;
    u64 *outerBits;
    u64 *innerBits;
    u64 *dest;
    u64 outerMask;
    u64 innerMask;

    gZoneBounds = memory_alloc(arg1 * sizeof(VolumeBounds), 1, 1, 0);
    for (i = 0; i < arg1; i++) {
        zone_cache_rotation(arg0 + i);
        zone_compute_bounds(arg0 + i, &gZoneBounds[i]);
    }
    bzero(gZoneAlwaysTestMask, 0x18);
    for (i = 0; i < arg1; i++) {
        entry = arg0 + i;
        if (((entry->kindAndShape & 3) == 3 || (entry->flags & 8)) && !(entry->flags & 4)) {
            gZoneAlwaysTestMask[i >> 6] |= (u64)1 << (i & 0x3F);
        }
    }
    bzero(gZoneBoundedMask, 0x18);
    for (i = 0; i < arg1; i++) {
        entry = arg0 + i;
        if ((entry->kindAndShape & 3) != 3 && !(entry->flags & 8) && !(entry->flags & 4)) {
            gZoneBoundedMask[i >> 6] |= (u64)1 << (i & 0x3F);
        }
    }
    outerBits = gZoneBoundedMask;
    outerMask = 1;
    for (i = 0; i < arg1; i++) {
        innerBits = gZoneBoundedMask;
        gZoneBounds[i].count = 0;
        if (*outerBits & outerMask) {
            innerMask = 1;
            dest = &gZoneBounds[i].mask[0];
            bzero(gZoneBounds[i].mask, 0x18);
            for (j = 0; j < arg1; j++) {
                if (*innerBits & innerMask) {
                    if (((gZoneBounds[j].minX >= gZoneBounds[i].minX && gZoneBounds[j].minX < gZoneBounds[i].maxX) || (gZoneBounds[j].minX < gZoneBounds[i].minX && gZoneBounds[i].minX < gZoneBounds[j].maxX) ||
                         (gZoneBounds[i].minX < gZoneBounds[j].maxX && gZoneBounds[j].maxX < gZoneBounds[i].maxX)) &&
                        ((gZoneBounds[j].minY >= gZoneBounds[i].minY && gZoneBounds[j].minY < gZoneBounds[i].maxY) || (gZoneBounds[j].minY < gZoneBounds[i].minY && gZoneBounds[i].minY < gZoneBounds[j].maxY) ||
                         (gZoneBounds[i].minY < gZoneBounds[j].maxY && gZoneBounds[j].maxY < gZoneBounds[i].maxY)) &&
                        ((gZoneBounds[j].minZ >= gZoneBounds[i].minZ && gZoneBounds[j].minZ < gZoneBounds[i].maxZ) || (gZoneBounds[j].minZ < gZoneBounds[i].minZ && gZoneBounds[i].minZ < gZoneBounds[j].maxZ) ||
                         (gZoneBounds[i].minZ < gZoneBounds[j].maxZ && gZoneBounds[j].maxZ < gZoneBounds[i].maxZ))) {
                        *dest |= innerMask;
                        gZoneBounds[i].count++;
                    }
                }
                innerMask <<= 1;
                if (innerMask == 0) {
                    innerBits++;
                    dest++;
                    innerMask = 1;
                }
            }
        }
        outerMask <<= 1;
        if (outerMask == 0) {
            outerBits++;
            outerMask = 1;
        }
    }
}

void zone_compute_bounds(Zone *zone, VolumeBounds *bounds) {
    s32 i;
    s32 shape;
    s32 invalid;
    s32 minX, maxX, minY, maxY, minZ, maxZ;
    f32 transform[4][4];
    f32 rotation[4][4];
    f32 signX, signY, signZ;
    f32 x, y, z;

    invalid = 0;
    shape = zone->kindAndShape & 3;
    switch (shape) {
    default:
        invalid = 1;
        break;
    case 0:
        matrix_translate(rotation, 0.0f, 1.0f, 0.0f);
        matrix_scale(transform, zone->halfWidth, zone->height * 0.5f, zone->halfWidth);
        matrix_multiply(rotation, transform, transform);
        matrix_rotate(rotation, zone->pitch, zone->yaw, 0.0f);
        matrix_multiply(transform, rotation, transform);
        break;
    case 1:
        matrix_scale(transform, zone->halfWidth, zone->halfWidth, zone->halfWidth);
        break;
    case 2:
        matrix_translate(rotation, 0.0f, 1.0f, 0.0f);
        matrix_scale(transform, zone->halfWidth, zone->height * 0.5f, zone->halfDepth);
        matrix_multiply(rotation, transform, transform);
        matrix_rotate(rotation, zone->pitch, zone->yaw, 0.0f);
        matrix_multiply(transform, rotation, transform);
        break;
    }
    minZ = 0;
    minY = 0;
    minX = 0;
    maxZ = 0;
    maxY = 0;
    maxX = 0;
    if (!invalid) {
        for (i = 0; i < 8; i++) {
            if (i & 1) {
                signX = 1.0f;
            } else {
                signX = -1.0f;
            }
            if (i & 2) {
                signY = 1.0f;
            } else {
                signY = -1.0f;
            }
            if (i & 4) {
                signZ = 1.0f;
            } else {
                signZ = -1.0f;
            }
            matrix_transform_point(transform, signX, signY, signZ, &x, &y, &z);
            if (x < minX) {
                minX = x;
            } else if (maxX < x) {
                maxX = x;
            }
            if (y < minY) {
                minY = y;
            } else if (maxY < y) {
                maxY = y;
            }
            if (z < minZ) {
                minZ = z;
            } else if (maxZ < z) {
                maxZ = z;
            }
        }
    }
    bounds->minX = zone->x + minX;
    bounds->maxX = zone->x + maxX;
    bounds->minY = zone->y + minY;
    bounds->maxY = zone->y + maxY;
    bounds->minZ = zone->z + minZ;
    bounds->maxZ = zone->z + maxZ;
}
