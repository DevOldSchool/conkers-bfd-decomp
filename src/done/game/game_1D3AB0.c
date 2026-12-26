#include "types.h"
#include "game_functions.h"
#include "globals.h"
#include "game_effects.h"

/*
 * Reviewed source unit: src/game/game_1D3AB0.c
 * Boundary evidence: docs/evidence/boundaries/game/families/game_raw_structural_families_continued.md
 */

typedef struct {
    Zone *trigger;     // its place is the centre, halfWidth the radius
    f32 angle;
    f32 speed;
    u8 pad0C[4];
    void *effect;           // ends with the beam
    u8 phase;
    u8 phaseRate;
    u8 alpha;
    u8 pad17;
    f32 pending;
} Game1D3AB0State;

void func_1508B20C(f32, f32, f32, f32);
f32 func_15144528(f32, f32, f32);
f32 func_150ADA68(void);
void math_spherical_to_vector(s16, s16, f32, void *);

s32 func_151A6600(u8 *arg0) {
    Game1D3AB0State *state;
    SpriteEffectParams packet;
    u32 first;
    u32 second;

    state = (Game1D3AB0State *)((BeamEffect *)arg0 + 1);
    if (arg0[0x127] != 0) {
        func_1508B20C(((BeamEffect *)arg0)->position.x, ((BeamEffect *)arg0)->position.y, ((BeamEffect *)arg0)->position.z, 500.0f);
    }
    state->angle += state->speed * gFrameTimeStep;
    state->angle = func_15144528(state->angle, 2048.0f, 0.0f);
    state->phase += state->phaseRate * gFrameTicks;
    state->alpha = effect_cos_byte(state->phase - 0x40) * 63.0f + 192.0f;
    if (!func_151464B8(((BeamEffect *)arg0)->visibility)) {
        state->pending += (0.393f + func_150ADA68() * 0.437f) * gFrameTimeStep;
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
            packet.unk_22 = 1;
            packet.unk_24 = 1.0f;
            packet.flags = 0xC207;
            packet.unk_60 = 6;
            packet.unk_61 = 8;
            packet.updateCallback = -1;
            packet.expiredCallback = -1;
            packet.drawCallback = -1;
            packet.callbackSet = 0;
            do {
                first = func_150ADA20();
                math_polar_to_xy((u8)first, state->trigger->halfWidth * func_150ADA68(), &packet.position.x, &packet.position.z);
                packet.position.x += state->trigger->x;
                packet.position.y = state->trigger->y;
                packet.position.z += state->trigger->z;
                packet.timer = (func_150ADA20() & 0xF) + 0x19;
                packet.alpha = func_150ADA20() % 101 + 100;
                packet.halfWidth = packet.halfHeight = func_150ADA68() * 205.0f + 98.0f;
                second = func_150ADA20();
                first = func_150ADA20();
                math_spherical_to_vector((u8)second, first % 35 - 0x40, func_150ADA68() * 10.0f + 10.0f, &packet.velocity);
                packet.gravity = func_150ADA68() * 0.284f + -0.91f;
                func_15130280(&packet, 1, 0, 0, arg0[0xC], arg0[1]);
                state->pending -= 1.0f;
    } while (1.0f < state->pending);
        }
}
    return 1;
}
void sound_stop_dynamic(void *, void *, s32, void *);
s32 D_1000EF40(void *, s32, s32 *, s32, s32, s32, s16 *);

void func_151A6AB8(BeamEffect *arg0) {
    void *effect;

    ((Game1D3AB0State *)(arg0 + 1))->trigger->disabled = 1;
    sound_stop_dynamic(D_1000EF40, ((Game1D3AB0State *)(arg0 + 1))->trigger, 0, arg0);
    effect = ((Game1D3AB0State *)(arg0 + 1))->effect;
    if (effect != 0) {
        effect_destroy(effect);
    }
}
