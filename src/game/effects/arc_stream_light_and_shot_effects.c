#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/arc_stream_light_and_shot_effects.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

void electric_arc_chain_destroy_on_4a(s32 chain, s32 arg1, u8 eventId) {
    if (eventId == 0x4A) {
        effect_destroy((u8 *)chain);
    }
}

void math_spherical_to_vector(s16, s16, f32, void *);
void *pipe_stream_create(PipeStreamParams *, Vec3f *, s16);

void cutscene_create_pipe_stream(u8 kind) {
    PipeStreamParams spawn;
    Vec3f position;
    if (kind == 0) {
        spawn.direction.x = effect_cos_byte(0xAA) * 10.0f;
        spawn.direction.y = 3.0f;
        spawn.direction.z = effect_cos_byte(0xEA) * 10.0f;
        position.x = 1005.0f - effect_cos_byte(0xAA) * 150.0f;
        position.y = 351.0f;
        position.z = -1706.0f - effect_cos_byte(0xEA) * 150.0f;
    } else if (kind == 1) {
        math_spherical_to_vector(-0x45, 0x1C, 9.349999f, &spawn.direction);
        position = gPipeStreamOrigins[kind];
    } else {
        math_spherical_to_vector(0x18, 0xF, 9.349999f, &spawn.direction);
        position = gPipeStreamOrigins[kind];
    }
    spawn.phaseRange = 4;
    spawn.flags = 6;
    spawn.gravity = gPipeStreamGravity[kind];
    spawn.intensity = 0x80;
    spawn.alpha = 0xFF;
    spawn.textureStepBase = 2;
    spawn.textureStepRange = 5;
    spawn.tailFadeCount = 5;
    spawn.tailFadeStep = 0x33;
    spawn.headFadeCount = 3;
    spawn.headFadeStep = 0x55;
    spawn.childPreset = 0;
    spawn.scaleBase = 3.3f;
    spawn.scaleRange = 0.7f;
    spawn.pointRate = 0.4f;
    spawn.widthRate = gPipeStreamWidthRates[kind];
    spawn.halfWidth = gPipeStreamHalfWidths[kind];
    spawn.pointLife = gPipeStreamPointLifetimes[kind];
    spawn.childRate = 0.3f;
    pipe_stream_create(&spawn, &position, gPipeStreamCapacities[kind]);
}

s32 light_effect_joint_set_range_from_texture(LightEffect *effect) {
    Actor *actor;
    s32 textureOffset;

    actor = ((LightOwner *)(effect + 1))->actor;
    textureOffset = actor->textureIndex[0] - 0xF;
    switch (textureOffset) {
    case 0:
        effect->light->disabled = 1;
        break;
    case 1:
        effect->light->disabled = 0;
        effect->light->range = 0x14;
        break;
    default:
    case 2:
        effect->light->disabled = 0;
        effect->light->range = 0x28;
        break;
    }
    return 1;
}
void view_color_flash_create(u8, u8, u8, s32, s16, u8, u8, s32);

void shot_create_spark_flash(u8 eventKey, s32 group) {
    u32 timerRoll;
    u32 alphaRoll;

    alphaRoll = random_u32();
    timerRoll = random_u32();
    view_color_flash_create(0xCC, 0xCC, 0xFF, ((alphaRoll % 56U) + 0xC8) & 0xFF, (timerRoll % 11U) + 0xF, 0,
                            (s32) eventKey, group);
}
