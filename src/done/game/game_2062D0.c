#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_2062D0.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct {
    u8 values[5];
} Func151D8F30Bytes;

typedef struct {
    u8 field0;
    u8 field1;
    u8 field2;
} Func151D8E6CBytes;

typedef struct {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
    u32 field_14;
    u32 field_18;
} Game2062D0Septuple;

typedef struct {
    u32 field_0;
    u32 field_4;
    u32 field_8;
} Game2062D0Triple;

typedef struct Game2062D0Pair {
    s32 values[2];
} Game2062D0Pair;

typedef struct Game2062D0Quint {
    u32 field_0;
    u32 field_4;
    u32 field_8;
    u32 field_C;
    u32 field_10;
} Game2062D0Quint;

typedef union {
    struct {
        u32 field_0;
        u32 field_4;
        u32 field_8;
        u32 field_C;
    } fields;
    u64 alignment;
} Game2062D0Quad;

/* Tables of the 13 debris and splash materials, by material number (texture, flags, mode and RGB colour), and between them the short lists of texture numbers from which the texture pickers func_151D8E6C to func_151D9B34 choose at random. D_800AB3C8 is a list of one, like its sibling lists. D_800AB3E8 is the up vector of func_151D9B8C.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 D_800AB320[13] = { 119, 118, 29, 147, 91, 45, 103, 149, 119, 159, 179, 118, 97 };
const u8 D_800AB330[13] = { 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0 };
const Func151D8E6CBytes D_800AB340 = { 88, 64, 62 };
const Func151D8F30Bytes D_800AB344 = { { 46, 48, 45, 51, 52 } };
const u8 D_800AB34C[4] = { 96, 97, 98, 99 };
const Game2062D0Septuple D_800AB350 = { 0, 1, 2, 58, 59, 60, 61 };
const Game2062D0Triple D_800AB36C = { 15, 16, 17 };
const Game2062D0Triple D_800AB378 = { 143, 144, 145 };
const Game2062D0Pair D_800AB384 = { { 29, 30 } };
const Game2062D0Pair D_800AB38C = { { 8, 9 } };
const Game2062D0Quint D_800AB394 = { 49, 50, 51, 13, 14 };
const Game2062D0Triple D_800AB3A8 = { 150, 151, 152 };
const Game2062D0Pair D_800AB3B4 = { { 27, 28 } };
const Game2062D0Triple D_800AB3BC = { 160, 161, 162 };
const s32 D_800AB3C8[1] = { 179 };
const Game2062D0Triple D_800AB3CC = { 185, 186, 187 };
const Game2062D0Quad D_800AB3D8 = { { 96, 97, 98, 99 } };
const Vec3f D_800AB3E8 = { 0.0f, -1.0f, 0.0f };
const u8 D_800AB3F4[13] = { 13, 0, 9, 6, 4, 5, 11, 12, 12, 14, 15, 8, 10 };
const u8 D_800AB404[13] = { 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0 };
const u8 D_800AB414[13][3] = {
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 190, 100, 0 },
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 30, 200, 10 },
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 255, 255, 255 },
    { 255, 255, 255 },
};

s32 func_150A29C8(u32, u32);

u8 func_151D8E20(void) {
    if ((D_800BE9F0 == LEVEL_W1_BULL_PADDOCK) && (func_150A29C8(0, 0x1C) == 0)) {
        return 0xA;
    }
    return D_800E0A10;
}

u8 func_151D8E6C(void) {
    Func151D8E6CBytes sp1C;

    sp1C = D_800AB340;
    return ((u8 *)&sp1C)[func_150ADA20() % 3U];
}
s32 func_151D8EB0(void) {
    return 0x75;
}
s32 func_151D8EBC(void) {
    return 0x1D;
}

s32 func_151D8EC8(void) {
    s32 var_v1;

    if (func_150ADA20() & 1) {
        var_v1 = 0x11;
    } else {
        var_v1 = 0x93;
    }
    return var_v1 & 0xFF;
}
s32 func_151D8EFC(void) {
    s32 var_v1;

    if (func_150ADA20() & 1) {
        var_v1 = 0x5A;
    } else {
        var_v1 = 0x5B;
    }
    return var_v1 & 0xFF;
}
u8 func_151D8F30(void) {
    Func151D8F30Bytes sp20;
    u32 index;

    sp20 = D_800AB344;
    index = func_150ADA20() % 5U;
    return sp20.values[index];
}

s32 func_151D8F7C(void) {
    s32 var_v1;

    if (func_150ADA20() & 1) {
        var_v1 = 0x66;
    } else {
        var_v1 = 0x67;
    }
    return var_v1 & 0xFF;
}
s32 func_151D8FB0(void) {
    return 0x95;
}
s32 func_151D8FBC(void) {
    return 0x9F;
}
s32 func_151D8FC8(void) {
    return 0xB3;
}
s32 func_151D8FD4(void) {
    return 0x75;
}
s32 func_151D8FE0(void) {
    s32 sp1C;

    sp1C = *(s32 *)D_800AB34C;
    return ((u8 *)&sp1C)[func_150ADA20() & 3];
}
typedef struct Game1DC034Packet {
    s32 geometrySet;
    s32 geometryClear;
    s16 modes;
    s16 timer;
    s32 frame;
    s32 frameSpeed;
    u8 red, green, blue, colorAlpha;
    u8 red2, green2, blue2, alpha, intensity, texture;
    s16 fadeTime, fadeRate, field22;
    f32 field24, halfWidth, halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s32 visibility;
    s8 field60, field61, updateCallback, expiredCallback, drawCallback, callbackSet;
    u8 viewMask;
    u8 pad67;
    s16 minSize;
    u8 pad6A[2];
    f32 maxSize;
} Game1DC034Packet;

typedef struct Game1D9014Motion {
    f32 size;
    u8 angleX, angleY;
    s8 stepX, stepY;
    f32 amplitudeX, amplitudeY;
    f32 scaleX, scaleY;
    u8 kind, flags;
    u8 pad1A[2];
} Game1D9014Motion;

void *func_10022EC0(void *, const void *, u32);
f32 func_150ADA68(void);

void *func_151D9014(f32 *arg0, f32 *arg1, u8 arg2, f32 gravity,
                   s16 arg4, u8 alpha, f32 halfHeight, u8 arg7, f32 scaleX,
                   f32 scaleY, u8 arg10, void *arg11, u8 arg12, u8 arg13,
                   u8 arg14, s32 group) {
    SpriteEffect *result;
    Game1DC034Packet packet;
    Game1D9014Motion motion;
    // RULE-EXCEPTION: reuse, mode holds the blend, special and motion bits and timed the visible and motion enable bits in turn (as in func_151DB5D0); separate locals grow the frame (addiu sp,sp,-200 at 0x151D9014 becomes -208) and score 699-729, other pairings score 30-155
    s32 timed;
    s32 mode;
    s32 random2;
    s32 random1;
    s32 mask;

    packet.texture = D_8008FCD0[arg2]();
    if (arg10 != 0) mode = 0x44;
    else mode = 0x22;
    packet.modes = (mode << 8) + 3;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xFF;
    packet.red2 = 0;
    packet.green2 = 0;
    packet.blue2 = 0;
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.position = *(Vec3f *)arg0;
    packet.offset = D_800A5480;
    packet.velocity = *(Vec3f *)arg1;
    packet.field22 = 1;
    packet.gravity = gravity;
    packet.field24 = 1.0f;
    if (arg10 != 0) mask = 0x10000;
    else mask = 0;
    if (func_150ADA20() & 1) random1 = 0x80;
    else random1 = 0;
    if (func_150ADA20() & 1) random2 = 0x40;
    else random2 = 0;
    if (arg4 == -0x63) timed = 0;
    else timed = 1;
    if (D_800AB330[arg2] != 0) mode = 0x800000;
    else mode = 0;
    // RULE-EXCEPTION: split flag bits, the reference ORs each bit as its own constant; 6 | 0xC200 scores 300, 4 | 2 with 0xC200 scores 270
    packet.flags = mode | timed | 4 | 2 | random2 | random1 | 0x8000 | 0x4000 | 0x200 | mask;
    if (arg4 == -0x63) {
        packet.timer = 0x12C;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
    } else {
        packet.timer = arg4 + 0x12;
        packet.fadeTime = 0x12;
        packet.fadeRate = 0xE;
    }
    packet.field60 = 6;
    packet.field61 = 8;
    packet.drawCallback = -1;
    if (arg7 != 0) packet.updateCallback = 0x21;
    else packet.updateCallback = 0x22;
    packet.expiredCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.minSize = 0;
    packet.maxSize = 10000.0f;
    // RULE-EXCEPTION: value-neutral mask on both angles, without either & 0xFF (or with (u8) casts) the sb t1,0x3E($sp) in the delay slot of jal func_150ADA20 at 0x151D92E4 moves (scores 100)
    motion.angleX = func_150ADA20() & 0xFF;
    motion.angleY = func_150ADA20() & 0xFF;
    if (packet.texture == 0x40 || packet.texture == 0x67) {
        motion.size = packet.halfWidth = packet.halfHeight = halfHeight * 0.7f;
    } else {
        motion.size = packet.halfWidth = packet.halfHeight = halfHeight;
    }
    motion.stepX = func_150ADA20() % 6U + 5;
    motion.stepY = func_150ADA20() % 6U + 5;
    motion.amplitudeX = (func_150ADA68() * 0.25f + 0.2f) * motion.size;
    motion.amplitudeY = (func_150ADA68() * 0.25f + 0.2f) * motion.size;
    motion.scaleX = scaleX;
    motion.kind = arg2;
    motion.scaleY = scaleY;
    // RULE-EXCEPTION: layout, both motion bit tests share a line; split over lines, li $v1,1 at 0x151D9354 moves before lbu $t4,0xFF($sp) (scores 60)
    if (arg12 != 0) timed = 0; else timed = 1; if (arg13 != 0) mode = 2; else mode = 0;
    motion.flags = mode | timed;
    result = func_15130280(&packet, 1, arg11,
                          0x1C, arg14, group);
    if (result != NULL) func_10022EC0(result + 1, &motion, 0x1C);
    return result;
}


s32 func_151D9534(SpriteEffect *, Vec3f *);

s32 func_151D93F4(s32 actor, s32 arg1) {
    s32 var_v1;

    if (func_151D9450((void *)actor, (void *)arg1) != 0) {
        if (func_151D9534((SpriteEffect *)actor, (Vec3f *)arg1) != 0) {
            var_v1 = 1;
        } else {
            var_v1 = 0;
        }
    } else {
        var_v1 = 0;
    }
    return var_v1;
}
s32 func_151D9450(void *arg0, void *arg1) {
    Game1D9014Motion *motion;

    arg1 = arg0;
    motion = (Game1D9014Motion *)((SpriteEffect *)arg1 + 1);
    if (motion->flags & 1) {
        return 1;
    }
    motion->angleX += motion->stepX * D_800BE9E4;
    motion->angleY += motion->stepY * D_800BE9E4;
    ((SpriteEffect *)arg1)->halfWidth = func_151423D8((u8)(motion->angleX - 0x40)) * motion->amplitudeX + motion->size;
    ((SpriteEffect *)arg1)->halfHeight = func_151423D8((u8)(motion->angleY - 0x40)) * motion->amplitudeY + motion->size;
    return 1;
}
s32 func_1514672C(f32 *);
s32 func_15046C80(f32 *, u16, f32, void *);
void func_151D9B8C(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
void func_151D9FC0(u8, f32, u8, s32, f32 *, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 func_151D9534(SpriteEffect *actor, Vec3f *arg1) {
    u8 active;
    Vec3f point;
    f32 damping;
    f32 average;
    Game1D9014Motion *motion;

    active = 1;
    if (actor->position.y < arg1->y) {
        point.x = actor->position.x;
        point.y = arg1->y;
        point.z = actor->position.z;
        if (func_1514672C(&point.x) == 0) return 0;
        if (func_15046C80(&point.x, 0, actor->position.y, &actor->ground) != 0) {
            point.y = actor->ground.height + 2.0f;
            if (((Game1D9014Motion *)(actor + 1))->flags & 2) {
                damping = 0.39900002f;
                actor->position.y = actor->halfHeight * 0.060000002f + point.y;
                actor->velocity.x *= damping;
                actor->velocity.y *= -0.39900002f;
                actor->velocity.z *= damping;
                if (fabsf(actor->velocity.y) < 0.326f) {
                    actor->velocity.x = 0.0f;
                    actor->flags &= ~6;
                    actor->velocity.y = 0.0f;
                    actor->velocity.z = 0.0f;
                    actor->gravity = 0.0f;
                }
            } else {
                active = 0;
                average = (actor->halfWidth + actor->halfHeight) * 0.5f;
                motion = (Game1D9014Motion *)(actor + 1);
                if (actor->ground.active == 3) {
                    func_151D9FC0(motion->kind, motion->scaleY * average,
                        actor->alpha, (s32)actor->ground.points, &point.x, actor->unk_0C, actor->link.group);
                } else if (func_150ADA20() & 1) {
                    func_151D9B8C(motion->kind, average * 0.09f * motion->scaleX,
                        actor->alpha, (s32)actor->ground.points, &point.x, 0x64, 0, 1, 0, actor->unk_0C, actor->link.group);
                } else {
                    func_151DAB58(motion->kind, average * 0.025f * motion->scaleX,
                        actor->alpha, &point.x, 1, actor->unk_0C, actor->link.group);
                }
            }
        }
    }
    return active;
}

u8 func_151D97A8(void) {
    Game2062D0Septuple sp1C;

    sp1C = D_800AB350;
    return *((u8 *)&sp1C + ((func_150ADA20() % 7U) * 4) + 3);
}

u8 func_151D9820(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB36C;
    return *((u8 *)&sp1C + ((func_150ADA20() % 3U) * 4) + 3);
}
u8 func_151D9878(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB378;
    return *((u8 *)&sp1C + ((func_150ADA20() % 3U) * 4) + 3);
}

u8 func_151D98D0(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB384;
    index = func_150ADA20() % 2U;
    return *((u8 *)&sp20 + (index * 4) + 3);
}

u8 func_151D9918(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB38C;
    index = func_150ADA20() % 2U;
    return *((u8 *)&sp20 + (index * 4) + 3);
}

u8 func_151D9960(void) {
    Game2062D0Quint sp1C;

    sp1C = D_800AB394;
    return *((u8 *)&sp1C + ((func_150ADA20() % 5U) * 4) + 3);
}
u8 func_151D99C8(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB3A8;
    return *((u8 *)&sp1C + ((func_150ADA20() % 3U) * 4) + 3);
}

u8 func_151D9A20(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB3B4;
    index = func_150ADA20() % 2U;
    return *((u8 *)&sp20 + (index * 4) + 3);
}
u8 func_151D9A68(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB3BC;
    return *((u8 *)&sp1C + ((func_150ADA20() % 3U) * 4) + 3);
}
typedef union Game2062D0Word {
    s32 value;
    u8 bytes[4];
} Game2062D0Word;

u8 func_151D9AC0(void) {
    Game2062D0Word word;

    word.value = D_800AB3C8[0];
    return word.bytes[3];
}
u8 func_151D9ADC(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB3CC;
    return *((u8 *)&sp1C + ((func_150ADA20() % 3U) * 4) + 3);
}
u8 func_151D9B34(void) {
    Game2062D0Quad sp20;
    s32 pad;

    sp20 = D_800AB3D8;
    return *((u8 *)&sp20 + ((func_150ADA20() & 3) * 4) + 3);
}
typedef struct {
    s32 flags;
    s16 lifetime;
    u8 kind, field7;
    s32 field8, fieldC;
    u8 color, alpha, r, g, b, field15, field16, field17;
    s32 mode, field1C;
    u8 field20, pad21;
    s16 field22, field24;
    u8 pad26[2];
} Game2062D0Particle;
typedef struct {
    s16 timer;
    u8 pad2[2];
    f32 size;
    Vec3f direction;
    u8 color, mode, kind, pad17;
} Game2062D0Secondary;
void *func_10022EC0(void *, const void *, u32);
void *func_1513C650(s32, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
f32 func_15144A74(Vec3f *, Vec3f *);
s32 func_15144E80(void *, void *, void *, void *);
s32 func_15145128(Vec3f *, Vec3f *, f32 *, f32 *);

void func_151D9B8C(u8 arg0, f32 arg1, u8 color, s32 arg3, f32 *arg4,
                   s16 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, s32 group) {
    Game2062D0Particle particle;
    s32 timed;
    Vec3f first, second, normal, up;
    s32 mode;
    Game2062D0Secondary secondary;
    s32 lifetime;
    s32 enabled;
    s32 random3;
    s32 random2;
    s32 random1;

    particle.field22 = 32;
    particle.field24 = 7;
    particle.kind = D_8008FD04[arg0]();
    timed = arg5 == -1 ? 0 : 1;
    mode = D_800AB330[arg0] != 0 ? 0x20000 : 0;
    particle.flags = mode | timed | 0x8000 | 0x4000 | 0x2000 | 0x1000 | 0x400 | 0x200 | 0x100;
    if (arg5 == -1) particle.lifetime = 300;
    else particle.lifetime = arg5;
    particle.color = color;
    particle.field8 = 0;
    particle.fieldC = 0;
    particle.alpha = 255;
    particle.b = 0;
    particle.g = 0;
    particle.r = 0;
    particle.field15 = 255;
    // RULE-EXCEPTION: reuse, timed and mode take the particle mode halves after the flag bits (as in func_151DB5D0); separate step/shape locals make the frame 0xe0 not 0xd8 (score 468; neither reuse 0xe8, 876); reusing lifetime/enabled here and below also scores 0
    timed = arg6 ? 2 : 3;
    mode = arg7 ? 0x3B : 0x22;
    particle.mode = (mode << 16) + timed;
    particle.field7 = 0;
    particle.field16 = 0;
    particle.field17 = 7;
    particle.field20 = 255;
    particle.field1C = 0;
    random1 = func_150ADA20();
    random2 = func_150ADA20();
    random3 = func_150ADA20();
    // RULE-EXCEPTION: reuse, timed and mode then hold the fade and alpha arguments; separate fade/alpha locals keep the frame at 0xe0 not 0xd8 (score 468); reusing lifetime/enabled also scores 0
    timed = arg7 ? 3 : 0;
    mode = arg7 ? 255 : 0;
    if (func_1513C650((s32)&particle, 0, 0, arg3, arg4[0], arg4[1], arg4[2],
                      arg1, arg1, random1 & 255, ((random3 & 1) * 2) + (random2 & 1),
                      timed, mode, 0, arg9, group) != NULL && arg8 &&
        func_15144E80((void *)arg3, &first, &second, &normal) != 0) {
        up = D_800AB3E8;
        func_15145128(&normal, &normal, NULL, NULL);
        if (func_15144A74(&normal, &up) < -0.5f) {
            u8 *object;

            secondary.timer = 0;
            secondary.size = arg1 * 4.5f;
            secondary.direction = *(Vec3f *)arg4;
            secondary.color = color;
            secondary.mode = arg7;
            secondary.kind = arg0;
            lifetime = arg5 == -1 ? 300 : arg5;
            enabled = arg5 == -1 ? 0 : 1;
            object = func_15149130(lifetime, -1, 0x4A, -1, enabled, 0, 0x18, arg9, group);
            if (object != NULL) func_10022EC0(object + 0x28, &secondary, 0x18);
        }
    }
}
f32 func_150ADA68(void);
void *func_151D9014(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32,
                   f32, u8, void *, u8, u8, u8, s32);

void func_151D9EB0(TimedEffect *arg0) {
    Game2062D0Secondary *temp_v1;

    ((Game2062D0Secondary *)(arg0 + 1))->timer =
        (s16)(((Game2062D0Secondary *)(arg0 + 1))->timer - D_800BE9E4);
    if (((Game2062D0Secondary *)(arg0 + 1))->timer < 0) {
        temp_v1 = (Game2062D0Secondary *)(arg0 + 1);
        func_151D9014(&temp_v1->direction.x, &D_800A5480.x,
                       (s32)temp_v1->kind,
                       (func_150ADA68() * 0.157f) + -0.657f,
                       (func_150ADA20() % 41U) + 0x23,
                       (s32)temp_v1->color, temp_v1->size, 0,
                       1.0f, 1.0f, (s32)temp_v1->mode, 0, 1, 0,
                       (s32)arg0->unk_0C, (s32)arg0->link.group);
        temp_v1->timer =
            (s16)((func_150ADA20() % 111U) + 0x1E);
    }
}
void func_151DBCBC(u8, f32, s16, s32, f32 *, u8, s32);
void *func_151DA08C(u8, f32, f32, u8, s16, s32, f32 *, s32, s32);

void func_151D9FC0(u8 arg0, f32 arg1, u8 alpha, s32 arg3, f32 *arg4,
                   u8 arg5, s32 group) {
    func_151DBCBC(arg0, arg1 * 0.5f, alpha, arg3, arg4, arg5, group);
    if ((arg0 != 5) && (arg0 != 2)) {
        func_151DA08C(arg0, arg1 * 0.0003f, 1.01f, alpha, 0x64,
                      arg3, arg4, arg5, group);
    }
}
typedef struct Game1DBE80Packet {
    s8 type;
    s8 mode;
    s16 flags;
    s16 duration;
    u8 pad6[2];
    s32 field8;
    s32 fieldC;
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
    f32 scaleX;
    f32 scaleY;
    s32 position[3];
    f32 field28;
    f32 field2C;
    f32 field30;
    f32 magnitude;
    f32 field38;
    f32 field3C;
    s32 field40;
    u8 selector;
    u8 flag45;
    u8 flag46;
    u8 flag47;
    s32 field48;
    u8 field4C;
    u8 pad4D[3];
    s32 field50;
    s16 field54;
    s16 field56;
} Game1DBE80Packet;

typedef struct Game1DA368Motion {
    u8 angle0, angle1;
    s8 speed0, speed1;
    f32 amplitude0, amplitude1;
    f32 phase, center, decay;
    u8 kind;
} Game1DA368Motion;

/* What follows a BeamEffect made by func_1513D668: the 0x18 bytes that function fills, then the caller's own data. */
typedef struct Game1DA368Payload {
    u8 unk_00[0x18];
    Game1DA368Motion motion;
} Game1DA368Payload;

void *func_151DA08C(u8 arg0, f32 arg1, f32 decay, u8 arg3, s16 duration, s32 arg5, f32 *arg6, s32 arg7, s32 arg8) {
    BeamEffect *result;
    Game1DBE80Packet packet;
    Game1DA368Motion motion;

    motion.angle0 = 0;
    motion.angle1 = 0;
    motion.center = arg1;
    motion.speed0 = func_150ADA20() % 5U + 2;
    motion.speed1 = func_150ADA20() % 5U + 2;
    motion.amplitude0 = (func_150ADA68() * 0.2f + 0.1f) * motion.center;
    motion.amplitude1 = (func_150ADA68() * 0.2f + 0.1f) * motion.center;
    motion.kind = arg0;
    motion.phase = 0.0f;
    packet.type = D_8008FD04[arg0]();
    packet.flags = 3;
    packet.field8 = 0;
    packet.fieldC = 0;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.alpha = 0xFF;
    packet.scaleX = packet.scaleY = arg1;
    *(Vec3f *)packet.position = *(Vec3f *)arg6;
    packet.field40 = 0x0CDC0008;
    packet.magnitude = 1.0f;
    packet.field38 = 1.0f;
    packet.field3C = 1.0f;
    packet.field28 = 0.0f;
    packet.field2C = 0.0f;
    packet.field30 = 0.0f;
    if (duration == -1) {
        packet.duration = 0x12C;
        motion.decay = 1.0f;
        packet.field54 = 1;
        packet.field56 = 0xFF;
    } else {
        packet.duration = duration;
        packet.field40 = 0x0CDC0009;
        motion.decay = decay;
        if (duration >= 0x100) {
            packet.field54 = 0xFF;
        } else {
            packet.field54 = duration;
        }
        if (duration >= 0x100) {
            packet.field56 = 1;
        } else {
            packet.field56 = 0xFF / duration;
        }
    }
    packet.selector = arg3;
    packet.flag45 = 0xFF;
    packet.mode = 0;
    packet.flag46 = 4;
    packet.flag47 = 5;
    packet.field48 = 0;
    packet.field4C = 0xFF;
    packet.field50 = 0;
    result = func_1513D668((s32)&packet, 0, 0xE, 0x13, 0, (func_150ADA20() & 1) + (func_150ADA20() & 1),
                           func_150ADA20() & 0xFF, 500.0f, 500.0f, 0, arg5, 0, 0x1C, 0xFF, 0);
    if (result != NULL) {
        func_10022EC0(&((Game1DA368Payload *)(result + 1))->motion, &motion, 0x1C);
    }
    return result;
}
void *func_151DB5D0(u8, f32 *, f32 *, f32, f32, f32, f32,
                    s16, u8, s16, s16, u8, u8, s32);


s32 func_151DA368(BeamEffect *arg0) {
    Game1DA368Motion *motion;

    motion = &((Game1DA368Payload *)(arg0 + 1))->motion;
    motion->angle0 += motion->speed0 * D_800BE9E4;
    motion->angle1 += motion->speed1 * D_800BE9E4;
    arg0->width = func_151423D8(motion->angle0 - 0x40) * motion->amplitude0 + motion->center;
    arg0->height = func_151423D8(motion->angle1 - 0x40) * motion->amplitude1 + motion->center;
    {
        f32 average;
        Vec3f position;
        Vec3f velocity;
        s16 angle;
        s16 lifetime;
        f32 radius;
        f32 speed;

        motion->phase += (0.15f + func_150ADA68() * 0.1f) * D_800BE9A4;
        average = (arg0->width + arg0->height) * 0.5f;
        if (motion->phase > 1.0f) {
            do {
                {
                    f32 cosine;
                    f32 sine;

                    angle = func_150ADA20() & 0xFF;
                    radius = func_150ADA68() * (average * 500.0f);
                    cosine = func_151423D8(angle - 0x40);
                    sine = func_151423D8(angle);
                    position.x = arg0->position.x + sine * radius;
                    position.y = arg0->position.y + -3.5f;
                    position.z = arg0->position.z + cosine * radius;
                }
                velocity.x = 0.0f;
                velocity.y = 0.0f;
                velocity.z = 0.0f;
                lifetime = (func_150ADA20() % 51U) + 0x96;
                speed = func_150ADA68();
                func_151DB5D0(motion->kind, &position.x, &velocity.x, average * 471.0f,
                              ((speed * 154.0f) + 10106.0f) * 0.0001f,
                              1.0f, ((func_150ADA68() * 25.0f) + -50.0f) * 0.001f,
                              lifetime, 0x9B, lifetime, 0xFF / lifetime, 1, arg0->unk_0C, arg0->link.group);
                motion->phase -= 1.0f;
            } while (motion->phase > 1.0f);
        }
    }
    return 1;
}

s32 func_151DA6A8(BeamEffect *arg0) {
    s32 var_v1;
    Game1DA368Motion *temp_v0;

    if (arg0->flags & 1) {
        temp_v0 = &((Game1DA368Payload *)(arg0 + 1))->motion;
        var_v1 = D_800BE9E4;
        while (var_v1--) {
            temp_v0->center *= temp_v0->decay;
        }
    }
    return 1;
}


typedef struct {
    Vec3f position;
    s16 lifetime, kind;
    s32 enabled;
    s8 mode, variant;
    u8 pad16[2];
    s32 field18;
} Game1DA6F8Descriptor;

typedef struct {
    f32 magnitude;
    Vec3f vector;
    f32 scale, decay;
    u8 flags, mode, alpha, variant;
    s16 field1C, field1E;
} Game1DA6F8Config;

typedef struct {
    f32 scaleX, scaleY;
    u8 kind;
    u8 pad9[3];
} Game1DA6F8Extension;

typedef struct {
    s32 words[7];
    u8 field1C, field1D;
    u8 pad1E[2];
} Game1DA6F8Preset;

void *func_10022EC0(void *, const void *, u32);

void *func_151DA6F8(Vec3f *arg0, Vec3f *arg1,
                    f32 scale, s16 arg3, u8 arg4, f32 magnitude, s32 arg6,
                    u8 arg7, f32 scaleX, f32 scaleY, u8 arg10, u8 arg11,
                    s32 arg12, s16 arg13, s16 arg14, s32 arg15,
                    u8 arg16, s32 group) {
    TrailEffect *result;
    Game1DA6F8Descriptor descriptor;
    Game1DA6F8Config config;
    Game1DA6F8Extension extension;
    s32 mode0;
    s32 mode1;
    s32 flagA;
    s32 flagB;
    Game1DA6F8Preset preset;

    descriptor.variant = arg6;
    descriptor.position = *arg0;
    descriptor.lifetime = arg3 + 0x10;
    descriptor.kind = 0x35;
    descriptor.enabled = 1;
    descriptor.mode = -1;
    descriptor.field18 = arg15;
    config.magnitude = magnitude;
    config.vector = *arg1;
    config.scale = scale;
    config.decay = -10000.0f;
    flagA = D_800AB404[arg11] != 0 ? 0x20 : 0;
    flagB = D_800AB330[arg11] != 0 ? 0x80 : 0;
    config.flags = flagB | 8 | flagA | 0x40;
    config.mode = D_800AB3F4[arg11];
    config.alpha = 0xFF;
    config.variant = arg4;
    config.field1C = arg13;
    config.field1E = arg14;
    if (arg7 != 0) {
        mode0 = 7;
        config.flags |= 3;
        mode1 = 4;
    } else {
        mode0 = 0;
        mode1 = 0;
    }
    extension.kind = arg11;
    extension.scaleX = scaleX;
    extension.scaleY = scaleY;
    {
        s32 extraA;
        s32 extraB;

        preset.words[0] = 0;
        preset.words[1] = 0x220005;
        preset.words[2] = 0x50600;
        preset.words[3] = 3;
        preset.words[4] = 0x46;
        preset.words[5] = 0x80;
        preset.words[6] = 0x20;
        preset.field1C = 0;
        preset.field1D = 0xC;
        if (arg10 != 0) {
            extraB = 2;
            extraA = 0xFF;
        } else {
            extraB = 0;
            extraA = 0;
    }
    result = func_15147DA0(&descriptor, &config, 0x10, 1, 0, 0,
                           mode0, mode1, 0, extraB, extraA, &preset,
                           arg12, arg16, group);
    }
    if (result != NULL) {
        func_10022EC0((TrailMotion *)result->data + 1, &extension, 0xC);
    }
    return result;
}

void func_151D9B8C(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
typedef struct Game1DA6F8Payload {
    TrailMotion motion;
    Game1DA6F8Extension extension;
} Game1DA6F8Payload;
s32 func_151DA938(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                   s32 arg5) {
    Game1DA6F8Extension *extension;
    s32 random;
    f32 position[3];
    TrailMotionPoint *points;
    Game1DA6F8Payload *payload;

    points = arg0->points;
    payload = arg0->data;
    position[0] = points[arg0->tail].position.x;
    position[1] = arg4 + 2.0f;
    position[2] = points[arg0->tail].position.z;
    extension = &payload->extension;
    random = func_150ADA20();
    if (random & 1) {
        func_151D9B8C(extension->kind, payload->motion.width * 3.0f * extension->scaleX,
                       payload->motion.alpha, arg5, position, 0x64, 0, 1, 0,
                       arg0->unk_0C, arg0->link.group);
    } else {
        func_151DAB58(extension->kind, payload->motion.width * 1.1f * extension->scaleX,
                       payload->motion.alpha, position, 1, arg0->unk_0C, arg0->link.group);
    }
    payload->motion.update = 4;
    return 1;
}
void func_151D9FC0(u8, f32, u8, s32, f32 *, u8, s32);

s32 func_151DAA88(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                  s32 arg5) {
    Game1DA6F8Payload *payload;
    TrailMotionPoint *points;
    f32 position[3];

    points = arg0->points;
    payload = arg0->data;
    position[0] = points[arg0->tail].position.x;
    position[1] = arg4;
    position[2] = points[arg0->tail].position.z;
    func_151D9FC0(payload->extension.kind, payload->motion.width * 11.0f * payload->extension.scaleY, payload->motion.alpha, arg5, position,
                    arg0->unk_0C, arg0->link.group);
    payload->motion.update = 4;
    return 1;
}
typedef struct Game1DAB58Packet {
    u8 texture, callbackSet;
    s16 modes;
    s16 lifetime;
    u8 pad6[2];
    s32 frame, frameSpeed;
    u8 color[4];
    f32 width, height;
    Vec3f position;
    f32 direction[3];
    f32 scale[3];
    s32 flags;
    u8 alpha, intensity, field46, field47;
    s32 visibility;
    u8 viewMask;
    u8 pad4D[3];
    s32 field50;
    s16 fadeTime, fadeRate;
} Game1DAB58Packet;

typedef struct Game1DAB58Extension {
    u8 phase;
    s8 step;
    u8 pad2[2];
    f32 scaleX, scaleY;
} Game1DAB58Extension;

void *func_1513D2F0(void *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void func_151DAB58(u8 arg0, f32 arg1, u8 alpha, f32 *arg3, s32 arg4, u8 arg5, s32 group) {
    s32 resource;
    Game1DAB58Packet packet;
    Game1DAB58Extension extension;
    s32 mode;
    s32 flags;
    register BeamEffect *effect;

    packet.texture = D_8008FCD0[arg0]();
    if (((u8 *)&arg4)[3] != 0) {
        mode = 0x3B;
    } else {
        mode = 0x22;
    }
    packet.modes = (mode << 8) + 3;
    packet.lifetime = 0x64;
    packet.color[2] = 0;
    packet.color[1] = 0;
    packet.color[0] = 0;
    packet.color[3] = 0xFF;
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.position = *(Vec3f *)arg3;
    if (D_800AB330[arg0] != 0) {
        mode = 0x40000000;
    } else {
        mode = 0;
    }
    packet.flags = mode | 0x0CDC0009;
    packet.direction[0] = 0.0f;
    packet.direction[1] = 0.0f;
    packet.direction[2] = 0.0f;
    packet.scale[0] = 1.0f;
    packet.scale[1] = 1.0f;
    packet.scale[2] = 1.0f;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.height = arg1;
    packet.width = arg1;
    packet.field46 = 0;
    packet.field47 = 7;
    extension.phase = 0;
    extension.step = (func_150ADA20() % 3U) + 6;
    extension.scaleX = func_150ADA68() * 0.2f + 0.1f;
    extension.scaleY = func_150ADA68() * 0.2f + 0.1f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.field50 = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    if (func_150ADA20() & 1) {
        flags = 1;
    } else {
        flags = 0;
    }
    mode = (u8)arg4;
    if (mode != 0) {
        resource = 3;
    } else {
        resource = 0;
    }
    if (mode != 0) {
        mode = 0xFF;
    } else {
        mode = 0;
    }
    effect = func_1513D2F0(&packet, D_800A4AA0, 0, 0x14, 0, 0xE,
                           flags | 2, resource, mode, 0xC, (u8)arg5, group);
    if (effect != 0) {
        func_10022EC0(effect + 1, &extension, 0xC);
    }
}
/* Call context: func_151423D8: unique active project prototype */

s32 func_151DADA0(BeamEffect *arg0) {
    Game1DAB58Extension *extension = (Game1DAB58Extension *)(arg0 + 1);
    f32 s;

    s = func_151423D8((u8)((extension->phase += extension->step * D_800BE9E4) - 0x40));
    arg0->unk_4C.x = extension->scaleX * s + 1.0f;
    arg0->unk_4C.y = 1.3f - extension->scaleY * s;
    return 1;
}
typedef struct Game2062D0MeshVertex {
    s16 x, y, z, flag;
    u8 other[8];
} Game2062D0MeshVertex;

typedef struct Game2062D0QuadMesh {
    u8 pad0[0x2C];
    f32 scale;
    f32 height;
    f32 x, y, z;
    u8 pad40[0xC];
    f32 scaleMultiplier;
    f32 heightMultiplier;
    u8 pad54[0x6C];
    u8 templateData[0x40];
    u8 *buffers[1];
} Game2062D0QuadMesh;

void func_151D5D60(void *, s16, s32, void **, u8 *);
void *func_151DAE28(Game2062D0QuadMesh *arg0, s16 arg1) {
    Game2062D0MeshVertex *vertices;
    void *result;
    f32 scale;
    f32 height;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    func_151D5D60(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            func_10022EC0(arg0->buffers[arg1], arg0->templateData, 0x40);
            func_10022EC0(arg0->buffers[arg1] + 0x40, arg0->templateData, 0x40);
        }
    } else {
        return 0;
    }
    scale = arg0->scale * arg0->scaleMultiplier;
    height = arg0->height * arg0->heightMultiplier;
    offsetZ = D_800DD1D8[arg1] * scale;
    offsetX = D_800DD1E8[arg1] * scale;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].x = vertices[3].x = (s32)(arg0->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)arg0->y;
    vertices[0].z = vertices[3].z = (s32)(arg0->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(arg0->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(arg0->y + height);
    vertices[1].z = vertices[2].z = (s32)(arg0->z + offsetZ);
    return result;
}
void func_151DB004(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->green = 0;
    ((Game1DC034Packet *)arg0)->blue = 0;
    ((Game1DC034Packet *)arg0)->red2 = (s8) ((func_150ADA20(arg0) % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->green2 = 0;
    ((Game1DC034Packet *)arg0)->blue2 = 0;
}
void func_151DB068(Game1DC034Packet *arg0) {
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = (func_150ADA20() % 56U) + 0x64;
    arg0->green = temp_v1;
    arg0->red = temp_v1;
    arg0->blue = 0;
    temp_v1_2 = (func_150ADA20(arg0) % 46U) + 0xB4;
    arg0->green2 = temp_v1_2;
    arg0->red2 = temp_v1_2;
    arg0->blue2 = 0;
}
void func_151DB0CC(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->green = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->blue = 0;
    ((Game1DC034Packet *)arg0)->red2 = (s8) ((func_150ADA20() % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->green2 = (s8) ((func_150ADA20() % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->blue2 = 0;
}
void func_151DB15C(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->green = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->blue = 0;
    ((Game1DC034Packet *)arg0)->red2 = (s8) ((func_150ADA20() % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->green2 = (s8) ((func_150ADA20() % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->blue2 = 0;
}
void func_151DB1EC(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->green = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->blue = 0;
    ((Game1DC034Packet *)arg0)->red2 = (s8) ((func_150ADA20() % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->green2 = (s8) ((func_150ADA20() % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->blue2 = 0;
}
void func_151DB27C(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = 0xFF;
    ((Game1DC034Packet *)arg0)->green = 0xFF;
    ((Game1DC034Packet *)arg0)->blue = 0xFF;
    ((Game1DC034Packet *)arg0)->red2 = 0xB4;
    ((Game1DC034Packet *)arg0)->green2 = 0xC8;
    ((Game1DC034Packet *)arg0)->blue2 = 0xC8;
}
void func_151DB2A8(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = 0;
    ((Game1DC034Packet *)arg0)->green = 0xC8;
    ((Game1DC034Packet *)arg0)->blue = 0;
    ((Game1DC034Packet *)arg0)->red2 = 0;
    ((Game1DC034Packet *)arg0)->green2 = 0xC8;
    ((Game1DC034Packet *)arg0)->blue2 = 0;
}
void func_151DB2CC(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = 0;
    ((Game1DC034Packet *)arg0)->green = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->blue = 0;
    ((Game1DC034Packet *)arg0)->red2 = 0;
    ((Game1DC034Packet *)arg0)->green2 = (s8) ((func_150ADA20(arg0) % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->blue2 = 0;
}
void func_151DB330(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = (s8) ((func_150ADA20() % 21U) + 0x5F);
    ((Game1DC034Packet *)arg0)->green = (s8) ((func_150ADA20() % 21U) + 0x5F);
    ((Game1DC034Packet *)arg0)->blue = (s8) ((func_150ADA20() % 11U) + 0x2D);
    ((Game1DC034Packet *)arg0)->red2 = (s8) ((func_150ADA20() & 0xF) + 0x3A);
    ((Game1DC034Packet *)arg0)->green2 = (s8) ((func_150ADA20() & 0xF) + 0x3C);
    ((Game1DC034Packet *)arg0)->blue2 = (s8) ((func_150ADA20() % 11U) + 0x19);
}
void func_151DB3D8(Game1DC034Packet *arg0) {
    u8 temp_v1;
    u8 temp_v1_2;

    arg0->red = 0;
    temp_v1 = (func_150ADA20() % 56U) + 0x50;
    arg0->blue = temp_v1;
    arg0->green = temp_v1;
    arg0->red2 = 0;
    temp_v1_2 = (func_150ADA20(arg0) % 46U) + 0xB4;
    arg0->blue2 = temp_v1_2;
    arg0->green2 = temp_v1_2;
}
void func_151DB43C(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->green = 0;
    ((Game1DC034Packet *)arg0)->blue = (s8) ((func_150ADA20() % 56U) + 0x50);
    ((Game1DC034Packet *)arg0)->red2 = (s8) ((func_150ADA20() % 46U) + 0xB4);
    ((Game1DC034Packet *)arg0)->green2 = 0;
    ((Game1DC034Packet *)arg0)->blue2 = (s8) ((func_150ADA20() % 46U) + 0xB4);
}
void func_151DB4CC(void *arg0) {
    ((Game1DC034Packet *)arg0)->red = (s8) ((func_150ADA20() % 56U) + 0xC8);
    ((Game1DC034Packet *)arg0)->green = (s8) ((func_150ADA20() % 56U) + 0xC8);
    ((Game1DC034Packet *)arg0)->blue = (s8) ((func_150ADA20() % 56U) + 0xC8);
    ((Game1DC034Packet *)arg0)->red2 = (s8) ((func_150ADA20() % 56U) + 0xC8);
    ((Game1DC034Packet *)arg0)->green2 = (s8) ((func_150ADA20() % 56U) + 0xC8);
    ((Game1DC034Packet *)arg0)->blue2 = (s8) ((func_150ADA20() % 56U) + 0xC8);
}


typedef struct Game1DB5D0Extension {
    u8 flags;
    u8 pad1[3];
    f32 scale;
    s8 angleX, angleY, angleZ;
    s8 stepX, stepY, stepZ;
    u8 padE[2];
    Vec3f amplitude;
} Game1DB5D0Extension;

typedef struct Game1DB5D0Effect {
    u8 unk_0[0xA8];
    Game1DB5D0Extension extension;
} Game1DB5D0Effect;

void *func_151DB5D0(u8 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4,
                    f32 scale, f32 gravity, s16 timer, u8 alpha, s16 fadeTime,
                    s16 fadeRate, u8 arg11, u8 arg12, s32 group) {
    Game1DC034Packet packet;
    Game1DB5D0Effect *result;
    Game1DB5D0Extension extension;
    s32 random2;
    s32 timed;
    s32 mode;
    s32 random1;

    timed = arg11 ? 1 : 0;
    mode = scale == 1.0f ? 0 : 2;
    extension.flags = mode | timed;
    extension.scale = scale;
    extension.angleX = 0;
    extension.angleY = 0;
    extension.angleZ = 0;
    if (arg11 != 0) {
        extension.stepX = func_150ADA20() % 7U - 3;
        extension.stepY = func_150ADA20() % 7U - 3;
        extension.stepZ = func_150ADA20() % 7U - 3;
        extension.amplitude.x = (func_150ADA68() * 0.05f + 0.05f) * arg3;
        extension.amplitude.y = (func_150ADA68() * 0.03f + 0.03f) * arg3;
        extension.amplitude.z = (func_150ADA68() * 0.05f + 0.05f) * arg3;
    } else {
        extension.stepX = 0;
        extension.stepY = 0;
        extension.stepZ = 0;
        extension.amplitude = D_800A5480;
    }
    D_8008FD38[arg0](&packet);
    packet.texture = 0x6C;
    packet.modes = 0x5103;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0x9F0600;
    if (timer == -1) {
        packet.timer = 300;
    } else {
        packet.timer = timer;
    }
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.colorAlpha = 255;
    packet.alpha = alpha;
    packet.intensity = 255;
    packet.halfHeight = arg3;
    packet.halfWidth = arg3;
    packet.position = *(Vec3f *)arg1;
    packet.offset = D_800A5480;
    packet.velocity = *(Vec3f *)arg2;
    packet.gravity = gravity;
    packet.fadeTime = fadeTime;
    packet.fadeRate = fadeRate;
    if (timer == -1) {
        packet.field22 = 1;
    } else {
        packet.field22 = timer;
    }
    packet.field24 = arg4;
    random1 = (func_150ADA20() & 1) ? 0x80 : 0;
    random2 = (func_150ADA20() & 1) ? 0x40 : 0;
    // RULE-EXCEPTION: reuse, timed and mode take the packet's timed and mode bits after the extension's; separate locals grow the frame (addiu sp,sp,-192 at 0x151DB5D0 becomes -200) and score 686, swapped names score 45
    timed = timer == -1 ? 0 : 1;
    mode = arg11 ? 0x1000 : 0;
    // RULE-EXCEPTION: split flag bits, the reference ORs 0x6 and 0xCE00 with the temps of the split form (0x151DB8B4 or $t9,$v0,$v1; 0x151DB8B8 ori $t4,$t9,0x6); 6 | 0xCE00 renumbers them and scores 160, the folded 0x84CE06 scores 655
    packet.flags = mode | timed | 2 | 4 | random2 | random1 | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x40000 | 0x800000;
    packet.field60 = 8;
    packet.field61 = 6;
    packet.updateCallback = 5;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 255;
    packet.minSize = 1000;
    packet.maxSize = 1000.0f;
    result = func_15130280(&packet, 1, NULL, 0x1C, arg12, group);
    if (result != NULL) {
        func_10022EC0(&result->extension, &extension, 0x1C);
    }
    return result;
}
/* Call context: func_15131918: unique active project prototype */
/* Call context: func_151423D8: unique active project prototype */
void func_15131918(void *, f32);

typedef struct {
    u8 flags;
    u8 pad1[3];
    f32 unk4;
    u8 angle[3];
    u8 speed[3];
    u8 padE[2];
    f32 scale[3];
} Game2062D0Motion;

typedef struct Game2062D0Owner {
    u8 pad0[0x4C];
    f32 out[3];
    u8 unk58[0x50];
    Game2062D0Motion motion;
} Game2062D0Owner;

s32 func_151DB97C(Game2062D0Owner *arg0, s32 arg1) {
    Game2062D0Motion *m = &arg0->motion;
    f32 temp_fv0;
    f32 sp24;
    f32 sp20;

    if (m->flags & 2) {
        func_15131918(arg0->unk58, m->unk4);
    }
    if (m->flags & 1) {
        m->angle[0] += m->speed[0] * D_800BE9E4;
        m->angle[1] += m->speed[1] * D_800BE9E4;
        m->angle[2] += m->speed[2] * D_800BE9E4;
        sp20 = func_151423D8(m->angle[0] - 0x40);
        sp24 = func_151423D8(m->angle[1] - 0x40);
        temp_fv0 = func_151423D8(m->angle[2] - 0x40);
        arg0->out[0] = m->scale[0] * sp20;
        arg0->out[1] = m->scale[1] * sp24;
        arg0->out[2] = m->scale[2] * temp_fv0;
    }
    return 1;
}

typedef struct {
    s16 field24;
    s16 field26;
    s16 field28;
    s16 field2A;
    Vec3f vector;
    f32 field38;
    f32 field3C;
    f32 field40;
    f32 field44;
    f32 field48;
    f32 field4C;
    s16 field50;
    s16 field52;
    s16 field54;
    s16 field56;
    s16 field58;
    s16 field5A;
    s16 field5C;
    s16 field5E;
    u8 field60;
    u8 pad61[3];
    f32 field64;
    s16 field68;
    s16 field6A;
    s32 field6C;
} Game2062D0Params;

void func_15153F18(s16 *, void *, s32, u8, s32);

void func_151DBAA8(Vec3f *arg0, s32 arg1, u8 arg2, u8 arg3, s32 group) {
    Game2062D0Params params;

    params.vector = *arg0;
    params.field50 = (s16) arg1;
    params.field26 = 0xFF;
    params.field28 = -0x40;
    params.field2A = 0x2E;
    params.field38 = 5.5f;
    params.field52 = 0;
    params.field24 = 0;
    params.field54 = 3;
    params.field56 = 2;
    params.field58 = 0x1E;
    params.field5A = 0x1E;
    params.field5C = 0x9B;
    params.field5E = 0x64;
    params.field68 = 0x10;
    params.field6A = 0xF;
    params.field6C = 0;
    params.field3C = 2.9399998f;
    params.field40 = 0.61300004f;
    params.field44 = 0.60300004f;
    params.field48 = 10.0f;
    params.field4C = 10.2f;
    params.field64 = 0.5f;
    params.field60 = arg2;
    func_15153F18(&params.field24, &params.vector, 0, arg3, group);
}
f32 func_150ADA68(void);
void func_151D9B8C(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);

typedef struct {
    f32 random_f;
    s32 random_i;
    u8 pad_8[7];
    u8 type;
    f32 position[3];
} Game2062D0Spawn;

void func_151DBBD4(f32 *arg0, s32 arg1, u8 *arg2, u8 arg3, s32 group) {
    Game2062D0Spawn spawn;

    spawn.position[0] = arg0[0];
    spawn.position[1] = arg0[1] + 5.0f;
    spawn.position[2] = arg0[2];
    spawn.type = *arg2;
    spawn.random_f = func_150ADA68();
    spawn.random_i = func_150ADA20();
    func_151D9B8C(
        spawn.type,
        (spawn.random_f * 25.0f) + 10.0f,
        (spawn.random_i % 56U) + 0xC8,
        arg1 + 4,
        spawn.position,
        (func_150ADA20() % 151U) + 0x96,
        0,
        1,
        0,
        arg3,
        group);
}

typedef struct Game1DBCBCPacket {
    s32 flags;
    s16 duration;
    u8 texture, callbackSet;
    s32 frame, frameSpeed;
    u8 alpha, intensity, red, green, blue, colorAlpha, flag16, flag17;
    s32 field18, field1C;
    u8 viewMask;
    s16 fadeTime, fadeRate;
} Game1DBCBCPacket;

void *func_1513C5B0(void *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);

void func_151DBCBC(u8 arg0, f32 arg1, s16 alpha, s32 arg3, f32 *arg4, u8 arg5, s32 group) {
    Game1DBCBCPacket packet;

    packet.texture = 0x38;
    packet.frameSpeed = 0x8000;
    packet.flags = 0x67B02;
    packet.duration = 0x12C;
    packet.frame = 0;
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.red = D_800AB414[arg0][0];
    packet.green = D_800AB414[arg0][1];
    packet.blue = D_800AB414[arg0][2];
    packet.colorAlpha = 0xFF;
    packet.field18 = 0x440001;
    packet.callbackSet = 0;
    packet.flag16 = 0;
    packet.flag17 = 6;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.viewMask = 0xFF;
    packet.field1C = 0;
    if (arg3 != 0) {
        func_1513C73C((s32)&packet, 0, 0, arg3,
                       arg4[0], arg4[1], arg4[2], arg1, arg1,
                       func_150ADA20() & 0xFF, (func_150ADA20() & 1) + ((func_150ADA20() & 1) * 2),
                       0, arg5, group);
        return;
    }
    func_1513C5B0(&packet, 0, 0, 0, arg4[0], arg4[1], arg4[2],
                   arg1, arg1, 0, 0, 0, arg5, group);
}



void func_151DBE80(u8 arg0, f32 arg1, f32 magnitude, s16 duration, s32 *arg4,
                    s32 arg5, u8 arg6, u8 arg7, u8 arg8, s32 group) {
    Game1DBE80Packet packet;

    packet.type = 0x38;
    packet.flags = (arg7 != 0 ? 2 : 1) + 0x440000;
    packet.duration = duration;
    packet.field8 = 0;
    packet.fieldC = 0x4000;
    packet.red = D_800AB414[arg0][0];
    packet.green = D_800AB414[arg0][1];
    packet.blue = D_800AB414[arg0][2];
    packet.alpha = 0xFF;
    packet.scaleX = 1.0f;
    packet.scaleY = 1.0f;
    *(Vec3f *)packet.position = *(Vec3f *)arg4;
    packet.magnitude = magnitude;
    packet.field40 = 0x466C0001;
    packet.selector = arg6;
    packet.flag45 = 0xFF;
    packet.mode = 0;
    packet.flag46 = 0;
    packet.flag47 = 6;
    packet.field48 = 0;
    packet.field4C = 0xFF;
    packet.field50 = 0;
    packet.field54 = 1;
    packet.field56 = 0xFF;
    packet.field38 = 1.0f;
    packet.field3C = 1.0f;
    packet.field28 = 0.0f;
    packet.field2C = 0.0f;
    packet.field30 = 0.0f;
    func_1513D668((s32)&packet, 0, 0xB, 0x11, 0,
                   (func_150ADA20() & 1) + (func_150ADA20() & 1),
                   func_150ADA20() & 0xFF, arg1, arg1, 0, arg5,
                   0, 0, arg8, group);
}

void func_151DC034(Vec3f *arg0, f32 arg1, u8 alpha,
                   s16 timer, u8 arg4, u8 arg5, s32 group) {
    Game1DC034Packet packet;
    s32 random2;
    s32 flags;
    s32 random1;

    packet.texture = D_800AB320[arg4];
    packet.modes = 0x4403;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0x9F0600;
    packet.timer = timer;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.red2 = 0xFF;
    packet.green2 = 0xFF;
    packet.blue2 = 0xFF;
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.halfHeight = arg1;
    packet.halfWidth = arg1;
    packet.position = *arg0;
    packet.offset = D_800A5480;
    packet.velocity = D_800A5480;
    packet.fadeTime = 4;
    packet.fadeRate = 0x3F;
    packet.field22 = 1;
    packet.gravity = 0.0f;
    packet.field24 = 1.0f;
    random1 = (func_150ADA20() & 1) ? 0x80 : 0;
    random2 = (func_150ADA20() & 1) ? 0x40 : 0;
    flags = (D_800AB330[arg4] != 0) ? 0x800000 : 0;
    packet.flags = flags | 1 | random2 | random1 | 0x8000 | 0x4000 | 0x200 | 0x10000;
    packet.field60 = 6;
    packet.field61 = 8;
    packet.updateCallback = -1;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.minSize = 0x3E8;
    packet.maxSize = 1000.0f;
    func_15130280(&packet, 1, 0, 0, arg5, group);
}

/* The second descriptor has the same 0x48-byte layout used by
 * GameEF410Spawn; position-relative fields are consumed by func_15150178. */
typedef struct {
    s16 field00;
    s16 field02;
    s16 field04;
    s16 field06;
    Vec3f vector;
    s16 field14;
    s16 field16;
    f32 field18;
    f32 field1C;
    s16 field20;
    s16 field22;
    f32 field24;
    f32 field28;
    u8 field2C;
    u8 field2D;
    u8 pad2E[2];
    f32 field30;
    f32 field34;
    s8 field38;
    u8 field39;
    u8 pad3A[2];
    f32 field3C;
    s8 field40;
    u8 pad41[3];
    f32 field44;
} Game2062D0SecondaryParams;

void func_15150178(s16 *, f32 *, s32, u8, s32);

void func_151DC260(Vec3f *arg0, s32 arg1, u8 arg2, u8 arg3, s32 group) {
    Game2062D0Params params;

    params.vector = *arg0;
    params.field50 = 0xA;
    params.field52 = 0xA;
    params.field26 = 0xFF;
    params.field28 = -0x40;
    params.field2A = 0x28;
    params.field38 = 3.0f;
    params.field24 = 0;
    params.field54 = 3;
    params.field56 = 1;
    params.field58 = 0x3C;
    params.field5A = 0x28;
    params.field5C = 0x64;
    params.field5E = 0x64;
    params.field68 = 0x10;
    params.field6A = 0xF;
    params.field6C = 0;
    params.field3C = 4.0f;
    params.field40 = 0.80700004f;
    params.field44 = 0.51000005f;
    params.field48 = 12.0f;
    params.field4C = 11.0f;
    params.field64 = 1.0f;
    params.field60 = arg2;
    func_15153F18(&params.field24, &params.vector, arg1, arg3, group);
    {
        Game2062D0SecondaryParams secondary;

        secondary.vector = *arg0;
        secondary.field14 = 0xC;
        secondary.field16 = 6;
        secondary.field02 = 0xFF;
        secondary.field18 = 6.0f;
        secondary.field1C = 8.0f;
        secondary.field00 = 0;
        secondary.field04 = -0x40;
        secondary.field06 = 0x24;
        secondary.field20 = 0x23;
        secondary.field22 = 0xF;
        secondary.field2C = 0x9B;
        secondary.field2D = 0x64;
        secondary.field38 = 1;
        secondary.field39 = arg2;
        secondary.field40 = 1;
        secondary.field24 = -1.266f;
        secondary.field28 = 0.46600002f;
        secondary.field30 = 123.0f;
        secondary.field34 = 134.0f;
        secondary.field3C = 0.6f;
        secondary.field44 = 0.0f;
        func_15150178(&secondary.field00, (f32 *)&secondary.vector, arg1, arg3, group);
    }
}

void func_151DC484(Vec3f *arg0, s32 arg1, u8 arg2, u8 arg3, s32 group) {
    Game2062D0Params params;

    params.vector = *arg0;
    params.field50 = 8;
    params.field52 = 6;
    params.field26 = 0xFF;
    params.field28 = -0x40;
    params.field38 = 3.0f;
    params.field24 = 0;
    params.field2A = 0x28;
    params.field54 = 3;
    params.field56 = 0;
    params.field58 = 0x3C;
    params.field5A = 0x28;
    params.field5C = 0x64;
    params.field5E = 0x64;
    params.field68 = 0x10;
    params.field6A = 0xF;
    params.field6C = 0;
    params.field3C = 2.0f;
    params.field40 = 0.642f;
    params.field44 = 0.314f;
    params.field48 = 8.0f;
    params.field4C = 5.0f;
    params.field64 = 1.0f;
    params.field60 = arg2;
    func_15153F18(&params.field24, &params.vector, arg1, arg3, group);
    {
        Game2062D0SecondaryParams secondary;

        secondary.vector = *arg0;
        secondary.field14 = 0xC;
        secondary.field16 = 6;
        secondary.field02 = 0xFF;
        secondary.field00 = 0;
        secondary.field04 = -0x40;
        secondary.field06 = 0x1A;
        secondary.field20 = 0x23;
        secondary.field22 = 0xF;
        secondary.field2C = 0x9B;
        secondary.field2D = 0x64;
        secondary.field30 = 59.0f;
        secondary.field34 = 59.0f;
        secondary.field38 = 1;
        secondary.field18 = 7.0f;
        secondary.field1C = 3.0f;
        secondary.field24 = -1.23f;
        secondary.field28 = 0.47500002f;
        secondary.field39 = arg2;
        secondary.field40 = 1;
        secondary.field3C = 0.6f;
        secondary.field44 = 0.0f;
        func_15150178(&secondary.field00, (f32 *)&secondary.vector, arg1, arg3, group);
    }
}

/*
 * This unit's complete .data section, 0x8008FCD0-0x8008FD6C plus end-of-object
 * padding to 0x8008FD70 (maintainer ruling 2026-12-07, bounded): three 13-entry
 * tables of this unit's functions. game_FC9E0 and game_1BF090 read the first,
 * game_11D030 its last entry (D_8008FD00), game_173D40 and game_188440 the
 * second (game_173D40 also its entries 6 and 11, D_8008FD1C and D_8008FD30).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*D_8008FCD0[])(void) = {
    (s32 (*)(void))func_151D8E6C,
    func_151D8EB0,
    func_151D8EBC,
    func_151D8EC8,
    func_151D8EFC,
    (s32 (*)(void))func_151D8F30,
    func_151D8F7C,
    func_151D8FB0,
    func_151D8FB0,
    func_151D8FBC,
    func_151D8FC8,
    func_151D8FD4,
    func_151D8FE0,
};
s32 (*D_8008FD04[])(void) = {
    (s32 (*)(void))func_151D97A8,
    (s32 (*)(void))func_151D9878,
    (s32 (*)(void))func_151D98D0,
    (s32 (*)(void))func_151D9820,
    (s32 (*)(void))func_151D9918,
    (s32 (*)(void))func_151D9960,
    (s32 (*)(void))func_151D99C8,
    (s32 (*)(void))func_151D9A20,
    (s32 (*)(void))func_151D9A20,
    (s32 (*)(void))func_151D9A68,
    (s32 (*)(void))func_151D9AC0,
    (s32 (*)(void))func_151D9ADC,
    (s32 (*)(void))func_151D9B34,
};
void (*D_8008FD38[])(void *) = {
    func_151DB004,
    (void ( *)(void*))func_151DB068,
    func_151DB0CC,
    func_151DB15C,
    func_151DB1EC,
    func_151DB27C,
    func_151DB2A8,
    func_151DB2CC,
    func_151DB330,
    (void ( *)(void*))func_151DB3D8,
    func_151DB43C,
    (void ( *)(void*))func_151DB068,
    func_151DB4CC,
};
