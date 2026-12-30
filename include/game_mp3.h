#ifndef CONKER_GAME_MP3_H
#define CONKER_GAME_MP3_H

#include "types.h"

/*
 * The state of the MP3 player: the SDK's g_Mp3Vars (config/game/us-sdk.ld). The layout and the member names are
 * those of `struct mp3vars` in lib/libultrare/src/libultrare/mp3/playback.c, whose pointers to library types are
 * void pointers here. Members that the library names only by an address or offset are unk_<HEX>. mp3_init_playback
 * clears 0xA0 bytes, four more than that structure has.
 */
typedef struct Mp3Filter {
    s16 frequency;
    s16 amount;
    s32 state;
    s16 coefficients[16];
    s32 first;
    void *stateLeft;
} Mp3Filter;

typedef struct Mp3Vars {
    s32 romaddr;
    void *stream;
    void *em_state;
    s16 em_pan;
    s16 em_volume;
    s16 em_cvolL;
    s16 em_cvolR;
    s16 em_dryamt;
    s16 em_wetamt;
    u16 em_lratl;
    s16 em_lratm;
    s16 em_ltgt;
    u16 em_rratl;
    s16 em_rratm;
    s16 em_rtgt;
    s16 em_first;
    s32 em_delta;
    s32 em_segEnd;
    Mp3Filter filter;
    s32 filesize;
    s32 dmaoffset;
    u16 *unk_68;
    s32 unk_6C;
    s32 unk_70;
    void *unk_74[1];
    u32 unk_78;
    void *dmafunc;
    void *textCallback;
    u32 state;
    u32 currentvol;
    u32 unk_8C;
    u32 unk_90;
    s16 currentpan;
    s16 targetpan;
    u8 statetimer;
    u8 dualchannel;
    u8 unk_9A;
    u8 unk_9B[5];
} Mp3Vars;                  // size 0xA0

extern Mp3Vars g_Mp3Vars;

#endif
