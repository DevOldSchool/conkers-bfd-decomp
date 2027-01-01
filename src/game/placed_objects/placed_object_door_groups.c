#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/placed_objects/placed_object_door_groups.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_record_transform_state_groups.md
 */

void placed_object_reset_door_groups(void) {
    gPlacedObjectDoorCount = 0;
}

typedef struct PlacedObjectDoor {
    u8 unk_00[4];
    f32 angleY;
    u8 unk_08[0x34];
    s32 settings;
    u8 unk_40[0x33];
    u8 state;
} PlacedObjectDoor;

typedef struct PlacedObjectDoorGroupEntry {
    PlacedObjectDoor *door;
    s32 initialGroup;
} PlacedObjectDoorGroupEntry;

extern PlacedObjectDoorGroupEntry gPlacedObjectDoorGroups[4];

void placed_object_sync_door_group(PlacedObjectDoor *door, s32 initialMode) {
    s8 group;
    s32 mode;
    s32 flag;
    s32 added;
    s32 index;
    s32 i;
    s32 otherMode;

    // RULE-EXCEPTION: value-neutral & 0xFF, ugen spends one temporary on it, so 0x1511F9A8 shifts into $t7; without it sra $t6 and the score is 340
    group = (door->settings >> 16) & 0xFF;
    added = 0;
    mode = door->state & 3;
    flag = door->state & 4;
    for (index = 0; index < gPlacedObjectDoorCount; index++) {
        if (gPlacedObjectDoorGroups[index].door == door) {
            break;
        }
    }
    if (index == gPlacedObjectDoorCount) {
        if (index >= 4) {
            return;
        }
        gPlacedObjectDoorGroups[index].door = door;
        gPlacedObjectDoorGroups[index].initialGroup = group;
        gPlacedObjectDoorCount++;
        added = 1;
    }
    if (group >= 0) {
        if (added) {
            if (group == gFirstActorExtension->respawnIndex) {
                if (initialMode == 0) {
                    if (mode != 0 && mode != 1) {
                        mode = 1;
                    }
                    door->angleY = (f32)((s32)((u32)door->settings << 22) >> 22);
                } else if (initialMode == 1) {
                    mode = 3;
                } else if (initialMode == 2) {
                    mode = 2;
                } else if (initialMode == 3) {
                    if (mode != 0 && mode != 1) {
                        if (flag != 0) {
                            mode = 1;
                        }
                    } else if (flag == 0) {
                        mode = 3;
                    }
                    door->angleY = (f32)((s32)((u32)door->settings << 22) >> 22);
                }
            } else if (initialMode == 0 || initialMode == 2 || initialMode == 3) {
                if (initialMode != 3 || flag != 0) {
                    mode = 0;
                } else {
                    mode = 3;
                }
            }
        } else if (mode == 1 || mode == 2) {
            for (i = 0; i < gPlacedObjectDoorCount; i++) {
                if (i != index && gPlacedObjectDoorGroups[i].initialGroup == group &&
                    (flag != 0 || !(gPlacedObjectDoorGroups[i].door->state & 4))) {
                    otherMode = gPlacedObjectDoorGroups[i].door->state & 3;
                    if (!(otherMode == 3 && mode == 2) &&
                        !(otherMode == 0 && mode == 1)) {
                        gPlacedObjectDoorGroups[i].door->state &= ~3;
                        gPlacedObjectDoorGroups[i].door->state |= mode;
                    }
                }
            }
        }
    }
    door->state &= ~3;
    door->state |= mode;
}
