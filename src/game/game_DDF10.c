#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_DDF10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

/* Emission rate and its random part in transport_spray_update, by whether the character is large.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 D_8009F860[2] = { 1.0f, 1.2590001f };
const f32 D_8009F868[2] = { 0.0f, 1.079f };

f32 random_fraction();                                /* extern */

void func_150B0A60(Actor *arg0, Actor *arg1, f32 *arg2, f32 *arg3, f32 *arg4, s16 *arg5) {
    f32 roll;
    f32 spread;

    *arg5 = (s16) (s32) ((arg0->yaw * 0.7111111f) - 128.0f);
    roll = random_fraction() * 248.0f;
    spread = random_fraction() + -0.5f;
    if (roll < 122.0f) {
        arg4[0] = (arg2[0] * -31.5f) + (arg3[0] * spread * 122.0f);
        arg4[1] = 0.0f;
        arg4[2] = (arg2[1] * -31.5f) + (arg3[1] * spread * 122.0f);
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
        arg4[0] = (arg2[0] * 63.0f * spread) + (arg3[0] * side);
        arg4[1] = 0.0f;
        arg4[2] = (arg2[1] * 63.0f * spread) + (arg3[1] * side);
    }
    arg4[0] += arg0->x_position;
    arg4[1] += arg1->waterY;
    arg4[2] += arg0->z_position;
}
extern void transport_spray_create(Actor *arg0, u8 arg1, s32 arg2);

void actor_start_effect_transport_spray(void *owner) {
    transport_spray_create(owner, 0xFF, 1);
}
void *memcpy(void *, const void *, u32);
typedef struct GameDDF10B0C58Packet {
    void *owner;
    u8 type;
    u8 pad5[3];
    f32 value;
} GameDDF10B0C58Packet;

void transport_spray_create(Actor *owner, u8 arg1, s32 group) {
    GameDDF10B0C58Packet packet;
    TimedEffect *temp_v0;

    packet.owner = owner;
    packet.type = owner->unique_id;
    packet.value = 0.0f;
    temp_v0 = timer_callback_object_create(0x12C, -1, 0x58, -1, 0, 0x43, 0xC, arg1, group);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &packet, 0xC);
    }
}
void transport_spray_event(s32 arg0, s32 arg1, u8 arg2) {
    effect_follow_owner_event(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
void func_150B0A60(Actor *, Actor *, f32 *, f32 *, f32 *, s16 *);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
void math_spherical_to_vector(s16, s16, f32, void *);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, s32, u8, u8, u8, s32);

void transport_spray_update(u8 *arg0) {
    f32 randomSize;
    Actor *owner;
    f32 randomAlpha;
    GameDDF10B0C58Packet *state;
    Actor *player;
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
    idx = owner->owner;
    player = &gActors[idx];
    big = 0;
    if (player->extension->transportSurface == 2) {
        f32 size;
        f32 min;

        size = owner->xz_velocity;
        min = player->stickSpeed * 1.35f;
        if (size < min) {
            size = min;
        }
        if (size > 26.0f) {
            big = 1;
        }
    }
    if (big != 0) {
        state->value += (D_8009F860[big] + random_fraction() * D_8009F868[big]) * gFrameTimeStep;
        if (state->value > 1.0f) {
            if (actor_get_reverse_velocity((struct ActorVelocityOwner *)owner, (u8 **)&motion) == 0) {
                motion = &gVectorZero;
            }
            math_polar_to_xz(owner->yaw * 0.017453292f, 1.0f,
                          &forward[0], &forward[1]);
            side[0] = forward[1];
            side[1] = -forward[0];
            do {
                func_150B0A60(owner, player, forward, side, position, &angle);
                choice = random_u32();
                math_spherical_to_vector(angle, (s16)(choice % 26U - 41),
                              random_fraction() * 3.77f + 4.06f, velocity);
                velocity[0] -= motion->x * 0.9250001f;
                velocity[2] -= motion->z * 0.9250001f;
                randomSize = random_fraction();
                other = random_u32();
                choice = random_u32();
                randomAlpha = random_fraction();
                liquid_drop_create(position, velocity, 5,
                              randomSize * 0.178f + -0.44200003f,
                              other % 21U + 20, choice % 101U + 155,
                              randomAlpha * 50.0f + 80.0f,
                              random_fraction() < 0.044000003f,
                              1.4f, 1.4f, 1, 0, 1, 0, arg0[0xC], arg0[1]);
                state->value -= 1.0f;
            } while (state->value > 1.0f);
        }
    }
}
