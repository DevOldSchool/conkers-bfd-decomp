#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/audio/music_init.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void music_reset(void);
void osCreateMesgQueue(OSMesgQueue *, OSMesg *, s32);
void sequence_set_message_queue(s32, u8 *);
void music_after_beat_queues_noop_runtime(s32, s32, s32);

void music_init(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        osCreateMesgQueue((OSMesgQueue *)(gMusicBeatQueues + i * 0x18), gMusicBeatMessages[i], 8);
        sequence_set_message_queue(i & 0xFF, (gMusicBeatQueues + i * 0x18));
    }
    music_after_beat_queues_noop_runtime(0, 6, 1);
    music_reset();
}
