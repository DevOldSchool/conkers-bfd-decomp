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

/* Tables of the 13 debris and splash materials, by material number (texture, flags, mode and RGB colour), and between them the short lists of texture numbers from which the texture pickers func_151D8E6C to func_151D9B34 choose at random. D_800AB3C8 is a list of one, like its sibling lists. D_800AB3E8 is the up vector of liquid_splat_create.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gLiquidHitTextures[13] = { 119, 118, 29, 147, 91, 45, 103, 149, 119, 159, 179, 118, 97 };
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
const u8 gLiquidTrailTextures[13] = { 13, 0, 9, 6, 4, 5, 11, 12, 12, 14, 15, 8, 10 };
const u8 D_800AB404[13] = { 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0 };
const u8 gLiquidRippleColors[13][3] = {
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

s32 zone_test_actor_by_index(u32, u32);

u8 liquid_get_level_kind(void) {
    if ((gLevel == LEVEL_W1_BULL_PADDOCK) && (zone_test_actor_by_index(0, 0x1C) == 0)) {
        return 0xA;
    }
    return gLevelLiquidKind;
}

u8 func_151D8E6C(void) {
    Func151D8E6CBytes sp1C;

    sp1C = D_800AB340;
    return ((u8 *)&sp1C)[random_u32() % 3U];
}
s32 func_151D8EB0(void) {
    return 0x75;
}
s32 func_151D8EBC(void) {
    return 0x1D;
}

s32 func_151D8EC8(void) {
    s32 var_v1;

    if (random_u32() & 1) {
        var_v1 = 0x11;
    } else {
        var_v1 = 0x93;
    }
    return var_v1 & 0xFF;
}
s32 func_151D8EFC(void) {
    s32 var_v1;

    if (random_u32() & 1) {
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
    index = random_u32() % 5U;
    return sp20.values[index];
}

s32 func_151D8F7C(void) {
    s32 var_v1;

    if (random_u32() & 1) {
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
    return ((u8 *)&sp1C)[random_u32() & 3];
}
typedef struct Game1D9014Motion {
    f32 size;
    u8 angleX, angleY;
    s8 stepX, stepY;
    f32 amplitudeX, amplitudeY;
    f32 scaleX, scaleY;
    u8 kind, flags;
    u8 pad1A[2];
} Game1D9014Motion;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

void *liquid_drop_create(f32 *arg0, f32 *arg1, u8 arg2, f32 gravity,
                   s16 arg4, u8 alpha, f32 halfHeight, u8 arg7, f32 scaleX,
                   f32 scaleY, u8 arg10, void *arg11, u8 arg12, u8 arg13,
                   u8 arg14, s32 group) {
    SpriteEffect *result;
    SpriteEffectParams packet;
    Game1D9014Motion motion;
    // RULE-EXCEPTION: reuse, mode holds the blend, special and motion bits and timed the visible and motion enable bits in turn (as in liquid_mist_create); separate locals grow the frame (addiu sp,sp,-200 at 0x151D9014 becomes -208) and score 699-729, other pairings score 30-155
    s32 timed;
    s32 mode;
    s32 random2;
    s32 random1;
    s32 mask;

    packet.texture = gLiquidDropTextureCallbacks[arg2]();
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
    packet.offset = gVectorZero;
    packet.velocity = *(Vec3f *)arg1;
    packet.unk_22 = 1;
    packet.gravity = gravity;
    packet.unk_24 = 1.0f;
    if (arg10 != 0) mask = 0x10000;
    else mask = 0;
    if (random_u32() & 1) random1 = 0x80;
    else random1 = 0;
    if (random_u32() & 1) random2 = 0x40;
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
    packet.unk_60 = 6;
    packet.unk_61 = 8;
    packet.drawCallback = -1;
    if (arg7 != 0) packet.updateCallback = 0x21;
    else packet.updateCallback = 0x22;
    packet.expiredCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.minSize = 0;
    packet.maxSize = 10000.0f;
    // RULE-EXCEPTION: value-neutral mask on both angles, without either & 0xFF (or with (u8) casts) the sb t1,0x3E($sp) in the delay slot of jal random_u32 at 0x151D92E4 moves (scores 100)
    motion.angleX = random_u32() & 0xFF;
    motion.angleY = random_u32() & 0xFF;
    if (packet.texture == 0x40 || packet.texture == 0x67) {
        motion.size = packet.halfWidth = packet.halfHeight = halfHeight * 0.7f;
    } else {
        motion.size = packet.halfWidth = packet.halfHeight = halfHeight;
    }
    motion.stepX = random_u32() % 6U + 5;
    motion.stepY = random_u32() % 6U + 5;
    motion.amplitudeX = (random_fraction() * 0.25f + 0.2f) * motion.size;
    motion.amplitudeY = (random_fraction() * 0.25f + 0.2f) * motion.size;
    motion.scaleX = scaleX;
    motion.kind = arg2;
    motion.scaleY = scaleY;
    // RULE-EXCEPTION: layout, both motion bit tests share a line; split over lines, li $v1,1 at 0x151D9354 moves before lbu $t4,0xFF($sp) (scores 60)
    if (arg12 != 0) timed = 0; else timed = 1; if (arg13 != 0) mode = 2; else mode = 0;
    motion.flags = mode | timed;
    result = sprite_effect_create_with_ground(&packet, 1, arg11,
                          0x1C, arg14, group);
    if (result != NULL) memcpy(result + 1, &motion, 0x1C);
    return result;
}


s32 liquid_drop_land(SpriteEffect *, Vec3f *);

s32 liquid_drop_update(s32 actor, s32 arg1) {
    s32 var_v1;

    if (liquid_drop_update_wobble((void *)actor, (void *)arg1) != 0) {
        if (liquid_drop_land((SpriteEffect *)actor, (Vec3f *)arg1) != 0) {
            var_v1 = 1;
        } else {
            var_v1 = 0;
        }
    } else {
        var_v1 = 0;
    }
    return var_v1;
}
s32 liquid_drop_update_wobble(void *arg0, void *arg1) {
    Game1D9014Motion *motion;

    arg1 = arg0;
    motion = (Game1D9014Motion *)((SpriteEffect *)arg1 + 1);
    if (motion->flags & 1) {
        return 1;
    }
    motion->angleX += motion->stepX * gFrameTicks;
    motion->angleY += motion->stepY * gFrameTicks;
    ((SpriteEffect *)arg1)->halfWidth = effect_cos_byte((u8)(motion->angleX - 0x40)) * motion->amplitudeX + motion->size;
    ((SpriteEffect *)arg1)->halfHeight = effect_cos_byte((u8)(motion->angleY - 0x40)) * motion->amplitudeY + motion->size;
    return 1;
}
s32 vector_is_in_world(f32 *);
s32 collision_find_ground(f32 *, u16, f32, void *);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
void liquid_splash_create(u8, f32, u8, s32, f32 *, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 liquid_drop_land(SpriteEffect *actor, Vec3f *arg1) {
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
        if (vector_is_in_world(&point.x) == 0) return 0;
        if (collision_find_ground(&point.x, 0, actor->position.y, &actor->ground) != 0) {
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
                    liquid_splash_create(motion->kind, motion->scaleY * average,
                        actor->alpha, (s32)actor->ground.points, &point.x, actor->unk_0C, actor->link.group);
                } else if (random_u32() & 1) {
                    liquid_splat_create(motion->kind, average * 0.09f * motion->scaleX,
                        actor->alpha, (s32)actor->ground.points, &point.x, 0x64, 0, 1, 0, actor->unk_0C, actor->link.group);
                } else {
                    liquid_splash_sprite_create(motion->kind, average * 0.025f * motion->scaleX,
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
    return *((u8 *)&sp1C + ((random_u32() % 7U) * 4) + 3);
}

u8 func_151D9820(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB36C;
    return *((u8 *)&sp1C + ((random_u32() % 3U) * 4) + 3);
}
u8 func_151D9878(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB378;
    return *((u8 *)&sp1C + ((random_u32() % 3U) * 4) + 3);
}

u8 func_151D98D0(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB384;
    index = random_u32() % 2U;
    return *((u8 *)&sp20 + (index * 4) + 3);
}

u8 func_151D9918(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB38C;
    index = random_u32() % 2U;
    return *((u8 *)&sp20 + (index * 4) + 3);
}

u8 func_151D9960(void) {
    Game2062D0Quint sp1C;

    sp1C = D_800AB394;
    return *((u8 *)&sp1C + ((random_u32() % 5U) * 4) + 3);
}
u8 func_151D99C8(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB3A8;
    return *((u8 *)&sp1C + ((random_u32() % 3U) * 4) + 3);
}

u8 func_151D9A20(void) {
    Game2062D0Pair sp20;
    u32 index;

    sp20 = D_800AB3B4;
    index = random_u32() % 2U;
    return *((u8 *)&sp20 + (index * 4) + 3);
}
u8 func_151D9A68(void) {
    Game2062D0Triple sp1C;

    sp1C = D_800AB3BC;
    return *((u8 *)&sp1C + ((random_u32() % 3U) * 4) + 3);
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
    return *((u8 *)&sp1C + ((random_u32() % 3U) * 4) + 3);
}
u8 func_151D9B34(void) {
    Game2062D0Quad sp20;
    s32 pad;

    sp20 = D_800AB3D8;
    return *((u8 *)&sp20 + ((random_u32() & 3) * 4) + 3);
}
typedef struct {
    s16 timer;
    u8 pad2[2];
    f32 size;
    Vec3f direction;
    u8 color, mode, kind, pad17;
} Game2062D0Secondary;
void *memcpy(void *, const void *, u32);
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
f32 vec3f_dot(Vec3f *, Vec3f *);
s32 triangle_get_normal(void *, void *, void *, void *);
s32 vector_normalize(Vec3f *, Vec3f *, f32 *, f32 *);

void liquid_splat_create(u8 arg0, f32 arg1, u8 color, s32 arg3, f32 *arg4,
                   s16 arg5, u8 arg6, u8 arg7, u8 arg8, u8 arg9, s32 group) {
    QuadEffectParams particle;
    s32 timed;
    Vec3f first, second, normal, up;
    s32 mode;
    Game2062D0Secondary secondary;
    s32 lifetime;
    s32 enabled;
    s32 random3;
    s32 random2;
    s32 random1;

    particle.fadeTime = 32;
    particle.fadeRate = 7;
    particle.texture = gLiquidSplatTextureCallbacks[arg0]();
    timed = arg5 == -1 ? 0 : 1;
    mode = D_800AB330[arg0] != 0 ? 0x20000 : 0;
    particle.flags = mode | timed | 0x8000 | 0x4000 | 0x2000 | 0x1000 | 0x400 | 0x200 | 0x100;
    if (arg5 == -1) particle.timer = 300;
    else particle.timer = arg5;
    particle.alpha = color;
    particle.frame = 0;
    particle.frameSpeed = 0;
    particle.intensity = 255;
    particle.blue = 0;
    particle.green = 0;
    particle.red = 0;
    particle.colorAlpha = 255;
    // RULE-EXCEPTION: reuse, timed and mode take the particle mode halves after the flag bits (as in liquid_mist_create); separate step/shape locals make the frame 0xe0 not 0xd8 (score 468; neither reuse 0xe8, 876); reusing lifetime/enabled here and below also scores 0
    timed = arg6 ? 2 : 3;
    mode = arg7 ? 0x3B : 0x22;
    particle.unk_18 = (mode << 16) + timed;
    particle.callbackSet = 0;
    particle.unk_16 = 0;
    particle.unk_17 = 7;
    particle.viewMask = 255;
    particle.unk_1C = 0;
    random1 = random_u32();
    random2 = random_u32();
    random3 = random_u32();
    // RULE-EXCEPTION: reuse, timed and mode then hold the fade and alpha arguments; separate fade/alpha locals keep the frame at 0xe0 not 0xd8 (score 468); reusing lifetime/enabled also scores 0
    timed = arg7 ? 3 : 0;
    mode = arg7 ? 255 : 0;
    if (quad_effect_create_on_triangle_with_lights(&particle, 0, 0, arg3, arg4[0], arg4[1], arg4[2],
                      arg1, arg1, random1 & 255, ((random3 & 1) * 2) + (random2 & 1),
                      timed, mode, 0, arg9, group) != NULL && arg8 &&
        triangle_get_normal((void *)arg3, &first, &second, &normal) != 0) {
        up = D_800AB3E8;
        vector_normalize(&normal, &normal, NULL, NULL);
        if (vec3f_dot(&normal, &up) < -0.5f) {
            u8 *object;

            secondary.timer = 0;
            secondary.size = arg1 * 4.5f;
            secondary.direction = *(Vec3f *)arg4;
            secondary.color = color;
            secondary.mode = arg7;
            secondary.kind = arg0;
            lifetime = arg5 == -1 ? 300 : arg5;
            enabled = arg5 == -1 ? 0 : 1;
            object = timer_callback_object_create(lifetime, -1, 0x4A, -1, enabled, 0, 0x18, arg9, group);
            if (object != NULL) memcpy(object + 0x28, &secondary, 0x18);
        }
    }
}
f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32,
                   f32, u8, void *, u8, u8, u8, s32);

void liquid_splat_update_drip(TimedEffect *arg0) {
    Game2062D0Secondary *temp_v1;

    ((Game2062D0Secondary *)(arg0 + 1))->timer =
        (s16)(((Game2062D0Secondary *)(arg0 + 1))->timer - gFrameTicks);
    if (((Game2062D0Secondary *)(arg0 + 1))->timer < 0) {
        temp_v1 = (Game2062D0Secondary *)(arg0 + 1);
        liquid_drop_create(&temp_v1->direction.x, &gVectorZero.x,
                       (s32)temp_v1->kind,
                       (random_fraction() * 0.157f) + -0.657f,
                       (random_u32() % 41U) + 0x23,
                       (s32)temp_v1->color, temp_v1->size, 0,
                       1.0f, 1.0f, (s32)temp_v1->mode, 0, 1, 0,
                       (s32)arg0->unk_0C, (s32)arg0->link.group);
        temp_v1->timer =
            (s16)((random_u32() % 111U) + 0x1E);
    }
}
void liquid_ripple_create(u8, f32, s16, s32, f32 *, u8, s32);
void *liquid_splash_create_flat(u8, f32, f32, u8, s16, s32, f32 *, s32, s32);

void liquid_splash_create(u8 arg0, f32 arg1, u8 alpha, s32 arg3, f32 *arg4,
                   u8 arg5, s32 group) {
    liquid_ripple_create(arg0, arg1 * 0.5f, alpha, arg3, arg4, arg5, group);
    if ((arg0 != 5) && (arg0 != 2)) {
        liquid_splash_create_flat(arg0, arg1 * 0.0003f, 1.01f, alpha, 0x64,
                      arg3, arg4, arg5, group);
    }
}
typedef struct Game1DA368Motion {
    u8 angle0, angle1;
    s8 speed0, speed1;
    f32 amplitude0, amplitude1;
    f32 phase, center, decay;
    u8 kind;
} Game1DA368Motion;

/* What follows a BeamEffect made by beam_effect_create_on_ground: the 0x18 bytes that function fills, then the caller's own data. */
typedef struct Game1DA368Payload {
    u8 unk_00[0x18];
    Game1DA368Motion motion;
} Game1DA368Payload;

void *liquid_splash_create_flat(u8 arg0, f32 arg1, f32 decay, u8 arg3, s16 duration, s32 arg5, f32 *arg6, s32 arg7, s32 arg8) {
    BeamEffect *result;
    BeamEffectParams packet;
    Game1DA368Motion motion;

    motion.angle0 = 0;
    motion.angle1 = 0;
    motion.center = arg1;
    motion.speed0 = random_u32() % 5U + 2;
    motion.speed1 = random_u32() % 5U + 2;
    motion.amplitude0 = (random_fraction() * 0.2f + 0.1f) * motion.center;
    motion.amplitude1 = (random_fraction() * 0.2f + 0.1f) * motion.center;
    motion.kind = arg0;
    motion.phase = 0.0f;
    packet.texture = gLiquidSplatTextureCallbacks[arg0]();
    packet.modes = 3;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xFF;
    packet.width = packet.height = arg1;
    packet.position = *(Vec3f *)arg6;
    packet.flags = 0x0CDC0008;
    packet.unk_34.x = 1.0f;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.unk_28.x = 0.0f;
    packet.unk_28.y = 0.0f;
    packet.unk_28.z = 0.0f;
    if (duration == -1) {
        packet.timer = 0x12C;
        motion.decay = 1.0f;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
    } else {
        packet.timer = duration;
        packet.flags = 0x0CDC0009;
        motion.decay = decay;
        if (duration >= 0x100) {
            packet.fadeTime = 0xFF;
        } else {
            packet.fadeTime = duration;
        }
        if (duration >= 0x100) {
            packet.fadeRate = 1;
        } else {
            packet.fadeRate = 0xFF / duration;
        }
    }
    packet.alpha = arg3;
    packet.intensity = 0xFF;
    packet.callbackSet = 0;
    packet.unk_46 = 4;
    packet.unk_47 = 5;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.unk_50 = 0;
    result = beam_effect_create_on_ground(&packet, 0, 0xE, 0x13, 0, (random_u32() & 1) + (random_u32() & 1),
                           random_u32() & 0xFF, 500.0f, 500.0f, 0, arg5, 0, 0x1C, 0xFF, 0);
    if (result != NULL) {
        memcpy(&((Game1DA368Payload *)(result + 1))->motion, &motion, 0x1C);
    }
    return result;
}
void *liquid_mist_create(u8, f32 *, f32 *, f32, f32, f32, f32,
                    s16, u8, s16, s16, u8, u8, s32);


s32 liquid_splash_flat_update(BeamEffect *arg0) {
    Game1DA368Motion *motion;

    motion = &((Game1DA368Payload *)(arg0 + 1))->motion;
    motion->angle0 += motion->speed0 * gFrameTicks;
    motion->angle1 += motion->speed1 * gFrameTicks;
    arg0->width = effect_cos_byte(motion->angle0 - 0x40) * motion->amplitude0 + motion->center;
    arg0->height = effect_cos_byte(motion->angle1 - 0x40) * motion->amplitude1 + motion->center;
    {
        f32 average;
        Vec3f position;
        Vec3f velocity;
        s16 angle;
        s16 lifetime;
        f32 radius;
        f32 speed;

        motion->phase += (0.15f + random_fraction() * 0.1f) * gFrameTimeStep;
        average = (arg0->width + arg0->height) * 0.5f;
        if (motion->phase > 1.0f) {
            do {
                {
                    f32 cosine;
                    f32 sine;

                    angle = random_u32() & 0xFF;
                    radius = random_fraction() * (average * 500.0f);
                    cosine = effect_cos_byte(angle - 0x40);
                    sine = effect_cos_byte(angle);
                    position.x = arg0->position.x + sine * radius;
                    position.y = arg0->position.y + -3.5f;
                    position.z = arg0->position.z + cosine * radius;
                }
                velocity.x = 0.0f;
                velocity.y = 0.0f;
                velocity.z = 0.0f;
                lifetime = (random_u32() % 51U) + 0x96;
                speed = random_fraction();
                liquid_mist_create(motion->kind, &position.x, &velocity.x, average * 471.0f,
                              ((speed * 154.0f) + 10106.0f) * 0.0001f,
                              1.0f, ((random_fraction() * 25.0f) + -50.0f) * 0.001f,
                              lifetime, 0x9B, lifetime, 0xFF / lifetime, 1, arg0->unk_0C, arg0->link.group);
                motion->phase -= 1.0f;
            } while (motion->phase > 1.0f);
        }
    }
    return 1;
}

s32 liquid_splash_flat_update_2(BeamEffect *arg0) {
    s32 var_v1;
    Game1DA368Motion *temp_v0;

    if (arg0->flags & 1) {
        temp_v0 = &((Game1DA368Payload *)(arg0 + 1))->motion;
        var_v1 = gFrameTicks;
        while (var_v1--) {
            temp_v0->center *= temp_v0->decay;
        }
    }
    return 1;
}


typedef struct {
    f32 scaleX, scaleY;
    u8 kind;
    u8 pad9[3];
} Game1DA6F8Extension;

void *memcpy(void *, const void *, u32);

void *liquid_trail_create(Vec3f *arg0, Vec3f *arg1,
                    f32 scale, s16 arg3, u8 arg4, f32 magnitude, s32 arg6,
                    u8 arg7, f32 scaleX, f32 scaleY, u8 arg10, u8 arg11,
                    s32 arg12, s16 arg13, s16 arg14, s32 arg15,
                    u8 arg16, s32 group) {
    TrailEffect *result;
    TrailEffectParams descriptor;
    TrailMotionParams config;
    Game1DA6F8Extension extension;
    s32 mode0;
    s32 mode1;
    s32 flagA;
    s32 flagB;
    TrailRenderParams preset;

    descriptor.capacity = arg6;
    descriptor.position = *arg0;
    descriptor.timer = arg3 + 0x10;
    descriptor.flags = 0x35;
    descriptor.callbackSet = 1;
    descriptor.updateCallback3 = -1;
    descriptor.unk_18 = arg15;
    config.width = magnitude;
    config.velocity = *arg1;
    config.gravity = scale;
    config.unk_14 = -10000.0f;
    flagA = D_800AB404[arg11] != 0 ? 0x20 : 0;
    flagB = D_800AB330[arg11] != 0 ? 0x80 : 0;
    config.flags = flagB | 8 | flagA | 0x40;
    config.texture = gLiquidTrailTextures[arg11];
    config.intensity = 0xFF;
    config.alpha = arg4;
    config.fadeOutStart = arg13;
    config.fadeOutRate = arg14;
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

        preset.renderFlags = 0;
        preset.geometrySet = 0x220005;
        preset.geometryClear = 0x50600;
        preset.renderMode = 3;
        preset.combineMode = 0x46;
        preset.renderFlags2 = 0x80;
        preset.renderFlags3 = 0x20;
        preset.primMode = 0;
        preset.envMode = 0xC;
        if (arg10 != 0) {
            extraB = 2;
            extraA = 0xFF;
        } else {
            extraB = 0;
            extraA = 0;
    }
    result = trail_effect_create_with_motion(&descriptor, &config, 0x10, 1, 0, 0,
                           mode0, mode1, 0, extraB, extraA, &preset,
                           arg12, arg16, group);
    }
    if (result != NULL) {
        memcpy((TrailMotion *)result->data + 1, &extension, 0xC);
    }
    return result;
}

void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
typedef struct Game1DA6F8Payload {
    TrailMotion motion;
    Game1DA6F8Extension extension;
} Game1DA6F8Payload;
s32 liquid_trail_hit_ground(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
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
    random = random_u32();
    if (random & 1) {
        liquid_splat_create(extension->kind, payload->motion.width * 3.0f * extension->scaleX,
                       payload->motion.alpha, arg5, position, 0x64, 0, 1, 0,
                       arg0->unk_0C, arg0->link.group);
    } else {
        liquid_splash_sprite_create(extension->kind, payload->motion.width * 1.1f * extension->scaleX,
                       payload->motion.alpha, position, 1, arg0->unk_0C, arg0->link.group);
    }
    payload->motion.update = 4;
    return 1;
}
void liquid_splash_create(u8, f32, u8, s32, f32 *, u8, s32);

s32 liquid_trail_hit_water(TrailEffect *arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4,
                  s32 arg5) {
    Game1DA6F8Payload *payload;
    TrailMotionPoint *points;
    f32 position[3];

    points = arg0->points;
    payload = arg0->data;
    position[0] = points[arg0->tail].position.x;
    position[1] = arg4;
    position[2] = points[arg0->tail].position.z;
    liquid_splash_create(payload->extension.kind, payload->motion.width * 11.0f * payload->extension.scaleY, payload->motion.alpha, arg5, position,
                    arg0->unk_0C, arg0->link.group);
    payload->motion.update = 4;
    return 1;
}
typedef struct Game1DAB58Extension {
    u8 phase;
    s8 step;
    u8 pad2[2];
    f32 scaleX, scaleY;
} Game1DAB58Extension;

void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void liquid_splash_sprite_create(u8 arg0, f32 arg1, u8 alpha, f32 *arg3, s32 arg4, u8 arg5, s32 group) {
    s32 resource;
    BeamEffectParams packet;
    Game1DAB58Extension extension;
    s32 mode;
    s32 flags;
    register BeamEffect *effect;

    packet.texture = gLiquidDropTextureCallbacks[arg0]();
    if (((u8 *)&arg4)[3] != 0) {
        mode = 0x3B;
    } else {
        mode = 0x22;
    }
    packet.modes = (mode << 8) + 3;
    packet.timer = 0x64;
    packet.blue = 0;
    packet.green = 0;
    packet.red = 0;
    packet.colorAlpha = 0xFF;
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.position = *(Vec3f *)arg3;
    if (D_800AB330[arg0] != 0) {
        mode = 0x40000000;
    } else {
        mode = 0;
    }
    packet.flags = mode | 0x0CDC0009;
    packet.unk_28.x = 0.0f;
    packet.unk_28.y = 0.0f;
    packet.unk_28.z = 0.0f;
    packet.unk_34.x = 1.0f;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.height = arg1;
    packet.width = arg1;
    packet.unk_46 = 0;
    packet.unk_47 = 7;
    extension.phase = 0;
    extension.step = (random_u32() % 3U) + 6;
    extension.scaleX = random_fraction() * 0.2f + 0.1f;
    extension.scaleY = random_fraction() * 0.2f + 0.1f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.unk_50 = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    if (random_u32() & 1) {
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
    effect = beam_effect_create_with_colors(&packet, gBeamDefaultColors, 0, 0x14, 0, 0xE,
                           flags | 2, resource, mode, 0xC, (u8)arg5, group);
    if (effect != 0) {
        memcpy(effect + 1, &extension, 0xC);
    }
}
/* Call context: effect_cos_byte: unique active project prototype */

s32 liquid_splash_sprite_update_2(BeamEffect *arg0) {
    Game1DAB58Extension *extension = (Game1DAB58Extension *)(arg0 + 1);
    f32 s;

    s = effect_cos_byte((u8)((extension->phase += extension->step * gFrameTicks) - 0x40));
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

void double_buffer_get(void *, s16, s32, void **, u8 *);
void *liquid_splash_sprite_build_vertices(Game2062D0QuadMesh *arg0, s16 arg1) {
    Game2062D0MeshVertex *vertices;
    void *result;
    f32 scale;
    f32 height;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    double_buffer_get(arg0->buffers, arg1, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(arg0->buffers[arg1], arg0->templateData, 0x40);
            memcpy(arg0->buffers[arg1] + 0x40, arg0->templateData, 0x40);
        }
    } else {
        return 0;
    }
    scale = arg0->scale * arg0->scaleMultiplier;
    height = arg0->height * arg0->heightMultiplier;
    offsetZ = gViewYawSin[arg1] * scale;
    offsetX = gViewYawCos[arg1] * scale;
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
    ((SpriteEffectParams *)arg0)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->green = 0;
    ((SpriteEffectParams *)arg0)->blue = 0;
    ((SpriteEffectParams *)arg0)->red2 = (s8) ((random_u32(arg0) % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->green2 = 0;
    ((SpriteEffectParams *)arg0)->blue2 = 0;
}
void func_151DB068(SpriteEffectParams *arg0) {
    u8 temp_v1;
    u8 temp_v1_2;

    temp_v1 = (random_u32() % 56U) + 0x64;
    arg0->green = temp_v1;
    arg0->red = temp_v1;
    arg0->blue = 0;
    temp_v1_2 = (random_u32(arg0) % 46U) + 0xB4;
    arg0->green2 = temp_v1_2;
    arg0->red2 = temp_v1_2;
    arg0->blue2 = 0;
}
void func_151DB0CC(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->green = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->blue = 0;
    ((SpriteEffectParams *)arg0)->red2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->green2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->blue2 = 0;
}
void func_151DB15C(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->green = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->blue = 0;
    ((SpriteEffectParams *)arg0)->red2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->green2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->blue2 = 0;
}
void func_151DB1EC(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->green = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->blue = 0;
    ((SpriteEffectParams *)arg0)->red2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->green2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->blue2 = 0;
}
void func_151DB27C(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = 0xFF;
    ((SpriteEffectParams *)arg0)->green = 0xFF;
    ((SpriteEffectParams *)arg0)->blue = 0xFF;
    ((SpriteEffectParams *)arg0)->red2 = 0xB4;
    ((SpriteEffectParams *)arg0)->green2 = 0xC8;
    ((SpriteEffectParams *)arg0)->blue2 = 0xC8;
}
void func_151DB2A8(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = 0;
    ((SpriteEffectParams *)arg0)->green = 0xC8;
    ((SpriteEffectParams *)arg0)->blue = 0;
    ((SpriteEffectParams *)arg0)->red2 = 0;
    ((SpriteEffectParams *)arg0)->green2 = 0xC8;
    ((SpriteEffectParams *)arg0)->blue2 = 0;
}
void func_151DB2CC(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = 0;
    ((SpriteEffectParams *)arg0)->green = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->blue = 0;
    ((SpriteEffectParams *)arg0)->red2 = 0;
    ((SpriteEffectParams *)arg0)->green2 = (s8) ((random_u32(arg0) % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->blue2 = 0;
}
void func_151DB330(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = (s8) ((random_u32() % 21U) + 0x5F);
    ((SpriteEffectParams *)arg0)->green = (s8) ((random_u32() % 21U) + 0x5F);
    ((SpriteEffectParams *)arg0)->blue = (s8) ((random_u32() % 11U) + 0x2D);
    ((SpriteEffectParams *)arg0)->red2 = (s8) ((random_u32() & 0xF) + 0x3A);
    ((SpriteEffectParams *)arg0)->green2 = (s8) ((random_u32() & 0xF) + 0x3C);
    ((SpriteEffectParams *)arg0)->blue2 = (s8) ((random_u32() % 11U) + 0x19);
}
void func_151DB3D8(SpriteEffectParams *arg0) {
    u8 temp_v1;
    u8 temp_v1_2;

    arg0->red = 0;
    temp_v1 = (random_u32() % 56U) + 0x50;
    arg0->blue = temp_v1;
    arg0->green = temp_v1;
    arg0->red2 = 0;
    temp_v1_2 = (random_u32(arg0) % 46U) + 0xB4;
    arg0->blue2 = temp_v1_2;
    arg0->green2 = temp_v1_2;
}
void func_151DB43C(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->green = 0;
    ((SpriteEffectParams *)arg0)->blue = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)arg0)->red2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)arg0)->green2 = 0;
    ((SpriteEffectParams *)arg0)->blue2 = (s8) ((random_u32() % 46U) + 0xB4);
}
void func_151DB4CC(void *arg0) {
    ((SpriteEffectParams *)arg0)->red = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)arg0)->green = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)arg0)->blue = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)arg0)->red2 = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)arg0)->green2 = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)arg0)->blue2 = (s8) ((random_u32() % 56U) + 0xC8);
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

void *liquid_mist_create(u8 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4,
                    f32 scale, f32 gravity, s16 timer, u8 alpha, s16 fadeTime,
                    s16 fadeRate, u8 arg11, u8 arg12, s32 group) {
    SpriteEffectParams packet;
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
        extension.stepX = random_u32() % 7U - 3;
        extension.stepY = random_u32() % 7U - 3;
        extension.stepZ = random_u32() % 7U - 3;
        extension.amplitude.x = (random_fraction() * 0.05f + 0.05f) * arg3;
        extension.amplitude.y = (random_fraction() * 0.03f + 0.03f) * arg3;
        extension.amplitude.z = (random_fraction() * 0.05f + 0.05f) * arg3;
    } else {
        extension.stepX = 0;
        extension.stepY = 0;
        extension.stepZ = 0;
        extension.amplitude = gVectorZero;
    }
    gLiquidMistColorCallbacks[arg0](&packet);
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
    packet.offset = gVectorZero;
    packet.velocity = *(Vec3f *)arg2;
    packet.gravity = gravity;
    packet.fadeTime = fadeTime;
    packet.fadeRate = fadeRate;
    if (timer == -1) {
        packet.unk_22 = 1;
    } else {
        packet.unk_22 = timer;
    }
    packet.unk_24 = arg4;
    random1 = (random_u32() & 1) ? 0x80 : 0;
    random2 = (random_u32() & 1) ? 0x40 : 0;
    // RULE-EXCEPTION: reuse, timed and mode take the packet's timed and mode bits after the extension's; separate locals grow the frame (addiu sp,sp,-192 at 0x151DB5D0 becomes -200) and score 686, swapped names score 45
    timed = timer == -1 ? 0 : 1;
    mode = arg11 ? 0x1000 : 0;
    // RULE-EXCEPTION: split flag bits, the reference ORs 0x6 and 0xCE00 with the temps of the split form (0x151DB8B4 or $t9,$v0,$v1; 0x151DB8B8 ori $t4,$t9,0x6); 6 | 0xCE00 renumbers them and scores 160, the folded 0x84CE06 scores 655
    packet.flags = mode | timed | 2 | 4 | random2 | random1 | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x40000 | 0x800000;
    packet.unk_60 = 8;
    packet.unk_61 = 6;
    packet.updateCallback = 5;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 255;
    packet.minSize = 1000;
    packet.maxSize = 1000.0f;
    result = sprite_effect_create_with_ground(&packet, 1, NULL, 0x1C, arg12, group);
    if (result != NULL) {
        memcpy(&result->extension, &extension, 0x1C);
    }
    return result;
}
/* Call context: vector_damp_horizontal: unique active project prototype */
/* Call context: effect_cos_byte: unique active project prototype */
void vector_damp_horizontal(void *, f32);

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

s32 liquid_mist_update(Game2062D0Owner *arg0, s32 arg1) {
    Game2062D0Motion *m = &arg0->motion;
    f32 temp_fv0;
    f32 sp24;
    f32 sp20;

    if (m->flags & 2) {
        vector_damp_horizontal(arg0->unk58, m->unk4);
    }
    if (m->flags & 1) {
        m->angle[0] += m->speed[0] * gFrameTicks;
        m->angle[1] += m->speed[1] * gFrameTicks;
        m->angle[2] += m->speed[2] * gFrameTicks;
        sp20 = effect_cos_byte(m->angle[0] - 0x40);
        sp24 = effect_cos_byte(m->angle[1] - 0x40);
        temp_fv0 = effect_cos_byte(m->angle[2] - 0x40);
        arg0->out[0] = m->scale[0] * sp20;
        arg0->out[1] = m->scale[1] * sp24;
        arg0->out[2] = m->scale[2] * temp_fv0;
    }
    return 1;
}

void liquid_trail_emit(Game17CAF0AngleRanges *, Game153CCCConfig *, s32, u8, s32);

void liquid_trail_emit_upward(Vec3f *arg0, s32 arg1, u8 arg2, u8 arg3, s32 group) {
    Game153CCCConfig config;
    Game17CAF0AngleRanges angles;

    config.position = *arg0;
    config.countBase = (s16) arg1;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x40;
    angles.pitchRange = 0x2E;
    config.magnitudeBase = 5.5f;
    config.countRange = 0;
    angles.yawBase = 0;
    config.variantBase = 3;
    config.variantRange = 2;
    config.lifeBase = 0x1E;
    config.lifeRange = 0x1E;
    config.modeBase = 0x9B;
    config.modeRange = 0x64;
    config.unk_3C = 0x10;
    config.unk_3E = 0xF;
    config.unk_40 = 0;
    config.magnitudeRange = 2.9399998f;
    config.scaleBase = 0.61300004f;
    config.scaleRange = 0.60300004f;
    config.directionBase = 10.0f;
    config.directionRange = 10.2f;
    config.chance = 0.5f;
    config.kind = arg2;
    liquid_trail_emit(&angles, &config, 0, arg3, group);
}
f32 random_fraction(void);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);

typedef struct {
    f32 random_f;
    s32 random_i;
    u8 pad_8[7];
    u8 type;
    f32 position[3];
} Game2062D0Spawn;

void ground_point_create_splat(f32 *arg0, s32 arg1, u8 *arg2, u8 arg3, s32 group) {
    Game2062D0Spawn spawn;

    spawn.position[0] = arg0[0];
    spawn.position[1] = arg0[1] + 5.0f;
    spawn.position[2] = arg0[2];
    spawn.type = *arg2;
    spawn.random_f = random_fraction();
    spawn.random_i = random_u32();
    liquid_splat_create(
        spawn.type,
        (spawn.random_f * 25.0f) + 10.0f,
        (spawn.random_i % 56U) + 0xC8,
        arg1 + 4,
        spawn.position,
        (random_u32() % 151U) + 0x96,
        0,
        1,
        0,
        arg3,
        group);
}

void *quad_effect_create_flat(QuadEffectParams *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);

void liquid_ripple_create(u8 arg0, f32 arg1, s16 alpha, s32 arg3, f32 *arg4, u8 arg5, s32 group) {
    QuadEffectParams packet;

    packet.texture = 0x38;
    packet.frameSpeed = 0x8000;
    packet.flags = 0x67B02;
    packet.timer = 0x12C;
    packet.frame = 0;
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.red = gLiquidRippleColors[arg0][0];
    packet.green = gLiquidRippleColors[arg0][1];
    packet.blue = gLiquidRippleColors[arg0][2];
    packet.colorAlpha = 0xFF;
    packet.unk_18 = 0x440001;
    packet.callbackSet = 0;
    packet.unk_16 = 0;
    packet.unk_17 = 6;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.viewMask = 0xFF;
    packet.unk_1C = 0;
    if (arg3 != 0) {
        quad_effect_create_on_triangle(&packet, 0, 0, arg3,
                       arg4[0], arg4[1], arg4[2], arg1, arg1,
                       random_u32() & 0xFF, (random_u32() & 1) + ((random_u32() & 1) * 2),
                       0, arg5, group);
        return;
    }
    quad_effect_create_flat(&packet, 0, 0, 0, arg4[0], arg4[1], arg4[2],
                   arg1, arg1, 0, 0, 0, arg5, group);
}



void liquid_ripple_create_on_ground(u8 arg0, f32 arg1, f32 magnitude, s16 duration, s32 *arg4,
                    s32 arg5, u8 arg6, u8 arg7, u8 arg8, s32 group) {
    BeamEffectParams packet;

    packet.texture = 0x38;
    packet.modes = (arg7 != 0 ? 2 : 1) + 0x440000;
    packet.timer = duration;
    packet.frame = 0;
    packet.frameSpeed = 0x4000;
    packet.red = gLiquidRippleColors[arg0][0];
    packet.green = gLiquidRippleColors[arg0][1];
    packet.blue = gLiquidRippleColors[arg0][2];
    packet.colorAlpha = 0xFF;
    packet.width = 1.0f;
    packet.height = 1.0f;
    packet.position = *(Vec3f *)arg4;
    packet.unk_34.x = magnitude;
    packet.flags = 0x466C0001;
    packet.alpha = arg6;
    packet.intensity = 0xFF;
    packet.callbackSet = 0;
    packet.unk_46 = 0;
    packet.unk_47 = 6;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.unk_50 = 0;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.unk_28.x = 0.0f;
    packet.unk_28.y = 0.0f;
    packet.unk_28.z = 0.0f;
    beam_effect_create_on_ground(&packet, 0, 0xB, 0x11, 0,
                   (random_u32() & 1) + (random_u32() & 1),
                   random_u32() & 0xFF, arg1, arg1, 0, arg5,
                   0, 0, arg8, group);
}

void liquid_hit_sprite_create(Vec3f *arg0, f32 arg1, u8 alpha,
                   s16 timer, u8 arg4, u8 arg5, s32 group) {
    SpriteEffectParams packet;
    s32 random2;
    s32 flags;
    s32 random1;

    packet.texture = gLiquidHitTextures[arg4];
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
    packet.offset = gVectorZero;
    packet.velocity = gVectorZero;
    packet.fadeTime = 4;
    packet.fadeRate = 0x3F;
    packet.unk_22 = 1;
    packet.gravity = 0.0f;
    packet.unk_24 = 1.0f;
    random1 = (random_u32() & 1) ? 0x80 : 0;
    random2 = (random_u32() & 1) ? 0x40 : 0;
    flags = (D_800AB330[arg4] != 0) ? 0x800000 : 0;
    packet.flags = flags | 1 | random2 | random1 | 0x8000 | 0x4000 | 0x200 | 0x10000;
    packet.unk_60 = 6;
    packet.unk_61 = 8;
    packet.updateCallback = -1;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.minSize = 0x3E8;
    packet.maxSize = 1000.0f;
    sprite_effect_create_with_ground(&packet, 1, 0, 0, arg5, group);
}

/* The second descriptor has the same 0x48-byte layout used by
 * GameEF410Spawn; position-relative fields are consumed by liquid_drop_emit. */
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

void liquid_drop_emit(s16 *, f32 *, s32, u8, s32);

void liquid_wound_spray_create(Vec3f *arg0, s32 arg1, u8 arg2, u8 arg3, s32 group) {
    Game153CCCConfig config;
    Game17CAF0AngleRanges angles;

    config.position = *arg0;
    config.countBase = 0xA;
    config.countRange = 0xA;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x40;
    angles.pitchRange = 0x28;
    config.magnitudeBase = 3.0f;
    angles.yawBase = 0;
    config.variantBase = 3;
    config.variantRange = 1;
    config.lifeBase = 0x3C;
    config.lifeRange = 0x28;
    config.modeBase = 0x64;
    config.modeRange = 0x64;
    config.unk_3C = 0x10;
    config.unk_3E = 0xF;
    config.unk_40 = 0;
    config.magnitudeRange = 4.0f;
    config.scaleBase = 0.80700004f;
    config.scaleRange = 0.51000005f;
    config.directionBase = 12.0f;
    config.directionRange = 11.0f;
    config.chance = 1.0f;
    config.kind = arg2;
    liquid_trail_emit(&angles, &config, arg1, arg3, group);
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
        liquid_drop_emit(&secondary.field00, (f32 *)&secondary.vector, arg1, arg3, group);
    }
}

void liquid_wound_spray_create_small(Vec3f *arg0, s32 arg1, u8 arg2, u8 arg3, s32 group) {
    Game153CCCConfig config;
    Game17CAF0AngleRanges angles;

    config.position = *arg0;
    config.countBase = 8;
    config.countRange = 6;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x40;
    config.magnitudeBase = 3.0f;
    angles.yawBase = 0;
    angles.pitchRange = 0x28;
    config.variantBase = 3;
    config.variantRange = 0;
    config.lifeBase = 0x3C;
    config.lifeRange = 0x28;
    config.modeBase = 0x64;
    config.modeRange = 0x64;
    config.unk_3C = 0x10;
    config.unk_3E = 0xF;
    config.unk_40 = 0;
    config.magnitudeRange = 2.0f;
    config.scaleBase = 0.642f;
    config.scaleRange = 0.314f;
    config.directionBase = 8.0f;
    config.directionRange = 5.0f;
    config.chance = 1.0f;
    config.kind = arg2;
    liquid_trail_emit(&angles, &config, arg1, arg3, group);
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
        liquid_drop_emit(&secondary.field00, (f32 *)&secondary.vector, arg1, arg3, group);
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
s32 (*gLiquidDropTextureCallbacks[])(void) = {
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
s32 (*gLiquidSplatTextureCallbacks[])(void) = {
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
void (*gLiquidMistColorCallbacks[])(void *) = {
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
