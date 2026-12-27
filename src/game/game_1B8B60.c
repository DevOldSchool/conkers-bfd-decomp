#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1B8B60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct {
    f32 x, y, z;
    s16 integer_x, integer_y, integer_z;
    u8 fraction_x, fraction_z, fraction_y, pad15;
    s16 field16, field18, delta_high, delta_low;
    s16 field1E, field20, field22, field24, field26;
    u8 color0[3], color1[3];
    u8 brightness, alpha;
    s8 callback;
    u8 callback_flags;
} RingSpawn;

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void color_palette_random(u8, u8 *, u8 *, u8 *);
void func_1518CA80();
f32 random_fraction(void);

void func_1518B6B0(f32 arg0, f32 arg1, f32 arg2, u8 arg3, s32 group) {
    ModelEffectParams particle;
    s32 count;
    RingSpawn ring;
    f32 scale;
    f32 speed;
    f32 sinYaw;
    f32 cosYaw;
    f32 sinPitch;
    f32 cosPitch;
    f32 spread;
    u8 yaw;
    u8 pitch;

    particle.modelIndex = 4;
    particle.scale.x = 1.0f;
    particle.scale.y = 1.0f;
    particle.scale.z = 1.0f;
    particle.flags = 0x29E8;
    particle.callbackSet = 0;
    particle.visibility = 0;
    particle.alpha = 0xFF;
    particle.updateCallback = 1;
    particle.updateCallback2 = 0;
    particle.groundCallback = 0;
    particle.unk_64 = 0;
    particle.wallCallback = 0;
    particle.expiredCallback = 0;
    particle.unk_67 = 0;
    particle.matrixCallback = 0;
    particle.unk_6A = 2;
    particle.actor = 0;
    particle.actorKey = 0;
    particle.fadeTime = 0x4000;
    particle.fadeRate = 0;
    particle.unk_04 = 0.4f;
    particle.rotationSpeed.z = 0.0f;
    particle.gravity = -1.3f;
    count = (random_u32() & 7) + 3;
    if (count > 0) {
        do {
            scale = (random_fraction() * 0.7f) + 0.3f;
            yaw = random_u32() & 0xFF;
            pitch = -0x10 - (random_u32() & 0x1F);
            speed = (random_fraction() * 10.0f) + 5.0f;
            sinYaw = effect_cos_byte(yaw - 0x40);
            cosYaw = effect_cos_byte(yaw);
            sinPitch = effect_cos_byte(pitch - 0x40);
            cosPitch = effect_cos_byte(pitch);
            spread = random_fraction() * 20.0f;
            particle.position.x = (spread * sinYaw) + arg0;
            particle.position.y = arg1;
            particle.position.z = (spread * cosYaw) + arg2;
            particle.velocity.x = speed * cosPitch * sinYaw;
            particle.velocity.y = -speed * sinPitch;
            particle.velocity.z = speed * cosPitch * cosYaw;
            particle.timer = (random_u32() & 0x1F) + 0x14;
            particle.unk_00 = scale;
            particle.unk_08 = scale;
            particle.unk_0C = scale;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.rotationSpeed.x = 25.0f - (random_fraction() * 50.0f);
            particle.rotationSpeed.y = 25.0f - (random_fraction() * 50.0f);
            model_effect_create(&particle, 3, 0xFF, 0, arg3, group);
            count -= 1;
        } while (count != 0);
    }
    ring.field16 = 0x1F4;
    ring.field18 = 0x1F4;
    ring.x = arg0;
    ring.y = arg1;
    ring.z = arg2;
    ring.delta_high = (random_u32() & 0xF) + 0x32;
    ring.delta_low = (random_u32() & 0xF) + 0x32;
    ring.field1E = 0;
    ring.field20 = 0;
    ring.field22 = (random_u32() % 201U) + 0x12C;
    ring.field24 = 0;
    ring.field26 = 0x258;
    color_palette_random(1U, &ring.color0[0], &ring.color0[1], &ring.color0[2]);
    color_palette_random(1U, &ring.color1[0], &ring.color1[1], &ring.color1[2]);
    ring.brightness = 0xFF;
    ring.alpha = 0xFF;
    ring.callback = 0xA;
    ring.callback_flags = 0;
    func_1518CA80(&ring, 1);
}
