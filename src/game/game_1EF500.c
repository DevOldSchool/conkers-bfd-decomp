#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_1EF500.c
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
s32 bullet_trace_path(Game1F1F60Hit *, Game1F1F60Hit *, Vec3f *, Vec3f *, f32 *, f32, u8, Vec3f *,
                  Vec3f *, u8 *, u8, f32, void *, s8, u8, u8, s32, u8);
s32 shot_get_excluded_actors(void *, void *, void *, s8, s32);

/* The payload of the BeamEffect that bullet_create makes. */
typedef struct Game1EF500TrailExt {
    u8 flags;
    u8 pad1[3];
    Vec3f velocity;
    Vec3f accel;            // from the end of the tail to the point of the shot (bullet_write_vertices)
    Vec3f drift;            // what accel moves towards (bullet_update_drift)
    Game1F1F60Hit path;     // what lies ahead: path.start is the start and path.end the direction
    f32 lifetime;           // bullet_update_range ends the effect when it is used up
    Actor *owner;
    u8 ownerId;
    u8 pad95[3];
    f32 scale;
    s8 field9C;             // row of gBulletEndCallbacks, -1 for none
    u8 pad9D;
    u16 sound;
    u8 enabled;
    u8 listener;
    u8 padA2[2];
    s32 fieldA4;
    s8 fieldA8;
    u8 padA9[3];
    s32 handle;
} Game1EF500TrailExt;       // size 0xB0

void bullet_update_drift(BeamEffect *, Game1EF500TrailExt *, s32);
u8 bullet_test_actors(BeamEffect *, Game1EF500TrailExt *, f32);
void bullet_move(BeamEffect *, Game1EF500TrailExt *, f32);
s32 bullet_update_range(BeamEffect *, Game1EF500TrailExt *, f32);

void *bullet_create(Vec3f *arg0, Vec3f *arg1, s32 arg2, Vec3f *arg3, u8 arg4, void *sourcePath,
                    f32 scale, f32 arg7, f32 width, f32 height, f32 arg10, u8 alpha, Actor *owner,
                    u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17, u8 arg18, s8 arg19,
                    s32 arg20, f32 arg21, u8 viewMask, s8 arg23, s32 arg24, u8 arg25, s32 group) {
    BeamEffect *result;
    BeamEffectParams spawn;
    Game1EF500TrailExt ext;
    Vec3f sourceDir;
    u8 useSource;
    Vec3f targetDir;
    u8 useTarget;
    s32 unused; /* extra named home in the original frame */
    void *from;
    Vec3f *dir;

    useSource = 0;
    useTarget = arg4 && arg3 != NULL;
    if (useTarget) {
        targetDir = *arg3;
    }
    ext.flags = (arg17 ? 1 : 0) | (arg18 ? 2 : 0) | (arg14 ? 4 : 0) | (arg15 ? 8 : 0);
    ext.handle = 0;
    ext.fieldA8 = arg23;
    ext.field9C = arg19;
    ext.fieldA4 = arg20;
    ext.enabled = (random_u32() & 0xFF) < arg16 ? 1 : 0;
    ext.sound = 0;
    ext.listener = 0;
    if (arg2 != 0 && arg3 != NULL) {
        if (!useTarget) {
            if (vector_normalize(&arg3->x, &targetDir.x, NULL, NULL) != 0) {
                useTarget = 1;
            } else {
                return NULL;
            }
        }
        from = (void *)arg2;
        dir = &targetDir;
    } else {
        if (arg1 != NULL) {
            if (vector_normalize(&arg1->x, &sourceDir.x, NULL, NULL) != 0) {
                useSource = 1;
            } else {
                return NULL;
            }
        }
        from = arg0;
        dir = &sourceDir;
    }
    ext.handle = arg14 ? shot_get_excluded_actors(from, dir, owner, arg23, 0) : -1;
    if (bullet_trace_path((Game1F1F60Hit *)sourcePath, &ext.path, arg0,
                      useSource ? &sourceDir : NULL, &ext.lifetime, arg7, arg13, (Vec3f *)arg2,
                      useTarget ? &targetDir : NULL, &ext.flags, 3, arg10, owner, arg23, arg14, arg15,
                      ext.handle, 0) == 0) {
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
    spawn.position = *arg0;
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
    result = beam_effect_create_with_colors(&spawn, (s32)gBeamDefaultColors, 0x16, 0, 0, 0x14, 0, 0, 0, arg24 + 0xB0, arg25, group);
    if (result != NULL) {
        u8 failed;

        failed = 0;
        memcpy(result + 1, &ext, sizeof(ext));
        bullet_update_drift(result, (Game1EF500TrailExt *)(result + 1), (s32)arg21);
        if (bullet_test_actors(result, (Game1EF500TrailExt *)(result + 1), arg21) == 0) {
            failed = 1;
        }
        bullet_move(result, (Game1EF500TrailExt *)(result + 1), arg21);
        if (bullet_update_range(result, (Game1EF500TrailExt *)(result + 1), arg21) == 0) {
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
} Game1C2734Sound;

s32 sound_get_attenuation(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);
s32 sound_is_playing(u16);
void sound_set_parameter(u16, s16, s32);
s32 sound_play_with_pan(s32, u16, u8, s16, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern Game1C2734Sound gBulletPassSounds[];

s8 bullet_update(BeamEffect *arg0) {
    s8 success;
    Game1EF500TrailExt *state;
    Camera *selected;
    s32 sound;
    u32 random;
    s32 index;
    f32 dx, dy, dz;
    f32 dot;
    f32 distance;
    s32 pan;
    s32 attenuation;

    state = (Game1EF500TrailExt *)(arg0 + 1);
    success = 1;
    bullet_update_drift(arg0, state, gFrameTicks);
    if (bullet_test_actors(arg0, state, gFrameTimeStep) == 0) {
        success = 0;
    }
    bullet_move(arg0, state, gFrameTimeStep);
    if (bullet_update_range(arg0, state, gFrameTimeStep) == 0) {
        success = 0;
    }
    if (state->enabled && success == 1) {
        sound = 0;
        selected = NULL;
        if (state->sound == 0) {
            random = random_u32();
            for (index = 0; index <= gViewLastIndex; index++) {
                selected = &gCameras[index];
                dx = selected->position.x - arg0->position.x;
                dy = selected->position.y - arg0->position.y;
                dz = selected->position.z - arg0->position.z;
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
                state->enabled = 0;
            }
        }
        if (selected != NULL) {
            pan = 0x40;
            sound_get_attenuation(arg0->position.x - selected->position.x, arg0->position.y - selected->position.y,
                          arg0->position.z - selected->position.z, selected->viewYaw,
                          arg0->position.x - selected->position.x, arg0->position.y - selected->position.y,
                          arg0->position.z - selected->position.z, 10000, 9999, &pan, &attenuation, NULL);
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
    Game1EF500TrailExt *motion;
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
    motion = (Game1EF500TrailExt *)(arg0 + 1);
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
s32 func_151C2E4C(Actor *arg0, Actor *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (arg0->interaction_state == 0) {
        return 0;
    }
    if (arg0->id == 0xFF) {
        return 0;
    }
    return 1;
}
s32 func_151C2E94(Actor *arg0, Actor *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (arg0->interaction_state == 0) {
        return 0;
    }
    if (arg0->id == 0xFF) {
        return 0;
    }
    if (arg0->playerIndex == 0xFF) {
        return 0;
    }
    return 1;
}
void bullet_damage_actor(s32, s32, s32, s32, s32, s32, void *, s32, s32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void bullet_hit_actor(s32 actor, s32 arg1, BeamEffect *arg2, s32 arg3, s32 arg4, s32 arg5) {
    bullet_damage_actor(actor, arg1, arg3, arg4, arg5, ((Game1EF500TrailExt *)(arg2 + 1))->fieldA4, &((Game1EF500TrailExt *)(arg2 + 1))->path.end, arg2->unk_0C, arg2->link.group);
}

s32 bullet_hole_create(f32, u8, void *, void *, s16, u8, u8, s32, u8, s32);
void colored_trail_emit(Game152B38Config *, u8, s32);
f32 random_fraction();

void bullet_end_hit_world(BeamEffect *arg0) {
    Game1EF500TrailExt *state;
    LightSettings light;
    s32 coordinates[3];

    state = (Game1EF500TrailExt *)(arg0 + 1);
    bullet_hole_create(random_fraction() * 30.0f + 8.0f, 0xFF, state->path.surface, &state->path.hit,
                 (random_u32() % 46U) + 0x19, 1, 1, state->path.field_60,
                 arg0->unk_0C, arg0->link.group);
    if (random_fraction() < 0.25300002f * gEffectViewScale) {
        light.flags = 3;
        light.updateCallback = -1;
        light.timer = (random_u32() % 7U) + 4;
        light.callbackSet = 0;
        coordinates[0] = (s32)state->path.hit.x;
        coordinates[1] = (s32)state->path.hit.y;
        coordinates[2] = (s32)state->path.hit.z;
        light_effect_create(&light, coordinates, (random_u32() % 9U) + 0xC,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg0->unk_0C, arg0->link.group);
        {
            Game152B38Config descriptor;

            descriptor.countBase = 5 >> gEffectViewShift;
            descriptor.countRange = 4 >> gEffectViewShift;
            descriptor.position = state->path.hit;
            descriptor.sizeBase = 8.25f;
            descriptor.sizeRange = 5.8599997f;
            descriptor.spreadBase = 0.0f;
            descriptor.spreadRange = 0.0f;
            descriptor.speedBase = 7.0f;
            descriptor.speedRange = 16.0f;
            descriptor.yawBase = 0;
            descriptor.yawRange = 0xFF;
            descriptor.pitchBase = -0x3D;
            descriptor.pitchRange = 0x50;
            descriptor.burstBase = 3;
            descriptor.burstRange = 1;
            descriptor.lifeBase = 0xC;
            descriptor.lifeRange = 0xA;
            descriptor.kind = 1;
            descriptor.unk_42 = 4;
            descriptor.unk_43 = 2;
            descriptor.unk_44 = 3;
            descriptor.colorBase[0] = 0xFF;
            descriptor.colorBase[1] = 0xFF;
            descriptor.colorBase[2] = 0xFF;
            descriptor.colorBase[3] = 0xFF;
            descriptor.colorRange[0] = 0;
            descriptor.colorRange[1] = 0;
            descriptor.colorRange[2] = 0;
            descriptor.colorRange[3] = 0;
            descriptor.fadeBase[0] = 0xFF;
            descriptor.fadeBase[1] = 0xFF;
            descriptor.fadeBase[2] = 0xFF;
            descriptor.fadeBase[3] = 0xFF;
            descriptor.fadeRange[0] = 0;
            descriptor.fadeRange[1] = 0;
            descriptor.fadeRange[2] = 0;
            descriptor.fadeRange[3] = 0;
            descriptor.unk_55 = 0xFF;
            descriptor.unk_56 = 0;
            descriptor.unk_57 = 3;
            descriptor.unk_58 = 0x24;
            descriptor.flags = 0x200005;
            descriptor.mode = 0x60600;
            descriptor.duration = 0xA;
            descriptor.period = 0x19;
            descriptor.repeat = 1;
            descriptor.unk_6A = 0;
            descriptor.scale = 1.0f;
            descriptor.unk_70 = -1;
            descriptor.unk_71 = 0;
            descriptor.unk_72 = -1;
            descriptor.unk_73 = -1;
            colored_trail_emit(&descriptor, arg0->unk_0C, arg0->link.group);
        }
    }
}
void spark_burst_create(Vec3f *arg0, u8 arg1, s32 group) {
    Game152B38Config descriptor;
    SpriteEffectParams spawn;
    LightSettings light;
    s32 coordinates[3];

    descriptor.countBase = 5;
    descriptor.countRange = 7;
    descriptor.position = *arg0;
    descriptor.sizeBase = 3.07f;
    descriptor.sizeRange = 6.2f;
    descriptor.spreadBase = -0.96900004f;
    descriptor.spreadRange = 0.71800005f;
    descriptor.speedBase = 15.0f;
    descriptor.speedRange = 30.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x50;
    descriptor.burstBase = 3;
    descriptor.burstRange = 1;
    descriptor.lifeBase = 0x14;
    descriptor.lifeRange = 0xF;
    descriptor.kind = 1;
    descriptor.unk_42 = 4;
    descriptor.unk_43 = 2;
    descriptor.unk_44 = 3;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xFF;
    descriptor.colorBase[2] = 0xFF;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0;
    descriptor.colorRange[2] = 0;
    descriptor.colorRange[3] = 0;
    descriptor.fadeBase[0] = 0xFF;
    descriptor.fadeBase[1] = 0xFF;
    descriptor.fadeBase[2] = 0xFF;
    descriptor.fadeBase[3] = 0xFF;
    descriptor.fadeRange[0] = 0;
    descriptor.fadeRange[1] = 0;
    descriptor.fadeRange[2] = 0;
    descriptor.fadeRange[3] = 0;
    descriptor.unk_55 = 0xFF;
    descriptor.unk_56 = 0;
    descriptor.unk_57 = 3;
    descriptor.unk_58 = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 8;
    descriptor.period = 0x1F;
    descriptor.repeat = 1;
    descriptor.unk_6A = 0;
    descriptor.scale = 1.0f;
    descriptor.unk_70 = -1;
    descriptor.unk_71 = 0;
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
    spawn.unk_22 = 1;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    spawn.gravity = 0.0f;
    spawn.unk_24 = 1.0f;
    spawn.flags = 1 | ((random_u32() & 1) ? 0x40 : 0) | ((random_u32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.unk_60 = 6;
    spawn.unk_61 = 6;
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
    Game152B38Config descriptor;
    SpriteEffectParams spawn;
    LightSettings light;
    s32 coordinates[3];

    descriptor.countBase = 8;
    descriptor.countRange = 6;
    descriptor.position = *arg0;
    descriptor.sizeBase = 2.6f;
    descriptor.sizeRange = 2.1699998f;
    descriptor.spreadBase = -0.96900004f;
    descriptor.spreadRange = 0.71800005f;
    descriptor.speedBase = 10.0f;
    descriptor.speedRange = 8.0f;
    descriptor.yawBase = 0;
    descriptor.yawRange = 0xFF;
    descriptor.pitchBase = -0x40;
    descriptor.pitchRange = 0x50;
    descriptor.burstBase = 3;
    descriptor.burstRange = 0;
    descriptor.lifeBase = 0xF;
    descriptor.lifeRange = 0xA;
    descriptor.kind = 1;
    descriptor.unk_42 = 4;
    descriptor.unk_43 = 2;
    descriptor.unk_44 = 3;
    descriptor.colorBase[0] = 0xFF;
    descriptor.colorBase[1] = 0xFF;
    descriptor.colorBase[2] = 0xFF;
    descriptor.colorBase[3] = 0xFF;
    descriptor.colorRange[0] = 0;
    descriptor.colorRange[1] = 0;
    descriptor.colorRange[2] = 0;
    descriptor.colorRange[3] = 0;
    descriptor.fadeBase[0] = 0xFF;
    descriptor.fadeBase[1] = 0xFF;
    descriptor.fadeBase[2] = 0xFF;
    descriptor.fadeBase[3] = 0xFF;
    descriptor.fadeRange[0] = 0;
    descriptor.fadeRange[1] = 0;
    descriptor.fadeRange[2] = 0;
    descriptor.fadeRange[3] = 0;
    descriptor.unk_55 = 0xFF;
    descriptor.unk_56 = 0;
    descriptor.unk_57 = 3;
    descriptor.unk_58 = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 8;
    descriptor.period = 0x1F;
    descriptor.repeat = 1;
    descriptor.unk_6A = 0;
    descriptor.scale = 1.0f;
    descriptor.unk_70 = -1;
    descriptor.unk_71 = 0;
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
    spawn.unk_22 = 1;
    spawn.offset.x = 0.0f;
    spawn.offset.y = 0.0f;
    spawn.offset.z = 0.0f;
    spawn.velocity.x = 0.0f;
    spawn.velocity.y = 0.0f;
    spawn.velocity.z = 0.0f;
    spawn.gravity = 0.0f;
    spawn.unk_24 = 1.0f;
    spawn.flags = 1 | ((random_u32() & 1) ? 0x40 : 0) | ((random_u32() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.unk_60 = 6;
    spawn.unk_61 = 6;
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
typedef struct Game1EF500ImpactBurst {
    s16 count, countRange;
    u8 kind, unk_5;
    u16 field6;
    s32 flags, fieldC;
    s16 timer, timerRange;
    s32 field14, field18;
    u8 field1C, field1D, field1E, field1F, field20;
    u8 field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    Vec3f position;
    s16 yaw, pitch, yawRange, pitchRange;
    f32 speed, speedRange, field54, field58;
    u32 field5C;
    s8 field60, field61;
    u8 field62, field63, field64;
    u8 unk_65[3];
    f32 field68;
} Game1EF500ImpactBurst;

void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
void sprite_effect_emit(Game1EF500ImpactBurst *, u8, u8, s32);

void func_151C3B0C(BeamEffect *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, u8 priority, u8 arg7) {
    Game1EF500TrailExt *state;
    s32 kind;
    s32 type;

    state = (Game1EF500TrailExt *)(arg0 + 1);
    kind = state->path.field_60 & 0x1F;
    if (gLevel == LEVEL_WMP_BEACH || gLevel == LEVEL_WMP_BEACH_WAR) {
        switch (kind) {
        case 1:
            type = 3;
            break;
        case 0: // RULE-EXCEPTION: redundant case label, the reference tests kind 0 before default (0x151C3B50 beqz $v0); without it scores 1210
        case 5: // RULE-EXCEPTION: redundant case label, the reference tests kind 5 before default (0x151C3B60 addiu $at,$zero,0x5; 0x151C3B64 beql $v0,$at); without it scores 1205
        default:
            type = 4;
            break;
        }
    } else if (kind == 0xB && gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
        type = 1;
    } else if ((kind == 1 || kind == 0xA) && gLevel == LEVEL_W2_TANK_FACTORY) {
        type = 2;
    } else if (gLevel == LEVEL_WMP_TUNNELS) {
        type = 3;
    } else if (gLevel == LEVEL_W1_BEE_CAVERN) {
        type = 5;
    } else {
        type = 0;
        arg1 = 0.0f;
        arg2 = 0.0f;
        arg3 = 0.0f;
    }
    if (random_fraction() < arg1) {
        QuadEffectParams effect;
        f32 scale;
        const s32 kinds[6] = { 0x6F, 0x6F, 0x70, 0x70, 0x4F, 0x76 };
        u8 isLarge;

        scale = random_fraction() * 15.0f + 15.0f;
        effect.texture = kinds[type];
        effect.callbackSet = 0;
        effect.flags = (gMultiplayer ? 0x20000 : 0) | 0xBF01;
        effect.timer = (random_u32() % 61U) + 0x3C;
        effect.frame = 0;
        effect.frameSpeed = 0;
        effect.alpha = (random_u32() % 56U) + 0xC8;
        isLarge = (type == 4);
        effect.intensity = 0xFF;
        effect.red = 0;
        effect.green = 0;
        effect.blue = 0;
        effect.colorAlpha = 0xFF;
        effect.unk_18 = ((isLarge ? 0x48 : 0x3B) << 16) + 2;
        effect.unk_16 = 0;
        effect.unk_17 = isLarge ? 6 : 7;
        effect.viewMask = arg5;
        effect.fadeTime = 0x20;
        effect.fadeRate = 7;
        quad_effect_create_on_triangle_with_lights(&effect, 0, 0, (s32)state->path.surface,
                      state->path.hit.x, state->path.hit.y, state->path.hit.z,
                      scale, scale, random_u32() & 0xFF, 0, 0, 0, 0, arg0->unk_0C, arg0->link.group);
    }
    if (random_fraction() < arg2) {
        BeamEffectParams spawn;
        const s32 kinds[6] = { 0x6D, 0x6D, 0x6E, 0x6E, 0x6D, 0x6D };

        spawn.texture = kinds[type];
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
        spawn.viewMask = arg7;
        spawn.fadeTime = 8;
        spawn.fadeRate = 0x1F;
        beam_effect_create_with_colors(&spawn, (s32)gBeamDefaultColors, 0x22, 0, 0, 0x1C, 2, 0, 0, 0, arg0->unk_0C, arg0->link.group);
    }
    if (random_fraction() < arg3) {
        Game1EF500ImpactBurst burst;
        const u8 bodyColors[6][3] = {
            { 0xB7, 0x77, 0x34 }, { 0xB7, 0x77, 0x34 }, { 0xAA, 0x52, 0x1E },
            { 0xAA, 0x52, 0x1E }, { 0x98, 0x92, 0x79 }, { 0xFF, 0xC0, 0x00 },
        };
        const u8 fadeColors[6][3] = {
            { 0x5C, 0x30, 0x00 }, { 0x5C, 0x30, 0x00 }, { 0x00, 0x00, 0x00 },
            { 0x00, 0x00, 0x00 }, { 0x00, 0x00, 0x00 }, { 0x8D, 0x8D, 0x00 },
        };

        burst.count = 5;
        burst.countRange = 0xF;
        burst.kind = 0x6C;
        burst.field6 = 0x5103;
        burst.flags = 0x200005;
        burst.fieldC = 0;
        burst.timer = 0x14;
        burst.timerRange = 0xF;
        burst.field14 = 0;
        burst.field18 = 0;
        burst.field1F = 0xFF;
        burst.field1C = bodyColors[type][0];
        burst.field1D = bodyColors[type][1];
        burst.field1E = bodyColors[type][2];
        burst.field20 = fadeColors[type][0];
        burst.field21 = fadeColors[type][1];
        burst.field22 = fadeColors[type][2];
        burst.field23 = 0xE6;
        burst.field24 = 0x14;
        burst.field25 = 0xFF;
        burst.field26 = 0x19;
        burst.field28 = 0xA;
        burst.field2A = 0x1E;
        burst.field2C = 1.05f;
        burst.field30 = 60.0f;
        burst.field34 = 65.0f;
        burst.position = state->path.hit;
        burst.yaw = 0;
        burst.pitch = -0x28;
        burst.yawRange = 0xFF;
        burst.pitchRange = 0x28;
        burst.speed = 9.0f;
        burst.speedRange = 17.0f;
        burst.field54 = 0.008f;
        burst.field58 = 0.261f;
        burst.field5C = (gMultiplayer ? 0x800000 : 0) | 0x40E07;
        burst.field60 = 0x10;
        burst.field61 = -1;
        burst.field62 = 8;
        burst.field63 = 6;
        burst.field64 = 1;
        burst.field68 = 0.870207f;
        sprite_effect_emit(&burst, priority, arg0->unk_0C, arg0->link.group);
    }
    if (random_fraction() < arg4) {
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
                      arg0->unk_0C, arg0->link.group);
    }
}

void bullet_update_drift(BeamEffect *arg0, Game1EF500TrailExt *arg1, s32 arg2) {
    while (arg2 > 0) {
        arg2--;
        arg1->accel.x += (arg1->drift.x - arg1->accel.x) * 0.228659f;
        arg1->accel.y += (arg1->drift.y - arg1->accel.y) * 0.228659f;
        arg1->accel.z += (arg1->drift.z - arg1->accel.z) * 0.228659f;
    }
}
// RULE-EXCEPTION: copy, ext has a home in the frame of 0xE0 bytes (0x151C43E0 addiu $sp,$sp,-0xE0); with arg1 alone it is 0xD8
u8 bullet_test_actors(BeamEffect *arg0, Game1EF500TrailExt *arg1, f32 arg2) {
    u8 result;
    Actor *object;
    Game1EF500TrailExt *ext = arg1;
    u8 flags;
    f32 limit;
    f32 amount;
    Game1F1F60Hit hit;

    result = 1;
    object = ext->owner;
    flags = ext->flags;
    if (flags & 4) {
        limit = ext->lifetime;
        if (limit < arg2) {
            amount = ext->scale * limit;
        } else {
            amount = ext->scale * arg2;
        }
        if (amount != 0.0f) {
            Vec3f *pos = &arg0->position;
            Vec3f *dir = &ext->path.end;

            shot_cast_ray(object, pos->x, pos->y,
                          pos->z, dir->x, dir->y,
                          dir->z, &hit, amount, 1, 0, !(ext->flags & 8),
                          ext->fieldA8, 0, ext->handle);
            if (hit.type >= 2) {
                bullet_hit_actor((s32)hit.actor, (s32)object, arg0, (s32)&hit.hit, (s32)&hit.point, (s32)&hit);
                result = 0;
            }
        }
    }
    return result;
}
void bullet_move(BeamEffect *arg0, Game1EF500TrailExt *arg1, f32 arg2) {
    arg0->position.x += arg1->velocity.x * arg2;
    arg0->position.y += arg1->velocity.y * arg2;
    arg0->position.z += arg1->velocity.z * arg2;
}
typedef void (*Game1EF500DoneCallback)(s32);

s32 bullet_update_range(BeamEffect *arg0, Game1EF500TrailExt *arg1, f32 arg2) {
    PlacedObject *object;
    s32 var_v1;
    s8 temp_v0;

    var_v1 = 1;
    arg1->lifetime -= arg2;
    if (arg1->lifetime <= 0.0f) {
        if ((gBulletHitObjectCallback != 0) && (arg1->flags & 1)) {
            object = arg1->path.field_5C;
            if (object != NULL) {
                gBulletHitObjectCallback(&arg1->path.hit, object - gPlacedObjects);
            }
        }
        if (arg1->flags & 2) {
            temp_v0 = arg1->field9C;
            if (temp_v0 != -1) {
                gBulletEndCallbacks[temp_v0]((s32)arg0);
            }
        }
        var_v1 = 0;
    }
    return var_v1;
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
    (Game1EF500DoneCallback)bullet_end_hit_world,
    (Game1EF500DoneCallback)func_150E4010,
    (Game1EF500DoneCallback)func_150E411C,
    (Game1EF500DoneCallback)func_150EC45C,
    (Game1EF500DoneCallback)func_150FC368,
    (Game1EF500DoneCallback)func_1510558C,
};
Game1C2734Sound gBulletPassSounds[] = {
    { 0x327, 40 }, { 0x328, 30 }, { 0x329, 60 }, { 0x32A, 20 },
    { 0x32B, 15 }, { 0x320, 5 }, { 0x321, 5 }, { 0x322, 5 },
};
