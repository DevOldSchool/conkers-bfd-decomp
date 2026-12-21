#include "types.h"
#include "game_functions.h"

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

typedef struct {
    u8 pad0[0x2C];
    s16 id;
} Game1C2050Scene;

void func_1000E7A0(u32, s32);
s32 func_100114D0(s32, s32, s32, s32, s32, s32, s32 *, s32 *, s32 *);
s32 func_1510F8CC(s32);
s32 func_1000B060(f32, f32, u32);
extern f32 D_800AAA30, D_800AAA34;
extern Game1C2050Scene *D_800B0DF0;
extern u8 D_800BE616;

void func_151C2050(Game1C2050Owner *arg0, Vec3f *arg1,
                    Vec3f *arg2, s32 arg3, f32 arg4) {
    s32 pan;
    s32 volume;
    s16 scene;
    s32 direction;
    s16 playerScene;
    Game1C2050Player *player;
    f32 intensity;

    if (arg0 != 0) {
        if (D_800BE616 != 0 || (player = arg0->player) == 0) {
            scene = D_800B0DF0->id;
            if (scene == 0x24 || scene == 0x13 || scene == 0x4D || scene == 0x85 || scene == 0x93) {
                func_100114D0((s32)arg1->x, (s32)arg1->y, (s32)arg1->z,
                    0x7FFF, 0x3E8, 0x64, &pan, &volume, 0);
                if ((u32)volume >= 0x1001U) {
                    volume = (u32)volume >> 7;
                    func_1000E7A0(8, (func_1510F8CC(arg3) + 1) | (volume << 8) | (pan << 16));
                }
            }
        } else {
            playerScene = D_800B0DF0->id;
            if (playerScene == 0x24 || playerScene == 0x13) {
                intensity = 255.0f - arg4 * D_800AAA30;
                if (intensity > 16.0f) {
                    direction = func_1000B060(arg2->x, arg2->z, (u32)(player->angle * D_800AAA34));
                    func_1000E7A0(8, (func_1510F8CC(arg3) + 1) | ((s32)intensity << 8) | (direction << 16));
                }
            }
        }
    }
}
void *func_10022EC0(void *, const void *, u32);
void *func_1513D2F0(s32, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void func_151C436C(s32, void *, s32);
u8 func_151C43E0(void *, u8 *, f32);
void func_151C4510(void *, void *, f32);
s32 func_151C455C(s32, u8 *, f32);
s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
struct Game1F1F60Hit;
s32 func_151C4B0C(struct Game1F1F60Hit *, struct Game1F1F60Hit *, Vec3f *, Vec3f *, f32 *, f32, u8, Vec3f *,
                  Vec3f *, u8 *, u8, f32, void *, s8, u8, u8, s32, u8);
s32 func_151D5B6C(void *, void *, void *, s8, s32);
extern u8 D_800A4AA0[];

typedef struct Game1EF500TrailExt {
    u8 flags;
    u8 pad1[3];
    f32 velocity[3];
    f32 accel[3];
    f32 drift[3];
    u8 path[0x38];
    f32 direction[3];
    u8 pad6C[0x20];
    u8 extra[4];
    u8 *owner;
    u8 ownerId;
    u8 pad95[3];
    f32 scale;
    s8 field9C;
    u8 pad9D;
    s16 field9E;
    u8 chance;
    u8 fieldA1;
    u8 padA2[2];
    s32 fieldA4;
    s8 fieldA8;
    u8 padA9[3];
    s32 handle;
} Game1EF500TrailExt;

typedef struct Game1EF500TrailSpawn {
    u8 field00;
    u8 field01;
    s16 field02;
    s16 field04;
    u8 pad06[2];
    s32 field08;
    s32 field0C;
    u8 field10;
    u8 field11;
    u8 field12;
    u8 field13;
    f32 field14;
    f32 field18;
    Vec3f position;
    f32 field28[6];
    s32 flags;
    u8 field44;
    u8 field45;
    u8 field46;
    u8 field47;
    s32 field48;
    u8 field4C;
    u8 pad4D[7];
    s16 field54;
    s16 field56;
} Game1EF500TrailSpawn;

void *func_151C229C(Vec3f *arg0, Vec3f *arg1, s32 arg2, Vec3f *arg3, u8 arg4, void *sourcePath,
                    f32 arg6, f32 arg7, f32 arg8, f32 arg9, f32 arg10, u8 arg11, u8 *arg12,
                    u8 arg13, u8 arg14, u8 arg15, u8 arg16, u8 arg17, u8 arg18, s8 arg19,
                    s32 arg20, f32 arg21, u8 arg22, s8 arg23, s32 arg24, u8 arg25, s32 arg26) {
    void *result;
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
    ext.chance = (func_150ADA20() & 0xFF) < arg16 ? 1 : 0;
    ext.field9E = 0;
    ext.fieldA1 = 0;
    if (arg2 != 0 && arg3 != NULL) {
        if (!useTarget) {
            if (func_15145128(&arg3->x, &targetDir.x, NULL, NULL) != 0) {
                useTarget = 1;
            } else {
                return NULL;
            }
        }
        from = (void *)arg2;
        dir = &targetDir;
    } else {
        if (arg1 != NULL) {
            if (func_15145128(&arg1->x, &sourceDir.x, NULL, NULL) != 0) {
                useSource = 1;
            } else {
                return NULL;
            }
        }
        from = arg0;
        dir = &sourceDir;
    }
    ext.handle = arg14 ? func_151D5B6C(from, dir, arg12, arg23, 0) : -1;
    if (func_151C4B0C((struct Game1F1F60Hit *)sourcePath, (struct Game1F1F60Hit *)ext.path, arg0,
                      useSource ? &sourceDir : NULL, (f32 *)ext.extra, arg7, arg13, (Vec3f *)arg2,
                      useTarget ? &targetDir : NULL, &ext.flags, 3, arg10, arg12, arg23, arg14, arg15,
                      ext.handle, 0) == 0) {
        return NULL;
    }
    ext.velocity[0] = ext.direction[0] * arg6;
    ext.velocity[1] = ext.direction[1] * arg6;
    ext.velocity[2] = ext.direction[2] * arg6;
    ext.accel[0] = 0.0f;
    ext.accel[1] = 0.0f;
    ext.accel[2] = 0.0f;
    ext.drift[0] = ext.direction[0] * arg9;
    ext.drift[1] = ext.direction[1] * arg9;
    ext.drift[2] = ext.direction[2] * arg9;
    ext.owner = arg12;
    ext.ownerId = (arg12 != NULL) ? arg12[0x3B] : 0x63;
    spawn.field00 = 0x41;
    ext.scale = arg6;
    spawn.field01 = 4;
    spawn.field02 = 0x4503;
    spawn.field04 = 0x12C;
    spawn.field08 = 0;
    spawn.field0C = 0;
    spawn.field10 = 0;
    spawn.field11 = 0;
    spawn.field12 = 0;
    spawn.field13 = 0xFF;
    spawn.field44 = arg11;
    spawn.field45 = 0xFF;
    spawn.field18 = arg9;
    spawn.field14 = arg8;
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
    spawn.field4C = arg22;
    result = func_1513D2F0((s32)&spawn, (s32)D_800A4AA0, 0x16, 0, 0, 0x14, 0, 0, 0, arg24 + 0xB0, arg25, arg26);
    if (result != NULL) {
        u8 failed;

        failed = 0;
        func_10022EC0((u8 *)result + 0x110, &ext, 0xB0);
        func_151C436C((s32)result, (u8 *)result + 0x110, (s32)arg21);
        if (func_151C43E0(result, (u8 *)result + 0x110, arg21) == 0) {
            failed = 1;
        }
        func_151C4510(result, (u8 *)result + 0x110, arg21);
        if (func_151C455C((s32)result, (u8 *)result + 0x110, arg21) == 0) {
            failed = 1;
        }
        if (failed) {
            func_1516972C(result);
            return NULL;
        }
    }
    return result;
}
typedef struct {
    u8 pad00[0x60];
    Vec3f direction;
    u8 pad6C[0x20];
    f32 lifetime;
    u8 pad90[8];
    f32 scale;
    s8 field9C;
    u8 pad9D;
    u16 sound;
    u8 enabled, listener;
} Game1C2734State;

typedef struct {
    u8 pad00[0x34];
    Vec3f position;
} Game1C2734Owner;

typedef struct {
    u8 pad00[0x2F8];
    Vec3f position;
    u8 pad304[0x7C];
    f32 rotation;
    u8 pad384[0x61C];
} Game1C2734Listener;

typedef struct {
    u16 sound, range;
} Game1C2734Sound;

void func_151C436C(s32, void *, s32);
u8 func_151C43E0(void *, u8 *, f32);
void func_151C4510(void *, void *, f32);
s32 func_151C455C(s32, u8 *, f32);
s32 func_1000A420(s32, s32, s32, f32, s32, s32, s32, s32, s32,
                  s32 *, s32 *, s32 *);
s32 func_1000F3D0(u16);
void func_1000F85C(u16, s16, s32);
s32 func_10010F30(s32, u16, u8, s16, s32);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)
extern s32 D_80082FA0, D_800BE9E4;
extern Game1C2734Sound D_8008FBE8[];
extern f32 D_800BE9A4;
extern Game1C2734Listener *D_800DBFF0;

s8 func_151C2734(Game1C2734Owner *arg0) {
    s8 success;
    Game1C2734State *state;
    Game1C2734Listener *selected;
    s32 sound;
    u32 random;
    s32 index;
    f32 dx, dy, dz;
    f32 dot;
    f32 distance;
    s32 pan;
    s32 attenuation;

    state = (Game1C2734State *)((u8 *)arg0 + 0x110);
    success = 1;
    func_151C436C((s32)arg0, state, D_800BE9E4);
    if (func_151C43E0(arg0, (u8 *)state, D_800BE9A4) == 0) {
        success = 0;
    }
    func_151C4510(arg0, state, D_800BE9A4);
    if (func_151C455C((s32)arg0, (u8 *)state, D_800BE9A4) == 0) {
        success = 0;
    }
    if (state->enabled && success == 1) {
        sound = 0;
        selected = NULL;
        if (state->sound == 0) {
            random = func_150ADA20();
            for (index = 0; index <= D_80082FA0; index++) {
                selected = &D_800DBFF0[index];
                dx = selected->position.x - arg0->position.x;
                dy = selected->position.y - arg0->position.y;
                dz = selected->position.z - arg0->position.z;
                dot = state->direction.x * dx + dy * state->direction.y + dz * state->direction.z;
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
                selected = &D_800DBFF0[state->listener];
            } else {
                state->enabled = 0;
            }
        }
        if (selected != NULL) {
            pan = 0x40;
            func_1000A420(arg0->position.x - selected->position.x, arg0->position.y - selected->position.y,
                          arg0->position.z - selected->position.z, selected->rotation,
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
void *func_10022EC0(void *, const void *, u32);
s32 func_15144B34(s32);
void func_151D5D60(void *, s16, s32, void **, u8 *);

typedef struct {
    u8 pad0[0x10];
    Vec3f displacement;
} Game1C2AD0Motion;

typedef struct {
    u8 pad0[0x2C];
    f32 width;
    u8 pad30[4];
    Vec3f position;
    u8 pad40[0x1C];
    u8 alpha;
    u8 pad5D[0x63];
    u8 vertexTemplate[0x40];
    void *buffers[4];
    Game1C2AD0Motion motion;
} Game1C2AD0Strip;

typedef struct Game1C2AD0Vertex {
    s16 x, y, z, flag;
    u8 pad8[7];
    u8 alpha;
} Game1C2AD0Vertex;

void *func_151C2AD0(Game1C2AD0Strip *arg0, s16 arg1) {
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
    Game1C2AD0Motion *motion;
    u8 fresh;
    Vec3f *camera;

    func_151D5D60(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    base = vertices;
    if (vertices != NULL) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->vertexTemplate, 0x40);
            func_10022EC0((u8 *)arg0->buffers[arg1] + 0x40, arg0->vertexTemplate, 0x40);
        }
    } else {
        return NULL;
    }
    motion = &arg0->motion;
    camera = (Vec3f *)func_15144B34(arg1);
    start = arg0->position;
    end.x = arg0->position.x - motion->displacement.x;
    end.y = arg0->position.y - motion->displacement.y;
    end.z = arg0->position.z - motion->displacement.z;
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
s32 func_151C2E4C(void *arg0, void *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0) == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 0xFF) {
        return 0;
    }
    return 1;
}
s32 func_151C2E94(void *arg0, void *arg1) {
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *)((u8 *)arg0 + 0) == 0) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg0 + 4) == 0xFF) {
        return 0;
    }
    if (*(u8 *)((u8 *)arg0 + 0x127) == 0xFF) {
        return 0;
    }
    return 1;
}
void func_151D4DAC(s32, s32, s32, s32, s32, s32, void *, s32, s32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);

void func_151C2EF0(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4, s32 arg5) {
    func_151D4DAC(arg0, arg1, arg3, arg4, arg5, *(s32 *)((u8 *)arg2 + 0x1B4), (u8 *)arg2 + 0x170, *(u8 *)((u8 *)arg2 + 0xC), *(u8 *)((u8 *)arg2 + 1));
}

typedef struct Game1EF500EmitterParticle {
    s32 field0;
    s32 field4;
    Vec3f position8;
    f32 field14;
    f32 field18;
    f32 field1C;
    f32 field20;
    f32 field24;
    f32 field28;
    s16 field2C;
    s16 field2E;
    s16 field30;
    s16 field32;
    s32 field34;
    s32 field38;
    s16 field3C;
    s16 field3E;
    s16 field40;
    u8 fields42[23];
    s32 field5C;
    s32 field60;
    s16 field64;
    s16 field66;
    s16 field68;
    u8 field6A;
    f32 field6C;
    s8 fields70[4];
} Game1EF500EmitterParticle;

typedef struct Game1EF500EmitterLight {
    u8 field0;
    s8 field1;
    s16 field2;
    u8 field4;
} Game1EF500EmitterLight;

typedef struct Game1EF500EmitterState {
    u8 pad0[0x30];
    Vec3f position30;
    u8 pad3C[0x24];
    Vec3f position60;
    Vec3f vector6C;
    u8 pad78[0x10];
    s32 field88;
} Game1EF500EmitterState;

typedef struct Game1EF500EmitterOwner {
    u8 pad0;
    u8 field1;
    u8 pad2[0xA];
    u8 fieldC;
    u8 padD[0x103];
    Game1EF500EmitterState state110;
} Game1EF500EmitterOwner;

s32 func_15102920(f32, u8, void *, void *, s16, u8, u8, s32, u8, s32);
s32 func_151602C0(u8 *, s32 *, s32, s32, s32, s32, s32, s32, s32, s32, s32);
void func_15152B38(void *, u8, s32);
f32 func_150ADA68();
extern f32 D_800AAA3C;
extern f32 D_800AAA40;
extern u8 D_800DCA20;
extern f32 D_800DCA24;

void func_151C2F48(Game1EF500EmitterOwner *arg0) {
    Game1EF500EmitterState *state;
    Game1EF500EmitterLight light;
    s32 coordinates[3];

    state = &arg0->state110;
    func_15102920(func_150ADA68() * 30.0f + 8.0f, 0xFF, &state->vector6C, &state->position30,
                 (func_150ADA20() % 46U) + 0x19, 1, 1, state->field88,
                 arg0->fieldC, arg0->field1);
    if (func_150ADA68() < D_800AAA3C * D_800DCA24) {
        light.field0 = 3;
        light.field1 = -1;
        light.field2 = (func_150ADA20() % 7U) + 4;
        light.field4 = 0;
        coordinates[0] = (s32)state->position30.x;
        coordinates[1] = (s32)state->position30.y;
        coordinates[2] = (s32)state->position30.z;
        func_151602C0((u8 *)&light, coordinates, (func_150ADA20() % 9U) + 0xC,
                     0xFF, 0xFF, 0xFF, 0xFF, 0, 0, arg0->fieldC, arg0->field1);
        {
            Game1EF500EmitterParticle descriptor;

            descriptor.field0 = 5 >> D_800DCA20;
            descriptor.field4 = 4 >> D_800DCA20;
            descriptor.position8 = state->position30;
            descriptor.field14 = 8.25f;
            descriptor.field18 = D_800AAA40;
            descriptor.field1C = 0.0f;
            descriptor.field20 = 0.0f;
            descriptor.field24 = 7.0f;
            descriptor.field28 = 16.0f;
            descriptor.field2C = 0;
            descriptor.field2E = 0xFF;
            descriptor.field30 = -0x3D;
            descriptor.field32 = 0x50;
            descriptor.field34 = 3;
            descriptor.field38 = 1;
            descriptor.field3C = 0xC;
            descriptor.field3E = 0xA;
            descriptor.field40 = 1;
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
            descriptor.field5C = 0x200005;
            descriptor.field60 = 0x60600;
            descriptor.field64 = 0xA;
            descriptor.field66 = 0x19;
            descriptor.field68 = 1;
            descriptor.field6A = 0;
            descriptor.field6C = 1.0f;
            descriptor.fields70[0] = -1;
            descriptor.fields70[1] = 0;
            descriptor.fields70[2] = -1;
            descriptor.fields70[3] = -1;
            func_15152B38(&descriptor, arg0->fieldC, arg0->field1);
        }
    }
}
typedef struct Game1EF500EmitterSpawn {
    s32 field0;
    s32 field4;
    s16 field8;
    s16 fieldA;
    s32 fieldC;
    s32 field10;
    u8 colors14[9];
    u8 field1D;
    s16 field1E;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    f32 field2C;
    Vec3f position30;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    f32 field50;
    f32 field54;
    s32 field58;
    s32 field5C;
    s8 fields60[6];
    /* The constructor copies a full 0x70-byte record; these fields are unused here. */
    u8 fields66[0xA];
} Game1EF500EmitterSpawn;

extern f32 D_800AAA54;
extern f32 D_800AAA58;
extern f32 D_800AAA5C;
extern f32 D_800AAA60;

extern f32 D_800AAA44;
extern f32 D_800AAA48;
extern f32 D_800AAA4C;
extern f32 D_800AAA50;

void func_151C329C(Vec3f *arg0, u8 arg1, s32 arg2) {
    Game1EF500EmitterParticle descriptor;
    Game1EF500EmitterSpawn spawn;
    Game1EF500EmitterLight light;
    s32 coordinates[3];

    descriptor.field0 = 5;
    descriptor.field4 = 7;
    descriptor.position8 = *arg0;
    descriptor.field14 = D_800AAA44;
    descriptor.field18 = D_800AAA48;
    descriptor.field1C = D_800AAA4C;
    descriptor.field20 = D_800AAA50;
    descriptor.field24 = 15.0f;
    descriptor.field28 = 30.0f;
    descriptor.field2C = 0;
    descriptor.field2E = 0xFF;
    descriptor.field30 = -0x40;
    descriptor.field32 = 0x50;
    descriptor.field34 = 3;
    descriptor.field38 = 1;
    descriptor.field3C = 0x14;
    descriptor.field3E = 0xF;
    descriptor.field40 = 1;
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
    descriptor.field5C = 0x200005;
    descriptor.field60 = 0x60600;
    descriptor.field64 = 8;
    descriptor.field66 = 0x1F;
    descriptor.field68 = 1;
    descriptor.field6A = 0;
    descriptor.field6C = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg1, arg2);
    spawn.field1D = 0x2B;
    spawn.field8 = 0x4403;
    spawn.field0 = 0x200005;
    spawn.field4 = 0x20000;
    spawn.fieldA = (func_150ADA20() % 7U) + 6;
    spawn.fieldC = 0;
    spawn.field10 = 0;
    spawn.colors14[0] = 0xFF;
    spawn.colors14[1] = 0xFF;
    spawn.colors14[2] = 0xFF;
    spawn.colors14[3] = 0xFF;
    spawn.colors14[4] = 0xFF;
    spawn.colors14[5] = 0xFF;
    spawn.colors14[6] = 0xFF;
    spawn.colors14[7] = 0xFF;
    spawn.colors14[8] = 0xFF;
    spawn.field28 = spawn.field2C = func_150ADA68() * 196.0f + 106.0f;
    spawn.position30 = *arg0;
    spawn.field1E = 3;
    spawn.field20 = 0x55;
    spawn.field22 = 1;
    spawn.field3C = 0.0f;
    spawn.field40 = 0.0f;
    spawn.field44 = 0.0f;
    spawn.field48 = 0.0f;
    spawn.field4C = 0.0f;
    spawn.field50 = 0.0f;
    spawn.field54 = 0.0f;
    spawn.field24 = 1.0f;
    spawn.field58 = 1 | ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.fields60[0] = 6;
    spawn.fields60[1] = 6;
    spawn.fields60[2] = -1;
    spawn.fields60[3] = -1;
    spawn.fields60[4] = -1;
    spawn.fields60[5] = 4;
    func_15130280(&spawn, 1, 0, 0, arg1, arg2);
    light.field0 = 3;
    light.field1 = -1;
    light.field2 = (func_150ADA20() % 7U) + 6;
    light.field4 = 0;
    coordinates[0] = (s32)arg0->x;
    coordinates[1] = (s32)arg0->y;
    coordinates[2] = (s32)arg0->z;
    func_151602C0((u8 *)&light, coordinates, (func_150ADA20() & 1) + 5,
                 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, arg2);
}
void func_151C36D8(Vec3f *arg0, u8 arg1, s32 arg2) {
    Game1EF500EmitterParticle descriptor;
    Game1EF500EmitterSpawn spawn;
    Game1EF500EmitterLight light;
    s32 coordinates[3];

    descriptor.field0 = 8;
    descriptor.field4 = 6;
    descriptor.position8 = *arg0;
    descriptor.field14 = D_800AAA54;
    descriptor.field18 = D_800AAA58;
    descriptor.field1C = D_800AAA5C;
    descriptor.field20 = D_800AAA60;
    descriptor.field24 = 10.0f;
    descriptor.field28 = 8.0f;
    descriptor.field2C = 0;
    descriptor.field2E = 0xFF;
    descriptor.field30 = -0x40;
    descriptor.field32 = 0x50;
    descriptor.field34 = 3;
    descriptor.field38 = 0;
    descriptor.field3C = 0xF;
    descriptor.field3E = 0xA;
    descriptor.field40 = 1;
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
    descriptor.field5C = 0x200005;
    descriptor.field60 = 0x60600;
    descriptor.field64 = 8;
    descriptor.field66 = 0x1F;
    descriptor.field68 = 1;
    descriptor.field6A = 0;
    descriptor.field6C = 1.0f;
    descriptor.fields70[0] = -1;
    descriptor.fields70[1] = 0;
    descriptor.fields70[2] = -1;
    descriptor.fields70[3] = -1;
    func_15152B38(&descriptor, arg1, arg2);
    spawn.field1D = 0x2B;
    spawn.field8 = 0x4403;
    spawn.field0 = 0x200005;
    spawn.field4 = 0x20000;
    spawn.fieldA = (func_150ADA20() % 5U) + 4;
    spawn.fieldC = 0;
    spawn.field10 = 0;
    spawn.colors14[0] = 0xFF;
    spawn.colors14[1] = 0xFF;
    spawn.colors14[2] = 0xFF;
    spawn.colors14[3] = 0xFF;
    spawn.colors14[4] = 0xFF;
    spawn.colors14[5] = 0xFF;
    spawn.colors14[6] = 0xFF;
    spawn.colors14[7] = 0xFF;
    spawn.colors14[8] = 0xFF;
    spawn.field28 = spawn.field2C = func_150ADA68() * 60.0f + 80.0f;
    spawn.position30 = *arg0;
    spawn.field1E = 2;
    spawn.field20 = 0x7F;
    spawn.field22 = 1;
    spawn.field3C = 0.0f;
    spawn.field40 = 0.0f;
    spawn.field44 = 0.0f;
    spawn.field48 = 0.0f;
    spawn.field4C = 0.0f;
    spawn.field50 = 0.0f;
    spawn.field54 = 0.0f;
    spawn.field24 = 1.0f;
    spawn.field58 = 1 | ((func_150ADA20() & 1) ? 0x40 : 0) | ((func_150ADA20() & 1) ? 0x80 : 0) | 0x8000 | 0x4000 | 0x200;
    spawn.fields60[0] = 6;
    spawn.fields60[1] = 6;
    spawn.fields60[2] = -1;
    spawn.fields60[3] = -1;
    spawn.fields60[4] = -1;
    spawn.fields60[5] = 4;
    func_15130280(&spawn, 1, 0, 0, arg1, arg2);
    light.field0 = 3;
    light.field1 = -1;
    light.field2 = (func_150ADA20() % 7U) + 6;
    light.field4 = 0;
    coordinates[0] = (s32)arg0->x;
    coordinates[1] = (s32)arg0->y;
    coordinates[2] = (s32)arg0->z;
    func_151602C0((u8 *)&light, coordinates, (func_150ADA20() & 1) + 5,
                 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, (s32)arg1, arg2);
}
typedef struct Game1EF500ImpactEffect {
    s32 flags;
    s16 duration;
    u8 kind;
    u8 field7;
    s32 field8;
    s32 fieldC;
    u8 field10, field11, field12, field13;
    u8 field14, field15, field16, field17;
    s32 field18;
    u8 unk_1C[4];
    u8 field20;
    u8 unk_21;
    s16 field22;
    s16 field24;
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
extern s32 D_800BE9F0;

void func_151C3B0C(Game1EF500EmitterOwner *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, u8 arg6, u8 arg7) {
    Game1EF500EmitterState *state;
    s32 kind;
    s32 type;

    state = &arg0->state110;
    kind = state->field88 & 0x1F;
    if (D_800BE9F0 == 0x2B || D_800BE9F0 == 0x30) {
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
    } else if (kind == 0xB && D_800BE9F0 == 4) {
        type = 1;
    } else if ((kind == 1 || kind == 0xA) && D_800BE9F0 == 0xE) {
        type = 2;
    } else if (D_800BE9F0 == 0x34) {
        type = 3;
    } else if (D_800BE9F0 == 0x27) {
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
        effect.kind = kinds[type];
        effect.field7 = 0;
        effect.flags = (D_800BE616 ? 0x20000 : 0) | 0xBF01;
        effect.duration = (func_150ADA20() % 61U) + 0x3C;
        effect.field8 = 0;
        effect.fieldC = 0;
        effect.field10 = (func_150ADA20() % 56U) + 0xC8;
        isLarge = (type == 4);
        effect.field11 = 0xFF;
        effect.field12 = 0;
        effect.field13 = 0;
        effect.field14 = 0;
        effect.field15 = 0xFF;
        effect.field18 = ((isLarge ? 0x48 : 0x3B) << 16) + 2;
        effect.field16 = 0;
        effect.field17 = isLarge ? 6 : 7;
        effect.field20 = arg5;
        effect.field22 = 0x20;
        effect.field24 = 7;
        func_1513C650((s32)&effect, 0, 0, (s32)&state->vector6C,
                      state->position30.x, state->position30.y, state->position30.z,
                      scale, scale, func_150ADA20() & 0xFF, 0, 0, 0, 0, arg0->fieldC, arg0->field1);
    }
    if (func_150ADA68() < arg2) {
        Game1EF500TrailSpawn spawn;
        const s32 kinds[6] = { 0x6D, 0x6D, 0x6E, 0x6E, 0x6D, 0x6D };

        spawn.field00 = kinds[type];
        spawn.field01 = 0;
        spawn.field02 = 0x3B03;
        spawn.field04 = (func_150ADA20() % 6U) + 0xD;
        spawn.field08 = 0;
        spawn.field0C = 0;
        spawn.field10 = 0xFF;
        spawn.field11 = 0xFF;
        spawn.field12 = 0xFF;
        spawn.field13 = 0xFF;
        spawn.field14 = func_150ADA68() * 5.0f + 7.0f;
        spawn.field18 = func_150ADA68() * 40.0f + 10.0f;
        spawn.position = state->position30;
        spawn.field28[0] = state->position30.x - state->position60.x;
        spawn.field28[1] = state->position30.y - state->position60.y;
        spawn.field28[2] = state->position30.z - state->position60.z;
        spawn.field28[3] = 1.27f;
        spawn.field28[4] = 1.0f;
        spawn.field28[5] = 56.82f;
        spawn.flags = (D_800BE616 ? 0x40000000 : 0) | 0x08DC0009;
        spawn.field44 = (func_150ADA20() % 76U) + 0xB4;
        spawn.field45 = 0xFF;
        spawn.field46 = 0;
        spawn.field47 = 7;
        spawn.field48 = 0;
        spawn.field4C = arg7;
        spawn.field54 = 8;
        spawn.field56 = 0x1F;
        func_1513D2F0((s32)&spawn, (s32)D_800A4AA0, 0x22, 0, 0, 0x1C, 2, 0, 0, 0, arg0->fieldC, arg0->field1);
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
        burst.position = state->position30;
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
        func_15153634(&burst, arg6, arg0->fieldC, arg0->field1);
    }
    if (func_150ADA68() < arg4) {
        Game1EF500EmitterLight light;
        s32 coordinates[3];
        const u8 colors[2][3] = { { 0xFF, 0xFF, 0xFF }, { 0xFF, 0xA7, 0xA7 } };
        u8 choice;

        light.field0 = 3;
        light.field1 = -1;
        light.field2 = (func_150ADA20() % 6U) + 3;
        light.field4 = 0;
        coordinates[0] = (s32)state->position30.x;
        coordinates[1] = (s32)state->position30.y;
        coordinates[2] = (s32)state->position30.z;
        choice = func_150ADA20() & 1;
        func_151602C0((u8 *)&light, coordinates, (func_150ADA20() % 6U) + 0xA,
                      colors[choice][0], colors[choice][1], colors[choice][2], 0xFF, 0, 0,
                      arg0->fieldC, arg0->field1);
    }
}

void func_151C436C(s32 arg0, void *arg1, s32 arg2) {
    while (arg2 > 0) {
        arg2--;
        *(f32 *)((u8 *)arg1 + 0x10) += (*(f32 *)((u8 *)arg1 + 0x1C) - *(f32 *)((u8 *)arg1 + 0x10)) * 0.228659f;
        *(f32 *)((u8 *)arg1 + 0x14) += (*(f32 *)((u8 *)arg1 + 0x20) - *(f32 *)((u8 *)arg1 + 0x14)) * 0.228659f;
        *(f32 *)((u8 *)arg1 + 0x18) += (*(f32 *)((u8 *)arg1 + 0x24) - *(f32 *)((u8 *)arg1 + 0x18)) * 0.228659f;
    }
}
typedef struct Game1EF500Hit {
    s32 surface;
    u8 pad04[4];
    Vec3f position;
    u8 pad14[0xC];
    Vec3f normal;
    u8 pad2C[0x2D];
    u8 status;
    u8 pad5A[0xA];
} Game1EF500Hit;

u8 func_151C43E0(void *arg0, u8 *arg1, f32 arg2) {
    u8 result;
    void *object;
    Game1EF500TrailExt *ext = (Game1EF500TrailExt *)arg1;
    u8 flags;
    f32 limit;
    f32 amount;
    Game1EF500Hit hit;

    result = 1;
    object = ext->owner;
    flags = ext->flags;
    if (flags & 4) {
        limit = *(f32 *)ext->extra;
        if (limit < arg2) {
            amount = ext->scale * limit;
        } else {
            amount = ext->scale * arg2;
        }
        if (amount != 0.0f) {
            Vec3f *pos = (Vec3f *)((u8 *)arg0 + 0x34);
            f32 *dir = ext->direction;

            func_15081690(object, pos->x, pos->y,
                          pos->z, dir[0], dir[1],
                          dir[2], &hit, amount, 1, 0, !(ext->flags & 8),
                          ext->fieldA8, 0, ext->handle);
            if (hit.status >= 2) {
                func_151C2EF0(hit.surface, (s32)object, arg0, (s32)&hit.position, (s32)&hit.normal, (s32)&hit);
                result = 0;
            }
        }
    }
    return result;
}
void func_151C4510(void *arg0, void *arg1, f32 arg2) {
    *(f32 *)((u8 *)arg0 + 0x34) = (f32) ((*(f32 *)((u8 *)arg1 + 4) * arg2) + *(f32 *)((u8 *)arg0 + 0x34));
    *(f32 *)((u8 *)arg0 + 0x38) = (f32) ((*(f32 *)((u8 *)arg1 + 8) * arg2) + *(f32 *)((u8 *)arg0 + 0x38));
    *(f32 *)((u8 *)arg0 + 0x3C) = (f32) ((*(f32 *)((u8 *)arg1 + 0xC) * arg2) + *(f32 *)((u8 *)arg0 + 0x3C));
}
typedef void (*Game1EF500TimerCallback)(void *, s32);
typedef void (*Game1EF500DoneCallback)(s32);
extern Game1EF500DoneCallback D_8008FBD0[];
extern s32 D_800DBEF4;
extern Game1EF500TimerCallback D_800E0940;

s32 func_151C455C(s32 arg0, u8 *arg1, f32 arg2) {
    s32 temp_v1;
    s32 var_v1;
    s8 temp_v0;

    var_v1 = 1;
    *(f32 *)(arg1 + 0x8C) -= arg2;
    if (*(f32 *)(arg1 + 0x8C) <= 0.0f) {
        if ((D_800E0940 != 0) && (arg1[0] & 1)) {
            temp_v1 = *(s32 *)(arg1 + 0x84);
            if (temp_v1 != 0) {
                D_800E0940(arg1 + 0x30, (temp_v1 - D_800DBEF4) / 160);
            }
        }
        if (arg1[0] & 2) {
            temp_v0 = *(s8 *)(arg1 + 0x9C);
            if (temp_v0 != -1) {
                D_8008FBD0[temp_v0](arg0);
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

extern f32 D_800AAA80;
extern f32 D_800AAA84;
extern s32 D_800BE9E4;

void func_151C4644(Game1EF500TimedOwner *arg0) {
    u8 *object;
    f32 values[17];
    Game1EF500TimedEmitter *emitter;

    emitter = &arg0->emitter;
    arg0->emitter.timer -= (u32)D_800BE9E4;
    if (arg0->emitter.timer < 0) {
        values[0] = emitter->field1C;
        values[1] = emitter->field20;
        values[2] = func_150ADA68() * emitter->spread;
        values[3] = func_150ADA68() * emitter->spread;
        values[4] = func_150ADA68() * D_800AAA80;
        values[5] = func_150ADA68() * D_800AAA84;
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
        object = func_15149130((s16)((func_150ADA20() % (u32)(emitter->lifeRange + 1)) + emitter->minimumLife),
                               -1, 0x2B, -1, 1, 0, 0x44, arg0->group, arg0->category);
        if (object != 0) {
            func_10022EC0(object + 0x28, values, 0x44);
        }
        emitter->timer = (func_150ADA20() % ((u32)emitter->delayRange + 1)) + emitter->minimumDelay;
    }
}

/*
 * This unit's complete .data section, 0x8008FBD0-0x8008FC08 plus end-of-object
 * padding to 0x8008FC10: the done callback table and eight sound/range pairs.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
Game1EF500DoneCallback D_8008FBD0[] = {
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
