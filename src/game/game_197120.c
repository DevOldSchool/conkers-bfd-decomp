#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_197120.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

typedef struct Game197120Debris {
    u8 pad0;
    u8 group;
    u8 pad2[0xA];
    u8 field_C;
    u8 padD[0x83];
    f32 x;      /* 0x90 */
    f32 y;      /* 0x94 */
    f32 z;      /* 0x98 */
    f32 rotX;   /* 0x9C */
    f32 rotY;   /* 0xA0 */
    f32 rotZ;   /* 0xA4 */
    f32 velX;   /* 0xA8 */
    f32 velY;   /* 0xAC */
    f32 velZ;   /* 0xB0 */
    f32 spinX;  /* 0xB4 */
    f32 spinY;  /* 0xB8 */
    f32 spinZ;  /* 0xBC */
    u8 padC0[4];
    f32 scale;  /* 0xC4 */
    u8 padC8[4];
    s32 timer;  /* 0xCC */
    u8 padD0[4];
    f32 baseScale; /* 0xD4 */
    f32 friction;  /* 0xD8 */
    f32 bounce;    /* 0xDC */
    f32 spinDamp;  /* 0xE0 */
    u8 padE4;
    u8 alpha;      /* 0xE5 */
    u8 padE6;
    u8 phase;      /* 0xE7 */
    u8 flags;      /* 0xE8 */
    u8 floorOffset; /* 0xE9 */
    u8 sound;      /* 0xEA */
    u8 kind;       /* 0xEB */
    s8 state;      /* 0xEC */
} Game197120Debris;

f32 math_atan2(f32, f32);
void particle_sprite_scatter_upward(s32, s32, s32, s32, f32, u8, s32);
void func_15171200(s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, f32, u8, s32);
void func_151718F0(f32, f32, f32, f32, s32, f32, s32, s32, u8, s32);
void shared_model_release(s32);
void collision_select_layer(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);
f32 sqrtf(f32);
#pragma intrinsic(sqrtf)

void func_15169C70(Game197120Debris *arg0) {
    f32 dt;
    f32 floor;
    f32 vx;
    f32 vz;
    s32 timer;
    s32 alpha;
    s32 height;

    dt = (f32)gFrameTicks;
    arg0->x += arg0->velX * dt;
    arg0->z += arg0->velZ * dt;
    arg0->rotX += arg0->spinX * dt;
    arg0->rotY += arg0->spinY * dt;
    arg0->rotZ += arg0->spinZ * dt;
    arg0->velY += -0.5f * dt;
    arg0->y += arg0->velY * dt;
    if (arg0->flags & 1) {
        arg0->phase += gFrameTicks * 8;
        arg0->scale = ((math_sin_byte(arg0->phase) * 0.4f) + 1.0f) * arg0->baseScale;
    }
    if (arg0->flags & 2) {
        arg0->rotY = math_atan2(arg0->velX, arg0->velZ) * 57.295776f;
        vx = arg0->velX;
        vz = arg0->velZ;
        arg0->rotX = math_atan2(-arg0->velY, sqrtf((vx * vx) + (vz * vz))) * 57.295776f;
    }
    collision_select_layer(0);
    height = collision_get_level_height((s32)arg0->x, (s32)arg0->y, (s32)arg0->z, 0) + arg0->floorOffset;
    floor = height;
    if ((arg0->y < floor) && (arg0->velY < 0.0f)) {
        arg0->y = floor;
        if (arg0->kind == 1) {
            func_15171200(4, 0xB, arg0->x, arg0->y, arg0->z, arg0->velY * arg0->bounce,
                          0.5f, 1.0f, 60.0f, 2, 0xFF, -0.4f, arg0->field_C, arg0->group);
            func_151718F0(arg0->x, (arg0->y - (f32)(u32)arg0->floorOffset) + 30.0f, arg0->z,
                          50.0f, 0x28, 0.0030517578f, 0, 0x14, arg0->field_C, arg0->group);
            func_151718F0(arg0->x, (arg0->y - (f32)(u32)arg0->floorOffset) + 15.0f, arg0->z,
                          30.0f, 0x28, 0.0030517578f, 0, 0xA, arg0->field_C, arg0->group);
            shared_model_release(arg0->sound);
            effect_destroy(arg0);
            return;
        }
        if (arg0->kind == 4) {
            func_15171200(3, 0xB, arg0->x, arg0->y, arg0->z, arg0->velY * arg0->bounce,
                          0.5f, 0.7f, 40.0f, 2, 0x3C, -0.5f, arg0->field_C, arg0->group);
            shared_model_release(arg0->sound);
            effect_destroy(arg0);
            return;
        }
        if (arg0->kind == 3) {
            func_15171200(2, 0xCB, arg0->x, arg0->y, arg0->z, 6.0f,
                          0.5f, 1.0f, 60.0f, 5, 0x3C, -0.7f, arg0->field_C, arg0->group);
            particle_sprite_scatter_upward(arg0->x, arg0->y + 10.0f, arg0->z, 4, arg0->velY * 200.0f,
                          arg0->field_C, arg0->group);
            shared_model_release(arg0->sound);
            effect_destroy(arg0);
            return;
        }
        if (arg0->kind == 6) {
            arg0->velZ = 0.0f;
            arg0->velY = 0.0f;
            arg0->velX = 0.0f;
            arg0->spinZ = 0.0f;
            arg0->spinY = 0.0f;
            arg0->spinX = 0.0f;
            arg0->bounce = 0.0f;
            arg0->kind = 0;
            arg0->timer = 0x3C;
            return;
        }
        if (arg0->kind == 8) {
            shared_model_release(arg0->sound);
            effect_destroy(arg0);
            return;
        }
        arg0->velX *= arg0->friction;
        arg0->velZ *= arg0->friction;
        arg0->velY *= arg0->bounce;
        if (arg0->velY < 2.0f) {
            arg0->velX = 0;
            arg0->velY = 0;
            arg0->velZ = 0;
            arg0->spinX = 0;
            arg0->spinY = 0;
            arg0->spinZ = 0;
        } else {
            func_151718F0(arg0->x, (arg0->y - (f32)(u32)arg0->floorOffset) + 15.0f, arg0->z,
                          20.0f, 0x32, 0.00045776367f, 0, 4, arg0->field_C, arg0->group);
            if (arg0->kind == 2) {
                if (random_u32() & 0x8000) {
                    arg0->spinX = ((f32)((s32)random_u32() >> 16) * 0.00015258789f) + 40.0f;
                }
            } else if (arg0->kind == 5) {
                particle_sprite_scatter_upward(arg0->x, arg0->y + 10.0f, arg0->z, 4, arg0->velY * 200.0f,
                              arg0->field_C, arg0->group);
            }
        }
        arg0->spinX *= arg0->spinDamp;
        arg0->spinZ *= arg0->spinDamp;
    }
    timer = arg0->timer;
    if (timer != 0) {
        timer -= gFrameTicks;
        if (timer <= 0) {
            arg0->state = 2;
            timer = 1;
            alpha = arg0->alpha;
            alpha -= gFrameTicks * 4;
            if (alpha <= 0) {
                shared_model_release(arg0->sound);
                effect_destroy(arg0);
                return;
            }
            arg0->alpha = alpha;
        }
        arg0->timer = timer;
    }
}
typedef struct Game197120SpawnPacket {
    s32 resource;
    s16 field_4;
    s16 field_6;
    s16 field_8;
    s16 field_A;
    s16 field_C;
    s16 field_E;
    s16 field_10;
    s8 field_12;
    u8 pad_13;
    s8 field_14;
    u8 field_15;
} Game197120SpawnPacket;

void collision_select_layer(s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);
void animated_effect_create(void *, u8, s32);

void func_1516A3F4(Game1944C0MovingEffect *arg0) {
    s32 current;
    s32 limit;
    s32 shade;
    Game197120SpawnPacket packet;
    u8 color;

    current = arg0->unk_14;
    limit = arg0->y + arg0->unk_2A;
    if (current >= limit) {
        collision_select_layer(0);
        arg0->unk_14 = collision_get_level_height(arg0->x,
                                arg0->y,
                                arg0->z, 0);
        current = arg0->unk_14;
    }
    if (current >= limit) {
        arg0->lifetime = 0;
        if ((limit - current) < 0x32) {
            packet.resource = D_8008CADC;
            packet.field_4 = 0;
            packet.field_6 = 0x100;
            packet.field_8 = arg0->x;
            packet.field_A = arg0->unk_14 + 0xA;
            packet.field_C = arg0->z;
            color = arg0->unk_3B;
            shade = ((s32)(color << 12) / 5100) + 0xCC;
            packet.field_12 = 0;
            packet.field_E = shade;
            packet.field_10 = shade;
            packet.field_15 = color;
            packet.field_14 = 3;
            animated_effect_create(&packet, arg0->unk_0C[0],
                           arg0->link.group);
        }
    } else {
        arg0->vx = (s32)((f32)arg0->vx * 0.98f);
        arg0->vz = (s32)((f32)arg0->vz * 0.98f);
    }
}
void func_15171D4C(f32, f32, f32, s16, u16, u8, f32, s32, s32, s32, s32, s32, u8, s32);

void func_1516A538(u8 *arg0) {
    u32 angle;
    u32 type;
    s32 alpha;

    if (((Game1944C0AnimatedEffect *)arg0)->frame >= 0x300) {
        type = random_u32(arg0) % 3U;
        alpha = ((Game1944C0AnimatedEffect *)arg0)->unk_25;
        angle = random_u32(arg0) % 360U;
        func_15171D4C((f32)((Game1944C0AnimatedEffect *)arg0)->x,
                      (f32)(((Game1944C0AnimatedEffect *)arg0)->y - 0xA),
                      (f32)((Game1944C0AnimatedEffect *)arg0)->z, 0x64, 0,
                      type + 0x20, (f32)angle, 0,
                      ((alpha * 0x19) / 0xFF) + 0x19, 0, 0x100, 0,
                      arg0[0xC], arg0[1]);
    }
}
void particle_sprite_scale_velocity_xz(s32, s32);
s32 collision_get_level_height(s32, s32, s32, s32 *);

s32 particle_sprite_update_bounce(u8 *arg0) {
    s32 value;
    s32 height;

    value = ((ParticleSprite *)arg0)->alpha;
    if (((ParticleSprite *)arg0)->active != 0) {
        if (value != 0xFF) {
            value = (s32)((u32)value + (u32)gFrameTicks * 0x10U);
            if (value >= 0x100) {
                value = 0xFF;
            }
            ((ParticleSprite *)arg0)->alpha = value;
        }
    } else if (value != 0) {
        value = (s32)((u32)value - (u32)gFrameTicks * 4U);
        if (value < 0) {
            value = 0;
        }
        ((ParticleSprite *)arg0)->alpha = value;
    }
    if ((((ParticleSprite *)arg0)->active == 0) && (value == 0)) {
        return 1;
    }
    ((ParticleSprite *)arg0)->velocityY -= 0x12C;
    particle_sprite_advance_xz((ParticleSprite *)arg0);
    height = (s32)((u32)collision_get_level_height(((ParticleSprite *)arg0)->x, ((ParticleSprite *)arg0)->y,
                           ((ParticleSprite *)arg0)->z, 0) + 0xAU);
    ((ParticleSprite *)arg0)->sizeHigh = height >> 8;
    /* Redundant for u8 storage; omitting it shifts IDO's later scratch registers. */
    ((ParticleSprite *)arg0)->sizeLow = height & 0xFFFF;
    if (((ParticleSprite *)arg0)->y < height) {
        ((ParticleSprite *)arg0)->y = height;
        ((ParticleSprite *)arg0)->velocityY = (s32)((f32)((ParticleSprite *)arg0)->velocityY * -0.5f);
        particle_sprite_scale_velocity_xz((s32)arg0, 0xE6);
    }
    return 0;
}
