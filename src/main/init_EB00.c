#include "types.h"
#include <PR/libaudio.h>
#include "globals.h"
#include "game_functions.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/main/init_EB00.c
 * Boundary evidence: docs/evidence/boundaries/main/main_sound_record_family_boundary.md
 */

typedef struct {
    s16 soundId;
    u8 unk_2[0x16];
    s32 timer;
    u8 pad1C[8];
    u16 handle;
} SoundRandomState;

u32 random_u32_main(void);

s32 sound_callback_random_interval(SoundRandomState *state, s32 activePtr, s32 *volume,
                 s32 *pan, s32 centsPtr, s32 mixPtr, s16 *sample) {
    if (state->handle != 0) {
        state->handle = 0;
    }
    *pan = 0x40;
    if ((gFirstActorInWater != 0) || (*volume == 0)) {
        *volume = 0;
        *sample = 0;
        return 0;
    }
    state->timer -= gFrameTicks;
    if (state->timer > 0) {
        *volume = 0;
        *sample = 0;
    } else {
        state->timer = (random_u32_main() & 0x7F) + 0x80;
        state->soundId = (random_u32_main() % 3U) + 0x6C;
    }
    return 0;
}
typedef struct {
    u8 pad0[0xC];
    s32 value;
    u8 pad10[8];
    s32 timer;
} SoundDecayState;


s32 sound_callback_fade_out(SoundDecayState *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 value;
    s32 timer;

    timer = arg0->timer;
    value = arg0->value;
    timer -= gFrameTicks;
    if (timer <= 0) {
        value -= gFrameTicks * 1000;
        if (value < 0) {
            return 1;
        }
        arg0->value = value;
    }
    arg0->timer = timer;
    return 0;
}
typedef struct {
    s16 field0;
    u8 pad2[0x16];
    union {
        s32 word;
        struct {
            s16 high;
            s16 low;
        } halves;
    } timer;
    s32 sound;
} SoundDelayedState;

s32 sound_play_with_pan(s32, s32, s32, s32, s32);

s32 sound_callback_play_delayed(SoundDelayedState *state, s32 arg1, s32 *active,
                 u8 *arg3, s16 *arg4, s32 *arg5, u16 *arg6) {
    s16 remaining = state->timer.halves.low;
    s32 handle;

    if (*arg6 != 0) {
        state->sound = *arg6;
        state->field0 = 0;
        *arg6 = 0;
    }
    remaining -= gFrameTicks;
    if (remaining <= 0) {
        handle = *active;
        if (handle != 0) {
            sound_play_with_pan(state->sound, handle & 0xFFFF,
                         arg3[3], arg4[1], *arg5);
        }
        return 1;
    }
    state->timer.word = remaining;
    return 0;
}
typedef struct {
    u32 field0;
    u8 field4;
    u8 pad5[0xF];
    f32 field14;
    f32 field18;
    f32 field1C;
    u8 pad20[0x1B];
    u8 key;
    u8 pad3C[0x48];
    u16 field84;
    u8 pad86[6];
    u16 handle8C;
    u16 handle8E;
    u8 pad90[0xAC];
    u8 field13C;
    u8 pad13D[0xF];
    f32 field14C;
    u8 pad150[0x34];
    u32 field184;
    u8 pad188[0x190];
    u32 field318;
    u8 *field31C;
} SoundOwnerState;

typedef struct {
    u16 field0;
    u8 pad2[6];
    u16 farDistance;
    s16 nearDistance;
    s32 volume;
    u8 pad10[8];
    s32 packed;
    void *owner;
} SoundQueuedState;

s32 sound_actor_is_playing(SoundOwnerState *);
s32 sound_play_at_actor(u16, void *, u32, s16, u16);

s32 sound_callback_play_at_actor(SoundQueuedState *state, s32 arg1, s32 arg2,
                 s32 arg3, s32 arg4, s32 arg5, u16 *output) {
    u16 value;
    s32 remaining;

    value = *output;
    remaining = (s16)state->packed;

    if (value != 0) {
        state->packed = ((u32)value << 16) | (state->packed & 0xFFFF);
        state->field0 = 0;
        *output = 0;
    }
    remaining = (s16)(remaining - gFrameTicks);
    if (remaining <= 0) {
        value = state->packed >> 16;
        state->field0 = *output = value;
        if (sound_actor_is_playing(state->owner) == 0) {
            sound_play_at_actor(*output, state->owner, state->volume,
                          state->nearDistance, state->farDistance);
        }
        return 1;
    }
    state->packed = (state->packed & 0xFFFF0000) | remaining;
    return 0;
}

void sound_play_at_actor_overlap(u16, SoundOwnerState *, u32, s16, u16);

s32 sound_callback_play_at_actor_overlap(SoundQueuedState *state, s32 arg1, s32 arg2,
                 s32 arg3, s32 arg4, s32 arg5, u16 *output) {
    s32 remaining = (s16)state->packed;
    u16 value = *output;

    if (value != 0) {
        state->packed = ((u32)value << 16) | (state->packed & 0xFFFF);
        state->field0 = 0;
        *output = 0;
    }
    remaining = (s16)(remaining - gFrameTicks);
    if (remaining <= 0) {
        state->field0 = *output = state->packed >> 16;
        sound_play_at_actor_overlap(*output, state->owner, state->volume,
                      state->nearDistance, state->farDistance);
        return 1;
    }
    state->packed = (state->packed & 0xFFFF0000) | remaining;
    return 0;
}
/* The debug ROM's sound listing labels sample and pan: docs/evidence/names/README.md. */
typedef struct {
    u16 sample;
    s16 positionX;
    s16 positionY;
    s16 positionZ;
    u16 farDistance;
    s16 nearDistance;
    s32 volume;
    u32 flags;
    void *callback;
    void *owner;
    s32 key;
    s16 cents;
    u8 pan;
    u8 fxMix;
    u16 handle;
    s16 lastVolume;
    s16 lastDistance;
    u8 unk_2A[2];
    f32 pitch;
} SoundArrayRecord;

s32 sound_handle_has_no_decay(u16);

s32 sound_callback_follow_actor(SoundArrayRecord *record, s32 arg1, s32 *active,
                 s32 arg3, s32 arg4, s32 *output, s32 arg6) {
    SoundOwnerState *owner = record->owner;

    if ((owner != 0) && (*active != 0)) {
        u16 key = record->key & 0xFF;

        if ((owner->field0 != 0) && (key == owner->key)) {
            *output = ((owner->field184 >> 3) & 0x30) * 2;
            record->positionX = (s16)(s32)owner->field14;
            record->positionY = (s16)(s32)owner->field18;
            record->positionZ = (s16)(s32)owner->field1C;
            return 0;
        }
        if (sound_handle_has_no_decay(record->handle) == 0) {
            return 0;
        }
    }
    return 1;
}
void sound_stop(u16);

s32 sound_callback_stop_when_silent(SoundArrayRecord *record, s32 arg1, s32 *active,
                 s32 arg3, s32 arg4, s32 arg5, s16 *output) {
    if (record->flags & 0x80) {
        record->flags &= ~0x80;
    }
    if (*active == 0) {
        if (record->handle != 0) {
            sound_stop(record->handle);
            record->handle = 0;
        }
        *output = 0;
    }
    return 0;
}
typedef struct {
    u16 field0;
    s16 x;
    s16 y;
    s16 z;
    u8 pad8[8];
    u32 flags;
    u8 pad14[4];
    SoundOwnerState *owner;
    u16 *ids;
} SoundListRecord;

s32 sound_callback_follow_actor_animation(SoundListRecord *record, s32 arg1, s32 *active,
                  u8 *arg3, s32 arg4, s32 *output, u16 *sound) {
    SoundOwnerState *owner = record->owner;
    s32 value;
    u16 *id;
    s32 soundId;

    if (owner != 0) {
        value = *active;
        if (value != 0) {
            if (owner->field0 != 0) {
                for (id = record->ids; *id != 0; id++) {
                    if ((owner->field84 == *id) || !(record->flags & 1)) {
                        *output = ((owner->field184 >> 3) & 0x30) * 2;
                        record->x = (s32)owner->field14;
                        record->y = (s32)owner->field18;
                        record->z = (s32)owner->field1C;
                        return 0;
                    }
                }
            }
            soundId = *sound;
            if (soundId == 0xCA) {
                sound_play_with_pan(0xCB, value & 0xFFFF, arg3[3], 0, *output);
            } else if (soundId == 0x2CF) {
                sound_play_with_pan(0x2D7, value & 0xFFFF, arg3[3], 0, *output);
                sound_play_with_pan((random_u32_main() % 3U) + 0x2EB,
                             0x3E80, arg3[3], 0, *output);
            } else if (soundId == 0x2D2) {
                sound_play_with_pan(0x2DA, value & 0xFFFF, arg3[3], 0, *output);
                sound_play_with_pan((random_u32_main() % 3U) + 0x2EB,
                             0x3E80, arg3[3], 0, *output);
            }
        }
    }
    return 1;
}
/* One sound of the library's sound player; the other members are in
 * lib/libultrare/src/libultrare/audio/n_sndplayer.c. */
struct sndstate {
    u8 unk_00[0x53];
    u8 flags;
    u8 state;
    u8 unk_55[3];
};

typedef struct {
    u16 id;
    u16 nextId;
    u16 sound;
    u8 unk_6[2];
    struct sndstate *state;
} SoundHandleEntry;

extern SoundHandleEntry gSoundHandles[];
void bzero(void *, s32);
void func_800176EC(void);

void sound_reset(void) {
    s32 index;

    gSoundDynamicCount = 0;
    gSoundFxBus = 1;
    gSoundFxMixOffset = 0;
    bzero(gSoundHandles, 0x180);
    for (index = 0; index < 0x10; index++) {
        gSoundHandles[index].nextId = index + 0x10;
    }
    gSoundStopQueueCount = 0;
    func_800176EC();
    gSoundPaused = gSoundPauseRequested = 0;
}
s32 memory_alloc(s32, s32, s32, s32);
void sound_level_mode_noop(s32);
void func_80017780(u8, u16);

void sound_init_level(s32 mode) {
    sound_reset();
    if (mode == 4) {
        gSoundVolume = 0;
        gSoundVolumeRate = 0.01f;
    } else {
        gSoundVolume = 0x59D8;
        gSoundVolumeRate = 0.1f;
    }
    if (mode == 0x35) {
        gSoundFxBus = 0;
    } else if (mode == 0x36) {
        gSoundFxBus = 0;
    } else if (mode == 0x3C) {
        gSoundFxBus = 0;
        gSoundFxMixOffset = 0x3C;
    } else if (mode == 0x27) {
        gSoundFxBus = 0;
        gSoundFxMixOffset = 0x28;
    } else if ((mode == 0x3A) || (mode == 0x40)) {
        gSoundFxBus = 0;
        gSoundFxMixOffset = 0x3C;
    }
    gSoundVariantMasks = (u8 *)memory_alloc(0x6E2, 1, 0, 0);
    bzero(gSoundVariantMasks, 0x6E2);
    if (mode == 0x31) {
        gSoundVolumeTarget = 0x36B0;
    } else {
        gSoundVolumeTarget = 0x59D8;
    }
    sound_level_mode_noop(mode);
    gSoundPaused = gSoundPauseRequested = 0;
    func_80017780(0, ((u16 *)&gSoundVolume)[1]);
    func_80017780(1, ((u16 *)&gSoundVolume)[1]);
    func_80017780(2, 0x59D8);
}
void func_80017594(struct sndstate *);

s32 func_800173C4(struct sndstate **);

s32 sound_is_playing(u16 handle) {
    SoundHandleEntry *entry;
    s32 index;

    index = handle & 0xF;
    entry = &gSoundHandles[index];
    if ((entry->state != 0) &&
        ((entry->id == handle) || (handle == index)) &&
        (func_800173C4(&entry->state) != 0)) {
        return 1;
    }
    return 0;
}
u32 __osDisableInt(void);
void __osRestoreInt(u32);

s32 sound_handle_has_no_decay(u16 id) {
    u32 savedMask;
    SoundHandleEntry *entry;
    struct sndstate *state;
    s32 handle;

    savedMask = __osDisableInt();
    handle = id;
    entry = &gSoundHandles[handle & 0xF];
    state = entry->state;
    if ((state != 0) && (entry->id == handle) &&
        (state->flags & 2)) {
        __osRestoreInt(savedMask);
        return 1;
    }
    __osRestoreInt(savedMask);
    return 0;
}

s32 sound_id_is_playing(u16 sound) {
    s32 index;

    sound &= 0x7FFF;
    index = 0;
    do {
        if (gSoundHandles[index].state != 0) {
            if ((gSoundHandles[index].sound & 0x7FFF) == sound) {
                if (func_800173C4(&gSoundHandles[index].state) != 0) {
                    return 1;
                }
            }
        }
        index++;
    } while ((SoundHandleEntry *)gSoundHandleScanEnd != &gSoundHandles[index]);
    return 0;
}

s32 sound_pick_variant(s32 base, s32 count) {
    s32 mask;
    u32 initial;
    s32 choice;
    u8 *entry;
    u8 current;
    s32 available;
    u8 updated;

    initial = random_u32_main() % (u32)count;
    choice = initial;
    if (base >= 0x6E2) {
        return 1;
    }
    if (count < 2) {
        return base;
    }
    if (gSoundVariantMasks != 0) {
        entry = gSoundVariantMasks + base;
        current = *entry;
        if (count < 8) {
            if (!(current & 0x80) ||
                (mask = (1 << count) - 1, !((s32)current & mask))) {
                mask = (1 << count) - 1;
                current = 0xFF;
            }
            if (!(current & (1 << initial))) {
                do {
                    choice = (choice + 1) % count;
                } while (!(current & (1 << choice)));
            }
            available = current;
            updated = current ^ (1 << choice);
            *entry = updated;
            if (!(updated & mask)) {
                gSoundVariantMasks[base] = available ^ mask;
            }
        } else {
            *entry = initial + 1;
        }
    }
    return (u32)base + (u32)choice;
}

typedef struct {
    s32 distanceX;
    s32 distanceY;
    s32 distanceZ;
    s32 cameraX;
    s32 cameraY;
    s32 cameraZ;
    f32 viewYaw;
} SoundSpatialRecord;

extern SoundSpatialRecord gSoundListeners[];
s32 sound_get_attenuation(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                 s32 *, s32 *, s32 *);


s32 sound_get_volume_and_pan(s32 unused, s16 sourceX, s16 sourceY, s16 sourceZ,
                   s32 *panOut, s32 nearDistance, s32 farDistance) {
    s32 result;
    SoundSpatialRecord *selected;
    s32 index;
    s32 dx;
    s32 dy;
    s32 bestX;
    s32 bestY;
    s32 bestZ;
    s32 dz;
    u32 distanceSquared;

    if (gViewLastIndex != 0) {
        u32 closest;

        closest = 0xFFFFFFFF;
        for (index = 0; index <= gViewLastIndex; index++) {
            dx = sourceX - gSoundListeners[index].cameraX;
            dy = sourceY - gSoundListeners[index].cameraY;
            dz = sourceZ - gSoundListeners[index].cameraZ;
            distanceSquared = dx * dx + dy * dy + dz * dz;
            if (distanceSquared < closest) {
                closest = distanceSquared;
                selected = &gSoundListeners[index];
                bestX = dx;
                bestY = dy;
                bestZ = dz;
            }
        }
    } else {
        selected = gSoundListeners;
        bestX = sourceX - selected->cameraX;
        bestY = sourceY - selected->cameraY;
        bestZ = sourceZ - selected->cameraZ;
    }
    sound_get_attenuation(bestX, bestY, bestZ, selected->viewYaw,
                 sourceX - selected->distanceX, sourceY - selected->distanceY, sourceZ - selected->distanceZ,
                 (s16)farDistance, (s16)nearDistance, panOut, &result, 0);
    return result;
}
s32 sound_is_playing(u16);
f32 alCents2Ratio(s32);
void func_80017714(struct sndstate *, s16, s32);

void sound_set_parameter(u16 arg0, s16 arg1, s32 cents) {
    if ((arg0 >= 0x10) && (sound_is_playing(arg0) != 0)) {
        if (arg1 == 0x10) {
            f32 pitch;
            pitch = alCents2Ratio(cents);
            cents = *(s32 *)&pitch;
        } else if (arg1 == 0x11) {
            arg1 = 0x10;
        }
        func_80017714(gSoundHandles[arg0 & 0xF].state, arg1, cents);
    }
}

s32 sound_get_volume_and_pan(s32, s16, s16, s16, s32 *, s32, s32);
void sound_set_parameter(u16, s16, s32);

void sound_update_position(u16 arg0, s32 arg1, s16 cents, s32 arg3, s32 arg4,
                 s32 arg5, s32 arg6, s32 arg7, s32 nearDistance, s32 farDistance) {
    s32 value;
    u32 scale;

    scale = sound_get_volume_and_pan(arg4, (s16)arg5, (s16)arg6,
                          (s16)arg7, &value, (s16)nearDistance, (s16)farDistance);
    sound_set_parameter(arg0, 8, ((u32)(u16)arg1 * scale) >> 15);
    sound_set_parameter(arg0, 4, value & 0x7F);
    sound_set_parameter(arg0, 0x100, (value & 0x80) | (u8)arg3);
    sound_set_parameter(arg0, 0x10, cents);
}
void sound_update_pan(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    s32 value;

    sound_get_volume_and_pan(-1, arg1, arg2, arg3,
                  &value, 0x7FF8, 0x7FFD);
    sound_set_parameter((u16)((u32 *)&arg0)[0], 4, value & 0x7F);
    sound_set_parameter((u16)((u32 *)&arg0)[0], 0x100, value & 0x80);
}
extern SoundArrayRecord gSoundDynamicSounds[];
void sound_update_dynamic_sounds(SoundArrayRecord *, s32 *, s32, s32);
s32 spawn_find_index_by_id(u8);

u16 sound_start_dynamic(u16 sound, s16 x, volatile s16 y, s16 z, s32 volume, // volatile: the ROM keeps y in its home, sh $v0,0x32($sp) at 0x8000FB2C and lh $t0,0x32($sp) at 0x8000FB40; without it 2820
                  u16 farDistance, s16 nearDistance, void *callback,
                  s32 owner, s32 key, s32 flags, s32 cents) {
    s32 count;
    s32 index;

    index = gSoundDynamicCount;
    if (gSoundDynamicCount < 0x20) {
        gSoundDynamicCount++;
    } else {
        return 0;
    }
    if (callback != 0) {
        gSoundDynamicSounds[index].flags = flags | 0x12;
    } else {
        gSoundDynamicSounds[index].flags = (flags & 0x108) | 2;
    }
    if (flags & 0x40) {
        s16 height;

        height = (s16)spawn_find_index_by_id((u8)x);
        y = height;
        if (height == -1) {
            return 0;
        }
    }
    gSoundDynamicSounds[index].handle = 0;
    gSoundDynamicSounds[index].fxMix = 0;
    gSoundDynamicSounds[index].pan = 0;
    gSoundDynamicSounds[index].sample = sound;
    gSoundDynamicSounds[index].positionX = x;
    gSoundDynamicSounds[index].positionY = y;
    gSoundDynamicSounds[index].positionZ = z;
    gSoundDynamicSounds[index].farDistance = farDistance;
    gSoundDynamicSounds[index].nearDistance = nearDistance;
    gSoundDynamicSounds[index].volume = volume;
    gSoundDynamicSounds[index].callback = callback;
    gSoundDynamicSounds[index].owner = (void *)owner;
    gSoundDynamicSounds[index].key = key;
    gSoundDynamicSounds[index].pitch = alCents2Ratio(cents);
    gSoundDynamicSounds[index].lastVolume = 0;
    gSoundDynamicSounds[index].lastDistance = 0;
    gSoundDynamicSounds[index].cents = cents;
    count = gSoundDynamicCount;
    sound_update_dynamic_sounds(gSoundDynamicSounds, &gSoundDynamicCount, index, index + 1);
    if (count == gSoundDynamicCount) {
        gSoundDynamicSounds[index].flags |= 0x1000;
        return gSoundDynamicSounds[index].handle;
    }
    return 0;
}

void sound_stop_dynamic_at(u16 sound, s16 x, s16 y, s16 z, u16 arg4) {
    s32 index;
    s32 soundId;

    soundId = sound;
    for (index = 0; index < gSoundDynamicCount; index++) {
        if ((soundId == gSoundDynamicSounds[index].sample) &&
            (x == gSoundDynamicSounds[index].positionX) &&
            (y == gSoundDynamicSounds[index].positionY) &&
            (z == gSoundDynamicSounds[index].positionZ) &&
            ((gSoundDynamicSounds[index].farDistance & 0x7FFF) == arg4)) {
            if (gSoundDynamicSounds[index].handle != 0) {
                sound_stop(gSoundDynamicSounds[index].handle);
            }
            gSoundDynamicSounds[index].flags |= 0x80;
        }
    }
}

void sound_stop_dynamic(void *callback, void *owner, s32 key) {
    s32 index;

    for (index = 0; index < gSoundDynamicCount; index++) {
        if ((callback == gSoundDynamicSounds[index].callback) &&
            (owner == gSoundDynamicSounds[index].owner) && (key == gSoundDynamicSounds[index].key)) {
            if (gSoundDynamicSounds[index].handle != 0) {
                sound_stop(gSoundDynamicSounds[index].handle);
            }
            gSoundDynamicSounds[index].flags |= 0x80;
        }
    }
}

void sound_stop_dynamic_handle(u16 arg0) {
    s32 index;
    s32 handleId = arg0;

    for (index = 0; index < gSoundDynamicCount; index++) {
        if ((u32)gSoundDynamicSounds[index].handle == (u32)handleId) {
            if (gSoundDynamicSounds[index].handle != 0) {
                sound_stop(gSoundDynamicSounds[index].handle);
            }
            gSoundDynamicSounds[index].flags |= 0x80;
        }
    }
}
s32 sound_stop_dynamic_record(SoundArrayRecord *records, s32 index, s32 *count) {
    if (index < *count) {
        index = (u32)index * sizeof(SoundArrayRecord);
        if (((SoundArrayRecord *)((u8 *)records + (u32)index))->handle != 0) {
            sound_stop(((SoundArrayRecord *)((u8 *)records + (u32)index))->handle);
        }
        ((SoundArrayRecord *)((u8 *)records + (u32)index))->flags |= 0x80;
        return 0;
    }
    return 1;
}
s32 sound_find_dynamic_handle(arg0, owner, key)
u16 arg0;
void *owner;
s32 key;
{
    s32 i;

    if (!arg0) {
        return -1;
    }
    for (i = 0; i < gSoundDynamicCount; i++) {
        if ((gSoundDynamicSounds[i].handle == arg0) && (gSoundDynamicSounds[i].owner == owner) &&
            (gSoundDynamicSounds[i].key == key) && !(gSoundDynamicSounds[i].flags & 0x80)) {
            return i;
        }
    }
    return -1;
}
s32 sound_find_dynamic(void *callback, void *owner, s32 key) {
    s32 index;

    for (index = 0; index < gSoundDynamicCount; index++) {
        if ((callback == gSoundDynamicSounds[index].callback) &&
            ((owner == gSoundDynamicSounds[index].owner) || (owner == (void *)-1)) &&
            ((key == gSoundDynamicSounds[index].key) || (key == -1)) &&
            !(gSoundDynamicSounds[index].flags & 0x80)) {
            return index;
        }
    }
    return -1;
}
void sound_set_dynamic_volume_and_pitch(void *callback, void *owner, s32 key, s32 value, s32 cents) {
    SoundArrayRecord *record = gSoundDynamicSounds;
    s32 index;

    for (index = 0; index < gSoundDynamicCount; index++, record++) {
        if ((callback == record->callback) &&
            (owner == record->owner) && (key == record->key)) {
            record->pitch = alCents2Ratio(cents);
            record->volume = value;
        }
    }
}
void sound_change_dynamic_owner(void *callback, void *owner, s32 key,
                  void *newCallback, void *newOwner, s32 newKey) {
    s32 index;

    for (index = 0; index < gSoundDynamicCount; index++) {
        if ((callback == gSoundDynamicSounds[index].callback) &&
            (owner == gSoundDynamicSounds[index].owner) &&
            (key == gSoundDynamicSounds[index].key)) {
            gSoundDynamicSounds[index].callback = newCallback;
            gSoundDynamicSounds[index].owner = newOwner;
            gSoundDynamicSounds[index].key = newKey;
        }
    }
}
void sound_stop_dynamic(void *, void *, s32);
u16 sound_start(u16, s32, u16, u8, s16, u8, u8);
s32 sound_callback_follow_actor_runtime(SoundArrayRecord *, s32, s32 *, s32, s32, s32 *, s32);

s32 sound_play_at_actor_channel2(u16 sound, SoundOwnerState *owner, s32 volume,
                   s16 nearDistance, u16 farDistance) {
    s32 result = 0;
    s32 flags = 0;

    if ((owner->field0 == 0) || (owner->field0 == 5)) {
        return 0;
    }
    if (owner->field318 != 0) {
        u32 mixFlags = owner->field184;

        result = sound_start(owner->handle8E, sound, (u16)volume,
                              0x40, 0, ((mixFlags >> 3) & 0x30) * 2,
                              gSoundFxBus);
    } else {
        if (owner->field4 == 0x16) {
            nearDistance *= 2;
            if (farDistance < nearDistance) {
                nearDistance = farDistance - 0xC8;
            }
        } else if ((owner->field4 == 5U) || /* 5U reuses the earlier sample == 5 register. */
                   (owner->field4 == 0x4F) ||
                   (owner->field4 == 0x83)) {
            flags = 4;
        } else if ((owner->field13C != 0) &&
                   ((owner->field4 == 0x8A) || (owner->field4 == 0x23))) {
            flags = 0x100;
        }
        sound_stop_dynamic(sound_callback_follow_actor_runtime, owner, owner->key | 0x10000);
        if (owner->field0 != 0) {
            result = sound_start_dynamic(sound, (s16)(s32)owner->field14,
                                  (s16)(s32)owner->field18,
                                  (s16)(s32)owner->field1C, volume,
                                  farDistance, nearDistance,
                                  sound_callback_follow_actor_runtime, (s32)owner,
                                  owner->key | 0x10000, flags, 0);
        }
    }
    owner->handle8E = result;
    /* The original falls off the end here without returning result. */
}
s32 sound_play_at_actor(u16 sound, void *arg1, u32 volume,
                  s16 nearDistance, u16 farDistance) {
    SoundOwnerState *owner = arg1;
    s32 flags = 0;

    if ((owner->field0 == 0) || (owner->field0 == 5)) {
        return 0;
    }
    if ((s32)volume < 0) {
        volume = -(s32)volume;
        flags = 0x100;
    }
    if (owner->field318 != 0) {
        u8 bus;
        s32 mix;

        bus = gSoundFxBus;
        mix = ((owner->field184 >> 3) & 0x30) * 2;
        if ((owner->field31C != 0) && (owner->field31C[0x94] == 1)) {
            bus = 1;
            volume = 0x7FFF;
        }
        flags = sound_start(owner->handle8C, (u16)sound, (u16)volume,
                              0x40, 0, mix, bus);
    } else {
        if (owner->field4 == 0x16) {
            nearDistance *= 2;
            if (((u16 *)&farDistance)[0] < nearDistance) {
                nearDistance = ((u16 *)&farDistance)[0] - 0xC8;
            }
        } else if ((owner->field4 == 0x8A) && (owner->field13C != 0)) {
            flags |= 0x100;
        } else if ((owner->field4 == 0x4F) || (owner->field4 == 0x83)) {
            flags |= 4;
        }
        sound_stop_dynamic(sound_callback_follow_actor_runtime, owner, owner->key | 0x20000);
        flags = sound_start_dynamic((u16)sound, (s16)(s32)owner->field14,
                              (s16)(s32)owner->field18,
                              (s16)(s32)owner->field1C, volume,
                              ((u16 *)&farDistance)[0], nearDistance,
                              sound_callback_follow_actor_runtime, (s32)owner,
                              owner->key | 0x20000, flags, 0);
    }
    owner->handle8C = flags;
    return flags;
}

void sound_play_at_actor_delayed(u16 sound, SoundOwnerState *owner, s32 volume,
                  s16 nearDistance, u16 farDistance, s32 delay) {
    if (delay <= 0) {
        sound_play_at_actor(sound, owner, volume, nearDistance, farDistance);
        return;
    }
    sound_start_dynamic(sound, (s16)(s32)owner->field14,
                  (s16)(s32)owner->field18, (s16)(s32)owner->field1C,
                  volume, farDistance, nearDistance, sound_callback_play_at_actor_runtime,
                  delay, (s32)owner, 0, 0);
}
s32 sound_callback_follow_actor_runtime(SoundArrayRecord *, s32, s32 *, s32, s32, s32 *, s32);

void sound_play_at_actor_overlap(u16 sound, SoundOwnerState *owner, u32 volume,
                  s16 nearDistance, u16 farDistance) {
    if (owner->field0 != 0) {
        if (owner->field318 != 0) {
            u32 mixFlags = owner->field184;

            sound_play_with_pan(sound, (u16)volume, 0x40, 0,
                          ((mixFlags >> 3) & 0x30) * 2);
        } else {
            s32 flags = 0;

            // RULE-EXCEPTION: test of twin sound_play_at_actor (ruling of 2026-12-25): the ROM shows no
            // test here; without it 0x80010634 (sw $s1, 0x38($sp)) changes,
            // because volume stays in its stack home instead of $s1. The block is copied from sound_play_at_actor, which
            // tests (s32)volume; here volume is unsigned without the cast, so the test is always false and the
            // compiler deletes the block (the ROM passes $zero for flags).
            if (volume < 0) {
                volume = -volume;
                flags = 0x100;
            }
            sound_start_dynamic(sound, (s16)(s32)owner->field14,
                          (s16)(s32)owner->field18, (s16)(s32)owner->field1C,
                          volume, farDistance, nearDistance, sound_callback_follow_actor_runtime,
                          (s32)owner, owner->key, flags, 0);
        }
    }
}

void sound_play_at_actor_overlap_delayed(u16 sound, SoundOwnerState *owner, s32 volume,
                  s16 nearDistance, u16 farDistance, s32 delay) {
    if (delay <= 0) {
        sound_play_at_actor_overlap(sound, owner, volume, nearDistance, farDistance);
        return;
    }
    sound_start_dynamic(sound, (s16)(s32)owner->field14,
                  (s16)(s32)owner->field18, (s16)(s32)owner->field1C,
                  volume, farDistance, nearDistance, sound_callback_play_at_actor_overlap_runtime,
                  delay, (s32)owner, 0, 0);
}
void sound_stop_dynamic(void *, void *, s32);

s32 sound_is_playing(u16);
s32 sound_find_dynamic(void *, void *, s32);

s32 sound_actor_channel2_is_playing(SoundOwnerState *owner) {
    if (owner->field0 == 0) {
        return 0;
    }
    if (owner->field318 != 0) {
        if ((owner->handle8E != 0) && (sound_is_playing(owner->handle8E) != 0)) {
            return 1;
        }
    } else if (sound_find_dynamic(sound_callback_follow_actor_runtime, owner, owner->key | 0x10000) != -1) {
        return 1;
    }
    owner->handle8E = 0;
    return 0;
}
s32 sound_actor_is_playing(SoundOwnerState *owner) {
    if (owner->field318 != 0) {
        if ((owner->handle8C != 0) && (sound_is_playing(owner->handle8C) != 0)) {
            return 1;
        }
    } else if (sound_find_dynamic(sound_callback_follow_actor_runtime, owner, owner->key | 0x20000) != -1) {
        return 1;
    }
    owner->handle8C = 0;
    return 0;
}
typedef struct {
    s32 value;
    u8 pad4[0x2C];
} SoundRecordValueSlot;

extern SoundRecordValueSlot gSoundDynamicVolumeSlots[];

void sound_set_actor_channel2_volume(SoundOwnerState *owner, s32 value) {
    s32 index;

    if ((value != 0) && (owner->field0 != 0)) {
        if (owner->field318 != 0) {
            if (owner->handle8E != 0) {
                sound_set_parameter(owner->handle8E, 8, (s32)((u32 *)&value)[0]);
            }
        } else {
            index = sound_find_dynamic(sound_callback_follow_actor_runtime, owner, owner->key | 0x10000);
            if (index != -1) {
                gSoundDynamicVolumeSlots[index].value = value;
                return;
            }
            owner->handle8E = 0;
        }
    }
}
void sound_stop_actor_channel2(SoundOwnerState *owner) {
    if (owner->field318 != 0) {
        if (owner->handle8E != 0) {
            sound_stop(owner->handle8E);
        }
    } else {
        sound_stop_dynamic(sound_callback_follow_actor_runtime, owner, owner->key | 0x10000);
    }
    owner->handle8E = 0;
}
void sound_stop_actor(SoundOwnerState *owner) {
    if (owner->field318 != 0) {
        if (owner->handle8C != 0) {
            sound_stop(owner->handle8C);
        }
    } else {
        sound_stop_dynamic(sound_callback_follow_actor_runtime, owner, owner->key | 0x20000);
    }
    owner->handle8C = 0;
}
s32 sound_find_dynamic_handle(u16, void *, s32);

void sound_stop_actor_sounds(SoundOwnerState *owner) {
    s32 index;
    SoundArrayRecord *record;

    if (owner->field318 != 0) {
        if ((owner->handle8C != 0) && (sound_handle_has_no_decay(owner->handle8C) != 0)) {
            sound_stop(owner->handle8C);
        }
        if ((owner->handle8E != 0) && (sound_handle_has_no_decay(owner->handle8E) != 0)) {
            sound_stop(owner->handle8E);
        }
    } else {
        index = sound_find_dynamic_handle(owner->handle8C, owner, owner->key);
        if (index != -1) {
            if (sound_handle_has_no_decay(owner->handle8C) != 0) {
                sound_stop(owner->handle8C);
            }
            record = &gSoundDynamicSounds[index];
            record->flags |= 0x80;
        }
        index = sound_find_dynamic_handle(owner->handle8E, owner, owner->key);
        if (index != -1) {
            if (sound_handle_has_no_decay(owner->handle8E) != 0) {
                sound_stop(owner->handle8E);
            }
            record = &gSoundDynamicSounds[index];
            record->flags |= 0x80;
        }
    }
    owner->handle8C = 0;
    owner->handle8E = 0;
}
struct sndstate *func_80017438(void *, s16, u16, u8, f32, u8, u8,
                               struct sndstate **);

u16 sound_start(u16 previousHandle, s32 sound, u16 volume, u8 pan,
                  s16 cents, u8 fxMix, u8 bus) {
    u16 result;
    u16 next;
    u32 index;

    index = previousHandle & 0xF;
    if ((previousHandle == gSoundHandles[index].id) && (previousHandle != 0)) {
        if ((gSoundHandles[index].state != 0) &&
            (func_800173C4(&gSoundHandles[index].state) != 0)) {
            func_80017594(gSoundHandles[index].state);
            gSoundHandles[index].state = 0;
        }
    } else if (((gSoundHandles[index].state != 0) &&
                (func_800173C4(&gSoundHandles[index].state) != 0)) ||
               (gSoundHandles[index].sound & 0x8000)) {
        index = 0;
        while ((index < 0x10) &&
               (((gSoundHandles[index].state != 0) &&
                 (func_800173C4(&gSoundHandles[index].state) != 0)) ||
                (gSoundHandles[index].sound & 0x8000))) {
            index++;
        }
    }
    if (volume < 0x64) {
        return 0;
    }
    if (index >= 0x10) {
        result = 0;
    } else {
        if (sound == 0) {
            return 0;
        }
        if ((sound & 0x7FFF) >= 0x6E3) {
            return 0;
        }
        result = gSoundHandles[index].nextId;
        next = result + 0x10;
        gSoundHandles[index].id = result;
        if (next < 0x10) {
            next += 0x10;
        }
        gSoundHandles[index].nextId = next;
        gSoundHandles[index].sound = sound;
        if (gSoundHandles[index].state != 0) {
            gSoundHandles[index].state->state = 5;
        }
        if ((fxMix & 0x7F) + (u8)gSoundFxMixOffset < 0x80) {
            fxMix = (u8)(fxMix + (u8)gSoundFxMixOffset);
        } else {
            fxMix = (u8)(fxMix | 0x7F);
        }
        func_80017438(gSoundBank, (sound & 0x7FFF), volume, pan,
                     alCents2Ratio(cents), fxMix, bus, &gSoundHandles[index].state);
    }
    return result;
}
u16 sound_start(u16, s32, u16, u8, s16, u8, u8);

u16 sound_start_at_position(u16 arg0, s32 sound, u16 arg2, s32 arg3, s32 arg4,
                 s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 nearDistance, s32 farDistance) {
    s32 value;
    u32 volume;

    volume = sound_get_volume_and_pan(arg5, (s16)arg6, (s16)arg7,
                           (s16)arg8, &value, (s16)nearDistance, (s16)farDistance);
    volume = ((u32)arg2 * volume) >> 15;
    if (volume != 0) {
        return sound_start(arg0, sound, (u16)volume,
                             value & 0x7F, ((s16 *)&arg3)[1],
                             (value & 0x80) | (u8)arg4, gSoundFxBus);
    }
    return 0;
}
s32 sound_play_with_pan(arg0, arg1, arg2, arg3, arg4)
s32 arg0;
u16 arg1;
u8 arg2;
s16 arg3;
s32 arg4;
{
    return sound_start(0, arg0, arg1, arg2,
                        arg3, ((u8 *)&arg4)[3], gSoundFxBus);
}
u16 sound_start_at_position(u16, s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 sound_play(s32 sound, u16 arg1, s16 arg2, u8 arg3, s32 arg4,
                 s32 arg5, s32 arg6, s32 arg7, s32 nearDistance, s32 farDistance) {
    return sound_start_at_position(0, sound, arg1, arg2, arg3, arg4,
                        (s16)arg5, (s16)arg6, (s16)arg7, (s16)nearDistance, (s16)farDistance);
}

s32 sound_start_at_actor(u16 arg0, s32 sound, u16 volume, s16 cents,
                  u8 arg4, SoundOwnerState *owner) {
    f32 scale;

    if ((owner == 0) || (owner->field0 == 0)) {
        return 0;
    }
    if (owner->field318 != 0) {
        arg0 = sound_start(arg0, sound, volume, 0x40,
                              cents, arg4, gSoundFxBus);
    } else {
        volume = (u16)((volume + volume + volume) >> 2);
        if (owner->field4 != 0xFF) {
            scale = (f32)(u32)gModelDescriptors[owner->field4]->radius * owner->field14C;
        } else {
            scale = 0.0f;
        }
        if (scale > 256.0f) {
            scale = 1.0f;
        } else if (scale < 80.0f) {
            scale = 0.3125f;
        } else {
            scale *= 0.00390625f;
        }
        arg0 = sound_start_at_position(arg0, sound, volume, cents,
                              arg4, 0, (s32)owner->field14,
                              (s32)owner->field18, (s32)owner->field1C,
                              0x1F4, (s32)(2000.0f * scale) + 0x1F5);
    }
    return arg0;
}
void sound_stop(u16 handle) {
    SoundHandleEntry *entry;

    entry = &gSoundHandles[handle & 0xF];
    if ((entry->state != 0) && (entry->id == handle)) {
        entry->id = 0;
        entry->sound = 0;
        func_80017594(entry->state);
        entry->state = 0;
    }
}
s32 sound_queue_stop(s32, s32);

void sound_stop_later(u16 handle) {
    SoundHandleEntry *entry;
    entry = &gSoundHandles[handle & 0xF];
    if ((entry->state != 0) && (entry->id == handle)) {
        if (sound_queue_stop(handle, 1) == 0) {
            func_80017594(entry->state);
            entry->state = 0;
        }
    }
}
typedef struct {
    u16 value;
    u8 operation;
    u8 index;
} SoundQueueEntry;

extern SoundQueueEntry gSoundStopQueue[16];

s32 sound_queue_stop(s32 arg0, s32 operation) {
    SoundQueueEntry *entry;
    s32 count = gSoundStopQueueCount;

    if (count < 0x10) {
        entry = &gSoundStopQueue[count];
        entry->value = arg0;
        entry->operation = operation;
        entry->index = arg0 & 0xF;
        gSoundStopQueueCount = count + 1;
        return 1;
    }
    return 0;
}
void sound_update_stop_queue(void) {
    s32 i;
    s32 j;
    s32 flag;
    s32 remaining;
    s32 idx;
    struct sndstate *state;

    flag = 0;
    j = 0;
    remaining = gSoundStopQueueCount;
    for (i = 0; i < gSoundStopQueueCount; i++) {
        if (gSoundStopQueue[i].operation > 0) {
            gSoundStopQueue[i].operation--;
        } else {
            idx = gSoundStopQueue[i].index;
            if (gSoundHandles[idx].id == gSoundStopQueue[i].value) {
                state = gSoundHandles[idx].state;
                gSoundHandles[idx].id = 0;
                gSoundHandles[idx].sound = 0;
                if (state != NULL) {
                    func_80017594(state);
                }
                gSoundHandles[idx].state = NULL;
            }
            remaining--;
            flag = 1;
        }
        if (j != i) {
            gSoundStopQueue[j] = gSoundStopQueue[i];
        }
        if (flag) {
            j++;
        } else {
            flag = 0;
        }
    }
    gSoundStopQueueCount = remaining;
}
s32 sound_get_id(u16 arg0) {
    SoundHandleEntry *entry;

    if (arg0 != 0) {
        entry = &gSoundHandles[arg0 & 0xF];
        if (entry->id == arg0) {
            return entry->sound & 0x7FFF;
        }
    }
    return -1;
}

s32 sound_get_listener_volume_and_pan(s32 sourceX, s32 sourceY, s32 sourceZ, s32 volume,
                  s32 flaggedLimit, s32 otherLimit, s32 *panOut, s32 *volumeOut, s32 *distanceOut) {
    SoundSpatialRecord *best;
    s32 dx;
    s32 dy;
    s32 dz;
    u32 distanceSquared;
    s32 result;
    s32 attenuation;
    u32 index;
    u32 bestDistanceSquared;

    best = gSoundListeners;
    if (gViewLastIndex != 0) {
        bestDistanceSquared = 0xFFFFFFFF;
        for (index = 0; index <= (u32)gViewLastIndex; index++) {
            dx = sourceX - gSoundListeners[index].cameraX;
            dy = sourceY - gSoundListeners[index].cameraY;
            dz = sourceZ - gSoundListeners[index].cameraZ;
            distanceSquared = dx * dx + dy * dy + dz * dz;
            if (distanceSquared < bestDistanceSquared) {
                bestDistanceSquared = distanceSquared;
                best = &gSoundListeners[index];
            }
        }
    }
    result = sound_get_attenuation(sourceX - best->cameraX, sourceY - best->cameraY, sourceZ - best->cameraZ,
                 best->viewYaw, sourceX - best->distanceX, sourceY - best->distanceY,
                 sourceZ - best->distanceZ, flaggedLimit, otherLimit, panOut, &attenuation, distanceOut);
    *volumeOut = (u32)(attenuation * volume) >> 15;
    return result;
}
s32 sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 sound_get_path_attenuation(s32, s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);
s32 sound_stop_dynamic_record(SoundArrayRecord *, s32, s32 *);

typedef s32 (*SoundRecordCallback)(void *, s32 *, u32 *, s32 *, s32 *,
                                    s32 *, u16 *);

void sound_update_dynamic_sounds(SoundArrayRecord *records, s32 *count, s32 start, s32 end) {
    SoundArrayRecord *record;
    u32 flags;
    s32 pan;
    s32 temporary;
    u32 volume;
    s32 active;
    s32 distance;
    s32 cents;
    u16 sound;
    u16 handle;
    s32 mix;
    union {
        f32 value;
        s32 bits;
    } pitch;
    s32 index;
    s32 offset;
    s32 *panOut;
    s32 fxmix;
    f32 ratio;
    f32 unclampedRatio;
    f32 pitchDelta;

    index = start;
    if ((index < *count) && (index < end)) {
        offset = index * sizeof(*records);
        do {
        record = (SoundArrayRecord *)((u8 *)records + offset);
        flags = record->flags;
        if (record->flags & 0x80) {
            goto next_record;
        }
        if (record->flags & 0x1000) {
            record->flags &= ~0x1000;
            goto next_record;
        }
        handle = record->handle;
        if ((flags & 1) && (handle != 0) && (sound_is_playing(handle) == 0)) {
            handle = 0;
            flags &= ~1;
            if (!(flags & 8)) {
                flags |= 0x80;
                record->sample = 0;
            }
            record->lastVolume = 0;
            record->pan = 0;
            record->handle = 0;
            record->flags = flags;
            record->pitch = 1.0f;
        }
        if ((flags & 2) || (handle == 0)) {
            if (flags & 0x100) {
                pan = 0x40;
                panOut = 0;
            } else {
                panOut = &pan;
            }
            if (flags & 0x40) {
                active = sound_get_path_attenuation(record->positionY,
                         gSoundListeners->cameraX, gSoundListeners->cameraY, gSoundListeners->cameraZ,
                         gSoundListeners->viewYaw, gSoundListeners->distanceX,
                         gSoundListeners->distanceY, gSoundListeners->distanceZ,
                         record->farDistance, record->nearDistance, &pan,
                         (s32 *)&volume, &distance);
                volume = (u32)(record->volume * volume) >> 15;
            } else {
                active = sound_get_listener_volume_and_pan(record->positionX, record->positionY,
                         record->positionZ, record->volume, record->farDistance,
                         record->nearDistance, panOut, (s32 *)&volume, &distance);
            }
            if (gLevelChange != 0) {
                volume = 0;
            }
            cents = record->cents;
            mix = record->fxMix;
            sound = record->sample;
            if ((flags & 0x10) && (record->callback != 0)) {
                record->flags = flags;
                if (((SoundRecordCallback)record->callback)((void *)(offset + (u32)records),
                        &active, &volume, &pan, &cents, &mix, &sound) != 0) {
                    sound_stop_dynamic_record(records, index, count);
                    goto next_record;
                }
                handle = record->handle;
                flags = record->flags;
            }
            if (sound != 0) {
                if (volume != 0) {
                    f32 alCents2Ratio(s32);

                    fxmix = (pan & 0x80) | mix;
                    pan &= 0x7F;
                    if (flags & 0x200) {
                        pan = 0x80 - pan;
                        if (pan == 0x80) {
                            pan = 0x7F;
                        }
                        fxmix ^= 0x80;
                    }
                    pitch.value = alCents2Ratio(cents);
                    if (handle == 0) {
                        if (flags & 0xC00) {
                            if ((flags & 0xC00) == 0x400) {
                                temporary = 0;
                            } else {
                                temporary = 1;
                            }
                        } else {
                            temporary = gSoundFxBus;
                        }
                        handle = sound_start(0, sound, (u16)volume,
                                             (u8)pan, cents, fxmix, temporary);
                        if (handle != 0) {
                            flags |= 1;
                            record->sample = sound;
                        }
                    } else {
                        if (volume != (u16)record->lastVolume) {
                            sound_set_parameter(handle, 8, volume);
                        }
                        if (pan != (record->pan & 0x7F)) {
                            sound_set_parameter(handle, 4, pan);
                        }
                        if (fxmix != (record->fxMix | (record->pan & 0x80))) {
                            sound_set_parameter(handle, 0x100, fxmix);
                        }
                        if (flags & 4) {
                            temporary = ((u16)record->lastDistance - distance) * gFrameTicks / 3;
                            if (temporary >= 0x16F) {
                                ratio = 2.0f;
                            } else {
                                unclampedRatio = 367.0f / (f32)(0x16F - temporary);
                                ratio = unclampedRatio;
                                if (unclampedRatio > 2.0f) {
                                    ratio = 2.0f;
                                } else if (unclampedRatio < 0.5f) {
                                    ratio = 0.5f;
                                }
                            }
                            pitch.value *= ratio;
                            pitchDelta = pitch.value - record->pitch;
                            pitch.value = record->pitch + pitchDelta * 0.3f;
                        }
                        start = pitch.bits;
                        if (pitch.value != record->pitch) {
                            sound_set_parameter(handle, 0x11, start);
                        }
                    }
                    record->lastDistance = distance;
                    record->lastVolume = volume;
                    record->pan = pan | fxmix;
                    record->fxMix = mix;
                    record->pitch = pitch.value;
                } else if (flags & 8) {
                    if (handle != 0) {
                        sound_stop(handle);
                    }
                    handle = 0;
                    flags &= ~1;
                } else {
                    sound_stop_dynamic_record(records, index, count);
                    goto next_record;
                }
            }
        }
        record->handle = handle;
        record->flags = flags;
next_record:
        index++;
        offset += sizeof(*records);
        } while ((index < *count) && (index < end));
    }
}

void sound_update_stop_queue(void);

void sound_update_listeners(void) {
    s32 index;
    s32 kept;
    s32 delta;

    if ((gSoundPaused == 0) && (gSoundPauseRequested == 0)) {
        for (index = 0; index <= gViewLastIndex; index++) {
            Camera *current = &gCameras[index];

            if ((gViewLastIndex != 0) || (current->movementMode & 0x80000)) {
                gSoundListeners[index].distanceX = (s32)current->position.x;
                gSoundListeners[index].distanceY = (s32)current->position.y;
                gSoundListeners[index].distanceZ = (s32)current->position.z;
            } else {
                gSoundListeners[index].distanceX = (s32)current->focus.x;
                gSoundListeners[index].distanceY = (s32)current->focus.y;
                gSoundListeners[index].distanceZ = (s32)current->focus.z;
            }
            gSoundListeners[index].cameraX = (s32)current->position.x;
            gSoundListeners[index].cameraY = (s32)current->position.y;
            gSoundListeners[index].cameraZ = (s32)current->position.z;
            gSoundListeners[index].viewYaw = current->viewYaw;
        }
        sound_update_stop_queue();
        sound_update_dynamic_sounds(gSoundDynamicSounds, &gSoundDynamicCount, 0, gSoundDynamicCount);
        for (index = 0, kept = 0; index < gSoundDynamicCount; index++) {
            gSoundDynamicSounds[kept] = gSoundDynamicSounds[index];
            if (!(gSoundDynamicSounds[kept].flags & 0x80)) {
                kept++;
            }
        }
        gSoundDynamicCount = kept;
    }
    if ((gSoundVolume != gSoundVolumeTarget) || (gSoundPaused != gSoundPauseRequested)) {
        if (gSoundPauseRequested == 1) {
            func_80017780(0, 0);
            func_80017780(1, 0);
        } else {
            func_80017780(0, gSoundVolume);
            func_80017780(1, ((u16 *)&gSoundVolume)[1]);
            delta = (s32)((f32)(gSoundVolumeTarget - gSoundVolume) * gSoundVolumeRate);
            if (delta != 0) {
                gSoundVolume += delta;
            } else {
                gSoundVolume = gSoundVolumeTarget;
            }
        }
        gSoundPaused = gSoundPauseRequested;
    }
}
void sound_level_mode_noop(s32 mode) {
}


void sound_set_paused(s32 arg0) {
    if (arg0 != 0) {
        gSoundPauseRequested = 1;
        return;
    }
    gSoundPauseRequested = 0;
}
typedef struct {
    u16 base;
    u16 count;
} SoundVariant;

/* Five variants for each of 20 sound groups: first sound and how many to choose from. */
const SoundVariant gSoundSurfaceSounds[20][5] = {
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 602, 4 }, { 596, 4 }, { 600, 2 }, { 595, 1 }, { 683, 4 } },
    { { 584, 4 }, { 588, 4 }, { 592, 2 }, { 594, 1 }, { 683, 4 } },
    { { 624, 4 }, { 618, 4 }, { 622, 2 }, { 617, 1 }, { 683, 4 } },
    { { 668, 4 }, { 662, 4 }, { 666, 2 }, { 661, 1 }, { 683, 4 } },
    { { 573, 4 }, { 577, 4 }, { 581, 2 }, { 583, 1 }, { 683, 4 } },
    { { 613, 4 }, { 607, 4 }, { 611, 2 }, { 606, 1 }, { 683, 4 } },
    { { 679, 4 }, { 673, 4 }, { 677, 2 }, { 672, 1 }, { 683, 4 } },
    { { 584, 4 }, { 588, 4 }, { 592, 2 }, { 594, 1 }, { 683, 4 } },
    { { 635, 4 }, { 629, 4 }, { 633, 2 }, { 628, 1 }, { 683, 4 } },
    { { 646, 4 }, { 640, 4 }, { 644, 2 }, { 639, 1 }, { 683, 4 } },
    { { 646, 4 }, { 640, 4 }, { 644, 2 }, { 639, 1 }, { 683, 4 } },
    { { 158, 1 }, { 158, 1 }, { 158, 1 }, { 158, 1 }, { 683, 4 } },
    { { 602, 4 }, { 596, 4 }, { 600, 2 }, { 595, 1 }, { 683, 4 } },
    { { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 }, { 0, 0 } },
    { { 657, 4 }, { 651, 4 }, { 655, 2 }, { 650, 1 }, { 683, 4 } },
    { { 159, 0 }, { 159, 0 }, { 159, 0 }, { 159, 0 }, { 683, 4 } },
    { { 657, 4 }, { 651, 4 }, { 655, 2 }, { 650, 1 }, { 683, 4 } },
    { { 160, 0 }, { 160, 0 }, { 160, 0 }, { 160, 0 }, { 683, 4 } },
    { { 646, 4 }, { 640, 4 }, { 644, 2 }, { 639, 1 }, { 683, 4 } },
};

/* 16-bit values that no code refers to. They lie between the variant table
 * and this unit's float literals, so they are this unit's. Their type and
 * purpose are not known; the last element may be alignment instead. */
const u16 D_8002C3D0[20] = {
    0, 10000, 7500, 11000, 9000, 11000, 22000, 16384, 9000, 11000,
    9000, 9000, 16382, 9000, 9000, 9000, 9000, 9000, 0, 0,
};
s32 material_get_kind(s32);
s32 sound_pick_variant(s32, s32);

s32 sound_pick_surface_sound(s32 arg0, s16 *volume, s32 variant) {
    s32 sound;

    arg0 = material_get_kind(arg0);
    if (volume != 0) {
        if (gViewLastIndex != 0) {
            *volume = 0x7FFF / (gViewLastIndex + 1);
        } else {
            *volume = 0x7FFF;
        }
    }
    sound = gSoundSurfaceSounds[arg0][variant].base;
    if (gSoundSurfaceSounds[arg0][variant].count >= 2) {
        sound = sound_pick_variant(sound, gSoundSurfaceSounds[arg0][variant].count);
    }
    return sound & 0xFFFF;
}
