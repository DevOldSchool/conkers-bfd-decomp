#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/fragment_burst.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_directly_called_families.md
 */

typedef struct {
    f32 x, y, z;
    s16 integerX, integerY, integerZ;
    u8 fractionX, fractionZ, fractionY, unk_15;
    s16 scaleX, scaleY, scaleStepX, scaleStepY;
    s16 vx, vz, vy, gravity, lifetime;
    u8 color[3], envColor[3];
    u8 brightness, alpha;
    s8 fade;
    u8 endFlags;
} BurstPuffParams;

void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void color_palette_random(u8, u8 *, u8 *, u8 *);
void moving_effect_create_puff();
f32 random_fraction(void);

void fragment_burst_create(f32 x, f32 y, f32 z, u8 eventKey, s32 group) {
    ModelEffectParams particle;
    s32 count;
    BurstPuffParams puff;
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
    particle.secondListCallback = 0;
    particle.wallCallback = 0;
    particle.expiredCallback = 0;
    particle.impactCallback = 0;
    particle.matrixCallback = 0;
    particle.lightMode = 2;
    particle.actor = 0;
    particle.actorKey = 0;
    particle.fadeTime = 0x4000;
    particle.fadeRate = 0;
    particle.bounce = 0.4f;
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
            particle.position.x = (spread * sinYaw) + x;
            particle.position.y = y;
            particle.position.z = (spread * cosYaw) + z;
            particle.velocity.x = speed * cosPitch * sinYaw;
            particle.velocity.y = -speed * sinPitch;
            particle.velocity.z = speed * cosPitch * cosYaw;
            particle.timer = (random_u32() & 0x1F) + 0x14;
            particle.groundOffset = scale;
            particle.xzScale = scale;
            particle.yScale = scale;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.rotationSpeed.x = 25.0f - (random_fraction() * 50.0f);
            particle.rotationSpeed.y = 25.0f - (random_fraction() * 50.0f);
            model_effect_create(&particle, 3, 0xFF, 0, eventKey, group);
            count -= 1;
        } while (count != 0);
    }
    puff.scaleX = 0x1F4;
    puff.scaleY = 0x1F4;
    puff.x = x;
    puff.y = y;
    puff.z = z;
    puff.scaleStepX = (random_u32() & 0xF) + 0x32;
    puff.scaleStepY = (random_u32() & 0xF) + 0x32;
    puff.vx = 0;
    puff.vz = 0;
    puff.vy = (random_u32() % 201U) + 0x12C;
    puff.gravity = 0;
    puff.lifetime = 0x258;
    color_palette_random(1U, &puff.color[0], &puff.color[1], &puff.color[2]);
    color_palette_random(1U, &puff.envColor[0], &puff.envColor[1], &puff.envColor[2]);
    puff.brightness = 0xFF;
    puff.alpha = 0xFF;
    puff.fade = 0xA;
    puff.endFlags = 0;
    moving_effect_create_puff(&puff, 1);
}
