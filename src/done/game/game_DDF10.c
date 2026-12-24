#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DDF10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

/* Emission rate and its random part in func_150B0D20, by whether the character is large.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_8009F860[2] = { 1.0f, 1.2590001f };
const f32 D_8009F868[2] = { 0.0f, 1.079f };

f32 func_150ADA68();                                /* extern */

void func_150B0A60(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4, s16 *arg5) {
    f32 roll;
    f32 spread;

    *arg5 = (s16) (s32) ((*(f32 *)((u8 *)arg0 + 0x40) * 0.7111111f) - 128.0f);
    roll = func_150ADA68() * 248.0f;
    spread = func_150ADA68() + -0.5f;
    if (roll < 122.0f) {
        *(f32 *)((u8 *)arg4 + 0) = (*(f32 *)((u8 *)arg2 + 0) * -31.5f) + (*(f32 *)((u8 *)arg3 + 0) * spread * 122.0f);
        *(f32 *)((u8 *)arg4 + 4) = 0.0f;
        *(f32 *)((u8 *)arg4 + 8) = (*(f32 *)((u8 *)arg2 + 4) * -31.5f) + (*(f32 *)((u8 *)arg3 + 4) * spread * 122.0f);
    } else {
        f32 side;

        roll -= 122.0f;
        side = 61.0f;
        if (roll < 63.0f) {
            side = -side;
            *arg5 += 0x40;
        } else {
            *arg5 -= 0x40;
        }
        *(f32 *)((u8 *)arg4 + 0) = (*(f32 *)((u8 *)arg2 + 0) * 63.0f * spread) + (*(f32 *)((u8 *)arg3 + 0) * side);
        *(f32 *)((u8 *)arg4 + 4) = 0.0f;
        *(f32 *)((u8 *)arg4 + 8) = (*(f32 *)((u8 *)arg2 + 4) * 63.0f * spread) + (*(f32 *)((u8 *)arg3 + 4) * side);
    }
    *(f32 *)((u8 *)arg4 + 0) += *(f32 *)((u8 *)arg0 + 0x14);
    *(f32 *)((u8 *)arg4 + 4) += *(f32 *)((u8 *)arg1 + 0x118);
    *(f32 *)((u8 *)arg4 + 8) += *(f32 *)((u8 *)arg0 + 0x1C);
}
extern void func_150B0C58(struct127 *arg0, u8 arg1, s32 arg2);

void func_150B0C34(void *arg0) {
    func_150B0C58(arg0, 0xFF, 1);
}
void *func_10022EC0(void *, const void *, u32);
typedef struct GameDDF10B0C58Packet {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} GameDDF10B0C58Packet;

void func_150B0C58(struct127 *arg0, u8 arg1, s32 arg2) {
    GameDDF10B0C58Packet packet;
    TimedEffect *temp_v0;

    packet.owner = arg0;
    packet.type = arg0->unique_id;
    packet.value = 0.0f;
    temp_v0 = func_15149130(0x12C, -1, 0x58, -1, 0, 0x43, 0xC, arg1, arg2);
    if (temp_v0 != 0) {
        func_10022EC0(temp_v0 + 1, &packet, 0xC);
    }
}
void func_150B0CE0(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
void func_150B0A60(void *, void *, void *, void *, void *, s16 *);
void func_1514373C(f32, f32, f32 *, f32 *);
void func_15143794(s16, s16, f32, void *);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, s32, u8, u8, u8, s32);

void func_150B0D20(u8 *arg0) {
    f32 randomSize;
    struct127 *owner;
    f32 randomAlpha;
    GameDDF10B0C58Packet *state;
    struct127 *player;
    s32 big;
    f32 forward[2], side[2];
    const Vec3f *motion;
    f32 position[3], velocity[3];
    s16 angle;
    u8 idx;
    u32 choice;
    u32 other;

    owner = ((GameDDF10B0C58Packet *)((TimedEffect *)arg0 + 1))->owner;
    state = (GameDDF10B0C58Packet *)((TimedEffect *)arg0 + 1);
    if (owner->interaction_state == 0 || owner->unique_id != state->type) {
        ((TimedEffect *)arg0)->timer = -1;
        return;
    }
    idx = owner->unk124;
    player = &D_800CC2D0[idx];
    big = 0;
    if (player->extension->unk_4F == 2) {
        f32 size;
        f32 min;

        size = owner->xz_velocity;
        min = player->unk44 * 1.35f;
        if (size < min) {
            size = min;
        }
        if (size > 26.0f) {
            big = 1;
        }
    }
    if (big != 0) {
        state->value += (D_8009F860[big] + func_150ADA68() * D_8009F868[big]) * D_800BE9A4;
        if (state->value > 1.0f) {
            if (func_1515C0F8((struct Game1890A0State *)owner, (u8 **)&motion) == 0) {
                motion = &D_800A5480;
            }
            func_1514373C(owner->yaw * 0.017453292f, 1.0f,
                          &forward[0], &forward[1]);
            side[0] = forward[1];
            side[1] = -forward[0];
            do {
                func_150B0A60(owner, player, forward, side, position, &angle);
                choice = func_150ADA20();
                func_15143794(angle, (s16)(choice % 26U - 41),
                              func_150ADA68() * 3.77f + 4.06f, velocity);
                velocity[0] -= motion->x * 0.9250001f;
                velocity[2] -= motion->z * 0.9250001f;
                randomSize = func_150ADA68();
                other = func_150ADA20();
                choice = func_150ADA20();
                randomAlpha = func_150ADA68();
                func_151D9014(position, velocity, 5,
                              randomSize * 0.178f + -0.44200003f,
                              other % 21U + 20, choice % 101U + 155,
                              randomAlpha * 50.0f + 80.0f,
                              func_150ADA68() < 0.044000003f,
                              1.4f, 1.4f, 1, 0, 1, 0, arg0[0xC], arg0[1]);
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        }
    }
}
