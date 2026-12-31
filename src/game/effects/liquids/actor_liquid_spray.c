#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/actor_liquid_spray.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_model_owner_mode_cores.md
 */

u8 liquid_get_level_kind(void);
void *memcpy(void *, const void *, u32);

typedef struct {
    void *field_0;
    u8 field_4;
    u8 pad_5[3];
    s32 field_8;
    f32 field_C;
    f32 field_10;
    f32 field_14;
    u8 field_18;
} Game1D8DE0Packet;

void actor_liquid_spray_create(Actor *arg0) {
    TimedEffect *temp_v0;
    Game1D8DE0Packet packet;

    packet.field_0 = arg0;
    packet.field_4 = arg0->unique_id;
    packet.field_8 = arg0->animationId.uh;
    packet.field_C = 0.0f;
    packet.field_10 = 0.4f;
    packet.field_14 = 3.0f;
    packet.field_18 = liquid_get_level_kind();
    temp_v0 = timer_callback_object_create_without_draw_callback(0x3C, -1, 0xE, 1, 9, 0x1C, 0xFF, 0);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, (void *)&packet.field_0, 0x1C);
    }
}
void collision_get_actor_ground(void *, void *);
f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32, f32, u8, void *, u8, u8, u8, s32);

void actor_liquid_spray_update(TimedEffect *arg0) {
    Game1D8DE0Packet *state;
    u8 invalid;
    u32 surface[9];
    f32 position[3];
    f32 velocity[3];

    invalid = 0;
    state = (Game1D8DE0Packet *)(arg0 + 1);
    if (*(s32 *)state->field_0 == 0) {
        invalid = 1;
    } else if (((Actor *)state->field_0)->unique_id != state->field_4) {
        invalid = 1;
    } else if (((Actor *)state->field_0)->animationId.uh != state->field_8) {
        invalid = 1;
    }
    if (!invalid) {
        state->field_C += (state->field_10 + random_fraction() * state->field_14) * gFrameTimeStep;
        if (state->field_C > 1.0f) {
            collision_get_actor_ground(surface, state->field_0);
            do {
                {
                    f32 sinePitch;
                    f32 cosinePitch;
                    f32 sineYaw;
                    f32 cosineYaw;
                    f32 speed;
                    s16 yaw;
                    s16 pitch;

                    yaw = random_u32() & 0xFF;
                    pitch = (random_u32() % 46U) - 0x3F;
                    sinePitch = effect_cos_byte(pitch);
                    cosinePitch = effect_cos_byte(pitch - 0x40);
                    sineYaw = effect_cos_byte(yaw);
                    cosineYaw = effect_cos_byte(yaw - 0x40);
                    speed = (random_fraction() * 713.0f + 500.0f) * 0.01f;
                    position[0] = ((Actor *)state->field_0)->x_position + 30.0f * sinePitch * cosineYaw;
                    position[1] = ((Actor *)state->field_0)->y_position - 75.0f * cosinePitch;
                    position[2] = ((Actor *)state->field_0)->z_position + 30.0f * sinePitch * sineYaw;
                    velocity[0] = speed * sinePitch * cosineYaw;
                    velocity[1] = -speed * cosinePitch;
                    velocity[2] = speed * sinePitch * sineYaw;
                }
                liquid_drop_create(position, velocity, state->field_18,
                    random_fraction() * 0.5f + -1.0f, random_u32() % 26U + 0x20,
                    random_u32() % 101U + 0x64, random_fraction() * 34.0f + 52.0f,
                    1, 1.0f, 1.0f, 1, surface, 1, 0, arg0->eventKey, arg0->link.group);
                state->field_C -= 1.0f;
            } while (state->field_C > 1.0f);
        }
    }
    if (invalid) {
        arg0->timer = -1;
    }
}

void actor_liquid_spray_event(TimedEffect *effect, EffectEvent *payload, u8 eventId) {
    EffectOwner *owner;

    owner = (EffectOwner *)(effect + 1);
    if (eventId == 0) {
        if ((payload->subject.address == (s32)owner->actor) || (payload->unk_04.key == owner->actorKey)) {
            effect_destroy(effect);
        }
    } else if (eventId == 0x2D) {
        if ((s32)owner->actor == payload->subject.address) {
            owner->actor = (struct Actor *)payload->unk_04.address;
            owner->actorKey = payload->unk_09;
        } else if ((s32)owner->actor == payload->unk_04.address) {
            owner->actor = (struct Actor *)payload->subject.address;
            owner->actorKey = payload->unk_08;
        }
    }
}
