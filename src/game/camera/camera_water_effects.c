#include "types.h"
#include "game_functions.h"
#include "game_collision.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/camera/camera_water_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_quad_actor_effect_groups.md
 */

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
typedef struct UnderwaterBubbleSetup {
    Vec3f position;
    f32 rate;
    f32 pending;
    f32 heightLimit;
} UnderwaterBubbleSetup;

s32 collision_search_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);

void underwater_bubble_emitter_create(s16 viewIndex) {
    if (!(random_u32() & 0xF)) {
        TimedEffect *result;
        UnderwaterBubbleSetup packet;
        Vec3f *cameraPosition;
        s32 yawByte;
        u8 valid;
        s16 angleOrLifetime;
        f32 radius;
        f32 cosine;
        f32 sine;
        CollisionSurfaceHit upperHit;
        Vec3f query;
        CollisionSurfaceHit lowerHit;
        Vec3f lowerQuery;
        f32 lowerHeight;

        valid = 1;
        cameraPosition = &gCameras[viewIndex].position;
        yawByte = gCameras[viewIndex].viewYaw * 0.7111111f;
        {
            u32 roll = random_u32();

            angleOrLifetime = (roll % 41U) + yawByte - 0x14;
            radius = random_fraction() * 1903.0f + 107.0f;
            cosine = effect_cos_byte(angleOrLifetime);
            sine = effect_cos_byte(angleOrLifetime - 0x40);
            packet.position.x = cameraPosition->x - radius * sine;
            packet.position.z = cameraPosition->z - radius * cosine;
        }
        query.x = packet.position.x;
        upperHit.surfaceFlags = 0;
        upperHit.flags = 0;
        upperHit.active = 0;
        upperHit.placedObject = 0;
        query.y = 19500.0f;
        query.z = packet.position.z;
        upperHit.height = -10000.0f;
        if (collision_search_ground(&query, 0, cameraPosition->y, &upperHit) != 0) {
            packet.heightLimit = upperHit.height;
        } else {
            valid = 0;
        }
        if (valid) {
            lowerHeight = cameraPosition->y + -250.0f;
            lowerHit.placedObject = 0;
            lowerHit.active = 0;
            lowerHit.flags = 0;
            lowerHit.surfaceFlags = 0;
            lowerHit.height = -10000.0f;
            lowerQuery.x = packet.position.x;
            lowerQuery.y = cameraPosition->y;
            lowerQuery.z = packet.position.z;
            if (collision_search_ground(&lowerQuery, 0, lowerHeight, &lowerHit) != 0) {
                packet.position.y = lowerHit.height;
            } else {
                packet.position.y = lowerHeight;
            }
        }
        // The reference calls random_fraction and drops its result (0x1515B17C), then multiplies 195.0f by the 0.001f word at run time (0x1515B19C). Written as a random value with a range of zero, in the form of screen_liquid_splats_create's values; a local that holds the scale after a bare call gives the same code.
        packet.rate = (random_fraction() * 0.0f + 195.0f) * 0.001f;
        packet.pending = 0.0f;
        if (valid) {
            angleOrLifetime = (random_u32() % 61U) + 5;
            result = timer_callback_object_create_without_draw_callback(angleOrLifetime, -1, 0xC, 1, 7, 0x18, 0xFF, 0);
            if (result != NULL) {
                memcpy(result + 1, &packet, sizeof(packet));
            }
        }
    }
}

typedef struct {
    f32 size;
    u8 widthPhase, heightPhase, widthStep, heightStep;
    f32 widthAmplitude, heightAmplitude, maxRiseSpeed, driftFactor;
    u8 xPhase, zPhase, xStep, zStep;
    f32 xAmplitude, zAmplitude, heightLimit;
} UnderwaterBubbleMotion;

typedef struct {
    Vec3f position;
    f32 rate, pending, heightLimit;
} UnderwaterBubbleEmitter;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);

void underwater_bubble_emitter_update(TimedEffect *effect) {
    UnderwaterBubbleEmitter *emitter;

    emitter = (UnderwaterBubbleEmitter *)(effect + 1);
    emitter->pending += emitter->rate * gFrameTimeStep;
    if (emitter->pending > 1.0f) {
        SpriteEffectParams particle;
    UnderwaterBubbleMotion motion;
        SpriteEffect *result;

        particle.texture = 0x2F;
        particle.modes = 0xC01;
        particle.geometrySet = 0x200005;
        particle.geometryClear = 0;
        particle.blue2 = 0;
        particle.green2 = 0;
        particle.red2 = 0;
        particle.colorAlpha = 0;
        particle.blue = 0;
        particle.green = 0;
        particle.red = 0;
        particle.frameSpeed = 0;
        particle.frame = 0;
        particle.intensity = 0xFF;
        particle.resizeTime = 0;
        particle.resizeRate = 0.0f;
        particle.flags = 0x3207;
        particle.primMode = 5;
        particle.envMode = 5;
        particle.updateCallback = 4;
        particle.expiredCallback = -1;
        particle.position = emitter->position;
        particle.offset.x = 0.0f;
        particle.offset.y = 0.0f;
        particle.offset.z = 0.0f;
        particle.fadeTime = 50;
        particle.fadeRate = 5;
        motion.widthPhase = 0;
        motion.heightPhase = 0;
        motion.xPhase = 0;
        motion.zPhase = 0;
        particle.velocity.x = 0.0f;
        particle.velocity.z = 0.0f;
        motion.maxRiseSpeed = 1.2f;
        motion.driftFactor = 0.8333333f;
        motion.heightLimit = emitter->heightLimit;
        if (random_u32() & 1) particle.flags |= 0x40;
        if (random_u32() & 1) particle.flags |= 0x80;
        do {
            particle.velocity.y = random_fraction() * 12.0f * 0.1f;
            particle.timer = random_u32() % 152U + 150;
            particle.alpha = random_u32() % 151U + 55;
            particle.halfHeight = random_fraction() * 200.0f + 100.0f;
            particle.halfWidth = particle.halfHeight;
            motion.size = particle.halfHeight;
            motion.widthStep = random_u32() % 5U + 4;
            motion.heightStep = random_u32() % 5U + 4;
            motion.widthAmplitude = (random_fraction() * 0.25f + 0.15f) * motion.size;
            motion.heightAmplitude = (random_fraction() * 0.25f + 0.15f) * motion.size;
            motion.xStep = (random_u32() & 3) + 2;
            motion.zStep = (random_u32() & 3) + 2;
            motion.xAmplitude = (random_fraction() * 0.07f + 0.06f) * motion.size;
            motion.zAmplitude = (random_fraction() * 0.07f + 0.06f) * motion.size;
            particle.gravity = (random_fraction() * 1005.0f + 600.0f) * 0.001f;
            result = sprite_effect_create_default(&particle, 2, 0x28);
            if (result != 0) memcpy(result + 1, &motion, 0x28);
            emitter->pending -= 1.0f;
        } while (emitter->pending > 1.0f);
    }
}

void screen_effect_send_event(s16 *arg0, u8 arg1, s16 arg2);

void screen_liquid_splats_remove(s16 viewIndex) {
    struct {
        s16 eventView;
        s16 unk_2;
    } event;

    event.eventView = viewIndex;
    screen_effect_send_event(&event.eventView, 0xB, viewIndex);
}
typedef struct {
    s16 viewIndex;
    s16 unk_2;
    f32 acceleration, velocity, baseSize, stretch;
    f32 unk_14;
} ScreenLiquidSplatMotion;

void screen_liquid_splat_event(ScreenEffect *sprite, s16 *eventView, u8 code) {
    if ((code == 0xB) && (((ScreenLiquidSplatMotion *)(sprite + 1))->viewIndex == *eventView)) {
        effect_destroy(sprite);
    }
}
void *memcpy(void *, const void *, u32);
u8 liquid_get_level_kind(void);
f32 random_fraction(void);

void screen_liquid_splats_create(s16 viewIndex) {
    s16 count;
    ScreenEffectParams particle;
    ScreenEffect *result;
    ScreenLiquidSplatMotion motion;

    count = (random_u32() % 1U) + 10;
    particle.flags = 0x19;
    particle.eventCallback = 1;
    particle.fadeTime = 20;
    particle.fadeRate = 12;
    particle.env[0] = 255;
    particle.env[1] = 255;
    particle.env[2] = 255;
    particle.prim[0] = 255;
    motion.viewIndex = viewIndex;
    particle.view = viewIndex;
    particle.prim[1] = 255;
    particle.prim[2] = 255;
    particle.prim[3] = 255;
    particle.intensity = 255;
    particle.renderFlags = 0;
    particle.geometrySet = 0;
    particle.geometryClear = 0;
    particle.primMode = 0;
    particle.envMode = 9;
    particle.renderMode = 7;
    particle.combineMode = 60;
    particle.renderFlags2 = 128;
    particle.renderFlags3 = 32;
    while (count--) {
        motion.acceleration = (random_fraction() * 105.0f + 105.0f) * 0.001f;
        motion.velocity = random_fraction() * 3008.0f * 0.001f;
        motion.baseSize = (random_fraction() * 1579.0f + 489.0f) * 0.01f;
        particle.halfWidth = motion.baseSize;
        particle.halfHeight = motion.baseSize;
        motion.stretch = (random_fraction() * 301.0f + 94.0f) * 0.01f;
        particle.x = random_fraction() * 200.0f + -100.0f;
        particle.y = random_fraction() * 148.0f + -100.0f;
        particle.texture = gLiquidSplatTextureCallbacks[liquid_get_level_kind()]();
        particle.timer = (random_u32() % 51U) + 50;
        particle.env[3] = (random_u32() % 101U) + 100;
        if (random_u32() & 1) particle.flags |= 2;
        if (random_u32() & 1) particle.flags |= 4;
        result = screen_effect_create(&particle, 2, 0, 0, 0x18, 255, 1);
        if (result != 0) {
            memcpy(result + 1, &motion, 0x18);
        }
    }
}

void underwater_bubble_emitter_create(s16 arg0);
void screen_liquid_splats_remove(s16 arg0);
void screen_liquid_splats_create(s16 arg0);

s32 screen_liquid_splat_update(ScreenEffect *sprite) {
    ScreenLiquidSplatMotion *motion = (ScreenLiquidSplatMotion *)(sprite + 1);
    f32 previousVelocity;

    previousVelocity = motion->velocity;
    sprite->y += previousVelocity * gFrameTimeStep + 0.5f * motion->acceleration * gFrameTimeStep;
    motion->velocity = motion->velocity + motion->acceleration * gFrameTimeStep;
    sprite->halfHeight = motion->baseSize + motion->stretch * (motion->velocity + previousVelocity) * 0.5f;
    return 1;
}
void camera_water_stay_dry(s32 viewIndex) {

}
void camera_water_stay(s16 viewIndex) {
    underwater_bubble_emitter_create(viewIndex);
}
void camera_water_snap_dry(s32 viewIndex) {

}
void camera_water_leave(s16 viewIndex) {
    screen_liquid_splats_create(viewIndex);
}
void camera_water_enter_at_once(s16 viewIndex) {
    screen_liquid_splats_remove(viewIndex);
}
void camera_water_enter(s16 viewIndex) {
    screen_liquid_splats_remove(viewIndex);
}
