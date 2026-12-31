#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_placed_object.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

typedef struct PlacedObjectEventArgs {
    s32 args[5];
} PlacedObjectEventArgs;

s32 path_node_get_position(s32, f32 *, f32 *, f32 *);
s32 path_node_find_index_by_id(s32);
void object_blend_vertex_colors(s32, s32, s32);
void placed_object_create_shot_impact(PlacedObject *);

s32 event_command_placed_object(s32 objectId, s32 command, PlacedObjectEventArgs *packet) {
    PlacedObject *object;
    f32 x;
    f32 y;
    f32 z;
    s32 *args;

    object = placed_object_find_by_id(objectId);
    if (object == NULL) {
        return 0;
    }
    args = packet->args;
    switch (command) {
    case 0:
        object->disabled = 0;
        if (object->update != NULL) {
            object->viewMask |= 0xF;
        }
        return 1;
    case 1:
        object->disabled = 1;
        return 1;
    case 2:
        if (args[2] != 0x7FFFFFFF) {
            object->x = args[2];
        }
        if (args[3] != 0x7FFFFFFF) {
            object->y = args[3];
        }
        if (args[4] != 0x7FFFFFFF) {
            object->z = args[4];
        }
        return 1;
    case 12: {
        s32 index;

        index = path_node_find_index_by_id(args[2]);
        if (index != -1) {
            path_node_get_position(index, &x, &y, &z);
            object->x = x;
            object->y = args[3] + (s16)y;
            object->z = z;
        }
        return 1;
    }
    case 3:
        if (args[2] != 2013265920.0f) {
            object->unk_7C.f = args[2] / 65536.0f;
        }
        if (args[3] != 2013265920.0f) {
            object->unk_80.f = args[3] / 65536.0f;
        }
        if (args[4] != 2013265920.0f) {
            object->unk_84.f = args[4] / 65536.0f;
        }
        return 1;
    case 4:
        if (args[2] != 0x7FFFFFFF) {
            object->unk_7C.w = args[2];
        }
        if (args[3] != 0x7FFFFFFF) {
            object->unk_80.w = args[3];
        }
        if (args[4] != 0x7FFFFFFF) {
            object->unk_84.w = args[4];
        }
        return 1;
    case 5:
        object->settings.w = args[2];
        return 1;
    case 6:
        object->state &= ~3;
        object->state |= args[2] & 3;
        return 1;
    case 7:
        if (args[2] != 0) {
            object->state |= 4;
        } else {
            object->state &= ~4;
        }
        return 1;
    case 8:
        object->settings.w &= 0xFFFF;
        object->settings.w |= args[2] << 16;
        object->unk_7C.w = args[3];
        return 1;
    case 9:
        placed_object_create_shot_impact(object);
        break;
    case 10:
        object->update = gPlacedObjectBehaviors[args[2]].update;
        object->contact = gPlacedObjectBehaviors[args[2]].contact;
        object->contactForAllActors = gPlacedObjectBehaviors[args[2]].contactForAllActors;
        break;
    case 11:
        object_blend_vertex_colors(args[2], args[3], object->objectId);
        break;
    case 13:
        object->flags = (object->flags & ~args[3]) | args[2];
        break;
    case 14:
        if (args[2] != 0x7FFFFFFF) {
            object->velocityX = args[2];
        }
        if (args[3] != 0x7FFFFFFF) {
            object->velocityY = args[3];
        }
        if (args[4] != 0x7FFFFFFF) {
            object->velocityZ = args[4];
        }
        break;
    case 15:
        if (args[2] != 0x7FFFFFFF) {
            object->spinX = args[2];
        }
        if (args[3] != 0x7FFFFFFF) {
            object->spinY = args[3];
        }
        if (args[4] != 0x7FFFFFFF) {
            object->spinZ = args[4];
        }
        break;
    case 16:
        if (args[2] != 0x7FFFFFFF) {
            object->angleX = args[2];
        }
        if (args[3] != 0x7FFFFFFF) {
            object->angleY = args[3];
        }
        if (args[4] != 0x7FFFFFFF) {
            object->angleZ = args[4];
        }
        break;
    case 17:
        object->fadeRange = args[2];
        break;
    case 18:
        object->alpha = args[2];
        break;
    }
    return 0;
}

s32 actor_slot_from_spawn_index(s32);
s32 placed_object_first_actor_mask_index(PlacedObject *);
s32 placed_object_test_actor_mask(PlacedObject *, s32);

s32 event_query_placed_object(s32 objectId, s32 query, PlacedObjectEventArgs *packet) {
    PlacedObject *object;
    s32 i;
    s32 result;

    object = placed_object_find_by_id(objectId);
    if (object == NULL) {
        return 0;
    }
    switch (query) {
    case 19:
        return placed_object_test_actor_mask(object, -1);
    case 20:
        return placed_object_test_actor_mask(object, actor_slot_from_spawn_index(packet->args[2] & 0xFFFF0FFF));
    case 21:
        for (i = 0; i < 25; i++) {
            if (gActors[i].interaction_state == packet->args[2] && placed_object_test_actor_mask(object, i) != 0) {
                return 1;
            }
        }
        return 0;
    case 22:
        if ((object->flags & 4) == 4) {
            return 1;
        }
        return 0;
    case 23:
        result = placed_object_first_actor_mask_index(object);
        if (result < 0) {
            return 0;
        }
        return result | 0x2000;
    case 24:
        return object->flags;
    case 25:
        if (object->unk_7C.w == object->unk_84.w) {
            return 1;
        }
        return 0;
    case 26:
        return object->settings.w;
    case 27:
        return object->state & 3;
    case 28:
        return object->disabled == 0;
    case 29:
        return object->x;
    case 30:
        return object->y;
    case 31:
        return object->z;
    case 32:
        return object->angleZ;
    case 33:
        if (packet->args[2] == 0) {
            return object->unk_7C.w;
        }
        if (packet->args[2] == 1) {
            return object->unk_80.w;
        }
        if (packet->args[2] == 2) {
            return object->unk_84.w;
        }
        break;
    case 34:
        if (packet->args[2] == 0) {
            return object->unk_7C.f;
        }
        if (packet->args[2] == 1) {
            return object->unk_80.f;
        }
        if (packet->args[2] == 2) {
            return object->unk_84.f;
        }
        break;
    case 35:
        return (object->state & 4) != 0;
    }
    return 0;
}
