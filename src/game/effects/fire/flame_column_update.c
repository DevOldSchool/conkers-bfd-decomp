#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/effects/fire/flame_column_update.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct {
    Zone *trigger;     // its place is the centre, halfWidth the radius
    f32 textureStart;
    f32 scrollSpeed;
    u8 textureLength[4];
    void *light;           // ends with the beam
    u8 phase;
    u8 phaseRate;
    u8 alpha;
    u8 botDanger;
    f32 pending;
} FlameColumnState;

void bot_add_danger_area(f32, f32, f32, f32);
f32 math_wrap_range(f32, f32, f32);
f32 random_fraction(void);
void math_spherical_to_vector(s16, s16, f32, void *);

s32 flame_column_update(u8 *column) {
    FlameColumnState *state;
    SpriteEffectParams packet;
    u32 randomA;
    u32 randomB;

    state = (FlameColumnState *)((BeamEffect *)column + 1);
    if (column[0x127] != 0) {
        bot_add_danger_area(((BeamEffect *)column)->position.x, ((BeamEffect *)column)->position.y,
                            ((BeamEffect *)column)->position.z, 500.0f);
    }
    state->textureStart += state->scrollSpeed * gFrameTimeStep;
    state->textureStart = math_wrap_range(state->textureStart, 2048.0f, 0.0f);
    state->phase += state->phaseRate * gFrameTicks;
    state->alpha = effect_cos_byte(state->phase - 0x40) * 63.0f + 192.0f;
    if (!view_mask_is_hidden(((BeamEffect *)column)->visibility)) {
        state->pending += (0.393f + random_fraction() * 0.437f) * gFrameTimeStep;
        if (1.0f < state->pending) {
            packet.texture = 0x28;
            packet.modes = 0x2203;
            packet.geometrySet = 0x200005;
            packet.geometryClear = 0x1F0600;
            packet.red = 0xFF;
            packet.green = 0xFF;
            packet.blue = 0xFF;
            packet.colorAlpha = 0xFF;
            packet.red2 = 0xFF;
            packet.green2 = 0xFF;
            packet.offset.x = 0.0f;
            packet.offset.y = 0.0f;
            packet.offset.z = 0.0f;
            packet.frame = 0;
            packet.frameSpeed = 0;
            packet.blue2 = 0xFF;
            packet.fadeTime = 0xC;
            packet.fadeRate = 0x15;
            packet.resizeTime = 1;
            packet.resizeRate = 1.0f;
            packet.flags = 0xC207;
            packet.primMode = 6;
            packet.envMode = 8;
            packet.updateCallback = -1;
            packet.expiredCallback = -1;
            packet.drawCallback = -1;
            packet.callbackSet = 0;
            do {
                randomA = random_u32();
                math_polar_to_xy((u8)randomA, state->trigger->halfWidth * random_fraction(), &packet.position.x,
                                 &packet.position.z);
                packet.position.x += state->trigger->x;
                packet.position.y = state->trigger->y;
                packet.position.z += state->trigger->z;
                packet.timer = (random_u32() & 0xF) + 0x19;
                packet.alpha = random_u32() % 101 + 100;
                packet.halfWidth = packet.halfHeight = random_fraction() * 205.0f + 98.0f;
                randomB = random_u32();
                randomA = random_u32();
                math_spherical_to_vector((u8)randomB, randomA % 35 - 0x40, random_fraction() * 10.0f + 10.0f,
                                         &packet.velocity);
                packet.gravity = random_fraction() * 0.284f + -0.91f;
                sprite_effect_create_with_ground(&packet, 1, 0, 0, column[0xC], column[1]);
                state->pending -= 1.0f;
    } while (1.0f < state->pending);
        }
}
    return 1;
}
void sound_stop_dynamic(void *, void *, s32, void *);
s32 sound_callback_stop_when_silent_runtime(void *, s32, s32 *, s32, s32, s32, s16 *);

void flame_column_cleanup(BeamEffect *column) {
    void *light;

    ((FlameColumnState *)(column + 1))->trigger->disabled = 1;
    sound_stop_dynamic(sound_callback_stop_when_silent_runtime, ((FlameColumnState *)(column + 1))->trigger, 0,
                       column);
    light = ((FlameColumnState *)(column + 1))->light;
    if (light != 0) {
        effect_destroy(light);
    }
}
