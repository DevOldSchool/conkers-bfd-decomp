#include "types.h"
#include "game_functions.h"
#include "globals.h"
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

void func_1000E7A0(u32, s32);
s32 func_100114D0(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 func_1510F8CC(s32);
s32 func_1000B060(f32, f32, u32);

void func_151C2050(Game1C2050Owner *arg0, Vec3f *arg1,
                    Vec3f *arg2, s32 arg3, f32 arg4) {
    s32 pan;
    s32 volume;
    f32 intensity;
    s32 direction;
    Game1C2050Player *player;

    if (arg0 != 0) {
        if (D_800BE616 != 0 || (player = arg0->player) == 0) {
            if (D_800B0DF0->music.tracks[0].id == 0x24 || D_800B0DF0->music.tracks[0].id == 0x13 || D_800B0DF0->music.tracks[0].id == 0x4D || D_800B0DF0->music.tracks[0].id == 0x85 || D_800B0DF0->music.tracks[0].id == 0x93) {
                func_100114D0((s32)arg1->x, (s32)arg1->y, (s32)arg1->z,
                    0x7FFF, 0x3E8, 0x64, &pan, &volume, 0);
                if ((u32)volume >= 0x1001U) {
                    volume = (u32)volume >> 7;
                    func_1000E7A0(8, (func_1510F8CC(arg3) + 1) | (volume << 8) | (pan << 16));
                }
            }
        } else {
            if (D_800B0DF0->music.tracks[0].id == 0x24 || D_800B0DF0->music.tracks[0].id == 0x13) {
                intensity = 255.0f - arg4 * 0.1f;
                if (intensity > 16.0f) {
                    direction = func_1000B060(arg2->x, arg2->z, (u32)(player->angle * 40.743664f));
                    func_1000E7A0(8, (func_1510F8CC(arg3) + 1) | ((s32)intensity << 8) | (direction << 16));
                }
            }
        }
    }
}
void *memcpy(void *, const void *, u32);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
s32 vector_normalize(f32 *, f32 *, f32 *, f32 *);
s32 func_151C4B0C(Game1F1F60Hit *, Game1F1F60Hit *, Vec3f *, Vec3f *, f32 *, f32, u8, Vec3f *,
                  Vec3f *, u8 *, u8, f32, void *, s8, u8, u8, s32, u8);
s32 func_151D5B6C(void *, void *, void *, s8, s32);

/* The payload of the BeamEffect that func_151C229C makes. */
typedef struct Game1EF500TrailExt {
    u8 flags;
    u8 pad1[3];
    Vec3f velocity;
    Vec3f accel;            // from the end of the tail to the point of the shot (func_151C2AD0)
    Vec3f drift;            // what accel moves towards (func_151C436C)
    Game1F1F60Hit path;     // what lies ahead: path.start is the start and path.end the direction
    f32 lifetime;           // func_151C455C ends the effect when it is used up
    struct127 *owner;
    u8 ownerId;
    u8 pad95[3];
    f32 scale;
    s8 field9C;             // row of D_8008FBD0, -1 for none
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

void func_151C436C(BeamEffect *, Game1EF500TrailExt *, s32);
u8 func_151C43E0(BeamEffect *, Game1EF500TrailExt *, f32);
void func_151C4510(BeamEffect *, Game1EF500TrailExt *, f32);
s32 func_151C455C(BeamEffect *, Game1EF500TrailExt *, f32);

typedef struct Game1EF500TrailSpawn {
    u8 texture;
    u8 callbackSet;
    s16 modes;
    s16 timer;
    u8 pad06[2];
    s32 frame;
    s32 frameSpeed;
    u8 red;
    u8 green;
    u8 blue;
    u8 colorAlpha;
    f32 width;
    f32 height;
    Vec3f position;
    f32 field28[6];
    s32 flags;
    u8 alpha;
    u8 intensity;
    u8 field46;
    u8 field47;
    s32 visibility;
    u8 viewMask;
    u8 pad4D[7];
    s16 fadeTime;
    s16 fadeRate;
} Game1EF500TrailSpawn;

void *func_151C229C(Vec3f *arg0, Vec3f *arg1, s32 arg2, Vec3f *arg3, u8 arg4, void *sourcePath,
                    f32 scale, f32 arg7, f32 width, f32 height, f32 arg10, u8 alpha, struct127 *owner,
                    u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17, u8 arg18, s8 arg19,
                    s32 arg20, f32 arg21, u8 viewMask, s8 arg23, s32 arg24, u8 arg25, s32 group) {
    BeamEffect *result;
    Game1EF500TrailSpawn spawn;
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
    ext.enabled = (func_150ADA20() & 0xFF) < arg16 ? 1 : 0;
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
    ext.handle = arg14 ? func_151D5B6C(from, dir, owner, arg23, 0) : -1;
    if (func_151C4B0C((Game1F1F60Hit *)sourcePath, &ext.path, arg0,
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
    spawn.field28[0] = 0.0f;
    spawn.field28[1] = 0.0f;
    spawn.field28[2] = 0.0f;
    spawn.field28[3] = 0.0f;
    spawn.field28[4] = 0.0f;
    spawn.field28[5] = 0.0f;
    spawn.flags = 0xC04C0008;
    spawn.field46 = 0;
    spawn.field47 = 0;
    spawn.viewMask = viewMask;
    result = func_1513D2F0((s32)&spawn, (s32)D_800A4AA0, 0x16, 0, 0, 0x14, 0, 0, 0, arg24 + 0xB0, arg25, group);
    if (result != NULL) {
        u8 failed;

        failed = 0;
        memcpy(result + 1, &ext, sizeof(ext));
        func_151C436C(result, (Game1EF500TrailExt *)(result + 1), (s32)arg21);
        if (func_151C43E0(result, (Game1EF500TrailExt *)(result + 1), arg21) == 0) {
            failed = 1;
        }
        func_151C4510(result, (Game1EF500TrailExt *)(result + 1), arg21);
        if (func_151C455C(result, (Game1EF500TrailExt *)(result + 1), arg21) == 0) {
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

s32 func_1000A420(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);
s32 func_1000F3D0(u16);
void func_1000F85C(u16, s16, s32);
s32 func_10010F30(s32, u16, u8, s16, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern Game1C2734Sound D_8008FBE8[];

s8 func_151C2734(BeamEffect *arg0) {
    s8 success;
    Game1EF500TrailExt *state;
    struct108 *selected;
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
    func_151C436C(arg0, state, gFrameTicks);
    if (func_151C43E0(arg0, state, gFrameTimeStep) == 0) {
        success = 0;
    }
    func_151C4510(arg0, state, gFrameTimeStep);
    if (func_151C455C(arg0, state, gFrameTimeStep) == 0) {
        success = 0;
    }
    if (state->enabled && success == 1) {
        sound = 0;
        selected = NULL;
        if (state->sound == 0) {
            random = func_150ADA20();
            for (index = 0; index <= gViewLastIndex; index++) {
                selected = &gCameras[index];
                dx = selected->position.x - arg0->position.x;
                dy = selected->position.y - arg0->position.y;
                dz = selected->position.z - arg0->position.z;
                dot = state->path.end.x * dx + dy * state->path.end.y + dz * state->path.end.z;
                if (dot < (f32)(u32)D_8008FBE8[random & 7].range * state->scale &&
                    (f32)(D_8008FBE8[random & 7].range - 10) * state->scale < dot) {
                    distance = sqrtf(dx * dx + dy * dy + dz * dz);
                    if (distance != 0.0f && distance < state->lifetime * state->scale) {
                        dot /= distance;
                        if (0.9f < dot) {
                            sound = D_8008FBE8[random & 7].sound;
                            state->listener = index;
                            break;
                        }
                    }
                }
                selected = NULL;
            }
        } else {
            if (func_1000F3D0(state->sound) != 0) {
                selected = &gCameras[state->listener];
            } else {
                state->enabled = 0;
            }
        }
        if (selected != NULL) {
            pan = 0x40;
            func_1000A420(arg0->position.x - selected->position.x, arg0->position.y - selected->position.y,
                          arg0->position.z - selected->position.z, selected->viewYaw,
                          arg0->position.x - selected->position.x, arg0->position.y - selected->position.y,
                          arg0->position.z - selected->position.z, 10000, 9999, &pan, &attenuation, NULL);
            if (sound != 0) {
                state->sound = func_10010F30(sound, 0x6590, pan & 0x7F, 0, pan & 0x80);
            } else {
                func_1000F85C(state->sound, 4, pan & 0x7F);
                func_1000F85C(state->sound, 0x100, pan & 0x80);
            }
        }
    }
    return success;
}
void *memcpy(void *, const void *, u32);
Vec3f *camera_get_position(s32);
void func_151D5D60(void *, s16, s32, void **, u8 *);

typedef struct Game1C2AD0Vertex {
    s16 x, y, z, flag;
    u8 pad8[7];
    u8 alpha;
} Game1C2AD0Vertex;

void *func_151C2AD0(BeamEffect *arg0, s16 arg1) {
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

    func_151D5D60(arg0->vertexBuffers, arg1, 0x40, (void **)&vertices, &fresh);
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
s32 func_151C2E4C(struct127 *arg0, struct127 *arg1) {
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
s32 func_151C2E94(struct127 *arg0, struct127 *arg1) {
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
void func_151D4DAC(s32, s32, s32, s32, s32, s32, void *, s32, s32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void func_151C2EF0(s32 actor, s32 arg1, BeamEffect *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_151D4DAC(actor, arg1, arg3, arg4, arg5, ((Game1EF500TrailExt *)(arg2 + 1))->fieldA4, &((Game1EF500TrailExt *)(arg2 + 1))->path.end, arg2->unk_0C, arg2->link.group);
}

typedef struct Game1EF500EmitterParticle {
    s32 countBase;
    s32 countRange;
    Vec3f position8;
    f32 sizeBase;
    f32 sizeRange;
    f32 spreadBase;
    f32 spreadRange;
    f32 speedBase;
    f32 speedRange;
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    s32 burstBase;
    s32 burstRange;
    s16 lifeBase;
    s16 lifeRange;
    s16 kind;
    u8 fields42[23];
    s32 flags;
    s32 mode;
    s16 duration;
    s16 period;
    s16 repeat;
    u8 field6A;
    f32 scale;
    s8 fields70[4];
} Game1EF500EmitterParticle;

s32 func_15102920(f32, u8, void *, void *, s16, u8, u8, s32, u8, s32);
void func_15152B38(void *, u8, s32);
f32 func_150ADA68();

void func_151C2F48(BeamEffect *arg0) {
    Game1EF500TrailExt *state;
    LightSettings light;
    s32 coordinates[3];

    state = (Game1EF500TrailExt *)(arg0 + 1);
    func_15102920(func_150ADA68() * 30.0f + 8.0f, 0xFF, state->path.surface, &state->path.hit,
                 (func_150ADA20() % 46U) + 0x19, 1, 1, state->path.field_60,
                 arg0->unk_0C, arg0->link.group);
    if (func_150ADA68() < 0.25300002f * D_800DCA24) {
        light.flags = 3;
        light.updateCallback = -1;
        light.timer = (func_150ADA20() % 7U) + 4;
        light.callbackSet = 0;
        coordinates[0] = (s32)state->path.hit.x;
        coordinates[1] = (s32)state->path.hit.y;
        coordinates[2] = (s32)state->path.hit.z;
        light_effect_create(&light, coordinates, (func_150ADA20() % 9U) + 0xC,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg0->unk_0C, arg0->link.group);
        {
            Game1EF500EmitterParticle descriptor;

            descriptor.countBase = 5 >> D_800DCA20;
            descriptor.countRange = 4 >> D_800DCA20;
            descriptor.position8 = state->path.hit;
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
            descriptor.fields42[0] = 4;
            descriptor.fields42[1] = 2;
            descriptor.fields42[2] = 3;
            descriptor.fields42[3] = 0xFF;
            descriptor.fields42[4] = 0xFF;
            descriptor.fields42[5] = 0xFF;
            descriptor.fields42[6] = 0xFF;
            descriptor.fields42[7] = 0;
            descriptor.fields42[8] = 0;
            descriptor.fields42[9] = 0;
            descriptor.fields42[10] = 0;
            descriptor.fields42[11] = 0xFF;
            descriptor.fields42[12] = 0xFF;
            descriptor.fields42[13] = 0xFF;
            descriptor.fields42[14] = 0xFF;
            descriptor.fields42[15] = 0;
            descriptor.fields42[16] = 0;
            descriptor.fields42[17] = 0;
            descriptor.fields42[18] = 0;
            descriptor.fields42[19] = 0xFF;
            descriptor.fields42[20] = 0;
            descriptor.fields42[21] = 3;
            descriptor.fields42[22] = 0x24;
            descriptor.flags = 0x200005;
            descriptor.mode = 0x60600;
            descriptor.duration = 0xA;
            descriptor.period = 0x19;
            descriptor.repeat = 1;
            descriptor.field6A = 0;
            descriptor.scale = 1.0f;
            descriptor.fields70[0] = -1;
            descriptor.fields70[1] = 0;
            descriptor.fields70[2] = -1;
            descriptor.fields70[3] = -1;
            func_15152B38(&descriptor, arg0->unk_0C, arg0->link.group);
        }
    }
}
typedef struct Game1EF500EmitterSpawn {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 colors14[9];
    u8 texture;
    s16 fadeTime;
    s16 fadeRate;
    s16 field22;
    f32 field24;
    f32 halfWidth;
    f32 halfHeight;
    Vec3f position30;
    f32 offsetX;
    f32 offsetY;
    f32 offsetZ;
    f32 velocityX;
    f32 velocityY;
    f32 velocityZ;
    f32 gravity;
    s32 flags;
    s32 visibility;
    s8 fields60[6];
    /* The constructor copies a full 0x70-byte record; these fields are unused here. */
    u8 fields66[0xA];
} Game1EF500EmitterSpawn;

void func_151C329C(Vec3f *arg0, u8 arg1, s32 group) {
    Game1EF500EmitterParticle descriptor;
    Game1EF500EmitterSpawn spawn;
    LightSettings light;
    s32 coordinates[3];

    descriptor.countBase = 5;
    descriptor.countRange = 7;
    descriptor.position8 = *arg0;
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
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xFF;
    descriptor.fields42[5] = 0xFF;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0;
    descriptor.fields42[9] = 0;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xFF;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 3;
    descriptor.fields42[22] = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 8;
    descriptor.period = 0x1F;
    descriptor.repeat = 1;
    descriptor.field6A = 0;
    descriptor.scale = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg1, group);
    spawn.texture = 0x2B;
    spawn.modes = 0x4403;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0x20000;
    spawn.timer = (func_150ADA20() % 7U) + 6;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.colors14[0] = 0xFF;
    spawn.colors14[1] = 0xFF;
    spawn.colors14[2] = 0xFF;
    spawn.colors14[3] = 0xFF;
    spawn.colors14[4] = 0xFF;
    spawn.colors14[5] = 0xFF;
    spawn.colors14[6] = 0xFF;
    spawn.colors14[7] = 0xFF;
    spawn.colors14[8] = 0xFF;
    spawn.halfWidth = spawn.halfHeight = func_150ADA68() * 196.0f + 106.0f;
    spawn.position30 = *arg0;
    spawn.fadeTime = 3;
    spawn.fadeRate = 0x55;
    spawn.field22 = 1;
    spawn.offsetX = 0.0f;
    spawn.offsetY = 0.0f;
    spawn.offsetZ = 0.0f;
    spawn.velocityX = 0.0f;
    spawn.velocityY = 0.0f;
    spawn.velocityZ = 0.0f;
    spawn.gravity = 0.0f;
    spawn.field24 = 1.0f;
    spawn.flags = 1 | ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.fields60[0] = 6;
    spawn.fields60[1] = 6;
    spawn.fields60[2] = -1;
    spawn.fields60[3] = -1;
    spawn.fields60[4] = -1;
    spawn.fields60[5] = 4;
    func_15130280(&spawn, 1, 0, 0, arg1, group);
    light.flags = 3;
    light.updateCallback = -1;
    light.timer = (func_150ADA20() % 7U) + 6;
    light.callbackSet = 0;
    coordinates[0] = (s32)arg0->x;
    coordinates[1] = (s32)arg0->y;
    coordinates[2] = (s32)arg0->z;
    light_effect_create(&light, coordinates, (func_150ADA20() & 1) + 5,
                 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, group);
}
void func_151C36D8(Vec3f *arg0, u8 arg1, s32 group) {
    Game1EF500EmitterParticle descriptor;
    Game1EF500EmitterSpawn spawn;
    LightSettings light;
    s32 coordinates[3];

    descriptor.countBase = 8;
    descriptor.countRange = 6;
    descriptor.position8 = *arg0;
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
    descriptor.fields42[0] = 4;
    descriptor.fields42[1] = 2;
    descriptor.fields42[2] = 3;
    descriptor.fields42[3] = 0xFF;
    descriptor.fields42[4] = 0xFF;
    descriptor.fields42[5] = 0xFF;
    descriptor.fields42[6] = 0xFF;
    descriptor.fields42[7] = 0;
    descriptor.fields42[8] = 0;
    descriptor.fields42[9] = 0;
    descriptor.fields42[10] = 0;
    descriptor.fields42[11] = 0xFF;
    descriptor.fields42[12] = 0xFF;
    descriptor.fields42[13] = 0xFF;
    descriptor.fields42[14] = 0xFF;
    descriptor.fields42[15] = 0;
    descriptor.fields42[16] = 0;
    descriptor.fields42[17] = 0;
    descriptor.fields42[18] = 0;
    descriptor.fields42[19] = 0xFF;
    descriptor.fields42[20] = 0;
    descriptor.fields42[21] = 3;
    descriptor.fields42[22] = 0x24;
    descriptor.flags = 0x200005;
    descriptor.mode = 0x60600;
    descriptor.duration = 8;
    descriptor.period = 0x1F;
    descriptor.repeat = 1;
    descriptor.field6A = 0;
    descriptor.scale = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg1, group);
    spawn.texture = 0x2B;
    spawn.modes = 0x4403;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0x20000;
    spawn.timer = (func_150ADA20() % 5U) + 4;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.colors14[0] = 0xFF;
    spawn.colors14[1] = 0xFF;
    spawn.colors14[2] = 0xFF;
    spawn.colors14[3] = 0xFF;
    spawn.colors14[4] = 0xFF;
    spawn.colors14[5] = 0xFF;
    spawn.colors14[6] = 0xFF;
    spawn.colors14[7] = 0xFF;
    spawn.colors14[8] = 0xFF;
    spawn.halfWidth = spawn.halfHeight = func_150ADA68() * 60.0f + 80.0f;
    spawn.position30 = *arg0;
    spawn.fadeTime = 2;
    spawn.fadeRate = 0x7F;
    spawn.field22 = 1;
    spawn.offsetX = 0.0f;
    spawn.offsetY = 0.0f;
    spawn.offsetZ = 0.0f;
    spawn.velocityX = 0.0f;
    spawn.velocityY = 0.0f;
    spawn.velocityZ = 0.0f;
    spawn.gravity = 0.0f;
    spawn.field24 = 1.0f;
    spawn.flags = 1 | ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.fields60[0] = 6;
    spawn.fields60[1] = 6;
    spawn.fields60[2] = -1;
    spawn.fields60[3] = -1;
    spawn.fields60[4] = -1;
    spawn.fields60[5] = 4;
    func_15130280(&spawn, 1, 0, 0, arg1, group);
    light.flags = 3;
    light.updateCallback = -1;
    light.timer = (func_150ADA20() % 7U) + 6;
    light.callbackSet = 0;
    coordinates[0] = (s32)arg0->x;
    coordinates[1] = (s32)arg0->y;
    coordinates[2] = (s32)arg0->z;
    light_effect_create(&light, coordinates, (func_150ADA20() & 1) + 5,
                 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, group);
}
typedef struct Game1EF500ImpactEffect {
    s32 flags;
    s16 duration;
    u8 texture;
    u8 callbackSet;
    s32 frame;
    s32 frameSpeed;
    u8 alpha, intensity, red, green;
    u8 blue, colorAlpha, field16, field17;
    s32 field18;
    u8 unk_1C[4];
    u8 viewMask;
    u8 unk_21;
    s16 fadeTime;
    s16 fadeRate;
    u8 unk_26[2];
} Game1EF500ImpactEffect;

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

void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
void func_15153634(Game1EF500ImpactBurst *, u8, u8, s32);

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
    if (func_150ADA68() < arg1) {
        Game1EF500ImpactEffect effect;
        f32 scale;
        const s32 kinds[6] = { 0x6F, 0x6F, 0x70, 0x70, 0x4F, 0x76 };
        u8 isLarge;

        scale = func_150ADA68() * 15.0f + 15.0f;
        effect.texture = kinds[type];
        effect.callbackSet = 0;
        effect.flags = (D_800BE616 ? 0x20000 : 0) | 0xBF01;
        effect.duration = (func_150ADA20() % 61U) + 0x3C;
        effect.frame = 0;
        effect.frameSpeed = 0;
        effect.alpha = (func_150ADA20() % 56U) + 0xC8;
        isLarge = (type == 4);
        effect.intensity = 0xFF;
        effect.red = 0;
        effect.green = 0;
        effect.blue = 0;
        effect.colorAlpha = 0xFF;
        effect.field18 = ((isLarge ? 0x48 : 0x3B) << 16) + 2;
        effect.field16 = 0;
        effect.field17 = isLarge ? 6 : 7;
        effect.viewMask = arg5;
        effect.fadeTime = 0x20;
        effect.fadeRate = 7;
        func_1513C650((s32)&effect, 0, 0, (s32)state->path.surface,
                      state->path.hit.x, state->path.hit.y, state->path.hit.z,
                      scale, scale, func_150ADA20() & 0xFF, 0, 0, 0, 0, arg0->unk_0C, arg0->link.group);
    }
    if (func_150ADA68() < arg2) {
        Game1EF500TrailSpawn spawn;
        const s32 kinds[6] = { 0x6D, 0x6D, 0x6E, 0x6E, 0x6D, 0x6D };

        spawn.texture = kinds[type];
        spawn.callbackSet = 0;
        spawn.modes = 0x3B03;
        spawn.timer = (func_150ADA20() % 6U) + 0xD;
        spawn.frame = 0;
        spawn.frameSpeed = 0;
        spawn.red = 0xFF;
        spawn.green = 0xFF;
        spawn.blue = 0xFF;
        spawn.colorAlpha = 0xFF;
        spawn.width = func_150ADA68() * 5.0f + 7.0f;
        spawn.height = func_150ADA68() * 40.0f + 10.0f;
        spawn.position = state->path.hit;
        spawn.field28[0] = state->path.hit.x - state->path.end.x;
        spawn.field28[1] = state->path.hit.y - state->path.end.y;
        spawn.field28[2] = state->path.hit.z - state->path.end.z;
        spawn.field28[3] = 1.27f;
        spawn.field28[4] = 1.0f;
        spawn.field28[5] = 56.82f;
        spawn.flags = (D_800BE616 ? 0x40000000 : 0) | 0x08DC0009;
        spawn.alpha = (func_150ADA20() % 76U) + 0xB4;
        spawn.intensity = 0xFF;
        spawn.field46 = 0;
        spawn.field47 = 7;
        spawn.visibility = 0;
        spawn.viewMask = arg7;
        spawn.fadeTime = 8;
        spawn.fadeRate = 0x1F;
        func_1513D2F0((s32)&spawn, (s32)D_800A4AA0, 0x22, 0, 0, 0x1C, 2, 0, 0, 0, arg0->unk_0C, arg0->link.group);
    }
    if (func_150ADA68() < arg3) {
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
        burst.field5C = (D_800BE616 ? 0x800000 : 0) | 0x40E07;
        burst.field60 = 0x10;
        burst.field61 = -1;
        burst.field62 = 8;
        burst.field63 = 6;
        burst.field64 = 1;
        burst.field68 = 0.870207f;
        func_15153634(&burst, priority, arg0->unk_0C, arg0->link.group);
    }
    if (func_150ADA68() < arg4) {
        LightSettings light;
        s32 coordinates[3];
        const u8 colors[2][3] = { { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xA7, 0xA7 } };
        u8 choice;

        light.flags = 3;
        light.updateCallback = -1;
        light.timer = (func_150ADA20() % 6U) + 3;
        light.callbackSet = 0;
        coordinates[0] = (s32)state->path.hit.x;
        coordinates[1] = (s32)state->path.hit.y;
        coordinates[2] = (s32)state->path.hit.z;
        choice = func_150ADA20() & 1;
        light_effect_create(&light, coordinates, (func_150ADA20() % 6U) + 0xA,
                      colors[choice][0], colors[choice][1], colors[choice][2], 0xFF, 0, 0,
                      arg0->unk_0C, arg0->link.group);
    }
}

void func_151C436C(BeamEffect *arg0, Game1EF500TrailExt *arg1, s32 arg2) {
    while (arg2 > 0) {
        arg2--;
        arg1->accel.x += (arg1->drift.x - arg1->accel.x) * 0.228659f;
        arg1->accel.y += (arg1->drift.y - arg1->accel.y) * 0.228659f;
        arg1->accel.z += (arg1->drift.z - arg1->accel.z) * 0.228659f;
    }
}
// RULE-EXCEPTION: copy, ext has a home in the frame of 0xE0 bytes (0x151C43E0 addiu $sp,$sp,-0xE0); with arg1 alone it is 0xD8
u8 func_151C43E0(BeamEffect *arg0, Game1EF500TrailExt *arg1, f32 arg2) {
    u8 result;
    struct127 *object;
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

            func_15081690(object, pos->x, pos->y,
                          pos->z, dir->x, dir->y,
                          dir->z, &hit, amount, 1, 0, !(ext->flags & 8),
                          ext->fieldA8, 0, ext->handle);
            if (hit.type >= 2) {
                func_151C2EF0((s32)hit.actor, (s32)object, arg0, (s32)&hit.hit, (s32)&hit.point, (s32)&hit);
                result = 0;
            }
        }
    }
    return result;
}
void func_151C4510(BeamEffect *arg0, Game1EF500TrailExt *arg1, f32 arg2) {
    arg0->position.x += arg1->velocity.x * arg2;
    arg0->position.y += arg1->velocity.y * arg2;
    arg0->position.z += arg1->velocity.z * arg2;
}
typedef void (*Game1EF500DoneCallback)(s32);

s32 func_151C455C(BeamEffect *arg0, Game1EF500TrailExt *arg1, f32 arg2) {
    PlacedObject *object;
    s32 var_v1;
    s8 temp_v0;

    var_v1 = 1;
    arg1->lifetime -= arg2;
    if (arg1->lifetime <= 0.0f) {
        if ((D_800E0940 != 0) && (arg1->flags & 1)) {
            object = arg1->path.field_5C;
            if (object != NULL) {
                D_800E0940(&arg1->path.hit, object - gPlacedObjects);
            }
        }
        if (arg1->flags & 2) {
            temp_v0 = arg1->field9C;
            if (temp_v0 != -1) {
                D_8008FBD0[temp_v0]((s32)arg0);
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

void func_151C4644(Game1EF500TimedOwner *arg0) {
    u8 *object;
    f32 values[17];
    Game1EF500TimedEmitter *emitter;

    emitter = &arg0->emitter;
    arg0->emitter.timer -= (u32)gFrameTicks;
    if (arg0->emitter.timer < 0) {
        values[0] = emitter->field1C;
        values[1] = emitter->field20;
        values[2] = func_150ADA68() * emitter->spread;
        values[3] = func_150ADA68() * emitter->spread;
        values[4] = func_150ADA68() * 6.2831855f;
        values[5] = func_150ADA68() * 6.2831855f;
        values[6] = emitter->field28;
        values[7] = emitter->field28;
        values[8] = 0.0f;
        values[9] = func_150ADA68() * emitter->jitter + emitter->base;
        values[10] = 0.0f;
        values[11] = emitter->position[0];
        values[12] = emitter->position[1];
        values[13] = emitter->position[2];
        values[14] = emitter->field2C;
        values[15] = emitter->field30;
        values[16] = emitter->field34;
        object = timer_callback_object_create((s16)((func_150ADA20() % (u32)(emitter->lifeRange + 1)) + emitter->minimumLife),
                               -1, 0x2B, -1, 1, 0, 0x44, arg0->group, arg0->category);
        if (object != 0) {
            memcpy(object + 0x28, values, 0x44);
        }
        emitter->timer = (func_150ADA20() % ((u32)emitter->delayRange + 1)) + emitter->minimumDelay;
    }
}

/*
 * This unit's complete .data section, 0x8008FBD0-0x8008FC08 plus end-of-object
 * padding to 0x8008FC10: the done callback table and eight sound/range pairs.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
void (*D_8008FBD0[])(s32) = {
    (Game1EF500DoneCallback)func_151C2F48,
    (Game1EF500DoneCallback)func_150E4010,
    (Game1EF500DoneCallback)func_150E411C,
    (Game1EF500DoneCallback)func_150EC45C,
    (Game1EF500DoneCallback)func_150FC368,
    (Game1EF500DoneCallback)func_1510558C,
};
Game1C2734Sound D_8008FBE8[] = {
    { 0x327, 40 }, { 0x328, 30 }, { 0x329, 60 }, { 0x32A, 20 },
    { 0x32B, 15 }, { 0x320, 5 }, { 0x321, 5 }, { 0x322, 5 },
};
