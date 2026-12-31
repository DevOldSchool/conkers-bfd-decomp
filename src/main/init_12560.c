#include "types.h"
#include "globals.h"

/*
 * Reviewed source unit: src/main/init_12560.c
 * Boundary evidence: docs/evidence/boundaries/main/main_sequence_api_mp3_adapter_boundaries.md
 */

typedef struct {
    s32 buffer;
    s32 capacity;
    s32 readPosition;
    s32 writePosition;
} Mp3TextTransport;

extern Mp3TextTransport gVoiceTextTransport;
s32 ring_buffer_write(Mp3TextTransport *, s32 *, s32);

void voice_queue_text(s32 arg0, u8 *text, s32 length) {
    ring_buffer_write(&gVoiceTextTransport, (s32 *)text, length);
}
void mp3_init_playback(ALHeap *);
void ring_buffer_init(Mp3TextTransport *, s32, s32);
void func_851F3C1C(void (*)(s32, u8 *, s32));
void voice_queue_text_runtime(s32, u8 *, s32);

void voice_init(ALHeap *arg0) {
    mp3_init_playback(arg0);
    ring_buffer_init(&gVoiceTextTransport, (s32)gVoiceTextBuffer, 0x40);
    func_851F3C1C(voice_queue_text_runtime);
}
s32 func_851F2CDC(void);
void func_851F2D6C(s32, s32);
void func_851F2BA8(void);

void voice_stop_for_level(s32 arg0) {
    s32 state;

    state = func_851F2CDC();
    if ((arg0 != 0x1E) || (gPreviousLevel != LEVEL_W2_LIFTTUNNEL)) {
        if (state == 1) {
            func_851F2D6C(0, 0x2B02);
            return;
        }
        if (state != 0) {
            func_851F2BA8();
        }
    }
}
u8 *asset_find_rom_address(s32 *, s32, ...);
void func_851F2960(s32, s32);
void func_851F2DFC(s32, s32);
void func_851F2E4C(s32, s32);

void voice_play(s32 arg0, s32 volume, s32 pan) {
    void *resource;
    s32 size;

    size = 0;
    resource = asset_find_rom_address(&size, 2, 0x16, arg0);
    gVoiceStream = arg0;
    if ((resource != 0) && (size != 0)) {
        func_851F2D6C(volume, 0);
        func_851F2DFC(pan, 1);
        if (arg0 != 0xD2) {
            func_851F2E4C(0xA, 0x2AF8);
        } else {
            func_851F2E4C(0, 0);
        }
        func_851F2960((s32)resource, size);
    }
}
s32 ring_buffer_read(Mp3TextTransport *, u8 *, s32);

s32 voice_read_text(u8 *text, s32 capacity) {
    return ring_buffer_read(&gVoiceTextTransport, text, capacity);
}
typedef struct {
    u8 pad0[0x14];
    f32 x;
    f32 y;
    f32 z;
    u8 pad20[0x2F8];
    s32 field318;
} Mp3SpatialState;

s32 sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);

s32 voice_play_at_actor(u16 arg0, u8 *arg1, s32 arg2, s16 otherLimit, s32 flaggedLimit) {
    s32 pan;
    s32 volume;
    s32 spatial;

    if (((Mp3SpatialState *)arg1)->field318 != 0) {
        voice_play(arg0, arg2, 0x40);
    } else {
        sound_get_listener_volume_and_pan((s32)((Mp3SpatialState *)arg1)->x,
                     (s32)((Mp3SpatialState *)arg1)->y,
                     (s32)((Mp3SpatialState *)arg1)->z,
                     arg2, (u16)flaggedLimit, otherLimit, &pan, &volume, &spatial);
        voice_play(arg0, volume, pan);
    }
    return 1;
}
s32 func_851F2CDC(void);

s32 voice_is_playing(void) {
    s32 state;

    state = func_851F2CDC();
    if ((state == 1) || (state == 2) || (state == 5)) {
        return 1;
    }
    return 0;
}
