#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/actor_water_state_and_bubbles.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families.md
 */

s32 actor_state_effect_is_deep_water(Actor *actor, u8 profile) {
    s32 deep;

    if ((profile == 2) || (profile == 3)) {
        deep = 1;
    } else {
        if (actor->groundY < (actor->waterY - 35.0f)) {
            deep = 1;
        } else {
            deep = 0;
        }
    }
    return deep;
}

s32 actor_state_effect_is_near_surface(Actor *actor, u8 profile) {
    s32 nearSurface;

    if ((profile == 2) || (profile == 3)) {
        if (gCutsceneState[0] != 1) {
            nearSurface = 0;
        } else if ((actor->waterY - 75.0f) < actor->y_position) {
            nearSurface = 1;
        } else {
            nearSurface = 0;
        }
    } else {
        if ((actor->waterY - 75.0f) < actor->y_position) {
            nearSurface = 1;
        } else {
            nearSurface = 0;
        }
    }
    return nearSurface;
}
s32 actor_state_effect_motion_state(Actor *actor, Vec3f *previousPosition, u8 previousMotion) {
    s32 motion;

    if ((actor->x_position != previousPosition->x) || (actor->y_position != previousPosition->y) ||
        (actor->z_position != previousPosition->z)) {
        if ((previousMotion == 1) || (previousMotion == 2)) {
            motion = 2;
        } else {
            motion = 1;
        }
    } else {
        motion = 0;
    }
    return motion;
}
/* This unit's complete .data section, one half-word at 0x8008B040 plus
 * alignment to 0x8008B050.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u16 gActorStateAnimationIds = 0x3B3C;

s32 actor_state_effect_contact_state(Actor *actor, u8 profile) {
    s32 indexOrState;
    s32 animationMatch;
    union { u16 value; u8 bytes[2]; } animations;

    if (profile == 0) {
        animationMatch = 0;
        animations.value = gActorStateAnimationIds;
        indexOrState = 1;
        do {
            if (actor->animationId.uh == animations.bytes[indexOrState--]) {
                animationMatch = 1;
            }
        } while ((animationMatch == 0) && (indexOrState >= 0));
    } else {
        animationMatch = 0;
    }
    if (animationMatch != 0) {
        indexOrState = 3;
    } else if (actor->in_water != 0) {
        indexOrState = 2;
    } else if (actor->heightAboveGround != 0.0f) {
        indexOrState = 1;
    } else {
        indexOrState = 4;
    }
    return indexOrState;
}

s32 actor_state_effect_select_profile(Actor *actor, s8 *outProfile) {
    u8 selected;
    u8 drawType;
    u8 actorId;

    selected = 0;
    if (gMultiplayer != 0) {
        *(u8 *)outProfile = 0;
        selected = 1;
    }
    if (actor->unique_id == 1) {
        *(u8 *)outProfile = 0;
        selected = 1;
    }
    drawType = actor->drawType;
    if ((drawType == 5) || (drawType == 2)) {
        *(u8 *)outProfile = 1;
        selected = 1;
    }
    actorId = actor->id;
    switch (actorId) {
    case 8:
        *(u8 *)outProfile = 2;
        selected = 1;
        break;
    case 10:
        *(u8 *)outProfile = 3;
        selected = 1;
        break;
    case 41:
    case 42:
        *(u8 *)outProfile = 4;
        selected = 1;
        break;
    }
    return selected;
}
/* Call context: attached_effect_find: unique active declaration in the allowed source */
s32 attached_effect_find();

u8 actor_state_effect_matches(Actor *actor, s16 outOfWater, s16 depth, s16 nearSurface, s16 motion, s16 contact) {
    s32 actual;
    AttachedEffect *attachment;
    u8 matches;
    s32 allowed;
    s32 contactMask;
    s32 depthMask;
    s32 waterMask;
    s32 surfaceMask;
    s32 motionMask;
    ActorStateEffect *effect;

    matches = 0;
    if (attached_effect_find(actor->attachedEffects, 0x13, &attachment) == 0) {
        return 0U;
    }
    effect = attachment->object;
    if (motion == -1) {
        motionMask = 0x1E00;
    } else {
        motionMask = 1 << (motion + 9);
    }
    if ((s16) nearSurface == -1) {
        surfaceMask = 0x1C0;
    } else {
        surfaceMask = 1 << ((s16) nearSurface + 6);
    }
    if (depth == -1) {
        depthMask = 0x38;
    } else {
        depthMask = 1 << (depth + 3);
    }
    if (outOfWater == -1) {
        waterMask = 7;
    } else {
        waterMask = 1 << outOfWater;
    }
    if (contact == -1) {
        contactMask = 0x3E000;
    } else {
        contactMask = 1 << (contact + 0xD);
    }
    actual = (1 << (effect->state[1] + 3)) | (1 << (effect->state[2] + 6)) | (1 << (effect->state[3] + 9)) |
        (1 << (effect->state[4] + 0xD)) | (1 << effect->state[0]);
    allowed = contactMask | waterMask | depthMask | surfaceMask | motionMask;
    if (allowed == (allowed | actual)) {
        matches = 1;
    }
    return matches;
}
u8 bubble_update(SpriteEffect *, Vec3f *);
u8 liquid_get_level_kind(void);
void liquid_ripple_create(s32, f32, s16, s32, f32 *, u8, s32);
s32 collision_find_ceiling(f32 *, u16, f32, u8 *);
s32 vector_is_in_world(f32 *);

typedef struct {
    f32 size;
    u8 widthPhase, heightPhase;
    s8 widthStep, heightStep;
    f32 widthAmplitude, heightAmplitude, maxRiseSpeed, driftFactor;
    u8 xPhase, zPhase, xStep, zStep;
    f32 xAmplitude, zAmplitude, heightLimit;
} BubbleParticleMotion;

u8 bubble_update_and_surface(SpriteEffect *sprite, Vec3f *previousPosition) {
    u8 result;
    s32 found;

    result = 1;
    if (bubble_update(sprite, previousPosition) != 0) {
        if (sprite->velocity.y > 0.0f) {
            f32 position[3];

            position[0] = sprite->position.x + sprite->offset.x;
            position[1] = previousPosition->y;
            position[2] = sprite->position.z + sprite->offset.z;
            if (vector_is_in_world(position) == 0) {
                return 0;
            }
            found = collision_find_ceiling(position, 0, sprite->position.y, (u8 *)&sprite->ground);
            if (found != 0) {
                position[1] = sprite->ground.height;
                if (sprite->ground.active == 3) {
                    liquid_ripple_create(liquid_get_level_kind() & 0xFF,
                                         ((BubbleParticleMotion *)(sprite + 1))->size * 0.2f,
                                  0xFF, (s32)sprite->ground.points, position,
                                  sprite->eventKey, sprite->link.group);
                }
                result = 0;
            }
        }
    } else {
        result = 0;
    }
    return result;
}
/* Call context: effect_cos_byte: unique active project prototype */

u8 bubble_update(SpriteEffect *sprite, Vec3f *previousPosition) {
    BubbleParticleMotion *motion = (BubbleParticleMotion *)(sprite + 1);
    f32 cosA;
    f32 cosB;
    u8 active;
    f32 driftScale;

    active = 1;
    motion->widthPhase += motion->widthStep * gFrameTicks;
    motion->heightPhase += motion->heightStep * gFrameTicks;
    cosA = effect_cos_byte(motion->widthPhase - 0x40);
    cosB = effect_cos_byte(motion->heightPhase - 0x40);
    sprite->halfWidth = motion->size + motion->widthAmplitude * cosA;
    sprite->halfHeight = motion->size + motion->heightAmplitude * cosB;
    if (sprite->velocity.y > 0.0f) {
        if (motion->maxRiseSpeed < sprite->velocity.y) {
            sprite->velocity.y = motion->maxRiseSpeed;
        }
        driftScale = sprite->velocity.y * motion->driftFactor;
        motion->xPhase += motion->xStep * gFrameTicks;
        motion->zPhase += motion->zStep * gFrameTicks;
        cosA = effect_cos_byte(motion->xPhase - 0x40);
        cosB = effect_cos_byte(motion->zPhase - 0x40);
        sprite->offset.x = motion->xAmplitude * cosA * driftScale;
        sprite->offset.z = motion->zAmplitude * cosB * driftScale;
    }
    if ((sprite->flags & 0x2000) &&
        (motion->heightLimit < sprite->offset.y + sprite->position.y)) {
        active = 0;
    }
    return active;
}

f32 random_fraction(void);
void *sprite_effect_create_default(SpriteEffectParams *, u8, s32);
void *memcpy(void *, const void *, u32);

void *bubble_create(f32 *position, f32 *velocity, u8 arg2, u8 arg3) {
    SpriteEffectParams particle;
    SpriteEffect *result;
    BubbleParticleMotion motion;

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
    particle.position = *(Vec3f *)position;
    particle.offset.x = 0.0f;
    particle.offset.y = 0.0f;
    particle.offset.z = 0.0f;
    motion.widthPhase = 0;
    motion.heightPhase = 0;
    motion.xPhase = 0;
    motion.zPhase = 0;
    motion.heightLimit = 1000.0f;
    motion.maxRiseSpeed = 4.0f;
    motion.driftFactor = 0.25f;
    particle.velocity = *(Vec3f *)velocity;
    if (random_u32() & 1) particle.flags |= 0x40;
    if (random_u32() & 1) particle.flags |= 0x80;
    particle.timer = (random_u32() % 25U) + 0x1E;
    particle.fadeTime = 0x1E;
    particle.fadeRate = 8;
    particle.alpha = (random_u32() % 101U) + 0x64;
    particle.halfHeight = random_fraction() * 20.0f + 49.0f;
    particle.halfWidth = particle.halfHeight;
    motion.size = particle.halfHeight;
    motion.widthStep = (random_u32() % 5U) + 4;
    motion.heightStep = (random_u32() % 5U) + 4;
    motion.widthAmplitude = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.heightAmplitude = (random_fraction() * 0.25f + 0.15f) * motion.size;
    motion.xStep = (random_u32() % 5U) + 4;
    motion.zStep = (random_u32() % 5U) + 4;
    motion.xAmplitude = (random_fraction() * 0.1f + 0.08f) * motion.size;
    motion.zAmplitude = (random_fraction() * 0.1f + 0.08f) * motion.size;
    particle.gravity = (random_fraction() * 254.0f + 108.0f) * 0.001f;
    result = sprite_effect_create_default(&particle, 2, 0x28);
    if (result != NULL) {
        memcpy(result + 1, &motion, 0x28);
    }
    return result;
}
void *bubble_create(f32 *, f32 *, u8, u8);

void blood_trail_emit_bubble(f32 arg0, f32 arg1, f32 arg2, s32 arg3, s32 arg4, s32 arg5, BloodTrailEffect *arg6) {
    f32 position[3];
    f32 velocity[3];

    position[0] = arg0;
    position[1] = arg1;
    velocity[0] = 0.0f;
    velocity[1] = 0.0f;
    velocity[2] = 0.0f;
    position[2] = arg2;
    bubble_create(&position[0], &velocity[0], arg6->eventKey, arg6->link.group);
}
typedef struct {
    f32 size;
    u8 phase0, phase1;
    s8 step0, step1;
    f32 amount0, amount1;
    Vec3f offset;
    f32 angle, spin;
} BubbleColumnMotion;

f32 sinf(f32);
f32 cosf(f32);
void matrix_rotate(void *, f32, f32, f32);
void matrix_transform_point(void *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 camera_is_within_distance(u8, f32, void *);

void bubble_column_update(TimedEffect *arg0) {
    f32 *emitter;
    SpriteEffectParams particle;
    BubbleColumnMotion motion;

    emitter = (f32 *)(arg0 + 1);
    if (!camera_is_within_distance(gPlayerViewLastIndexByte, 3000.0f, emitter)) {
        return;
    }
    emitter[10] += (emitter[11] + random_fraction() * emitter[12]) * gFrameTimeStep;
    if (emitter[10] > 1.0f) {
        f32 angle;
        f32 radius;
        f32 x;
        f32 z;
        f32 speed;
        f32 inv;
        f32 matrix[4][4];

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
        particle.flags = 0x1205;
        particle.primMode = 5;
        particle.envMode = 5;
        particle.updateCallback = 0xC;
        particle.expiredCallback = -1;
        particle.position = *(Vec3f *)emitter;
        particle.offset.x = 0.0f;
        particle.offset.y = 0.0f;
        particle.offset.z = 0.0f;
        motion.phase0 = 0;
        motion.phase1 = 0;
        particle.gravity = 0.0f;
        do {
            angle = random_fraction() * 6.2831855f;
            radius = emitter[7] * random_fraction();
            x = sinf(angle) * radius;
            z = cosf(angle) * radius;
            matrix_rotate(matrix, emitter[8], emitter[9], 0.0f);
            matrix_transform_point(matrix, x, 0.0f, z, &motion.offset.x, &motion.offset.y, &motion.offset.z);
            motion.angle = random_fraction() * 6.2831855f;
            motion.spin = (random_fraction() * 320.0f + -160.0f) * 0.001f;
            {
                f32 dist;
                f32 spread;
                s32 duration;
                SpriteEffect *result;

                speed = (random_fraction() * 161.0f + 446.0f) * 0.01f;
                inv = 1.0f / speed;
                dist = emitter[6] * inv;
                spread = (random_fraction() * 6596.0f + 2402.0f) * 0.1f * inv;
                particle.velocity.x = emitter[3] * speed;
                particle.velocity.y = emitter[4] * speed;
                particle.velocity.z = emitter[5] * speed;
                if (500.0f < dist) {
                    particle.timer = 500;
                } else {
                    particle.timer = spread * 0.5f + dist;
                }
                duration = (s16)spread;
                particle.fadeRate = 255 / duration;
                particle.flags &= ~0xC0;
                particle.fadeTime = duration;
                if (random_u32() & 1) particle.flags |= 0x40;
                if (random_u32() & 1) particle.flags |= 0x80;
                particle.alpha = (random_u32() % 51U) + 0x7C;
                particle.halfHeight = random_fraction() * 100.0f + 240.0f;
                particle.halfWidth = particle.halfHeight;
                motion.size = particle.halfHeight;
                motion.step0 = (random_u32() % 5U) + 4;
                motion.step1 = (random_u32() % 5U) + 4;
                motion.amount0 = (random_fraction() * 0.25f + 0.15f) * motion.size;
                motion.amount1 = (random_fraction() * 0.25f + 0.15f) * motion.size;
                result = sprite_effect_create_default(&particle, 2, 0x24);
                if (result != NULL) {
                    memcpy(result + 1, &motion, 0x24);
                }
            }
            emitter[10] -= 1.0f;
        } while (emitter[10] > 1.0f);
    }
}

/* Call context: sinf: unique active project prototype */
/* Call context: effect_cos_byte: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                             /* extern */

s32 bubble_column_particle_update(SpriteEffect *sprite, s32 arg1) {
    BubbleColumnMotion *motion = (BubbleColumnMotion *)(sprite + 1);
    f32 cosA;
    f32 cosB;

    motion->phase0 += motion->step0 * gFrameTicks;
    motion->phase1 += motion->step1 * gFrameTicks;
    cosA = effect_cos_byte(motion->phase0 - 0x40);
    cosB = effect_cos_byte(motion->phase1 - 0x40);
    sprite->halfWidth = motion->size + motion->amount0 * cosA;
    sprite->halfHeight = motion->size + motion->amount1 * cosB;
    {
        f32 angle;

        motion->angle += motion->spin * gFrameTimeStep;
        motion->angle = math_wrap_two_pi(motion->angle);
        angle = sinf(motion->angle);
        sprite->offset.x = motion->offset.x * angle;
        sprite->offset.y = motion->offset.y * angle;
        sprite->offset.z = motion->offset.z * angle;
    }
    return 1;
}
typedef struct {
    f32 size;
    u8 phase0, phase1;
    s8 step0, step1;
    f32 amount0, amount1;
    u8 phase2, phase3, step2, step3;
    f32 amount2, amount3, speed, limit;
} BubbleWobbleMotion;

typedef struct BubbleGround { u32 words[9]; } BubbleGround;

void *bubble_create_with_ground(f32 *position, f32 *velocity, f32 gravity, f32 speed,
                    BubbleGround *ground, f32 size,
                    s32 life, s32 alpha, s32 checkSurface, s32 arg9, s32 group) {
    SpriteEffect *result;
    SpriteEffectParams particle;
    BubbleWobbleMotion motion;
    BubbleGround collision;
    f32 amount;
    s32 first;

    particle.texture = 0x2F;
    particle.modes = 0x2203;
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
    if (random_u32() & 1) first = 0x40;
    else first = 0;
    particle.flags = ((random_u32() & 1) ? 0x80 : 0) | 0x1007 | first | 0x8000 | 0x4000;
    particle.primMode = 6;
    particle.envMode = 8;
    if (((u8 *)&checkSurface)[3] != 0) particle.updateCallback = 0x15;
    else particle.updateCallback = 0x14;
    particle.expiredCallback = -1;
    *(s8 *)&particle.drawCallback = -1;
    particle.position = *(Vec3f *)position;
    particle.offset.x = 0.0f;
    particle.offset.y = 0.0f;
    particle.offset.z = 0.0f;
    particle.fadeTime = 1;
    particle.fadeRate = 0xFF;
    motion.size = size;
    particle.halfWidth = size;
    particle.halfHeight = size;
    motion.phase0 = random_u32() & 0xFF;
    motion.phase1 = random_u32() & 0xFF;
    motion.step0 = random_u32() % 5U + 4;
    motion.step1 = random_u32() % 5U + 4;
    motion.amount0 = (random_fraction() * 0.25f + 0.15f) * motion.size;
    amount = random_fraction() * 0.25f;
    motion.phase2 = 0;
    motion.phase3 = 0;
    motion.amount1 = (amount + 0.15f) * motion.size;
    motion.step2 = random_u32() % 5U + 4;
    motion.step3 = random_u32() % 5U + 4;
    motion.amount2 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    motion.amount3 = (random_fraction() * 0.1f + 0.08f) * motion.size;
    particle.velocity = *(Vec3f *)velocity;
    particle.callbackSet = 0;
    particle.timer = ((s16 *)&life)[1];
    particle.alpha = ((u8 *)&alpha)[3];
    particle.gravity = gravity;
    motion.speed = speed;
    if (velocity[0] != 0 || velocity[2] != 0) {
        motion.limit = -99999.9f;
    } else {
        if (ground != 0) collision = *ground;
        else ((CollisionSurfaceHit *)&collision)->flags = 0;
        if (vector_is_in_world(position) != 0) {
            if (collision_find_ceiling(position, 0, 19500.0, (u8 *)&collision) != 0) {
                ground = &collision;
                motion.limit = *(f32 *)&collision;
            } else motion.limit = 10000.0f;
        } else motion.limit = 10000.0f;
    }
    result = sprite_effect_create_with_ground(&particle, 2, (struct SpriteGroundCopy *)ground,
                           0x24, ((u8 *)&arg9)[3], group);
    if (result != 0) {
        memcpy(result + 1, &motion, 0x24);
    }
    return result;
}
/* Call context: effect_cos_byte: unique active project prototype */

s32 bubble_update_wobble(SpriteEffect *sprite, Vec3f *arg1) {
    s32 var_v0;
    BubbleWobbleMotion *motion;

    motion = (BubbleWobbleMotion *)(sprite + 1);
    sprite->halfWidth = motion->size + motion->amount0 * effect_cos_byte(motion->phase0 - 0x40);
    sprite->halfHeight = motion->size + motion->amount1 * effect_cos_byte(motion->phase1 - 0x40);
    sprite->offset.x = motion->amount2 * effect_cos_byte(motion->phase2 - 0x40);
    sprite->offset.z = motion->amount3 * effect_cos_byte(motion->phase3 - 0x40);
    motion->phase0 += motion->step0 * gFrameTicks;
    motion->phase1 += motion->step1 * gFrameTicks;
    motion->phase2 += motion->step2 * gFrameTicks;
    motion->phase3 += motion->step3 * gFrameTicks;
    var_v0 = gFrameTicks;
    if (var_v0 > 0) {
        do {
            var_v0 -= 1;
            sprite->velocity.x *= motion->speed;
            sprite->velocity.y *= motion->speed;
            sprite->velocity.z *= motion->speed;
        } while (var_v0 > 0);
    }
    return 1;
}
s32 bubble_update_wobble(SpriteEffect *, Vec3f *);
f32 random_fraction(void);

u8 bubble_update_wobble_and_surface(SpriteEffect *sprite, Vec3f *previousPosition) {
    BubbleWobbleMotion *motion = (BubbleWobbleMotion *)(sprite + 1);
    u8 result;
    f32 position[3];

    result = 1;
    bubble_update_wobble(sprite, previousPosition);
    if (sprite->velocity.y < 0.0f) {
        return 1;
    }
    position[0] = sprite->position.x + sprite->offset.x;
    position[1] = previousPosition->y;
    position[2] = sprite->position.z + sprite->offset.z;
    if (-99999.9f == motion->limit) {
        if (vector_is_in_world(position) == 0) {
            return 0;
        }
        if (collision_find_ceiling(position, 0, sprite->position.y, (u8 *)&sprite->ground) != 0) {
            position[1] = sprite->ground.height;
            result = 0;
        }
    } else if (motion->limit <= sprite->position.y) {
        position[1] = motion->limit;
        result = 0;
    }
    if (result == 0 && random_fraction() < 0.2f && sprite->ground.active == 3) {
        liquid_ripple_create(liquid_get_level_kind() & 0xFF, motion->size * 0.2f,
                      sprite->alpha, (s32)sprite->ground.points, position,
                      sprite->eventKey, sprite->link.group);
    }
    return result;
}
s32 attached_effect_find();

s32 actor_state_effect_get_ground(Actor *actor, s32 *outGround) {
    AttachedEffect *attachment;
    s32 effectAddress;

    if (attached_effect_find(actor->attachedEffects, 0x13, &attachment, actor) == 0) {
        return 0;
    }
    effectAddress = (s32)attachment->object;
    *outGround = effectAddress + 0x34;
    return 1;
}
typedef struct BubbleZonePayload {
    u8 bytes[0x2C];
} BubbleZonePayload;

typedef struct BubbleZoneDescriptor {
    s8 field00;
    u8 pad01[3];
    void *owner;
    f32 rate;
    f32 randomRate;
    f32 zero10;
    f32 zero14;
    f32 zero18;
    f32 zero1C;
    f32 zero20;
    u8 field24;
    s8 field25;
    u8 field26;
    u8 pad27;
} BubbleZoneDescriptor;

typedef struct BubbleZoneLocals {
    BubbleZonePayload payload;
    u8 pad2C[8];
    BubbleZoneDescriptor descriptor;
} BubbleZoneLocals;

void *scatter_effect_create(void *, s16, s32, u8, s32);
void *memcpy(void *, const void *, u32);

/* zone_dispatch_scatter passes the trigger zone and index 6. */
void bubble_emitter_create_for_zone(Zone *zone, s32 arg1) {
    typedef struct { u8 bytes[4]; } Byte4;
    typedef struct { s32 words[10]; } Copy40;
    BubbleZoneDescriptor descriptor;
    const BubbleZoneEmitterPreset *temp_v0;
    ScatterEffect *result;
    BubbleZonePayload payload;
    u8 temp_v1;

    temp_v1 = zone->unk_1C.ub[3];
    if (temp_v1 > 0) {
        return;
    }
    temp_v0 = &gBubbleZoneEmitterPresets[temp_v1];
    descriptor.field00 = 0xF;
    descriptor.owner = zone;
    descriptor.rate = temp_v0->rate;
    descriptor.randomRate = temp_v0->randomRate;
    descriptor.field24 = 0;
    descriptor.field25 = -1;
    descriptor.field26 = 2;
    descriptor.zero10 = 0.0f;
    descriptor.zero14 = 0.0f;
    descriptor.zero18 = 0.0f;
    descriptor.zero1C = 0.0f;
    descriptor.zero20 = 0.0f;
    *(Byte4 *)&payload.bytes[0] = *(Byte4 *)&temp_v0->lifeBase;
    *(Copy40 *)&payload.bytes[4] = *(Copy40 *)&temp_v0->rateBase;
    result = scatter_effect_create(&descriptor, -1, 0x2C, 0xFF, 0);
    if (result != 0) {
        memcpy(result + 1, &payload, 0x2C);
    }
}
typedef struct {
    s32 words[10];
} Game1865D0Copy40;

typedef struct Game1865D0Copy12 {
    s32 words[3];
} Game1865D0Copy12;

typedef struct Game1865D0Arg {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 valueC;
    u8 padD[0x73];
    s16 base;
    s16 range;
    Game1865D0Copy40 copied;
} Game1865D0Arg;

typedef struct {
    f32 zero;
    Game1865D0Copy12 input;
    f32 scale;
    Game1865D0Copy40 copied;
} Game1865D0Spawn;

void *memcpy(void *, const void *, u32);

void scatter_effect_emit_smoke_source(Game1865D0Arg *arg0, Game1865D0Copy12 *arg1, f32 scale, s32 arg3) {
    /* The base and range members of Game1865D0Arg. The code keeps their address in a register, so it reads them here. */
    typedef struct { s16 base; s16 range; } Game1865D0DurationRange;
    Game1865D0Spawn spawn;
    Game1865D0DurationRange *range = (Game1865D0DurationRange *)&arg0->base;
    TimedEffect *result;

    spawn.zero = 0.0f;
    spawn.input = *arg1;
    spawn.scale = scale;
    spawn.copied = arg0->copied;
    result = timer_callback_object_create((s16)((random_u32() % (u32)(range->range + 1)) + range->base), -1, 0x3F, -1, 1, 0, 0x3C,
                          arg0->valueC, arg0->group);
    if (result != 0) {
        memcpy(result + 1, &spawn, 0x3C);
    }
}
typedef struct BubbleEmitterState {
    f32 pending;
    Vec3f position;
    f32 limit;
    f32 rateBase, rateRange;
    f32 sizeBase, sizeRange;
    f32 rotationBase, rotationRange;
    f32 speed, damping;
    u8 alphaBase, alphaRange;
    u8 color[3];
} BubbleEmitterState;


void bubble_emitter_update(TimedEffect *emitter) {
    SpriteEffect *result;
    SpriteEffectParams packet;
    BubbleParticleMotion motion;
    BubbleEmitterState *state;

    state = (BubbleEmitterState *)(emitter + 1);
    state->pending += (state->rateBase + random_fraction() * state->rateRange) * gFrameTimeStep;
    if (state->pending > 1.0f) {
        s32 first;

        motion.widthPhase = 0;
        motion.heightPhase = 0;
        motion.xPhase = 0;
        motion.zPhase = 0;
        motion.maxRiseSpeed = state->speed;
        motion.driftFactor = state->damping;
        motion.heightLimit = state->limit;
        packet.texture = 0x2F;
        packet.modes = 0x4403;
        packet.geometrySet = 0x200005;
        packet.geometryClear = 0x9F0600;
        packet.timer = 0x12C;
        packet.frame = 0;
        packet.frameSpeed = 0;
        packet.red2 = 0xFF;
        packet.green2 = 0xFF;
        packet.blue2 = 0xFF;
        packet.colorAlpha = 0xFF;
        packet.red = state->color[0];
        packet.green = state->color[1];
        packet.blue = state->color[2];
        packet.intensity = 0xFF;
        packet.position = state->position;
        packet.velocity.x = 0.0f;
        packet.velocity.y = 0.0f;
        packet.velocity.z = 0.0f;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
        packet.resizeTime = 1;
        packet.resizeRate = 1.0f;
        packet.primMode = 6;
        packet.envMode = 9;
        packet.updateCallback = 4;
        packet.expiredCallback = -1;
        packet.drawCallback = -1;
        packet.callbackSet = 0;
        packet.offset.x = 0.0f;
        packet.offset.y = 0.0f;
        packet.offset.z = 0.0f;
        do {
            motion.widthStep = random_u32() % 5U + 4;
            motion.heightStep = random_u32() % 5U + 4;
            motion.size = packet.halfWidth = packet.halfHeight = random_fraction() * state->sizeRange + state->sizeBase;
            motion.widthAmplitude = (random_fraction() * 0.25f + 0.15f) * motion.size;
            motion.heightAmplitude = (random_fraction() * 0.25f + 0.15f) * motion.size;
            motion.xStep = random_u32() % 5U + 4;
            motion.zStep = random_u32() % 5U + 4;
            motion.xAmplitude = (random_fraction() * 0.1f + 0.08f) * motion.size;
            motion.zAmplitude = (random_fraction() * 0.1f + 0.08f) * motion.size;
            packet.gravity = random_fraction() * state->rotationRange + state->rotationBase;
            packet.alpha = random_u32() % (u32)(state->alphaRange + 1) + state->alphaBase;
            if (random_u32() & 1) {
                first = 0x40;
            } else {
                first = 0;
            }
            packet.flags = ((random_u32() & 1) ? 0x80 : 0) | 6 | first | 0x1000 | 0x2000 | 0x4000 | 0x8000;
            result = sprite_effect_create_with_ground(&packet, 2, NULL, 0x28, emitter->eventKey, emitter->link.group);
            if (result != NULL) {
                memcpy(result + 1, &motion, sizeof(motion));
            }
            state->pending -= 1.0f;
        } while (state->pending > 1.0f);
    }
}
