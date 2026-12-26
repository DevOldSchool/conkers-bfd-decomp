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
f32 func_150ADA68(void);
typedef struct GameAF90Packet {
    Vec3f position;
    f32 scale;
    f32 zero;
    f32 ground;
} GameAF90Packet;

s32 func_1504697C(Vec3f *, u16, f32, Game71820Hit *);

void func_1515AF90(s16 arg0) {
    if (!(func_150ADA20() & 0xF)) {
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
            u32 roll = func_150ADA20();

            angle = (roll % 41U) + offset - 0x14;
            radius = func_150ADA68() * 1903.0f + 107.0f;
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
        if (func_1504697C(&query, 0, base->y, &hit) != 0) {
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
            if (func_1504697C(&lowerQuery, 0, lowerHeight, &lowerHit) != 0) {
                packet.position.y = lowerHit.height;
            } else {
                packet.position.y = lowerHeight;
            }
        }
        // The reference calls func_150ADA68 and drops its result (0x1515B17C), then multiplies 195.0f by the 0.001f word at run time (0x1515B19C). Written as a random value with a range of zero, in the form of func_1515B674's values; a local that holds the scale after a bare call gives the same code.
        packet.scale = (func_150ADA68() * 0.0f + 195.0f) * 0.001f;
        packet.zero = 0.0f;
        if (valid) {
            angle = (func_150ADA20() % 61U) + 5;
            result = timer_callback_object_create_without_draw_callback(angle, -1, 0xC, 1, 7, 0x18, 0xFF, 0);
            if (result != NULL) {
                memcpy(result + 1, &packet, sizeof(packet));
            }
        }
    }
}

typedef struct {
    s32 flags, zero4;
    s16 texture, lifetime;
    s32 zeroC, zero10;
    u8 zero14, zero15, zero16, zero17, zero18, zero19, zero1A;
    u8 alpha, maximum, kind;
    s16 duration, period, zero22;
    f32 zero24, width, height;
    Vec3f position;
    f32 zero3C, zero40, zero44;
    Vec3f velocity;
    f32 rotation;
    s32 mode, unused5C;
    s8 field60, field61, field62, field63;
    u8 pad64[0xC];
} GameB21CParticle;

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
f32 func_150ADA68(void);
void *func_151303BC(void *, u8, s32);

void func_1515B21C(TimedEffect *arg0) {
    GameB21CEmitter *emitter;

    emitter = (GameB21CEmitter *)(arg0 + 1);
    emitter->count += emitter->rate * gFrameTimeStep;
    if (emitter->count > 1.0f) {
        GameB21CParticle particle;
    GameB21CMotion motion;
        SpriteEffect *result;

        particle.kind = 0x2F;
        particle.texture = 0xC01;
        particle.flags = 0x200005;
        particle.zero4 = 0;
        particle.zero1A = 0;
        particle.zero19 = 0;
        particle.zero18 = 0;
        particle.zero17 = 0;
        particle.zero16 = 0;
        particle.zero15 = 0;
        particle.zero14 = 0;
        particle.zero10 = 0;
        particle.zeroC = 0;
        particle.maximum = 0xFF;
        particle.zero22 = 0;
        particle.zero24 = 0.0f;
        particle.mode = 0x3207;
        particle.field60 = 5;
        particle.field61 = 5;
        particle.field62 = 4;
        particle.field63 = -1;
        particle.position = emitter->position;
        particle.zero3C = 0.0f;
        particle.zero40 = 0.0f;
        particle.zero44 = 0.0f;
        particle.duration = 50;
        particle.period = 5;
        motion.phase0 = 0;
        motion.phase1 = 0;
        motion.phase2 = 0;
        motion.phase3 = 0;
        particle.velocity.x = 0.0f;
        particle.velocity.z = 0.0f;
        motion.speed = 1.2f;
        motion.damping = 0.8333333f;
        motion.limit = emitter->limit;
        if (func_150ADA20() & 1) particle.mode |= 0x40;
        if (func_150ADA20() & 1) particle.mode |= 0x80;
        do {
            particle.velocity.y = func_150ADA68() * 12.0f * 0.1f;
            particle.lifetime = func_150ADA20() % 152U + 150;
            particle.alpha = func_150ADA20() % 151U + 55;
            particle.height = func_150ADA68() * 200.0f + 100.0f;
            particle.width = particle.height;
            motion.size = particle.height;
            motion.step0 = func_150ADA20() % 5U + 4;
            motion.step1 = func_150ADA20() % 5U + 4;
            motion.amount0 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
            motion.amount1 = (func_150ADA68() * 0.25f + 0.15f) * motion.size;
            motion.step2 = (func_150ADA20() & 3) + 2;
            motion.step3 = (func_150ADA20() & 3) + 2;
            motion.amount2 = (func_150ADA68() * 0.07f + 0.06f) * motion.size;
            motion.amount3 = (func_150ADA68() * 0.07f + 0.06f) * motion.size;
            particle.rotation = (func_150ADA68() * 1005.0f + 600.0f) * 0.001f;
            result = func_151303BC(&particle, 2, 0x28);
            if (result != 0) memcpy(result + 1, &motion, 0x28);
            emitter->count -= 1.0f;
        } while (emitter->count > 1.0f);
    }
}

void func_1515572C(s16 *arg0, u8 arg1, s16 arg2);

void func_1515B5F4(s16 arg0) {
    struct {
        s16 sp1C;
        s16 pad1E;
    } sp;

    sp.sp1C = arg0;
    func_1515572C(&sp.sp1C, 0xB, arg0);
}
typedef struct {
    s16 owner;
    s16 pad2;
    f32 acceleration, velocity, base, scale;
    f32 pad14;
} Game188440Motion;

void func_1515B62C(ScreenEffect *arg0, s16 *arg1, u8 arg2) {
    if ((arg2 == 0xB) && (((Game188440Motion *)(arg0 + 1))->owner == *arg1)) {
        effect_destroy(arg0);
    }
}
void *memcpy(void *, const void *, u32);
u8 func_151D8E20(void);
f32 func_150ADA68(void);

typedef struct {
    f32 x, y, width, height;
    u8 texture;
    u8 pad11;
    s16 lifetime;
    u16 flags;
    s16 duration, period;
    u8 mode, red, green, blue, alpha, maximum;
    u8 endRed, endGreen, endBlue, endAlpha;
    s32 zero24, zero28, zero2C;
    s32 field30, field34, field38, field3C;
    u8 field40, field41;
    u8 pad42[2];
    s8 owner;
    u8 pad45[0x13];
} Game188440Particle;

void func_1515B674(s16 arg0) {
    s16 count;
    Game188440Particle particle;
    ScreenEffect *result;
    Game188440Motion motion;

    count = (func_150ADA20() % 1U) + 10;
    particle.flags = 0x19;
    particle.mode = 1;
    particle.duration = 20;
    particle.period = 12;
    particle.red = 255;
    particle.green = 255;
    particle.blue = 255;
    particle.maximum = 255;
    motion.owner = arg0;
    particle.owner = arg0;
    particle.endRed = 255;
    particle.endGreen = 255;
    particle.endBlue = 255;
    particle.endAlpha = 255;
    particle.zero24 = 0;
    particle.zero28 = 0;
    particle.zero2C = 0;
    particle.field40 = 0;
    particle.field41 = 9;
    particle.field30 = 7;
    particle.field34 = 60;
    particle.field38 = 128;
    particle.field3C = 32;
    while (count--) {
        motion.acceleration = (func_150ADA68() * 105.0f + 105.0f) * 0.001f;
        motion.velocity = func_150ADA68() * 3008.0f * 0.001f;
        motion.base = (func_150ADA68() * 1579.0f + 489.0f) * 0.01f;
        particle.width = motion.base;
        particle.height = motion.base;
        motion.scale = (func_150ADA68() * 301.0f + 94.0f) * 0.01f;
        particle.x = func_150ADA68() * 200.0f + -100.0f;
        particle.y = func_150ADA68() * 148.0f + -100.0f;
        particle.texture = D_8008FD04[func_151D8E20()]();
        particle.lifetime = (func_150ADA20() % 51U) + 50;
        particle.alpha = (func_150ADA20() % 101U) + 100;
        if (func_150ADA20() & 1) particle.flags |= 2;
        if (func_150ADA20() & 1) particle.flags |= 4;
        result = func_1515548C(&particle, 2, 0, 0, 0x18, 255, 1);
        if (result != 0) {
            memcpy(result + 1, &motion, 0x18);
        }
    }
}

void func_1515AF90(s16 arg0);
void func_1515B5F4(s16 arg0);
void func_1515B674(s16 arg0);

s32 func_1515B994(ScreenEffect *arg0) {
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
void func_1515BA1C(s16 arg0) {
    func_1515AF90(arg0);
}
void func_1515BA48(s32 arg0) {

}
void func_1515BA54(s16 arg0) {
    func_1515B674(arg0);
}
void func_1515BA80(s16 arg0) {
    func_1515B5F4(arg0);
}
void func_1515BAAC(s16 arg0) {
    func_1515B5F4(arg0);
}
