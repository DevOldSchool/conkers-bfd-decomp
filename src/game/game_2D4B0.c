#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/game_2D4B0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_singletons_final.md
 */

void music_reset(void);
void func_10023790(OSMesgQueue *, void *, s32);
void sequence_set_message_queue(s32, u8 *);
void func_100085A4(s32, s32, s32);

void music_init(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        func_10023790((OSMesgQueue *)(gMusicBeatQueues + i * 0x18), (gMusicBeatMessages + i * 0x20), 8);
        sequence_set_message_queue(i & 0xFF, (gMusicBeatQueues + i * 0x18));
    }
    func_100085A4(0, 6, 1);
    music_reset();
}
