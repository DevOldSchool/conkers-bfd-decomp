#include "types.h"
#include "game_functions.h"

/*
 * Reviewed source unit: src/game/game_F44D0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_selected_particle_resource_groups.md
 */

void *blood_spray_create(void *, s32);

void func_150C7020(u8 *arg0, s16 arg1, s32 arg2, s32 arg3) {
    struct {
        u8 kind;
        u8 pad01[3];
        void *owner;
        s8 mode;
        u8 pad09[3];
        f32 x0;
        f32 y0;
        f32 z0;
        f32 x1;
        f32 y1;
        f32 z1;
        s8 enabled;
        u8 pad25;
        s16 rand0;
        s16 rand1;
        s16 duration;
        u8 pad2c[2];
        s8 flag0;
        s8 flag1;
        s8 flag2;
        u8 pad31[3];
        f32 scale;
        s8 mode2;
        s8 flag3;
    } effect;

    if (arg0 != 0) {
        effect_send_actor_event_to_type(0x29, (Actor *)arg0, 0x12);
        effect.kind = arg0[0x3B];
        effect.mode = 0xD;
        effect.enabled = 0;
        effect.flag0 = -1;
        effect.flag1 = 1;
        effect.flag2 = -1;
        effect.mode2 = 2;
        effect.flag3 = -1;
        effect.owner = arg0;
        effect.y0 = 0.0f;
        effect.y1 = 0.0f;
        effect.z0 = 34.0f;
        effect.z1 = 34.0f;
        effect.x0 = 2.0f;
        effect.x1 = -15.0f;
        effect.scale = 0.47200003f;
        if (arg1 != 0) {
            effect.duration = arg1;
            effect.enabled = 2;
        } else {
            effect.duration = 0x12C;
        }
        effect.rand0 = (random_u32() % 66U) + 0x23;
        effect.rand1 = (random_u32() % 26U) + 0x19;
        blood_spray_create(&effect, 0);
        effect.mode = 0xC;
        effect.z0 = 34.0f;
        effect.z1 = 34.0f;
        effect.x0 = -2.0f;
        effect.y0 = 0.0f;
        effect.y1 = 0.0f;
        effect.x1 = 15.0f;
        effect.rand0 = (random_u32() % 66U) + 0x23;
        effect.rand1 = (random_u32() % 26U) + 0x19;
        blood_spray_create(&effect, 0);
    }
}
f32 random_fraction(void);
void *liquid_mist_create(u8, void *, f32 *, f32, f32, f32, f32, s16, u8, s16, s16, u8, u8, s32);

void blood_spray_emit_axis_mist(f32 *arg0, f32 *arg1, s32 arg2, s32 arg3, s32 arg4,
                    u8 *arg5) {
    f32 vector[3];
    s16 sp52;
    s32 life;
    f32 sp48;
    f32 sp44;
    f32 sp40;

    vector[0] = (arg1[0] - arg0[0]) * 0.407f;
    vector[1] = (arg1[1] - arg0[1]) * 0.407f;
    vector[2] = (arg1[2] - arg0[2]) * 0.407f;
    sp52 = (random_u32() % 31U) + 0x2A;
    sp40 = random_fraction();
    sp44 = random_fraction();
    sp48 = random_fraction();
    life = (random_u32() % 101U) + 0x9B;
    liquid_mist_create(0, arg0, vector, (sp40 * 70.0f) + 30.0f,
                   (sp44 * 0.020000001f) + 1.0400001f, 1.0f,
                   (sp48 * 0.194f) + -0.35000002f,
                   sp52, life, sp52,
                   0xFF / sp52, 1, arg5[0xC], arg5[1]);
}
