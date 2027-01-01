#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/ground/conker_ground_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

s32 conker_get_ground_effect_point(f32 *out, Actor *actor, s32 ground, u8 eventParam) {
    f32 position[3];
    s32 joint;

    if ((eventParam != 1) && (eventParam != 2)) {
        return 0;
    }
    if (eventParam == 1) {
        joint = 0x13;
    } else {
        joint = 0x17;
    }
    matrix_get_position(actor->jointMatrices, joint, out);
    if (ground == 0) {
        return 1;
    }
    position[0] = out[0];
    position[1] = out[1] + 10.0f;
    position[2] = out[2];
    collision_get_actor_ground((void *)ground, actor);
    return collision_find_ground(position, 0, out[1] - 50.0f, (void *)ground);
}
s32 actor_in_molehole_ground_effect_zone();
u32 zone_find_first_actor_hit(u32, s32, s32 *, s32);

s32 conker_select_ground_effect(u32 effectKind, void *actor) {
    switch (effectKind) {
    case 8:
        return 0x10;
    case 7:
        return 0xF;
    case 5:
        return 5;
    case 2:
        return 2;
    case 0:
        return 0;
    case 1:
        if (gLevel == LEVEL_W2_OUTSIDE_MOLEHOLE) {
            if (actor_in_molehole_ground_effect_zone(actor) != 0) {
                return 6;
            }
            return 3;
        }
        return 1;
    case 4:
        return 4;
    case 3:
        return 3;
    case 6: {
        const s32 ids[5] = { 0x401D, 0x401E, 0x401F, 0x4020, 0x4021 };

        if (zone_find_first_actor_hit((Actor *)actor - gActors, 5, (s32 *)ids,
                          (s32)actor) == -1) {
            return -1;
        }
    }
        return 6;
    default:
        return -1;
    }
}
void display_list_debris_emit(ParticleBurstConfig *, u8, u8, s32);

void conker_ground_particle_burst(Actor *actor, s32 eventParam, s32 timer) {
    Vec3f position;
    ParticleBurstConfig effect;

    if (actor->jointMatrices == 0) {
        return;
    }
    conker_get_ground_effect_point((f32 *)&position, actor, 0, (u8)eventParam);
    effect.countBase = 5;
    effect.countRange = 0x16;
    effect.position = position;
    effect.scaleBase = 0.024999999f;
    effect.scaleRange = 0.0199f;
    effect.angleBase = 0;
    effect.angleRange = 0xFF;
    effect.pitchBase = -0x14;
    effect.pitchRange = 0xE;
    effect.kind = 3;
    effect.lifeBase = 0x19;
    effect.lifeRange = 0x19;
    effect.speedBase = 6.0f;
    effect.speedRange = 3.0f;
    effect.spin = 7.9760003f;
    effect.gravityBase = -0.40300003f;
    effect.gravityRange = 0.284f;
    effect.damping = 0.95355f;
    display_list_debris_emit(&effect, 0, 0xFF, 1);
}
void conker_ground_decal_pair(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

void conker_ground_decal_11(s32 actor, s32 eventParam, s32 timer) {
    conker_ground_decal_pair(actor, eventParam, timer, 0);
}
void conker_ground_decal_12(s32 actor, s32 eventParam, s32 timer) {
    conker_ground_decal_pair(actor, eventParam, timer, 1);
}
void ground_decal_create(s32, void *, f32, s32, f32 *, u8);

void conker_ground_decal_pair(s32 actor, s32 eventParam, s32 timer, s32 secondTexture) {
    struct {
        s32 work[9];
        f32 position[3];
    } locals;

    if (*(s32 *)((u32)actor + 0x1D4U) != 0) {
        if (conker_get_ground_effect_point(locals.position, (void *)actor,
                          (s32)locals.work, (u8)eventParam) != 0) {
            ground_decal_create((u8)((u8)secondTexture != 0 ? 0xC : 0xB), locals.work,
                          (f32)timer * 0.0076923077f,
                          (u32)(*(f32 *)((u32)actor + 0x40U) * 0.7111111f) & 0xFF,
                          locals.position, (u8)eventParam);
            if (timer >= 0x73) {
                ground_effect_emit_liquid_trails(2, (s32 *)locals.position, locals.work[6], 1.0f, 1.0f);
            }
        }
    }
}
void ground_decal_create(s32, void *, f32, s32, f32 *, u8);

void conker_ground_decal_10(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];
    s32 work[9];

    if (actor->jointMatrices == 0) {
        return;
    }
    if (conker_get_ground_effect_point(position, actor, (s32)work, (u8)eventParam) != 0) {
        ground_decal_create(0xA, work, (f32)timer * 0.011764706f,
                      (u32)(actor->yaw * 0.7111111f) & 0xFF,
                      position, (u8)eventParam);
    }
}
typedef struct GroundSplashProbe {
    u8 data[0x24];
    f32 position[3];
} GroundSplashProbe;



s32 conker_get_ground_effect_point(f32 *, Actor *, s32, u8);
f32 random_fraction(void);
u8 liquid_get_level_kind(void);
void liquid_splat_create(u8, f32, u8, s32, f32 *, s16,
                   u8, u8, u8, u8, s32);

void conker_ground_liquid_splash(void *actor, s32 eventParam, s32 timer) {
    GroundSplashProbe work;
    u8 kind;
    f32 copy[3];

    if (((Actor *)actor)->jointMatrices == NULL) {
        return;
    }
    if (conker_get_ground_effect_point(work.position, actor,
                       (s32)work.data, (u8)eventParam) == 0) {
        return;
    }
    kind = liquid_get_level_kind();
    if (timer >= 0x47) {
        ground_effect_emit_liquid_trails(kind, work.position,
                       *(s32 *)(work.data + 0x18), 1.0f, 1.0f);
    }
    copy[0] = work.position[0];
    copy[1] = *(f32 *)work.data;
    copy[2] = work.position[2];
    if (random_u32() & 1) {
        liquid_splat_create(kind,
                       random_fraction() * 10.0f + 10.0f,
                       random_u32() % 101U + 0x64,
                       (s32)(work.data + 4), copy,
                       (random_u32() % 41U) + 0x50,
                       1, 1, 0, 0xFF, 1);
        return;
    }
    liquid_splash_sprite_create(kind, random_fraction() * 8.0f + 5.0f,
                   random_u32() % 101U + 0x64,
                   copy, 1, 0xFF, 1);
}
s32 conker_get_ground_effect_point(f32 *, Actor *, s32, u8);
f32 random_fraction(void);
void arc_run_point_callback(f32, f32, s32, f32, s16, s16, s16, u8, s32, f32, s32, u8);

void conker_ground_dust_ring(Actor *actor, s32 eventParam, s32 timer) {
    f32 coordinates[3];
    s16 count;

    if (actor->jointMatrices == 0) {
        return;
    }
    conker_get_ground_effect_point(coordinates, actor, 0, (u8)eventParam);
    count = (s16)((random_u32() % 11U) + 5);
    arc_run_point_callback(coordinates[0], coordinates[1], *(s32 *)&coordinates[2], random_fraction() * 11.0f,
                  0, 0xFF, count, 0x16, 0, 0.0f, 0, 0xFF);
}
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

s32 arc_point_conker_ground_dust(s32 arcMode, s32 pointIndex, f32 positionX, f32 positionY, f32 positionZ,
                   s32 originXBits, s32 originYBits, s32 originZBits, s32 yaw, s32 baseAngle,
                   s32 radiusBits, s32 userParam, s32 userValueBits, s32 userData, s32 eventKey) {
    SpriteEffectParams packet;
    SpriteEffect *sprite;
    f32 damping;
    f32 fraction;
    u32 pitchRandom;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() & 0xFU) + 0x14;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 101U) + 0x64;
    packet.intensity = 0xFF;
    packet.primMode = 3;
    packet.envMode = 3;
    packet.halfHeight = (random_fraction() * 95.0f) + 101.0f;
    packet.position.x = positionX;
    packet.position.y = positionY;
    packet.position.z = positionZ;
    packet.halfWidth = packet.halfHeight;
    pitchRandom = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&yaw)[1], (s16) ((pitchRandom % 11U) - 0xB),
                             ((fraction * 396.0f) + 202.0f) * 0.01f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 0xA;
    packet.expiredCallback = -1;
    packet.fadeTime = 0x14;
    packet.fadeRate = 0xC;
    packet.resizeTime = 0x1B;
    packet.resizeRate = 1.02f;
    damping = 0.94000006f;
    sprite = sprite_effect_create(&packet, 1U, 4, ((u8 *)&eventKey)[3], 1);
    if (sprite != 0) {
        memcpy(sprite + 1, &damping, 4U);
    }
    return 1;
}

void conker_ground_liquid_decal_0(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];
    s32 work[9];

    if (actor->jointMatrices == 0) {
        return;
    }
    if (conker_get_ground_effect_point(position, actor, (s32)work, (u8)eventParam) != 0) {
        if (timer >= 0x73) {
            ground_effect_emit_liquid_trails(0, position, work[6], 1.0f, 1.0f);
        }
        ground_decal_create(gLiquidSplatTextureCallbacks[0]() & 0xFF, work,
                      (f32)timer * 0.0076923077f,
                      (u32)(actor->yaw * 0.7111111f) & 0xFF,
                      position, (u8)eventParam);
    }
}

void conker_ground_liquid_decal_6(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];
    s32 work[9];

    if (actor->jointMatrices == 0) {
        return;
    }
    if (conker_get_ground_effect_point(position, actor, (s32)work, (u8)eventParam) != 0) {
        ground_decal_create(gLiquidSplatTextureCallback6() & 0xFF, work,
                      (f32)timer * 0.0076923077f,
                      (u32)(actor->yaw * 0.7111111f) & 0xFF,
                      position, (u8)eventParam);
        if (timer >= 0x73) {
            ground_effect_emit_liquid_trails(6, position, work[6], 1.0f, 1.0f);
        }
    }
}

void conker_ground_liquid_decal_11(Actor *actor, s32 eventParam, s32 timer) {
    f32 position[3];
    s32 work[9];

    if (actor->jointMatrices == 0) {
        return;
    }
    if (conker_get_ground_effect_point(position, actor, (s32)work, (u8)eventParam) != 0) {
        ground_decal_create(gLiquidSplatTextureCallback11() & 0xFF, work,
                      (f32)timer * 0.0076923077f,
                      (u32)(actor->yaw * 0.7111111f) & 0xFF,
                      position, (u8)eventParam);
        if (timer >= 0x73) {
            ground_effect_emit_liquid_trails(0xB, position, work[6], 1.0f, 1.0f);
        }
    }
}
