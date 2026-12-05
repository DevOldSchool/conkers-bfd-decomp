#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_135780.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game135780EmitterState {
    f32 accumulator;
    s16 *configuration;
    u8 flags;
} Game135780EmitterState;

typedef struct Game135780SpawnPacket {
    s32 flags;
    s32 word4;
    s16 kind;
    s16 life;
    s32 wordC;
    s32 word10;
    u8 byte14, byte15, byte16, byte17;
    u8 byte18, byte19, byte1A, byte1B;
    u8 byte1C, byte1D;
    s16 short1E, short20, short22;
    f32 scale, width, height;
    f32 x, y, z;
    f32 float3C, float40, float44, float48, float4C, float50, float54;
    s32 flags58;
    s32 word5C;
    s8 mode60, mode61, mode62, mode63, mode64, mode65;
    u8 tail66[0xA];
} Game135780SpawnPacket;

typedef struct Game135780Emitter {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[0x1B];
    Game135780EmitterState state;
} Game135780Emitter;

typedef struct Game135780Effect {
    u8 unk_0[0xA8];
    f32 unk_A8[5];
} Game135780Effect;

void *func_10022EC0(void *, const void *, u32);
void func_1514373C(f32, f32, f32 *, f32 *);
f32 func_150ADA68(void);
extern f32 D_800BE9A4;

void func_151082D0(Game135780Emitter *arg0) {
    f32 random;
    Game135780SpawnPacket packet;
    f32 extra[5];
    Game135780EmitterState *state;

    state = &arg0->state;
    // RULE-EXCEPTION: once-used copy, random is read before the 0.03f/0.01f literal loads at 0x1510831C; inline scores 563, an unused f32 355
    random = func_150ADA68();
    state->accumulator = state->accumulator + (0.030000001f + random * 0.010000001f) * D_800BE9A4;
    if (state->accumulator > 1.0f) {
        if (state->flags & 1) {
            Game135780Effect *spawned;

            packet.byte1D = 0x74;
            packet.kind = 0x5310;
            packet.flags = 0x200005;
            packet.word4 = 0x9F0600;
            packet.wordC = 0;
            packet.word10 = 0;
            packet.byte14 = 0xFF;
            packet.byte15 = 0xFF;
            packet.byte16 = 0xFF;
            packet.byte17 = 0xFF;
            packet.byte1C = 0xFF;
            packet.short1E = 1;
            packet.float3C = 0.0f;
            packet.float40 = 0.0f;
            packet.float44 = 0.0f;
            packet.float48 = 0.0f;
            packet.float4C = 0.0f;
            packet.float50 = 0.0f;
            packet.float54 = 0.0f;
            packet.short20 = 0xFF;
            packet.short22 = 1;
            packet.scale = 1.0f;
            packet.mode60 = 6;
            packet.mode61 = 6;
            packet.mode62 = 0x18;
            packet.mode63 = -1;
            packet.mode64 = -1;
            packet.mode65 = 0;
            packet.word5C = 0;
            packet.life = 0x12C;
            packet.byte18 = 0xFF;
            packet.byte19 = 0xFF;
            packet.byte1A = 0xFF;
            extra[4] = 0.0f;
            do {
                extra[1] = (func_150ADA68() * 20.0f) + 30.0f;
                extra[0] = extra[1];
                extra[2] = extra[1] * 0.15f;
                extra[3] = extra[2] * 0.5f;
                packet.width = (func_150ADA68() * 500.0f) + 600.0f;
                packet.height = packet.width * 0.5f;
                func_1514373C(2.0f * (func_150ADA68() * 3.1415927f), state->configuration[3], &packet.x, &packet.z);
                packet.x += state->configuration[0];
                packet.z += state->configuration[2];
                packet.y = state->configuration[1] + (state->configuration[4] * func_150ADA68());
                // RULE-EXCEPTION: split flag bits, the reference's temporaries from 0x15108588 (ori t9,v0,0xc000) need the two constants; | 0xC000 scores 50
                packet.flags58 = ((func_150ADA20() & 1) ? 0x40 : 0) | 0x8000 | 0x4000;
                packet.byte1B = (func_150ADA20() & 0x7F) + 0x80;
                spawned = func_15130280(&packet, 2, 0, 0x14, arg0->unk_C, arg0->unk_1);
                if (spawned != NULL) {
                    func_10022EC0(spawned->unk_A8, extra, 0x14);
                }
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        } else {
            do {
                state->accumulator -= 1.0f;
            } while (state->accumulator > 1.0f);
        }
    }
}
f32 func_150ADA68();                                /* extern */
extern f32 D_800BE9A4;

s32 func_15108658(u8 *arg0, s32 arg1) {
    f32 *timer;
    f32 span;

    timer = (f32 *)(arg0 + 0xA8);
    span = timer[1] - timer[0];
    if ((timer[0] < timer[3]) || (span < timer[3])) {
        *(s32 *)(arg0 + 0x1C) = 0;
    } else if ((timer[0] < timer[2]) || (span < timer[2])) {
        *(s32 *)(arg0 + 0x1C) = 0x10000;
    } else {
        *(s32 *)(arg0 + 0x1C) = 0x20000;
    }
    if (timer[4] != 0) {
        f32 remaining = 11.0f - timer[4];

        if ((timer[4] < 1.5730001f) || (remaining < 1.5730001f)) {
            *(s32 *)(arg0 + 0x1C) = 0;
            *(s8 *)(arg0 + 0x74) = -1;
        } else {
            *(s8 *)(arg0 + 0x74) = 3;
        }
        timer[4] -= D_800BE9A4;
        if (timer[4] < 0.0f) {
            timer[4] = 0.0f;
            *(s8 *)(arg0 + 0x74) = -1;
        }
    } else {
        timer[0] -= D_800BE9A4;
        if (timer[0] < 0.0f) {
            return 0;
        }
        if (*(s32 *)(arg0 + 0x1C) == 0x20000) {
            if (func_150ADA68() < 0.051000003f) {
                timer[4] = 11.0f;
            }
        }
    }
    return 1;
}
void func_151087FC(u8 *arg0, u8 arg1, u8 arg2) {
    u8 *state = arg0 + 0x28;

    if (arg2 == 0x2B) {
        state[8] |= 1;
    } else if (arg2 == 0x2C) {
        state[8] &= ~1;
    }
}
