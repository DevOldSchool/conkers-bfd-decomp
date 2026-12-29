#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_124920.c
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

typedef struct Game78B4State {
    ShotPath path;
    s32 unk_64;
    f32 timer;
    f32 speed;
    u8 flags;
    u8 unk_71[3];
    Vec3f first;
    Vec3f second;
    f32 distance;
    f32 phase;
    f32 rate;
    Vec3f position;
    Vec3f step;
    s8 kind;
    u8 unk_B1[3];
} Game78B4State;

void slow_bullet_create(Vec3f *arg0, Vec3f *arg1, s32 arg2, Vec3f *arg3, u8 arg4, s32 arg5, f32 arg6,
                   f32 arg7, f32 arg8, u8 *arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13,
                   s32 arg14, s8 arg15, s32 arg16, u8 arg17, u8 arg18, s32 group) {
    Game78B4State state;
    ModelEffectParams params;
    ModelEffect *result;
    Vec3f sourceDir;
    u8 useSource;
    Vec3f targetDir;
    u8 useTarget;

    useTarget = arg4;
    useSource = 0;
    if (useTarget) {
        targetDir = *arg3;
    }
    state.flags = (arg11 ? 1 : 0) | (arg12 ? 2 : 0) | (arg13 ? 4 : 0);
    state.kind = arg15;
    if (arg2 != 0 && arg3 != NULL) {
        if (!useTarget) {
            if (vector_normalize(&arg3->x, &targetDir.x, NULL, NULL) == 0) {
                return;
            }
            useTarget = 1;
        }
    } else if (arg1 != NULL) {
        if (vector_normalize(&arg1->x, &sourceDir.x, NULL, NULL) == 0) {
            return;
        }
        useSource = 1;
    }
    if (bullet_trace_path((ShotPath *)arg5, &state.path, arg0,
                      useSource ? &sourceDir : NULL, &state.timer, arg7, arg10, (Vec3f *)arg2,
                      useTarget ? &targetDir : NULL, &state.flags, 1, arg8, arg9,
                      arg15, arg12, arg13, 0, arg17) == 0) {
        return;
    }
    if (vector_get_perpendiculars(&state.path.end, &state.first, &state.second) == 0) {
        return;
    }
    state.unk_64 = arg14;
    state.phase = 0.0f;
    state.distance = 0.0f;
    state.rate = 70.0f * arg7;
    state.position = *arg0;
    state.step.x = state.path.end.x * 70.0f;
    state.step.y = state.path.end.y * 70.0f;
    state.step.z = state.path.end.z * 70.0f;
    state.speed = arg6;
    state.flags |= state.path.dist > 150.0f ? 1 : 0;
    params.groundOffset = 1.0f;
    params.bounce = 1.0f;
    params.xzScale = params.yScale = 0.020000001f;
    vector_to_yaw_pitch(&state.path.end, &params.rotation.y, &params.rotation.x);
    params.scale.x = 1.0f;
    params.scale.y = 1.0f;
    params.scale.z = 1.0f;
    params.rotation.z = 0.0f;
    params.position = *arg0;
    params.velocity.x = state.path.end.x * arg6;
    params.velocity.y = state.path.end.y * arg6;
    params.velocity.z = state.path.end.z * arg6;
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
    params.actor = (Actor *)arg9;
    params.actorKey = arg9[0x3B];
    params.fadeTime = 1;
    params.fadeRate = 0xFF;
    if (arg16 != 0) {
        params.soundHandle = sound_play(arg16, 0x4650, -500, 0, -1,
                                                params.position.x, params.position.y,
                                                params.position.z, 1000, 2000);
    } else {
        params.soundHandle = 0;
    }
    result = model_effect_create_with_params(&params, 0, 0, 0, 0xB4, arg18, group);
    if (result != NULL) {
        memcpy(result + 1, &state, 0xB4);
    }
}
typedef struct Game78B4Actor {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 fieldC;
    u8 unk_D[0x2B];
    Vec3f position;
    Vec3f velocity;
    u8 unk_50[0x2C];
    void *owner;
    u8 unk_80[8];
    s32 sound;
    u8 unk_8C[0xE4];
    Game78B4State state;
} Game78B4Actor;
typedef struct GameF81BCMotion {
    Vec3f first, second;
    f32 phase, rate, amplitude, offset, scale;
} GameF81BCMotion;
typedef struct GameF81BCSpawned {
    u8 unk_0[0x110];
    GameF81BCMotion motion;
} GameF81BCSpawned;
void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void sound_update_pan(s32, s32, s32, s32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void bullet_damage_actor(void *, s32, void *, void *, void *, s32, s32, s32, s32);
void func_150F7F8C(void *arg0, u8 arg1, s32 arg2);

s32 func_150F78B4(Game78B4Actor *arg0) {
    void *owner;
    f32 dt;
    s8 alive;
    Game78B4State *state;
    f32 count;
    s32 sound;
    // RULE-EXCEPTION: frame, the reference reserves homes at 0x198..0x19F that no instruction touches; without these sound-position copies the frame is 0x1B0 not 0x1B8 (score 66); dropping z or y,z scores 234
    s16 x, y, z;
    ShotPath hit;
    f32 step;

    alive = 1;
    owner = arg0->owner;
    state = &arg0->state;
    if (state->timer < gFrameTimeStep) {
        dt = state->timer;
    } else {
        dt = gFrameTimeStep;
    }
    sound = arg0->sound;
    if (sound != 0) {
        x = arg0->position.x;
        y = arg0->position.y;
        z = arg0->position.z;
        sound_update_pan(sound & 0xFFFF, x, y, z);
    }
    step = state->speed * dt;
    if (state->flags & 2) {
        shot_cast_ray(owner, arg0->position.x, arg0->position.y, arg0->position.z,
                      state->path.end.x, state->path.end.y, state->path.end.z, &hit, step,
                      1, 0, !(state->flags & 4), state->kind, 0, 0);
        if (hit.type >= 2) {
            bullet_damage_actor(hit.actor, (s32)owner, &hit.hit, &hit.point, &hit, 0x1A, (s32)&state->path.end,
                          arg0->fieldC, arg0->group);
            if (state->flags & 1) {
                func_150F7F8C(&hit.hit, arg0->fieldC, arg0->group);
            }
            alive = 0;
        }
    }
    arg0->position.x += arg0->velocity.x * dt;
    arg0->position.y += arg0->velocity.y * dt;
    arg0->position.z += arg0->velocity.z * dt;
    if (alive == 1) {
        state->timer -= gFrameTimeStep;
        if (state->timer <= 0.0f) {
            alive = 0;
            if (state->flags & 1) {
                func_150F7F8C(&arg0->position, arg0->fieldC, arg0->group);
            }
        }
    }
    {
        BeamEffectParams packet;

        state->distance += step;
        state->phase += dt;
        count = state->distance * 0.014285714f;
        if (count > 1.0f) {
            GameF81BCMotion motion;

            motion.first = state->first;
            motion.second = state->second;
            motion.offset = 8.318001f;
            motion.scale = 8.318001f;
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
            motion.amplitude = 0.467f;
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
                GameF81BCSpawned *result;

                motion.rate = 4.712389f;
                motion.phase = 27.0f - state->phase;
                packet.position = state->position;
                packet.alpha = motion.phase * 6.4814816f;
                result = beam_effect_create_with_colors(&packet, gBeamDefaultColors, 0x24, 0, 0, 0x21, 0, 0, 0, 0x2C,
                                       arg0->fieldC, arg0->group);
                if (result != NULL) {
                    memcpy(&result->motion, &motion, sizeof(motion));
                }
                state->distance -= 70.0f;
                state->phase -= state->rate;
                state->position.x += state->step.x;
                state->position.y += state->step.y;
                state->position.z += state->step.z;
                count -= 1.0f;
            } while (count > 1.0f);
        }
    }
    return alive;
}
/* Call context: sinf: unique active project prototype */
f32 sinf(f32);
f32 math_wrap_two_pi(f32);                     /* extern */

s32 func_150F7E20(u8 *arg0) {
    f32 *state = (f32 *)((BeamEffect *)arg0 + 1);
    f32 value;

    ((BeamEffect *)arg0)->alpha = (u32)(((f32 *)((BeamEffect *)arg0 + 1))[6] * 6.4814816f);
    value = state[9] + state[10] * sinf(state[7]);
    ((BeamEffect *)arg0)->height = value;
    ((BeamEffect *)arg0)->width = value;
    state[7] = math_wrap_two_pi(state[8] * gFrameTimeStep + state[7]);
    state[6] -= gFrameTimeStep;
    if (state[6] < 0.0f) {
        return 0;
    }
    return 1;
}
s32 beam_effect_build_axis_vertices(s32, s32, s32, s16);

void func_150F7F58(s32 arg0, s16 arg1) {
    beam_effect_build_axis_vertices(arg0, arg0 + 0x110, arg0 + 0x11C, arg1);
}
f32 random_fraction(void);
void *model_effect_create_expanding(void *, f32, f32, f32, f32, u8, s32);

void func_150F7F8C(void *arg0, u8 arg1, s32 group) {
    f32 temp_fa0;
    f32 sp28;

    sp28 = random_fraction();
    temp_fa0 = random_fraction() * 70.0f;
    model_effect_create_expanding(arg0, sp28 * 3.0f + 9.0f, 0.511905f,
                  temp_fa0 + 70.0f, 0.0f, arg1, group);
    muzzle_flash_light_create(arg0, arg1, group);
}
void *model_effect_create_with_params(ModelEffectParams *, s32, s32, s32, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct GameF81BCTrail {
    f32 *source;
    Vec3f position;
    f32 remaining;
} GameF81BCTrail;

void func_150F802C(f32 *arg0, s16 arg1, u8 arg2, s32 group) {
    GameF81BCTrail state;
    ModelEffectParams params;
    ModelEffect *result;

    state.source = arg0;
    state.position.x = arg0[0];
    state.position.y = arg0[1];
    state.position.z = arg0[2];
    state.remaining = 0.0f;
    params.groundOffset = 1.0f;
    params.bounce = 1.0f;
    params.xzScale = 0.020000001f;
    params.yScale = 0.020000001f;
    params.rotation.x = arg0[3];
    params.rotation.y = arg0[4];
    params.rotation.z = arg0[5];
    params.scale.x = 1.0f;
    params.scale.y = 1.0f;
    params.scale.z = 1.0f;
    params.position.x = arg0[0];
    params.position.y = arg0[1];
    params.position.z = arg0[2];
    params.velocity.x = 0.0f;
    params.velocity.y = 0.0f;
    params.velocity.z = 0.0f;
    params.rotationSpeed = gVectorZero;
    params.gravity = 0.0f;
    params.flags = 0x980;
    params.timer = arg1;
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
    result = model_effect_create_with_params(&params, 3, 0xFF, 0, 0xB4, arg2, group);
    if (result != 0) {
        memcpy(result + 1, &state, 0x14);
    }
}
typedef struct GameF81BCOwner {
    u8 unk_0;
    u8 group;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[0x13];
    Vec3f unk_20;
    u8 unk_2C[0xC];
    Vec3f unk_38;
    u8 unk_44[0x12C];
    GameF81BCTrail trail;
} GameF81BCOwner;

s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
s32 vector_get_perpendiculars(void *, void *, void *);

s32 func_150F81BC(GameF81BCOwner *arg0) {
    f32 stepX;
    Vec3f delta;

    arg0->unk_38.x = arg0->trail.source[0];
    arg0->unk_38.y = arg0->trail.source[1];
    arg0->unk_38.z = arg0->trail.source[2];
    arg0->unk_20.x = arg0->trail.source[3];
    arg0->unk_20.y = arg0->trail.source[4];
    arg0->unk_20.z = arg0->trail.source[5];
    {
        f32 length;
        f32 inverseLength;
        Vec3f normal;
        f32 count;
        f32 stepZ;
        f32 stepY;
        GameF81BCTrail *state;
        BeamEffectParams packet;

        state = &arg0->trail;
        delta.x = arg0->unk_38.x - state->position.x;
        delta.y = arg0->unk_38.y - state->position.y;
        delta.z = arg0->unk_38.z - state->position.z;
        state->remaining += gFrameTimeStep;
        if (vector_normalize(&delta.x, &normal.x, &length, &inverseLength) != 0) {
            GameF81BCMotion motion;

            stepX = normal.x * 20.0f;
            stepY = normal.y * 20.0f;
            stepZ = normal.z * 20.0f;
            count = length * 0.05f;
            if (count > 1.0f) {
                f32 interval;

                interval = state->remaining / count;
                vector_get_perpendiculars(&delta, &motion.first, &motion.second);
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
                motion.amplitude = 0.46300003f;
                motion.offset = 8.241f;
                packet.height = 0.0f;
                packet.width = 0.0f;
                motion.scale = 3.889f;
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
                    GameF81BCSpawned *spawned;

                    motion.rate = 4.712389f;
                    motion.phase = 27.0f - state->remaining;
                    packet.position = state->position;
                    packet.alpha = motion.phase * 6.4814816f;
                    spawned = beam_effect_create_with_colors(&packet, gBeamDefaultColors, 0x24, 0, 0, 0x21, 0, 0, 0, 0x2C, arg0->unk_C, arg0->group);
                    if (spawned != NULL) {
                        memcpy(&spawned->motion, &motion, sizeof(motion));
                    }
                    count -= 1.0f;
                    state->position.x += stepX;
                    state->position.y += stepY;
                    state->position.z += stepZ;
                    state->remaining -= interval;
                } while (count > 1.0f);
            }
        }
    }
    return 1;
}
