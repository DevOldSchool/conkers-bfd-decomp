#include "types.h"
#include "game_functions.h"
#include "game_effects.h"
#include "game_objects.h"

/*
 * Reviewed source unit: src/game/effects/joint_angle_scorch_and_lighting.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_pointer_selected_segments_continued.md
 */

GameCommand *model_2b_append_zero_angle(GameCommand *commands, s32 arg1) {
    commands->opcode = 0x42;
    commands->value = 0;
    return commands + 1;
}

typedef struct GameDC6B0Burst {
    s16 count, countRange;
    u8 kind, pad5;
    u16 field6;
    s32 flags, fieldC;
    s16 timer, timerRange;
    s32 field14, field18;
    u8 field1C, field1D, field1E, field1F, field20;
    u8 field21, field22, field23, field24, field25;
    s16 field26, field28, field2A;
    f32 field2C, field30, field34;
    Vec3f position;
    s16 yaw, pitch, yawRange, pitchRange;
    f32 speed, speedRange, field54, field58;
    u32 field5C;
    s8 field60, field61;
    u8 field62, field63, field64;
    u8 pad65[3];
    f32 field68;
} GameDC6B0Burst;

void collision_get_actor_ground(CollisionSurfaceHit *, void *);
s32 collision_find_ground(Vec3f *, u16, f32, CollisionSurfaceHit *);
f32 random_fraction(void);
void *scorch_mark_create(f32, u8, s32, s32, s16, u8, u8, u8, u8, u8, u8, s32);
void smoke_column_create(void *, s16, u8, s32);
void sprite_effect_emit(GameDC6B0Burst *, u8, u8, s32);

void actor_death_scorch_and_smoke(Actor *actor) {
    f32 position[3];

    position[0] = actor->x_position;
    position[1] = actor->groundY;
    position[2] = actor->z_position;
    {
        f32 probe[3];
        CollisionSurfaceHit hit;

        probe[0] = position[0];
        probe[1] = position[1] + 100.0f;
        probe[2] = position[2];
        collision_get_actor_ground(&hit, actor);
        if (collision_find_ground((Vec3f *)probe, 0, position[1] - 200.0f, &hit) != 0 && (hit.flags & 1)) {
            position[0] = probe[0];
            position[1] = hit.height;
            position[2] = probe[2];
            scorch_mark_create(random_fraction() * 109.0f + 140.0f, (u8)((random_u32() % 86U) + 170),
                (s32)hit.points, (s32)position, (random_u32() % 251U) + 500,
                0, 1, 0, 0, 0, 255, 0);
        }
    }
    smoke_column_create(position, (s16)((random_u32() % 62U) + 120), 255, 1);
    {
        GameDC6B0Burst packet;

        packet.count = 26;
        packet.countRange = 7;
        packet.kind = 0x6C;
        packet.field6 = 0x5103;
        packet.flags = 0x200005;
        packet.fieldC = 0;
        packet.timer = 30;
        packet.timerRange = 10;
        packet.field14 = 0;
        packet.field18 = 0;
        packet.field1F = 255;
        packet.field1C = 0xB9;
        packet.field1D = 0xC7;
        packet.field1E = 0xC4;
        packet.field20 = 0x95;
        packet.field21 = 0x91;
        packet.field22 = 0x7E;
        packet.field23 = 100;
        packet.field24 = 0x9B;
        packet.field25 = 255;
        packet.field26 = 30;
        packet.field28 = 8;
        packet.field2A = 30;
        packet.field2C = 1.022876f;
        packet.field30 = 150.0f;
        packet.field34 = 298.0f;
        packet.position.x = position[0];
        packet.position.y = position[1] + 35.0f;
        packet.position.z = position[2];
        packet.yaw = 0;
        packet.pitch = -16;
        packet.yawRange = 255;
        packet.pitchRange = 20;
        packet.speed = 18.0f;
        packet.speedRange = 18.0f;
        packet.field54 = 0.093f;
        packet.field58 = 0.30200002f;
        packet.field5C = 0x840E07;
        packet.field60 = 16;
        packet.field61 = -1;
        packet.field62 = 8;
        packet.field63 = 6;
        packet.field64 = 1;
        packet.field68 = 0.905482f;
        sprite_effect_emit(&packet, 255, 255, 1);
    }
}
s32 light_effect_joint_test_expression(LightEffect *effect) {
    u8 keep;

    keep = 1;
    if (((LightOwner *)(effect + 1))->actor->expression != 0) {
        effect->light->disabled = 0;
    } else {
        effect->light->disabled = 1;
    }
    return (s32) keep;
}
