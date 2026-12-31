#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/liquids/liquid_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/mapping/game_remaining_upstream_c_groups.md
 */

typedef struct {
    u8 values[5];
} LiquidDropTextureQuint;

typedef struct {
    u8 texture0;
    u8 texture1;
    u8 texture2;
} LiquidDropTextureTriple;

typedef struct {
    u32 texture0;
    u32 texture1;
    u32 texture2;
    u32 texture3;
    u32 texture4;
    u32 texture5;
    u32 texture6;
} LiquidSplatTextureSeptuple;

typedef struct {
    u32 texture0;
    u32 texture1;
    u32 texture2;
} LiquidSplatTextureTriple;

typedef struct LiquidSplatTexturePair {
    s32 values[2];
} LiquidSplatTexturePair;

typedef struct LiquidSplatTextureQuint {
    u32 texture0;
    u32 texture1;
    u32 texture2;
    u32 texture3;
    u32 texture4;
} LiquidSplatTextureQuint;

typedef union {
    struct {
        u32 texture0;
        u32 texture1;
        u32 texture2;
        u32 texture3;
    } fields;
    u64 alignment;
} LiquidSplatTextureQuad;

/* The material tables are indexed by liquid kind. Drop lists store bytes.
 * Splat lists store words, even the single texture for kind 10.
 * The splat normal test uses the direction (0, -1, 0).
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const u8 gLiquidHitTextures[13] = { 119, 118, 29, 147, 91, 45, 103, 149, 119, 159, 179, 118, 97 };
const u8 gLiquidModeFlags[13] = { 1, 1, 1, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0 };
const LiquidDropTextureTriple gLiquidDropTexturesKind0 = { 88, 64, 62 };
const LiquidDropTextureQuint gLiquidDropTexturesKind5 = { { 46, 48, 45, 51, 52 } };
const u8 gLiquidDropTexturesKind12[4] = { 96, 97, 98, 99 };
const LiquidSplatTextureSeptuple gLiquidSplatTexturesKind0 = { 0, 1, 2, 58, 59, 60, 61 };
const LiquidSplatTextureTriple gLiquidSplatTexturesKind3 = { 15, 16, 17 };
const LiquidSplatTextureTriple gLiquidSplatTexturesKind1 = { 143, 144, 145 };
const LiquidSplatTexturePair gLiquidSplatTexturesKind2 = { { 29, 30 } };
const LiquidSplatTexturePair gLiquidSplatTexturesKind4 = { { 8, 9 } };
const LiquidSplatTextureQuint gLiquidSplatTexturesKind5 = { 49, 50, 51, 13, 14 };
const LiquidSplatTextureTriple gLiquidSplatTexturesKind6 = { 150, 151, 152 };
const LiquidSplatTexturePair gLiquidSplatTexturesKinds7And8 = { { 27, 28 } };
const LiquidSplatTextureTriple gLiquidSplatTexturesKind9 = { 160, 161, 162 };
const s32 gLiquidSplatTexturesKind10[1] = { 179 };
const LiquidSplatTextureTriple gLiquidSplatTexturesKind11 = { 185, 186, 187 };
const LiquidSplatTextureQuad gLiquidSplatTexturesKind12 = { { 96, 97, 98, 99 } };
const Vec3f gLiquidSplatDownVector = { 0.0f, -1.0f, 0.0f };
const u8 gLiquidTrailTextures[13] = { 13, 0, 9, 6, 4, 5, 11, 12, 12, 14, 15, 8, 10 };
const u8 gLiquidColorFlags[13] = { 0, 0, 0, 0, 0, 0, 1, 1, 1, 0, 0, 0, 0 };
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

u8 liquid_pick_drop_texture_kind_0(void) {
    LiquidDropTextureTriple textures;

    textures = gLiquidDropTexturesKind0;
    return ((u8 *)&textures)[random_u32() % 3U];
}
s32 liquid_pick_drop_texture_kind_1(void) {
    return 0x75;
}
s32 liquid_pick_drop_texture_kind_2(void) {
    return 0x1D;
}

s32 liquid_pick_drop_texture_kind_3(void) {
    s32 texture;

    if (random_u32() & 1) {
        texture = 0x11;
    } else {
        texture = 0x93;
    }
    return texture & 0xFF;
}
s32 liquid_pick_drop_texture_kind_4(void) {
    s32 texture;

    if (random_u32() & 1) {
        texture = 0x5A;
    } else {
        texture = 0x5B;
    }
    return texture & 0xFF;
}
u8 liquid_pick_drop_texture_kind_5(void) {
    LiquidDropTextureQuint textures;
    u32 index;

    textures = gLiquidDropTexturesKind5;
    index = random_u32() % 5U;
    return textures.values[index];
}

s32 liquid_pick_drop_texture_kind_6(void) {
    s32 texture;

    if (random_u32() & 1) {
        texture = 0x66;
    } else {
        texture = 0x67;
    }
    return texture & 0xFF;
}
s32 liquid_pick_drop_texture_kinds_7_8(void) {
    return 0x95;
}
s32 liquid_pick_drop_texture_kind_9(void) {
    return 0x9F;
}
s32 liquid_pick_drop_texture_kind_10(void) {
    return 0xB3;
}
s32 liquid_pick_drop_texture_kind_11(void) {
    return 0x75;
}
s32 liquid_pick_drop_texture_kind_12(void) {
    s32 textures;

    textures = *(s32 *)gLiquidDropTexturesKind12;
    return ((u8 *)&textures)[random_u32() & 3];
}
typedef struct LiquidDropMotion {
    f32 size;
    u8 angleX, angleY;
    s8 stepX, stepY;
    f32 amplitudeX, amplitudeY;
    f32 groundScale, waterScale;
    u8 kind, flags;
    u8 unk_1A[2];
} LiquidDropMotion;

void *memcpy(void *, const void *, u32);
f32 random_fraction(void);

void *liquid_drop_create(f32 *position, f32 *velocity, u8 kind, f32 gravity,
                   s16 life, u8 alpha, f32 halfSize, u8 checkLanding, f32 groundScale,
                   f32 waterScale, u8 lit, void *ground, u8 wobble, u8 bounce,
                   u8 eventKey, s32 group) {
    SpriteEffect *result;
    SpriteEffectParams packet;
    LiquidDropMotion motion;
    // RULE-EXCEPTION: reuse, mode holds the blend, special and motion bits and timed the visible and motion enable bits in turn (as in liquid_mist_create); separate locals grow the frame (addiu sp,sp,-200 at 0x151D9014 becomes -208) and score 699-729, other pairings score 30-155
    s32 timed;
    s32 mode;
    s32 flipX;
    s32 flipY;
    s32 lightingFlag;

    packet.texture = gLiquidDropTextureCallbacks[kind]();
    if (lit != 0) mode = 0x44;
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
    packet.position = *(Vec3f *)position;
    packet.offset = gVectorZero;
    packet.velocity = *(Vec3f *)velocity;
    packet.resizeTime = 1;
    packet.gravity = gravity;
    packet.resizeRate = 1.0f;
    if (lit != 0) lightingFlag = 0x10000;
    else lightingFlag = 0;
    if (random_u32() & 1) flipY = 0x80;
    else flipY = 0;
    if (random_u32() & 1) flipX = 0x40;
    else flipX = 0;
    if (life == -0x63) timed = 0;
    else timed = 1;
    if (gLiquidModeFlags[kind] != 0) mode = 0x800000;
    else mode = 0;
    // RULE-EXCEPTION: split flag bits, the reference ORs each bit as its own constant; 6 | 0xC200 scores 300, 4 | 2 with 0xC200 scores 270
    packet.flags = mode | timed | 4 | 2 | flipX | flipY | 0x8000 | 0x4000 | 0x200 | lightingFlag;
    if (life == -0x63) {
        packet.timer = 0x12C;
        packet.fadeTime = 1;
        packet.fadeRate = 0xFF;
    } else {
        packet.timer = life + 0x12;
        packet.fadeTime = 0x12;
        packet.fadeRate = 0xE;
    }
    packet.primMode = 6;
    packet.envMode = 8;
    packet.drawCallback = -1;
    if (checkLanding != 0) packet.updateCallback = 0x21;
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
        motion.size = packet.halfWidth = packet.halfHeight = halfSize * 0.7f;
    } else {
        motion.size = packet.halfWidth = packet.halfHeight = halfSize;
    }
    motion.stepX = random_u32() % 6U + 5;
    motion.stepY = random_u32() % 6U + 5;
    motion.amplitudeX = (random_fraction() * 0.25f + 0.2f) * motion.size;
    motion.amplitudeY = (random_fraction() * 0.25f + 0.2f) * motion.size;
    motion.groundScale = groundScale;
    motion.kind = kind;
    motion.waterScale = waterScale;
    // RULE-EXCEPTION: layout, both motion bit tests share a line; split over lines, li $v1,1 at 0x151D9354 moves before lbu $t4,0xFF($sp) (scores 60)
    if (wobble != 0) timed = 0; else timed = 1; if (bounce != 0) mode = 2; else mode = 0;
    motion.flags = mode | timed;
    result = sprite_effect_create_with_ground(&packet, 1, ground,
                          0x1C, eventKey, group);
    if (result != NULL) memcpy(result + 1, &motion, 0x1C);
    return result;
}


s32 liquid_drop_land(SpriteEffect *, Vec3f *);

s32 liquid_drop_update(s32 sprite, s32 previousPosition) {
    s32 active;

    if (liquid_drop_update_wobble((void *)sprite, (void *)previousPosition) != 0) {
        if (liquid_drop_land((SpriteEffect *)sprite, (Vec3f *)previousPosition) != 0) {
            active = 1;
        } else {
            active = 0;
        }
    } else {
        active = 0;
    }
    return active;
}
s32 liquid_drop_update_wobble(void *effect, void *sprite) {
    LiquidDropMotion *motion;

    sprite = effect;
    motion = (LiquidDropMotion *)((SpriteEffect *)sprite + 1);
    if (motion->flags & 1) {
        return 1;
    }
    motion->angleX += motion->stepX * gFrameTicks;
    motion->angleY += motion->stepY * gFrameTicks;
    ((SpriteEffect *)sprite)->halfWidth = effect_cos_byte((u8)(motion->angleX - 0x40)) * motion->amplitudeX + motion->size;
    ((SpriteEffect *)sprite)->halfHeight = effect_cos_byte((u8)(motion->angleY - 0x40)) * motion->amplitudeY + motion->size;
    return 1;
}
s32 vector_is_in_world(f32 *);
s32 collision_find_ground(f32 *, u16, f32, void *);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
void liquid_splash_create(u8, f32, u8, s32, f32 *, u8, s32);
f32 fabsf(f32);
#pragma intrinsic(fabsf)

s32 liquid_drop_land(SpriteEffect *sprite, Vec3f *previousPosition) {
    u8 active;
    Vec3f point;
    f32 damping;
    f32 average;
    LiquidDropMotion *motion;

    active = 1;
    if (sprite->position.y < previousPosition->y) {
        point.x = sprite->position.x;
        point.y = previousPosition->y;
        point.z = sprite->position.z;
        if (vector_is_in_world(&point.x) == 0) return 0;
        if (collision_find_ground(&point.x, 0, sprite->position.y, &sprite->ground) != 0) {
            point.y = sprite->ground.height + 2.0f;
            if (((LiquidDropMotion *)(sprite + 1))->flags & 2) {
                damping = 0.39900002f;
                sprite->position.y = sprite->halfHeight * 0.060000002f + point.y;
                sprite->velocity.x *= damping;
                sprite->velocity.y *= -0.39900002f;
                sprite->velocity.z *= damping;
                if (fabsf(sprite->velocity.y) < 0.326f) {
                    sprite->velocity.x = 0.0f;
                    sprite->flags &= ~6;
                    sprite->velocity.y = 0.0f;
                    sprite->velocity.z = 0.0f;
                    sprite->gravity = 0.0f;
                }
            } else {
                active = 0;
                average = (sprite->halfWidth + sprite->halfHeight) * 0.5f;
                motion = (LiquidDropMotion *)(sprite + 1);
                if (sprite->ground.active == 3) {
                    liquid_splash_create(motion->kind, motion->waterScale * average,
                        sprite->alpha, (s32)sprite->ground.points, &point.x, sprite->eventKey, sprite->link.group);
                } else if (random_u32() & 1) {
                    liquid_splat_create(motion->kind, average * 0.09f * motion->groundScale,
                        sprite->alpha, (s32)sprite->ground.points, &point.x, 0x64, 0, 1, 0, sprite->eventKey,
                                        sprite->link.group);
                } else {
                    liquid_splash_sprite_create(motion->kind, average * 0.025f * motion->groundScale,
                        sprite->alpha, &point.x, 1, sprite->eventKey, sprite->link.group);
                }
            }
        }
    }
    return active;
}

u8 liquid_pick_splat_texture_kind_0(void) {
    LiquidSplatTextureSeptuple textures;

    textures = gLiquidSplatTexturesKind0;
    return *((u8 *)&textures + ((random_u32() % 7U) * 4) + 3);
}

u8 liquid_pick_splat_texture_kind_3(void) {
    LiquidSplatTextureTriple textures;

    textures = gLiquidSplatTexturesKind3;
    return *((u8 *)&textures + ((random_u32() % 3U) * 4) + 3);
}
u8 liquid_pick_splat_texture_kind_1(void) {
    LiquidSplatTextureTriple textures;

    textures = gLiquidSplatTexturesKind1;
    return *((u8 *)&textures + ((random_u32() % 3U) * 4) + 3);
}

u8 liquid_pick_splat_texture_kind_2(void) {
    LiquidSplatTexturePair textures;
    u32 index;

    textures = gLiquidSplatTexturesKind2;
    index = random_u32() % 2U;
    return *((u8 *)&textures + (index * 4) + 3);
}

u8 liquid_pick_splat_texture_kind_4(void) {
    LiquidSplatTexturePair textures;
    u32 index;

    textures = gLiquidSplatTexturesKind4;
    index = random_u32() % 2U;
    return *((u8 *)&textures + (index * 4) + 3);
}

u8 liquid_pick_splat_texture_kind_5(void) {
    LiquidSplatTextureQuint textures;

    textures = gLiquidSplatTexturesKind5;
    return *((u8 *)&textures + ((random_u32() % 5U) * 4) + 3);
}
u8 liquid_pick_splat_texture_kind_6(void) {
    LiquidSplatTextureTriple textures;

    textures = gLiquidSplatTexturesKind6;
    return *((u8 *)&textures + ((random_u32() % 3U) * 4) + 3);
}

u8 liquid_pick_splat_texture_kinds_7_8(void) {
    LiquidSplatTexturePair textures;
    u32 index;

    textures = gLiquidSplatTexturesKinds7And8;
    index = random_u32() % 2U;
    return *((u8 *)&textures + (index * 4) + 3);
}
u8 liquid_pick_splat_texture_kind_9(void) {
    LiquidSplatTextureTriple textures;

    textures = gLiquidSplatTexturesKind9;
    return *((u8 *)&textures + ((random_u32() % 3U) * 4) + 3);
}
typedef union LiquidSplatTextureWord {
    s32 value;
    u8 bytes[4];
} LiquidSplatTextureWord;

u8 liquid_pick_splat_texture_kind_10(void) {
    LiquidSplatTextureWord word;

    word.value = gLiquidSplatTexturesKind10[0];
    return word.bytes[3];
}
u8 liquid_pick_splat_texture_kind_11(void) {
    LiquidSplatTextureTriple textures;

    textures = gLiquidSplatTexturesKind11;
    return *((u8 *)&textures + ((random_u32() % 3U) * 4) + 3);
}
u8 liquid_pick_splat_texture_kind_12(void) {
    LiquidSplatTextureQuad textures;
    s32 pad;

    textures = gLiquidSplatTexturesKind12;
    return *((u8 *)&textures + ((random_u32() & 3) * 4) + 3);
}
typedef struct {
    s16 timer;
    u8 unk_2[2];
    f32 size;
    Vec3f position;
    u8 alpha, lit, kind, unk_17;
} LiquidSplatDrip;
void *memcpy(void *, const void *, u32);
void *quad_effect_create_on_triangle_with_lights(QuadEffectParams *, u8, u8, s32, f32, f32, f32, f32, f32, u8, u8, s32, s32, s32, u8, s32);
f32 vec3f_dot(Vec3f *, Vec3f *);
s32 triangle_get_normal(void *, void *, void *, void *);
s32 vector_normalize(Vec3f *, Vec3f *, f32 *, f32 *);

void liquid_splat_create(u8 kind, f32 size, u8 alpha, s32 triangle, f32 *position,
                   s16 duration, u8 useMode2, u8 lit, u8 allowDrip, u8 eventKey, s32 group) {
    QuadEffectParams particle;
    s32 timed;
    Vec3f first, second, normal, down;
    s32 mode;
    LiquidSplatDrip drip;
    s32 lifetime;
    s32 enabled;
    s32 randomFlip1;
    s32 randomFlip0;
    s32 randomAngle;

    particle.fadeTime = 32;
    particle.fadeRate = 7;
    particle.texture = gLiquidSplatTextureCallbacks[kind]();
    timed = duration == -1 ? 0 : 1;
    mode = gLiquidModeFlags[kind] != 0 ? 0x20000 : 0;
    particle.flags = mode | timed | 0x8000 | 0x4000 | 0x2000 | 0x1000 | 0x400 | 0x200 | 0x100;
    if (duration == -1) particle.timer = 300;
    else particle.timer = duration;
    particle.alpha = alpha;
    particle.frame = 0;
    particle.frameSpeed = 0;
    particle.intensity = 255;
    particle.blue = 0;
    particle.green = 0;
    particle.red = 0;
    particle.colorAlpha = 255;
    // RULE-EXCEPTION: reuse, timed and mode take the particle mode halves after the flag bits (as in liquid_mist_create); separate step/shape locals make the frame 0xe0 not 0xd8 (score 468; neither reuse 0xe8, 876); reusing lifetime/enabled here and below also scores 0
    timed = useMode2 ? 2 : 3;
    mode = lit ? 0x3B : 0x22;
    particle.unk_18 = (mode << 16) + timed;
    particle.callbackSet = 0;
    particle.unk_16 = 0;
    particle.unk_17 = 7;
    particle.viewMask = 255;
    particle.unk_1C = 0;
    randomAngle = random_u32();
    randomFlip0 = random_u32();
    randomFlip1 = random_u32();
    // RULE-EXCEPTION: reuse, timed and mode then hold the fade and alpha arguments; separate fade/alpha locals keep the frame at 0xe0 not 0xd8 (score 468); reusing lifetime/enabled also scores 0
    timed = lit ? 3 : 0;
    mode = lit ? 255 : 0;
    if (quad_effect_create_on_triangle_with_lights(&particle, 0, 0, triangle, position[0], position[1], position[2],
                      size, size, randomAngle & 255, ((randomFlip1 & 1) * 2) + (randomFlip0 & 1),
                      timed, mode, 0, eventKey, group) != NULL && allowDrip &&
        triangle_get_normal((void *)triangle, &first, &second, &normal) != 0) {
        down = gLiquidSplatDownVector;
        vector_normalize(&normal, &normal, NULL, NULL);
        if (vec3f_dot(&normal, &down) < -0.5f) {
            u8 *object;

            drip.timer = 0;
            drip.size = size * 4.5f;
            drip.position = *(Vec3f *)position;
            drip.alpha = alpha;
            drip.lit = lit;
            drip.kind = kind;
            lifetime = duration == -1 ? 300 : duration;
            enabled = duration == -1 ? 0 : 1;
            object = timer_callback_object_create(lifetime, -1, 0x4A, -1, enabled, 0, 0x18, eventKey, group);
            if (object != NULL) memcpy(object + 0x28, &drip, 0x18);
        }
    }
}
f32 random_fraction(void);
void *liquid_drop_create(f32 *, f32 *, u8, f32, s16, u8, f32, u8, f32,
                   f32, u8, void *, u8, u8, u8, s32);

void liquid_splat_update_drip(TimedEffect *effect) {
    LiquidSplatDrip *drip;

    ((LiquidSplatDrip *)(effect + 1))->timer =
        (s16)(((LiquidSplatDrip *)(effect + 1))->timer - gFrameTicks);
    if (((LiquidSplatDrip *)(effect + 1))->timer < 0) {
        drip = (LiquidSplatDrip *)(effect + 1);
        liquid_drop_create(&drip->position.x, &gVectorZero.x,
                       (s32)drip->kind,
                       (random_fraction() * 0.157f) + -0.657f,
                       (random_u32() % 41U) + 0x23,
                       (s32)drip->alpha, drip->size, 0,
                       1.0f, 1.0f, (s32)drip->lit, 0, 1, 0,
                       (s32)effect->eventKey, (s32)effect->link.group);
        drip->timer =
            (s16)((random_u32() % 111U) + 0x1E);
    }
}
void liquid_ripple_create(u8, f32, s16, s32, f32 *, u8, s32);
void *liquid_splash_create_flat(u8, f32, f32, u8, s16, s32, f32 *, s32, s32);

void liquid_splash_create(u8 kind, f32 size, u8 alpha, s32 triangle, f32 *position,
                   u8 eventKey, s32 group) {
    liquid_ripple_create(kind, size * 0.5f, alpha, triangle, position, eventKey, group);
    if ((kind != 5) && (kind != 2)) {
        liquid_splash_create_flat(kind, size * 0.0003f, 1.01f, alpha, 0x64,
                      triangle, position, eventKey, group);
    }
}
typedef struct LiquidFlatSplashMotion {
    u8 widthAngle, heightAngle;
    s8 widthSpeed, heightSpeed;
    f32 widthAmplitude, heightAmplitude;
    f32 mistPhase, baseSize, decay;
    u8 kind;
} LiquidFlatSplashMotion;

/* What follows a BeamEffect made by beam_effect_create_on_ground: the 0x18 bytes that function fills, then the caller's own data. */
typedef struct LiquidFlatSplashPayload {
    u8 unk_0[0x18];
    LiquidFlatSplashMotion motion;
} LiquidFlatSplashPayload;

void *liquid_splash_create_flat(u8 kind, f32 size, f32 decay, u8 alpha, s16 duration, s32 triangle, f32 *position,
                                s32 eventKey, s32 group) {
    BeamEffect *result;
    BeamEffectParams packet;
    LiquidFlatSplashMotion motion;

    motion.widthAngle = 0;
    motion.heightAngle = 0;
    motion.baseSize = size;
    motion.widthSpeed = random_u32() % 5U + 2;
    motion.heightSpeed = random_u32() % 5U + 2;
    motion.widthAmplitude = (random_fraction() * 0.2f + 0.1f) * motion.baseSize;
    motion.heightAmplitude = (random_fraction() * 0.2f + 0.1f) * motion.baseSize;
    motion.kind = kind;
    motion.mistPhase = 0.0f;
    packet.texture = gLiquidSplatTextureCallbacks[kind]();
    packet.modes = 3;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0;
    packet.green = 0;
    packet.blue = 0;
    packet.colorAlpha = 0xFF;
    packet.width = packet.height = size;
    packet.position = *(Vec3f *)position;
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
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.callbackSet = 0;
    packet.unk_46 = 4;
    packet.unk_47 = 5;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.groundMaterial = 0;
    result = beam_effect_create_on_ground(&packet, 0, 0xE, 0x13, 0, (random_u32() & 1) + (random_u32() & 1),
                           random_u32() & 0xFF, 500.0f, 500.0f, 0, triangle, 0, 0x1C, 0xFF, 0);
    if (result != NULL) {
        memcpy(&((LiquidFlatSplashPayload *)(result + 1))->motion, &motion, 0x1C);
    }
    return result;
}
void *liquid_mist_create(u8, f32 *, f32 *, f32, f32, f32, f32,
                    s16, u8, s16, s16, u8, u8, s32);


s32 liquid_splash_flat_update(BeamEffect *beam) {
    LiquidFlatSplashMotion *motion;

    motion = &((LiquidFlatSplashPayload *)(beam + 1))->motion;
    motion->widthAngle += motion->widthSpeed * gFrameTicks;
    motion->heightAngle += motion->heightSpeed * gFrameTicks;
    beam->width = effect_cos_byte(motion->widthAngle - 0x40) * motion->widthAmplitude + motion->baseSize;
    beam->height = effect_cos_byte(motion->heightAngle - 0x40) * motion->heightAmplitude + motion->baseSize;
    {
        f32 average;
        Vec3f position;
        Vec3f velocity;
        s16 angle;
        s16 lifetime;
        f32 radius;
        f32 speed;

        motion->mistPhase += (0.15f + random_fraction() * 0.1f) * gFrameTimeStep;
        average = (beam->width + beam->height) * 0.5f;
        if (motion->mistPhase > 1.0f) {
            do {
                {
                    f32 cosine;
                    f32 sine;

                    angle = random_u32() & 0xFF;
                    radius = random_fraction() * (average * 500.0f);
                    cosine = effect_cos_byte(angle - 0x40);
                    sine = effect_cos_byte(angle);
                    position.x = beam->position.x + sine * radius;
                    position.y = beam->position.y + -3.5f;
                    position.z = beam->position.z + cosine * radius;
                }
                velocity.x = 0.0f;
                velocity.y = 0.0f;
                velocity.z = 0.0f;
                lifetime = (random_u32() % 51U) + 0x96;
                speed = random_fraction();
                liquid_mist_create(motion->kind, &position.x, &velocity.x, average * 471.0f,
                              ((speed * 154.0f) + 10106.0f) * 0.0001f,
                              1.0f, ((random_fraction() * 25.0f) + -50.0f) * 0.001f,
                              lifetime, 0x9B, lifetime, 0xFF / lifetime, 1, beam->eventKey, beam->link.group);
                motion->mistPhase -= 1.0f;
            } while (motion->mistPhase > 1.0f);
        }
    }
    return 1;
}

s32 liquid_splash_flat_update_2(BeamEffect *beam) {
    s32 ticks;
    LiquidFlatSplashMotion *motion;

    if (beam->flags & 1) {
        motion = &((LiquidFlatSplashPayload *)(beam + 1))->motion;
        ticks = gFrameTicks;
        while (ticks--) {
            motion->baseSize *= motion->decay;
        }
    }
    return 1;
}


typedef struct {
    f32 groundScale, waterScale;
    u8 kind;
    u8 unk_9[3];
} LiquidTrailImpact;

void *memcpy(void *, const void *, u32);

void *liquid_trail_create(Vec3f *position, Vec3f *velocity,
                    f32 gravity, s16 life, u8 alpha, f32 width, s32 capacity,
                    u8 checkHits, f32 groundScale, f32 waterScale, u8 lit, u8 kind,
                    s32 ground, s16 fadeOutStart, s16 fadeOutRate, s32 groundMaterial,
                    u8 eventKey, s32 group) {
    TrailEffect *result;
    TrailEffectParams descriptor;
    TrailMotionParams config;
    LiquidTrailImpact extension;
    s32 groundCallback;
    s32 waterCallback;
    s32 colorFlag;
    s32 modeFlag;
    TrailRenderParams preset;

    descriptor.capacity = capacity;
    descriptor.position = *position;
    descriptor.timer = life + 0x10;
    descriptor.flags = 0x35;
    descriptor.callbackSet = 1;
    descriptor.updateCallback3 = -1;
    descriptor.groundMaterial = groundMaterial;
    config.width = width;
    config.velocity = *velocity;
    config.gravity = gravity;
    config.unk_14 = -10000.0f;
    colorFlag = gLiquidColorFlags[kind] != 0 ? 0x20 : 0;
    modeFlag = gLiquidModeFlags[kind] != 0 ? 0x80 : 0;
    config.flags = modeFlag | 8 | colorFlag | 0x40;
    config.texture = gLiquidTrailTextures[kind];
    config.intensity = 0xFF;
    config.alpha = alpha;
    config.fadeOutStart = fadeOutStart;
    config.fadeOutRate = fadeOutRate;
    if (checkHits != 0) {
        groundCallback = 7;
        config.flags |= 3;
        waterCallback = 4;
    } else {
        groundCallback = 0;
        waterCallback = 0;
    }
    extension.kind = kind;
    extension.groundScale = groundScale;
    extension.waterScale = waterScale;
    {
        s32 lightMask;
        s32 maxLights;

        preset.renderFlags = 0;
        preset.geometrySet = 0x220005;
        preset.geometryClear = 0x50600;
        preset.renderMode = 3;
        preset.combineMode = 0x46;
        preset.renderFlags2 = 0x80;
        preset.renderFlags3 = 0x20;
        preset.primMode = 0;
        preset.envMode = 0xC;
        if (lit != 0) {
            maxLights = 2;
            lightMask = 0xFF;
        } else {
            maxLights = 0;
            lightMask = 0;
    }
    result = trail_effect_create_with_motion(&descriptor, &config, 0x10, 1, 0, 0,
                           groundCallback, waterCallback, 0, maxLights, lightMask, &preset,
                           ground, eventKey, group);
    }
    if (result != NULL) {
        memcpy((TrailMotion *)result->data + 1, &extension, 0xC);
    }
    return result;
}

void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);
typedef struct LiquidTrailPayload {
    TrailMotion motion;
    LiquidTrailImpact extension;
} LiquidTrailPayload;
s32 liquid_trail_hit_ground(TrailEffect *trail, s32 oldX, s32 oldY, s32 oldZ, f32 height,
                   s32 triangle) {
    LiquidTrailImpact *extension;
    s32 random;
    f32 position[3];
    TrailMotionPoint *points;
    LiquidTrailPayload *payload;

    points = trail->points;
    payload = trail->data;
    position[0] = points[trail->tail].position.x;
    position[1] = height + 2.0f;
    position[2] = points[trail->tail].position.z;
    extension = &payload->extension;
    random = random_u32();
    if (random & 1) {
        liquid_splat_create(extension->kind, payload->motion.width * 3.0f * extension->groundScale,
                       payload->motion.alpha, triangle, position, 0x64, 0, 1, 0,
                       trail->eventKey, trail->link.group);
    } else {
        liquid_splash_sprite_create(extension->kind, payload->motion.width * 1.1f * extension->groundScale,
                       payload->motion.alpha, position, 1, trail->eventKey, trail->link.group);
    }
    payload->motion.update = 4;
    return 1;
}
void liquid_splash_create(u8, f32, u8, s32, f32 *, u8, s32);

s32 liquid_trail_hit_water(TrailEffect *trail, s32 oldX, s32 oldY, s32 oldZ, f32 height,
                  s32 triangle) {
    LiquidTrailPayload *payload;
    TrailMotionPoint *points;
    f32 position[3];

    points = trail->points;
    payload = trail->data;
    position[0] = points[trail->tail].position.x;
    position[1] = height;
    position[2] = points[trail->tail].position.z;
    liquid_splash_create(payload->extension.kind, payload->motion.width * 11.0f * payload->extension.waterScale,
                         payload->motion.alpha, triangle, position,
                    trail->eventKey, trail->link.group);
    payload->motion.update = 4;
    return 1;
}
typedef struct LiquidSplashPulse {
    u8 phase;
    s8 step;
    u8 unk_2[2];
    f32 widthAmplitude, heightAmplitude;
} LiquidSplashPulse;

void *beam_effect_create_with_colors(BeamEffectParams *, void *, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);

void liquid_splash_sprite_create(u8 kind, f32 size, u8 alpha, f32 *position, s32 lit, u8 eventKey, s32 group) {
    s32 maxLights;
    BeamEffectParams packet;
    LiquidSplashPulse extension;
    s32 mode;
    s32 flip;
    register BeamEffect *effect;

    packet.texture = gLiquidDropTextureCallbacks[kind]();
    if (((u8 *)&lit)[3] != 0) {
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
    packet.position = *(Vec3f *)position;
    if (gLiquidModeFlags[kind] != 0) {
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
    packet.height = size;
    packet.width = size;
    packet.unk_46 = 0;
    packet.unk_47 = 7;
    extension.phase = 0;
    extension.step = (random_u32() % 3U) + 6;
    extension.widthAmplitude = random_fraction() * 0.2f + 0.1f;
    extension.heightAmplitude = random_fraction() * 0.2f + 0.1f;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.groundMaterial = 0;
    packet.fadeTime = 0x20;
    packet.fadeRate = 7;
    if (random_u32() & 1) {
        flip = 1;
    } else {
        flip = 0;
    }
    mode = (u8)lit;
    if (mode != 0) {
        maxLights = 3;
    } else {
        maxLights = 0;
    }
    if (mode != 0) {
        mode = 0xFF;
    } else {
        mode = 0;
    }
    effect = beam_effect_create_with_colors(&packet, gBeamDefaultColors, 0, 0x14, 0, 0xE,
                           flip | 2, maxLights, mode, 0xC, (u8)eventKey, group);
    if (effect != 0) {
        memcpy(effect + 1, &extension, 0xC);
    }
}
/* Call context: effect_cos_byte: unique active project prototype */

s32 liquid_splash_sprite_update_2(BeamEffect *beam) {
    LiquidSplashPulse *extension = (LiquidSplashPulse *)(beam + 1);
    f32 pulse;

    pulse = effect_cos_byte((u8)((extension->phase += extension->step * gFrameTicks) - 0x40));
    beam->unk_4C.x = extension->widthAmplitude * pulse + 1.0f;
    beam->unk_4C.y = 1.3f - extension->heightAmplitude * pulse;
    return 1;
}
typedef struct LiquidSplashVertex {
    s16 x, y, z, flag;
    u8 other[8];
} LiquidSplashVertex;

typedef struct LiquidSplashMesh {
    u8 unk_0[0x2C];
    f32 halfWidth;
    f32 height;
    f32 x, y, z;
    u8 unk_40[0xC];
    f32 widthMultiplier;
    f32 heightMultiplier;
    u8 unk_54[0x6C];
    u8 templateVertices[0x40];
    u8 *buffers[1];
} LiquidSplashMesh;

void double_buffer_get(void *, s16, s32, void **, u8 *);
void *liquid_splash_sprite_build_vertices(LiquidSplashMesh *mesh, s16 view) {
    LiquidSplashVertex *vertices;
    void *result;
    f32 halfWidth;
    f32 height;
    f32 offsetZ;
    f32 offsetX;
    u8 fresh;

    double_buffer_get(mesh->buffers, view, 0x40, (void **)&vertices, &fresh);
    result = vertices;
    if (vertices != 0) {
        if (fresh != 0) {
            memcpy(mesh->buffers[view], mesh->templateVertices, 0x40);
            memcpy(mesh->buffers[view] + 0x40, mesh->templateVertices, 0x40);
        }
    } else {
        return 0;
    }
    halfWidth = mesh->halfWidth * mesh->widthMultiplier;
    height = mesh->height * mesh->heightMultiplier;
    offsetZ = gViewYawSin[view] * halfWidth;
    offsetX = gViewYawCos[view] * halfWidth;
    vertices[0].flag = 0;
    vertices[1].flag = 0;
    vertices[2].flag = 0;
    vertices[3].flag = 0;
    vertices[0].x = vertices[3].x = (s32)(mesh->x + offsetX);
    vertices[0].y = vertices[1].y = (s32)mesh->y;
    vertices[0].z = vertices[3].z = (s32)(mesh->z - offsetZ);
    vertices[1].x = vertices[2].x = (s32)(mesh->x - offsetX);
    vertices[2].y = vertices[3].y = (s32)(mesh->y + height);
    vertices[1].z = vertices[2].z = (s32)(mesh->z + offsetZ);
    return result;
}
void liquid_set_mist_color_kind_0(void *packet) {
    ((SpriteEffectParams *)packet)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->green = 0;
    ((SpriteEffectParams *)packet)->blue = 0;
    ((SpriteEffectParams *)packet)->red2 = (s8) ((random_u32(packet) % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->green2 = 0;
    ((SpriteEffectParams *)packet)->blue2 = 0;
}
void liquid_set_mist_color_kinds_1_11(SpriteEffectParams *packet) {
    u8 yellow;
    u8 yellow2;

    yellow = (random_u32() % 56U) + 0x64;
    packet->green = yellow;
    packet->red = yellow;
    packet->blue = 0;
    yellow2 = (random_u32(packet) % 46U) + 0xB4;
    packet->green2 = yellow2;
    packet->red2 = yellow2;
    packet->blue2 = 0;
}
void liquid_set_mist_color_kind_2(void *packet) {
    ((SpriteEffectParams *)packet)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->green = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->blue = 0;
    ((SpriteEffectParams *)packet)->red2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->green2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->blue2 = 0;
}
void liquid_set_mist_color_kind_3(void *packet) {
    ((SpriteEffectParams *)packet)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->green = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->blue = 0;
    ((SpriteEffectParams *)packet)->red2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->green2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->blue2 = 0;
}
void liquid_set_mist_color_kind_4(void *packet) {
    ((SpriteEffectParams *)packet)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->green = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->blue = 0;
    ((SpriteEffectParams *)packet)->red2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->green2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->blue2 = 0;
}
void liquid_set_mist_color_kind_5(void *packet) {
    ((SpriteEffectParams *)packet)->red = 0xFF;
    ((SpriteEffectParams *)packet)->green = 0xFF;
    ((SpriteEffectParams *)packet)->blue = 0xFF;
    ((SpriteEffectParams *)packet)->red2 = 0xB4;
    ((SpriteEffectParams *)packet)->green2 = 0xC8;
    ((SpriteEffectParams *)packet)->blue2 = 0xC8;
}
void liquid_set_mist_color_kind_6(void *packet) {
    ((SpriteEffectParams *)packet)->red = 0;
    ((SpriteEffectParams *)packet)->green = 0xC8;
    ((SpriteEffectParams *)packet)->blue = 0;
    ((SpriteEffectParams *)packet)->red2 = 0;
    ((SpriteEffectParams *)packet)->green2 = 0xC8;
    ((SpriteEffectParams *)packet)->blue2 = 0;
}
void liquid_set_mist_color_kind_7(void *packet) {
    ((SpriteEffectParams *)packet)->red = 0;
    ((SpriteEffectParams *)packet)->green = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->blue = 0;
    ((SpriteEffectParams *)packet)->red2 = 0;
    ((SpriteEffectParams *)packet)->green2 = (s8) ((random_u32(packet) % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->blue2 = 0;
}
void liquid_set_mist_color_kind_8(void *packet) {
    ((SpriteEffectParams *)packet)->red = (s8) ((random_u32() % 21U) + 0x5F);
    ((SpriteEffectParams *)packet)->green = (s8) ((random_u32() % 21U) + 0x5F);
    ((SpriteEffectParams *)packet)->blue = (s8) ((random_u32() % 11U) + 0x2D);
    ((SpriteEffectParams *)packet)->red2 = (s8) ((random_u32() & 0xF) + 0x3A);
    ((SpriteEffectParams *)packet)->green2 = (s8) ((random_u32() & 0xF) + 0x3C);
    ((SpriteEffectParams *)packet)->blue2 = (s8) ((random_u32() % 11U) + 0x19);
}
void liquid_set_mist_color_kind_9(SpriteEffectParams *packet) {
    u8 cyan;
    u8 cyan2;

    packet->red = 0;
    cyan = (random_u32() % 56U) + 0x50;
    packet->blue = cyan;
    packet->green = cyan;
    packet->red2 = 0;
    cyan2 = (random_u32(packet) % 46U) + 0xB4;
    packet->blue2 = cyan2;
    packet->green2 = cyan2;
}
void liquid_set_mist_color_kind_10(void *packet) {
    ((SpriteEffectParams *)packet)->red = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->green = 0;
    ((SpriteEffectParams *)packet)->blue = (s8) ((random_u32() % 56U) + 0x50);
    ((SpriteEffectParams *)packet)->red2 = (s8) ((random_u32() % 46U) + 0xB4);
    ((SpriteEffectParams *)packet)->green2 = 0;
    ((SpriteEffectParams *)packet)->blue2 = (s8) ((random_u32() % 46U) + 0xB4);
}
void liquid_set_mist_color_kind_12(void *packet) {
    ((SpriteEffectParams *)packet)->red = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)packet)->green = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)packet)->blue = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)packet)->red2 = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)packet)->green2 = (s8) ((random_u32() % 56U) + 0xC8);
    ((SpriteEffectParams *)packet)->blue2 = (s8) ((random_u32() % 56U) + 0xC8);
}


typedef struct LiquidMistParams {
    u8 flags;
    u8 unk_1[3];
    f32 damping;
    s8 angleX, angleY, angleZ;
    s8 stepX, stepY, stepZ;
    u8 unk_E[2];
    Vec3f amplitude;
} LiquidMistParams;

typedef struct LiquidMistSprite {
    u8 unk_0[0xA8];
    LiquidMistParams extension;
} LiquidMistSprite;

void *liquid_mist_create(u8 kind, f32 *position, f32 *velocity, f32 halfSize, f32 resizeRate,
                    f32 damping, f32 gravity, s16 timer, u8 alpha, s16 fadeTime,
                    s16 fadeRate, u8 wobble, u8 eventKey, s32 group) {
    SpriteEffectParams packet;
    LiquidMistSprite *result;
    LiquidMistParams extension;
    s32 flipX;
    s32 timed;
    s32 mode;
    s32 flipY;

    timed = wobble ? 1 : 0;
    mode = damping == 1.0f ? 0 : 2;
    extension.flags = mode | timed;
    extension.damping = damping;
    extension.angleX = 0;
    extension.angleY = 0;
    extension.angleZ = 0;
    if (wobble != 0) {
        extension.stepX = random_u32() % 7U - 3;
        extension.stepY = random_u32() % 7U - 3;
        extension.stepZ = random_u32() % 7U - 3;
        extension.amplitude.x = (random_fraction() * 0.05f + 0.05f) * halfSize;
        extension.amplitude.y = (random_fraction() * 0.03f + 0.03f) * halfSize;
        extension.amplitude.z = (random_fraction() * 0.05f + 0.05f) * halfSize;
    } else {
        extension.stepX = 0;
        extension.stepY = 0;
        extension.stepZ = 0;
        extension.amplitude = gVectorZero;
    }
    gLiquidMistColorCallbacks[kind](&packet);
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
    packet.halfHeight = halfSize;
    packet.halfWidth = halfSize;
    packet.position = *(Vec3f *)position;
    packet.offset = gVectorZero;
    packet.velocity = *(Vec3f *)velocity;
    packet.gravity = gravity;
    packet.fadeTime = fadeTime;
    packet.fadeRate = fadeRate;
    if (timer == -1) {
        packet.resizeTime = 1;
    } else {
        packet.resizeTime = timer;
    }
    packet.resizeRate = resizeRate;
    flipY = (random_u32() & 1) ? 0x80 : 0;
    flipX = (random_u32() & 1) ? 0x40 : 0;
    // RULE-EXCEPTION: reuse, timed and mode take the packet's timed and mode bits after the extension's; separate locals grow the frame (addiu sp,sp,-192 at 0x151DB5D0 becomes -200) and score 686, swapped names score 45
    timed = timer == -1 ? 0 : 1;
    mode = wobble ? 0x1000 : 0;
    // RULE-EXCEPTION: split flag bits, the reference ORs 0x6 and 0xCE00 with the temps of the split form (0x151DB8B4 or $t9,$v0,$v1; 0x151DB8B8 ori $t4,$t9,0x6); 6 | 0xCE00 renumbers them and scores 160, the folded 0x84CE06 scores 655
    packet.flags = mode | timed | 2 | 4 | flipX | flipY | 0x8000 | 0x4000 | 0x800 | 0x400 | 0x200 | 0x40000 | 0x800000;
    packet.primMode = 8;
    packet.envMode = 6;
    packet.updateCallback = 5;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 255;
    packet.minSize = 1000;
    packet.maxSize = 1000.0f;
    result = sprite_effect_create_with_ground(&packet, 1, NULL, 0x1C, eventKey, group);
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
    u8 unk_1[3];
    f32 damping;
    u8 angle[3];
    u8 step[3];
    u8 unk_E[2];
    f32 amplitude[3];
} LiquidMistMotion;

typedef struct LiquidMistOwner {
    u8 unk_0[0x4C];
    f32 offset[3];
    u8 velocityAndRest[0x50];
    LiquidMistMotion motion;
} LiquidMistOwner;

s32 liquid_mist_update(LiquidMistOwner *sprite, s32 oldPosition) {
    LiquidMistMotion *motion = &sprite->motion;
    f32 waveZ;
    f32 waveY;
    f32 waveX;

    if (motion->flags & 2) {
        vector_damp_horizontal(sprite->velocityAndRest, motion->damping);
    }
    if (motion->flags & 1) {
        motion->angle[0] += motion->step[0] * gFrameTicks;
        motion->angle[1] += motion->step[1] * gFrameTicks;
        motion->angle[2] += motion->step[2] * gFrameTicks;
        waveX = effect_cos_byte(motion->angle[0] - 0x40);
        waveY = effect_cos_byte(motion->angle[1] - 0x40);
        waveZ = effect_cos_byte(motion->angle[2] - 0x40);
        sprite->offset[0] = motion->amplitude[0] * waveX;
        sprite->offset[1] = motion->amplitude[1] * waveY;
        sprite->offset[2] = motion->amplitude[2] * waveZ;
    }
    return 1;
}

void liquid_trail_emit(LiquidTrailAngles *, LiquidTrailEmission *, s32, u8, s32);

void liquid_trail_emit_upward(Vec3f *position, s32 count, u8 kind, u8 eventKey, s32 group) {
    LiquidTrailEmission config;
    LiquidTrailAngles angles;

    config.position = *position;
    config.countBase = (s16) count;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x40;
    angles.pitchRange = 0x2E;
    config.widthBase = 5.5f;
    config.countRange = 0;
    angles.yawBase = 0;
    config.capacityBase = 3;
    config.capacityRange = 2;
    config.lifeBase = 0x1E;
    config.lifeRange = 0x1E;
    config.alphaBase = 0x9B;
    config.alphaRange = 0x64;
    config.fadeOutStart = 0x10;
    config.fadeOutRate = 0xF;
    config.groundMaterial = 0;
    config.widthRange = 2.9399998f;
    config.gravityBase = 0.61300004f;
    config.gravityRange = 0.60300004f;
    config.speedBase = 10.0f;
    config.speedRange = 10.2f;
    config.chance = 0.5f;
    config.kind = kind;
    liquid_trail_emit(&angles, &config, 0, eventKey, group);
}
f32 random_fraction(void);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16, u8, u8, u8, u8, s32);

typedef struct {
    f32 sizeFraction;
    s32 alphaRandom;
    u8 unk_8[7];
    u8 kind;
    f32 position[3];
} GroundPointSplat;

void ground_point_create_splat(f32 *position, s32 hit, u8 *kind, u8 eventKey, s32 group) {
    GroundPointSplat spawn;

    spawn.position[0] = position[0];
    spawn.position[1] = position[1] + 5.0f;
    spawn.position[2] = position[2];
    spawn.kind = *kind;
    spawn.sizeFraction = random_fraction();
    spawn.alphaRandom = random_u32();
    liquid_splat_create(
        spawn.kind,
        (spawn.sizeFraction * 25.0f) + 10.0f,
        (spawn.alphaRandom % 56U) + 0xC8,
        hit + 4,
        spawn.position,
        (random_u32() % 151U) + 0x96,
        0,
        1,
        0,
        eventKey,
        group);
}

void *quad_effect_create_flat(QuadEffectParams *, void *, u8, u8, f32, f32, f32, f32, f32, u8, u8, s32, u8, s32);

void liquid_ripple_create(u8 kind, f32 arg1, s16 alpha, s32 triangle, f32 *position, u8 arg5, s32 group) {
    QuadEffectParams packet;

    packet.texture = 0x38;
    packet.frameSpeed = 0x8000;
    packet.flags = 0x67B02;
    packet.timer = 0x12C;
    packet.frame = 0;
    packet.alpha = alpha;
    packet.intensity = 0xFF;
    packet.red = gLiquidRippleColors[kind][0];
    packet.green = gLiquidRippleColors[kind][1];
    packet.blue = gLiquidRippleColors[kind][2];
    packet.colorAlpha = 0xFF;
    packet.unk_18 = 0x440001;
    packet.callbackSet = 0;
    packet.unk_16 = 0;
    packet.unk_17 = 6;
    packet.fadeTime = 1;
    packet.fadeRate = 0xFF;
    packet.viewMask = 0xFF;
    packet.unk_1C = 0;
    if (triangle != 0) {
        quad_effect_create_on_triangle(&packet, 0, 0, triangle,
                       position[0], position[1], position[2], arg1, arg1,
                       random_u32() & 0xFF, (random_u32() & 1) + ((random_u32() & 1) * 2),
                       0, arg5, group);
        return;
    }
    quad_effect_create_flat(&packet, 0, 0, 0, position[0], position[1], position[2],
                   arg1, arg1, 0, 0, 0, arg5, group);
}



void liquid_ripple_create_on_ground(u8 kind, f32 arg1, f32 magnitude, s16 duration, s32 *arg4,
                    s32 arg5, u8 arg6, u8 arg7, u8 arg8, s32 group) {
    BeamEffectParams packet;

    packet.texture = 0x38;
    packet.modes = (arg7 != 0 ? 2 : 1) + 0x440000;
    packet.timer = duration;
    packet.frame = 0;
    packet.frameSpeed = 0x4000;
    packet.red = gLiquidRippleColors[kind][0];
    packet.green = gLiquidRippleColors[kind][1];
    packet.blue = gLiquidRippleColors[kind][2];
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
    packet.groundMaterial = 0;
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

void liquid_hit_sprite_create(Vec3f *position, f32 halfSize, u8 alpha,
                   s16 timer, u8 kind, u8 eventKey, s32 group) {
    SpriteEffectParams packet;
    s32 flipX;
    s32 flags;
    s32 flipY;

    packet.texture = gLiquidHitTextures[kind];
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
    packet.halfHeight = halfSize;
    packet.halfWidth = halfSize;
    packet.position = *position;
    packet.offset = gVectorZero;
    packet.velocity = gVectorZero;
    packet.fadeTime = 4;
    packet.fadeRate = 0x3F;
    packet.resizeTime = 1;
    packet.gravity = 0.0f;
    packet.resizeRate = 1.0f;
    flipY = (random_u32() & 1) ? 0x80 : 0;
    flipX = (random_u32() & 1) ? 0x40 : 0;
    flags = (gLiquidModeFlags[kind] != 0) ? 0x800000 : 0;
    packet.flags = flags | 1 | flipX | flipY | 0x8000 | 0x4000 | 0x200 | 0x10000;
    packet.primMode = 6;
    packet.envMode = 8;
    packet.updateCallback = -1;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.minSize = 0x3E8;
    packet.maxSize = 1000.0f;
    sprite_effect_create_with_ground(&packet, 1, 0, 0, eventKey, group);
}

/* The second descriptor has the same 0x48-byte layout used by
 * CutsceneDropBurst; position-relative fields are consumed by liquid_drop_emit. */
typedef struct {
    s16 yawBase;
    s16 yawRange;
    s16 pitchBase;
    s16 pitchRange;
    Vec3f position;
    s16 countBase;
    s16 countRange;
    f32 directionBase;
    f32 directionRange;
    s16 lifeBase;
    s16 lifeRange;
    f32 gravityBase;
    f32 gravityRange;
    u8 alphaBase;
    u8 alphaRange;
    u8 unk_2E[2];
    f32 sizeBase;
    f32 sizeRange;
    s8 unk_38;
    u8 kind;
    u8 unk_3A[2];
    f32 landingChance;
    s8 wobble;
    u8 unk_41[3];
    f32 bounceChance;
} WoundDropBurst;

void liquid_drop_emit(s16 *, f32 *, s32, u8, s32);

void liquid_wound_spray_create(Vec3f *position, s32 ground, u8 kind, u8 eventKey, s32 group) {
    LiquidTrailEmission config;
    LiquidTrailAngles angles;

    config.position = *position;
    config.countBase = 0xA;
    config.countRange = 0xA;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x40;
    angles.pitchRange = 0x28;
    config.widthBase = 3.0f;
    angles.yawBase = 0;
    config.capacityBase = 3;
    config.capacityRange = 1;
    config.lifeBase = 0x3C;
    config.lifeRange = 0x28;
    config.alphaBase = 0x64;
    config.alphaRange = 0x64;
    config.fadeOutStart = 0x10;
    config.fadeOutRate = 0xF;
    config.groundMaterial = 0;
    config.widthRange = 4.0f;
    config.gravityBase = 0.80700004f;
    config.gravityRange = 0.51000005f;
    config.speedBase = 12.0f;
    config.speedRange = 11.0f;
    config.chance = 1.0f;
    config.kind = kind;
    liquid_trail_emit(&angles, &config, ground, eventKey, group);
    {
        WoundDropBurst secondary;

        secondary.position = *position;
        secondary.countBase = 0xC;
        secondary.countRange = 6;
        secondary.yawRange = 0xFF;
        secondary.directionBase = 6.0f;
        secondary.directionRange = 8.0f;
        secondary.yawBase = 0;
        secondary.pitchBase = -0x40;
        secondary.pitchRange = 0x24;
        secondary.lifeBase = 0x23;
        secondary.lifeRange = 0xF;
        secondary.alphaBase = 0x9B;
        secondary.alphaRange = 0x64;
        secondary.unk_38 = 1;
        secondary.kind = kind;
        secondary.wobble = 1;
        secondary.gravityBase = -1.266f;
        secondary.gravityRange = 0.46600002f;
        secondary.sizeBase = 123.0f;
        secondary.sizeRange = 134.0f;
        secondary.landingChance = 0.6f;
        secondary.bounceChance = 0.0f;
        liquid_drop_emit(&secondary.yawBase, (f32 *)&secondary.position, ground, eventKey, group);
    }
}

void liquid_wound_spray_create_small(Vec3f *position, s32 ground, u8 kind, u8 eventKey, s32 group) {
    LiquidTrailEmission config;
    LiquidTrailAngles angles;

    config.position = *position;
    config.countBase = 8;
    config.countRange = 6;
    angles.yawRange = 0xFF;
    angles.pitchBase = -0x40;
    config.widthBase = 3.0f;
    angles.yawBase = 0;
    angles.pitchRange = 0x28;
    config.capacityBase = 3;
    config.capacityRange = 0;
    config.lifeBase = 0x3C;
    config.lifeRange = 0x28;
    config.alphaBase = 0x64;
    config.alphaRange = 0x64;
    config.fadeOutStart = 0x10;
    config.fadeOutRate = 0xF;
    config.groundMaterial = 0;
    config.widthRange = 2.0f;
    config.gravityBase = 0.642f;
    config.gravityRange = 0.314f;
    config.speedBase = 8.0f;
    config.speedRange = 5.0f;
    config.chance = 1.0f;
    config.kind = kind;
    liquid_trail_emit(&angles, &config, ground, eventKey, group);
    {
        WoundDropBurst secondary;

        secondary.position = *position;
        secondary.countBase = 0xC;
        secondary.countRange = 6;
        secondary.yawRange = 0xFF;
        secondary.yawBase = 0;
        secondary.pitchBase = -0x40;
        secondary.pitchRange = 0x1A;
        secondary.lifeBase = 0x23;
        secondary.lifeRange = 0xF;
        secondary.alphaBase = 0x9B;
        secondary.alphaRange = 0x64;
        secondary.sizeBase = 59.0f;
        secondary.sizeRange = 59.0f;
        secondary.unk_38 = 1;
        secondary.directionBase = 7.0f;
        secondary.directionRange = 3.0f;
        secondary.gravityBase = -1.23f;
        secondary.gravityRange = 0.47500002f;
        secondary.kind = kind;
        secondary.wobble = 1;
        secondary.landingChance = 0.6f;
        secondary.bounceChance = 0.0f;
        liquid_drop_emit(&secondary.yawBase, (f32 *)&secondary.position, ground, eventKey, group);
    }
}

/*
 * This unit's complete .data section, 0x8008FCD0-0x8008FD6C plus end-of-object
 * padding to 0x8008FD70 (maintainer ruling 2026-12-07, bounded): three 13-entry
 * tables of this unit's functions. poo_boss_and_cutscene_markers and actor_liquid_stream read the first,
 * lightning_beam_sparks_and_flare its last entry (gLiquidDropTextureCallback12), conker_ground_effects and camera_water_effects the
 * second (conker_ground_effects also its entries 6 and 11, gLiquidSplatTextureCallback6 and gLiquidSplatTextureCallback11).
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
s32 (*gLiquidDropTextureCallbacks[])(void) = {
    (s32 (*)(void))liquid_pick_drop_texture_kind_0,
    liquid_pick_drop_texture_kind_1,
    liquid_pick_drop_texture_kind_2,
    liquid_pick_drop_texture_kind_3,
    liquid_pick_drop_texture_kind_4,
    (s32 (*)(void))liquid_pick_drop_texture_kind_5,
    liquid_pick_drop_texture_kind_6,
    liquid_pick_drop_texture_kinds_7_8,
    liquid_pick_drop_texture_kinds_7_8,
    liquid_pick_drop_texture_kind_9,
    liquid_pick_drop_texture_kind_10,
    liquid_pick_drop_texture_kind_11,
    liquid_pick_drop_texture_kind_12,
};
s32 (*gLiquidSplatTextureCallbacks[])(void) = {
    (s32 (*)(void))liquid_pick_splat_texture_kind_0,
    (s32 (*)(void))liquid_pick_splat_texture_kind_1,
    (s32 (*)(void))liquid_pick_splat_texture_kind_2,
    (s32 (*)(void))liquid_pick_splat_texture_kind_3,
    (s32 (*)(void))liquid_pick_splat_texture_kind_4,
    (s32 (*)(void))liquid_pick_splat_texture_kind_5,
    (s32 (*)(void))liquid_pick_splat_texture_kind_6,
    (s32 (*)(void))liquid_pick_splat_texture_kinds_7_8,
    (s32 (*)(void))liquid_pick_splat_texture_kinds_7_8,
    (s32 (*)(void))liquid_pick_splat_texture_kind_9,
    (s32 (*)(void))liquid_pick_splat_texture_kind_10,
    (s32 (*)(void))liquid_pick_splat_texture_kind_11,
    (s32 (*)(void))liquid_pick_splat_texture_kind_12,
};
void (*gLiquidMistColorCallbacks[])(void *) = {
    liquid_set_mist_color_kind_0,
    (void ( *)(void*))liquid_set_mist_color_kinds_1_11,
    liquid_set_mist_color_kind_2,
    liquid_set_mist_color_kind_3,
    liquid_set_mist_color_kind_4,
    liquid_set_mist_color_kind_5,
    liquid_set_mist_color_kind_6,
    liquid_set_mist_color_kind_7,
    liquid_set_mist_color_kind_8,
    (void ( *)(void*))liquid_set_mist_color_kind_9,
    liquid_set_mist_color_kind_10,
    (void ( *)(void*))liquid_set_mist_color_kinds_1_11,
    liquid_set_mist_color_kind_12,
};
