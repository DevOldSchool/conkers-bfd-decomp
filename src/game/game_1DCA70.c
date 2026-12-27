#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1DCA70.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_complete_callback_clusters.md
 */

void matrix_transform_offset(const f32 *, f32 *, s32);
s32 collision_find_ground(f32 *, u16, f32, void *);
void collision_get_actor_ground(void *, void *);

/* The two attachment points of func_151AF5C0, for arg3 2 and 1.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const f32 D_800AA0F0[3] = { -19.0f, 0.0f, 25.0f };
static const f32 D_800AA0FC[3] = { 19.0f, 0.0f, 25.0f };

s32 func_151AF5C0(f32 *arg0, Actor *arg1, s32 arg2, u8 arg3) {
    f32 position[3];
    const f32 *var_a0;
    s32 var_a2;

    if ((arg3 != 1) && (arg3 != 2)) {
        return 0;
    }
    if (arg3 == 1) {
        var_a0 = D_800AA0FC;
    } else {
        var_a0 = D_800AA0F0;
    }
    if (arg3 == 1) {
        var_a2 = (s32)&arg1->jointMatrices[0x20];
    } else {
        var_a2 = (s32)&arg1->jointMatrices[0x19];
    }
    matrix_transform_offset(var_a0, arg0, var_a2);
    if (arg2 == 0) {
        return 1;
    }
    position[0] = arg0[0];
    position[1] = arg0[1] + 100.0f;
    position[2] = arg0[2];
    collision_get_actor_ground((void *)arg2, arg1);
    return collision_find_ground(position, 0, arg0[1] - 500.0f, (void *)arg2);
}
s32 func_151AF6C0(s32 arg0, s32 arg1) {
    return 0xC;
}
/* The local that func_151AF6D4 copies a BeamSprayTail from; its frame has 4 bytes more. */
typedef struct Game1DCA70SprayTail {
    s16 duration;
    f32 scale;
    u8 pad8[4];
} Game1DCA70SprayTail;

void dust_get_color_at_z(f32, f32 *, f32 *, f32 *);
void *memcpy(void *, const void *, u32);
f32 random_fraction(void);
void arc_run_point_callback(f32, f32, s32, f32, s16, s16, s16, u8, s32, f32, s32, u8);

void func_151AF6D4(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    u8 buffer[0x20];
    f32 ground;
    f32 red;
    f32 green;
    f32 blue;
    Game1DCA70SprayTail tail;
    BeamEffectParams packet;
    BeamSprayEffect *result;
    s16 colors[4][5];
    s16 count;
    u8 r;
    u8 g;
    u8 b;

    if (arg0 == NULL) {
        return;
    }
    if (arg0->jointMatrices == 0) {
        return;
    }
    if (func_151AF5C0(position, arg0, (s32)&ground, (u8)arg1) == 0) {
        return;
    }
    if (gLevel == LEVEL_W1_DINO_ARENA) {
        dust_get_color_at_z(position[2], &red, &green, &blue);
        r = red;
        g = green;
        b = blue;
    } else {
        b = 0xFF;
        g = 0xFF;
        r = 0xFF;
    }
    colors[0][0] = r;
    colors[0][1] = g;
    colors[0][2] = b;
    colors[0][3] = 0xB4;
    colors[0][4] = 0;
    colors[1][0] = r;
    colors[1][1] = g;
    colors[1][2] = b;
    colors[1][3] = 0xB4;
    colors[1][4] = 0;
    colors[2][0] = r;
    colors[2][1] = g;
    colors[2][2] = b;
    colors[2][3] = 0xB4;
    colors[2][4] = 0;
    colors[3][0] = r;
    colors[3][1] = g;
    colors[3][2] = b;
    colors[3][3] = 0xB4;
    colors[3][4] = 0;
    packet.texture = 0x50;
    packet.modes = 0x2502;
    packet.timer = (random_u32() % 61U) + 0x58;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red = 0xFF;
    packet.green = 0xFF;
    packet.blue = 0xFF;
    packet.colorAlpha = 0xFF;
    packet.width = packet.height = ((random_fraction() * 21.0f) + 91.0f) * 0.001f;
    packet.flags = 0x401C0001;
    packet.unk_34.x = 1.0f;
    packet.unk_34.y = 1.0f;
    packet.unk_34.z = 1.0f;
    packet.position.x = position[0];
    packet.unk_28.x = 0.0f;
    packet.unk_28.y = 0.0f;
    packet.unk_28.z = 0.0f;
    packet.position.y = ground;
    packet.position.z = position[2];
    packet.alpha = (random_u32() % 41U) + 0x50;
    packet.intensity = 0xFF;
    tail.duration = packet.timer - (random_u32() % 6U) - 8;
    tail.scale = ((random_fraction() * 40.0f) + 51.0f) * packet.width * 0.001f;
    packet.unk_46 = 0;
    packet.unk_47 = 6;
    {
        result = beam_effect_create_on_ground(
            &packet, (s32)colors, 0, 0x16, 0, 0,
            (arg0->facingAngle >> 8) - ((arg1 == 1) ? -10 : 10), 500.0f, 500.0f, 0,
            (s32)buffer, 1, 8, 0xFF, 0);
        if (result != NULL) {
            memcpy(&result->tail, &tail, 8);
        }
    }
    count = (random_u32() % 11U) + 5;
    arc_run_point_callback(position[0], position[1], *(s32 *)&position[2],
                  (random_fraction() * 17.0f) + 29.0f, 0, 0xFF, count, 0x10, 0, 0.0f, 0, 0xFF);
}
s32 func_151AFBD4(QuadEffect *arg0) {
    s16 timer;
    s32 temp_v1;

    timer = arg0->timer;
    if (timer < 0x20) {
        temp_v1 = timer * 8;
        if (temp_v1 < (s32)arg0->alpha) {
            arg0->alpha = (u8) temp_v1;
        }
    }
    return 1;
}

s32 func_151AFC08(BeamSprayEffect *arg0) {
    f32 temp_fv0;
    BeamSprayTail *subrecord;
    s32 temp_v0;

    if (arg0->beam.flags & 1) {
        subrecord = &arg0->tail;
        if (arg0->beam.timer < 0x20) {
            temp_v0 = arg0->beam.timer * 8;
            if (temp_v0 < (s32) arg0->beam.alpha) {
                arg0->beam.alpha = (u8) temp_v0;
            }
        }
        if (subrecord->duration < arg0->beam.timer) {
            temp_fv0 = subrecord->scale * gFrameTimeStep;
            arg0->beam.width = (f32) (arg0->beam.width + temp_fv0);
            arg0->beam.height = (f32) (arg0->beam.height + temp_fv0);
        }
    }
    return 1;
}
void *memcpy(void *, const void *, u32);
void *sprite_effect_create(SpriteEffectParams *, u8, s32, u8, s32);
void math_spherical_to_vector(s16, s16, f32, void *);
f32 random_fraction(void);

s32 func_151AFC88(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                   s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                   s32 arg10, s32 arg11, s32 arg12, s32 arg13, s32 arg14) {
    SpriteEffect *temp_v0;
    SpriteEffectParams packet;
    f32 size;
    f32 sp2C;
    f32 fraction;
    u32 sp24;

    packet.texture = 0x29;
    packet.modes = 0xE03;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.timer = (random_u32() & 0xF) + 0x19;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.red2 = 0xB0;
    packet.green2 = 0xA0;
    packet.blue2 = 0x2A;
    packet.red = 0x40;
    packet.green = 0xB;
    packet.blue = 0x6A;
    packet.colorAlpha = 0xFF;
    packet.alpha = (random_u32() % 156U) + 0x64;
    packet.intensity = 0xFF;
    packet.unk_60 = 3;
    packet.unk_61 = 3;
    packet.halfHeight = (random_fraction() * 202.0f) + 101.0f;
    packet.position.x = arg2;
    packet.position.y = arg3;
    packet.position.z = arg4;
    size = packet.halfHeight;
    packet.halfWidth = size;
    sp24 = random_u32();
    fraction = random_fraction();
    math_spherical_to_vector(((s16 *)&arg8)[1], (s16) ((sp24 % 21U) - 0x14), ((fraction * 301.0f) + 500.0f) * 0.01f, &packet.velocity);
    packet.flags = 0xE05;
    packet.gravity = 0.0f;
    if (random_u32() & 1) {
        packet.flags |= 0x40;
    }
    if (random_u32() & 1) {
        packet.flags |= 0x80;
    }
    packet.updateCallback = 6;
    packet.expiredCallback = -1;
    packet.fadeTime = 0xF;
    packet.fadeRate = 0x11;
    packet.unk_22 = 0x19;
    packet.unk_24 = 1.04f;
    sp2C = 0.94900006f;
    temp_v0 = sprite_effect_create(&packet, 1U, 4, ((u8 *)&arg14)[3], 1);
    if (temp_v0 != 0) {
        memcpy(temp_v0 + 1, &sp2C, 4U);
    }
    return 1;
}

s32 func_151AFEA4(SpriteEffect *arg0, s32 arg1) {
    f32 *factor;
    s32 remaining;

    factor = (f32 *)(arg0 + 1);
    remaining = gFrameTicks;
    while (remaining != 0) {
        arg0->velocity.x *= *factor;
        arg0->velocity.z *= *factor;
        remaining--;
    }
    return 1;
}
