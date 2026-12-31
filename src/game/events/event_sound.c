#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_sound.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

s32 event_sound_play_panned(s32, s32, s32, s32);
s32 event_sound_play_centered_variant(s32, s32, s32);
s32 event_sound_play_zone_variant(s32, s32, s32, s32, u32);
u32 event_sound_play_masked_variant(s32, s32, u32, u32, s32, s32, s32);
void event_sound_play_object_variant(s32, s32, s32, s32, s32, s32);
void event_sound_play_on_actor(s32, u32, s32, s32, s32, s32);
s32 event_sound_play_at_actor_position(s32, s32, s32, s32, s32);
void event_sound_play_actor_variant(s32, s32, u32, s32, s32);

s32 event_play_sound(s32 sound, s32 *args) {
    s32 result;
    s32 pitchCents;
    s32 pan;
    s32 skipBusyCheck;
    s32 kind;

    if (gEventArgumentCount == 1) {
        result = event_sound_play_panned(sound, 0x7FFF, 0, 0x40);
    } else {
        kind = args[1];
        switch (kind) {
        case 1:
            pan = 0x40;
            if (gEventArgumentCount >= 4) {
                pitchCents = args[3];
                if (gEventArgumentCount == 5) {
                    pan = args[4];
                }
            } else {
                pitchCents = 0;
            }
            result = event_sound_play_panned(sound, args[2], pitchCents, pan);
            break;
        case 0:
            switch (args[5] & 0xF000) {
            case 0x2000:
                return event_sound_play_masked_variant(sound, args[2] & 0xFFF, args[3], args[4], args[5] & 0xFFF, args[6], args[7]);
            case 0x3000:
                event_sound_play_object_variant(sound, args[2] & 0xFFF, args[4], args[5] & 0xFFF, args[6], args[7]);
                return 0;
            case 0x4000:
                return event_sound_play_zone_variant(sound, args[2] & 0xFFF, args[4], args[5] & 0xFFF, args[6]);
            default:
                result = event_sound_play_centered_variant(sound, args[2] & 0xFFF, args[4]);
                break;
            }
            break;
        case 2:
            skipBusyCheck = 0;
            if (gEventArgumentCount >= 7 && args[6] != 0) {
                skipBusyCheck = 1;
            }
            event_sound_play_on_actor(sound & 0xFFF, args[2], args[3] & 0xFFF, args[4], args[5], skipBusyCheck);
            result = 0;
            break;
        case 3:
            result = event_sound_play_at_actor_position(sound, args[3] & 0xFFF, args[2], args[4], args[5]);
            break;
        case 4:
            event_sound_play_actor_variant(sound, args[3] & 0xFFF, args[2], args[4], args[5]);
            return 0x7000;
        default:
            return 0;
        }
    }
    if (result != 0) {
        result = (result << 16) | 0x7000;
    }
    return result;
}
s32 event_stop_sound(s32 payload, s32 *args) {
    if (payload != 0) {
        sound_stop(((u32) (*args & 0xFFFF0000) >> 0x10) & 0xFFFF);
    }
    return 1;
}
/* Call context: event_sound_stop_on_actor: unique active declaration in the allowed source */
/* Call context: event_sound_update_at_actor: unique active declaration in the allowed source */
void event_sound_stop_on_actor(s32, s32);
void event_sound_update_at_actor(s32, s32, s32, s32, s32);

s32 event_command_sound(s32 descriptor, s32 command, s32 *args) {
    switch (command) {
    case 1:
        event_sound_stop_on_actor(args[2] & 0xFFF, 0);
        return 1;
    case 0:
        event_sound_stop_on_actor(args[2] & 0xFFF, 1);
        return 1;
    case 2:
        event_sound_update_at_actor((u32)(args[0] & 0xFFFF0000) >> 16, args[2] & 0xFFF, args[3], args[4], args[5]);
        return 1;
    default:
        return 0;
    }
}

s32 event_query_sound(s32 descriptor, s32 query, s32 *args) {
    return 0;
}
s32 sound_play_at_actor(s32, s32, u32, s16, s32);         /* extern */
s32 sound_actor_is_playing(s32);                             /* extern */
s32 actor_find_by_spawn_index(s32);                             /* extern */

u32 event_sound_play_masked_variant(s32 firstSound, s32 lastSound, u32 mask, u32 volume, s32 spawnIndex, s32 nearDistance, s32 farDistance) {
    s32 result;
    u8 count;
    u8 pick;

    result = actor_find_by_spawn_index(spawnIndex);
    if (volume >= 0x8000) {
        volume = 0x7FFF;
    }
    if (result == 0) {
        return mask;
    }
    if (sound_actor_is_playing(result) == 0) {
        if (mask == 0) {
            mask = -1U >> (32 - (u8)(lastSound - firstSound + 1));
        }
        count = lastSound - firstSound + 1;
        do {
            pick = random_u32() % count;
        } while (!((1 << pick) & mask));
        if (sound_play_at_actor((u16)(pick + firstSound), result, volume, nearDistance, farDistance) != 0) {
            mask ^= 1 << pick;
        }
    }
    return mask;
}
s32 sound_pick_variant(s32, s32);
void placed_object_play_sound(void *, s32, s32, s16, s32, s32);

void event_sound_play_object_variant(s32 firstSound, s32 lastSound, s32 volume, s32 objectId, s32 nearDistance, s32 farDistance) {
    void *object;

    object = placed_object_find_by_id(objectId);
    placed_object_play_sound(object, sound_pick_variant(firstSound, ((lastSound - firstSound) + 1) & 0xFF),
                  volume, nearDistance, farDistance, 0);
}
s32 sound_pick_variant(s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 event_sound_play_zone_variant(s32 firstSound, s32 lastSound, s32 volume, s32 zoneIndex, u32 nearDistance) {
    Zone *entry;
    s32 limit;

    entry = &gZones[zoneIndex];
    limit = entry->halfWidth;
    if (nearDistance >= (u32)limit) {
        nearDistance = (u32)(limit - 1);
    }
    return sound_play(sound_pick_variant(firstSound, ((lastSound - firstSound) + 1) & 0xFF), volume,
                   0, 0, 0,
                   entry->x, entry->y, entry->z,
                   (s32)nearDistance, limit);
}
/* Call context: sound_play_with_pan: unique active project prototype */
s32 sound_play_with_pan(s32, s32, s32, s32, s32);

s32 event_sound_play_centered_variant(s32 firstSound, s32 lastSound, s32 volume) {
    return sound_play_with_pan(sound_pick_variant(firstSound, ((lastSound - firstSound) + 1) & 0xFF), (u16)volume, 0x40, 0, 0);
}
void event_sound_play_on_actor(s32 sound, u32 volume, s32 spawnIndex, s32 nearDistance, s32 farDistance, s32 skipBusyCheck) {
    s32 result;

    result = actor_find_by_spawn_index(spawnIndex);
    if (result == 0) {
        return;
    }
    if (skipBusyCheck == 0) {
        if (sound_actor_is_playing(result) != 0) {
            return;
        }
    }
    sound_play_at_actor((u16)sound, result, volume, nearDistance, farDistance);
}
void sound_stop_actor_channel2(s32);
void sound_stop_actor(s32);

void event_sound_stop_on_actor(s32 spawnIndex, s32 primaryChannel) {
    s32 actor;

    actor = actor_find_by_spawn_index(spawnIndex);
    if (actor != 0) {
        if (primaryChannel != 0) {
            sound_stop_actor(actor);
            return;
        }
        sound_stop_actor_channel2(actor);
    }
}
/* Call context: sound_play_with_pan: unique active project prototype */
s32 sound_play_with_pan(s32, s32, s32, s32, s32);

s32 event_sound_play_panned(s32 sound, s32 volume, s32 pitchCents, s32 pan) {
    return sound_play_with_pan(sound, (u16)volume, (u8)pan, (s16)pitchCents, 0);
}
s32 actor_find_by_spawn_index(s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 event_sound_play_at_actor_position(s32 sound, s32 spawnIndex, s32 volume, s32 nearDistance, s32 farDistance) {
    Actor *actor;
    s32 x;
    s32 y;
    s32 z;

    actor = (Actor *)actor_find_by_spawn_index(spawnIndex);
    if (actor == 0) {
        return 0;
    }
    x = (s32)actor->x_position;
    y = (s32)actor->y_position;
    z = (s32)actor->z_position;
    return sound_play(sound, volume, 0, 0, 0, x, y, z, nearDistance, farDistance);
}
void sound_update_position(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);

void event_sound_update_at_actor(s32 handle, s32 spawnIndex, s32 pitchCents, s32 nearDistance, s32 farDistance) {
    s32 x;
    s32 y;
    s32 z;
    Actor *actor;

    actor = (Actor *)actor_find_by_spawn_index(spawnIndex);
    x = (s32)actor->x_position;
    y = (s32)actor->y_position;
    z = (s32)actor->z_position;
    sound_update_position(handle, 0x7FFF, pitchCents, 0, 0,
                  x, y, z, nearDistance, farDistance);
}
