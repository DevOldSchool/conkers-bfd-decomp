#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_E3900.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void func_150B6450(s32 arg0, s32 arg1, u8 arg2) {
    if (arg2 == 0x4A) {
        effect_destroy((u8 *)arg0);
    }
}

void math_spherical_to_vector(s16, s16, f32, void *);
void *func_150B3F5C(GameE3900Spawn *, Vec3f *, s16);

void func_150B648C(u8 arg0) {
    GameE3900Spawn spawn;
    Vec3f position;
    if (arg0 == 0) {
        spawn.position.x = effect_cos_byte(0xAA) * 10.0f;
        spawn.position.y = 3.0f;
        spawn.position.z = effect_cos_byte(0xEA) * 10.0f;
        position.x = 1005.0f - effect_cos_byte(0xAA) * 150.0f;
        position.y = 351.0f;
        position.z = -1706.0f - effect_cos_byte(0xEA) * 150.0f;
    } else if (arg0 == 1) {
        math_spherical_to_vector(-0x45, 0x1C, 9.349999f, &spawn.position);
        position = D_8009FC3C[arg0];
    } else {
        math_spherical_to_vector(0x18, 0xF, 9.349999f, &spawn.position);
        position = D_8009FC3C[arg0];
    }
    spawn.field10 = 4;
    spawn.field1C = 6;
    spawn.fieldC = D_8009FC60[arg0];
    spawn.field24 = 0x80;
    spawn.field26 = 0xFF;
    spawn.field30 = 2;
    spawn.field31 = 5;
    spawn.field32 = 5;
    spawn.field33 = 0x33;
    spawn.field34 = 3;
    spawn.field35 = 0x55;
    spawn.field38 = 0;
    spawn.field14 = 3.3f;
    spawn.field18 = 0.7f;
    spawn.field20 = 0.4f;
    spawn.field28 = D_8009FC6C[arg0];
    spawn.field2C = D_8009FC78[arg0];
    spawn.field36 = D_8009FC84[arg0];
    spawn.field3C = 0.3f;
    func_150B3F5C(&spawn, &position, D_8009FC8C[arg0]);
}

s32 func_150B66DC(LightEffect *arg0) {
    Actor *actor;
    s32 mode;

    actor = ((LightOwner *)(arg0 + 1))->actor;
    mode = actor->textureIndex[0] - 0xF;
    switch (mode) {
    case 0:
        arg0->light->disabled = 1;
        break;
    case 1:
        arg0->light->disabled = 0;
        arg0->light->range = 0x14;
        break;
    default:
    case 2:
        arg0->light->disabled = 0;
        arg0->light->range = 0x28;
        break;
    }
    return 1;
}
void view_color_flash_create(u8, u8, u8, s32, s16, u8, u8, s32);

void func_150B6754(u8 arg0, s32 group) {
    u32 time;
    u32 value;

    value = random_u32();
    time = random_u32();
    view_color_flash_create(0xCC, 0xCC, 0xFF, ((value % 56U) + 0xC8) & 0xFF, (time % 11U) + 0xF, 0, (s32) arg0, group);
}
