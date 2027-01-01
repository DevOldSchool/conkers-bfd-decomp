#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/weapons/slow_bullet.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
s32 bullet_trace_path(ShotPath *, ShotPath *, Vec3f *, Vec3f *, f32 *, f32, u8, Vec3f *,
                  Vec3f *, u8 *, u8, f32, void *, s8, u8, u8, s32, u8);
s32 vector_get_perpendiculars(void *, void *, void *);
void vector_to_yaw_pitch(void *, f32 *, f32 *);
s32 sound_play(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct SlowBulletState {
    ShotPath path;
    s32 unk_64;
    f32 timer;
    f32 speed;
    u8 flags;
    u8 unk_71[3];
    Vec3f widthAxis;
    Vec3f heightAxis;
    f32 unsampledDistance;
    f32 sampleAge;
    f32 sampleInterval;
    Vec3f samplePosition;
    Vec3f sampleStep;
    s8 filterIndex;
    u8 unk_B1[3];
} SlowBulletState;

void slow_bullet_create(Vec3f *origin, Vec3f *direction, s32 targetOrigin, Vec3f *targetDirection, u8 targetReady,
                        s32 sourcePath, f32 speed,
                   f32 inverseSpeed, f32 fallbackLife, u8 *owner, u8 traceWorld, u8 impactFlash, u8 testActors,
                       u8 testJoints,
                   s32 arg14, s8 filterIndex, s32 soundId, u8 checkWorld, u8 eventKey, s32 group) {
    SlowBulletState state;
    ModelEffectParams params;
    ModelEffect *result;
    Vec3f sourceDir;
    u8 useSource;
    Vec3f targetDir;
    u8 useTarget;

    useTarget = targetReady;
    useSource = 0;
    if (useTarget) {
        targetDir = *targetDirection;
    }
    state.flags = (impactFlash ? 1 : 0) | (testActors ? 2 : 0) | (testJoints ? 4 : 0);
    state.filterIndex = filterIndex;
    if (targetOrigin != 0 && targetDirection != NULL) {
        if (!useTarget) {
            if (vector_normalize(&targetDirection->x, &targetDir.x, NULL, NULL) == 0) {
                return;
            }
            useTarget = 1;
        }
    } else if (direction != NULL) {
        if (vector_normalize(&direction->x, &sourceDir.x, NULL, NULL) == 0) {
            return;
        }
        useSource = 1;
    }
    if (bullet_trace_path((ShotPath *)sourcePath, &state.path, origin,
                      useSource ? &sourceDir : NULL, &state.timer, inverseSpeed, traceWorld, (Vec3f *)targetOrigin,
                      useTarget ? &targetDir : NULL, &state.flags, 1, fallbackLife, owner,
                      filterIndex, testActors, testJoints, 0, checkWorld) == 0) {
        return;
    }
    if (vector_get_perpendiculars(&state.path.end, &state.widthAxis, &state.heightAxis) == 0) {
        return;
    }
    state.unk_64 = arg14;
    state.sampleAge = 0.0f;
    state.unsampledDistance = 0.0f;
    state.sampleInterval = 70.0f * inverseSpeed;
    state.samplePosition = *origin;
    state.sampleStep.x = state.path.end.x * 70.0f;
    state.sampleStep.y = state.path.end.y * 70.0f;
    state.sampleStep.z = state.path.end.z * 70.0f;
    state.speed = speed;
    state.flags |= state.path.dist > 150.0f ? 1 : 0;
    params.groundOffset = 1.0f;
    params.bounce = 1.0f;
    params.xzScale = params.yScale = 0.020000001f;
    vector_to_yaw_pitch(&state.path.end, &params.rotation.y, &params.rotation.x);
    params.scale.x = 1.0f;
    params.scale.y = 1.0f;
    params.scale.z = 1.0f;
    params.rotation.z = 0.0f;
    params.position = *origin;
    params.velocity.x = state.path.end.x * speed;
    params.velocity.y = state.path.end.y * speed;
    params.velocity.z = state.path.end.z * speed;
    params.rotationSpeed = gVectorZero;
    params.flags = 0x120;
    params.timer = 0x12C;
    params.modelIndex = 0x2F;
    params.callbackSet = 0;
    params.visibility = 0;
    params.alpha = 0xFF;
    params.updateCallback = 0x13;
    params.updateCallback2 = 0;
    params.groundCallback = 0;
    params.secondListCallback = 0;
    params.wallCallback = 0;
    params.expiredCallback = 0;
    params.impactCallback = 0;
    params.matrixCallback = 0;
    params.lightMode = 0;
    params.gravity = 0.0f;
    params.actor = (Actor *)owner;
    params.actorKey = owner[0x3B];
    params.fadeTime = 1;
    params.fadeRate = 0xFF;
    if (soundId != 0) {
        params.soundHandle = sound_play(soundId, 0x4650, -500, 0, -1,
                                                params.position.x, params.position.y,
                                                params.position.z, 1000, 2000);
    } else {
        params.soundHandle = 0;
    }
    result = model_effect_create_with_params(&params, 0, 0, 0, 0xB4, eventKey, group);
    if (result != NULL) {
        memcpy(result + 1, &state, 0xB4);
    }
}
typedef struct SlowBulletEffect {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x2B];
    Vec3f position;
    Vec3f velocity;
    u8 unk_50[0x2C];
    void *owner;
    u8 unk_80[8];
    s32 soundHandle;
    u8 unk_8C[0xE4];
    SlowBulletState state;
} SlowBulletEffect;
typedef struct SlowBulletTrailMotion {
    Vec3f widthAxis, heightAxis;
    f32 timeLeft, phase, phaseStep, baseSize, amplitude;
} SlowBulletTrailMotion;
typedef struct SlowBulletTrailBeam {
    u8 unk_0[0x110];
    SlowBulletTrailMotion motion;
} SlowBulletTrailBeam;
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void sound_update_pan(s32, s32, s32, s32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void bullet_damage_actor(Actor *, Actor *, Vec3f *, Vec3f *, ShotPath *, s32, Vec3f *, u8, s32);
void slow_bullet_create_impact_flash(void *arg0, u8 arg1, s32 arg2);

s32 slow_bullet_update(SlowBulletEffect *bullet) {
    Actor *owner;
    f32 dt;
    s8 alive;
    SlowBulletState *state;
    f32 intervals;
    s32 sound;
    // RULE-EXCEPTION: frame, the reference reserves homes at 0x198..0x19F that no instruction touches; without these sound-position copies the frame is 0x1B0 not 0x1B8 (score 66); dropping z or y,z scores 234
    s16 x, y, z;
    ShotPath hit;
    f32 stepDistance;

    alive = 1;
    owner = bullet->owner;
    state = &bullet->state;
    if (state->timer < gFrameTimeStep) {
        dt = state->timer;
    } else {
        dt = gFrameTimeStep;
    }
    sound = bullet->soundHandle;
    if (sound != 0) {
        x = bullet->position.x;
        y = bullet->position.y;
        z = bullet->position.z;
        sound_update_pan(sound & 0xFFFF, x, y, z);
    }
    stepDistance = state->speed * dt;
    if (state->flags & 2) {
        shot_cast_ray(owner, bullet->position.x, bullet->position.y, bullet->position.z,
                      state->path.end.x, state->path.end.y, state->path.end.z, &hit, stepDistance,
                      1, 0, !(state->flags & 4), state->filterIndex, 0, 0);
        if (hit.type >= 2) {
            bullet_damage_actor(hit.actor, owner, &hit.hit, &hit.point, &hit, 0x1A, &state->path.end,
                                bullet->eventKey, bullet->group);
            if (state->flags & 1) {
                slow_bullet_create_impact_flash(&hit.hit, bullet->eventKey, bullet->group);
            }
            alive = 0;
        }
    }
    bullet->position.x += bullet->velocity.x * dt;
    bullet->position.y += bullet->velocity.y * dt;
    bullet->position.z += bullet->velocity.z * dt;
    if (alive == 1) {
        state->timer -= gFrameTimeStep;
        if (state->timer <= 0.0f) {
            alive = 0;
            if (state->flags & 1) {
                slow_bullet_create_impact_flash(&bullet->position, bullet->eventKey, bullet->group);
            }
        }
    }
    {
        BeamEffectParams packet;

        state->unsampledDistance += stepDistance;
        state->sampleAge += dt;
        intervals = state->unsampledDistance * 0.014285714f;
        if (intervals > 1.0f) {
            SlowBulletTrailMotion motion;

            motion.widthAxis = state->widthAxis;
            motion.heightAxis = state->heightAxis;
            motion.baseSize = 8.318001f;
            motion.amplitude = 8.318001f;
            packet.texture = 0x7A;
            packet.callbackSet = 0;
            packet.modes = 0x4404;
            packet.timer = 0xA;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.red = 0xFF;
            packet.green = 0xFF;
            packet.blue = 0xFF;
            packet.colorAlpha = 0xFF;
            packet.width = 0.0f;
            packet.height = 0.0f;
            motion.phaseStep = 0.467f;
            packet.unk_28 = gVectorZero;
            packet.unk_34.x = 1.0f;
            packet.unk_34.y = 1.0f;
            packet.unk_34.z = 1.0f;
            packet.flags = 0xCC0008;
            packet.intensity = 0xFF;
            packet.unk_46 = 0;
            packet.unk_47 = 6;
            packet.visibility = 0;
            packet.viewMask = 0xFF;
            packet.groundMaterial = 0;
            do {
                SlowBulletTrailBeam *result;

                motion.phase = 4.712389f;
                motion.timeLeft = 27.0f - state->sampleAge;
                packet.position = state->samplePosition;
                packet.alpha = motion.timeLeft * 6.4814816f;
                result = beam_effect_create_with_colors(&packet, gBeamDefaultColors, 0x24, 0, 0, 0x21, 0, 0, 0, 0x2C,
                                             bullet->eventKey, bullet->group);
                if (result != NULL) {
                    memcpy(&result->motion, &motion, sizeof(motion));
                }
                state->unsampledDistance -= 70.0f;
                state->sampleAge -= state->sampleInterval;
                state->samplePosition.x += state->sampleStep.x;
                state->samplePosition.y += state->sampleStep.y;
                state->samplePosition.z += state->sampleStep.z;
                intervals -= 1.0f;
            } while (intervals > 1.0f);
        }
    }
    return alive;
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                     /* extern */

s32 slow_bullet_trail_update(u8 *beam) {
    f32 *state = (f32 *)((BeamEffect *)beam + 1);
    f32 size;

    ((BeamEffect *)beam)->alpha = (u32)(((f32 *)((BeamEffect *)beam + 1))[6] * 6.4814816f);
    size = state[9] + state[10] * sinf(state[7]);
    ((BeamEffect *)beam)->height = size;
    ((BeamEffect *)beam)->width = size;
    state[7] = math_wrap_two_pi(state[8] * gFrameTimeStep + state[7]);
    state[6] -= gFrameTimeStep;
    if (state[6] < 0.0f) {
        return 0;
    }
    return 1;
}
s32 beam_effect_build_axis_vertices(s32, s32, s32, s16);

void slow_bullet_trail_build_vertices(s32 beam, s16 viewport) {
    beam_effect_build_axis_vertices(beam, beam + 0x110, beam + 0x11C, viewport);
}
f32 random_fraction(void);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);

void slow_bullet_create_impact_flash(void *position, u8 eventKey, s32 group) {
    f32 extraAlpha;
    f32 durationFraction;

    durationFraction = random_fraction();
    extraAlpha = random_fraction() * 70.0f;
    model_effect_create_expanding(position, durationFraction * 3.0f + 9.0f, 0.511905f,
                  extraAlpha + 70.0f, 0.0f, eventKey, group);
    muzzle_flash_light_create(position, eventKey, group);
}
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct CutsceneBulletTrail {
    f32 *track;
    Vec3f samplePosition;
    f32 sampleAge;
} CutsceneBulletTrail;

void cutscene_create_slow_bullet(f32 *track, s16 duration, u8 eventKey, s32 group) {
    CutsceneBulletTrail state;
    ModelEffectParams params;
    ModelEffect *result;

    state.track = track;
    state.samplePosition.x = track[0];
    state.samplePosition.y = track[1];
    state.samplePosition.z = track[2];
    state.sampleAge = 0.0f;
    params.groundOffset = 1.0f;
    params.bounce = 1.0f;
    params.xzScale = 0.020000001f;
    params.yScale = 0.020000001f;
    params.rotation.x = track[3];
    params.rotation.y = track[4];
    params.rotation.z = track[5];
    params.scale.x = 1.0f;
    params.scale.y = 1.0f;
    params.scale.z = 1.0f;
    params.position.x = track[0];
    params.position.y = track[1];
    params.position.z = track[2];
    params.velocity.x = 0.0f;
    params.velocity.y = 0.0f;
    params.velocity.z = 0.0f;
    params.rotationSpeed = gVectorZero;
    params.gravity = 0.0f;
    params.flags = 0x980;
    params.timer = duration;
    params.modelIndex = 0x2F;
    params.callbackSet = 0;
    params.visibility = 0;
    params.alpha = 0xFF;
    params.updateCallback = 0x14;
    params.updateCallback2 = 0;
    params.groundCallback = 0;
    params.secondListCallback = 0;
    params.wallCallback = 0;
    params.expiredCallback = 0;
    params.impactCallback = 0;
    params.matrixCallback = 0;
    params.lightMode = 0;
    params.actor = 0;
    params.actorKey = 0;
    params.fadeTime = 1;
    params.fadeRate = 0xFF;
    params.soundHandle = 0;
    result = model_effect_create_with_params(&params, 3, 0xFF, 0, 0xB4, eventKey, group);
    if (result != 0) {
        memcpy(result + 1, &state, 0x14);
    }
}
typedef struct CutsceneBulletEffect {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 eventKey;
    u8 unk_D[0x13];
    Vec3f rotation;
    u8 unk_2C[0xC];
    Vec3f position;
    u8 unk_44[0x12C];
    CutsceneBulletTrail trail;
} CutsceneBulletEffect;

s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
s32 vector_get_perpendiculars(void *, void *, void *);

s32 cutscene_slow_bullet_update(CutsceneBulletEffect *bullet) {
    f32 stepX;
    Vec3f delta;

    bullet->position.x = bullet->trail.track[0];
    bullet->position.y = bullet->trail.track[1];
    bullet->position.z = bullet->trail.track[2];
    bullet->rotation.x = bullet->trail.track[3];
    bullet->rotation.y = bullet->trail.track[4];
    bullet->rotation.z = bullet->trail.track[5];
    {
        f32 length;
        f32 inverseLength;
        Vec3f normal;
        f32 intervals;
        f32 stepZ;
        f32 stepY;
        CutsceneBulletTrail *state;
        BeamEffectParams packet;

        state = &bullet->trail;
        delta.x = bullet->position.x - state->samplePosition.x;
        delta.y = bullet->position.y - state->samplePosition.y;
        delta.z = bullet->position.z - state->samplePosition.z;
        state->sampleAge += gFrameTimeStep;
        if (vector_normalize(&delta.x, &normal.x, &length, &inverseLength) != 0) {
            SlowBulletTrailMotion motion;

            stepX = normal.x * 20.0f;
            stepY = normal.y * 20.0f;
            stepZ = normal.z * 20.0f;
            intervals = length * 0.05f;
            if (intervals > 1.0f) {
                f32 interval;

                interval = state->sampleAge / intervals;
                vector_get_perpendiculars(&delta, &motion.widthAxis, &motion.heightAxis);
                packet.texture = 0x7A;
                packet.callbackSet = 0;
                packet.modes = 0x4404;
                packet.timer = 0xA;
                packet.frame = 0;
                packet.frameSpeed = 0;
                packet.red = 0xFF;
                packet.green = 0xFF;
                packet.blue = 0xFF;
                packet.colorAlpha = 0xFF;
                motion.phaseStep = 0.46300003f;
                motion.baseSize = 8.241f;
                packet.height = 0.0f;
                packet.width = 0.0f;
                motion.amplitude = 3.889f;
                packet.unk_28 = gVectorZero;
                packet.unk_34.x = 1.0f;
                packet.unk_34.y = 1.0f;
                packet.unk_34.z = 1.0f;
                packet.flags = 0xCC0008;
                packet.intensity = 0xFF;
                packet.unk_46 = 0;
                packet.unk_47 = 6;
                packet.visibility = 0;
                packet.viewMask = 0xFF;
                packet.groundMaterial = 0;
                do {
                    SlowBulletTrailBeam *spawned;

                    motion.phase = 4.712389f;
                    motion.timeLeft = 27.0f - state->sampleAge;
                    packet.position = state->samplePosition;
                    packet.alpha = motion.timeLeft * 6.4814816f;
                    spawned = beam_effect_create_with_colors(&packet, gBeamDefaultColors, 0x24, 0, 0, 0x21, 0, 0, 0,
                        0x2C, bullet->eventKey, bullet->group);
                    if (spawned != NULL) {
                        memcpy(&spawned->motion, &motion, sizeof(motion));
                    }
                    intervals -= 1.0f;
                    state->samplePosition.x += stepX;
                    state->samplePosition.y += stepY;
                    state->samplePosition.z += stepZ;
                    state->sampleAge -= interval;
                } while (intervals > 1.0f);
            }
        }
    }
    return 1;
}
