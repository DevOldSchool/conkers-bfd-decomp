#include "types.h"
#include "game_functions.h"
#include "game_collision.h"
#include "game_view.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_188440.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_quad_actor_effect_groups.md
 */

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
typedef struct GameAF90Packet {
    Vec3f position;
    f32 scale;
    f32 zero;
    f32 ground;
} GameAF90Packet;

s32 collision_search_ground(Vec3f *, u16, f32, Game71820Hit *);

void underwater_bubble_emitter_create(s16 arg0) {
    if (!(random_u32() & 0xF)) {
        TimedEffect *result;
        GameAF90Packet packet;
        Vec3f *base;
        s32 offset;
        u8 valid;
        s16 angle;
        f32 radius;
        f32 cosine;
        f32 sine;
        Game71820Hit hit;
        Vec3f query;
        Game71820Hit lowerHit;
        Vec3f lowerQuery;
        f32 lowerHeight;

        valid = 1;
        base = &gCameras[arg0].position;
        offset = gCameras[arg0].viewYaw * 0.7111111f;
        {
            u32 roll = random_u32();

            angle = (roll % 41U) + offset - 0x14;
            radius = random_fraction() * 1903.0f + 107.0f;
            cosine = effect_cos_byte(angle);
            sine = effect_cos_byte(angle - 0x40);
            packet.position.x = base->x - radius * sine;
            packet.position.z = base->z - radius * cosine;
        }
        query.x = packet.position.x;
        hit.object = 0;
        hit.flags = 0;
        hit.active = 0;
        hit.field20 = 0;
        query.y = 19500.0f;
        query.z = packet.position.z;
        hit.height = -10000.0f;
        if (collision_search_ground(&query, 0, base->y, &hit) != 0) {
            packet.ground = hit.height;
        } else {
            valid = 0;
        }
        if (valid) {
            lowerHeight = base->y + -250.0f;
            lowerHit.field20 = 0;
            lowerHit.active = 0;
            lowerHit.flags = 0;
            lowerHit.object = 0;
            lowerHit.height = -10000.0f;
            lowerQuery.x = packet.position.x;
            lowerQuery.y = base->y;
            lowerQuery.z = packet.position.z;
            if (collision_search_ground(&lowerQuery, 0, lowerHeight, &lowerHit) != 0) {
                packet.position.y = lowerHit.height;
            } else {
                packet.position.y = lowerHeight;
            }
        }
        // The reference calls random_fraction and drops its result (0x1515B17C), then multiplies 195.0f by the 0.001f word at run time (0x1515B19C). Written as a random value with a range of zero, in the form of screen_liquid_splats_create's values; a local that holds the scale after a bare call gives the same code.
        packet.scale = (random_fraction() * 0.0f + 195.0f) * 0.001f;
        packet.zero = 0.0f;
        if (valid) {
            angle = (random_u32() % 61U) + 5;
            result = timer_callback_object_create_without_draw_callback(angle, -1, 0xC, 1, 7, 0x18, 0xFF, 0);
            if (result != NULL) {
                memcpy(result + 1, &packet, sizeof(packet));
            }
        }
    }
}

typedef struct {
    f32 size;
    u8 phase0, phase1, step0, step1;
    f32 amount0, amount1, speed, damping;
    u8 phase2, phase3, step2, step3;
    f32 amount2, amount3, limit;
} GameB21CMotion;

typedef struct {
    Vec3f position;
    f32 rate, count, limit;
} GameB21CEmitter;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);

void func_1515B21C(TimedEffect *arg0) {
    GameB21CEmitter *emitter;

    emitter = (GameB21CEmitter *)(arg0 + 1);
    emitter->count += emitter->rate * gFrameTimeStep;
    if (emitter->count > 1.0f) {
        SpriteEffectParams particle;
    GameB21CMotion motion;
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
        motion.phase0 = 0;
        motion.phase1 = 0;
        motion.phase2 = 0;
        motion.phase3 = 0;
        particle.velocity.x = 0.0f;
        particle.velocity.z = 0.0f;
        motion.speed = 1.2f;
        motion.damping = 0.8333333f;
        motion.limit = emitter->limit;
        if (random_u32() & 1) particle.flags |= 0x40;
        if (random_u32() & 1) particle.flags |= 0x80;
        do {
            particle.velocity.y = random_fraction() * 12.0f * 0.1f;
            particle.timer = random_u32() % 152U + 150;
            particle.alpha = random_u32() % 151U + 55;
            particle.halfHeight = random_fraction() * 200.0f + 100.0f;
            particle.halfWidth = particle.halfHeight;
            motion.size = particle.halfHeight;
            motion.step0 = random_u32() % 5U + 4;
            motion.step1 = random_u32() % 5U + 4;
            motion.amount0 = (random_fraction() * 0.25f + 0.15f) * motion.size;
            motion.amount1 = (random_fraction() * 0.25f + 0.15f) * motion.size;
            motion.step2 = (random_u32() & 3) + 2;
            motion.step3 = (random_u32() & 3) + 2;
            motion.amount2 = (random_fraction() * 0.07f + 0.06f) * motion.size;
            motion.amount3 = (random_fraction() * 0.07f + 0.06f) * motion.size;
            particle.gravity = (random_fraction() * 1005.0f + 600.0f) * 0.001f;
            result = sprite_effect_create_default(&particle, 2, 0x28);
            if (result != 0) memcpy(result + 1, &motion, 0x28);
            emitter->count -= 1.0f;
        } while (emitter->count > 1.0f);
    }
}

void screen_effect_send_event(s16 *arg0, u8 arg1, s16 arg2);

void screen_liquid_splats_remove(s16 arg0) {
    struct {
        s16 sp1C;
        s16 pad1E;
    } sp;

    sp.sp1C = arg0;
    screen_effect_send_event(&sp.sp1C, 0xB, arg0);
}
typedef struct {
    s16 owner;
    s16 pad2;
    f32 acceleration, velocity, base, scale;
    f32 pad14;
} Game188440Motion;

void screen_liquid_splat_event(ScreenEffect *arg0, s16 *arg1, u8 arg2) {
    if ((arg2 == 0xB) && (((Game188440Motion *)(arg0 + 1))->owner == *arg1)) {
        effect_destroy(arg0);
    }
}
void *memcpy(void *, const void *, u32);
u8 liquid_get_level_kind(void);
f32 random_fraction(void);

void screen_liquid_splats_create(s16 arg0) {
    s16 count;
    ScreenEffectParams particle;
    ScreenEffect *result;
    Game188440Motion motion;

    count = (random_u32() % 1U) + 10;
    particle.flags = 0x19;
    particle.eventCallback = 1;
    particle.fadeTime = 20;
    particle.fadeRate = 12;
    particle.env[0] = 255;
    particle.env[1] = 255;
    particle.env[2] = 255;
    particle.prim[0] = 255;
    motion.owner = arg0;
    particle.view = arg0;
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
        motion.base = (random_fraction() * 1579.0f + 489.0f) * 0.01f;
        particle.halfWidth = motion.base;
        particle.halfHeight = motion.base;
        motion.scale = (random_fraction() * 301.0f + 94.0f) * 0.01f;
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

s32 screen_liquid_splat_update(ScreenEffect *arg0) {
        Game188440Motion *motion = (Game188440Motion *)(arg0 + 1);
    f32 previous;

    previous = motion->velocity;
    arg0->y += previous * gFrameTimeStep + 0.5f * motion->acceleration * gFrameTimeStep;
    motion->velocity = motion->velocity + motion->acceleration * gFrameTimeStep;
    arg0->halfHeight = motion->base + motion->scale * (motion->velocity + previous) * 0.5f;
    return 1;
}
void func_1515BA10(s32 arg0) {

}
void camera_water_stay(s16 arg0) {
    underwater_bubble_emitter_create(arg0);
}
void func_1515BA48(s32 arg0) {

}
void camera_water_leave(s16 arg0) {
    screen_liquid_splats_create(arg0);
}
void camera_water_enter_at_once(s16 arg0) {
    screen_liquid_splats_remove(arg0);
}
void camera_water_enter(s16 arg0) {
    screen_liquid_splats_remove(arg0);
}
