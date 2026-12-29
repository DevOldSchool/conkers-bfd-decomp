#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E6A10.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

s32 func_150B9560(BeamEffect *arg0) {
    f32 *p = (f32 *)(arg0 + 1);
    f32 scale;

    if (arg0->timer < 0x50) {
        *p += 0.3f * gFrameTimeStep;
        arg0->position.y -= *p;
    }
    if (arg0->timer >= 0x73) {
        scale = 1.35f;
        arg0->width *= scale;
        arg0->height *= scale;
    } else if (arg0->timer < 0x41) {
        arg0->height += 1.2f;
    }
    return 1;
}
typedef struct GameE6A10Object {
    u8 pad0[0x1C];
    s16 field_1C;
    u8 pad1E[0xA];
    s8 field_28;
    u8 pad29[0x33];
    s8 field_5C;
} GameE6A10Object;

s32 func_150B95FC(GameE6A10Object *arg0) {
    s16 value = arg0->field_1C;

    if (value < 0x20) {
        arg0->field_5C = value * 8;
    }

    return 1;
}
s32 func_150B961C(GameE6A10Object *arg0) {
    s16 value = arg0->field_1C;

    if (value < 0x40) {
        arg0->field_28 = value * 4;
    }

    return 1;
}
typedef struct GameE6A10Splash {
    u8 pad00;
    u8 group;
    u8 pad02[0xA];
    u8 field0C;
    u8 pad0D[3];
    f32 radius;
    u8 pad14[0xC];
    Vec3f position;
    u8 pad2C[0xC];
    Vec3f origin;
    Vec3f velocity;
    u8 pad50[0x10];
    s32 flags;
    s16 field64;
    u8 pad66[0xB];
    u8 field71;
    u8 pad72;
    u8 field73;
    u8 pad74;
    u8 field75;
    u8 pad76[2];
    u8 field78;
    u8 pad79[0x97];
    f32 floorY;
    u8 field114[0x14];
    s32 field128;
    u8 pad12C[0x20];
    s32 maxLights;
    u8 pad150[0x18];
    s32 mask;
} GameE6A10Splash;
typedef struct GameE6A10Particle {
    u8 pad000[0x128];
    f32 field128[2];
} GameE6A10Particle;
typedef struct SplashTrailBurst {
    Vec3f position;
    f32 widthBase, widthRange, gravityBase, gravityRange, speedBase, speedRange;
    s16 countBase, countRange, yawBase, yawRange, pitchBase, pitchRange;
    s16 capacityBase, capacityRange, lifeBase, lifeRange;
    u8 texture, trailFlags, motionFlags, unk_3B;
    s32 callbacks[6];
    u8 intensity, alphaBase, alphaRange, unk_57;
    s32 maxLights, lightMask;
    s32 renderSettings[7];
    u8 primMode, envMode, unk_7E[2];
    s16 fadeOutStart, fadeOutRate;
    s32 groundMaterial;
} SplashTrailBurst;

s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *memcpy(void *, const void *, u32);
s32 collision_find_ground(f32 *, u16, f32, void *);
void *actor_find_by_id(u8);
f32 random_fraction(void);
void *beam_effect_create_on_ground_with_lights(BeamEffectParams *, s32, u8, u8, u8, u8, s16, f32, f32, s32, s32, s32, s32, u8, s32, u8, s32);
void trail_motion_emit(SplashTrailBurst *, u8, s32);

s32 func_150B963C(GameE6A10Splash *arg0) {
    f32 distance;
    f32 z;
    f32 y;
    f32 x;

    if (D_80088730 == NULL || D_80088730->interaction_state == 0 || D_80088730->unique_id != 1) {
        D_80088730 = actor_find_by_id(1);
    }
    if (D_80088730 != NULL) {
        x = D_80088730->x_position;
        y = D_80088730->y_position;
        z = D_80088730->z_position;
        distance = (arg0->origin.x - x) * (arg0->origin.x - x) + (arg0->origin.y - y) * (arg0->origin.y - y) +
                   (arg0->origin.z - z) * (arg0->origin.z - z);
        if (distance < arg0->radius * arg0->radius + 2500.0f) {
            if (D_80088730->xz_velocity > 15.0f && (random_u32() & 1)) {
                f32 sine;
                f32 cosine;

                sine = effect_cos_byte(D_80088730->moveAngle >> 8);
                cosine = effect_cos_byte((D_80088730->moveAngle >> 8) + 0x40);
                arg0->field71 = 1;
                arg0->flags |= 0x7D;
                arg0->field73 = 1;
                arg0->field75 = 1;
                arg0->field78 = 0;
                arg0->velocity.x = D_80088730->xz_velocity * sine * 1.3f;
                arg0->velocity.y = random_fraction() * 15.0f + 10.0f;
                arg0->velocity.z = D_80088730->xz_velocity * cosine * 1.3f;
                arg0->field64 = 0x12C;
                arg0->flags |= 0x80;
                arg0->position.x = 0.0f;
                arg0->position.y = 0.0f;
                arg0->position.z = 0.0f;
                return 1;
            } else {
                Vec3f probe;

                probe.x = arg0->origin.x;
                probe.y = arg0->origin.y + 100.0f;
                probe.z = arg0->origin.z;
                if (collision_find_ground(&probe.x, 0, arg0->origin.y - 2000.0f, &arg0->floorY) != 0) {
                    probe.y = arg0->floorY;
                    {
                    BeamEffectParams descriptor;
                    GameE6A10Particle *object;
                    f32 rate;

                    descriptor.fadeTime = 0x19;
                    descriptor.fadeRate = 0xA;
                    descriptor.texture = 4;
                    descriptor.callbackSet = 0;
                    descriptor.modes = 0x3B02;
                    descriptor.timer = (random_u32() % 31U) + 0x28;
                    descriptor.frame = 0;
                    descriptor.frameSpeed = 0;
                    descriptor.red = 0xFF;
                    descriptor.green = 0xFF;
                    descriptor.blue = 0xFF;
                    descriptor.colorAlpha = 0xFF;
                    descriptor.width = descriptor.height = (random_fraction() * 25.0f + 25.0f) * 0.001f;
                    descriptor.position = probe;
                    descriptor.flags = 0x0C5C0001;
                    descriptor.alpha = 0xFF;
                    descriptor.intensity = 0xFF;
                    descriptor.unk_46 = 0;
                    descriptor.unk_47 = 7;
                    descriptor.unk_28.x = 0.0f;
                    descriptor.unk_28.y = 0.0f;
                    descriptor.unk_28.z = 0.0f;
                    descriptor.unk_34.x = 0.0f;
                    descriptor.unk_34.y = 0.0f;
                    descriptor.unk_34.z = 0.0f;
                    rate = (random_fraction() * 80.0f + 50.0f) * 0.00001f;
                    descriptor.groundMaterial = arg0->field128;
                    object = beam_effect_create_on_ground_with_lights(&descriptor, (s32)gBeamDefaultColors, 0x18, 0, 0,
                                           (random_u32() & 1) * 2 + (random_u32() & 1), random_u32() & 0xFF,
                                           500.0f, 500.0f, 0, (s32)arg0->field114, arg0->maxLights,
                                           arg0->mask, 0, 8, arg0->field0C, arg0->group);
                    if (object != NULL) {
                        memcpy(object->field128, &rate, 8);
                    }
                    }
                }
            }
            {
                SplashTrailBurst burst;

                burst.position = arg0->origin;
                burst.widthBase = 3.0f;
                burst.widthRange = 3.1000001f;
                burst.countBase = 6;
                burst.countRange = 6;
                burst.yawRange = 0xFF;
                burst.pitchBase = -0x40;
                burst.pitchRange = 0x1E;
                burst.yawBase = 0;
                burst.capacityBase = 3;
                burst.capacityRange = 3;
                burst.lifeBase = 0x1E;
                burst.lifeRange = 0x14;
                burst.texture = 1;
                burst.trailFlags = 0x21;
                burst.motionFlags = 0x48;
                burst.callbacks[0] = 1;
                burst.callbacks[1] = 0;
                burst.callbacks[2] = 0;
                burst.callbacks[3] = 0;
                burst.callbacks[4] = 0;
                burst.callbacks[5] = 0;
                burst.intensity = 0;
                burst.alphaBase = 0x9A;
                burst.alphaRange = 0x65;
                burst.gravityBase = 0.70500004f;
                burst.gravityRange = 0.31f;
                burst.speedBase = 5.0f;
                burst.speedRange = 7.0f;
                burst.maxLights = arg0->maxLights;
                burst.lightMask = arg0->mask;
                burst.renderSettings[0] = 0;
                burst.renderSettings[1] = 0x220005;
                burst.renderSettings[2] = 0x1D0600;
                burst.renderSettings[3] = 1;
                burst.renderSettings[4] = 0x3B;
                burst.renderSettings[5] = 0x80;
                burst.renderSettings[6] = 0x20;
                burst.primMode = 0;
                burst.envMode = 7;
                burst.fadeOutStart = 0xA;
                burst.fadeOutRate = 0x19;
                burst.groundMaterial = arg0->field128;
                trail_motion_emit(&burst, arg0->field0C, arg0->group);
            }
            sound_play(D_80088740, 25000, 0, 0, 0, arg0->origin.x, arg0->origin.y, arg0->origin.z, 1000, 4000);
            return 0;
        }
    }
    if (gConkerActor == NULL || gConkerActor->interaction_state == 0 || gConkerActor->unique_id != 1) {
        gConkerActor = actor_find_by_id(1);
    }
    if (gConkerActor != NULL) {
        D_80088724.x = gConkerActor->x_position;
        D_80088724.y = gConkerActor->y_position + 50.0f;
        D_80088724.z = gConkerActor->z_position;
    }
    arg0->position.x += 0.2f * (D_80088724.x - arg0->position.x);
    arg0->position.y += 0.2f * (D_80088724.y - arg0->position.y);
    arg0->position.z += 0.2f * (D_80088724.z - arg0->position.z);
    return 1;
}
typedef struct {
    u8 pad0[0x18];
    s32 field_18;
    s32 field_1C;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    s32 field_2C;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    f32 field_40;
} GameE6A10TransformCommand;

void matrix_build_look_along(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);

s32 func_150B9D14(void *arg0, GameE6A10TransformCommand *arg1) {
    matrix_build_look_along(arg0, arg1->field_18, arg1->field_1C, arg1->field_2C,
        arg1->field_30, arg1->field_34, arg1->field_38, arg1->field_3C,
        arg1->field_40, arg1->field_20, arg1->field_24, arg1->field_28);
    return 1;
}

void func_150B9D8C(DripSpriteEffect *arg0) {
    s32 unused0;
    QuadEffectParams packet;
    s32 random2;

    if (arg0->packet.frame == -1) {
        s32 random1;
        s32 random0;

        packet.texture = 4;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.flags = 0x11;
        packet.timer = 0x64;
        packet.alpha = 0xFF;
        packet.intensity = arg0->packet.unk_80;
        packet.red = 0;
        packet.green = 0;
        packet.blue = 0;
        packet.colorAlpha = 0xFF;
        packet.unk_18 = 0x30001;
        random0 = random_u32();
        random1 = random_u32();
        random2 = random_u32();
        quad_effect_create_flat_with_lights(&packet, 0, 2, 0, (f32) arg0->packet.x,
            (f32) (arg0->packet.unk_96 + 2),
            (f32) arg0->packet.z, ((f32) arg0->packet.halfWidth), ((f32) arg0->packet.halfWidth),
            random0 & 0xFF, ((random2 & 1) * 2) + (random1 & 1),
            3, 0xFF, 0, arg0->unk_0C, arg0->link.group);
    }
}

/*
 * This unit's .data section, 0x80088740-0x80088744 plus end-of-object padding to 0x80088750 (maintainer
 * ruling 2026-12-12, one end fixed: the end follows from the references, the start is the 16-byte address
 * above the sound ids of game_E5E90): the sound that func_150B963C plays.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 D_80088740 = 0x69;
