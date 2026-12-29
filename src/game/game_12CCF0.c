#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_12CCF0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_dispatch_position_groups.md
 */

typedef struct Game12CCF0Colors {
    s32 value[4];
} Game12CCF0Colors;

/* Two pairs of points on model joint 9 (D_80088BB0) and the four texture ids of the sparks at the beam's start. Only actor_callback_shotgun_casing (game_981E0) reads the second pair.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
const Vec3f D_800A2130 = { 10.0f, -121.0f, 81.0f };
const Vec3f D_800A213C = { 10.0f, -155.0f, 99.0f };
const Vec3f D_800A2148 = { -1.0f, -38.0f, 38.0f };
const Vec3f D_800A2154 = { -26.0f, -23.0f, 51.0f };
const Game12CCF0Colors D_800A2160 = { { 96, 97, 98, 99 } };

void matrix_transform_offsets(s32 *, s32 *, s32, s32);

/* This unit's complete .data section, one byte at 0x80088BB0 plus alignment to
 * 0x80088BC0. game_981E0 also reads it.
 * Evidence: docs/evidence/data-layout/game_unit_data.md
 */
u8 D_80088BB0 = 9;

f32 random_fraction(void);
void shotgun_hit_from_muzzle(void *, void *, void *, void *, void *);
void func_150FFC3C(Actor *);
void actor_use_round(void *);
void func_150FFD84(f32 *, f32 *, u8, s32);
void func_150FFB6C(Vec3f *, void *, Actor *, s32);
void *muzzle_flash_create(s32, u8, s32, s32, f32 *, s16, u8, f32, s32, u8, s32, s16, u8, s32);
void shot_cast_ray(void *, f32, f32, f32, f32, f32, f32, void *, f32, s32, s32, s32, s8, s32, s32);
s32 shot_apply_hit(void *, void *, u32);

void shotgun_fire(Actor *actor, u8 arg1, u8 arg2, u8 arg3, s32 group) {
    Vec3f position, direction, third, fourth;
    f32 motion[2];
    Vec3f end, middle, start;
    u32 scratch[25];
    void *result;
    u8 *state;
    u32 random2;
    u32 random1;

    shotgun_hit_from_muzzle(actor, &position, &direction, &third, &fourth);
    actor_use_round(actor);
    if (actor->jointMatrices != 0 && (actor->hiddenViews & 15) != 15) {
        muzzle_flash_light_create(&position, arg3, group);
        motion[1] = (random_fraction() * 3400.0f + 4800.0f) * 0.001f;
        motion[0] = (random_fraction() * 220.0f + 320.0f) * 0.1f;
        random1 = random_u32();
        random2 = random_u32();
        muzzle_flash_create((s32)actor, D_80088BB0, (s32)&D_800A2130, (s32)&D_800A213C,
                     motion, random1 % 3U + 4, (random2 & 127) + 128,
                     random_fraction() * 450.0f + 780.0f, (s32)&position,
                     255, 0, -1, arg3, group);
        func_150FFD84(&position.x, &direction.x, arg3, group);
    }
    if (arg1 != 0) {
        f32 scale = 0.08800001f;
        start.x = direction.x * scale + position.x;
        start.y = direction.y * scale + position.y;
        start.z = direction.z * scale + position.z;
        middle.x = direction.x * 0.38300002f + position.x;
        middle.y = direction.y * 0.38300002f + position.y;
        middle.z = direction.z * 0.38300002f + position.z;
        end.x = direction.x * 0.81000006f + position.x;
        end.y = direction.y * 0.81000006f + position.y;
        end.z = direction.z * 0.81000006f + position.z;
        func_150FFB6C(&start, &position, actor, 0x32);
        func_150FFB6C(&middle, &position, actor, 0x30);
        func_150FFB6C(&end, &position, actor, 0x31);
    }
    if (arg2 != 0) {
        state = (u8 *)actor->extension;
        if (state != 0) result = state + 0xB0;
        else result = scratch;
        shot_cast_ray(actor, position.x, position.y, position.z,
                     direction.x * 0.001f, direction.y * 0.001f,
                     direction.z * 0.001f, result, 2000.0f,
                     0, 0, 0, -1, 0, 0);
        shot_apply_hit(actor, result, 0x10);
    }
    func_150FFC3C(actor);
}

void area_attack_apply(f32, f32, f32, s32, s32, u16, s32, s32);

void func_150FFB6C(Vec3f *arg0, void *arg1, Actor *arg2, s32 arg3) {
    s32 actor_index;
    u16 actor_id;

    actor_index = arg2 - gActors;
    actor_id = arg2->facingAngle;
    area_attack_apply(arg0->x, arg0->y, arg0->z, arg3 | 0x60000,
                  actor_index, actor_id, 0, (s32)arg1);
}
void func_150FFBDC(Actor *arg0, s32 arg1, s32 arg2) {
    s32 *sp1C;
    s32 sp18;

    sp1C = &D_800A2130;
    sp18 = arg2;
    matrix_transform_offsets((s32 *) &sp1C, &sp18,
                  (s32)&arg0->jointMatrices[D_80088BB0], 1);
}
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);

void func_150FFC3C(Actor *arg0) {
    Game205C90EffectParams packet;

    if (arg0->camera != 0) {
        packet.flags = 1;
        packet.timer = (s16)((random_u32(arg0) % 11U) + 0x14);
        packet.viewMask = (s8)(1 << arg0->camera->viewIndex);
        packet.strength = (s8)((random_u32(arg0) & 1) + 7);
        packet.updateCallback = -1;
        rumble_effect_create(&packet, 0, 0xFF, 1);
    }
}
void gun_blast_hit_actors(void *, Vec3f *, Vec3f *, s32);
void func_151D5A18(void *, void *, void *, void *, void *, s32, u8);

void shotgun_hit_from_muzzle(void *arg0, void *arg1, void *arg2, void *arg3, void *arg4) {
    func_151D5A18(arg0, arg1, arg2, arg3, arg4, D_8008FC8C[0], *D_8008FC94[0]);
    gun_blast_hit_actors(arg0, arg1, arg1, 0x8003A);
}
void actor_apply_shot_part_damage(void *, u16, u8);

void func_150FFD2C(s32 arg0, Actor *arg1, s32 arg2) {
    u8 temp_v0;

    temp_v0 = arg1->id;
    if (((temp_v0 == 0x9F) || (temp_v0 == 0xA0)) && !(arg1->hiddenParts & 0x80)) {
        actor_apply_shot_part_damage(arg1, 4, 0);
    }
}
typedef struct Game12CCF0Particle {
    s32 geometrySet, geometryClear;
    s16 modes, timer;
    s32 frame, frameSpeed;
    u8 color0[4], color1[4];
    u8 intensity, texture;
    s16 fadeTime, fadeRate, unk_22;
    f32 unk_24, halfWidth, halfHeight;
    Vec3f position;
    Vec3f offset;
    Vec3f velocity;
    f32 gravity;
    s32 flags;
    s32 visibility;
    u8 unk_60, unk_61;
    s8 updateCallback, expiredCallback, drawCallback;
    u8 callbackSet, viewMask;
    u8 unk_67;
} Game12CCF0Particle;

void math_spherical_to_vector(s16, s16, f32, void *);
void vector_to_yaw_pitch(void *, f32 *, f32 *);

void func_150FFD84(f32 *arg0, f32 *arg1, u8 arg2, s32 group) {
    u32 random1;
    u32 random0;
    Game12CCF0Particle packet;
    s32 count;
    s16 x;
    s16 y;
    Vec3f angles;
    Game12CCF0Colors colors;

    count = (random_u32() % 9U) + 0xA;
    packet.modes = 0x2203;
    packet.geometrySet = 0x200005;
    packet.geometryClear = 0;
    packet.frame = 0;
    packet.frameSpeed = 0;
    packet.color0[0] = 0xFF;
    packet.color0[1] = 0xFF;
    packet.color0[2] = 0xFF;
    packet.color0[3] = 0xFF;
    packet.color1[0] = 0xFF;
    packet.color1[1] = 0xFF;
    packet.color1[2] = 0xFF;
    packet.intensity = 0xFF;
    packet.position = *(Vec3f *)arg0;
    packet.offset = gVectorZero;
    packet.fadeTime = 7;
    packet.fadeRate = 0x24;
    packet.unk_22 = 1;
    packet.flags = 0x4C207;
    packet.unk_60 = 0;
    packet.unk_61 = 7;
    packet.updateCallback = -1;
    packet.expiredCallback = -1;
    packet.drawCallback = -1;
    packet.callbackSet = 0;
    packet.visibility = 0;
    packet.viewMask = 0xFF;
    packet.unk_24 = 1.0f;
    vector_to_yaw_pitch(arg1, &angles.y, &angles.x);
    angles.x = 0.0f;
    x = angles.y * 182.04445f;
    y = angles.x * 182.04445f;
    x >>= 8;
    y >>= 8;
    x -= 0x8A;
    y -= 0x8A;
    do {
        colors = D_800A2160;
        packet.texture = colors.value[random_u32() & 3];
        packet.timer = (random_u32() % 13U) + 0xA;
        packet.color1[3] = (random_u32() % 101U) + 0x9B;
        packet.halfWidth = packet.halfHeight = (random_fraction() * 155.0f) + 75.0f;
        random1 = random_u32();
        random0 = random_u32();
        math_spherical_to_vector((random1 % 21U) + x, (random0 % 21U) + y,
                      (random_fraction() * 20.0f) + 20.0f, &packet.velocity);
        packet.gravity = random_fraction() * 0.62100005f + -0.657f;
        packet.flags &= ~0xC0;
        random1 = (random_u32() & 1) ? 0x80 : 0;
        random0 = (random_u32() & 1) ? 0x40 : 0;
        packet.flags |= (s32)(random0 | random1);
        sprite_effect_create_with_ground((SpriteEffectParams *)&packet, 1, NULL, 0, arg2, group);
        count--;
    } while (count > 0);
}
