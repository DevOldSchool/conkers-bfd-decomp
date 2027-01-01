#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/transport_spray.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_audio_owner_emitters.md
 */

/* Emission rate and its random part in transport_spray_update, by whether the character is large.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const f32 gTransportSprayRates[2] = { 1.0f, 1.2590001f };
const f32 gTransportSpraySpreads[2] = { 0.0f, 1.079f };

f32 random_fraction();                                /* extern */

void transport_spray_sample_edge(Actor *owner, Actor *player, f32 *forward, f32 *sideVector, f32 *position,
                                 s16 *angle) {
    f32 edgeDistance;
    f32 spread;

    *angle = (s16) (s32) ((owner->yaw * 0.7111111f) - 128.0f);
    edgeDistance = random_fraction() * 248.0f;
    spread = random_fraction() + -0.5f;
    if (edgeDistance < 122.0f) {
        position[0] = (forward[0] * -31.5f) + (sideVector[0] * spread * 122.0f);
        position[1] = 0.0f;
        position[2] = (forward[1] * -31.5f) + (sideVector[1] * spread * 122.0f);
    } else {
        f32 sideOffset;

        edgeDistance -= 122.0f;
        sideOffset = 61.0f;
        if (edgeDistance < 63.0f) {
            sideOffset = -sideOffset;
            *angle += 0x40;
        } else {
            *angle -= 0x40;
        }
        position[0] = (forward[0] * 63.0f * spread) + (sideVector[0] * sideOffset);
        position[1] = 0.0f;
        position[2] = (forward[1] * 63.0f * spread) + (sideVector[1] * sideOffset);
    }
    position[0] += owner->x_position;
    position[1] += player->waterY;
    position[2] += owner->z_position;
}
extern void transport_spray_create(Actor *arg0, u8 arg1, s32 arg2);

void actor_start_effect_transport_spray(void *owner) {
    transport_spray_create(owner, 0xFF, 1);
}
void *memcpy(void *, const void *, u32);
typedef struct TransportSprayState {
    void *owner;
    u8 ownerId;
    u8 unk_5[3];
    f32 accum;
} TransportSprayState;

void transport_spray_create(Actor *owner, u8 eventKey, s32 group) {
    TransportSprayState packet;
    TimedEffect *effect;

    packet.owner = owner;
    packet.ownerId = owner->unique_id;
    packet.accum = 0.0f;
    effect = timer_callback_object_create(0x12C, -1, 0x58, -1, 0, 0x43, 0xC, eventKey, group);
    if (effect != 0) {
        memcpy(effect + 1, &packet, 0xC);
    }
}
void transport_spray_event(s32 effect, s32 payload, u8 eventId) {
    effect_follow_owner_event(payload, eventId, effect + 0x28, effect + 0x2C, effect);
}
void transport_spray_sample_edge(Actor *, Actor *, f32 *, f32 *, f32 *, s16 *);
void math_polar_to_xz(f32, f32, f32 *, f32 *);
void math_spherical_to_vector(s16, s16, f32, void *);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, s32, u8, u8, u8, s32);

void transport_spray_update(u8 *effect) {
    f32 randomSize;
    Actor *owner;
    f32 randomAlpha;
    TransportSprayState *state;
    Actor *player;
    s32 big;
    f32 forward[2], side[2];
    const Vec3f *motion;
    f32 position[3], velocity[3];
    s16 angle;
    u8 idx;
    u32 choice;
    u32 other;

    owner = ((TransportSprayState *)((TimedEffect *)effect + 1))->owner;
    state = (TransportSprayState *)((TimedEffect *)effect + 1);
    if (owner->interaction_state == 0 || owner->unique_id != state->ownerId) {
        ((TimedEffect *)effect)->timer = -1;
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
        state->accum += (gTransportSprayRates[big] + random_fraction() * gTransportSpraySpreads[big]) * gFrameTimeStep;
        if (state->accum > 1.0f) {
            if (actor_get_reverse_velocity((struct ActorVelocityOwner *)owner, (u8 **)&motion) == 0) {
                motion = &gVectorZero;
            }
            math_polar_to_xz(owner->yaw * 0.017453292f, 1.0f,
                          &forward[0], &forward[1]);
            side[0] = forward[1];
            side[1] = -forward[0];
            do {
                transport_spray_sample_edge(owner, player, forward, side, position, &angle);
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
                              1.4f, 1.4f, 1, 0, 1, 0, effect[0xC], effect[1]);
                state->accum -= 1.0f;
            } while (state->accum > 1.0f);
        }
    }
}
