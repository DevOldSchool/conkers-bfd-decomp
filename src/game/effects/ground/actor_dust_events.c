#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/actor_dust_events.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

typedef struct SideDustPayload {
    EffectOwner owner;
    f32 pending;            // particles to make
} SideDustPayload;

void actor_side_dust_update(TimedEffect *effect) {
    SideDustPayload *data;
    SpriteEffectParams packet;
    Actor *owner;
    f32 factor;
    SpriteEffect *spawned;
    f32 offset[3];
    u32 random;
    s16 angle;
    s16 base;

    data = (SideDustPayload *)(effect + 1);
    data->pending += (792.0f + random_fraction() * 1202.0f) * 0.001f * gFrameTimeStep;
    if (data->pending > 1.0f) {
        owner = *(Actor **)data;
        if (owner->jointMatrices == 0) {
            while (data->pending > 1.0f) {
            }
        } else {
            base = (owner->facingAngle >> 8) + 0x40;
            packet.texture = 0x29;
            packet.modes = 0xE03;
            packet.geometrySet = 0x200005;
            packet.red2 = 0xB0;
            packet.green2 = 0xA0;
            packet.blue2 = 0x2A;
            packet.red = 0x40;
            packet.green = 0xB;
            packet.blue = 0x6A;
            packet.geometryClear = 0;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.colorAlpha = 0xFF;
            packet.intensity = 0xFF;
            packet.primMode = 3;
            packet.envMode = 3;
            packet.flags = 0xE05;
            packet.gravity = 0.0f;
            packet.updateCallback = 0xA;
            packet.expiredCallback = -1;
            packet.fadeTime = 0x19;
            packet.fadeRate = 0xA;
            packet.resizeTime = 0x23;
            packet.resizeRate = 1.02f;
            factor = 0.9709f;
            do {
                angle = (random_u32() % 51U) - 0x82;
                offset[0] = random_fraction() * 20.0f + 30.0f;
                offset[1] = random_fraction() * 60.0f + -20.0f;
                offset[2] = 0.0f;
                if (random_u32() & 1) {
                    offset[0] = -offset[0];
                    angle = angle + base;
                } else {
                    angle = base - angle;
                }
                packet.timer = (random_u32() % 11U) + 0x1E;
                packet.alpha = (random_u32() % 101U) + 0x64;
                packet.halfWidth = packet.halfHeight = random_fraction() * 150.0f + 100.0f;
                matrix_transform_offset(offset, &packet.position.x, (s32)&data->owner.actor->jointMatrices[1]);
                random = random_u32();
                math_spherical_to_vector(angle, (s16)((random % 28U) - 0x19),
                              random_fraction() * 3998.0f * 0.001f, &packet.velocity.x);
                packet.flags &= ~0xC0;
                if (random_u32() & 1) {
                    packet.flags |= 0x40;
                }
                if (random_u32() & 1) {
                    packet.flags |= 0x80;
                }
                spawned = sprite_effect_create(&packet, 1, 4, effect->eventKey, effect->link.group);
                if (spawned != NULL) {
                    memcpy(spawned + 1, &factor, 4);
                }
                data->pending -= 1.0f;
            } while (data->pending > 1.0f);
        }
    }
}

void actor_feet_dust_event(TimedEffect *effect, EffectEvent *payload, u8 eventId) {
    s32 eventId32;
    EffectOwner *owner;

    eventId32 = eventId;
    owner = (EffectOwner *)(effect + 1);
    if (eventId32 == 0x2D) {
        if ((s32)owner->actor == payload->subject.address) {
            owner->actor = (struct Actor *)payload->unk_04.address;
            owner->actorKey = payload->unk_09;
        } else if ((s32)owner->actor == payload->unk_04.address) {
            EffectOwner *dst = owner;

            dst->actor = (struct Actor *)payload->subject.address;
            dst->actorKey = payload->unk_08;
        }
    } else if (eventId32 == 0) {
        s32 subjectAddress = payload->subject.address;

        if ((subjectAddress == (s32)owner->actor) ||
            (payload->unk_04.key == owner->actorKey)) {
            effect_destroy(effect);
        }
    }
}
void actor_side_dust_event(TimedEffect *effect, EffectEvent *payload, u8 eventId) {
    s32 eventId32;
    EffectOwner *owner;

    eventId32 = eventId;
    owner = (EffectOwner *)(effect + 1);
    if (eventId32 == 0x2D) {
        if ((s32)owner->actor == payload->subject.address) {
            owner->actor = (struct Actor *)payload->unk_04.address;
            owner->actorKey = payload->unk_09;
        } else if ((s32)owner->actor == payload->unk_04.address) {
            EffectOwner *dst = owner;

            dst->actor = (struct Actor *)payload->subject.address;
            dst->actorKey = payload->unk_08;
        }
    } else if (eventId32 == 0) {
        s32 subjectAddress = payload->subject.address;

        if ((subjectAddress == (s32)owner->actor) ||
            (payload->unk_04.key == owner->actorKey)) {
            effect_destroy(effect);
        }
    }
}
