#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/particles/falling_fragments.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct ImpactPuffParams {
    f32 x, y, z;
    s16 integerX, integerY, integerZ;
    u8 fractionX, fractionZ, fractionY, unk_15;
    s16 scaleX, scaleY, scaleStepX, scaleStepY;
    s16 vx, vz, vy, gravity, lifetime;
    u8 color[3], envColor[3];
    u8 brightness, alpha;
    s8 fade;
    u8 endFlags;
} ImpactPuffParams;

typedef struct FallingFragment {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[3];
    f32 scale;
    u8 unk_14[0x24];
    f32 x;
    f32 y;
    f32 z;
    u8 unk_44[0x22];
    u16 modelIndex;
    u8 unk_68[0x108];
    f32 groundY;
} FallingFragment;

f32 random_fraction(void);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void color_palette_random(u8, u8 *, u8 *, u8 *);
void moving_effect_create_puff();

s32 falling_fragment_split_at_ground(FallingFragment *fragment) {
    f32 *ground;
    ModelEffectParams particle;
    ImpactPuffParams puff;
    f32 size;
    u8 angle;
    u8 pitch;
    f32 speed;
    f32 cosAngle;
    f32 sinAngle;
    f32 cosPitch;
    f32 horizontal;
    f32 sinPitch;
    ModelEffect *spawned;
    s32 palette;

    ground = &fragment->groundY;
    if (fragment->y < fragment->groundY) {
        s16 count;

        particle.modelIndex = fragment->modelIndex;
        particle.timer = 0x32;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x9E8;
        particle.bounce = 0.4f;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.3f;
        particle.position.x = fragment->x;
        particle.position.y = *ground;
        particle.position.z = fragment->z;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.groundCallback = 0;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 0;
        particle.lightMode = 2;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        count = (random_u32() & 3) + 4;
        while (count > 0) {
            size = random_fraction() * (fragment->scale * 0.5f) + 0.05f;
            angle = random_u32() & 0xFF;
            pitch = -0x20 - (random_u32() & 0x1F);
            speed = random_fraction() * 10.0f + 5.0f;
            cosAngle = effect_cos_byte(angle - 0x40);
            sinAngle = effect_cos_byte(angle);
            cosPitch = effect_cos_byte(pitch - 0x40);
            sinPitch = effect_cos_byte(pitch);
            horizontal = speed * sinPitch;
            particle.groundOffset = size;
            particle.xzScale = size;
            particle.yScale = size;
            particle.velocity.x = horizontal * cosAngle;
            particle.velocity.y = -speed * cosPitch;
            particle.velocity.z = horizontal * sinAngle;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
            particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
            if (0.25f < size) {
                particle.updateCallback2 = 2;
            } else {
                particle.updateCallback2 = 4;
            }
            spawned = model_effect_create(&particle, 3, 0xFF, 4, fragment->eventKey, fragment->group);
            if (spawned != NULL) {
                *(f32 *)(spawned + 1) = *ground;
            }
            count--;
        }
        switch (fragment->modelIndex) {
        case 4:
            palette = 1;
            break;
        case 5:
            palette = 0;
            break;
        default:
            palette = 0;
            break;
        }
        puff.x = fragment->x;
        puff.y = *ground;
        puff.z = fragment->z;
        puff.scaleY = puff.scaleX = fragment->scale * 200.0f;
        puff.scaleStepY = puff.scaleStepX = (random_fraction() * 10.0f + 20.0f) * fragment->scale;
        puff.vx = 0;
        puff.vz = 0;
        puff.vy = (random_u32() % 201) + 300;
        puff.gravity = 0;
        puff.lifetime = 600;
        color_palette_random(palette, &puff.color[0], &puff.color[1], &puff.color[2]);
        color_palette_random(palette, &puff.envColor[0], &puff.envColor[1], &puff.envColor[2]);
        puff.brightness = 0xFF;
        puff.alpha = (255.0f < (s32)(fragment->scale * 511.0f)) ? 0xFF : (s32)(fragment->scale * 511.0f);
        puff.fade = 0xA;
        puff.endFlags = 0;
        moving_effect_create_puff(&puff, 1);
        return 0;
    }
    return 1;
}
s32 fragment_test_ground_height(ModelEffect *fragment) {
    if (fragment->position.y < *(f32 *)(fragment + 1)) {
        return 0;
    }
    return 1;
}
s32 fragment_fade_by_height_and_time(ModelEffect *fragment) {
    f32 height;
    s32 timerAlpha;
    s32 alpha;
    s32 heightAlpha;

    height = fragment->position.y - *(f32 *)(fragment + 1);
    if (height < 0.0f) {
        return 0;
    }
    timerAlpha = fragment->timer;
    timerAlpha *= 4;
    if (timerAlpha >= 0x100) {
        timerAlpha = 0xFF;
    }
    heightAlpha = (s32) height >> 1;
    if (heightAlpha >= 0x100) {
        heightAlpha = 0xFF;
    }
    alpha = heightAlpha < timerAlpha ? heightAlpha : timerAlpha;
    if (alpha < 0) {
        return 0;
    }
    fragment->alpha = (s8) alpha;
    return 1;
}
extern void falling_fragments_create(f32 *arg0, f32 arg1, f32 arg2, s32 arg3, u16 arg4, s32 arg5, u8 arg6);

void falling_fragments_create_model_4(void *center, f32 spreadRadius, f32 size, s32 count, u8 eventKey) {
    falling_fragments_create(center, spreadRadius, size, count, 4, 0xFF, eventKey);
}
typedef struct FragmentGround {
    f32 height;
    u8 unk_4[0x14];
    s32 object;
    u8 flags;
    u8 active;
    u8 unk_1E[0x2];
    s32 unk_20;
} FragmentGround;

f32 random_fraction(void);
s32 collision_find_ground(f32 *, u16, f32, void *);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void falling_fragments_create(f32 *center, f32 spreadRadius, f32 size, s32 fragmentCount, u16 modelIndex, s32 arg5,
                              u8 eventKey) {
    ModelEffectParams particle;
    FragmentGround ground;
    u16 angle;
    f32 spread;
    s32 smallCount;
    f32 baseX;
    f32 baseY;
    f32 baseZ;
    f32 scale;
    ModelEffect *spawned;

    if (center != NULL) {
        particle.modelIndex = modelIndex;
        ground.object = 0;
        ground.flags = 0;
        ground.active = 0;
        ground.unk_20 = 0;
        particle.timer = 0x12C;
        particle.flags = 0x9E8;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.groundCallback = 0;
        particle.secondListCallback = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.impactCallback = 0;
        particle.matrixCallback = 0;
        particle.lightMode = 2;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        ground.height = 99999.9f;
        particle.rotationSpeed.z = 0.0f;
        particle.velocity.x = 0.0f;
        particle.velocity.y = 0.0f;
        particle.velocity.z = 0.0f;
        particle.bounce = 0.4f;
        particle.gravity = -1.3f;
        for (; fragmentCount > 0; fragmentCount--) {
            angle = random_u32() & 0xFF;
            spread = random_fraction() * spreadRadius;
            particle.xzScale = size;
            particle.yScale = size;
            particle.groundOffset = size;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.position.x = center[0] + effect_cos_byte(angle) * spread;
            particle.position.y = center[1] + spreadRadius - random_fraction() * 2.0f * spreadRadius;
            particle.position.z = center[2] - effect_cos_byte(angle - 0x40) * spread;
            particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
            particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
            if (collision_find_ground(&particle.position.x, 0, -10000.0f, &ground) != 0) {
                particle.updateCallback2 = 2;
                spawned = model_effect_create(&particle, 3, 0xFF, 4, eventKey, 0);
                if (spawned != NULL) {
                    *(f32 *)(spawned + 1) = ground.height;
                }
                smallCount = (random_u32() & 3) + 1;
                baseX = particle.position.x;
                baseY = size * 16.0f + particle.position.y;
                baseZ = particle.position.z;
                for (; smallCount > 0; smallCount--) {
                    angle = random_u32() & 0xFF;
                    spread = random_fraction() * size * 16.0f;
                    scale = random_fraction() * 0.3f + 0.1f;
                    particle.groundOffset = particle.xzScale = particle.yScale = scale;
                    particle.rotation.x = random_fraction() * 360.0f;
                    particle.rotation.y = random_fraction() * 360.0f;
                    particle.rotation.z = random_fraction() * 360.0f;
                    particle.position.x = effect_cos_byte(angle) * spread + baseX;
                    particle.position.y = random_fraction() * 25.0f + baseY;
                    particle.position.z = baseZ - effect_cos_byte(angle - 0x40) * spread;
                    particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
                    particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
                    particle.updateCallback2 = 3;
                    spawned = model_effect_create(&particle, 3, 0xFF, 4, eventKey, 0);
                    if (spawned != NULL) {
                        *(f32 *)(spawned + 1) = ground.height;
                    }
                }
            }
        }
    }
}
