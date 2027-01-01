#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/actor_liquid_stream.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_composite_emitter_timed_groups.md
 */

/* Joint offset, emission rate, gravity, life, size and contact settings for four actor profiles.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f gActorStreamOffsets[4] = {
    { 0.0f, -6.0f, 9.0f },
    { 0.0f, 12.0f, 30.0f },
    { 0.0f, -12.0f, 24.0f },
    { 0.0f, 0.0f, -91.0f },
};
const u8 gActorStreamJoints[4] = { 15, 5, 8, 2 };
const f32 gActorStreamRateBases[4] = { 0.110549994f, 0.39999998f, 0.110549994f, 0.110549994f };
const f32 gActorStreamRateRanges[4] = { 0.35678f, 0.48718f, 0.35678f, 0.35678f };
const f32 gActorStreamGravityBases[4] = { -0.259f, -0.65500003f, -0.259f, -0.259f };
const f32 gActorStreamGravityRanges[4] = { 0.10300001f, 0.30200002f, 0.10300001f, 0.10300001f };
const s16 gActorStreamLifeBases[4] = { 40, 25, 40, 50 };
const s16 gActorStreamLifeRanges[4] = { 0, 15, 0, 30 };
const f32 gActorStreamSizeBases[4] = { 126.1f, 350.6f, 126.1f, 124.0f };
const f32 gActorStreamSizeRanges[4] = { 146.0f, 206.7f, 146.0f, 176.2f };
const f32 gActorStreamGroundThresholds[4] = { 0.011000001f, 0.006f, 0.011000001f, 0.011000001f };
const u8 gActorStreamLiquidKinds[4] = { 4, 4, 4, 2 };

typedef struct ActorStreamPayload {
    Actor *owner;
    u8 actorKey;                // the unique_id of owner
    u8 unk_5[3];
    Vec3f jointOffset;
    s32 matrixOffset;
    f32 accumulator;
    f32 rateBase;
    f32 rateRange;
    CollisionSurfaceHit ground;
    f32 gravityBase;
    f32 gravityRange;
    s16 lifeBase;
    s16 lifeRange;
    u8 alphaBase;
    u8 alphaRange;
    u8 unk_56[2];
    f32 sizeBase;
    f32 sizeRange;
    f32 groundThreshold;
    u8 kind;
    u8 unk_65[3];
} ActorStreamPayload;

void collision_get_actor_ground(void *, void *);
void *memcpy(void *, const void *, u32);

s32 actor_liquid_stream_create(Actor *owner, Vec3f *jointOffset, u8 joint,
                  f32 rateBase, f32 rateRange, s16 lifetime, f32 gravityBase, f32 gravityRange,
                  s16 lifeBase, s16 lifeRange, u8 alphaBase, u8 alphaRange, f32 sizeBase,
                  f32 sizeRange, f32 groundThreshold, u8 kind, u8 eventKey, s32 group) {
    TimedEffect *effect;
    ActorStreamPayload payload;

    if (owner == 0) {
        return 0;
    }
    payload.owner = owner;
    payload.actorKey = owner->unique_id;
    payload.jointOffset = *jointOffset;
    payload.matrixOffset = joint << 6;
    payload.accumulator = 0.0f;
    payload.rateBase = rateBase;
    payload.rateRange = rateRange;
    collision_get_actor_ground(&payload.ground, owner);
    payload.gravityBase = gravityBase;
    payload.gravityRange = gravityRange;
    payload.lifeBase = lifeBase;
    payload.lifeRange = lifeRange;
    payload.alphaBase = alphaBase;
    payload.alphaRange = alphaRange;
    payload.sizeBase = sizeBase;
    payload.sizeRange = sizeRange;
    payload.groundThreshold = groundThreshold;
    payload.kind = kind;
    effect = timer_callback_object_create((lifetime == -1) ? 0x12C : lifetime, -1, 0x1D, -1,
                                          (lifetime == -1) ? 0 : 1, 0x1D, sizeof(payload), eventKey, group);
    if (effect != 0) {
        memcpy(effect + 1, &payload, sizeof(payload));
    }
    return (s32)effect;
}
struct StreamDropTriangle;
f32 random_fraction(void);
void matrix_transform_offset(const f32 *, f32 *, s32);
s32 vector_is_in_world(f32 *);
s32 collision_find_ground_with_actors(f32 *, u16, f32, void *);
void *actor_stream_drop_create(Vec3f *, Vec3f *, f32, s32, u8,
                    u8, f32, s32, f32, struct StreamDropTriangle *, u8, u8, s32);

void actor_liquid_stream_update(u8 *effect) {
    f32 limitOrRoll;
    f32 height;
    Vec3f position;
    s32 enabled;
    Vec3f velocity;
    f32 (*jointMatrices)[4][4];
    Actor *owner;
    ActorStreamPayload *payload;

    payload = (ActorStreamPayload *)((TimedEffect *)effect + 1);
    owner = payload->owner;
    if (owner->interaction_state == 0 || owner->unique_id != payload->actorKey) {
        ((TimedEffect *)effect)->timer = -1;
        return;
    }
    payload->accumulator += (payload->rateBase + random_fraction() * payload->rateRange) * gFrameTimeStep;
    if (payload->accumulator > 1.0f) {
        jointMatrices = owner->jointMatrices;
        if (jointMatrices != NULL) {
            matrix_transform_offset(&payload->jointOffset.x, &position.x,
                                    (s32)((u8 *)jointMatrices + payload->matrixOffset));
            if (payload->groundThreshold > 0.0f) {
                if (vector_is_in_world(&position.x) == 0) {
                    height = -9500.0f;
                } else {
                    limitOrRoll = -9500.0f;
                    if (collision_find_ground_with_actors(&position.x, 0, limitOrRoll, &payload->ground)) {
                        height = payload->ground.height;
                    } else {
                        height = limitOrRoll;
                    }
                }
            } else {
                height = -9500.0f;
            }
            do {
                limitOrRoll = random_fraction();
                enabled = (limitOrRoll < payload->groundThreshold) ? 1 : 0;
                velocity.x = 0.0f;
                velocity.y = 0.0f;
                velocity.z = 0.0f;
                actor_stream_drop_create(&position, &velocity,
                    random_fraction() * payload->gravityRange + payload->gravityBase,
                    (s16)(random_u32() % (u32)(payload->lifeRange + 1) + payload->lifeBase),
                    random_u32() % (u32)(payload->alphaRange + 1) + payload->alphaBase,
                    0xFF, random_fraction() * payload->sizeRange + payload->sizeBase,
                    enabled, height, (struct StreamDropTriangle *)payload->ground.points,
                    payload->kind, ((TimedEffect *)effect)->eventKey, ((TimedEffect *)effect)->link.group);
                payload->accumulator -= 1.0f;
            } while (payload->accumulator > 1.0f);
            return;
        }
        if (payload->accumulator > 1.0f) {
            do {
                payload->accumulator -= 1.0f;
            } while (payload->accumulator > 1.0f);
        }
    }
}

typedef struct StreamDropTriangle {
    u8 bytes[16];
    u16 last;
} StreamDropTriangle;

typedef struct StreamDropPayload {
    f32 halfSize;
    u8 phasesAndSteps[4];
    f32 widthAmplitude, heightAmplitude, height;
    StreamDropTriangle triangle;
    u8 kind;
} StreamDropPayload;

f32 random_fraction(void);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);

void *actor_stream_drop_create(Vec3f *position, Vec3f *velocity,
                    f32 gravity, s32 lifetime, u8 alpha, u8 intensity,
                    f32 halfSize, s32 unused, f32 height, StreamDropTriangle *triangle,
                    u8 kind, u8 eventKey, s32 effectGroup) {
    SpriteEffect *effect;
    SpriteEffectParams spawn;
    StreamDropPayload fragment;
    s32 flipY;
    s32 flipX;

    spawn.modes = 0x4401;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red = 0;
    spawn.green = 0;
    spawn.blue = 0;
    spawn.colorAlpha = 0xFF;
    spawn.red2 = 0;
    spawn.green2 = 0;
    spawn.blue2 = 0;
    spawn.alpha = alpha;
    spawn.intensity = intensity;
    spawn.position = *position;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.velocity = *velocity;
    spawn.gravity = gravity;
    spawn.resizeTime = 1;
    spawn.resizeRate = 1.0f;
    if (random_u32() & 1) {
        flipX = 0x40;
    } else {
        flipX = 0;
    }
    if (random_u32() & 1) {
        flipY = 0x80;
    } else {
        flipY = 0;
    }
    spawn.flags = flipY | 0xC207 | flipX | 0x10000;
    spawn.timer = (s16)lifetime + 0x12;
    spawn.fadeTime = 0x12;
    spawn.fadeRate = 0xE;
    spawn.primMode = 6;
    spawn.envMode = 8;
    spawn.updateCallback = 0xF;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 3;
    fragment.phasesAndSteps[0] = random_u32() & 0xFF;
    fragment.phasesAndSteps[1] = random_u32() & 0xFF;
    spawn.texture = gLiquidDropTextureCallbacks[kind]();
    spawn.halfHeight = halfSize;
    spawn.halfWidth = halfSize;
    fragment.halfSize = halfSize;
    fragment.phasesAndSteps[2] = random_u32() % 6U + 5;
    fragment.phasesAndSteps[3] = random_u32() % 6U + 5;
    fragment.widthAmplitude = (random_fraction() * 0.25f + 0.2f) * fragment.halfSize;
    fragment.heightAmplitude = (random_fraction() * 0.25f + 0.2f) * fragment.halfSize;
    fragment.height = height;
    fragment.triangle = *triangle;
    fragment.kind = kind;
    effect = sprite_effect_create(&spawn, 1, sizeof(fragment), eventKey, effectGroup);
    if (effect != 0) {
        memcpy(effect + 1, &fragment, sizeof(fragment));
    }
    return effect;
}
/* The payload of sprites whose half sizes sprite_advance_size_pulse makes swing. */
typedef struct SpriteSizeBasePulse {
    f32 base;
    u8 phase[2];
    s8 phaseStep[2];
    f32 amplitude[2];
} SpriteSizeBasePulse;

void sprite_advance_size_pulse(u8 *, s8 *, f32, f32 *, f32 *, f32 *);

s32 sprite_effect_pulse_size_base_first(s32 sprite, s32 previousPosition) {
    SpriteSizeBasePulse *pulse = (SpriteSizeBasePulse *)((SpriteEffect *)sprite + 1);

    sprite_advance_size_pulse(pulse->phase, pulse->phaseStep, pulse->base, pulse->amplitude,
                              &((SpriteEffect *)sprite)->halfWidth, &((SpriteEffect *)sprite)->halfHeight);
    return 1;
}
typedef struct StreamDropVector {
    f32 values[3];
} StreamDropVector;

typedef struct StreamDropContact {
    f32 halfSize;
    u8 unk_4[0xC];
    f32 height;
    u8 triangle[0x12];
    u8 kind;
} StreamDropContact;

typedef struct StreamDropSprite {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x1E];
    u8 alpha;
    u8 unk_2C[0x14];
    f32 position[3];
    u8 unk_4C[0x5C];
    StreamDropContact contact;
} StreamDropSprite;

void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
f32 random_fraction(void);

s32 actor_stream_drop_check_ground(s32 sprite, s32 previousPosition) {
    u8 result;
    f32 factor;
    StreamDropVector position;
    StreamDropVector direction;
    f32 sizeSample;
    f32 speedSample;
    f32 angleSample;
    register u32 countSample;
    u32 durationSample;
    StreamDropContact *contact;

    result = 1;
    contact = &((StreamDropSprite *)sprite)->contact;
    if (((StreamDropSprite *)sprite)->position[1] < ((StreamDropSprite *)sprite)->contact.height) {
        result = 0;
        position.values[0] = ((StreamDropSprite *)sprite)->position[0];
        position.values[1] = contact->height + 2.0f;
        position.values[2] = ((StreamDropSprite *)sprite)->position[2];
        liquid_splat_create(contact->kind, contact->halfSize * 0.08308f,
                      ((StreamDropSprite *)sprite)->alpha, (s32)contact->triangle, (f32 *)&position,
                      100, 0, 1, 0, ((StreamDropSprite *)sprite)->eventKey,
                      ((StreamDropSprite *)sprite)->group);
        angleSample = random_fraction();
        speedSample = random_fraction();
        sizeSample = random_fraction();
        factor = 0.001f;
        vector_from_yaw_pitch(angleSample * 6.2831855f,
                      (speedSample * 1000.0f + -1207.0f) * factor,
                      (sizeSample * 3557.0f + 5336.0f) * factor,
                      (f32 *)&direction);
        sizeSample = random_fraction();
        durationSample = random_u32();
        countSample = random_u32();
        factor = 1.0f;
        liquid_trail_create((f32 *)&position, (f32 *)&direction, sizeSample * 0.20600002f + 0.20600002f,
                      (s16)(durationSample % 21U + 35), ((StreamDropSprite *)sprite)->alpha,
                      contact->halfSize * 0.02495f, countSample % 7U + 5, 0,
                      factor, factor, 1, contact->kind, 0, 0x10, 0xF, 0,
                      ((StreamDropSprite *)sprite)->eventKey, ((StreamDropSprite *)sprite)->group);
    }
    return result;
}
s32 sprite_effect_pulse_size_base_first(s32, s32);                        /* extern */
s32 actor_stream_drop_check_ground(s32, s32);                        /* extern */

s32 actor_stream_drop_update(s32 sprite, s32 previousPosition) {
    s32 pulseResult;
    s32 keep;

    pulseResult = sprite_effect_pulse_size_base_first(sprite, previousPosition);
    keep = pulseResult & 0xFF;
    if (pulseResult != 0) {
        keep = actor_stream_drop_check_ground(sprite, previousPosition) & 0xFF;
    }
    return keep;
}

s32 actor_liquid_stream_create(Actor *, Vec3f *, u8, f32, f32, s16,
                  f32, f32, s16, s16, u8, u8, f32, f32, f32,
                  u8, u8, s32);

s32 actor_start_liquid_stream(Actor *owner, s16 lifetime, u8 eventKey, s32 group) {
    s32 profile;
    s32 result;
    u8 mode;

    if (owner == 0) {
        return 0;
    }
    profile = -1;
    result = 0;
    switch (owner->id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        profile = 0;
        break;
    case 0x10:
        profile = 1;
        break;
    case 0x58:
        profile = 2;
        break;
    case 0x79:
        profile = 3;
        break;
    }
    if (profile != -1) {
        result = actor_liquid_stream_create(owner, (Vec3f *)&gActorStreamOffsets[profile],
                               gActorStreamJoints[profile], gActorStreamRateBases[profile],
                               gActorStreamRateRanges[profile], lifetime,
                               gActorStreamGravityBases[profile], gActorStreamGravityRanges[profile],
                               gActorStreamLifeBases[profile], gActorStreamLifeRanges[profile],
                               0x64, 0x9B, gActorStreamSizeBases[profile],
                               gActorStreamSizeRanges[profile], gActorStreamGroundThresholds[profile],
                               gActorStreamLiquidKinds[profile], eventKey, group);
    }
    return result;
}
void actor_liquid_stream_event(s32 effect, s32 event, u8 code) {
    ActorStreamPayload *payload = (ActorStreamPayload *)((TimedEffect *)effect + 1);

    effect_follow_owner_event(event, code, &payload->owner, &payload->actorKey, effect);
}
