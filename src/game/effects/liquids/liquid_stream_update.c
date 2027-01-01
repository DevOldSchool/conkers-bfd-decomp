#include "types.h"
#include "game_functions.h"
#include "game_vec.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/liquid_stream_update.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_isolated_selectors_and_calls.md
 */

typedef struct LiquidStreamState {
    f32 swayX;
    u8 angleX;
    u8 unk_5;
    s16 angleXRange;
    f32 swayZ;
    u8 angleZ;
    u8 unk_D;
    s16 angleZRange;
    f32 lastX;
    f32 lastZ;
    f32 gravity;
    f32 pointRate;
    f32 pendingPoints;
    f32 impactY;
    u8 ribbonColor;
    u8 alpha;
    u8 unk_2A[2];
    f32 widthBase;
    f32 widthRange;
    u8 widthAngle;
    u8 unk_35;
    s16 widthAngleRange;
    f32 speed;
    u8 texStep;
    u8 unk_3D;
    s16 texStepRange;
    u8 texCoord;
    u8 textureIndex;
    u8 modes;
    u8 unk_43;
    s32 unk_44;
    s32 unk_48;
    s32 unk_4C;
    s32 unk_50;
    s32 unk_54;
    s32 unk_58;
    s32 unk_5C;
    u8 orientation;
    u8 unk_61[3];
    f32 dropRate;
    f32 pendingDrops;
    f32 dropRadius;
    s16 dropPitchBase;
    s16 dropPitchRange;
    f32 dropSpeedBase;
    f32 dropSpeedRange;
    s16 dropLifetime;
    s16 dropGravityBase;
    f32 dropGravityRange;
    s16 dropFadeBase;
    s16 dropFadeRange;
    s16 dropSizeBase;
    u8 unk_8A[2];
    f32 dropSizeRange;
    void *dropTexture;
    s32 dropFrameStep;
    s8 dropCallback;
    u8 unk_99[3];
    f32 trailRate;
    f32 pendingTrails;
    f32 trailRadius;
    s16 trailPitchBase;
    s16 trailPitchRange;
    f32 trailSpeedBase;
    f32 trailSpeedRange;
    f32 trailWidthBase;
    f32 trailWidthRange;
    f32 trailGravityBase;
    f32 trailGravityRange;
    s16 trailLifetime;
    s16 trailCapacityBase;
    s16 trailCapacityRange;
    u8 unk_CA;
    u8 unk_CB;
    f32 splashRate;
    f32 pendingSplashes;
    f32 splashRadius;
    s16 splashPitchBase;
    s16 splashPitchRange;
    f32 splashSpeedBase;
    f32 splashSpeedRange;
    s16 splashLifetime;
    s16 splashGravityBase;
    s16 splashGravityRange;
    s16 splashFadeBase;
    s16 splashFadeRange;
    s16 splashSizeBase;
    f32 splashSizeRange;
    void *splashTexture;
    s32 splashFrameStep;
    s8 splashCallback;
    u8 unk_FD[3];
    f32 markY;
    f32 markRate;
    f32 pendingMarks;
    f32 markSizeBase;
    f32 markSizeRange;
    u8 soundTimer;
    u8 unk_115;
    s16 soundBase;
    s16 emissionTimer;
    u8 unk_11A[2];
} LiquidStreamState;

void *memcpy(void *, const void *, u32);
struct TrailGroundPacket;
void *trail_effect_create(TrailEffectParams *, s32, s32, s32, s32, s32, s32, s32, struct TrailGroundPacket *, u8, s32);
void *actor_find_by_id(u8);

void *liquid_stream_create(u8 kind) {
    TrailEffectParams spawn;
    LiquidStreamState data;
    TrailEffect *result;

    data.pendingPoints = 0.0f;
    data.texCoord = 0;
    spawn.flags = 0;
    data.widthAngle = 0;
    switch (kind) {
    case 0:
    case 5:
        switch (kind) {
        case 0:
            spawn.position.x = 5.0f;
            spawn.position.y = 115.0f;
            spawn.position.z = -1938.0f;
            data.impactY = 40.4f;
            break;
        case 5:
            spawn.position.x = -693.79346f;
            spawn.position.y = 205.64001f;
            spawn.position.z = -1944.8138f;
            data.impactY = 90.0f;
            break;
        }
        data.lastX = spawn.position.x;
        data.lastZ = spawn.position.z;
        data.gravity = -1.6f;
        data.pointRate = 1.67f;
        data.widthBase = 14.0f;
        data.widthRange = 4.0f;
        data.swayZ = 3.6f;
        data.dropRadius = 45.19f;
        data.dropSpeedBase = 40.0f;
        data.dropGravityRange = -185.0f;
        data.dropSizeRange = 385.0f;
        data.trailRate = 0.225f;
        data.trailSpeedBase = 5.95f;
        data.trailSpeedRange = 5.63f;
        data.trailWidthBase = 5.0f;
        data.trailGravityBase = 1.1f;
        spawn.capacity = 0x19;
        spawn.timer = 0x85;
        data.emissionTimer = 0x78;
        data.ribbonColor = 0xFF;
        data.alpha = 0xFF;
        data.widthAngleRange = 0xC;
        data.texStep = 2;
        data.texStepRange = 2;
        data.trailGravityRange = 0.42f;
        data.angleXRange = 10;
        data.angleZRange = 5;
        spawn.flags |= 1;
        data.textureIndex = 0x18;
        data.modes = 0x51;
        data.unk_44 = 8;
        data.unk_58 = 5;
        data.orientation = 1;
        data.dropPitchBase = 0x3F;
        data.dropLifetime = 0x38;
        data.splashRate = 1.48f;
        data.dropGravityBase = -0x80;
        data.dropFadeBase = 8;
        data.dropFadeRange = 10;
        data.dropSizeBase = 0x181;
        data.dropCallback = -1;
        data.trailPitchBase = -0x3F;
        data.trailPitchRange = 0x2B;
        data.trailLifetime = 0x56;
        data.trailCapacityBase = 3;
        data.trailCapacityRange = 3;
        data.speed = 0.0f;
        data.angleX = 0;
        data.angleZ = 0;
        data.unk_48 = 0;
        data.unk_4C = 0;
        data.unk_50 = 0;
        data.unk_54 = 0;
        data.unk_5C = 0;
        data.dropRate = 0.0f;
        data.pendingDrops = 0.0f;
        data.dropPitchRange = 0;
        data.dropTexture = &gPullStreamDropTexture;
        data.dropFrameStep = 0;
        data.pendingTrails = 0.0f;
        data.unk_CA = 0xC;
        data.pendingSplashes = 0.0f;
        data.splashPitchBase = -0x3E;
        data.splashPitchRange = 7;
        data.splashLifetime = 0x38;
        data.splashGravityBase = -0x39;
        data.splashGravityRange = 0x15;
        data.splashFadeBase = 7;
        data.splashFadeRange = 3;
        data.splashSizeBase = 0x135;
        data.splashTexture = &gPullStreamDropTexture;
        data.splashFrameStep = 0;
        data.splashCallback = -1;
        data.markRate = 0.0f;
        data.pendingMarks = 0.0f;
        data.swayX = 6.0f;
        data.trailWidthRange = 6.0f;
        data.markSizeBase = 100.0f;
        data.markSizeRange = 100.0f;
        data.dropSpeedRange = 25.0f;
        data.trailRadius = 25.0f;
        data.splashRadius = 17.19f;
        data.splashSpeedBase = 270.0f;
        data.splashSpeedRange = 154.0f;
        data.splashSizeRange = 173.0f;
        data.markY = 60.0f;
        break;
    case 1:
    case 2:
    case 3:
    case 4: {
        Actor *actor = actor_find_by_id(6);

        if (actor == 0) {
            return 0;
        }
        if (actor->animationId.uh == 6) {
            data.impactY = 498.0f;
        } else {
            data.impactY = -37.0f;
        }
        spawn.position.y = 736.0f;
        switch (kind) {
        case 1:
            spawn.position.x = 650.0f;
            spawn.position.z = -650.0f;
            break;
        case 2:
            spawn.position.x = -650.0f;
            spawn.position.z = -650.0f;
            break;
        case 3:
            spawn.position.z = 650.0f;
            spawn.position.x = -650.0f;
            break;
        case 4:
            spawn.position.x = 650.0f;
            spawn.position.z = 650.0f;
            break;
        }
        data.lastX = spawn.position.x;
        data.lastZ = spawn.position.z;
        data.gravity = -2.0f;
        data.pointRate = 1.26f;
        data.widthBase = 132.0f;
        data.widthRange = 17.6f;
        data.speed = -9.1f;
        data.dropRate = 0.32f;
        data.dropRadius = 114.9f;
        data.dropSpeedBase = 1039.0f;
        data.dropSpeedRange = 769.0f;
        data.dropGravityRange = -51.0f;
        data.trailRate = 0.31f;
        data.trailRadius = 139.53f;
        data.trailSpeedBase = 18.8f;
        spawn.capacity = 0x1E;
        data.trailWidthBase = 15.0f;
        spawn.timer = 0xA0;
        data.trailWidthRange = 12.0f;
        data.trailGravityBase = 2.75f;
        data.emissionTimer = 0x6E;
        data.ribbonColor = 0xFF;
        data.alpha = 0xFF;
        data.widthAngleRange = 0xC;
        data.texStep = 1;
        data.texStepRange = 3;
        data.angleXRange = 6;
        data.angleZRange = 6;
        spawn.flags |= 1;
        data.trailGravityRange = 1.19f;
        data.textureIndex = 0x19;
        data.modes = 0x51;
        data.unk_44 = 8;
        data.unk_4C = 6;
        data.orientation = 2;
        data.dropPitchBase = 0x24;
        data.dropPitchRange = 0x1A;
        data.dropLifetime = 0x258;
        data.dropGravityBase = -0x48;
        data.dropFadeBase = 6;
        data.splashRate = 0.72f;
        data.dropFadeRange = 3;
        data.dropSizeBase = 0x514;
        data.dropFrameStep = 0xAB;
        data.dropCallback = 0xC;
        data.trailPitchBase = -0x3A;
        data.trailPitchRange = 0xB;
        data.trailLifetime = 0x46;
        data.trailCapacityBase = 4;
        data.trailCapacityRange = 2;
        data.unk_CA = 9;
        data.angleX = 0;
        data.angleZ = 0;
        data.unk_48 = 0;
        data.unk_50 = 0;
        data.unk_54 = 0;
        data.unk_58 = 0;
        data.unk_5C = 0;
        data.pendingDrops = 0.0f;
        data.dropTexture = &gBoilerStreamDropTexture;
        data.pendingTrails = 0.0f;
        data.pendingSplashes = 0.0f;
        data.splashPitchBase = -0x38;
        data.splashPitchRange = 0xA;
        data.splashLifetime = 0x258;
        data.splashGravityBase = -0xDF;
        data.splashGravityRange = 0x40;
        data.splashFadeBase = 6;
        data.splashFadeRange = 4;
        data.splashSizeBase = 0x514;
        data.splashTexture = &gBoilerStreamDropTexture;
        data.splashFrameStep = 0xAB;
        data.splashCallback = 0xC;
        data.pendingMarks = 0.0f;
        data.swayX = 22.0f;
        data.swayZ = 22.0f;
        data.markSizeBase = 100.0f;
        data.markSizeRange = 100.0f;
        data.dropSizeRange = 500.0f;
        data.splashSizeRange = 500.0f;
        data.trailSpeedRange = 25.0f;
        data.splashRadius = 131.0f;
        data.splashSpeedBase = 2366.0f;
        data.splashSpeedRange = 1231.0f;
        data.markY = 3.0f;
        data.markRate = 0.078f;
    } break;
    default:
        return 0;
    }
    spawn.callbackSet = 5;
    data.soundBase = 0x1B8;
    result = trail_effect_create(&spawn, 0x120, 0x18, 4, 4, 4, 0, 0, NULL, 0xFF, 1);
    if (result != 0) {
        memcpy(result->data, &data, sizeof(data));
    }
    return result;
}
typedef struct LiquidStreamPoint {
    Vec3f position;
    f32 speed;
    f32 width;
    s16 alpha;
    u8 texCoord;
    u8 unk_17;
} LiquidStreamPoint;

typedef struct LiquidStream {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x18];
    u8 capacity;
    u8 unk_26[6];
    s8 count;
    s8 oldest;
    s8 nextPoint;
    u8 unk_2F[0x25];
    Vec3f lightPosition;
    u8 unk_60[0x34];
    LiquidStreamPoint *records;
    LiquidStreamState *state;
} LiquidStream;

void *liquid_trail_create(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
void *quad_effect_create_flat(QuadEffectParams *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);
void sound_play_with_pan(s32, s32, s32, s32, s32);
f32 random_fraction(void);

s32 liquid_stream_update(LiquidStream *stream) {
    LiquidStreamState *state;
    LiquidStreamPoint *records;
    // RULE-EXCEPTION: compiler-deleted, the dead initialiser takes &records so uopt keeps records in its
    // stack home (0x190, reloaded at every use) and record live across the loop calls: the tail record
    // then shares s5 with the loop record as at 0x150DCD64-0x150DCDA0; without it the tail record is v0 (score 45)
    LiquidStreamPoint *record = (LiquidStreamPoint *)&records;
    f32 position[3];
    f32 velocity[3];
    s32 index;

    state = stream->state;
    records = stream->records;
    index = stream->nextPoint;
    while (index != stream->oldest) {
        index--;
        if (index < 0) {
            index = stream->capacity - 1;
        }
        record = records;
        record += index;
        record->speed += state->gravity * gFrameTimeStep;
        record->position.y += record->speed * gFrameTimeStep;
        if (record->position.y < state->impactY) {
            state->pendingTrails += state->trailRate;
            while (state->pendingTrails > 1.0f) {
                f32 speed;
                u8 yaw;
                u8 pitch;
                f32 yawCosine;
                f32 yawSine;
                f32 pitchCosine;
                f32 pitchSine;
                f32 radius;
                f32 horizontal;

                speed = random_fraction() * state->trailSpeedRange + state->trailSpeedBase;
                yaw = random_u32();
                yawCosine = effect_cos_byte(yaw);
                yawSine = effect_cos_byte((u8)(yaw - 0x40));
                pitch = (random_u32() % (u32)(state->trailPitchRange + 1)) + state->trailPitchBase;
                pitchCosine = effect_cos_byte(pitch);
                pitchSine = effect_cos_byte((u8)(pitch - 0x40));
                radius = random_fraction() * state->trailRadius;
                horizontal = speed * pitchCosine;
                position[0] = record->position.x + radius * yawSine;
                position[1] = state->impactY;
                position[2] = record->position.z + radius * yawCosine;
                velocity[0] = horizontal * yawSine;
                velocity[1] = -speed * pitchSine;
                velocity[2] = horizontal * yawCosine;
                liquid_trail_create(position, velocity,
                                    random_fraction() * state->trailGravityRange + state->trailGravityBase,
                                    state->trailLifetime,
                              (state->textureIndex == 0x18) ? 0x7D : 0xFF,
                              random_fraction() * state->trailWidthRange + state->trailWidthBase,
                              random_u32() % (u32)(state->trailCapacityRange + 1) + state->trailCapacityBase, 1,
                                         1.7f, 1.7f, 1,
                              (state->textureIndex == 0x18) ? 7 : 2, 0, 0x10, 0xF, 0, stream->eventKey, stream->group);
                state->pendingTrails -= 1.0f;
            }
            state->pendingSplashes += state->splashRate;
            if (state->pendingSplashes > 1.0f) {
                MovingEffectParams particle;
                f32 speed;
                u8 yaw;
                u8 pitch;
                f32 yawCosine;
                f32 yawSine;
                f32 pitchCosine;
                f32 pitchSine;
                f32 radius;
                s32 ok;

                particle.fx = 0;
                particle.fy = 0;
                particle.fz = 0;
                particle.red = 0xFF;
                particle.green = 0xFF;
                particle.blue = 0xFF;
                particle.env0 = 0;
                particle.env1 = 0;
                particle.env2 = 0;
                particle.alpha = 0xFF;
                particle.callback = state->splashCallback;
                particle.flags = 0x12;
                particle.frame = 0;
                ok = 1;
                particle.step = state->splashFrameStep;
                particle.source = state->splashTexture;
                particle.y = (s16)state->impactY;
                particle.lifetime = state->splashLifetime;
                do {
                    speed = random_fraction() * state->splashSpeedRange + state->splashSpeedBase;
                    yaw = random_u32();
                    yawCosine = effect_cos_byte(yaw);
                    yawSine = effect_cos_byte((u8)(yaw - 0x40));
                    pitch = (random_u32() % (u32)(state->splashPitchRange + 1)) + state->splashPitchBase;
                    pitchCosine = effect_cos_byte(pitch);
                    pitchSine = effect_cos_byte((u8)(pitch - 0x40));
                    radius = random_fraction() * state->splashRadius;
                    particle.x = (s16)(record->position.x + radius * yawSine);
                    particle.z = (s16)(record->position.z + radius * yawCosine);
                    particle.vx = (s16)(speed * pitchCosine * yawSine);
                    particle.vy = (s16)(-speed * pitchSine);
                    particle.vz = (s16)(speed * pitchCosine * yawCosine);
                    particle.gravity = (random_u32() % (u32)(state->splashGravityRange + 1)) + state->splashGravityBase;
                    particle.fade = (random_u32() % (u32)(state->splashFadeRange + 1)) + state->splashFadeBase;
                    particle.scaleX = particle.scaleY =
                        (s32)(random_fraction() * state->splashSizeRange + state->splashSizeBase);
                    if (moving_effect_create(&particle, 0, 0, -1, stream->eventKey, stream->group) == NULL) {
                        ok = 0;
                    }
                    state->pendingSplashes -= 1.0f;
                } while (state->pendingSplashes > 1.0f && ok != 0);
                while (state->pendingSplashes > 1.0f) {
                    state->pendingSplashes -= 1.0f;
                }
            }
            state->pendingMarks += state->markRate;
            if (state->pendingMarks > 1.0f) {
                f32 size;
                QuadEffectParams packet;
                s32 ok;

                ok = 1;
                packet.frame = 0;
                packet.frameSpeed = 0;
                packet.flags = 1;
                packet.timer = 0x64;
                packet.alpha = 0xFF;
                packet.intensity = 0xFF;
                packet.red = 0;
                packet.green = 0;
                packet.blue = 0;
                packet.colorAlpha = 0xFF;
                packet.unk_18 = 0x30001;
                do {
                    size = random_fraction() * state->markSizeRange + state->markSizeBase;
                    switch (random_u32() & 1) {
                    case 0:
                        packet.texture = 0x1D;
                        break;
                    case 1:
                        packet.texture = 0x1E;
                        break;
                    }
                    if (quad_effect_create_flat(&packet, 0, 5, 0, record->position.x, state->markY, record->position.z,
                                      size, size, random_u32() & 0xFF, (random_u32() & 1) + (random_u32() & 1), 0, 0xFF, 0) == NULL) {
                        ok = 0;
                    }
                    state->pendingMarks -= 1.0f;
                } while (state->pendingMarks > 1.0f && ok != 0);
                while (state->pendingMarks > 1.0f) {
                    state->pendingMarks -= 1.0f;
                }
            }
            while (index != stream->oldest) {
                stream->oldest++;
                if (stream->oldest == stream->capacity) {
                    stream->oldest = 0;
                }
                stream->count--;
            }
            records[stream->oldest].position.y = state->impactY;
        }
    }
    index = stream->oldest;
    records[index].alpha = 0;
    index++;
    if (index == stream->capacity) {
        index = 0;
    }
    record = records;
    record += index;
    index++;
    record->alpha = 0x3F;
    record++;
    if (index == stream->capacity) {
        index = 0;
        record = records;
    }
    record->alpha = 0x7F;
    index++;
    record++;
    if (index == stream->capacity) {
        record = records;
    }
    record->alpha = 0xBE;
    if (state->soundBase != 0) {
        s32 timer;

        timer = state->soundTimer;
        timer -= gFrameTicks;
        if (timer <= 0) {
            sound_play_with_pan((random_u32() % 10U) + state->soundBase, 0x7FFF, 0x40, 0, 0);
            timer = random_u32() & 0xC;
        }
        state->soundTimer = timer;
    }
    if (stream->count > 0) {
        stream->lightPosition = records[stream->oldest].position;
    } else {
        stream->lightPosition.x = 0.0f;
        stream->lightPosition.y = 0.0f;
        stream->lightPosition.z = 0.0f;
    }
    return 1;
}
