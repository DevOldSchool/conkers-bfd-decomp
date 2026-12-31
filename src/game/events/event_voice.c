#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/game/events/event_voice.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_descriptor_callback_families.md
 */

extern void voice_play(s32 arg0, s32 arg1, s32 arg2);
extern void func_151F2D6C(s32 arg0, s32 arg1);
extern void func_151F2BA8(void);

s32 event_command_voice(s32 voice, s32 command, s32 *args) {
    switch (command) {
    case 0: {
        s32 volume = 0x7FFF;
        if (gEventArgumentCount >= 3) {
            volume = args[2];
        }
        voice_play(voice, volume, 0x40);
        return 1;
    }
    case 1:
        if (gEventArgumentCount == 4) {
            func_151F2D6C(args[2], args[3]);
        } else {
            func_151F2D6C(args[2], 0);
        }
        return 1;
    case 2:
        func_151F2BA8();
        return 1;
    default:
        return 0;
    }
}
s32 func_151F2CDC();                                /* extern */

s32 event_query_voice(s32 voice, s32 query, s32 *args) {
    if (query == 3) {
        return func_151F2CDC() == 1;
    }
    return 0;
}
