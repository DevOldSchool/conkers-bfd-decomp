#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_130CB0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

void bzero(void *arg0, s32 arg1);

void func_15103800(void) {
    bzero(D_800D9AB0, 8);
}
void func_15103828(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (D_800D9AB0[i]) {
            if (gFrameTicks < D_800D9AB0[i]) {
                D_800D9AB0[i] -= gFrameTicks;
            } else {
                D_800D9AB0[i] = 0;
            }
        }
    }
}
/* Call context: sound_play_at_actor: unique active project prototype */
/* Call context: sound_stop: unique active project prototype */
s32 sound_play_at_actor(s32, s32, u32, s16, s32);
void sound_stop(u16);

typedef struct Game130CB0Record {
    s16 field0;
    s16 x;
    s16 y;
    s16 z;
    u16 field8;
    s16 fieldA;
    u32 fieldC;
    s32 flags;
    u8 pad14[4];
    s32 remaining;
    Actor *source;
    u8 pad20[4];
    u16 field24;
} Game130CB0Record;
s32 func_15103910(void *arg0, s32 *arg1, u32 *arg2, s32 *arg3, s32 *arg4, s32 *arg5, u16 *arg6) {
    s16 remaining;
    Game130CB0Record *record;
    Actor *source;

    record = arg0;
    source = record->source;
    remaining = record->remaining;
    record->x = (s16)(s32)source->x_position;
    record->y = (s16)(s32)source->y_position;
    record->z = (s16)(s32)source->z_position;
    if (remaining != 0) {
        if (*arg6 != 0) {
            record->remaining = (*arg6 << 16) | (record->remaining & 0xFFFF);
            record->field0 = 0;
            *arg6 = 0;
            sound_play_at_actor(0x5B0, (s32)source, 0x61A8, 0x64, 0x78);
            return 0;
        }
        remaining -= gFrameTicks;
        if (remaining <= 0) {
            *arg6 = record->remaining >> 16;
            record->field0 = *arg6;
            *arg2 = record->fieldC;
            *arg1 = 1;
            record->remaining = 0;
            return 0;
        }
    } else {
        *arg2 = record->fieldC;
        *arg1 = 1;
        if (record->field24 == 0) {
            sound_play_at_actor(0x5B1, (s32)source, record->fieldC, record->fieldA, record->field8);
            return 1;
        }
        if (source->unk8C != record->field24) {
            sound_stop(source->unk8C);
            source->unk8C = record->field24;
        }
        record->flags &= ~0x80;
    }
    record->remaining = (record->remaining & 0xFFFF0000) | remaining;
    return 0;
}

void sound_set_parameter(u16, s32, s32);

s32 func_15103AA0(void *arg0, s32 *arg1, u32 *arg2, s32 *arg3,
                  s32 *arg4, s32 *arg5, u16 *arg6) {
    u32 remaining;
    Game130CB0Record *record;
    Actor *source;

    record = arg0;
    source = record->source;
    remaining = record->remaining & 0x7FFF;
    record->x = (s16)(s32)source->x_position;
    record->y = (s16)(s32)source->y_position;
    record->z = (s16)(s32)source->z_position;
    if (remaining != 0) {
        if (*arg6 != 0) {
            record->remaining = (*arg6 << 16) | (record->remaining & 0xFFFF);
            record->field0 = 0;
            *arg6 = 0;
            sound_play_at_actor(0x5B0, (s32)source, -0x61A8, record->fieldA, record->field8);
            return 0;
        }
        if (remaining <= gFrameTicks) {
            *arg6 = record->remaining >> 16;
            record->field0 = *arg6;
            record->remaining &= ~0x7FFF;
            return 0;
        }
        remaining -= gFrameTicks;
    } else {
        if (record->field24 == 0) {
            sound_play_at_actor(0x5B1, (s32)source, -0x61A8, record->fieldA, record->field8);
            return 1;
        }
        if (record->remaining != 0) {
            if (!(record->remaining & 0x8000)) {
                sound_set_parameter(record->field24, -0x8000, 2);
            }
            record->remaining = 0;
        }
        record->flags &= ~0x80;
    }
    record->remaining = (record->remaining & ~0x7FFF) | remaining;
    return 0;
}
typedef s32 (*Game130CB0SoundCallback)(void *, s32 *, u32 *, s32 *, s32 *, s32 *, u16 *);

s32 sound_actor_is_playing(void *);
void *actor_find_by_spawn_index(s32);
s32 func_15103910(void *, s32 *, u32 *, s32 *, s32 *, s32 *, u16 *);
s32 func_15103AA0(void *, s32 *, u32 *, s32 *, s32 *, s32 *, u16 *);

void func_15103C14(s32 arg0, s32 arg1, u32 arg2, s32 arg3, s32 arg4) {
    Actor *actor;
    s32 special;

    special = 0;
    if (D_800D9AB0[arg3] == 0 || arg0 == 0x58D) {
        actor = actor_find_by_spawn_index(arg1);
        if (actor != 0 && sound_actor_is_playing(actor) == 0) {
            if (arg2 != 0) {
                if (arg4 != 0) {
                    arg0 += (random_u32() % arg2) * 2;
                } else {
                    arg0 += random_u32() % arg2;
                }
            }
            if ((s32)actor->camera != 0) {
                special = 1;
            } else if (arg4 != 0) {
                arg0 += 1;
            }
            if (special != 0) {
                sound_start_dynamic(arg0, (s16)(s32)actor->x_position,
                    (s16)(s32)actor->y_position, (s16)(s32)actor->z_position,
                    0x7530, 0x7FFF, 0x7FFE, func_15103910,
                    0x14, (s32)actor, 0x100, 0);
            } else {
                sound_start_dynamic(arg0, (s16)(s32)actor->x_position,
                    (s16)(s32)actor->y_position, (s16)(s32)actor->z_position,
                    0x7FBC, 0x7FFF, 0x7FFE, func_15103AA0,
                    (arg4 << 15) | 0x14, (s32)actor, 0x100, 0);
            }
            D_800D9AB0[arg3] = 0x258;
        }
    }
}
