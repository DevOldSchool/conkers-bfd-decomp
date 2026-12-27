#include "types.h"
#include "game_functions.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_CC4A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

s32 func_1509F6B0(s32, s32, s32, s32);
s32 func_1509F5A8(s32, s32, s32);
s32 func_1509F4E8(s32, s32, s32, s32, u32);
u32 func_1509F354(s32, s32, u32, u32, s32, s32, s32);
void func_1509F47C(s32, s32, s32, s32, s32, s32);
void func_1509F5F4(s32, u32, s32, s32, s32, s32);
s32 func_1509F6E8(s32, s32, s32, s32, s32);
void func_15103C14(s32, s32, u32, s32, s32);

s32 func_1509EFF0(s32 arg0, s32 *arg1) {
    s32 result;
    s32 volume;
    s32 pan;
    s32 flag;
    s32 kind;

    if (gEventArgumentCount == 1) {
        result = func_1509F6B0(arg0, 0x7FFF, 0, 0x40);
    } else {
        kind = arg1[1];
        switch (kind) {
        case 1:
            pan = 0x40;
            if (gEventArgumentCount >= 4) {
                volume = arg1[3];
                if (gEventArgumentCount == 5) {
                    pan = arg1[4];
                }
            } else {
                volume = 0;
            }
            result = func_1509F6B0(arg0, arg1[2], volume, pan);
            break;
        case 0:
            switch (arg1[5] & 0xF000) {
            case 0x2000:
                return func_1509F354(arg0, arg1[2] & 0xFFF, arg1[3], arg1[4], arg1[5] & 0xFFF, arg1[6], arg1[7]);
            case 0x3000:
                func_1509F47C(arg0, arg1[2] & 0xFFF, arg1[4], arg1[5] & 0xFFF, arg1[6], arg1[7]);
                return 0;
            case 0x4000:
                return func_1509F4E8(arg0, arg1[2] & 0xFFF, arg1[4], arg1[5] & 0xFFF, arg1[6]);
            default:
                result = func_1509F5A8(arg0, arg1[2] & 0xFFF, arg1[4]);
                break;
            }
            break;
        case 2:
            flag = 0;
            if (gEventArgumentCount >= 7 && arg1[6] != 0) {
                flag = 1;
            }
            func_1509F5F4(arg0 & 0xFFF, arg1[2], arg1[3] & 0xFFF, arg1[4], arg1[5], flag);
            result = 0;
            break;
        case 3:
            result = func_1509F6E8(arg0, arg1[3] & 0xFFF, arg1[2], arg1[4], arg1[5]);
            break;
        case 4:
            func_15103C14(arg0, arg1[3] & 0xFFF, arg1[2], arg1[4], arg1[5]);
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
s32 func_1509F248(s32 arg0, s32 *arg1) {
    if (arg0 != 0) {
        sound_stop(((u32) (*arg1 & 0xFFFF0000) >> 0x10) & 0xFFFF);
    }
    return 1;
}
/* Call context: func_1509F660: unique active declaration in the allowed source */
/* Call context: func_1509F77C: unique active declaration in the allowed source */
void func_1509F660(s32, s32);
void func_1509F77C(s32, s32, s32, s32, s32);

s32 func_1509F284(s32 arg0, s32 arg1, s32 *arg2) {
    switch (arg1) {
    case 1:
        func_1509F660(arg2[2] & 0xFFF, 0);
        return 1;
    case 0:
        func_1509F660(arg2[2] & 0xFFF, 1);
        return 1;
    case 2:
        func_1509F77C((u32)(arg2[0] & 0xFFFF0000) >> 16, arg2[2] & 0xFFF, arg2[3], arg2[4], arg2[5]);
        return 1;
    default:
        return 0;
    }
}

s32 func_1509F33C(s32 arg0, s32 arg1, s32 *arg2) {
    return 0;
}
s32 sound_play_at_actor(s32, s32, u32, s16, s32);         /* extern */
s32 sound_actor_is_playing(s32);                             /* extern */
s32 actor_find_by_spawn_index(s32);                             /* extern */

u32 func_1509F354(s32 arg0, s32 arg1, u32 arg2, u32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 result;
    u8 count;
    u8 pick;

    result = actor_find_by_spawn_index(arg4);
    if (arg3 >= 0x8000) {
        arg3 = 0x7FFF;
    }
    if (result == 0) {
        return arg2;
    }
    if (sound_actor_is_playing(result) == 0) {
        if (arg2 == 0) {
            arg2 = -1U >> (32 - (u8)(arg1 - arg0 + 1));
        }
        count = arg1 - arg0 + 1;
        do {
            pick = random_u32() % count;
        } while (!((1 << pick) & arg2));
        if (sound_play_at_actor((u16)(pick + arg0), result, arg3, arg5, arg6) != 0) {
            arg2 ^= 1 << pick;
        }
    }
    return arg2;
}
s32 sound_pick_variant(s32, s32);
void placed_object_play_sound(void *, s32, s32, s16, s32, s32);

void func_1509F47C(s32 arg0, s32 arg1, s32 arg2, s32 objectId, s32 arg4, s32 arg5) {
    void *sp24;

    sp24 = placed_object_find_by_id(objectId);
    placed_object_play_sound(sp24, sound_pick_variant(arg0, ((arg1 - arg0) + 1) & 0xFF),
                  arg2, arg4, arg5, 0);
}
s32 sound_pick_variant(s32, s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_1509F4E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4) {
    Zone *entry;
    s32 limit;

    entry = &gZones[arg3];
    limit = entry->halfWidth;
    if (arg4 >= (u32)limit) {
        arg4 = (u32)(limit - 1);
    }
    return sound_play(sound_pick_variant(arg0, ((arg1 - arg0) + 1) & 0xFF), arg2,
                   0, 0, 0,
                   entry->x, entry->y, entry->z,
                   (s32)arg4, limit);
}
/* Call context: sound_play_with_pan: unique active project prototype */
s32 sound_play_with_pan(s32, s32, s32, s32, s32);

s32 func_1509F5A8(s32 arg0, s32 arg1, s32 arg2) {
    return sound_play_with_pan(sound_pick_variant(arg0, ((arg1 - arg0) + 1) & 0xFF), (u16)arg2, 0x40, 0, 0);
}
void func_1509F5F4(s32 arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 result;

    result = actor_find_by_spawn_index(arg2);
    if (result == 0) {
        return;
    }
    if (arg5 == 0) {
        if (sound_actor_is_playing(result) != 0) {
            return;
        }
    }
    sound_play_at_actor((u16)arg0, result, arg1, arg3, arg4);
}
void sound_stop_actor_channel2(s32);
void sound_stop_actor(s32);

void func_1509F660(s32 arg0, s32 arg1) {
    s32 temp_v0;

    temp_v0 = actor_find_by_spawn_index(arg0);
    if (temp_v0 != 0) {
        if (arg1 != 0) {
            sound_stop_actor(temp_v0);
            return;
        }
        sound_stop_actor_channel2(temp_v0);
    }
}
/* Call context: sound_play_with_pan: unique active project prototype */
s32 sound_play_with_pan(s32, s32, s32, s32, s32);

s32 func_1509F6B0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return sound_play_with_pan(arg0, (u16)arg1, (u8)arg3, (s16)arg2, 0);
}
s32 actor_find_by_spawn_index(s32);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);

s32 func_1509F6E8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Actor *temp_v0;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;

    temp_v0 = (Actor *)actor_find_by_spawn_index(arg1);
    if (temp_v0 == 0) {
        return 0;
    }
    temp_a0 = (s32)temp_v0->x_position;
    temp_a1 = (s32)temp_v0->y_position;
    temp_a2 = (s32)temp_v0->z_position;
    return sound_play(arg0, arg2, 0, 0, 0, temp_a0, temp_a1, temp_a2, arg3, arg4);
}
void func_1000F91C(u16, s32, s16, s32, s32, s32, s32, s32, s32, s32);

void func_1509F77C(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a2;
    Actor *temp_v0;

    temp_v0 = (Actor *)actor_find_by_spawn_index(arg1);
    temp_a0 = (s32)temp_v0->x_position;
    temp_a1 = (s32)temp_v0->y_position;
    temp_a2 = (s32)temp_v0->z_position;
    func_1000F91C(arg0, 0x7FFF, arg2, 0, 0,
                  temp_a0, temp_a1, temp_a2, arg3, arg4);
}
