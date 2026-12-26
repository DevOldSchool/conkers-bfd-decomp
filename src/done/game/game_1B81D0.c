#include "types.h"
#include "game_functions.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1B81D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game1B81D0SplashParticle {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 rotationSpeedX;
    f32 rotationSpeedY;
    f32 rotationSpeedZ;
    f32 gravity;
    s32 flags;
    s16 timer;
    s16 field56;
    u8 callbackSet;
    u8 pad59[0x3];
    s32 visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 field64;
    u8 wallCallback;
    u8 expiredCallback;
    u8 field67;
    u8 matrixCallback;
    u8 pad69[0x1];
    u8 field6A;
    u8 pad6B[0x1];
    s32 actor;
    u8 actorKey;
    u8 pad71[0x1];
    s16 fadeTime;
    s16 fadeRate;
    u8 pad76[0x6];
} Game1B81D0SplashParticle;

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

f32 func_150ADA68(void);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
void func_151429E0(u8, u8 *, u8 *, u8 *);
void func_1518CA80();

s32 func_1518AD20(Game1B81D0Splash *arg0) {
    f32 *ground;
    Game1B81D0SplashParticle particle;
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

        particle.field56 = arg0->kind;
        particle.timer = 0x32;
        particle.scaleX = 1.0f;
        particle.scaleY = 1.0f;
        particle.scaleZ = 1.0f;
        particle.flags = 0x9E8;
        particle.field4 = 0.4f;
        particle.rotationSpeedZ = 0.0f;
        particle.gravity = -1.3f;
        particle.positionX = arg0->x;
        particle.positionY = *ground;
        particle.positionZ = arg0->z;
        particle.callbackSet = 0;
        particle.visibility = 0;
        particle.alpha = 0xFF;
        particle.updateCallback = 1;
        particle.groundCallback = 0;
        particle.field64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.field67 = 0;
        particle.matrixCallback = 0;
        particle.field6A = 2;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        count = (func_150ADA20() & 3) + 4;
        while (count > 0) {
            size = func_150ADA68() * (arg0->scale * 0.5f) + 0.05f;
            angle = func_150ADA20() & 0xFF;
            pitch = -0x20 - (func_150ADA20() & 0x1F);
            speed = func_150ADA68() * 10.0f + 5.0f;
            cos_angle = effect_cos_byte(angle - 0x40);
            sin_angle = effect_cos_byte(angle);
            cos_pitch = effect_cos_byte(pitch - 0x40);
            sin_pitch = effect_cos_byte(pitch);
            horizontal = speed * sin_pitch;
            particle.field0 = size;
            particle.field8 = size;
            particle.fieldC = size;
            particle.velocityX = horizontal * cos_angle;
            particle.velocityY = -speed * cos_pitch;
            particle.velocityZ = horizontal * sin_angle;
            particle.rotationX = func_150ADA68() * 360.0f;
            particle.rotationY = func_150ADA68() * 360.0f;
            particle.rotationZ = func_150ADA68() * 360.0f;
            particle.rotationSpeedX = 25.0f - func_150ADA68() * 50.0f;
            particle.rotationSpeedY = 25.0f - func_150ADA68() * 50.0f;
            if (0.25f < size) {
                particle.updateCallback2 = 2;
            } else {
                particle.updateCallback2 = 4;
            }
            spawned = func_15132A4C(&particle, 3, 0xFF, 4, arg0->fieldC, arg0->group);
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
        ring.delta_low = ring.delta_high = (func_150ADA68() * 10.0f + 20.0f) * arg0->scale;
        ring.field1E = 0;
        ring.field20 = 0;
        ring.field22 = (func_150ADA20() % 201) + 300;
        ring.field24 = 0;
        ring.field26 = 600;
        func_151429E0(colour, &ring.color0[0], &ring.color0[1], &ring.color0[2]);
        func_151429E0(colour, &ring.color1[0], &ring.color1[1], &ring.color1[2]);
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
typedef struct Game1B81D0Particle {
    f32 field0;
    f32 field4;
    f32 field8;
    f32 fieldC;
    f32 rotationX;
    f32 rotationY;
    f32 rotationZ;
    f32 scaleX;
    f32 scaleY;
    f32 scaleZ;
    f32 positionX;
    f32 positionY;
    f32 positionZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 rotationSpeedX;
    f32 rotationSpeedY;
    f32 rotationSpeedZ;
    f32 gravity;
    s32 flags;
    s16 timer;
    s16 field56;
    u8 callbackSet;
    u8 pad59[0x3];
    s32 visibility;
    u8 alpha;
    u8 updateCallback;
    u8 updateCallback2;
    u8 groundCallback;
    u8 field64;
    u8 wallCallback;
    u8 expiredCallback;
    u8 field67;
    u8 matrixCallback;
    u8 pad69[0x1];
    u8 field6A;
    u8 pad6B[0x1];
    s32 actor;
    u8 actorKey;
    u8 pad71[0x1];
    s16 fadeTime;
    s16 fadeRate;
    u8 pad76[0x6];
} Game1B81D0Particle;

typedef struct Game1B81D0Ground {
    f32 height;
    u8 pad4[0x14];
    s32 field18;
    u8 field1C;
    u8 field1D;
    u8 pad1E[0x2];
    s32 field20;
} Game1B81D0Ground;

f32 func_150ADA68(void);
s32 func_15046C80(f32 *, u16, f32, void *);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

void func_1518B2A8(f32 *arg0, f32 arg1, f32 arg2, s32 arg3, u16 arg4, s32 arg5, u8 arg6) {
    Game1B81D0Particle particle;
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
        particle.field56 = arg4;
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
        particle.field64 = 0;
        particle.wallCallback = 0;
        particle.expiredCallback = 0;
        particle.field67 = 0;
        particle.matrixCallback = 0;
        particle.field6A = 2;
        particle.actor = 0;
        particle.actorKey = 0;
        particle.fadeTime = 1;
        particle.fadeRate = 0xFF;
        particle.scaleX = 1.0f;
        particle.scaleY = 1.0f;
        particle.scaleZ = 1.0f;
        ground.height = 99999.9f;
        particle.rotationSpeedZ = 0.0f;
        particle.velocityX = 0.0f;
        particle.velocityY = 0.0f;
        particle.velocityZ = 0.0f;
        particle.field4 = 0.4f;
        particle.gravity = -1.3f;
        for (; arg3 > 0; arg3--) {
            angle = func_150ADA20() & 0xFF;
            spread = func_150ADA68() * arg1;
            particle.field8 = arg2;
            particle.fieldC = arg2;
            particle.field0 = arg2;
            particle.rotationX = func_150ADA68() * 360.0f;
            particle.rotationY = func_150ADA68() * 360.0f;
            particle.rotationZ = func_150ADA68() * 360.0f;
            particle.positionX = arg0[0] + effect_cos_byte(angle) * spread;
            particle.positionY = arg0[1] + arg1 - func_150ADA68() * 2.0f * arg1;
            particle.positionZ = arg0[2] - effect_cos_byte(angle - 0x40) * spread;
            particle.rotationSpeedX = 25.0f - func_150ADA68() * 50.0f;
            particle.rotationSpeedY = 25.0f - func_150ADA68() * 50.0f;
            if (func_15046C80(&particle.positionX, 0, -10000.0f, &ground) != 0) {
                particle.updateCallback2 = 2;
                spawned = func_15132A4C(&particle, 3, 0xFF, 4, arg6, 0);
                if (spawned != NULL) {
                    *(f32 *)(spawned + 1) = ground.height;
                }
                count = (func_150ADA20() & 3) + 1;
                baseX = particle.positionX;
                baseY = arg2 * 16.0f + particle.positionY;
                baseZ = particle.positionZ;
                for (; count > 0; count--) {
                    angle = func_150ADA20() & 0xFF;
                    spread = func_150ADA68() * arg2 * 16.0f;
                    scale = func_150ADA68() * 0.3f + 0.1f;
                    particle.field0 = particle.field8 = particle.fieldC = scale;
                    particle.rotationX = func_150ADA68() * 360.0f;
                    particle.rotationY = func_150ADA68() * 360.0f;
                    particle.rotationZ = func_150ADA68() * 360.0f;
                    particle.positionX = effect_cos_byte(angle) * spread + baseX;
                    particle.positionY = func_150ADA68() * 25.0f + baseY;
                    particle.positionZ = baseZ - effect_cos_byte(angle - 0x40) * spread;
                    particle.rotationSpeedX = 25.0f - func_150ADA68() * 50.0f;
                    particle.rotationSpeedY = 25.0f - func_150ADA68() * 50.0f;
                    particle.updateCallback2 = 3;
                    spawned = func_15132A4C(&particle, 3, 0xFF, 4, arg6, 0);
                    if (spawned != NULL) {
                        *(f32 *)(spawned + 1) = ground.height;
                    }
                }
            }
        }
    }
}
