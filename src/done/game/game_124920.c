#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_124920.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dense_pointer_families_continued.md
 */

s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
struct Game1F1F60Hit;
s32 func_151C4B0C(struct Game1F1F60Hit *, struct Game1F1F60Hit *, Vec3f *, Vec3f *, f32 *, f32, u8, Vec3f *,
                  Vec3f *, u8 *, u8, f32, void *, s8, u8, u8, s32, u8);
s32 func_15146078(void *, void *, void *);
void func_15145974(void *, f32 *, f32 *);
s32 func_10010F88(s32, u16, s32, s32, s32, s32, s32, s32, s32, s32);
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
extern f32 D_800A1BC0;
extern u32 D_800A5480[3];

void func_150F7470(Vec3f *arg0, Vec3f *arg1, s32 arg2, Vec3f *arg3, u8 arg4, s32 arg5, f32 arg6,
                   f32 arg7, f32 arg8, u8 *arg9, u8 arg10, u8 arg11, u8 arg12, u8 arg13,
                   s32 arg14, s8 arg15, s32 arg16, u8 arg17, u8 arg18, s32 arg19) {
    typedef struct { u32 words[3]; } Copy3;
    u8 packet[0x130];
    void *result;
    Vec3f sourceDir;
    u8 useSource;
    Vec3f targetDir;
    u8 useTarget;

    useTarget = arg4;
    useSource = 0;
    if (useTarget) {
        targetDir = *arg3;
    }
    packet[0x7C + 0x70] = (arg11 ? 1 : 0) | (arg12 ? 2 : 0) | (arg13 ? 4 : 0);
    packet[0x7C + 0xB0] = arg15;
    if (arg2 != 0 && arg3 != NULL) {
        if (!useTarget) {
            if (func_15145128(&arg3->x, &targetDir.x, NULL, NULL) == 0) {
                return;
            }
            useTarget = 1;
        }
    } else if (arg1 != NULL) {
        if (func_15145128(&arg1->x, &sourceDir.x, NULL, NULL) == 0) {
            return;
        }
        useSource = 1;
    }
    if (func_151C4B0C((struct Game1F1F60Hit *)arg5, (struct Game1F1F60Hit *)(packet + 0x7C), arg0,
                      useSource ? &sourceDir : NULL, (f32 *)(packet + 0x7C + 0x68), arg7, arg10, (Vec3f *)arg2,
                      useTarget ? &targetDir : NULL, packet + 0x7C + 0x70, 1, arg8, arg9,
                      arg15, arg12, arg13, 0, arg17) == 0) {
        return;
    }
    if (func_15146078(packet + 0x7C + 0x38, packet + 0x7C + 0x74, packet + 0x7C + 0x80) == 0) {
        return;
    }
    *(s32 *)(packet + 0x7C + 0x64) = arg14;
    *(f32 *)(packet + 0x7C + 0x90) = 0.0f;
    *(f32 *)(packet + 0x7C + 0x8C) = 0.0f;
    *(f32 *)(packet + 0x7C + 0x94) = 70.0f * arg7;
    *(Vec3f *)(packet + 0x7C + 0x98) = *arg0;
    *(f32 *)(packet + 0x7C + 0xA4) = *(f32 *)(packet + 0x7C + 0x38) * 70.0f;
    *(f32 *)(packet + 0x7C + 0xA8) = *(f32 *)(packet + 0x7C + 0x3C) * 70.0f;
    *(f32 *)(packet + 0x7C + 0xAC) = *(f32 *)(packet + 0x7C + 0x40) * 70.0f;
    *(f32 *)(packet + 0x7C + 0x6C) = arg6;
    packet[0x7C + 0x70] |= *(f32 *)(packet + 0x7C + 0x04) > 150.0f ? 1 : 0;
    *(f32 *)(packet + 0x00) = 1.0f;
    *(f32 *)(packet + 0x04) = 1.0f;
    *(f32 *)(packet + 0x0C) = *(f32 *)(packet + 0x08) = D_800A1BC0;
    func_15145974(packet + 0x7C + 0x38, (f32 *)(packet + 0x14), (f32 *)(packet + 0x10));
    *(f32 *)(packet + 0x1C) = 1.0f;
    *(f32 *)(packet + 0x20) = 1.0f;
    *(f32 *)(packet + 0x24) = 1.0f;
    *(f32 *)(packet + 0x18) = 0.0f;
    *(Vec3f *)(packet + 0x28) = *arg0;
    *(f32 *)(packet + 0x34) = *(f32 *)(packet + 0x7C + 0x38) * arg6;
    *(f32 *)(packet + 0x38) = *(f32 *)(packet + 0x7C + 0x3C) * arg6;
    *(f32 *)(packet + 0x3C) = *(f32 *)(packet + 0x7C + 0x40) * arg6;
    *(Copy3 *)(packet + 0x40) = *(Copy3 *)D_800A5480;
    *(s32 *)(packet + 0x50) = 0x120;
    *(s16 *)(packet + 0x54) = 0x12C;
    *(s16 *)(packet + 0x56) = 0x2F;
    packet[0x58] = 0;
    *(s32 *)(packet + 0x5C) = 0;
    packet[0x60] = 0xFF;
    packet[0x61] = 0x13;
    packet[0x62] = 0;
    packet[0x63] = 0;
    packet[0x64] = 0;
    packet[0x65] = 0;
    packet[0x66] = 0;
    packet[0x67] = 0;
    packet[0x68] = 0;
    packet[0x6A] = 0;
    *(f32 *)(packet + 0x4C) = 0.0f;
    *(u8 **)(packet + 0x6C) = arg9;
    packet[0x70] = arg9[0x3B];
    *(s16 *)(packet + 0x72) = 1;
    *(s16 *)(packet + 0x74) = 0xFF;
    if (arg16 != 0) {
        *(s32 *)(packet + 0x78) = func_10010F88(arg16, 0x4650, -500, 0, -1,
                                                *(f32 *)(packet + 0x28), *(f32 *)(packet + 0x2C),
                                                *(f32 *)(packet + 0x30), 1000, 2000);
    } else {
        *(s32 *)(packet + 0x78) = 0;
    }
    result = func_1513264C(packet, 0, 0, 0, 0xB4, arg18, arg19);
    if (result != NULL) {
        func_10022EC0((u8 *)result + 0x170, packet + 0x7C, 0xB4);
    }
}
typedef struct Game1F1F60Hit {
    void *actor;
    f32 dist;
    Vec3f hit;
    Vec3f normal;
    Vec3f point;
    Vec3f start;
    Vec3f end;
    s16 surface[9];
    s16 field_56;
    s8 field_58;
    u8 type;
    s8 field_5A;
    u8 pad5B;
    u8 *field_5C;
    s32 field_60;
} Game1F1F60Hit;
typedef struct Game78B4State {
    u8 unk_0[0x38];
    Vec3f target;
    u8 unk_44[0x24];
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
typedef struct Game78B4Actor {
    u8 unk_0;
    u8 field1;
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
typedef struct GameF81BCPacket {
    u8 kind, field1;
    u16 mode;
    s16 lifetime;
    u8 pad6[2];
    s32 field8, fieldC;
    u8 r, g, b, a;
    f32 field14, field18;
    Vec3f position, velocity;
    f32 scaleX, scaleY, scaleZ;
    u32 flags;
    u8 alpha, field45, field46, field47;
    s32 field48;
    u8 field4C, pad4D[3];
    s32 field50, field54;
} GameF81BCPacket;
typedef struct GameF81BCMotion {
    Vec3f first, second;
    f32 phase, rate, amplitude, offset, scale;
} GameF81BCMotion;
typedef struct GameF81BCSpawned {
    u8 unk_0[0x110];
    GameF81BCMotion motion;
} GameF81BCSpawned;
void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
extern f32 D_800BE9A4;
extern u8 D_800A4AA0[];
void func_1000F9D4(s32, s32, s32, s32);
void func_15081690(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
void func_151D4DAC(void *, s32, void *, void *, void *, s32, s32, s32, s32);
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
    Game1F1F60Hit hit;
    f32 step;

    alive = 1;
    owner = arg0->owner;
    state = &arg0->state;
    if (state->timer < D_800BE9A4) {
        dt = state->timer;
    } else {
        dt = D_800BE9A4;
    }
    sound = arg0->sound;
    if (sound != 0) {
        x = arg0->position.x;
        y = arg0->position.y;
        z = arg0->position.z;
        func_1000F9D4(sound & 0xFFFF, x, y, z);
    }
    step = state->speed * dt;
    if (state->flags & 2) {
        func_15081690(owner, arg0->position.x, arg0->position.y, arg0->position.z,
                      state->target.x, state->target.y, state->target.z, &hit, step,
                      1, 0, !(state->flags & 4), state->kind, 0, 0);
        if (hit.type >= 2) {
            func_151D4DAC(hit.actor, (s32)owner, &hit.hit, &hit.point, &hit, 0x1A, (s32)&state->target,
                          arg0->fieldC, arg0->field1);
            if (state->flags & 1) {
                func_150F7F8C(&hit.hit, arg0->fieldC, arg0->field1);
            }
            alive = 0;
        }
    }
    arg0->position.x += arg0->velocity.x * dt;
    arg0->position.y += arg0->velocity.y * dt;
    arg0->position.z += arg0->velocity.z * dt;
    if (alive == 1) {
        state->timer -= D_800BE9A4;
        if (state->timer <= 0.0f) {
            alive = 0;
            if (state->flags & 1) {
                func_150F7F8C(&arg0->position, arg0->fieldC, arg0->field1);
            }
        }
    }
    {
        GameF81BCPacket packet;

        state->distance += step;
        state->phase += dt;
        count = state->distance * 0.014285714f;
        if (count > 1.0f) {
            GameF81BCMotion motion;

            motion.first = state->first;
            motion.second = state->second;
            motion.offset = 8.318001f;
            motion.scale = 8.318001f;
            packet.kind = 0x7A;
            packet.field1 = 0;
            packet.mode = 0x4404;
            packet.lifetime = 0xA;
            packet.field8 = 0;
            packet.fieldC = 0;
            packet.r = 0xFF;
            packet.g = 0xFF;
            packet.b = 0xFF;
            packet.a = 0xFF;
            packet.field14 = 0.0f;
            packet.field18 = 0.0f;
            motion.amplitude = 0.467f;
            packet.velocity = *(Vec3f *)D_800A5480;
            packet.scaleX = 1.0f;
            packet.scaleY = 1.0f;
            packet.scaleZ = 1.0f;
            packet.flags = 0xCC0008;
            packet.field45 = 0xFF;
            packet.field46 = 0;
            packet.field47 = 6;
            packet.field48 = 0;
            packet.field4C = 0xFF;
            packet.field50 = 0;
            do {
                GameF81BCSpawned *result;

                motion.rate = 4.712389f;
                motion.phase = 27.0f - state->phase;
                packet.position = state->position;
                packet.alpha = motion.phase * 6.4814816f;
                result = func_1513D2F0(&packet, D_800A4AA0, 0x24, 0, 0, 0x21, 0, 0, 0, 0x2C,
                                       arg0->fieldC, arg0->field1);
                if (result != NULL) {
                    func_10022EC0(&result->motion, &motion, sizeof(motion));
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
/* Call context: func_15047D60: unique active project prototype */
f32 func_15047D60(f32);
f32 func_15144B68(f32);                     /* extern */

s32 func_150F7E20(u8 *arg0) {
    f32 *state = (f32 *)(arg0 + 0x110);
    f32 value;

    *(s8 *)(arg0 + 0x5C) = (u32)(*(f32 *)(arg0 + 0x128) * 6.4814816f);
    value = state[9] + state[10] * func_15047D60(state[7]);
    *(f32 *)(arg0 + 0x30) = value;
    *(f32 *)(arg0 + 0x2C) = value;
    state[7] = func_15144B68(state[8] * D_800BE9A4 + state[7]);
    state[6] -= D_800BE9A4;
    if (state[6] < 0.0f) {
        return 0;
    }
    return 1;
}
s32 func_15140410(s32, s32, s32, s16);

void func_150F7F58(s32 arg0, s16 arg1) {
    func_15140410(arg0, arg0 + 0x110, arg0 + 0x11C, arg1);
}
f32 func_150ADA68(void);
void *func_151541B8(void *, f32, f32, f32, f32, u8, s32);

void func_150F7F8C(void *arg0, u8 arg1, s32 arg2) {
    f32 temp_fa0;
    f32 sp28;

    sp28 = func_150ADA68();
    temp_fa0 = func_150ADA68() * 70.0f;
    func_151541B8(arg0, sp28 * 3.0f + 9.0f, 0.511905f,
                  temp_fa0 + 70.0f, 0.0f, arg1, arg2);
    func_151D3F14(arg0, arg1, arg2);
}
void *func_1513264C(void *, s32, s32, s32, s32, u8, s32);
void *func_10022EC0(void *, const void *, u32);
extern u32 D_800A5480[3];

void func_150F802C(f32 *arg0, s16 arg1, u8 arg2, s32 arg3) {
    typedef struct { u32 words[3]; } Copy3;
    u8 packet[0x90];
    void *result;

    *(void **)(packet + 0x7C) = arg0;
    *(f32 *)(packet + 0x80) = arg0[0];
    *(f32 *)(packet + 0x84) = arg0[1];
    *(f32 *)(packet + 0x88) = arg0[2];
    *(f32 *)(packet + 0x8C) = 0.0f;
    *(f32 *)(packet + 0x00) = 1.0f;
    *(f32 *)(packet + 0x04) = 1.0f;
    *(f32 *)(packet + 0x08) = 0.020000001f;
    *(f32 *)(packet + 0x0C) = 0.020000001f;
    *(f32 *)(packet + 0x10) = arg0[3];
    *(f32 *)(packet + 0x14) = arg0[4];
    *(f32 *)(packet + 0x18) = arg0[5];
    *(f32 *)(packet + 0x1C) = 1.0f;
    *(f32 *)(packet + 0x20) = 1.0f;
    *(f32 *)(packet + 0x24) = 1.0f;
    *(f32 *)(packet + 0x28) = arg0[0];
    *(f32 *)(packet + 0x2C) = arg0[1];
    *(f32 *)(packet + 0x30) = arg0[2];
    *(f32 *)(packet + 0x34) = 0.0f;
    *(f32 *)(packet + 0x38) = 0.0f;
    *(f32 *)(packet + 0x3C) = 0.0f;
    *(Copy3 *)(packet + 0x40) = *(Copy3 *)D_800A5480;
    *(f32 *)(packet + 0x4C) = 0.0f;
    *(s32 *)(packet + 0x50) = 0x980;
    *(s16 *)(packet + 0x54) = arg1;
    *(s16 *)(packet + 0x56) = 0x2F;
    packet[0x58] = 0;
    *(s32 *)(packet + 0x5C) = 0;
    packet[0x60] = 0xFF;
    packet[0x61] = 0x14;
    packet[0x62] = 0;
    packet[0x63] = 0;
    packet[0x64] = 0;
    packet[0x65] = 0;
    packet[0x66] = 0;
    packet[0x67] = 0;
    packet[0x68] = 0;
    packet[0x6A] = 0;
    *(s32 *)(packet + 0x6C) = 0;
    packet[0x70] = 0;
    *(s16 *)(packet + 0x72) = 1;
    *(s16 *)(packet + 0x74) = 0xFF;
    *(s32 *)(packet + 0x78) = 0;
    result = func_1513264C(packet, 3, 0xFF, 0, 0xB4, arg2, arg3);
    if (result != 0) {
        func_10022EC0((u8 *)result + 0x170, packet + 0x7C, 0x14);
    }
}
typedef struct GameF81BCTrail {
    f32 *source;
    Vec3f position;
    f32 remaining;
} GameF81BCTrail;
typedef struct GameF81BCOwner {
    u8 unk_0;
    u8 unk_1;
    u8 unk_2[0xA];
    u8 unk_C;
    u8 unk_D[0x13];
    Vec3f unk_20;
    u8 unk_2C[0xC];
    Vec3f unk_38;
    u8 unk_44[0x12C];
    GameF81BCTrail trail;
} GameF81BCOwner;

s32 func_15145128(f32 *, f32 *, f32 *, f32 *);
s32 func_15146078(void *, void *, void *);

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
        GameF81BCPacket packet;

        state = &arg0->trail;
        delta.x = arg0->unk_38.x - state->position.x;
        delta.y = arg0->unk_38.y - state->position.y;
        delta.z = arg0->unk_38.z - state->position.z;
        state->remaining += D_800BE9A4;
        if (func_15145128(&delta.x, &normal.x, &length, &inverseLength) != 0) {
            GameF81BCMotion motion;

            stepX = normal.x * 20.0f;
            stepY = normal.y * 20.0f;
            stepZ = normal.z * 20.0f;
            count = length * 0.05f;
            if (count > 1.0f) {
                f32 interval;

                interval = state->remaining / count;
                func_15146078(&delta, &motion.first, &motion.second);
                packet.kind = 0x7A;
                packet.field1 = 0;
                packet.mode = 0x4404;
                packet.lifetime = 0xA;
                packet.field8 = 0;
                packet.fieldC = 0;
                packet.r = 0xFF;
                packet.g = 0xFF;
                packet.b = 0xFF;
                packet.a = 0xFF;
                motion.amplitude = 0.46300003f;
                motion.offset = 8.241f;
                packet.field18 = 0.0f;
                packet.field14 = 0.0f;
                motion.scale = 3.889f;
                packet.velocity = *(Vec3f *)D_800A5480;
                packet.scaleX = 1.0f;
                packet.scaleY = 1.0f;
                packet.scaleZ = 1.0f;
                packet.flags = 0xCC0008;
                packet.field45 = 0xFF;
                packet.field46 = 0;
                packet.field47 = 6;
                packet.field48 = 0;
                packet.field4C = 0xFF;
                packet.field50 = 0;
                do {
                    GameF81BCSpawned *spawned;

                    motion.rate = 4.712389f;
                    motion.phase = 27.0f - state->remaining;
                    packet.position = state->position;
                    packet.alpha = motion.phase * 6.4814816f;
                    spawned = func_1513D2F0(&packet, D_800A4AA0, 0x24, 0, 0, 0x21, 0, 0, 0, 0x2C, arg0->unk_C, arg0->unk_1);
                    if (spawned != NULL) {
                        func_10022EC0(&spawned->motion, &motion, sizeof(motion));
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
