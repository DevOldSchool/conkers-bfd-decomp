#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1C02A0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_subranges.md
 */

typedef struct Game1C02A0Particle {
    s32 geometrySet, geometryClear;
    s16 modes, duration;
    s32 frame, frameSpeed;
    u8 color0[4], color1[4];
    u8 intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    f32 position[3];
    u8 pad3C[0xC];
    f32 velocity[3];
    f32 gravity;
    s32 flags;
    u8 pad5C[4];
    u8 field60, field61, updateCallback;
    s8 expiredCallback;
    u8 pad64[0xC];
} Game1C02A0Particle;

void *memcpy(void *, const void *, u32);
void *func_15130374(void *, u8, s32, u8, s32);
void func_15143134(const f32 *, f32 *, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 func_150ADA68(void);

typedef struct Game1C02A0Payload {
    EffectOwner owner;
    f32 pending;            // particles to make
} Game1C02A0Payload;

void func_15192DF0(TimedEffect *arg0) {
    Game1C02A0Payload *data;
    Game1C02A0Particle packet;
    struct127 *owner;
    f32 factor;
    SpriteEffect *spawned;
    f32 offset[3];
    u32 random;
    s16 angle;
    s16 base;

    data = (Game1C02A0Payload *)(arg0 + 1);
    data->pending += (792.0f + func_150ADA68() * 1202.0f) * 0.001f * gFrameTimeStep;
    if (data->pending > 1.0f) {
        owner = *(struct127 **)data;
        if (owner->jointMatrices == 0) {
            while (data->pending > 1.0f) {
            }
        } else {
            base = (owner->facingAngle >> 8) + 0x40;
            packet.texture = 0x29;
            packet.modes = 0xE03;
            packet.geometrySet = 0x200005;
            packet.color1[0] = 0xB0;
            packet.color1[1] = 0xA0;
            packet.color1[2] = 0x2A;
            packet.color0[0] = 0x40;
            packet.color0[1] = 0xB;
            packet.color0[2] = 0x6A;
            packet.geometryClear = 0;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.color0[3] = 0xFF;
            packet.intensity = 0xFF;
            packet.field60 = 3;
            packet.field61 = 3;
            packet.flags = 0xE05;
            packet.gravity = 0.0f;
            packet.updateCallback = 0xA;
            packet.expiredCallback = -1;
            packet.fadeTime = 0x19;
            packet.fadeRate = 0xA;
            packet.field22 = 0x23;
            packet.field24 = 1.02f;
            factor = 0.9709f;
            do {
                angle = (func_150ADA20() % 51U) - 0x82;
                offset[0] = func_150ADA68() * 20.0f + 30.0f;
                offset[1] = func_150ADA68() * 60.0f + -20.0f;
                offset[2] = 0.0f;
                if (func_150ADA20() & 1) {
                    offset[0] = -offset[0];
                    angle = angle + base;
                } else {
                    angle = base - angle;
                }
                packet.duration = (func_150ADA20() % 11U) + 0x1E;
                packet.color1[3] = (func_150ADA20() % 101U) + 0x64;
                packet.halfWidth = packet.halfHeight = func_150ADA68() * 150.0f + 100.0f;
                func_15143134(offset, packet.position, (s32)&data->owner.actor->jointMatrices[1]);
                random = func_150ADA20();
                math_spherical_to_vector(angle, (s16)((random % 28U) - 0x19),
                              func_150ADA68() * 3998.0f * 0.001f, packet.velocity);
                packet.flags &= ~0xC0;
                if (func_150ADA20() & 1) {
                    packet.flags |= 0x40;
                }
                if (func_150ADA20() & 1) {
                    packet.flags |= 0x80;
                }
                spawned = func_15130374(&packet, 1, 4, arg0->unk_0C, arg0->link.group);
                if (spawned != NULL) {
                    memcpy(spawned + 1, &factor, 4);
                }
                data->pending -= 1.0f;
            } while (data->pending > 1.0f);
        }
    }
}

void func_15193234(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct struct127 *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct struct127 *)arg1->subject.address;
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
void func_151932E0(TimedEffect *arg0, EffectEvent *arg1, u8 arg2) {
    s32 temp_t6;
    EffectOwner *temp_v0;

    temp_t6 = arg2;
    temp_v0 = (EffectOwner *)(arg0 + 1);
    if (temp_t6 == 0x2D) {
        if ((s32)temp_v0->actor == arg1->subject.address) {
            temp_v0->actor = (struct struct127 *)arg1->unk_04.address;
            temp_v0->actorKey = arg1->unk_09;
        } else if ((s32)temp_v0->actor == arg1->unk_04.address) {
            EffectOwner *dst = temp_v0;

            dst->actor = (struct struct127 *)arg1->subject.address;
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
