#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/weapons/bullet_motion_and_hits.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

typedef struct {
    u8 pad0[0x3A0];
    f32 angle;
} Game1C2050Player;

typedef struct Game1C2050Owner {
    u8 pad0[0x318];
    Game1C2050Player *player;
} Game1C2050Owner;

void music_post_cue(u32, s32);
s32 sound_get_listener_volume_and_pan(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 material_get_kind(s32);
s32 sound_get_direction_pan(f32, f32, u32);

void bullet_post_hit_cue(Game1C2050Owner *arg0, Vec3f *arg1,
                    Vec3f *arg2, s32 arg3, f32 arg4) {
    s32 pan;
    s32 volume;
    f32 intensity;
    s32 direction;
    Game1C2050Player *player;

    if (arg0 != 0) {
        if (gMultiplayer != 0 || (player = arg0->player) == 0) {
            if (gSceneHeader->music.tracks[0].id == 0x24 || gSceneHeader->music.tracks[0].id == 0x13 || gSceneHeader->music.tracks[0].id == 0x4D || gSceneHeader->music.tracks[0].id == 0x85 || gSceneHeader->music.tracks[0].id == 0x93) {
                sound_get_listener_volume_and_pan((s32)arg1->x, (s32)arg1->y, (s32)arg1->z,
                    0x7FFF, 0x3E8, 0x64, &pan, &volume, 0);
                if ((u32)volume >= 0x1001U) {
                    volume = (u32)volume >> 7;
                    music_post_cue(8, (material_get_kind(arg3) + 1) | (volume << 8) | (pan << 16));
                }
            }
        } else {
            if (gSceneHeader->music.tracks[0].id == 0x24 || gSceneHeader->music.tracks[0].id == 0x13) {
                intensity = 255.0f - arg4 * 0.1f;
                if (intensity > 16.0f) {
                    direction = sound_get_direction_pan(arg2->x, arg2->z, (u32)(player->angle * 40.743664f));
                    music_post_cue(8, (material_get_kind(arg3) + 1) | ((s32)intensity << 8) | (direction << 16));
                }
            }
        }
    }
}
void *memcpy(void *, const void *, u32);
void *beam_effect_create_with_colors(BeamEffectParams *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
s32 bullet_trace_path(ShotPath *, ShotPath *, Vec3f *, Vec3f *, f32 *, f32, u8, Vec3f *,
                  Vec3f *, u8 *, u8, f32, void *, s8, u8, u8, s32, u8);
s32 shot_get_excluded_actors(void *, void *, void *, s8, s32);

/* The payload of the BeamEffect that bullet_create makes. */
typedef struct BulletState {
    u8 flags;
    u8 unk_1[3];
    Vec3f velocity;
    Vec3f accel;            // from the end of the tail to the point of the shot (bullet_write_vertices)
    Vec3f drift;            // what accel moves towards (bullet_update_drift)
    ShotPath path;     // what lies ahead: path.start is the start and path.end the direction
    f32 lifetime;           // bullet_update_range ends the effect when it is used up
    Actor *owner;
    u8 ownerId;
    u8 unk_95[3];
    f32 scale;
    s8 endCallback;             // row of gBulletEndCallbacks, -1 for none
    u8 unk_9D;
    u16 sound;
    u8 passSoundEnabled;
    u8 listener;
    u8 unk_A2[2];
    s32 hitFlags;
    s8 filterIndex;
    u8 unk_A9[3];
    s32 excludedActors;
} BulletState;       // size 0xB0

void bullet_update_drift(BeamEffect *, BulletState *, s32);
u8 bullet_test_actors(BeamEffect *, BulletState *, f32);
void bullet_move(BeamEffect *, BulletState *, f32);
s32 bullet_update_range(BeamEffect *, BulletState *, f32);

void *bullet_create(Vec3f *origin, Vec3f *direction, s32 targetOrigin, Vec3f *targetDirection, u8 targetNormalized,
                    void *sourcePath,
                    f32 scale, f32 inverseSpeed, f32 width, f32 height, f32 fallbackLife, u8 alpha, Actor *owner,
                    u8 traceWorld, u8 testActors, u8 testJoints, u8 soundChance, u8 arg17, u8 runEndCallback,
                        s8 endCallback,
                    s32 hitFlags, f32 initialTicks, u8 viewMask, s8 filterIndex, s32 extraSize, u8 eventKey,
                        s32 group) {
    BeamEffect *result;
    BeamEffectParams spawn;
    BulletState ext;
    Vec3f sourceDir;
    u8 useSource;
    Vec3f targetDir;
    u8 useTarget;
    s32 unused; /* extra named home in the original frame */
    void *from;
    Vec3f *dir;

    useSource = 0;
    useTarget = targetNormalized && targetDirection != NULL;
    if (useTarget) {
        targetDir = *targetDirection;
    }
    ext.flags = (arg17 ? 1 : 0) | (runEndCallback ? 2 : 0) | (testActors ? 4 : 0) | (testJoints ? 8 : 0);
    ext.excludedActors = 0;
    ext.filterIndex = filterIndex;
    ext.endCallback = endCallback;
    ext.hitFlags = hitFlags;
    ext.passSoundEnabled = (random_u32() & 0xFF) < soundChance ? 1 : 0;
    ext.sound = 0;
    ext.listener = 0;
    if (targetOrigin != 0 && targetDirection != NULL) {
        if (!useTarget) {
            if (vector_normalize(&targetDirection->x, &targetDir.x, NULL, NULL) != 0) {
                useTarget = 1;
            } else {
                return NULL;
            }
        }
        from = (void *)targetOrigin;
        dir = &targetDir;
    } else {
        if (direction != NULL) {
            if (vector_normalize(&direction->x, &sourceDir.x, NULL, NULL) != 0) {
                useSource = 1;
            } else {
                return NULL;
            }
        }
        from = origin;
        dir = &sourceDir;
    }
    ext.excludedActors = testActors ? shot_get_excluded_actors(from, dir, owner, filterIndex, 0) : -1;
    if (bullet_trace_path((ShotPath *)sourcePath, &ext.path, origin,
                      useSource ? &sourceDir : NULL, &ext.lifetime, inverseSpeed, traceWorld, (Vec3f *)targetOrigin,
                      useTarget ? &targetDir : NULL, &ext.flags, 3, fallbackLife, owner, filterIndex, testActors,
                          testJoints,
                      ext.excludedActors, 0) == 0) {
        return NULL;
    }
    ext.velocity.x = ext.path.end.x * scale;
    ext.velocity.y = ext.path.end.y * scale;
    ext.velocity.z = ext.path.end.z * scale;
    ext.accel.x = 0.0f;
    ext.accel.y = 0.0f;
    ext.accel.z = 0.0f;
    ext.drift.x = ext.path.end.x * height;
    ext.drift.y = ext.path.end.y * height;
    ext.drift.z = ext.path.end.z * height;
    ext.owner = owner;
    ext.ownerId = (owner != NULL) ? owner->unique_id : 0x63;
    spawn.texture = 0x41;
    ext.scale = scale;
    spawn.callbackSet = 4;
    spawn.modes = 0x4503;
    spawn.timer = 0x12C;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red = 0;
    spawn.green = 0;
    spawn.blue = 0;
    spawn.colorAlpha = 0xFF;
    spawn.alpha = alpha;
    spawn.intensity = 0xFF;
    spawn.height = height;
    spawn.width = width;
    spawn.position = *origin;
    spawn.unk_28.x = 0.0f;
    spawn.unk_28.y = 0.0f;
    spawn.unk_28.z = 0.0f;
    spawn.unk_34.x = 0.0f;
    spawn.unk_34.y = 0.0f;
    spawn.unk_34.z = 0.0f;
    spawn.flags = 0xC04C0008;
    spawn.unk_46 = 0;
    spawn.unk_47 = 0;
    spawn.viewMask = viewMask;
    result = beam_effect_create_with_colors(&spawn, (s32)gBeamDefaultColors, 0x16, 0, 0, 0x14, 0, 0, 0,
                                            extraSize + 0xB0, eventKey, group);
    if (result != NULL) {
        u8 failed;

        failed = 0;
        memcpy(result + 1, &ext, sizeof(ext));
        bullet_update_drift(result, (BulletState *)(result + 1), (s32)initialTicks);
        if (bullet_test_actors(result, (BulletState *)(result + 1), initialTicks) == 0) {
            failed = 1;
        }
        bullet_move(result, (BulletState *)(result + 1), initialTicks);
        if (bullet_update_range(result, (BulletState *)(result + 1), initialTicks) == 0) {
            failed = 1;
        }
        if (failed) {
            effect_destroy(result);
            return NULL;
        }
    }
    return result;
}
typedef struct {
    u16 sound, range;
} BulletPassSound;

s32 sound_get_attenuation(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);
s32 sound_is_playing(u16);
void sound_set_parameter(u16, s16, s32);
s32 sound_play_with_pan(s32, u16, u8, s16, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern BulletPassSound gBulletPassSounds[];

s8 bullet_update(BeamEffect *beam) {
    s8 success;
    BulletState *state;
    Camera *selected;
    s32 sound;
    u32 random;
    s32 index;
    f32 dx, dy, dz;
    f32 dot;
    f32 distance;
    s32 pan;
    s32 attenuation;

    state = (BulletState *)(beam + 1);
    success = 1;
    bullet_update_drift(beam, state, gFrameTicks);
    if (bullet_test_actors(beam, state, gFrameTimeStep) == 0) {
        success = 0;
    }
    bullet_move(beam, state, gFrameTimeStep);
    if (bullet_update_range(beam, state, gFrameTimeStep) == 0) {
        success = 0;
    }
    if (state->passSoundEnabled && success == 1) {
        sound = 0;
        selected = NULL;
        if (state->sound == 0) {
            random = random_u32();
            for (index = 0; index <= gViewLastIndex; index++) {
                selected = &gCameras[index];
                dx = selected->position.x - beam->position.x;
                dy = selected->position.y - beam->position.y;
                dz = selected->position.z - beam->position.z;
                dot = state->path.end.x * dx + dy * state->path.end.y + dz * state->path.end.z;
                if (dot < (f32)(u32)gBulletPassSounds[random & 7].range * state->scale &&
                    (f32)(gBulletPassSounds[random & 7].range - 10) * state->scale < dot) {
                    distance = sqrtf(dx * dx + dy * dy + dz * dz);
                    if (distance != 0.0f && distance < state->lifetime * state->scale) {
                        dot /= distance;
                        if (0.9f < dot) {
                            sound = gBulletPassSounds[random & 7].sound;
                            state->listener = index;
                            break;
                        }
                    }
                }
                selected = NULL;
            }
        } else {
            if (sound_is_playing(state->sound) != 0) {
                selected = &gCameras[state->listener];
            } else {
                state->passSoundEnabled = 0;
            }
        }
        if (selected != NULL) {
            pan = 0x40;
            sound_get_attenuation(beam->position.x - selected->position.x, beam->position.y - selected->position.y,
                          beam->position.z - selected->position.z, selected->viewYaw,
                          beam->position.x - selected->position.x, beam->position.y - selected->position.y,
                          beam->position.z - selected->position.z, 10000, 9999, &pan, &attenuation, NULL);
            if (sound != 0) {
                state->sound = sound_play_with_pan(sound, 0x6590, pan & 0x7F, 0, pan & 0x80);
            } else {
                sound_set_parameter(state->sound, 4, pan & 0x7F);
                sound_set_parameter(state->sound, 0x100, pan & 0x80);
            }
        }
    }
    return success;
}
void *memcpy(void *, const void *, u32);
Vec3f *camera_get_position(s32);
void double_buffer_get(void *, s16, s32, void **, u8 *);

typedef struct Game1C2AD0Vertex {
    s16 x, y, z, flag;
    u8 pad8[7];
    u8 alpha;
} Game1C2AD0Vertex;

void *bullet_write_vertices(BeamEffect *arg0, s16 arg1) {
    Vec3f start;
    Vec3f end;
    Vec3f delta;
    Vec3f normal;
    Vec3f midpoint;
    Vec3f offset;
    f32 lengthSquared;
    f32 scale;
    Game1C2AD0Vertex *vertices;
    void *base;
    BulletState *motion;
    u8 fresh;
    Vec3f *camera;

    double_buffer_get(arg0->vertexBuffers, arg1, 0x40, (void **)&vertices, &fresh);
    base = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            memcpy(arg0->vertexBuffers[arg1], arg0->templateVertices, 0x40);
            memcpy((Vtx *)arg0->vertexBuffers[arg1] + 4, arg0->templateVertices, 0x40);
        }
    } else {
        return NULL;
    }
    motion = (BulletState *)(arg0 + 1);
    camera = camera_get_position(arg1);
    start = arg0->position;
    end.x = arg0->position.x - motion->accel.x;
    end.y = arg0->position.y - motion->accel.y;
    end.z = arg0->position.z - motion->accel.z;
    delta.x = end.x - start.x;
    delta.y = end.y - start.y;
    delta.z = end.z - start.z;
    midpoint.x = delta.x * 0.5f + start.x - camera->x;
    midpoint.y = delta.y * 0.5f + start.y - camera->y;
    midpoint.z = delta.z * 0.5f + start.z - camera->z;
    normal.x = delta.y * midpoint.z - midpoint.y * delta.z;
    normal.y = delta.z * midpoint.x - midpoint.z * delta.x;
    normal.z = delta.x * midpoint.y - midpoint.x * delta.y;
    lengthSquared = normal.x * normal.x + normal.y * normal.y + normal.z * normal.z;
    if (lengthSquared == 0.0f) {
        offset.x = 0.0f;
        offset.y = 0.0f;
        offset.z = 0.0f;
    } else {
        scale = arg0->width / sqrtf(lengthSquared);
        offset.x = normal.x * scale;
        offset.y = normal.y * scale;
        offset.z = normal.z * scale;
    }
    vertices->x = (s32)(start.x - offset.x);
    vertices->y = (s32)(start.y - offset.y);
    vertices->z = (s32)(start.z - offset.z);
    vertices->alpha = arg0->alpha;
    vertices->flag = 0;
    vertices++;
    vertices->x = (s32)(end.x - offset.x);
    vertices->y = (s32)(end.y - offset.y);
    vertices->z = (s32)(end.z - offset.z);
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices++;
    vertices->alpha = 0;
    vertices->flag = 0;
    vertices->x = (s32)(end.x + offset.x);
    vertices->y = (s32)(end.y + offset.y);
    vertices->z = (s32)(end.z + offset.z);
    vertices++;
    vertices->x = (s32)(start.x + offset.x);
    vertices->y = (s32)(start.y + offset.y);
    vertices->z = (s32)(start.z + offset.z);
    vertices->alpha = arg0->alpha;
    vertices->flag = 0;
    return base;
}
s32 actor_is_other_active_actor(Actor *actor, Actor *excluded) {
    if (actor == excluded) {
        return 0;
    }
    if (actor->interaction_state == 0) {
        return 0;
    }
    if (actor->id == 0xFF) {
        return 0;
    }
    return 1;
}
s32 actor_is_other_active_player(Actor *actor, Actor *excluded) {
    if (actor == excluded) {
        return 0;
    }
    if (actor->interaction_state == 0) {
        return 0;
    }
    if (actor->id == 0xFF) {
        return 0;
    }
    if (actor->playerIndex == 0xFF) {
        return 0;
    }
    return 1;
}
void bullet_damage_actor(s32, s32, s32, s32, s32, s32, void *, s32, s32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void bullet_hit_actor(s32 actor, s32 arg1, BeamEffect *beam, s32 arg3, s32 arg4, s32 arg5) {
    bullet_damage_actor(actor, arg1, arg3, arg4, arg5, ((BulletState *)(beam + 1))->hitFlags,
                        &((BulletState *)(beam + 1))->path.end, beam->eventKey, beam->link.group);
}

s32 bullet_hole_create(f32, u8, void *, void *, s16, u8, u8, s32, u8, s32);
void colored_trail_emit(ColoredTrailEmission *, u8, s32);
f32 random_fraction();

void bullet_end_hit_world(BeamEffect *arg0) {
    BulletState *state;
    LightSettings light;
    s32 coordinates[3];

    state = (BulletState *)(arg0 + 1);
    bullet_hole_create(random_fraction() * 30.0f + 8.0f, 0xFF, state->path.surface, &state->path.hit,
                 (random_u32() % 46U) + 0x19, 1, 1, state->path.surfaceFlags,
                 arg0->eventKey, arg0->link.group);
    if (random_fraction() < 0.25300002f * gEffectViewScale) {
        light.flags = 3;
        light.updateCallback = -1;
        light.timer = (random_u32() % 7U) + 4;
        light.callbackSet = 0;
        coordinates[0] = (s32)state->path.hit.x;
        coordinates[1] = (s32)state->path.hit.y;
        coordinates[2] = (s32)state->path.hit.z;
        light_effect_create(&light, coordinates, (random_u32() % 9U) + 0xC,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg0->eventKey, arg0->link.group);
        {
            ColoredTrailEmission descriptor;

            descriptor.countBase = 5 >> gEffectViewShift;
            descriptor.countRange = 4 >> gEffectViewShift;
            descriptor.position = state->path.hit;
            descriptor.widthBase = 8.25f;
            descriptor.widthRange = 5.8599997f;
            descriptor.gravityBase = 0.0f;
            descriptor.gravityRange = 0.0f;
            descriptor.speedBase = 7.0f;
            descriptor.speedRange = 16.0f;
            descriptor.yawBase = 0;
            descriptor.yawRange = 0xFF;
            descriptor.pitchBase = -0x3D;
            descriptor.pitchRange = 0x50;
            descriptor.capacityBase = 3;
            descriptor.capacityRange = 1;
            descriptor.lifeBase = 0xC;
            descriptor.lifeRange = 0xA;
            descriptor.trailFlags = 1;
            descriptor.motionFlags = 4;
            descriptor.primMode = 2;
            descriptor.envMode = 3;
            descriptor.secondColorBase[0] = 0xFF;
            descriptor.secondColorBase[1] = 0xFF;
            descriptor.secondColorBase[2] = 0xFF;
            descriptor.secondColorBase[3] = 0xFF;
            descriptor.secondColorRange[0] = 0;
            descriptor.secondColorRange[1] = 0;
            descriptor.secondColorRange[2] = 0;
            descriptor.secondColorRange[3] = 0;
            descriptor.colorBase[0] = 0xFF;
            descriptor.colorBase[1] = 0xFF;
            descriptor.colorBase[2] = 0xFF;
            descriptor.colorBase[3] = 0xFF;
            descriptor.colorRange[0] = 0;
            descriptor.colorRange[1] = 0;
            descriptor.colorRange[2] = 0;
            descriptor.colorRange[3] = 0;
            descriptor.intensityBase = 0xFF;
            descriptor.intensityRange = 0;
            descriptor.renderMode = 3;
            descriptor.combineMode = 0x24;
            descriptor.geometrySet = 0x200005;
            descriptor.geometryClear = 0x60600;
            descriptor.fadeOutStart = 0xA;
            descriptor.fadeOutRate = 0x19;
            descriptor.widthDecayStart = 1;
            descriptor.widthDecayPaused = 0;
            descriptor.widthDecayFactor = 1.0f;
            descriptor.pointCallback = -1;
            descriptor.lengthCallback = 0;
            descriptor.unk_72 = -1;
            descriptor.unk_73 = -1;
            colored_trail_emit(&descriptor, arg0->eventKey, arg0->link.group);
        }
    }
}
void spark_burst_create(Vec3f *arg0, u8 arg1, s32 group) {
    ColoredTrailEmission descriptor;
    SpriteEffectParams spawn;
    LightSettings light;
    s32 coordinates[3];

    descriptor.countBase = 5;
    descriptor.countRange = 7;
    descriptor.position = *arg0;
    descriptor.widthBase = 3.07f;
    descriptor.widthRange = 6.2f;
    descriptor.gravityBase = -0.96900004f;
    descriptor.gravityRange = 0.71800005f;
    descriptor.speedBase = 15.0f;
    descriptor.speedRange = 30.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x50;
    descriptor.capacityBase = 3;
    descriptor.capacityRange = 1;
    descriptor.lifeBase = 0x14;
    descriptor.lifeRange = 0xF;
    descriptor.trailFlags = 1;
    descriptor.motionFlags = 4;
    descriptor.primMode = 2;
    descriptor.envMode = 3;
    descriptor.secondColorBase[0] = 0xFF;
    descriptor.secondColorBase[1] = 0xFF;
    descriptor.secondColorBase[2] = 0xFF;
    descriptor.secondColorBase[3] = 0xFF;
    descriptor.secondColorRange[0] = 0;
    descriptor.secondColorRange[1] = 0;
    descriptor.secondColorRange[2] = 0;
    descriptor.secondColorRange[3] = 0;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xFF;
    descriptor.colorBase[2] = 0xFF;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0;
    descriptor.colorRange[2] = 0;
    descriptor.colorRange[3] = 0;
    descriptor.intensityBase = 0xFF;
    descriptor.intensityRange = 0;
    descriptor.renderMode = 3;
    descriptor.combineMode = 0x24;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x60600;
    descriptor.fadeOutStart = 8;
    descriptor.fadeOutRate = 0x1F;
    descriptor.widthDecayStart = 1;
    descriptor.widthDecayPaused = 0;
    descriptor.widthDecayFactor = 1.0f;
    descriptor.pointCallback = -1;
    descriptor.lengthCallback = 0;
    descriptor.unk_72 = -1;
    descriptor.unk_73 = -1;
    colored_trail_emit(&descriptor, arg1, group);
    spawn.texture = 0x2B;
    spawn.modes = 0x4403;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0x20000;
    spawn.timer = (random_u32() % 7U) + 6;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red = 0xFF;
    spawn.green = 0xFF;
    spawn.blue = 0xFF;
    spawn.colorAlpha = 0xFF;
    spawn.red2 = 0xFF;
    spawn.green2 = 0xFF;
    spawn.blue2 = 0xFF;
    spawn.alpha = 0xFF;
    spawn.intensity = 0xFF;
    spawn.halfWidth = spawn.halfHeight = random_fraction() * 196.0f + 106.0f;
    spawn.position = *arg0;
    spawn.fadeTime = 3;
    spawn.fadeRate = 0x55;
    spawn.resizeTime = 1;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    spawn.gravity = 0.0f;
    spawn.resizeRate = 1.0f;
    spawn.flags = 1 | ((random_u32() & 1) ? 0x40 : 0) | ((random_u32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.primMode = 6;
    spawn.envMode = 6;
    spawn.updateCallback = -1;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 4;
    sprite_effect_create_with_ground(&spawn, 1, 0, 0, arg1, group);
    light.flags = 3;
    light.updateCallback = -1;
    light.timer = (random_u32() % 7U) + 6;
    light.callbackSet = 0;
    coordinates[0] = (s32)arg0->x;
    coordinates[1] = (s32)arg0->y;
    coordinates[2] = (s32)arg0->z;
    light_effect_create(&light, coordinates, (random_u32() & 1) + 5,
                 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, group);
}
void spark_burst_small_create(Vec3f *arg0, u8 arg1, s32 group) {
    ColoredTrailEmission descriptor;
    SpriteEffectParams spawn;
    LightSettings light;
    s32 coordinates[3];

    descriptor.countBase = 8;
    descriptor.countRange = 6;
    descriptor.position = *arg0;
    descriptor.widthBase = 2.6f;
    descriptor.widthRange = 2.1699998f;
    descriptor.gravityBase = -0.96900004f;
    descriptor.gravityRange = 0.71800005f;
    descriptor.speedBase = 10.0f;
    descriptor.speedRange = 8.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x50;
    descriptor.capacityBase = 3;
    descriptor.capacityRange = 0;
    descriptor.lifeBase = 0xF;
    descriptor.lifeRange = 0xA;
    descriptor.trailFlags = 1;
    descriptor.motionFlags = 4;
    descriptor.primMode = 2;
    descriptor.envMode = 3;
    descriptor.secondColorBase[0] = 0xFF;
    descriptor.secondColorBase[1] = 0xFF;
    descriptor.secondColorBase[2] = 0xFF;
    descriptor.secondColorBase[3] = 0xFF;
    descriptor.secondColorRange[0] = 0;
    descriptor.secondColorRange[1] = 0;
    descriptor.secondColorRange[2] = 0;
    descriptor.secondColorRange[3] = 0;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xFF;
    descriptor.colorBase[2] = 0xFF;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0;
    descriptor.colorRange[2] = 0;
    descriptor.colorRange[3] = 0;
    descriptor.intensityBase = 0xFF;
    descriptor.intensityRange = 0;
    descriptor.renderMode = 3;
    descriptor.combineMode = 0x24;
    descriptor.geometrySet = 0x200005;
    descriptor.geometryClear = 0x60600;
    descriptor.fadeOutStart = 8;
    descriptor.fadeOutRate = 0x1F;
    descriptor.widthDecayStart = 1;
    descriptor.widthDecayPaused = 0;
    descriptor.widthDecayFactor = 1.0f;
    descriptor.pointCallback = -1;
    descriptor.lengthCallback = 0;
    descriptor.unk_72 = -1;
    descriptor.unk_73 = -1;
    colored_trail_emit(&descriptor, arg1, group);
    spawn.texture = 0x2B;
    spawn.modes = 0x4403;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0x20000;
    spawn.timer = (random_u32() % 5U) + 4;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.red = 0xFF;
    spawn.green = 0xFF;
    spawn.blue = 0xFF;
    spawn.colorAlpha = 0xFF;
    spawn.red2 = 0xFF;
    spawn.green2 = 0xFF;
    spawn.blue2 = 0xFF;
    spawn.alpha = 0xFF;
    spawn.intensity = 0xFF;
    spawn.halfWidth = spawn.halfHeight = random_fraction() * 60.0f + 80.0f;
    spawn.position = *arg0;
    spawn.fadeTime = 2;
    spawn.fadeRate = 0x7F;
    spawn.resizeTime = 1;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    spawn.gravity = 0.0f;
    spawn.resizeRate = 1.0f;
    spawn.flags = 1 | ((random_u32() & 1) ? 0x40 : 0) | ((random_u32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.primMode = 6;
    spawn.envMode = 6;
    spawn.updateCallback = -1;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 4;
    sprite_effect_create_with_ground(&spawn, 1, 0, 0, arg1, group);
    light.flags = 3;
    light.updateCallback = -1;
    light.timer = (random_u32() % 7U) + 6;
    light.callbackSet = 0;
    coordinates[0] = (s32)arg0->x;
    coordinates[1] = (s32)arg0->y;
    coordinates[2] = (s32)arg0->z;
    light_effect_create(&light, coordinates, (random_u32() & 1) + 5,
                 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, group);
}
typedef struct BulletImpactBurst {
    s16 countBase, countRange;
    u8 texture, unk_5;
    u16 modes;
    s32 geometrySet, geometryClear;
    s16 lifeBase, lifeRange;
    s32 frameSpeedBase, frameSpeedRange;
    u8 red, green, blue, colorAlpha, red2;
    u8 green2, blue2, alphaBase, alphaRange, intensity;
    s16 fadeTime, fadeRate, unk_2A;
    f32 unk_2C, sizeBase, sizeRange;
    Vec3f position;
    s16 yawBase, pitchBase, yawRange, pitchRange;
    f32 speedBase, speedRange, gravityBase, gravityRange;
    u32 spriteFlags;
    s8 updateCallback, expiredCallback;
    u8 unk_62, unk_63, spawnKind;
    u8 unk_65[3];
    f32 extra;
} BulletImpactBurst;

void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
void sprite_effect_emit(BulletImpactBurst *, u8, u8, s32);

void bullet_create_surface_effects(BeamEffect *bullet, f32 quadChance, f32 beamChance, f32 burstChance,
                                   f32 lightChance, u8 quadMask, u8 burstMask, u8 beamMask) {
    BulletState *state;
    s32 material;
    s32 preset;

    state = (BulletState *)(bullet + 1);
    material = state->path.surfaceFlags & 0x1F;
    if (gLevel == LEVEL_WMP_BEACH || gLevel == LEVEL_WMP_BEACH_WAR) {
        switch (material) {
        case 1:
            preset = 3;
            break;
        case 0: // RULE-EXCEPTION: redundant case label, the reference tests material 0 before default (0x151C3B50 beqz $v0); without it scores 1210
        case 5: // RULE-EXCEPTION: redundant case label, the reference tests material 5 before default (0x151C3B60 addiu $at,$zero,0x5; 0x151C3B64 beql $v0,$at); without it scores 1205
        default:
            preset = 4;
            break;
        }
    } else if (material == 0xB && gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
        preset = 1;
    } else if ((material == 1 || material == 0xA) && gLevel == LEVEL_W2_TANK_FACTORY) {
        preset = 2;
    } else if (gLevel == LEVEL_WMP_TUNNELS) {
        preset = 3;
    } else if (gLevel == LEVEL_W1_BEE_CAVERN) {
        preset = 5;
    } else {
        preset = 0;
        quadChance = 0.0f;
        beamChance = 0.0f;
        burstChance = 0.0f;
    }
    if (random_fraction() < quadChance) {
        QuadEffectParams effect;
        f32 scale;
        const s32 kinds[6] = { 0x6F, 0x6F, 0x70, 0x70, 0x4F, 0x76 };
        u8 isLarge;

        scale = random_fraction() * 15.0f + 15.0f;
        effect.texture = kinds[preset];
        effect.callbackSet = 0;
        effect.flags = (gMultiplayer ? 0x20000 : 0) | 0xBF01;
        effect.timer = (random_u32() % 61U) + 0x3C;
        effect.frame = 0;
        effect.frameSpeed = 0;
        effect.alpha = (random_u32() % 56U) + 0xC8;
        isLarge = (preset == 4);
        effect.intensity = 0xFF;
        effect.red = 0;
        effect.green = 0;
        effect.blue = 0;
        effect.colorAlpha = 0xFF;
        effect.unk_18 = ((isLarge ? 0x48 : 0x3B) << 16) + 2;
        effect.unk_16 = 0;
        effect.unk_17 = isLarge ? 6 : 7;
        effect.viewMask = quadMask;
        effect.fadeTime = 0x20;
        effect.fadeRate = 7;
        quad_effect_create_on_triangle_with_lights(&effect, 0, 0, (s32)state->path.surface,
                      state->path.hit.x, state->path.hit.y, state->path.hit.z,
                      scale, scale, random_u32() & 0xFF, 0, 0, 0, 0, bullet->eventKey, bullet->link.group);
    }
    if (random_fraction() < beamChance) {
        BeamEffectParams spawn;
        const s32 kinds[6] = { 0x6D, 0x6D, 0x6E, 0x6E, 0x6D, 0x6D };

        spawn.texture = kinds[preset];
        spawn.callbackSet = 0;
        spawn.modes = 0x3B03;
        spawn.timer = (random_u32() % 6U) + 0xD;
        spawn.frame = 0;
        spawn.frameSpeed = 0;
        spawn.red = 0xFF;
        spawn.green = 0xFF;
        spawn.blue = 0xFF;
        spawn.colorAlpha = 0xFF;
        spawn.width = random_fraction() * 5.0f + 7.0f;
        spawn.height = random_fraction() * 40.0f + 10.0f;
        spawn.position = state->path.hit;
        spawn.unk_28.x = state->path.hit.x - state->path.end.x;
        spawn.unk_28.y = state->path.hit.y - state->path.end.y;
        spawn.unk_28.z = state->path.hit.z - state->path.end.z;
        spawn.unk_34.x = 1.27f;
        spawn.unk_34.y = 1.0f;
        spawn.unk_34.z = 56.82f;
        spawn.flags = (gMultiplayer ? 0x40000000 : 0) | 0x08DC0009;
        spawn.alpha = (random_u32() % 76U) + 0xB4;
        spawn.intensity = 0xFF;
        spawn.unk_46 = 0;
        spawn.unk_47 = 7;
        spawn.visibility = 0;
        spawn.viewMask = beamMask;
        spawn.fadeTime = 8;
        spawn.fadeRate = 0x1F;
        beam_effect_create_with_colors(&spawn, (s32)gBeamDefaultColors, 0x22, 0, 0, 0x1C, 2, 0, 0, 0,
                                       bullet->eventKey, bullet->link.group);
    }
    if (random_fraction() < burstChance) {
        BulletImpactBurst burst;
        const u8 bodyColors[6][3] = {
            { 0xB7, 0x77, 0x34 }, { 0xB7, 0x77, 0x34 }, { 0xAA, 0x52, 0x1E },
            { 0xAA, 0x52, 0x1E }, { 0x98, 0x92, 0x79 }, { 0xFF, 0xC0, 0x00 },
        };
        const u8 fadeColors[6][3] = {
            { 0x5C, 0x30, 0x00 }, { 0x5C, 0x30, 0x00 }, { 0x00, 0x00, 0x00 },
            { 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00 }, { 0x8D, 0x8D, 0x00 },
        };

        burst.countBase = 5;
        burst.countRange = 0xF;
        burst.texture = 0x6C;
        burst.modes = 0x5103;
        burst.geometrySet = 0x200005;
        burst.geometryClear = 0;
        burst.lifeBase = 0x14;
        burst.lifeRange = 0xF;
        burst.frameSpeedBase = 0;
        burst.frameSpeedRange = 0;
        burst.colorAlpha = 0xFF;
        burst.red = bodyColors[preset][0];
        burst.green = bodyColors[preset][1];
        burst.blue = bodyColors[preset][2];
        burst.red2 = fadeColors[preset][0];
        burst.green2 = fadeColors[preset][1];
        burst.blue2 = fadeColors[preset][2];
        burst.alphaBase = 0xE6;
        burst.alphaRange = 0x14;
        burst.intensity = 0xFF;
        burst.fadeTime = 0x19;
        burst.fadeRate = 0xA;
        burst.unk_2A = 0x1E;
        burst.unk_2C = 1.05f;
        burst.sizeBase = 60.0f;
        burst.sizeRange = 65.0f;
        burst.position = state->path.hit;
        burst.yawBase = 0;
        burst.pitchBase = -0x28;
        burst.yawRange = 0xFF;
        burst.pitchRange = 0x28;
        burst.speedBase = 9.0f;
        burst.speedRange = 17.0f;
        burst.gravityBase = 0.008f;
        burst.gravityRange = 0.261f;
        burst.spriteFlags = (gMultiplayer ? 0x800000 : 0) | 0x40E07;
        burst.updateCallback = 0x10;
        burst.expiredCallback = -1;
        burst.unk_62 = 8;
        burst.unk_63 = 6;
        burst.spawnKind = 1;
        burst.extra = 0.870207f;
        sprite_effect_emit(&burst, burstMask, bullet->eventKey, bullet->link.group);
    }
    if (random_fraction() < lightChance) {
        LightSettings light;
        s32 coordinates[3];
        const u8 colors[2][3] = { { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xA7, 0xA7 } };
        u8 choice;

        light.flags = 3;
        light.updateCallback = -1;
        light.timer = (random_u32() % 6U) + 3;
        light.callbackSet = 0;
        coordinates[0] = (s32)state->path.hit.x;
        coordinates[1] = (s32)state->path.hit.y;
        coordinates[2] = (s32)state->path.hit.z;
        choice = random_u32() & 1;
        light_effect_create(&light, coordinates, (random_u32() % 6U) + 0xA,
                      colors[choice][0], colors[choice][1], colors[choice][2], 0xFF, 0, 0,
                      bullet->eventKey, bullet->link.group);
    }
}

void bullet_update_drift(BeamEffect *beam, BulletState *state, s32 ticks) {
    while (ticks > 0) {
        ticks--;
        state->accel.x += (state->drift.x - state->accel.x) * 0.228659f;
        state->accel.y += (state->drift.y - state->accel.y) * 0.228659f;
        state->accel.z += (state->drift.z - state->accel.z) * 0.228659f;
    }
}
// RULE-EXCEPTION: copy, ext has a home in the frame of 0xE0 bytes (0x151C43E0 addiu $sp,$sp,-0xE0); with arg1 alone it is 0xD8
u8 bullet_test_actors(BeamEffect *beam, BulletState *state, f32 elapsed) {
    u8 result;
    Actor *object;
    BulletState *ext = state;
    u8 flags;
    f32 limit;
    f32 amount;
    ShotPath hit;

    result = 1;
    object = ext->owner;
    flags = ext->flags;
    if (flags & 4) {
        limit = ext->lifetime;
        if (limit < elapsed) {
            amount = ext->scale * limit;
        } else {
            amount = ext->scale * elapsed;
        }
        if (amount != 0.0f) {
            Vec3f *pos = &beam->position;
            Vec3f *dir = &ext->path.end;

            shot_cast_ray(object, pos->x, pos->y,
                          pos->z, dir->x, dir->y,
                          dir->z, &hit, amount, 1, 0, !(ext->flags & 8),
                          ext->filterIndex, 0, ext->excludedActors);
            if (hit.type >= 2) {
                bullet_hit_actor((s32)hit.actor, (s32)object, beam, (s32)&hit.hit, (s32)&hit.point, (s32)&hit);
                result = 0;
            }
        }
    }
    return result;
}
void bullet_move(BeamEffect *beam, BulletState *state, f32 elapsed) {
    beam->position.x += state->velocity.x * elapsed;
    beam->position.y += state->velocity.y * elapsed;
    beam->position.z += state->velocity.z * elapsed;
}
typedef void (*BulletEndCallback)(s32);

s32 bullet_update_range(BeamEffect *beam, BulletState *state, f32 elapsed) {
    PlacedObject *object;
    s32 active;
    s8 callback;

    active = 1;
    state->lifetime -= elapsed;
    if (state->lifetime <= 0.0f) {
        if ((gBulletHitObjectCallback != 0) && (state->flags & 1)) {
            object = state->path.placedObject;
            if (object != NULL) {
                gBulletHitObjectCallback(&state->path.hit, object - gPlacedObjects);
            }
        }
        if (state->flags & 2) {
            callback = state->endCallback;
            if (callback != -1) {
                gBulletEndCallbacks[callback]((s32)beam);
            }
        }
        active = 0;
    }
    return active;
}
typedef struct Game1EF500TimedEmitter {
    s16 *position;
    s32 timer;
    s32 minimumDelay;
    s32 delayRange;
    s16 minimumLife;
    s16 lifeRange;
    f32 base;
    f32 jitter;
    f32 field1C;
    f32 field20;
    f32 spread;
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 field34;
} Game1EF500TimedEmitter;

typedef struct Game1EF500TimedOwner {
    u8 pad0;
    u8 category;
    u8 pad2[0xA];
    u8 group;
    u8 padD[0x1B];
    Game1EF500TimedEmitter emitter;
} Game1EF500TimedOwner;

void bullet_sweep_emitter_update(Game1EF500TimedOwner *arg0) {
    u8 *object;
    f32 values[17];
    Game1EF500TimedEmitter *emitter;

    emitter = &arg0->emitter;
    arg0->emitter.timer -= (u32)gFrameTicks;
    if (arg0->emitter.timer < 0) {
        values[0] = emitter->field1C;
        values[1] = emitter->field20;
        values[2] = random_fraction() * emitter->spread;
        values[3] = random_fraction() * emitter->spread;
        values[4] = random_fraction() * 6.2831855f;
        values[5] = random_fraction() * 6.2831855f;
        values[6] = emitter->field28;
        values[7] = emitter->field28;
        values[8] = 0.0f;
        values[9] = random_fraction() * emitter->jitter + emitter->base;
        values[10] = 0.0f;
        values[11] = emitter->position[0];
        values[12] = emitter->position[1];
        values[13] = emitter->position[2];
        values[14] = emitter->field2C;
        values[15] = emitter->field30;
        values[16] = emitter->field34;
        object = timer_callback_object_create((s16)((random_u32() % (u32)(emitter->lifeRange + 1)) + emitter->minimumLife),
                               -1, 0x2B, -1, 1, 0, 0x44, arg0->group, arg0->category);
        if (object != 0) {
            memcpy(object + 0x28, values, 0x44);
        }
        emitter->timer = (random_u32() % ((u32)emitter->delayRange + 1)) + emitter->minimumDelay;
    }
}

/*
 * This unit's complete .data section, 0x8008FBD0-0x8008FC08 plus end-of-object
 * padding to 0x8008FC10: the done callback table and eight sound/range pairs.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*gBulletEndCallbacks[])(s32) = {
    (BulletEndCallback)bullet_end_hit_world,
    (BulletEndCallback)bullet_end_area_attack,
    (BulletEndCallback)bullet_end_sweep_impact,
    (BulletEndCallback)bullet_end_full_impact,
    (BulletEndCallback)bullet_end_impact_except_owner_view,
    (BulletEndCallback)bullet_end_hole_and_fragments,
};
BulletPassSound gBulletPassSounds[] = {
    { 0x327, 40 }, { 0x328, 30 }, { 0x329, 60 }, { 0x32A, 20 },
    { 0x32B, 15 }, { 0x320, 5 }, { 0x321, 5 }, { 0x322, 5 },
};
