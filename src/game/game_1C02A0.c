#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1C02A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

typedef struct Game1C02A0Payload {
    EffectOwner owner;
    f32 pending;            // particles to make
} Game1C02A0Payload;

void actor_side_dust_update(TimedEffect *arg0) {
    Game1C02A0Payload *data;
    SpriteEffectParams packet;
    Actor *owner;
    f32 factor;
    SpriteEffect *spawned;
    f32 offset[3];
    u32 random;
    s16 angle;
    s16 base;

    data = (Game1C02A0Payload *)(arg0 + 1);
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
                spawned = sprite_effect_create(&packet, 1, 4, arg0->eventKey, arg0->link.group);
                if (spawned != NULL) {
                    memcpy(spawned + 1, &factor, 4);
                }
                data->pending -= 1.0f;
            } while (data->pending > 1.0f);
        }
    }
}

void actor_feet_dust_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct Actor *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct Actor *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
        }
    }
}
void actor_side_dust_event(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct Actor *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct Actor *)arg1->subject.address;
            dst->actorKey = arg1->unk_08;
        }
    } else if (temp_t6 == 0) {
        s32 temp_v1 = arg1->subject.address;

        if ((temp_v1 == (s32)temp_v0->actor) ||
            (arg1->unk_04.key == temp_v0->actorKey)) {
            effect_destroy(arg0);
        }
    }
}
