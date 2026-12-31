#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_music.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

typedef struct MusicEventArgs {
    s32 descriptor;
    s32 command;
    s32 value0;
    s32 value1;
    s32 value2;
} MusicEventArgs;

void music_change(s32, s32, s32);
void music_set_volume(s32, s32, s32);
void music_stop(s32, s32);
s32 music_set_channel_volume(s32, s32, s32, s32);
s32 music_jump_to_marker(s32, s32, s32, s32);
void music_pause_tune(s32, s32);

s32 event_command_music(s32 tune, u32 kind, MusicEventArgs *args) {
    s32 value;
    s32 mode;

    switch (kind) {
    case 0:
        music_change(tune & 0xFFF, args->value0, args->value1);
        return 1;
    case 2:
        music_set_volume(tune & 0xFFF, args->value0, 0);
        return 1;
    case 5:
        music_set_volume(tune & 0xFFF, args->value0, 1);
        return 1;
    case 1:
        music_stop(tune & 0xFFF, args->value0);
        return 1;
    case 3:
        if (gEventArgumentCount == 5) {
            return music_set_channel_volume(tune & 0xFFF, args->value0, args->value1, args->value2);
        }
        return music_set_channel_volume(tune & 0xFFF, args->value0, args->value1, 0x3C);
    case 4:
        value = tune & 0xFFF;
        if (gEventArgumentCount == 5) {
            return music_jump_to_marker(tune & 0xFFF, args->value0, args->value1, args->value2 & 0xFFF);
        }
        return music_jump_to_marker(value, args->value0, args->value1, value);
    case 6:
        mode = 1;
        if (gEventArgumentCount == 3) {
            mode = args->value0;
        }
        music_pause_tune(tune & 0xFFF, mode);
        return 1;
    default:
        goto block_default;
    }
block_default:
    return 0;
}
s32 music_has_no_successor(s32);
s32 music_get_sync_flags(s32);

s32 event_query_music(s32 tune, s32 query, s32 *args) {
    switch (query) {                                 /* irregular */
    case 7:
        return music_has_no_successor(tune);
    case 8:
        return music_get_sync_flags(tune);
    default:
        return 0;
    }
}
