#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1B81D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game1B81D0RingSpawn {
    f32 x, y, z;
    s16 integer_x, integer_y, integer_z;
    u8 fraction_x, fraction_z, fraction_y, pad15;
    s16 field16, field18, delta_high, delta_low;
    s16 field1E, field20, field22, field24, field26;
    u8 color0[3], color1[3];
    u8 brightness, alpha;
    s8 callback;
    u8 callback_flags;
} Game1B81D0RingSpawn;

typedef struct Game1B81D0Splash {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[3];
    f32 scale;
    u8 pad14[0x24];
    f32 x;
    f32 height;
    f32 z;
    u8 pad44[0x22];
    u16 kind;
    u8 pad68[0x108];
    f32 ground;
} Game1B81D0Splash;

f32 random_fraction(void);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);
void color_palette_random(u8, u8 *, u8 *, u8 *);
void func_1518CA80();

s32 func_1518AD20(Game1B81D0Splash *arg0) {
    f32 *ground;
    ModelEffectParams particle;
    Game1B81D0RingSpawn ring;
    f32 size;
    u8 angle;
    u8 pitch;
    f32 speed;
    f32 cos_angle;
    f32 sin_angle;
    f32 cos_pitch;
    f32 horizontal;
    f32 sin_pitch;
    ModelEffect *spawned;
    s32 colour;

    ground = &arg0->ground;
    if (arg0->height < arg0->ground) {
        s16 count;

        particle.modelIndex = arg0->kind;
        particle.timer = 0x32;
        particle.scale.x = 1.0f;
        particle.scale.y = 1.0f;
        particle.scale.z = 1.0f;
        particle.flags = 0x9E8;
        particle.unk_04 = 0.4f;
        particle.rotationSpeed.z = 0.0f;
        particle.gravity = -1.3f;
        particle.position.x = arg0->x;
        particle.position.y = *ground;
        particle.position.z = arg0->z;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.groundCallback = 0;
        particle.unk_64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.unk_67 = 0;
        particle.matrixCallback = 0;
        particle.unk_6A = 2;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        count = (random_u32() & 3) + 4;
        while (count > 0) {
            size = random_fraction() * (arg0->scale * 0.5f) + 0.05f;
            angle = random_u32() & 0xFF;
            pitch = -0x20 - (random_u32() & 0x1F);
            speed = random_fraction() * 10.0f + 5.0f;
            cos_angle = effect_cos_byte(angle - 0x40);
            sin_angle = effect_cos_byte(angle);
            cos_pitch = effect_cos_byte(pitch - 0x40);
            sin_pitch = effect_cos_byte(pitch);
            horizontal = speed * sin_pitch;
            particle.unk_00 = size;
            particle.unk_08 = size;
            particle.unk_0C = size;
            particle.velocity.x = horizontal * cos_angle;
            particle.velocity.y = -speed * cos_pitch;
            particle.velocity.z = horizontal * sin_angle;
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
            spawned = model_effect_create(&particle, 3, 0xFF, 4, arg0->fieldC, arg0->group);
            if (spawned != NULL) {
                *(f32 *)(spawned + 1) = *ground;
            }
            count--;
        }
        switch (arg0->kind) {
        case 4:
            colour = 1;
            break;
        case 5:
            colour = 0;
            break;
        default:
            colour = 0;
            break;
        }
        ring.x = arg0->x;
        ring.y = *ground;
        ring.z = arg0->z;
        ring.field18 = ring.field16 = arg0->scale * 200.0f;
        ring.delta_low = ring.delta_high = (random_fraction() * 10.0f + 20.0f) * arg0->scale;
        ring.field1E = 0;
        ring.field20 = 0;
        ring.field22 = (random_u32() % 201) + 300;
        ring.field24 = 0;
        ring.field26 = 600;
        color_palette_random(colour, &ring.color0[0], &ring.color0[1], &ring.color0[2]);
        color_palette_random(colour, &ring.color1[0], &ring.color1[1], &ring.color1[2]);
        ring.brightness = 0xFF;
        ring.alpha = (255.0f < (s32)(arg0->scale * 511.0f)) ? 0xFF : (s32)(arg0->scale * 511.0f);
        ring.callback = 0xA;
        ring.callback_flags = 0;
        func_1518CA80(&ring, 1);
        return 0;
    }
    return 1;
}
s32 func_1518B1AC(ModelEffect *arg0) {
    if (arg0->position.y < *(f32 *)(arg0 + 1)) {
        return 0;
    }
    return 1;
}
s32 func_1518B1D8(ModelEffect *arg0) {
    f32 temp_fv0;
    s32 var_v0;
    s32 var_a1;
    s32 var_v1;

    temp_fv0 = arg0->position.y - *(f32 *)(arg0 + 1);
    if (temp_fv0 < 0.0f) {
        return 0;
    }
    var_v0 = arg0->timer;
    var_v0 *= 4;
    if (var_v0 >= 0x100) {
        var_v0 = 0xFF;
    }
    var_v1 = (s32) temp_fv0 >> 1;
    if (var_v1 >= 0x100) {
        var_v1 = 0xFF;
    }
    var_a1 = var_v1 < var_v0 ? var_v1 : var_v0;
    if (var_a1 < 0) {
        return 0;
    }
    arg0->alpha = (s8) var_a1;
    return 1;
}
extern void func_1518B2A8(f32 *arg0, f32 arg1, f32 arg2, s32 arg3, u16 arg4, s32 arg5, u8 arg6);

void func_1518B264(void *arg0, f32 arg1, f32 arg2, s32 arg3, u8 arg4) {
    func_1518B2A8(arg0, arg1, arg2, arg3, 4, 0xFF, arg4);
}
typedef struct Game1B81D0Ground {
    f32 height;
    u8 pad4[0x14];
    s32 field18;
    u8 field1C;
    u8 field1D;
    u8 pad1E[0x2];
    s32 field20;
} Game1B81D0Ground;

f32 random_fraction(void);
s32 collision_find_ground(f32 *, u16, f32, void *);
void *model_effect_create(ModelEffectParams *, s32, s32, s32, u8, s32);

void func_1518B2A8(f32 *arg0, f32 arg1, f32 arg2, s32 arg3, u16 arg4, s32 arg5, u8 arg6) {
    ModelEffectParams particle;
    Game1B81D0Ground ground;
    u16 angle;
    f32 spread;
    s32 count;
    f32 baseX;
    f32 baseY;
    f32 baseZ;
    f32 scale;
    ModelEffect *spawned;

    if (arg0 != NULL) {
        particle.modelIndex = arg4;
        ground.field18 = 0;
        ground.field1C = 0;
        ground.field1D = 0;
        ground.field20 = 0;
        particle.timer = 0x12C;
        particle.flags = 0x9E8;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.groundCallback = 0;
        particle.unk_64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.unk_67 = 0;
        particle.matrixCallback = 0;
        particle.unk_6A = 2;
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
        particle.unk_04 = 0.4f;
        particle.gravity = -1.3f;
        for (; arg3 > 0; arg3--) {
            angle = random_u32() & 0xFF;
            spread = random_fraction() * arg1;
            particle.unk_08 = arg2;
            particle.unk_0C = arg2;
            particle.unk_00 = arg2;
            particle.rotation.x = random_fraction() * 360.0f;
            particle.rotation.y = random_fraction() * 360.0f;
            particle.rotation.z = random_fraction() * 360.0f;
            particle.position.x = arg0[0] + effect_cos_byte(angle) * spread;
            particle.position.y = arg0[1] + arg1 - random_fraction() * 2.0f * arg1;
            particle.position.z = arg0[2] - effect_cos_byte(angle - 0x40) * spread;
            particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
            particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
            if (collision_find_ground(&particle.position.x, 0, -10000.0f, &ground) != 0) {
                particle.updateCallback2 = 2;
                spawned = model_effect_create(&particle, 3, 0xFF, 4, arg6, 0);
                if (spawned != NULL) {
                    *(f32 *)(spawned + 1) = ground.height;
                }
                count = (random_u32() & 3) + 1;
                baseX = particle.position.x;
                baseY = arg2 * 16.0f + particle.position.y;
                baseZ = particle.position.z;
                for (; count > 0; count--) {
                    angle = random_u32() & 0xFF;
                    spread = random_fraction() * arg2 * 16.0f;
                    scale = random_fraction() * 0.3f + 0.1f;
                    particle.unk_00 = particle.unk_08 = particle.unk_0C = scale;
                    particle.rotation.x = random_fraction() * 360.0f;
                    particle.rotation.y = random_fraction() * 360.0f;
                    particle.rotation.z = random_fraction() * 360.0f;
                    particle.position.x = effect_cos_byte(angle) * spread + baseX;
                    particle.position.y = random_fraction() * 25.0f + baseY;
                    particle.position.z = baseZ - effect_cos_byte(angle - 0x40) * spread;
                    particle.rotationSpeed.x = 25.0f - random_fraction() * 50.0f;
                    particle.rotationSpeed.y = 25.0f - random_fraction() * 50.0f;
                    particle.updateCallback2 = 3;
                    spawned = model_effect_create(&particle, 3, 0xFF, 4, arg6, 0);
                    if (spawned != NULL) {
                        *(f32 *)(spawned + 1) = ground.height;
                    }
                }
            }
        }
    }
}
