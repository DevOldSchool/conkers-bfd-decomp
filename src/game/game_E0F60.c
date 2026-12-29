#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"
#include "game_view.h"

/*
 * Reviewed source unit: src/game/game_E0F60.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

typedef struct GameE0F60Position {
    f32 x;
    f32 y;
    f32 z;
    u8 padC[2];
    s16 fieldE;
} GameE0F60Position;

void camera_shake(Camera *, s32, s32);
void matrix_transform_offset(const f32 *, f32 *, s32);
void arc_run_vertical_callback(f32, f32, f32, f32, s16, s16, s16, s16, u8, s32, f32, s32, u8);
void *rumble_effect_create(Game205C90EffectParams *, s32, u8, s32);

/* The point actor_create_joint_25_impact passes to matrix_transform_offset, which reads three floats.
 * Extent: docs/evidence/data-layout/game_rodata_tables.md
 */
static const f32 D_8009FBC0[3] = { 58.0f, -30.0f, 0.0f };

void actor_create_joint_25_impact(Actor *arg0, u8 arg1) {
    GameE0F60Position position;
    Game205C90EffectParams packet;

    if (arg0 != 0 && arg0->jointMatrices != NULL) {
        camera_shake(&gCameras[D_800BE9E8], 6, 1);
        position.fieldE = (arg0->facingAngle >> 8) + 0x40;
        matrix_transform_offset(D_8009FBC0, &position.x, (s32)&arg0->jointMatrices[25]);
        arc_run_vertical_callback(position.x, position.y, position.z, 10.0f,
                       position.fieldE, 0, 0xFF,
                       (random_u32() % 31U) + 0x28, 8, 0, 0.0f, 0,
                       arg1);
        packet.flags = 1;
        packet.timer = (random_u32() & 0xF) + 0xC;
        packet.strength = (random_u32() & 3) + 5;
        packet.updateCallback = -1;
        packet.viewMask = 1;
        rumble_effect_create(&packet, 0, arg1, 0);
        explosion_light_create(&position.x, arg1, 0);
    }
}
typedef struct GameE0F60Particle {
    f32 position[3];
    f32 velocity[3];
    f32 field18;
    f32 field1C;
    u8 color20[4];
    u8 color24[4];
    u8 flags;
    s16 lifetime;
    s16 sprite;
    f32 field30;
    u8 field34;
    s16 field36;
    s16 field38;
} GameE0F60Particle;

void color_palette_random(u8, u8 *, u8 *, u8 *);
void *line_effect_create(void *, u8, s32, u8, s32);
void func_15156388();
f32 random_fraction(void);

s32 func_150B3C0C(s32 arg0, s32 arg1, f32 arg2, f32 arg3, f32 arg4,
                  s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9,
                  s32 arg10, s32 arg11, s32 arg12, s32 arg13, u8 arg14) {
    f32 sp6C;
    f32 sp68;
    f32 sp64;
    f32 temp_fv1;
    GameE0F60Particle particle;

    sp6C = effect_cos_byte((u8)(arg9 - 0x40));
    sp68 = effect_cos_byte((u8)arg9);
    sp64 = effect_cos_byte((u8)(arg8 - 0x40));
    temp_fv1 = effect_cos_byte((u8)arg8);
    temp_fv1 = 10.0f * temp_fv1;
    particle.position[0] = arg2;
    particle.position[1] = arg3;
    particle.position[2] = arg4;
    particle.velocity[0] = temp_fv1 * sp6C;
    particle.velocity[1] = -10.0f * sp64;
    particle.velocity[2] = temp_fv1 * sp68;
    particle.field18 = (random_fraction() * 1.9530001f) + 3.736f;
    particle.field1C = (random_fraction() * 0.94000006f) + 2.223f;
    color_palette_random(8, &particle.color20[0], &particle.color20[1], &particle.color20[2]);
    color_palette_random(8, &particle.color24[0], &particle.color24[1], &particle.color24[2]);
    particle.color20[3] = 0xFF;
    particle.color24[3] = 0xFF;
    particle.flags = 9;
    particle.lifetime = (random_u32() & 0xF) + 0xF;
    temp_fv1 = random_fraction();
    particle.sprite = 0x1601;
    particle.field34 = 0xFF;
    particle.field36 = 0xA;
    particle.field38 = 0x19;
    particle.field30 = temp_fv1 * 2.6599998f + 1.8499999f;
    line_effect_create(&particle, 1, 0, arg14, 1);
    func_15156388(&particle, 1, 0);
    return 1;
}
