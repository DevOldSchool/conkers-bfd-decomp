#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_zone.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

void zone_set_position(s32, s16, s16, s16);
void tripwire_beam_send_command(s32, void *);
void zone_set_disabled(u32, s32);
void zone_update_value_and_subtype(s32, s32, s32);
void zone_set_parameters(s32, u16, s32, s32, s32, s32);

typedef struct EventZoneQuery {
    u8 unk_0[8];
    s32 value;
    s32 flag;
} EventZoneQuery;

Actor *actor_find_by_spawn_index(s32);
s32 zone_test_actor_by_index(u32, u32);
s32 zone_test_camera_by_index(s32, s32);
s32 zone_test_actor_plane_side(s32, s32);
s32 zone_test_camera_plane_side(s32, s32);
s32 zone_find_first_player(s32);
void zone_get_parameters(s32, s32 *, s32 *, s32 *, s32 *);

s32 event_command_zone(s32 zoneIndex, s32 command, s32 *args) {
    s32 value;
    s32 beamCommand;
    s32 invertedFlag;

    switch (command) {
    case 0:
        zone_set_disabled(zoneIndex, 0);
        return 1;
    case 1:
        zone_set_disabled(zoneIndex, 1);
        return 1;
    case 2:
        zone_update_value_and_subtype(zoneIndex, args[2], args[3]);
        return 1;
    case 3:
        zone_set_position(zoneIndex, args[2], args[3], args[4]);
        break;
    case 4:
        zone_set_parameters(zoneIndex, args[2], args[3], args[4], args[5], args[6]);
        break;
    case 5:
        value = args[2];
        if (value == 0x3E7) {
            beamCommand = 2;
        } else {
            if (value != 0) {
                invertedFlag = 0;
            } else {
                invertedFlag = 1;
            }
            beamCommand = invertedFlag;
        }
        tripwire_beam_send_command(beamCommand, &gZones[zoneIndex]);
        break;
    }
    return 0;
}
s32 event_query_zone(s32 zoneIndex, u32 query, EventZoneQuery *args) {
    switch (query) {
    case 6: {
        s32 ret;
        s32 id;
        s32 result;
        s32 type;

        id = args->value & 0xFFFF0FFF;
        type = args->value & 0xF000;
        switch (type) {
        case 0x2000: {
            Actor *actor;

            actor = actor_find_by_spawn_index(id);
            if (actor == 0) {
                return 0;
            }
            result = zone_test_actor_by_index(actor - gActors, zoneIndex);
        }
            break;
        case 0x9000:
            result = zone_test_camera_by_index(id, zoneIndex);
            break;
        }
        if (result == 0) {
            ret = 1;
        } else {
            ret = 0;
        }
        return ret;
    }
    case 8: {
        s32 a, b, c, d;

        zone_get_parameters(zoneIndex, &a, &b, &c, &d);
        if (c != 0 && gCutsceneState[0] == 0) {
            return 1;
        }
        break;
    }
    case 9: {
        s32 a, b, c, d;

        zone_get_parameters(zoneIndex, &a, &b, &c, &d);
        if (c != 0 && gCutsceneState[0] == 1) {
            return 1;
        }
        break;
    }
    case 10: {
        s32 x;
        s32 z;

        x = gZones[zoneIndex].x;
        z = gZones[zoneIndex].z;
        return (x << 16) | (z & 0xFFFF);
    }
    case 11:
    case 12: {
        Actor *actor;
        s32 index;

        actor = gActors;
        for (index = 0; index < 25; index++, actor++) {
            if (args->value == actor->interaction_state && zone_test_actor_by_index(index, zoneIndex) == 0) {
                if (query == 11) {
                    return actor->spawnIndex | 0x2000;
                }
                return actor->unique_id;
            }
        }
        return 0;
    }
    case 7:
        return gZones[zoneIndex].disabled;
    case 13: {
        s32 value;
        s32 id;
        s32 result;
        s32 type;
        Actor *actor;

        id = args->value & 0xFFFF0FFF;
        type = args->value & 0xF000;
        switch (type) {
        case 0x2000:
            actor = actor_find_by_spawn_index(id);
            result = zone_test_actor_plane_side(actor - gActors, zoneIndex);
            break;
        case 0x9000:
            result = zone_test_camera_plane_side(id, zoneIndex);
            break;
        }
        return result;
    }
    case 14:
        return gZones[zoneIndex].y;
    case 15:
        if (zone_find_first_player(zoneIndex) == -1) {
            return 0;
        }
        return 1;
    case 16:
        if (zone_find_first_player(zoneIndex) == -1) {
            s32 index;

            for (index = 0; index < gPlayerCount; index++) {
                if (zone_test_camera_by_index(index, zoneIndex) == 0) {
                    if (gEventArgumentCount == 2) {
                        return 1;
                    }
                    if (args->flag != 0) {
                        if (gActors[index].extension->currentAction != 3 &&
                            zone_test_camera_by_index(index, args->value & 0xFFFF0FFF) == 0) {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                }
            }
            return 0;
        }
        return 1;
    case 17:
        if (args->value == 0) {
            return gZones[zoneIndex].subType;
        }
        if (args->value == 1) {
            return gZones[zoneIndex].unk_18.w;
        }
        if (args->value == 2) {
            return gZones[zoneIndex].unk_1C.w;
        }
        if (args->value == 3) {
            return gZones[zoneIndex].unk_20;
        }
        break;
    case 18:
        return gZones[zoneIndex].yaw;
    }
    return 0;
}
