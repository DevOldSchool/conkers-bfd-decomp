#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1BF090.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_composite_emitter_timed_groups.md
 */

/* Offset, then colour, size, life and speed parameters of four effect kinds.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A8030[4] = {
    { 0.0f, -6.0f, 9.0f },
    { 0.0f, 12.0f, 30.0f },
    { 0.0f, -12.0f, 24.0f },
    { 0.0f, 0.0f, -91.0f },
};
const u8 D_800A8060[4] = { 15, 5, 8, 2 };
const f32 D_800A8064[4] = { 0.110549994f, 0.39999998f, 0.110549994f, 0.110549994f };
const f32 D_800A8074[4] = { 0.35678f, 0.48718f, 0.35678f, 0.35678f };
const f32 D_800A8084[4] = { -0.259f, -0.65500003f, -0.259f, -0.259f };
const f32 D_800A8094[4] = { 0.10300001f, 0.30200002f, 0.10300001f, 0.10300001f };
const s16 D_800A80A4[4] = { 40, 25, 40, 50 };
const s16 D_800A80AC[4] = { 0, 15, 0, 30 };
const f32 D_800A80B4[4] = { 126.1f, 350.6f, 126.1f, 124.0f };
const f32 D_800A80C4[4] = { 146.0f, 206.7f, 146.0f, 176.2f };
const f32 D_800A80D4[4] = { 0.011000001f, 0.006f, 0.011000001f, 0.011000001f };
const u8 D_800A80E4[4] = { 4, 4, 4, 2 };

typedef struct Game1BF090Payload {
    void *owner;
    u8 mode;                // the unique_id of owner
    u8 pad5[3];
    Vec3i origin;
    s32 radius;
    f32 zero;
    f32 start;
    f32 end;
    u8 scratch[0x24];
    f32 scaleX;
    f32 scaleY;
    s16 field50;
    s16 field52;
    u8 field54;
    u8 field55;
    u8 pad56[2];
    f32 scaleZ;
    f32 field5C;
    f32 field60;
    u8 field64;
    u8 pad65[3];
} Game1BF090Payload;

void func_1504715C(void *, void *);
void *func_10022EC0(void *, const void *, u32);

s32 func_15191BE0(struct127 *owner, Vec3i *arg1, u8 arg2,
                  f32 start, f32 end, s16 arg5, f32 scaleX, f32 scaleY,
                  s16 arg8, s16 arg9, u8 arg10, u8 arg11, f32 scaleZ,
                  f32 arg13, f32 arg14, u8 arg15, u8 arg16, s32 group) {
    TimedEffect *effect;
    Game1BF090Payload payload;

    if (owner == 0) {
        return 0;
    }
    payload.owner = owner;
    payload.mode = owner->unique_id;
    payload.origin = *arg1;
    payload.radius = arg2 << 6;
    payload.zero = 0.0f;
    payload.start = start;
    payload.end = end;
    func_1504715C(payload.scratch, owner);
    payload.scaleX = scaleX;
    payload.scaleY = scaleY;
    payload.field50 = arg8;
    payload.field52 = arg9;
    payload.field54 = arg10;
    payload.field55 = arg11;
    payload.scaleZ = scaleZ;
    payload.field5C = arg13;
    payload.field60 = arg14;
    payload.field64 = arg15;
    effect = func_15149130((arg5 == -1) ? 0x12C : arg5, -1, 0x1D, -1, (arg5 == -1) ? 0 : 1, 0x1D, 0x68, arg16, group);
    if (effect != 0) {
        func_10022EC0(effect + 1, &payload, 0x68);
    }
    return (s32)effect;
}
struct Game1BF090Packed;
f32 func_150ADA68(void);
void func_15143134(const f32 *, f32 *, s32);
s32 func_1514672C(f32 *);
s32 func_15046F84(f32 *, u16, f32, void *);
void *func_1519203C(Vec3i *, Vec3i *, f32, s32, s32,
                    s32, f32, s32, f32, struct Game1BF090Packed *, s32, s32, s32);

void func_15191D54(u8 *arg0) {
    f32 limit;
    f32 height;
    Vec3i position;
    s32 enabled;
    Vec3i direction;
    f32 (*transform)[4][4];
    struct127 *owner;
    Game1BF090Payload *payload;

    owner = *(struct127 **)((TimedEffect *)arg0 + 1);
    payload = (Game1BF090Payload *)((TimedEffect *)arg0 + 1);
    if (owner->interaction_state == 0 || owner->unique_id != payload->mode) {
        ((TimedEffect *)arg0)->timer = -1;
        return;
    }
    payload->zero += (payload->start + func_150ADA68() * payload->end) * D_800BE9A4;
    if (payload->zero > 1.0f) {
        transform = owner->jointMatrices;
        if (transform != NULL) {
            func_15143134((f32 *)&payload->origin, (f32 *)&position, (s32)((u8 *)transform + payload->radius));
            if (payload->field60 > 0.0f) {
                if (func_1514672C((f32 *)&position) == 0) {
                    height = -9500.0f;
                } else {
                    limit = -9500.0f;
                    height = (func_15046F84((f32 *)&position, 0, limit, payload->scratch) != 0) ? *(f32 *)payload->scratch : limit;
                }
            } else {
                height = -9500.0f;
            }
            do {
                limit = func_150ADA68();
                enabled = (limit < payload->field60) ? 1 : 0;
                ((f32 *)&direction)[0] = 0.0f;
                ((f32 *)&direction)[1] = 0.0f;
                ((f32 *)&direction)[2] = 0.0f;
                func_1519203C(&position, &direction,
                    func_150ADA68() * payload->scaleY + payload->scaleX,
                    (s16)(func_150ADA20() % (u32)(payload->field52 + 1) + payload->field50),
                    func_150ADA20() % (u32)(payload->field55 + 1) + payload->field54,
                    0xFF, func_150ADA68() * payload->field5C + payload->scaleZ,
                    enabled, height, (struct Game1BF090Packed *)(payload->scratch + 4),
                    payload->field64, arg0[0xC], arg0[1]);
                payload->zero -= 1.0f;
            } while (payload->zero > 1.0f);
            return;
        }
        if (payload->zero > 1.0f) {
            do {
                payload->zero -= 1.0f;
            } while (payload->zero > 1.0f);
        }
    }
}

typedef struct Game1BF090Spawn {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes, lifetime;
    s32 frame, frameSpeed;
    u8 color[4];
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, count;
    f32 scale, halfWidth, halfHeight;
    Vec3i position;
    f32 offset[3];
    Vec3i direction;
    f32 gravity;
    s32 flags;
    u8 pad5C[4];
    u8 channel0, channel1, updateCallback;
    s8 expiredCallback, drawCallback;
    u8 callbackSet;
    u8 pad66[0xA];
} Game1BF090Spawn;

typedef struct Game1BF090Packed {
    u8 bytes[16];
    u16 last;
} Game1BF090Packed;

typedef struct Game1BF090Fragment {
    f32 scale;
    u8 random[4];
    f32 scaleX, scaleY, height;
    Game1BF090Packed body;
    u8 kind;
} Game1BF090Fragment;

f32 func_150ADA68(void);
void *func_15130374(s32, u8, s32, u8, s32);

void *func_1519203C(Vec3i *position, Vec3i *direction,
                    f32 speed, s32 lifetime, s32 mode, s32 group,
                    f32 scale, s32 unused, f32 height, Game1BF090Packed *body,
                    s32 kind, s32 priority, s32 owner) {
    SpriteEffect *effect;
    Game1BF090Spawn spawn;
    Game1BF090Fragment fragment;
    s32 second;
    s32 first;

    spawn.modes = 0x4401;
    spawn.geometrySet = 0x200005;
    spawn.geometryClear = 0;
    spawn.frame = 0;
    spawn.frameSpeed = 0;
    spawn.color[0] = 0;
    spawn.color[1] = 0;
    spawn.color[2] = 0;
    spawn.color[3] = 0xFF;
    spawn.red2 = 0;
    spawn.green2 = 0;
    spawn.blue2 = 0;
    spawn.alpha = ((u8 *)&mode)[3];
    spawn.intensity = ((u8 *)&group)[3];
    spawn.position = *position;
    spawn.offset[0] = 0.0f;
    spawn.offset[1] = 0.0f;
    spawn.offset[2] = 0.0f;
    spawn.direction = *direction;
    spawn.gravity = speed;
    spawn.count = 1;
    spawn.scale = 1.0f;
    if (func_150ADA20() & 1) {
        first = 0x40;
    } else {
        first = 0;
    }
    if (func_150ADA20() & 1) {
        second = 0x80;
    } else {
        second = 0;
    }
    spawn.flags = second | 0xC207 | first | 0x10000;
    spawn.lifetime = (s16)lifetime + 0x12;
    spawn.fadeTime = 0x12;
    spawn.fadeRate = 0xE;
    spawn.channel0 = 6;
    spawn.channel1 = 8;
    spawn.updateCallback = 0xF;
    spawn.expiredCallback = -1;
    spawn.drawCallback = -1;
    spawn.callbackSet = 3;
    fragment.random[0] = func_150ADA20() & 0xFF;
    fragment.random[1] = func_150ADA20() & 0xFF;
    spawn.texture = D_8008FCD0[((u8 *)&kind)[3]]();
    spawn.halfHeight = scale;
    spawn.halfWidth = scale;
    fragment.scale = scale;
    fragment.random[2] = func_150ADA20() % 6U + 5;
    fragment.random[3] = func_150ADA20() % 6U + 5;
    fragment.scaleX = (func_150ADA68() * 0.25f + 0.2f) * fragment.scale;
    fragment.scaleY = (func_150ADA68() * 0.25f + 0.2f) * fragment.scale;
    fragment.height = height;
    fragment.body = *body;
    fragment.kind = ((u8 *)&kind)[3];
    effect = func_15130374((s32)&spawn, 1, 0x28, ((u8 *)&priority)[3], owner);
    if (effect != 0) {
        func_10022EC0(effect + 1, &fragment, 0x28U);
    }
    return effect;
}
/* The payload of sprites whose half sizes func_15131C84 makes swing. */
typedef struct Game1BF090Pulse {
    f32 base;
    u8 phase[2];
    s8 phaseStep[2];
    f32 amplitude[2];
} Game1BF090Pulse;

void func_15131C84(u8 *, s8 *, f32, f32 *, f32 *, f32 *);

s32 func_15192308(s32 arg0, s32 arg1) {
    Game1BF090Pulse *pulse = (Game1BF090Pulse *)((SpriteEffect *)arg0 + 1);

    func_15131C84(pulse->phase, pulse->phaseStep, pulse->base, pulse->amplitude, &((SpriteEffect *)arg0)->halfWidth, &((SpriteEffect *)arg0)->halfHeight);
    return 1;
}
typedef struct Game1BF090FloatVector {
    f32 values[3];
} Game1BF090FloatVector;

typedef struct Game1BF090Emitter {
    f32 scale;
    u8 pad4[0xC];
    f32 height;
    u8 data[0x12];
    u8 kind;
} Game1BF090Emitter;

typedef struct Game1BF090Effect {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 mode;
    u8 padD[0x1E];
    u8 index;
    u8 pad2C[0x14];
    f32 position[3];
    u8 pad4C[0x5C];
    Game1BF090Emitter emitter;
} Game1BF090Effect;

void func_151D9B8C(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
void *func_151DA6F8(f32 *, f32 *, f32, s16, u8, f32, s32, u8, f32, f32, u8, u8, s32, s16, s16, s32, u8, s32);
f32 func_150ADA68(void);

s32 func_15192358(s32 arg0, s32 arg1) {
    u8 result;
    f32 factor;
    Game1BF090FloatVector position;
    Game1BF090FloatVector direction;
    f32 size_random;
    f32 speed_random;
    f32 angle_random;
    register u32 count_random;
    u32 duration_random;
    Game1BF090Emitter *emitter;

    result = 1;
    emitter = &((Game1BF090Effect *)arg0)->emitter;
    if (((Game1BF090Effect *)arg0)->position[1] < ((Game1BF090Effect *)arg0)->emitter.height) {
        result = 0;
        position.values[0] = ((Game1BF090Effect *)arg0)->position[0];
        position.values[1] = emitter->height + 2.0f;
        position.values[2] = ((Game1BF090Effect *)arg0)->position[2];
        func_151D9B8C(emitter->kind, emitter->scale * 0.08308f,
                      ((Game1BF090Effect *)arg0)->index, (s32)emitter->data, (f32 *)&position,
                      100, 0, 1, 0, ((Game1BF090Effect *)arg0)->mode,
                      ((Game1BF090Effect *)arg0)->group);
        angle_random = func_150ADA68();
        speed_random = func_150ADA68();
        size_random = func_150ADA68();
        factor = 0.001f;
        func_151436B4(angle_random * 6.2831855f,
                      (speed_random * 1000.0f + -1207.0f) * factor,
                      (size_random * 3557.0f + 5336.0f) * factor,
                      (f32 *)&direction);
        size_random = func_150ADA68();
        duration_random = func_150ADA20();
        count_random = func_150ADA20();
        factor = 1.0f;
        func_151DA6F8((f32 *)&position, (f32 *)&direction, size_random * 0.20600002f + 0.20600002f,
                      (s16)(duration_random % 21U + 35), ((Game1BF090Effect *)arg0)->index,
                      emitter->scale * 0.02495f, count_random % 7U + 5, 0,
                      factor, factor, 1, emitter->kind, 0, 0x10, 0xF, 0,
                      ((Game1BF090Effect *)arg0)->mode, ((Game1BF090Effect *)arg0)->group);
    }
    return result;
}
s32 func_15192308(s32, s32);                        /* extern */
s32 func_15192358(s32, s32);                        /* extern */

s32 func_1519257C(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 var_v1;

    temp_v0 = func_15192308(arg0, arg1);
    var_v1 = temp_v0 & 0xFF;
    if (temp_v0 != 0) {
        var_v1 = func_15192358(arg0, arg1) & 0xFF;
    }
    return var_v1;
}

s32 func_15191BE0(struct127 *, Vec3i *, u8, f32, f32, s16,
                  f32, f32, s16, s16, u8, u8, f32, f32, f32,
                  u8, u8, s32);

s32 func_151925C4(struct127 *owner, s16 arg1, u8 arg2, s32 group) {
    s32 kind;
    s32 result;
    u8 mode;

    if (owner == 0) {
        return 0;
    }
    kind = -1;
    result = 0;
    switch (owner->id) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
        kind = 0;
        break;
    case 0x10:
        kind = 1;
        break;
    case 0x58:
        kind = 2;
        break;
    case 0x79:
        kind = 3;
        break;
    }
    if (kind != -1) {
        result = func_15191BE0(owner, (Vec3i *)&D_800A8030[kind],
                               D_800A8060[kind], D_800A8064[kind],
                               D_800A8074[kind], arg1,
                               D_800A8084[kind], D_800A8094[kind],
                               D_800A80A4[kind], D_800A80AC[kind],
                               0x64, 0x9B, D_800A80B4[kind],
                               D_800A80C4[kind], D_800A80D4[kind],
                               D_800A80E4[kind], arg2, group);
    }
    return result;
}
void func_1519277C(s32 arg0, s32 arg1, u8 arg2) {
    func_15169850(arg1, arg2, arg0 + 0x28, arg0 + 0x2C, arg0);
}
