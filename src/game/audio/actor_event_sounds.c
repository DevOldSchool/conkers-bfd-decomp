#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/audio/actor_event_sounds.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void bzero(void *arg0, s32 arg1);

void event_sound_reset_actor_cooldowns(void) {
    bzero(gEventActorSoundCooldowns, 8);
}
void event_sound_tick_actor_cooldowns(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (gEventActorSoundCooldowns[i]) {
            if (gFrameTicks < gEventActorSoundCooldowns[i]) {
                gEventActorSoundCooldowns[i] -= gFrameTicks;
            } else {
                gEventActorSoundCooldowns[i] = 0;
            }
        }
    }
}
/* Call context: sound_play_at_actor: unique active project prototype */
/* Call context: sound_stop: unique active project prototype */
s32 sound_play_at_actor(s32, s32, u32, s16, s32);
void sound_stop(u16);

typedef struct EventActorSoundRecord {
    s16 sample;
    s16 x;
    s16 y;
    s16 z;
    u16 farDistance;
    s16 nearDistance;
    u32 volume;
    s32 flags;
    u8 unk_14[4];
    s32 packedDelay;
    Actor *source;
    u8 unk_20[4];
    u16 handle;
} EventActorSoundRecord;
s32 event_sound_update_actor_with_camera(void *data, s32 *active, u32 *volume, s32 *pan, s32 *cents, s32 *mix,
                                         u16 *sample) {
    s16 remaining;
    EventActorSoundRecord *record;
    Actor *source;

    record = data;
    source = record->source;
    remaining = record->packedDelay;
    record->x = (s16)(s32)source->x_position;
    record->y = (s16)(s32)source->y_position;
    record->z = (s16)(s32)source->z_position;
    if (remaining != 0) {
        if (*sample != 0) {
            record->packedDelay = (*sample << 16) | (record->packedDelay & 0xFFFF);
            record->sample = 0;
            *sample = 0;
            sound_play_at_actor(0x5B0, (s32)source, 0x61A8, 0x64, 0x78);
            return 0;
        }
        remaining -= gFrameTicks;
        if (remaining <= 0) {
            *sample = record->packedDelay >> 16;
            record->sample = *sample;
            *volume = record->volume;
            *active = 1;
            record->packedDelay = 0;
            return 0;
        }
    } else {
        *volume = record->volume;
        *active = 1;
        if (record->handle == 0) {
            sound_play_at_actor(0x5B1, (s32)source, record->volume, record->nearDistance, record->farDistance);
            return 1;
        }
        if (source->soundHandle != record->handle) {
            sound_stop(source->soundHandle);
            source->soundHandle = record->handle;
        }
        record->flags &= ~0x80;
    }
    record->packedDelay = (record->packedDelay & 0xFFFF0000) | remaining;
    return 0;
}

void sound_set_parameter(u16, s32, s32);

s32 event_sound_update_actor_without_camera(void *data, s32 *active, u32 *volume, s32 *pan,
                                            s32 *cents, s32 *mix, u16 *sample) {
    u32 remaining;
    EventActorSoundRecord *record;
    Actor *source;

    record = data;
    source = record->source;
    remaining = record->packedDelay & 0x7FFF;
    record->x = (s16)(s32)source->x_position;
    record->y = (s16)(s32)source->y_position;
    record->z = (s16)(s32)source->z_position;
    if (remaining != 0) {
        if (*sample != 0) {
            record->packedDelay = (*sample << 16) | (record->packedDelay & 0xFFFF);
            record->sample = 0;
            *sample = 0;
            sound_play_at_actor(0x5B0, (s32)source, -0x61A8, record->nearDistance, record->farDistance);
            return 0;
        }
        if (remaining <= gFrameTicks) {
            *sample = record->packedDelay >> 16;
            record->sample = *sample;
            record->packedDelay &= ~0x7FFF;
            return 0;
        }
        remaining -= gFrameTicks;
    } else {
        if (record->handle == 0) {
            sound_play_at_actor(0x5B1, (s32)source, -0x61A8, record->nearDistance, record->farDistance);
            return 1;
        }
        if (record->packedDelay != 0) {
            if (!(record->packedDelay & 0x8000)) {
                sound_set_parameter(record->handle, -0x8000, 2);
            }
            record->packedDelay = 0;
        }
        record->flags &= ~0x80;
    }
    record->packedDelay = (record->packedDelay & ~0x7FFF) | remaining;
    return 0;
}
typedef s32 (*EventActorSoundCallback)(void *, s32 *, u32 *, s32 *, s32 *, s32 *, u16 *);

s32 sound_actor_is_playing(void *);
void *actor_find_by_spawn_index(s32);
s32 event_sound_update_actor_with_camera(void *, s32 *, u32 *, s32 *, s32 *, s32 *, u16 *);
s32 event_sound_update_actor_without_camera(void *, s32 *, u32 *, s32 *, s32 *, s32 *, u16 *);

void event_sound_play_actor_variant(s32 sound, s32 spawnIndex, u32 variants, s32 slot, s32 paired) {
    Actor *actor;
    s32 hasCamera;

    hasCamera = 0;
    if (gEventActorSoundCooldowns[slot] == 0 || sound == 0x58D) {
        actor = actor_find_by_spawn_index(spawnIndex);
        if (actor != 0 && sound_actor_is_playing(actor) == 0) {
            if (variants != 0) {
                if (paired != 0) {
                    sound += (random_u32() % variants) * 2;
                } else {
                    sound += random_u32() % variants;
                }
            }
            if ((s32)actor->camera != 0) {
                hasCamera = 1;
            } else if (paired != 0) {
                sound += 1;
            }
            if (hasCamera != 0) {
                sound_start_dynamic(sound, (s16)(s32)actor->x_position,
                    (s16)(s32)actor->y_position, (s16)(s32)actor->z_position,
                    0x7530, 0x7FFF, 0x7FFE, event_sound_update_actor_with_camera,
                    0x14, (s32)actor, 0x100, 0);
            } else {
                sound_start_dynamic(sound, (s16)(s32)actor->x_position,
                    (s16)(s32)actor->y_position, (s16)(s32)actor->z_position,
                    0x7FBC, 0x7FFF, 0x7FFE, event_sound_update_actor_without_camera,
                    (paired << 15) | 0x14, (s32)actor, 0x100, 0);
            }
            gEventActorSoundCooldowns[slot] = 0x258;
        }
    }
}
